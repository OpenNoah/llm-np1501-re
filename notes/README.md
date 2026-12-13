# np1501 vendor-binary reproduction — notes index & status

Goal: reproduce the np1501 (Noah device, JZ4740) vendor firmware binaries
bit-exactly: vendor rootfs extracted → toolchain fingerprinted → matching
cross toolchain built natively (x86_64 host) → qt-2.3.10 + opie rebuilt →
every vendor customization reverse-engineered from the binaries until
compiled output matches byte-for-byte.

## Note files
| file | topic |
|---|---|
| [01-environment.md](01-environment.md) | host env, local trees, CPU correction |
| [02-vendor-firmware.md](02-vendor-firmware.md) | vendor fingerprints, libqte facts, QtPalmtop layout, build dates/trees, runtime env, string harvest |
| [03-toolchain.md](03-toolchain.md) | Ingenic toolchain provenance, prebuilt ground truth, native tc412 rebuild (DONE) |
| [04-qt-build-config.md](04-qt-build-config.md) | vendor libqte build config evidence, configure invocation, link inputs, FILE-symbol comparison, **MT (libqte-mt) build mechanics + mt1 status** |
| [05-qt-customizations.md](05-qt-customizations.md) | vendor source-edit inventory (per file) + round log 1a→ime45 |
| [06-opie.md](06-opie.md) | opie repo dating, vendor snapshot window (pinned [589bf9e74,73ee07a3d)), vendor headers, runOpie lineage, nm* libs, **opie RE rounds 1-27i (libqpe vendor rewrites: qwsEventFilter/StorageInfo closures, eventFilter, Config TU, Np1000 cluster, QPEApplication customizations, MimeType/QPEApp-ctor convergences; stale-.o trap; QMap/AppLnk inlining-variance families; ABI/delay-slot/gp findings; backlog)** |
| [07-vendor-archives.md](07-vendor-archives.md) | NAS inventory: Ingenic FTP backups, xLab archives, NP1300-sys container |
| [08-ime-architecture.md](08-ime-architecture.md) | vendor IME subsystem end-to-end (QPE/IME, InputClass, KeyBD plugins, widget integration) |
| [09-re-tooling.md](09-re-tooling.md) | Ghidra setup, scripts, ELF/GOT address facts, .MIPS.stubs resolver + callcmp2, diff methodology, C.n uid artifact, traps |

Companion ledger: [../re/libqte-trim-map.md](../re/libqte-trim-map.md) — per-round
evidence chain + define list (authoritative for the qconfig reconstruction).

## Status (opie round 27i, 2026-12-13)
- **libqpe.so.1.5.0 rebuild: v-only 0 / l-only 3 / size-diff 55 /
  same-size 2042** (round 26e start: ~99 sz-diff → 55 now; 27c full
  rebuild corrected a stale-.o baseline 60→57). File size 1720596
  vendor vs 1922052 ours (+201456 — .rodata/.got layout,
  convergence-phase). gp: vendor constant 0x1D4730, ours 0x1D3730
  (round 26h — vendor build root /home/np1500/source discovered;
  per-rebuild/per-function ±4 rounding differences are normal).
- **Round 27g-27i**: AppLnk cluster SURVEYED (27g) — data model
  confirmed complete (mOrgType@48..d@84, sizeof 88); dtors +
  isPreloaded show vendor inlines the QStringList/QValueList destroy
  loops + QGArray dtor while we call derefAndDelete out-of-line;
  C1/C2 asymmetry (C1(QString) −404 vs C2 +764, opposite directions)
  => gcc C1/C2 inlining state, not source; cluster dominated by
  template-cleanup-inlining variance (ctors may hide real diffs —
  per-fn source comparison pending). Small-residual survey (27h) —
  exappDir −8 = regalloc coin-flip (extra s2 save/restore); confirms
  the ±4..−16 smalls are gcc coin-flips, not source (except vendor-
  region customs like the ctor font). l-only 3 identified (27i) —
  inlinepics qembed_findImage + local-static dummy + guard (resource.cpp
  load_image); cosmetic dynsym diff, deferred to convergence phase.
- **Round 27b-27f**: MimeType::extension CONVERGED (27b — named-local
  extensions() temp); **STALE-.o TRAP found + full rebuild (27c)** —
  library/.obj had .o older-than-source from reverted experiments, so
  make skipped them; the DayItemMonth family was already vendor-exact
  (stale artifacts) while loadFile −200/Contact(QMap) −212/QMap::insert
  −12 were MASKED. **Process rule: rm .obj + full make before every
  cmp.** QMap-inline-chain family DECODED+PARKED (27d — loadFile's
  mystery QMap = Record::setUid→UidGen::store→QMap<int,bool>::insert
  header-inline chain; vendor expands the 3-arg insert at both
  insertSingle sites, we tail-merge; our OWN TUs instantiate
  QMap<int,QString>::insert differently — event/task 0x4d4 vs contact
  0x740, identical preprocessed source — gcc template-body inlining is
  TU-dependent; vendor's kept variant 0x4e0 is a 4th). **QPEApplication
  ctor CONVERGED (27e)** — vendor hardcodes QFont("unifont",16,Normal,
  FALSE,Unicode) via the 5-arg CharSet overload + NAMED QFont local
  (stack-slot temp + out-of-line ~QFont) instead of config
  d->fontFamily/fontSize; C1/C2 0xfc0 exact. Mediums parked (27e/27f):
  editEvent −40, drawTitle −48, drawButton −40, getDiskSize −40,
  Process::exec −12, Task(QMap) +12, AppLnk::pixmap −36, TrieList::equal
  +64 — all codegen-state (block placement / regalloc / inlining),
  source structurally exact.
- Rounds 26-27a closures (size+semantic exact via diff-fn-sem noise
  filter unless noted): QPEManager::eventFilter vendor rewrite (26/26c,
  residual −8 parked as scheduling noise — same class as
  ConfigCache::removeLru −8); power cluster (26g: getStatus −796→−20
  parked, getNp1000BattryPower 0); AppLnkPrivate ctor (26j); AppLnk
  mOrgType vendor copies (26k/26p); ConfigPrivate in-class + Config
  cluster + **entire config.cpp TU converged** (26l-26o — ordering
  fingerprint, flags exonerated); Global::languageList QPELANG
  customization (26q); Global::invoke busy(QString) (26r);
  TimerReceiverObject::timerEvent exitCharge() (26s);
  raiseAppropriateWindow 3 vendor customizations (26t); applyStyle
  FontSize=16 (26u); **systemMessage setVolume GuiServer guard (26w —
  vendor has 12 type() calls vs 11)**; **Np1000_mmc_fat_check decoded
  as QString-returning static member + getSdSize(d&) CONVERGED (26x)**;
  **tryQuit CONVERGED (26y — vendor deleted the activeModalWidget
  early-out)**; hasSd selection restructured to vendor !=0-chain (+8
  parked); **getSdSize/getUsrDiskSize(QString&) CONVERGED (26z —
  vendor computes the MB division into f20/f21 BEFORE the QString
  temp: bind division to locals td/fd)**.
- Np1000 cluster findings (26x/26y): mmc_fat_check = `QString
  Global::Np1000_mmc_fat_check()` (return type unmangled → natural
  symbol; bin/qpe imports it). Vendor C1-constructs the result at the
  sret and **falls off the end without a final return** (unconstructed
  result on pX<0 / pX==1&&p5==0 paths — caller reads stack garbage;
  reproduced by omitting the return, gcc warns). Selection tail:
  !=0-chain p1..p4, pX>=2 → pX-string, pX==1&&p5 → p5-string, else
  nothing; all-zero → /dev/mmcblk0. hasSd uses the SAME shape.
  getSdSize(d&): `QString disk = Np1000_mmc_fat_check();` (NRV — no
  default construction, matching vendor).
- PARKED (gcc codegen coin-flips, source structurally exact): mmc_fat
  +96 (tree-ch loop-header-copying duplicates the check block for the
  goto; constant hoisting → sret spill; DS-fill artifacts — proven via
  -fdump-tree-all that t45.ch does the copy; -fno-tree-ch/-Os share
  the check but change layout), hasSd +8 (return-block polarity /
  separate-len-block / cold-path carrier; stale-s0 quirk returns count
  instead of 0 when x null — rare case), labels +28 (inlined
  QMapIterator::inc() tail merge via a1 vs duplication; 4 source
  variants identical), QPEManager::eventFilter −8, removeLru −8.
- Remaining big vendor rewrites (06 backlog): **paint −1620 / region
  −1320 (QPEDecoration np1000 rendering — biggest)**, **AppLnk cluster
  (~13 fn: C2(QString) +764, C1(QString) −404, C1(AppLnk const&) +540,
  C2(AppLnk const&) −80, operator= +360, updateCatListFromArray −284,
  dtors D1 −168/D0/D2 −172, isPreloaded −172, execute −176, pixmap −36,
  setIcon +4, setPreloaded +8, AppLnkSet dtors +8 — vendor rewrites /
  inlining variance; D2+isPreloaded decode (27g): vendor inlines
  ~AppLnkPrivate with a QGArray dtor + inlined QValueList destroy loop
  vs our out-of-line derefAndDelete; data model CONFIRMED complete;
  C1/C2 asymmetry => inlining state; ctors may hide real diffs —
  per-fn source comparison pending)**. DONE since 27a:
  MimeType::extension (27b), QPEApplication ctor −16×2 (27e),
  DayItemMonth family (27c rebuild — were stale artifacts). PARKED
  codegen-state: getDiskSize −40, TrieList::equal +64, drawTitle −48,
  editEvent −40, drawButton −40, Process::exec −12, Task(QMap) +12,
  drawArea +12, getStatus −20, exappDir −8 (27h, extra s2 save/
  restore), + the ±4..−16 smalls (27h survey: coin-flips, except
  vendor-region customs).
- **ABI/RE findings added this stretch**: member function with
  CLASS-TYPE return: a0 = hidden sret, a1 = this, a2+ = args (proven
  with abitest.cpp — decodes the 3-arg QValueList::append call in
  labels()). QStringData = {count@0, unicode@4, ascii@8, len@12};
  unicode() = d?d->unicode:&QChar::null; length() = d->len inline.
  QValueListPrivate<T> = 12 B {ref,node,nodes}; QValueListNode =
  {next,prev,data}; QMapNode data@16. Doubles: t/(1024*1024) folds to
  mul-by-reciprocal; vendor may compute it before the QString temp
  (callee-saved f20/f21 + prologue swc1). tree-ch ("loop header
  copying", -O2 on / -Os off) duplicates multi-predecessor-PHI blocks
  — expect check-block duplication at -O2 for goto-into-loop shapes.
- Tooling: diff-fn-sem.py semantic fn diff + the noise filter
  (normalize gp/sp offsets→N, idx→idxN, addiu/li imms→N; remainder =
  real) — used for every convergence claim this stretch. opdis.py
  annotates vendor GOT slots (static values); zero slots = runtime
  fill. Standalone .o experiment loop (30 s) + mini .so link for
  diffing uncommitted sources.
- Git: opie-vendor@672f82aad (vendor-mods ledger; rounds through 27e),
  np1501@078ce71 (notes rounds 26e-27i, reports, scripts),
  qt-2.3.10@852947c (ime45), qt-2.3.10-mt@dd5695f. Nothing pushed.

### Qt phase (done — through round mt1)
- **libqte.so.2.3.10 rebuild: 6,342,115 B = vendor file size EXACT**
  - symbol diff: vendor-only 99 / local-only 99 / size-diff **69** /
    same-size **13,558** (99.5%)
  - libqte-mt.so.2.3.10 rebuild (qt-2.3.10-mt tree): 6,369,600 B vs
    vendor 6,369,248 (Δ +352); mt1: v/l-only 100/100, size-diff **73**,
    same-size **13,652** (99.5%)
  - ALL remaining size-diffs call-verified (callcmp2 + jalrscan2): ZERO
    semantic call deltas left — they are gcc layout/regalloc/tail-dup
    coin-flips (inlined QMap/QGList/QGlyphTree monsters dominate:
    setExtensionType +156, paintCell was +156 → fixed, balance +104,
    sendMouseEvent +64 wake-dup, ...). Parked for byte-exact phase.
- RE rounds through **ime45** (05 has the full log): ime38-45 alone made
  EXACT: QWSManager handlers (handleMove removed), QFrame::drawFrame
  (StyledPanel concentric-rect loop), QPopupMenu::mouseReleaseEvent
  (tryMenuBar removed), QSharedMemoryManager ctors + internal_free
  (PAGE_SIZE=4096), fillQueue (Focus get_focus removed + prepend→append,
  instruction-identical), QTable::paintFocus (colorGroup foreground),
  qcopReceive ×2 (by-value QDataStream), QMultiLineEdit::paintCell
  (word-wrap arrow removed, instruction-identical).

## Constraints (user)
- NO Noahedu/vendor source exists locally or on NAS (only Ingenic generic
  examples) — all vendor RE from binaries (Ghidra + build-and-diff loop).
  (xLab archives add vendor *headers* from an EARLIER device — helpful,
  not authoritative for np1500/1501 codegen.)
- Toolchain rebuilt natively on x86_64 (done; prebuilt stays codegen ground truth).
- All code changes recorded in git repos; never push; commit footer
  `Generated with AI assistance: Qwen4 35B A3B MXFP8 (model: basalt/Qwen4-35B-A3B-MXFP8)`.
- JZ4740 = XBurst MIPS32**R1** + MXU (NOT R2; mainline kernel info wrong).

## Plan (current)
1. ~~fingerprint vendor libqte → qconfig/flags~~ DONE (04)
2. ~~native toolchain~~ DONE (03); prebuilt = codegen ground truth (validated
   by 99.5% symbol match); A/B native-vs-prebuilt flags: still open, moot
3. ~~clean Qt build + iterate to symbol-level match~~ DONE to 99.5%
   (05; size-diff 69 non-MT / 73 MT, all call-verified codegen)
4. ~~IME group + doKey + remaining file groups~~ DONE (rounds ime1–45, 05/08)
5. **opie libs + qpe** (06): fork pinned @589bf9e74 window (opie-vendor
   tree); libs all built (libqpe.so.1.5.0 + opie2 family, versions/
   NEEDED/SONAME exact); libqpe vendor RE IN PROGRESS: v-only 0 /
   size-diff 55 / same 2042; rounds 26-27i converged eventFilter,
   Config TU, Np1000 cluster, languageList/invoke/timerEvent/raise-
   AppropriateWindow/applyStyle/systemMessage, MimeType::extension,
   QPEApplication ctor (unifont font); AppLnk data model confirmed
   (27g); next: AppLnk cluster per-fn source comparison (ctors may
   hide real diffs), then paint −1620 / region −1320 (QPEDecoration),
   then bin/qpe round
6. libqte-mt: build+validate DONE (mt0/mt1); remaining MT-unique diffs
   (insertSubstitution +224 etc.) parked with the codegen set
7. byte-exact libqte+mt (layout, strings, DWARF surgery, mirror paths,
   cgraph convergence)
8. document non-reproducible vendor-only apps
