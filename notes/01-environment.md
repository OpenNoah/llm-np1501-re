# Environment & local trees

## Host
- Debian 13 amd64, 20 cores. Rootfs extracted without sudo (device nodes
  skipped — fine).
- /opt/ghidra_12.2_PUBLIC + pyghidra 3.2.0 (pip --user) for RE.
- /opt/mipsel-linux-16.2.0-cd4f2e919 = user's NEWER gcc-16 toolchain —
  NOT the vendor toolchain; used for host-side MIPS analysis (objdump/nm/
  readelf) only. Ignore for the bit-exact goal.

## Vendor toolchain (in repo, tracked): mipseltools-gcc412-lnx26/
- gcc 4.1.2 (mipsel-linux), binutils 2.17 (as/ld), glibc 2.3.6 sysroot.
- Shipped as 32-bit i386 host binaries; kernel has IA32 emulation but no
  /lib/ld-linux.so.2.
- FIX APPLIED: build/host-i386/ = Debian i386 libc6+libgcc-s1 debs extracted
  to build/host-i386/sysroot; patchelf'd PT_INTERP+RUNPATH of all 36 i386
  host binaries. Backup: build/toolchain-hostbin-backup.tar.
- Runs NATIVELY now. Verified: compiles C+C++, runs under qemu-mipsel with
  np1501 rootfs as -L sysroot.

## Local trees
- qt-2.3.10/: git. eb19551 "Initial qt-2.3.10" (2020-06-16 import),
  91fc783 "Patched" (user's 2020 RE: 35 files — QIconView bufferedPaintEvent,
  SIGSEGV handler in QWSServer, qstring local8Bit codecForLocale, qlistview/
  qtoolbutton sizeHint tweaks, qmenubar/qpopupmenu/qtabbar/qwindowsstyle
  virtual+pixmap() changes, (int)->(long) casts, qconfig.h "// Everything",
  qcstring.h #if 0, qmodules.h reorder, qvaluestack this->, qcommonstyle
  #if 1, configs/linux-mips-g++-shared gcc->g++ (LIKELY WRONG — reverted),
  configure-noah.sh). 2020 build artifacts backed up to build/qt2020/.
  Current HEAD: eb2e0b0 (rounds 1f-1h) — vendor-trim campaign commits.
- libqte-mt (the vendor ships libqte-mt.so.2.3.10 too) is built from
  qt-2.3.10 by `qt-2.3.10/build-mt.sh` (objects in build/qt-2.3.10-mt; notes 04).
  The former separate qt-2.3.10-mt clone is no longer used.
- opie/: git. Was depth-1 shallow (b6b9a8e 2014-02-16); UN-SHALLOWED
  (github.com/opieproject/opie.git → 11955 commits). 25 uncommitted user
  changes (2020 tree-trimming) — preserve; vendor era is 2005 (see 06-opie.md).
- tslib-jz/: tslib-0.1.1 configured for mipseltools (previous session; moot —
  vendor doesn't use tslib).
- linux-2.6.24.3/: JZ vendor kernel tree — contains drivers/char/jzchar/
  (jz_ts.c/.h = NP1000T touch protocol source!) + jz patches. KEY reference.
- glibc-2.29, busybox-1.31.0, freetype-2.10.0, zlib-1.2.11: other work
  (user's newer toolchain project — ignore).
- np1501/vendor-arch/ (gitignored): NAS archive downloads + extractions
  (see 07-vendor-archives.md).
- np1501/fullrootfs/: extracted vendor rootfs (device mtimes preserved).

## CPU correction (user, 2026-12-11)
- JZ4740 = XBurst core, MIPS32 **release 1** (NO R2) + MXU ASE. Mainline
  kernel info claiming R2 for JZ4740 is WRONG.
- Vendor binaries contain no MIPS-III/R2/MXU instructions → toolchain
  defaults only (_MIPS_ISA_MIPS1; prebuilt gcc -v confirms no ISA patching).
