#!/usr/bin/env python3
"""vtslots.py CLASS...: byte offset -> method of each class's vtable.
ELF=<file> selects the binary (default: qt-2.3.10/lib/libqte.so.2 of this tree);
entries are named by relocation (imports) or by the symbol at the address."""
import sys,subprocess,re,struct
import os
H=os.path.abspath(os.path.join(os.path.dirname(__file__),'../../..'))
L=os.environ.get('ELF',os.path.join(H,'qt-2.3.10/lib/libqte.so.2'))
import os; L=os.path.realpath(L)
d=open(L,'rb').read()
syms={}
for l in subprocess.run(['readelf','-W','--dyn-syms',L],capture_output=True,text=True).stdout.splitlines():
    p=l.split()
    if len(p)>=8 and p[0][:-1].isdigit(): syms[int(p[0][:-1])]=(int(p[1],16),int(p[2],0),p[7])
byaddr={}
for i,(a,s,n) in syms.items():
    if a and s: byaddr.setdefault(a,n)
rel={}
for l in subprocess.run(['readelf','-W','-r',L],capture_output=True,text=True).stdout.splitlines():
    p=l.split()
    if len(p)>=5 and re.fullmatch(r'[0-9a-f]{8}',p[0]): rel[int(p[0],16)]=p[4]
secs=[]
for l in subprocess.run(['readelf','-W','-S',L],capture_output=True,text=True).stdout.splitlines():
    m=re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)',l)
    if m: secs.append((int(m.group(3),16),int(m.group(4),16),int(m.group(5),16)))
def word(va):
    for a,o,s in secs:
        if a and a<=va<a+s: return struct.unpack('<I',d[o+va-a:o+va-a+4])[0]
for cls in sys.argv[1:]:
    vt='_ZTV%d%s'%(len(cls),cls)
    e=[v for v in syms.values() if v[2]==vt]
    if not e: print('no',vt); continue
    a,s,_=e[0]
    names=[]
    for off in range(0,s,4):
        n=rel.get(a+off) or byaddr.get(word(a+off) or 0,'%#x'%(word(a+off) or 0))
        names.append(n)
    dem=subprocess.run(['c++filt'],input='\n'.join(names),capture_output=True,text=True).stdout.split('\n')
    print('==',cls)
    for k,n in enumerate(dem[:len(names)]): print('%#5x %s'%(k*4-8,n))
