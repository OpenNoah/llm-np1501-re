# np1501 vendor binary reproduction — working notes

## Environment
- Host: Debian 13 amd64, 20 cores, no sudo allowed for extraction (done).
- Vendor toolchain (in repo, tracked by git): `mipseltools-gcc412-lnx26/`
  - gcc 4.1.2 (mipsel-linux), binutils 2.17 (as/ld), glibc 2.3.6 sysroot (`mipsel-linux/`)
  - Was 32-bit i386 host binaries; kernel has IA32 emulation but no /lib/ld-linux.so.2.
  - FIX APPLIED: `build/host-i386/` = downloaded Debian i386 libc6+libgcc-s1 debs,
    extracted to `build/host-i386/sysroot`; patched PT_INTERP + rpath of all 36
    i386 host binaries (bin/*, libexec/gcc/mipsel-linux/4.1.2/*, mipsel-linux/bin/*)
    with patchelf (pip --user). Backup: build/toolchain-hostbin-backup.tar
  - Toolchain now runs NATIVELY. Verified: compiles C+C++, runs under qemu-mipsel
    with np1501 rootfs as -L sysroot.
- Extracted vendor rootfs: `fullrootfs/` (device nodes skipped, fine).

## Vendor fingerprint (from DWARF in opt/qt-2.3.10/lib/libqte.so.2.3.10)
- Vendor built everything on: /home/zhaoyf/cvs/np1300/jz-gcc4-glib236-src/
  - glibc 2.3.6 csu objects (crti.o/crtn.o) carry DWARF comp_dir
    /home/zhaoyf/cvs/np1300/jz-gcc4-glib236-src/script/glibc-2.3.6/csu  (CU name initfini.c, producer GNU AS 2.17)
    line-table dir: .../script/glibc-build/csu, source crti.S
  - Our prebuilt toolchain's crti.o/crtn.o have /home/jlwei/work-svn/mid/system/base/gcc-glibc/build/glibc-2.3.6/csu
    => vendor REBUILT glibc-csu (or whole toolchain) from Ingenic source bundle.
    => code likely identical, DWARF path strings differ. Handle by post-link
       .so surgery: replace .debug_* sections with vendor's exact bytes
       (vendor libqte .debug_info=0xd8 vs ours 0xdc — only string diff?).
- Vendor qpe executable: NO .debug_* sections at all (stripped debug? or crt1.o w/o debug).

## Vendor libqte.so.2.3.10 facts (target #1)
- size 6342115, not stripped (.symtab 14254 syms), .comment: 245x "GCC: (GNU) 4.1.2"
  (our 2020 build: 278x, size 8079100 — different config!)
- NEEDED: libm.so.6, libz.so.1, libjpeg.so.62, libc.so.6  (ONLY)
  => linked with mipsel-linux-gcc (NOT g++): libstdc++ (_Znwj/_ZdlPv/_Znaj/_ZdaPv) UNDEF,
     no libgcc_s, no libts, no libpthread, no libfreetype in NEEDED.
  => The 2020 "Patched" commit's change of SYSCONF_LINK_SHLIB gcc->g++ is WRONG for vendor.
- FT_* symbols UND (freetype provided at runtime by app: qpe links libfreetype.so.6)
- deflate/inflate UND -> system zlib dynamic (rootfs lib/libz.so.1.2.3; sysroot libz 1.2.3)
- jpeg_* UND -> system jpeg dynamic (sysroot libjpeg.so.62.0.0)
- png_create_read_struct DEFINED, "libpng version 1.0.9 - January 31, 2001" string
  => bundled/Qt-tree libpng 1.0.9 statically linked (NOT sysroot libpng12)
- QTSLibHandler present (QTSLibHandlerPrivate::openTs/closeTs/readMouseData/sortByX/sortByY/
  interpolateSample/clearCalibration) + string "Cannot open /dev/jz_ts (%s)", "/dev/jz_ts"
  => vendor REPLACED tslib calls with direct Ingenic JZ touch device (/dev/jz_ts)!
     NO ts_* UND symbols, and NO libts anywhere in rootfs.
- Local tree qt-2.3.10/src/kernel/qwsmouse_qws.cpp has QTSLibHandler using ts_open("/dev/ts",1)
  and "Cannot open /dev/tsraw (%s)"/"Cannot open /dev/ts (%s)" — differs from vendor.
- QWSSamsungKeypadHandler present (/dev/keypad/0) — stock Qt 2.3.10.
- .eh_frame = 4 bytes (empty) in vendor libqte.

## Vendor QtPalmtop structure
- opt/QtPalmtop/{bin,apps,apps2,lib,plugins,i18n,help,pics,share,3rdParty}
- apps: vendor education/dict apps (1Math 2Search 3Study 4AVTeach 4Dictionary 5Amusement 6Tools
  resourcemanager.app) — vendor closed-source apps, no local source.
- bin/: ~100+ binaries incl. qpe, embeddedkonsole, opie-sh?, plus vendor dict apps.
- lib/: vendor libs (libDictEngine, libgiac, libclucene, libetpan, ...) + opie libs.
- qpe NEEDED: libqpe.so.1 libopiecore2.so.1 libnmturnon.so.1 libpthread.so.0
  libnmdesktopbase.so.1 libnm.so.1 librecorder.so.1 libfreetype.so.6 libmadplayer.so
  libqte.so.2 libstdc++.so.6 libm.so.6 libgcc_s.so.1 libc.so.6 libdl.so.2
  => nm* = vendor additions (libnm, libnmdesktopbase, libnmturnon, librecorder, libmadplayer)
     NOT present in local opie tree. But vendor .so files exist in rootfs -> usable as
     link inputs to reproduce qpe bit-exact.
- opt/qt-2.3.10/lib: libqte.so.2.3.10 (6342115), libqte-mt.so.2.3.10 (6369248),
  libfreetype.so.6.3.8, fonts/, Desk_top_.ini
- Rootfs glibc 2.3.6 (lib/libc-2.3.6.so "GNU C Library stable release version 2.3.6")

## Local trees
- qt-2.3.10/: git: eb19551 "Initial qt-2.3.10" (2020-06-16), 91fc783 "Patched" (35 files,
  user's 2020 RE: QIconView bufferedPaintEvent, SIGSEGV handler in QWSServer, qstring
  local8Bit codecForLocale, qlistview/qtoolbutton sizeHint tweaks, qmenubar/qpopupmenu/
  qtabbar/qwindowsstyle virtual+pixmap() changes, (int)->(long) casts, qconfig.h "// Everything",
  qcstring.h #if 0, qmodules.h reorder, qvaluestack this->, qcommonstyle #if 1,
  configs/linux-mips-g++-shared gcc->g++ (LIKELY WRONG), configure-noah.sh).
  Existing 2020 build artifacts: lib/libqte.so.2.3.10 (8079100, WRONG config), examples built.
- qt-2.3.10-mt/: separate tree (vendor ships libqte-mt too).
- opie/: git HEAD b6b9a8e; 16 files modified in worktree (user's earlier work, uncommitted);
  build/ dir mostly empty (tmp). No nm* libs in tree.
- tslib-jz/: tslib-0.1.1 with build/ configured for mipseltools (previous session).
- glibc-2.29, linux-2.6.24.3, busybox-1.31.0, freetype-2.10.0, zlib-1.2.11: for other work
  (user's newer toolchain project ~/mipsel-gcc/toolchain builds gcc 16.2.0 —
  NOT the vendor toolchain; ignore for bit-exact goal).

## CPU correction (user, 2026-12-11)
- JZ4740 = XBurst core, MIPS32 **release 1** (NO R2) + MXU ASE. Mainline kernel
  info claiming R2 for JZ4740 is WRONG. => rebuild must not assume R2; vendor
  binaries contain no MIPS-III/R2/MXU instructions => toolchain defaults only.

## Toolchain rebuild (user request: native x86_64 gcc 4.1.2)
- Plan: build binutils-2.17 + gcc-4.1.2 (C first, then C++) + glibc-2.3.6 natively
  on x86_64 (host gcc 14, likely needs -fpermissive/-std=gnu89 flags + patches).
- Sources: build/tc412/src (gcc-4.1.2.tar.bz2 downloaded from GNU; binutils-2.17,
  glibc-2.3.6 downloading). Ingenic "jz-crosstools-src.tar.bz2"/"mid-src.tgz" are
  NOT obtainable (ftp.ingenic.cn dead, no wayback, not on GitHub/OpenNoah).
  => vanilla sources + A/B verification against prebuilt Ingenic toolchain
     (compile same sources with both, compare .o bytes).
- Kernel headers for glibc build: linux-2.6.24.3 in workspace (prebuilt sysroot
  version.h = LINUX_VERSION_CODE 132632 = 2.6.24). Device /usr/include = 2.6.22
  (132630) — test which header set the vendor Qt build actually used.
- Model build scripts on user's ~/mipsel-gcc/toolchain/Makefile (preshing-style).

## Vendor vs 2020-build libqte.so — FILE symbol comparison (KEY EVIDENCE)
- Same ~200 Qt source FILE symbols in BOTH (identical file set compiled into libqte)
  => local tree source composition matches vendor's.
- Vendor EXTRA: none. 2020 BUILD EXTRA: zlib sources (adler32.c, compress.c,
  deflate.c, inflate.c, inf*.c, trees.c, zutil.c, crc32.c, uncompr.c, gzio.c)
  and freetype sources (ft*.c, cff.c, raster.c, sfnt.c, smooth.c, truetype.c,
  type1*.c, psaux.c, psmodule.c, winfnt.c, autohint.c) statically linked!
  => vendor config: -system-zlib (NEEDED libz.so.1), NO static freetype
     (FT_* UND, resolved from app's libfreetype.so.6 at runtime).
- Both: atexit.c (libc_nonshared), crtstuff.c x2 (crtbeginS/crtendS),
  initfini.c x2 + crti.S/crtn.S FILE syms (paths differ: zhaoyf vs jlwei).
- Vendor FILE syms include png*.c (bundled libpng 1.0.9 static) and all codecs
  (qbig5codec, qgbkcodec, qsjis, ...), qgifimageformat, qjpegio, qmngio.
- Section sizes: vendor much smaller everywhere (.text 0x393920 vs 0x48fc50,
  .data.rel.ro 0x14d20 vs 0x21f88, .rodata 0x809a8 vs 0xac014, .pdr 0x61ce0 vs
  0x74ac0) — 2020 build has freetype+zlib+more features; also qconfig may differ.
- .init SAME size (0xa4) both; .fini same (0x58); .eh_frame empty (4B) both.
- crt*.o: rootfs /usr/lib/crti.o+crtn.o = vendor zhaoyf objects (.text identical
  to prebuilt jlwei ones; only DWARF path strings differ). crt1.o IDENTICAL md5
  both. Use rootfs /usr/lib crt*.o for links (vendor ground truth).
- rootfs has FULL dev env: /usr/include (glibc headers == prebuilt sysroot ones;
  asm/* = 2.6.22-era) + /usr/lib dev libs (libc.so script?, libc_nonshared.a,
  libz, libjpeg.so.62, libpng12, libstdc++ 6.0.3 AND /lib has 6.0.8!).
  => candidate link sysroot = rootfs usr (vendor ground truth).

## Session 2026-12-11 (part 2): vendor config + customization inventory

### Toolchain ground truth (A/B reference)
- Prebuilt Ingenic mipseltools-gcc412-lnx26 now runs NATIVELY (patchelf'd i386
  binaries + Debian i386 libc6 sysroot under build/host-i386). Verified: compiles
  C/C++, runs under qemu-mipsel -L np1501/fullrootfs.
- Default ISA: _MIPS_ISA_MIPS1 (no ISA patching by Ingenic); vendor binaries
  contain no MIPS-III/R2/MXU instructions => vendor used defaults. (User: JZ4740
  is XBurst MIPS32R1+MXU, NOT R2; mainline kernel R2 info is wrong.)
- gcc -v (prebuilt): configure --target=mipsel-linux --host=i686-pc-linux-gnu
  --prefix=/opt/mipseltools-gcc412-lnx26 --disable-multilib --enable-shared
  --enable-languages=c,c++ --with-headers=.../mipsel-linux/include
- binutils 2.17 (as+ld) — matches vendor DWARF producer "GNU AS 2.17".

### Vendor toolchain provenance (from DWARF + NAS Ingenic backups)
- Vendor build tree: /home/zhaoyf/cvs/np1300/jz-gcc4-glib236-src/script/
  (glibc-2.3.6 src + glibc-build obj dirs). Ingenic prebuilt package:
  /home/jlwei/work-svn/mid/system/base/gcc-glibc/...
- NAS (files from noah-repo) has full ftp.ingenic.cn backup incl:
  jz-crosstools-src.tar.bz2 (build scripts+patches, glibc-2.6.1 variant),
  mid-src.tgz (gcc-4.1.2 + glibc-2.3.6 + crosstool patches, linux-headers-2.6.24.3),
  mips_toolchain_guide_EN.pdf (THE recipe for gcc412+glibc236+binutils217),
  linux-2.6.24.3 + jz patches, jpeg-6b-idctmxu-jz4740, tslib-jz, root-jz-20100304,
  qtopia/ (build-qtopia.sh, qt-embedded-2.3.5, qtopia-1.6.1, tmake-1.13).
  All downloaded+sha1-verified to build/tc412/ingenic/ (manifest: sha1sum.log).
- Ingenic guide recipe (guide.txt): binutils-2.17 (configure --target=mipsel-linux,
  make CFLAGS=-O2) -> gcc bootstrap C-only (libiberty strsignal.c sed;
  --disable-shared --disable-threads --disable-multilib --enable-languages=c)
  -> glibc-2.3.6+ports+linuxthreads (rm nptl; jz.patch; --host=mips-linux
  --enable-add-ons --enable-shared --with-cpu=mips32 --prefix=/usr
  --with-headers=linux-headers-2.6.24.3; libc_cv_forced_unwind/cleanup=yes)
  -> final gcc c,c++ (--enable-shared --with-headers=sysroot/include; bug27067 patch).
- glibc-2.3.6-jz.patch NOT in any bundle. Reconstructed part 1 (mips32
  internal_syscall5/6/7 "r" operands instead of "m"+lw) — matches shipped libc
  pwrite codegen exactly (subu/sw%6/sw%7/li/syscall/addiu). See build-tc412.sh.
- Vendor rootfs libc .text DIFFERS from prebuilt sysroot libc .text (16 bytes
  bigger; vendor rebuilt glibc themselves Oct 2007). Vendor crt objects:
  rootfs /usr/lib/{crt1,crti,crtn}.o = zhaoyf builds (crt1.o md5 == prebuilt;
  crti/crtn differ only in DWARF path strings; .text identical).
  => use rootfs /usr/lib crt*.o + libc_nonshared.a as vendor link inputs.
- crtbeginS/crtendS: code identical between vendor libqte and 2020 build
  (__do_global_dtors_aux/frame_dummy bytes match modulo gp constants) =>
  prebuilt lib/gcc crt objects usable for links.
- rootfs /usr/include: glibc headers == prebuilt sysroot ones; asm/* = 2.6.22-era
  (LINUX_VERSION_CODE 132630) vs prebuilt 2.6.24 (132632). freetype2 headers = 2.3.5.
  rootfs /usr/lib: full dev libs (libc.so script, libc_nonshared.a, libz, libjpeg.so.62,
  libpng12, libstdc++ 6.0.3 AND /lib has 6.0.8!). Candidate link sysroot = rootfs usr.

### Vendor libqte.so.2.3.10 build configuration (evidence-based)
- Depths {1,16,24,32}: configure quirk `24) D24=y; D32=y` => vendor passed
  `-depths 16,24` (depth 1 always on; no DEPTH_1 define exists).
- GIF: `-gif` => QT_BUILTIN_GIF_READER=1 (full QGIFFormat + qt_builtin_gif_reader).
- zlib: `-system-zlib` (NEEDED libz.so.1, deflate/inflate UND; bundled zlib NOT compiled).
- jpeg: `-system-jpeg` (NEEDED libjpeg.so.62, jpeg_* UND, qjpegio compiled with
  qt_* source/dest mgr funcs + qt_jpeg_quality; jpegSmoothScaler).
- libpng: bundled 1.0.9 static ("libpng version 1.0.9" string; png*.c FILE syms).
- freetype: NOT compiled/linked (no ft*.c FILE syms, FT_* UND) BUT QFontFactoryFT/
  QRenderedFontFT ARE compiled (10/5 symbols, call FT_*) => QT_NO_FREETYPE NOT
  defined; FT=no via configure's embedded-file check being false in vendor tree
  (or hand-edited .buildopts). Reproduce: freetype include path present, no
  FT_OBJECTS in link.
- tslib: NOT used (QT_QWS_TSLIB undefined: QTSLibHandler bodies empty/gutted,
  no -lts, no libts in rootfs). Factory: TPanel -> QNP1000TPanelHandlerPrivate
  UNCONDITIONALLY (resolved newMouseHandler GOT calls: QAutoMouseHandler,
  QVFbMouseHandlerPrivate, QNP1000TPanelHandlerPrivate, QWSMouseHandlerPrivate).
- QVFB screen: enabled (QGfxVFb<1,16,32>, qt_get_screen_qvfb, QVFbScreen) => no -no-qvfb.
- VNC: enabled (QGfxVNC<16,32>, QVNCServer, qt_get_screen_vnc) => -vnc.
- LinuxFB: enabled (QLinuxFbScreen present; QWS_DISPLAY=LinuxFb:0 at runtime).
- SNAP accel: off (0 Snap symbols). SM: off (0 Smc). XKB: off (0). MNG: off
  (no -lmng; QT_NO_IMAGEIO_MNG defined).
- Single-threaded libqte (no libpthread NEEDED, 0 pthread_mutex syms). libqte-mt.so
  = separate threaded build (qt-2.3.10-mt tree?).
- MIME clipboard: ON (QT_NO_MIMECLIPBOARD undefined: QClipboard::setData/image/
  pixmap + QClipboardData in vendor; 2020 build had them off).
- Link driver: mipsel-linux-gcc NOT g++ (no libstdc++/libgcc_s in NEEDED;
  _Znwj/_ZdlPv UND resolved from app's libstdc++). 2020 "Patched" commit's
  gcc->g++ change in configs/linux-mips-g++-shared must be REVERTED.
- NEEDED: libm.so.6, libz.so.1, libjpeg.so.62, libc.so.6 (only).
- Not stripped (keeps .symtab + tiny .debug_* from crti/crtn zhaoyf DWARF).
- .eh_frame empty (4 bytes) both vendor and 2020 build.

### Vendor libqte source customizations (inventory so far)
Already in tree (2020 "Patched" commit — verify each against vendor binary):
  qiconview (bufferedPaintEvent+backBuffer, updateItemContainer removeLast),
  qwindowsystem_qws (catchSegvSignal SIGSEGV handler; QWSInputMethod/QWSGestureMethod fwd decls),
  qstring.cpp (local8Bit/fromLocal8Bit via QTextCodec::codecForLocale),
  qlistview sizeHint (10->4, 140->30), qtoolbutton sizeHint (32->24, 16->14),
  qtabbar/qpopupmenu/qwindowsstyle (pixmap() vs pixmap(Small,Normal), virtuals,
  updateArrowButtons move), qmenubar (virtuals, #if 1 menuContentsChanged),
  qcommonstyle (#if 1 draw_menu_bar_impl), qvaluestack (this->), qcstring.h (#if 0),
  qconfig.h ("// Everything"), qmodules.h (regen), (int)->(long) casts, qvfbview cast.
NEW vendor changes NOT in tree (RE targets, Ghidra dumps in np1501/re/):
  1. qwsmouse_qws.cpp: + class QNP1000TPanelHandlerPrivate (Q_OBJECT; ctor(MouseProtocol,
     QString); readMouseData real impl: reads /dev/jz_ts into 2048-byte buf, 5-sample
     averaging, mouseChanged emit, (-100,-100) on pen-up; ctor/destructor/meta/tr).
     Factory: TPanel case -> new QNP1000TPanelHandlerPrivate(...).
     Strings: "/dev/jz_ts", "Cannot open /dev/jz_ts (%s)".
     jz_ts protocol (linux-2.6.24.3 jzchar driver, in workspace tree!):
     struct ts_event {u16 status,x,y,pressure,pad;} 10 bytes; PENDOWN=1/PENUP=0;
     misc device 10:16 (/bin/mknod /dev/jz_ts c 10 16 in rcS).
  2. qwindowsystem_qws.cpp: QWSServer::sendMouseEvent modified — uses statics
     mouse_down (bss), down_key/left_key/right_key (rodata arrays of 4 u32 each:
     0x1035-38 / 0x103c-3f / 0x1044-47 — key codes?).
  3. qlineedit.cpp: focusInEvent + qcopReceive modified — statics bChooseIME (x2 TUs),
     channel (x2) — IME-selection integration.
  4. qmultilineedit.cpp: qcopReceive modified (same statics pattern).
  5. qvncserver (QVNCServer::sendHextile): static g_buffer — VNC hextile change.
  6. qdir.cpp: + nm_str_bin(const char*,const char*) (global T), isDirByOrgName,
     isFileByOrgName (local t, call nm_str_bin) — inserted between rootDirPath and isRoot.
  7. qclipboard.cpp/_qws.cpp: + QClipboardData (ctor/dtor/clear), clipboardData() (t),
     cleanupClipboardData() (t) — clipboard rework (mime clipboard on).
  8. qjpegio.cpp: vendor version for system jpeg (qt_init_source/qt_term_source/
     qt_skip_input_data/qt_fill_input_buffer/qt_empty_output_buffer/qt_init_destination/
     qt_term_destination/my_error_exit/qt_exit_on_error/read_jpeg_image/write_jpeg_image/
     qt_jpeg_quality/jpegSmoothScaler) — maybe stock w/ -system-jpeg; verify.
  9. __np1000_ghy_gbk_to_ucs: GLOBAL const table in .rodata (GBK byte pairs b0e8,b1e8...),
     currently UNREFERENCED in vendor binary (dead data — global => kept by linker).
     Find defining TU (likely qstring/codec-adjacent); replicate as global array.
Runtime env (rootfs /etc/runOpie): QTDIR=/opt/qt-2.3.10, OPIEDIR=/opt/QtPalmtop,
  LD_LIBRARY_PATH=$QTDIR/lib:$OPIEDIR/lib:$OPIEDIR/3rdParty, LD_PRELOAD=$OPIEDIR/lib/
  preloadable_libiconv.so, QWS_DISPLAY=LinuxFb:0, QWS_MOUSE_PROTO=TPanel:/dev/jz_ts
  (+USB:/dev/input/mice when USB mouse & /Settings/pointercal), QWS_KEYBOARD=TTY:
  /dev/input/event0 (+USB kbd).

### Ghidra RE setup
- Ghidra 12.2 headless (/opt/ghidra_12.2_PUBLIC) + pyghidra 3.2.0 (pip --user).
- Project: np1501/ghidra-work (libqte.so.2.3.10 analyzed; NOTE ghidra image base
  = +0x10000 vs nm addresses).
- scripts/ghidra-query.py: modes prog|decomp|xrefs (works inside walk_programs cb).
- scripts/: compare-sections.py, find-strings.py, resolve-got-calls.py (link-time
  GOT value resolution for vendor PIC calls — /opt binutils preferred).
- Dumps: re/libqte-QNP1000T.c (12 funcs), re/libqte-vendor-statics.c, re/libqte-vendor-funcs.c,
  re/libqte-ft-users.c.

### Native toolchain rebuild (build/tc412) — status
- Stage status: 0 unpack OK, 1 binutils-2.17 OK (-fcommon needed), 2 gcc bootstrap
  C OK, 2b make-3.82 helper OK (-fcommon -D__alloca=__builtin_alloca -D__stat=stat),
  3 glibc RUNNING (serial make; fixes below), 4 final gcc / 5 fixups / 6 verify pending.
- Host-side patches (documented in README + build script):
  * configure CFLAGS: -std=gnu89 -fpermissive -fcommon -U_FORTIFY_SOURCE -w
    (gcc 14 defaults; implicit-int etc. are errors)
  * glibc configure: make-version whitelist extended to 4.x
  * glibc sysdeps/unix/mips/mips32/sysdep.h: internal_syscall5/6/7 extra args
    "m"+lw -> "r"+direct sw  (= reconstructed jz-patch part 1; VERIFIED: shipped
    prebuilt libc pwrite disassembly matches the sw-form exactly; and the
    ground-truth prebuilt gcc rejects vanilla form identically)
  * glibc sysdeps/mips/dl-machine.h: RESOLVE-tail 5 functions (elf_machine_rel,
    _rel_relative, _lazy_rel, _got_rel, _runtime_setup) `static inline` ->
    `auto inline __attribute((always_inline))` mirroring i386/sh
    (= reconstructed jz-patch part 2; dl-reloc.c includes dynamic-link.h INSIDE
    _dl_relocate_object -> nested statics invalid for gcc4; ground-truth gcc
    also rejects vanilla => Ingenic patched it)
  * glibc manual/Makefile: stub (make>=3.81/4.x fatal "mixed implicit and normal
    rules"; docs unneeded) + emits per-subdir stamp files (libc_pic.a wants
    manual/stamp.os etc.)
  * glibc csu/Makefile: version-info echo -> printf '%s\n' (dash echo eats \n)
  * glibc build: serial make (2.3.6 makefiles race mkdir under -j)
- stage() errexit-suppression bug fixed (stages run in `set -e` subshell);
  pipefail on; beware `| head` + pipefail = SIGPIPE 141 false failures.
- Verification targets once glibc done:
  * rebuilt libc pwrite/waitid/pread64 disassembly == prebuilt shipped libc
  * rebuilt libc .text vs prebuilt libc .text (vendor rootfs libc differs by
    16 bytes — vendor's own build; ours targets the prebuilt/jlwei reference)
  * final gcc: -v configure line == prebuilt driver's; -dM -E ISA macros equal
    (_MIPS_ISA_MIPS1); A/B: compile Qt corpus with prebuilt vs native, .o identical.

### Qt iteration 1 (in progress)
- Toolchain for first iteration: patched prebuilt Ingenic (native via IA32).
- configs/linux-mips-g++-shared: REVERTED 2020 g++ changes -> mipsel-linux-gcc
  for SYSCONF_LINK/SYSCONF_LINK_SHLIB, SYSCONF_LIBS_QTAPP empty (vendor NEEDED
  has no libstdc++/libgcc_s => gcc driver link).
- 2020 artifacts backed up: build/qt2020/libqte-2020.so (8079100),
  libqte-mt-2020.so (8108304).
- Trees cleaned via `git clean -dfx` KEEPING user's untracked files:
  *.rej (include/qcstring.h.rej, qiconview.h.rej, qwsdecoration_qws.h.rej —
  2020 patch rejects, TO INSPECT — evidence of vendor source deltas!),
  extensions/xt/, src/3rdparty/libmng/, include/qconfig-local.h.
- configure invocation (evidence-based):
  yes | ./configure -xplatform linux-mips-g++ -depths 16,24 -vnc -gif
  -system-zlib -system-jpeg -no-xft -qconfig ""
  (license prompt needs `yes |`; -depths 16,24 => {1,16,24,32} via 24-implies-32
  quirk; -gif => QT_BUILTIN_GIF_READER=1; no -tslib, no -no-qvfb)
- After configure: must edit .buildopts to drop $(FT_OBJECTS) from QT_MODULE_OBJ
  (vendor has no bundled freetype objects) while keeping freetype include paths.
- Link inputs for bit-exact: -B<rootfs>/usr/lib (crt*.o zhaoyf + libc.so script +
  libc_nonshared.a) — VERIFIED -B injects vendor crti/crtn (zhaoyf comp_dir shows
  in output .debug). crtbeginS/crtendS + libgcc.a: prebuilt lib/gcc (code verified
  identical to vendor's via __do_global_dtors_aux/frame_dummy comparison).
- Qt2 builds host tools natively (bin/moc was x86-64 in 2020 artifacts) ✓.
- AUTOTHREAD hardcoded "no" in configure => -thread passes the check; mt tree
  (qt-2.3.10-mt) = same repo + `-thread` appended in configure-noah.sh.
- freetype headers question: tree 3rdparty = 2.0.1; rootfs /usr/include/freetype2
  = 2.3.5; sysroot prebuilt = 6.3.18?? — factory ABI-stable across these; test
  both in diff loop if needed.

## Constraints (user, 2026-12-11)
- NO Noahedu/vendor source code exists locally or on the NAS (only Ingenic generic
  example code). All vendor customization RE must come from the binaries themselves
  (Ghidra + build-and-diff loop).
- Toolchain must be rebuilt natively (x86_64 host) — in progress (build/tc412).
- All code changes must be recorded in git repos (created: build/tc412, np1501;
  qt-2.3.10/qt-2.3.10-mt/opie have their own repos — commit there).
- JZ4740 = XBurst MIPS32R1+MXU (NOT R2; mainline kernel R2 info is wrong).

## Plan
1. Fingerprint vendor libqte.so.2.3.10 fully (symbols/strings/sections) -> derive qconfig
   and link flags.
2. Check rootfs libs == toolchain sysroot libs (libc, libstdc++, libz, libjpeg, libfreetype).
3. RE vendor QTSLibHandler (/dev/jz_ts) from disassembly; edit local tree.
4. Verify/adjust 2020 "Patched" changes against vendor binary evidence.
5. Clean build qt-2.3.10 (correct configure opts + gcc link), cmp vs vendor, iterate to
   bit-exact (incl. .debug_* section surgery for crti/crtn DWARF strings).
6. Same for libqte-mt (qt-2.3.10-mt tree).
7. Same for opie libs + qpe + apps + plugins (use vendor nm*/recorder/madplayer .so as
   link inputs).
8. Vendor-only apps (dict/education/nm*) have no source — document, cannot reproduce.

### Session 2026-12-11 (part 3): round 1b define-driven trim + native TC verified
- Native toolchain (build/tc412) stage 6 COMPLETE & verified: install/bin has
  mipsel-linux-gcc + mipsel-linux-g++ (4.1.2, AS/ld 2.17), sysroot has
  libstdc++.so.6.0.8 + libgcc_s; stage6.log self-tests c-ok/cpp-ok.
  OPEN: stage6.log shows `_MIPS_ISA _MIPS_ISA_MIPS1` for a bare compile —
  must A/B native vs prebuilt gcc default -mips/-march/-EL flags before
  trusting native codegen for Qt (prebuilt remains codegen ground truth).
- Round 1b: reverted round-1a gutting; vendor trim = 27 qconfig defines +
  qglobal.h MIMECLIPBOARD force-define removal (full evidence chain in
  re/libqte-trim-map.md "Round 1b"). First build failed only on
  qclipboard_qws.cpp (QClipboardData/clipboardData/setupOwner undeclared —
  the 2020 tree had the callers live but the support block `#if 0`'d).
  Reconstructed/verified the block against vendor disasm (see trim map);
  removed vendor-excluded text trio from qclipboard.cpp. Rebuild running.
- New tool np1501/scripts/diff-so-funcs.py: layout-normalized function diff
  (gp-slot → GOT-value → symbol resolution via section-offset mapping,
  branch targets → function-relative). Round-0/1a sampling: most sampled
  fns differ only via GOT-slot layout shift; a few real diffs (struct field
  offsets ±4/±8, e.g. QTableView::maxYOffset lw t9,492(v0) vs ,500(v0)) —
  those indicate vendor struct-layout edits (QTable etc.) to chase later.
- Vendor rootfs opt/qt-2.3.10 ships lib/ ONLY (no headers) — no vendor
  qconfig.h/qclipboard.h available; all reconstruction is binary-driven.
