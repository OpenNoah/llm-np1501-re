#!/usr/bin/env python3
"""compare-sections.py — compare ELF section tables (name/type/size) of two files.

Usage: compare-sections.py A.bin B.bin   (marks sections whose size differs)
Used to fingerprint vendor np1501 binaries vs local rebuilds (libqte.so etc.).
"""
import subprocess, re, sys

def secs(f):
    out = subprocess.run(['readelf', '-S', '-W', f], capture_output=True, text=True).stdout
    d = {}
    for line in out.splitlines():
        m = re.match(r'\s*\[\s*(\d+)\]\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)\s+(\S+)', line)
        if m:
            nr, name, typ, addr, off, size = m.groups()
            d[name] = (int(off, 16), int(size, 16))
    return d

a, b = (secs(p) for p in sys.argv[1:3])
print(f"{'section':22} {'A':>18} {'B':>18}")
for n in sorted(set(a) | set(b)):
    x, y = a.get(n), b.get(n)
    fx = f"{x[1]:#x}" if x else "-"
    fy = f"{y[1]:#x}" if y else "-"
    mark = "" if x and y and x[1] == y[1] else "   <<<"
    print(f"{n:22} {fx:>18} {fy:>18}{mark}")
