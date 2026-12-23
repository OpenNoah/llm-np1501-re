# libnmturnon.so.1 reconstruction (round 28c)

Source: `opie-vendor/noah-libs/libnmturnon/` (Makefile, .gitignore, nmturnondisplay.h/.cpp,
nmturnonlabel.h/.cpp). The vendor binary is `lib/libnmturnon.so.1` (stripped, 91 defined
functions, text 0x7ef0 bytes, NEEDED libqte.so.2, libstdc++.so.6, libm.so.6, libgcc_s.so.1,
libc.so.6). Classes: NMTurnonDisplay (QObject, singleton via `td`) and NMTurnonLabel (QFrame,
Qt 2.3.10 QLabel with vendor changes).

Build: `make` (MIPS toolchain on PATH, host moc from qt-2.3.10/bin), `make check VENDOR=<path>`.
The library leaves StopMp3, repeatPlaymp3, playmp3, InitMp3, IsMp3OnIdle and DestroyMp3
undefined, as the vendor does (libmadplayer is not in NEEDED).

**Independent audit 2026-12-15** ([../audit/2026-12-15/libnmturnon.md](../audit/2026-12-15/libnmturnon.md)).
Build and tool numbers reproduce (85/91 shape, 86/91 callseq). A full-immediate comparison,
which keeps constants, member offsets and strings, gives 82/91 identical. Corrections, also
applied inline below:
- **gotoPlayCarton has 2 LOGIC differences** that the round-4 callee-multiset check could not
  see:
  - The vendor tests `lnk.isValid()` (mLinkFile +64, 0x7f4c); ours tests
    `!lnk.exec().isEmpty()` (nmturnondisplay.cpp:266).
  - The vendor formats `lnk.exec()` (+40, 0x7fc8) into `%1######%2`; ours uses `lnk.name()`
    (:269).
  - The codec name is `"gbk"` (0x8154); ours uses `"GBK"`.
- **The vendor compiler is GCC 4.1.2** (vendor `.comment`: 8 × `GCC: (GNU) 4.1.2`), not 3.3.1.
  Every "GCC 3.3.1" explanation below is wrong. The extra QString copies in
  showCarton/gotoPlayCarton/showText come from Qt's inline `operator+(const QString&, const char*)`
  (`qpeDir() + "…"`). Rewriting showCarton that way makes it full-immediate identical (tested in
  a copy).
- The .bss 16-byte gap is **resolved**: the vendor compiled each moc output as a separate object
  (two extra `.comment` entries, `.pdr` 0xc40 vs 0xc00, static initialisers at 0xd318/0xd6c8).
  Building moc_*.cpp separately reproduces .bss 0x40 at the vendor addresses and the
  .data.rel.ro layout.
- The 3 UNRESOLVED NMTurnonLabel rows (drawContents, movieUpdated, movieStatus) are
  **full-immediate identical** to the vendor, so they are closed statically. Only the on-screen
  appearance still needs a runtime check.
- All 6 vtables (all 131 NMTurnonLabel entries included) and the moc slot tables were compared
  in full: identical.
- The function breakdown is: 52 NMTurnonLabel functions (including 2 `_ZThn36_` thunks),
  26 NMTurnonDisplay functions (including tr ×2 and metaObject), 11 non-class inline copies, and
  `_init`/`_fini`. The "13 inline/thunk copies" below is mislabelled.

## What is reconstructed

- NMTurnonLabel (52 functions): stock QLabel 2.3.10 bodies (`widgets/qlabel.cpp`) with the
  vendor's changes (below). The 11 slots are the QLabel slots plus `movieStatus(int)`; no
  properties, no signals.
- NMTurnonDisplay (26 functions + the 13 inline/thunk copies the vendor also exports:
  QArray<char>/QCString dtors, QGList::count, QBitmap dtors, QWidget::setGeometry/setWState/
  setWFlags, the Q_OBJECT tr/metaObject methods).
- Object layouts (checked with a compile probe against the real Qt/Opie headers, `sizeof` and
  `offsetof`, see verification): NMTurnonDisplay is 0x48 bytes: vptr/QObject 0..0x23, bool
  busy 0x24, bool mp3 0x25, NMTurnonLabel* 0x28, QTimer* 0x2c/0x30/0x34, QMovie 0x38, QImage
  0x3c, QString 0x40, bool carton 0x44. NMTurnonLabel is 0xe8 bytes: QLabel members at
  0xbc..0xe4 plus the vendor bool `loop` at 0xc8.

## Verification levels

Tools: `np1501/scripts/cmp-dynfuncs.py --shape` (opcodes/registers, immediates masked),
`np1501/scripts/cmp-callseq.py` (new in this round: the callee of every call, indirect calls
resolved through the GOT), `make check` (exports, NEEDED), and a compile probe (layout).

- exports: identical (same 91 names). NEEDED: identical (5 entries, same order).
- shape + size: 85 of 91 identical; showFile is the only other shape difference (same size,
  same callees; branch polarity of the gif/image cache test); 5 functions differ in size:
  showCarton (844 vs 1056), eventFilter (376 vs 420), gotoPlayCarton (3064 vs 3124),
  exec (2048 vs 2072), showText (1204 vs 1224).
- callee sequence: 86 of 91 identical; the 5 differing are showCarton, eventFilter,
  gotoPlayCarton, exec, showText.
- shape + size + callee: 85 of 91 identical: all 52 NMTurnonLabel functions, 20 of the 26
  NMTurnonDisplay functions, and the 13 shared inline functions.
- layout: sizeof(NMTurnonLabel)=232 (0xe8) and sizeof(NMTurnonDisplay)=72 (0x48) match; every
  member offset listed above matches the vendor constructors/disassembly.
- vtable: both vtables match in size (NMTurnonDisplay 68, NMTurnonLabel 524). The slots the
  display code calls resolve to the same functions: 0x4c setBackgroundMode, 0x50
  setBackgroundColor, 0x88 setFocus, 0x90 setFocusPolicy, 0xcc close, 0xd0 sizeHint, 0xd8
  sizePolicy, 0xe0 adjustSize, 0x14c updateMask, 0x178 setWFlags, 0x1b8 setAlignment, 0x1c4
  setText, 0x1c8 setPixmap, 0x1cc setMovie, 0x1e0 secondary thunk (checked by listing both
  tables; not a full diff of all 131 entries).
- .text: 0x7d70 bytes (ours) against 0x7ef0 (vendor), i.e. -384 bytes, mostly from the five
  size-differing functions.
- .bss: 0x30 (ours) against 0x40 (vendor). The vendor aligns td and both metaObj pointers to
  16 bytes and reserves 16 more bytes before them; no code references those bytes (GOT scan),
  so the cause is not reproduced here. **Resolved (audit 2026-12-15):** the cause is that moc
  output was compiled as separate objects (see the audit block at the top).
- Runtime: NOT tested. The code needs a QWS server, the device input and libmadplayer; none
  is available on this host.

## Vendor quirks kept (RE:)

- showFile: m_file (+0x40) is compared with operator!= but is never assigned, so the
  "same file as last time" reuse path is dead in the vendor binary too.
- movieUpdated(QRect) ignores its argument and repaints the whole label (0,0,width,height,
  erase FALSE).
- movieStatus(3) with loop FALSE pauses the movie and steps it to its last frame. setMovie
  also connects the status signal and unpauses (the stock QLabel does neither).
- drawContents: a movie frame is smoothScale()d to width x height and drawn with
  drawImage, not style().drawItem.
- Label constructors pass WRepaintNoErase | WMouseNoMask to QFrame.
- init() (NMTurnonDisplay) opens Config "TurnonSetting", group "Setting", and discards it.
- The NMTurnonDisplay constructor sets focus policy StrongFocus, calls setFocus(), aligns
  the label AlignHCenter|AlignVCenter and sets its background to Qt::black. m_stop (+0x34) is
  not zeroed by the constructor.
- stopAll(): in order: busy=0, the three timers stop, loop=0, label->close(FALSE), stopMp3,
  removeEventFilter, then a tail call to Global::Np1000_restartScreenSaver() (order corrected by
  the 2026-12-15 audit).
- checkStatus(): a 500 ms poll; stops when isDefaultStop().
- showCarton(): shows bg.gif (movie, loop), pumps events 5 times, plays bg.mp3 with
  repeatPlaymp3(-1), and arms a 20 s stop timer.
- exec(): TYPE 3 shows GREETING as wrapped text (MUSIC plays too), TYPE 4 shows the carton,
  TYPE 1 shows PICTURE (MUSIC plays too); each arms a 4 s timer. Default is busy-off.
- showText(): wraps at 300 px (fm.width) by inserting "\n".
- gotoPlayCarton(): if the UsrDisk swf exists, looks up the app through the resource manager
  config (const readEntryDirect). **Only if `lnk.isValid()`**, it runs Global::terminate and then
  xxExecute of `"<exec>######<swf>"` (exec, not name; codec "gbk"), then arms a 3.5 s stopAll().
  If the swf is missing, it shows a GBK warning box. (The audit 2026-12-15 found the source
  deviates on the isValid test and on exec vs name.)
- eventFilter(): Escape on KeyRelease stops, Enter plays; a MouseButtonRelease inside
  x 0x88..0xeb, y 0xd4..0xeb plays, and inside x 0xf2..0x13c, y 0xd4..0xeb stops; FocusOut on
  the label stops. When not in carton mode, any mouse press/release/double-click or key
  press/release stops, and WindowDeactivate on the label stops.
- GBK string literals are written as octal escapes; the strings match the vendor's
  .rodata bytes.

## Open items

- showCarton, exec, showText, gotoPlayCarton, eventFilter: their size and callee sequences
  differ. The differences come from block layout (the vendor shares its stop/play tails through
  gotos and lays the TYPE 1/3 blocks out differently) and from QString temporary lifetimes
  (showCarton destroys its path strings before showMovie; gotoPlayCarton's AppLnk and
  message temporaries). The source that produced these layouts is not recoverable from the
  decompile alone. The current bodies are faithful in behaviour, not in code shape.
- showFile: the gif/image cache test has the right operands but the vendor's branch polarity
  and register choice differ.
- Prototypes of the libmadplayer entry points are guessed from their call sites (no header in
  the tree): int InitMp3(), int IsMp3OnIdle(), void playmp3(const char*), void
  repeatPlaymp3(const char*, int), void StopMp3(), void DestroyMp3().
- ~~The .bss alignment difference (16 bytes) is open~~: resolved (moc compiled as separate
  objects; audit 2026-12-15).
- resizeEvent, drawContentsMask, sizeForWidth and updateLabel are written from the stock
  QLabel 2.3.10 bodies. They match the vendor in shape, size and callees, so no vendor change
  is visible in them; a difference that does not change code shape would not show up here.

Method note: the decompile has ambiguous names for QString operators (PTR_operator__...).
The GOT symbols were resolved from the .dynsym through DT_MIPS_GOTSYM / DT_MIPS_LOCAL_GOTNO
(gp = .got + 0x7ff0); that is what makes the callee comparison possible on a stripped binary.

## Approximation audit, round 2

Scope: the 10 `RE:` markers in `opie-vendor/noah-libs/libnmturnon/` plus the five functions
whose callee sequence differs from the vendor (`cmp-callseq.py`, round 2). No code change in
this round; the runtime needs QWS and the device (not available), so only static checks apply.

| Item (file:line) | Class | Evidence |
|---|---|---|
| NMTurnonLabel ctor flags `f \| WRepaintNoErase \| WMouseNoMask` (nmturnonlabel.cpp:39) | CONFIRMED | Both ctor variants load 0xa00000 into a3 (`lui a3,0xa0`, disassembly 0xabc4 and 0xb98c). |
| movie frame scaled to the whole widget (nmturnonlabel.cpp:361) | UNRESOLVED | Paint path; the function is shape-identical and the callees match, but the drawing needs QWS. |
| repaint of the whole widget, rect unused (nmturnonlabel.cpp:590) | UNRESOLVED | Callee identical; argument form not compared. |
| movie that ends is paused and left (nmturnonlabel.cpp:606) | UNRESOLVED | Movie status 3 needs a running QMovie. |
| loop flag at +0xc8 (nmturnonlabel.h:94) | CONFIRMED | sizeof 0xe8 and offsets match the vendor layout (compile probe, round 2). |
| GBK strings as octal escapes (nmturnondisplay.cpp:4) | N/A | Encoding note, not a behaviour approximation. |
| m_file compared with != and never assigned (nmturnondisplay.cpp:192) | CONFIRMED | Round 4: showFile is 752 bytes in both and every branch target sits at the same function-relative offset (vendor 0x74d4/0x74f0/0x752c/0x75d8/0x75f0/0x7620/0x7670 vs ours 0x6cf8/0x6d14/0x6d50/0x6dfc/0x6e14/0x6e44/0x6e94, all +0x1bc/+0x254/+0x28c/+0x1f0/+0x2d4/+0x2a8/+0xf0). The cache-reuse polarity is identical; the round-2 "polarity differs" was an artifact of the delay-slot `addiu a0,s2,64` (a0 = m_file for the operator!= call) confusing an instruction-order comparison. The quirk itself (m_file compared with != but never assigned) is kept and marked RE in the source. |
| const readEntryDirect overload (nmturnondisplay.cpp:262) | CONFIRMED | The callee in that function is the vendor's (cmp-callseq). |
| shared stopAll / gotoPlayCarton call site (nmturnondisplay.cpp:297) | CONFIRMED | Round 4: no behaviour difference. The vendor's static order (gotoPlayCarton block first) is pure block layout by GCC 3.3.1; each call site is guarded by a different branch, so exactly one executes per event. See the eventFilter row. |
| NMTurnonDisplay::showCarton (size 844 vs 1056) | CONFIRMED | Round 4: callee multiset identical except the vendor has 2 extra `QString::QString(const QString&)` and 2 extra `deleteSelf`. The vendor (GCC 3.3.1) does not elide the explicit `QString( QPEApplication::qpeDir() )` cast temporaries (T1 = qpeDir() result, T2 = copy, T1 destroyed via detach); ours (-O2, GCC 4.1.2) constructs `gif`/`mp3` directly. Same strings, same call order otherwise (the codec/repeatPlaymp3 block is a cold block after the QMovie dtor in both). |
| NMTurnonDisplay::eventFilter (376 vs 420) | CONFIRMED | Round 4: callee multiset identical. The vendor's static order (gotoPlayCarton at 0x8408 before the two stopAll sites 0x8458/0x848c) is block layout only: FocusOut → stopAll+return; !m_carton-with-non-key-event and WindowDeactivate → stopAll+return; KeyRelease+Enter → gotoPlayCarton. Exactly one site runs per event; the runtime order cannot differ. |
| NMTurnonDisplay::gotoPlayCarton (3064 vs 3124) | CONFIRMED | Round 4: callee multiset identical; only QString temporary placement differs (deleteSelf positions around the Config/AppLnk blocks). |
| NMTurnonDisplay::exec (2048 vs 2072) | CONFIRMED | Round 4 CFG walk: the vendor shares the tail {installEventFilter, showFullScreen, QString/Config cleanup} between the type==4, type==3 and type==1 branches with jumps (type 3/1 also share m_timer->start at 0x9054); our compiler duplicates the tail per branch, which is why our static callee list has 2x QTimer::start / installEventFilter / showFullScreen. Per-branch runtime order is identical: type 3: [playMp3 music] → showText → timer(4000) → installEventFilter → showFullScreen → cleanup; type 4: showCarton → installEventFilter → showFullScreen → cleanup; type 1: [playMp3 music] → showFile(picture) → timer(4000) → installEventFilter → showFullScreen → cleanup; busy → early return; other → m_busy = FALSE + cleanup. The vendor's `li v0,1` is the beqz delay slot (m_busy = TRUE store at 0x8a48); exec returns no meaningful value on the normal path (void, matching the reconstruction; the tree header's `int exec()` is an old inference — the launcher ignores the result). |
| NMTurnonDisplay::showText (1204 vs 1224) | CONFIRMED | Round 4: callee multiset identical. The round-3 claim ("ours adds QFontMetrics, colorGroup, showFullScreen that the vendor doesn't have") was WRONG: the vendor calls QFontMetrics::QFontMetrics (GOT -31472), QFontMetrics::width (-32172), QWidget::colorGroup (-32368) and QWidget::showFullScreen (-32412) — cmp-callseq had not resolved the vendor's jalr targets. The remaining difference is QString temporary placement only. |

Numbers: the table has 14 rows: CONFIRMED 10, N/A 1, UNRESOLVED 3 (the three NMTurnonLabel
paint/state items, all blocked on a running QWS/QMovie). The header note (nmturnonlabel.cpp:4)
is not an approximation.
Blocker: runtime (QWS, movie playback) for the paint and state items.

**Audit 2026-12-15 reclassification** (the table above is kept as written):
- The three UNRESOLVED rows become CONFIRMED (code): full-immediate identical.
- The gotoPlayCarton row is **demoted**: there are 2 LOGIC differences (isValid test, exec vs
  name) plus the codec-name case.
- The showCarton row's "GCC 3.3.1 does not elide" explanation is wrong (the vendor uses 4.1.2;
  the copies come from inline operator+).
- Addresses: row 130 quotes the stopAll sites at jalr (0x8458/0x848c), while round 4 and the
  source comment quote them at `lw t9` (0x8450/0x8484). Both refer to the same sites.
- Revised: CONFIRMED 12, N/A 1, deviating 1, UNRESOLVED 0.

## Audit follow-up, round 3

Investigated the five call-order differences in libnmturnon:

- **eventFilter**: swapped the labels so `play:` (gotoPlayCarton) comes before `stop:` (stopAll) in the source, matching the vendor's structure. The compiler still places the code in the same order, so the cmp-callseq check still shows a difference, but the source now matches the vendor's structure. Committed as 97ffee77b.

- **showCarton, gotoPlayCarton**: the differences are QString temporary lifetimes (extra `QStringData::deleteSelf` calls and one `QStringC1ERKS_` in the vendor). Not logic differences; the callee set is the same.

- **exec**: real call order difference. The vendor calls `showCarton` early (after `ConfigD1Ev`), but our code calls `codecForName`, `playMp3`, `showText` and `QTimer::start` first, then `installEventFilter`, then `showCarton` later. The vendor's disassembly shows a complex structure with multiple paths; the call order is determined by the code layout, not just the source order.

- **showText**: real call set difference. Our code calls `colorGroup()` and `showFullScreen()` that the vendor doesn't have. Both have 24 jalr calls, but they call different functions. The vendor's showText is complex (24 calls); our version is simpler but calls different functions.

The exec and showText differences are not just compiler layout issues; they're real logic differences in the call sequences. These remain unresolved.

**CORRECTION (round 4): the two bullets above are wrong.** Resolving the vendor's GOT slots
(DT_MIPS_GOTSYM mapping; `np1501/scripts`-style lookup) shows the vendor's showText calls
`QFontMetrics::QFontMetrics` (slot -31472), `QFontMetrics::width` (-32172), `QWidget::colorGroup`
(-32368) and `QWidget::showFullScreen` (-32412) -- cmp-callseq had simply not resolved the vendor's
jalr targets. And the exec walk (below) shows identical per-branch runtime order. See round 4.

## Audit follow-up, round 4

Method: resolved every vendor `lw t9,N(gp); jalr` call site through the GOT (DT_MIPS_GOTSYM /
DT_MIPS_LOCAL_GOTNO, `_gp` = .got + 0x7ff0) and compared the callee MULTISETS (not the static
order) of the five differing functions; walked the vendor CFG branch by branch where the multiset
was equal but the order differed.

Findings (all five rows moved to CONFIRMED in the table above):

- **showCarton (1056 vs 844)**: identical callee multiset except the vendor has 2 extra
  `QString::QString(const QString&)` + 2 extra `deleteSelf`. The vendor (GCC 3.3.1) does not
  elide the explicit `QString( QPEApplication::qpeDir() )` cast temporaries: T1 = qpeDir()
  result (sp+36/sp+32), T2 = copy (sp+40/sp+48 = gif/mp3), T1 destroyed through detach after
  `operator+=`. Ours (-O2, GCC 4.1.2) constructs gif/mp3 directly. Same strings, same order.
- **eventFilter (420 vs 376)**: identical callee multiset. Static order differs (vendor places
  the gotoPlayCarton block 0x8408 before the two stopAll blocks 0x8450/0x8484) but each call
  site is guarded by a different branch: FocusOut (o == m_label) -> stopAll; !m_carton with a
  mouse/key type -> stopAll; KeyRelease+Enter -> gotoPlayCarton; the m_carton MouseButtonRelease
  hit test -> stopAll or gotoPlayCarton. Exactly one site runs per event.
  The hit test itself matches exactly: x = e->p.x (offset 12), y = e->p.y (offset 16)
  (QEvent: vptr@0, t@4, posted@8; QMouseEvent p@12; QKeyEvent k@16 as ushort -- `lhu a2,16`),
  regions {x<136, y<212, x>=236} -> {x<242 ? FALSE : (y<212 ? FALSE : (x>=317 ? FALSE :
  (y>=236 ? FALSE : stopAll)))}, else {y>=236 ? FALSE : gotoPlayCarton}. The vendor's three
  `slti v0,v1,242` in branch delay slots are GCC 3.3.1 scheduling the x<0xf2 test for the
  merged 0x841c block; our build has the same constants (136/242/212/236/317, keys 4096/4101).
- **gotoPlayCarton (3124 vs 3064)**: identical callee multiset; QString temporary placement only.
- **exec (2072 vs 2048)**: identical callee multiset except our static list has 2x
  QTimer::start / installEventFilter / showFullScreen. CFG walk: the vendor shares the tail
  {installEventFilter, showFullScreen, QString/Config cleanup} between the type==4 block
  (0x8e28: showCarton -> falls into 0x8e40) and the type==3/1 blocks (both jump to 0x8e40;
  type 3/1 also share m_timer->start at 0x9054). Our compiler duplicates the tail per branch.
  Per-branch runtime order is identical:
  - busy (m_busy @ +0x24) -> early return (the `li v0,1` at 0x8a0c is the beqz delay slot;
    m_busy = TRUE is the `sb v0,36(s2)` at 0x8a48 -- 36 decimal = 0x24);
  - type 3: [music non-empty -> codecForName/fromUnicode/playMp3] -> showText(greeting) ->
    m_timer->start(4000, TRUE) -> installEventFilter -> showFullScreen -> cleanup;
  - type 4: showCarton -> installEventFilter -> showFullScreen -> cleanup;
  - type 1 with picture: [music -> playMp3] -> showFile(picture) -> timer -> installEventFilter
    -> showFullScreen -> cleanup;
  - other/empty-greeting/empty-picture: m_busy = FALSE -> cleanup (greeting, picture, music
    QStrings destroyed in reverse construction order, then Config dtor).
  exec has no meaningful return value on the normal path -> void (the tree header's
  `int exec()` is an old inference; the launcher ignores the result, and the object is
  72 bytes: instance() does `li a0,72` + operator new, matching sizeof 0x48; m_carton @ +0x44
  is written as `sb v0,68(a0)` -- 68 decimal = 0x44).
- **showText (1224 vs 1204)**: identical callee multiset; the round-3 "different call set"
  claim was wrong (see correction above). QString temporary placement only.

showFile (not in the five): 752 bytes in both; every branch target at the same function-relative
offset; the cache-reuse polarity is identical (round-2 "polarity differs" was an artifact of the
delay-slot `addiu a0,s2,64` feeding a0 = m_file to operator!=). The m_file-never-assigned quirk
is kept and marked RE.

No code changes this round (one source comment corrected in nmturnondisplay.cpp:297).
Remaining UNRESOLVED: the three NMTurnonLabel paint/state items (QWS runtime blocker).

## Exact matching pass (2026-12-23)

Strict comparison (resolved addresses and strings, branch lines, local functions included):
89 of 91 functions identical; exports, imports and NEEDED identical. This replaces the
shape comparison of round 4.

- Now identical: eventFilter, showText, exec, showImage. The vendor sources were plainer than
  ours: eventFilter is a list of `if ( ... ) { stopAll(); return TRUE; }` with repeated
  e->type() calls (no goto, no gcc 3.3.1: the object is gcc 4.1.2 like the rest); showText is
  one `for` over the text with `out += text.mid( start, end - start ) + "\n"` and
  `m_label->fontMetrics()`; exec is a `switch ( type )` that tests isNull() and isEmpty(),
  with a timer start in case 1 and in case 3.
- exec clears m_carton before Global::Np1000_restartScreenSaver() (ours did it after; the
  call does not read it).
- Left: showFile 10 lines (two argument moves), gotoPlayCarton 172 lines (stack slots of the
  string temporaries, registers). Both read completely.
