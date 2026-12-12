#!/usr/bin/env python3
"""opie-compare.py — dynsym-based vendor-vs-ours comparison for opie libs.

Vendor libs are stripped (no .symtab) -> compare .dynsym defined symbols:
name -> size, diff buckets: V-ONLY / L-ONLY / SIZE-D (ours-vendor) / same.
Usage: opie-compare.py <vendoredir> <ourdir> [libname ...]
  vendoredir = np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib
  ourdir     = opie-vendor/lib
Reports one line per lib + writes np1501/re/opie/cmp-<lib>.txt detail.
"""
import subprocess, sys, os, re

O = '/home/zhiyb/noah-re/mipseltools-gcc412-lnx26/bin/mipsel-linux-'

def syms(f):
    r = subprocess.run([O + 'nm', '-D', '--defined-only', '-S', f],
                       capture_output=True, text=True).stdout
    d = {}
    for line in r.splitlines():
        p = line.split()
        if len(p) >= 4:
            try:
                d[p[3]] = int(p[1], 16)
            except ValueError:
                pass
    return d

def demangle(names):
    if not names:
        return []
    r = subprocess.run(['c++filt'], input='\n'.join(names),
                       capture_output=True, text=True)
    return dict(zip(names, r.stdout.splitlines()))

def main():
    vdir, odir = sys.argv[1], sys.argv[2]
    libs = sys.argv[3:] or ['libqpe.so.1.5.0', 'libopiecore2.so.1.9.3',
                            'libopiemm2.so.1.9.0', 'libopiepim2.so.1.8.6',
                            'libopieui2.so.1.9.1', 'libopiesecurity2.so.0.0.2']
    os.makedirs('re/opie', exist_ok=True)
    tot = [0, 0, 0, 0]
    for lib in libs:
        V, L = syms(os.path.join(vdir, lib)), syms(os.path.join(odir, lib))
        vo, lo = sorted(set(V) - set(L)), sorted(set(L) - set(V))
        sd = sorted(((s, L[s] - V[s]) for s in set(V) & set(L) if L[s] != V[s]),
                    key=lambda x: -abs(x[1]))
        same = len(set(V) & set(L)) - len(sd)
        tag = lib.split('.so')[0]
        dm = demangle([s for s, _ in sd[:60]] + vo[:40] + lo[:40])
        with open(f're/opie/cmp-{tag}.txt', 'w') as f:
            f.write(f'{lib}: vendor-only {len(vo)} local-only {len(lo)} '
                    f'size-diff {len(sd)} same-size {same}\n\n')
            f.write('== size-diff (ours-vendor, top 80):\n')
            for s, d in sd[:80]:
                f.write(f'  {d:+7} {s}  | {dm.get(s, s)}\n')
            f.write('\n== vendor-only:\n')
            for s in vo:
                f.write(f'  {s}  | {dm.get(s, s)}\n')
            f.write('\n== local-only:\n')
            for s in lo:
                f.write(f'  {s}  | {dm.get(s, s)}\n')
        vs, os_ = (os.path.getsize(os.path.join(vdir, lib)),
                    os.path.getsize(os.path.join(odir, lib)))
        print(f'{lib:32} v-only {len(vo):4} l-only {len(lo):4} '
              f'sz-diff {len(sd):4} same {same:5}  '
              f'file {vs} vs {os_} ({os_ - vs:+})')
        tot = [tot[0] + len(vo), tot[1] + len(lo), tot[2] + len(sd), tot[3] + same]
    print(f'TOTAL v-only {tot[0]} l-only {tot[1]} sz-diff {tot[2]} same {tot[3]}')

if __name__ == '__main__':
    main()
