#!/usr/bin/env python3
"""ghidra-fixstr.py IN OUT: clean Ghidra decompiler output for engspirit.
Ghidra takes the GOT page pointer (lw v0,-32688(gp)) for a string, so literals
show as PTR_s_..._007229f0 + off; this puts the GBK literal back, and shortens
(*(code *)PTR_name_addr)(...) calls to name(...)."""
import os
import sys,re,struct
B=os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../fullrootfs/mnt/ProgFS/QtPalmtop/bin/engspirit')
d=open(B,'rb').read()
import subprocess
secs=[]
for l in subprocess.run(['readelf','-W','-S',B],capture_output=True,text=True).stdout.splitlines():
    m=re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)',l)
    if m: secs.append((m.group(1),m.group(2),int(m.group(3),16),int(m.group(4),16),int(m.group(5),16)))
def cstr(va):
    for n,t,a,o,s in secs:
        if t!='NOBITS' and a and a<=va<a+s and n in('.rodata','.data','.data.rel.ro'):
            b=d[o+va-a:o+va-a+400].split(b'\0')[0]
            try: t2=b.decode('gbk')
            except Exception: t2=b.decode('latin-1')
            return '"'+t2.replace('\\','\\\\').replace('"','\\"').replace('\n','\\n').replace('\t','\\t').replace('\r','\\r')+'"'
    return None
def page(ptr):
    # value stored at GOT slot address ptr
    for n,t,a,o,s in secs:
        if n=='.got' and a<=ptr<a+s: return struct.unpack('<I',d[o+ptr-a:o+ptr-a+4])[0]
s=open(sys.argv[1],encoding='utf-8',errors='replace').read()
def rep(m):
    base=page(int(m.group(1),16)); off=int(m.group(3),16)*(-1 if m.group(2) else 1) if m.group(3) else 0
    if base is None: return m.group(0)
    v=base+off; c=cstr(v)
    return c if c is not None else hex(v)
s=re.sub(r'PTR_\w*?_(00[0-9a-f]{6})(?:\s*\+\s*(-)?0x([0-9a-f]+))?(?=[\s,);])',lambda m: rep(m) if re.search(r'PTR_s_|PTR_DAT_|PTR_LAB_',m.group(0)) else m.group(0),s)
s=re.sub(r'\(\*\(code \*\)PTR_(\w+?)_00[0-9a-f]{6}\)',r'\1',s)
s=re.sub(r'\*PTR_(\w+?)_00[0-9a-f]{6}\b',r'\1',s)
s=re.sub(r'PTR_(\w+?)_00[0-9a-f]{6}\b',r'&\1',s)
open(sys.argv[2],'w').write(s)
