#!/usr/bin/env python3
"""rawimm.py VENDOR OURS SYM... — compare the immediates of two builds.

fdiff.sh / refdiff.sh -m mask any immediate that looks like a rodata
address (the `IMM ; = '...'` lines). With a GOT page base near the data,
small layout constants such as 141 or 5 can be masked too, so a function
can pass as IDENTICAL with a wrong constant. This script keeps the
immediates of addiu/li/slti/sltiu/andi/ori/xori/lui raw. Only real
string references (offset < -0x400 or > 0x2000 with a string annotation)
become STR:<text>, and other far offsets become ADDR.

Output per symbol: the paired substitutions (same opcode, different
immediate, inside one replaced block) and their count. With -a, every
added or removed immediate line is shown, which includes scheduling
noise.

Needs mipsdis.py next to this script and the toolchain objdump on PATH.
"""
import difflib
import os
import re
import subprocess
import sys

MIPSDIS = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mipsdis.py')
OPS = ('addiu', 'li', 'slti', 'sltiu', 'andi', 'ori', 'xori', 'lui')


def norm(elf, sym):
    out = subprocess.run(['python3', MIPSDIS, elf, sym], capture_output=True,
                         text=True).stdout.splitlines()[3:]
    res = []
    for line in out:
        m = re.match(r'\s*[0-9a-f]+:\s+(\S+)\s+([^;]*?)\s*(;.*)?$', line)
        if not m:
            continue
        op, args, c = m.group(1), m.group(2), m.group(3) or ''
        if op not in OPS:
            continue
        if '(gp)' in args or args.endswith('sp') or ',sp,' in args:
            continue
        if op == 'addiu':
            imm = int(args.split(',')[-1], 0)
            sm = re.search(r"= 0x[0-9a-f]+ '(.*)'", c)
            far = imm < -0x400 or imm > 0x2000
            if sm and far:
                args = re.sub(r',[-0-9]+$', ',STR:' + sm.group(1), args)
            elif far:
                args = re.sub(r',[-0-9]+$', ',ADDR', args)
        if op in ('li', 'lui'):
            args = re.sub(r'^[a-z0-9]+,', '', args)
        else:
            args = re.sub(r'^[a-z0-9]+,[a-z0-9]+,', '', args)
        res.append(op + ' ' + args)
    return res


def isnum(x):
    try:
        int(x.split(' ', 1)[1], 0)
        return True
    except (ValueError, IndexError):
        return False


def main():
    argv = sys.argv[1:]
    show_all = False
    if argv and argv[0] == '-a':
        show_all, argv = True, argv[1:]
    if len(argv) < 3:
        sys.exit(__doc__)
    vendor, ours, syms = argv[0], argv[1], argv[2:]
    for sym in syms:
        a, b = norm(vendor, sym), norm(ours, sym)
        if show_all:
            d = [x for x in difflib.unified_diff(a, b, lineterm='', n=0)
                 if x[:1] in '+-' and x[:3] not in ('+++', '---')]
            print('%s %d' % (sym, len(d)))
            for x in d:
                print('   ', x)
            continue
        hits = []
        sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag != 'replace':
                continue
            A, B = a[i1:i2], b[j1:j2]
            for x in A:
                if not isnum(x) or x in B:
                    continue
                op = x.split(' ')[0]
                cands = [y for y in B if isnum(y) and y.split(' ')[0] == op]
                if cands:
                    hits.append('%s -> %s' % (x, '/'.join(cands)))
        print('%s %d%s' % (sym, len(hits), (' :: ' + ' ; '.join(hits)) if hits else ''))


if __name__ == '__main__':
    main()
