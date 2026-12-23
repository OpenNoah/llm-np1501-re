# Vendor Qt source customizations inventory

Authoritative per-round evidence chain: [../re/libqte-trim-map.md](../re/libqte-trim-map.md).
Ghidra decompile dumps: [../re/](../) (libqte-*.c).
Status as of round ime45 (2026-12-12): non-MT size-diff 69 / same-size 13558;
MT (qt-2.3.10-mt) mt1: 73 / 13652. All remaining diffs call-verified
codegen — see the ime44/45 + batch-verification section below.
Newer: the function audit of 2026-12-23, next section.

## Function audit of the whole library (2026-12-23)

Every exported and file-local function of `libqte.so.2.3.10` compared with
addresses, strings and constants resolved (`tmp/work/qteaudit/qd.py`), so a
different literal or data reference shows up, not only a different size.

11600 functions pair up. Identical: 11378 before, 11559 after; 41 differ, all
of them register allocation (table below). The 2181 data objects are
identical. Exported and imported symbols are unchanged.

### Real differences found (all fixed)

| where | vendor | ours was | effect |
|---|---|---|---|
| `QVNCServer` ctors | port 55500 (+ display id) | 5900 | VNC clients must connect to port 55500 |
| `QVNCServer::checkFill`, 32 bpp | compares 16-bit pixels (`sendHextile` has already converted the tile) | 32-bit pixels, read twice the tile | tiles could be sent as one colour or raw wrongly |
| `init_display` (qapplication_qws) | default font "noah" 16 | "helvetica" 10 | font of programs that set none |
| `QTable::paintCell` | grid pen `midlight()` | `mid()` | lighter grid lines |
| `QLineEdit::focusInEvent` | sends nothing on window re-activation after the user picked an input method | sent `hideInputMethod()` | the input panel closed |
| `QIconViewItem::calcRect` | no 2-pixel margin | margin | fixed before, 4b2c3d1 |

`QWidget::event` now calls `accept()` before moving on as the vendor does; no
practical effect.

`QWSPointerCalibrationData` and `QCalibratedMouseHandler` hold a
`QPoint offset`, not `int xoff, yoff` (same layout). The QPoint constructor
is the "inline ctor zeroing xoff/yoff" noted in opie-vendor's `calibrate.h`.
`calibrate.cpp` sets `np1000cd.offset = np1000Off;`; its constructor is now 8
bytes longer than the vendor's (12 shorter before).

### How gcc 4.1.2 leaks the source into the code

- Register and operand choice depends on declaration numbers (DECL_UID). The
  result repeats with the prime sizes of gcc's hash tables (251, 127).
- With 14 more declarations inside `class QWidget`, most units that include
  `qwidget.h` match completely. What the vendor's 14 are is unknown; ours are
  an anonymous enum, visible only in the library build (`QT_NO_QWS_SNAP`).
  Enabled for programs: libopieui2 644 -> 649 of 649 compared functions, but
  libqpe 1881 -> 1878 of 1957 (9 gained, 12 lost; its sources were matched
  with the old header). Left off there; worth trying per program.
- Some units needed one or two more declarations: a header that is otherwise
  not used, marked in the source. That is a stand-in, not a finding about the
  vendor's includes.
- The order in which functions are emitted does **not** depend on the numbers,
  only on source order and on which function is referenced first
  (`ordo.py UNIT`, `side.py UNIT 0`). The unmodified units compared have the vendor's
  order. It gave the true place of `isFileByOrgName` and
  `QIconViewItem::setNMScale`. Still different in order: qwidget, qgfxraster,
  qlineedit, qmultilineedit, qframe, qtooltip.

### Residues (41)

| functions | difference | why it is not a source difference |
|---|---|---|
| 28 of 38 in qgfxraster_qws.cpp (`QGfxRaster`, `QGfxTransformedRaster`, `QGfxVNC<32>`, `QVNCScreenCursor::set`, `QVNCServer::sendHextile`) | registers, operand order, register copies | each is identical to the vendor's at some declaration count between 0 and 400, but no count suits all |
| `drawMidThickPolyline<32>`, `drawMidThickLine<1>`, `<24>`, `blt<1>`, `<24>`, `<32>`, `drawLine<24>` | same instructions, other registers, operand order or stack slots | no count found; same template text as the depths that match |
| `drawLine<16>`, `fillRect<16>`, `QGfxTransformedRaster<16>::processSpans` | as above plus a few register copies (one doubled branch in processSpans) | no count found; calls and all other instructions are the same |
| `QLineEdit::setText` | registers, one merged block | identical with other extra headers |
| `QWidget::focusNextPrevChild` | operands of one `beq` swapped | identical with other extra headers |
| `QSharedMemoryManager::internal_free` | operands of a `beq` and an `addu` swapped | identical with other declaration counts |

Two of these matched before the audit and do not now: `setText` and
`QGfxRaster<1>::drawPolyline`.

Run: the vendor's VLE under qemu-user with this library and with the vendor's,
three example circuits through the regression script of note 16: every paint
call, the canvas and the model state are the same. The thread-safe build
(`libqte-mt`) compiles; its functions were not compared. Not run: the device,
the VM, and the changed parts themselves (VNC, QTable grid, input method focus).

## Glyph bearingy (2026-12-19) — qt-2.3.10@ee1abb2

`QRenderedFontFT::render` stores `bearingy = (horiBearingY + 63) / 64` in
the vendor (+63, and the signed-division +126 fix-up at 0x1e4814/0x1e49bc);
vanilla truncates. Glyphs with a fractional bearing were drawn one pixel
low (found on the SciCal display: "8" and "15" moved, "0" did not).
Behaviour fix; render is now identical apart from instruction order. VM:
vendor image + only our libqte gives SciCal screens identical to the
vendor; VLE 10 screens identical.

## String-set pass (2026-12-19) — qt-2.3.10@74d59a4, b2db4e1

fdiff normalises addiu immediates, so changed literals in otherwise equal
functions were invisible. Compared the set of `.rodata` strings, vendor vs
ours (`rostr.py`):
- `QApplication::font()` fallback is `QFont("noah", 16)` (74d59a4). The
  comment sits on the same line so CHECK_PTR's `__LINE__` stays 1258.
  Behaviour: the default application font. Now IDENTICAL.
- `QVNCServer::discardClient` prints "Np1x00 Remote Client Close!"
  (vendor rodata 0x4cf430); debug output only. IDENTICAL.
- `QLineEdit`/`QMultiLineEdit::qcopReceive` compare with the inline
  `qstrcmp("lit", msg.data())` (the NULL path computes 0 - literal, the
  negu at 0x376914). Behaviour unchanged; fdiff 91 -> 8 each, only the
  bChooseIME data offset remains.
libqte's string set now differs only in the qvaluelist.h assert path.
VM: the 10 VLE screenshots are identical to the vendor's.

## Audit fix pass (2026-12-16) — libqte debug-output + menu-icon + validateAndSet (qt-2.3.10@32f01b3, 34f37c5)

The 2026-12-15 audit's five libqte same-size callee differences (qt-opie.md §2b), fixed and
**link-verified by a full libqte rebuild** (libqte.so.2.3.10, 6,342,127 B = vendor +12 B;
NEEDED identical to vendor; export count 12370 = vendor):
- `QVNCServer::readClient`: qDebug→puts ("Read client init message"; vendor puts @0x16f8cc).
- `QVNCServer::setPixelFormat`: qDebug×2→printf×2 with explicit `\n` (vendor 0x4cf464/0x4cf490).
- `QWSServer::newMouseHandler`: the five "*******  case ... ****" markers qDebug→puts (vendor
  0x4d3000..0x4d30ac); "Mouse type %s unsupported" stays qDebug (vendor keeps it).
- `QPopupMenu::updateSize` + `QWindowsStyle::popupMenuItemHeight`: `pixmap()`→
  `pixmap(QIconSet::Small, QIconSet::Normal)` (vendor Size=1, Mode=0; a0=sret, 0x38a144 /
  0x3cc184). Sizes now 3632/492 = vendor (were 3624/484). drawPopupMenuItem already used
  pixmap(Small,…) via ime37; these two were the stragglers of that alignment.
All five now match the vendor's size AND callee profile (readClient puts×1+qDebug×3;
setPixelFormat printf×2; newMouseHandler puts×5+qDebug×1; updateSize/popupMenuItemHeight
each pixmap(Size,Mode)×2).

A sixth fix followed from decoding the audit's other two §2b leads. `QLineEdit::
validateAndSet` (`34f37c5`) is a REAL logic diff, not codegen: the vendor rejects
over-length input — `if (maxLength() < newText.length()) return FALSE` before forceIMEnd
(0x32f210: sltu of maxLength against newText.d->len@+12) — while our reconstruction
truncated it. Added the guard; rebuilt + verified the guard is structurally identical to
the vendor and validateAndSet's callee profile now matches on every count (maxLength 2 was
1, minMark 7, maxMark 6 was 7, repaintArea 1 was 2 — the early return collapsed the extra
tail-duplication). `QGfxRaster<24,0>::fillRect` needed NO fix: the audit's "extra inClip"
was wrong (both have inClip×2); the real diff (QColor::alloc×3 vs ×1) is an idempotent
depth-24 truecolor RGB→pixel conversion (codegen).

**NOTE — the screen backends are NOT separate objects.** `qgfxraster_qws.cpp` `#include`s
`qgfxlinuxfb_qws.cpp` / `qgfxvfb_qws.cpp` / `qgfxvnc_qws.cpp` / `qgfxtransformed_qws.cpp`
(lines 5865-5905, under the `QT_NO_QWS_VFB`/`_VNC`/`_TRANSFORMED` guards), so they compile
into `qgfxraster_qws.o` as ONE translation unit and see its static `optype`/`lastop`/
`SWCursorData` directly (linuxfb's `static dummy_optype` is shared with vnc via include
order — linuxfb is #included at 5865, vnc at 5889). Compiling `qgfxvnc_qws.cpp` *standalone*
fails (no qgfxraster context), but that is not how it is built. **Do NOT add the backends to
`OBJECTS_kernel`** — that duplicate-defines e.g. `QVNCScreenCursor::move` (link error). The
driver table in qgfxraster_qws.o (`"LinuxFb"`/`"VNC"`/`"QVFb"`/`"Transformed"` →
`qt_get_screen_*`) is self-contained. The vendor .so's `optype`/`lastop`/`dummy_*` are qgfxraster's
statics (LOCAL .bss @0x543398-0x5433a8), shared with the #included backends.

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

## RECONSTRUCTED round ime44/ime45 (2026-12-12) — FT_Bitmap_Size + paintCell arrow

### ime44 (qt-2.3.10@35bdc51) — freetype.h FT_Bitmap_Size completed
Tree's bundled freetype.h had the truncated 4-byte struct
`{FT_Short height; FT_Short width;}`. Real freetype 2.x (device runs
libfreetype.so.6.3.16 = 2.3.5): `{height, width, FT_Pos size,
FT_Pos x_ppem, FT_Pos y_ppem}` = 16 bytes. Evidence: vendor
QFontFactoryFT::get() scans available_sizes[] with stride 16
(addiu a3,a3,16 / sll v0,t4,0x4), width@+2/height@+0 — same field
offsets, 16-byte stride. RUNTIME-CRITICAL fix (our stride-4 scan would
read garbage strikes on device). No size change; get() −24 residual =
regalloc (frame 56-vs-48). FT_FaceRec/FT_SizeRec/etc. verified
consistent (render/load/get offsets all match vendor).

### ime45 (qt-2.3.10@852947c) — paintCell word-wrap arrow REMOVED
Vendor QMultiLineEdit::paintCell has NO arrow drawPixmap:
  if ( !r->newline && BREAK_WITHIN_WORDS )
      p.drawPixmap( x + wrow - d->lr_marg - d->marg_extra, yPos, d->arrow );
deleted (vendor function: no [d+44] wrappolicy check, no [r+8] newline
load, no d->arrow blit). yPos is constant 0 in paintCell (never
modified) — explains y=0 in compiled drawText/arrow on both sides.
paintCell EXACT: 0xe38, 910-insn histogram identical, 73 jalrs.
Note: local static calls (tabStopDist) use GOT16+LO16 (`lw t9,slot;
addiu t9,t9,off; jalr`) in BOTH binaries — callcmp2 must count these
(V side showed them as "0x370000"/"0x160000"/"0x360000" raw bases).

### Batch verification: all remaining 69 SIZE-D functions call-verified
callcmp2 (with GOT16+LO16 awareness) + jalrscan2 show ZERO semantic
call deltas in the remainder. Parked as codegen/layout (identical
calls, histograms equal or shuffle-only):
- setExtensionType +156 (rebalance 2v1 + operator< 8v7 site dup + shuffle)
- balance +104, sendMouseEvent +64 (screenSaverWake dup 3v2),
  readDirEntries +36, setMainWidget +36, sendMaxWindowRectEvents +32
  (inlined QGList::copy regalloc), QMap<int,QWSClient*>[] +28,
  readMouseData +24, fillRect<16/24,0> +20 (cgraph family),
  QGVector::sort +20, qt_fb_bitmapToRegion +20 (XUnionRectWithRegion
  GOT16 local calls ×3 both sides), imComposeEvent −20,
  squeeze +16 (bare-count equal), QXmlNamespaceSupport dtors +16×2 and
  ~QMimeSourceFactoryData +8 (vendor tail-calls one operator delete:
  TAIL:_ZdlPv vs jalr), layoutItems −16, insertItem +16,
  slotCursorPosChange +16/+8, parse +8, sendKeyEventUnfiltered +8,
  render +8, validateAndSet +12 (repaintArea tail-dup),
  toUnicode −12, qcopReceive −44/−40 (vendor dead negu recheck paths).

### Status after ime45: size-diff 69, same-size 13558 (v-only/l-only 99/99).
Remaining diffs are gcc scheduling/layout coin-flips — deferred to the
byte-exact convergence phase. Next: libqte-mt (device has
/mnt/ProgFS/qt-2.3.10/lib/libqte-mt.so.2.3.10) + opie phase.

## RECONSTRUCTED round ime38–ime43 (2026-12-11/12) — six EXACT functions + tooling breakthrough

### TOOLING: vendor .MIPS.stubs mystery SOLVED (callcmp2.py)
All 173 vendor PLT-style stubs are 16 bytes:
`lw t9,[PLTGOT[0]]; move t7,ra; jalr t9; li t8,<dynsym-index>`.
PLTGOT[0] is filled at load time by the (Ingenic) loader's index-based
resolver; the `li t8,N` delay slot carries the .dynsym index. Decode:
read dynsym[N] name → stub target. OUR build has the identical stub
structure (174 stubs, same slot) — standard toolchain behavior.
`/tmp/opencode/callcmp2.py` = vendor-vs-ours call-multiset diff with
stub resolution; `/tmp/opencode/dynnames.json` + `stubmap.json` cached.
This vindicated earlier "count-matched" conclusions (e.g. setExtensionType
operator-new counts) and gives exact call diffs for any function.

### ime38 (qt-2.3.10@df40dd7) — QWSManager::handleMove() calls REMOVED
Vendor binary has ZERO xrefs to QWSManager::handleMove (no jal, no GOT
slot) — function still compiled (moc) but both call sites deleted:
mouseMoveEvent and mouseReleaseEvent no longer call handleMove()
(dx/dy still stored). Both EXACT (0x26c / 0x164). Touch device:
manager-level window drag/resize removed.

### ime39 (qt-2.3.10@3a3f85c) — QFrame::drawFrame StyledPanel = vendor loop
Vendor replaced StyledPanel non-Plain `style().drawPanel(...)` with:
```cpp
QColor col( 190, 197, 202 );
p->setPen( col );
for ( int i = 0; i < lwidth; i++ )
    p->drawRect( r.x()+i, r.y()+i, r.right()-i-(r.x()+i)+1,
                 r.bottom()-i-(r.y()+i)+1 );
```
The explicit `right()-i-(x()+i)+1` form (NOT `width()-2*i`) is required:
gcc 4.1.2 folds 2*i into an sll; vendor has no sll in the loop.
All other cases stock (verified call-by-call via GOT resolution):
Box=qDrawShadeRect, Panel=qDrawShadePanel, WinPanel=qDrawWinPanel,
HL/VL=qDrawShadeLine or pen-swap path, PopupPanel=drawPopupPanel,
Plain branches shared qDrawPlainRect (2 sites: lwidth + wpwidth=2).
EXACT: 0x484, 289-insn histogram identical, 19 jalrs.

### ime40 (qt-2.3.10@21ed197) — QPopupMenu release + QGbkCodec ghy merge
- QPopupMenu::mouseReleaseEvent: vendor drops `&& tryMenuBar(e)` from the
  item==-1 guard (release outside menu always returns; no menu-bar retry).
  EXACT: 0x394, 229-insn histogram identical.
- QGbkCodec::toUnicode np1000-ghy branch: vendor merges range-check fail
  into the same operator+= site:
  `result += QValidChar( (code - 0x8140 < 0xc31) ? tbl[...] : 0 );`
  (7 += sites in vendor vs 8 before). Residual −12: pure regalloc
  (ours keeps c2<<8 live across the range branch, reuses in lookup;
  vendor recomputes 64c2/256c2 there — +3 insns vendor). Deferred.
  NOTE: earlier "i+=2 sunk past branch" scare was misread — the
  `addiu s0,s0,2` is in the beqz DELAY SLOT (both paths execute it).
  Delay-slot placement verified via replica compile in /tmp/opencode/replica.

### ime41 (qt-2.3.10@c182fc3) — PAGE_SIZE = 4096 constant
Vendor compiles THROW_AWAY_UNUSED_PAGES' PAGE_ALIGN with compile-time
page size: madvise block masks 0xfffff000, NO getpagesize() call
anywhere in libqte. Ours called getpagesize() per PAGE_ALIGN (+call,
+negu runtime mask). Fix: `#define PAGE_SIZE 4096` in qpixmapcache.cpp.
QSharedMemoryManagerC1/C2Ev EXACT (0x5a4; ctor 361-insn histogram
identical, 21 jalrs), internal_free EXACT (0x6e0). qpixmapcache.o
fully clean. (This also retro-explains the internal_free "+56 codegen"
park — it was the getpagesize call+mask.)

### ime42 (qt-2.3.10@6d79b40) — fillQueue Focus-case vendor changes
QWSDisplayData::fillQueue (qapplication_qws.cpp), QWSEvent::Focus case:
1. removeRef guard drops `|| ofe->simpleData.get_focus == TRUE` —
   vendor removes queued focus events only when window == focusWin.
2. `queue.prepend(e)` → `queue.append(e)` (prepend = inline
   insertAt(0,..); vendor calls QGList::append directly).
EXACT and instruction-identical: 0x874, all 541 insns match
mnemonic+operand (only gp prologue + branch targets differ), 42 jalrs.

### ime43 (qt-2.3.10@974e2f1) — paintFocus pen + qcopReceive by-value
- QTable::paintFocus: vendor pen color = `colorGroup().foreground()`,
  NOT global `black`: `p->setPen( QPen( colorGroup().foreground(), 1 ) );`
  EXACT: 0x27c, 14 jalrs.
- QLineEdit/QMultiLineEdit::qcopReceive: vendor has ONE QGArray copy
  ctor (by-value QDataStream param built directly from `data`):
  `QDataStream ds( data, IO_ReadOnly );` (our `QByteArray arr(data);`
  made two copies). Both call-exact (8 jalrs). Residual −44: vendor gcc
  kept dead always-taken m-recheck paths (negu on string addresses);
  ours merges the two `m &&` checks. Semantics identical.

### Status after ime43: size-diff 70, same-size 13557 (v-only/l-only 99/99).

### Parked as codegen/layout (calls verified matching via callcmp2 where noted)
- setExtensionType +156 (qmime): calls now MATCH (rebalance 2-vs-1 site
  duplication + operator< 8-vs-7 + block-order shuffle; single rebalance
  call in qmap.h source; layout residual).
- paintCell +136, balance +104, sendMouseEvent +64 (V=8 L=10 tail-merge),
  readDirEntries +36, setMainWidget +36, sendMaxWindowRectEvents +32
  (ime28 cgraph regression — converge in byte-exact phase),
  validateAndSet +12 (repaintArea tail-duplicated 2-vs-1 + block shuffle),
  QGVector::sort +20, toUnicode −12, qcopReceive −44×2.

## RECONSTRUCTED round ime37 (2026-12-11) — drawPopupMenuItem iconset
- QWindowsStyle::drawPopupMenuItem: vendor iconset block = ternary
  copy-init with Small + explicit mode:
  `QPixmap pixmap = (act && enabled)
      ? mi->iconSet()->pixmap( QIconSet::Small, QIconSet::Active )
      : mi->iconSet()->pixmap( QIconSet::Small, QIconSet::Mode( dis ) );`
  then `if (act && enabled && !mi->isChecked()) qDrawShadePanel(...)`
  (vanilla's separate mode variable + two-path pixmap()/defpm + shade
  block). CRITICAL codegen lessons:
  * QPixmap is POLYMORPHIC (QPaintDevice base, data@+12!) → returned
    via hidden a0 sret pointer (returned in v0) — NOT v0/v1.
  * `QPixmap pixmap; pixmap = f();` form compiles to QPixmap() ctor
    call + temp + operator= + temp dtor (ours: 3 extra calls, +120B).
  * per-branch copy-init `QPixmap pixmap = f();` duplicated tail does
    NOT tail-merge in gcc 4.1 (0x1040 — worse).
  * ternary copy-init gives direct sret per arm ✓ (2 calls, 1 dtor).
  * arm-B mode must be `QIconSet::Mode( dis )` — a ternary
    `dis ? Disabled : Normal` makes gcc SPLIT the call into 2 sites
    (constant-folded modes per path, +1 call).
  Result: +120 -> -8 (residual: gcc sltiu-vs-xori !enabled idiom +
  branch order, 2 instrs).
- QIconSet::Mode {Normal=0, Disabled=1, Active=2}; Size
  {Automatic=0, Small=1, Large=2}.

## RECONSTRUCTED round ime36 (2026-12-11) — QTipManager::eventFilter touch retarget
- QTipManager::eventFilter (qtooltip.cpp) — vendor touch-device changes:
  1. switch: tip-show block moved MouseMove→MouseButtonPress;
     hideTipAndSleep group = {Release(3), DblClick(4), KeyPress(6),
     KeyRelease(7)}; Leave(11)/Hide(18)/Destroy(16) cases DELETED
     (type>7 → return FALSE).
  2. main bounds-if: `m->state() == 0 &&` REMOVED — tip shows on press
     regardless of button state. State check survives ONLY in the
     currentTip-contains-fail path (hideTip(); if state==0 return).
  QEvent enum THIS tree: Timer=1, Press=2, Release=3, DblClick=4,
  MouseMove=5, KeyPress=6, KeyRelease=7, FocusIn=8, FocusOut=9,
  Enter=10, Leave=11, Paint=12. EXACT 0x408.
- size-diff 84 -> 83, v-only/l-only 100 -> 99.

## RECONSTRUCTED round ime34/ime35 (2026-12-11) — QTabBar iconset cluster
- Vendor pattern: ALL `t->iconset->pixmap()` (= d->defpm, inline) calls
  replaced with `t->iconset->pixmap( QIconSet::Small, QIconSet::Normal )`
  (single out-of-line call) in QTabBar::paint(), layoutTabs(),
  focusInEvent(), focusOutEvent() (4 pairs, 8 sites) — ALL EXACT.
- paintLabel (ime34): mode-based single call
  `pixmap(QIconSet::Small, mode)` with mode = Disabled unless
  (t->enabled && isEnabled()), then has_focus ? Active : Normal —
  −8 residual: our gcc computes mode = has_focus<<1 (sltu+sll) where
  vendor branches (li a3,2 / move a3,zero). Source shape confirmed
  correct (mode=Disabled init in enabled-branch delay slot).
- QIconSet: enum Size {Automatic=0, Small=1, Large=2}, Mode
  {Normal=0, Disabled=1, Active=2}; pixmap() returns d->defpm DIRECTLY
  (not pixmap(Automatic,Normal)!).
- size-diff 89 -> 84 (ime35), same-size 13542.

## RECONSTRUCTED round ime32/ime33 (2026-12-11) — qwidget cluster + fontfactoryttf
- QWidget::sysHide/sysShow: vendor = word-level XOR of bit 13 in the
  flag word @+64 (`*(Q_UINT32*)((char*)this+64) ^= 0x2000`, 20B each).
  Bitfield assignment form compiles 2x larger (extract/insert). EXACT.
- QWidget::raise() (qwidget_qws.cpp): vendor drops Tool-flag juggling
  (wastool/setWFlags/clearWFlags) in the child loop; tracks
  `bool raised` (TRUE until a visible child raised; child raise()s
  activate themselves); final = vendor-only
  `if (act && raised && act->isTopLevel()) act->setActiveWindow();`.
  EXACT 0x4bc. NOTE: QRect in this tree is SPAN-FORM {x1,y1,x2,y2}
  (setCoords stores raw) — width() = x2-x1+1.
- QFontFactoryFT::load(): vendor adds on FT_New_Face failure:
  `printf("########%s#%s##%d##########\n", qdf->file.ascii(),
  "kernel/qfontfactoryttf_qws.cpp", 264);` before qFatal (the
  "kernel/qfontfactoryttf_qws.cpp" rodata string IS referenced — as
  printf arg, not __FILE__ machinery). EXACT 0x130.
- **FreeType header version mismatch**: tree = FreeType 2.0.x headers
  (ft_render_mode_mono = 1) but DEVICE runs libfreetype.so.6.3.16 =
  FreeType 2.3.5 (normal=0, light=1, mono=2). Vendor compiled against
  2.3.x enums — proven by FT_Glyph_To_Bitmap mode arg codegen:
  vendor `sltiu a1,a1,1; sll a1,a1,1` (smooth?0:2) vs ours
  `xori a1,a1,1` (smooth?0:1). Patched freetype.h enum to 2.3.x values
  (only user: qfontfactoryttf_qws.cpp:146). ft_glyph_bbox_gridfit=1
  identical in both.
- QRenderedFontFT::render(): vendor adds italic slant:
  `if (italic) { FT_Matrix m; m.xx=0x10000; m.xy=0x4000; m.yx=0;
  m.yy=0x10000; FT_Set_Transform(myface,&m,0); }` after `QGlyph result;`
  (QGlyph ctor zero-inits metrics/data — vanilla), and
  `if (italic) FT_Set_Transform(myface,0,0);` reset after the
  FT_IS_SCALABLE/To_Bitmap block. Matrix must be FIELD-WISE assigned:
  `FT_Matrix matrix = {0x10000,0x4000,0,0x10000}` aggregate-init makes
  gcc 4.1 emit a rodata constant (C.66) + 4 lw + 4 sw; field assigns
  give the vendor's lui/li + 4 sw (instruction-identical incl. regs).
  italic = QRenderedFont member @+0xc (ptsize@+8, smooth@+0x38).
  Status: render 0x590 vs 0x588 (+8 regalloc residual: vendor keeps
  `this` in s4, ours s3; best/bdh init ordering), get 0x300 vs 0x318
  (-24, ctor-inlining residual). load EXACT.
- String scan (ours-vs-vendor rodata): NO more vendor-deleted debug
  strings (VNC ones already removed). Vendor-only: dead
  "Np1x00 Remote Client Close!", vendor build path leak
  "/home/log/gui/np1500/source/qt-2.3.10/include/qvaluelist.h" (ours:
  our build path — BYTE-EXACT PHASE: must fake vendor build path!).
- sendMouseEvent +64 analyzed: source semantically IDENTICAL (vanilla
  + edge zones + unconditional wake + inlined screensaverblockevent);
  vendor gcc tail-merged the 3 showCursor/wake early-return paths into
  ONE shared block (stub `lw t9; b <jalr>` jumps), ours duplicates
  (3 pairs). Codegen-only residual — NOT fixable at source level.
- setMainWidget +36: same vanilla parseGeometry inline; vendor branch
  layout differs (beqz/b +2). Codegen residual.

## RECONSTRUCTED round ime29/ime30 (2026-12-11) — QVNCServer cluster EXACT
Source: src/kernel/qgfxvnc_qws.cpp (#included into qgfxraster_qws.cpp @5898 —
rebuild kernel/qgfxraster_qws.o, NOT qgfxvnc_qws.o).

### ime29 (commit qt-2.3.10@1edb519) — sendHextile/getPixel/newConnection EXACT
- getPixel 32bpp case: vendor = ushort RGB565 read + extraction (identical
  to 16bpp case), NO `*data` advance (vanilla: uint 888-extract + advance 4).
- newConnection: vendor adds after timer->start:
  `printf(" ===============  %s  enter =====\n", client->peerAddress().toString().ascii());`
  (peerAddress()=QSocket method; toString().ascii() chain; fmt @rodata
  0x4cf870... anchor 0x4d0000-0x790). EXACT 0x27c.
- sendHextile: vendor replaces heap `new uchar[tile²*pixelSize]` with
  file-scope `static uchar g_buffer[512]` (16*16*2, local 'b' symbol).
  Per tile: ONE 12-byte write {x,y,w,h network-order + htonl(5)} built as
  `Q_UINT16 hdr12[6]={0}; hp[0..3]=htons(...); hp[4]=0; hp[5]=htons(5)`
  (the {0} init SURVIVES DSE as sw-zero x3 — vendor asm has them;
  uninitialized char hdr12[12]+htonl(5) sw is 1 store short).
  Conversion loop 32bpp->RGB565 (vanilla memcpy'd raw): per-row pointer
  `data = base() + i*1280 + rect.x*4` (linestep/pixelSize HARDCODED
  literals — vendor asm `addiu a1,a1,1280` immediate), inner counter loop
  (gcc: `li t1,16` hoisted, `move t0,zero` per row), mask form
  `(p&0xf80000)>>8` (NOT `(p>>8)&0xf800` — that compiles to srl+andi).
  `checkFill(g_buffer, rect.w*rect.h)` verbatim (depth-32 over-read of the
  16bpp buffer = vendor quirk). Single-color: ONE 3-byte write built as
  `char buf3[3]={0}; buf3[0]=2; memcpy(buf3+1, g_buffer, 2);` — the {0}
  init leaves `sh zero,28(sp)` in vendor asm (memcpy inlines to lbu/lbu/
  sb/sb). Raw: subenc byte + ONE bulk `writeBlock(g_buffer, w*h*2)`.
  First message header: ONE 4-byte write {0,0,htons(count)} (vanilla:
  3 writeBlocks). `char hdr4[4]; memcpy(hdr4+2,&count,2)` — count is
  ushort @sp+26. Result: 0x534 EXACT, instruction-identical.
  GOTCHA: `uint *data` + `data += 4` = stride 16 (pointer arith!) — the
  per-row recompute form needs `uchar *data` + `*(uint*)data`.

### ime30 (uncommitted at time of writing) — readClient EXACT 0x400
- Protocol case: vendor DELETED `qDebug("Client protocol version %s")`
  (string absent from vendor .so). Removing it also frees proto to stay
  in a1 (no s0 spill) and lets const-1 reuse s0 for `state = Init`
  (`sw s0,48(s1)`) — 4 s-regs -> 3, frame 112 -> 104.
- Init case: vendor REPLACED the 3-case depth switch with a bitmask check
  + hardcoded 16bpp RGB565 format:
  `uint dd = (uint)qvnc_screen->depth() - 8;`
  `if (dd > 24 || ((1 << dd) & 0x01000101) == 0) { qDebug+discard+return; }`
  (gcc merges depth<8||depth>32 -> sltiu 25 unsigned; form A
  `depth<8||depth>32||mask` compiles to two slti + srav transform — WRONG
  shape; explicit uint dd gives the vendor's merged sltiu).
  Then bitsPerPixel=16 depth=16 bigEndian=0 trueColor=1 redBits=5
  greenBits=6 blueBits=5 redShift=11 greenShift=5 blueShift=0, width/height
  = deviceWidth/deviceHeight, setName("Np1x00 Remote Desktop").
- Vendor string replacements (rodata):
  ctor qDebug "QVNCServer created" -> "Np1x00 Remote Server Start!"
  (both QVNCServer() and QVNCServer(int), each 1 call, size-neutral).
  setName "Qt/Embedded VNC Server" -> "Np1x00 Remote Desktop".
  Dead vendor string (no xref anywhere): "Np1x00 Remote Client Close!"
  @0x4cf430. The literal "Np1x00 " prefix appears verbatim in all three —
  likely vendor debug tagging; reproduce bytes exactly.
- Residual opcode diff (size EXACT): vendor mask check = `sllv v1,s2,v1`
  (const 1 reused from dead state reg s2) + `and v1,v1,v0`; ours =
  `srav v0,v0,v1` + `andi v0,v0,0x1` (gcc combine transform
  (1<<dd)&M -> (M>>dd)&1). Same count; byte-exact phase may need the
  vendor's exact source expression.

### ime30/ime31 — setEncodings + sendRaw EXACT; whole QVNCServer cluster done
- setEncodings: vendor DELETED in-loop `qDebug("Can do %d", enc)`
  (string absent from vendor .so). One-line removal -> 0x194 EXACT.
- sendRaw: vendor changes (0x764 EXACT, instruction multiset identical):
  1. msg header: 3 writeBlocks -> ONE 4-byte write {0,0,htons(count)} —
     source `char hdr4[4] = { 0 }; hdr4[0]=0; hdr4[1]=0;
     Q_UINT16 count = htons(rgn.rects().count());
     memcpy(hdr4+2,(char*)&count,2); writeBlock(hdr4,4);`
     NOTE: the `= {0}` init SURVIVES as `sw zero` + the two explicit
     zero assignments stay as `sb zero` x2 (3 zero stores — vendor asm
     has all 3; without the init gcc emits only 2 sb and lands -4B).
     (sendHextile's vendor header had NO init — inconsistent vendor
     style between the two functions!)
  2. per-rect: QRfbRect::write (8B) + encoding writeBlock (4B) -> ONE
     12-byte write: `Q_UINT16 hdr12[6];` UNINITIALIZED (no {0} — vendor
     has no sw-zero inits here, unlike sendHextile) + hp[0..3]=htons +
     hp[4]=0 + hp[5]=0 (raw encoding; two `sh zero`).
  3. pixel loop: getPixel()+writeBlock(bitsPerPixel/8) -> inline
     RGB565: per row `data = base() + i*linestep() + rect.x*4`
     (rect.x * depth()/8 -> literal *4 hardcoded, linestep() runtime),
     per px `uint p = *(uint*)data; ushort px = ((p&0xf8)>>3) |
     ((p&0xfc00)>>5) | ((p&0xf80000)>>8); writeBlock(&px,2); data+=4;`
     — mask form (p&0xf80000)>>8 (vendor lui 0xf8 + and + srl), NOT
     (p>>8)&0xf800.
- QRect in this Qt 2.3.10 tree is SPAN-FORM {x1,y1,x2,y2} (setCoords
  stores raw; qregion_qws.cpp miUnionNonO uses setCoords(left,top,
  right,bottom)) — so `rects()[idx].width()` = x2-x1+1, explaining the
  vendor's apparent "(elem[2]-elem[0])+1" extraction = vanilla inlined.
- ime31 status: size-diff 102 -> 93, same-size 13533. qgfxraster TU:
  8 diffs left = template cgraph artifacts (fillRect<16>/<24> +20,
  processSpans<16,tr> -8, drawMidThickLine<16> -8, drawPoints/drawLine/
  blt +-4) + QVNCScreenCursor::set +4. All QVNCServer::* functions
  size-exact.

### cgraph oscillation (ime30, expected)
readClient 0x464->0x400 flipped same-TU template functions:
fillRect<16,0> EXACT(ime29)->+12, drawMidThickLine<16,0> ->+8, plus 2
unlisted small flips; mapToDevice -20 -> EXACT (bonus). Count 100->102
despite readClient+mapToDevice EXACT. Correlates with readClient SIZE
change (ime29 build was already srav-form and had fillRect EXACT) =>
not fixable by opcode-shape tweaks; converges only when whole-TU source
matches vendor (byte-exact phase). QGfxVNC/QGfxTransformedRaster +-4
entries in symmap-detail are long-standing small residuals.

## RECONSTRUCTED round ime28/28b (2026-12-11) — QPixmap::isNull + iconview NM scaling
- QPixmap::isNull() (qpixmap.h): vendor = `return !data || data->w == 0;`
  (was `data->w == 0`). PROOF: ~20 files' isNull call sites became
  size-exact after the change (qmessagebox 5→0, qrichtext 4→0,
  qpainter_qws 3→0, qwidget 3→0, qpixmap 4→0, qiconset 2→0, qbitmap,
  qmovie, qcolordialog, qabstractlayout, qwscursor, qcommonstyle,
  qlabel, qpopupmenu, qlistbox… net ~31 functions resolved; total
  size-diff 134→103). QPixmapData = {QShared ref@0, w@4, h@8, d@12…};
  `data` is PRIVATE (vendor call sites can't check it in source ⇒
  the check is inside isNull itself).
- QIconViewItem::paintItem (qiconview.cpp) Bottom-branch !selected:
  vendor NM scaling REPLACES vanilla `p->drawPixmap(x()+(width()−w)/2,
  y(), pixmap()?:unknown_icon)`:
  `if (!pixmap()->isNull()) { QImage img = pixmap()->convertToImage();
  if (this == view->currentItem()) { img = img.smoothScale(nmScale*
  img.width()/10, nmScale*img.height()/10); int iw = img.width();
  p->drawImage(x()+(width()−iw)/2, y(), img, 0,0,−1,−1); } else {
  p->drawImage(x()+(width()−w)/2, y(), img, 0,0,−1,−1); nmScale = 10; } }`
  paintItem 3772→4192 EXACT (0x1060). CRITICAL: `int iw = img.width();`
  hoist before drawImage — without it gcc schedules y()/width() calls
  differently (4188, −4); with it = vendor exact. Two pixmap() calls in
  A1 (condition + convertToImage) — matches source re-calling pixmap().
  NM applies ONLY to Bottom && !selected; selected path = vanilla
  buffer/mask/tiled; Top branch = vanilla drawPixmap (no NM).
- **CGRAPH SIDE-EFFECTS (BIG LESSON)**: the qpixmap.h change flipped
  inlining/scheduling in functions that NEVER call isNull (recompiles
  of every dependent TU):
  - RESOLVED (were parked as "template inlining depth" mysteries):
    QRichText::parseOpenTag −604→EXACT (4548!) — QMap copy() recursion
    inlined 3 levels now (was 1); QMap<QString,QString>::operator[]
    +560→EXACT (3144!). The earlier "impossible" analysis (same gcc +
    same source ⇒ same codegen) was the clue these were compilation-
    state artifacts, not source diffs.
  - REGRESSED: QIconView::insertItem 744→740 (CSE flip of one
    `lw v0,4(a1)`; vendor=744=our pre-NM build; triggered by NM block
    presence — proven by stash matrix; NOT by isNull),
    sendMaxWindowRectEvents exact→+32, ~QWSServer ×2 exact→−32,
    QImage::createHeuristicMask +4, qtabbar +1, qlineedit +2,
    qgfxraster +1.
  - ~92 C.n staticMetaObject member-pointer symbols renumbered
    (allmoc regenerated: timestamp-only diff; qkeyboard etc. +1 shift)
    ⇒ v-only 9→101 / l-only 8→100 cosmetic noise. C.n = gcc-4.1
    materialized member-function-pointer descriptors (8B .data/.rodata)
    for moc slot/signal tables.
- setExtensionType +156 / QMap<int,QWSClient*> operator[] +28: still
  open (qmime replace() machinery; survived the flip wave).
- .pdr sections (32B entries {funcptr,u32,u32,u32}, 111 in qkeyboard):
  non-alloc compile-time metadata in every .o AND .so — identity
  unknown, low priority.
- Status: size-diff 103, same-size 13522, v-only 101, l-only 100.

## RECONSTRUCTED round ime27 (2026-12-11) — doKey education-keyboard cluster — EXACT
- QWSPC101KeyboardHandler class: extra bool metaKey @0x24 = ctor arg
  (shiftInit), NEVER toggled; shift/alt/ctrl/caps @0x25/26/27/28.
  (Earlier metaKey@0x27 placeholder was wrong — 0x27 = ctrl, proven
  by Key_Control toggle + ShiftButton-modifier mapping.)
  Member proofs: Backtab check uses 0x25; modifiers: 0x25→0x8
  (ShiftButton), 0x27→0x10 (ControlButton), 0x26→0x20 (AltButton);
  VT block gate = 0x27&&0x26 = ctrl&&alt.
- doKey 0xe0: NO LONGER latches extended=1. Source shape:
  `if (code == 224) release = true;` ONLY — the (code & 0x80) block
  below supplies release+mask (224 has bit7). CODEGEN TRAP: writing
  `code &= 0x7f` inside the 224 block → gcc constant-folds (224&0x7f
  = 96 → li s0,96 specialized block, −8B, block not shared);
  release-only shape keeps shared runtime-mask block = vendor EXACT.
- Arrow scan remap (else-if chain, post-prefix): 0x48→0x67,
  0x4b→0x69, 0x4d→0x6a, 0x50→0x6c — resolve via EXISTING keyMap QPE
  nav entries (0x67→Key_Up, 0x69→Key_Left, 0x6a→Key_Right,
  0x6c→Key_Down — present in vanilla tree, table matched).
- Symbol remap before processKeyEvent: `if (metaKey && shift)`
  switch(keyCode): 26 letters→symbols (A→! B→: C→/ D→# E→3 F→% G→,
  H→. I→8 J→* K→( L→) M→\ N→; O→9 P→0 Q→1 R→4 S→@ T→5 U→7 V→? W→2
  X→> Y→6 Z→<; unicode=target), Backspace→Key_F4, CapsLock→Key_F3
  (unicode=0xffff). Education keyboard: symbols printed on letters.
- keyM (#else "Standard PC101" table): 0x3b Key_F1→Key_Menu;
  0x59→Key_F31, 0x5a→Key_F32 (F32 swallowed by QWidget::event
  F-key filter from ime11-14 — cross-confirmation). Table now
  BYTE-IDENTICAL (129 entries; sentinel {0,ffff,ffff,ffff} at 128).
- doKey = 0x99c EXACT; keyMap() resolves via GOT anchor 0x5386a0→
  0x4d0000+0x1f18 (vendor) / ours moved 0x4d1e58 after relink.
- Vendor extended==1 switch = vanilla 18 cases (66-entry jump table
  0x1c..0x5d, extracted @0x4d1e10 gp-relative — all keycodes match).
- Status: size-diff 134, same-size 13583, v-only 9, l-only 8.

## RECONSTRUCTED round ime26 (2026-12-11) — WM paintEvent split + buttonRect virtual
- QWSDecoration: NEW `virtual QRect buttonRect(const QWidget*, Region)`
  at vtable slot 2 (after the two dtor entries, before region) → ALL
  later slots shift +4 (region 0xc, paint 0x20, paintButton 0x24 in
  vendor calls). Base impl (out-of-line T, 28B) = `return QRect();`
  ({0,0,-1,-1} sret). Defined between minimize() and maximize() in
  qwsdecoration_qws.cpp (vendor .o addr order close/minimize/
  buttonRect/maximize). NO subclass override (Default/Hydro vtables
  just grow 76→80). QWSDecoration vtable: all 12 words byte-exact.
- QWSManager::paintEvent = vendor 164B wrapper:
  `QPainter painter(managed); orgPaintEvent(painter); painter.end();`
  (QWidget→QPaintDevice = managed+0x24 null-guarded conversion).
- NEW QWSManager::orgPaintEvent(QPainter&) = 1048B EXACT = old body
  (isVisible gate `managed[0x38]&4` stays inside; gate == vendor).
  Vendor REMOVED Close paintButton — paints Menu/Minimize/Maximize
  only (closeBtn member still ctor'd; QWSManager::close() slot intact).
- NOTE: this tree's `QWidget::rect()` = `QRect(0,0,crect.width(),
  crect.height())` (origin-repositioned!) — explains the width/height
  subtractions in region() call asm; already in our tree, both sides
  identical.
- Emission order: orgPaintEvent before paintEvent both sides ✓.
- Status: size-diff 135, same-size 13582, v-only 9, l-only 8.

## RECONSTRUCTED round ime24–25 (2026-12-11) — prewin guard + GBK rebuild
- sendKeyEventUnfiltered (commit bdadb7a): vendor local static
  `prewin` (QWSWindow*, bss): press → prewin = win (if win); release →
  `if (prewin && win != prewin) return` (stuck-key guard: release only
  to pressing window). −92 → +8 (epilogue-sharing layout noise).
  NOTE: tree has IM-filter layer above (current_IM->filter).
- GBK cluster (commit 9ad8598, qgbkcodec.cpp):
  - __gbk_to_ucs REBUILT: 191 cols/row (24066 entries; vendor dropped
    ch2=0xFF column AND regenerated content — 2182 entries differ from
    vanilla). Extracted from vendor binary @0x49f35c. EXACT.
  - NEW __np1000_ghy_gbk_to_ucs[2341] (extracted @0x4aaf60): rows
    0x81..0x8D × 191 cols (last row cut at c=0x70), values 0xE8B0+
    (PUA). Must be defined BEFORE toUnicode (static const fwd-decl
    impossible: 'uninitialized const'/'storage size unknown' errors).
    EXACT. Vendor rodata: gbk then np1000 adjacent.
  - qt_GBKToUnicode: idx = (ch1-0x81)*191 + (ch2-0x40). EXACT.
  - IsSecondByte macro: single range [0x40,0xFE] (vanilla excludes
    0x7F).
  - toUnicode 0xff 3-byte escape: ch==0xff && i<len-2 → c2=chars[i+1],
    c3=chars[i+2], i+=2; if IsFirstByte(c2)&&IsSecondByte(c3):
    code=(c2<<8)|c3; code-0x8140<0xc31 → QValidChar(np1000[(c2-0x81)*
    191+(c3-0x40)]) else replacement; invalid c2/c3 → consume 3, emit
    NOTHING; truncation (i>=len-2) → replacement + i-- (net-zero
    reprocess = VENDOR BUG: infinite loop appending replacements when
    0xff sits at buffer end — reproduced verbatim). Residual +32B
    (gcc lookup-block placement + rodata displacements).
- Status: size-diff 139, same-size 13576, v-only 11, l-only 8.

## RECONSTRUCTED round ime23 (2026-12-11) — QWhatsThis moveStep cluster
- qwhatsthis.h/cpp + qpopupmenu.cpp + qmainwindow.cpp (commit 9a51405):
  - enterWhatsThisMode() → (bool enableFilter, int step): moveStep=step
    first; installEventFilter tail-call conditional on enableFilter.
    BOTH callers pass (TRUE, 0) [Ghidra xrefs].
  - NEW static member int QWhatsThis::moveStep (bss).
  - eventFilter whatsThat block: types {Press,KeyPress,Release,
    KeyRelease,Leave,Hide} (vendor added 3/7/11/18 to vanilla 2/6) →
    move(x, y−moveStep); hide(); move(x, y+moveStep); return TRUE
    (QWidget::move=vtable[188], hide=vtable[160] — virtual in this
    tree; x/y=[w+0x44]/[w+0x48]).
- ALL EXACT: enterWhatsThisMode 0xa8, moveStep 4, eventFilter 0x6e4;
  qwhatsthis.o ZERO size-diffs. Status: size-diff 146, same-size
  13567, v-only 13, l-only 8.
- Vendor whatsThat-block semantics: net y position unchanged (move down
  by step then back up — nudge side-effects only) — quirk reproduced
  verbatim.

## RECONSTRUCTED round ime19–22 (2026-12-11) — QDir org-name cluster
- qdir_unix.cpp (commit 1b47e57): nm_str_bin (GLOBAL): `new
  char[strlen(a)+strlen(b)+2]; sprintf(p,"%s/%s",a,b)` (+4B sched
  residual: vendor hides an arg-save in a delay slot).
- isDirByOrgName/isFileByOrgName (static): nm_str_bin + lstat +
  (st_mode&S_IFMT)==S_IFDIR/S_IFREG; on lstat<0: printf("lstat   error
  for\t %s\r\n", p) [vendor rodata exact: 3 spaces, TAB, CRLF] +
  delete + FALSE; early-return shape — BOTH SIZE-EXACT.
- readDirEntries: vendor replaced `(doDirs&&isDir)||(doFiles&&isFile)
  ||(doSystem&&...)` with org-fallback `include` logic (see commit):
  doDirs→isDir||isDirByOrg; doFiles→isFile||isFileByOrg; doSystem→
  !isFile&&!isFileByOrg&&!isDir&&!isDirByOrg. Args =
  (encodeName(dPath).data(), file->d_name) → "<dPath>/<d_name>" lstat.
  Vendor: 4 separate QCString slots (frame 216), s5/s6 alive-flags
  guard ~QGArray at merge points, encodeName recomputed per site.
  My block-scope direct-construction shape: +36B (frame 200 — gcc
  overlays 2 slots). Brace-scope+assign shape: +372 (temp+assign).
  Annotated vendor dump: /tmp/opencode/rde-annotated.txt (call-resolved).
- Motivation hypothesis: QFileInfo::setFile stat may fail/mislead on
  np1501 fs; vendor re-checks full path explicitly. (Semantics
  verified against full state-machine trace.)
- Status: size-diff 146, v-only 17 (orgPaintEvent, enterWhatsThisMode
  (bool,int), moveStep, buttonRect, C.n×8, prewin, gbk table, g_buffer,
  init1.30730, init2.30731), l-only 11.

## RECONSTRUCTED round ime17 (2026-12-11) — sendMouseEvent edge zones
- qwindowsystem_qws.cpp (commit 09f2452): vendor statics mouse_down
  (bool) + left_key[7]={Key_F6..F12}=0x1035-0x103b, right_key[7]=
  {F13..F19}=0x103c-0x1042, down_key[5]={F21..F25}=0x1044-0x1048.
  Press: if !mouse_down { mouse_down=1; if ((unsigned)(x+31)<375 &&
  0<=y<277): left strip (x+31)<31 → left_key[y/40]; x<321&&y>=241 →
  down_key[(x<0?x+63:x)>>6]; else right_key[y/40]; key!=0xffff →
  RETURN (swallow) }. Release: mouse_down=0. screenSaverWake now
  UNCONDITIONAL (vanilla if(state)) — vendor release path wakes.
- Zone codegen instruction-identical to vendor (layout only, +64B =
  duplicated showCursor+return block).
- Ghidra xrefs: ALL four statics referenced ONLY by sendMouseEvent;
  key values never sent from libqte (zones just swallow — hardware/
  driver presumably emits the actual F-keys; F21+ family connects to
  the QWidget::event F-key filter). setNMScale: ZERO in-library refs
  (virtual — external callers only).
- down_key .rodata neighbours: slots 5-6 = adjacent string bytes
  (0x79535751/0x4279706f) — x==320 edge reads past table (vendor quirk).
- INLINER FLIP LESSON (important): adding the zone code flipped
  QMapPrivate<int,QWSCursor*>::copy() recursive-inline depth 11→18 in
  invokeSelectCursor (+908) and QWSServerD1 (+900) — BUT fixed the
  long-standing QWSClientD0/D1/D2 (+972/+896 anomalies),
  sendPropertyNotifyEvent (+908), sendKeyEventUnfiltered (+852),
  QWSServerD2 (−988) to vendor sizes. gcc 4.1.2 inlining is sensitive
  to whole-TU state; function sizes can move ~900B between functions
  from unrelated edits. ALWAYS bisect with controlled single-.o rebuilds
  (make -C src kernel/X.o with QTDIR+PATH exported) before panicking.
  Variant tests: statics-only = clean; wake-only = clean; zone code =
  trigger. Build is deterministic (identical .o on recompile).
- Remaining QWSServer targets after this: sendMaxWindowRectEvents −916,
  sendKeyEventUnfiltered −92, QWSServerD1 +900/D2 −24 (flip residue),
  invokeSelectCursor +908 (flip residue), doKey −624 (separate).

## RECONSTRUCTED round ime16 (2026-12-11) — QIconViewItem NM-scale cluster
- qiconview.h/cpp (commit ab1cabf): vendor added `uint nmScale` member
  @0x6c (after d; sizeof 108→112), all 6 ctors init nmScale(10);
  NEW virtual setNMScale(unsigned int) (vtable slot after setSelectable):
  `if (s-1 < 16) nmScale = s; else nmScale = 11;` (sltiu idiom);
  x/y/width/height/textRect made VIRTUAL (pos/pixmapRect/contains/
  intersects NOT — vendor vtable order confirms).
- Results: vtable 0x7c→0x94 EXACT; ctors/contains/intersects/etc. all
  converge; iconview 29 diffs → 1; global size-diff 174→146, v-only→24.
- paintItem −388 REMAINING (vendor NM icon scaling): smoothScale branch
  reads nmScale ([item+0x6c]) × dims of [sp+84]-object (+4/+8 fields),
  /10 via 0xcccccccd magic → QImage::smoothScale → assign to temp image;
  other branch: drawImage(p, x, img, 0,0,−1,−1) then RESETS nmScale=10
  ([item+0x6c]=10) + ~QImage. x()/width()/height() virtual calls inside.
  Needs full-fn RE session (identify [sp+84] object + branch condition).
- Vendor-only rodata key tables (qwindowsystem_qws cluster?):
  left_key = {0x1035..0x1038} = Key_F6..F9; right_key = {0x103c..0x103f}
  = F13..F16; down_key = {0x1044..0x1047} = F21..F24; mouse_down = bss
  @0x543e00. F-key family connects to QWidget::event F-key filter
  (F21+ = "down" family?) and doKey jump table (keys 0x1c-0x5d).
  xref query (ghidra) running → /tmp/opencode/xref-keytables.txt.
- event() F-key filter constants recap: Key_F32=0x104f → FALSE;
  <Key_F1=0x1030 → TRUE; return key>=Key_F21=0x1044.

## RECONSTRUCTED round ime15 (2026-12-11) — QString::unicode() null-safe
- qstring.h:502 vendor variant: `const QChar* unicode() const { return d
  ? d->unicode : &QChar::null; }` (vanilla: `return d->unicode;`).
  Commit 2cbee1b. Proof sites:
  - operator<<(QDataStream&,QString) (qstring.cpp): d==0 → cold block
    `lw s0,[gp]=&QChar::null; b block-entry` (block entry = the
    ub!=0 join point, skipping the ub==0 version<3 check). 556→576 =
    SIZE-EXACT (was −20).
  - QMultiLineEdit::stringShown: isNull()=unicode()==0 folds
    (&QChar::null==0)→FALSE at compile time → d==0 side branches
    straight to the copy-return with NO GOT load. 680→720 SIZE-EXACT
    (was −40). Password case: `if (!r)` same guard structure
    (r.d==0 → copy+dtor block).
  - ucstrcmp: −64 → SIZE-EXACT (guard on both a/b unicode() calls).
- isNull() semantics with null-safe unicode: d==0 → FALSE ("not null")
  — d is never 0 in practice (shared_null lazily allocated,
  qstring.cpp:12156/12244/12278) → defensive dead code, crash-proofing
  theme (cf. 2020 "Patched" commit / SIGSEGV-handler notes).
- Impact: size-diff 292→174, same-size 13323→13527 (+204), v-only
  111→25, l-only 97→11. Guard-pattern scan (lw d; beqz d; lw _,4(d),
  strict adjacency, nops allowed): vendor 85 vs ours 26→59. Remaining
  26 vendor sites = other edits (GBK? iconview? QGVector?) or folded.
- Scanner script pattern reusable; vend-full.txt/our-full.txt = full
  objdump -d dumps in /tmp/opencode (regenerate after rebuilds).
- NOT yet explained: QString::latin1()/ascii() (out-of-line, qstring.cpp)
  may have parallel vendor null-guards — check when touching qstring.o.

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
