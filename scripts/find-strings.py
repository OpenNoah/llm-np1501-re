#!/usr/bin/env python3
"""find-strings.py — locate byte patterns in a file and map offsets to ELF sections.

Usage: find-strings.py FILE PAT [PAT...]
Prints file offsets + containing section for each hit. Used to trace where
e.g. "crtstuff.c"/"atexit.c"/"/dev/jz_ts" strings live in vendor binaries
(.strtab => FILE symbols; .debug_* => DWARF; .rodata => string literals).
"""
import re, subprocess, sys

f, pats = sys.argv[1], sys.argv[2:]
data = open(f, 'rb').read()

out = subprocess.run(['readelf', '-S', '-W', f], capture_output=True, text=True).stdout
secs = []
for line in out.splitlines():
    m = re.match(r'\s*\[\s*(\d+)\]\s+(\S+)\s+\S+\s+\S+\s+([0-9a-f]+)\s+([0-9a-f]+)', line)
    if m:
        secs.append((m.group(2), int(m.group(3), 16), int(m.group(4), 16)))

def section_of(off):
    for name, o, s in secs:
        if o <= off < o + s and s:
            return name
    return "?"

for pat in pats:
    pb = pat.encode() if isinstance(pat, str) else pat
    hits = [m.start() for m in re.finditer(re.escape(pb), data)]
    print(f"{pat!r}: {len(hits)} hit(s)")
    for h in hits[:10]:
        print(f"  off {h:#x} -> section {section_of(h)}")
