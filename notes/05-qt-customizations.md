# Vendor Qt source customizations inventory

Authoritative per-round evidence chain: [../re/libqte-trim-map.md](../re/libqte-trim-map.md).
Ghidra decompile dumps: [../re/](../) (libqte-*.c). Status as of round 1h.

## Already in tree (2020 "Patched" commit — verified/reconciled against vendor)
qiconview (bufferedPaintEvent+backBuffer, updateItemContainer removeLast),
qwindowsystem_qws (catchSegvSignal SIGSEGV handler; QWSInputMethod/QWSGestureMethod
fwd decls — NOTE: QWSInputMethod symbols EXIST in vendor → that decl was real),
qstring.cpp (local8Bit/fromLocal8Bit via QTextCodec::codecForLocale),
qlistview sizeHint (10→4, 140→30), qtoolbutton sizeHint (32→24, 16→14),
qtabbar/qpopupmenu/qwindowsstyle (pixmap() vs pixmap(Small,Normal), virtuals,
updateArrowButtons move), qmenubar (virtuals, #if 1 menuContentsChanged),
qcommonstyle (#if 1 draw_menu_bar_impl), qvaluestack (this->), qcstring.h (#if 0),
qconfig.h ("// Everything" — replaced by our reconstruction), qmodules.h (regen),
(int)->(long) casts, qvfbview cast, configure-noah.sh.
2020 patch rejects (.rej: include/qcstring.h.rej, qiconview.h.rej,
qwsdecoration_qws.h.rej) = evidence of further vendor deltas — INSPECT.

## RECONSTRUCTED & size-exact (rounds 1b–1h) ✓
- qclipboard_qws.cpp: QClipboardData (src@0, QPixmap transferred[2]@4/20,
  tindex@36; alloc 0x28), clipboardData(), cleanupClipboardData(), owner/
  setupOwner (QWidget "internal clibpoard owner" [vendor typo!]); CHECK_PTR
  at vendor line 173 (comment padding); data()/setData() live.
- qclipboard.cpp: removed vendor-excluded text()/text(QCString&)/setText()
  (would multiply-define vs qws versions).
- qcolor_p.cpp: nothing (QT_NO_COLORNAMES define kills rgbTbl/rgb_cmp).
- qimage.cpp: nothing (QT_NO_IMAGEIO_PPM define kills pbm trio+registrations).
- qwsmouse_qws.{h,cpp}: xoff/yoff in QCalibratedMouseHandler +
  QWSPointerCalibrationData (@+0x50/54 — shifts subclass members +8);
  pointercal "/mnt/ProgFS/QtPalmtop/Settings/pointercal" 9-int format;
  transform = (p.x*a+p.y*b+c)/s − xoff + qDebug; getCalibration copies
  cd->xoff/yoff; handleMouseData left-button-only; QNP1000TPanelHandlerPrivate
  (full: /dev/jz_ts, JZ_TS_EVENT{status,x,y,pressure,pad}, pressure!=0=down,
  5-sample moving avg, MOVE_LIMIT²=10000, skip (distSq<5 && skip<3),
  transform always, pen-up → (-100,-100)); factory qDebug case markers
  ("*******  case ... ****"), TPanel→NP1000T + "QT_QWS_OTHER" double-print,
  mouseConfig table (already exact).
- qkeyboard_qws.cpp: factory puts() markers per type; TTY→
  QWSUsbKeyboardHandler(device,TRUE); USB→(device,FALSE); default
  puts(unsupported)+qWarning; PC101 ctor(bool)→shift@0x24 + new bool
  metaKey@0x27 (caps→@0x28 = restoreLeds LED_CAP source); Tty/Samsung ctors
  base(FALSE); Usb readKeyboardData: packed {type,code} filter (skip
  0x10011/0x40004/0), KEY_ENTER 0x1c→0x60, arrows→processKeyEvent(0,
  Qt::Key_*,0,value,false)+return, shared tail (value==0→|=0x80,
  doKey(code&0xff)) — register-local code chain.
  VT machinery (vtSwitchHandler, VTSWITCHSIG=SIGUSR2=17, vtActive/vtQws/
  kbdFD statics, Tty VT_PROCESS setup) was ALREADY in tree = matches vendor
  exactly (0x1ec).

## RECONSTRUCTED round ime11–14 (2026-12-11)
- qwidget.cpp QWidget::event (−60 → −8, commit bdbb7d5): vendor KeyPress
  loop @0x2ec2a0 replaces `if (acc || top) break;` with:
  `if (acc && top) break;` / `if (!acc && !top) {parent-walk+accept;
  continue;}` / else F-key filter: `key==Key_F32(0x104f)→return FALSE;
  key<Key_F1(0x1030)→break; return key>=Key_F21(0x1044)`. Truth table
  (acc,top): (1,1)→TRUE, (0,0)→walk, else→filter. Vendor codegen: acc
  extracted to a0 (srl 8/andi 1, kept live), both top-level tests merged
  into shared block @0x2ec310 w/ `bnez a0` dispatch, `ori v0,a1,0x100`
  (accept) in bnez delay slot; F-key block instruction-identical to ours.
  Residual −8B = our gcc duplicates the top test per path instead of
  merging (2 insns) — byte-exact-phase item. Also: default-path delay
  slot vendor `move a1,s1` (+4B) = pure scheduling artifact, not
  reproducible from source. Case-table analysis: all 21 non-default case
  bodies size-identical; jump table 74 entries, default body ×52.
- isTopLevel() = [w+0x3c]&1 bitfield test (inline); isAccepted() =
  e[0x15] byte (word@0x14, accept = |=0x100); parentWidget() = [w+0xc].
  KeyPress vtable slot 268, KeyRelease 272, mouseMove 260, focusIn 276.
- KeyPress case entry (Backtab/Tab → setReason(Tab)/focusNextPrevChild/
  resetReason, `if (res) break`) matches vendor 1:1 (both sides identical).

## RE targets remaining (dump files in ../re/)
### IME group — dumps: libqte-ime.c; architecture: 08-ime-architecture.md
STATUS ime1–10 (commits c403132/16fe099/4170f8f/a175931): widget-side
reconstruction DONE — members, qcopReceive, slotCursorPosChange,
setDefInputMethods, focusIn/Out announce, blink dedup, mousePress
showInputMethod announce (both classes size-exact), paintEvent/
paintCell CursorLastTopY/BotY reporting (−36/+120), dtor
hideInputMethodFocusOut, recalcIM rlen. Remaining widget deltas:
stringShown −40, clear −24, setText/validateAndSet +12, mapFromView −12,
pickSpecial −12, textWidth −8, textLine −4, imComposeEvent −20,
slotCursorPosChange +8, QWidget::event −8 (above). QWSServer IM side
(sendIMEvent/updateClientCursorPos/QWSInputMethod) still open.
- qlineedit.cpp: focusInEvent (vendor 1352 vs ours 220: QCop registration
  QCopChannel("QPE/QLineEdit") static@data+0x4aa4, disconnect+connect
  received→qcopReceive, QDataStream{short@0xc2}→send("QPE/IME",
  "setInputMethods(unsigned short)"), second send with short@0xc4 →
  "…short)" string@0x4dbef8 region, readonly/no-IME branch → 2-arg send
  "…InputMethod()"@0x4dbe54; members: d@0xa0, cursorOn@0xb8, shorts@0xc2/
  0xc4, flag@0xc6; bChooseIME static; +qcopReceive, slotCursorPosChange,
  signalCursorPosChange, cursorPosition, xPosToCursorPos, setCursorPosition;
  PMF count vendor 15 vs ours 11 (+4 slots/signals)
- qmultilineedit.cpp: same pattern (focusInEvent vendor 1216 vs ours 172;
  PMFs 27 vs 24; +qcopReceive, slot/signalCursorPosChange(int,int),
  cursorPosition(int*,int*), getCursorPosition, pixelPosToCursorPos,
  setCursorPosition(int,int,bool), static xPosToCursorPos(QString&,
  QFontMetrics const&,int,int,int), setDefInputMethods(ushort,ushort),
  setInputMethodEnable(bool) [vendor symbols]; debug "---QMultiLineEdit: def
  IMS=0x%4x, def IM=0x%4x"
- qwidget.h/cpp: +2 slots/signals (PMFs 39 vs 37): hideInputMethod(),
  hideInputMethodFocusOut() (strings exist; function symbols not yet located
  — maybe inline/static or named differently)
- qwindowsystem_qws.cpp: QWSServer::sendIMEvent(IMState, QString const&,
  int, int), updateClientCursorPos() (vendor-only); QWSInputMethod class
  (mouseHandler/setMicroFocus/reset/ctor/dtor — vendor-only)
- statics: bChooseIME ×2 (.bss, QLineEdit+QMultiLineEdit TUs), channel statics

### doKey (qkeyboard_qws.cpp) — dump: libqte-keyboard.c
Vendor 2460 vs ours 1836: 66-entry jump table (keys 0x1c–0x5d) via
gp-relative table @rodata+0x1e10 (entries = gp-offsets; target = gp+entry);
toggles 5 bools (0x24-0x28); modifiers@0x30 setup (0x20/0x10 bits); new
static @data+0x3e44 checked in arrow path; keyMap() calls; extended
(0x2c)==1 special-casing for 0x67 (Up→...).

### Other files (sz-diff counts, round 1h)
- iconview/qiconview.o: 29 diffs, vendor ~2KB larger (paintItem +436,
  keyPressEvent +368...) — vendor edits beyond setNMScale
- kernel/qrichtext.o: 12 diffs (parseOpenTag +604 vendor, map_insert +532
  vendor, parseHTMLSpecialChar ours +384...) + warning string change
- xml/qxml.o: 16 diffs (+260 net; ~QXmlAttributes vendor 872 vs ours 352!
  parseElementAttribute ours +564, entityExist ours +488, parseEntityDecl
  vendor +468)
- tools/qstring.o: 15 diffs, vendor +408 (GBK-adjacent? __np1000_ghy_gbk_to_ucs
  table lives in .rodata, unreferenced)
- qgfxraster_qws.o: 20 diffs (+220; QVNCServer::sendHextile g_buffer,
  readClient ours +100)
- qwindowsystem_qws.o: 11 diffs + orgPaintEvent (1048B vendor-only,
  QWSManager) + sendMouseEvent statics (mouse_down bss; down_key/left_key/
  right_key rodata 4×u32: 0x1035-38/0x103c-3f/0x1044-47)
- qdir.cpp: nm_str_bin (global T), isDirByOrgName/isFileByOrgName (local t,
  between rootDirPath and isRoot)
- qtranslator.o +364 vendor; qtextview.o +540 vendor; qfontfactoryttf +336
- qwhatslist.o: enterWhatsThisMode signature change (L-ONLY in ours)
- qpopupmenu/qmenubar: non-virtual thunk diffs (_ZThn184_*) — layout-related
- __np1000_ghy_gbk_to_ucs: GLOBAL const GBK table in .rodata, currently
  unreferenced (find defining TU; likely qstring/codec-adjacent)

## 2020 artifacts pending inspection
- *.rej files (qcstring.h, qiconview.h, qwsdecoration_qws.h) — vendor deltas
- QIconView bufferedPaintEvent etc. — verify each 2020 change against vendor
  binary (some may be 2020 inventions, e.g. SIGSEGV handler?)
