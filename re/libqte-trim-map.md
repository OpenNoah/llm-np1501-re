# libqte.so.2.3.10 vendor-trim map (work ledger)

Companion to [../notes/](../notes/README.md) — this file is the authoritative
per-round evidence chain; topic summaries live in notes/04/05/09.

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

### Round 1b (2026-12-11): strategy pivot — define-driven trim replaces gutting
Round 1a's 32-file .cpp gutting was REVERTED (`git checkout 1d0c63e~1 -- src/`);
the vendor's real mechanism is qconfig defines: every dead feature in vanilla
2.3.10 is gated by `#ifndef QT_NO_*` in BOTH header and .cpp (verified per-file:
qfiledialog.cpp=QT_NO_FILEDIALOG, qwizard.cpp=QT_NO_WIZARD, qurloperator.cpp /
qnetworkprotocol.cpp / qlocalfs.cpp=QT_NO_NETWORKPROTOCOL, qftp.cpp=
QT_NO_NETWORKPROTOCOL_FTP, qprinter.cpp / qprinter_qws.cpp / qpsprinter.cpp=
QT_NO_PRINTER, qsizegrip/qsemimodal/qpicture/qdropsite/qdnd_qws=their own gates,
decoration .cpps=QT_NO_QWS_*_WM_STYLE, styles=QT_NO_STYLE_*, qdial/qsplitter/
qeffects=own gates). No source removals, no header surgery, allmoc stays sane.

New src/tools/qconfig.h (27 defines): QT_NO_PROPERTIES, QT_NO_DRAGANDDROP,
QT_NO_UNICODETABLES, QT_NO_IMAGE_TEXT, QT_NO_STYLE_{MOTIF,PLATINUM,CDE,SGI,
MOTIFPLUS,INTERLACE}, QT_NO_BDF, QT_NO_PICTURE, QT_NO_NETWORKPROTOCOL,
QT_NO_NETWORKPROTOCOL_FTP, QT_NO_SEMIMODAL, QT_NO_SIZEGRIP, QT_NO_DIAL,
QT_NO_SPLITTER, QT_NO_EFFECTS, QT_NO_WIZARD, QT_NO_WORKSPACE,
QT_NO_INPUTDIALOG, QT_NO_FONTDIALOG, QT_NO_PRINTER,
QT_NO_QWS_{WINDOWS,KDE,KDE2,BEOS}_WM_STYLE.
qfeatures.h cascades: NETWORKPROTOCOL→FILEDIALOG, PRINTER→PRINTDIALOG,
SEMIMODAL→PROGRESSDIALOG (so those two need no explicit define).
Vendor-shape confirmations: QDialog ctor −4B / setSizeGripEnabled+resizeEvent
=8B / isSizeGripEnabled=8B ⇐ QT_NO_SIZEGRIP on vanilla sources.

src/tools/qglobal.h:471 — REMOVED the `#ifdef _WS_QWS_ / #define
QT_NO_MIMECLIPBOARD` force-define (vendor libqte HAS QClipboard::
setData/data/setText/pixmap/pixmap()/setImage/image ⇒ MIMECLIPBOARD ON).

#### qclipboard reconstruction (both TUs un-dormant now)
- src/kernel/qclipboard_qws.cpp: the `#if 0` block (owner/cleanup/setupOwner/
  QClipboardData/clipboardData/cleanupClipboardData) IS vendor code, verified
  fn-by-fn vs disasm 0x1bcc60–0x1bd55c:
  * layout: src@+0, QPixmap transferred[2]@+4/+20 (sizeof(QPixmap)=16, ctor
    calls via GOT loop), tindex@+36, alloc size 0x28;
  * ~QClipboardData: `delete src` (vtable[1]) + reverse member-dtor loop;
  * clear(): `delete src; src = 0;`;
  * cleanupClipboardData(): `delete internalCbData; internalCbData = 0;`
    (D1+operator-delete expansion, no D0 symbol — nonvirtual dtor);
  * clipboardData(): new(0x28)+C1+CHECK_PTR+qAddPostRoutine(cleanupClipboardData);
    CHECK_PTR immediate `li a2,173` ⇒ vendor source line 173 — 2-line comment
    padding added so CHECK_PTR lands on 173 again;
  * setData(): clipboardData(); setupOwner INLINED (operator new(0x9c) →
    QWidget(0, "internal clibpoard owner"@data+0x644, 0) → global owner@data+
    0x3ba4 → qAddPostRoutine(cleanup@0x1bcc60; addr-delta 0x1d4 to
    cleanupClipboardData@0x1bce34 matches exactly); then delete d->src;
    d->src = src; tail-jalr dataChanged();
  * __FILE__ string in vendor = "kernel/qclipboard_qws.cpp"@data+0x628 ✓ our
    relative-path build matches; "plain"@+0x620 ✓.
- src/kernel/qclipboard.cpp: REMOVED text()/text(QCString&)/setText() defs —
  vendor qclipboard.o region (0x2393f0+) has only {setPixmap,pixmap,setImage,
  image,ctor,dtor}; the trio would multiply-define vs qclipboard_qws.o and
  needs QTextDrag. QImageDrag ctor/decode/canDecode are NOT drag-gated ⇒
  remaining functions compile with QT_NO_DRAGANDDROP. `QDragObject : public
  QObject, public QMimeSource` (multiple inheritance) explains the +0x24
  upcast in setPixmap's setData call.
- CHECK_NULL/CHECK_STATE/CHECK_RANGE/CHECK_MATH all ON in our build
  (qglobal.h:536 `#if !defined(NO_CHECK)`; our flags carry -DNO_DEBUG only) —
  matches vendor (qt_check_pointer calls present in vendor .so).

### Round 1c (2026-12-11): qcolor/qimage gates
- +QT_NO_COLORNAMES: kills rgbTbl(5256B)/rgb_cmp(36B)/~657 X11 color-name
  strings; vendor qt_get_rgb_val = 8B stub ✓ (qcolor_qws.cpp caller keeps
  working against stub).
- +QT_NO_IMAGEIO_PPM: kills read_pbm_image(2784B)/write_pbm_image(2564B)/
  read_pbm_int(300B) + six defineIOHandler registrations in
  qt_init_image_handlers (v=404 vs l=688 ✓). XBM/XPM/BMP handlers KEPT by
  vendor (no L-ONLY for read_xbm/write_xbm).
- C.n uid-shift artifact documented (see notes/09-re-tooling.md): not code diffs.
- Vendor slot/signal additions found (QLineEdit +4, QMultiLineEdit +3,
  QWidget +2 PMFs) → IME/QCop headers to reconstruct (round 1d+).

### Round 1d/1e (qwsmouse) results + micro-diff findings
Round 1d (build 6,310,042; sz-diff 389; same-size 12890):
- NP1000T: 13/14 symbols size-EXACT (ctor 0x188, dtors 0xc0/0xa8/0xa8,
  vtable 0x50, moc stubs); readMouseData +24B (fixes: vendor read-loop shape
  `if (n<1) break; mouseIdx += n; while (mouseIdx < size)` lets gcc prove the
  processing-while entry check redundant on the normal-exit edge — check
  survives only on the break path as {mouseIdx<10 → surplus(s8=0) else
  processing}; vendor processing loop = plain while like ours).
- handleMouseData/getCalibration/calibrate/ctors/setFilterSize/clearCalibration/
  newMouseHandler: ALL size-exact now (button-line removals + xoff/yoff +
  factory qDebug cases + NP1000T case confirmed).
- transform: vendor = `(p.x*a + p.y*b + c)/s - xoff` (divide by s, subtract
  AFTER — ghidra precedence misread fixed; first mult = x*a). Fixed.
- readCalibration: vendor frame 160B = zeroed stack temps for fields 8-9
  (xoff/yoff) then copy to members — fixed via temp form (same gcc 4.1.2).
- writeCalibration: vendor +8B = one extra callee-saved reg pair (s4) —
  pure regalloc noise, revisit at byte-exact stage.
- sendFiltered: +4B = our extra `move s7,zero` (ignore/pos init alloc) —
  deferred micro-diff.
diff-fn.py: normalized single-fn differ (gp-slot/GOT resolution, branch
targets → raw insn indices, --dump mode). NOTE: idx values carry constant
+2 offset vs true insn index (objdump parse) — consistent across V/L.

### Round 1f (qkeyboard_qws): vendor reconstruction batch
Factory (newKeyboardHandler) — vendor = if/else chain (same order as ours:
Buttons, QVFbKeyboard, USB, TTY, Samsung) with puts() markers per case:
"the keyboard is ----------X-------------------" (puts, NOT qDebug);
USB → new QWSUsbKeyboardHandler(device, FALSE); **TTY → new
QWSUsbKeyboardHandler(device, TRUE)** (Tty class kept but never constructed);
default → puts(unsupported) + qWarning("Keyboard type %s:%s unsupported")
(both!); Buttons case gated (YOPY/CASSIOPEIA undefined → puts + handler=0).
PC101: ctor now (bool shiftInit) storing @0x24; NEW bool member metaKey@0x27
(before caps → caps moves to @0x28 — explains restoreLeds reading @0x28 with
LED_CAP mask 0xfb unchanged). Ctor store order: bytes 0x24-0x28, ints
0x2c/0x34/0x38 (modifiers@0x30 NOT zeroed — vendor init list omits it, ours
did too). Tty/Samsung ctors: : QWSPC101KeyboardHandler(FALSE). Usb ctor:
(QString, bool ttyMode) : base(ttyMode); layout fd@0x3c/lastPress@0x40 =
ours ✓.
Usb readKeyboardData: vendor filters packed {type,code} u32 (struct field
"typecode"): skip 0x10011 (EV_SW/1), 0x40004 (EV_MSC/MSC_SCAN), 0 (EV_SYN);
code==0x1c (KEY_ENTER) → 0x60 → shared doKey tail; arrows 103/105/106/108 →
processKeyEvent(0, Qt::Key_Up/Left/Right/Down=0x1013/0x1012/0x1014/0x1015, 0,
value!=0, false) + return; tail: value==0 → code|=0x80; doKey(code & 0xff).
Already-matching (verified, no action): vtSwitchHandler (ours 0x1ec = vendor
exact; VTSWITCHSIG=SIGUSR2=17 ✓; statics vtActive=true/vtQws=0/kbdFD=-1 =
vendor .data/.bss ✓); Tty ctor VT setup (VT_PROCESS relsig/acqsig=17,
VT_GETMODE/SETMODE/GETSTATE, termios CREAD|CS8=0xb0, iflag=5, VMIN=1,
baud 9600=0x2580, default "/dev/tty0" ✓); Tty dtor; Samsung default
"/dev/keypad/0" + warning ✓; arrows Qt::Key_* constants ✓.
DEFERRED (byte-exact stage): Tty ctor +4B, Samsung ctor +4B, doKey +624B
(vendor rewrite: 66-entry jump table for keys 0x1c-0x5d via gp-rel table
@rodata+0x1e10, toggles 5 bools, modifiers@0x30 setup, new static @0x543e44,
keyMap() calls), Usb readKeyboardData exact shape, readMouseData +24B
(gcc entry-check proof difference), writeCal +8B (regalloc), sendFiltered
+4B (alloc).

### NAS xLab archives (user-directed)
Linux/Noah/Archive/xLab/, from noah-repo:
- NP1300-sys-for-xLab.7z (588,745,182 B) — NP1300 system source (vendor's
  EARLIER device — matches toolchain DWARF /home/zhaoyf/cvs/np1300/)
- xLab-np-v0-0-5.tar.bz2 (230,467,422 B) — older xLab-np v0.0.5
Both downloading to np1501/vendor-arch/ (gitignored). Contains vendor
headers — earlier device, may not match np1500/1501 exactly.

---

## Current status (round ime45 + mt1, 2026-12-12)

Per-round detail lives in [../notes/05-qt-customizations.md](../notes/05-qt-customizations.md)
(ime1–45 sections, newest on top) and ../notes/04-qt-build-config.md (MT
build mechanics). Summary:

- **non-MT libqte.so.2.3.10**: our file size == vendor (6,342,115 B);
  size-diff **69**, same-size **13,558**, v-only/l-only **99/99**
  (residual v/l-only = C.n uid noise + moc statics).
- **MT libqte-mt.so.2.3.10** (qt-2.3.10-mt @dd5695f): our 6,369,600 B vs
  vendor 6,369,248 (Δ +352); mt1 size-diff **73**, same-size **13,652**,
  v/l-only 100/100. 15 of the non-MT parked diffs resolved by cgraph luck
  in MT; 19 MT-unique (biggest: QFont::insertSubstitution +224 — vendor
  MT smaller than vendor non-MT with fewer call sites; codegen under
  _REENTRANT, parked).
- **All 69 remaining non-MT diffs call-verified semantic-equal**
  (callcmp2.py stub-resolving call-multiset diff + jalrscan2.py jalr
  counts): zero semantic deltas remain — parked as gcc layout/regalloc/
  tail-dup coin-flips for the byte-exact convergence phase. Heavy hitters:
  setExtensionType +156, balance +104, sendMouseEvent +64, readDirEntries
  +36, setMainWidget +36 (flips −36 in MT), sendMaxWindowRectEvents +32
  (resolved in MT), QMap[] +28, ...
- Toolchain: stub-resolver breakthrough (dynsym index in `li t8` delay
  slot), callcmp2/jalrscan2/normalize/replica-compile methodology — all
  in ../notes/09-re-tooling.md.
- Runtime-correctness: freetype.h FT_Bitmap_Size completed to 16-byte
  freetype-2.x layout (ime44).
- Oracle scripts: qt-iterate.sh (non-MT), qt-iterate-mt.sh (MT).
  Latest reports: re/reports/round-ime45-* and round-mt1-mt-*.

## Next phase
opie (../notes/06-opie.md): pin the vendor fork commit inside
[10e016065, 5c5fb4f4c) via libopiecore2 symbol diffs; build window tree;
compare vs vendor QtPalmtop libs; then byte-exact convergence for
libqte (both variants) + opie.
