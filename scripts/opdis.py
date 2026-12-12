#!/usr/bin/env python3
"""opdis.py — annotated disassembly for vendor opie libs (stripped, Ingenic
stub mechanism). Resolves GOT loads: stub-range -> dynsym name (li t8 idx),
REL32 reloc -> symbol name, else value + .rodata string.

Usage: opdis.py <lib> <start-addr> <end-addr>   (hex or decimal addrs)
"""
import subprocess, re, struct, sys

O = '/home/zhiyb/noah-re/mipseltools-gcc412-lnx26/bin/mipsel-linux-'

def load(f):
    d = open(f, 'rb').read()
    out = subprocess.run([O+'readelf', '-s', '-W', f], capture_output=True, text=True).stdout
    dynsym = []; in_dyn = False
    for line in out.splitlines():
        if line.startswith("Symbol table"):
            in_dyn = "'.dynsym'" in line; continue
        if in_dyn:
            m = re.match(r'\s*(\d+):\s+(\S+)\s+(\d+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)', line)
            if m:
                n = int(m.group(1))
                while len(dynsym) <= n: dynsym.append('?')
                dynsym[n] = m.group(8)
    relmap = {}
    rr = subprocess.run([O+'readelf', '-r', '-W', f], capture_output=True, text=True).stdout
    for line in rr.splitlines():
        m = re.match(r'([0-9a-f]{8})\s+\S+\s+(\S+)\s+([0-9a-f]*)\s*(\S*)', line)
        if m: relmap[int(m.group(1), 16)] = m.group(4)
    r = subprocess.run([O+'readelf', '-S', '-W', f], capture_output=True, text=True).stdout
    def sec(name):
        m = re.search(r'\]\s+' + re.escape(name) + r'\s+\S+\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', r)
        return (int(m.group(1), 16), int(m.group(2), 16), int(m.group(3), 16)) if m else None
    # gp: scan .text prologues — use the standard: gp = 0x60000-ish; compute from
    # a lui gp/addiu gp pair + the function's own address (t9 = own addr convention)
    return d, dynsym, relmap, {n: sec(n) for n in ('.got', '.MIPS.stubs', '.rodata', '.text', '.data', '.data.rel.ro', '.bss')}

def main():
    f, lo, hi = sys.argv[1], int(sys.argv[2], 0), int(sys.argv[3], 0)
    d, dynsym, relmap, secs = load(f)
    gotva, gotofo, gotsize = secs['.got']
    stubva, stuboff, stubsize = secs['.MIPS.stubs']
    rova, rooff, rosze = secs['.rodata']
    textva, textoff, textsize = secs['.text']
    def cstr(va):
        if rova <= va < rova + rosze:
            e = d.find(b'\0', va)
            return d[va:e].decode('latin1')
        return None
    # gp determination: disasm first instructions at lo; find lui gp + addiu gp;
    # gp = (lui<<16) + addiu + t9, t9 = lo (own-address convention)
    gp = None
    if len(sys.argv) > 4:
        gp = int(sys.argv[4], 0)  # explicit FINAL gp value (no += lo)
    else:
        rr = subprocess.run([O+'objdump', '-d', '--start-address=%#x' % lo,
                             '--stop-address=%#x' % (lo+16), f], capture_output=True, text=True).stdout
        lines = rr.splitlines()
        for i, line in enumerate(lines):
            m = re.search(r'l?lui\s+gp,0x([0-9a-f]+)', line)
            if m:
                gp = int(m.group(1), 16) << 16
                for j in range(i+1, min(i+3, len(lines))):
                    m2 = re.search(r'addiu\s+gp,gp,(-?\d+)', lines[j])
                    if m2:
                        gp += int(m2.group(1)) & 0xffffffff
                        break
                break
    if gp is None:
        sys.exit('gp not found')
    # t9 = own-address convention: gp_final = base + lo (auto path only)
    if len(sys.argv) <= 4:
        gp += lo
    rr = subprocess.run([O+'objdump', '-d', '--start-address=%#x' % lo,
                         '--stop-address=%#x' % hi, f], capture_output=True, text=True).stdout
    for line in rr.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s+([0-9a-f]+)\s+(.*)', line)
        if not m: continue
        w = int(m.group(2), 16); txt = m.group(3); a = ''
        if (w >> 26) == 0x23 and ((w >> 21) & 0x1f) == 28:
            imm = w & 0xffff
            if imm >= 0x8000: imm -= 0x10000
            slot = gp + imm
            if gotva <= slot < gotva + gotsize:
                v = struct.unpack_from('<I', d, slot - gotva + gotofo)[0]
                if slot in relmap:
                    a = f'  ; RELOC {relmap[slot]}'
                elif stubva <= v < stubva + stubsize:
                    w3 = struct.unpack_from('<I', d, v + 12)[0]
                    idx = w3 & 0xffff
                    a = f'  ; {dynsym[idx] if idx < len(dynsym) else "?"}'
                else:
                    s = cstr(v)
                    a = f'  ; ={hex(v)}' + (f' "{s[:60]}"' if s else '')
        print(f'{m.group(1)}: {txt}{a}')

if __name__ == '__main__':
    main()
