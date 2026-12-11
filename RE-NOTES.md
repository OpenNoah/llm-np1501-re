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

### Session 2026-12-11 (part 4): round-1b/1c diff anatomy — vendor string harvest
Round 1b result: libqte 6,326,272 B (vendor 6,342,115, Δ−15,843); vendor-only
461 / local-only 409 / size-diff 397 / same-size 12868.

**C.<uid> symbol noise (RESOLVED as artifact):** ~340 of the 409 L-ONLY +
~384 of the 461 V-ONLY are GCC-generated function-local statics named
C.<DECL_UID> (moc staticMetaObject() PMF storage: 8B {fn,adj} in .data.rel.ro;
also inline-.moc statics in qwsmouse/qkeyboard/qfont TUs). Vendor has 583/ours
573 such symbols; 94/97 shared functions differ by CONSTANT uid shifts
(Δ 0→1→2→3→7→14→17→24 accumulating through allmoc.o) = vendor headers carry
~24 more DECLs at scattered points in the qt.h include graph. NOT extra code —
uid numbering. Resolves as vendor header edits (IME slots etc.) get reconstructed.
Real count mismatches: QLineEdit::staticMetaObject vendor 15 PMFs vs ours 11,
QMultiLineEdit 27 vs 24, QWidget 39 vs 37 → vendor ADDED slots/signals.

**Vendor .rodata string harvest (gold):**
- IME/QCop: slots/signals `qcopReceive(const QCString&,const QByteArray&)`,
  `chooseIME()`, `charFeedback(QString)`, `slotCursorPosChange()/
  slotCursorPosChange(int,int)`, `cursorPosChanged(int,int)`,
  `hideInputMethod()`, `hideInputMethodFocusOut()`; QCop channels
  `QPE/QLineEdit`, `QPE/QMultiLineEdit`, `QPE/IME`; `handwrite`, `PinYinKeyBD`;
  debug `---QMultiLineEdit: def IMS=0x%4x, def IM=0x%4x`, same for QLineEdit.
  → explains focusInEvent SIZE-D (vendor +1132/+1044 vs ours — ours tiny:
  v=1352/l=220, v=1216/l=172; delta column in reports = ours−vendor).
- Mouse factory (qwsmouse_qws.cpp vendor edits): `*******  case Auto :
  QT_NO_QWS_MOUSE_AUTO  ****`, `case : QT_NO_QWS_MOUSE_PC/VFB`,
  **`case : QT_QWS_NP1000`**, `case : QT_QWS_OTHER` (new define!),
  `----mouse transform point: x=%d, y=%d`, `/mnt/ProgFS/QtPalmtop/Settings/
  pointercal` (calibration file!), `Cannot open /dev/jz_ts (%s)`, `noah`.
- Keyboard factory (qkeyboard_qws.cpp): `the keyboard is ----------QVFbKeyboard/
  Samsung/TTY/USB/unsupported-------------------` debug printfs; NO Samsung/TTY
  classes exist in vendor symtab (just case labels). Vendor ctor signatures:
  QWSUsbKeyboardHandler(QString const&, bool), QWSPC101KeyboardHandler(bool)
  (ours: (QString const&)/() — 2020 recon wrong).
- VNC/remote: `Np1x00 Remote Client Close!/Remote Desktop/Remote Server Start!`,
  `discardClient()`, `##########cursor top Y:%d, cursor bot Y:%d#########`.
- qrichtext: `(@QText Warning: Document not valid ( '%s' not allowed in '%s' #%d)`.
- qfontfactoryttf_qws.cpp: vendor .rodata has the __FILE__ string (debug
  printf added by vendor); file is +336B over 3 fns.
- `lstat   error   for\t %s`, ` %d %d` debug strings (qdir?).

**Vendor build tree path:** `/home/log/gui/np1500/source/qt-2.3.10/` (np1500!,
different from toolchain tree /home/zhaoyf/cvs/np1300). ONE string in our .so
embeds our path: `/home/zhiyb/.../include/qvaluelist.h` __FILE__ (absolute via
-I). Byte-exact final build must mirror: build through a symlink at
/home/log/gui/np1500/source/qt-2.3.10 (sudo mkdir+ln -s), QTDIR=that path.
.cpp __FILE__ strings are relative ("kernel/...") in both ✓.

**Round 1c (pure qconfig, no surgery):** added QT_NO_COLORNAMES (vendor
qt_get_rgb_val=8B stub, no rgbTbl/rgb_cmp/657 color strings) +
QT_NO_IMAGEIO_PPM (vendor lacks read/write_pbm_image,
qt_init_image_handlers −284B = PPM registration block; vanilla gates span
decls+regs+definitions). Rebuild running.

### Session 2026-12-11 (part 5): vendor build dating + opie source identification
(user hint: opie repo was a shallow copy — unshallowed it)

**Vendor build timestamps (rootfs mtimes preserved):**
- opt/qt-2.3.10/lib/libqte.so.2.3.10 → 2010-11-02 02:03:05 UTC
- opt/QtPalmtop/lib/libopie*.so.* + QtPalmtop libs → 2010-11-02 09:58:53-09:59:00 UTC
  (Qt built first, opie same morning)

**Vendor build trees (from embedded strings/RPATH):**
- Qt:  /home/log/gui/np1500/source/qt-2.3.10  (libqte __FILE__ for qvaluelist.h;
       opie libs RPATH ".../qt-2.3.10/lib:.../opie-1.2.0/lib")
- opie: /home/log/gui/np1500/source/opie-1.2.0
- qpe binary ALSO carries /home/np1500/source/qt-2.3.10/lib RPATH + BOTH
  qvaluelist.h __FILE__ variants → second build tree /home/np1500/source/
- Byte-exact final build must mirror ONE of these paths for the single
  /home/.../include/qvaluelist.h string (see part 4).

**opie repo**: was depth-1 shallow (b6b9a8e 2014-02-16 "Update link to wiki
in qws rewrite TODO"). `git fetch --unshallow origin` (github.com/opieproject/
opie.git) → 11955 commits. The 2014 base is the WRONG era for the vendor.

**Vendor opie snapshot = [10e016065 2005-02-01, 5c5fb4f4c 2005-04-05):**
- libopiecore2.so.1.9.3 / libopiemm2.so.1.9.0 / libopiepim2.so.1.8.6 suffixes
  = qmake VERSION in libopie2/{opiecore,opiemm,opiepim}/*.pro:
  opiemm 1.9.0 ✓ & opiepim 1.8.6 ✓ stable across eras (no pinning power);
  opiecore2 VERSION: 1.9.2 →1.9.3 @10e016065 (2005-02-01) →1.9.4 @acd70fee2
  (2005-05-19), stayed 1.9.4 through 2010 ⇒ vendor ∈ [Feb 1, May 19 2005].
- OInputSystem dynsym PRESENT in vendor libopiecore2 (added 10e016065) ⇒ ≥ Feb 1.
- OResource ABSENT (added 5c5fb4f4c 2005-04-05, oresource.cpp in libopie2/
  opiecore) ⇒ < Apr 5.  OPcmciaSystem absent (acd70fee2) ✓ consistent.
  ⇒ window narrows to [2005-02-01, 2005-04-05) — 401 commits total.
- version.h in window = "1.2.0-snapshot" ⇒ QPE_VERSION=1.2.0 (bare "1.2.0"
  string in vendor qpe ✓) ⇒ dir name opie-1.2.0 ✓ all consistent.
- libs have NO SONAME (version in filename only); libopiecore2 NEEDED:
  libqpe.so.1, libqte.so.2, libstdc++, libm, libgcc_s, libc.
- 2020 opie working tree (25 uncommitted changes on b6b9a8e) = tree-trimming
  only (bin/, noncore deletions + small edits) — rebase needed for opie phase
  (use a worktree at the window commit; preserve user's uncommitted changes).
- Exact fork commit TBD in opie phase via vendor-lib symbol diffs.

**Ingenic NAS build-qtopia.sh** = generic qtopia-free-1.6.1 + qt-embedded-
2.3.5 + qt-x11-2.3.2 recipe ($HOME/qtopia-new) — NOT the vendor np1500 build;
qtopia-1.6.1.tgz has no opie content. Vendor QtPalmtop Chinese-education apps
(abbrevdic/ancientchi/AVTeach/...) = vendor-only (non-reproducible, as known).
NOTE: qtopia ships src/qt/qconfig-qpe.h (cp'd over Qt's qconfig) — relevant if
vendor Qt config tracing needs another reference point.

### Round 1d (qwsmouse_qws): full vendor reconstruction batch
- qwsmouse_qws.h: QWSPointerCalibrationData + {int xoff,yoff} (@cd+0x50/54);
  QCalibratedMouseHandler + {int xoff,yoff} (@+0x50/54 — shifts ALL subclass
  member offsets +8 vs our old build; fixes the −8 offset drift).
- readCal/writeCal: "/mnt/ProgFS/QtPalmtop/Settings/pointercal", 9 ints
  (a b c d e f s xoff yoff, " " after each but last), writeCal adds
  qDebug("---- write top-left x=%d, y=%d\n", xoff, yoff).
- getCalibration: xoff=cd->xoff; yoff=cd->yoff.
- transform: (p.y*b + p.x*a + c)/(s−xoff), (p.y*e + p.x*d + f)/(s−yoff),
  qDebug("----mouse transform point: x=%d, y=%d\n").
- handleMouseData: vendor removed RightButton/MidButton lines in all 3
  protocol cases (bstate = left bit only). accel literals 5/2 already matched
  (our static const locals inline identically).
- NEW QNP1000TPanelHandlerPrivate (: QCalibratedMouseHandler, Q_OBJECT,
  member layout = QTPanel's: mouseFD/oldmouse/oldTotalMousePos/waspressed/
  samples(5)/currSample/lastSample/numSamples/skipCount/mouseIdx/buf[2048]):
  ctor opens /dev/jz_ts O_RDONLY|O_NDELAY (0x80), qWarning("Cannot open
  /dev/jz_ts (%s)") on fail, QSocketNotifier+connect(activated→readMouseData),
  mouseIdx=0, waspressed=FALSE; oldmouse/oldTotalMousePos zeroed in init list.
  readMouseData: 10-byte JZ_TS_EVENT {status,x,y,pressure,pad}; pressure!=0 =
  pen down (vendor checks field +6, signed short ==0 → pen up); IPAQ-derived
  moving average (MINIMUM_SAMPLES=5, MOVE_LIMIT²=10000), transform ALWAYS
  applied, vendor polarity skip: (distSq<5 && skipCount<3) skipCount++ else
  emit+skipCount=0; pen up: reset counters, oldTotal=(0,0), emit(oldmouse,0),
  oldmouse=(-100,-100). No sendRelease/timer (unlike QVrT).
- factory newMouseHandler: per-case qDebug markers added (exact vendor strings
  incl. "*******  case Auto : QT_NO_QWS_MOUSE_AUTO  ****" etc.); TPanel case =
  qDebug(NP1000) + new QNP1000TPanelHandlerPrivate + qDebug("...OTHER..."),
  replacing the whole #if device chain. mouseConfig table already exact.
  USB-default + init-guard + table-loop structure already matched.

### Session 2026-12-11 (part 6): NAS xLab/NP1300 archives — vendor headers FOUND
User-directed: downloaded from the NAS (now from noah-repo) (JS browser, ?pid=;
Noah=11217 → Archive=11233 → xLab=11761) into np1501/vendor-arch/ (gitignored):

**NP1300-sys-for-xLab.7z (588MB)** → NP1300-sys-for-xLab.tar → NP1300-sys-1.1.58/
(2008 files): uImage+ramdisk (Linux-2.6.24.3!), u-boot-nand.bin, upgrade.bin
(768MB container), ui_0.1_all.ipk (15MB, opt/QtPalmtop apps only, 4677 files —
same app family as np1501: 5Assistant/4Amusement...), network, pkg.cfg,
mk_install, mkpkg (x86 ELF packager), 卸载hack.unipk.
- pkg.cfg = partition manifest: loader/kernel/initrd/root(ubifs)/set/prog=opt
  (ubifs = /opt = QtPalmtop+opie!)/data/usr/udisk; mk_install builds from
  /home/np1300/release/{Settings,opt,data,UsrFS} via mkfs.ubifs → mkpkg.
  NP1300 toolchain = **mipseltools-gcc4-lnx26** (gcc4, NOT gcc 4.1.2!).
- upgrade.bin = binary header ("2300"/"800000" strings) + cat'd partitions;
  no ubireader tooling here — opt.ubifs (NP1300-gen libqte+opie libs) extraction
  DEFERRED (would be a 2nd vendor-Qt data point, but different compiler).

**xLab-np-v0-0-5.tar.bz2 (230MB)** = dev rootfs (busybox+runit, apache, python,
fontconfig build tree under home/nldc, XLab htdocs incl. Qt2.3 docs mirror).
Extracted vendor parts → vendor-arch/xlab/ (361 files):
- **usr/lib/opie-1.2.0/include/** (352 entries) — THE vendor opie-1.2.0 headers
  (matches np1501 opie build dir "opie-1.2.0"!):
  * inputmethods.h — Trolltech Qtopia InputMethod struct + vendor mod
    ("// add by guisong" caption()); fields: library/widget/libName/newIM/
    interface union, id() ushort.
  * EngKeyBDimpl.h — EngKeyBDImpl : QObject, InputMethodInterface — English
    keyboard IME plugin (inputMethod/resetState/icon/name/caption/id/onKeyPress,
    wraps EngKeyBD*; caption() "add by guisong").
  * NP1000OpiePublic.h (2007-03-02, Jimmy) — **enum InputClass {ENGLISHKEY,
    SYMBOLKEY, PINYINMETHOD, NUMKEY, HANDWRITING}** + SetInputMethods
    {SelectInputMethod(int), mInputMethodNo} — matches np1501 libqte strings
    "PinYinKeyBD"/"handwrite"!
  * noahmobile/ — 11 NM* headers (nmfilebrowser, nmqmainwindow, nmcustomtitlebar,
    nmtitlebuttonsinterface, nmqdialog, nmqwidget, nmqiconviewitem, nmqmessagebox,
    nmfilerename, nmfilebrowsericons) + a "%s" dir entry (vendor packaging bug)
    = the API of np1501's vendor libs libnm/libnmdesktopbase/libnmturnon!
  * pickboardcfg.h, pickboardpicks.h, ftplib.h, opie/, opie2/, qpe/ subtrees.
- **usr/include/.np1000_chk.h** (zhengwei 2007-06-17) — NP1000_CHK() macro
  header ("系统及其以上系统公用" — common for NP1000+; syscall-based check).
- **usr/include/asm/mach-jz4730/** + asm-mips/mach-jz4730/ (clock/serial/misc/
  regs/ops/dma/jz4730/board-pmp .h) + asm/jzsoc.h — vendor SoC headers (JZ4730;
  np1500/1501 = JZ4740, compare with workspace linux-2.6.24.3 jz tree).
- lib/libnp1000_test_lib.so.1.0.0, bin/np1kill, dev nodes jz_ts/jz-ts/jz_wdt/
  jz-pw, lib/modules/2.6.24.3 jz4740_udc.ko (in tarball, not extracted).
- **etc/runOpie** — NP1000-era runOpie: QWS_KEYBOARD='TTY:/dev/input/event0
  USB:/dev/input/event1' hardcoded; VNC via /Settings/{IPAdressWire,WIFI}.conf
  RemoteServer=1; np1501 version evolved: busybox USB detection
  (/dev/input/$DEV), noah_net_service_manager.sh remotedesktop, LD_PRELOAD
  preloadable_libiconv.so. Same VNC:0,LinuxFb:0 structure → links np1501 libqte
  "Np1x00 Remote Desktop/Server Start/Client Close" strings to remotedesktop.

**IME architecture (ties together):** Qtopia-style input-method plugins
(KeyBD impls: EngKeyBD/PinYinKeyBD/handwriting...) loaded via QLibrary;
QPE/IME QCop channel with setInputMethods(unsigned short) etc. (np1501 libqte
strings); vendor QLineEdit/QMultiLineEdit focusInEvent registers
QCopChannel("QPE/QLineEdit") + received→qcopReceive slot + sends
QDataStream{short member@0xc2/@0xc4} to QPE/IME; InputClass enum selects
method; bChooseIME statics + chooseIME/charFeedback slots = widget-side glue.
Vendor devs: Jimmy (NP1000OpiePublic), guisong (inputmethods/EngKeyBDImpl
caption()), zhengwei (.np1000_chk.h). GBK-encoded comments throughout.

### Round 1g/1h results
readKeyboardData converged (register-local code chain; packed filter via
*(unsigned int*)&event.type cast + separate event.code halfword reads).
sz-diff 381; keyboard complete except doKey (+620B, vendor rewrite w/ 66-entry
jump table — dedicated phase). Committed qt@eb2e0b0 (rounds 1f-1h).
