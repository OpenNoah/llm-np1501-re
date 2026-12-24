# Audit log

Independent audits of the np1501 reproduction work. Each audit checks two things: whether the
recorded work was done as the notes say, and whether the reconstructed code does what the vendor
binary does. This log is kept separate from the topic notes (`../notes/`) so audit results don't
get mixed into the RE history. The topic notes link back here wherever an audit changed a claim.

Conventions:
- Finding IDs are `<audit-date>/<component>/<id>`, for example `2026-12-15/rec/D1`.
- Severity:
  - **LOGIC**: observable behaviour differs from the vendor's.
  - **DEAD**: the logic differs, but only in code the vendor never reaches.
  - **CODEGEN**: layout, register or size only.
  - **DOC**: a notes or comment claim is wrong.
- Evidence level: runtime (harness), disassembly (objdump read by hand), or build/tool rerun.
- Path placeholders: `<workspace>` is the checkout root (the parent of `np1501/`, `opie-vendor/`
  and the other trees); `<scratch>` is a throw-away directory used during the audit (not kept).

## Index

| date | scope | detailed reports | verdict |
|---|---|---|---|
| 2026-12-15 | noah-libs (librecorder, libnmdesktopbase, libnmturnon, libnm, libmadplayer, libsciparser, libscical, SciCal, rmanager); Qt libqte/libqte-mt and opie libqpe status claims | [2026-12-15/](2026-12-15/) | Builds and recorded tool numbers mostly reproduce. **Several LOGIC differences** from the vendor in every C++ target except libnmdesktopbase and libsciparser. Notes overstate verification in several places. Partial audit: see "Not covered". |
| 2026-12-18 | Re-verification of every 2026-12-15 finding against the current source, plus the libnm placeholder sweep | this file (below) | Most findings are resolved. **2 LOGIC items had been silently dropped** (rmanager NMFileBrowser ctor/dtor) and the MT Qt tree was never synced; both now fixed. Codegen/tool/hygiene items remain open (listed). |
| 2026-12-18 | VLE app (opie-vendor `noah-apps/VLE`): the VLEDraw rounds 8gBJ–8gBN, every "zero/dead/NULL GOT slot" claim, every `float*` read | this file (below) | **A systematic misreading**: global .got entries were treated as dead because they are 0 in the file. 9 LOGIC findings fixed, including main() never showing the window and findObject visiting only every 4th object. Fixed in opie-vendor `c1488b579`. Partial audit: see "Not covered". |
| 2026-12-18 | String/call sweep over libqpe, noah-libs, bin/qpe and rmanager (`scripts/strsweep.py`) | this file (below) | Size-identical checks had missed **real behaviour differences** in libqpe (6), libsciparser (bitwise ops), bin/qpe (FirstUse, DocumentList, NMQUSBMsgBox and more) and rmanager (chPerm gate, selectAll, updateDir, the title-bar repaint and more), plus wrong member layouts in rmanager. All fixed. |

---

## 2026-12-15: noah-libs and Qt/opie status audit

Source state audited:
- opie-vendor `8ce8a3e16` (branch `noah-libs-work`)
- np1501 `e96a62f`
- qt-2.3.10 `6aea536`
- qt-2.3.10-mt `dd5695f`

Vendor files are under `np1501/fullrootfs/mnt/ProgFS/`. Seven read-only audit passes ran in
parallel, one per component. Each built a private copy, re-ran the recorded checks, then compared
the source against objdump of the vendor binary. All passes were stopped early on request, so
coverage is partial (see each report's "unchecked" section). **No source code was changed by this
audit.** The notes were corrected as listed under "Doc corrections applied".

### Summary by component

| component | build/check claims | runtime/harness claims | logic vs vendor | report |
|---|---|---|---|---|
| librecorder | reproduce (exports, NEEDED, 18/28 sizes, shape) | stdout/strace identical **but the harness never opens /dev/dsp or /dev/mixer and never runs a thread**, so mixer/DSP ioctls, the WAV writer and all thread bodies are untested | 4 LOGIC (D1 open_dsp compares st_ino, not st_rdev; D2 fd leak kept in vendor; D3 playbuffer uninitialised count; D4 wav_thread stale arg = buf+44), 1 dead helper missing, several minor | [librecorder-nmdesktopbase.md](2026-12-15/librecorder-nmdesktopbase.md) |
| libnmdesktopbase | reproduce (shape 26/26, vtables identical) | none (QWS) | none found | same |
| libnmturnon | reproduce (85/91 shape, 86/91 callseq) | none (QWS) | gotoPlayCarton: 2 LOGIC (tests exec instead of `isValid()`; formats `name()` instead of `exec()`), "GBK" vs "gbk". The 3 UNRESOLVED NMTurnonLabel rows are code-identical. The .bss gap is explained by moc built as separate objects. | [libnmturnon.md](2026-12-15/libnmturnon.md) |
| libnm | exports/NEEDED reproduce; callseq 448/611 reproduces; **shape "190/186/235" does not reproduce** | none (QWS) | 12 LOGIC (wrong base in NMPushButton/NMTapButton focus events; NMLineEdit::text; NMSlider release and alignment; NMPopupDialog setTitle/flags/bg mode; NMImageSets setLineWidth/setFocus; NMRadiosView setMargin; NMRadioButton palette; NMDialog Tab ascii) | [libnm.md](2026-12-15/libnm.md) |
| libmadplayer | reproduce (2 NEEDED, 259 exports); `memcmp` import difference not noted | not re-run | wrapper compiled inside player.c in the vendor (file statics), DEAD `tty_filter` patch `stop_audio(player,0)`; rest CODEGEN; 134/147 madplay functions identical under strict comparison | [libmadplayer.md](2026-12-15/libmadplayer.md) |
| libsciparser | reproduce | run-diff 177 lines and fmt-diff 275968 cases re-run green; mutation-tested | none found | [scical.md](2026-12-15/scical.md) |
| libscical | NEEDED reproduces; the "known 8-line export delta" has **fixable source causes** | difftest 18×2000×3 re-run green (mutation sensitivity thin: 3/2000) | 4 medium LOGIC (F1 title-bar repaint, F2 sync close event, F3 ~NK2Scical leak, F4 ~NK2SimpleCalImpl mp3 cleanup), 3 low | same |
| SciCal app | **`make check` imports FAIL** (8 QGList names) | none | equivalent (stack vs heap window) | same |
| rmanager | NEEDED/imports/callseq reproduce; shape table only with `--disasm`, not `--shape`; "351 exports" not reproducible | none | **many LOGIC**: moc signal/slot tables differ (hideTip connects fail); paste/cut/copy/del/newFolder/rename/click semantics differ; `QObject::tr` context; chPerm note wrong | [rmanager.md](2026-12-15/rmanager.md) |
| libqte / libqte-mt | status numbers reproduce exactly | — | full callseq sweep: 18 libqte functions call different things, incl. same-size printf/puts vs qDebug and `QIconSet::pixmap(Size,Mode)` | [qt-opie.md](2026-12-15/qt-opie.md) |
| libqpe | **56/2041, not 55/2042** (getNp1000BattryPower +20 by design, fix verified correct) | — | LOGIC: `NMQMainWindow::event` calls `QWidget::event` (vendor `QMainWindow::event`); paint scope/concat lever; several const-binding / source-form differences | same |
| bin/qpe | artifact `opie-vendor/bin/qpe` predates 2 launcher commits | — | **not audited** | same |

### Findings (LOGIC and DEAD; CODEGEN/DOC items are in the reports)

Evidence for each is in the linked report: vendor addresses, instructions, and the source line.

librecorder (`2026-12-15/rec/…`), `noah-libs/librecorder/librecorder.c`:
- D1 LOGIC `open_dsp`: the vendor compares `st_ino` (struct stat +16), not `st_rdev`. On stat()
  failure it compares against an uninitialised local. The source comment at :802 and note 10 are
  wrong.
- D2 LOGIC `playfile_thread` DSP_SPEED error: the vendor does not close the WAV fd. Ours does (:439).
- D3 LOGIC `playbuffer`: the vendor's write count and len decrement come from an uninitialised
  stack slot. Ours uses `chunk`.
- D4 LOGIC (static inference, not run) `wav_thread`: the stale second argument to `test_wavefile` is
  `a->buf+44`, so in-memory playback normally fails on the vendor. No firmware binary calls
  `wav_set_filestream`.
- D5 DEAD: the vendor has a sample-converter static at 0x2b3c, reachable only with flags that are
  always 0.
- D6/D7 minor: the "+++++++ -1" diagnostic is missing; the vendor `g_play_fd` starts at 0 (.bss),
  not −1.

libnmturnon (`2026-12-15/nmturnon/…`), `noah-libs/libnmturnon/nmturnondisplay.cpp`:
- 2b LOGIC `gotoPlayCarton`: the vendor tests `lnk.isValid()` (mLinkFile +64); ours tests
  `!lnk.exec().isEmpty()` (:266).
- 2c LOGIC `gotoPlayCarton`: the vendor formats `lnk.exec()` into `%1######%2`; ours uses
  `lnk.name()` (:269).
- 2d minor: codec name `"gbk"` vs `"GBK"` (:271).

libnm (`2026-12-15/nm/…`), `noah-libs/libnm/`:
1. NMPushButton/NMTapButton focusIn/OutEvent call `QButton::` instead of `QPushButton::`.
2. `NMLineEdit::text()` returns the comment; the vendor returns a null string.
3. `NMSlider::mouseReleaseEvent`: the vendor calls `mousePressEvent(e)` and emits `clicked`; ours
   calls `releaseMouse()`.
4. `NMSlider::paintContent` alignment: vendor 33/34 (VCenter), ours 9/10 (Top).
5. `NMPopupDialog::setTitle` = `setCaption(title)`, not `update()`.
6. The `NMPopupDialog` ctor adds 0x40 when `(f & 0x30) == 0`.
7. `NMPopupDialog::init` is missing `setBackgroundMode(PaletteBase)`.
8. `NMImageSets::initRadios`: `setLineWidth(0)`, not `setExclusive(FALSE)`.
9. `NMImageSets::LoadConfig`: `setFocus()`, not `show()`.
10. `NMRadiosView::initRadios`: `setMargin(10)`, not `setSpacing(10)` (inferred from slot order).
11. `NMRadioButton::init` sets only Foreground, not Text as well.
12. `NMDialog::keyPressEvent` synthetic Tab: the vendor uses ascii 1.
- Unverified lead: `RCBButton::drawButton` may have the same wrong-base problem as item 1.

libmadplayer (`2026-12-15/mad/…`):
- D2 DEAD: vendor `tty_filter` `stop:` calls `stop_audio(player, 0)`; upstream passes 1
  (madplay/player.c:2417). Never installed.
- D1 CODEGEN (structural): the vendor wrapper lives in player.c's translation unit (file-static
  state).

libscical / SciCal (`2026-12-15/scical/…`):
- F1 LOGIC `NK2Calculator::ButtonClicked` button 5: the vendor posts a `QPaintEvent` for the
  title-bar strip to `topData()->qwsManager`; ours calls `update()` (nk2calculator.cpp:99).
- F2 LOGIC `NK2ScicalImpl::timerEvent`: the vendor does
  `QApplication::sendEvent(pErrBox, new QCloseEvent)`; ours posts `QCustomEvent(19)`, which also
  reads an uninitialised accept flag.
- F3 LOGIC `~NK2Scical`: the vendor calls `wm_delete_process()`; ours is empty (display buffers
  leak).
- F4 LOGIC `~NK2SimpleCalImpl`: the vendor calls `calcStopMp3(); DestroyMp3();`; ours is empty,
  although its own comment says otherwise.
- F5 low `dealmemoryBtnGrp` MR: the vendor always redisplays, and its loop runs len+1 times.
- F7 low (tentative) `execCalcTwice`: the vendor normalises −0.0.
- Build: the 8-line export delta comes from F1, F2, the out-of-line `NMTagButton::getTag` and the
  implicit `NK2ScicalImpl` dtor. The SciCal app needs `#include <qglist.h>` for `make check`.

rmanager (`2026-12-15/rman/…`), `noah-apps/rmanager/`:
- S1 LOGIC: the moc tables differ from the vendor's.
  - NMFileView toRootDir/textViewActivated/textViewDeactivated are signals in the vendor.
  - NMFileBrowser and NMSearchResult have `showTip`/`hideTip` slots in the vendor, so our
    `SLOT(hideTip())` connects fail at runtime.
  - NMResultView is missing four signals.
- S2 LOGIC: `QObject::tr` instead of the class `tr` (wrong translation context).
- S3 LOGIC: dialogs. The vendor caches one instance per dialog, parented to `parent()`, and shows
  it with `showMaximized()`. Ours creates a new dialog per call (a leak).
- NMFileView LOGIC:
  - cut/copy keep only the first selection and emit `NMSelectionChanged(TRUE)`.
  - paste:
    - self-paste is refused;
    - copying in the same directory adds a "复件_" prefix;
    - the destination given to `mv`/`cp` is the directory;
    - "No" aborts the whole paste;
    - exit code 256 shows the disk-full text;
    - the clipboard is cleared afterwards.
  - del: `rm -rf "P";sync`, no removeItem, endDeleting emitted twice on failure.
  - endCreating: requires `result()==Accepted`; ours creates the folder on cancel.
  - endRenaming: result() check, caption "Rename file".
  - search connects `fileChanged`→`treatFileChanged`, and treatFileChanged loads the clipboard.
  - itemClicked: second tap opens.
  - currentItemChanged: button-enable state machine.
  - selectAll: files only.
  - setDir: setSorting.
  - setNameFilter: calls updateDir.
  - resizeEvent: also subtracts colW(2).
- NMFileBrowser::ButtonClicked LOGIC: actions gated by enable bytes, progress tips,
  `sync;cat /proc/jz/ssfdc` after every button.
- Triage-only leads, not verified in disassembly:
  - NMDirectoryCreate::procOK validation;
  - NMFileItem::rename asks before replacing;
  - NMFileSearch progress messages;
  - `%08d` sort key;
  - possible popen leak (no pclose);
  - NMFileBrowser::init "TRUE"/"FALSE".
- `NMFileTypeIconSet` has a vtable in ours; the vendor class has none.

Qt / opie (`2026-12-15/qt/…`):
- LOGIC `NMQMainWindow::event` (opie-vendor `library/nmqmainwindow.cpp:25`) calls
  `QWidget::event`; the vendor calls `QMainWindow::event`. Re-verified by cmp-callseq during
  consolidation.
- Source-form (behaviour likely equal):
  - QPEDecoration::paint keeps the 2nd QPainter/QPixmap/QImage alive to the end of the function
    and builds the path with `qpeDir()+"…"`;
  - getDesktopBackgroupMode/Pixmap bind const Config overloads;
  - AppLnk::pixmap default-constructs then assigns;
  - AlarmServer has a file-local filename helper.
- libqte same-size callee differences: QVNCServer and newMouseHandler use puts/printf vs qDebug;
  updateSize and popupMenuItemHeight call `QIconSet::pixmap(Size,Mode)`; validateAndSet calls
  maxLength vs maxMark (uninspected).

### Tool defects found (affect earlier claims)

- `cmp-callseq.py` ignores `jr t9` tail calls. At least 7 rmanager functions reported as identical
  actually differ, and libscical's dtor tail calls are invisible.
- `vt.py` (libnm) compares equal-size functions only. It missed libnm findings 3, 5, 7, 8, 9 and
  10.
- The callee-sequence sweeps in notes 05/06 ("ZERO semantic call deltas", "0 hidden real diffs")
  covered size-diff functions only.
- Callee-multiset comparisons can't see which object member is passed (libnmturnon 2b/2c passed the
  round-4 check).
- `compare-symbols.py` silently reports 0 vendor-only symbols for a missing or stripped input.
  `opie-compare.py` writes into `np1501/re/opie/`.
- libsciparser `run-diff.sh` with a relative cases path passes vacuously ("IDENTICAL (0 lines)").
- librecorder `norm-strace.sh` strips return values. qemu-user has no /dev/dsp or /dev/mixer.

### Doc corrections applied (this audit)

Applied to `np1501/notes/` and `np1501/RE-NOTES.md` in the same commit as this log:
- README.md:
  - status table, with an audit column and a pointer here;
  - libqpe 56/2041;
  - qcopReceive is not EXACT;
  - "ZERO semantic call deltas" limited to size-diff functions;
  - stale 27y/27z bin/qpe summary marked superseded (see note 06 27z-add21…add118);
  - git heads;
  - commit-footer constraint.
- 09-re-tooling.md: tool caveats above.
- 10-noah-libs.md: librecorder harness coverage, GOT wording, function counts, audit-table rows,
  open items 2/3, nmdesktopbase vtable wording, 3rdParty librecorder variant.
- 11-libnmturnon.md: GCC 3.3.1 claims corrected (vendor is 4.1.2), gotoPlayCarton demoted, the 3
  UNRESOLVED rows closed, .bss item resolved, stopAll/eventFilter descriptions.
- 12-libnm.md: jump-table address, shape numbers, stale open item, setTitle/parent rows, vt.py
  caveat, NMStyle rows flagged stale.
- 13-libmadplayer.md: commit branch, memcmp import, tty_filter patch, size metric, wrapper TU.
- 14-scical-libs.md: 8-line delta, SciCal `make check`, 83968 vs 275968, stale header,
  run-diff path trap.
- 15-rmanager.md: shape method, export count, helper list, tail-call caveat, QObject +0xc, chPerm,
  newFolder text, tips/images, main, logic-difference summary.

### Not changed (needs a decision): code fixes

The LOGIC findings above are recorded but **not fixed**. Each report gives a suggested fix. Source
comments that the audit found wrong were also left alone:
- `librecorder.c:275` and `:802`
- `nmturnondisplay.h` field comments
- `scical_conv.cpp:27` (0xa00 → 0xa0000)
- `nmfileview.cpp:497`
- `nmfilesearch.h` / `nmfileview.h` offset comments
- `qpedecoration_qws.cpp` "FIRST DRAFT"

They should change together with the code.

### Repo hygiene observed

- np1501 tracked files contain absolute host paths:
  - build logs under `re/reports/`;
  - `notes/02-vendor-firmware.md` and `notes/06-opie.md`;
  - NAS URLs in notes 03 and 07 and in `re/libqte-trim-map.md`.
  
  Left as is (history); new text uses `<workspace>`.
- Untracked build output with no ignore rule:
  - opie-vendor: `bin/qpe`, uic-generated `*base.cpp/.h`, rmanager `*.o`/`*.moc`/binaries/lists;
  - np1501: `scripts/__pycache__`;
  - qt trees: generated headers.
- Untracked np1501 RE dumps (`re/qpe-*-decomp.txt`, `re/ghidra-got-labels.txt`,
  `re/reports/round-bool-ctor-*`): not checked whether the notes reference them.
- qt-2.3.10-mt lacks qt-2.3.10 commit 6aea536 (qt_vendor_reserved bool); the MT artifact predates
  it.
- `opie-vendor/bin/qpe` (untracked) predates launcher commits 92e1be979 and 54282561e.

### Not covered (follow-up audit scope)

- bin/qpe classes (NMQShutDown, NMQPowerOff, BatteryStatus/BatteryMeter, ChargeWidget,
  ServerApplication power cluster, Launcher) vs disassembly.
- libnm:
  - NMStyle round-30 bodies;
  - NMPopupMenu, NMAnimationDialog, NMInputDialog, NMPopupInputDialog, RingConfirmBox;
  - the rest of NMMessageDialog, and NMLabel.
- libscical NK2SimpleCalImpl (dealStdBtnGrp, processMinusSubProgram, execCalc, sound functions),
  NK2LineEdit::keyPressEvent, the pixmap/geometry tables, and a sample of the round-8
  GetButtonImage claims.
- rmanager classes other than NMFileView and NMFileBrowser::ButtonClicked (triage only), and
  generateDir.
- libmadplayer: harness re-run, `get_free_mem`, libmad/libid3tag vs upstream (util.c patch,
  FPM/ASO).
- librecorder: direct-call experiment on wav_thread (prepared, not run); product-VM thread runs.
- libqte-mt callseq sweep; 6aea536 instruction-level check.

---

## 2026-12-15 fix pass (post-audit; code fixes applied)

The "Not changed (needs a decision): code fixes" items above were then acted on. This pass
applies the audit's LOGIC/DEAD findings as source fixes, each verified by a rebuild and
`make check` (NEEDED/exports), plus the difftests/harnesses where they exist. Work is on
opie-vendor branch `noah-libs-work`, commits `a103b970e`..`b4ebbf2fe` (29 commits). The
target remains behaviour equivalence; every fix cites the vendor address from the report.

### Applied (component — commit — what)

- **libqpe** — `a103b970e` — `NMQMainWindow::event` now calls `QMainWindow::event` (was
  `QWidget::event`), the qt-opie 2c.1 LOGIC bug. Verified instruction-identical to the
  vendor (60 bytes, same GOT slot → `_ZN11QMainWindow5eventEP6QEvent`).
- **libqpe (audit §2c source-form items)** — `6dac144eb` — all four items decoded in the
  vendor disassembly first; **two were REAL behaviour diffs, not source-form**:
  (1) `AppLnk::pixmap(int,int)` (was −36 B "parked codegen"): the vendor (0xb7bc8)
  default-constructs `QImage()` then assigns behind an always-true `isNull()` guard, and its
  else branch gates on `size==smallSize` → slot0 scaled smallSize×smallSize, else slot1
  scaled by the **literals 78×63** (bigSize is never read inside the function) — not
  upstream's scale-both-slots. The vendor .data initializers are **smallSize=18/bigSize=63**
  (setSmallIconSize/setBigIconSize stores pin the addresses), not upstream 14/32 — every
  lazily-scaled icon differs on the NP1000. After the rewrite: 1316 B = vendor exact,
  callee multiset identical, ordered 39-call sequence identical. (2) The AlarmServer save
  path: the vendor's `saveState` + `initialize` call a **file-local helper** (0xdbef8, 752 B)
  = a copy of `Global::applicationFileName` rooted at `$HOME/Settings/` instead of
  `$HOME/Applications/`; the exported applicationFileName (0x40780) still uses
  /Applications/ and is NOT called from that TU — we called the exported one, so alarms
  would persist to the wrong directory (and miss vendor-firmware save files). Added the
  static `settingsFileName()` helper; `initialize` 932 B = vendor exact, profile identical
  (the helper call even uses the same lw-t9+addiu+jalr local-call mechanism), helper
  multiset identical, saveState window identical. (3) `getDesktopBackgroupMode/Pixmap`:
  dropped the explicit `-1`/`FALSE` defaults so the 1-arg calls bind the CONST
  readNumEntry/readBoolEntry overloads the vendor binds (the setFileTypeToApp class; thin
  wrappers, behavior identical); `getDesktopMode` keeps the 2-arg non-const form — the
  vendor's two functions are NOT symmetric. Per-function callee check now matches exactly.
  (4) `QPEDecoration::paint`: npbg/npbgpm/npp moved to FUNCTION scope (the vendor's
  ~QPainter/~QPixmap/~QImage run at function end after ~QRegion before ~QPalette,
  0x8226c-0x8229c; drawPixmap before them), the path built with the const-char* operator+
  overload (qpeDir → copy → fromLatin1 → +=; concat temp destroyed after the QImage ctor),
  stale FIRST DRAFT comment replaced. Sequence now matches line-for-line through the whole
  destructor cluster; +48 B → +32 B residual = codegen (our else-branch cold block reloads
  brush/operator= t9s where the vendor tail-jumps the shared sequence — behaviour
  identical). Rebuild: v-only 0 / l-only 1 (pre-existing qembed quirk) / size-diff 48 (was
  56) / same 1851; NEEDED identical; no new exports.
- **libqte** — `32f01b3` (qt-2.3.10) — the five audit §2b same-size callee differences.
  `QVNCServer::readClient` qDebug→puts ("Read client init message"; vendor puts at 0x16f8cc);
  `QVNCServer::setPixelFormat` qDebug×2→printf×2 with explicit `\n` (vendor strings
  0x4cf464/0x4cf490); `QWSServer::newMouseHandler` the five star markers qDebug→puts (vendor
  0x4d3000..0x4d30ac; the "Mouse type %s unsupported" qDebug is kept, vendor keeps it too);
  `QPopupMenu::updateSize` + `QWindowsStyle::popupMenuItemHeight` `pixmap()`→
  `pixmap(QIconSet::Small, QIconSet::Normal)` (vendor passes Size=1, Mode=0; a0=sret,
  0x38a144 / 0x3cc184). Rebuilt `libqte.so.2.3.10` (6,342,127 B, +12 B over the vendor's
  6,342,115): **NEEDED identical to the vendor, export count 12370 = vendor**, and all five
  functions now match the vendor's size AND callee profile (readClient puts×1+qDebug×3;
  setPixelFormat printf×2; newMouseHandler puts×5+qDebug×1; updateSize and popupMenuItemHeight
  each pixmap(Size,Mode)×2, was pixmap()×2). **The screen backends were never missing** — a
  false alarm chased during this pass: `qgfxraster_qws.cpp` `#include`s the
  qgfxlinuxfb/qgfxvfb/qgfxvnc/qgfxtransformed `.cpp` files (lines 5865-5905, under the
  `QT_NO_QWS_*` guards), so they compile into `qgfxraster_qws.o` as ONE translation unit and
  see its static `optype`/`lastop`/`SWCursorData` directly (linuxfb's `static dummy_optype`
  is shared with vnc via include order). Compiling `qgfxvnc_qws.cpp` *standalone* fails, but
  that is not how it is built; adding the backends to `OBJECTS_kernel` produced a
  duplicate-definition link error, which is what exposed the mistake. All backend changes were
  reverted; the rebuilt .so has every backend (qt_get_screen_vnc/linuxfb/qvfb, QVNCScreen 44 /
  QLinuxFbScreen 49 / QVFbScreen 44 symbols — vendor-matching counts).
- **libqte (validateAndSet)** — `34f37c5` (qt-2.3.10) — the audit §2b `QLineEdit::
  validateAndSet` lead is a REAL logic diff, not codegen: the vendor rejects over-length
  input (`if (maxLength() < newText.length()) return FALSE` before forceIMEnd; 0x32f210
  sltu's maxLength against newText.d->len@+12), our reconstruction truncated it. Added the
  guard; rebuilt + verified the guard is structurally identical to the vendor (sltu v0,v0,a0
  where a0 = newText.d->len@+12; beqz -> forceIMEnd; else return FALSE) and that
  validateAndSet's callee profile now matches on every count (maxLength 2 was 1, minMark 7,
  maxMark 6 was 7, repaintArea 1 was 2 — the early return collapsed the extra tail
  duplication). 2128 B (vendor 2120). `QGfxRaster<24,0>::fillRect` resolved with NO fix: the
  audit's "extra inClip" was wrong (both have inClip×2); the real diff (QColor::alloc×3 vs
  ×1) is an idempotent truecolor RGB→pixel conversion (codegen).
- **libscical** — `63e98ec54` — F1 (ButtonClicked(5) posts the title-bar `QPaintEvent` to
  `topData()->qwsManager`, rect decoded as `QRect(0,-24,width(),24)`), F2 (timerEvent
  `QApplication::sendEvent(pErrBox, new QCloseEvent)`), F3 (`~NK2Scical` calls
  `wm_delete_process()`), F4 (`~NK2SimpleCalImpl` calls `calcStopMp3(); DestroyMp3();`),
  F7 (`execCalcTwice` normalises -0.0). Plus the export-delta causes: `NMTagButton::getTag`
  made out-of-line, the `NK2ScicalImpl` user dtor removed (vendor's is implicit). **The
  "known 8-line export delta" is now EMPTY** (`make check`: exports identical) — the audit's
  prediction confirmed. F5 (dealmemoryBtnGrp) kept as the safer form, documented. difftest
  re-run green (18 cases × 500 trials).
- **SciCal app** — `60ce82ef3` — `#include <qglist.h>` + `-I$(QTDIR)/include`; `make check`
  imports now identical (was 8 short).
- **libnmturnon** — `8be8548cf` — 2b (`gotoPlayCarton` tests `lnk.isValid()`), 2c (formats
  `lnk.exec()`), 2d (`"gbk"` + one-expression `toUnicode`), 2e (inline operator+ forms),
  2f (showCarton operator+ forms), 2a (moc as separate TUs). **gotoPlayCarton now 3124 bytes
  = vendor, showCarton 1056 = vendor, .bss 0x40 = vendor.** Header field comments corrected.
- **libnm** — `8fb3205d6` — findings 1-12 (focus events → `QPushButton::`, `NMLineEdit::text`
  null, `NMSlider` release/alignment, `NMPopupDialog` setTitle/flags/bg-mode, `NMImageSets`
  setLineWidth/setFocus, `NMRadiosView` setMargin, `NMRadioButton` Foreground-only, `NMDialog`
  Tab ascii 1) **plus the RCBButton::drawButton lead, now verified** (vendor calls
  `QPushButton::drawButton`, 0x2befc). Each cross-checked against the vendor vtable slot /
  disassembly. Cosmetic items (names.clear, m_radios.clear, pix roles) left as-is.
- **libnm (fix pass round 7)** — `b4ebbf2fe` + verification — the audit's libnm remainder is
  addressed. Code changes: the cosmetic cleanups (`b4ebbf2fe`: names.clear, m_radios.clear, the
  bodyRect comment). Everything else verified by disassembly with ZERO deltas (no QWS, so no
  runtime): the four small unread items (NMDialog::bodyRect — redundant else-store; NMLineEdit::
  setComment — profile 8/8; NMPushButton::drawButton — dead QColor() null-init; NMTapButton::
  drawButton — same bits 3-4, same magic division); NMLabel (0 size-differing functions); and
  the WHOLE NMStyle round-30 body list: drawPopupPanelMask(QRegion&) (all 20 bands present —
  the 19-vs-20 `operator-=` site count is a tail-merge of shadow band 14 with else band 6; the
  merged pair's x1 constants are exactly right-3 / right-2, 800(sp)-4 vs 784(sp)=800(sp)-3),
  drawPopupPanelMask(QPainter*) (callee profiles 1:1), drawPushButtonMask (the init loop is the
  documented deviation), drawExclusiveIndicator (the three point tables match the vendor's
  .rodata byte-for-byte @0x3ec80/0x3ec20/0x3ebe0), drawComboButton, drawTabMask, tabbarMetrics
  — all codegen-only deltas (mainly our out-of-line `QRect(QPoint,QPoint)` and
  `QColorGroup::color()` calls vs the vendor's inline forms). `make check`: NEEDED identical,
  exports identical.
- **librecorder** — `23e78585c` — D1 (`open_dsp` compares `st_ino`, verified 0x47c0/0x4804),
  D2 (no `close(fd)` on the DSP_SPEED error path, matching the vendor leak), D7 (global
  initialisers g_rate=16000 / g_seek_factor=1.0f / g_play_fd in .bss), D8 (wav_thread header
  buffer 44→1024, removes an out-of-bounds read). D3/D4/D5/D6 kept as documented deviations
  (uninitialised-read UB / dead paths). Harness re-run: all 8 scenarios stdout-identical.
- **libmadplayer** — `3f64cc677` — D2 (dead `tty_filter` `stop:` calls `stop_audio(player,0)`).
  D1 (wrapper-in-player.c TU) documented in mp3wrap.h as a kept codegen-only deviation (the
  restructure is large and semantics-identical).
- **tests/docs** — `14d0a75dd` — the libsciparser `run-diff.sh` vacuous-pass trap (relative
  cases path → absolute + empty-check), and the stale difftest.c/Makefile/scical_conv.cpp
  comments.
- **rmanager** — `cf3d4ce5a` (S2: `QObject::tr` → class `tr()` in the three Q_OBJECT classes),
  `ad02a48b5` (NMFileView resizeEvent -columnWidth(2), setNameFilter +updateDir,
  setShowHidden/Symlinks store-only, selectAll files-only, chPerm updateDir-on-Yes + the
  wrong "vendor changes the mode bits" comment corrected) and `f559ec93c` (entrySearchDir
  calls generateDir not setDir; keyReleaseEvent opens a dir / an already-selected file and
  only selects an unselected file instead of always launching it).
- **rmanager (NMFileView subsystem)** — `a819f3010` — the full decode of the vendor's
  selection/clipboard state machine and dialog wiring, from disassembly:
  S1 NMFileView slot/signal tables rebuilt to the vendor's staticMetaObject order (22+7,
  moc-verified); viewAsText/showFileMenu/cancelMenuTimer/copyFile deleted (not vendor
  members); toRootDir/textViewActivated/textViewDeactivated → pure signals (emitters
  0x43d780/0x43e734/0x43d700, never connected); new members: enable bytes +0xc4..+0xca,
  m_clipPath, m_pasteMode, m_selState, m_pLastClicked, m_savedSelected, cached
  m_pMkdir/m_pSearch. currentItemChanged (0x40f0ec): the 0/1/2/3 state machine with the
  "/mnt never saved" quirk and the signature-string qDebug. cut/copy (0x412920/0x41155c):
  mode-first, m_flist COW-clear, FIRST-selected-only clipboard + immediate NMSelectionChanged
  (TRUE). paste (0x424184): full rewrite — self-paste rc=-1, double case-sensitive
  findRev, cut same-dir always-true `name==name` re-check (dead else), GBK replace-confirm
  (是/否, 否 aborts without the rc check), `/bin/mv -f "C" "D"` / `/bin/cp -fpR "C" "D"`
  (name unchanged) or `"dirSlash+name"` (复件_ prefix loop), finish block (sync, clip null,
  enPaste=0, mode=0, updateDir, endPasting, emit TRUE) + rc dispatch (0/256/else).
  del (0x413e2c): local list, `/bin/rm -rf "P";sync`, endDeleting TWICE on failure.
  rename (0x412ba0): pixmap(0) discard, savedSelected, local list with the count==1 gate
  (multi-selection: silent return), cached NMFileRename(parent()), setText(item->text(0)),
  showMaximized (vtable 44 verified vs libqte _ZTV7QWidget). endRenaming (0x41e218):
  result!=Accepted → setSelected restore (vtable 149), caption "Rename file", no updateDir.
  newFolder/endCreating/search: cached dialogs (parent()), one-time connects,
  setCurrentDir/setSearchDir every call, showMaximized; endCreating = POSIX
  mkdir("%1/%2",0777) + /bin/sync, failure caption = folder name; search keeps the vendor's
  odd connect spacing (qt_rmWS fallback). itemClicked (0x423ca4): second-tap-to-open,
  ".."//mnt/UsrDisk//mnt/mmc navigate immediately without recording, no qDebug (itemDblClicked
  too). treatFileChanged: m_pasteMode/m_clipPath + updateDir. NMFileBrowser::toRootDir →
  signal (0x43d6c0). NMFileItem::rename (0x41d7b4): isEmpty (len==0) not isNull; the
  return-value quirks reproduced (forbidden chars / leading dot / ::rename(2) failure all
  return NON-ZERO — "Rename failed!" fires only for the empty name). Build green;
  make check NEEDED-identical (the copyFile export is gone, matching the vendor).
- **rmanager (NMFileBrowser toolbar)** — `be4515b70` — `ButtonClicked` (0x41ce80) decoded:
  enable-byte gating per button, delete confirm (删除/确定删除?/是/否) + tip 删除中...\n请稍候..
  + `singleShot(0, fileView, SLOT(del()))`, paste tip 粘贴中... + `singleShot(paste())`, and
  `system("sync;cat /proc/jz/ssfdc")` after EVERY button including out-of-range/disabled.
  `GetButtonImageSrc` (0x410dfc) X.png/X_clk.png/X_gry.png table with the vendor's
  `clk = (state&1)&&((state>>1)&1)` rule and bare-dir for out-of-range; `GetButtonIntervalWidth`
  (0x40e320) returns 2; `GetButtonTip` (0x40fa4c) strings verbatim incl. the "paster"/"creat"
  typos. Also `showTip`/`hideTip` (0x40e338/0x40e398) confirmed to match ours (hideTip is a
  tail call to `QLabel::hide`).
- **rmanager (S1 moc tables, remaining classes)** — `24eed637f` — NMResultView 14 slots
  (8 public + 6 protected incl. addToDocuments/run) + 7 signals; NMSearchResult 17 slots + 3
  signals (fixes the runtime-failing `SLOT(hideTip())` connects); NMFileSearch 2 slots
  (showResult public, setSearchDir slot) + 3 signals; NMFileBrowser 10 slots + 2 signals.
  Extracted from the vendor staticMetaObjects (counts, strings, access arrays) and diffed
  against the generated .moc — all five classes now match name/order/access.
- **rmanager (NMFileBrowser::init config defaults)** — `003d2ea88` — verified against vendor
  0x41a044: Symlinks default "TRUE" (was "FALSE"), KeepOpen "TRUE" (was "FALSE");
  Hidden/Thumbnails "FALSE" unchanged. main's show path confirmed to already match.
- **rmanager (fix pass round 3)** — `2600e78a8` — NMDirectoryCreate::procOK empty test is
  `text().isNull() || text().isEmpty()` (0x4299d0); NMFileSearch::showResult clears the stale
  result list on re-search via `m_pResult->m_pView->clear()` (0x42bf40, vtable 139) with
  m_pView made public (vendor reads +0xd8 directly, no accessor symbol); NMResultView::setDir/
  lastDir no longer emit dirChanged (0x42fb80/0x42f2b4 never emit and never write +0xc8; the
  m_currentDir assignments are kept as documented deviations); NMFileView::generateDir
  (0x416e64) — setFilter polarity fixed (m_showHidden → 0x107 else 3, 0x417044/0x41777c; the
  old code set both unconditionally), enable bytes (at /mnt m_enPaste/m_enNewFolder = 0,
  0x417994/0x417ba0 + delay slots; elsewhere m_enPaste = (m_pasteMode != 0) normalised to a
  literal 1 by the delay-slot `li v0,1` and m_enNewFolder = 1, 0x417118-0x417134), the mmc
  entry check now uses the QString& overload of Np1000_getSdSize and prints the vendor's
  true/false markers (0x4172a0/0x4172c8/0x417898), and the tail selection is the vendor's
  unconditional `setCurrentItem(firstChild())` / `setSelected(firstChild(), TRUE)`
  (0x417460/0x417488). clear() confirmed present in the vendor via vtable slot 139 (0x4170ec)
  — the earlier import-based "vendor has no clear()" reading was wrong. Also verified (no fix
  needed): NMSearchResult::showTip/hideTip (0x42ca90/0x42caf0) are byte-identical to the
  NMFileBrowser pair modulo m_pTip at +0x104, and ours match; the TRIAGE leads
  NMSearchResult::ButtonClicked, the showResult messages and privateLaunch's pclose (guarded
  by `fp != 0` at all four sites — no leak) all match the vendor already. Build green;
  make check NEEDED-identical.
- **rmanager (fix pass round 4)** — `ea939b0f5` — the QValueList semantics and the two big
  remaining menu/permission functions:
  NMFileView::lastDir (0x417cfc) uses QValueList's VALUE overload — `remove( last() )`, which
  deletes EVERY node equal to the last entry (eq loop + the dead ASSERT "it.node != node",
  qvaluelist.h:226, at 0x418088/0x4181f4) — not one node via `fromLast()`; duplicate history
  entries make this observable. (QStringList IS QValueList<QString> in Qt 2.3.10,
  qstringlist.h:45, so the member type already matched the vendor.) NMFileView::setDir loses
  our redundant `setCurrentItem(firstChild())` (the vendor's setDir imports no firstChild —
  generateDir selects it since round 3). NMResultView::setDir/lastDir (0x42fb80/0x42f2b4) are
  now exact: setDir appends m_currentDir and returns — the vendor never writes +0xc8 (the
  append value comes from 200(s8) at 0x42fe40; the function ends at 0x42fe9c) — and lastDir
  value-removes the last entry with no navigation; our m_currentDir writes are gone.
  **NMResultView::showFileMenu (0x42dfe0, 4112 B) fully decoded**: no current item → NO menu at
  all (0x42e028 → epilogue); files get Add to Documents + separator + (Open in `<app>` with the
  AppLnk pixmap and a tr()-ed runtime label, else Run with `loadPixmap(text(0))` when
  isExecutable) + UNCONDITIONAL View as text (`"txt"` at 0x444b10 is a PIXMAP name, not an
  extension test) + separator; both kinds get the common tail Rename / Cut["cut"] /
  Copy["copy"] / Paste["paste"] / Change Permissions / Delete["close"] / separator / Select all
  / Deselect all, then popup(QCursor::pos()) — 7 icon + 5 text items + 3 separators + 12 tr =
  the exact vendor counts. rename/paste/selectAll/deselectAll are not slots on the class, so
  their connects fail at run time in the vendor too (SLOT(a) = "1a..." in this Qt,
  qobjectdefs.h:106 — the vendor's literal "1rename()" strings are just the macro's output).
  NMResultItem gains the isExecutable() inline mirroring NMFileItem. NMResultView::chPerm
  (0x431a88): the vendor builds a list of the selected items' filePaths (sibling walk testing
  the `selected` bitfield bit at +16, 0x431b70-0x431b94) but NEVER reads it, ignores the
  warning answer and never chmods — our confirmation-only form is behaviour-identical and the
  old "changes the mode bits" comment was wrong. NMFileItem::key/NMResultItem::key (0x4117dc/
  0x430944, both 4420 B) verified behaviour-equivalent — the vendor's 3rd sprintf/4th lower are
  the special/updir sub-branch duplication; no change. NMFileSearch::search (0x42a600): the
  audit's memset/strcat/gbk lead is a DEAD 102400-byte stack accumulation buffer (dynamic frame
  `subu sp,sp,0x111e0` at 0x42a640, memset 0x42abd0, strcat 0x42acd8, never read) plus a
  per-line codecForName (cached); skip set/order, m_found@+0xfc, m_pResult@+0xe0, the per-line
  memset and the unchecked popen all match — comments only. Build green; NEEDED-identical.
- **rmanager (fix pass round 5)** — `8eaefbaad` — generateDir FULLY decoded, closing its last
  two open questions, both by delay-slot re-tracing: (1) the vendor's `entryInfoList` call at
  0x4170bc is `(-1, -1)`, not `(1, -1)` — the `li a1,-1` at 0x4170c0 is the CALL's own delay
  slot (executes before the callee body) while the `li a1,1` at 0x4170a8 belonged to
  `setMatchAllDirs(TRUE)` — so our no-argument call was already exact and the "vendor libqte
  differs" theory was a misread (comment corrected, no code change). (2) The /mnt entry
  filtering (0x417150-0x417894): at /mnt ONLY "mmc" (with the QString& getSdSize check +
  true/false puts markers) and "UsrDisk" (compare @0x4177d4, string @0x443e9c) are listed —
  every other entry, INCLUDING "." and "..", is skipped (0x417874 beqz → generic path for the
  two matches, else 0x41787c = iterator++); the matches then fall through the generic checks
  (mmc: 0x417330 → 0x417360). Our loop listed every /mnt entry, which added a self-navigating
  ".." item (setDir("/mnt/..") canonicalises back to /mnt); fixed. The generic path itself
  (eq(name,".") skip @0x4173d8, showSymlinks byte @0xf2, isSymLink skip @0x417404, NMFileItem
  @0x41740c) matched ours already. Build green; NEEDED-identical.

- **libscical (fix pass round 2)** — `b9ef76762` — the audit's unchecked NK2SimpleCalImpl
  candidates, decoded from libscical.so. **Fixed**: dealStdBtnGrp's '=' case (0x55660 — the
  iCalState==1 test comes FIRST; state 1 always takes execCalcTwice, routing through the
  input path (dOpd = input) when iDigitFlagState==0; other states store dOpd and apply
  execCalc only for states 0/2 — the old iDigitFlagState-first order deviated);
  dealDigitBtnGrp (0x53c50 — the state!=0 branch normalises the display to "0" when it holds
  ANYTHING ELSE — operator!=(const char*, QString), literal on the left — which makes the
  first digit after an operator REPLACE instead of append; the old inverted condition was a
  no-op; the reset block clears the display to "" not "0"; the entry-time text() read is
  dead); simplecaDigitDelKeyProcess (0x535a0 — verified equivalent for all reachable ids:
  the ascii/keys rodata tables are identical for 0..11 and the swapped k/a fills are
  unobservable; reproduced as found: the QKeyEvent is heap-allocated and NEVER deleted —
  sendEvent is qApp->notify and does not take ownership, so the vendor leaks one event per
  keypress); callKuPlayMp3File (0x52318 — the QFileInfo is built from QString(path.latin1()),
  a latin1 round-trip, identical for the ASCII paths that occur; PlayMp3File args matched);
  playSoundOneByOne (0x54ad8 — NO early iMp3Stop check in the vendor; it starts with the base
  string and with iMp3Stop==1 the do-while still plays once when idle — the old early return
  deviated). **Verified identical, no change**: playResultSound (0x54e24 — the audit's
  "strcpy vs IsMp3OnIdle" note was a profile gap, both present; snd mapping/hasE→28/do-while
  match), execCalc (0x5294c — the 5x getInput loads are per-case call sites, one executed per
  invocation), dealmemoryBtnGrp (0x5485c — **[corrected 2026-12-18: 0x5485c is NK2SimpleCalImpl's
  copy; audit F5 is about NK2ScicalImpl at 0x466f4, which does differ and stays a documented
  deviation (nk2scicalimpl.cpp:349-356)]** the F5 "safer form" IS the vendor form: both id
  branches test iErrState!=0 → playSound+return; printf format matches), playSound (0x524d0 —
  the 29-entry kSoundFiles table copied per call, last entry peeled; iSpeakerOn@+0xc8, idx
  gate, idx==22 skip, !idle calcStopMp3 all match). ProcessminusSubProgram confirmed
  identical too (the audit's "no CalcNeg/getCalcGetLastError/number" note was wrong — the
  annotator missed the direct GOT ref for CalcNeg; our body matches instruction-structure).
  Build green; NEEDED+exports identical; difftest re-run green (2000 trials/case).
- **libscical (fix pass round 2b)** — `ec5325707` — the three remaining small NK2 items:
  **FIXED NK2Scical::anglePopupMenu** (vendor 0x197ec, 872 B): the vendor reads iMode
  (+0x178) right after setDegreePopMenuItemno() and returns when non-zero (0x19824/0x1982c) —
  the angle menu exists only in decimal mode — and the tail goes popup → exec with **no
  setFocus()** (our vtable slot 136 call was the audit's "one extra virtual call"; the
  setCheckable slot 111 / setActiveItem slot 112 calls match both sides). After the fix our
  function is 872 B = the vendor's size. **VERIFIED, no change — NK2LineEdit::keyPressEvent**
  (0x474a4, 4660 B): the audit's "no QLineEdit::keyPressEvent call site visible (may be a tail
  call)" was a tooling gap — the vendor calls it twice (0x47acc, 0x47c38) via GOT slot → stub
  → UND import, and QWidget::keyPressEvent twice (0x478ec Return/Enter, 0x47930
  mouseInputFlag==0) via the zero-valued slot — the SAME no-stub import pattern as our binary
  (both slots zero in both files); our two+two call sites match. **VERIFIED, no change —
  NK2ScicalImpl::popErrorInformation** (0x455f4, 1864 B): the extra tr() is a SECOND
  tr(kErrSymbol) (vendor cases -5/-4 each call tr separately; ours merges — pure, unobservable);
  all 11 GBK strings match; the vendor's setCaption(tr("提示")) IS present — as a VTABLE call
  (invisible to GOT-slot profiling) — matching ours; ctor args/setButtonText/setText/startTimer/
  exec/delete all match. Build green; NEEDED+exports identical.
- **libscical (fix pass round 2c)** — `e8c4e2656`, `f7db87701` — the pixmap/geometry tables
  and MySelfNewLine:
  **VERIFIED, no change — the 4×44 pixmap tables** (`e8c4e2656`): all four
  setXxxButtonPicDisplay functions (vendor 0x37f40/0x2e608/0x241d8/0x1abb4, 38436 B each —
  the vendor inlines qpeDir()+literal+QPixmap+set per button) emit 44 normals then 44
  clicked literals; ALL 4×88 strings match our tables byte-for-byte, **including the
  pic_oct +0x118 clicked = "pic_f_bs.png" oddity — that one is genuinely in the vendor**
  (its oct clicked #20 literal is pic_f_bs.png) and is kept. The three-loop shape (44×
  setPixmapData, 44× update, 44× setClkPixmapData) matches applyPicTable; QPixmap(QString,
  0, Auto) args match. **VERIFIED, no change — createAllPushButton** (vendor 0x41858,
  12636 B): every GEOM tuple matches the sciBtns table (44 buttons; '=' is 30×51); the 5
  mode labels (4,1/15/29/43/57,30,13 + icon + QSizePolicy(Fixed,Fixed)=0; hyp/mem hidden via
  the VIRTUAL QWidget::hide, vtable slot 160) and the whole display setup match call-for-call
  (setGeometry(42,4,268,62), setFocus vtable136, setFrameStyle(0) vtable400, setMaxLength
  (1024), setWordWrap(1), setWrapPolicy(1), QFont("Helvetica",18,75,FALSE), setEdited(FALSE),
  setMaxLineLength(35) vtable548, setWordWrap(1), setReadOnly(TRUE) vtable568 — the
  setReadOnly/setMaxLineLength "missing" from the GOT profile are virtual calls); iMode=0 IS
  at the vendor entry (0x418a0 sw zero,376(a0)); the two tr() calls are exactly the two GBK
  labels (\\xa1\\xcc = √ U+221A, "2\\xa1\\cc" = 2√ — comment fixed); iCalTm=0 is a store through
  the libsciparser global import. **RUNTIME-VERIFIED — MySelfNewLineClass** (`f7db87701`):
  new tests/msnl_test.c (`make -C tests run-msnl`) dlopens the vendor and our libscical.so
  and runs the wrap ctor over 36 strings × 8 widths + the uchar* ctor — **289 cases, 0
  mismatches**; decoded spot-checks: "abcdef"/w=3 → "abc def", "supercalifragilistic"/w=5 →
  "super calif ragil istic". The 860-vs-880 char*-ctor size delta is codegen only (callee
  profile 8/8 identical). The dlopen harness needed two environment quirks, both documented
  in the Makefile rule: g++ link (vendor libqte needs __cxa_guard_acquire) and an
  LD_PRELOAD of the device libfreetype (vendor libqte calls FT_* without a DT_NEEDED);
  qemu-mipsel stores the QChars byte-swapped — common-mode (both sides call the same
  libqte), so the len+buffer comparison stays apples-to-apples. Build green; NEEDED+exports
  identical.
- **libscical (fix pass round 2d)** — `a6e81b735` — drawButtonPixmap, NK2MultiLineEdit and
  the moc metadata strings; the metadata item hid a REAL runtime bug:
  **VERIFIED, no change — NMTagButton::drawButtonPixmap** (vendor 0x488dc, 364 B vs our
  348 B): the vendor's three drawPixmap setup blocks (tag==0; tag==1 with null clk; tag==1
  with clk) vs our two (the compiler merges the tag==1 blocks through one -1 block) are
  behaviour-identical — the vendor's `lw data->w` + `bnez` at 0x489b4/0x489b8 feeds ONLY the
  branch; its delay slot `li v0,-1` (0x489bc) always executes, so BOTH vendor sub-paths draw
  (1,1,pm,0,0,-1,-1) exactly like ours. The isNull guard is the vendor-patched inline
  (!data || data->w == 0, qpixmap.h:234) — same two-level check both sides; begin() gets
  this+0x24 (QPaintDevice subobject) on both sides. **VERIFIED, no change —
  NK2MultiLineEdit::keyPressEvent** (vendor 0x470f4, 944 B vs our 872 B — codegen: the
  vendor's ten-way digit beq chain vs our (key-48)<10 range check): call-for-call identical
  — setReadOnly (vtable 568, 0); key as ushort @16 (lhu); Return/Enter (0x1004/0x1005) ->
  signal + setReadOnly(568,1) + return; digits -> compare("0")==0 -> backspace (vtable 612);
  Up/Down/Prior/Next (0x1013/0x1015/0x1016/0x1017) -> base; Backspace (0x1003) ->
  txt.length() (QStringData len @+12, slti 2) < 2 -> setText("0", vtable 564) +
  setReadOnly + return (no base call); '.' -> find(".",0,TRUE) != -1 -> setReadOnly + return;
  every other key -> setReadOnly + return (0x471e4 bne -> 0x47358, also no base call); tail
  base + setReadOnly(568,1). All three vtable slots match ours (568/564/612).
  **FIXED — the Q_OBJECT meta-object tables** (5 headers): decoding the vendor's
  staticMetaObject functions (string-base GOT refs incl. tail-merged bare forms,
  new_metadata counts, access-array stores) showed **NK2SimpleCalImpl's six connects failed
  at runtime in our build**: the vendor declares TEN slots there (dealDigitBtnGrp/
  dealmemoryBtnGrp/dealCommandBtnGrp/dealStdBtnGrp/dealFuncBtnGrp/saveCalcSpeakerSet/
  setSoundEnable/calcStopMp3/simplecalImplInit/keyPressEvent — all Public, access array
  uniformly 2; vendor 0x585f4, 1048 B vs our 396 B), our header had only
  simplecalImplInit(). QObject::connect resolves the SLOT against the RECEIVER's meta chain
  at connect time (qobject.cpp: rmeta->slot(member,TRUE); if (!rm) return FALSE) — with the
  slots missing, the grp1..grp5 clicked(int) connects and the calcSpeakerChange ->
  saveCalcSpeakerSet connect all failed and the simple-calculator buttons did nothing. The
  declarations moved into public slots in the vendor's order (keyPressEvent protected ->
  public slots; widening an override is compile-time only). Also fixed: NK2Scical
  (jinzhiPopupMenu/anglePopupMenu were plain methods, the vendor has them as slots — 12
  total; slot+signal order fixed; 1176 -> 1320 B = vendor), NK2Calculator (ToSimpleCal/
  ToSciCal were protected methods, the vendor has them as slots — 4 total; 384 -> 520 B =
  vendor), NK2SimpleCal (slot/signal order only), NK2ScicalImpl (slot order only).
  After the rebuild ALL EIGHT classes' staticMetaObject functions match the vendor in size,
  name set AND order (520/260/392/1320/1048/664/1048/176 B). The 35 connect literals are
  identical between the binaries and every SLOT name is now in its receiver chain. No data
  members move. Build green; NEEDED+exports identical; difftest green; msnl_test 289/0.
- **libscical (fix pass round 2e)** — `13a36dec8` — the last two items, both verified with
  zero deltas (comment-only): **NK2SimpleCal::createAllPushButton** (vendor 0x4a9a0, 28044 B
  vs our 2240 B — the vendor inlines qpeDir()+literal+QPixmap+set per button, 54 path builds;
  we hoist the dir): creation order, all 27 geometries, store offsets (+0xd8+4*i), the plain
  NMTagButton for the first created button (btn[2], 0x4a9e0) vs 26 label ctors, the single
  tr() (btn[22]) and the two pixmap loops all match; the 54 picture literals match our
  dir+name[+"s"]+".png" byte-for-byte. **NK2Calculator::GetButtonImage** (vendor 0x10730,
  8900 B vs our 1008 B — 14 inlined path blocks vs one): the round-8 claims re-verified in
  full — dispatch 5/6/4 else empty; the entry `srl v0,s1,0x1` (0x1077c) is the DELAY SLOT of
  `bnez v0,107c0` feeding `andi a3,v0,0x1` — the pressed alt marker IS (state>>1)&1 (unpressed
  a3=0); button 5 bSciMode->jinzhi / speaker check (pSimplePage+0xc8==1); button 6 !bSciMode->
  empty else to_simplecal; button 4 the iCalSort import read (lw &iCalSort GOT -30688 @0x11184,
  beq 1 -> 0x1216c: alt ? degree_btn2 : degree_btn; != 1 -> pic_degree_btn_.png for both alts,
  refs 0x11274/0x11db4); all 13 name + 14 dir literals match. With this the WHOLE libscical
  audit list is addressed. Build green; NEEDED+exports identical.
- **rmanager (fix pass round 6)** — `7c57b1d67`, `62dacd717`, `cddf808ba`, `724599c92` —
  the WHOLE rmanager remainder is now addressed:
  **FIXED NMResultView::del** (`7c57b1d67`; vendor 0x439130, 3412 B): the failure path emits
  endDeleting BEFORE the warning (0x4398c4) and falls into endDeleting AGAIN after it
  (0x439a44); the loop-end check (0x4396bc) jumps to the same second site, so the success path
  emits it once — the old "assumed emitted on success" note is now verified, and the single-
  emit failure flow matched. The rm command has NO ";sync" (that is NMFileView::del, a
  different function); removeItem(selectedItem()) per success matches (vtable slot 552 =
  QListView::removeItem — virtual, and OUR compiled code uses the same slot).
  **FIXED NMFileBrowser updateStateLabel/movingPath/eventFilter + the SIGRTMIN+1 handler**
  (`62dacd717`): updateStateLabel (0x40e5c8) — false does NOTHING; true posts the title-bar
  QPaintEvent to topData()->qwsManager (QRect(0,-24,width(),24), erase=FALSE — same recipe as
  libscical F1; crect at +0x4c after fpos +0x44; the vendor computes width() as
  crect.p2.x-crect.p1.x directly). movingPath (0x40e3b8) — moveText(-2) (not -1) AND
  m_timer->changeInterval(200). eventFilter (0x419d04) — KeyPress only: Escape -> cd()=="/mnt"
  ? close() (VIRTUAL QWidget::close(bool) FALSE, vtable 204) : fileView->generateDir(cd()+
  "/.."); Backspace -> ButtonClicked(5) (the delete button, vtable 424); every path ends in
  QObject::eventFilter (returns FALSE — event NOT consumed). NMFileView::generateDir had to
  become PUBLIC (the vendor calls it from NMFileBrowser — impossible with protected); it is
  NOT a slot (the vendor's 22-name table has no generateDir string). The SIGRTMIN+1 handler is
  a REAL function at 0x419468 — { if (fileView) fileView->updateDir(); } — installed with
  SA_SIGINFO + empty mask; the old "sa_handler not set / SIG_IGN" note missed the DELAY-SLOT
  stores (handler address via the sigemptyset delay slot, SA_SIGINFO=8 via the sigrtmin delay
  slot; glibc struct: sa_flags@0, handler@4, mask@8).
  **FIXED NMFileBrowser::updateDirMenu** (`724599c92`; vendor 0x40fe94, 2520 B; ours was a
  180-B setText stub, now 2300 B): GBK round-trip of fileView->m_currentDir (codecForName
  ("gbk",0) + local8Bit + toUnicode); "/mnt" -> tr("My Disks")/icon LOCAL; startsWith
  "/mnt/mmc" -> tr("storage:")+mid(8)/icon SD_CARD; startsWith "/mnt/UsrDisk" ->
  tr("local:")+mid(12)/icon LOCAL; else text stays; contains('/',TRUE) (a COUNT —
  qstring.cpp:13062; the vendor skips on count<=0 via blez) -> icon FOLDER;
  NMFileTypeIconSet::Instance()->icon(name) -> m_pIcon->setPixmap (VIRTUAL, vtable 456);
  m_pPathShift->setText; QFontMetrics(m_pPathShift->font()).width(text,-1) < 291 ->
  m_timer->isActive() (inline id>=0 — the vendor reads QTimer::id at +36, bgez) -> stop();
  else m_timer->start(3000, FALSE) — the 3000 arrives via the beqz DELAY SLOT (0x410228) so
  BOTH paths get it (a REPEATING 3 s scroll driver); updateStateLabel(TRUE). The general-path
  icon default (a global carried through a zero GOT slot) is UNOBSERVABLE — every absolute cd
  contains '/', so FOLDER always overwrites it.
  **DOCUMENTED** (`cddf808ba`): main's argv[0] launch-identity guard (the vendor derives the
  program name from argv[0] and compares it / list elements against "rmanager"; on the device
  the guard always passes and the normal flow == ours — the ~2.4 KB guard + list machinery
  incl. a dead latin1("rmanager") computation on the exit path is kept as a deviation); the
  S5 offset comments (the "placeholders kept so the offsets match" claims were FALSE — our
  members sit 8 bytes lower, verified in our binary); NMFileTypeIconSet's _ZTV export is a
  VERIFIED NON-ISSUE — the audit's "make the dtor non-virtual" fix is IMPOSSIBLE (QCollection's
  dtor is virtual, qcollection.h:65) — the vendor's ctor simply points the vptr at the BASE
  vtable (_ZTV6QCacheI7QPixmapE+8) while ours emits a dedicated one; both D1s are structurally
  IDENTICAL (80 B) and the dtor body is EMPTY, so destruction is identical either way.

### The audit's "wrong source comments" list — status

- `librecorder.c:275` and `:802` — **fixed** (D4/D1 comments rewritten).
- `nmturnondisplay.h` field comments — **fixed** (m_timer, m_file).
- `scical_conv.cpp:27` (0xa00 → 0xa0000) — **fixed**.
- `nmfileview.cpp:497` (chPerm "vendor changes mode bits") — **fixed**.
- `nmfilesearch.h` / `nmfileview.h` offset comments — **not done** (tied to the S5 layout,
  which is cosmetic and unchanged). **[Corrected 2026-12-18: done in `cddf808ba`.]**
- `qpedecoration_qws.cpp` "FIRST DRAFT" — **not done** (tied to the qt-opie paint source-form
  item, pending below). **[Corrected 2026-12-18: done in `6dac144eb`.]**

### Pending (not fixed in this pass; recorded here so the state is trackable)

These need either a large reimplementation that cannot be runtime-verified (no QWS server, no
device), are triage-only in the audit, or live in a separate component:

- **rmanager** (remainder after `724599c92`): **[corrected 2026-12-18: NOT none — the
  NMFileBrowser ctor/dtor were still missing; fixed in opie-vendor `3e0124703`, see the
  2026-12-18 re-verification section]** NONE — the whole list is addressed (rounds
  1-5 + round 6: NMResultView::del `7c57b1d67`, updateStateLabel/movingPath/eventFilter/
  sa_handler `62dacd717`, main/S5/iconset docs `cddf808ba`, updateDirMenu `724599c92`).
  RESOLVED earlier:
  update: generateDir is now FULLY decoded — the `entryInfoList(1,-1)` "vendor libqte differs"
  theory was a delay-slot misread (the `li a1,-1` at 0x4170c0 is the call's own delay slot, so
  the vendor calls `entryInfoList(-1,-1)` = our no-argument call), and the /mnt entry filtering
  (0x417150-0x417894) lists ONLY "mmc" (SD check) and "UsrDisk", skipping every other entry
  including "." and ".." (`ea939b0f5`/`8eaefbaad`). Also resolved earlier:
  NMFileView::lastDir (value-remove, `ea939b0f5`), NMFileItem::key branch equivalence
  (verified — the 3rd sprintf/4th lower are sub-branch duplication), NMResultView::showFileMenu
  (fully decoded), NMFileSearch search/showResult (the memset/strcat/gbk lead = a dead 100 KB
  accumulation buffer; messages/connects already matched). Also resolved earlier: the S1 moc
  tables for all five classes (`24eed637f`), S3 dialogs, ButtonClicked + GetButton*
  (`be4515b70`), procOK / showResult clear / NMResultView emits (`2600e78a8`), the
  NMFileItem::rename replace-confirm lead (`a819f3010`), the init "TRUE"/"FALSE" defaults
  (`003d2ea88`), main `showMainDocumentWidget` (already matched), the pclose-leak and
  NMSearchResult::ButtonClicked leads (verified — no fix needed), chPerm (dead list — no fix).
  NMFileTypeIconSet vtable stays a documented non-issue (QCache→QGCache→QCollection forces
  virtuality; the audit's "non-virtual dtor" fix does not apply — harmless for a private app
  class).
- **libnm** (remainder after `b4ebbf2fe` + round-7 verification): the classes the audit paused
  on by request — NMPopupMenu, NMAnimationDialog, NMInputDialog, NMPopupInputDialog,
  RingConfirmBox, the rest of NMMessageDialog (setButton/ctor/adjustForm/adjustString). These
  are flagged approximate in the notes; their stub-vs-vendor size gaps are large (e.g.
  RingConfirmBox::adjustForm 3200 B vs our 100 B, NMMessageDialog ctor 2660 B vs our 900 B,
  NMPopupInputDialog::addInputButton 980 B vs our 28 B) and reconstructing them is a separate
  RE effort, not runtime-verifiable here. RESOLVED in round 7: the NMStyle round-30 bodies,
  NMLabel and the four small unread items (all verified equivalent — see the Applied entry
  above).
- **libscical** (remainder after `13a36dec8`): NONE — the whole audit list is addressed
  (rounds 1, 2, 2b-2e). RESOLVED in `13a36dec8`: the NK2SimpleCal::createAllPushButton
  tables and the GetButtonImage round-8 claims (both verified, zero deltas). RESOLVED since:
  drawButtonPixmap and NK2MultiLineEdit::keyPressEvent (verified identical — delay-slot
  analysis, round-2d section); the Q_OBJECT meta-object tables (`a6e81b735` —
  NK2SimpleCalImpl's six connects FIXED (slots were missing → connect failed at runtime),
  NK2Scical/NK2Calculator slots added, orders fixed; all 8 classes now match the vendor);
  the whole NK2SimpleCalImpl "not checked" list (`b9ef76762` — dealStdBtnGrp/dealDigitBtnGrp/
  simplecaDigitDelKeyProcess/callKuPlayMp3File/playSoundOneByOne fixed;
  processMinusSubProgram/execCalc/dealmemoryBtnGrp/playResultSound/playSound verified
  identical); the three small NK2 items (`ec5325707` — anglePopupMenu FIXED (iMode guard,
  no setFocus; now 872 B = vendor size); NK2LineEdit::keyPressEvent and
  NK2ScicalImpl::popErrorInformation verified identical); the 4×44 pixmap tables and the
  createAllPushButton geometry table (`e8c4e2656` — verified byte-for-byte, incl. the
  pic_oct+0x118 "pic_f_bs.png" oddity which IS in the vendor); MySelfNewLine
  (`f7db87701` — runtime difftest, 289 cases 0 mismatches; see the round-2c section).
- **qt/opie**: DONE — libqte: the debug-output + menu-icon fixes (`32f01b3`) and the
  validateAndSet guard (`34f37c5`) are committed + rebuilt/verified (see Applied); fillRect
  is resolved with no fix (the audit's "extra inClip" lead was wrong — both have inClip×2;
  the real diff is an idempotent truecolor QColor::alloc codegen delta). The "missing
  backends" scare was a false alarm (they are `#include`d into qgfxraster_qws.cpp).
  libqpe: the §2c items are committed + rebuilt/verified as `6dac144eb` (see Applied) —
  AppLnk::pixmap and the AlarmServer save path turned out to be REAL behaviour diffs
  (vendor gates the big-icon scaling on 78×63 literals + smallSize/bigSize defaults are
  18/63; the vendor's alarm save file lives under $HOME/Settings/, not $HOME/Applications/),
  the const Config bindings and the paint scope/concat are source-form as predicted.
  Remaining residuals are codegen-only: paint +32 B (else-branch t9-reload vs the vendor's
  shared-sequence tail jump) and the documented parked size-diffs. No libqte/libqpe
  behaviour difference remains identified.
- **libmadplayer**: D1 (wrapper TU restructure); the memcmp import is a compiler artifact
  (3.3.1 folds strcmp→memcmp), not a source change.

### Verification note

Every applied fix is at least build+`make check` verified; the libscical C-level difftest, the
libsciparser run-diff/fmt-diff, and the librecorder 8-scenario harness were re-run green. The
Qt/C++ behaviour fixes (libnm, libscical Qt classes, libnmturnon, rmanager) are read-verified
against the vendor disassembly / vtable slots, as the audit's own reports are — none can be
runtime-tested without QWS/device.


---

## 2026-12-18: VLE audit

Source state audited: opie-vendor `718df6efc` (VLE round 8gBN), np1501 `71d90d9`. Vendor binary:
`np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/VLE` (stripped; .dynsym kept). Method: objdump of the
vendor binary with a slot annotator that maps each `lw rX,-N(gp)` to a symbol (local .got entries
→ the stored address; global entries → `dynsym[13 + idx − 101]`; stub targets → the stub's
`li t8` selector), compared against the source by hand. Fixes are in opie-vendor `c1488b579`;
the notes record the work as note 16 §38lm. Gate after the fixes: exit 2, "decode bad" ×1,
output identical. Build gated.

### Root cause

VLE's `DT_MIPS_LOCAL_GOTNO` is 101 and `DT_MIPS_GOTSYM` is 13. Every .got entry from index 101
onward is a global entry that ld.so binds at load time with no relocation record. An undefined
symbol with no lazy stub has a 0 file value. Several rounds read "0 in the file, no relocation,
no writer" as "never filled". They then mirrored the slot as a null pointer, omitted the call,
or declared the path dead. Note 16's header already stated the correct rule (sym = got_idx −
88), and rounds 8eP/8eQ applied it to vlColorLabel and nk2skinbutton. Later rounds (§38gq,
8gBK–8gBN) and the older §9c files did not.

The 18 imported-data slots (all 0 in the file, all loader-bound):

| slot | gp | symbol |
|---|---|---|
| 0x644c9c | −31300 | Qt::yellow |
| 0x644d30 | −31152 | Qt::arrowCursor |
| 0x644f10 | −30672 | Qt::white |
| 0x645094 | −30284 | objectDict |
| 0x645098 | −30280 | Qt::blue |
| 0x6451bc | −29988 | QString::null |
| 0x645710 | −28624 | qApp |
| 0x645e64 | −26748 | vtable for QDate |
| 0x645f60 | −26496 | QApplication::main_widget |
| 0x6466c4 | −24604 | QApplication::focus_widget |
| 0x6467d4 | −24332 | QString::shared_null |
| 0x646f10 | −22480 | Qt::black |
| 0x647158 | −21896 | vtable for QFrame |
| 0x64743c | −21156 | QChar::null |
| 0x6474a0 | −21056 | Qt::gray |
| 0x647520 | −20928 | Qt::red |
| 0x6475c4 | −20764 | QApplication::active_window |
| 0x647610 | −20688 | qt_maxWindowRect |

### Findings (all fixed in `c1488b579`)

Evidence level: disassembly for every item. None of the fixed paths run under the gate, which
exits before the window and drawing code. Each fix was checked by disassembling our new binary
next to the vendor's.

- `2026-12-18/vle/V1` LOGIC — **main() never showed the main window.** On both VLMainWnd paths
  the vendor calls `qApp->setMainWidget(&w)` (vtable entry 15 of libqpe's
  `_ZTV14QPEApplication`) and `w.showMaximized()` (slot 0x6465a8). On the .vle path it calls
  `g_pMainWindow->showMaximized()` (VLEMainWindow vtable entry 44). Ours had TODO comments
  calling these "permanently-zero trap slots" and made none of the calls.
- `V2` LOGIC — **Qt::black / Qt::red mirrored as NULL** (`g_color_ptr`/`g_color_ptr2`):
  Draw_heihezi, Draw_pic, Draw_xianquan_and_citie and the mouseMove heihezi preview
  (`vlecanvasview.cpp`) dereferenced NULL where the vendor draws black or red. The globals are
  removed. Notes §38gq/§38lk/§38ll called the whole redraw family "dead-in-practice"; it is live.
- `V3` LOGIC — **findObject walker stride.** `int* w; … w += 312` (and `w += 224` in the hdbzq
  scan) advanced 1248/896 bytes, where the vendor's `addiu v1,v1,312` advances 312 bytes. Every
  scan visited only every 4th record, so most objects could not be hit-tested.
- `V4` LOGIC — **findObject type-84/85 offsets.** The vendor reads `16(w)` and `256(w)` with
  `w = rec+8`, i.e. the int y at rec+24 (`cvt.d.w`) and the double at rec+264. The double at
  rec+264 is the level offset that moveShuiWeiJiYeMian/moveWenDuJiYeMian write. Ours read a float
  at rec+16 and the double at rec+256.
- `V5` LOGIC — **findObject type-91 offsets.** Same walker-relative error: int y at rec+24 and
  double at rec+256 (not rec+16 / rec+248), and the bound is `y < rec[6] − 22`.
- `V6` LOGIC — **Draw_xianquan_and_citie magnet y.** `46802021` is `cvt.d.w`, not `cvt.d.s`.
  y = `(int)((double)e[6] − double@e+256)`. Ours reinterpreted the int y as a float (≈0). The
  "e[6] read as both float and int" quirk in §38ll does not exist.
- `V7` LOGIC — `NK2Dialog::hide`: the vendor calls `QDialog::hide()` and then, inside the
  `m_state & 1` branch, `qApp->exit_loop()`. Ours omitted the `exit_loop()`.
- `V8` LOGIC — `NK2Widget::done` and `NK2Window::done`: the vendor checks
  `if (qApp->mainWidget() == this) qApp->quit()` ([0x645F60] = `QApplication::main_widget`).
  Ours omitted it as "unresolvable".
- `V9` LOGIC — `NK2SkinButton::enabledChange`: the vendor calls `QButton::enabledChange(e)`
  ([0x644f24]) between setPixmap and repaintTitleBar. Ours omitted it.
- `V10` DOC — the code was already equivalent; only the comments or notes were wrong:
  - `[gp-29988]` "NULL-global quirk" is QString::null (ours passes `QString()`, equivalent).
  - `[0x644d9c]` CTextEdit "latent crash" is `QGList::clear` (the inlined `~QList`).
  - The NK2Dialog/NK2Widget base-chain slots are `QDialog::`/`QWidget::`
    `hide`/`closeEvent`/`resizeEvent`/`keyPressEvent`/`setCaption`. NMQDialog/NMQWidget override
    none of them, so our qualified `NMQ*::` calls bind to the same functions.
  - nk2widget's "qApp via [0x645720]" is a transcription slip: 0x645720 is
    `QFileInfo::exists`, and the code uses qApp.
  - The bmp_* QImages are in .bss (NOBITS from 0x647A00). The "garbage file words" were bytes
    read past the RW file image; va − 0x440000 is valid only up to 0x6479FC.

Checked and found **correct**:
- `redraw()`: guard, both type-dispatch loops, the 13-call order, and the `end()` tail.
- `redrawFunGraph()`.
- `Draw_pic()`: drawImage arguments, setPen→setBrush order, Rectangle corners.
- `Draw_heihezi()`: everything except the pen colour.
- `Draw_xianquan_and_citie`: image selection, the +1 quirk, the highlight rect.
- saveDataList's four fun_graph floats (exactly 4 `cvt.d.s` in the vendor).
- The float chains in moveHuaPian and findObject section 1.

### Not covered (follow-up scope)

- The rest of the VLE tree was not re-read instruction by instruction. That includes
  readDataList/saveDataList bodies, the create* family, the simulation core and CRichText.
  Only the zero-slot claims and the `float*` sites were swept across it.
- The remaining "zero slot" comments in files whose code was already right (nk2tabbar,
  nk2waitdialog, mytoolbar, vldeps, vlfilebrowser, vlinstructor) were left as is. Each is either
  already resolved in its own text or equivalent in code.
- Other vendor binaries in the suite use the same toolchain. Any "zero slot" conclusion
  elsewhere in np1501 should be re-checked with the same index arithmetic.
- No runtime test exercises V1–V9: there is no QWS server under qemu, and the gate exits first.

---

## 2026-12-18: re-verification of the 2026-12-15 audit

A read-only pass checked every finding ID of the 2026-12-15 audit (README plus the seven
detailed reports) against the source at opie-vendor `c1488b579`, qt-2.3.10 `34f37c5` and
np1501 `7ab62c1`. All 30 fix commits named in the fix-pass log exist and are ancestors of HEAD.
Fixes in this pass came after that check.

### Status

| item | status | evidence |
|---|---|---|
| librecorder D1, D2, D7, D8 | RESOLVED | `librecorder.c:820-838` (st_ino compare, checked against vendor 0x47c0), `:459-469`, `:50-56`, `:296-300` |
| librecorder D3–D6 | documented deviation | source comments at `:239-245`, `:284-292`, `:365-369` |
| librecorder D9–D12 | OPEN, cosmetic | separate play/wav tids, thread return values, 256-byte getWavFileTime header, the double g_rec_state store. Never mentioned in the fix pass. |
| libnmturnon 2a–2f | RESOLVED | `8be8548cf` |
| libnmturnon 2g–2k | OPEN, cosmetic | layout of exec/showText/eventFilter and function order. Behaviour was already verified. |
| libnm 1–12, RCBButton, round-7 items | RESOLVED | `8fb3205d6`, `b4ebbf2fe` |
| libnm paused classes | RESOLVED | 2026-12-18 batches `1c51c70d7`, `987d0262f`, `cc60b391d`; class rewrites NMInputDialog `873d1d5df`, NMMessageDialog `e17079678`/`ae6a334de`, NMPopupInputDialog `aa371f224`, RingConfirmBox `129df2c1d`; batches 7-14 `6d4ac2bb8` … `0bc12d63d` (note 12, "Placeholders finished, imports check, class passes"). **No placeholders left**; 567 of 611 libnm functions identical, the other 44 are codegen-level (listed in note 12) |
| **libnm moc tables** | **FIXED 2026-12-18** (`6df6bb033`) | never compared before. Six classes had wrong slot access, slot sets or signal order (NMInputDialog, NMImageSets, NMSlider, NMFontSetting, NMAnimationDialog, NMPopupMenu); RingConfirmBox fixed in its rewrite. All libnm vtables compared slot by slot: identical |
| **libnm imports** | **FIXED 2026-12-18** (`d02877341`, `ac8a46310`) | `make check` never compared imported symbols. The comparison found g_BackgroundPath empty (vendor static initialiser), the NMFontSetting GBK label helper replaced by tr(), the wrong convertFromImage overload, and an extra QRect::setCoords import. libnm imports now identical; the other noah-libs, VLE, rmanager and SciCal were compared and match. **Corrected later the same day:** that comparison was wrong for libscical, libsciparser and libmadplayer. All noah-libs Makefiles now check imports (`c6d33ce59`), and the differences are fixed (`5abf41470`, `4854be225`; see the call-sweep section below) |
| libnm round-7 claims | CORRECTED 2026-12-18 | NMDialog::bodyRect `subu` is not dead (height = height() − top); drawPopupPanelMask(QRegion&) cut the top-left bands only with the shadow (the vendor cuts them for both); drawPushButtonMask now reproduces the uninitialised points (the round-30 deviation is reversed) |
| libmadplayer D2 | RESOLVED | `player.c:2422` |
| libmadplayer D1 | documented | `mp3wrap.h` |
| libmadplayer D3–D9 | OPEN, layout/codegen | mp3_cmd_filter position, `volatile signed char mp3_cmd`, `buf[40008]`, play_one form, the wrong "MB" comment at `player.c:1950`; get_free_mem unreviewed |
| libscical F1–F4, F7, export delta, SciCal imports | RESOLVED | `63e98ec54`, `60ce82ef3` |
| libscical F5 | RESOLVED 2026-12-19 | the MR loop (len+1, display on every path) is now the vendor's (opie-vendor `c7fbdd1f9`; notes 14 "Natural-source round") |
| SciCal F6 | documented deviation (equivalent) | notes/14:41 |
| libsciparser run-diff | RESOLVED | `14d0a75dd` |
| rmanager S1–S5, NMFileView table, §5 triage, NMFileBrowser methods | RESOLVED | rounds 1-6 commits |
| **rmanager NMFileBrowser ctor** | **FIXED 2026-12-18** (`3e0124703`) | vendor C1 0x41b3dc: argv[0] == "RM_html" → `QDir().mkdir(<GBK web-page dir>)` + `init(<that dir>)`, otherwise `init(current canonical path)`. Our ctor always used the current directory. Instruction-identical now (936 B). |
| **rmanager NMFileBrowser dtor** | **FIXED 2026-12-18** (`3e0124703`) | vendor D1 0x410a54: `system("sync")`, then delete and null m_pIcon, m_pPathShift, m_pHLayout, m_pZone, the static fileView and m_pVLayout. Ours was empty. Identical now (468 B). |
| rmanager NMFileView::copyFile | doc corrected | the fix pass deleted it as "not a vendor member". It is a vendor export (0x40e7d8, 496 B) with no caller in the binary: dead vendor code, documented with its decode in `nmfileview.cpp`, not reproduced. notes/15 updated. |
| rmanager "30 identical functions" sample | SUPERSEDED 2026-12-18 | a full per-function table replaced the sample: 231 of 317 identical after `74526fc8e` (call-sweep section below) |
| libqpe 2c.1, 2c.2, 2c.4, 2c.5, 2c.7 | RESOLVED | `a103b970e`, `6dac144eb` |
| libqpe 2c.3 | RESOLVED 2026-12-18 (`bbd0b9c79`) | both use the vendor forms. setDesktopBackgroupPixmap also had two behaviour bugs (path separator, "PNG" format) |
| libqte 2b ×5, validateAndSet, 2d | RESOLVED | `32f01b3`, `34f37c5`, `6aea536` (2d re-checked: vendor QWidget ctor `sb zero,48`) |
| **qt-2.3.10-mt sync** | **FIXED 2026-12-18** | 6aea536/32f01b3/34f37c5 cherry-picked (MT HEAD `0d0a0b0`), libqte-mt rebuilt: the QWidget ctor now stores the byte like the vendor; size-diff 73 → 72, same-size 13652 → 13653 |
| libqte-mt callseq sweep | OPEN | not done |
| bin/qpe stale artifact | FIXED 2026-12-18 | full rebuild (all .o removed). NEEDED identical to the vendor; same size (730289 B), so the old artifact already held the later commits' code |
| bin/qpe class audit | DONE to codegen 2026-12-18 (`8800b6ed0`, `a5b493172`) | string/call sweep over all 534 functions, then a per-function fdiff table: 567/672 identical. Layout (ServerInterface vtable, Launcher m_wifiFlag, ChargeWidget timer offset) and behaviour fixes listed below; the rest is codegen or template inlining (notes/06 add122) |
| tools: cmp-callseq `jr t9` tail calls, compare-symbols silent 0 and `/opt` path, opie-compare writes into the repo, norm-strace drops return values, vt.py uncommitted, diff-fn hardcoded paths | OPEN | only documented in notes/09 |
| hygiene: untracked build output | OPEN, worse | opie-vendor has ~165 untracked artefacts (VLE, rmanager, libscical, libsciparser, uic output, bin/qpe); np1501 `scripts/__pycache__` and `re/reports/round-*` |
| hygiene: untracked RE dumps referenced by notes/06 | OPEN | commit them or drop the references |
| README log errors | FIXED 2026-12-18 | three corrections marked inline above (FIRST DRAFT/S5 comments, F5 address, rmanager "NONE") |

### Also fixed in this pass

- libnm: the placeholder sweep above. NMStyle::scrollBarExtent had an **ABI mismatch**: it
  returned `int` under the vendor's mangled name, while the vendor returns QSize by sret.
- notes/06-opie.md: the "zeroed shared_null GOT slots = linker failed" paragraph is corrected
  (they are global GOT entries; see the VLE audit root cause).
- notes/09-re-tooling.md: the `make check VENDOR=` trap and the fdiff.sh check.

### Still open, ranked

1. libnm: done apart from codegen-level residue (note 12). Add an imports comparison to the other noah-libs Makefiles (a manual comparison found them identical).
   The NMMessageDialog/RingConfirmBox/NMPopupInputDialog rewrites are done.
2. bin/qpe class audit.
3. libqpe 2c.3 source form; libmadplayer D3–D9; librecorder D9–D12; libnmturnon 2g–2k
   (codegen/cosmetic: apply them or record them as kept deviations).
4. Tool fixes and .gitignore hygiene.


---

## 2026-12-18: string/call sweep (libqpe, noah-libs, bin/qpe, rmanager)

Method: `../scripts/strsweep.py` compares, per exported function, the string literals and
GOT calls of the vendor and our binary. `../scripts/fdiff.sh` tables (per function,
normalised) were used for rmanager. Evidence level: disassembly, plus runtime for
libsciparser (run-diff under qemu). GUI code was not run.

| component | commit | LOGIC fixed | other |
|---|---|---|---|
| libqpe | `bbd0b9c79` | setDesktopBackgroupPixmap path and format; getDesktopBackgroupMode key; deviceTab /proc/mounts; applyStyle defaults; QPEManager::drawTitle null guards | 2c.3 source form; notes/06 "drawTitle −48 codegen" corrected |
| noah-libs | `c6d33ce59` | none | imports check in all Makefiles; the "imports identical" claim was false for 3 libs |
| libscical | `5abf41470` | the pSimplePage NULL check removed (the vendor has none) | GetButtonImage, grp0..6, dealDigitBtnGrp, NMTagButton, ScicalProgram forms |
| libsciparser | `4854be225` | bitwise ops truncate with (int); lsh operand order | literal strtoop with the vendor's leak; 1654-expression run-diff identical |
| bin/qpe | `8800b6ed0` | FirstUse (no task bar/buttons, layout, pixmap dir, Config scope); DocumentList direct scan; NMQUSBMsgBox QDialog show/hide; ChargeWidget message; Calibrate font | notes/06 add72 "uninitialised QFont" corrected |
| rmanager | `74526fc8e` | chPerm only with a selection; selectAll via the view; updateDir SD probe; NMSearchResult title-bar repaint; GetButtonTip default; the unbounded strcat and pclose(NULL) quirks | member layouts (NMFileView, 3 dialogs, NMResultView, NMFileTypeIconSet); main = OPIE_EXPORT_APP; no -rdynamic; dead-code inventory in notes/15 |

Doc corrections: notes/15 (chPerm "never read", search "dead buffer", the argv[0] "guard",
NMFileTypeIconSet "shared base vtable"); notes/06 (drawTitle, Calibrate); the libnm-imports
row above. Tool defect: `fdiff.sh` printed IDENTICAL for a missing symbol. Fixed; the tools
are now in `../scripts/` (notes/09).

### Still open, ranked (replaces the list above)

1. bin/qpe: per-function fdiff table (only the call/string sweep is done).
2. VLE: exports differ from the vendor's even with -rdynamic (1336 vs 1986); unexplained.
   Then the earlier VLE blockers (notes/16).
3. Source-form residue: rmanager QString forms (~30 functions), libscical set differences,
   libmadplayer D3–D9, librecorder D9–D12, libnmturnon 2g–2k.
4. libqte-mt callseq sweep; strsweep over libqte/libqte-mt and the remaining apps.
5. Older tool fixes (cmp-callseq `jr t9`, compare-symbols, opie-compare, norm-strace),
   .gitignore hygiene, untracked RE dumps referenced by notes/06.


---

## 2026-12-18: bin/qpe per-function fdiff table

`fdiff.sh` over the 672 common functions, the member-offset shift heuristic, and
`../scripts/refdiff.sh` (ordered and multiset GOT/string references) on each function
still differing. Committed as opie-vendor `a5b493172`; details in notes/06 add122.
Result: 567/672 identical (551 before). Evidence level: disassembly only.

| kind | fixed |
|---|---|
| layout | ServerInterface vtable order (aboutToAdd* before document*); Launcher m_wifiFlag was really m_taskDict.count(); ChargeWidget read QTimer+24 instead of +0x24; ChargeWidget WFlags 0x00800000 |
| behaviour | clockMessage and desktopMessage envelope send order; initEnvironment empty QWS_DISPLAY; eventFilter and systemMessage null checks removed (vendor has none); nmExecuteAppByFileName condition and message args; createIMEGUI uninitialised entry (vendor bug); usbChange `cmd =`; qApp reads in apmTimeout/powerChange |
| source form | findExec ternaries, literal-first compares, temporaries, createGUI loop, Calibrate::paintEvent branch order, initEnvironment theme branches |

Doc corrections: notes/06 add104 (QWS_DISPLAY test), the ChargeWidget "isActive not
available" and "vendor-only bit" comments, the desktopMessage "e1 sends nothing" comment.
Tools: `fdiff.sh` exits 4 without objdump; new `refdiff.sh`, `vtdump.py` (notes/09).

### Still open, ranked (replaces the list above)

1. VLE: exports differ from the vendor's even with -rdynamic (1336 vs 1986); unexplained.
   Then the earlier VLE blockers (notes/16).
2. Run the refdiff multiset pass over libqpe, noah-libs and rmanager (only bin/qpe so far).
3. Source-form residue: rmanager QString forms (~30 functions), libscical set differences,
   libmadplayer D3–D9, librecorder D9–D12, libnmturnon 2g–2k.
4. libqte-mt callseq sweep; strsweep over libqte/libqte-mt and the remaining apps.
5. Older tool fixes (cmp-callseq `jr t9`, compare-symbols, opie-compare, norm-strace),
   .gitignore hygiene, untracked RE dumps referenced by notes/06.

---

## 2026-12-18: multiset and immediate-argument passes (rmanager, libqpe, bin/qpe, VLE)

`refdiff.sh -m` (GOT/string multiset) over libqpe and rmanager, then a new `refdiff.sh -i`
(immediate argument loads) over rmanager, bin/qpe, libqpe and VLE. Evidence level:
disassembly only; the VLE gate passed after every commit (exit 2, one "decode bad",
output identical). Commits: opie-vendor `4ec7b6cef`, `2164681aa`, `1f525f293`,
`277f97326`.

| where | behaviour bug fixed |
|---|---|
| rmanager | All four Config domains inverted: "Filebrowser"/"qpe" are User, the resourcemanager.app path is File. Settings, icons and file associations never loaded |
| rmanager | launch() gated on lnk.isValid(), not the exec string; NMSearchResult clearWFlags (setWFlags ORs, so ours was a no-op); setMultiSelection empty; NMResultView::del only the selected item; generateDir m_fd/fcntl unconditional |
| bin/qpe | Placeholder nmmessagedialog.h gave sizeof 168; the libnm class is 184, so `new` under-allocated and the library ctor overran the heap block |
| bin/qpe | rereadVolumes sound defaults TRUE; NMQShutDown AlignCenter; DirectMovie QRect() |
| libqpe | AppLnk::setIcon / typeBigPixmap big icon 78x63 (was bigSize^2); QPEDecoration::paint title brush |
| VLE | connect/singleShot/connectItem used plain member strings ("released()") where Qt needs SIGNAL()/SLOT() codes: every such connection failed (NK2Dialog/Widget/Window, vlColorDialog, vlColorLabel) |
| VLE | vlColorDialog geometry width/height swapped; NK2MessageBox::resizeButtons minimum width 45 |

Tool bug: `mipsdis.py` applied the vendor VLE's gp to our VLE build, so every GOT name in
our VLE was wrong. Earlier VLE comparisons overstated the differences (none could be a
false IDENTICAL). Fixed: executables use the canonical gp from `readelf -A`. VLE
baseline is now 477/994 identical. Tools: `refdiff.sh -i`; notes/09.

Counts after this pass: rmanager about 233/317 identical (plus the generateDir/key/init
reductions); libqpe 1717+/1899; bin/qpe 567+/672.

### Still open, ranked (replaces the list above)

1. VLE: class layouts behind the differing `new` sizes (vlColorDialog +8, VLMainWnd,
   VLPkgBrowser, showMainWindow 552 vs 244); exports 1336 vs 1986; the earlier VLE
   blockers (notes/16). Re-triage the 349 VLE multiset differences with the fixed mipsdis.
2. noah-libs `-i` pass DONE (2026-12-18): libnmdesktopbase 0, librecorder 1, libnmturnon 1
   (exec shared tail, fixed in `768ba5da8`), libnm 3, libsciparser 7, libscical 31,
   libmadplayer 85. No new behaviour bug found. libnm's three are codegen
   (QValueList::contains placement, adjustString block duplication as documented,
   drawRiffles register use). libsciparser is behaviour-confirmed by run-diff
   (notes/14). libscical's are documented (the 17-word key scan) or codegen
   (speakerBtnProcess member reload, unrolled button creation). Still to read:
   libmadplayer's 85 (overlaps the open D3-D9 list).
3. Source-form residue: the rmanager GBK idiom (paste, privateLaunch, menus), libscical
   set differences, libmadplayer D3-D9, librecorder D9-D12, libnmturnon 2g-2k.
4. libqte-mt callseq sweep; strsweep over libqte/libqte-mt and the remaining apps.
5. Older tool fixes (cmp-callseq `jr t9`, compare-symbols, opie-compare, norm-strace),
   .gitignore hygiene, untracked RE dumps referenced by notes/06.

## 2026-12-18: virtual-call pass (`refdiff.sh -v`)

New `refdiff.sh -v` compares the vtable offsets each function calls through (notes/09).
Disassembly only; the VLE gate passed (exit 2, one "decode bad", output identical);
`make check` shows only the known residue. Commits: opie-vendor `72a4d92ef`,
`a5e70eead`, `346bf9a01`.

| where | behaviour bug fixed |
|---|---|
| libqpe, VLE | NMQDialog::exec(bool) / NK2Dialog::exec(bool) call showMaximized() (vptr+176), not sysShow() |
| VLE | procTitleButtonClicked compared a member that was always 0; the vendor reads QObject::sigSender (sender()). The up/refresh title buttons did nothing |
| VLE | NK2Dialog exec result is QDialog::rescode; vlColorDialog layout now matches |
| rmanager | tip label uses setBackgroundPixmap; init deletes an existing static fileView; setDir ends with setSorting(0,TRUE); addToDocuments names the link from text(0) minus the extension, not the full path; NMSearchResult dtor order |

Source form: rmanager `gbkstring.h` (the vendor's inline GBK helper) made
NMFileBrowser::ButtonClicked and NMSearchResult::ButtonClicked identical; libscical
dealStdBtnGrp multiset equal. rmanager now 239/317 identical; NMFileView::paste
remains in the old GBK form (inline budget).

`-v` residue: bin/qpe 0, libnm/libnmturnon/libmadplayer 0, rmanager 2 (noise),
libqpe 1 (QPEDecoration::region, +24 ×N), libscical 3 (createAllPushButton ×2,
dealStdBtnGrp layout), VLE 47.

### Still open, ranked (replaces the list above)

1. VLE `-v` residue (47 functions, notes/16 section 39), then the
   `new`-size layouts (procOpenAllClick 280/288, VLPkgBrowser 300/308, showMainWindow
   552/244, procObjectAttribute), exports 1336 vs 1986, the 349 multiset differences.
2. libqpe QPEDecoration::region (vendor +24 virtual calls), libscical createAllPushButton.
3. rmanager GBK form in NMFileView::paste (restructure first), privateLaunch.
4. libmadplayer `-i` (85), D3-D9; librecorder D9-D12; libnmturnon 2g-2k.
5. libqte-mt callseq sweep; older tool fixes; .gitignore hygiene.

## 2026-12-18: VLE nk2public pass (`-v`, `-i` with lui)

Commits: opie-vendor `001b0ad28`, `fc4ae9f2e`, `5b87e57fc`, `88280fc09`, `6bcbb0dbb`,
`aad134439`. Details in notes/16 section 40. Behaviour fixes: NK2SkinButton::pixmap
pointer return (GetButtonWidth for null pixmaps); NK2MessageBox setters, setButtonText,
init (buttons, validation, geometry, auto-close rule); nk2LoadPixmap, PICS_PATH and
DATA_PATH missing $OPIEDIR; NK2WaitDialog geometry and WFlags; NK2SearchFileDialog
geometry. Two earlier readings were wrong across several files: QPixmapData +4/+8 are
w/h (the vendor-patched isNull()), and the nk2public units' static initialisers run
from `.ctors`. qemu "probes" of OPIEDIR-derived strings are unreliable because the gate
does not set OPIEDIR.

`-i` lui sweep: the only real hit was the NK2WaitDialog WFlags. The rest are magic
division constants, bitfield masks, the Draw_hdbzq stub and libqpe
NMCustomTiltebar::drawButton (now in QImage-API form, multiset equal).

## 2026-12-18 (cont.): stub and delay-slot pass

Commits: opie-vendor `1d12f4a56`..`b641e56b7`; details in notes/16 section 41.
Behaviour fixes: ColorPanelButton::setActive (delay slots); NK2InputDialog
getText (was a stub), ctor flags/icon/setDefault/resize; MyToolBar::setChildNo
frees its list; VLFileBrowser item click resets m_root and loadItem's gates;
VLPackage parseInfo document lifetime; parseTagConfig and getItemListByNode
decoded (both were empty stubs, so package tags and the content browser
did nothing); vlatan/vlatan2 now the vendor's approximation. All VLE vtables
except VLEMainWindow match.

Ranked open list (VLE): VLEMainWindow (24 KB, skeleton); the simulator/draw
core and the trig/formula family it uses; NK2MessageBox adjustSize/
resizeEvent; the rich-text image cluster (CTextImage ctor/dtor cache);
NK2Mp3::play (gated by an uninitialised member, documented dead).

## 2026-12-18 (cont.): destructor pass

Commits: opie-vendor `63096b652` (libqpe), `0089ae52f`..`016827ee0`; details
in notes/16 section 42. libqpe: QPEDecoration::region pass 2 used the
button width instead of GetButtonIntervalWidth (clamped at 0).
VLE behaviour fixes: about twenty destructors were empty skeletons. They
now free and clear what the vendor frees: spin-box buttons, wait-dialog
timers, canvas timers and menu, the input-dialog hub, rubric items,
package ownership, the rich-text formatter/document/format collection,
the image cache entry. NK2Config saves pending changes on destruction.
VLFileBrowser unmounts the ISO. Layout: CTextFormatCollection holds its
QDict as a member; the QRichText fields moved out of CTextParagraph
(sizeof 124, as the vendor's new). procSelectTab, initTabBar and
parseRubric drop guards the vendor does not have.

Ranked open list (VLE): VLEMainWindow (24 KB, skeleton); the simulator/draw
core and its trig/formula family; NK2MessageBox adjustSize/resizeEvent;
the CTextImage constructors (inlined in the stub parse helpers; they fill
pixmap_map); NK2Mp3::play (documented dead).

## 2026-12-18 (cont.): Qt-form rich-text and CTextEdit pass

Commits: opie-vendor `7f4d6c31d`..`84e7fd8d2`; details in notes/16
section 43. Method: rewrite each rich-text/CTextEdit function as its
Qt 2.3 qrichtext.cpp/qtextview.cpp original with our field names. About
45 functions are now identical.

VLE behaviour fixes (old hand-decode misreads):
- Selection and mouse hit-testing used contentsY() for x.
- resizeEvent compared heights.
- updateLayout sized with (h, h).
- Key_End scrolled to the top.
- drawContentsOffset stopped drawing below one screen.
- The formatter's right() test was inverted, gotoNextLine clobbered
  width, and goTo's paragraph test was inverted.
- parsePlainText's CJK break check read a stack copy.
- CTextRichString::insert never stored the text.

Vendor changes found and kept:
- drawLine centres text vertically (and raises it 2 px) and centres
  inline images.
- viewportMouseMoveEvent is empty (no drag selection).

Two earlier commit messages overstate a point; corrected in section 43.

Ranked open list (VLE): VLEMainWindow (skeleton); the simulator/draw
core; CTextEdit::createRichText (stub, 4608 B); CTextTable::draw;
~CTextImage and the image ctors; CRichText::init/ctor and
makeTextFormat; NK2MessageBox adjustSize/resizeEvent.

## 2026-12-18 (cont.): rich-text tail and moc-table pass

opie-vendor `e50af3454`..`09e121883`; notes 16 section 44. Disassembly-
level only; the VLE gate passed after every commit.

- About 20 more rich-text functions are now identical as Qt 2.3 bodies
  (table and cell ctors/realize/size hints, CRichText ctor/init,
  makeTextFormat, small formatter and flow helpers).
- Behaviour fixes: rightOneItem had its branches swapped; CRichText::init
  could skip a character after a recovered tag; CTextTable::realize
  dropped a null painter; cell size hints were wrong.
- CRichText::parse had the wrong mangled name (const& vs by-value
  format) and had never been compared. Sweeps must also check the
  missing-symbol list.
- moc tables: 19 VLE classes had slots or signals in the wrong order or
  access, or missing. All VLE staticMetaObjects now match. qpe, libqpe,
  the noah libs, rmanager and libopie*2 had no differences.
- `09e121883`'s message uses Qt 3 terms (qt_invoke/qt_emit); corrected
  in section 44.

## 2026-12-18 (cont.): Ghidra review pass, NK2MessageBox from Qt

opie-vendor `c73d8e6e5`..`088ccc239`; notes 16 section 45. Disassembly
plus Ghidra decompiles (scratch project only); the VLE gate passed
after every commit.

- Ghidra-vs-source review of the size-mismatch list found behaviour
  errors that fdiff line counts hid:
  - the NK2 in_loop bit: ~2 was read where the code clears bit 0;
  - first-free-entry loop exits;
  - the 848-B wire stride;
  - swapped NK2TabButton image x/y;
  - VLPkgBrowser member order;
  - isBreakable ignored spaces;
  - tagPackag strings start empty, not null;
  - NK2Config::load's write and git reset;
  - NK2SkinButton::click, haveAdjustedObject, setFontSize, paintEvent,
    isExistsSDCard.
- NK2MessageBox is Qt's QMessageBox (QWS branch) with the vendor's
  flags and constant button height. Most members are now identical.
- `s + "lit"` (Qt's inline operator+) rather than an explicit
  fromLatin1 temporary: the resetCaption functions went from 182
  differing lines to 2.
- NK2Config moved into the nk2inputdialog unit, where the vendor has
  it. Its QMap-heavy code matches only there.
- Symbol-less, caller-less NK2Config code at 0x4477e8..0x44a744:
  documented, not reconstructed.

## 2026-12-18 (cont.): second Ghidra review pass, NK2Mp3 reachable

opie-vendor `75504afe4`..`5dea0b4fd`; notes 16 section 46. Disassembly
plus Ghidra decompiles (scratch project only); the VLE gate passed
after every commit.

- Retraction: NK2Mp3's "unreachability proof" (section 38ek) misread a
  `beq` delay-slot store. m_state is 1 after a successful InitMp3(), so
  play()'s queue logic and timerEvent's playback run on the device.
  Both are reconstructed: timerEvent and stop are identical, and play
  has an equal reference multiset.
- Behaviour fixes:
  - createDir infinite recursion;
  - creat_key -1 press path;
  - newProject flag order;
  - the 312-B and 848-B record strides;
  - TabBar index before selected();
  - showMainWindow parent;
  - PKGIconViewItem always unmounts;
  - openFromFile loads the pic[] images.
- 14 Chinese literals in VLE code were UTF-8 where the vendor has GBK
  (lab-file section markers, captions, button text). Now `\x` escapes,
  checked against .rodata. No other component is affected.
- Shape fixes made about 15 more functions identical (constructors and
  destructors, config readers, NK2Mp3, GetButtonImage, exappDir).
- Delay-slot sweep (`448df6e43`..`d6d8b56d0`): every "dead/overwritten"
  claim that cites an address in a branch delay slot was re-checked.
  Fixed:
  - initPopupMenu: every object gets 删除, and the 属性 key set is
    corrected;
  - findObject: wire-creation results return 1, and result 2 clears
    creat_key;
  - write_hls: phase 6 paints rows 1..I;
  - the procTiming type-22 comment.
  
  Other components are clean.

## 2026-12-18 (cont.): readDataList and string2img

opie-vendor `7e0a4249e`..`2e5b2b4be`; details in notes 16 §47.
- Behaviour fixes:
  - procEnterLab records the package path of recent package labs;
  - string2img returns null for whitespace-only text;
  - readDataList:
    - the version gate (the "version too new" box for files newer
      than 2.1);
    - the type-6 fix-ups for old files;
    - the 96-entry pin-offset switch;
    - notes +20/+48;
    - three delay-slot stores that are unconditional (dianxian +824,
      ddszkg +68, dcjdq +92);
    - the per-record callbacks;
    - the picture section, background colour, make_fact_two_obj_pic
      loop and jie_dot_no.
- readDataList: 5201 → 2147 diff lines. The multiset gap is exactly the
  myallbl/myallcx reads. Those are blocked on the unreconstructed
  allbl/allcx classes.

## 2026-12-18 (cont.): allbl/allcx, new_all_data, prepar_fun_graph

opie-vendor `96ac9269f`..`309fe5212`; details in notes 16 §48.
- New TU vlallbl: six allbl/allcx functions are IDENTICAL; the
  unexported allcx helper differs only in regalloc.
- readDataList stores the program variables and programs. The multiset
  is equal bar GOT reloads and one inlined no-op.
- new_all_data and prepar_fun_graph went from stubs to real code
  (multiset equal; new_all_data has extra GOT reloads). Five errors in
  the old new_all_data blueprint were corrected, two of them misread
  delay slots.
- Side effects: initUI is IDENTICAL; newProject 17 -> 11.

## 2026-12-18 (cont.): dingyibl and the vendor math library

opie-vendor `e7cb994cf`..`3f3812d25`; details in notes 16 §49.
- dingyibl went from an empty stub to real code in the new interpreter
  TU vlcal.cpp (20560 → 6904). The remaining gap is which inline
  QString operator+ sites stay calls (50 ours, 12 vendor). That depends
  on the TU's inline budget.
- New TU vlmath.cpp (the vendor's ../vlpublic/vlmath.cpp). Ten of its
  twelve functions are IDENTICAL, with every FP constant bit-equal.
  xy_to_rad differs only in block order (refdiff -m equal); the
  unexported 0x462188 matches in a standalone compile.
- vlatan/vlatan2 moved there from vlpainter.cpp; vlatan2's 29-line
  residue is gone.
- Quirks kept: vlasin2 returns an uninitialised value above 0.78
  (0.78 in practice); vltan2 recurses without end on NaN.
- Sweep vs a HEAD build: 6 functions improved, none worse. Gate: rc=2,
  one "decode bad", output identical.

## 2026-12-18 (cont.): the program interpreter

opie-vendor `47d3361ec`; details in notes 16 §50.
- The rest of the interpreter TU went from missing to real code in
  vlcal.cpp: str_bl_to_str, pantrim, sheadhave, stotree, allstotree,
  an unexported rename helper, alltreecal, pancal, sto01, nowzx,
  jdpd, pd and runcx.
- 5 are IDENTICAL, the helper matches standalone, and 6 are
  refdiff -m equal.
- runcx has 3 extra global refs: one of its error sites is not merged.
- The vendor's try/catch(...) blocks (alltreecal, pancal, runcx) are
  reproduced from the LSDA tables.
- dingyibl 6904 → 6217. Gate: rc=2, one "decode bad", output
  identical; sweep shows no regressions.
- One line of the commit message is wrong; it is corrected in §50.

## 2026-12-18 (cont.): saveDataList variable/program sections

opie-vendor `05be09f87`; notes 16 §51. The writer's [变量] and [程序]
sections and its trailing m_bgColor entry went from placeholder to
code, mirroring readDataList. refdiff -m 913 → 861. Gate passes. The
note section is still missing.

## 2026-12-18 (cont.): update_t / update_v

opie-vendor `0e2a6d4cd`; notes 16 §52.
- update_t went from stub to IDENTICAL.
- update_v went from stub to refdiff -m equal (sweep 2697 → 1204 lines).
- Correction: update_t's divisor is 1000000.0f at 0x5D1BDC, not 2.0f.
  The earlier notes read the wrong word; marked in §38.
- openFromFile 20 → 54: the empty doing() stub is now inlined.
- Gate passes.

## 2026-12-18 (cont.): VLEProgramWnd, doing()

opie-vendor `cceb3f25b`; notes 16 §53.
- VLEProgramWnd went from missing to a full TU: 21 functions IDENTICAL,
  3 refdiff -m equal.
- doing() and NK2_Write_hls went from stub to IDENTICAL.
- VLEVariantWnd::select is a documented stub that returns 0, so
  插入变量 does nothing yet.
- Correction: J = I happens before NK2_HLS_fun (delay slot).
- Gate passes. The sweep shows no regressions; the only extra lines are
  S-noise.

## 2026-12-18 (cont.): VLEVariantWnd / VLEVariantEditWnd

opie-vendor `777f0c41a`; notes 16 §54.
- Two TUs went from missing (and a stub select) to real code.
- 36 functions IDENTICAL; 4 refdiff -m equal.
- 插入变量 in the program editor now works as in the vendor.
- Gate passes; the sweep shows no regressions.

## 2026-12-18 (cont.): variable curve / curve setup / VLLineEdit / keypad

opie-vendor `e79f10888`; notes 16 §55.
- Six TUs (106 functions) went from missing to real code: 88 IDENTICAL,
  11 refdiff -m equal, and 7 noise-only (S-lines, GOT reloads, EH).
- The vtable probes need `-DQWS -fno-rtti`. Without -DQWS, QLineEdit's
  slots come out 12 lower. Earlier notes agree with the corrected
  values: their "vtable[102]" counts from the vtable symbol, which is
  offset 400 from the vptr.
- Gate passes; the sweep shows no regressions (_init only moved gp).

## 2026-12-18 (cont.): VLECurveWnd

opie-vendor `9ea5e449a`; notes 16 §56.
- VLECurveWnd (15 functions): 13 IDENTICAL or refdiff -m equal, 2
  noise-only.
- VLEMainWindow::run/stop and createDefautDir (now exported) are
  IDENTICAL.
- VLEMainWindow is padded to 552 B, which improves showMainWindow.
- Gate passes; the sweep shows only improvements.

## 2026-12-18 (cont.): vleTabLabel / changeBlName

opie-vendor `679219267`; notes 16 §57. 10 functions, all IDENTICAL.
Gate passes; no sweep changes.

## 2026-12-18 (cont.): .vle scrambler

opie-vendor `fbb7c2bb5`; notes 16 §58. 7 functions: 4 IDENTICAL, 3
refdiff -m equal. A native encrypt/decrypt round trip was checked.
Gate passes; no sweep changes.

## 2026-12-18 (cont.): VLStorage TU

opie-vendor `3f752fcc6`, `153a05e54`; notes 16 §59.
- VLStorage (16 functions: 13 IDENTICAL, 3 refdiff -m equal).
- saveDataToFile (154 → 2 diff lines) and readDataFromFile (298 → 162)
  moved into the vendor's TU, plus the two uncalled image-list helpers.
- The gate passes and still exercises both data-file functions; the
  sweep shows only improvements.

## 2026-12-18 (cont.): black-box dialogs

opie-vendor `cbd8d2bcd`, `5ecc31801`; notes 16 §60.
- vleHeiHeZi and vleInputPassword: 18 functions, all IDENTICAL.
- The mytoolbar layout constants (YI_FONT_* and others) are defined.
- VLECanvasView::openHeiHeZi is IDENTICAL; toCreateHeiHeZi is refdiff
  -m equal. Both were stubs.
- Gate passes; the sweep shows register-allocation movement only.

## 2026-12-18 (cont.): vleBaoXianSi

opie-vendor `460b6ffab`; notes 16 §61. The fuse dialog (10 functions)
is IDENTICAL. VLLineEdit is padded to the vendor's 224 B, which made
VLEBaseAttr::initUI IDENTICAL. Gate passes; the sweep shows no
regressions.

## 2026-12-18 (cont.): vleFaDianJi

opie-vendor `f1f91be98`; notes 16 §62. The generator dialog: 12 of 13
functions IDENTICAL; the ctor is refdiff -m equal. Gate passes; the
sweep shows noise only.

## 2026-12-18 (cont.): vleJiDianQi; raw-immediate audit

opie-vendor `76ca6ee9c`, `e68bbc14c`; notes 16 §63.
- vleJiDianQi: 9 functions, all IDENTICAL.
- New scripts/rawimm.py. fdiff/refdiff -m can mask small immediates
  that look like rodata addresses. The whole-tree run found misread
  constants in refdiff -m-equal functions:
  - NK2* initUI cleared WType_TopLevel (behaviour fix);
  - the NK2* resetCaption budget was off by one (now IDENTICAL);
  - this round's dialog x offsets were wrong.
- No function claimed IDENTICAL was affected. Gate passes; the sweep
  shows improvements only.

## 2026-12-18 (cont.): vleXiangLabel

opie-vendor `e1474665d`; notes 16 §64. The resistance-box dial widget
(11 functions): 9 IDENTICAL; the ctor and mouseReleaseEvent are refdiff
-m equal. rawimm and the double-constant check are clean. Gate passes.

## 2026-12-18 (cont.): vleBulbChoice

opie-vendor `e1b38efb1`; notes 16 §65. The bulb picker: 12 of 14
functions IDENTICAL, the bulb table is byte-exact, rawimm is clean.
Gate passes.

## 2026-12-18 (cont.): vleNoteEdit

opie-vendor `d00589ce0`; notes 16 §66. The note editor dialog: the
ctor is IDENTICAL, the other functions are refdiff -m equal, rawimm is
clean. Gate passes.

## 2026-12-18 (cont.): vleQieGeCiLiXian

opie-vendor `934af7f0f`; notes 16 §67. The ctor and clieckOk are
IDENTICAL; rawimm is clean. Gate passes.

## 2026-12-18 (cont.): vleXianQuanCiTie

opie-vendor `38ff6eb64`; notes 16 §68. All functions are IDENTICAL;
rawimm is clean. Gate passes.

## 2026-12-18 (cont.): vleYiBiaoPan

opie-vendor `ed62c8cde`; notes 16 §69. All functions are IDENTICAL;
rawimm differs only in a string address. Gate passes.

## 2026-12-18 (cont.): vleCellSet; NK2Table flag

opie-vendor `8fb77a478`; notes 16 §70. Correction: NK2Table's +328 flag
is live (vleCellSet sets it), not dead as §38ed said; it is now a public
bool. vleCellSet is mostly IDENTICAL; the rest has accepted diffs only.
Gate passes.

## 2026-12-18 (cont.): vleOutWin

opie-vendor `5effead8b`; notes 16 §71. Mostly IDENTICAL; createAttr
differs only in block layout. Gate passes.

## 2026-12-18 (cont.): vleYiBiao

opie-vendor `666ffe2d5`; notes 16 §72. Mostly IDENTICAL; the remaining
differences are GOT reloads, register allocation and EH pads. Gate
passes.

## 2026-12-18 (cont.): vleDianZu

opie-vendor `117f38697`; notes 16 §73. IDENTICAL apart from clieckOk
(GOT reloads, regalloc) and the moc addresses. Gate passes. All
procObjectAttribute dialogs are now reconstructed.

## 2026-12-18 (cont.): procObjectAttribute

opie-vendor `dceb4c7cf`; notes 16 §74. The comment-only stub is
replaced by real code: refdiff equal, regalloc and EH pads only.
openFromFile's EH pads moved because of the extra headers (a GCC
declaration-UID artifact; accepted and documented). Gate passes.

## 2026-12-18 (cont.): createDengPao

opie-vendor `31e949c99`; notes 16 §75. Stub → real code. refdiff equal,
same length; scheduling, EH pads and one block placement remain. Adds
bmp_deng[11] and the FtoObj typed record view. Gate passes.

## 2026-12-18 (cont.): createShuZiFuTeBiao

opie-vendor `5b88284b5`; notes 16 §76. Stub → real code (vleYiBiaoPan
gated). refdiff equal, scheduling only. Adds bmp_dianyabiao{,2}. Gate passes.

## 2026-12-18 (cont.): WeiAnBiao / DianLiuJi / PuTongFuTeBiao

opie-vendor `54c3cb489`; notes 16 §77. The last three meter create*
stubs are now real code. rawimm clean. Two vendor quirks kept:
WeiAnBiao's 灵敏电流计 warning and DianLiuJi's blank QImage.
PuTongFuTeBiao has an unexplained 8-byte frame hole. Gate passes.

## 2026-12-18 (cont.): createZhuShi / createTuPian

opie-vendor `044dde5d9`; notes 16 §78. The last create* stubs are now
real code (TuPian 2 lines, ZhuShi 22). The NMFileBrowser declarations
live in a canvas-only header so the other TUs are unaffected. Gate passes.

## 2026-12-18 (cont.): the fact-image family + a make_fact_two_obj_pic fix

opie-vendor `c47a99b68`; notes 16 §79. The 60 source QImages are named
from the dynsym. loadFactImage, makeFactImageSymbol, makeFactImageTurn2
and make_fact_two_obj_pic are IDENTICAL.

Behaviour fix: make_fact_two_obj_pic's symbol-type set came from a
jump table read 16 bytes off; the set was wrong and types 79–82
returned early. It is now the vendor's. Gate passes.

## 2026-12-18 (cont.): loadOriginalImage / makeImageTransparent

opie-vendor `9aafc2add`; notes 16 §80. Both IDENTICAL. The component
bitmaps now load (vendor quirks kept: objmap and bmp_diandeng are never
loaded; one file name contains a space). Gate passes.

## 2026-12-18 (cont.): deal_zhu_shi_s_data

notes 16 §81. Stub → real code (6 lines). ZssObj now has its real
layout (QStrings + QStringList), derived from the vendor's implicit
operator=. Gate passes.

## 2026-12-18 (cont.): createDanDanKaiGuan / createBaoXianShi / createJiDianQi

opie-vendor `61fea9c3e`; notes 16 §82. Fixes: the component name and
the default doubles are now stored (the old code dropped them). The
commit message also claims fixes to the terminal tables and the QImage;
§82 corrects that (those were already right). Gate passes.

## 2026-12-18 (cont.): createDianZhuShi / createDianLing / createXinHaoDeng

opie-vendor `f92468bd9`; notes 16 §83. Same fix as §82: the names and
default doubles are now stored. Gate passes. Open: the rest of the old
create* family probably has the same bug (§83).

## 2026-12-18 (cont.): the remaining 14 create* functions

opie-vendor `b6084ee66`; notes 16 §84. Fixes in all 14: the names and
the default doubles are now stored. Five components also get their
bitmap copied into the picture (it was left blank). Gate passes.

## 2026-12-18 (cont.): createQuXian, string-literal audit

opie-vendor `6c4d065bc`, `7e170cb78`; notes 16 §85. Fixes: the
createQuXian default x range; three wrong GBK strings (a warning text,
the rheostat name, the guide-window caption, which was mojibake). New
vlfactdata.cpp for the vendor's free-function TU (so far only
make_fun_graph_bitmap). The saveToFile "PNG" format fix was committed
separately with the user's approval (its diff contains the vendor's
temp-path literal). Gate passes.

## 2026-12-18 (cont.): the -fno-exceptions TU, deal_* names

opie-vendor `3f9066990`, `ba2ba0134`; notes 16 §86. The vendor's last
free-function TU now lives in vldlk.cpp and is built with
-fno-exceptions, as the vendor's TU was. deal_dianxian_data is
implemented. Behaviour fix: the six deal_* compactions now copy the
record's QString name along with the record, as the vendor does
(before, deleting a component left the later records with the wrong
names). Gate passes.

## 2026-12-18 (cont.): moveOther, procTiming, createHeiHeZi

opie-vendor `50fb361ce`..`636eb0b31`; notes 16 §87. Two empty stubs are
now implemented: moveOther (the drag preview; a dragged wire point
moves again) and procTiming (the timer tick: update_t/update_v,
doing(), the short-circuit warnings, the bell, the coil auto-clear).
Also createHeiHeZi (vendor form, return value traced) and loop-shape
improvements in the deal_* family. Gate passes.

## 2026-12-18 (cont.): deleteObject

opie-vendor `8ba54b22a`; notes 16 §88. The empty deleteObject stub is
implemented: 删除 now asks for confirmation, frees the component's
wires (both ends), clears and compacts its record, removes its program
variables and stops curves that plot them. A selected wire alone is
deleted on its own path. Gate passes.

## 2026-12-18 (cont.): VLEDraw component renderers

opie-vendor `a43a885b6`..`ad9339be3`; notes 16 §89. Draw_two_obj was
an empty stub, so no ordinary component was ever drawn. It now
dispatches to its renderers. 28 renderers and helpers are implemented
(the resistor, batteries, meters, lamps, bell, fuse, switches,
gauges). Four are IDENTICAL; the rest differ in register allocation and
IV choice only. 13 renderers are still empty stubs in vledrawx.cpp,
which is temporary.

Open finding: the vendor defines the bmp_* QImages, and builds them in
its static initializer, in the VLEDraw TU, not the canvas TU.

Gate passes. The drawing itself was checked against the disassembly
only; it has not been seen on screen.


## 2026-12-18 (cont.): VLEDraw finished

opie-vendor `6a8fb3668`..`4a859b358`; notes 16 §90. The last ten
renderers are implemented:
- the notes' text, the multimeter, the three-range meter, the slide
  rheostat and the relay;
- the wires (drawDianXian);
- the DC motor, the AC and DC generators;
- the rod on rails.
Every component and every wire is now drawn. The temporary stub file
vledrawx.cpp and its Makefile inline-budget workaround are removed,
with no codegen change. New globals: draw_direct (toggled only by the
unreconstructed VLEMainWindow::procCurrentDirection) and the VLEDraw
TU statics, including the rod timers s_qiegeTime[200].

Correction: `67f7fec65`'s message misstates Draw_hdbzq's diff counts.
The true figures are 1233 -> 12.

Gate passes. The drawing was checked against the disassembly only; it
has not been seen on screen.


## 2026-12-18 (cont.): createObject dispatch, VLEMainWindow, VLEToolBox

opie-vendor `b882f3f18`..`5bbcdeca4`; notes 16 §91.
- Correction: createObject was misdecoded until `b882f3f18`. The
  decision tree had been read without applying the branch delay slots,
  so key 1 created a note (createDianZhuShi, really key 13) instead of a
  resistor, and three implemented create* functions were never
  dispatched. It now has all 38 cases and is IDENTICAL. Nine more
  create* bodies are added.
- VLEMainWindow, the editor window, was an empty skeleton and is now
  reconstructed (menus, title buttons, new/open/save, instructions,
  curve window). VLEToolBox, the floating component box, is new.
  VL_ERROR_MSG (the VLStorage error texts) is now defined.
- All new symbols are refm 0. Normalised diffs left are scheduling,
  stack slots and loop layout.

Gate passes. The editor window is never reached at runtime (the gate
exits first), so all of this was checked against the disassembly only.

## 2026-12-18 (cont.): VLNoteEdit, NK2Config, createRichText

opie-vendor `e805d6f1a`..`b7257a3be`; notes 16 §92.
- New: VLNoteEdit (an unused note editor), CRichText::append, and the
  six uncalled NK2Config members (names from libdms/libcas/VLC).
- Behaviour fix: CTextEdit::createRichText was a skeleton. It ignored
  the document's bgcolor/link/text/background attributes and used the
  wrong margin (8 instead of 4 below 240 px). It is now identical.
- Codegen: NK2Config now has its own TU, as in the vendor, which makes
  load identical (565 -> 0). VLTagItem is renamed to the vendor's
  nodeTag.
- Every vendor dynsym function now exists in our build.

Gate passes. All of this was checked against the disassembly only.

## 2026-12-19: saveDataList, NK2TabBar

opie-vendor `038e90c8b`, `51738ab61`; notes 16 §93.
- Behaviour fix: saveDataList never wrote the notes (多行注释) section or
  the final "over" entry, so saved files lost their notes. It is now
  transcribed in the vendor's shape (refm GOT loads only).
- NK2TabBar: reNew uses map iterators and the ctor calls m_map.clear(),
  as the vendor does; ctor and dtors are identical, reNew 580 -> 4.
  Ctor fixes with no effect for the only caller (TRUE, TRUE): m_pt224's
  y is m_x180, m_pt232 is set on both paths, and the vertical layout
  had width and height swapped. The tab bar is split into three files
  to match the vendor's units.
- Open: dingyibl keeps 20 more out-of-line QString + char* calls than
  the vendor because our calc unit's inline budget is smaller (cause
  unknown).

Gate passes. Checked against the disassembly only.

## 2026-12-19: wire hit tests

opie-vendor `dec326e65`, `a908a96b5`, `13d7a41b7`; notes 16 §94.
- Behaviour fix: find_obj_to_move now sets adjust_key = 0 on a miss, as
  the vendor does (ours left it unchanged).
- do_creat_dianxian, find_dianxian_xy and find_obj_to_move are
  transcribed in the vendor's shape (inline scans instead of helper
  tables). find_dianxian_xy returns void and leaves x/y uninitialised
  on no match, as the vendor does; the stored register values match.
- Decode corrections with no observable effect in find_obj_to_move
  (the flag-91/92 stop condition, adjust_key = type, half-size array).

Gate passes. Checked against the disassembly only.

## 2026-12-19: recent list, framework TUs, execNEPlayer

opie-vendor `1424d1866`, `503c287fe`, `8c3e926e2`, `9d10d9f1c`; notes 16 §95.
- Behaviour fix: loadRecent checks an item's package path when it has
  one (else the lab file), and removes failing items from the recent
  list instead of skipping them.
- Behaviour fix: execNEPlayer runs one launch path (the AppLnk exec
  when the neplayer .desktop is valid, else "neplayer######path"), not
  both; arg() field widths are 0.
- The framework globals are initialised at their definitions in the
  vendor's two TUs. The static object's ctor/dtor are inline, which
  removes the four exported VLFrameInit symbols (a documented
  deviation). execNEPlayer and addRecentItemToList moved to vlfile.cpp,
  createDefautDir to vlfree.cpp. The init/exit order is unchanged:
  vlfree must stay linked after vlfile.
- execNEPlayer, showMainWindow, createDefautDir: identical.

Gate passes (including the init/exit side effects). Everything else is
checked against the disassembly only.

## 2026-12-19: main, VLInstructor::initUI, searchDir

opie-vendor `84f2842b6`..`0ffe1fa76`; notes 16 §96.
- Behaviour fix: main used a stub VLMainWnd (empty widget) for the
  recent-list launcher paths; it now uses the real class. main is
  identical to the vendor.
- Behaviour fix: VLInstructor::initUI creates the Enter button only
  when asked (VLEMainWindow's guide had a stray one), sets rich text
  and white paper, and translates its captions.
- Behaviour fix: searchDir no longer reads an unopened file when the
  search list is missing.
- VLRecentListItem's elision loop now follows the vendor (it differs
  only for a font where "..." is at least 101 px wide).
- Identical, no behaviour change: procRecentClicked, mountISO,
  procIconViewItemClicked.

Gate passes. Checked against the disassembly only, apart from main's
gate path.

## 2026-12-19: hit tests, mouse handlers, delay slots

opie-vendor `3dad7d0f9`..`ab6b594e3`; notes 16 §97.
- Behaviour fix: VLNodeItem::dirPath stops at a parent without a dir.
- Behaviour fix: findObject's show_sign 0 rheostat window is 2 px
  wider each side; the type-84/91 scans no longer lag their index
  (the old "counter quirk" was a misread delay slot).
- Behaviour fix: makeFactImageTurn_90 always calls create().
- Behaviour fix: mouseReleaseEvent treats creat_key -1 like 0 and
  clears +600 on every path.
- Behaviour fix: mouseMoveEvent's graph drag search stays within the
  10 records.
- Shape only (many identical): getShortPathInfo, procFlashHelpClick,
  VLPkgBrowser::initTitleWidgets, NK2InputDialog ctor, procEnterLab,
  procEditClicked/procNewClicked, NK2SearchFileDialog::initUI,
  vlColorLabel::mouseReleaseEvent, found_first_jie, mousePressEvent,
  the move* handlers, haveAdjustedObject, NK2_HLS_fun, runcx.

Gate passes. Checked against the disassembly only.

## 2026-12-19: record views and compaction loops

opie-vendor `7ae6871c9`..`7bc251785`; notes 16 §98. No behaviour
changes. Identical now: repairObject, auto_make_dotxy, free_all_data,
vleNoteEdit::procVariantSelected, procLongPress. Closer: the deal_*_data
compaction functions (nested scans, struct copies, pointer-typed null
tests), Draw_xianquan_and_citie, prepar_fun_graph, turnObject,
VLFileBrowser::loadItem, deal_pic_data. procLongPress case 3's +816
clear was a delay-slot misread (it runs before auto_make_dotxy; no
effect on the result).

Gate passes. Checked against the disassembly only.

## 2026-12-19: title-bar repaint, base calls, drawButton

opie-vendor `a7731ffd4`..`4e0330d1d`; notes 16 §99.
- Behaviour fix: NK2Dialog/NK2Widget/NK2Window::repaintTitleBar post
  the title strip (0,-24)..(width-1,-1), not erased, to the window's
  QWS manager. Ours posted an empty rect, erased, to the widget.
- Behaviour fix: VLPkgBrowser::initIconView's QIconView settings
  were each shifted by one call (arguments read from the previous
  delay slot): updates were left disabled, multi-selection, sorting on,
  spacing 0. Now the vendor's values; identical.
- No behaviour change: QDialog::keyPressEvent, QWidget::
  mousePressEvent and QWidget::showEvent are called directly instead of
  through libqte vtable slots (same targets); "zero slot" comments in
  the NK2 classes and NK2SkinButton now name the loader-bound targets.
- Shape only: showFileBrowser, NK2Config::write,
  NK2SkinButton::drawButton (380 -> 14), NK2TabItem::paintEvent and
  NK2WaitDialog::start (identical), do_found_lian1, VLRecentListItem
  ctor, readPackageInfo, string2img.
- Comments: two "broken tail call" artifacts (NK2TabItem::
  mouseReleaseEvent, NK2TabBar::rightbtnClicked) were off-by-8 slot
  addresses; the other "zero/crash slot" remarks are loader-filled
  imports. Code was already right.

Gate passes. Checked against the disassembly only.

## 2026-12-19: NK2 title buttons, exec result, store scan

opie-vendor `c196f3311`..`13a3c5c24`; notes 16 §100.
- Behaviour fix: NK2Dialog::exec(bool) resets the result code on both
  paths (the vendor's store is in a non-likely delay slot); ours only
  reset it for exec(TRUE), so reused exec(false) dialogs could return
  a stale result.
- Vendor quirk reproduced: MyToolBar::childButton has no null test on
  children() (unreachable: the toolbar always has children).
- Shape only: NK2 GetButtonImage/GetButtonTip/ButtonClicked/buttonNo/
  titleBarChild*/initUI and ctors, MyToolBar, ColorPanelButton,
  VLPainter::Rectangle, vleXiangLabel::mouseReleaseEvent, VLNodeItem,
  changePictureOrSymbol (all identical); NK2SkinButton::pixmap,
  prepar_fun_graph, newProject, Ellipse.

Gate passes. Checked against the disassembly only.


## 2026-12-19: exported palette, out-of-line dtors, condition shapes

opie-vendor `fce7e41d3`..`a06b5e5f7`; notes 16 §101. No behaviour changes.
- vlColorDialog uses the vendor's exported global `p_ColorArray` (same
  values) and clears its widget flags after SetCustomButtons.
- CTextLineBreak/CTextHorizontalLine destructors are out of line
  (GLOBAL) as in the vendor. NK2SkinButton's stays implicit because
  declaring it changes codegen elsewhere (documented).
- Shape only: NK2WaitDialog ctor, NK2SearchFileDialog::timerEvent,
  VLEDraw::redraw, VLNodeItem::setNode, makeLineLayout (all identical);
  VLMainWnd::initUI, pancal, Draw_diandeng.

Gate passes. Checked against the disassembly only.

## 2026-12-19: argument dataflow scan

opie-vendor `42c2a247a`, `2e2aa6740`; notes 16 §102.
- Behaviour fix: VLPkgBrowser::toProcSearchPkg passed the message text
  as the message-box button (vendor: QString::null, default "OK").
- Behaviour fix: Draw_qiege_and_jinshugan's four Chinese labels were
  UTF-8 bytes in our binary; the vendor's are GBK.
- No other argument or literal differences in the non-identical
  functions (remaining scan hits triaged as noise).

Gate passes. Checked against the disassembly only.

## 2026-12-19: constant-pool values

opie-vendor `a63f2b217`; notes 16 §103.
- Behaviour fix: six canvas-view constants had been read from the
  neighbouring pool entry (drag threshold and type-84 hit band 2.0, not
  22.523; slider and level clamps 1.0, not 0.00857; new_all_data
  defaults 0.1 and 1.0).
- A value-level scan of every FPU constant load in all functions now
  matches the vendor apart from fact_to_obj's shared tail.

Gate passes (output unchanged). Checked against the disassembly only.

## 2026-12-19: opcode-set scan

opie-vendor `9706b403e`..`13682ebfc`; notes 16 §104.
- Behaviour fix: Draw_xudianchizu's per-cell voltage label shows
  d240 / d256 (ours showed the pack total d240).
- Shape only: parseTagConfig (601 -> 63), readPackageInfo, update_v.

Gate passes. Checked against the disassembly only.

## 2026-12-19: runtime test on the noah-virt VM

opie-vendor `4af58a24c`; notes 16 §105.
- Behaviour fix: "create new experiment" crashed in new_all_data. The
  vendor's vldlk.cpp static initializer constructs the QString members of
  the canvas data arrays; ours had plain int arrays. The block is now
  defined in vldlk.cpp with typed records (initializer: same size and
  instruction count, IV-choice diffs only).
- Open: the tree libqpe does not draw VLE's custom title buttons (menu and
  tool icons); it never has. Vendor libqpe draws them with the same VLE.

Gate passes. Checked at runtime (VM screenshots against the vendor
VLE) and against the disassembly.

## 2026-12-19: libqpe custom title buttons (VM run)

opie-vendor `cb5e09d72`..`543e1d4a3`; notes 06 add124.
- Behaviour fix: np1000PaintButton passed nm + 1 as the custom-button
  width (a missed delay slot on a path wrongly believed dead), so VLE's
  title-bar menu and icons were drawn off-screen. Closes the open item
  from the previous entry.
- Behaviour fix: Global::setFileTypeToApp set tp only when b was true; the
  vendor sets it in a delay slot on both branches.
- Comment corrections: NMTBI helper strings (tail-merged, not corrupted),
  the ExtraOK mask, setDefaultBlueStormStyle's key, FirstUse's sp+280.

Checked at runtime: VLE editor, menus and an icon press are
pixel-identical to the vendor on the full tree stack.

Harness corrections (np1501 `9b21849`, `d226de1`): the VM must run with
`model=np1501` (320x240), and apps started by hand need `HOME=/` (with
`HOME=/root` the theme palette is all black). Re-run with both: still
pixel-identical, vendor vs tree (7/7).

## 2026-12-19: QPEDecoration::region custom-button positions

opie-vendor `33883cdba`; notes 06 add125.
- Behaviour fix: the ExtraL..ExtraO title-button regions also subtract the
  ExtraL..ExtraO interval widths (vendor s7/s8/s2/s1, previously noted as
  never read). Ours stopped at ExtraK, so those buttons sat too far right
  when a widget set the intervals.
- Shape only: named QRect locals (frame now equal, 552), ExtraOK as the
  vanilla Minimize body, constant-index sums. fdiff 3536 -> 2816 lines.

Checked against the disassembly (ExtraL..O are not reached by VLE's eight
buttons), and at runtime for no regression: 10 VLE screenshots, including
menus, icon taps and Help, pixel-identical to the vendor.

## 2026-12-19: QPEDecoration::paint caption gate, eventFilter shape

opie-vendor `834e3c75d`; notes 06 add126.
- Behaviour fix: paint always draws the title caption; the vendor dropped
  the vanilla `titleWidth > 0` test (it still calls getTitleWidth and
  discards the result). Ours skipped the caption on narrow windows.
- Shape only: paint builds rect/tbr after drawPixmap (size now equal);
  eventFilter's Minimize QCop block, QPoint scope and Close tooltip order
  (frame now equal; fdiff 284 -> 102).

Checked against the disassembly, and at runtime for no regression (10 VLE
screenshots pixel-identical to the vendor).

## 2026-12-19: helpExists() always TRUE; decoration sweep

opie-vendor `bb5ffdc1e`; notes 06 add127.
- Behaviour fix: QPEDecoration::helpExists returns TRUE unconditionally,
  as the vendor's single epilogue does (it still caches the lookup). Apps
  without <argv0>.html, e.g. SciCal, now show the ? button and place their
  custom title buttons as the vendor does. Checked at runtime (SciCal).
- NMTBI drawButton: the cache-key "pressed" digit needs MouseOver and
  Clicked (cache identity only).
- Comment corrections: "1accept()" is SLOT(accept()); region uses the
  intact needsOk strings.
- The rest of the decoration cluster was reviewed as codegen-only.

## 2026-12-19: libqpe triage after the decoration fixes

Notes 06 add128/add129 (no code change). qwsEventFilter was re-read path by
path against the vendor decompile: equivalent. Across the 177 non-identical
libqpe functions, 161 have identical call, virtual-slot and constant
multisets. The other 16 differ only by template inlining or duplicated
blocks (checked individually). Checked against the disassembly only.

## 2026-12-19: qpe / libopie triage

opie-vendor `213ed16ed`; notes 06 add130. Multiset triage of qpe,
libopiecore2, libopiemm2 and libopiepim2: no behaviour differences found.
Shape only: qpe powerChange closes /proc/jz/rtc in each arm after the
ENABLE test, and usbChange resets cmd in each arm (vendor delay-slot
load). Checked against the disassembly; qpe boots on the VM with the
same screens as the vendor.

## 2026-12-19: VLE model array size

opie-vendor `22b7cfd15`; notes 16 §106.
- Behaviour fix: VLE's model array `a` is 2008008 bytes (501 x 501
  doubles), as in the vendor (0x1EA3C8, earlier misread as 2000008). Ours
  was 8000 bytes short, so solver rows near I = 500 overflowed into the
  next global. initGlobalVar is now IDENTICAL (normalised).

Gate passes. Checked against the disassembly; VM screenshots identical
(the overflow path itself is not exercised).

## 2026-12-19: rmanager multiset pass

opie-vendor `3ee628dc8`; notes 15 "Multiset pass 2026-12-19".
- Behaviour fix: NMFileView::currentItemChanged saves state 1 (/mnt); the
  store is in a branch delay slot. Corrects the earlier "never saved" note.
- Shape only: sizeString, privateLaunch, paste, and several small functions
  are now multiset-equal; identical 239 -> 242 of 317.

Checked against the disassembly; VM screenshots (browse, copy, paste) are
identical to the vendor's.

## 2026-12-19: .rodata string sets; VLE without -rdynamic

opie-vendor `30b3ec44b`, `46d176cd8`; qt-2.3.10 `74d59a4`, `b2db4e1`;
notes 05 "String-set pass", 06 add132, 15, 16 §107.
- New check: fdiff normalises addiu immediates, so changed literals were
  invisible. Comparing the `.rodata` string sets (vendor vs ours) found:
- Behaviour fix: libqpe writeResumeAt writes `/Settings/resumeat`, the
  file the vendor opiealarm reads (ours wrote `/var/run/resumeat`).
- Behaviour fix: qpe's FirstUse settingsTable is empty in the vendor
  (.bss), so the first-use wizard launches no setup app.
- Behaviour fix: libqte's default application font is `"noah"` 16.
- Debug-output/shape: VNC discardClient message; qcopReceive x2 use
  `qstrcmp(lit, ..)`; rmanager isLib uses `qstrncmp("lib", ..)`.
- VLE is linked without `-rdynamic`, as the vendor is (exports now a
  subset of the vendor's: 1651 of 1664; the 13 extra are called only from
  uncalled vendor code). Most "symbol-less" vendor functions are uncalled
  globals. Added the dead VLEMainWindow::procInsertPicture (0x51c2cc);
  the other dead vendor code (NK2MessageBox about/aboutQt, CTextEdit
  rich-text export, CTextImage ctor, NK2_HLS debug dumps) is documented,
  not rebuilt. mipsdis.py/fdiff.sh fall back to `.symtab`.
- Remaining string differences are assert paths, suffix merging and
  bytes glued to neighbouring strings.

VLE gate passes. VM (model=np1501, HOME=/): the 10 VLE screenshots are
identical to the vendor's with the new libqte, libqpe, qpe, rmanager and
VLE (images tree1219g, tree1219h).
Note: usrdisk.img has a "学习" directory dated 2026-12-19 07:38 from an
earlier test session; left in place.

## 2026-12-19: SciCal re-check

opie-vendor `33806fa17`; qt-2.3.10 `ee1abb2`; notes 14 "VM run, startup
crash, shapes", notes 05 "Glyph bearingy".
- Behaviour fix: our SciCal crashed at startup on the VM (also at HEAD):
  NK2Calculator's ctor did not clear pSciPage/pSimplePage, so the page
  switch used a garbage pointer. Also the base flags (f | 0x4001) and the
  Escape QAccel member (the dtor deleted an uninitialised pointer).
- Behaviour fix: the scientific page's "2nd" indicator starts hidden.
- Behaviour fix (libqte): glyph bearingy rounds up; text with a
  fractional bearing was one pixel low in every app.
- Shape: unrolled picture/button setup, mode slots, NK2SimpleCal ctor,
  CalcStr2Double*, libsciparser unsigned char types. libscical identical
  213 -> 233 of 312.
- fdiff: new `FD_DATA=1` option also normalises data offsets off a GOT
  page register (default output unchanged).
- Correction: notes 14 called NK2LineEdit::keyPressEvent "verified
  identical"; it is not (call-set differences remain).

difftest, run-diff and fmt-diff pass. VM: SciCal (9 screens) and VLE (10
screens) pixel-identical to the vendor (image tree1219t).

## 2026-12-19: SciCal libraries, natural-source round

opie-vendor `583dbb361`, `c7fbdd1f9`, `21b958e4c` (libscical) and the libsciparser
commit after them; notes 14 "Natural-source round, 2026-12-19".
- libscical 280 of 312 functions identical with `FD_DATA=1`; libsciparser 10 -> 50 of
  62. The rest are register allocation, scheduling, layout, cross-jumping or
  temporaries' slots (listed in notes 14).
- Behaviour fixes, libscical: FormulaButton iCalCurKey order, simpleCalGetInputValue
  0.0, execCalc -0, dealFuncBtnGrp state, displayErrorMessage clamp, playResultSound
  buffer, simplecaDigitDelKeyProcess tables, angle menu x 257, dealConvBtnGrp flag
  reset, dealmemoryBtnGrp MR loop (old F5 deviation), execOptCalc/CalKeyTransC/S types.
- Behaviour fixes, libsciparser: CalcExp(-inf) error code; CalcStr2Double skips the
  apostrophe, takes '/' as an exponent marker, and has no exponent cap.
- Reproduced instead of deviating: intopost's unmatched-')' OOM crash (round 7 kept a
  deviation), strtoin's unchecked s[-1] read, CalcStr2Double's 16-bit exponent loop.
- Corrections: the old NMTagButton::drawButtonPixmap "VERIFIED identical" was wrong at
  the time (it is identical now); the libsciparser "Approximate" list in notes 14 was
  stale and is marked superseded.
- Tests: new gen-parse-cases.py (3534 parser expressions incl. formula mode), str
  corpus with ' and / (7855 cases); both identical to the vendor under qemu.

Not yet run on the VM.


## 2026-12-21: libqpe remaining functions, vendor build paths

opie-vendor (uncommitted at the time of writing); notes 06 add133.
- New opt-in `library/vendorpaths.mk`: builds with the vendor's two Qt
  header paths and RPATH in a bwrap mount namespace (nothing created on
  the real filesystem). The default build is unchanged.
- Behaviour fix: qembed_findImage returns the image by value, as the
  vendor's does. Ours leaked a new'ed QImage per lookup. Exports now
  identical.
- Identical: Np1000_mmc_fat_check, getNp1000BattryPower,
  setFileTypeToApp, NMTitleButtonsInterface ctor, and 15 path-only
  functions. Function order searched in applnk, qpeapplication,
  datebookmonth and global. Identical 1817 -> 1846 of 1897; 16 more
  differ only in absolute data offsets.
- The other 35 are commented in the source: template inlining
  (derefAndDelete, QMap insert), tail duplication, block order, register
  choice. emu.py: 0 mismatching outside the derefAndDelete sites;
  removeLru checked by hand; negative controls detected.

VM: launcher and app screens (16) pixel-identical to the vendor; key
input screens within the vendor's run-to-run variation.

## 2026-12-21: qpe (core/launcher) corrections to earlier entries

opie-vendor d6f3f7f53; notes 06 add135. Disassembly level.
- add45 / add45c were wrong to remove functions as "no vendor symbol". The
  vendor qpe is stripped and exports only referenced functions, so dead
  functions have no symbol but are still present (found by .pdr content
  match). Restored: ServerApplication::checkMemory/recoverMemory/isStarting,
  Server::cardInfoString/postDirectAccess, ServerInterface::dockWidget,
  DocumentList::start, QCopBridge::closeOpenConnections,
  ChargeWidget::setChargeState (name ours), Launcher::aboutToAddBegin/End
  out of line, empty showLoadingDocs/showDocTab, and a dead global
  gbkMessage copy in nmqshutdown.cpp.
- add22's decode of the gbk helper ("np1000_gbk") missed a QString copy
  constructor and an operator=. The vendor body is `QString str = s;
  str = codec->toUnicode(s); return str;` (launcher.cpp and serverapp.cpp,
  now identical).

## 2026-12-21: re-sweep with the fixed strict fdiff; engspirit .pdr; VLE uncalled code

Strict sweep (`FD_STRICT=1 FD_DATA=1 fdiff.sh`; vendor dynsym T/W minus
crt symbols, intersected with ours) of the libraries and apps. Every
component matches its latest recorded number except:
- libsciparser 49/59: `factorial` really differed (the vendor returns
  0.0); fixed in opie-vendor `b9fe5f367`.
- VLE 1075/1291 T (1439/1660 T+W): notes 16 §108's final row (1076) was
  stale after `9deb0101d`; corrected there.
- rmanager 294/316 (notes 15): supersedes "identical 239 -> 242 of 317"
  in the 2026-12-19 entry above.
- libqte 11042/11295. libopiecore2 727/752, libopiemm2 180/182,
  libopiepim2 1123/1151 (higher than the notes 06 add130 counts). The
  libopie2 rebuild ignores DESTDIR and overwrites opie-vendor/lib in place.

engspirit (opie-vendor `12131c072`, notes 17): the vendor's 18 extra .pdr
records are discarded QGList::count() comdat copies, one per unit that
includes <qlist.h>; the 116th object is modelled as a unit containing only
that include. .comment identical, .pdr the vendor's size, allocated
sections unchanged.

VLE (opie-vendor `66bc63202`, notes 16 §113): uncalled vendor functions
reconstructed where their declarations leave the rest of VLE unchanged
(NK2InputDialog statics, NK2Window/NK2SpinBox/NK2Table/NK2MultiLineEdit
ctors); NK2MessageBox and NK2SkinButton ones dropped because their header
declarations change register allocation elsewhere. Finding: the vendor
compiled moc output as separate units at the end of .text.

Checked against the disassembly only; no VM run for these changes.

## 2026-12-22: re-sweep with fdiff.sh comparing branch lines (np1501 1997e8e)

Every component rebuilt from the current tree (opie-vendor 490a7eb66, qt-2.3.10 0fdbd1b;
libmplayer as built, `make -q` up to date) and swept with the strict fdiff (`FD_STRICT=1
FD_DATA=1`), and, on the same binaries, with the previous fdiff.sh (1997e8e~1). Set: vendor
dynsym T/W minus crt symbols, intersected with ours, unless the component's own convention
is given. "Was" = the old fdiff on today's build; it reproduces every recorded count except
libopiecore2 (+2, tree changes since 12-21).

| component | recorded (where) | now | delta |
|---|---|---|---|
| libqte | 11042/11295 (README) | 11025/11295 | -17 |
| libqpe default / vendor-path | 1844, 1859 /1897 (notes 06 add137) | 1836, 1850 | -8, -9 |
| bin/qpe exported | 624/677 (notes 06 add140) | 621/677 | -3 |
| bin/qpe unexported, static init | 124/135, 74/75 (add135-add138) | 123/135, 74/75 * | -1, 0 |
| libopiecore2 / mm2 / pim2 | 727/752, 180/182, 1123/1151 (README) | 729, 180, 1122 | +2, 0, -1 |
| libnm, libnmdesktopbase, libnmturnon | 583/609, 24/24, 83/89 (audit 12-21) | same | 0 |
| librecorder, libmadplayer | (no count) | 16/26, 50/229 | 0 |
| libscical | 280/312 (notes 14) | 278/312 | -2 |
| libsciparser, SciCal | 50/59, 2/2 | same | 0 |
| libSysThread, libspeakword, libTTS | 12/12, 15/17, 73/82 (notes 21) | same | 0 |
| libDictQuery{Server,Client}, libCaptureWord, libDictSetup, libreadafter | 23/23, 32/32, 36/37, 34/34, 59/60 | same | 0 |
| libNETEngine_EC / _CE (statics included) | 42/43, 45/46 (notes 21) | 41/43, 44/46 * | -1, -1 |
| libnmui (VENDORPATHS=1) | 255/263 (notes 22) | 254/263 | -1 |
| libpcre | 25/25 | 25/25 | 0 |
| libfreetype exported / minitype driver | 272/278, 27/34 (notes 24) | 270/278, 25/34 * | -2, -2 |
| libmplayer exported | 1157/1214 (README) | 1154/1214 | -3 |
| libmplayer statics (staticcmp.py) | 2736/2778 (notes 25) | 2682/2778 ** | see below |
| libbluestorm, libtheme (VENDORPATHS=1) | 21/21, 184/185 (notes 40) | same | 0 |
| VLE T (T+W) | 1074/1291 (1439/1660) (notes 16 §113) | 1066 (1431) | -8 |
| rmanager | 294/316 (notes 15) | 293/316 | -1 |
| engspirit T (T+W, VENDORPATHS=1) | 2207/2211 (4349/4353) (notes 17) | 2206 (4348) | -1 |
| cedict, gradedic, ancientchi, newtech, oxforddict | 219/224, 199/202, 199/200, 219/220, 124/126 | same | 0 |
| newecdic | 226/230 (notes 20) | 224/230 | -2 |
| standingdic | 169/169 (notes 27) | 168/169 | -1 |
| unexported of the dictionary apps | 56, 68, 73, 59, 62, 69, 21 (all) | all identical * | 0 |

\* Counts compared by address range (FD_ADDR1/FD_ADDR2: statics, unexported functions,
static-init triples) with branch targets taken as offsets from the range start. fdiff.sh
itself prints in-function targets as an offset from objdump's nearest label; in a stripped
vendor binary a static function has no label, so the offset is from the previous exported
symbol, and every branch of such a function differs. With fdiff.sh as committed: bin/qpe
unexported 79/135, static init 50/75; libNETEngine EC 37/43, CE 35/46; driver statics 8/16;
dictionary apps' unexported 37, 44, 50, 38, 38, 47, 12; libnmui's two signal handlers 0/2.
The same labelling makes our crt start code `_ftext` differ in bin/qpe (local labels in ours).
Exported functions are not affected (every exported difference below is real in the code).
Proposed fdiff.sh change (not made): normalise a target inside the compared range to its
offset from the range start, and an outside target to its dynsym name or a placeholder.

\*\* libmplayer's tools/fdiffa.sh has not passed the stop address since np1501 e0c4a90 (its
sed expects `python3 $D "$1" "$2"`; fdiff.sh now leaves `$2` unquoted), so mipsdis printed 64
instructions and long statics were compared only in part; the tool as is gives 2747 today.
With the stop address restored (scratch fdiff copy): 2683 identical, 80 addr-only, 15 differ
(old fdiff), 2682/80/16 with branches (demux_mkv_control: `beq` operand order).

Functions that went from identical to differing (57 distinct), by kind:
- Operands of a `beq`/`bne` swapped (the same test): 45: all 17 of libqte, the 9 of libqpe
  (8 in both builds, DayItemMonth::paint in the vendor-path one), libmplayer 3 (+
  demux_mkv_control static), libfreetype 2 (driver), VLE 7,
  newecdic procWordListClicked, standingdic CBListWnd::event, libnmui lastDir, libopiepim2
  OPimContactAccessBackend_VCard::createVObject, libNETEngine unzip_mixedstring (two .text
  bytes differ, not one: notes 21's "ReadFlagAndINT byte only" was wrong), qpe
  Server::prepareDirectAccess (unexported).
- Same behaviour, different source shape (11): libTTS AiTTS/ivTTS_Get/SetAttrs (`move s3,a0`
  before the branch vs in its delay slot; notes 21); libscical checkMemoryDisplay (if/else
  arms swapped: vendor branches on `dMem == 0.0` to the "" arm, i.e. `if (dMem != 0.0)
  "M" else ""`) and playResultSound (vendor jump-threads the three constant `snd` arms past
  the `snd != -1` test); qpe Launcher::destroyGUI and VLE VLPackage::getItemListByNode
  (`if (p) delete p; p = 0;` against `if (p) { delete p; p = 0; }`); rmanager
  NMShiftLabel::moveText (`bgez` vs `beqz` on a path where dx <= 0); newecdic
  NECPropertyWnd::initWordList (`blez` vs `beqz` on an unsigned byte); engspirit
  Back_DepositArea::clack_depo_down (-O0: the vendor branches to the jump over an else
  block, ours straight to its target).
- Logic difference (1, not fixed): core/launcher/launcher.cpp Launcher::cardMessage. For a
  `setMouseMount(QString)` message whose argument is neither "on" nor "off" the vendor does
  NOT call Global::OpenLEDLight_One(-1): `bnez s0,+0x2bc` at +0x5d8, with s0 = the result of
  `s.lower().compare("off")`, jumps past the call at +0x2a8, like the keyboard and net
  branches' mismatch return. Ours calls it (the source comment's "quirk 3" states the
  opposite of the vendor code).
- Also found: fdiff/mipsdis decode no string shorter than 2 characters, so a swapped "" /
  "M" pair (checkMemoryDisplay) is invisible to the string notes.

Checked against the disassembly only; no VM run. Builds left as the default builds
(libnmui, engspirit, libtheme rebuilt without VENDORPATHS afterwards, byte-identical to the
first default build; libqpe default last; libopie2 rebuilt in place in opie-vendor/lib).
