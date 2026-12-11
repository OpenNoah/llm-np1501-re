# @category NP1501-RE
# ghidra-dump-decomp.py — postScript for analyzeHeadless.
# Dumps decompiled C for functions whose (demangled) name matches a regex given
# as the script argument (default: QNP1000T|newMouseHandler). Output goes to
# the file given by the second argument (default: /tmp/ghidra-decomp.txt).
#
# Usage (headless):
#   analyzeHeadless <projdir> <proj> -import <lib> -postScript ghidra-dump-decomp.py <regex> <outfile>
import re
import sys
from ghidra.app.decompiler import DecompInterface
from ghidra.util.task import ConsoleTaskMonitor

args = getScriptArgs() if 'getScriptArgs' in dir() else []
pattern = args[0] if len(args) > 0 else r'QNP1000T|newMouseHandler'
outfile = args[1] if len(args) > 1 else '/tmp/ghidra-decomp.txt'

rx = re.compile(pattern)
dec = DecompInterface()
dec.openProgram(currentProgram)
monitor = ConsoleTaskMonitor()

fm = currentProgram.getFunctionManager()
it = fm.getFunctions(True)
hits = []
while it.hasNext():
    fn = it.next()
    name = fn.getName()
    # Ghidra may store mangled names; also check demangled via symbol
    dem = name
    syms = fn.getSymbols(True) if hasattr(fn, 'getSymbols') else []
    try:
        for s in syms:
            d = s.getDemangledName()
            if d:
                dem = d
                break
    except Exception:
        pass
    if rx.search(name) or rx.search(dem):
        hits.append((fn.getEntryPoint(), dem, fn))

hits.sort(key=lambda t: int(t[0]))
with open(outfile, 'w') as f:
    for addr, dem, fn in hits:
        f.write('\n/* ================= %s @ %s ================= */\n' % (dem, fn.getEntryPoint()))
        try:
            res = dec.decompileFunction(fn, 120, monitor)
            if res and res.decompileCompleted():
                f.write(res.getDecompiledFunction().getC())
            else:
                f.write(';; decompile failed: %s\n' % (res.getErrorMessage() if res else '?'))
        except Exception as e:
            f.write(';; exception: %s\n' % e)
        f.write('\n')
print('dumped %d functions to %s' % (len(hits), outfile))
