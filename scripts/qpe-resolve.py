#!/usr/bin/env python3
"""Resolve calls/data-refs in a stripped MIPS qpe-family executable.

Usage: qpe-resolve.py <bin> <start-addr> <end-addr> [gp]

For each `lw t9,off(gp)` (call) and `lw v0/v1/a1,off(gp)` (data ref) in the
range, reads the .got slot value and resolves it to:
  - a .MIPS.stubs entry -> dynsym symbol (import)
  - a dynsym address    -> that symbol (exported fn)
  - else                -> nearest-preceding dynsym symbol + offset (best guess)
gp: if omitted, derived from the function prologue (lui/addiu/addu gp,gp,t9;
    t9 = own start addr) — same model as libqpe.
"""
import sys, struct, subprocess, re, bisect

O = '/home/zhiyb/noah-re/mipseltools-gcc412-lnx26/bin/mipsel-linux-'

def sections(f):
    out = subprocess.run([O+'objdump','-h',f],capture_output=True,text=True).stdout
    secs = {}
    for line in out.splitlines():
        # Idx Name Size VMA LMA File_off Algn
        m = re.match(r'\s*\d+\s+(\.\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', line)
        if m:
            secs[m.group(1)] = (int(m.group(3),16), int(m.group(5),16), int(m.group(2),16))  # VMA, fileoff, size
    return secs

def dynsym(f):
    """addr -> name for T/W/V/etc, sorted."""
    addrs, names = [], []
    for line in subprocess.run([O+'nm','-D','-n',f],capture_output=True,text=True).stdout.splitlines():
        p = line.split()
        if len(p)==3 and p[1] in 'TWWiIvVbBdDsSrc':
            addrs.append(int(p[0],16)); names.append(p[2])
    return addrs, names

def main():
    f, lo, hi = sys.argv[1], int(sys.argv[2],0), int(sys.argv[3],0)
    d = open(f,'rb').read()
    secs = sections(f)
    syms_addrs, syms_names = dynsym(f)
    # .got va->fileoff
    gotva, gotfo, gotsize = secs['.got']
    # .MIPS.stubs range
    stubva, stubfo, stubsize = secs.get('.MIPS.stubs',(0,0,0))
    # relocations: got_va -> symname (R_MIPS_JUMP_SLOT etc)
    relmap = {}
    # parse .rel.dyn / .rel.plt via objdump -R
    for line in subprocess.run([O+'objdump','-R',f],capture_output=True,text=True).stdout.splitlines():
        m = re.match(r'([0-9a-f]+)\s+\S+\s+(\S+)', line)
        if m:
            relmap[int(m.group(1),16)] = m.group(2)
    # dynsym idx -> name: parse .dynsym (16-byte Elf32_Sym) + .dynstr directly
    dynsym_va, dynsym_fo, dynsym_size = secs['.dynsym']
    dynstr_va, dynstr_fo, _ = secs['.dynstr']
    dynidx = {}
    for i in range(dynsym_size // 16):
        eo = dynsym_fo + i*16
        st_name = struct.unpack_from('<I', d, eo)[0]
        so = dynstr_fo + st_name
        try:
            end = d.index(b'\0', so)
            dynidx[i] = d[so:end].decode('latin1')
        except ValueError:
            dynidx[i] = '?'
    # gp
    if len(sys.argv) > 4:
        gp = int(sys.argv[4],0)
    else:
        pro = subprocess.run([O+'objdump','-d','--start-address=%#x'%lo,'--stop-address=%#x'%(lo+16),f],capture_output=True,text=True).stdout
        # parse lui gp,imm (op 0x0f, rt=gp=28) then addiu gp,gp,imm (op 0x09, rs=rt=28)
        lui_imm = addiu_imm = None
        for line in pro.splitlines():
            m = re.match(r'\s*([0-9a-f]+):\s+([0-9a-f]+)\s+', line)
            if not m: continue
            w = int(m.group(2),16)
            if (w>>26)==0x0f and ((w>>16)&0x1f)==28 and lui_imm is None:
                lui_imm = w & 0xffff
            elif (w>>26)==0x09 and ((w>>21)&0x1f)==28 and ((w>>16)&0x1f)==28 and addiu_imm is None:
                v = w & 0xffff
                if v>=0x8000: v-=0x10000
                addiu_imm = v
        gp = (lui_imm<<16) + addiu_imm + lo
    def got_read(slot):
        if not (gotva <= slot < gotva+ (secs['.got'][0] and 0 or 0)): pass
        off = slot - gotva + gotfo
        if 0 <= off < len(d)-4:
            return struct.unpack_from('<I', d, off)[0]
        return None
    def resolve_val(v):
        if v is None: return '?'
        if v in relmap: return relmap[v]
        if stubva <= v < stubva+stubsize:
            # stub: li t8,idx at +12
            w = struct.unpack_from('<I', d, v - stubva + stubfo + 12)[0] if (v-stubva+stubfo)+16<=len(d) else 0
            idx = w & 0xffff
            return dynidx.get(idx, f'stub{idx}')
        # exported?
        i = bisect.bisect_left(syms_addrs, v)
        if i < len(syms_addrs) and syms_addrs[i]==v: return syms_names[i]
        # nearest preceding
        j = bisect.bisect_right(syms_addrs, v)-1
        if j>=0: return f'{syms_names[j]}+{v-syms_addrs[j]:#x}(local?)'
        return hex(v)
    out = subprocess.run([O+'objdump','-d','--start-address=%#x'%lo,'--stop-address=%#x'%hi,f],capture_output=True,text=True).stdout
    print(f'# gp={gp:#x}  range {lo:#x}-{hi:#x}')
    for line in out.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s+([0-9a-f]+)\s+(.*)', line)
        if not m: continue
        w = int(m.group(2),16); txt=m.group(3); a=''
        if (w>>26)==0x23:  # lw
            rs=(w>>21)&0x1f
            if rs==28:  # base = gp
                imm=w&0xffff
                if imm>=0x8000: imm-=0x10000
                slot=gp+imm
                v=got_read(slot)
                rt=(w>>16)&0x1f
                rn={25:'t9',2:'v0',3:'v1',4:'a0',5:'a1',6:'a2',7:'a3',15:'t7',8:'t0',9:'t1'}.get(rt,f'r{rt}')
                a=f'  ; {rn}<-[{slot:#x}]={resolve_val(v)}'
        print(f'{m.group(1)}: {txt}{a}')

if __name__=='__main__':
    main()
