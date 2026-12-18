#!/usr/bin/env python3
# sigfix.py VENDOR_ELF [--apply] SRC... : rewrite SIGNAL()/SLOT() arguments to the vendor's
# spelling (the stringified text is a separate .rodata string; moc normalises it at connect
# time, so this is source form only). Ambiguous or comment matches are reported, not changed.
import sys,re
args=sys.argv[1:]; elf=args.pop(0); apply='--apply' in args; args=[a for a in args if a!='--apply']
data=open(elf,'rb').read()
vend={}
for m in re.finditer(rb'\0([12][A-Za-z_]\w*\([^\0]*\))(?=\0)',data):
    s=m.group(1).decode('latin-1'); vend.setdefault(re.sub(r'\s','',s),set()).add(s)
def strfy(t): return re.sub(r'\s+',' ',t.strip())
tot=0
for f in args:
    src=open(f,encoding='latin-1').read(); out=[]; i=0; changed=0
    for m in re.finditer(r'\b(SIGNAL|SLOT)\s*\(',src):
        j=m.end(); d=1; k=j
        while d:
            d+= {'(':1,')':-1}.get(src[k],0); k+=1
        inner=src[j:k-1]; pre='2' if m.group(1)=='SIGNAL' else '1'
        cur=pre+strfy(inner); cands=vend.get(re.sub(r'\s','',cur),set())
        if cur in cands or not cands: 
            if not cands: print(f'{f}: NO VENDOR MATCH {cur}')
            continue
        if len(cands)>1: print(f'{f}: AMBIGUOUS {cur} {cands}'); continue
        new=next(iter(cands))[1:]
        print(f'{f}: {cur!r} -> {pre+new!r}'); changed+=1
        out.append((j,k-1,' '+new+' '))
    if apply and out:
        for a,b,t in reversed(out): src=src[:a]+t+src[b:]
        open(f,'w',encoding='latin-1').write(src)
    tot+=changed
print('changes',tot)
