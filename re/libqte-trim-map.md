# libqte.so.2.3.10 vendor-trim map (work ledger)

Goal: bit-exact reproduction of the vendor libqte.so.2.3.10 (6,342,115 bytes,
md5 e5a814485f49fa6e80a0f8606fb5773a) from the local qt-2.3.10 tree.

Oracle loop: `scripts/qt-iterate.sh <round>` → rebuild + compare-symbols +
map-symbols + compare-sections → reports in `re/reports/`.

## Baseline (round 0, config matched, no source trims yet)
- local 7,970,288 bytes; NEEDED libm/libz/libjpeg/libc ✓ matches vendor order
- FILE symbols: identical sets (247) ✓
- .init/.fini/.debug_* sizes identical (vendor crti/crtn via -B linkenv) ✓
- vendor-only symbols: 670 (vendor additions — RE targets)
- local-only: 4138 (~1.08MB — vendor removed code)
- size-diff: 622 (functions present in both, different bodies)
- .text: local 0x482590 vs vendor 0x393920 → real code removal, NOT symbol
  stripping; vendor .so has ZERO undef refs to dead classes → every kept file
  that referenced dead code was edited by the vendor.

## Config (matched so far)
configure -xplatform linux-mips-g++ -depths 16,24 -vnc -gif -system-zlib
-system-jpeg -no-xft -qconfig ""   (=> depths {1,16,24,32}, QT_BUILTIN_GIF_READER=1,
QT_LIBS_OPT="-lm -lz -ljpeg", no -tslib, QVFB+VNC on, jpeg/mng via system/none)
.buildopts/src Makefile: $(FT_OBJECTS) removed from QT_MODULE_OBJ (vendor has no
bundled freetype objects; QFontFactoryFT still compiled, FT_* left UNDEF, resolved
from apps' libfreetype.so.6 at runtime).
Link: mipsel-linux-gcc (NOT g++), -B build/qt-linkenv (vendor crti/crtn/crt1,
libc_nonshared.a, libc.so script, libz/libjpeg/libm symlinks to rootfs runtime
libs), -L rootfs usr/lib + lib. crtbeginS/crtendS + libgcc.a from prebuilt
toolchain (code verified identical to vendor's).

## Dead classes (zero vendor symbols) → gut .cpp (+ declarations for moc)
dialogs: QFileDialog(+Private, QFileListView, QFileListBox, QRenameEdit,
  QFDProgressDialog, QFDProgressAnimation, QFileIconProvider, QFilePreview),
  QWizard, QProgressDialog, QFontDialog, QPrintDialog, QInputDialog
workspace: QWorkspace, QWorkspaceChild, QWorkspaceChildTitleBar/Label/Button
network: QUrlOperator, QNetworkProtocol, QNetworkOperation, QFtp, QUrlInfo, QLocalFs
printing: QPrinter, QPSPrinter, QPSPrinterFontTTF, QPSPrinterFontJapanese
  (QPrinter impl lives in kernel/qprinter_qws.cpp — PARTIAL: 22 of its 37 symbols
   kept by vendor! kernel/qprinter.cpp kept unchanged.)
styles: QSGIStyle, QPlatinumStyle, QMotifStyle, QMotifPlusStyle, QInterlaceStyle,
  QCDEStyle  (QCommonStyle/QWindowsStyle/QCompactStyle KEPT)
widgets: QDial, QSplitter(+Handle), QRollEffect, QAlphaWidget, QSizeGrip,
  QSemiModal, QPicture(+QPictureIO), QDropSite, QDragManager
decorations: QWSWindowsDecoration, QWSBeOSDecoration, QWSKDEDecoration,
  QWSKDE2Decoration  (QWSDefaultDecoration KEPT=27, QWSHydroDecoration KEPT=15)
fonts: QFontFactoryBDF
NOTE: QDnsSocket/QDnsD/QDnsDomain/QDnsAnswer KEPT but QNetworkProtocol dead →
  vendor edited network/qdns.cpp (removed base class; small size-diffs -4/-16/-40).

## Kept-but-modified files (size-diffs / partial removals) — RE per function
qprinter_qws.o (15 local-only: QPrinter::{cmd,abort,setup,newPage,ctor,dtors}
  removed; 22 symbols kept — identify which), qdns.o, qdragobject.o (18 L-only +
  7 sizeD), qiconview.o (41 L-only + 36 sizeD — setNMScale etc.), qstring.o
  (201 L-only + 28 sizeD), qmultilineedit.o (19 sizeD — IME), qlineedit.o
  (13 sizeD — IME), qwsmouse_qws.o (17 sizeD + QNP1000T additions),
  qwindowsystem_qws.o (11 sizeD + sendMouseEvent/mouse_down/keys mods),
  qwsmanager_qws.o (orgPaintEvent 1048B + decoration registration mods),
  qapplication_qws.o (9 sizeD), qrichtext.o (12), qxml.o (16), qgfxraster_qws.o
  (16), qcolordialog.o (16 sizeD + drag removal), qkeyboard_qws.o (15 sizeD +
  QWSUsbKeyboardHandler/QWSPC101KeyboardHandler additions), qmetaobject.o
  (extended ctor/new_metaobject with QClassInfo), qobject.o (property system
  removed: property 15.8KB + setProperty 10.2KB), qtextcodec.o (4 sizeD, -6780),
  qimage.o (QImage::setText etc. removed), qwhatsthis.o (enterWhatsThisMode
  signature changed to (bool,int)? + moveStep), qstatusbar.o (5 sizeD —
  QSizeGrip removal), qdialog.o (5 sizeD — QSemiModal removal), qstyle/qcommonstyle
  (2 sizeD each), qfontdatabase.o (2 sizeD), qpainter.o (2 sizeD:
  qt_format_text, QBrush::setPixmap)

## Vendor-only additions (670 symbols) — RE via Ghidra (dumps in re/)
- qwsmouse_qws.cpp: QNP1000TPanelHandlerPrivate (ctor 392B, readMouseData
  1512B — /dev/jz_ts ts_event{status,x,y,pressure,pad} u16×5, 2048B buf,
  5-sample averaging, mouseChanged, (-100,-100) pen-up) + newMouseHandler
  factory: TPanel -> QNP1000T unconditionally
- qdir.cpp: nm_str_bin(const char*,const char*), isDirByOrgName, isFileByOrgName
- qclipboard*: QClipboardData (ctor/dtor/clear), clipboardData(),
  cleanupClipboardData(), mime-clipboard enabled (QT_NO_MIMECLIPBOARD undef!)
- qlineedit/qmultilineedit: bChooseIME, channel statics, pasteSpecial(QPoint),
  setDefInputMethods(ushort,ushort), slotCursorPosChange(int,int),
  setInputMethodEnable(bool), signalCursorPosChange(int,int)
- qwindowsystem_qws.cpp: sendMouseEvent mods (mouse_down, down_key/left_key/
  right_key rodata arrays 0x1035-38/0x103c-3f/0x1044-47)
- qwsmanager_qws.cpp: orgPaintEvent(QPainter*) 1048B
- qiconview.cpp: QIconViewItem::setNMScale(unsigned) + 36 sizeD
- qmetaobject: extended ctor (const char*,const char*,QMetaData*,int,
  QMetaData*,int,QClassInfo*,int) + new_metaobject(…QClassInfo*,int)
- qkeyboard_qws.cpp: QWSUsbKeyboardHandler(QString,bool),
  QWSPC101KeyboardHandler(bool)
- qdecoration: new_Hydro_WMDecorations global ctor keyed (vendor-only)
- qstring.cpp: __np1000_ghy_gbk_to_ucs GLOBAL const table in .rodata
  (GBK pairs b0e8,b1e8,... — currently unreferenced/dead data in vendor .so)
- qwhatsthis.cpp: enterWhatsThisMode signature change
- qtextcodec/qimage/qrichtext/qxml/qgfxraster: smaller variants (trim edits)

## Round log
- round 0: config matched (see above). reports/round-0* baseline.
- round 1a: gut dead .cpp files (list below) → rebuild → UNDEF-ref analysis
  gives exact cascade worklist.
- round 1b: gut dead-class declarations from headers (qt.h graph) + fix cascade
  in kept files (compiler-guided; vendor target shapes from size-diffs).

### Round 1a gut list (.cpp replaced by comment-only TU; originals in git eb19551)
dialogs/qfiledialog.cpp dialogs/qwizard.cpp dialogs/qprogressdialog.cpp
dialogs/qfontdialog.cpp dialogs/qprintdialog.cpp dialogs/qinputdialog.cpp
workspace/qworkspace.cpp
kernel/qpsprinter.cpp kernel/qurloperator.cpp kernel/qnetworkprotocol.cpp
kernel/qurlinfo.cpp kernel/qlocalfs.cpp kernel/qsizegrip.cpp kernel/qsemimodal.cpp
kernel/qpicture.cpp kernel/qdropsite.cpp kernel/qdnd_qws.cpp
kernel/qfontfactorybdf_qws.cpp
kernel/qwswindowsdecoration_qws.cpp kernel/qwsbeosdecoration_qws.cpp
kernel/qwskdedecoration_qws.cpp kernel/qwskde2decoration_qws.cpp
network/qftp.cpp
widgets/qdial.cpp widgets/qsplitter.cpp widgets/qeffects.cpp
widgets/qsgistyle.cpp widgets/qplatinumstyle.cpp widgets/qmotifstyle.cpp
widgets/qmotifplusstyle.cpp widgets/qinterlacestyle.cpp widgets/qcdestyle.cpp
