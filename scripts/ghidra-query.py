#!/usr/bin/env python3
"""ghidra-query.py — query the already-analyzed np1501 vendor binaries via pyghidra 3.x.

Reuses the headless-analyzed Ghidra project (np1501/ghidra-work). All program work
happens inside the walk_programs callback (pyghidra closes programs afterwards).

Modes:
  prog                                         list programs in the project
  decomp <regex> <outfile> [progsub]           decompile functions matching regex
  xrefs <outfile> <sym> [<sym> ...] [progsub]  decompile functions referencing syms
"""
import sys, os, re

HERE = os.path.dirname(os.path.abspath(__file__))
NP = os.path.dirname(HERE)
PROJDIR = os.path.join(NP, 'ghidra-work')
PROJNAME = 'np1501'
GHIDRA_INSTALL = '/opt/ghidra_12.2_PUBLIC'

mode = sys.argv[1]
args = sys.argv[2:]

if mode == 'prog':
    progsub = None
elif mode == 'decomp':
    rx_s, outf = args[0], args[1]
    progsub = args[2] if len(args) > 2 else None
    rx = re.compile(rx_s)
elif mode == 'xrefs':
    outf = args[0]
    rest = args[1:]
    # trailing non-symbol arg may be progsub; symbols are everything else
    syms = rest
    progsub = None
else:
    sys.exit('unknown mode')

import pyghidra
pyghidra.start(install_dir=GHIDRA_INSTALL)
from ghidra.app.decompiler import DecompInterface
from ghidra.util.task import ConsoleTaskMonitor

project = pyghidra.open_project(PROJDIR, PROJNAME)
names_seen = []
state = {'n': 0}

def handle(prog):
    global rx, syms, outf
    fm = prog.getFunctionManager()
    dec = DecompInterface()
    dec.openProgram(prog)
    monitor = ConsoleTaskMonitor()

    def decompile(fn, out):
        res = dec.decompileFunction(fn, 300, monitor)
        out.write('\n/* ==== %s @ %s ==== */\n' % (fn.getName(True), fn.getEntryPoint()))
        if res and res.decompileCompleted():
            out.write(res.getDecompiledFunction().getC())
        else:
            out.write(';; DECOMPILE FAILED\n')

    if mode == 'decomp':
        with open(outf, 'w') as out:
            it = fm.getFunctions(True)
            while it.hasNext():
                fn = it.next()
                nm = [fn.getName(True)]
                try:
                    for s in fn.getSymbols(True):
                        d = s.getDemangledName()
                        if d:
                            nm.append(d)
                except Exception:
                    pass
                if any(rx.search(x) for x in nm):
                    decompile(fn, out)
                    state['n'] += 1
        dec.dispose()
    elif mode == 'xrefs':
        st = prog.getSymbolTable()
        rm = prog.getReferenceManager()
        with open(outf, 'w') as out:
            for symname in syms:
                out.write('\n############ SYMBOL %s ############\n' % symname)
                hits = []
                alit = st.getAllSymbols(True)
                while alit.hasNext():
                    s = alit.next()
                    if s.getName() == symname:
                        hits.append(s)
                for s in hits:
                    addr = s.getAddress()
                    out.write('\n=== ref(s) to %s @ %s ===\n' % (symname, addr))
                    refs = rm.getReferencesTo(addr)
                    seen = set()
                    while refs.hasNext() and len(seen) <= 12:
                        ref = refs.next()
                        fn = fm.getFunctionContaining(ref.getFromAddress())
                        if fn is None:
                            continue
                        key = (str(fn.getEntryPoint()), str(ref.getFromAddress()))
                        if key in seen:
                            continue
                        seen.add(key)
                        out.write('--- from %s in %s:\n' % (ref.getFromAddress(), fn.getName(True)))
                        decompile(fn, out)
        dec.dispose()

def cb(df, prog):
    names_seen.append(df.getName())
    if progsub is None or progsub in df.getName():
        handle(prog)

pyghidra.walk_programs(project, cb)

if mode == 'prog':
    for n in names_seen:
        print(n)
elif mode == 'decomp':
    print('decompiled', state['n'], 'functions ->', outf)
else:
    print('xref dump ->', outf)
print('DONE')
