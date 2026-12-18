#!/usr/bin/env python3
"""vtdump.py ELF VTABLE_SYMBOL -- print a vtable's slots (byte offset, demangled
target). Slots are resolved through the dynamic relocations (the words are 0 in
the file for R_MIPS_REL32 against a symbol) or, failing that, the dynsym table.
Compare two binaries with:  diff <(vtdump.py A _ZTV8Launcher | cut -c5-) <(...)"""
import sys, struct, subprocess, re
elf, sym = sys.argv[1], sys.argv[2]
d = open(elf, 'rb').read()
run = lambda *a: subprocess.run(a, capture_output=True, text=True).stdout
secs = []
for l in run('readelf', '-SW', elf).splitlines():
    m = re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', l)
    if m:
        secs.append((int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16)))
names, vt = {}, None
for l in run('readelf', '-W', '--dyn-syms', elf).splitlines():
    p = l.split()
    if len(p) >= 8:
        try:
            a = int(p[1], 16)
        except ValueError:
            continue
        if a:
            names.setdefault(a, p[7])
        if p[7] == sym:
            vt = (a, int(p[2]))
if not vt:
    sys.exit('vtdump: %s not in the dynamic symbol table of %s' % (sym, elf))
def word(a):
    for va, off, sz in secs:
        if va and va <= a < va + sz:
            return struct.unpack_from('<I', d, off + a - va)[0]
rel = {}
for l in run('readelf', '-rW', elf).splitlines():
    p = l.split()
    if len(p) >= 5 and re.match(r'^[0-9a-f]{8}$', p[0]):
        rel[int(p[0], 16)] = p[4]
a, sz = vt
for i in range(0, sz, 4):
    w = word(a + i)
    n = rel.get(a + i) or names.get(w) or hex(w)
    print('%3d %s' % (i, run('c++filt', n).strip()))
