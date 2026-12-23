#!/usr/bin/env python3
"""ncmp.py vendor.so ours.so [prefix...]: compare functions word by word, using OUR symbol size
(gcc 3.3.1 objects have no usable .size in the vendor's file). gp set-up constants are ignored,
GOT loads are resolved to symbol / address, local addresses (GOT page + lo) are paired
and checked: same bytes there (rodata) or one constant shift per section+object."""
import sys,struct,subprocess,re,collections
def run(*a): return subprocess.run(['/usr/bin/'+a[0],*a[1:]],capture_output=True,text=True,errors='replace').stdout
class E:
    def __init__(s,p):
        s.b=open(p,'rb').read(); s.sec=[]
        for l in run('readelf','-SW',p).splitlines():
            m=re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)',l)
            if m and int(m[3],16): s.sec.append((m[1],m[2],int(m[3],16),int(m[4],16),int(m[5],16)))
        s.sym={};s.dyn=[]
        for l in run('readelf','-W','--dyn-syms',p).splitlines():
            f=l.split()
            if len(f)>=7 and f[0][:-1].isdigit():
                n=f[7].split('@')[0] if len(f)>7 else ''
                s.dyn.append((n,int(f[1],16),int(f[2],0),f[6],f[3]))
                if n and f[6]!='UND': s.sym[n]=(int(f[1],16),int(f[2],0),f[3])
        d=run('readelf','-dW',p); g=lambda t:int(re.search(r'\('+t+r'\)\s+(\S+)',d)[1],0)
        s.got,s.lg,s.gs=g('PLTGOT'),g('MIPS_LOCAL_GOTNO'),g('MIPS_GOTSYM'); s.gp=s.got+0x7ff0
    def at(s,a,n=4):
        for nm,ty,ad,off,sz in s.sec:
            if ad<=a<ad+sz and ty!='NOBITS': return s.b[off+a-ad:off+a-ad+n]
        return b''
    def w(s,a): x=s.at(a); return struct.unpack('<I',x)[0] if len(x)==4 else None
    def secn(s,a):
        for nm,ty,ad,off,sz in s.sec:
            if ad<=a<ad+sz: return nm
        return '?'
    def slot(s,off):
        i=(s.gp+off-s.got)//4
        if i<s.lg: return ('L',s.w(s.got+i*4))
        j=s.gs+i-s.lg
        return ('G',s.dyn[j][0]) if j<len(s.dyn) else ('?',i)
V,O=E(sys.argv[1]),E(sys.argv[2]); pre=tuple(sys.argv[3:]) or ('',)
sx=lambda x:x-0x10000 if x&0x8000 else x
pairs=collections.defaultdict(set); res={}
def cmpf(n):
    va,oa,sz=V.sym[n][0],O.sym[n][0],O.sym[n][1]; bad=0; pv={};po={}
    for i in range(0,sz,4):
        a,b=V.w(va+i),O.w(oa+i)
        if a is None or b is None: bad+=1; continue
        op=b>>26; rs=b>>21&31; rt=b>>16&31
        if a>>16!=b>>16 : 
            bad+=1; continue
        if i==0 and b>>16==0x3c1c or i==4 and b>>16==0x279c: continue
        if op==0x23 and rs==28:
            x,y=V.slot(sx(a&0xffff)),O.slot(sx(b&0xffff))
            if x[0]!=y[0] or (x[0]=='G' and x!=y): bad+=1
            if x[0]=='L': pv[rt],po[rt]=x[1],y[1]
            else: pv.pop(rt,0);po.pop(rt,0)
            continue
        if isinstance(po.get(rs),int) and isinstance(pv.get(rs),int) and op in (9,0x20,0x21,0x23,0x24,0x25,0x28,0x29,0x2b,0x31,0x39):
            pairs[n].add((pv[rs]+sx(a&0xffff),po[rs]+sx(b&0xffff)))
            if op==9 or op in (0x20,0x21,0x23,0x24,0x25): 
                if rt!=rs or op!=9: pv.pop(rt,0);po.pop(rt,0)
                elif rt==rs: pv.pop(rt,0);po.pop(rt,0)
            continue
        if a!=b: bad+=1
        if op==0 and b&63 in (0x21,0x25) and (rs in po or rt in po):   # addu/move of a page
            s=rs if rs in po else rt; pv[b>>11&31],po[b>>11&31]=pv[s],po[s]
    return bad
for n in sorted(set(V.sym)&set(O.sym)):
    if n.startswith(pre) and V.sym[n][2]=='FUNC' and O.sym[n][1]: res[n]=cmpf(n)
sh=collections.defaultdict(collections.Counter)
badp=[]
for n,ps in pairs.items():
    for a,b in ps:
        sa,sb=V.secn(a),O.secn(b)
        if sa!=sb: badp.append((n,hex(a),sa,hex(b),sb)); continue
        if sa in('.rodata',):
            x,y=V.at(a,24),O.at(b,24); z=x.split(b'\0')[0]
            if not(x==y or (z and z==y.split(b'\0')[0])): badp.append((n,hex(a),sa,x[:16],y[:16]))
        elif sa=='.text':
            q=[k for k,v in V.sym.items() if v[0]==a]; r=[k for k,v in O.sym.items() if v[0]==b]
            if q!=r: badp.append((n,hex(a),q,r))
            elif not q: sh['.text local'][(a-V.sym[n][0])-(b-O.sym[n][0])]+=1
        else: sh[sa][a-b]+=1
ok=sum(v==0 for v in res.values()); print(f"{ok}/{len(res)} identical, words differing {sum(res.values())}")
for n,v in sorted(res.items(),key=lambda x:-x[1]):
    if v: print(v,n,O.sym[n][1]//4)
print('local address pairs',sum(map(len,pairs.values())),'bad',len(badp))
for x in badp[:40]: print(' ',*x)
for k,v in sh.items(): print(k,dict(v))
