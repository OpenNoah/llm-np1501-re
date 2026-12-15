# SciCal vendor libraries: libsciparser.so and libscical.so

Status after this round:

- libsciparser.so: reconstructed (source, build, exports and NEEDED match). Behaviour
  checked against the vendor for the parser under qemu-user. Formatter and some numeric
  helpers are approximate (see below).
- libscical.so: NOT reconstructed. Survey only (inventory below). Needs its own rounds.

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
