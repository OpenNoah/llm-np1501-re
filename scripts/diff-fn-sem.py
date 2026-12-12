#!/usr/bin/env python3
"""diff-fn-sem.py — SEMANTIC instruction diff of ONE function range.

Usage: diff-fn-sem.py VENDOR.so VSTART VEND LOCAL.so LSTART LEND VGP LGP [--ctx N]

Normalizes both annotated disasm streams (opdis.py):
  - addresses stripped, branch targets -> function-relative idxN
  - stub/call annotations (_ZN..) kept as semantic content; =0x.. dropped
"""
import subprocess, re, sys, difflib

def load(lib, start, stop, gp):
    out = subprocess.run(['python3', 'np1501/scripts/opdis.py', lib,
                          hex(start), hex(stop), str(gp)],
                         capture_output=True, text=True).stdout
    insns = []
    for line in out.splitlines():
        m = re.match(r'^([0-9a-f]+):\s(.*)$', line)
        if not m:
            continue
        a, body = m.group(1), m.group(2)
        ann = ''
        if ';' in body:
            body, ann = body.split(';', 1)
            ann = ann.strip()
        insns.append((int(a, 16), body.strip(), ann))
    return insns

def normalize(insns):
    idx_of = {a: i for i, (a, b, n) in enumerate(insns)}
    norm = []
    for i, (a, body, ann) in enumerate(insns):
        def rel(m):
            t = int(m.group(1), 16)
            j = idx_of.get(t)
            return 'idx%d' % j if j is not None else m.group(1)
        body2 = re.sub(r'\s*<[^>]*>$', '', body)
        # fold gp-slot operand into its resolved symbol annotation (layout noise)
        ann2 = ann if ann.startswith('_') else ''
        if ann2:
            body2 = re.sub(r'(-?\d+)\(gp\)', ann2.split('@')[0], body2)
        body2 = re.sub(r'\b([0-9a-f]{5})\b(?=\s|$)', rel, body2)
        norm.append('%s | %s' % (body2, ann2))
    return norm

def main():
    a = sys.argv
    vs, v0, v1 = a[1], int(a[2], 16), int(a[3], 16)
    ls, l0, l1 = a[4], int(a[5], 16), int(a[6], 16)
    vg, lg = int(a[7], 0), int(a[8], 0)
    ctx = 2
    if '--ctx' in a:
        ctx = int(a[a.index('--ctx') + 1])
    V = normalize(load(vs, v0, v1, vg))
    L = normalize(load(ls, l0, l1, lg))
    print('== vendor %d insns, local %d insns' % (len(V), len(L)))
    sm = difflib.SequenceMatcher(None, V, L, autojunk=False)
    nh = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            continue
        nh += 1
        print('--- %s V[%d:%d] L[%d:%d]' % (tag, i1, i2, j1, j2))
        for k in range(max(0, i1 - ctx), i1):
            print('   V%-4d %s' % (k, V[k]))
        for k in range(i1, i2):
            print('  V>%-4d %s' % (k, V[k]))
        for k in range(j1, j2):
            print('  L>%-4d %s' % (k, L[k]))
        for k in range(i2, min(len(V), i2 + ctx)):
            print('   V%-4d %s' % (k, V[k]))
    print('== %d hunks' % nh)

if __name__ == '__main__':
    main()
