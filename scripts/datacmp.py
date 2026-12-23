#!/usr/bin/env python3
# datacmp.py VENDOR OURS: compares the initial contents of data objects, which no
# function comparison shows. Exported objects by name (pointers are resolved to
# symbols and strings), the rest of .data as a set of words. Numbers that look like
# addresses can be reported wrongly: check the raw bytes. READELF: mipsel-linux-readelf.
import subprocess,sys,struct,re
import os
RE=os.environ.get('READELF','mipsel-linux-readelf')
class B:
    def __init__(s,p):
        s.d=open(p,'rb').read(); o=lambda *a:subprocess.run([RE,'-W',*a,p],capture_output=True,text=True,errors='replace').stdout
        s.sec=[]
        for l in o('-S').splitlines():
            m=re.match(r'\s*\[\s*(\d+)\]\s+(\S+)\s+(\S+)\s+([0-9a-f]{8})\s+([0-9a-f]+)\s+([0-9a-f]+)',l)
            if m and int(m[4],16): s.sec.append((m[2],m[3],int(m[4],16),int(m[5],16),int(m[6],16)))
        s.sym={}; s.at={}
        for l in o('--dyn-syms').splitlines() or []:
            pass
        for l in o('-s','-D').splitlines()+o('-s').splitlines():
            f=l.split()
            if len(f)>=8 and f[0].endswith(':') and f[4] in('GLOBAL','WEAK') and f[6] not in('UND','ABS'):
                try: a=int(f[1],16); z=int(f[2],0)
                except ValueError: continue
                n=f[7].split('@')[0]
                if f[3]=='OBJECT': s.sym[n]=(a,z)
                s.at.setdefault(a,n)
        s.rel={}
        for l in o('-r').splitlines():
            f=l.split()
            if len(f)>=3 and re.match(r'^[0-9a-f]{8}$',f[0]) and f[2].startswith('R_MIPS'):
                s.rel[int(f[0],16)]=(f[2],f[4] if len(f)>4 else '')
    def find(s,a):
        for n,t,v,o,z in s.sec:
            if v<=a<v+z: return n,t,v,o,z
    def raw(s,a,z):
        x=s.find(a)
        if not x: return None
        if x[1]=='NOBITS': return b'\0'*z
        return s.d[x[3]+a-x[2]:x[3]+a-x[2]+z]
    def res(s,w,depth=0):
        x=s.find(w)
        if not x: return None
        if w in s.at: return '&'+s.at[w]
        if x[0].startswith('.rodata') or x[0] in('.data','.sdata'):
            r=s.raw(w,400); e=r.find(b'\0')
            if e<0: e=len(r)
            if x[0].startswith('.rodata'): return 'S'+r[:e].hex()
            return 'D'+r[:16].hex() if depth else 'D'
        return x[0]
    def val(s,a,z):
        r=s.raw(a,z)
        if r is None: return None
        out=[]
        for i in range(0,z&~3,4):
            w=struct.unpack('<I',r[i:i+4])[0]; p=s.rel.get(a+i)
            if p and p[1] and not re.match(r'^[0-9a-f]+$',p[1]) : out.append('R'+p[1].split('@')[0])
            else:
                q=s.res(w) if w>=0x1000 else None
                out.append(q if q else w)
        out.append(r[z&~3:]); return out
v=B(sys.argv[1]);o=B(sys.argv[2]);n=bad=0
for k in sorted(set(v.sym)&set(o.sym)):
    if k.startswith('_ZT') or k.startswith('_IO') or k in('__bss_start','_edata','_end'): continue
    (a,z),(b,y)=v.sym[k],o.sym[k]; n+=1
    if z!=y: bad+=1; print('  SIZE',k,z,y); continue
    p,q=v.val(a,z),o.val(b,z)
    if p!=q:
        d=[(i*4,x,w) for i,(x,w) in enumerate(zip(p or[],q or[])) if x!=w]
        bad+=1; print('  VAL ',k,'size',z,'words',len(d),str(d[0])[:170] if d else (p is None,q is None))
vo=[k for k in set(v.sym)-set(o.sym) if not k.startswith('_ZT')]
print('%s: %d objects, %d differ, vendor-only %d %s'%(sys.argv[2].split('/')[-1],n,bad,len(vo),' '.join(sorted(vo))[:200]))
# rest of .data (static objects): multiset of resolved words outside common exported objects
from collections import Counter
def rest(b,names):
    cov=set()
    for k in names:
        a,z=b.sym[k]; cov.update(range(a&~3,a+z,4))
    c=Counter()
    for n,t,a,off,z in b.sec:
        if n in('.data','.sdata'):
            for i,x in enumerate(b.val(a,z)[:-1]):
                if a+i*4 not in cov and x!=0: c[x]+=1
    return c
com=[k for k in set(v.sym)&set(o.sym) if v.sym[k][1]==o.sym[k][1] and not k.startswith('_ZT')]
x,y=rest(v,com),rest(o,com); p,q=x-y,y-x
if p or q: print('  STATIC vendor-only words %d ours-only %d V:%s O:%s'%(sum(p.values()),sum(q.values()),str(list(p.items())[:4])[:260],str(list(q.items())[:4])[:260]))
else: print('  static ok %d words'%sum(x.values()))
