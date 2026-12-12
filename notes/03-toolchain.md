# Toolchain: provenance & native rebuild

## Prebuilt Ingenic toolchain (ground truth)
- mipseltools-gcc412-lnx26 = gcc 4.1.2 (mipsel-linux) + binutils 2.17 +
  glibc 2.3.6 sysroot; i386 host binaries, patchelf'd to run natively
  (build/host-i386 sysroot — see 01-environment.md).
- gcc -v: configure --target=mipsel-linux --host=i686-pc-linux-gnu
  --prefix=/opt/mipseltools-gcc412-lnx26 --disable-multilib --enable-shared
  --enable-languages=c,c++ --with-headers=.../mipsel-linux/include
- Default ISA: _MIPS_ISA_MIPS1 (no ISA patching by Ingenic).
- Role: A/B codegen reference for all Qt rebuilds (we compile with THIS
  gcc; the native rebuild must eventually match it).

## Provenance (DWARF + NAS Ingenic backups)
- Vendor toolchain tree: /home/zhaoyf/cvs/np1300/jz-gcc4-glib236-src/script/
  (glibc-2.3.6 src + glibc-build obj dirs). Ingenic's own prebuilt:
  /home/jlwei/work-svn/mid/system/base/gcc-glibc/...
- NAS (files from noah-repo) = full ftp.ingenic.cn backup
  (downloaded + sha1-verified → build/tc412/ingenic/, manifest sha1sum.log):
  jz-crosstools-src.tar.bz2, mid-src.tgz (gcc-4.1.2 + glibc-2.3.6 +
  crosstool patches + linux-headers-2.6.24.3), mips_toolchain_guide_EN.pdf
  (THE recipe), linux-2.6.24.3 + jz patches, jpeg-6b-idctmxu-jz4740,
  tslib-jz, root-jz-20100304, qtopia/ (build-qtopia.sh, qt-embedded-2.3.5,
  qtopia-1.6.1, qt-x11-2.3.2).
- Ingenic guide recipe (guide.txt): binutils-2.17 (--target=mipsel-linux,
  CFLAGS=-O2) → gcc bootstrap C-only (libiberty strsignal.c sed;
  --disable-shared --disable-threads --disable-multilib --enable-languages=c)
  → glibc-2.3.6+ports+linuxthreads (rm nptl; jz.patch; --host=mips-linux
  --enable-add-ons --enable-shared --with-cpu=mips32 --prefix=/usr
  --with-headers=linux-headers-2.6.24.3; libc_cv_forced_unwind/cleanup=yes)
  → final gcc c,c++ (--enable-shared --with-headers=sysroot/include;
  bug27067 patch).
- glibc-2.3.6-jz.patch NOT in any bundle → RECONSTRUCTED (2 parts):
  1. mips32 internal_syscall5/6/7 extra-args "m"+lw → "r"+direct sw
     (matches shipped libc pwrite codegen exactly)
  2. dl-machine.h RESOLVE-tail 5 functions `static inline` →
     `auto inline __attribute((always_inline))` (mirroring i386/sh; nested
     statics invalid for gcc4; ground-truth gcc also rejects vanilla)

## Native rebuild (build/tc412) — COMPLETE ✓
- Stages 0–6 all rc=0. install/: bin/mipsel-linux-gcc+g++ (4.1.2, AS/ld
  2.17), mipsel-linux/ sysroot with libstdc++.so.6.0.8 + libgcc_s.
  stage6.log self-tests c-ok/cpp-ok.
- Resumable script: build-tc412.sh; provenance/deviations: README.md.
- Host-side patches (gcc 14 host): configure CFLAGS -std=gnu89 -fpermissive
  -fcommon -U_FORTIFY_SOURCE -w; glibc make-version whitelist extended to 4.x;
  glibc sysdeps hacks above; glibc manual/Makefile stub + stamp files;
  csu/Makefile echo→printf; serial glibc make (2.3.6 races under -j).
- Rebuilt-glibc validation: libc .text size 1,136,224 == vendor (prebuilt
  1,136,208); ALL symbol addresses match vendor (pwrite@0xc9ec0,
  pread64@0xca000, waitid@0xa1748); .text bytes ~18% differ, concentrated in
  posix/ (glob/fnmatch/regex, vaddr 0xA5000–0xD6000). My gcc == prebuilt gcc
  (fnmatch.o .text byte-identical) ⇒ vendor's glibc *sources/flags* for posix
  differ — unresolved, NON-BLOCKING (vendor rootfs libc is the runtime
  artifact; we link against vendor crt/libc inputs anyway).
- OPEN: stage6.log shows _MIPS_ISA_MIPS1 for a bare compile — A/B native vs
  prebuilt gcc default -mips/-march/-EL flags before trusting native codegen
  for Qt. (Prebuilt remains the codegen ground truth meanwhile — now
  VALIDATED in practice: all Qt rebuilds use mipseltools-gcc412-lnx26 and
  reach 99.5% symbol-level match, non-MT and MT.)

## Link inputs for bit-exact Qt builds (verified working)
- build/qt-linkenv/: vendor crt*.o (rootfs /usr/lib — zhaoyf DWARF),
  libc_nonshared.a, libc.so script + libz/libjpeg/libm symlinks.
- SYSCONF_LFLAGS="-B$LE -L$LE -L$RF/usr/lib -L$RF/lib" injects vendor
  crti/crtn (zhaoyf comp_dir confirmed in output .debug).
- crtbeginS/crtendS + libgcc.a: prebuilt lib/gcc (code verified identical to
  vendor's via __do_global_dtors_aux/frame_dummy byte comparison).
- crt1.o md5 identical (rootfs vs prebuilt); crti/crtn .text identical,
  DWARF path strings differ.
- Rootfs /usr = candidate full link sysroot (vendor ground truth): headers
  == prebuilt sysroot; asm/* 2.6.22-era vs prebuilt 2.6.24 — test which the
  vendor Qt build used if diffs demand.
- freetype headers: tree 3rdparty=2.0.1; rootfs /usr/include/freetype2=2.3.5;
  ABI-stable across; test both in diff loop if needed.
