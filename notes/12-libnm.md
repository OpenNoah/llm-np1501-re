# libnm.so.1 reconstruction (round 29)

Source: `opie-vendor/noah-libs/libnm/` (one `<group>.h/.cpp` pair per class group, Makefile
with `GROUPS`/`MOCGROUPS`, `.gitignore`). Vendor: `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libnm.so.1`.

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

## Groups (status)

| group | classes | commit | notes |
|---|---|---|---|
| 1 | NMMsgButton, RCBButton | 3091fa527 | inline dtors; RCBButton::setGeometry mask |
| 2 | NMPushButton, NMTapButton | d449a287f | QObject (3 signals, slot setEnabled); state block +0xb0 |
| 3 | NMCheckBox, NMRadioButton | 4c3471869 | 0x70 state block at +0xac; radio dtor empty (no free) |
| 4 | NMLabel, NMLineEdit | 30b739097 | flag bytes +0xe4/+0xe5; QString comment at +0xcc |
| 5 | NMSlider, NMImageSets | 978d50e55 | paintContent 2336 bytes; LoadConfig/SaveConfig via qpe Config |
| 6 | NMRadiosView, NMFontSetting | 361113e36, 05c8f9559 | QButtonGroup list view; QFrame font dialog with GBK labels; T_FONTINFO = 2 shorts (guess) |
| 7 | NMDialog, NMPopupDialog | a6d8a6e15 | key switch of NMDialog not recovered (jump table, open item) |
| 8 | NMPopupMenu | 77a1b4b0b | approximate bodies (numbering, drawContents); fixes to groups 2 and 4 |
| 8b | NMAnimationDialog | - | next (base NMPopupDialog; Local/WaitingSet config; QTimer) |
| 9 | NMInputDialog, NMPopupInputDialog | - | todo |
| 10 | NMStyle | - | todo (QWindowsStyle subclass; drawPushButtonLabel is called by NMPushButton through QStyle slot 45) |
| 11 | NMMessageDialog | - | todo |
| 12 | RingConfirmBox | - | todo (uses RCBButton) |

Running totals after group 8a (`sum.py`, 376 common symbols): 197 identical, 94 layout-only, 85 differ. vt.py: 2 base-register differences (NMFontSetting ctor), no slot mismatches. Exports still missing: classes 8b-12 (about 235 symbols).

## Vtable slots (checked with vt.py; the shape check cannot see these)

`vt.py OURS.so` compares the non-gp `lw t9,N(reg)` loads with the vendor and is the real check
for virtual slots (the shape check masks immediates). Slots as the vendor and our Qt 2.3.10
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
- Register allocation differences (vendor keeps locals in different s-registers) are the main
  source of "differs" in the drawing functions; not chased.
