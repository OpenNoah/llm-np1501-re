# Vendor firmware facts

## Fingerprint (DWARF in opt/qt-2.3.10/lib/libqte.so.2.3.10)
- Vendor built against: /home/zhaoyf/cvs/np1300/jz-gcc4-glib236-src/
  - glibc 2.3.6 csu objects (crti.o/crtn.o) carry DWARF comp_dir
    /home/zhaoyf/cvs/np1300/jz-gcc4-glib236-src/script/glibc-2.3.6/csu
    (CU initfini.c, producer "GNU AS 2.17"; line-table dir .../glibc-build/csu)
  - Our prebuilt toolchain's crti/crtn carry /home/jlwei/work-svn/mid/system/
    base/gcc-glibc/build/glibc-2.3.6/csu
    => vendor REBUILT glibc-csu (or whole toolchain) from Ingenic sources.
    Code likely identical, DWARF path strings differ. Handle at byte-exact
    stage: replace .debug_* sections with vendor's exact bytes
    (vendor libqte .debug_info=0xd8 vs ours 0xdc — string diff only?).
- Vendor qpe executable: NO .debug_* sections at all.

## Build dates & trees (rootfs mtimes + embedded strings/RPATH)
- opt/qt-2.3.10/lib/libqte.so.2.3.10 → **2010-11-02 02:03:05 UTC**
- opt/QtPalmtop/lib/* (opie libs etc.) → **2010-11-02 09:58:53–09:59:00 UTC**
  (Qt built first, opie same morning)
- Qt build tree: **/home/log/gui/np1500/source/qt-2.3.10** (libqte __FILE__
  for include/qvaluelist.h; opie libs RPATH ".../qt-2.3.10/lib:.../opie-1.2.0/lib")
- opie build tree: **/home/log/gui/np1500/source/opie-1.2.0**
- qpe ALSO carries /home/np1500/source/qt-2.3.10/lib RPATH + BOTH qvaluelist.h
  __FILE__ variants → second build tree /home/np1500/source/ (qpe built there)
- Byte-exact final build must mirror the path: exactly ONE string in our .so
  embeds ours (/home/zhiyb/noah-re/qt-2.3.10/include/qvaluelist.h, absolute
  via -I). Fix = build through symlink at /home/log/gui/np1500/source/qt-2.3.10
  (sudo mkdir + ln -s), QTDIR=that path. .cpp __FILE__ strings are relative
  ("kernel/...") in both ✓.
- np1300 (2008, earlier device): /home/np1300/release/... (mk_install) —
  different toolchain (gcc4-lnx26), see 07-vendor-archives.md.

## libqte.so.2.3.10 facts (target #1)
- size 6,342,115; not stripped (.symtab 14,254 syms); .comment: 245×
  "GCC: (GNU) 4.1.2"
- NEEDED: libm.so.6, libz.so.1, libjpeg.so.62, libc.so.6 (ONLY)
  => linked with mipsel-linux-**gcc** NOT g++: libstdc++ (_Znwj/_ZdlPv/_Znaj/
  _ZdaPv) UNDEF, no libgcc_s, no libts, no libpthread, no libfreetype.
  The 2020 "Patched" gcc→g++ change was WRONG (reverted @4ee7157).
- FT_* UND (freetype provided at runtime: qpe links libfreetype.so.6)
- deflate/inflate UND → system zlib dynamic (rootfs libz 1.2.3)
- jpeg_* UND → system jpeg dynamic (libjpeg.so.62.0.0)
- png_create_read_struct DEFINED + "libpng version 1.0.9 - January 31, 2001"
  => bundled Qt-tree libpng 1.0.9 static
- QTSLibHandler symbols present but bodies GUTTED (vendor replaced tslib with
  direct /dev/jz_ts); no ts_* UND, no libts in rootfs
- .eh_frame = 4 bytes (empty); .debug_* = crti/crtn zhaoyf DWARF only
- opt/qt-2.3.10 ships lib/ ONLY (no headers) — no vendor qconfig.h available;
  all reconstruction binary-driven.
- libqte-mt.so.2.3.10 = 6,369,248 (threaded variant) — FOUND in
  /mnt/ProgFS/qt-2.3.10/lib/ alongside a full second copy of libqte
  (byte-identical to opt/ copy) + its OWN libfreetype.so.6.3.8 (vs
  6.3.16 in /usr/lib) + fonts/ + Desk_top_.ini. MT lib NEEDED:
  libpthread FIRST, then libm/libz/libjpeg/libc. REBUILT & validated:
  our mt1 = 6,369,600 B (Δ +352), 13652 same-size (see 04 bottom + 05).
  Vendor MT == same source as non-MT (drawFrame/fillQueue/paintCell/
  sendMouseEvent sizes identical across vendor libs).

## Vendor QtPalmtop structure (opt/QtPalmtop)
- {bin,apps,apps2,lib,plugins,i18n,help,pics,share,3rdParty}
- apps: vendor education/dict apps (1Math 2Search 3Study 4AVTeach
  4Dictionary 5Amusement 6Tools resourcemanager.app) — closed-source,
  no source available → non-reproducible (document only).
  (Same app family ships in NP1300's ui_0.1_all.ipk — 2008.)
- bin/: ~100+ binaries incl. qpe, embeddedkonsole, vendor dict apps
- lib/: vendor libs (libDictEngine, libgiac, libclucene, libetpan, ...) +
  opie libs (libopiecore2.so.1.9.3 etc.) + vendor nm* libs
- qpe NEEDED: libqpe.so.1 libopiecore2.so.1 **libnmturnon.so.1** libpthread
  **libnmdesktopbase.so.1 libnm.so.1 librecorder.so.1** libfreetype.so.6
  **libmadplayer.so** libqte.so.2 libstdc++.so.6 libm libgcc_s libc libdl
  => nm*/recorder/madplayer = vendor additions (NOT in opieproject tree);
  their rootfs .so files = usable link inputs for reproducing qpe.
- Rootfs glibc 2.3.6; dev env in /usr (headers == prebuilt sysroot; asm/*
  2.6.22-era; libstdc++ 6.0.3 in /usr/lib AND 6.0.8 in /lib!)

## Runtime env (rootfs /etc/runOpie, np1501 version)
- QTDIR=/opt/qt-2.3.10, OPIEDIR=/opt/QtPalmtop
- LD_LIBRARY_PATH=$QTDIR/lib:$OPIEDIR/lib:$OPIEDIR/3rdParty
- LD_PRELOAD=$OPIEDIR/lib/preloadable_libiconv.so
- QWS_DISPLAY=LinuxFb:0 (+ VNC:0 prepended when remotedesktop service = 1
  via /sbin/noah_net_service_manager.sh — ties to "Np1x00 Remote Desktop"
  strings in libqte; see 06-opie.md runOpie lineage)
- QWS_MOUSE_PROTO=TPanel:/dev/jz_ts (+USB:/dev/input/mice when USB mouse)
- QWS_KEYBOARD=TTY:/dev/input/event0 (+USB kbd via busybox detection)

## Vendor .rodata string harvest (non-stock strings)
- IME/QCop: qcopReceive(const QCString&,const QByteArray&), chooseIME(),
  charFeedback(QString), slotCursorPosChange()/slotCursorPosChange(int,int),
  cursorPosChanged(int,int), hideInputMethod(), hideInputMethodFocusOut();
  channels QPE/QLineEdit, QPE/QMultiLineEdit, QPE/IME; handwrite, PinYinKeyBD;
  "---QLineEdit/QMultiLineEdit: def IMS=0x%4x, def IM=0x%4x" debug → 08-ime.
- Mouse factory (qwsmouse_qws.cpp): "*******  case Auto : QT_NO_QWS_MOUSE_AUTO
  ****", "case : QT_NO_QWS_MOUSE_PC/VFB", "**case : QT_QWS_NP1000**",
  "case : QT_QWS_OTHER", "----mouse transform point: x=%d, y=%d\n",
  "/mnt/ProgFS/QtPalmtop/Settings/pointercal", "Cannot open /dev/jz_ts (%s)",
  "---- write top-left x=%d, y=%d\n", "noah"
- Keyboard factory (qkeyboard_qws.cpp): "the keyboard is ----------QVFbKeyboard/
  Samsung/TTY/USB/Buttons/unsupported-------------------" (puts(), NOT qDebug);
  no Samsung/TTY handler classes exist (just labels); TTY routes to Usb handler
- VNC/remote: "Np1x00 Remote Client Close!", "Np1x00 Remote Desktop",
  "Np1x00 Remote Server Start!", "discardClient()",
  "##########cursor top Y:%d, cursor bot Y:%d#########"
- qrichtext: "(@QText Warning: Document not valid ( '%s' not allowed in '%s' #%d)"
- qfontfactoryttf_qws.cpp: vendor .rodata has its own __FILE__ string
  (debug printf added by vendor); file +336B over 3 fns
- misc debug: "lstat   error   for\t %s", " %d %d"
