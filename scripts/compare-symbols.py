#!/usr/bin/env python3
"""compare-symbols.py — compare two ELF symbol tables (name -> size) and report.

Usage: compare-symbols.py VENDOR.so LOCAL.so [--demangle]
Reports: symbols only in one, symbols whose sizes differ (sorted by size delta).
Used to drive the libqte.so / opie lib bit-exactness iteration loop.
"""
import subprocess, sys

TOOL = '/opt/mipsel-linux-16.2.0-cd4f2e919/bin/mipsel-linux-nm'

def syms(f):
    out = subprocess.run([TOOL, '-S', '--defined-only', f],
                         capture_output=True, text=True).stdout
    d = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 4:
            name = p[3]
            try:
                size = int(p[1], 16)
            except ValueError:
                continue
            d[name] = size
    return d

def demap(d):
    if '--demangle' not in sys.argv:
        return d
    names = '\n'.join(d)
    r = subprocess.run(['c++filt'], input=names, capture_output=True, text=True)
    m = {}
    for orig, dem in zip(names.splitlines(), r.stdout.splitlines()):
        m[dem] = d[orig]
    return m

a, b = (syms(p) for p in sys.argv[1:3])
a, b = demap(a), demap(b)
only_a = sorted(set(a) - set(b))
only_b = sorted(set(b) - set(a))
diff = [(n, a[n], b[n], b[n] - a[n]) for n in set(a) & set(b) if a[n] != b[n]]
diff.sort(key=lambda t: -abs(t[3]))
print(f"vendor-only: {len(only_a)}  local-only: {len(only_b)}  size-diff: {len(diff)}")
print(f"common same-size: {len(set(a) & set(b)) - len(diff)}")
if only_a:
    print("\n== vendor-only (first 40):")
    for n in only_a[:40]:
        print(f"  {n} [{a[n]}]")
if only_b:
    print("\n== local-only (first 40):")
    for n in only_b[:40]:
        print(f"  {n} [{b[n]}]")
if diff:
    print("\n== size differences (first 60, by |delta|):")
    for n, sa, sb, d in diff[:60]:
        print(f"  {n}: vendor {sa:#x} local {sb:#x} delta {d:+#x}")
