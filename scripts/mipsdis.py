#!/usr/bin/env python3
"""Annotated objdump for any MIPS ELF (exe or .so) of this toolchain.
usage: mipsdis.py ELF SYMBOL_or_ADDR [stop_addr]
- per-function gp from the lui/addiu/addu gp,gp,t9 prologue (.so), or the
  canonical gp from readelf -A (executables)
- lw X,N(gp) -> GOT slot -> local value or global dynsym (GOTSYM + idx - LOCAL_GOTNO)
- local values resolved to dynsym names; .rodata strings shown when printable
"""
import subprocess, sys, re, struct
import os
T = os.environ.get('OBJDUMP', 'mipsel-linux-objdump')   # the gcc 4.1.2 toolchain's objdump
elf = sys.argv[1]
data = open(elf, 'rb').read()
secs = []
for l in subprocess.run(['readelf', '-W', '-S', elf], capture_output=True, text=True).stdout.splitlines():
    m = re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', l)
    if m:
        secs.append((m.group(1), m.group(2), int(m.group(3), 16), int(m.group(4), 16), int(m.group(5), 16)))
def word(va):
    for n, t, a, o, s in secs:
        if t != 'NOBITS' and a <= va < a + s and a:
            return struct.unpack('<I', data[o + va - a:o + va - a + 4])[0]
    return None
# MIPSDIS_STRICT=1: decode strings only in .rodata/.data/.data.rel.ro, and not
# when the first word is a function address (pointer-to-member constants, moc
# slot tables); for -O0 executables, whose many "addiu reg,reg,off" on
# non-string pointers otherwise get bogus string notes.
STRICT = os.environ.get('MIPSDIS_STRICT') == '1'
FUNCADDRS = set()
if STRICT:
    for _l in subprocess.run(['readelf', '-W', '-s', elf], capture_output=True, text=True).stdout.splitlines():
        _p = _l.split()
        if len(_p) >= 8 and _p[3] == 'FUNC':
            try: FUNCADDRS.add(int(_p[1], 16))
            except ValueError: pass
def cstr(va):
    for n, t, a, o, s in secs:
        if STRICT and n not in ('.rodata', '.data', '.data.rel.ro'):
            continue
        if STRICT and t != 'NOBITS' and a <= va < a + s - 3 and a and \
                struct.unpack('<I', data[o + va - a:o + va - a + 4])[0] in FUNCADDRS:
            return None
        if t != 'NOBITS' and a <= va < a + s and a:
            b = data[o + va - a:o + va - a + 80].split(b'\0')[0]
            try:
                t2 = b.decode('gbk')
                if len(b) >= 2 and all(c.isprintable() for c in t2): return repr(t2)
            except Exception: pass
    return None
dyn = subprocess.run(['readelf', '-d', elf], capture_output=True, text=True).stdout
def dv(k):
    m = re.search(k + r'\)\s+(0x[0-9a-f]+|\d+)', dyn); return int(m.group(1), 0) if m else None
LOCAL, GOTSYM, PLTGOT = dv('MIPS_LOCAL_GOTNO'), dv('MIPS_GOTSYM'), dv('PLTGOT')
syms, byaddr = {}, {}
for l in subprocess.run(['readelf', '-W', '--dyn-syms', elf], capture_output=True, text=True).stdout.splitlines():
    p = l.split()
    if len(p) >= 8 and p[0][:-1].isdigit():
        i = int(p[0][:-1]); syms[i] = p
        if p[6] != 'UND' and int(p[1], 16): byaddr.setdefault(int(p[1], 16), p[7])
dem = {}
def d(n):
    if n not in dem: dem[n] = subprocess.run(['c++filt', n], capture_output=True, text=True).stdout.strip()
    return dem[n]
def slot(va):
    idx = (va - PLTGOT) // 4
    if idx >= LOCAL:
        s = syms.get(GOTSYM + idx - LOCAL)
        return ('G ' + d(s[7])) if s else 'G?'
    w = word(va)
    if w is None: return '?'
    n = byaddr.get(w)
    if n: return 'L %#x %s' % (w, d(n))
    return 'L %#x' % w
a = sys.argv[2]
if re.fullmatch(r'(0x)?[0-9a-fA-F]+', a) and not a.startswith('_'):
    start = int(a, 16); size = None
else:
    for i, p in syms.items():
        if p[7] == a: start = int(p[1], 16); size = int(p[2], 0); break
    else:
        # Fallback to .symtab (lookup only; annotations stay dynsym-based so
        # vendor/ours notes compare equal). Our VLE is linked without
        # -rdynamic like the vendor's, so uncalled globals and statics have
        # no dynamic symbol.
        for l in subprocess.run(['readelf', '-W', '-s', elf], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) >= 8 and p[7] == a and p[6] != 'UND' and p[3] == 'FUNC':
                start = int(p[1], 16); size = int(p[2], 0); break
if 'start' not in globals(): sys.exit('mipsdis: no such symbol: %s' % a)
stop = int(sys.argv[3], 16) if len(sys.argv) > 3 else start + (size or 256)
out = subprocess.run([T, '-d', '--start-address=%#x' % start, '--stop-address=%#x' % stop, elf], capture_output=True, text=True).stdout
gp = None; hi = None; hiv = {}
# Executables have one canonical gp (readelf -A). This used to be hard-coded
# to the VENDOR VLE's 0x64c6e0 for any path containing "VLE", which also hit
# our own VLE build (gp 0x51cc10), so every GOT name in our VLE was wrong
# (fixed 2026-12-18). Shared objects keep the per-function prologue gp.
EXE_GP = None
if re.search(r'Type:\s+EXEC', subprocess.run(['readelf', '-h', elf], capture_output=True, text=True).stdout):
    m = re.search(r'Canonical gp value:\s+([0-9a-f]+)', subprocess.run(['readelf', '-A', elf], capture_output=True, text=True).stdout)
    if m: EXE_GP = int(m.group(1), 16)
for l in out.splitlines():
    m = re.match(r'\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(\S+)\s*(.*)', l)
    if not m: continue
    addr, ins, op, args = int(m.group(1), 16), m.group(2), m.group(3), m.group(4)
    note = ''
    if op == "lui" and args.startswith("gp,"): hi = int(args.split(",")[1], 0) << 16; luiaddr = addr
    elif op == 'addiu' and args.startswith('gp,gp,') and hi is not None:
        lo = int(args.split(',')[2], 0); gp = luiaddr + ((hi + lo) & 0xffffffff); gp &= 0xffffffff
    if EXE_GP: gp = EXE_GP
    mm = re.search(r'(-?\d+)\(gp\)', args)
    if mm and gp is not None and op in ('lw',):
        va = (gp + int(mm.group(1))) & 0xffffffff
        note = slot(va)
        if note.startswith('L 0x'):
            w = int(note.split()[1], 16); hiv[args.split(',')[0]] = w
    mm = re.match(r'(\w+),(\w+),(-?\d+)$', args)
    if op == 'addiu' and mm and mm.group(2) in hiv:
        v = (hiv[mm.group(2)] + int(mm.group(3))) & 0xffffffff
        s = cstr(v); n = byaddr.get(v)
        note = ('= %#x ' % v) + (s or (d(n) if n else ''))
    print('%x: %-8s %-28s %s' % (addr, op, args, ('; ' + note) if note else ''))
