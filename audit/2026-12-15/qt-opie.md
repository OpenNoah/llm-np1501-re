# Audit: Qt/Embedded (libqte, libqte-mt) + opie (libqpe, bin/qpe), read-only

Auditor: subagent, 2026-12-15. No files in the repos were modified. Nothing was built.
**PARTIAL REPORT, written when PAUSE was requested.** Unchecked items are listed in §5.
Scratch evidence (this session): <scratch>/
(callseq-libqpe.txt, callseq-qte.txt, dyn-libqpe.txt, cmp-*.txt, qte-diff.txt, dyncmp.py).

## 0. Repo heads and artifact freshness

| repo | README says | actual HEAD (2026-12-15) |
|---|---|---|
| opie-vendor | 5c98a722e ("detached HEAD") | **8ce8a3e16** on branch `noah-libs-work`, 170 commits after 5c98a722e |
| np1501 | 5954d61 | **e96a62f**, 170 commits after 5954d61 |
| qt-2.3.10 | 852947c (ime45) | **6aea536** (qt_vendor_reserved → public bool, 2026-12-13) |
| qt-2.3.10-mt | dd5695f | dd5695f (matches) |

Built artifacts compared with the latest source commits:
- `qt-2.3.10/lib/libqte.so.2.3.10` 2026-12-13 05:02:36, 11 s after commit 6aea536 (05:02:25). **Fresh.**
- `qt-2.3.10-mt/lib/libqte-mt.so.2.3.10` 2026-12-12 00:26. **Does not include 6aea536** (the MT tree is still at dd5695f, and 6aea536 is not in it). The MT tree is now one commit behind the non-MT tree.
- `opie-vendor/lib/libqpe.so.1.5.0` 2026-12-15 10:17:20. The last `library/` commit is 71a782252 (10:06:38). **Fresh.**
- `opie-vendor/bin/qpe` (untracked) 2026-12-15 10:05:34. **STALE.** Two later commits touch core/launcher: 92e1be979 (10:05:39, "launch sends busy(QString)…; procTaskChanged guards m_desktop") and 54282561e (11:06:36, "launcher signal fix"). Any bin/qpe comparison made against this file misses those commits.

## 1. Status-number spot-check (Task 1)

Vendor files are at `np1501/fullrootfs/mnt/ProgFS/qt-2.3.10/lib/` and `.../mnt/ProgFS/QtPalmtop/{lib,bin}`. The task brief's path `fullrootfs/ProgFS/...` does not exist.

**TOOL TRAP:** with a wrong path, `compare-symbols.py` silently prints "vendor-only: 0 local-only: N", which looks like a valid result. On libqpe, even with the right path, it gives 0 common symbols, because the vendor libqpe is stripped (symtab-only tool). The libqpe numbers in the README come from the dynsym tool `opie-compare.py`. Do not run that one in place: it writes `np1501/re/opie/cmp-*.txt`. I reproduced its logic in my own scratch script (dyncmp.py).

| lib | README | re-measured | verdict |
|---|---|---|---|
| libqte file size | 6,342,115 = vendor | 6,342,115 / 6,342,115 | **confirmed** |
| libqte v/l/sz/same | 99/99/69/13,558 | 99/99/69/13,558 | **confirmed** |
| libqte-mt size | 6,369,600 vs 6,369,248 | same | **confirmed** |
| libqte-mt v/l/sz/same | 100/100/73/13,652 | 100/100/73/13,652 | confirmed (artifact predates 6aea536, see §0) |
| libqpe v/l/sz/same | 0/3/55/2042 | **0/3/56/2041** | **STALE by one function** |
| libqpe file size | "~1923242 ours" | 1,923,258 (vendor 1,720,596) | stale (minor) |

Why libqpe moved: `getNp1000BattryPower` is now +20 (vendor 0x11c, ours 0x130). This is the deliberate behaviour fix in 71a782252 (note 06 27z-add113). The README still says "getNp1000BattryPower 0".
- **I verified the fix against the vendor disassembly** (libqpe 0xe8958–0xe8a74). On the strikes>=5 path the vendor branches to 0xe8a34 with v0=5 (set in the delay slot), then runs `bne a0(strikes),v0(5)` → power=charging when strikes==5, else 0. The current `library/power.cpp:276-301` matches this, including that the strikes>=5 path does not re-check charging==1. **The fix is correct.**

Proposed README edit (Status libqpe bullet):
> libqpe.so.1.5.0 rebuild: v-only 0 / l-only 3 / size-diff **56** / same-size **2041** (55/2042 through 27w; +1 = getNp1000BattryPower +20 from the 27z-add113 behaviour fix, which deliberately trades size-exactness for vendor-correct logic). File 1,720,596 vendor vs 1,923,258 ours.
Also in the 26g line, change "getNp1000BattryPower 0" to "getNp1000BattryPower 0 (until 27z-add113; now +20 by design)".

## 2. Logic spot-check of convergence claims (Task 2)

Method: `diff-fn.py` (normalized instruction diff) for libqte. `cmp-callseq.py` (callee sequence over **all** common exported functions, not just the size-diff ones) for libqte and libqpe. Then a multiset reduction of each diff, plus manual objdump/opdis where needed.

### 2a. libqte "EXACT" claims (ime38-45)
| function | size V/L | result |
|---|---|---|
| QPopupMenu::mouseReleaseEvent | 0x394/0x394 | **instruction-identical** (diff-fn: no hunks) |
| QWSDisplayData::fillQueue | 0x874/0x874 | **instruction-identical** |
| QTable::paintFocus | 0x27c/0x27c | **instruction-identical** |
| QWSManager mouseRelease/mousePress | equal | identical. mouseMove differs only in GOT-page offsets (layout noise) |
| QWSManager::handleMove | 0x580 both | present in both. The README's wording "handleMove removed" means code inside a handler was removed, not the symbol. The wording is ambiguous; suggest "handleMove call removed from …" |
| QMultiLineEdit::paintCell | 0xe38 both | only GOT-page/PC-relative offset deltas (19208 vs 19212, addiu t9 imm). "Instruction-identical" holds modulo layout. OK |
| QSharedMemoryManager::internal_free | 0x6e0 both | s5/s6 register swap throughout. Size-exact, **not** instruction-identical. OK if the claim is only "EXACT size" |
| QFrame::drawFrame | 0x484 both | **not instruction-identical.** The prologue zero-inits four stack words at sp+64..76 (vendor) vs sp+56..68 (ours), and the jalr is scheduled differently. A local's stack slot differs by 8 B. Size-exact, logic identical (all other hunks are layout noise). The note's "EXACT" is fine as size+logic, but not as byte-exact |
| **QLineEdit/QMultiLineEdit::qcopReceive** | **0x1a4 vs 0x17c (−40 each)** | **README CONTRADICTION.** The README lists "qcopReceive ×2 (by-value QDataStream)" among the functions "ime38-45 alone made EXACT". Note 05 (ime43) and the current measurement both show a −40 B residual on each, and both are still in the size-diff list. Callee multiset: the vendor has one `QGArray::QGArray(const&)` call where ours has an unresolved `jalr?`. That is consistent with note 05's single-copy story, but call-exactness is not fully proven by the tool. |

Proposed README edit: change "qcopReceive ×2 (by-value QDataStream)" to "qcopReceive ×2 call-matched (by-value QDataStream; −40 B residual each = vendor dead negu re-check paths, parked)". Optionally qualify drawFrame/internal_free as "size+logic exact (stack-slot / regalloc residual)".

### 2b. libqte callee-sequence sweep (NEW, all 11,294 common FUNC symbols)
18 functions differ. Multiset-equal (ordering/duplication only): drawPopupMenuItem, slotCursorPosChange×2, readMouseData, readDirEntries, setText, ~QListView D0. Real callee-set differences that the README's "ZERO semantic call deltas left" does **not** cover (most of these are same-size and were never in the size-diff list):
- **QVNCServer::readClient**: vendor `puts` vs ours `qDebug`. **setPixelFormat**: vendor `printf`×2 vs `qDebug`×2. **QWSServer::newMouseHandler**: vendor `puts`×5 vs `qDebug`×5. Real source differences: the vendor writes debug to stdout via libc, ours to qDebug (stderr). Behaviour differs only in debug output.
- **QPopupMenu::updateSize** and **QWindowsStyle::popupMenuItemHeight**: vendor calls `QIconSet::pixmap(Size,Mode)`×2, ours `QIconSet::pixmap()`×2. A real source-form difference (vendor passes explicit Size/Mode). Possibly a behaviour difference if the explicit Size is not the default. *Speculative, unverified.*
- **QLineEdit::validateAndSet**: vendor `maxLength()` vs ours `maxMark()`+`repaintArea`. The notes park this as "repaintArea tail-duplicated", but the maxLength/maxMark swap is a different callee. *Needs inspection.*
- **QGfxRaster<24,0>::fillRect**: ours has one extra `QGfxRasterBase::inClip` call. *Needs inspection* (could be duplication).
- **QWSServer::sendMouseEvent**: ours +showCursor +screenSaverWake. Matches the note's "wake-dup" (duplication, likely benign).
- setExtensionType: ours +operator< +rebalance (documented duplication).
Not yet run for libqte-mt.

### 2c. libqpe callee-sequence sweep (NEW, all 1,899 common FUNC symbols)
33 functions differ. Note 06 27n claimed "0 hidden real diffs", but that sweep covered **only parked size-diff functions**, explicitly excluding the AppLnk/paint/region/QMap families, and never same-size functions. Findings:
1. **REAL LOGIC BUG — NMQMainWindow::event** (same size, 0x3c): vendor `lw t9,-32512(gp)` → `_ZN11QMainWindow5eventEP6QEvent` (opdis, confirmed again by cmp-callseq). Ours, in `opie-vendor/library/nmqmainwindow.cpp:23-26`, has `return QWidget::event(e);`. This skips QMainWindow::event (toolbar/menubar layout and child events). **Fix: `return QMainWindow::event(e);`** (expected size-neutral).
2. **getDesktopBackgroupMode / getDesktopBackgroupPixmap**: vendor binds const `Config::readNumEntry` / `readBoolEntry`, ours non-const. Same const-binding class as the 27k setFileTypeToApp fix. The global.cpp comment (~l.524) acknowledges this for readBoolEntry/readEntryDirect but not for getDesktopBackgroupMode's readNumEntry. Behaviour is equal. It is a remaining source-form difference, so the 27n statement "none remain" is false.
3. **setDesktopBackgroupPixmap** and **WindowDecorationInterface::drawArea**: vendor builds the string as `QString("…")` (QString(const char*)), ours uses `fromLatin1` via operator+(const char*). This is a source-form difference with equal behaviour. Also, the vendor reaches qpeDir via an import where ours makes a local call.
4. **AlarmServer::initialize**: the vendor calls a **file-local helper** at 0xdbef8 (getenv + "/Applications/" + mkdir + appname/filename, an inlined/static copy of the applicationFileName logic, located before initialize). Ours calls the exported `Global::applicationFileName`. The behaviour is probably the same. The vendor TU has an extra static function that we don't reproduce. *Partly speculative.*
5. **QPEDecoration::paint ("FULLY CONVERGED", "17+2 call sites exact")**: the call **sites** match, but the callee **order** shows two remaining source levers that the notes call "no source lever":
   - (a) Scope. The vendor destroys `QPainter`(2nd) / `QPixmap` / `QImage` at **function end** (after ~QRegion, before ~QPalette) and calls `drawPixmap` **before** `~QPainter`. Ours wraps the pipeline in `{ }` blocks (`library/qpedecoration_qws.cpp:1134-1184`), so `~QPainter` runs before drawPixmap and all three die right after it. The vendor declares these locals at function scope.
   - (b) Concatenation. The vendor's sequence is qpeDir → QString copy → fromLatin1 → +=, which is `qpeDir() + "pics/…"` (const char* overload), and the string temp is destroyed after the QImage ctor (a temporary passed to QImage). Ours is `qpeDir() + QString::fromLatin1(…)` in a named local.
   - These plausibly explain the "8B frame delta + image-pipeline temp offsets" residual (+48). *Not build-verified.* Also, the source comment at l.1128-1133 still says "FIRST DRAFT … still being refined", which is stale.
6. Multiset-equal / documented: QPEManager::eventFilter, AppLnkPrivate ctor, minimize, qwsEventFilter, exappDir, helpExists, drawButton (ordering). **setFileTypeToApp**: multiset-equal, only `~Config` placement differs. This confirms the 27k claim (const readEntryDirect now bound). **Np1000_mmc_fat_check**: fgets duplication / unresolved jalr, consistent with the documented tree-ch explanation. editEvent (vendor's extra Event::operator==) and drawTitle (extra ~QPainter) match the note's loop-duplication / epilogue explanations.
7. **AppLnk::pixmap** (−36, "parked codegen"): the callee multiset differs. The vendor has `QImage()` + `QImage::operator=` (default-construct then assign), ours copy-initializes and has one extra smoothScale+convertFromImage site. This points to a source-form difference (`QImage img; img = Resource::loadImage(...)`), contradicting "source structurally exact". *Behaviour likely equal; needs inspection.*

Not yet spot-checked individually (no time): QPEApplication ctor (exact size; cmp-callseq shows identical callees), tryQuit, getSdSize/getUsrDiskSize (identical callees; cmp-callseq didn't flag them), languageList, systemMessage. Their callee sequences are **identical** to the vendor's (not in the 33). That is good evidence, but I did not do instruction-level verification.

### 2d. qt-2.3.10 6aea536 (qt_vendor_reserved → public bool)
Not verified at instruction level (ran out of time). The artifact is fresh. libqte counts are unchanged at 69/13,558, consistent with the commit's "layout unchanged" claim. **Unchecked:** whether the vendor QWidget ctor really does `sb zero,48(...)`, and whether libqpe QPEManager::eventFilter reads it with `lbu v0,48`.

## 3. bin/qpe reconstruction (Task 3): NOT DONE
Not started apart from the staleness check: the bin/qpe artifact predates two launcher commits (§0). Also relevant: the README 27y/27z text is far behind the code. Note 06 runs to 27z-add118 and the git log has bin/qpe increments A…ZZZ. Examples:
- NMQShutDown: hide is "expiry-gated" (7e10e8a3d), and the ctor was "fully decoded" at add71.
- NMQPowerOff::timeout guards with isActive() (45ad9c636).
- BatteryMeter has charge-animation (add76).
- ChargeWidget was reconstructed at add52, despite the README's "BLOCKED on the multi-vptr layout".
- **np1100_Shutdown**: the README 27z says "NEXT: implement np1100_Shutdown". Later notes (add49/50 apmTimeout rewritten, add52-54 usbChange/powerChange reconstructed) imply the power cluster was implemented. I did not grep core/launcher to confirm. *Unverified.*
The BatteryMeter icon map (High→4/…/Np1000Ac→5), the NMQShutDown constants and the QCop strings were not checked against the disassembly.

## 4. Docs consistency (Task 4)
1. **README "Status (opie round 27z, 2026-12-14)" is badly stale.** It stops at 27z-add20, and note 06 is at **27z-add118**. Statements now contradicted by later work:
   - ChargeWidget "reconstruction is BLOCKED" (reconstructed at add52).
   - "NMQUSBMsgBox not recon'd" (reconstructed at add51).
   - "NEXT: implement np1100_Shutdown, then apmTimeout, then the 4 large methods" (apmTimeout rewritten add50, usbChange add53, powerChange add54).
   - "Launcher core … remains FULL RE" (reconstructed at add43).
   - "server.pro restructure follows" (done at add45: DT_NEEDED 15/15).
   - "bin/qpe 1161093 B" is old.
   - Runtime differential tests (add106-110) and the tree-library swaps (add114-118) are not mentioned.
   **Proposed:** replace the 27z block with a short current summary: "bin/qpe: tab-less Launcher, ServerApplication power cluster (apmTimeout/powerChange/usbChange/np1100_Shutdown), NMQ*/ChargeWidget/NMQUSBMsgBox/BatteryMeter reconstructed; DT_NEEDED 15/15; import set matches (add98); runtime differential tests in the product VM (add106-110); tree libqpe/libopiecore2/opiemm2/opiepim2/libqte swapped into the image (add114-118). See 06 27z-add21…add118." Move the old text to 06.
2. **"Git:" line** (opie-vendor@5c98a722e "detached HEAD", np1501@5954d61, qt-2.3.10@852947c) is stale. Proposed: "opie-vendor@8ce8a3e16 (branch noah-libs-work), np1501@e96a62f, qt-2.3.10@6aea536 (qt_vendor_reserved bool), qt-2.3.10-mt@dd5695f (does NOT include 6aea536; MT artifact 2026-12-12)". Better: stop quoting hashes and point to `git log`.
3. **Commit-footer constraint** says the footer must be `Qwen4 35B A3B MXFP8 (model: basalt/…)`. The actual recent commits use other models (e.g. 71a782252: "Claude Haiku 5.5 (model: claude-haiku-5-5)"). The user's global AGENTS.md rule is "the model that produced the changes". Proposed: "commit footer `Generated with AI assistance: <model name> (model: <provider-id>/<model-id>)` naming the model that produced the change." Also: the user's AGENTS.md was just updated and no longer contains the "never push / never rewrite history" rules. The README's "never push" is now a project-level constraint only; worth confirming with the user that they still want it.
4. **Plan item 5** says "libqpe … size-diff 55" and "27y: IN PROGRESS … NMQShutDown reconstructed". Both are stale (56; bin/qpe far beyond 27y). The Status headline "libqpe is converged EXCEPT paint" and "no source-fixable diffs remain" are contradicted by §2c (NMQMainWindow::event bug; paint scope/concat; AppLnk::pixmap; const bindings).
5. **"ime38-45 alone made EXACT: … qcopReceive ×2"** contradicts note 05 (−40 residual); see §2a.
6. **"ALL remaining size-diffs call-verified … ZERO semantic call deltas left"** (libqte) is true only for size-diff functions. Same-size functions carry real callee differences (§2b: printf/puts vs qDebug, QIconSet::pixmap overloads). Proposed qualifier: "(size-diff functions only; a full cmp-callseq sweep 2026-12-15 found 18 differing fns incl. same-size printf/puts→qDebug and QIconSet::pixmap(Size,Mode) source diffs)".
7. Untracked files in np1501 (re/qpe-launcher{,2,3,4}-decomp.txt, re/qpe-np1000-decomp.txt, re/ghidra-got-labels.txt, re/reports/round-bool-ctor-*): **not checked** whether the notes reference them. To do: `grep -rn 'qpe-launcher\|ghidra-got-labels\|round-bool-ctor' np1501/notes`. scripts/__pycache__/ should be gitignored.
   opie-vendor untracked: bin/qpe (stale artifact) plus uic-generated .cpp/.h (opimrecurrencebase, otimepickerbase, findwidgetbase_p) and noah-apps/rmanager build outputs (.o/.moc/.so/exports.*). These should go in .gitignore. qt-2.3.10 untracked: include/freetype/, ft2build.h, stamp-headers. qt-2.3.10-mt: qconfig-local.h, src/allmoc.h.
8. Tooling notes for 09-re-tooling: compare-symbols.py and diff-fn.py hardcode `/opt/mipsel-linux-16.2.0-cd4f2e919/bin/` (a different toolchain from mipseltools-gcc412-lnx26), and compare-symbols silently returns 0 on missing files or stripped input. opie-compare.py writes into the repo (`re/opie/`). diff-fn-sem.py uses a CWD-relative script path (must run from <workspace>/).

## 5. Unchecked / remaining
- Task 3 entirely (bin/qpe classes vs disassembly: NMQShutDown ctor/timeout/hide/eventFilter constants, NMQPowerOff, BatteryStatus, BatteryMeter icon map, np1100_Shutdown presence).
- 6aea536 sb/lbu claim at instruction level.
- cmp-callseq on libqte-mt.
- Inspection of validateAndSet maxLength/maxMark, fillRect inClip, QIconSet::pixmap overload semantics.
- Build-verification of the proposed paint scope/concat fix and the NMQMainWindow::event fix (expected size-neutral).
- Whether the untracked np1501 re/ files are referenced by notes.
