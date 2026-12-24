# SciCal vendor libraries: libsciparser.so and libscical.so

Status after this round:

- libsciparser.so: reconstructed (source, build, exports and NEEDED match). Behaviour
  checked against the vendor for the parser under qemu-user. Formatter and some numeric
  helpers are approximate (see below).
- libscical.so: PARTIAL (round 2). Six class parts built (see the section below); the rest
  is open. **[Stale header: superseded by rounds 3-8.** The library is fully built, the C level
  difftest is green, and the Qt classes are read-verified; see note 10's status table.]

**Independent audit 2026-12-15** ([../audit/2026-12-15/scical.md](../audit/2026-12-15/scical.md), partial):
- Re-ran green, from copies:
  - libsciparser run-diff (177 lines);
  - fmt-diff (275968 cases);
  - libscical difftest (18 × 2000 × 3 seeds).

  All three harnesses really execute the vendor code (dlopen or mmap + GOT patch). Two
  sensitivity notes: a libscical log10→log mutation was caught in only 3/2000 trials, and
  run-diff.sh with a *relative* cases path passes vacuously ("IDENTICAL (0 lines)"), so use an
  absolute path.
- **The libscical "known 8-line export delta" is not pre-existing noise.** Each line has a
  source cause:
  - QPaintEvent D0/D1/vtable: the vendor constructs a QPaintEvent (F1).
  - QCloseEvent D0/D1/vtable: the vendor constructs a QCloseEvent (F2).
  - `NMTagButton::getTag`: out-of-line in the vendor (12 bytes at 0x487c0).
  - `NK2ScicalImpl` D2: the vendor dtor is implicit (D0/D1 WEAK); ours declares one.
- **SciCal app `make check` fails** on 8 QGList/QCollection imports. Adding
  `#include <qglist.h>` (plus the Qt include path) to main.cpp makes it pass (verified in a copy).
- LOGIC differences in the Qt side (not covered by the difftest):
  - F1 `NK2Calculator::ButtonClicked` button 5: the vendor posts
    `QPaintEvent(QRect(0,-24,width,24))` to `topData()->qwsManager` to repaint the title-bar
    speaker icon; ours calls `update()`.
  - F2 `NK2ScicalImpl::timerEvent`: the vendor does
    `QApplication::sendEvent(pErrBox, new QCloseEvent)`; ours posts `QCustomEvent(19)`, which is
    asynchronous and reads an uninitialised accept flag.
  - F3 `~NK2Scical`: the vendor calls `wm_delete_process()`; ours is empty (display buffers
    leak per page switch).
  - F4 `~NK2SimpleCalImpl`: the vendor calls `calcStopMp3(); DestroyMp3();`; ours is empty.
  - F5 MR key: the vendor always redisplays, and its loop runs len+1 times.
  - F6 the main window is a stack object (equivalent).
  - F7 (tentative) `execCalcTwice` normalises −0.0.
- Not audited: most of NK2SimpleCalImpl (several real-looking call differences),
  NK2LineEdit::keyPressEvent, and the pixmap/geometry tables.
  [Fix pass 2026-12-15: NK2SimpleCalImpl is now decoded — opie-vendor `b9ef76762`;
  NK2LineEdit::keyPressEvent verified identical (`ec5325707`) [2026-12-19: not identical;
  call-set differences remain, see the last section]; the pixmap/geometry tables
  verified (`e8c4e2656`) and MySelfNewLine runtime-verified (`f7db87701`). See the
  "Fix pass 2026-12-15 (libscical)" section at the end of this file and audit/README.md.]

Source: `opie-vendor/noah-libs/libsciparser/` (Makefile, sciparser.c, sciparser.h).
Commit: opie-vendor `efa56a5e0`.

## libsciparser.so

Files: `sciparser.c` (parser, number formatter, libm wrappers), `sciparser.h` (exports,
globals, token struct), `Makefile` (`make`, `make check VENDOR=<vendor copy>`).

Build: `-O2 -fPIC -w`, `g++ -shared -nodefaultlibs` with `-lqte -lstdc++ -lm -lgcc_s -lc`.
Soname `libsciparser.so` (unversioned, as libscical's NEEDED).

- NEEDED: identical (libqte.so.2, libstdc++.so.6, libm.so.6, libgcc_s.so.1, libc.so.6).
- Exports: identical to the vendor's defined dynamic symbols (`make check`).
- Globals (exported): iCalTm, fCalMNum, iShift, iCalOpIndex, iCalInv, iCalCurKey,
  iCalSort, iCalHyp, iCalState, iCalType, iCalMState (char), iResult (double), IsResult,
  fCalEquOpd (double), pCalBufTmp, pCalDspBuf (char *), _CalcErr (char). Types follow
  the libscical imports; the meanings of iCalTm .. iCalType are not recovered (RE:).
- Not exported (file-level): trig mode (0 deg, 1 rad, 2 grad, cycles on 3), signif
  (< 15), display mode (default 3 from .data; cycles 0..3 on 4), separator (default 1).

**Current status: see "Natural-source round, 2026-12-19" at the end of this file.**
The shape counts, behaviour notes and the "Approximate" list below are from the first
round and are superseded (every item in the list was later fixed or replaced).

Shape counts (vendor vs ours, 61 common names; `cmp-dynfuncs.py`):

- byte-identical: 2 (`_init`, `_fini`).
- layout-only (same size and opcode shape, bytes differ; the global access pattern):
  7 (CalcCbrt, CalcGetLastError, CalcLogY, CalcMinus, CalcPercent, CalcSetSignif,
  stackdestroy).
- differs in shape (same size): 7 (CalcAtanh, CalcExp, CalcGetDispMode, CalcGetSignif,
  CalcGetTrigMode, CalcParamOk, pop_front).
- size differs: 45.
- callee sequence (`cmp-callseq.py`): 51 identical, 10 differ (CalcAtan, CalcExp, CalcPlus,
  CalcRound, CalcStr2Double, SciConverSort, calpost, intopost, strtoin, strtoop).

Behaviour (qemu-user, the vendor library run with the same harness, `CalcParser`,
`CalcGetLastError`, the libm wrappers):

- 90+ expressions identical in value and error code: arithmetic and precedence,
  parentheses, unary minus, `^` (right-associative), `%`, `!`, sqrt/cbrt/hypot, trig in
  degrees, hyperbolic, log/ln, abs/int/floor/ceil/round, `neg`, `inv`, errors (1/0,
  sqrt(-1), acos(2), 2.5!, 10^400 -> err -3 / -8 as the vendor).
- Unknown tokens: ours consumes the rest of the text and pushes 0 (the vendor does the
  same for `mod(7,3)`, `pi*2`, `e`; those matched in the run). Inferred from the decompile,
  not tested: the vendor's scan for a token starting with 'd' (other than "deg") may not
  terminate; ours returns 0.
- Not checked: CalcDouble2Str and CalcStr2Double (see below).

Approximate (marked RE: in the source):

- `CalcPlus`: the vendor adds with a decimal-alignment step (scale to the larger
  exponent minus 14, round, unscale). Ghidra lost the intermediate values; ours is plain
  IEEE addition with the same error checks. The tested sums (0.1+0.2, 123456789*1000)
  agree, so the step is probably not reached for these.
- `CalcStr2Double`: the vendor scans characters through a jump table (852 bytes); ours
  uses strtod with the same error codes. Not verified.
- `CalcDouble2Str` (formatter): translated from the decompile; the control flow of the
  fixed/scientific/engineering choice is a reading of the decompile. The vendor's copy
  faults under qemu-user at its first data access (a GOT slot holding the link-time
  .data anchor 0x40000); the cause is not determined, so the formatter is NOT checked
  against the vendor. Our output for 2.5 in the default mode is "2.5E00" (engineering,
  exponent 0): the decompile suggests the vendor also keeps the exponent for mode 3; not
  verified.
- `CalcTan`, `CalcCos`, `CalcSin`: the modf-based pole checks are kept as in the
  decompile, with the modf results assumed.
- `CalcFact`: integers below 21 by product (verified: 5!, 20!, 25!, 0!); the Stirling form
  above 21 uses the constants in .rodata (12, -360, 1260, -1680, e, 2pi); verified only
  at 20!/25! (product and Stirling agree in the printed digits).
- `CalcRound`: returns floor/ceil of |x| by the fraction (the vendor's sign handling is
  not reproduced; the vendor function is void with a tail call; ours returns double).
- Vendor quirks kept: `pop_front` leaves the tail pointer stale after popping the last
  node; `stackdestroy` frees the predecessor of each node and not the last node.
- Inferred from the decompile, not tested: `intopost` on an unmatched `)` loops forever
  in the vendor; ours stops (a deliberate deviation, marked in the source).

Constants (from .rodata): 180/pi and 200/pi (0x7650, 0x7658), pi/180 and pi/200 (0x7660,
0x7668), 100, 1, 0.5, 10, 3.1415926535898 (0x7690, not the true pi; CalcDeg divides by
it), 180, 5, 2, 21, 12, -3, -360, -5, 1260, -7, -1680, e (0x76f0), 2*pi (0x76f8), -1,
pi/2 (0x7708), pi (0x7710), 1e-14 (0x7718). Strings: GBK pi (0xa6 0xd0) and e (SciConverSort
replacements), operator names (0x7750..0x7830).

## libscical.so (survey only)

- NEEDED (vendor): libqpe.so.1, libopiecore2.so.1, libsciparser.so, libmadplayer.so,
  libpthread.so.0, libnmui.so.1, libqte.so.2, libstdc++.so.6, libm.so.6, libgcc_s.so.1,
  libc.so.6. Unversioned libsciparser.so: the libsciparser built here has that soname.
- Defined dynamic symbols: about 340 (310 functions in .text, the rest data, vtables and
  typeinfo). Among the functions are Qt MOC meta objects (`metaObject`, `staticMetaObject`,
  `tr`, signal bodies).
- Classes (method counts, incl. thunks): NK2SimpleCalImpl 42, NK2Scical 41,
  NK2ScicalImpl 34, NK2Calculator 24, NMTagButton 21, NK2SimpleCal 18, NK2MultiLineEdit 17,
  NK2LineEdit 16, NMQTextView 12, MySelfNewLineClass 9, MyPushButton 4, plus
  `ScicalProgram` (entry point called by SciCal) and `scical_*` C helpers.
- Imports from libsciparser: CalcParser, CalcDouble2Str, CalcStr2Double, CalcExp, CalcSin,
  CalcCos, CalcTan, CalcAsin, CalcAcos, CalcAtan, CalcSinh, CalcCosh, CalcTanh, CalcLog,
  CalcLog10, CalcExpY, CalcExp1Y, CalcPlus, CalcMinus, CalcMultiply, CalcDivide, CalcMod,
  CalcFact, CalcInverse, CalcSqrt, CalcSquare, CalcNeg, CalcSetSignif, CalcSetSep,
  CalcSetTrigMode, CalcSetDispMode, CalcGetLastError; globals _CalcErr, iCalState,
  iCalMState, iCalType, iCalHyp, iCalSort, iCalCurKey, iCalInv, iCalOpIndex, iCalTm,
  fCalMNum, fCalEquOpd, IsResult, iResult, pCalBufTmp, pCalDspBuf.
- Plan for the next round (per class, small first): MyPushButton, MySelfNewLineClass,
  NMTagButton, NMQTextView, NK2LineEdit, NK2MultiLineEdit, NK2Calculator, NK2SimpleCal,
  NK2SimpleCalImpl, NK2Scical, NK2ScicalImpl. Declarations from the constructors (bases,
  member offsets, vtable order: primary and secondary vptr offsets must match the vendor).

## Window size and fixed geometry (input for the separate thread)

No change was made to any sizing. Locations, from the Ghidra listing of libscical
(`decomp-scical.c`, section headers as Ghidra shows them; verify against the disassembly):

- Fixed window size 320x240: `setFixedSize(0x140, 0xf0)` in `NK2Calculator::paintEvent`
  section (decomp line 197) and in `ScicalProgram` (decomp line 3846). Both are the
  calculator's own size; `MyPushButton::MyPushButton` tail-calls `setFixedSize` through a
  jump table (lines 21964, 21987) with the size taken from its arguments (RE: not
  resolved).
- Button geometry, virtual slot 0xc4 with (x, y, w, h): `NK2Scical::createAllPushButton`
  (44 calls, lines 18653..19212) and `NK2SimpleCal::createAllPushButton` (26 calls,
  lines 22732..22901). Fixed numbers:
  - x: 0x14(20), 0x36(54), 0x56(86), 0x76(118), 0x95(149), 0xb5(181), 0xd5(213),
    0xf6(246), 0x116(278); (SimpleCal: 0x15(21), 0x45(69), 0x69(105), 0x8d(141)).
  - y: 0x4a(74), 0x66(102), 0x82(130), 0x9e(158), 0xba(186); (SimpleCal: 0x20, 0x50,
    0x6e, 0x8c, 0xaa).
  - w 0x1e (30); h 0x17 (23) or 0x33 (51) for the wide keys; some SimpleCal buttons use
    (0x10, 0x18) = (16, 24).
- Constructor of the SimpleCal page: `NK2SimpleCal::NK2SimpleCal` (lines 22230, 22450) with
  (0x15, 0x20, 0x10, 0x18).
- Label and display rectangles: `setGeometry`, `resize`, `move` in the decompile are
  Qt library bodies (QWidget::setGeometry at 56116 etc.), and the app-level calls go
  through GOT names; a full list needs the disassembly (open item).
- No `QApplication::desktop()` use was found by name in the decompile (open item: check
  the disassembly for desktop-size reads).

Open items:

1. libscical: reconstruction not started at source level (see plan above).
2. The vtable slot 0xc4 mapping (QWidget::setGeometry or a subclass override) is inferred
   from the call shape; confirm from the vtable of NK2Scical / NK2SimpleCal.
3. Runtime test: not possible here (needs QWS and the device). The qemu-user harness covers
   libsciparser's parser only, and not the formatter (vendor fault above).
4. The vendor's CalcDouble2Str fault under qemu-user: check whether it also faults on the
   device image (would point at a loader issue on the rootfs, not at the code).

## libscical.so: class batches 1-2 (partial round)

Status: PARTIAL. Reconstructed: MyPushButton, NMTagButton, MySelfNewLineClass, NMQTextView,
NK2LineEdit (keyPressEvent partial), NK2MultiLineEdit. Not reconstructed: NK2SimpleCal,
NK2SimpleCalImpl, NK2Scical, NK2ScicalImpl, NK2Calculator, and the C-level part of the
library (ScicalProgram, scical_*, Cal* helpers, ns_CalcSearch, CalTry9588, help_key_process,
vk_escape_process, wm_*, FormulaInit/Button, GetInput, InitDspBuf, LastType, CalParamInit).

Source: opie-vendor/noah-libs/libscical/ (Makefile, mypushbutton.*, nmtagbutton.*,
myselfnewline.*, nmqtextview.*, nk2lineedit.*, nk2multilineedit.*).
Commits (opie-vendor, detached HEAD): c5428df64 (batch 1), 12a6824d2 (batch 2).

Build and link: TC/QTDIR/moc as libnmdesktopbase; g++ -shared -nodefaultlibs with
`-Wl,--no-as-needed`, NEEDED in the vendor order. libqpe.so.1, libopiecore2.so.1 and
libnmui.so.1 are passed as files from the vendor rootfs copy (VENDORLIB, relative path)
only to record their SONAMEs; no symbol is bound to them. libsciparser.so comes from
../libsciparser and libmadplayer.so from ../libmadplayer (`-l`, because the vendor
libmadplayer.so has no SONAME).

- NEEDED: identical (make check).
- Exports: 103 of 351 vendor names so far (all 103 are vendor names; no extra names).

Per class (built parts):

- MyPushButton (base QPushButton, no moc). Ctors x2 (T), dtors implicit (W), thunks.
  Shape: layout-only. Callees: identical. RE: none. Window: setFixedSize(30,23) in both ctors.
- NMTagButton (base QPushButton, no moc). 8 ctors, 3 dtors, setTag, setPixmapData/Path,
  setClkPixmapData/Path, mousePress/ReleaseEvent, paintEvent, drawButtonPixmap.
  Layout: tag int +0xb0, QPixmap +0xb4 (normal), QPixmap +0xc4 (clicked), vptr +0 and
  +0x24. Mouse handlers test the int button word at event +0x1c (button(), not state()).
  qDebug("mousePressEvent") / qDebug("mouseReleaseEvent") kept.
  Shape: drawButtonPixmap 364 vs 348 bytes: the vendor has three drawPixmap sites for the
  tag==1 path (clicked picture, normal picture when clicked is null), ours two. VERIFIED
  identical 2026-12-15 (round 2d): the vendor's extra site is a separate setup block, but
  its `lw data->w`+`bnez` (0x489b4/b8) feeds only the branch — the delay slot `li v0,-1`
  (0x489bc) always runs, so BOTH vendor sub-paths draw (1,1,pm,0,0,-1,-1) like ours; the
  isNull guard is the vendor-patched inline (!data || data->w==0, qpixmap.h:234) and
  begin() gets this+0x24 on both sides. getTag is inline here (not exported).
  Not reproduced: the file-scope static init FUN_000587d4 is std::ios_base::Init (vendor TU
  pulls in iostream), not a user object.
- MySelfNewLineClass (base QString, no vtable). 3 ctors (char* / unsigned char* / QString),
  dtor, text(). The char* ctor wraps at the width argument (blank or word-end break; the
  wrap loop follows the decompile). Shape: char* ctor size 860 vs 880 (differs); the other
  ctors and the dtor differ in the inlined QString code only. RUNTIME-VERIFIED 2026-12-15
  (fix pass round 2c): tests/msnl_test.c dlopens the vendor and our libscical.so and runs
  the wrap ctor on 36 strings x 8 widths + the uchar* ctor (289 cases, 0 mismatches); the
  860-vs-880 delta is codegen only (callee profile 8/8 identical). Decoded spot-checks:
  "abcdef"/w=3 -> "abc def", "supercalifragilistic"/w=5 -> "super calif ragil istic".
- NMQTextView (base QTextView, Q_OBJECT). Ctor, dtors, moc. Shape: className/tr/ctor/dtor
  layout-only; initMetaObject/staticMetaObject differ in call order (moc output; the
  metadata strings were not compared).
- NK2LineEdit (base QLineEdit, Q_OBJECT, signal signalLineEditkeyPressEvent). Ctors (QString
  and plain), dtors, moc, signal. keyPressEvent PARTIAL: the mouseInputFlag switch, Return or
  Enter, and the base call are reconstructed; the 560-line vendor path (17-entry key table,
  QString temporaries, marked-text hooks) is not. Global mouseInputFlag (int) is defined in
  nk2lineedit.cpp; its writers are not reconstructed.
- NK2MultiLineEdit (base QMultiLineEdit, Q_OBJECT, signal calculator_equ_process_signal,
  private slot textChangeEvent). Ctors connect textChanged ("2textChanged ()") to the slot.
  keyPressEvent: setReadOnly(0/1) around the key filter; Return/Enter emit the signal; digits
  call backspace() when the text is "0" and fall into the base; Backspace with length < 2
  sets "0"; '.' passes once (find); other keys are swallowed; Up/Down/PageUp/PageDown go to
  the base. textChangeEvent: scroll bar setValue(maxValue). focusInEvent: empty (as vendor).
  Shape: keyPressEvent size 944 vs 872; callee order differs for the QString temporary in the
  '.' branch (same tests and calls). VERIFIED identical 2026-12-15 (round 2d): call-for-call
  the same — setReadOnly (vtable 568,0), key as ushort @16 (lhu), Return/Enter (0x1004/5) ->
  signal + setReadOnly(568,1) + return, digits -> compare("0")==0 -> backspace (vtable 612),
  Up/Down/Prior/Next (0x1013/15/16/17) -> base, Backspace (0x1003) -> length()<2 ->
  setText("0", vtable 564) + setReadOnly + return (no base call), '.' -> find(".",0,TRUE)!=-1
  -> setReadOnly + return, other keys -> setReadOnly + return (no base call); the 944-vs-872
  delta is the vendor's ten-way digit beq chain vs our (key-48)<10 range check.

Callee check (cmp-callseq, 85 common): 83 identical, 2 differ (the two keyPressEvent functions
above).
Shape (classify over the 85 common names, C1/C2 variants counted separately): identical 8,
layout-only 59, differs 13, size-differs 5.

Vtable and layout facts (for the remaining classes):

- Slot 0xc4 (vptr+0xc4) is QWidget::setGeometry(int,int,int,int). Dump offset of the slot is
  0xc4+8 (vptr = vtable+8). vptr+0xc0 is resize(int,int), vptr+0xbc is move(int,int).
- Bases (from the vtables): NMTagButton, MyPushButton: QPushButton. NMQTextView: QTextView.
  NK2LineEdit: QLineEdit. NK2MultiLineEdit: QMultiLineEdit. NK2Calculator: NMQMainWindow
  (NMTitleButtonsInterface subobject at +0xa0; QPaintDevice at +0x24). NK2SimpleCal:
  NMQWidget (NMTitleButtonsInterface subobject at +0x9c). NK2SimpleCalImpl: NK2SimpleCal.
- NK2Calculator members (decompile): +0xcc NK2ScicalImpl* (object size 0x878), +0xd0
  NK2SimpleCalImpl* (size 0x640), +0xd4 pointer with virtual dtor (not identified), +0xd8 bool
  (display mode), +0xd9 bool (set when the Sci page is created).
- NK2SimpleCal members: +0xcc QLabel* (size 0xe4), +0xd0 QLabel* (size 0xe4), +0xd4 NK2LineEdit*
  (size 0xcc). NK2SimpleCalImpl: +0x144, +0x238, +0x32c, +0x420, +0x514: five objects of 0xf4
  spacing, constructed with (0,0) (type not identified); +0x608, +0x60c ints; +0x630 int.
- Vendor NEEDED libraries resolve as follows: NMQMainWindow, NMQWidget,
  NMTitleButtonsInterface are defined by libNMGui.so.1 (not in NEEDED; the vendor resolves them
  at run time through the global scope); Mp3 functions by libmadplayer; Global::hideInputMethod
  by libqpe.
- CalDouble2Str and CalStr2Double: no function in libscical calls them (callseq over all
  vendor functions: 0 callers).
- The notes said NMTagButton, NMQTextView, MyPushButton and the NMQ* family are in libnm: they
  are not. The first four are in libscical itself; NMQMainWindow, NMQWidget and
  NMTitleButtonsInterface are in opie-vendor/library/ (headers) and libNMGui.so.1 (binary).
- The three FUN_ static-init helpers (FUN_000587d4, FUN_00056a98, FUN_0001fac8) call
  std::ios_base::Init (ctor/dtor). They are not user globals.

Window size (fixed sizes, positions, screen reads). Built classes: only MyPushButton
setFixedSize(30,23). Others from the decompile (not yet built):

- NK2Calculator::paintEvent: setFixedSize(320,240) before the base paint, on every paint.
  Keep (the user's 320x240 issue starts here).
- ScicalProgram (SciCal entry, C): setFixedSize(0x140,0xf0) (decompile; the scan shows the
  240 argument).
- NK2Calculator::GetButtonWidth: 0x27 (39), or the base width for button 5 while the flag
  d8 is 0. GetButtonIntervalWidth: 1.
- NK2Calculator page switch: setName, setCaption via tr, setCentralWidget (vptr+0x190),
  SetCustomButtons(3) for Sci and (2) for SimpleCal; QTimer singleShot(10, ...) in ToSciCal.
- NK2SimpleCal ctor: display NK2LineEdit setGeometry(37,8,262,48) (0x25,8,0x106,0x30);
  label 1 setGeometry(21,8,16,24); label 2 setGeometry(21,32,16,24) (0x15,0x20,0x10,0x18);
  fonts: QFont(family, 32, 75) on the edit and QFont(family, 16, 75) on the labels (size,
  weight as passed); background pixmap loaded from the Qt pics directory.
- NK2SimpleCal::createAllPushButton: 27 NMTagButton placements; the scan shows setGeometry
  rows with y = 80, 110, 140, 170 and width 30 (x in a1, not fully resolved by the scan).
- NK2Scical::createAllPushButton: 44 setGeometry calls (vptr+0xc4); y = 74, 102, 130, 158,
  186 with width 30 (from the previous round); x values as the previous round.
- NK2SimpleCalImpl: no fixed sizes in the constructor.

Open items (ordered):

1. NK2SimpleCal (ctor both variants, ~0xaa0 bytes each; createAllPushButton 0x6d8c bytes,
   27 buttons, 2331 decompile lines; speakerBtnProcess, calcSpeakerChange, singalCreatePushButton,
   signals CalToScicalSignal and signalLineEditkeyPressEvent (moc), tr, dtors).
2. NK2SimpleCalImpl (45 functions, ctor, calcStopMp3, playSound, processACKey, execCalc*).
3. NK2Scical and NK2ScicalImpl (41 and 34 functions), including the 0x878-byte layout.
4. NK2Calculator (24 functions; GetButtonImage is 0x22c4 bytes; ButtonClicked 0x27c bytes).
5. C-level functions: ScicalProgram, scical_*, Cal* helpers, FormulaInit, GetInput.
6. NK2LineEdit::keyPressEvent full path (partial above).
7. Behaviour tests: MySelfNewLineClass wrap and NK2 key filters (qemu harness pattern used by
   np1501/tests/libmadplayer; needs the vendor libqte and the other NEEDED libraries).
8. Global objects behind the MOC and static data exports (formula, tempBuffer, sCalOp,
   sCalCurOp, pCalHelpData, g_CJGS_Opie_Path, mouseInputFlag): only mouseInputFlag is
   defined so far.

## libscical: round 3 (NK2SimpleCal done; NK2SimpleCalImpl layout only)

Status: PARTIAL. Done in this round: NK2SimpleCal (opie-vendor commit 27a3c4044 on the
detached HEAD; noah-libs-work still points at 6730681a7, so the branch was not moved).
Not done: NK2SimpleCalImpl (source), NK2Scical, NK2ScicalImpl, NK2Calculator, the rest of
NK2LineEdit::keyPressEvent, mouseInputFlag writers, the C-level UI code.

Source: opie-vendor/noah-libs/libscical/nk2simplecal.{h,cpp}. Makefile: nk2simplecal in
GROUPS and MOCGROUPS; INCPATH gained -I$(OPIEDIR)/library (for nmqwidget.h, the vendor
NMQWidget header; its libNMGui definition is not linked here, as the vendor).

NK2SimpleCal facts (verified by make check, cmp-dynfuncs, vt2 slot names):
- Base NMQWidget (vptr +0; QPaintDevice +0x24; NMTitleButtonsInterface +0x9c).
- Members: +0xc8 int (speaker flag, toggled by speakerBtnProcess; the vendor ctor does NOT
  store it; ours sets 0: RE), +0xcc QLabel (text "M"), +0xd0 QLabel (text " "), +0xd4
  NK2LineEdit (display), +0xd8..+0x140 NMTagButton x27 (array btn[27] in table order).
- moc: signals singalCreatePushButton(), calcSpeakerChange(int), CalToScicalSignal(),
  signalLineEditkeyPressEvent(QKeyEvent*); slots createAllPushButton(), speakerBtnProcess().
  Slot access (public here) not recovered.
- Ctor (vendor 0x49460 / 0x49f00 identical in calls): NMQWidget(parent,name,f,hasTaskBar);
  background QPixmap(qpeDir()+"/pics/np1000/calc/simplecalpic/pic_simple.png") (full literal
  at vaddr 0x5d14c); display NK2LineEdit(""): setMaxLength(20), setInputMethodEnable(0),
  setGeometry(37,8,262,48), setAlignment(AlignCenter=0x24), setFrame(0), setReadOnly(0),
  font Helvetica 32 weight 75, setEdited(1), setText("0"), setFocus, setAlignment(AlignRight=2).
  Labels: QFont Helvetica 16/75, setAlignment(0x24), palette foreground QColor(49,87,191),
  setText(""), setGeometry(21,8,16,24) for lblMode1 and (21,32,16,24) for lblMode2.
  connect(this, singal..., this, createAllPushButton); then emit singalCreatePushButton().
- createAllPushButton: creates buttons in the order 2,3,0,1,4..26 (table index); index 2 uses
  NMTagButton(parent,name), index 22 tr(""), others QString(""). setGeometry per button, then
  setPixmapData (normal) for all in the same order, then setClkPixmapData (clicked).
  Picture base names: /pics/np1000/calc/simplecalpic/pic_sim_<name>.png, clicked <name>s.png.
- Window size (NK2SimpleCal): no setFixedSize, no desktop(). Positions and sizes (vendor
  values, all resolved from the disassembly of createAllPushButton and the ctor):
  x in {21, 69, 105, 141, 178, 227, 263}; y in {80, 110, 140, 170}; w 30; h 23 (equ: x 263,
  y 140, w 30, h 51). Display (37,8,262,48). Labels (21,8,16,24) and (21,32,16,24).
  The earlier open item "x unresolved" is closed for this class.
- Vtable: 121 slots, names identical to the vendor (vt2 diff: no differences).
- Callee check: createAllPushButton differs by design (vendor unrolls 27 copies; ours is a
  table loop); ctor differs in QPalette destructor position (block scope; vendor destroys
  both at the end). Exports: all NK2SimpleCal names match (the rest of the check fails only
  on names of later classes).
- Shape: ctor sizes 2724 vs 2720 (C1/C2); speakerBtnProcess 52 vs 68; createAllPushButton
  2068 vs 28044 (unrolled in vendor). Behaviour: not run (no QWS device).

NK2SimpleCalImpl layout (verified from the vendor ctor, dtor and member uses; no source yet):
- Base NK2SimpleCal (object size 0x640). Five QButtonGroup objects by value at +0x144,
  +0x238, +0x32c, +0x420, +0x514 (spacing 0xf4; ctor QButtonGroup(0,0)).
- Ints: +0x608, +0x60c, +0x610, +0x614, +0x618, +0x61c, +0x620 (state; initCalcParam
  sets 2), +0x624 (error code, from getCalcGetLastError), +0x628, +0x62c (mp3 flag,
  calcStopMp3 sets 1), +0x630 (sound mode; callKuPlayMp3File tests == 1), +0x634; +0x638 char.
- Ctor: base NK2SimpleCal(parent,name,f,hasTaskBar); vptrs as NK2SimpleCal; the five
  QButtonGroups; connect(this, "2simplecalInit()", this, "1simplecalImplInit()"); then emits
  simplecalInit(). Vtable: overrides dtor (slots 0,1), metaObject, className, initMetaObject,
  keyPressEvent (slot 67, 0x10c).
- Not reconstructed (open): all 45 functions. Reason: the Ghidra output for the key handlers
  is unreliable (in_a1 used as an argument, stray cout debug output in dealFuncBtnGrp, jump
  tables unrecovered in execCalc / execCalcTwice). Plan: read them from the disassembly
  (opdis.py, emu.py) one by one.

Tools added this round (scratchpad, not in the repo): vt2.py (vtable slot names from
.rel.dyn), emu.py (linear MIPS register emulation: GOT callee names, literal strings,
this+off stores; delay slot handled), tab.py (button table from emu output).

Open items after round 3 (ordered):
1. NK2SimpleCalImpl (45 functions; header from the layout above).
2. NK2Scical (41) and NK2ScicalImpl (34); NK2Scical createAllPushButton is 44 calls
   (use emu.py + tab.py; the x values there are still open).
3. NK2Calculator (24).
4. NK2LineEdit::keyPressEvent full path; mouseInputFlag writers.
5. C level: ScicalProgram, scical_*, Cal* helpers, FormulaInit/Button, GetInput, InitDspBuf,
   LastType, CalParamInit, ns_CalcSearch, CalTry9588, help_key_process, vk_escape_process, wm_*.

## libscical: round 4 (classes NK2SimpleCalImpl .. NK2Calculator)

Commits (opie-vendor, detached HEAD; noah-libs-work fast-forwarded to the last one, see report):
- 0d8d1a44e batch 4: NK2SimpleCalImpl (header, source, vtable identical, layout checked).
- be62480a9 batch 5: NK2Scical (vtable identical; 0x1a0 size).
- 2d0620f85 batch 6: NK2ScicalImpl (vtable identical; 0x878 size).
- 535503a09 batch 7: NK2Calculator (vtable identical); NK2MultiLineEdit moc include fix;
  NK2SimpleCal friend for NK2Calculator (no layout change).

Status of the classes:
- NK2SimpleCal (round 3), NK2SimpleCalImpl, NK2Scical, NK2ScicalImpl: built; exports present
  (NK2ScicalImpl: one extra export, the complete-object dtor D2, a compiler alias; RE).
  [Audit 2026-12-15: the vendor never declares this dtor; its D0/D1 are WEAK, i.e. implicit.
  Removing our user-declared dtor should drop the D2 export.]
- NK2Calculator: built; exports present; GetButtonImage APPROXIMATE (see below).
- NK2LineEdit::keyPressEvent: PARTIAL (4660-byte vendor function; the key table, the
  marked-text and decimal-point rules are not reconstructed). BLOCKER: each branch must be
  read from the disassembly (about 1200 instructions); not done in this round.
- mouseInputFlag writers: all four are reproduced (NK2LineEdit::keyPressEvent on Return/Enter
  sets 0; NK2SimpleCalImpl::simplecalImplInit sets 0; processACKey sets 0;
  simplecaDigitDelKeyProcess sets 1).
- C-level UI (ScicalProgram, scical_*, Cal* helpers, FormulaInit/FormulaButton, GetInput,
  InitDspBuf, LastType, CalParamInit, ns_CalcSearch, CalTry9588, help_key_process,
  vk_escape_process, wm_*, globals formula, tempBuffer, sCalOp, sCalCurOp, pCalHelpData,
  g_CJGS_Opie_Path, CalButton, CalDOpr, CalEqual, CalKeyTransC/S, CalSOpr, CalcDouble2Str{2,8,16},
  CalcStr2Double{2,8,16}, scical_set_TrigMode, scical_wm_create*, scical_WM_NOTIFY_PARM_ID_MENU_NUM,
  wm_delete_process): NOT STARTED. The NK2 classes refer to several of them (g_CJGS_Opie_Path,
  scical_* and Cal* helpers are declared extern in the sources), so the library is not
  complete until they exist.

Export status (make check, round 4 end): vendor 351, ours 306; missing 46 (the C-level names
above, _ZN11QCloseEvent/QPaintEvent inline members (dtor/vtable, weak in the vendor), and
NMTagButton::getTag (inline in batch 1)); extra 1 (NK2ScicalImpl D2). NEEDED identical.
Vtables: identical for NK2SimpleCal, NK2SimpleCalImpl, NK2Scical, NK2ScicalImpl, NK2Calculator.

Window size (round 4; all vendor values, no sizing changed):
- NK2Scical::createAllPushButton: display NK2MultiLineEdit setGeometry(42,4,268,62);
  labels setGeometry(4,1,30,13) "dec", (4,15,30,13) "deg", (4,29,30,13) "2nd",
  (4,43,30,13) "hyp" (hidden), (4,57,30,13) "mem" (hidden); 44 keys NMTagButton
  setGeometry(x,y,30,23) (equ key (278,158,30,51)); x in {20,54,86,118,149,181,213,246,278},
  y in {74,102,130,158,186}. No setFixedSize, no desktop() read in this class.
- NK2Calculator::paintEvent: setFixedSize(320,240) (kept).
- NK2Calculator::GetButtonWidth: 39 (0x27), or the base width for button 5 in the simple mode.
- NK2Calculator ctor: clearWFlags(0x200) (the vendor clears bit 9 of the widget flags).
- Open items from round 3 (x unresolved for NK2Scical) are closed by the table above.

GetButtonImage (NK2Calculator) RE: the branch tree for buttons 4, 5 and 6 and the simple-mode
icons follow the decompile nesting; button 6 (sci mode), button 4 (simple mode), the speaker
icons (simple mode) and the button-4 sci icons (by iCalSort) are the vendor file names; the
button-5 sci icons follow the vendor nesting as read (not verified). Other buttons return an
empty image (vendor). The vendor's image cache is not used (no QCache call found in the
function).

Next (in order): (1) NK2LineEdit::keyPressEvent full path; (2) the C-level UI code (start with
ScicalProgram, scical_key_process_program, scical_set_TrigMode, scical_wm_create_init, the
Cal* helpers, then the formula globals).

## libscical: round 5 (C-level code; NK2LineEdit still partial)

Commits (opie-vendor; noah-libs-work at 27c013b14):
- 0bd3dd033 libsciparser: CalcDouble2Str takes (double, char *out) (header and definition).
- 27c013b14 libscical C-level code: scical_calc.c (pure C), scical_conv.cpp (C++ linkage window
  entries), scical_keys.cpp (Qt side: ScicalProgram, scical_key_process_program, OPIEDIR init),
  scical_c.h, the formula and key tables (generated), nk2scical.h fix, tests/ (differential test).

Findings that change earlier notes:
- o32 hard-float: a double takes the first two integer argument slots, so (double, int, int,
  char *out) puts out on the stack. The vendor calls CalcDouble2Str/2/8/16 with out in a2, so the
  prototype is (double, char *out). The libsciparser header had the wrong form.
- NK2Scical.h: scical_key_process_program is C++ linkage (_Z26...), not extern "C".
- Delay slots: several branch blocks in FormulaButton and CalButton set registers in the delay
  slot (e.g. "li v0,3" before the store at 15858; "addiu v0,-1" before the blez exits of the
  trig flag paths; the 'x' compare in the 'e' path). The reconstruction follows the executed order.
- FormulaButton: the vendor's [36,60] path reads the tokenizer cursor s5 that is not set on that
  path (it keeps the caller's value). The reconstruction starts at the display start (RE, probable
  vendor defect; in the differential test the vendor is called with s5 set to the display).
- Table B(5) includes type 9 (1566c); table B(7) and LastType < 0 read the word before the table
  in the vendor (reconstruction uses 0; RE).
- CalButton handlers store through the iCalCurKey pointer (s1 = &iCalCurKey), not iCalState.

Verification (tests/difftest.c, run with `make -C tests run`):
- The vendor machine code runs under qemu-mipsel (GOT patched from tests/got_table.inc, mocks for
  libsciparser and libm); the reconstruction is run on the same random states; results and buffers
  are compared.
- Matches: LastType, FormulaInit, CalKeyTransC/S, CalcStr2Double2/8/16, GetInput, CalParamInit
  (integer part), and FormulaButton except the final InitDspBuf output.
- [Superseded by round 6: the artifact affects only static binaries, and the difftest now
  links dynamically, so these FP paths are runtime-checked.]
  NOT checkable here: qemu-mipsel mis-executes the mips1 floating-point compare and conversion
  sequences (c.cond compares the first operand with itself; mtc1/cvt chains return wrong values),
  so the vendor's floating-point paths (CalcDouble2Str*, InitDspBuf, CalEqual/CalDOpr/CalSOpr
  trig, CalButton sign/memory, CalcStr2Double conversions inside the tokenizer) give results that
  do not reflect the device. These paths are reviewed by reading only.

Still open:
- NK2LineEdit::keyPressEvent: partial (see scratchpad analysis: the table search, marked-text and
  dispatch structure, the constants; the digit, backspace, delete and cursor bodies are not
  translated). Blocker: branch-by-branch reading of about 500 instructions after the table search
  and no runtime Qt test here.
- ScicalProgram and scical_key_process_program: built, not run (Qt).
- Exports: all C-level names present; missing only the earlier-batch inline names
  (NMTagButton::getTag, QCloseEvent/QPaintEvent members). NEEDED identical.

## libscical: round 6 (CalSOpr semantics, difftest harness fixes)

Method: resolved the vendor's CalSOpr/CalEqual GOT slots (DT_MIPS_GOTSYM mapping, `_gp` =
.got + 0x7ff0) and walked the disassembly branch by branch; fixed the difftest harness
where it generated unreachable states or ran the mocks through broken libm helpers.

Findings and changes:

- **CalSOpr operand**: the vendor's `CalSOpr(p, key)` ignores `p`. `(double)p` is stored on
  the stack (0x16924) but overwritten by the `GetInput()` result (0x1693c) before the
  dispatch, and every handler works on f0 (the GetInput result). The reconstruction used
  `(double)p` -- fixed to `GetInput()` (scical_calc.c). `p` kept in the signature (vendor
  ABI) but marked dead.
- **Trig family no-op path**: the vendor's `iCalHyp == 0` path (reached via `blez` with
  `li v0,-1` in the delay slot) resets BOTH flags to -1 before falling into the common
  block; the reconstruction stored 0/0. Fixed (scical_calc.c). The full trig mapping was
  verified against the vendor slots: sin = Sin/Sinh/Asin/Asinh, cos = Cos/Cosh/Acos/Acosh,
  tan = Tan/Tanh/Atan/Atanh, selected by (iCalInv, iCalHyp) with both flags reset to -1
  after every operation.
- **CalSOpr special handlers**: all 11 verified against the vendor table (0x5a2fc, 51
  entries): 0x11 pi (rodata constant); 0x12 CalcExp; 0x17 CalcSqrt; 0x19 CalcSquare;
  0x1a CalcLog; 0x1b CalcLog10; 0x1c CalcFact (called with f12 only -- a1/a2 are leftovers
  in the vendor too); 0x1d CalcInverse; 0x2a (double)(~(int)x); 0x2f modf(x,&ip) -> ip;
  0x43 CalcDivide(x, 100.0). All match the reconstruction's switch.
- **CalEqual operator dispatch**: the 24-entry table (0x5a23c) maps tagA 0x16/0x18/0x22/
  0x23/0x25/0x28/0x2d to CalcExp1Y/CalcExpY/CalcDivide/CalcMod/CalcMultiply/CalcMinus/
  CalcPlus and 0x24/0x26/0x27/0x29 to inline (double)(ia&ib)/(ia|ib)/(ia^ib)/(ia<<(ib&31));
  the other entries are no-ops (loop continues). The vendor's loop CONTINUES after the call
  (the Ghidra "return" was a misread of the tail jump); the reconstruction matches.
- **difftest harness**: (a) iCalOpIndex clamped to -1..4 (the vendor sCalOp is 80 bytes =
  5 entries; values above made both sides run past the array into different .bss
  neighbours). (b) The modf/fmod mocks no longer use (long long) casts -- under -static the
  toolchain libm.a soft-float __fixdfdi/__floatdidf win over libgcc's and read their
  argument from a0/a1 instead of f12/f13, returning layout-dependent garbage. (c) **The
  difftest binary is now linked DYNAMICALLY**: qemu-mipsel mis-executes FP code in
  STATIC binaries of this toolchain. Isolated with small test programs: in a static
  binary the FP comparisons return contradictory results (`ip==7 && ip==0 && ip==-99`
  all true for the same ip; `ax==0.4375 && ax==7` both true; the base formatter's loop
  never terminates and always ends in the error path), while the identical dynamic binary
  is correct (and 7.9+0.5 == 8.4 holds only in the dynamic one). The vendor image is
  mapped by the test itself, so only the test binary's own FP behaviour depends on the
  linking. All earlier static difftest disp-field results are therefore suspect; the
  state fields (integers) were unaffected.
- difftest after the fixes, DYNAMIC (2000 trials, seed 12345): CalEqual 0, CalDOpr 0,
  CalSOpr 0, InitDspBuf 0, FormulaButton 0; the remaining CalButton 79 was the key-10
  handler (below). The whole Cal* mismatch cluster (660/205/64 under the static binary)
  was the qemu static-FP artifact -- the reconstruction matches the vendor on all of
  them. The InitDspBuf sort-3 quirk (missing `mov.d f12,f20`) does not show: with the
  dynamic libc the memset leaves f12/f13 alone, so the vendor's sort-3 path formats x
  correctly (as on the device); the reconstruction passes x explicitly and matches.
- **CalButton key 10** (the last 79 mismatches): two vendor quirks, both fixed.
  (a) The "iCalCurKey = 10" store sits in the DELAY SLOT of the "iCalState != 0"
  branch (0x17254/0x17258) -- it is UNCONDITIONAL (the reconstruction guarded it).
  (b) The display edit (iCalState == 0 only, 0x1725c..0x172b4): with pos = the display
  length (count capped at 32), lengths 0 and 1 become "0", lengths 2..31 keep their
  first pos-1 characters, a full 32-character buffer is truncated to 31. The keep
  length is pos-1 (not pos-2) because the loop's exit increment (0x17288) is in the
  branch delay slot and runs on the NUL exit too. Verified across sorts and lengths
  with the DT_*FORCE hooks (added to difftest: DT_DISPFORCE/DT_KEYFORCE/
  DT_CSTATEFORCE/DT_ERRCFORCE).
- **difftest is now fully green: 18 cases x 2000 trials x 3 seeds (12345, 777,
  20261215) -- 0 mismatches everywhere.** The libscical C-level reconstruction matches
  the vendor on every tested state and buffer.

## libsciparser: round 7 (the last two UNRESOLVED items)

- **UI globals: CONFIRMED.** Types verified against the vendor's exported symbol
  sizes (readelf): all 17 globals are exactly as declared in sciparser.h (4-byte
  ints, 8-byte doubles fCalMNum/iResult/fCalEquOpd, 1-byte iCalMState/_CalcErr,
  4-byte pointers). `_CalcErr` lives in .bss, the rest in .sbss -- a linker
  alignment detail (sbss is 8-aligned, bss 16), both zero-started, no ABI effect.
  Meanings follow the vendor's own use sites, now all vendor-verified: the C-level
  state machine is difftest-green (iCalSort number base 0 hex/1 dec/2 oct/3 bin,
  iCalInv/iCalHyp trig flags, iCalOpIndex, iCalCurKey, iCalState, iCalMState +
  fCalMNum memory, IsResult, fCalEquOpd repeated-'=' operand, _CalcErr codes,
  pCalDspBuf/pCalBufTmp), and the nk2scical decompiles give iCalTm (angle mode
  0 deg/1 rad/2 grad, 3 menu-only; copied into the parser's clamped static
  CalcTrigMode via libscical's scical_set_TrigMode -> CalcSetTrigMode -- export
  chain confirmed in both symbol tables), iShift (shift toggle, key 0x10) and
  iCalType (0 normal, 1 formula mode). iResult = the last CalcParser result.
  Per-variable table now in sciparser.h.
- **intopost unmatched ')': root cause decoded and runtime-verified.** The pieces:
  (1) strtoin pushes an implicit '(' (tag 1) SENTINEL first (vendor 0x5cd0; the
  reconstruction already mirrors it) and the END marker shares tag 2 with ')' --
  a direct probe (dlopen + strtoin/intopost, token dump) shows every expression's
  list as [sentinel(1), ..., END(2)], and '+' is tag 3, not its ASCII code.
  (2) The sentinel is what makes the pop-until-'(' loops terminate: the final END
  flushes the operators down to the sentinel and stops there. That is why "2",
  "1+2" and "(1+2" are fine.
  (3) The vendor's ')' loop (intopost 0x7098..0x7100) has NO empty-stack check --
  unlike the operator branch's inner loop, which tests tag == -1 and goes to
  push_cur (0x6f7c). An unmatched ')' pops the SENTINEL off the operator stack;
  the next tag-2 token (another ')' or the END marker) then underflows.
  (4) Underflow = infinite loop: pop safely returns tag -1 (count word at
  sentinel+0x14), the loop pushes the garbage item {tag:-1, val:0} onto the
  output stack, 24 malloc bytes per iteration. push (0x50cc) never checks
  malloc's return; the store at 0x511c writes through the NULL node.
  Verified with qemu -strace on "1+2)": mmap(1MB) storm -> ENOMEM ->
  SIGSEGV si_addr=NULL. "1+2))" crashes the same way; "(1+2", "1+(2+3)",
  "((2))" are fine.
  [REVERSED 2026-12-19: the defect is now reproduced literally; see the
  natural-source round at the end.] The reconstruction stops at the -1 (its
  pop-until-'(' loop breaks) and CalcParser returns calpost's 3 -- deviation KEPT: the vendor behaviour is an
  environment-dependent OOM crash (and a stray ')' cannot be produced by the
  calculator's key dispatch), not behaviour worth replicating. The RE comment in
  sciparser.c now carries the full mechanism.
- Harness re-run after the round: run-diff.sh cases-num.txt IDENTICAL (177
  lines); fmt-diff.sh 275968 cases 0 mismatches, qemu-vs-host identical.

## libscical: round 8 (GetButtonImage verified; NK2SimpleCal +0xc8 traced)

Two more statically tractable libscical items resolved (no QWS needed):

- **GetButtonImage branch tree: verified against the disassembly, one error fixed.**
  The vendor function (0x10730..0x129f4, 8900 bytes, -O0 with inlined QString
  refcounting) was mapped block by block. Mechanics decoded:
  - Entry: pressed = state&1 (0x10770); alt = (state>>1)&1 when pressed (0x107c0),
    else forced 0 (0x10788). Button dispatch: 5 -> 0x107d0, 6 -> 0x10a84,
    4 -> 0x10cdc, anything else -> empty QImage (0x107a0).
  - String references use the reference-point trick: `lw a1,[gp-32732]` (a GOT slot
    holding 0x60000 at link time) + `addiu a1,a1,-OFF`; the GOT slots bind
    POSITIONALLY to dynsym entries (idx = GOTSYM + slot - LOCAL_GOTNO, no .rel.got
    relocations -- the same mechanism gen_got.py already used for difftest).
    Slot -30688 (0xa1630) binds to dynsym 594 = iCalSort.
  - Button 6: !bSciMode (this+0xd8) -> empty; else alt ? pic_to_simplecal_btn2 :
    pic_to_simplecal_btn. Button 5: bSciMode -> alt ? pic_jinzhi_btn2 :
    pic_jinzhi_btn (0x10f34); else reads pSimplePage (this+0xd0) and
    `*(int*)(pSimplePage+0xc8) == 1` -> speaker-on icons, else speaker-off icons
    (alt picks the 2 variants). Button 4: !bSciMode -> alt ? pic_to_scical_btn2 :
    pic_to_scical_btn; bSciMode -> iCalSort == 1 ? (alt ? pic_degree_btn2 :
    pic_degree_btn) : **pic_degree_btn_.png for BOTH alt states** (the two identical
    blocks at 0x111a4/0x11ce4, string at rodata 0x59ad8).
  - The reconstruction's button-4 sci non-decimal path had the jinzhi pair (a
    decompile-nesting misread, exactly what the audit row flagged); fixed to
    pic_degree_btn_.png. Everything else matched. Deviation kept: the vendor reads
    pSimplePage without a NULL check; the reconstruction guards.
  - The export delta is unchanged after the fix (the known 8-line pre-existing set).
    [Audit 2026-12-15: the 8 lines have fixable causes (F1/F2 event constructions,
    out-of-line getTag, implicit NK2ScicalImpl dtor); see the audit block at the top.]
- **NK2SimpleCal ctor +0xc8: claim verified, first use traced.** The vendor ctor
  (0x49460..0x49f00) contains zero stores to offset 200 (0xc8). The first use is
  GetButtonImage's button-5 speaker-icon check above. Effect: on first paint the
  vendor may show the speaker-on icon when the uninitialized heap word happens to
  equal 1 (nondeterministic); the reconstruction stores 0 and deterministically
  shows speaker-off. Deviation kept.

libscical audit after round 8: CONFIRMED 14, FIXED 2, UNRESOLVED 11 (of 27).

## Approximation audit, round 2 (libsciparser, libscical, scical app)

Scope: every `RE:` marker in `opie-vendor/noah-libs/libsciparser/`, `noah-libs/libscical/`
and `noah-apps/scical/`. Classes: CONFIRMED (matches the vendor: disassembly or a run
against the vendor), FIXED (changed to match, re-checked), UNRESOLVED (blocker given).

Oracle: the vendor libraries run under qemu-mipsel. libsciparser: `tests/numh.c` loads a
library with dlopen and runs one case per forked child (a crash is reported, not fatal);
`tests/run-diff.sh`, `tests/cases-num.txt`, `tests/gen-str-cases.py`, `tests/str2d_model.py`.
libscical: the vendor libscical loads by dlopen for the base parsers; the formatter and
operator paths use `tests/difftest.c` (vendor image, GOT patched from `got_table.inc`).

Commits: libsciparser `1946ad085`; libscical `533dbf69f` (the formatter ABI change, WRONG: see
the correction below); reverted in `ef8cb3c7c`. Correction: the vendor's two-argument prototype
`(double x, char *out)` is right: o32 hard-float gives out to $a2 (checked with a one-function
compile). The 4-argument change put out on the stack, which made the vendor fault (a2 = 0)
and made the difftest disagree. That fault was ours, not the vendor's.

### libsciparser

| Item (file:line) | Class | Evidence |
|---|---|---|
| CalcPlus decimal alignment (sciparser.c, CalcPlus) | FIXED | Disassembly 0x358c..0x3a00: em = max(floor(log10\|a\|), floor(log10\|b\|)), p = 10^(em-14), |s| < p gives 0, es >= em gives the raw sum, else p * trunc(s*10^(14-em) +/- 0.5). 3000 random sums and differences and 15 probes identical. |
| CalcRound sign (CalcRound) | FIXED | Disassembly 0x1c10: round half up of \|x\| (fmod by 1), then the sign. CalcRound(-1.5) = -2 (was 2). |
| CalcExp1Y (CalcExp1Y) | FIXED | Disassembly 0x31e0: pow(a, 1/b); a < 0 gives -pow(-a, 1/b) and needs fmod(b,2) != 0; b = 0 and a = 0 with b <= 0 give -3. Old code had the arguments swapped. Cases identical. |
| CalcSin / CalcCos poles | FIXED | Disassembly 0x4e78 (sin) and 0x4d08 (cos): modf(\|x\|/pi) (cos: \|x-pi/2\|/pi) below 1e-14 returns 0 with no error. sin(180 deg) and cos(90 deg) were not zero before. |
| CalcTan poles | CONFIRMED | Disassembly 0x4b44: same structure as the fixed functions (two modf tests, error -3 for the pi/2 pole). Cases identical. |
| CalcStr2Double (text to double) | FIXED | Disassembly 0x1cf8..0x204c. Grammar: states 0..4, spaces skipped, sign at start and after e, errors -4 (sign), -5 (dot), -6 (e without mantissa), -7 (other), -3 overflow. Value: Horner digits, fraction digit k divided by 10 k times, sign on a nonzero value, exponent by repeated x10 or /10. Matched the vendor on 6605 + 4000 + 3000 strings and 184 exponent cases. strtod was not identical (about 1 in 3 random decimals differ by ulps). |
| CalcDouble2Str (formatter, decimal) | FIXED | Measured (vimg, signif 10, sep 1): mode 0 gives "5" for 0.5 (vendor "0.5"), "1" for 0.1 (vendor "0.1"), "1E20" vs "100000000000000000000"; mode 3 (the default) gives "1.23456789E03" for 123456.789 (vendor "123.456789E03"). 68 of 90 cases differ (fo3 vs vimg, round 2). The vendor routine is fully transcribed (round 3): fmt-diff.sh, 83968 cases, 0 mismatches (qemu vs vendor); the qemu run of the reconstruction is identical to a native host run. |
| CalcAngle (static helper) | CONFIRMED | CalcSin/Cos/Tan/Atan identical in trig modes 0, 1 and 2. Disassembly: the helper is called with (&x, 0). |
| CalcDeg constant 3.1415926535898 | CONFIRMED | .rodata 0x7690 holds that value (not the true pi); CalcDeg(1) identical. |
| CalcFact (Stirling above 20) | CONFIRMED | 52 inputs identical: 0..30, 0.5, 1.5, 2.5, -1, -0.5, 20.5, 21.5, 50, 100, 170, 172, 200, 1e10, 1e300, inf, nan, -0, 0.1. |
| Node layout (16-byte item, 24-byte node) | CONFIRMED | stackdestroy reads next at +20 and prev at +16; pop_front copies the first 16 bytes. |
| pop_front (vendor bug kept) | CONFIRMED | Disassembly 0x5fa4: the tail pointer is not updated when the last node is popped; an empty list gives tag 0xff. |
| stackdestroy | CONFIRMED | Disassembly 0x5f38: frees the predecessor of each node after the head, then free(NULL). |
| Operator names and matching (strtoop) | CONFIRMED | 30 targeted expressions (and, or, xor, not, lsh, deg, %, int, ceil, floor, round, acosh, asinh, atanh, ...) and 967 random expressions: identical. |
| strtoin token list layout | CONFIRMED | Identical parse results on the random set; the layout only matters through calpost, which agrees. |
| intopost, '^' right-associative | CONFIRMED | 2^3^2 = 512 and 2^3! identical. |
| intopost, unmatched ')' | CONFIRMED (round 7; deviation kept) | Root cause decoded and runtime-verified (see the round 7 section): strtoin's implicit '(' sentinel makes the pop-until-'(' loops terminate; the vendor's ')' loop lacks the empty check the operator branch has, so an unmatched ')' pops the sentinel and the next tag-2 token underflows into an infinite 24-bytes-per-iteration push loop; push never checks malloc and writes through NULL (qemu -strace: mmap storm -> ENOMEM -> SIGSEGV si_addr=NULL). The reconstruction stops at -1 and returns 3; deviation kept (environment-dependent OOM crash, not producible from the key dispatch). |
| calpost operand order | CONFIRMED | 8-3-2, 1-2-3, 8/4/2, CalcMinus/CalcDivide operand order identical. |
| Unary minus before a function or parenthesis | CONFIRMED (reproduced, not fixed) | 84 targeted and 1500 random expressions: the set of crashes and hangs (SIGSEGV, SIGALRM) is identical on both sides; the vendor defect is kept. |
| UI globals (sciparser.h:14, sciparser.c:23: iCalTm .. iCalType, iShift, ...) | CONFIRMED | Round 7: types verified against the vendor's exported symbol sizes (all 17 as declared; _CalcErr in .bss, the rest in .sbss -- linker alignment, both zero-started). Meanings from the vendor's own use sites: difftest-green C state machine (iCalSort base, iCalInv/iCalHyp, iCalOpIndex, iCalCurKey, iCalState, iCalMState/fCalMNum, IsResult, fCalEquOpd, _CalcErr, buffers) + nk2scical decompiles (iCalTm angle mode via CalcSetTrigMode, iShift, iCalType). Per-variable table in sciparser.h. |
| General notes (sciparser.h:5, sciparser.c:13-14) | N/A | Not approximations. |

Numbers: 22 items; CONFIRMED 16, FIXED 6, UNRESOLVED 0 (round 7 resolved the last two:
UI globals, unmatched ')'). The formatter row moved to FIXED in round 3 (83968 cases,
0 mismatches; round 7 re-ran it: 275968 cases, 0). The two figures are the same harness with
different random counts: 128 settings × 656 values vs 128 × 2156 values (default nrandom). Note: the libsciparser test harnesses
(fmt-diff.sh, run-diff.sh) also run the reconstruction under qemu-mipsel -- they link
dynamically already (qemu -L), so they are not affected by the static-FP artifact; but
any FUTURE static test binary must be avoided (round 6).
The libsciparser `make check` (exports, NEEDED) passes after the changes.

### libscical

| Item (file:line) | Class | Evidence |
|---|---|---|
| CalcDouble2Str2/8/16 ABI (scical_calc.c, scical_c.h) | CONFIRMED | (double, char *out) is right: the vendor InitDspBuf tail-calls them with a2 = pCalDspBuf (0x15140..0x15258). The 4-argument change (533dbf69f) was wrong and is reverted (ef8cb3c7c). |
| CalcDouble2Str2/8/16 output (scical_calc.c, scical_double2str_base) | FIXED (NaN) and CONFIRMED | NaN gave an empty string with -3; the vendor gives "0" with no error (fixed, commit 94b5cc514). On 1272 values in the three bases (basetest.c on MIPS vs the dlopen'd vendor libscical): identical. |
| CalcStr2Double2/8/16 (sign, digits, error 0xf9) | CONFIRMED | 5454 strings identical with the vendor libscical (dlopen harness). |
| GetInput, LastType | CONFIRMED | difftest cases 6 and 7: 0 mismatches in 300 trials each. |
| InitDspBuf | CONFIRMED (dynamic difftest) | Round 6: two harness bugs made the earlier results meaningless -- the modf/fmod mocks used (long long) casts (under -static these resolve to the toolchain libm.a SOFT-FLOAT __fixdfdi/__floatdidf, argument in a0/a1 instead of f12/f13 -> garbage), and the static difftest binary itself mis-executes FP code (see the round-6 section). Mocks rewritten with (int) casts; difftest linked dynamically. Now 0 of 2000. Vendor quirk kept as a note: the sort-3 (binary) path tail-calls CalcDouble2Str2 WITHOUT reloading f12 from f20 (the sort 0/1/2 paths have "mov.d f12,f20"; 0x15258 does not), so the binary display depends on f12 surviving the memset call; with the device's and the dynamic libc's memset it does, and the reconstruction (which passes x explicitly) matches. |
| MyPushButton size 30x23 (mypushbutton.h:6, .cpp:9) | CONFIRMED | Constructor immediates (setFixedSize(0x1e, 0x17)) read from the vendor (round 2 notes). |
| NMTagButton clicked picture at (1,1) (nmtagbutton.cpp:78) | UNRESOLVED | Paint code; no Qt runtime here (QWS and the device needed). |
| NMTagButton mouse handlers test the button word (+0x1c) (nmtagbutton.cpp:92) | CONFIRMED | Read from the vendor handlers (round 2). |
| NK2MultiLineEdit::focusInEvent empty (nk2multilineedit.cpp:22) | CONFIRMED | Vendor body is a plain return. |
| NK2SimpleCal ctor does not store +0xc8 (nk2simplecal.cpp:59) | CONFIRMED (round 8; deviation kept) | Verified: the vendor ctor (0x49460..0x49f00) has zero stores to +0xc8. First use traced: GetButtonImage's button-5 branch reads `*(int*)(pSimplePage+0xc8) == 1` (0x107e0..0x107f0) to pick the speaker icon. Effect: the vendor may show the speaker-on icon on first paint if the heap word happens to be 1 (nondeterministic); ours stores 0 and deterministically shows speaker-off. Deviation kept (an uninitialized read is environment-dependent). |
| NK2Calculator update() vs region event (nk2calculator.cpp:95) | UNRESOLVED | Paint and event path; needs the Qt runtime. |
| Slot access of NK2SimpleCal, NK2SimpleCalImpl, NK2Scical, NK2ScicalImpl (.h) | UNRESOLVED | The moc table gives the names only; the access bits are not recovered. No ABI effect. |
| NK2SimpleCalImpl sound and key mapping (nk2simplecalimpl.h:20) | UNRESOLVED | Button ids are QButtonGroup insertion order; needs the device to confirm the sound and key pairs. |
| NK2LineEdit::keyPressEvent (nk2lineedit.h:7, .cpp:14) | CONFIRMED | COMPLETE: the vendor function is 4660 bytes (key table, marked-text and decimal-point rules); The full vendor function (4660 bytes) is translated; no Qt runtime to test. |
| mouseInputFlag writers (nk2lineedit.cpp:21) | CONFIRMED | All four writers reproduced in round 4 (Return/Enter, simplecalImplInit, processACKey, simplecaDigitDelKeyProcess). |
| Operator int conversion clamp (scical_calc.c:357) | CONFIRMED (dynamic difftest) | Round 6: the CalEqual/CalDOpr/CalSOpr differences were the qemu static-FP artifact, not a clamp difference. With the dynamic difftest all three are 0 of 2000 (fCalEquOpd, sCalCurOp, sCalOp and the displays all match), so the clamp and the (int) conversion behaviour agree with the vendor on the tested set. |
| disp[-1] read when the index is negative (scical_calc.c:960) | UNRESOLVED (deviation kept) | The vendor reads one byte before the display buffer; the reconstruction uses 0. Undefined in the vendor. |
| Negative result word before the table (scical_calc.c:982) | UNRESOLVED (deviation kept) | Same kind: the vendor reads the word before the table; 0 is used. |
| Display start instead of s5 (scical_calc.c:1157, tests/difftest.c:11) | UNRESOLVED | Vendor FormulaButton [36,60] path reads a register the caller leaves; the test sets it, so the vendor's real behaviour is not measured. |
| CalOpCur fields and sCalOp depth 5 (scical_c.h:11, :22; scical_calc.c:20) | CONFIRMED | Round 6: the vendor sCalOp symbol is 80 bytes = 5 x 16 (readelf symbol size), stride 0x10 confirmed in the CalEqual/CalDOpr dispatch. The earlier difftest sCalCurOp differences came from the harness generating iCalOpIndex values above the depth (up to 10 -- both sides ran past the array into different .bss neighbours; clamped to -1..4) and from the qemu static-FP artifact; with the dynamic difftest CalEqual/CalDOpr/CalSOpr are 0 of 2000 including sCalOp/sCalCurOp. |
| formula[360] table (scical_c.h:24) | CONFIRMED (tested set) | The "1 of 300 trials differ" was the qemu static-FP artifact; with the dynamic difftest FormulaButton is 0 of 2000 (token texts, types and the display output all match on the generated cases). |
| myselfnewline wrap: word-continue characters (myselfnewline.cpp:4, :11) | UNRESOLVED | QString code; the vendor QString is not built for qemu here. |
| myselfnewline temporaries and scalar delete (myselfnewline.cpp:103, :110, :127) | UNRESOLVED | Inline and temporary details; no test. |
| scical_conv: byte cleared at offset 7137 (scical_conv.cpp:27) | UNRESOLVED | Field of the window object not identified. |
| scical_keys: static constructor (scical_keys.cpp:32) | UNRESOLVED | Not run (Qt). |
| GetButtonImage branch tree (nk2calculator.cpp) | FIXED | Round 8: full tree verified against the disassembly (0x10730..0x129f4) -- dispatch (5/6/4 else empty), pressed/alt bits, bSciMode (this+0xd8), speaker flag (*(pSimplePage+0xc8)==1), all 14 file-name blocks. One error found and fixed: button 4 sci mode with iCalSort != 1 uses pic_degree_btn_.png (rodata 0x59ad8) for BOTH alt states (two identical blocks 0x111a4/0x11ce4); the reconstruction had the jinzhi pair (decompile-nesting misread). The jinzhi pair belongs to button 5 sci mode (0x10f34), which the reconstruction had right. Deviation kept: the vendor reads pSimplePage without a NULL check; ours guards. |
| CalButton key 10 (scical_calc.c case 0) | CONFIRMED | Round 6: the iCalCurKey store is unconditional (branch delay slot) and the display edit keeps pos-1 characters (the exit increment is in the delay slot); fixed and verified across sorts/lengths and in the fully green difftest. |

Numbers: the 33 libscical markers collapse to 27 items (header and general notes are not
approximations; several markers describe one item). After round 8: CONFIRMED 14, FIXED 2,
UNRESOLVED 11.
Blocker summary: no QWS/Qt runtime (the Qt classes and the paint/state items); the remaining
UNRESOLVED items are the vendor-UB deviations (kept), the FormulaButton s5 register defect,
the myselfnewline/scical_conv/scical_keys/GetButtonImage reading items, and the device-only
sound/key mapping. The difftest must stay DYNAMICALLY linked (qemu static-FP artifact).

**Audit 2026-12-15 reclassification** (the table above is kept as written):
- "NK2Calculator update() vs region event" → **deviation**, resolved statically (F1). The vendor
  posts a QPaintEvent for the title strip to the qwsManager.
- "scical_conv byte cleared at offset 7137" → CONFIRMED (harmless). The GOT value is 0xa0000
  (the source comment's 0xa00 is wrong), so the target is 0xa1be1, a file-static in .bss whose
  only reference is this store.
- The "NK2LineEdit::keyPressEvent CONFIRMED" row is confirmed by reading only. It repeats a
  sentence, and the earlier text at "NK2LineEdit" says PARTIAL.
- New deviations without RE: markers: F2, F3, F4 (medium), F5, F7 (low).
- Revised: CONFIRMED 15, FIXED 2, deviating 1 (F1), UNRESOLVED 9, plus the new F2-F7 rows.

### scical app (noah-apps/scical)

| Item | Class | Evidence |
|---|---|---|
| RPATH to the build machine's SDK path (main.cpp:9) | N/A (deliberate) | Build metadata; not reproduced by design. |

Audit 2026-12-15: the app's `make check` imports **fail** (8 QGList/QCollection names). The
vendor main.cpp pulled in qglist.h through some Qt header; `#include <qglist.h>` fixes it.

### CalcDouble2Str: facts from the vendor routine (round 2, for the next pass)

Tools: `opie-vendor/noah-libs/libsciparser/tests/vimg.c` (the vendor image, GOT patched from
`got_sciparser.inc`; run `vimg <vendor libsciparser.so> cases-fmt.txt`). `numh` with
`NOFORK=1` works too (the ABI is `(double, char *out)`: out is $a2). Reference outputs:
`cases-fmt.txt` (modes 0..3 x 18 values at signif 10, sep 1; then signif 14/3, sep 0).

Established from the disassembly (not yet a complete model):
- Entry: `_CalcErr = 0`; mode = byte at anchor+31104 (default 3), separator flag = anchor+31105
  (default 1), signif = bss anchor+31569 (0 until CalcSetSignif). Anchor = base + 0x40000.
- NaN: writes out[1..3] = "aN\0" and leaves out[0] alone (the output is then "" when the
  buffer was cleared). Inf: "Inf" for both signs. Zero: "0".
- Normalisation: E = floor(log10 |x|) (trunc to int); f20 = |x| divided by 10 E times (E > 0)
  or multiplied by 10 -E times (E < 0). E = 0 skips it.
- Signif: mode 1 adds 1 to signif; a value outside 1..14 becomes 14 (signif in s4).
- Rounding offset: f2 = 5.0 divided by 10 signif times (= half a unit of the last digit);
  f22 = 10.0 divided by 10 signif times (the threshold). f12 = f2 + f20; if f12 >= 10 the
  value is divided by 10 and E is increased by one (carry).
- Digits: first digit = trunc(integer part of f12) after modf; then f12 *= 10 and
  f22 *= 10 per digit, digit = trunc(integer part), while f22 < f12 and fewer than signif
  digits. The digit string is in sp+32 (stored with a 0 after the last digit).
- Mode 2 (scientific, 2c34..): sign and "E" exponent use s5 = (E < 0) and t7 = |E|; the
  exponent prints '+'/'-' and 2 digits, 3 digits when |E| >= 100 (magic 0x51eb851f division).
- Separator flag 0 inserts an apostrophe (39) after every third digit of the integer part
  (30xx..2fe8) and in the fraction; flag 1 does not (the sample outputs have no apostrophes).
- Unwritten: the mode 0/1/3 layout (2c30..2c44 branches to 3050, 3090, 3198, 31b4), the
  fraction copy with grouping (2d74..2df4), the exponent digits (2ec0..2f04), the zero trimming
  and the mode 1 end (2f68, 2f78, 2ff8, 302c, 3030..3044). Next step: transcribe those blocks
  from `objdump -d` of libsciparser.so (0x2c30..0x31dc), then compare with cases-fmt.txt.

## Fix pass 2026-12-15 (libscical): F1-F7 + the NK2SimpleCalImpl decode

Two opie-vendor commits on `noah-libs-work`; the full per-commit detail is in
audit/README.md ("fix pass" section). Summary:

- `63e98ec54` (round 1): the audit's F1-F4/F7 fixes (title-bar QPaintEvent to
  topData()->qwsManager, timerEvent QCloseEvent via sendEvent, ~NK2Scical wm_delete_process,
  ~NK2SimpleCalImpl calcStopMp3+DestroyMp3, execCalcTwice -0.0 normalisation) plus the
  export-delta causes (NMTagButton::getTag out-of-line, the NK2ScicalImpl user dtor removed —
  the vendor's is implicit). The "known 8-line export delta" is now EMPTY (make check:
  exports identical). difftest re-run green.
- `b9ef76762` (round 2): the audit's "not checked" NK2SimpleCalImpl list, decoded from
  libscical.so with the ann3 annotator + a GOT-slot resolver (ann-style tools miss the
  direct GOT refs — CalcNeg et al. resolve to the function address with no stub, which is
  how the audit's processMinusSubProgram "no CalcNeg" claim went wrong).
  - FIXED dealStdBtnGrp's '=' case (vendor 0x55660): iCalState==1 is tested FIRST; state 1
    always takes execCalcTwice (with iDigitFlagState==0 it routes through the input path —
    dOpd = input — 0x55820 → 0x55670 → 0x55830); other states store dOpd = input and apply
    execCalc only for states 0/2 (0x558e0/0x5598c); any other state just sets the flags.
    The old iDigitFlagState-first order deviated (states 0/2 with iDigitFlagState!=0 took
    execCalcTwice). The operator cases (+,-,x,/, ids 0-3, iOperation = 19+id constants
    verified) and the tail matched already.
  - FIXED dealDigitBtnGrp (0x53c50): the state!=0 branch normalises the display to "0" when
    it holds ANYTHING ELSE — operator!=(const char*, QString) with the literal on the left
    (0x53d98), then QString::operator=(const char*) (0x53f44) + vtable setText (0x53f64) —
    which is what makes the first digit after an operator REPLACE instead of append. The old
    inverted condition (`cur == "0"` → setText("0")) was a no-op. The reset block
    (iCalState==1 && iDigitFlagState==4) clears the display to "" (0x5ce24), not "0". The
    vendor's entry-time display->text() read is dead.
  - FIXED simplecaDigitDelKeyProcess (0x535a0): equivalent for all reachable ids (the ascii
    @0x5dce8 and keys @0x5dcb4 rodata tables are IDENTICAL for indices 0..11; the swapped
    k=ascii/a=keys fills are unobservable; the min(param,13) clamp differs only for
    unreachable params). Reproduced as found: the QKeyEvent is heap-allocated (new 24) and
    NEVER deleted — sendEvent is qApp->notify (qapplication.h:410) and does not take
    ownership — so the vendor leaks one event per keypress. Field stores match the
    constructor: type 6 (KeyPress), posted 0, state 0, accpt=1/autor=0 (|0x100 &~0x200 at
    0x538e8), count 1.
  - FIXED callKuPlayMp3File (0x52318): the QFileInfo is built from QString(path.latin1()) —
    a latin1 round-trip (QString temporary sp+24, QFileInfo sp+28; the delay-slot moves at
    0x523d0/0x523e8 assign the ctor args). Identical for the ASCII paths that occur here;
    reproduced as found. PlayMp3File(path.latin1(), 0, size, 0) + processEvents matched.
  - FIXED playSoundOneByOne (0x54ad8): NO early iMp3Stop check in the vendor — it starts
    with the base string; with iMp3Stop==1 at entry the do-while still plays once when
    IsMp3OnIdle and otherwise falls out to calcStopMp3(). The old early return deviated.
    (playResultSound DOES have the early check — 0x54e50 — and gates its in-loop calls.)
  - VERIFIED identical, no change: playResultSound (0x54e24 — the audit's "strcpy vs
    IsMp3OnIdle" note was a profile gap: both present; "0123456789.-XeE" is a per-call stack
    copy; snd mapping k<11→k, '.'→23, '-'→18, 'e'/'E'→27+hasE, hasE→28, the do-while and
    calcStopMp3 tail all match); execCalc (0x5294c — five simpleCalGetInputValue loads are
    per-case call sites, one executed per invocation; Calc±×÷ + getCalcGetLastError match);
    dealmemoryBtnGrp (0x5485c — the F5 "safer form" IS the vendor form: both id==0/1 branches
    test iErrState!=0 → playSound+return; id==1 uses CalcMinus, id==0 CalcPlus; the printf
    format matches @0x5ce94; the MR block sequence matches); playSound (0x524d0 — the
    29-entry kSoundFiles table is copied to the stack per call with the last entry peeled
    from the loop; iSpeakerOn@+0xc8, the idx>=0 gate, the do-while, the idx==22 skip and the
    !idle calcStopMp3 all match); processMinusSubProgram (0x52cdc — CalcNeg IS called, via
    the direct GOT slot at 0xa1adc; the whole body matches ours instruction-structure).
  - The kSoundFiles names (rodata 0x9f088 and 0x9f0fc — two identical 29-entry copies) are
    cal_zero..cal_cifang.mp3, matching the source table.

Build green; make check NEEDED+exports identical; difftest re-run green (2000 trials/case,
0 mismatches). GUI/sound behaviour read-verified only (no QWS/device).

Round 2b — `ec5325707` (the three remaining small NK2 items):

- FIXED NK2Scical::anglePopupMenu (vendor 0x197ec, 872 B; ours was 860 B, now 872 B = the
  vendor's size): the vendor reads iMode (+0x178) right after setDegreePopMenuItemno() and
  returns when it is non-zero (0x19824 lw / 0x1982c beqz → epilogue) — the angle menu
  (degrees/radians/grades) exists only in decimal mode. The old code had no guard. The tail
  goes popup → exec with NO setFocus(): the vendor has no vtable slot 136 call there (the
  audit's "one extra virtual call"); setCheckable (slot 111, TRUE) and setActiveItem (slot
  112) match both sides. Note this function's early-exit branch also explains the 12-byte
  size delta.
- VERIFIED identical, no change: NK2LineEdit::keyPressEvent (vendor 0x474a4, 4660 B; ours
  3492 B — the delta is the vendor building the 19-key T1 / 13-key T2 tables per call, a
  codegen artifact, not behaviour). The audit's "no QLineEdit::keyPressEvent call site
  visible (may be a tail call)" was a tooling gap: the vendor calls QLineEdit::keyPressEvent
  TWICE (0x47acc — the Escape branch, and 0x47c38 — the '.'-else branch) via the direct GOT
  slot 0xa1728 → stub 0x58f80 → the UND import (dynsym 656, which is also a LOCAL
  definition — the same pattern as ours at 0x27e30), and QWidget::keyPressEvent twice
  (0x478ec Return/Enter — followed by mouseInputFlag=0, 0x47930 mouseInputFlag==0 — reached
  via a beqz at 0x474f0) via the ZERO-valued GOT slot 0xa189c. Our binary has the same
  zero-slot import pattern (dynsym 750/749, slot 0x6e4e4 also zero) with matching call
  sites (ours: 0x12d7c/0x12ff8 QLineEdit, 0x12e6c/0x13014 QWidget). The vendor's
  keyPressEvent callee profile (deleteSelf ×23, QString(char*) ×20, text ×8, cursorPosition
  ×8, compare ×7, operator= ×6, find(QChar,int,bool) ×3, hasMarkedText/hasFocus/markedText/
  toDouble/number/remove/insert ×1 each) matches the 560-line path our source translates.
- VERIFIED identical, no change: NK2ScicalImpl::popErrorInformation (vendor 0x455f4, 1864 B;
  ours 1644 B). The "one extra tr()" is a SECOND tr(kErrSymbol) — the vendor's cases -5 and
  -4 each call tr('字符表达式符号错误') separately (0x45bdc and 0x45c84 both resolve to
  0x5cd1c); our merged block calls it once. tr() on the same string is pure → unobservable.
  All 11 unique message strings match (GBK: 提示/错  误 ！/确定/语法错误/函数未实现/除数
  不能为0/计算值范围溢出/符号错误/指数错误/字符错误/通用错误). The vendor's
  setCaption(tr("提示")) IS present — as a VTABLE call (vtable slot load, invisible to
  GOT-slot call profiling) matching ours. The ctor args match: (tr("提示") = text@sp+68,
  tr("错  误 ！") = caption@sp+64, Information, 3, 0,0,0,0, TRUE, 0x40); setButtonText(3,
  tr("确定")), setText(msg), startTimer(3000), exec, delete all match.

Still open after round 2b: the pixmap/geometry tables, MySelfNewLine, NMTagButton
drawButtonPixmap, NK2MultiLineEdit, the moc metadata strings.

Round 2c — `e8c4e2656` + `f7db87701` (the pixmap/geometry tables + MySelfNewLine):

- VERIFIED identical, no change: the 4×44 pixmap tables. The vendor's
  setDec/Hex/Oct/BinButtonPicDisplay (0x37f40/0x2e608/0x241d8/0x1abb4, 38436 B each — the
  vendor inlines qpeDir()+literal+QPixmap+set per button; we hoist the dir in sciPicDir(),
  a codegen-only difference) each emit 44 normals then 44 clicked literals; ALL 4×88 strings
  match pic_dec/pic_hex/pic_oct/pic_bin byte-for-byte, INCLUDING the pic_oct +0x118 clicked =
  "pic_f_bs.png" oddity — that one is genuinely in the vendor (its oct clicked #20 literal is
  pic_f_bs.png) and is kept. The three-loop shape (44× setPixmapData, 44× update, 44×
  setClkPixmapData) matches applyPicTable; QPixmap(QString, 0, Auto) args match.
- VERIFIED identical, no change: NK2Scical::createAllPushButton (vendor 0x41858, 12636 B).
  Every GEOM tuple matches the sciBtns table (44 NMTagButton ctors, stores +0xc8..+0x174,
  x=20..278, y=74..186 step 28, 30×23, '=' 30×51); the 5 mode labels (dec/deg/2nd/hyp/mem at
  4,1/15/29/43/57,30,13 + icon pixmap + QSizePolicy(Fixed,Fixed) — li a1,0, Fixed=0; hyp/mem
  hidden via vtable slot 160 — QWidget::hide IS virtual in this Qt tree, qwidget.h:333, so our
  compiled call is the same); the display setup matches call-for-call (NK2MultiLineEdit +
  setGeometry(42,4,268,62), setFocus vtable136, setFrameStyle(0) vtable400, setMaxLength
  (1024), setWordWrap(1), setWrapPolicy(1), QFont("Helvetica",18,75,FALSE), setEdited(FALSE),
  setMaxLineLength(35) vtable548, setWordWrap(1), setReadOnly(TRUE) vtable568 — the
  setReadOnly/setMaxLineLength "missing" from a GOT-slot profile are VIRTUAL calls); iMode=0
  IS at the vendor entry (0x418a0 sw zero,376(a0)); the two tr() calls are exactly the two GBK
  labels — \\xa1\\xcc decodes to √ (U+221A), not ± (comment fixed), "2\\xa1\\cc" = 2√; iCalTm=0
  is a store through the libsciparser global import (lw v0,[got 0xa1a18]; sw zero,0(v0)).
- RUNTIME-VERIFIED: MySelfNewLineClass's wrap ctor. New tests/msnl_test.c (`make -C tests
  run-msnl`) dlopens the vendor and our libscical.so (RTLD_LOCAL) and calls the exported
  _ZN18MySelfNewLineClassC1EPcj on both over 36 strings × 8 widths (the 200-char no-space
  run, GBK high bytes, CRLF/CR chains, spaces at window edges, char-class boundary chars,
  widths 0/1/2/3/5/7/11/64) + the (unsigned char*) ctor: 289 cases, 0 mismatches. Decoded
  spot-checks: "abcdef"/w=3 → "abc def", "supercalifragilistic"/w=5 → "super calif ragil
  istic", "word "/w=3 → "wor d ". The 860-vs-880 char*-ctor size delta is codegen only
  (callee profile 8/8 identical: strlen, operator new[], memset, QString(char*),
  QString::operator=, QStringData::deleteSelf, operator delete, makeSharedNull). Harness
  quirks (all in the Makefile rule + test header): g++ link (the vendor libqte needs
  __cxa_guard_acquire from libstdc++); LD_PRELOAD the device libfreetype (the vendor libqte
  calls FT_New_Face etc. with no DT_NEEDED for it, so RTLD_NOW fails without it);
  qemu-mipsel stores the QChars byte-swapped (0x6100 for 'a') in the vendor libqte's
  ascii→unicode conversion — COMMON-MODE (both libraries call the SAME libqte), so the
  len+buffer comparison stays apples-to-apples; the distinct dlsym addresses rule out
  comparing one library to itself.

Round 2d — `a6e81b735` (drawButtonPixmap, NK2MultiLineEdit, the moc metadata strings):

- VERIFIED identical, no change: NMTagButton::drawButtonPixmap (vendor 0x488dc, 364 B vs our
  348 B) and NK2MultiLineEdit::keyPressEvent (vendor 0x470f4, 944 B vs our 872 B). The
  drawButtonPixmap delay-slot analysis and the keyPressEvent call-for-call match are in the
  per-class shape notes above and in the source RE comments.
- FIXED — the Q_OBJECT meta-object tables (5 headers). Decoding the vendor's
  staticMetaObject functions (string-base GOT refs incl. tail-merged bare forms,
  new_metadata counts, access-array stores) showed NK2SimpleCalImpl's SIX connects failed at
  runtime in our build: the vendor declares TEN slots there (dealDigitBtnGrp/
  dealmemoryBtnGrp/dealCommandBtnGrp/dealStdBtnGrp/dealFuncBtnGrp/saveCalcSpeakerSet/
  setSoundEnable/calcStopMp3/simplecalImplInit/keyPressEvent, all Public), our header had
  only simplecalImplInit(). QObject::connect resolves the SLOT against the RECEIVER's meta
  chain at connect time (qobject.cpp: rmeta->slot(member,TRUE); if (!rm) return FALSE), so
  the grp1..grp5 clicked(int) connects and calcSpeakerChange -> saveCalcSpeakerSet all failed
  and the simple-calculator buttons did nothing. Declarations moved into public slots in the
  vendor's order (keyPressEvent protected -> public slots; widening an override is
  compile-time only). Also: NK2Scical jinzhiPopupMenu/anglePopupMenu were plain methods, the
  vendor has them as slots (12 total; 1176 -> 1320 B = vendor) + slot/signal order fixed;
  NK2Calculator ToSimpleCal/ToSciCal were protected methods, the vendor has them as slots
  (4 total; 384 -> 520 B = vendor) + order fixed; NK2SimpleCal and NK2ScicalImpl order-only
  fixes. After the rebuild ALL EIGHT classes' staticMetaObject functions match the vendor in
  size, name set AND order (520/260/392/1320/1048/664/1048/176 B). The 35 connect literals
  are identical between the binaries; every SLOT name is now in its receiver chain. No data
  members move. Build green; NEEDED+exports identical; difftest green; msnl_test 289/0.

Round 2e — `13a36dec8` (the last two items; comment-only, zero deltas):

- VERIFIED identical: NK2SimpleCal::createAllPushButton (vendor 0x4a9a0, 28044 B vs our
  2240 B — the vendor inlines qpeDir()+literal+QPixmap+set per button, 54 path builds;
  we hoist the dir, codegen only): creation order, all 27 geometries (x=21..263, y=80..170,
  30x23, '=' 30x51), store offsets (+0xd8+4*i), the plain NMTagButton(QWidget*,const char*)
  for the first created button (btn[2], 0x4a9e0) vs 26 label ctors, the single tr() (btn[22],
  0x4b940) and the two pixmap loops (27x setPixmapData, then 27x setClkPixmapData) all match;
  the 54 picture literals match our dir+name[+"s"]+".png" byte-for-byte.
- VERIFIED identical: NK2Calculator::GetButtonImage (vendor 0x10730, 8900 B vs our 1008 B
  — 14 inlined path blocks vs one). The round-8 claims re-verified in full: dispatch
  5/6/4 else empty QImage; the entry `srl v0,s1,0x1` (0x1077c) is the DELAY SLOT of
  `bnez v0,107c0` feeding `andi a3,v0,0x1` — the pressed alt marker IS (state>>1)&1
  (unpressed a3=0 at 0x10788); button 5: bSciMode (lbu this+0xd8) -> 0x10f34 jinzhi
  (alt ? jinzhi2 : jinzhi), else iSpeakerOn (*(pSimplePage+0xc8)==1, pSimplePage this+0xd0)
  -> 0x11f24 speakeron else speakeroff; button 6: !bSciMode -> empty (0x10a8c beqz ->
  0x107a4) else to_simplecal (alt ? btn2 : btn); button 4: !bSciMode -> to_scical
  (alt ? btn2 : btn); bSciMode -> the iCalSort import read (lw &iCalSort via GOT -30688
  @0x11184, lw, beq 1 -> 0x1216c: alt ? degree_btn2 : degree_btn); iCalSort != 1 ->
  pic_degree_btn_.png for BOTH alts (0x1119c bnez a3 -> 0x11ce4 and the 0x111a4
  fallthrough; literal refs 0x11274/0x11db4). All 13 unique name literals + 14 dir literals
  match. The documented pSimplePage NULL-guard deviation is kept.

The WHOLE libscical audit list is now addressed (rounds 1, 2, 2b-2e).

## Imports check and call sweep, 2026-12-18 (opie-vendor 5abf41470, 4854be225)

The new imports comparison (`make check`, `c6d33ce59`) and `scripts/strsweep.py` found:

libscical (same behaviour unless noted):
- NK2Calculator::GetButtonImage in the vendor form: one QImage assigned at each of the 14
  leaves from qpeDir() + dir + name (size 0x22c4 = vendor; calls and strings identical). The
  pSimplePage NULL check is **removed**: the vendor has none, so the earlier documented
  deviation is reversed under the reproduce-literally rule.
- NK2ScicalImpl: seven QButtonGroup members, not `grp[7]` (ctor/D0/D1 identical).
- NK2SimpleCalImpl::dealDigitBtnGrp identical; NMTagButton uses the ColorMode load() overload.
- ScicalProgram: the main window is a stack object.
- Still differing (set level, same behaviour): CalDOpr/CalEqual/CalSOpr call sets, the
  NK2Scical paths built via sciPicDir, dealStdBtnGrp's operator strings,
  processMinusSubProgram, playSound's fromLatin1.

libsciparser, a **behaviour fix**: calpost's or/and/xor/lsh/not use `(int)` casts, which
truncate toward zero; ours used floor(). For example, not(-0.5) is −1 in the vendor and was
0 in ours. lsh shifts the first-popped operand. strtoop is the vendor's literal form,
including the 100-byte malloc leak. Tests: run-diff.sh with cases-num (177 + 17 bitwise
probes) and 1654 generated expressions, all identical (2 differed before).

- (2026-12-18, `346bf9a01`) NK2SimpleCalImpl::dealStdBtnGrp in vendor source form: a
  jump-table switch on id with the four operator cases written out, a switch on
  iCalState in each, and '=' reading the input unless state 1 has digits pending, then
  dispatching on iCalState 0/1/2. Same behaviour (simpleCalGetInputValue does not
  write iCalState); call multiset now equal, remaining fdiff is layout.

## VM run, startup crash, shapes: 2026-12-19 (opie-vendor `33806fa17`, qt-2.3.10 `ee1abb2`)

**Our SciCal never started on the VM.** First runtime test of our libscical
(model=np1501, HOME=/): SciCal dumped core at startup, also with the HEAD
build. Core (copied off via the user disk): PC in QGList::findRef from
QObject::installEventFilter, called from setCentralWidget in
NK2CalculatorToSimpleCal. The vendor ctor clears pSciPage (+0xcc),
pSimplePage (+0xd0) and the two flags (0x10594..0x105a8) before the first
page switch; ours left the pointers uninitialised, so the
`pSimplePage == 0` test skipped the `new`. Fixed. Same function: the base
gets `f | 0x4001` (WType_TopLevel | WStyle_ContextHelp), and +0xd4 is the
Escape QAccel (ours never set it, and the dtor deleted it). The ctor and
all three dtors are now IDENTICAL. Lesson: the earlier status ("Qt
classes read-verified") never ran the Qt side; a few-line fdiff hid two
missing stores.

**lbl2nd starts hidden** (vendor 0x41fbc, after setSizePolicy). Ours
showed the "2nd" indicator on the scientific page from the start.

**Shapes** (same behaviour): the four set*ButtonPicDisplay and both
createAllPushButton are written out call by call with qpeDir() + a full
literal path, generated from the vendor disassembly (the old tables were
equal in content and order). This also gives the unit the vendor's size,
and with it gcc's unit-wide inline budget: with the tables, Oct had 10
operator+ calls out of line. The four base-switch slots use the vendor's
test order 3, 1, 0, 2 (empty arms included). NK2SimpleCal ctor: palettes
at function scope; the iSpeakerOn store is gone (the vendor has none;
simplecalImplInit -> loadCalcSpeakerSet sets it before use), reversing
the round-8 deviation. CalcStr2Double2/8/16 written out per base.
libsciparser: CalcTrigMode/Signif/DispMode/SepFlag and the setter/getter
types are unsigned char (vendor lbu, andi 0xff).

**Other finding: text one pixel low on our libqte.** SciCal digits were
drawn one pixel lower than on the vendor image; it was libqte, not
libscical (the vendor libscical on our stack showed it too).
QRenderedFontFT::render rounds bearingy up in the vendor
((horiBearingY + 63) / 64); fixed in qt-2.3.10 (notes 05).

**Status.** libscical identical 213 -> 233 of 312 (241 with
`FD_DATA=1`, which also normalises data offsets off a GOT page register;
new fdiff option). libsciparser 7 -> 10 of 61 with FD_DATA=1; its big
functions (calpost, CalcDouble2Str, strtoop, intopost, strtoin) still
differ in shape and are covered by run-diff/fmt-diff only. Open in
libscical: NK2LineEdit::keyPressEvent (the vendor builds a stack table
of QStrings; 20 QString(const char*) calls vs our 8, so the earlier
"verified identical" note was wrong), LastType, CalButton, the CalXOpr
family, simplecaDigitDelKeyProcess, processMinusSubProgram (call-set
differences), CalcDouble2Str2/8/16, CalKeyTransC/S.

**Verification.** difftest 18 functions x 2000 x 4 seeds, 0 mismatches;
libsciparser run-diff identical (194 lines), fmt-diff 275968 cases 0
mismatches. VM (image tree1219t = tree1219h + libqte + libscical +
libsciparser): SciCal startup, 7 + 8 = 15, the scientific page and three
taps there are pixel-identical to the vendor image (9 screens); VLE 10
screens identical.

## Natural-source round, 2026-12-19 (libscical and libsciparser)

opie-vendor `583dbb361`, `c7fbdd1f9`, `21b958e4c` (libscical) and the libsciparser
commit after them. Goal: source that reads like the vendor's and compiles to the
vendor's code; fdiff is `FD_DATA=1`.

**libscical: 280 of 312 identical** (Re-sweep 2026-12-22 (fdiff.sh with branch lines compared, np1501 1997e8e): 278; checkMemoryDisplay has the if/else arms the other way round, playResultSound jump-threads three constant arms past the `snd != -1` test; same behaviour). The rest differ only in register allocation,
scheduling, block layout, cross-jumping or temporaries' stack slots: FormulaButton
227, MySelfNewLineClass(char*, uint) 96 (both variants), NK2LineEdit::keyPressEvent
288 (same call profile; one cross-jumped `t = "0"`), CalcStr2Double16 54,
NK2ScicalImpl::dealmemoryBtnGrp 47, displayDegreeIcon 45, simplecaDigitDelKeyProcess
45, ScicalProgram 40, CalButton 36, CalcStr2Double2/8 25, execCalc 20,
NK2MultiLineEdit::keyPressEvent 18, NK2SimpleCalImpl::keyPressEvent 15, execCalcTwice
14, InitDspBuf 11, CalParamInit 8, checkpCalDspBufHasDecimal 7, CalSOpr 6,
CalcDouble2Str2/8/16 6/6/4, and data-label naming only (displayErrorMessage,
playSoundOneByOne, saveCalcSpeakerSet, callKuPlayMp3File, the three dtors).
NK2Calculator::GetButtonImage is a switch on the button (case 4, 5, 6); its
temporaries' slots give the case order.

Behaviour fixes (all from disassembly; C code also by difftest):
- FormulaButton stores iCalCurKey before the length check (vendor delay slot).
- simpleCalGetInputValue returns 0.0 when the text does not parse; execCalc maps -0 to
  +0 (as execCalcTwice).
- dealFuncBtnGrp: %, sqrt and 1/x always set iCalState = 2 and dOpd (delay slot).
- displayErrorMessage has no clamp; playResultSound copies into a 25-byte stack buffer;
  simplecaDigitDelKeyProcess clamps to 13 with two identical 13-entry key tables and
  13 labels.
- Angle popup menu at x 257 (was 200).
- dealConvBtnGrp resets iCalInv and iCalHyp to -1 after keys 0..2; with iCalSort == 1
  four independent inv/hyp tests.
- NK2ScicalImpl::dealmemoryBtnGrp refreshes the display on every path; the MR digit
  loop runs len+1 times (the NUL's key -1 is ignored outside formula mode). This
  replaces the F5 "deviation kept" entry.
- execOptCalc returns double; CalKeyTransC/S return int (the C++ caller narrows).

Vendor quirks reproduced: no range checks on button-group ids; key and label tables
built on the stack per call; no null checks on the page pointers in ButtonClicked and
closeEvent (closeEvent on the scientific page calls calcStopMp3 through a null
pSimplePage; not yet run on the VM); a dead store to a file-static byte in
scical_wm_create_without_clrMr; NK2LineEdit::keyPressEvent searches 17 entries of the
13-entry key table (every key that gets there is found first).
Correction: the old note that NMTagButton::drawButtonPixmap was "VERIFIED identical"
was wrong at the time; it is identical now.

**libsciparser: 50 of 59 exported functions identical** (strict sweep, 2026-12-22).
Remaining: calpost 361 and intopost 60 (block layout; calpost has the same frame,
temporaries' slots and instruction mix within one tail-duplicated push), CalcDouble2Str 319
(scheduling, duplicated tests, register allocation; 489 vs 503 instructions), push 22 and
stackinit 4 (store scheduling), CalcExp1Y 18 (block order), CalcStr2Double 2 (one `addu`
operand order), SciConverSort 4, strtoin 2 (scheduling).
Correction: `factorial` was described here as `jr ra; nop` in both libraries. The vendor's
returns 0.0 (`mtc1 zero,$f0; mtc1 zero,$f1`) and uses no arguments; no vendor binary imports
it. It is now `double factorial(void) { return 0; }` (prototype in sciparser.h) and
identical. libscical, which includes sciparser.h, and SciCal rebuild byte-identically with the
changed prototype. The change also moved one instruction pair in CalcStr2Double into the
vendor's order (6 -> 2; the declaration-numbering effect of notes 24).

Vendor types found on the way:
- A token is a 16-byte struct `{char type; int aux; double val;}`, passed to push and
  returned from pop/pop_front BY VALUE (the old "unused" a1 argument of push is the
  o32 alignment slot of the struct). A list node is the item plus prev/next.
  strtoin returns the CalcStack by value, intopost takes a pointer and returns one.
- strtoin/strtoop read the text as `unsigned char *`; CalcDouble2Str writes an
  `unsigned char *` (it gets pCalDspBuf); the digit buffer is unsigned char[16].
- NaN tests are isnan() (c.un.d), not `x != x`; results use a `double r = 0.0` that is
  reset on error.
- calpost is an if/else chain in the order 3, 4, 6, 5, 7..18, 20, 21, 22, 27..35, 37,
  36, 40, 39, 23, 24, 25, 38, 26, 19; each operand is `pop(&st).val` (its own temporary,
  which is why the frame is 896 bytes); the first-popped operand goes through a
  variable where the vendor passes it second.
- strtoop sets (op, length) in the 5- and 4-letter tests and has one exit that adds the
  length; CalcPlus reuses its parameter b for 10^(em-14) and for the rounded value
  (modf(b, &b)), and recomputes pow(10, em-14) at the end.

Behaviour fixes (from disassembly, checked by run-diff against the vendor):
- CalcExp tested isinf(exp(x)) instead of isinf(x): exp(-inf) now gives -3 as the vendor
  (ours gave 0 with no error).
- CalcStr2Double: the apostrophe (digit-group separator) is skipped like a space (ours
  gave -7); '/' is an exponent marker like 'e'/'E'; after a sign 'e' is accepted only in
  the integer or fraction state; the exponent has no cap (ours stopped at 1e8 and left
  the exponent loop early for 0/inf).
- CalcAtan/CalcAcos/CalcAsin check the libm result for NaN/inf before the angle
  conversion (no observable change for finite input).

Vendor defects now reproduced literally (all were deviations or unknown before):
- intopost: an unmatched ')' underflows the operator stack and pushes type -1 items
  forever until malloc fails; push writes through NULL (SIGSEGV). Reproduced (round 7
  had kept a deviation).
- strtoin reads s[-1] without a bounds check (the byte before the text for "--1").
- strtoin loops forever (pushing a 0 each turn) on a '-' in sign position or a '.' that
  strtod cannot read: "-(1)", "--1", "2x-sin(1)", "./6", ".(74". The old code had the
  same loop.
- CalcStr2Double: the exponent loop counter is an unsigned short, so an exponent of
  65536 or more never ends.
- FormulationCalcParser overwrites pCalDspBuf with its own malloc'd buffer and frees it
  (libscical's display buffer pointer is left dangling); kept from before.

Tests (new or extended, under libsciparser/tests):
- gen-parse-cases.py: 3534 seeded CalcParser/FormulationCalcParser expressions over all
  operator names, numbers, nesting, unary minus, spaces, the GBK pi and 'e', malformed
  input, and five hang/crash cases (vendor and ours both report signal 14 or 11; numh's
  alarm is 10 s). The random part leaves out the hang classes above.
- gen-str-cases.py: the alphabet now includes "'" and '/' (7855 cases).

Results: run-diff cases-num 194 lines, cases-fmt 96 lines, parse corpus 3534 lines,
str corpus 7855 lines: identical to the vendor; fmt-diff 275968 cases, 0 mismatches.
make check (NEEDED, exports, imports) identical for both libraries. difftest seeds 11,
13, 14, 15: 0 mismatches; msnl_test 289 cases, 0 mismatches.
Not yet done: a VM run of the rebuilt libraries (formula mode, the angle menu position,
the dealFuncBtnGrp fix, closing from the scientific page).

## Exact matching pass (2026-12-23)

Strict comparison, local functions included: libsciparser 59 of 62, libscical 296 of 313
functions identical. NEEDED, exports and imports identical for both.

libsciparser: push returns the new node (nobody uses it); CalcItem has no `aux` member; the
arms of calpost each push their own result. Left: intopost 63 lines, CalcExp1Y 28,
CalcDouble2Str 461 (registers, scheduling, block order; every branch read against the vendor).
Tests: run-diff cases-num identical; fmt-diff 659968 cases, 0 mismatches.

libscical:

- The formula table is an array of 72 records `{ int type; char text[16]; }`, not an int array:
  gcc computes the index as 4p + 16p for the record and (5p) * 4 for the int array.
- PlayMp3File is declared with its real type (int; const char *, unsigned, unsigned, unsigned
  char). CalcDouble2Str16 has an int type but returns nothing; this shows in InitDspBuf.
- saveCalcSpeakerSet calls fclose() without testing the fopen() result (vendor; ours had a
  test). It crashes when /Settings cannot be written.
- NK2LineEdit::keyPressEvent: the text() temporary dies before the second test, so these are
  nested `if`s. 828 lines became 174, size equal.
- Left: FormulaButton 404 (mostly a shift by 4 bytes; one register copy, block order),
  NK2LineEdit::keyPressEvent 174, MySelfNewLineClass constructor 150, displayDegreeIcon 94,
  NK2MultiLineEdit::keyPressEvent 89, NK2ScicalImpl::dealmemoryBtnGrp, ScicalProgram 40 (stack
  slots), CalcDouble2Str2/8/16 6 each (operand order). The others are artefacts of the
  comparison.
- difftest: 18 functions, 2000 trials, 4 seeds, 0 mismatches. Its mock of CalcDouble2Str had
  the old signature and did not compile any more; fixed.

Findings for other libraries: a call's declared type changes scheduling around it; a tail that
the vendor did not merge was written twice in the source; `a && b` with a temporary in `a`
keeps the temporary alive through `b`, nested `if`s do not; inline helpers (fontMetrics(),
operator+) move the later temporaries to other stack slots.
