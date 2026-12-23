# libnm.so.1 reconstruction (round 29)

Source: `opie-vendor/noah-libs/libnm/` (one `<group>.h/.cpp` pair per class group, Makefile
with `GROUPS`/`MOCGROUPS`, `.gitignore`). Vendor: `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libnm.so.1`.

**Independent audit 2026-12-15 (partial)**: [../audit/2026-12-15/libnm.md](../audit/2026-12-15/libnm.md).

`make check` reproduces: 611 FUNC; the check diffs 670 names because it includes objects. The
built .so is byte-identical to the tree's. cmp-callseq gives 448/611, which reproduces.

**12 LOGIC differences** from the vendor were found in classes the notes treat as done (vendor
addresses are in the report):
1. NMPushButton/NMTapButton focusIn/OutEvent call `QButton::`; the vendor calls
   `QPushButton::focus*Event`.
2. `NMLineEdit::text()` returns the comment while the comment is shown; the vendor returns a null
   string.
3. `NMSlider::mouseReleaseEvent` = `mousePressEvent(e)` + `emit clicked(m_value)`; it is not
   `releaseMouse()`.
4. `NMSlider::paintContent` text flags are 33/34 (VCenter), not 9/10.
5. `NMPopupDialog::setTitle` = `setCaption(title)` (slot 30); it is not `update()`.
6. The `NMPopupDialog` ctor does `if ((f & 0x30) == 0) f |= 0x40`.
7. `NMPopupDialog::init` calls `setBackgroundMode(PaletteBase)`.
8. `NMImageSets::initRadios` calls `setLineWidth(0)`, not `setExclusive(FALSE)`.
9. `NMImageSets::LoadConfig` calls `setFocus()`, not `show()`.
10. `NMRadiosView::initRadios` calls `setMargin(10)`, not `setSpacing(10)` (inferred from slot
    order).
11. `NMRadioButton::init` sets only Foreground.
12. `NMDialog::keyPressEvent` synthetic Tab has ascii 1.

Unverified lead: `RCBButton::drawButton` calls `QPushButton::drawButton` in the vendor and
`QButton::drawButton` in ours. **VERIFIED AND FIXED in the fix pass** (`8fb3205d6`: the vendor
calls `QPushButton::drawButton`, 0x2befc).

Still not audited (the audit paused these by request): NMPopupMenu, NMAnimationDialog,
NMInputDialog, NMPopupInputDialog, RingConfirmBox, the rest of NMMessageDialog. The NMStyle
round-30 bodies, NMLabel and the four small unread items WERE verified in the fix pass round 7
(see the bottom of this note) — no deviations found, no code change.

## Survey

- 611 exported functions (`readelf -DWs`, FUNC, defined). Per class (demangled prefix):
  NMMessageDialog 51, RingConfirmBox 50, NMStyle 46, NMTapButton 35, NMPushButton 35,
  NMPopupMenu 30, NMCheckBox 30, NMAnimationDialog 30, NMRadioButton 29, NMDialog 23,
  NMPopupDialog 22, NMLabel 20, NMFontSetting 20, NMInputDialog 19, NMSlider 18,
  NMImageSets 18, NMPopupInputDialog 17, NMLineEdit 17, NMRadiosView 14, RCBButton 6,
  NMMsgButton 6 (+ thunks and Qt template instances: QList<QString>, QList<NMRadioButton>,
  QArray<QRect/QPoint/char>, QPointArray, QKeyEvent, QCString, QWidget/QWindowsStyle/QPushButton
  thunks).
- Vendor NEEDED: libqte.so.2, libstdc++.so.6, libm.so.6, libgcc_s.so.1, libc.so.6 (same as
  the desktopbase reference). RPATH and SONAME libnm.so.1 as expected.
- The vendor exports vtables (`_ZTV`), thunks (`_ZTh`) and moc symbols; RTTI is not exported
  (-fno-rtti matches).
- Layout: our Qt 2.3.10 headers give QWidget 156 (0x9c), QButton 172 (0xac), QPushButton 176
  (0xb0). QButton::btext is at +0x9c, bpixmap at +0xa0, the bitfield word at +0xa4 (bit 2 =
  buttonDown, bits 3-4 = stat). QPushButton's bitfield at +0xac (bit 0 autoDefButton, bit 1
  defButton). QWidget::crect at +0x4c (x1,y1,x2,y2); fpos at +0x44.

## Method and tools

- Decompile split per class: `scratchpad/cls/<Class>.c` (scratch, not in the repo).
- Ghidra labels: `PTR_name_addr` = the Qt/Opie symbol called through the GOT. The name is the
  method name, so the call site is recoverable even when the decompile is missing the
  arguments.
- Ghidra address = vaddr + 0x10000 (the decompile is one-based on the section base).
- String literals: resolve by following `lw rX,off(gp)` + `addiu rX,rX,imm` in the disassembly
  (gp = 0x4ab60). Helper in scratch (`strs.py`).
- Per-function shape diff: `scratch/dd.py OURS.so NAME [--exact]` (normalized disassembly).
- Vtable slot identity: compile our call and read the `lw tN,off(reg)` offset in the
  disassembly; QObject has 14 virtuals before QWidget's list, QButton::setPixmap is slot
  0x54 (index 21), setText 0x50, QPushButton::setToggleButton 0xec, setFocusPolicy 0x90.

## Build

- `make` in `noah-libs/libnm`; `make check VENDOR=<vendor libnm.so.1>` compares exports and
  NEEDED. The check cannot pass until every class is built (the vendor exports all of them).
- Shape check: `cmp-dynfuncs.py VENDOR OURS --shape` (shape mode uses the disasm path, so the
  byte mode is not used). Known tool limitation: thunks and string-literal `addiu` differ by
  sign only where the layout differs (GOT-to-data distance); reported as layout-only.

## Group 1 (committed)

NMMsgButton (not a QObject; inline dtor in the vendor), RCBButton (inline dtor; setGeometry
builds the cut-corner mask; drawButton bevel).

Shape (`--shape`, 22 common symbols): 16 identical. Differences: NMMsgButton::drawButton
(branch sense fixed; the remaining difference is the string-address addiu sign, layout),
RCBButton::drawButton (size 896 vs 900; register allocation), thunks of both (layout sign).
The group 1 commit message says "8 identical": that was wrong; the correct count is 16 of 22.

## Groups (status, final round 29)

| group | classes | commit | shape (identical / layout / differs, common symbols) |
|---|---|---|---|
| 1 | NMMsgButton, RCBButton | 3091fa527 | NMMsgButton 6/2/0, RCBButton 5/2/1 |
| 2 | NMPushButton, NMTapButton | d449a287f, 8e3ab7ef9 (fix) | NMPushButton 28/0/9, NMTapButton 26/2/9 |
| 3 | NMCheckBox, NMRadioButton | 4c3471869 | NMCheckBox 21/2/9, NMRadioButton 27/2/7 |
| 4 | NMLabel, NMLineEdit | 30b739097, 77a1b4b0b (fixes) | NMLabel 20/2/0, NMLineEdit 14/2/3 |
| 5 | NMSlider, NMImageSets | 978d50e55 | NMSlider 13/1/6, NMImageSets 14/0/6 |
| 6a | NMRadiosView | 361113e36 | 12/0/4 |
| 6b | NMFontSetting | 05c8f9559 | 18/0/4 |
| 7 | NMDialog, NMPopupDialog | a6d8a6e15 | NMDialog 20/2/3, NMPopupDialog 12/2/10 |
| 8a | NMPopupMenu | 77a1b4b0b | 20/0/14 (approximate bodies) |
| 8b | NMAnimationDialog | 850d7cd7d | 13/1/18 (approximate layout) |
| 9a | NMInputDialog | 3402a47d4 | 7/2/12 (approximate) |
| 9b | NMPopupInputDialog | aa32deb9a | 2/0/17 (approximate) |
| 10 | NMStyle | bc72238c6 | 7/0/39 (forwarders; vendor drawing not reconstructed) |
| 11 | NMMessageDialog | ac54a03e5 | 13/0/40 (approximate layout) |
| 12 | RingConfirmBox | c46b5f565 | RingConfirmBox 15/0/37 (approximate) |

Totals (`sum.py`, 601 of the 611 functions present): 331 identical, 22 layout-only, 248 differ.
Missing: 10 functions (QPointArray dtors x2, QArray<QRect>/QArray<QPoint> detach and dtors,
QKeyEvent dtors x2): Qt template and vtable instantiations that the vendor emits from drawing
code not reconstructed here. Extra: 6 (QList<int> instantiations from NMMessageDialog's key
lists). vt.py: 4 functions differ in one base register or one extra slot (NMFontSetting ctor;
NMPopupInputDialog ctor).

## Vtable slots (checked with vt.py; the shape check cannot see these)

`vt.py OURS.so` compares the non-gp `lw t9,N(reg)` loads with the vendor and is the real check
for virtual slots (the shape check masks immediates). **Caveat (audit 2026-12-15):** vt.py only
compares functions of equal size. It missed audit findings 3, 5, 7, 8, 9 and 10, all wrong
virtual calls in functions whose size differs. A per-function multiset of virtual-call offsets
over all functions is needed. Slots as the vendor and our Qt 2.3.10
headers agree (index = offset/4):

- QWidget: setEnabled 15, setMinimumSize 16, setMaximumSize 17, setSizeIncrement 18,
  setBackgroundMode 19 (0x4c), setBackgroundColor 20 (0x50), setBackgroundPixmap 21 (0x54),
  setPalette 22 (0x58), setFont 23, setCursor 26, setMask(QBitmap) 28 (0x70), setMask(QRegion)
  29 (0x74), setCaption/setIcon/..., setMouseTracking 33, setUpdatesEnabled 38, setFocusPolicy
  36 (0x90), setFocus 34, setAcceptDrops 58, setAutoMask 59 (0xec), setWFlags 94 (0x178),
  move 47 (0xbc), resize 48 (0xc0), setGeometry 49 (0xc4).
- QButton: setText 20 (0x50 in QLabel's vtable), setState 107 (0x1ac), setToggleType 106
  (0x1a8), setOn 116 (0x1d0) in QPushButton, drawButtonLabel 110 (0x1b8).
- QPushButton: setToggleButton 112 (0x1c0), setAutoDefault 113, setDefault 114.
- NMRadioButton: setChecked is virtual, slot 112 (0x1c0) (first new slot after QRadioButton).
- QLabel: setPixmap 114 (0x1c8), setBackgroundColor 20 via QWidget (0x50).
- QStyle: drawPushButtonLabel is called through the style pointer (slot 45, 0xb4).
- Mistakes fixed in group 2/3/5 (commit after 978d50e55): NMPushButton init used
  setToggleButton where the vendor calls setAutoMask(TRUE); focus/selected/enabled paths call
  setBackgroundPixmap (not setPixmap); NMRadioButton::setChecked is virtual.

## Conventions

- Vendor vptr layout: primary vptr at +0, QPaintDevice secondary at +0x24 (QWidget-based) or
  +0x1d4..0x1e8 (QCheckBox/QRadioButton/QLabel subclass vtables; the secondary offset is the
  QPaintDevice slot). Our build reproduces these by construction.
- Data blocks allocated with `new` in init() and freed in the dtor only where the vendor does
  (NMCheckBox yes, NMRadioButton no, NMLabel no state block).
- The vendor's empty out-of-line dtors show up as weak symbols when inline: NMMsgButton,
  RCBButton, NMLabel, NMLineEdit use inline/out-of-line as the symbol binding requires.
- Qt header quirks: QPixmap::isNull is `!data || data->w == 0` in this tree; QSizePolicy(int)
  is private (use the SizeType pair); QStyle has drawPushButtonLabel but not drawButtonLabel.
- Strings: `strs.py VENDOR` style resolution through GOT slots (gp = 0x4ab60).

## Pitfalls found

- A splice in a generated .cpp matched a prefix (drawButton vs drawButtonLabel) and dropped
  functions; the exports check (`make check`) caught it. Always run `make check` after
  generating a file by text transformation.
- `shape()`/`sizeHint()` constness must match the vendor (`c++filt` shows `const`).
- Q_OBJECT headers need `#include "<name>.moc"` in the .cpp; check with a grep.

## Known tool behaviours

- `sum.py` classes: identical (exact shape), layout (equal once addiu/load displacement signs
  are ignored: string/GOT/moc-table layout), differs. Layout-only differences are not
  instruction differences; they follow where the linker put .rodata/.data relative to GOT.
- The thunk pair `_ZThn36_N...D0/D1` differs only in the sign of the layout displacement.

## Open items

- Runtime: not testable here (needs QWS and the product Qt). Behaviour is from the decompile.
- Approximate bodies (marked RE in the sources): NMMessageDialog and RingConfirmBox layout
  (adjustForm/adjustString), NMPopupMenu item numbering and drawContents, NMAnimationDialog
  layout, NMInputDialog and NMPopupInputDialog constructors and dictionary search, NMFontSetting
  T_FONTINFO (2 shorts, guess). (NMStyle "all drawing: forwarders" is stale — round 30
  reconstructed it and the fix pass round 7 verified it; NMDialog::keyPressEvent jump table is
  stale — round 30 recovered it; NMPopupDialog::bodyRect tail is resolved by the 2026-12-15
  audit: `moveTopLeft(QPoint(0,0))`, so the result equals rect() and matches ours.)
- Register allocation differences (vendor keeps locals in other s-registers) are the main
  source of "differs" in the drawing and init functions; not chased.
- Missing exports: QPointArray/QArray<QRect>/QArray<QPoint>/QKeyEvent dtors and vtables (10 functions
  plus 4 vtable symbols) come from vendor drawing code that is approximate here.
- Extra exports: QList<int> instantiations (6) from NMMessageDialog's key lists; the vendor does
  not export them.
- Size: the built libnm.so.1 is 306 KB unstripped (vendor text 0x25840 bytes, stripped).

## Round 30: exports, vtables, NMStyle drawing, key handling (Haiku 5.5 pass)

Commits in opie-vendor (detached HEAD, not pushed): 992ec3489 (exports, NMStyle masks,
NMDialog keys), dceeda965 (NMStyle metrics and buttons), 3ec76ca0a (vtables, Makefile
header dependencies), 6c532e794 (NMMessageDialog keys).

Measures (`make check` and the scratch scripts; the notes' older table used a different
classifier, so numbers below are not comparable with the earlier rounds):

- `make check`: NEEDED identical, exports identical (611 common symbols, none missing or extra).
- Vtables: all 21 vendor vtables identical by slot name and position (relocations of each
  _ZTV, checked slot by slot; the secondary QPaintDevice headers appear as unnamed slots).
- cmp-callseq: 448 of 611 callee sequences identical (was 427 of 601 at HEAD).
- Shape (identical = normalised disassembly equal; layout = equal once immediate signs are
  ignored; differs = otherwise or size differs): 190 / 186 / 235 of 611. HEAD gave 164 / 187 /
  250 of 601 with the same classifier.
  **Not reproducible (audit 2026-12-15):** no available tool gives layout=186. The figures that
  do reproduce are: `cmp-dynfuncs.py --disasm` 190 identical / 208 differ / 213 size-differ;
  `--shape` 263 identical; the scratch sum.py gives 263/116/232. The per-group table below uses
  the same unreproducible classifier.

Per class group (identical / layout / differs):

    NMAnimationDialog      8 / 5 / 17      NMMessageDialog     7 / 7 / 37
    NMCheckBox            12 / 9 /  9      NMMsgButton         5 / 1 /  0
    NMDialog              13 / 7 /  3      NMPopupDialog       6 / 6 / 10
    NMFontSetting          7 / 9 /  4      NMPopupInputDialog  0 / 0 / 17
    NMImageSets            1 /11 /  6      NMPopupMenu        10 / 6 / 14
    NMInputDialog          3 / 4 / 12      NMPushButton       16 /10 /  9
    NMLabel               10 /10 /  0      NMRadioButton      13 / 9 /  7
    NMLineEdit             2 /12 /  3      NMRadiosView        4 / 6 /  4
    NMSlider               1 /11 /  6      NMStyle            16 / 3 / 27
    NMTapButton           16 /10 /  9      RingConfirmBox      7 / 6 / 37
    RCBButton              4 / 1 /  1      QKeyEvent           0 / 2 /  0 (weak, inline)
    (free)                 2 /39 /  3      (Qt template and QList/QArray/QPointArray ones: all identical or layout)

What changed (verified by the checks above, not by running the device):

- NMStyle: drawPushButtonMask, drawPopupPanelMask (both overloads; the QRegion one is
  virtual, vendor slot 0x118), drawTabMask, drawIndicator, drawExclusiveIndicator (point
  tables read from the vendor .rodata: ring 12, ring 12, disc 8), drawFocusRect, drawButtonMask,
  drawSliderGrooveMask, drawSliderMask, drawPanel (qDrawShadePanel), buttonRect, comboButtonRect,
  comboButtonFocusRect, tabbarMetrics, drawButton, drawBevelButton (tail call to drawButton),
  drawComboButton (arrow pixmap public/control/combobox_arrow.png). Constants from the vendor:
  buttonMargin 2, getButtonShift 1,1, scrollBarExtent 22, popupPanelFrameWidth 5, sliderLength 12.
  The three NMStyle-own virtuals are declared in vendor order: drawPushButtonMask,
  drawPopupPanelMask(QPainter*), drawPopupPanelMask(QRegion&) (vptr offsets 0x110..0x118).
- NMDialog::keyPressEvent: the 0x1000..0x1030 table is at vaddr **0x3e7a0** (corrected by the
  2026-12-15 audit: `lw -32740(gp)` = 0x40000, then `addiu -6240`; the earlier 0x3e720 was
  wrong). Esc/Backspace/F1 → 0x1fb6c, Up → 0x1fa8c, Down → 0x1fbbc, others → 0x1fb84.
  Escape, Backspace, F1 do nothing; Up sends Tab with ShiftButton; Down sends Tab; others
  clear the 0x100 bit and go to QDialog. Synthetic events go through qApp->notify, which is
  where the QKeyEvent vtable and destructors come from.
- NMMessageDialog::keyPressEvent: count of set buttons (vendor +0x30), cancel keys before OK
  keys, button choice (highest set for cancel, lowest for OK, button 0 when no button set),
  F4 (0x1033) accepted but does not press. setButton marks a button set only for non-empty text.
- NMMessageDialog/NMAnimationDialog/NMPopupInputDialog adjustForm: virtual (vendor slots).
  NMDialog::setTitle and NMPopupDialog::initHeader: not virtual (direct GOT calls in the vendor).
- NMMessageDialog key lists: QValueList<int> storage (vendor: refcounted d-pointer at +0xac,
  +0xb0); the public confirm() still takes QList<int> const* (mangled names).
- NMFontSetting: literal labels through tr() (the vendor's local helper at 0x36b98 is
  NMFontSetting::tr); removed the two QList::clear() calls the vendor does not make.
- NMPopupInputDialog ctor: setLineEditMode(FALSE) and setSearchDictionaryText(title). The
  vendor builds its buttons with NMPushButton and does not create the line edit in the ctor;
  ours still does. Not matched.

Known evidence for the layout of the vendor objects (not yet checked against ours):

- Vendor operator new sizes seen in the calls: NMPopupInputDialog 0xc4, NMMsgButton 0xb0,
  NMMessageDialog state block 0x50 (+0xa8), NMRadiosView 0x118, NMFontSetting ctor 0xb8/0xd0.
  Our class sizes are not compared; a caller built against the vendor header would need them.

Open items (honest status):

- **[2026-12-18: partly superseded; see "Placeholder sweep 2026-12-18" at the end of this
  note for the current list.]**
- NMStyle not reconstructed: drawPushButton (36 callee diffs; the frame logic at
  +0xa4/+0x38 flags is unclear), drawPopupMenuItem (29), drawScrollBarControls (5976 bytes),
  drawSlider (uses qDrawShadeLine with arguments Ghidra cannot show), drawToolButton (12),
  scrollBarMetrics, pushButtonContentsRect, popupMenuItemHeight, extraPopupMenuItemWidth,
  drawRiffles (empty here; the vendor draws riffle lines), drawPopupPanel (vendor draws with a
  pen, not QWindowsStyle::drawPanel), drawTab, unPolish. Forwarders remain for these.
- drawIndicator: the box is drawPanel(p,...,true,1,&fill), as the vendor does; the
  check glyph follows the decompile. The state==1 hatch handling is from the decompile.
- drawPushButtonMask: unused points are set to the origin; the vendor leaves them unset.
- Colour reads: the vendor reads colours from the QColorGroup brush array directly; ours
  calls QColorGroup::color(role) (same values, different callees).
- NMMessageDialog: adjustForm/adjustString layout and procButtonEvent's +0x20/+0x194/+0x198
  details are approximate (37 differs). The vendor's button objects are created lazily.
- RingConfirmBox (37 differs), NMAnimationDialog (17), NMPopupMenu numbering and drawContents
  (14), NMInputDialog constructors (12), NMPopupInputDialog (17): approximate bodies.
- T_FONTINFO: still a guess (two unsigned shorts; the vendor reads 4 bytes).
- Icon enum of NMMessageDialog: unverified. Button enum: ButtonNone = -1, Button0..2 as the
  vendor's indices (confirmed by the key code).
- callseq NMFontSetting: the vendor's tr() calls are local PC-relative calls, which the tool
  cannot name; they match ours structurally.
- Makefile: objects now depend on every header (the old rule let stale vtables survive).

## Approximation audit, round 2

Scope: the 40 `RE:` markers in `opie-vendor/noah-libs/libnm/`. Every class is a Qt GUI class
and the runtime (QWS, product Qt, device) is not available, so the checks are the ones the
notes already describe (vtables, layouts from the vendor stores, export names). No code change.

| Item (file:line) | Class | Evidence |
|---|---|---|
| RCBButton inline dtor, weak D0/D1 (rcbbutton.h:16) | CONFIRMED | Export names checked by `make check` (the vendor has no out-of-line D2). |
| NMMsgButton inline dtor (nmmsgbutton.h:17) | CONFIRMED | Same. |
| NMRadioButton state block +0xac, 0x70 bytes (nmradiobutton.cpp:16) | CONFIRMED | Stores in the vendor constructor. |
| NMRadioButton dtor does not free the state block (nmradiobutton.cpp:44) | CONFIRMED | Empty out-of-line body in the vendor. |
| parent (QButtonGroup) gets the same background mode (nmradiobutton.cpp:60) | UNRESOLVED | GUI behaviour; not measured. |
| NMRadioButton::setChecked virtual, vtable slot 112 (nmradiobutton.h:36) | CONFIRMED | Vtable check (round 2 notes). |
| NMCheckBox state block and QRect pair (nmcheckbox.cpp:16) | CONFIRMED | Stores in the vendor constructor. |
| NMPopupInputDialog ctor: setLineEditMode(FALSE), setSearchDictionaryText(title) (nmpopupinputdialog.cpp:9) | UNRESOLVED | Approximate class (2/0/17); callees not fully matched. |
| title shown in a QLabel of its own (nmpopupinputdialog.cpp:43) | UNRESOLVED | Same class; layout not matched. |
| T_FONTINFO not defined in the tree (nmfontsetting.h:8) | UNRESOLVED | Only the first four bytes are read; the type is not recovered. |
| NMPushButton state block +0xb0, 20 bytes (nmpushbutton.cpp:16) | CONFIRMED | Stores in the vendor code. |
| NMTapButton state block +0xb0, 20 bytes (nmtapbutton.cpp:17) | CONFIRMED | Same. |
| label shifted by 26/92 of the width when off (nmtapbutton.cpp:249) | UNRESOLVED | Paint; needs the runtime. |
| NMMessageDialog approximate layout (nmmessagedialog.cpp:4) | UNRESOLVED | adjustForm, adjustString, setButton and key handlers are approximate (13/0/40). |
| key handling with no buttons presses button 0 (nmmessagedialog.cpp:194) | UNRESOLVED | From the decompile; F4 accepted but not pressed (round 2 notes). |
| button created only when its text is non-empty (nmmessagedialog.cpp:250) | UNRESOLVED | Vendor uses NMPushButton; ours differs (not matched). |
| NMPopupMenu state block +0xf4, 0x1c bytes (nmpopupmenu.cpp:4) | CONFIRMED | Stores in the vendor constructor. |
| visible height from the display count (nmpopupmenu.cpp:129) | UNRESOLVED | Approximate (20/0/14). |
| numbering switch (nmpopupmenu.cpp:138) | UNRESOLVED | Approximate. |
| NMInputDialog m_result = 0, modal through NMDialog (nminputdialog.cpp:14) | UNRESOLVED | Constructors approximate (7/2/12); not run. |
| NMStyle rect functions use the virtual defaultFrameWidth (nmstyle.cpp:70) | UNRESOLVED | NMStyle drawing is forwarders; not reconstructed (7/0/39). |
| drawBevelButton tail-calls drawButton (nmstyle.cpp:92) | UNRESOLVED | Same. |
| drawButtonMask (nmstyle.cpp:99) | UNRESOLVED | Same. |
| drawButton flat fill (nmstyle.cpp:118) | UNRESOLVED | Same. |
| drawComboButton (nmstyle.cpp:127) | UNRESOLVED | Same. |
| drawExclusiveIndicator three point tables (nmstyle.cpp:146) | UNRESOLVED | Same. |
| drawFocusRect leaves the pen set (nmstyle.cpp:178) | UNRESOLVED | Same. |
| drawIndicator through drawPanel, slot 0x78 (nmstyle.cpp:194) | UNRESOLVED | Same. |
| drawPopupPanelMask(QRegion&) (nmstyle.cpp:250) | UNRESOLVED | Same. |
| drawPopupPanelMask(QPainter*) (nmstyle.cpp:283) | UNRESOLVED | Same. |
| drawPushButtonMask (nmstyle.cpp:309) | UNRESOLVED | Same. |
| drawSliderGrooveMask (nmstyle.cpp:373) | UNRESOLVED | Same. |
| drawSliderMask groove shortening (nmstyle.cpp:384) | UNRESOLVED | Same. |
| drawTabMask (nmstyle.cpp:402) | UNRESOLVED | Same. |
| tabbarMetrics +15 for rounded tabs (nmstyle.cpp:515) | UNRESOLVED | Same. |
| font selection clamped to the list sizes (nmfontsetting.cpp:80) | UNRESOLVED | Approximate; not run. |
| background file names as exported globals (nmimagesets.cpp:19) | UNRESOLVED | Names partly recovered (the strings are the vendor's); not checked against the binary. |
| selected button is an NMRadioButton, virtual setChecked (nmimagesets.cpp:38) | CONFIRMED | Vtable slot (round 2 notes). |
| NMAnimationDialog state block 0x24 bytes at +0xac (nmanimationdialog.cpp:4) | CONFIRMED | Stores in init(). |
| virtual slot 30 as a redraw with no arguments (nmpopupdialog.cpp:38) | UNRESOLVED | Callee shape only; not run. |

Numbers: 40 markers, 40 rows; CONFIRMED 11, UNRESOLVED 29. Blocker for the UNRESOLVED rows: the
classes are Qt GUI (NMStyle drawing, dialogs) and need QWS and the product Qt to run; NMStyle
also needs its drawing functions (not reconstructed: 36 callee differences in drawPushButton).

**Audit 2026-12-15 reclassification** (the table above is kept as written):
- "parent (QButtonGroup) gets the same background mode" → CONFIRMED (code). Vendor
  0x31fec-0x320d0: `parent && parent->inherits("QButtonGroup")` → setBackgroundMode(11).
- "virtual slot 30 as a redraw with no arguments" → **deviation**. Slot 30 is
  `setCaption(title)`, so the source should call setCaption.
- All NMStyle rows still say "forwarders; not reconstructed (7/0/39)". This is stale after round
  30. Re-evaluated in the fix pass round 7 (section below): every round-30 NMStyle body listed
  in the audit's section 5 verifies against the vendor; the rows' evidence should now read
  "round-30 reconstruction; verified round 7".
- The 12 audit findings at the top of this note add LOGIC deviations that had no RE: marker.
- Revised (rows only): CONFIRMED 12, deviating 1, UNRESOLVED 27.

## Fix pass round 7: the audit's libnm remainder verified (2026-12-16)

Code changes: the cosmetic cleanups only (`b4ebbf2fe`: names.clear, m_radios.clear, the
bodyRect comment). Everything else below was verified by disassembly reads with ZERO deltas —
no QWS, so no runtime. `make check` after the cosmetic commit: NEEDED identical, exports
identical.

- **NMStyle round-30 bodies** (audit section 5; all verified, codegen-only deltas):
  - `drawPopupPanelMask(QRegion&)` (vendor 0x229b4, 2188 B vs our 0x2f41c, 2700 B): the size
    delta is our out-of-line `QRect(QPoint,QPoint)` (qrect.cpp:90) where the vendor uses the
    inline `QRect(int,int,int,int)` (qrect.h:153). All 20 subtractBand calls are present: the
    vendor has 20 `operator-=` sites, ours 19, because shadow band 14 (right-3,bottom,right,
    bottom) and else band 6 (right-2,bottom,right,bottom) are tail-merged into one shared call
    sequence (QRect ctor call → QRegion ctor → operator-= → QRegion dtor → epilogue at
    0x2fb8c-0x2fbd8). Each path builds its OWN corner points before the merge: the shadow path
    falls through with x1 = 800(sp)-4, the else path stores 784(sp) = 800(sp)-3 at 0x2fc20 and
    branches (`b 2fb8c`, 0x2fea0) — with 800(sp) = x+w (right+1), 796(sp) = y+h-1 (bottom) and
    s7 = x+w-1 (right) from the prologue, the two x1 values are exactly right-3 and right-2,
    the source's constants. The trailing QWindowsStyle::staticMetaObject read
    once looked in-range — it belongs to the next function (this one ends at 0x2fea8).
  - `drawPopupPanelMask(QPainter*)` (vendor 0x244f8, 592 B vs our 0x2df48, 616 B): callee
    profiles identical 1:1 (QRegion ctors/dtor, operator-=, rects(), the msg_index loop,
    fillRect, QBrush); the loop structure matches (count check, then per-iteration
    `QGArray::msg_index` bound check).
  - `drawPushButtonMask` (vendor 0x24748, 1060 B vs our 0x2e7e0, 1192 B): identical callee
    profile (QGArray(64) = QPointArray(8), shape dispatch, setPoint/drawPoints sequences) except
    our 8-iteration init loop `setPoint(i,0,0)` that the vendor lacks — the documented round-30
    deviation (unused points are deterministic (0,0) instead of the vendor's uninitialised heap
    reads; noted at round 30, kept).
  - `drawExclusiveIndicator` (vendor 0x255b4, 820 B vs our 0x2f09c, 896 B): the three point
    tables match the vendor's .rodata BYTE-FOR-BYTE — outer 12 pts @0x3ec80, inner 12 pts
    @0x3ec20, disc 8 pts @0x3ebe0. Only delta: our 5 `QColorGroup::color()` calls vs the
    vendor's direct `br[role].color()` field reads (same values).
  - `drawComboButton` (vendor 0x25f68, 648 B vs our 0x2d670, 668 B): identical except the same
    color() vs inline-read delta (x1).
  - `drawTabMask` (vendor 0x24b6c, 1588 B vs our 0x2e1b0, 1584 B): identical except the vendor
    emits `QGArray()` default ctors x2 where ours emits x1 (codegen).
  - `tabbarMetrics` (224 B both): same size, same constants (+15, 2).
- **NMLabel**: 0 size-differing functions vs the vendor — the whole class matches.
- **The four small unread items** (audit section 5), all verified equivalent, no change:
  - `NMDialog::bodyRect` — a redundant else-store + dead subu is the size delta.
  - `NMLineEdit::setComment` — callee profile 8/8 identical; vtable 424; m_showComment +0xd0.
  - `NMPushButton::drawButton` — our extra `lui 0x40000000` is a dead QColor() null-init
    (RGB_INVALID), overwritten by setRgb; drawImage defaults equal.
  - `NMTapButton::drawButton` — the vendor's `andi 0x18` vs our `srl 3 + andi 3` test the same
    bits 3-4 of +0xa4; the `width()*0x1a/0x5c` magic division is identical.

Still approximate (the audit paused these by request): NMPopupMenu, NMAnimationDialog,
NMInputDialog, NMPopupInputDialog, RingConfirmBox, the rest of NMMessageDialog (setButton/
ctor/adjustForm/adjustString). Their stub-vs-vendor size gaps are large (e.g.
RingConfirmBox::adjustForm 3200 B vs our 100 B, NMMessageDialog ctor 2660 B vs our 900 B);
reconstructing them is a separate RE effort.

## Placeholder sweep 2026-12-18

A size sweep (`nm -S -D --defined-only`, vendor vs ours) found that "done" overstated libnm:
32 exported functions were placeholders (ours ≤ 40 B, vendor ≥ 150 B; 21068 B of vendor code),
plus some bodies that were plain QWindowsStyle forwarders or invented logic. Two batches fixed
the following. "Identical" means the normalised per-function instruction diff (fdiff.sh,
09-re-tooling.md) shows no difference. Every batch passed `make check VENDOR=…`: NEEDED and
exports identical.

Batch 1 (opie-vendor `1c51c70d7`), all size-identical to the vendor:
- NMStyle::polish(QWidget*) and polish(QApplication*): the vendor bodies are empty (ours did
  work). drawTab: RoundedAbove → p->save()/restore() only, else the QWindowsStyle tail call.
  unPolish: setFrameStyle/setLineWidth(2) for QListBox/QListView/QPopupMenu/QSpinBox.
- NMMessageDialog::setAccept/setReject: empty in the vendor. setInformationText/setConfirmText
  → setText.
- RingConfirmBox::procStopRing: empty in the vendor.
- NMPopupMenu::sizeHint → QSize(168, 28).
- NMAnimationDialog::showAnimation → setText/setTimer/show (the name argument is unused);
  hideEvent → only stops the timer.

Batch 2 (opie-vendor `987d0262f`), all identical:
- drawRiffles 0x232c0 (564 B): Qt's QPlatinumStyle::drawRiffles with NoMobile constants
  (3 lines, step 3, threshold 12, line ends +2/−4).
- popupMenuItemHeight 0x23670 (520 B), extraPopupMenuItemWidth 0x25d2c (572 B),
  scrollBarMetrics 0x23880 (596 B): QWindowsStyle's algorithms with the NoMobile constants
  (source comments list them).
- pushButtonContentsRect 0x23cb0 (416 B).
- scrollBarExtent 0x21c70: **ABI fix.** The vendor returns QSize(22, 22) by sret. Ours
  returned `int` under the same mangled name, so any caller of the export read garbage.
- drawTab: the source order was adjusted until the output was identical.

Still placeholders (26 functions, 18368 B of vendor code; ours / vendor size):
- NMStyle: drawScrollBarControls 28/5976, drawPushButton 28/1336, drawPopupMenuItem 40/1092,
  drawSlider 36/528, drawToolButton 28/488.
- NMPopupInputDialog: addInputButton 28/980, setLineEditText 32/628, addInputOneButton 28/552,
  setLineEditMode 32/312.
- NMPopupMenu: drawContents 28/692, procPolish 28/240.
- RingConfirmBox: setIcon 8/680, keyPressEvent 28/500, procSystemMsg 8/352,
  mousePressEvent 28/344, mouseReleaseEvent 28/288, setIconImage 32/276.
- NMAnimationDialog::setText 24/588.
- NMMessageDialog: warning 28/480, procButtonEvent 24/328, information(QString,…) 40/300,
  information(QWidget*,…) 36/224, setIconImage 32/276, setImage 32/276.
- NMInputDialog: setEditText 32/320, setEditMode 32/312.

The NMMessageDialog/RingConfirmBox private blocks (+168 / +180) are layout approximations, so
their remaining setters should be done as full class rewrites, not one at a time. Known
decodes: procButtonEvent d=[168], n=d[48]: n<2 → accept; n==2 → reject if b==2 or (b==1 and
d[20]) else accept; n>2 → done(b); then activate d[32+4b]. RingConfirmBox::setTimer/
setRingTimer store d(+180)[48]/[52], and its procButtonEvent activates d[36+4b].
NMMessageDialog::exec: [156] = −1, QDialog::exec(), return [156].


## Class rewrites 2026-12-18 (batches 3-6)

All checked with fdiff.sh (normalised per-function diff) and `make check VENDOR=…` (NEEDED and
exports identical after every commit). opie-vendor commits on `noah-libs-work`:

- `cc60b391d`: NMStyle drawToolButton, drawSlider; NMPopupMenu procPolish, drawContents. All
  identical.
- `873d1d5df`: NMInputDialog, whole class. Every function identical.
- `e17079678`, `ae6a334de`: NMMessageDialog, whole class (private block in
  nmmessagedialog_p.h). 49 of 53 functions identical. Not identical, behaviour re-traced from
  the vendor: keyPressEvent (block layout, 18 lines), adjustForm (register allocation, 58),
  adjustString (code shape, 194: GCC threads our space/tab path), staticMetaObject (data
  offsets only). D2 is perturbed by the reshaped adjustString/adjustForm (22 lines of register
  allocation; identical when those two use the older source forms), which suggests those two
  still differ from the vendor's source.
- `aa371f224`: NMPopupInputDialog, whole class. All 19 functions identical. Not a Q_OBJECT
  in the vendor. inputDialog and searchDictionary return QString (hidden result pointer), not
  int. setLineEditMaxLength ignores its argument and deletes the edit's validator.
- `129df2c1d`: RingConfirmBox, whole class. 48 of 52 identical; keyPressEvent (block
  layout), adjustForm (register allocation), D1 (register allocation) and staticMetaObject
  (data offsets) differ only in those ways. The Icon enum values were wrong (vendor: 1 info,
  2 question, 3 "wrong"). preClose is an empty slot, not a signal. Nothing in libnm plays a
  ring: setRing/procStopRing/setAutoStopRing/setAutoClose only store or ignore.
- `6df6bb033`: moc tables. staticMetaObject had never been compared beyond data offsets. Six
  classes had wrong slot access levels, slot sets or signal order (NMInputDialog,
  NMImageSets, NMSlider, NMFontSetting, NMAnimationDialog, NMPopupMenu). These tables matter
  at run time (connect checks slot access; signal indices follow the order). Every libnm
  staticMetaObject now matches apart from data offsets, and every libnm vtable was compared
  slot by slot (vtab.py) and is identical.

Library status after these batches: 482 of 611 exported functions identical (normalised).
Remaining placeholders (ours / vendor bytes): NMStyle drawScrollBarControls 28/5976,
drawPushButton 28/1336, drawPopupMenuItem 40/1092; NMAnimationDialog setText 24/588,
adjustForm 84/796, focusInEvent/focusOutEvent 28/84; NMPopupMenu adjustMenuString 52/1052,
dispHeight 88/352, keyPressEvent 164/448; NMDialog::keyPressEvent 164/536;
NMLineEdit::text 124/260. The rest of the non-identical list is codegen-level (see the
round-7 section) or not yet re-read.

Pitfalls found in this pass:
- QChar under Qt/Embedded (`_WS_QWS_`, qstring.h:190) is {rw, cl}: byte +0 is the ROW. An
  earlier note had this backwards; the code had used row() correctly.
- The disassembly filter used for reading (`grep -v 'addiu v0,v0,-?1'`, meant for refcount
  noise) also hides real `+1`s, such as the `+1` of QRect::width(). Read the raw listing
  before deciding on an off-by-one.
- `#line` restore numbers go stale after every edit above them. The fixer
  (`fixlines.py FILE…` in the RE scratch tools) recomputes them; run it before committing.
- Unit-wide GCC decisions: changing one function's source can change another function's
  register allocation (NMMessageDialog D2). Re-run the whole class diff after each change.
- Stack-slot sharing tells named locals from temporaries: the vendor's sibling-block locals
  share frame slots (RingConfirmBox::adjustForm's image pixmap shares the button strip's
  slot), so a temporary in our source where the vendor had a named local shows up as a
  larger frame.

## Placeholders finished, imports check, class passes (2026-12-18, batches 7-14)

opie-vendor commits on `noah-libs-work`, in order: `6d4ac2bb8` (NMAnimationDialog),
`db57458dd` (NMDialog, NMPopupDialog, NMLineEdit), `af10725bf` (NMPopupMenu), `c817aa51b`
(NMStyle drawPushButton, drawPopupMenuItem), `b047e29e1` (NMStyle ctor, drawPopupPanel, masks),
`df4157921` (drawScrollBarControls), `d02877341` (imports check, g_BackgroundPath,
NMFontSetting labels, button classes), `ac8a46310` (NMCheckBox/NMRadioButton), `1617ab35a`
(NMSlider, NMImageSets, NMRadiosView), `c96b8c937` (NMFontSetting), `0bc12d63d` (RCBButton).
Each passed `make check VENDOR=…` and the VLE gate.

**No placeholders are left.** Library status: 567 of 611 exported functions identical
(normalised fdiff). The 44 others are listed under "Remaining differences" below.

### Behaviour fixes (each was different from the vendor)

- `g_BackgroundPath` (exported QString) was empty. The vendor's static initialiser (0x34750)
  sets it to `QPEApplication::qpeDir() + "/data/system/turnon/bg/"`. NMImageSets loaded its
  previews from bare file names.
- NMFontSetting: the Chinese labels go through a file-local helper (0x36b98) that decodes
  GBK with `QTextCodec::codecForName("GBK")`. Ours used `tr()`, whose result depends on the
  application's default codec. The size numbers "10".."20" do use `tr()` in the vendor.
- NMStyle ctor: `setButtonMargin(buttonMargin())` and `setScrollBarExtent(...)` were missing.
- NMStyle::drawPopupPanel draws nothing (it saves and restores the pen). Ours drew a panel.
- NMStyle::drawPopupPanelMask(QRegion&): the two top-left corner bands are cut for both mask
  kinds (they come before the shadow test). **The round-7 section above is wrong here.** It
  counted the 20 subtraction sites but did not check where they sit.
- NMStyle::drawPushButtonMask: the 8-point array is left uninitialised apart from the corner
  points, as in the vendor (`QPointArray(8)` does not clear). drawPoints() plots the
  uninitialised points too. This reverses the round-30 deviation (zeroed points) under the
  reproduce-literally rule.
- NMStyle::drawScrollBarControls was a QWindowsStyle forwarder. The vendor draws a pixmap
  skin (scrollbar_arrow_*, scrollbar_bg_*, scrollbar_slider_*), never paints the page areas,
  ignores activeControl, and with focus calls drawFocusRect(sliderR, g, "#E5E5E5", TRUE). The
  source comment lists the vendor quirks that are reproduced.
- NMCheckBox/NMRadioButton::drawButton: the focus rectangle colour is `shadow()` (br[11]),
  not `background()`.
- NMPushButton/NMTapButton::setEnabled reads the palette's active group (QPalData +20), not
  `normal()` (+4). These are separate copies.
- NMDialog::bodyRect height is `height() - top`. **The round-7 claim above that the `subu` is
  dead was wrong.**
- NMAnimationDialog and NMPopupMenu: see the commit messages. NMAnimationDialog: show() delay
  schedules close(), the ctor forces modal, setText creates an NMLabel, focusOut calls the
  base focusIn. NMPopupMenu::contentsRect reads two never-written private words (vendor
  bug, reproduced).

### Symbol-level fixes (same behaviour)

- `convertFromImage(img, 0)` called the int-flags overload. The vendor calls the ColorMode
  overload (`QPixmap::Auto`). Four sites.
- `QRect::setCoords` was imported only by us. The vendor assigns inline `QRect(x, y, w, h)`.

### The imports check

`make check` compared only NEEDED and exports. It now also compares the imported (UND)
symbols (`imports.vendor` / `imports.ours`), and libnm's imports are identical. Every item
above under "Behaviour fixes" for g_BackgroundPath, NMFontSetting and convertFromImage was
found only by this comparison. Running the same comparison on the other six noah-libs, VLE,
rmanager and SciCal found no differences.

To find which vendor function uses an import, `dis2.py` over a whole range needs per-function
gp. dis2.py computes gp from the range start. A copy that takes gp from each `lui gp`
address (dis3.py in the RE scratch tools) annotates the whole .text correctly.

### Source-form findings (useful for the rest)

- Many NMStyle functions are Qt 2.3 source with NoMobile constants (QWindowsStyle,
  QCommonStyle, QPlatinumStyle). Starting from the Qt source text gives identical output
  much faster than writing from the disassembly.
- Codegen depends on unit-wide state. An edit in one function can shift another function's
  register allocation by a few lines (drawIndicator 0↔16, drawRiffles 0↔6, labelRect 0↔40
  seen). nmstyle.cpp is kept in the vendor's emitted order. Only call sequences and
  constants are claimed for functions that move this way.
- Common vendor forms: `isOn()` (andi 0x18) rather than `state() == Off` (srl+andi);
  `QColor(r, g, b)` rather than `QColor c; c.setRgb()`; `if (!isFlat() && pressed)`;
  `switch` for key handling; temporaries passed straight to setPen/setBrush/convertFromImage
  (the destruction order shows them); `drawText(QRect, …)`; nested `if` for an out-of-line
  then-block; separate members rather than arrays when construction/destruction is unrolled;
  `m_info = info` struct copies (lwl/lwr).
- `QPixmap pix[4]` destroys through the virtual destructor in a loop. The vendor's four
  direct `~QPixmap()` calls mean four members.
- NMRadioButton keeps the label pixmap at +0x30 and the focus pixmap at +0x40, the reverse of
  NMCheckBox.

### Remaining differences (44 functions; none is a known behaviour difference)

- moc `staticMetaObject` ×12: data offsets only.
- Register or stack-slot allocation, scheduling or block placement, with call sequences
  and constants checked: drawPopupPanelMask(QRegion&) 160,
  drawScrollBarControls 36, drawPopupMenuItem 13, drawFocusRect 12, drawIndicator 16,
  drawRiffles 6, drawTabMask 4; NMSlider::paintContent 36; NMTapButton::drawButton 55;
  setSelected ×2 12; buttonRect ×2 6; NMPushButton/NMTapButton init 2; NMMessageDialog D2 22,
  keyPressEvent 18, adjustForm 58; RingConfirmBox D1 11, keyPressEvent 22, adjustForm 94;
  NMPopupMenu ctor ×2 2; NMImageSets/NMSlider paintEvent 2; NMMsgButton::drawButton 4.
- RCBButton::drawButton 163: induction-variable choice (GCC derives j/a/b from i; the vendor
  keeps them separate). The draw calls and arguments were checked one by one.
- NMMessageDialog::adjustString 194 (1512 vs 1628 B): code shape. Behaviour was re-traced
  branch by branch in batch 5.
- `_init`/`_fini`: CRT, not source.

## Exact matching pass (2026-12-23)

Strict comparison: 592 of 611 functions identical. The list under "Remaining differences"
above is superseded by this one.

Behaviour fix: NMMsgButton::drawButton had the two images swapped. The vendor draws
msgdlg_bt0.png while the button is down and msgdlg_bt1.png otherwise. An earlier comparison
had shown this as "4 lines" because it did not resolve the string addresses.

Now identical: NMTapButton/NMPushButton init and setSelected, NMTapButton::drawButton
(`QRect r = rect(); r.setLeft( ... )`), both paintEvent functions (r.width() of a QRect copy),
the NMPopupMenu constructor (NMPopupMenuData has a constructor), NMMessageDialog::keyPressEvent
(two search loops), both buttonRect functions (`QFontMetrics fm = fontMetrics()`),
NMMsgButton::drawButton.

Left (each read completely, each with a comment in the source; no behaviour difference found):

- registers or scheduling only: drawPopupPanelMask, drawIndicator, drawTabMask, drawFocusRect
  (12), drawPopupMenuItem (17), drawScrollBarControls (36), NMSlider::paintContent,
  NMMessageDialog::adjustForm and destructor (36), RingConfirmBox::adjustForm;
- RingConfirmBox::keyPressEvent (32): the place of one block;
- RCBButton::drawButton (167): induction variables;
- NMMessageDialog::adjustString (287): gcc copies the loop tail for the blank case;
- the others are artefacts of the comparison (strings at offset 0 of the section).
