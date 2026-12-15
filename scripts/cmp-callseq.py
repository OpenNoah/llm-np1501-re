#!/usr/bin/env python3
"""cmp-callseq.py VENDOR.so OURS.so [--all]

Compare the callee sequence of every function exported by both libraries (stripped-safe:
uses .dynsym). For each function, the sequence of calls is extracted from the disassembly:

  - indirect calls  `lw t9,N(gp); ... jalr t9`  -> the symbol behind GOT slot gp+N
    (MIPS global GOT entries map to .dynsym through DT_MIPS_GOTSYM / DT_MIPS_LOCAL_GOTNO;
    local slots are reported as "(local)");
  - direct calls    `jal ADDR`                  -> the defined symbol at ADDR, or jal:ADDR.

Functions whose call sequence differs are listed with a unified diff. This complements
cmp-dynfuncs.py, which compares opcodes/registers but not which function is called.
Needs the MIPS toolchain (readelf/objdump) on PATH or MIPS_PREFIX set (default mipsel-linux-).
"""
import difflib
import os
import re
import subprocess
import sys

PFX = os.environ.get('MIPS_PREFIX', 'mipsel-linux-')


def run(args):
    return subprocess.run(args, capture_output=True, text=True).stdout


def load(path):
    dyn = {}
    funcs = {}
    defs = {}
    for line in run([PFX + 'readelf', '-DWs', path]).splitlines():
        p = line.split()
        if not p or not p[0].rstrip(':').isdigit():
            continue
        if len(p) > 1 and p[1].endswith(':'):      # hashed layout: "Num Buc:" column
            p = [p[0]] + p[2:]
        if len(p) < 7:
            continue
        try:
            idx = int(p[0].rstrip(':'))
            value = int(p[1], 16)
            size = int(p[2])
        except ValueError:
            continue
        typ, ndx = p[3], p[6]
        name = p[7] if len(p) > 7 else ''
        dyn[idx] = name
        if ndx != 'UND' and name and typ == 'FUNC':
            funcs[name] = (value, size)
            defs[value] = name
    gotsym = locgot = None
    for line in run([PFX + 'readelf', '-d', path]).splitlines():
        if 'MIPS_GOTSYM' in line:
            gotsym = int(line.split()[-1], 16)
        if 'MIPS_LOCAL_GOTNO' in line:
            locgot = int(line.split(')')[-1].split()[0])
    got_addr = got_size = None
    for line in run([PFX + 'readelf', '-SW', path]).splitlines():
        if re.search(r'\]\s+\.got\s', line):
            p = line.split(']')[1].split()
            got_addr = int(p[2], 16)
            got_size = int(p[4], 16)
    got = {}
    for k in range(got_size // 4):
        va = got_addr + 4 * k
        if gotsym is not None and k >= locgot:
            got[va] = dyn.get(gotsym + (k - locgot), '?')
        else:
            got[va] = '(local)'
    # MIPS convention: _gp = .got + 0x7ff0
    gp = got_addr + 0x7ff0
    return dict(funcs=funcs, defs=defs, got=got, gp=gp)


def callseq(lib, value, size, path):
    out = run([PFX + 'objdump', '-d', '--no-show-raw-insn',
               '--start-address=0x%x' % value, '--stop-address=0x%x' % (value + size), path])
    res = []
    t9 = None
    for line in out.splitlines():
        m = re.match(r'^\s*([0-9a-f]+):\t(\S+)\s*(.*)$', line)
        if not m:
            continue
        op, rest = m.group(2), m.group(3)
        if op == 'lw':
            mm = re.match(r't9,(-?\d+)\(gp\)', rest)
            if mm:
                slot = lib['gp'] + int(mm.group(1))
                t9 = lib['got'].get(slot, 'GOT?%x' % slot)
            elif rest.startswith('t9'):
                t9 = None
        elif op == 'jalr' and rest.strip() == 't9':
            res.append(t9 if t9 else 'jalr?')
            t9 = None
        elif op == 'jal':
            tgt = int(rest.split()[0], 16)
            res.append(lib['defs'].get(tgt, 'jal:%x' % tgt))
    return res


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) != 2:
        print(__doc__)
        return 2
    vend, ours = args
    vl, ol = load(vend), load(ours)
    names = sorted(n for n in vl['funcs'] if n in ol['funcs'])
    same = 0
    bad = []
    for n in names:
        va, vs = vl['funcs'][n]
        oa, osz = ol['funcs'][n]
        a = callseq(vl, va, vs, vend)
        b = callseq(ol, oa, osz, ours)
        if a == b:
            same += 1
        else:
            bad.append((n, a, b))
    print('callee sequence: common=%d identical=%d differing=%d' % (len(names), same, len(bad)))
    for n, a, b in bad:
        print('== %s' % n)
        for l in difflib.unified_diff(a, b, 'vendor', 'ours', lineterm='', n=1):
            print('   ' + l)
    return 0


if __name__ == '__main__':
    sys.exit(main())
