# Audit: libsciparser, libscical, SciCal app (read-only; PARTIAL, stopped on request)

Scope: opie-vendor branch noah-libs-work at 8ce8a3e16. I made no changes to the repos.
All builds and runs used copies under
<scratch>/w/ (the tree
layout is mirrored so the relative Makefile paths work). Analysis files are in
<scratch>/an/: ann.py (annotated objdump that resolves GOT names and rodata
strings), v.ann / o.ann (full annotated disassembly of vendor / ours), ms.txt (callee
multiset diff), callseq.txt.

Status: tasks 1 and 2 are done. Task 3 is about half done (see "Not checked" at the end).
Task 5 is partly done.

## 1. Build + make check

| Target | Result |
|---|---|
| libsciparser `make check VENDOR=<rootfs>/lib/libsciparser.so` | NEEDED identical, exports identical. CONFIRMED. |
| libscical `make check` | NEEDED identical. Export diff = 8 lines (below). |
| SciCal app `make check VENDOR=<rootfs>/bin/SciCal` | NEEDED identical. **imports FAIL: 8 lines** (not documented). The stale untracked imports.vendor/imports.ours in the repo dir show the same diff. |

### libscical "known 8-line export delta": what it is, and whether it is justified
Vendor-only: `_ZN11QCloseEventD0Ev`, `_ZN11QCloseEventD1Ev`, `_ZTV11QCloseEvent`,
`_ZN11QPaintEventD0Ev`, `_ZN11QPaintEventD1Ev`, `_ZTV11QPaintEvent`, `_ZNK11NMTagButton6getTagEv`.
Ours-only: `_ZN13NK2ScicalImplD2Ev`.

**It is not justified as "pre-existing inline members".** Each line has a concrete source cause:
- QPaintEvent D0/D1/vtable (WEAK in the vendor): emitted because the vendor's
  `NK2Calculator::ButtonClicked` does `new QPaintEvent(...)` (finding F1). The weak dtors sit
  at 0x12a54/0x12ac0, inside the nk2calculator TU.
- QCloseEvent D0/D1/vtable: emitted because the vendor's `NK2ScicalImpl::timerEvent` does
  `new QCloseEvent` (finding F2).
- `NMTagButton::getTag`: in the vendor it is GLOBAL FUNC, 12 bytes at 0x487c0. That is an
  out-of-line definition, not an inline. Ours has it inline (nmtagbutton.h:26). Fix: declare
  it in the header and define it in nmtagbutton.cpp.
- `NK2ScicalImpl::D2` (ours only): the vendor's D0/D1 are WEAK and there is no D2, so the
  vendor dtor is implicit (compiler-generated). Ours declares `~NK2ScicalImpl()`
  (nk2scicalimpl.h:34, empty body at nk2scicalimpl.cpp:70). Fix: delete both. The vendor's
  implicit dtor body (0x570cc) is the list `_M_clear`, 7x `~QButtonGroup`, then
  `~NK2Scical`, which our array member produces too.

With F1, F2 and these two fixes the export diff should be empty. This is a prediction; I
have not built it.

### SciCal app import delta (new)
The vendor binary defines WEAK `_ZTV6QGList` and `QGList::count`, and imports the QGList and
QCollection virtuals (8 names). The vendor main.cpp therefore included a Qt header that pulls
in qglist.h. Which header it was is not known (speculation: a qpe/Qt header).
**Verified fix:** add `#include <qglist.h>` to main.cpp and `-I$(QTDIR)/include` to CXXFLAGS.
In my copy (<scratch>/w/scical-try) this gives "NEEDED: identical / imports: identical" and
cmp-dynfuncs --shape 6/6 identical. The notes and table say "done (shim)", but `make check`
fails on master today.

## 2. Difftests (re-run from copies)

- **run-diff.sh**: IDENTICAL, 177 lines. CONFIRMED. **Harness trap:** the script `cd`s into
  `<workdir>` before running, so a *relative* cases-file path makes both sides read nothing.
  My first run printed "IDENTICAL (0 lines)" and exited 0. That is a vacuous pass. Fix:
  resolve CASES to an absolute path, and fail when vendor.out is empty or shorter than the
  case count.
- **fmt-diff.sh**: 275968 cases, 0 mismatches, and qemu vs host identical (default
  nrandom=2000; 275968 = 128 settings x 2156 values). The older figure of 83968 (= 128 x 656)
  is the round-3 run with a smaller nrandom; the notes do not say this. **Mutation check:**
  changing `'E'`->`'e'` at sciparser.c:1081 in a copy gives 188242 mismatches, so the
  harness is sensitive.
- **libscical difftest**: 18 cases x 2000 trials x seeds 12345, 777 and 20261215, all
  0 mismatching. CONFIRMED. The binary is dynamically linked (file(1)).
  **Mutation check:** CalSOpr log10->log (scical_calc.c:562) is detected, but only by
  3/2000 trials in CalSOpr and 3/2000 in CalButton. Per-key coverage is therefore thin.
- **Is the comparison really against the vendor code?** Yes, for all three:
  - numh dlopens `./vendor/libsciparser.so` by path.
  - vimg.c and difftest.c mmap the vendor file themselves and patch its GOT. Library-defined
    symbols (kind 1) point into the vendor image, so vendor code calls vendor code. Only
    externals are bound to libc/libm or mocks.
  - Caveats:
    1. The libscical difftest runs both sides against *mocked* libsciparser and mocked
       modf/fmod (int truncation, so |x| >= 2^31 is not covered). It tests libscical logic
       only.
    2. 506 external GOT slots are left 0. A tested path that called one would crash, not
       pass silently.
- Stale harness comments:
  - tests/difftest.c:3 says "user mode, static binary"; it is dynamic now.
  - tests/Makefile:23 says the reconstruction "is built for mips2 in the test", but the rule
    passes no -mips2 (file(1) shows MIPS-I).

## 3/4. Logic discrepancies (Qt / C++ side, not runtime-tested)

Triage: callee multisets (ms.py). Tool caveat: **cmp-callseq.py does not count tail calls
(`jr t9`)**, so a function whose only difference is a tail call shows as identical or as
"0 calls". Examples: the NK2Scical dtors, and the many `jr t9` epilogues to base dtors.

| # | Function | Vendor evidence | Ours | Severity | Suggested fix |
|---|---|---|---|---|---|
| F1 | NK2Calculator::ButtonClicked, button 5 (both the speaker and the jinzhi branch) | 0x10328..0x103d4 and 0x10474..0x10504: `topData()`, then `s1 = lw 40(v0)` (QTLWExtra+40 = `qwsManager`, checked against qt-2.3.10 qwidget.h:851-874); `new` 36 bytes, type 12 at +4, vtable QPaintEvent, rect (0,-24)-(crect.x2-crect.x1, -1) at +12..+24, `QRegion(rect, Rectangle)` at +28, erase byte 0 at +32; then `QApplication::postEvent(qwsManager, ev)`. Same idiom as qwidget.cpp:4254. | nk2calculator.cpp:99 `update()` | **Medium**: the title-bar decoration (the speaker on/off icon) is never repainted. | `QApplication::postEvent( topData()->qwsManager, new QPaintEvent( QRect( 0, -24, width(), 24 ), FALSE ) );` (vendor has no NULL check; guard optional). This also removes 3 export lines. Notes item "update() vs region event: UNRESOLVED" can be resolved statically. |
| F2 | NK2ScicalImpl::timerEvent | 0x44c5c..0x44cac: `new` 12 bytes, vtable QCloseEvent, type 19, posted=0, accpt=0; then a tail call through qApp vptr+68. The libqte `_ZTV12QApplication` relocs (0x52d974) show that slot is `QApplication::notify`, so this is `QApplication::sendEvent(pErrBox, new QCloseEvent)`: synchronous, and the event is leaked. | nk2scicalimpl.cpp:152-153 `postEvent(pErrBox, new QCustomEvent(19))` | **Medium**: asynchronous instead of synchronous. Also, QWidget::event handles type 19 by calling closeEvent and then reading `isAccepted()` at +9, which is padding in a QCustomEvent, so whether the box closes is undefined. | `QApplication::sendEvent( pErrBox, new QCloseEvent );` (keep the leak, or use a stack event). Fixes 3 export lines. Update the RE comment at nk2scicalimpl.cpp:15-16. |
| F3 | NK2Scical::~NK2Scical (D0/D1/D2) | 0x18b14, 0x18b8c, 0x18bec: `wm_delete_process()` is called after the vptr reset, before `~NMQWidget`. These are the only callers in the library. | nk2scical.cpp:313-315, empty body. Ours never calls wm_delete_process at all. | Medium: pCalDspBuf/pCalBufTmp leak on every page switch, and scical_wm_create_without_clrMr mallocs them again on each recreate. | Add `wm_delete_process();` to ~NK2Scical (declare it in nk2scical.h's extern "C" block). |
| F4 | NK2SimpleCalImpl::~NK2SimpleCalImpl | 0x51d40: `calcStopMp3()`, `DestroyMp3()`, 5x ~QButtonGroup, then the base dtor. | nk2simplecalimpl.cpp:85-88: the body is empty, and its comment *says* the vendor calls calcStopMp3 and DestroyMp3. | Medium: mp3 playback and decoder resources are not released when the simple page is deleted (deleteAP, ToSimpleCal/ToSciCal). | `calcStopMp3(); DestroyMp3();` (add the DestroyMp3 extern). |
| F5 | NK2ScicalImpl::dealmemoryBtnGrp (MR, id 0) | 0x466f4..0x46928: (a) when `checkpCalDspBufHasLastDigit` != 0, the vendor still runs `scical_display_pCalDspBuf()` (0x467b0 -> 0x46844). (b) The digit loop is `bne s1,s0` with the increment in the delay slot, so it runs **len+1** times and sends kMemChar[12] = -1 for the NUL. A len==0 string still runs once. (c) It reads kMemKeys[id] with no range check. (d) It builds an unused `QString(pCalDspBuf)`. | nk2scicalimpl.cpp:349-379: range check, `k < len`, display only inside the if. | Low: key -1 returns early in normal mode; in formula mode (iCalType==1) it reaches CalKeyTransC(-1) (clears iShift) and FormulaButton. The missing redisplay redraws an unchanged buffer. | Call display unconditionally at the end; loop `k <= len`, or keep the deviation and document it. |
| F6 | ScicalProgram | 0x18464..0x184f8: `NK2Calculator` is a **stack** object (sp+220): direct ctor, `setFixedSize(320,240)`, direct `showMaximized`, `setMainWidget`, `exec`, then the complete-object dtor D1. There is a single `QTranslator::load` call site, reached by both paths. | scical_keys.cpp:116-121: `new` / `delete`, with a virtual showMaximized call. | Low (same behaviour; stack vs heap). | `NK2Calculator w(0,"mainWindow",0,0); ... app.setMainWidget(&w); return app.exec();` |
| F7 | NK2SimpleCalImpl::execCalcTwice | 0x51b7c..0x51b9c: `if (r == 0.0) r = 0.0`, which normalises -0.0 to +0.0, applied on every path. TENTATIVE: read only; this part was not examined further. | nk2simplecalimpl.cpp:128-154: no normalisation. | Low (a "-0" display possible). | Add `if (r == 0.0) r = 0.0;` before the return. The CalcDivide/CalcPlus callseq diff itself is an artefact: shared jump-table call site, all four ops verified at 0x51bd0..0x51c30. |

Checked and equivalent (no action):
- NK2Scical::binaryScical and hexScical: the branch trees (0x2daf8, 0x37c2c) match ours; the
  callseq multiset diff only reflects merged call sites. The pixmap path is
  qpeDir()+"/pics/np1000/calc/scicalpic/pic_scical_binicon.png" (0x5c2f8), the same string as
  ours.
- The NK2Scical mode functions use `sciPicDir()`: a local helper instead of an inline
  qpeDir(). Same strings.
- NK2ScicalImpl ctor/dtor: the vendor has 7 *separate* QButtonGroup members (unrolled
  ctor/dtor calls at +416..+1880, step 244), ours is `grp[7]`. Same layout and behaviour.
  The list sentinel is at +2140, iKeyCode=-1 at +2160, pErrBox=0 at +2164: all match.
- NK2Calculator::ButtonClicked, buttons 4 and 6: match. Ours adds NULL guards.
- NK2ScicalImpl::callScical_key_process_program: a tail call, matches.
- scical_wm_create_without_clrMr, the "byte at offset 7137" UNRESOLVED item, **now
  resolvable**: the GOT slot holds 0xa0000, so the target is 0xa1be1, inside .bss between
  sCalCurOp (0xa1bd0+16) and g_CJGS_Opie_Path (0xa1bf0). That is a file-static. Its only
  reference in the whole library is this store (`sb zero,7137(v0)` at 0x175f4, in a delay
  slot). It is a write-only dead store with no observable effect. Proposed class: CONFIRMED
  (harmless; optionally add `static char s_unused[2]; s_unused[1] = 0;`).
  Correction to the comment at scical_conv.cpp:27-29: the link-time value is 0xa0000, not
  0xa00.

## Not checked (remaining work)
- NK2SimpleCalImpl:
  - Real candidates from ms.txt not yet read: dealStdBtnGrp (vendor calls labelOprDisplay
    3x, execCalc 4x, QString::number 3x; ours has fewer), dealmemoryBtnGrp (the vendor calls
    simpleCalGetInputValue and CalcMinus at a different site), processMinusSubProgram (the
    vendor has no CalcNeg/getCalcGetLastError/number calls: likely a real logic difference),
    simplecaDigitDelKeyProcess (the vendor uses `new` = heap QKeyEvent?), execCalc (the
    vendor calls simpleCalGetInputValue 4x), playResultSound (vendor uses strcpy, ours uses
    IsMp3OnIdle).
  - Also playSound/playSoundOneByOne, callKuPlayMp3File (vendor: no QFileInfo, 2x latin1)
    and dealDigitBtnGrp (vendor: `operator!=(const char*, QString)` with `text()`).
- NK2LineEdit::keyPressEvent: the vendor has no QLineEdit::keyPressEvent site visible to
  callseq (it may be a tail call), plus 12 QString(char*) sites and cursorPosition/text.
- NK2ScicalImpl::popErrorInformation: one extra tr() in the vendor.
- NK2Scical::anglePopupMenu: one extra virtual call in ours.
- Pixmap tables: none of the 4 x 44 pairs in nk2scical.cpp were checked against the vendor
  setXxxButtonPicDisplay string order. One oddity to check: pic_oct +0x118 clicked =
  "pic_f_bs.png".
- Also not checked: the NK2Scical createAllPushButton geometry table, the NK2SimpleCal
  tables, the GetButtonImage round-8 claims (sample), MySelfNewLine, NMTagButton
  drawButtonPixmap, NK2MultiLineEdit, the moc metadata strings, NK2LineEdit.
- Ghidra was not used.

## 5. Notes accuracy (proposed corrections)
1. 10-noah-libs.md:21 and 14-scical-libs.md:582: the "known 8-line pre-existing export
   delta" should be replaced with: "8-line delta = QPaintEvent/QCloseEvent D0/D1/vtable (6;
   caused by two unreproduced vendor event constructions, F1/F2), NMTagButton::getTag
   (out-of-line in the vendor), NK2ScicalImpl D2 (the vendor dtor is implicit). All are
   fixable."
2. 10-noah-libs.md:34 "scical app: done (shim)": add "make check imports FAIL (8 QGList
   names) until main.cpp includes <qglist.h>".
3. 14-scical-libs.md:359 "(NK2ScicalImpl: one extra export, the complete-object dtor D2, a
   compiler alias; RE)": the vendor dtor is implicit (D0/D1 WEAK). Remove the user dtor.
4. 14-scical-libs.md:638 / :620: say that 83968 = nrandom 500 (round 3) and 275968 = the
   default 2000 (the same harness).
5. 14-scical-libs.md:552 "run-diff.sh cases-num.txt IDENTICAL": the cases path must be
   absolute (a relative path gives a vacuous "IDENTICAL (0 lines)").
6. Audit table, libscical:
   - "NK2Calculator update() vs region event: UNRESOLVED, needs Qt runtime" -> resolvable
     statically (F1).
   - "scical_conv byte at offset 7137: UNRESOLVED" -> CONFIRMED-harmless (dead .bss store,
     0xa1be1).
   - Counts would then become C 15, F 2, U 9, or F 3 if F1 is fixed.
   - Also add new rows for F2-F7 and the two dtor omissions.
   - The "NK2LineEdit::keyPressEvent ... CONFIRMED" row (line 661) is CONFIRMED only by
     reading. It contains a duplicated sentence ("The full vendor function (4660 bytes) is
     translated"), and the earlier text at line 361 says PARTIAL.
7. The 14/2/11 count does match the table as written: I counted 14 CONFIRMED, 2 FIXED and
   11 UNRESOLVED rows; the CalcDouble2Str output row is counted as CONFIRMED. The 16/6/0
   libsciparser count matches its table (22 rows plus one N/A).
8. 14-scical-libs.md:8, the header says "libscical.so: PARTIAL (round 2). Six class parts
   built ... the rest is open". This is stale; update it to the round-8 state.
9. 14-scical-libs.md:432-436 (round 5, "NOT checkable here: qemu mis-executes ...") is
   superseded by round 6 (the dynamic link fixes it). It should be marked as superseded.
