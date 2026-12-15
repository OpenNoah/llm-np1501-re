#!/usr/bin/env python3
"""cmp-dynfuncs.py VENDOR.so OURS.so [--disasm]

Compare exported FUNC symbols of two shared objects (stripped-safe: uses .dynsym).
For each name present in both with equal size, compare the code bytes; with --disasm,
compare objdump instruction text after masking gp/absolute immediates, which absorbs
GOT/layout offsets. Prints identical / differing counts and the first differing names.
Needs the MIPS toolchain objdump/readelf (MIPS_PREFIX env, default mipsel-linux-).
"""
import os, re, struct, subprocess, sys

PREFIX = os.environ.get('MIPS_PREFIX', 'mipsel-linux-')

def dynfuncs(path):
    out = subprocess.run([PREFIX + 'readelf', '-DWs', path], capture_output=True, text=True).stdout
    funcs = {}
    for line in out.splitlines():
        f = line.split()
        # Columns: Num[:] [Buc:] Value Size Type Bind Vis Ndx Name. Find the FUNC token so
        # both the Buc and no-Buc layouts parse.
        if 'FUNC' not in f:
            continue
        i = f.index('FUNC')
        if len(f) < i + 4 or f[i + 3] == 'UND':
            continue
        name = f[i + 4].split('@')[0] if len(f) > i + 4 else None
        if not name:
            continue
        value = int(f[i - 2], 16)
        size = int(f[i - 1])
        funcs[name] = (value, size)
    return funcs

def load_text(path):
    # Map vaddr -> file offset via PT_LOAD program headers (code is read by vaddr).
    data = open(path, 'rb').read()
    phoff = struct.unpack_from('<I', data, 0x1c)[0]
    phnum = struct.unpack_from('<H', data, 0x2c)[0]
    loads = []
    for i in range(phnum):
        p_type, p_offset, p_vaddr, _, p_filesz = struct.unpack_from('<IIIII', data, phoff + i * 32)
        if p_type == 1:
            loads.append((p_vaddr, p_offset, p_filesz))
    return data, loads

def code_bytes(blob, va, size):
    data, loads = blob
    for vaddr, off, filesz in loads:
        if vaddr <= va and va + size <= vaddr + filesz:
            o = off + (va - vaddr)
            return data[o:o + size]
    return None

def disasm_norm(path, va, size):
    out = subprocess.run([PREFIX + 'objdump', '-d', '--no-show-raw-insn',
                          '--start-address=0x%x' % va, '--stop-address=0x%x' % (va + size), path],
                         capture_output=True, text=True).stdout
    ins = []
    for line in out.splitlines():
        m = re.match(r'^\s*([0-9a-f]+):\t(.*)$', line)
        if not m:
            continue
        txt = m.group(2)
        txt = re.sub(r'<[^>]*>', '', txt)
        # GP-relative slots depend on GOT layout: mask them. Other immediates are kept,
        # so a different vtable or string offset still shows up.
        txt = re.sub(r'-?(0x[0-9a-f]+|[0-9]+)\(gp\)', 'GP(x)', txt)
        txt = re.sub(r'addiu\tgp,gp,-?[0-9]+', 'addiu gp,gp,GPADJ', txt)
        txt = re.sub(r'lui gp,0x[0-9a-f]+', 'lui gp,GPHI', txt)
        txt = re.sub(r'\bgp,0x[0-9a-f]+', 'gp,GPHI', txt)
        if SHAPE:
            # Opcode and register shape only: every immediate and address is masked.
            # Branch/jump targets are absolute addresses (hex, no 0x): mask them too.
            txt = re.sub(r'\b[0-9a-f]{4,}\b', 'T', txt)
            txt = re.sub(r'(?<![a-z0-9_])-?(0x[0-9a-f]+|[0-9]+)(?![a-z0-9_])', 'N', txt)
        ins.append(re.sub(r'\s+', ' ', txt.strip()))
    return ins

SHAPE = False

def main():
    global SHAPE
    v, o = sys.argv[1], sys.argv[2]
    SHAPE = '--shape' in sys.argv
    use_disasm = '--disasm' in sys.argv or SHAPE
    fv, fo = dynfuncs(v), dynfuncs(o)
    bv, bo = load_text(v), load_text(o)
    common = sorted(set(fv) & set(fo))
    same = diff = size_diff = 0
    diffs = []
    for name in common:
        va, sv = fv[name]
        vo, so = fo[name]
        if sv != so:
            size_diff += 1
            diffs.append((name, 'size %d/%d' % (sv, so)))
            continue
        if use_disasm:
            ok = disasm_norm(v, va, sv) == disasm_norm(o, vo, so)
        else:
            ok = code_bytes(bv, va, sv) == code_bytes(bo, vo, so)
        if ok:
            same += 1
        else:
            diff += 1
            diffs.append((name, 'bytes differ'))
    print('common=%d identical=%d differing=%d size-differs=%d mode=%s' % (
        len(common), same, diff, size_diff,
        'shape' if SHAPE else ('disasm' if use_disasm else 'bytes')))
    for n, why in diffs[:40]:
        print('  %s: %s' % (n, why))

main()
