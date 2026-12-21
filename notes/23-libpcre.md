# libpcre.so reconstruction (NP1501, JZ4740, MIPS o32)

Vendor binary: `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libpcre.so` (169,860 bytes, stripped;
`libpcre.so.1` is a symlink to it). No SONAME. NEEDED `libqte.so.2 libstdc++.so.6 libm.so.6
libgcc_s.so.1 libc.so.6`, RPATH `/home/1500/source/np1500_sdk/qt-2.3.10/lib`. Exports:
25 PCRE functions (+ `_init`/`_fini`) and 15 objects. Users: 56 binaries (dictionary apps, engspirit, libDictEngine, libspeakword, ...). The
only library that actually calls into it is libDictEngine, from `FuzzySearchInit` (pcre_compile)
and `FuzzyMatch` (pcre_exec, pcre_free), i.e. the dictionaries' wildcard lookup.
(`/lib/libpcre.so.0.0.1` in the rootfs is a separate libtool build used by `/usr/bin/grep`;
it is not covered here.)

Source: `opie-vendor/noah-libs/libpcre/` (Makefile; `make`, `make check`, `make fd F=sym`,
`make chartables`).

**Result: unmodified upstream PCRE 6.3. Every allocated section is byte-identical to the
vendor's, and so is `.pdr`. After `strip`, the file differs from the vendor's in one byte, a
toolchain artifact (see below).** No vendor modification was found.

## Upstream

`pcre-6.3.tar.bz2` from the SourceForge PCRE project (pcre/6.3). SHA256
`dc3bff3879a59ccfa765c1ecde486ed823124e7c3aea2638e94d12303e320ee7`, which matches the
SHA256 SourceForge publishes for the file. There is no signature for this release.
Version string in the binary: `6.3 15-Aug-2005`.

## Configuration (read from the binary)

- `pcre_config()`'s jump table (disassembly) gives: UTF-8 0, NEWLINE 10 (LF),
  LINK_SIZE 2, POSIX_MALLOC_THRESHOLD 10, MATCH_LIMIT 10000000, STACKRECURSE 1,
  UNICODE_PROPERTIES 0. These are the upstream configure defaults. Confirmed at run time by
  `pcretest -C` against the vendor library (qemu-user).
- No POSIX wrapper (no `regcomp`/`regexec` exports), no C++ wrapper (no `pcrecpp`
  symbols; libstdc++ is NEEDED but nothing from it is imported).
- `.comment` has 24 `GCC: (GNU) 4.1.2` entries: the 20 upstream library objects
  (`pcre_chartables` ... `pcre_xclass`, Makefile.in's OBJ list) plus crti, crtbeginS, crtendS
  and crtn. The function order in `.text` is that list's order.
- `HAVE_MEMMOVE` is set (memmove is imported), as configure sets it on glibc.
- Every global symbol is exported, including the internal `_pcre_*` functions and tables.
  Upstream's libtool link uses `-export-symbols-regex` to hide most of those, so the vendor
  did not use the upstream libtool build. NEEDED (libqte first) and RPATH show a
  Qt-project-style link with g++. The C sources were compiled by gcc (C symbols, no C++
  runtime use).

## Build

- `config.h` = upstream `config.in` with `HAVE_STRERROR 1` and `HAVE_MEMMOVE 1` (the
  configure substitutions), plus a comment. `pcre.h` = `pcre.in` with 6 / 3 / 15-Aug-2005.
  The upstream configure cannot run on a current host (its libtool sanity check fails), and
  these two files are all the library build takes from it.
- `pcre_chartables.c` = output of upstream `dftables` built for the host (C locale). It is
  committed, and `make chartables` regenerates it. The output was byte-identical, and the
  vendor's `_pcre_default_tables` (1088 bytes in `.rodata`) is identical to it.
- Compile: `mipsel-linux-gcc -O2 -fPIC -DHAVE_CONFIG_H -I.`. -O2 was the first variant tried,
  and pcre_version, pcre_config, pcre_refcount, pcre_info, pcre_fullinfo, pcre_exec and
  pcre_compile2 were identical at once.
- Link: `mipsel-linux-g++ -shared -nodefaultlibs <objs> -Wl,--no-as-needed
  -Wl,-rpath,/home/1500/source/np1500_sdk/qt-2.3.10/lib -L$(QTDIR)/lib -lqte -lstdc++ -lm
  -lgcc_s -lc`. The RPATH is a plain string and needs no vendor directory. No
  `__FILE__`/assert strings exist, so VENDORPATHS is not needed.

## Verification

Disassembly and byte level:
- Strict sweep (`FD_STRICT=1 FD_DATA=1 fdiff.sh`) over all 25 exported functions:
  25/25 identical.
- Section by section (`objcopy -O binary -j`): `.reginfo .dynamic .hash .dynsym .dynstr
  .gnu.version .gnu.version_r .init .text .MIPS.stubs .fini .rodata .eh_frame .ctors .dtors
  .jcr .data.rel.ro .data .got .rel.dyn` are all byte-identical. The section addresses are
  the same. Because `.text` is identical, so are the 22 static functions (match, compile_regex,
  internal_dfa_exec, check_escape, set_start_bits, ...).
- `.pdr` (47 entries = the 25 exported + 22 static PCRE functions) is byte-identical.
- Data: `.rodata` (the default character tables, `_pcre_OP_lengths`, the UTF-8 tables, the
  `_pcre_utt` names), `.data` (90,640 bytes, mostly the Unicode property table from
  `ucptable.c`, compiled in although UCP support is off) and `.data.rel.ro` are identical.
- `make check`: NEEDED/SONAME/RPATH identical, exports identical, imports identical.
- Stripped file vs vendor: one byte differs, the `sh_addr` of the non-allocated, empty
  `.mdebug.abi32` section header (vendor 0x15b, ours 0x15f). ld places that section at the
  location counter after the DWARF sections, so its address equals the total `.debug_line` size
  of the inputs. The only `.debug_line` comes from the toolchain's crti.o (0xbf) and crtn.o
  (0xa0), which hold glibc build paths. The vendor's copies were 4 bytes shorter, so the
  vendor's toolchain was built under a slightly different path. The same one-byte difference
  is on record for libSysThread (notes 21). Nothing loaded at run time is affected.

Runtime:
- qemu-user (`qemu-mipsel -L fullrootfs`): upstream `pcretest` (built with this
  toolchain, dynamically linked) on the upstream testdata, with the vendor library and then
  ours. Output is identical between the two for testinput1 (no options), testinput2 (`-i`),
  testinput3 and testinput7 (`-dfa`). The UTF-8 tests 4-6 do not apply (no UTF-8 support).
  testinput1 and 7 also match upstream's testoutput exactly. testinput2 and 3 differ from
  upstream's expected output in the same way for both libraries, because of the harness:
  `/P` patterns go to glibc's `regcomp` since pcreposix is not built, and the rootfs has no
  `fr_FR` locale.
- VM (vendor rootfs, fresh overlay, 2026-12-21): eedic started three times in one session,
  with `LD_LIBRARY_PATH` pointing first at the vendor library, then ours, then the vendor's
  again. `/proc/<pid>/maps` confirmed which library was loaded each time. On-screen
  keyboard input `a`, `*`, `l`, `e`, Enter is a wildcard lookup through libDictEngine's
  FuzzySearchInit/FuzzyMatch. Its result list (able, acceptable, accountable, adaptable, ...)
  is regex-filtered, which a prefix lookup would not give. 8 frames per run: ours is
  pixel-identical to the vendor runs in every frame except for the blinking text cursor
  (a 1x19-pixel column in the input line), which also differs between the two vendor runs.
  stdout empty, no crash, no files changed outside the guest's temporary directory. An earlier run with the malformed
  pattern `a* [` (empty result list) was identical in the same way.

## Notes for users of the library

- Behaviour is upstream PCRE 6.3 with default options. Bugs fixed in later PCRE releases
  are present in the vendor library and are kept (no backports).
