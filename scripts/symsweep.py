#!/usr/bin/env python3
"""symsweep.py VENDOR OURS [OUT]: strict fdiff (FD_STRICT=1 FD_DATA=1) of every FUNC
symbol in the vendor's .symtab (exported, weak and local) against ours, for unstripped
vendor libraries (the NP1501 plugins). Symbols are paired by name and by their
occurrence index in address order (a local name such as
__static_initialization_and_destruction_0 occurs once per unit); each pair is diffed
by address range (fdiff.sh FD_ADDR1/FD_ADDR2). The crt start-up functions are skipped.
Prints "<difflines|MISSING|EXTRA> <vsize> <osize> <name>" lines (to OUT if given) and
a summary."""
import subprocess, sys, os
from concurrent.futures import ThreadPoolExecutor

SKIP = {'_init', '_fini', 'call_gmon_start', '__do_global_dtors_aux', 'frame_dummy',
        '__do_global_ctors_aux'}
FDIFF = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'fdiff.sh')

def funcs(elf):
    out = subprocess.run(['readelf', '-W', '-s', elf], capture_output=True, text=True).stdout
    seen, res = set(), []
    sec = None
    for l in out.splitlines():
        if l.startswith("Symbol table '.symtab'"): sec = 'symtab'; continue
        if l.startswith("Symbol table"): sec = None; continue
        p = l.split()
        if sec != 'symtab' or len(p) < 8 or p[3] != 'FUNC' or p[6] == 'UND': continue
        a, sz, n = int(p[1], 16), int(p[2], 0), p[7]
        if n in SKIP or sz == 0 or (a, n) in seen: continue
        seen.add((a, n)); res.append((a, sz, n))
    res.sort()
    idx, keyed = {}, {}
    for a, sz, n in res:
        k = idx.get(n, 0); idx[n] = k + 1
        keyed[(n, k)] = (a, sz)
    return keyed

def main():
    v, o = sys.argv[1], sys.argv[2]
    out = open(sys.argv[3], 'w') if len(sys.argv) > 3 else sys.stdout
    fv, fo = funcs(v), funcs(o)
    def one(key):
        n, k = key
        if key not in fo: return ('MISSING', fv[key][1], 0, n)
        (va, vs), (oa, os_) = fv[key], fo[key]
        env = dict(os.environ, FD_STRICT='1', FD_DATA='1',
                   FD_ADDR1='%#x %#x' % (va, va + vs), FD_ADDR2='%#x %#x' % (oa, oa + os_))
        r = subprocess.run(['bash', FDIFF, v, o, n], capture_output=True, text=True, env=env)
        nd = sum(1 for l in r.stdout.splitlines() if l[:1] in '<>')
        return (str(nd) if r.returncode else '0', vs, os_, n)
    with ThreadPoolExecutor(8) as ex:
        rows = list(ex.map(one, sorted(fv, key=lambda k: fv[k][0])))
    rows += [('EXTRA', 0, fo[k][1], k[0]) for k in sorted(fo, key=lambda k: fo[k][0]) if k not in fv]
    for r in rows: print('%s %#x %#x %s' % r, file=out)
    same = sum(1 for r in rows if r[0] == '0')
    print('identical %d / %d vendor functions; missing %d; extra %d; differ %d' % (
        same, len(fv), sum(r[0] == 'MISSING' for r in rows), sum(r[0] == 'EXTRA' for r in rows),
        sum(r[0] not in ('0', 'MISSING', 'EXTRA') for r in rows)), file=sys.stderr)

main()
