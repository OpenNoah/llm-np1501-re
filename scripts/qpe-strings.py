#!/usr/bin/env python3
"""qpe-strings.py — extract every .rodata string a vendor-qpe function references.

Tracks the string-base GOT slot [0x4d1f54]=0x490000 (loaded as `lw REG,-32732(gp)`
with gp=0x4d9f30) and every subsequent `addiu REG,REG,-N` on that register,
decoding the NUL-terminated string at 0x490000-N (file VMA-0x400000).

Usage: qpe-strings.py <bin> <start> <end> [gp]
"""
import sys, re, subprocess

BIN = sys.argv[1]
LO = int(sys.argv[2], 0)
HI = int(sys.argv[3], 0)
GP = int(sys.argv[4], 0) if len(sys.argv) > 4 else 0x4D9F30
STRBASE_SLOT = 0x4d1f54
STRBASE = 0x490000
OFF = STRBASE_SLOT - GP  # e.g. -32732

d = open(BIN, 'rb').read()

def cstr(vma):
    off = vma - 0x400000
    if off < 0 or off >= len(d):
        return None
    e = d.index(b'\0', off)
    return d[off:e]

# disassemble via objdump
out = subprocess.run(
    ['/home/zhiyb/noah-re/mipseltools-gcc412-lnx26/bin/mipsel-linux-objdump',
     '-d', '--start-address=%d' % LO, '--stop-address=%d' % HI,
     '-M', 'mips,regnames=on', BIN],
    capture_output=True, text=True).stdout

base_hold = set()   # registers currently holding the string base
results = []        # (addr, string bytes)
lw_re = re.compile(r'^\s*([0-9a-f]+):\s+[0-9a-f]+\s+lw\s+(\w+),%d\(gp\)' % OFF)
add_re = re.compile(r'^\s*([0-9a-f]+):\s+[0-9a-f]+\s+addiu\s+(\w+),(\w+),-?(\d+)')
for line in out.splitlines():
    m = lw_re.match(line)
    if m:
        base_hold.add(m.group(2))
        continue
    m = add_re.match(line)
    if m:
        dst, src, n = m.group(2), m.group(3), int(m.group(4))
        if dst == src and src in base_hold and n > 0:
            v = STRBASE - n
            s = cstr(v)
            if s is not None:
                results.append((int(m.group(1), 16), v, s))

seen = set()
for addr, v, s in results:
    tag = '' if s in seen else '  (new)'
    seen.add(s)
    disp = s
    try:
        gbk = s.decode('gbk')
        if any(ord(c) > 127 for c in gbk):
            disp = s.decode('gbk', 'replace')
    except Exception:
        pass
    print('%08x  %s  %-40r %s%s' % (addr, hex(v), s, disp, tag))
print('# total refs: %d  unique: %d' % (len(results), len(seen)))
