# libnm audit (read-only) — PARTIAL, paused by request

Scope covered: build + check, verification numbers, callee-sequence triage, a constant/offset
and virtual-call-offset diff over all 611 functions, and disassembly reads of the
non-approximate classes (NMPushButton/NMTapButton, NMCheckBox/NMRadioButton, NMLineEdit, NMSlider,
NMImageSets, NMRadiosView, NMFontSetting, NMDialog, NMPopupDialog, NMMessageDialog::keyPressEvent).
NOT covered (paused): NMStyle round-30 bodies, NMPopupMenu, NMAnimationDialog, NMInputDialog,
NMPopupInputDialog, RingConfirmBox and the rest of NMMessageDialog; the ">=40 identical-callee
sample" was only partly done (about 30 functions read in full; the rest of the identical-callee
set was screened only by the constant/offset diff described below).

Work dir (private copy, tools, dumps): `audit/libnm-work/` (build/, tools/ann.py annotated
objdump, tools/consts.py constant/offset diff, tools/vcalls.py virtual-offset diff, tools/vtab.py
vtable dump, v.ann/o.ann full annotated disassembly, consts.txt, vcalls.txt, callseq.txt).
NOTE: the shared `audit/` root is also written by other agents. Files there such as callseq.txt,
sum.txt and tools/ann.py got overwritten while I was working, so use the libnm-work copies.

## 1. Build and verification

- Copy built with `make OPIEDIR=<workspace>/opie-vendor QTDIR=<workspace>/qt-2.3.10`;
  `make check VENDOR=.../libnm.so.1.0.0` gives **NEEDED: identical, exports: identical**
  (670 dynsym names incl. data; 611 FUNC). The built .so is byte-identical to the repo's
  `libnm.so.1`.
- cmp-callseq: **448/611 identical, 163 differ**. This matches the notes' round-30 claim.
- Shape numbers: the notes' round-30 "190 / 186 / 235" (identical/layout/differs) **cannot be
  reproduced** with the available tools.
  - `cmp-dynfuncs.py --disasm`: 190 identical / 208 differ / 213 size-differ. The 190 matches.
  - `sum.py` (03a612f3 scratch, --shape): 263 / 116 / 232.
  - sum.py with SHAPE=False: 190 / 105 / 316.
  - So "identical 190" is the --disasm number, but no classifier gives layout=186.
- vt.py (same-size functions only): 1 function, `NMStyle::drawIndicator` (vendor loads slot 120
  through v1, ours through v0). That is register choice only.
- Vendor vtables: `_ZTV13NMRadioButton` and `_ZTV12NMRadiosView` are slot-by-slot identical by
  symbol name (tools/vtab.py). I did not re-check the other 19.
- **vt.py misses virtual-call differences in functions of different size.** tools/vcalls.py
  (offset multiset per function) found real ones below: setExclusive vs setLineWidth,
  setSpacing vs setMargin, show vs setFocus, setCaption, setBackgroundMode, mousePressEvent.

## 2. Discrepancies found (vendor = `np1501/fullrootfs/.../libnm.so.1.0.0`, addresses are vaddr)

Logic (behaviour differs):

1. **NMPushButton / NMTapButton focusInEvent and focusOutEvent call the wrong base.**
   - Vendor 0x2848c `lw t9 → QPushButton::focusInEvent` and 0x28630 `→ QPushButton::focusOutEvent`
     (NMTapButton: same pattern; callseq shows QPushButton::focus*).
   - Source nmpushbutton.cpp:102,110 and nmtapbutton.cpp:103,111 call `QButton::focus*Event`.
   - Effect: this skips QPushButton's autoDefault/setDefault and dialog-default handling.
   - Fix: `QPushButton::focusInEvent(e)` / `QPushButton::focusOutEvent(e)`.
2. **NMLineEdit::text() returns the comment.**
   - Vendor 0x202c0-0x20308: while m_showComment (+0xd0) is set, it returns a copy of
     `QString::shared_null` (a null string). It calls QLineEdit::text() only when the flag is
     clear (0x20368).
   - Source nmlineedit.cpp:30 `return m_comment;`.
   - Fix: `return QString::null;` (or `QString()`).
3. **NMSlider::mouseReleaseEvent.**
   - Vendor 0x359d4-0x359e4 calls vtable slot 0xf8 (`NMSlider::mousePressEvent` per
     _ZTV8NMSlider) with the event, then emits clicked(m_value).
   - Source nmslider.cpp:59 calls `releaseMouse()`.
   - Fix: `mousePressEvent( e ); emit clicked( m_value );`.
4. **NMSlider::paintContent text alignment.**
   - Vendor 0x3652c `li v0,33` and 0x365a8 `li v0,34`, i.e. AlignLeft|AlignVCenter and
     AlignRight|AlignVCenter.
   - Source nmslider.cpp:116,118 use `AlignLeft|AlignTop` (9) and `AlignRight|AlignTop` (10).
   - The rest of paintContent was checked against the vendor and matches: geometry, h/3 via
     0x55555556, step, loop, pixmap names, "%1", height 20.
5. **NMPopupDialog::setTitle.**
   - Vendor 0x2b160-0x2b170: if title is non-empty, it tail-calls vtable 0x78 with a1 = title.
     Slot 30 in _ZTV13NMPopupDialog is `QWidget::setCaption(const QString&)`.
   - Source nmpopupdialog.cpp:39 calls `update()`.
   - Fix: `setCaption( title );`. This **resolves an UNRESOLVED audit row**: it is not "a redraw
     with no arguments".
6. **NMPopupDialog ctor flags.**
   - Vendor 0x2b394-0x2b3a4: `if ((f & 0x30) == 0) f |= 0x40` before QDialog(...)
     (WStyle_Customize|WStyle_NormalBorder tested, then WStyle_DialogBorder added).
   - Source nmpopupdialog.cpp:10 passes f unchanged.
   - Fix: apply the same flag adjustment before calling QDialog.
7. **NMPopupDialog::init background mode.**
   - Vendor 0x2b2d8-0x2b2fc: after `new char` (=0) it tail-calls vtable 0x4c
     (setBackgroundMode) with 11 (PaletteBase).
   - Source nmpopupdialog.cpp:21-24 omits it.
   - Fix: add `setBackgroundMode( PaletteBase );`.
8. **NMImageSets::initRadios calls setLineWidth(0), not setExclusive(FALSE).**
   - Vendor 0x34208 `lw t9,404(v0)` with a1=0. Slot 101 (0x194) in the QButtonGroup-derived
     vtable (_ZTV12NMRadiosView, which is identical to ours) is `QFrame::setLineWidth(int)`;
     setExclusive is 0x1c4.
   - Source nmimagesets.cpp:47.
   - Fix: `m_group->setLineWidth( 0 );`.
9. **NMImageSets::LoadConfig calls setFocus(), not show().**
   - Vendor 0x35208 `lw t9,136(v0)`, slot 34 = `QWidget::setFocus()` (vendor NMRadioButton
     vtable). Ours uses slot 156 = show().
   - Source nmimagesets.cpp:109.
   - Fix: `rb->setFocus();`. Also, the vendor does not null-check node->data.
10. **NMRadiosView::initRadios calls setMargin(10), not setSpacing(10).**
    - Vendor 0x338c8 `lw t9,60(v0)` with a1=10 on the QGridLayout. Ours uses offset 64 =
      setSpacing.
    - QObject takes slots 0-14 in both builds (the QWidget slots match by name), and QLayout's
      first two new virtuals are setMargin (15, 0x3c) and setSpacing (16, 0x40).
    - Source nmradiosview.cpp:38.
    - Fix: `m_grid->setMargin( 10 );`. Inferred from header order; high confidence.
11. **NMRadioButton::init sets one colour role too many.**
    - The vendor sets only QColorGroup::Foreground to white (0x32054, a1=0), then setPalette.
    - Source nmradiobutton.cpp:67 also sets Text.
    - Fix: drop that line. NMCheckBox does set both roles (0x30b70 a1=0, 0x30ba0 a1=6), so its
      source is correct.
12. **NMDialog::keyPressEvent synthetic Tab: ascii is 1, not 0.**
    - Vendor 0x1fab4/0x1fab8 `sb 1,44(sp)`, the uchar `a` field of the QKeyEvent.
    - Source nmdialog.cpp:16 passes ascii 0.
    - Fix: `QKeyEvent ev( KeyPress, Key_Tab, 1, state, ... )`. Low impact.

Equivalent or cosmetic (codegen or private layout only):

- NMPopupDialog::bodyRect.
  - Vendor: rect from crect (geometry), setRect(x1,y1,w,h), isActiveWindow() (result unused),
    then `moveTopLeft(QPoint(0,0))` (0x2b278/0x2b280 store zeros). The result is
    QRect(0,0,w,h) = rect(), so the source result is the same.
  - This resolves the open item "arguments of moveTopLeft not recovered": the argument is
    QPoint(0,0). Optional cosmetic fix: `QRect r = geometry(); ...; r.moveTopLeft(QPoint(0,0))`.
- NMRadioButton pix[0]/pix[1].
  - Vendor: setImage(a) and setImage(a,…) write a → +0x30 (pix[0]) and b → +0x40 (pix[1]).
    drawButtonLabel uses pix[0] unfocused and pix[1] focused. drawButton's focus rect tests
    pix[1].
  - Source swaps the roles consistently (setImage, drawButtonLabel, drawButton), so the
    behaviour is the same. The struct comment "[0] focus, [1] label" is wrong for
    NMRadioButton; NMCheckBox does use [0]=focus, [1]=label as commented. Cosmetic: swap the
    indices to match the vendor layout.
- NMImageSets ctor: the extra `names.clear()` (nmimagesets.cpp:28) is not in the vendor
  (0x35414-0x3543c only destroys the temporary copy). Harmless; remove.
- NMRadiosView dtor: the explicit `m_radios.clear()` (nmradiosview.cpp:20) is not in the
  vendor (the body is empty and ~QList does the clear). Harmless; remove.
- Checked equal (callee or shape differences are codegen):
  - NMRadioButton::keyPressEvent, NMCheckBox::keyPressEvent.
  - NMFontSetting::keyPressEvent: Esc → NoChange + close(FALSE); Enter → compare the words at
    +0xdc and +0xd8, then NoChange or SettingChanged(+0xd8).
  - NMPushButton/NMTapButton setEnabled (both call setBackgroundPixmap virtually through
    slot 0x54), mousePress/ReleaseEvent, setFocusPixmap (callseq differs by one redundant
    hasFocus).
  - NMCheckBox::init (strings, roles, size policy 1, focus 3, bg mode 11, toggle via 0x1a8),
    NMCheckBox::setImage x3, NMCheckBox::buttonRect (vendor inlines setCoords into the cache),
    NMSlider ctor and mouseMove/Press.
- NMMessageDialog::keyPressEvent (vendor 0x18c54): the logic matches the source, including
  "highest set button for cancel, 2 if none", "lowest for OK, 0 if none", F4 0x1033 accepted
  without a press, and m_keyHandled at +0xb4. One difference: the vendor's "count" is a stored
  field (state block +0x30); the source recomputes it from the m_present flags. setButton was
  not checked, so I don't know whether the two can disagree.

## 3. Approximation-audit rows (round 2) — status changes

- "parent (QButtonGroup) gets the same background mode (nmradiobutton.cpp:60)": **CONFIRMED (code
  level)**. Vendor 0x31fec-0x320d0: `parent && parent->inherits("QButtonGroup")` → parent vtable
  0x4c (setBackgroundMode) with 11.
- "virtual slot 30 as a redraw with no arguments (nmpopupdialog.cpp:38)": **RESOLVED → FIX**. It is
  setCaption(title) (finding 5).
- "selected button is an NMRadioButton, virtual setChecked (nmimagesets.cpp:38)": not re-checked
  here. Note the neighbouring initRadios/LoadConfig virtual calls in the same file are wrong
  (findings 8 and 9).
- The CONFIRMED state-block rows (NMRadioButton 0x70 bytes at +0xac, NMCheckBox): vendor
  `new(112)` at 0x308a4 and +0xac stores. Consistent.
- **All NMStyle rows' evidence column is stale.** It says "forwarders; not reconstructed
  (7/0/39)", but round 30 reconstructed exactly those functions (masks, indicators,
  drawFocusRect, tabbarMetrics, …). They need re-evaluation against the round-30 code.
  I did not do this (paused).

## 4. Notes corrections (12-libnm.md, 10-noah-libs.md)

1. 12-libnm.md:193: the NMDialog jump table is at **vaddr 0x3e7a0** (lw -32740(gp) = 0x40000;
   addiu -6240), not 0x3e720. The 49 entries + gp give Esc/Backspace/F1 → 0x1fb6c,
   Up(19) → 0x1fa8c, Down(21) → 0x1fbbc, others → 0x1fb84.
2. 12-libnm.md:164: the "190 / 186 / 235" shape numbers are not reproducible (see section 1).
   Either state the classifier exactly or replace them with reproducible figures:
   cmp-dynfuncs --disasm 190 identical, --shape 263 identical, sum.py 263/116/232.
3. 12-libnm.md:140 (Open items, round 29): "NMDialog::keyPressEvent key switch (jump table not
   recovered)" is stale; round 30 recovered it.
4. 12-libnm.md:137 and 268-282: "NMStyle (all drawing: forwarders)" and the audit evidence
   "forwarders; not reconstructed (7/0/39)" are stale after round 30 (16/3/27 in the round-30
   table).
5. 12-libnm.md:287 (audit): change the setTitle row to FIX (setCaption).
   12-libnm.md:252: change the parent-QButtonGroup row to CONFIRMED.
6. 12-libnm.md:86-101: "vt.py … is the real check for virtual slots" is overstated. vt.py only
   compares functions of equal size and missed findings 3, 5, 7, 8, 9, 10. Add a note.
7. 12-libnm.md:289 and 10-noah-libs.md:30: the "11/0/29" counts agree with the table
   (I counted 11 CONFIRMED and 29 UNRESOLVED in the 40 rows). They will change once the items
   above are applied (e.g. 12/1/27 if the two rows are reclassified).
8. 12-libnm.md:8: says `readelf -DWs` counts 611 FUNC exports. Correct, but make check diffs
   670 names (incl. objects); worth stating.

## 5. Unchecked / remaining

- NMStyle round-30 bodies: drawPopupPanelMask (vendor 2188 B vs ours 2700 B), drawTabMask,
  drawPushButtonMask, drawExclusiveIndicator point tables, drawComboButton, tabbarMetrics
  constants.
- NMPopupMenu, NMAnimationDialog, NMInputDialog, NMPopupInputDialog, RingConfirmBox, the rest of
  NMMessageDialog (setButton/ctor/adjustForm), and NMLabel. These are flagged approximate in the
  notes. consts.txt/vcalls.txt in libnm-work list their constant and virtual-offset deltas for
  follow-up.
- RCBButton::drawButton: callseq shows the vendor calls `QPushButton::drawButton` while ours
  calls `QButton::drawButton`, and the drawLine ordering differs. Likely a base-class
  discrepancy like finding 1; **not verified**.
- NMDialog::bodyRect (s:4/l:4 delta), NMTapButton::drawButton (vendor extra addiu 1),
  NMPushButton::drawButton (ours-only li 0x40000000), NMLineEdit::setComment (vendor-only
  li 1): flagged by consts.py, **not read**.
