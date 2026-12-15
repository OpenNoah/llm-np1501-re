# libnmturnon audit (read-only; nothing in the repos was modified or committed)

Status: **stopped early at the user's request.** Unfinished items are listed at the end.

Work dir (private copy + scripts): `<scratch>/audit/nmturnon-work/`
- `libnmturnon/` = build of the repo source as it is; `ours.so` / `vendor.so`
- `norm.py` / `norm2.py` = a new **full-immediate** comparator. It resolves GOT slots to symbols, resolves local GOT page + lo to strings/symbols, makes branch targets function-relative and turns jal into names. Unlike `--shape`, it keeps every constant, member offset and string identity.
- `exp/` = experiment copy with the fixes proposed below (moc compiled as separate TUs, plus source edits). `exp/build.sh` builds it.
- `drr.py`, `drr.v/.o/.e` = symbolic dumps of .data.rel.ro (vtables and moc pmf tables).

## 1. Build + verification claims

Built a copy with `make OPIEDIR=<workspace>/opie-vendor QTDIR=<workspace>/qt-2.3.10`, then
`make check VENDOR=.../libnmturnon.so.1.0.0`:
- NEEDED: identical. Exports: identical (110 dynsym names; 91 FUNC).
- `cmp-dynfuncs --shape`: common=91, identical=85, differing=1 (showFile), size-differs=5
  (showCarton 1056/844, eventFilter 420/376, gotoPlayCarton 3124/3064, exec 2072/2048,
  showText 1224/1204). **Matches the notes.**
- `cmp-callseq`: 86/91 identical; the 5 differing are the ones the notes name. **Matches.**
- .text 0x7d70 vs 0x7ef0 and .bss 0x30 vs 0x40: match the notes.
- **New, full-immediate comparison (norm.py): 82/91 identical.** Besides the 6 known functions,
  3 more differ: both `staticMetaObject` functions (only the .data.rel.ro placement of the moc pmf
  tables; see 2a) and `showImage` (two QImage stack slots swapped, sp+24 <-> sp+28; cosmetic).
  The 82 that are identical with full immediates include every NMTurnonLabel function and stopAll,
  isDefaultStop, ctor/dtor, instance, init, playMp3, stopMp3, checkStatus and showMovie. All their
  constants, member offsets, strings and callees are the vendor's.

## 2. Discrepancies

### 2a. RESOLVED open item: .bss 16-byte gap / data layout = moc compiled as separate TUs (build structure; cosmetic)
Evidence:
- vendor `.comment` has 8 `GCC: (GNU) 4.1.2` entries; ours has 6, i.e. 2 more objects in the vendor.
- The vendor function order shows 4 TUs: nmturnondisplay.o 0x6020-0x92b8, nmturnonlabel.o
  0x92c0-0xd2f8, then the moc code in 0xd300-0xd6ac (Display className/staticMetaObject/tr/
  initMetaObject/metaObject) and 0xd6b0-0xdd68 (the same for Label). The two 140-byte gaps not covered
  by dynsym (0xd318, 0xd6c8) are each moc TU's static initializer (the QMetaObjectInit object). Ours has
  them at 0x5fd8/0x9554, inside the main TUs.
- `.pdr` is 0xc40 (vendor) vs 0xc00 (ours): 2 more procedures, the two extra static-init functions.
- Experiment (`exp/`): drop `#include "*.moc"`, run `moc x.h -o moc_x.cpp`, link
  `nmturnondisplay.o nmturnonlabel.o moc_nmturnondisplay.o moc_nmturnonlabel.o`. Result: .bss = 0x40
  with td/metaObj/metaObj at **0x4f960/0x4f970/0x4f980, identical to the vendor**. .pdr = 0xc40,
  8 .comment entries. The whole .data.rel.ro layout (every vtable and pmf table at the same offset)
  is identical, and both staticMetaObject functions become full-immediate identical.
- Fix: Makefile: build moc_nmturnondisplay.cpp and moc_nmturnonlabel.cpp as separate objects,
  link them after the two main objects, and remove the `#include "*.moc"` lines.

### 2b. LOGIC: gotoPlayCarton tests `lnk.isValid()`, not `!lnk.exec().isEmpty()`
- Vendor 0x7f4c `lw v0,224(sp)`: the AppLnk is at sp+160 (0x7ed4 `addiu s6,sp,160`), so this is
  +64 = mLinkFile (vendor AppLnk layout in opie-vendor applnk.h). It is followed by
  `beqz v0 -> 0x7f88 (terminate)`, `lw v0,4(v0)`, `bnez v0 -> 0x7f88`, else AppLnk dtor and skip.
  That is the inline `isValid() { return !mLinkFile.isNull(); }`. A replica compile of
  `if (l.isValid())` gives exactly this sequence (`lw v0,64(a0); beqz; lw v0,4(v0)`).
- Ours (nmturnondisplay.cpp:266): `if ( !lnk.exec().isEmpty() )` copies mExec (+40) and tests len.
- Severity: logic difference. Behaviour differs when the .desktop file loads but Exec is empty, or
  the reverse. Fix: `if ( lnk.isValid() )`.

### 2c. LOGIC: gotoPlayCarton formats with `lnk.exec()`, not `lnk.name()`
- Vendor 0x7fbc-0x7fc8: `QString(const QString&)` with `a1 = sp+200` = AppLnk+40 = **mExec**.
  Ours copies sp+152 = AppLnk(sp+148)+4 = mName (nmturnondisplay.cpp:269).
- The xxExecute command is `"<exec>######<swf path>"`, not `"<name>######..."`. Severity: logic.
- Fix (it also matches the vendor's temporary order 72,84,76,80):
  `QString msg = QString( "%1######%2" ).arg( lnk.exec() ).arg( QString::fromLocal8Bit( SWF ) );`

### 2d. Constant: the xxExecute codec name is "gbk" (lowercase), not "GBK"
- Vendor 0x8154 `addiu a0,...` resolves to the string `gbk`. Ours (nmturnondisplay.cpp:271) uses
  `"GBK"`. The full-immediate diff shows this as the only string difference.
- Severity: low. QTextCodec::codecForName is believed to match names case-insensitively in
  Qt 2.3, so behaviour is probably the same (not verified). Fix: `"gbk"`.
- Also: the vendor calls `toUnicode(const char*)` (`_ZNK10QTextCodec9toUnicodeEPKc`) with
  `msg.local8Bit().data()` and destroys the QCString after xxExecute. Equivalent form:
  `Global::xxExecute( codec->toUnicode( msg.local8Bit().data() ), QString::null );`

### 2e. gotoPlayCarton temporaries (cosmetic): the vendor uses inline operator+
- 0x77e0-0x78a8: `QString opie(getenv("OPIEDIR"))` (sp+112, kept to the end). Then a copy (sp+104)
  `+=` fromLatin1, then `Config(sp+104, File)`, and the copy is destroyed right after the ctor. That is
  `Config cfg( opie + "/apps/resourcemanager.app", Config::File );`, not a named `mine`.
- 0x79f0-0x7a18: the app test is `!app.isNull() && !app.isEmpty()` (d/unicode/len pattern, confirmed by
  replica). Logically the same as `!isEmpty()`.
- 0x7e90-0x7f30: `AppLnk lnk( QPEApplication::qpeDir() + app );` (operator+(QString,QString)).
- With 2b-2e applied in `exp/`: gotoPlayCarton is 3124 bytes (= vendor), the callee sequence is
  identical, and all strings are identical. What remains is stack-slot/register allocation (frame 272 vs
  280; vendor keeps the .rodata page in s5 and reuses it for the 2nd swf literal at 0x7ff8). Unfinished.

### 2f. showCarton (cosmetic, now exact): the notes' explanation is wrong
- Vendor 0x7014-0x7178: T1 = qpeDir() (sp+36), copy (sp+40) `+=` fromLatin1 tmp (tmp destroyed),
  QMovie(sp+40,1024), then sp+40 and T1 destroyed **before** showMovie. That is Qt's inline
  `operator+(const QString&, const char*)` used inside one full-expression. mp3: same pattern, with the
  copy (sp+48) living to the end, i.e. a named variable initialised from operator+.
- Replacement source (tested in exp/, **full-immediate identical to the vendor**):
  `QMovie movie( QPEApplication::qpeDir() + "data/system/turnon/carton/bg.gif", 1024 );`
  and `QString mp3 = QPEApplication::qpeDir() + "data/system/turnon/carton/bg.mp3";`
- Behaviour is unchanged (same calls and order: m_carton=1, showMovie(TRUE), 5x processEvents,
  InitMp3==1 -> m_mp3=1, gbk fromUnicode, repeatPlaymp3(-1), m_stop->start(20000,TRUE)).

### 2g. exec: behaviour verified, layout not reproduced (cosmetic)
- Vendor 0x8d40: type==3 -> 0x8fec, type==4 -> 0x8e28, type==1 -> 0x8eb8, else m_busy=0 + cleanup.
  The string tests (0x8eb8-0x8f10, 0x8fe4-0x903c) are the `!x.isNull() && !x.isEmpty()` pattern, which
  is logically `!isEmpty()`. type 1 with an empty picture shares the default m_busy=FALSE block
  (0x8d5c). type 3 with an empty greeting -> 0x9078 (m_busy=0, cleanup). The m_timer->start(4000,TRUE)
  at 0x9054 is shared by types 3 and 1, and installEventFilter/showFullScreen at 0x8e40 by all three.
  The temporaries indicate `playMp3( codec->fromUnicode(music).data() )` and
  `showFile( QString( codec->fromUnicode(picture).data() ) )` as single expressions.
- Per-branch runtime order matches the source. The round-4 claim holds.
- Experiment: a single shared tail (one installEventFilter/showFullScreen after an if/else chain,
  `return` on the empty/default paths) gives 2068 vs 2072 bytes and an identical callee multiset.
  A `switch` was worse. Not converged (unfinished).

### 2h. showText: behaviour verified, layout not reproduced (cosmetic)
- Vendor loop 0x8594-0x8798: start=s4, i=s3; first iteration mid(0,0); `slti v0,s0,301` = width>300
  (signed); unsigned `i < len`; on overflow `out += text.mid(start,i-start) + "\n"` (operator+
  temporaries sp+36/40/24), then start=i; finally `out += text.mid(start)`. Then
  setBackgroundColor(colorGroup().background()) through vtable 0x50, setText, showFullScreen,
  ~QFontMetrics. **Same semantics as the source.**
- `out += text.mid(...) + "\n"` and a `for` loop did not change the size (1204/1200 vs 1224); the
  vendor block order (loop body first, latch before it) is not reproduced. Unfinished.

### 2i. eventFilter: logic verified, layout differs (cosmetic)
Hand walk of 0x832c-0x84c8 (QEvent::type @4, QMouseEvent x @12 / y @16, QKeyEvent key `lhu @16`):
- o==m_label && type==9 (FocusOut) -> stopAll, return TRUE (0x8474-0x8498).
- !m_carton: type in {2,3,4,6,7} -> stopAll (0x8450); else o==m_label && type==25
  (WindowDeactivate) -> stopAll; else FALSE.
- m_carton: type 7: key 0x1000 -> stopAll, 0x1005 -> gotoPlayCarton, else FALSE. type 3: the hit
  test {x<136 || y<212 || x>=236} -> {x<242 || y<212 || x>=317 || y>=236 ? FALSE : stopAll}, else
  {y>=236 ? FALSE : gotoPlayCarton}; any other type -> FALSE.
- This matches nmturnondisplay.cpp:304-356 exactly.

### 2j. showFile / showImage: cosmetic only
- showFile (vendor 0x7408): same size and branch targets. The only differences are a v0/v1 swap and
  which of `move a0,s2` / `addiu a1,s2,60` is in the delay slot before showImage(m_image). The
  arguments are identical. Confirms round 4.
- showImage: copy/scaled QImage stack slots swapped (vendor copy at sp+28, ours at sp+24).

### 2k. Function order inside TUs (cosmetic, speculative)
In exp/ (separate moc TUs) the per-TU function order still differs from the vendor's. Vendor display
order: isDefaultStop, stopMp3, stopAll, playMp3, checkStatus, showImage, showMovie, D0/D1/D2, init,
C1/C2, instance, showCarton, showFile, gotoPlayCarton, eventFilter, showText, exec. This possibly
reflects the vendor's source definition order (GCC 4.1 cgraph output order); not tested.

## 3. Items the notes' audit lists

- Label ctor flags 0xa00000: CONFIRMED (full-imm identical).
- loop flag at +0xc8: CONFIRMED (movieStatus `lbu v0,200(a0)`, stopAll `sb zero,200(a0)`).
- The **three UNRESOLVED items can be closed statically**. drawContents (smoothScale + drawImage),
  movieUpdated (`repaint(0,0,crect.w,crect.h,FALSE)`, vendor uses crect @76) and movieStatus
  (status==3 && !loop -> pause; step(steps())) are **full-immediate identical** to the vendor. The
  source reproduces the vendor's code exactly, so the reconstruction is faithful. Only the
  "what it looks like on screen" question needs runtime.
- m_file never assigned: CONFIRMED (showFile code identical apart from the register swap).
- const readEntryDirect: CONFIRMED (`_ZNK6Config15readEntryDirect...` at 0x7990).
- showCarton/gotoPlayCarton/exec/showText/eventFilter "CONFIRMED (behaviour)": the behaviour claims
  hold for showCarton, exec, showText and eventFilter. **gotoPlayCarton's does NOT hold** (2b, 2c,
  plus 2d constant). Round 4 compared callee multisets only, which cannot see which member is
  copied or tested.
- vtables: a **full** comparison of all entries of all 6 vtables (QGList 11, QCString 8,
  QArray<char> 8, QBitmap 12, NMTurnonDisplay 18 (68 bytes incl. offset/RTTI words), NMTurnonLabel
  131 incl. the secondary-vtable thunks) is identical, and the moc pmf tables are in the same order
  (Display: checkStatus, stopAll; Label: movieStatus, movieResized, movieUpdated, buddyDied,
  acceleratorSlot, clear).
- moc slot-name strings: identical (staticMetaObject differs only in .data.rel.ro offsets, fixed by 2a).

## 4. Proposed doc corrections (np1501/notes/11-libnmturnon.md)

1. **Vendor compiler**: every "GCC 3.3.1" statement is wrong (lines 94-97 implicitly, 128, 129, 171,
   183). The vendor .comment shows 8x `GCC: (GNU) 4.1.2`, the same compiler as ours. Rewrite the
   showCarton row/bullet: the extra QString copy/deleteSelf come from Qt's inline
   `operator+(const QString&, const char*)` (`qpeDir() + "..."`), not from missing elision. The same
   applies to gotoPlayCarton (`opie + "..."`, `qpeDir() + app`) and showText (`mid(...) + "\n"`).
2. Lines 18-20 / 40-41: "26 functions + the 13 inline/thunk copies (... the Q_OBJECT tr/metaObject
   methods)". In fact the 91 FUNC dynsyms are: 52 NMTurnonLabel (incl. metaObject and 2 `_ZThn36_`
   thunks), 26 NMTurnonDisplay (incl. tr x2, metaObject), 11 non-class inline copies (QGList::count,
   QArray<char>::detach/D0/D1, QCString D0/D1, QBitmap D0/D1, QWidget::setGeometry(QRect)/setWState/
   setWFlags), plus _init and _fini.
3. Line 44-49: "not a full diff of all 131 entries": now fully diffed, all identical (see 3).
4. Lines 52-54 / 103: the .bss open item is resolved: the vendor compiled moc output as separate TUs
   (2a).
5. Line 73-75 (stopAll): the actual order is m_busy=0, the three timers stop, loop=0, close(FALSE),
   stopMp3, removeEventFilter, **Global::Np1000_restartScreenSaver()** (tail call, missing from the
   notes).
6. Lines 81-83 (gotoPlayCarton): add "only if `lnk.isValid()`"; the command is
   `"<exec>######<swf>"` (exec, not name), and the codec is "gbk".
7. Lines 84-86 (eventFilter): add that when !m_carton, any mouse press/release/dblclick or key
   press/release stops, and that WindowDeactivate on the label stops.
8. Table rows 121-123 (UNRESOLVED): change to CONFIRMED (full-immediate identical code). Row 131
   (gotoPlayCarton CONFIRMED): change to "logic differences found" (2b/2c/2d).
9. Inconsistent addresses: row 130 gives stopAll sites 0x8458/0x848c (jalr) and round 4 gives
   0x8450/0x8484 (lw t9), also used in the source comment nmturnondisplay.cpp:298. Pick one
   convention.
10. Line 135-138 counts change accordingly (UNRESOLVED 0; one row demoted).
11. nmturnondisplay.h header: "+0x2c m_timer started in exec() (4000 ms) and showText path". showText
    does not start it; exec's type 1/3 branches do. "+0x40 m_file name of the file last shown"
    contradicts the RE note that it is never assigned.
12. Line 50 (".text -384 bytes mostly from the five functions"): note that the separate moc TUs add
    +0x20 (the exp build is 0x7d90).

## 5. Unfinished / unchecked

- exec, showText, eventFilter and gotoPlayCarton were not made byte/shape-identical. Their behaviour is
  verified by hand except as noted; the source forms tried are listed above.
- Per-TU function definition order (2k) is not tested.
- Whether codecForName("GBK") vs ("gbk") differs at runtime is not checked in the Qt source.
- I did not re-derive the AppLnk member offsets independently. I relied on the vendor-layout comment
  in opie-vendor applnk.h (mExec@40, mLinkFile@64) and on our compile using +40 for mExec. A quick
  offset probe failed because the members are protected; a derived-class probe would settle it.
- Ghidra was not used (objdump only).
