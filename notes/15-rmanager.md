# rmanager (NP1501 file manager) reconstruction

**Status 2026-12-19: 296 of 315 common functions compile identically to the vendor's**
(fdiff `FD_STRICT=1 FD_DATA=1`; 251 before the matching-compile pass). Seven of the eleven
classes are fully identical. See "Matching-compile pass" below; the older sections describe
the earlier behaviour-level reconstruction and are corrected there.

**2026-12-23: 304 of 320 identical** (every named function, C1/C2 and D0/D1 counted, resolved
addresses and strings compared; 296 with the same count before). No behaviour changed.

- The file view matches in the upstream Opie forms, as libnmui's copy does (notes 22): `if ( ( i =
  firstChild() ) == 0 ) return; while ( i )`, `fl += path`, `fl.count() < 1`, the unused `cmd` and
  `int err`: NMFileView::rename, del and chPerm, NMResultView::chPerm. NMShiftLabel::moveText tests
  the direction and the edge in one condition.
- NMFileView::paste is a `switch` on the paste mode (2025 differing lines before, 832 now, all in the
  order of the message box blocks at the end and the stack slots of their temporaries).
- Left, all with the same behaviour: copy, cut, selectAll and the destructor (the inlined list
  destructor), itemClicked, currentItemChanged (the vendor keeps two copies of one block), lastDir,
  launch (the place of `return -1`), privateLaunch and the constructor (registers, order), paste.
  NMFileBrowser::init differs only by an unnamed static in the comparison.

Vendor binary (read-only): `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/rmanager`
(300 KB, stripped, EXEC; text 0x346c0 bytes). NEEDED: libqpe.so.1, libopiecore2.so.1,
libnmui.so.1, libfreetype.so.6, libqte.so.2, libstdc++.so.6, libm.so.6, libgcc_s.so.1, libc.so.6.
Exports: 351 dynamic FUNC/OBJECT symbols (C++ names, executable with exported classes).
[Audit 2026-12-15: not reproducible. `nm -D --defined-only` gives 352, or 346 excluding the 6
ABS symbols.]

**Independent audit 2026-12-15** ([../audit/2026-12-15/rmanager.md](../audit/2026-12-15/rmanager.md), partial):
NEEDED, imports (461/500) and the callee check (310/228/82) reproduce, and all 82 are
size-differs. The reconstruction is further from the vendor than this note says. **LOGIC
differences found:**
- **moc tables differ.**
  - NMFileView toRootDir/textViewActivated/textViewDeactivated and NMFileBrowser::toRootDir are
    *signals* in the vendor.
  - NMFileBrowser and NMSearchResult have `showTip(const QString&)`/`hideTip()` *slots* in the
    vendor. Ours declares plain methods, so `connect(…, SLOT(hideTip()))`
    (nmfilebrowser.cpp:119-120, nmsearchresult.cpp:115) fails at runtime.
  - NMResultView is missing the lostFocus/textViewActivated/textViewDeactivated signals.
  - NMFileSearch is missing the setSearchDir slot.
- **Translation context:** ours calls `QObject::tr`; the vendor uses the class `tr`.
- **Dialogs:** the vendor caches one rename/new-folder/search dialog with parent = `parent()` and
  shows it with `showMaximized()`. Ours creates a new dialog per call with parent = this and uses
  `show()`.
- **NMFileView file operations:**
  - cut/copy keep only the first selected item, set the paste-available byte and emit
    `NMSelectionChanged(TRUE)`.
  - paste (fully decoded, vendor 0x424184):
    - self-paste is refused;
    - same-directory copy adds a "复件_" prefix, and same-directory cut is a no-op;
    - the `mv`/`cp` destination is the *directory*;
    - "No" aborts the whole paste;
    - exit code 256 shows "磁盘空间不足!";
    - the clipboard and mode are cleared afterwards.
  - del: `rm -rf "P";sync`, no removeItem, endDeleting emitted twice on failure.
  - endCreating: the folder is created only if `result()==Accepted`. On failure the caption is
    the folder name and the text is "Folder creation failed!".
  - endRenaming: result() check; caption "Rename file".
  - search: connects `fileChanged`→`treatFileChanged`, which loads the clipboard.
  - itemClicked: a second tap opens; a single tap opens only "..", /mnt/UsrDisk and /mnt/mmc.
  - currentItemChanged: a button-enable state machine.
  - selectAll: files only.
  - setDir: calls setSorting(0,TRUE).
  - setNameFilter: calls updateDir.
  - resizeEvent: also subtracts columnWidth(2).
- **NMFileBrowser::ButtonClicked:** actions are gated by the enable bytes; "删除中…"/"粘贴中…"
  tips are shown; `sync;cat /proc/jz/ssfdc` runs after every button.
- **Triage leads (not verified):**
  - NMDirectoryCreate::procOK validates the name;
  - NMFileItem::rename asks before replacing;
  - NMFileSearch shows progress texts;
  - `%08d` sort key;
  - pclose;
  - NMFileBrowser::init "TRUE"/"FALSE".
- `NMFileTypeIconSet` has a vtable in ours; the vendor class has no virtual dtor.

Source: `opie-vendor/noah-apps/rmanager/` (branch `noah-libs-work`). Build: `make rmanager`
(MIPS toolchain on PATH); `make partial` (librmanager-partial.so, for classes built so far);
`make check VENDOR=<vendor rmanager>` (NEEDED and exports).

## Function-order pass 2026-12-20 (rmanager)

Goal: match the order in which g++ 4.1 emits each vendor object's functions, because the
register-allocation and scheduling tie-breaks of every function depend on what was compiled
before it. Result: 296 of 316 common functions identical (copyFile is new in the set), the
same count as before. The line total over the differing functions fell from 1989 to 1898.
`make check` is now fully identical: NEEDED and exports.
Update (same day): qt-2.3.10 `QString::unicode()` changed to the vendor's if/return form (proved
by engspirit's -O0 copy; a net gain of 33 identical functions over the libraries and apps). For
rmanager it costs 2: 294/316 (NMFileView::cut 0 -> 14, the NMFileView/NMResultView destructor
copies trade s0/s1 again: register-allocation ties, no logic change).
Re-sweep 2026-12-22 (fdiff.sh with branch lines compared, np1501 1997e8e): 293/316 (NMShiftLabel::moveText: `bgez`
where ours has `beqz`, on a path where dx <= 0, so the same test).

Source layout (changed):
- `filebrowser.cpp` holds NMFileView, NMFileBrowser and NMFileItem, and `searchresult.cpp`
  holds NMSearchResult, NMResultView and NMResultItem. Each is one translation unit, as in
  the vendor build and in Opie's filebrowser.cpp. They replace `tu_filebrowser.cpp`,
  `tu_searchresult.cpp` and the six per-class .cpp files. The per-class headers stay. Older
  `file:line` references in these notes (nmfileview.cpp, nmfilebrowser.cpp, nmfileitem.cpp,
  nmsearchresult.cpp, nmresultview.cpp, nmresultitem.cpp) point into the pre-merge files.
- Functions of the three classes interleave in the merged files: the order cannot be had
  with per-class blocks. The definition order is the result of a search, not the vendor's
  source order, which is not recoverable.

Method:
- Each unit was split into top-level definitions, recombined in a candidate order, compiled
  at -O2, and the .o layout order compared with the vendor address order (LCS). The search
  was an insertion-move hill climb over real compiles (about 1 s each).
- The engspirit cgraph model (cgsim.py) predicts our own -O2 emission order exactly, but it
  cannot predict a reorder: the inliner's clones are the newest cgraph nodes.
- Start orders, unit 1: current source order 38/72; vendor address order as source order
  32/72; vendor order REVERSED 51/72. The reversed order is expected, because the callers-DFS
  starts from the newest node, which is the last definition.
- Final: unit 1 69/75 in place, unit 2 67/70 (both local optima of the search). Still out of
  place: unit 1 NMFileItem::privateLaunch, NMFileBrowser::ButtonClicked, NMFileItem::rename,
  NMFileView::endRenaming, getFileType and cd; unit 2 NMSearchResult::pcmciaMessage and
  NMResultItem::rename. The vendor calls privateLaunch and rename directly (GOT calls from
  launch and endRenaming), so nothing in the binary explains their position.
- Unexported vendor functions are listed in `.pdr` (file offset 0x47890, 0x33a0 bytes,
  32-byte records, first word = address; 377 entries). This is how the dead code below was
  found.

Order changes code (per-function strict fdiff lines, before -> after):
- NMFileView::lastDir 95 -> 8, selectAll 70 -> 22, del 151 -> 85, copy 19 -> 5.
- NMFileView D1 46 -> 0.
- Worse: NMResultView::lastDir 8 -> 72, NMFileItem::privateLaunch 38 -> 66, NMFileView D0
  0 -> 32, NMResultView D1 0 -> 46. These are s0/s1 swaps in the inlined
  QValueList loops and spill-slot numbering; they move between functions and between the
  D0/D1 copies when anything else in the unit changes.

Dead vendor code, now reproduced (nothing calls any of it; behaviour unchanged).
Instruction-identical by address unless noted:
- unit 1: NMFileView::copyFile (exported; the upstream FileView::copyFile) and
  NMFileItem::drawThumbnail (upstream FileItem::drawThumbnail, call for call).
- unit 2:
  - NMResultView::setShowHidden/setShowSymlinks/setShowThumbnails (stores only).
  - NMSearchResult::firstChild/nameFilter/cd/isMultiSelection/isSelected/setNameFilter/setDir
    (forwarders to m_pView, like NMFileBrowser's).
  - NMResultItem::getFileSize/getFileDate (as NMFileItem's) and drawThumbnail.
  - NMResultItem::isLib and ::rename in the UPSTREAM FileItem form: rename has no
    leading-dot test, no replace prompt and no sync, and also forbids '$'. isLib still
    differs by 5 lines and rename by 290 (314 vs 317 instructions, same calls; scheduling).
- `make check` exports are identical with these: the vendor-only NMResultView::nameFilter/
  setNameFilter exports exist because the dead NMSearchResult forwarders call them.
- Each unit also has one empty, unreferenced function whose name is not recoverable
  (0x40e330, after NMFileBrowser::setMultiSelection; 0x42ca88, after
  NMResultView::setMenuKeepsOpen). Not reproduced.

Tried without gain (lead 2 and lead 3):
- Include order: hoisting all includes into one block in the same order gives identical
  code. Opie filebrowser.cpp's include order makes it worse (295; del 85 -> 151, selectAll
  22 -> 70). There is no other evidence for the vendor's include order.
- paste rc check: `rc == -1` first, `rc != 256` first, early `return` on rc == 0 and a flat
  form give 1186 or 1500. Writing the replace-prompt arm positive-first gives 1272.
- chPerm x2: the residue is the inlined ~QString deleteSelf block, laid out cold in the
  vendor and inline in ours; no source form found.

Corrections to earlier notes:
- "copyFile ... documented, not reproduced" and "drawThumbnail ... not reproduced": both are
  reproduced now, because they are part of the vendor units' call graphs.
- The three vendor-only exports listed under Status are gone (exports identical).
- The 2026-12-19 note that the tu_*.cpp include order "made the NMFileView D0 and the
  NMResultView D0/D1 destructors identical": those flips are unit-wide tie-breaks. With the
  merged order, NMFileView D1 and NMResultView D0 are identical, and NMFileView D0 and
  NMResultView D1 are not.

## Matching-compile pass 2026-12-19 (rmanager)

Goal: rebuild the sources so each function compiles to the vendor's machine code. The
flags are `-O2 -fno-exceptions -fno-rtti -DQWS -w`, confirmed empirically: the -O2 build
matches 283 functions in the first sweep. Comparison mode is `fdiff.sh` with
`FD_STRICT=1 FD_DATA=1`. Plain mode reports false differences on data offsets (moc tables,
`lwc1` float constants). Over 315 common T/W symbols, 251 were identical at the start and
296 are now.

Translation units (new finding):
- The vendor compiled **NMFileView, NMFileBrowser and NMFileItem as one object**, as Opie's
  filebrowser.cpp does. Their functions interleave in the binary, e.g. NMFileItem::key at
  0x4117dc sits between NMFileView::copy and ::cut. **NMSearchResult, NMResultView and
  NMResultItem** were a second object. The moc code was separate objects, linked after
  everything else (0x43d690 on).
- g++ 4.1 register-allocation and scheduling tie-breaks depend on the whole unit. Several
  functions flip when an unrelated function in the same unit is edited; this is the "lastDir
  got worse without being edited" effect noted earlier. `tu_filebrowser.cpp` and
  `tu_searchresult.cpp` now `#include` the per-class .cpp files in the vendor grouping
  [2026-12-20: replaced by the merged filebrowser.cpp and searchresult.cpp, see above]. That
  made the NMFileView D0 and the NMResultView D0/D1 destructors identical.
- The two vendor units come from different build trees: the qvaluelist.h `__FILE__`
  strings name two different `.../np1500/source/qt-2.3.10/...` checkouts.

Corrections to earlier notes:
- "Dialog base flag byte at +0x30, not recovered" (table rows for nmdirectorycreate,
  nmfilerename, nmsearchresult, nmfilesearch) is **QWidget::qt_vendor_reserved** (qwidget.h,
  public bool at +48), set to TRUE:
  - The rename, new-folder and search dialogs construct `NMQDialog(..., TRUE)` (hasTaskBar).
  - NMSearchResult::init stores it directly, after setWFlags (0x436800).
- NMFileItem::rename returns FALSE for forbidden characters, a leading dot and a rename(2)
  failure; the 否 answer returns TRUE.
- NMFileView::selectAll has only **one** dead local, a QStringList (line 676 says QString +
  QStringList). The second `operator new(12)` is the list's sentinel node.
- NMFileSearch::showResult clears the result view **every time**, including right after it
  creates the dialog: the create path jumps back to the clear() call at 0x42c924. Earlier
  notes say "on re-search". No visible difference.
- NMResultView::lastDir also copies `last()` into an unused local (the generateDir argument
  of the NMFileView version, without the call).
- `sizeof(NMFileRename)` is 244, from `operator new(244)` in NMFileView::rename at 0x41334c.
  There is one more trailing word, which no function touches.
- NMFileView::del: the rm-failure path `break`s into the loop-exit endDeleting(), which is
  why that call happens twice. Behaviour is unchanged.
- NMFileView::rename keeps the item only in m_itemToRename and re-reads it after each call.
  The dialog opens only when exactly one item is selected.
- "Stack slots: NMFileSearch::search" (remaining-differences list) is resolved. The QRegExp
  and the `[%1%2]` string are temporaries in the replace() call.

Source-form lessons (g++ 4.1, this code base):
- The vendor puts the positive or short arm first, `if (x) A else B`. Block layout depends
  on the written polarity; examples are the ctors, generateDir, showResult and key().
- A reversed stack-slot order means the vendor passed temporaries as call arguments
  instead of named locals: gbkString/tr in warning(), and `new QPixmap(qpeDir() + ...)`.
- Iterating with a typed `NMFileItem*` instead of `QListViewItem*` changes the loop shape.
- A scoped block or an early `return` changes where destructors are emitted: the
  privateLaunch `line`/`unused` scopes, and the selectAll early return, which has its own
  dtor copy.
- A `uint` argument to `sizeString(double)` gives the cvt.d.w + 2^32 fix-up; there is no
  explicit int/negative test.

Remaining (19 functions, all register, spill-slot, scheduling or block-layout ties):
- The QValueList inline clear/remove "move s0,s1" register pattern: both lastDir functions,
  both del functions, copy, selectAll.
- NMFileView::paste (1186 lines): the -1/256 warning blocks are laid out the other way round
  and the prompt blocks are inline (cold in the vendor). The rc-check form that matches the
  vendor's temporary slots makes the rest worse.
- privateLaunch x2: only spill-slot offsets differ, because the unipk-arm `&fileInfo`
  temporary is numbered last.
- launch x2 (-1/~AppLnk block placement), chPerm x2 (dead QString dtor out of line),
  currentItemChanged (crossjump merge), itemClicked, the NMFileView ctor (shared_null hoist),
  rename (count test register), NMFileView D1 and NMFileItem launch.

## Status

Status: all 11 classes and `main` are reconstructed as source and the executable links over the
vendor libraries. Behaviour is reconstructed from the decompile and disassembly; many bodies are
approximate (see RE below). Runtime testing was not possible (QWS and the device are needed).

| class | exports (vendor) | files | commit (opie-vendor) | state |
|---|---|---|---|---|
| NMFileItem | 13 | nmfileitem.{h,cpp} | 26244056a | body reconstructed; privateLaunch owner window RE |
| NMFileTypeIconSet | 6 | nmfiletypeiconset.{h,cpp} | 26244056a | reconstructed (icon lookup RE for empty name) |
| NMShiftLabel | 13 | nmshiftlabel.{h,cpp} (moc) | 7228d3f2a | reconstructed |
| NMFileRename | 21 | nmfilerename.{h,cpp} (moc) | 7228d3f2a | reconstructed |
| NMDirectoryCreate | 19 | nmdirectorycreate.{h,cpp} (moc) | ccbb7b8a7, 2600e78a8 | reconstructed; procOK empty test isNull()||isEmpty() (0x4299d0) |
| NMResultItem | 8 | nmresultitem.{h,cpp} | e526a8203, ea939b0f5 | privateLaunch = NMFileItem ipk/unipk; ctor/sizeString reconstructed; key verified behaviour-equivalent to the vendor (fix pass round 4); isExecutable() inline added |
| NMFileSearch | 21 | nmfilesearch.{h,cpp} (moc), nmtreattype.h | 733450395, 24eed637f, 2600e78a8, ea939b0f5 | reconstructed; S1 tables (2 slots + 3 signals); showResult re-search clears the result view (vtable 139, 0x42bf40); search decoded (0x42a600) — the memset/strcat/gbk lead is a dead 100 KB accumulation buffer |
| NMSearchResult | 41 | nmsearchresult.{h,cpp} (moc) | c6b34ffc2, 24eed637f | reconstructed; S1 tables (17 slots + 3 signals — the SLOT(hideTip()) connects); vtable slot 139 call and dtor order RE |
| NMResultView | 36+3 | nmresultview.{h,cpp} (moc) | cef219562, 24eed637f, 2600e78a8, ea939b0f5 | showFileMenu fully decoded (0x42dfe0: no item → no menu; icon+text items; dead-slot connects), chPerm decoded (dead selected-paths list; no chmod), setDir/lastDir exact (QValueList value-remove semantics, no +0xc8 writes); S1 tables (14 slots + 7 signals); still approximate: del-endDeleting assumption |
| NMFileView | 54 | nmfileview.{h,cpp} (moc) | a82bb0216, a819f3010, 2600e78a8, ea939b0f5, 8eaefbaad | slot/signal tables + members rebuilt from the vendor metaobject; paste/cut/copy/del/rename/endRenaming/newFolder/endCreating/search/itemClicked/currentItemChanged/treatFileChanged decoded; generateDir FULLY decoded (0x416e64: setFilter/enable-bytes/mmc-check/tail-selection; entryInfoList(-1,-1) delay-slot; /mnt lists only mmc+UsrDisk); lastDir = QValueList value-remove (0x417cfc) |
| NMFileBrowser | 47 | nmfilebrowser.{h,cpp} (moc) | 6cb95e0fe, be4515b70, 24eed637f, 003d2ea88 | ButtonClicked/GetButtonImageSrc/GetButtonTip/GetButtonIntervalWidth decoded (0x41ce80/0x410dfc/0x40fa4c/0x40e320); init defaults verified (Symlinks/KeepOpen "TRUE", 0x41a044); S1 tables (10 slots + 2 signals); eventFilter, updateDirMenu approximate |
| main | 1 | main.cpp | 6cb95e0fe | reconstructed; show path verified against the vendor (0x427660 — slot-check showMainDocumentWidget/showMainWidget, already matched) |

NEEDED: identical to the vendor (`make check`).
Imports: ours 461, vendor 500 (the vendor's bodies use more Qt entry points).
Exports (`make check`): not identical. Ours-only: C2/D2 aliases for NMShiftLabel, NMSearchResult,
NMDirectoryCreate, NMResultView, NMFileSearch, NMFileView, NMFileItem, NMResultItem; NMFileTypeIconSet D0
and vtable `_ZTV17NMFileTypeIconSet` (the vendor class has no virtual dtor; audit 2026-12-15); linker
symbols (`__data_start`, `data_start`, `_gp_disp`, `__start`);
NMResultView::launch; tr helpers.
[Fix pass `a819f3010`: the NMFileView::showFileMenu/cancelMenuTimer/viewAsText/copyFile exports are
gone -- they were not vendor members. CORRECTED 2026-12-18: copyFile(const QString&, const
QString&) IS a vendor export (0x40e7d8, 496 B) with no caller in the binary -- dead vendor code,
documented (decode in nmfileview.cpp) and not reproduced, so it shows up as vendor-only below.]
[2026-12-20: reproduced in filebrowser.cpp; exports are now identical, see the
function-order pass.]
Vendor-only (re-measured 2026-12-18): NMFileView::copyFile (dead, see above);
Opie::Core::OApplicationFactory<NMFileBrowser> (queryInterface, createMainWindow, addRef, release,
applications); the QUnknownInterface vtable. (The QPaintEvent vtable/dtor and the NMResultView
textViewActivated/textViewDeactivated/lostFocus entries listed here earlier no longer differ.)

## Shape counts (vendor vs ours, `cmp-dynfuncs.py --disasm` method: identical = same bytes or same
normalised disassembly; layout = same size, different code; differs = size changed)

[Audit 2026-12-15: this table reproduces only with `--disasm`; the heading used to say
`--shape`, which gives 162/47/101. The helper row also includes QArray (3) and QList (5).]

| class | identical | layout | differs | total |
|---|---|---|---|---|
| NMFileItem | 4 | 1 | 8 | 13 |
| NMFileTypeIconSet | 4 | 1 | 1 | 6 |
| NMShiftLabel | 4 | 9 | 0 | 13 |
| NMFileRename | 5 | 14 | 2 | 21 |
| NMDirectoryCreate | 2 | 14 | 3 | 19 |
| NMResultItem | 3 | 0 | 5 | 8 |
| NMFileSearch | 2 | 15 | 4 | 21 |
| NMSearchResult | 18 | 14 | 9 | 41 |
| NMResultView | 5 | 15 | 16 | 36 |
| NMFileView | 5 | 13 | 36 | 54 |
| NMFileBrowser | 13 | 18 | 16 | 47 |
| NM classes (279 names) | 65 | 114 | 100 | 279 |
| helper names (Q*, 26 names: QWidget, QStrList, QCString, QGList, QCache) | 22 | 4 | 0 | 26 |
| all common (305 names) | 87 | 118 | 100 | 305 |

## Callee check (`cmp-callseq.py`, 310 common names: identical 228, differs 82)

Functions whose callee sequence differs, per class: NMFileView 31, NMFileBrowser 14, NMResultView 10,
NMFileItem 7, NMSearchResult 6, NMResultItem 5, NMFileSearch 3, NMFileRename 2, NMDirectoryCreate 2,
NMFileTypeIconSet 1, main 1. The differences are QString temporary order, the vendor's per-message
codecForName calls, and the approximated bodies listed below.
[Audit 2026-12-15: this understates the differences. Many are real logic differences (see the
audit block at the top). cmp-callseq also ignores `jr t9` tail calls, and at least 7 "identical"
functions differ: NMFileBrowser::toRootDir, NMFileView::textViewDeactivated / setShowHidden /
setShowSymlinks / entrySearchDir, NMResultView::run, and NMFileItem::isLib.]

## RE: approximations (also marked in the source)

- NMFileItem::privateLaunch: owner window recovered as `listView()->parent()`. The vendor reads
  `*(listView + 0xc)` (Qt 2.3.10 QObject +0xc is childObjects), so the owner is not confirmed.
  [Audit 2026-12-15: wrong. Per qobject.h:110-125, QObject +0xc is **parentObj**; childObjects
  is at +0x10. So the owner = `listView()->parent()` is confirmed statically.]
  unipk loop exit: `!file.atEnd()` (vendor: vtable slot 0x20 of an uninitialised-looking pointer).
- NMFileItem::getFileDate: vendor copies the QDateTime through a stack object; reconstructed as
  `lastModified().date()`.
- NMFileTypeIconSet::icon: empty-name test approximated; the vendor's replacement of a null pixmap
  leaks the first pixmap (reproduced).
- Closing handlers (NMFileRename, NMDirectoryCreate, NMFileSearch, NMSearchResult, NMFileBrowser):
  `hideInputMethod(); reject(); emit lostFocus(); QDialog::closeEvent(e)`. The virtual call is
  vtable slot 102 = QDialog::reject (confirmed from the disassembly).
- NMSearchResult::updateStateLabel: the vendor posts a QPaintEvent to the top-level widget; reproduced
  as `update()`. The destructor's six virtual deletes are reproduced as explicit deletes (order not
  recovered). [Fix pass `2600e78a8`: the vtable slot 139 call on the result view (QListView::clear)
  in NMFileSearch::showResult IS reproduced — `m_pResult->m_pView->clear()` on re-search, 0x42bf40.]
- NMResultView: [fix pass `2600e78a8`: setDir/lastDir no longer emit dirChanged -- the vendor
  never emits from either]. [Fix pass `ea939b0f5`, fully decoded]: showFileMenu (0x42dfe0) --
  no current item → NO menu (the old code popped Select all/Deselect all); files: Add to
  Documents + sep + (Open in <app>, AppLnk pixmap icon, tr()-ed runtime label | Run with
  loadPixmap(text(0)) if isExecutable) + UNCONDITIONAL View as text (loadPixmap("txt") -- a
  PIXMAP name) + sep; both: common tail Rename/Cut/Copy/Paste/Change Permissions/Delete/sep/
  Select all/Deselect all + popup(QCursor::pos()); the rename/paste/selectAll/deselectAll
  connects fail at run time in the vendor too (no such slots). chPerm (0x431a88): the vendor
  collects the selected items' filePaths into a list it NEVER reads, ignores the warning answer
  and never chmods -- our confirmation-only form is behaviour-identical. setDir (0x42fb80):
  appends m_currentDir and returns -- no +0xc8 write, no navigation. lastDir (0x42f2b4):
  QValueList value-remove of the last entry, no navigation. Still open: del's endDeleting-on-
  success assumption.
- NMFileView: [fix pass `a819f3010`: paste, del, rename/endRenaming, newFolder/endCreating, search,
  itemClicked/itemDblClicked, currentItemChanged, cut/copy and treatFileChanged are now decoded
  from the disassembly (vendor addresses in the source comments); showFileMenu/cancelMenuTimer/
  viewAsText deleted -- not vendor members; copyFile is a dead vendor export (corrected 2026-12-18); toRootDir/textViewActivated/textViewDeactivated
  are pure signals]. [Fix pass `2600e78a8`, generateDir 0x416e64: setFilter polarity fixed
  (m_showHidden → 0x107 else 3, 0x417044/0x41777c); enable bytes (at /mnt m_enPaste/m_enNewFolder=0,
  0x417994/0x417ba0 + delay slots; else m_enPaste=(m_pasteMode!=0) normalised to a literal 1 and
  m_enNewFolder=1, 0x417118-0x417134); the mmc entry check uses the QString& overload of
  Np1000_getSdSize with the vendor's true/false puts markers and skips the entry on failure
  (0x4172a0/0x4172c8/0x417898); the tail selection is unconditional setCurrentItem/setSelected
  of firstChild() (0x417460/0x417488); clear() confirmed via vtable slot 139, 0x4170ec).
  [Fix pass `8eaefbaad`, generateDir FULLY decoded: the "entryInfoList(1,-1)" theory was a
  delay-slot misread -- the `li a1,-1` at 0x4170c0 is the call's own delay slot, so the vendor
  calls entryInfoList(-1,-1) == our no-argument call; and the /mnt per-entry filtering lists
  ONLY "mmc" (SD check) and "UsrDisk" (compare @0x4177d4, string @0x443e9c), skipping every
  other entry including "." and ".." (0x417874 beqz → generic; else 0x41787c iterator++) --
  the old code listed all /mnt entries and added a self-navigating ".." item.]
  The column setup
  ([A] 0x417a04 / [B] 0x417bbc blocks) matches the vendor's vtable-call sequence (addColumn slot
  140, setColumnWidth 144 ×3 = 170/60/80 at 0x417b20-0x417b50, setColumnWidthMode 145,
  setColumnAlignment 146 ×2; [B]: removeColumn×2 (import), addColumn "Size" (140),
  setColumnWidth 144 = 240/60 at 0x417c74-0x417c8c, setColumnWidthMode 145 = (0,Manual),
  setColumnAlignment 146 = (1,2) — the same sequence as ours).
  [Fix pass `ea939b0f5`: lastDir (0x417cfc) is QValueList's VALUE remove — `remove( last() )`
  deletes EVERY node equal to the last entry (eq loop + dead ASSERT "it.node != node",
  qvaluelist.h:226 at 0x418088/0x4181f4), not a single pop via fromLast(); QStringList IS
  QValueList<QString> in Qt 2.3.10 (qstringlist.h:45). setDir's redundant
  setCurrentItem(firstChild()) removed — the vendor's setDir imports no firstChild.]
  chPerm was settled earlier (audit 2026-12-15: the vendor never
  changes permissions either; NMFileView shows the confirmation and calls updateDir() on Yes, and
  NMResultView does nothing further); the newFolder failure text was recovered ("Folder creation
  failed!", caption = the folder name, button "Ok") and is now implemented.
- NMFileBrowser: [fix pass `be4515b70`: ButtonClicked (0x41ce80) decoded — enable-byte gating per
  button, delete confirm 删除/确定删除?/是/否 + tip 删除中...\n请稍候.. + singleShot(0, fileView,
  SLOT(del())), paste tip 粘贴中... + singleShot(paste()), system("sync;cat /proc/jz/ssfdc") after
  EVERY button incl. out-of-range/disabled; GetButtonImageSrc (0x410dfc) full X.png/X_clk.png/
  X_gry.png table with clk = (state&1)&&((state>>1)&1), bare dir for out-of-range;
  GetButtonIntervalWidth (0x40e320) returns 2 (ours used to return 0); GetButtonTip (0x40fa4c)
  strings verbatim incl. the "paster"/"creat" typos. `003d2ea88`: init config defaults verified —
  Symlinks/KeepOpen default "TRUE" (were "FALSE"), Hidden/Thumbnails "FALSE".] Still approximate:
  updateStateLabel, updateDirMenu, eventFilter; SIGRTMIN+1 action installed with SIG_IGN (vendor
  sa_handler not recovered); movingPath scroll step -1. [Audit 2026-12-15: the images and tips are
  recoverable — now recovered, see the fix-pass note.]
- rmanager main: argv[0] basename and the argument QStringList (debug path) not reproduced.
- Opie OApplicationFactory<NMFileBrowser> (exported by the vendor, probably a static instance in the
  vendor source) is not reproduced.

## Window size and position inventory (do not change; the window-size pass decides)

- NMFileRename: line edit setGeometry(18,32,218,24); OK button setGeometry(240,30,60,28); setMaxLength(30);
  prompt "Input:" painted at (18,26).
- NMDirectoryCreate: line edit setGeometry(18,32,218,24); OK button setGeometry(240,30,60,28);
  setMaxLength(30); prompt at (18,26).
- NMFileSearch: line edit setGeometry(18,32,218,24) (no max length); OK button (240,30,60,28); prompt at
  (18,26); search page pixmap tis_1.png centred in 320 px at y=60; status texts at (x+60,88), (x+60,110);
  repaint(0,0,width(),height()).
- NMSearchResult: title label setFixedWidth(290), alignment 1; tip label centred in 320x200
  (x=(320-w)/2, y=(200-h)/2), alignment 0x24; SetCustomButtons(3); icon from resourcemanager.desktop.
- NMFileBrowser: path label setFixedSize(290,20); path shift label setFixedWidth(290); tip label centred
  in 320x200; alignment 0x24; SetCustomButtons(7).
- NMResultView: column 0 width = (width-1) - 2*lineWidth - col1 - col2 - 19 (resizeEvent).
- NMFileView: resizeEvent column 0 width = (width-1) - 2*lineWidth - col1 - 19 [audit 2026-12-15:
  the vendor also subtracts col2 (0x40e760); ours omits it]; /mnt root columns
  170/60/80; other directories 240/60 (approximate, from the vendor's column setup); rest derived.
- NMShiftLabel: scrolls over width() (moveText), text height from QFontMetrics.
- NMResultItem / NMFileItem: no geometry.
- Not yet checked: the Opie QPEApplication showMainWidget/showMainDocumentWidget use (main) with
  nomax=FALSE. [Audit 2026-12-15: the vendor main uses **showMainDocumentWidget**; ours uses
  showMainWidget.] [Fix pass `003d2ea88`: verified — ours already matches the vendor's
  slot-check structure (0x427660: the browser's slotNames are probed for
  "setDocument(const QString&)"; present → showMainDocumentWidget, else showMainWidget);
  no change needed.]

## Open items

1. Runtime test (QWS and the device needed): not done. Every class is untested.
2. Exports: C2/D2 aliases and the missing OApplicationFactory exports (see above).
   [Fix pass `24eed637f`: the NMResultView textViewActivated/textViewDeactivated/lostFocus
   signal exports now exist (moc-generated emitters); export counts for those symbols match
   the vendor.]
3. Approximated bodies (above): NMFileBrowser updateDirMenu/eventFilter.
   [Fix pass `a819f3010` settled the NMFileView paste/del/rename/newFolder/search/menu items.]
   [Fix passes `be4515b70`/`003d2ea88`/`2600e78a8` settled ButtonClicked/GetButton*/init
   defaults/generateDir sub-fixes.]
   [Fix pass `ea939b0f5` settled NMResultView showFileMenu/chPerm/setDir/lastDir (QValueList
   value-remove semantics) and verified NMFileItem/NMResultItem::key + NMFileSearch::search
   (dead 100 KB accumulation buffer).
   [Fix pass `8eaefbaad` settled generateDir's last open questions: entryInfoList(-1,-1)
   (delay-slot misread) + the /mnt entry filtering (only mmc + UsrDisk are listed).]
4. Imports: 461 ours vs 500 vendor.
5. The vendor's dynamic RPATH (a build-machine path) is not reproduced (by design).
6. The window-size pass has not been applied (the inventory above is the input).

## Method notes (for the next round)

- GOT calls: resolve `lw t9,N(gp)` through the MIPS global GOT (slot k -> dynsym[GOTSYM + k - LOCAL_GOTNO]),
  gp = `_gp` (0x48ea10). Helper used: a small script in the agent scratchpad (not committed; it hardcodes
  the toolchain path).
- Virtual slots: vtable entries of shared libraries are zero in the file and filled by .rel.dyn records at
  each slot address; the record names the function (e.g. QDialog 40=hide, 101=accept, 102=reject;
  QListView 138=removeItem, 144=setColumnWidth(int,int), 149=setSelected, 151=setCurrentItem,
  152=setAllColumnsShowFocus; QLabel 110=setAlignment, 113=setText, 114=setPixmap; QWidget 6=setName,
  20=setBackgroundColor, 21=setBackgroundPixmap, 30=setCaption, 31=setIcon, 39=show, 40=hide, 94=setWFlags).
  [Fix pass `a819f3010` added, verified against libqte's `_ZTV7QWidget` .rel.dyn: QWidget 44=showMaximized
  (42=showMinimized, 45=showNormal); QListViewItem (rmanager-internal vtables): 8=text(int), 10=pixmap(int),
  11=key(int,bool); NMFileRename 104=setText(const QString&) (virtual in the class).]
- Literal strings: at `0x440000 + offset`; some end in `\n` (shell command lists).
- The E_TreatType enum is `typedef enum tagTreatType` (the mangled names use the tag; the moc signal
  strings use the typedef). Values: TreatCut = 1, TreatCopy = 2.

## Commits (opie-vendor, branch noah-libs-work, all fast-forwarded with update-ref)

26244056a NMFileItem, NMFileTypeIconSet (batch 1)
7228d3f2a NMShiftLabel, NMFileRename (batch 2)
ccbb7b8a7 NMDirectoryCreate (batch 3)
e526a8203 NMResultItem (batch 4)
733450395 NMFileSearch (batch 5)
c6b34ffc2 NMSearchResult (batch 6)
cef219562 NMResultView (batch 7)
a82bb0216 NMFileView (batch 8)
6cb95e0fe NMFileBrowser and main; full executable (batch 9)
cf3d4ce5a rmanager fix pass: class tr() contexts (S2)
ad02a48b5 rmanager fix pass: resizeEvent/setNameFilter/selectAll/chPerm
f559ec93c rmanager fix pass: entrySearchDir/keyReleaseEvent
a819f3010 rmanager fix pass: NMFileView subsystem decoded
be4515b70 rmanager fix pass: NMFileBrowser ButtonClicked + GetButton* decoded
24eed637f rmanager fix pass: S1 moc tables for the remaining four classes
003d2ea88 rmanager fix pass: NMFileBrowser::init defaults verified
2600e78a8 rmanager fix pass round 3: procOK/showResult/NMResultView/generateDir
ea939b0f5 rmanager fix pass round 4: QValueList semantics, showFileMenu, key/chPerm/search
8eaefbaad rmanager fix pass round 5: generateDir fully decoded (entryInfoList delay slot, /mnt mmc+UsrDisk filter)

## Approximation audit, round 2

Scope: the `RE:` markers in `opie-vendor/noah-apps/rmanager/` (46 matches; header notes
are N/A) and `noah-apps/scical/` (1). rmanager is a Qt GUI application; no runtime exists here
(QWS and the device are needed), so every behaviour row is UNRESOLVED. CONFIRMED needs a run,
and none exists. No code change this round.

| Item (file:line) | Class | Blocker or evidence |
|---|---|---|
| NMDirectoryCreate closeEvent virtual; accept assumed (nmdirectorycreate.cpp:5) | UNRESOLVED | Virtual call on the event not checked. |
| dialog base flag byte at +0x30 not recovered (nmdirectorycreate.cpp:22) | UNRESOLVED | Vendor store not identified. |
| accept() is virtual slot 101 (nmdirectorycreate.cpp:92) | UNRESOLVED | Slot assumed. |
| sizeString(unsigned int) signature from the SDK header (nmfileitem.h:9) | UNRESOLVED | Vendor signature not confirmed. |
| cursor position (QCursor::pos), not the event position (nmshiftlabel.cpp:59) | UNRESOLVED | Needs the widget. |
| m_fileToCopy at +0xd4 (nmfilebrowser.h:72) | UNRESOLVED | Layout not verified. |
| dialog base flag byte at +0x30 (nmfilerename.cpp:18) | UNRESOLVED | As nmdirectorycreate. |
| entries and vendor texts of the result menu (nmresultview.cpp:164) | UNRESOLVED | Approximate. |
| "Are you sure?" confirmation with Yes/No (nmresultview.cpp:265) | UNRESOLVED | Text approximate. |
| pop the directory history (nmresultview.cpp:281) | UNRESOLVED | Approximate. |
| header note (nmsearchresult.cpp:7) | N/A | Header note. |
| child widgets deleted explicitly; order not recovered (nmsearchresult.cpp:48) | UNRESOLVED | Order unknown. |
| dialog base flag byte at +0x30 (nmsearchresult.cpp:62) | UNRESOLVED | As above. |
| posted paint event vs update() (nmsearchresult.cpp:213) | UNRESOLVED | Needs the event loop. |
| directory history with QStringList (nmresultview.h:10) | UNRESOLVED | Reconstruction choice; not compared. |
| owner note (nmresultitem.cpp:8) | N/A | Header note. |
| owner window = list view's parent, not confirmed (nmresultitem.cpp:189) | UNRESOLVED | The vendor field (listView+0xc) is not confirmed. |
| exit test is vtable slot 8 (nmresultitem.cpp:283) | UNRESOLVED | Slot identity not verified at run time. |
| real-time signal action; ours SIG_IGN (nmfilebrowser.cpp:143) | UNRESOLVED | sa_handler not recovered. |
| button image names approximate (nmfilebrowser.cpp:153) | UNRESOLVED | Names partly recovered. |
| vendor value not recovered, returns 0 (nmfilebrowser.cpp:217) | UNRESOLVED | Value not recovered. |
| vendor tips not recovered, returns QString() (nmfilebrowser.cpp:222) | UNRESOLVED | Tips not recovered. |
| button enable state follows the selection (nmfilebrowser.cpp:297) | UNRESOLVED | Approximate. |
| scroll step -1 not recovered (nmfilebrowser.cpp:309) | UNRESOLVED | Step not recovered. |
| path label shows the file view's directory (nmfilebrowser.cpp:320) | UNRESOLVED | Approximate. |
| dialog filter approximate (nmfilebrowser.cpp:347) | UNRESOLVED | Not recovered. |
| argv[0] basename and argument list (main.cpp:9) | UNRESOLVED | Debug path only; not reproduced. |
| template strings GBK-decoded; approximate parts marked (nmfileview.cpp:5) | N/A | Header note. |
| /mnt root shows storage areas with sizes (nmfileview.cpp:138) | UNRESOLVED | Approximate columns. |
| context menu entries and texts (nmfileview.cpp:279) | UNRESOLVED | Approximate. |
| cut uses /bin/mv -f, copy /bin/cp -fpR (nmfileview.cpp:364) | UNRESOLVED | Commands as in the vendor by reading; name collision text approximate. |
| delete uses /bin/rm -rf (nmfileview.cpp:400) | UNRESOLVED | As above. |
| rename in an NMFileRename dialog (nmfileview.cpp:431) | UNRESOLVED | Approximate. |
| folder failure text not recovered (nmfileview.cpp:473) | UNRESOLVED | Text not recovered. |
| confirmation only; mode bits not changed (nmfileview.cpp:497) | UNRESOLVED | Vendor changes mode bits; not reproduced. |
| virtual call on the result window, slot 139 (nmfilesearch.cpp:9) | UNRESOLVED | Not reproduced. |
| dialog base flag byte at +0x30 (nmfilesearch.cpp:34) | UNRESOLVED | As above. |
| vendor does not check (nmfilesearch.cpp:91) | UNRESOLVED | Behaviour from reading. |
| slot 139 call not reproduced (nmfilesearch.cpp:122) | UNRESOLVED | Not reproduced. |
| header note (nmfileitem.cpp:6) | N/A | Header note. |
| first two results unused, reproduced as found (nmfileitem.cpp:60) | UNRESOLVED | Not run. |
| owner window (nmfileitem.cpp:226) | UNRESOLVED | As nmresultitem. |
| exit test slot 8 (nmfileitem.cpp:319) | UNRESOLVED | As nmresultitem. |
| header note (nmfiletypeiconset.cpp:6) | N/A | Header note. |
| empty-name test from QStringData checks (nmfiletypeiconset.cpp:37) | UNRESOLVED | Approximate. |
| replacement without deleting the first object (nmfiletypeiconset.cpp:49) | UNRESOLVED | Vendor behaviour from reading. |
| RPATH to a build-machine SDK path (scical/main.cpp:9) | N/A | Build metadata; deliberately not reproduced. |

Numbers: 47 rows (46 rmanager markers and the scical one): N/A 6 (header notes and the
RPATH), UNRESOLVED 41, CONFIRMED 0. The blocker is the same for every row: the application needs QWS, the product Qt
and the device to be run; the window-size pass (Window size inventory above) is also still open.

**Audit 2026-12-15 reclassification** (the table above is kept as written). The premise that every
row needs a run is too strong, because several rows are settled statically:
- owner window (nmresultitem.cpp:189, nmfileitem.cpp:226) → CONFIRMED (QObject +0xc =
  parentObj).
- accept() slot 101 (nmdirectorycreate.cpp:92) → CONFIRMED (`_ZTV17NMDirectoryCreate` slot 101 =
  QDialog::accept).
- slot 139 (nmfilesearch.cpp:9/:122) = QListView::clear() (identified; still not reproduced).
- folder failure text (nmfileview.cpp:473) → recovered ("Folder creation failed!"); the source
  still deviates.
- chPerm (nmfileview.cpp:497): the evidence was **wrong**. The vendor does not change mode bits;
  it asks and then calls updateDir() on Yes.
- button images and tips (nmfilebrowser.cpp:153/:222) → recoverable (strings found; mapping not
  decoded).
- cut/copy/delete (nmfileview.cpp:364/:400) → the command strings are right, but the surrounding
  semantics deviate (see the audit block at the top).
- Revised: CONFIRMED 3, N/A 6, deviating or recoverable 6, UNRESOLVED 32. The new LOGIC findings
  at the top have no RE: markers yet.

## Fix pass 2026-12-15 (round 2): NMFileView subsystem decoded — opie-vendor `a819f3010`

The audit's big rmanager items are applied (see audit/README.md "fix pass"). Key decoded facts,
all verified in the vendor disassembly (addresses in the source comments):

- **Metaobject**: 22 slots + 7 signals, exact vendor order (NMFileView staticMetaObject
  extracted from the binary; our generated moc tables match). viewAsText/showFileMenu/
  cancelMenuTimer were ours, not the vendor's (copyFile is a vendor export with no caller). toRootDir/textViewActivated/
  textViewDeactivated are pure signals (emitters 0x43d780/0x43e734/0x43d700) and are never
  connected anywhere in the binary (no `2toRootDir()`/`1toRootDir()` strings exist).
- **Members**: enable bytes +0xc4..+0xca (196 search, 197 delete, 198 paste-available, 199 cut,
  200 copy, 201 rename, 202 new-folder — NMFileBrowser::ButtonClicked gates on them), +0xe8
  item-rename, +0xec last-clicked, +0xf0 saved isSelected, +0xfc clipboard (ONE path),
  +0x100 paste mode, +0x104 selection state, +0xdc/+0xe0/+0xe4 cached rename/mkdir/search
  dialogs (all parented to `parent()`, i.e. QObject::parentObj at +12, cast to QWidget*).
- **currentItemChanged** (0x40f0ec): state 1 = currentDir == "/mnt" (exact match, operator==
  with a C string), 3 = no selection, 0 = selectedItem()->fileInfo.fileName() == "..", else 2;
  unchanged state → NMSelectionChanged(FALSE); state 1 clears bytes 197-202 and IS saved
  [corrected 2026-12-19: the store at 0x40f164 is in the delay slot of the state-1 branch,
  so it always runs; a repeated selectionChanged at /mnt emits FALSE]; 0/3 → 202=1, 197/199/200/201=0;
  2 → 197,199,200,201,202=1; 198 never touched here. The qDebug prints the function's own
  signature string (rodata 0x444784), not the directory.
- **cut/copy** (0x412920/0x41155c): mode stored first; no children → return; m_flist cleared
  (COW-clear; nothing ever fills or reads it); FIRST selected item only → enPaste=1,
  clip=filePath, NMSelectionChanged(TRUE), return; none → silent.
- **paste** (0x424184): self-paste (currentDir.startsWith(clip)) → mode=0, rc=-1 → finish →
  "Paste failed!". findRev("/") called twice, case-SENSITIVE default (Qt2 bool cs=TRUE).
  Cut: parent==dirSlash → sync+finish WITHOUT the rc check (the vendor's `name == name`
  re-check at 0x42537c is always true; the else branch is dead); collision → GBK confirm
  (提示信息/文件已存在,确定替换?/是/否, parent = the view); 是 → processEvents → mv;
  `/bin/mv -f "CLIP" "CURDIR"`. Copy: same-dir collisions get the 复件_ prefix loop;
  `/bin/cp -fpR "CLIP" "CURDIR"` when the name is unchanged, `"CLIP" "dirSlash+name"` when
  renamed. Finish (all paths): system("sync"), clip=null, enPaste=0, mode=0, updateDir,
  endPasting, NMSelectionChanged(TRUE); only the normal paths then dispatch on rc
  (0 silent, 256 → 粘贴失败/磁盘空间不足!/确定, else → tr("Paste file")/"Paste failed!"/"Ok");
  the abort paths (否, cut-same-dir) skip the dispatch.
- **del** (0x413e2c): LOCAL path list; `/bin/rm -rf "P";sync` per item (pieces 0x443d20 +
  path + 0x443d30); failure → endDeleting(), warning(Delete/Delete failed!/Ok), endDeleting()
  AGAIN (the failure path falls into the loop-exit call site 0x414780); no removeItem; no
  early-out before the loop.
- **rename** (0x412ba0): pixmap(0) result discarded; ensureItemVisible; hScrollBar setValue(0);
  savedSelected = isSelected(item); LOCAL selected-path list with the count==1 gate
  (0x412fe8 — multi-selection: silent return, no dialog); cached dialog + one-time lostFocus
  connect; setText(item->text(0)) via virtual slots 8/104; selectAll; showMaximized (slot 44).
- **endRenaming** (0x41e218): result != Accepted → setSelected(item, savedSelected) (slot 149);
  no old-name comparison; caption "Rename file" (0x4442e8), text "Rename failed!", button "&Ok";
  no updateDir.
- **newFolder/endCreating** (0x40f764/0x40f340): qDebug "####%s####\n" + signature; cached
  NMDirectoryCreate(parent()); setCurrentDir every call; showMaximized. endCreating: result
  check; path = "%1/%2".arg(currentDir).arg(text); POSIX mkdir(path, 0777); success →
  system("/bin/sync") (0x4439b4); failure → warning with the FOLDER NAME as caption
  ("Folder creation failed!"/"Ok"); no updateDir.
- **search** (0x40f8d4): no qDebug; cached NMFileSearch(parent()); connects
  "2entryDir(QString)"→"1entrySearchDir(QString)" and "2fileChanged(E_TreatType ,QString )"→
  "1treatFileChanged(E_TreatType ,QString )" (the vendor's odd spacing works because Qt2's
  connect strips whitespace on exact-match failure — qt_rmWS, qobject.cpp); setSearchDir every
  call; showMaximized.
- **itemClicked** (0x423ca4): no qDebug; item == m_pLastClicked → itemDblClicked(item);
  isDir && (filePath.right(2)==".." || =="/mnt/UsrDisk" || =="/mnt/mmc") → setDir(filePath)
  WITHOUT recording; else m_pLastClicked = item. itemDblClicked (0x4236b0): no qDebug;
  launch() != -1 → return; else the GBK 提示信息/此文件在此不能打开!/确定 warning.
- **treatFileChanged** (0x419418): m_pasteMode = type; m_clipPath = path; updateDir().
- **NMFileItem::rename** (0x41d7b4): the empty check is len==0 (isEmpty — NOT isNull);
  forbidden chars `[/\"'\*\?]` (QRegExp, case-sensitive), leading dot, replace-confirm
  (信息提示/文件重名,确定替换?/是/否 with parent = 0 — NMFileItem is not a QWidget),
  POSIX rename(2) + perror("rename\n") + /bin/sync. Return-value quirks reproduced: the
  forbidden-char, leading-dot, 否/escape and rename(2)-failure paths all return NON-ZERO
  (a stack/scratch register), so endRenaming's "Rename failed!" fires only for the empty name.
- **NMFileBrowser::toRootDir** → signal (emitter 0x43d6c0, identical to NMFileView's; Qt2
  signals are protected so the old fileView->toRootDir() forward could not exist).

Build green; `make check` NEEDED-identical. GUI behaviour read-verified only (no QWS/device).
Remaining rmanager work: the S1 tables of NMResultView/NMFileBrowser(showTip/hideTip)/
NMSearchResult/NMFileSearch, ButtonClicked gating+tips, the triage leads, main
showMainDocumentWidget — see audit/README.md.

## Fix pass 2026-12-15 (round 3): S1 completion, toolbar, triage leads, generateDir — opie-vendor `be4515b70`, `24eed637f`, `003d2ea88`, `2600e78a8`

The round-2 "remaining rmanager work" list is now done (superseded above). What was applied,
all verified in the vendor disassembly (addresses in the source comments; see audit/README.md
"fix pass" for the per-commit detail):

- **S1 moc tables completed** (`24eed637f`): NMResultView 14 slots (8 public + 6 protected incl.
  addToDocuments/run) + 7 signals (incl. lostFocus/textViewActivated/textViewDeactivated — the
  exports the notes used to list as missing); NMSearchResult 17 slots + 3 signals (fixes the
  runtime-failing `SLOT(hideTip())` connects); NMFileSearch 2 slots + 3 signals; NMFileBrowser
  10 slots + 2 signals. Extracted from the vendor staticMetaObjects (counts, strings, access
  arrays) and diffed against the generated .moc — all five classes match name/order/access.
- **NMFileBrowser::ButtonClicked + GetButton*** (`be4515b70`): enable-byte gating; delete/paste
  confirm+tip+singleShot; `system("sync;cat /proc/jz/ssfdc")` after every button; image/tip/
  interval tables verbatim (interval width 2, not our old 0; tips incl. the "paster"/"creat"
  typos). showTip/hideTip confirmed matching (NMFileBrowser 0x40e338/0x40e398 and
  NMSearchResult 0x42ca90/0x42caf0 are the same bodies modulo m_pTip at +0x100/+0x104:
  slot 39 show + slot 113 setText tail / slot 40 hide tail).
- **NMFileBrowser::init defaults** (`003d2ea88`): Symlinks/KeepOpen default "TRUE" (verified
  0x41a044); main's show path verified to already match.
- **Round-3 fixes** (`2600e78a8`): NMDirectoryCreate::procOK `isNull()||isEmpty()` (0x4299d0) +
  comment fixes; NMFileSearch::showResult re-search clear via `m_pResult->m_pView->clear()`
  (0x42bf40, vtable 139; m_pView made public — the vendor reads +0xd8 directly, no accessor
  symbol exists); NMResultView::setDir/lastDir dirChanged emits removed (0x42fb80/0x42f2b4
  never emit, never write +0xc8; assignments kept as documented deviations); NMFileView::
  generateDir (0x416e64): setFilter polarity fixed (m_showHidden → 0x107 else 3 — the old code
  set both unconditionally), enable bytes (at /mnt both 0; else m_enPaste = (m_pasteMode != 0)
  normalised to a literal 1 by the delay-slot `li v0,1`, m_enNewFolder = 1), mmc entry check via
  the QString& overload of Np1000_getSdSize with the vendor's true/false puts markers (failure
  skips the entry), unconditional firstChild() tail selection, and the column-setup sequences
  confirmed identical ([A] 0x417a04: addColumn 140 ×2, setColumnWidth 144 = 170/60/80,
  setColumnWidthMode 145, setColumnAlignment 146 ×2; [B] 0x417bbc: removeColumn×2, addColumn
  "Size", 240/60, widthMode, alignment (1,2)). clear() confirmed present via vtable slot 139
  (0x4170ec) — the earlier import-based "no clear()" reading was wrong.
- **Triage leads verified, no fix needed**: NMSearchResult::ButtonClicked (button 5 = cut gated
  m_cut@+264, 6 = copy, 4 = delete → confirm + tip + singleShot; tail plain `system("sync")`),
  the showResult messages (present; only the clear() was missing), procOK's message bytes
  (文件(夹)名已存在，请重新输入! without 称), privateLaunch's pclose (guarded by `fp != 0` at all
  four sites — no leak), main's show path.

Still open (see audit/README.md pending): generateDir's `entryInfoList(1, -1)` (0x4170b4 —
Dirs-only in stock Qt2, so the vendor's libqte evidently differs) and the /mnt per-entry
filtering flow (0x417178 re-test, UsrDisk compare 0x4177a0 → 0x417874); NMFileView::lastDir's
extra operator== (0x417cfc); NMFileItem::key branch equivalence (3× vs 2× `%08d`);
NMResultView::showFileMenu icon menu; NMFileSearch progress; S5 offset comments.

Build green; `make check` NEEDED-identical (export delta pre-existing). GUI behaviour
read-verified only (no QWS/device).

## Fix pass 2026-12-15 (round 4): QValueList semantics, showFileMenu decode, verification sweep — opie-vendor `ea939b0f5`

The round-3 "still open" list is mostly settled (see audit/README.md pending for what is not).
Key decoded facts, all verified in the vendor disassembly:

- **QStringList IS QValueList<QString>** in Qt 2.3.10 (qstringlist.h:45) — the m_dirHistory
  members were already the right type/layout all along. QValueList's non-const `last()` and
  `remove(const T&)` each detach; `remove(Iterator)` removes one node, the VALUE overload
  removes EVERY equal node (the eq loop + the dead `ASSERT(it.node != node)`, qvaluelist.h:226,
  leaking the vendor build path "/home/np1500/source/qt-2.3.10/include/qvaluelist.h" in rodata
  at 0x443ecc).
- **NMFileView::lastDir** (0x417cfc): `dir = last(); remove( last() ); generateDir(dir)` —
  the vendor's remove is the VALUE overload (three detach sequences: last() for dir, last() as
  the argument, remove()'s own — the second and third copy loops are always dead, ref==1 after
  the first detach). Duplicate
  history entries (A->B->A->B) are removed entirely, not just popped.
- **NMFileView::setDir** (0x418290): append(m_currentDir) — the value loads from 208(s7) at
  0x418550 — then generateDir; no firstChild/setCurrentItem imports (our extra
  setCurrentItem(firstChild()) became redundant when generateDir started selecting firstChild
  itself in round 3 — removed).
- **NMResultView::setDir** (0x42fb80): /dev check → warning; append(m_currentDir) (value from
  200(s8) at 0x42fe40); RETURN — never writes +0xc8, never navigates. m_currentDir is
  invariant after construction in the vendor.
- **NMResultView::lastDir** (0x42f2b4): value-remove of the last entry; no navigation, no
  +0xc8 write, no dirChanged.
- **NMResultView::showFileMenu** (0x42dfe0, 4112 B) fully decoded: no current item → NO menu
  (0x42e028 → epilogue — the QPopupMenu is created only after the check). Files: "Add to
  Documents" + separator + [MimeType(filePath).application() → "Open in " + name() icon item
  (AppLnk::pixmap, tr() of the latin1 of the COMBINED runtime string) | else isExecutable →
  "Run" with Resource::loadPixmap(text(0)) — the item's OWN name as pixmap name] +
  UNCONDITIONAL "View as text" (loadPixmap("txt") — "txt" @0x444b10 is a PIXMAP name, not an
  extension test; the old code gated it on the file type) + separator. Both kinds share the
  tail: Rename / Cut["cut"] / Copy["copy"] / Paste["paste"] / Change Permissions /
  Delete["close"] / separator / Select all / Deselect all → popup(QCursor::pos()). The counts
  match exactly: 7 insertItem(QIconSet) + 5 insertItem(QString) + 3 insertSeparator + 12 tr.
  rename/paste/selectAll/deselectAll are not slots on the class — their connects fail at run
  time in the vendor too. This Qt's SLOT(a)/SIGNAL(a) macros expand to "1a..."/"2a..."
  (qobjectdefs.h:102-107) and connect() skips the leading code byte (qobject.cpp "member++;
  // skip code") — the vendor's literal "1rename()" strings ARE the macro output, and the
  round-2 odd-spacing connects ("2fileChanged(E_TreatType ,QString )") are SIGNAL-macro
  arguments with spaces, stripped by the qt_rmWS fallback.
- **NMResultView::chPerm** (0x431a88): builds a list of the selected items' filePaths (sibling
  walk from firstChild, testing the `selected` bitfield bit — +16 & 0x10000; the QListViewItem
  layout is vptr/ownHeight/maybeTotalHeight/nChildren/bitfield{...selected}/parentItem/
  siblingItem/childItem/columns = 0x24, qlistview.h) but NEVER reads it; the warning (Change permissions/Are you
  sure?/Yes/No, b2=null, 0, -1) answer is ignored; no chmod/system anywhere. Our
  confirmation-only form is behaviour-identical; the old "changes the mode bits" comment was
  wrong.
- **NMFileItem::key / NMResultItem::key** (0x4117dc / 0x430944, both 4420 B, same
  callee/rodata profile): behaviour-equivalent to ours — dispatch isDir → column tests match;
  the dir-col0 special is the short-circuit `right(2).compare("..") || filePath().compare
  ("/mnt/UsrDisk")` (0x411db4/0x411dec/0x41276c); the vendor's 3rd sprintf/4th lower are the
  special/updir sub-branches each carrying their own prefix+call (dir-col1 updir: s1+s1+s1 +
  %08d(size); non-updir: s1+s1+s2 + %08d(size)); prefixes s1+s2+s2 (file) / s1+s1+* (dir) /
  s1+s2 (dir col≥2) all match. No change.
- **NMFileSearch::search** (0x42a600): the audit's "gbk codec, memset, strcat" lead = a DEAD
  102400-byte stack accumulation buffer (dynamic frame `subu sp,sp,0x111e0` at 0x42a640,
  memset(sp+403,0,0x19000) at 0x42abd0, strcat at 0x42acd8 — never read) + a per-line
  codecForName("gbk") (cached — our single call is identical). Everything else matches:
  printf("search string:%s#\n") (0x4449a8), line[0xff] + per-line memset, popen unchecked
  (0x42ac44 — ours returns instead of crashing), skip set and order ("/mnt/UsrDisk/" 0x4449bc,
  "/mnt/mmc/" 0x4449cc, "/mnt/UsrDisk" 0x443b94, "/mnt/mmc"), m_found byte +0xfc, m_pResult
  +0xe0 (this+224 at 0x42ae48), NMSearchResult::insertItem, pclose at EOF. Comments only.
- **NMResultItem** gains the isExecutable() inline (mirrors NMFileItem) for the decoded
  showFileMenu; QIconSet/MimeType/Resource come from qpe/resource.h + qpe/mimetype.h.

Build green; `make check` NEEDED-identical (export delta pre-existing). GUI behaviour
read-verified only (no QWS/device). Remaining rmanager open items: generateDir's
entryInfoList(1,-1) + /mnt entry filtering flow, S5 offset comments, NMFileTypeIconSet vtable
(documented non-issue).

## Fix pass 2026-12-15 (round 5): generateDir fully decoded — opie-vendor `8eaefbaad`

Supersedes the round-3/4 "still open" generateDir items. Both closed by careful
delay-slot re-tracing (the pitfall list already warned that delay-slot `li/move` always
execute — the earlier reads had applied it inconsistently):

- **entryInfoList**: the call at 0x4170bc is `entryInfoList(-1, -1)`, NOT `(1, -1)`. The
  `li a1,1` at 0x4170a8 is setMatchAllDirs's delay slot (→ setMatchAllDirs(TRUE)); the
  `li a1,-1` at 0x4170c0 is the CALL's own delay slot, so a1 = -1 when the entryInfoList body
  runs; a2 = -1 from 0x4170b0. DefaultFilter honours the setFilter() above (m_showHidden →
  0x107 else 3), DefaultSort the setSorting(0x1c) — exactly our no-argument
  `d.entryInfoList()`. The "vendor libqte evidently differs" theory was a misread; the comment
  in nmfileview.cpp records the correction. No code change.
- **/mnt entry filtering** (loop 0x417150-0x417894): per entry, the vendor re-tests
  m_currentDir == "/mnt" (0x417178). At /mnt: "mmc" (compare @0x4171c0) → the QString&
  getSdSize check + puts markers (failure → skip @0x417898); NOT mmc → the UsrDisk block
  (0x4177a0: fileName().compare("UsrDisk" @0x443e9c) → 0x417874 beqz → generic path for the
  match, else 0x41787c = iterator++ SKIP). So at /mnt ONLY the two storage entries are listed
  — "." and ".." included in the skip set. The matches fall through the generic checks (mmc:
  0x417330 → 0x417360). Non-/mnt directories go straight to the generic path (0x417184 beqz →
  0x417360).
- **Generic path** (0x417360, matched ours already): eq(name, ".") → skip (@0x4173d8);
  showSymlinks byte @0xf2 (!= 0 → create); else isSymLink → skip (@0x417404); NMFileItem(this,
  fi) @0x41740c (48-byte node).
- **Consequence fixed**: our loop listed every /mnt entry, which added a ".." item at /mnt —
  and itemClicked would setDir("/mnt/.."), whose canonicalPath is /mnt again (a self-navigating
  entry). The vendor's /mnt view has no ".." (consistent with currentItemChanged's "/mnt never
  saved" state and the absence of any up-navigation from /mnt).

Build green; `make check` NEEDED-identical (export delta pre-existing). GUI behaviour
read-verified only (no QWS/device).

## Fix pass 2026-12-15 (round 6): the whole remainder — opie-vendor `7c57b1d67`, `62dacd717`, `cddf808ba`, `724599c92`

- `7c57b1d67` — NMResultView::del (vendor 0x439130, 3412 B): the failure path emits
  endDeleting BEFORE the warning (0x4398c4) and falls into endDeleting AGAIN after it
  (0x439a44); the loop-end check (0x4396bc) jumps to the same second site, so success emits
  once. The old "assumed emitted on success" note is verified; the single-emit failure flow
  was the deviation (fixed). No ";sync" in the rm command (that is NMFileView::del); 
  removeItem(selectedItem()) per success matches — vtable slot 552 = QListView::removeItem,
  virtual, and our compiled code uses the same slot.
- `62dacd717` — NMFileBrowser updateStateLabel/movingPath/eventFilter + the SIGRTMIN+1
  handler: updateStateLabel (0x40e5c8) false -> NOTHING, true -> postEvent
  (topData()->qwsManager, QPaintEvent(QRect(0,-24,width(),24), FALSE)) — the F1 recipe;
  crect at +0x4c (fpos +0x44 + 8), width = crect.p2.x-crect.p1.x (lw 0x4c/0x54, subu).
  movingPath (0x40e3b8): moveText(-2) + m_timer->changeInterval(200). eventFilter
  (0x419d04): KeyPress (type 6, key ushort @16 lhu): Escape (0x1000) -> cd()=="/mnt" ?
  close() (VIRTUAL QWidget::close(bool) FALSE — vtable 204 = the relocated entry) :
  fileView->generateDir(cd()+"/.."); Backspace (0x1003) -> ButtonClicked(5) (delete button,
  vtable 424); every path -> QObject::eventFilter (FALSE, event not consumed; no
  NMQDialog/QWidget override in this tree). NMFileView::generateDir -> PUBLIC (the vendor
  calls it from NMFileBrowser; NOT a slot — the vendor's 22-name table has no generateDir
  string; our 22-slot/7-signal order verified to match). SIGRTMIN+1 handler = a REAL
  function at 0x419468 { if (fileView) fileView->updateDir(); } — the old "sa_handler not
  set / SIG_IGN" note missed the DELAY-SLOT stores (handler address via the sigemptyset
  delay slot 0x41b238, SA_SIGINFO=8 via the sigrtmin delay slot 0x41b250; glibc struct
  sa_flags@0/handler@4/mask@8 matches the vendor's sp+304/308/312 stores).
- `724599c92` — NMFileBrowser::updateDirMenu (vendor 0x40fe94, 2520 B; our stub was 180 B,
  now 2300 B): GBK round-trip of fileView->m_currentDir (codecForName("gbk",0) +
  local8Bit + toUnicode); "/mnt" -> tr("My Disks")/icon LOCAL; startsWith("/mnt/mmc") ->
  tr("storage:")+mid(8)/icon SD_CARD; startsWith("/mnt/UsrDisk") -> tr("local:")+mid(12)/
  icon LOCAL; else text stays; contains('/',TRUE) — a COUNT (qstring.cpp:13062), the vendor
  skips on count<=0 (blez) — -> icon FOLDER; NMFileTypeIconSet::Instance()->icon(name) ->
  m_pIcon->setPixmap (VIRTUAL, vtable 456, qlabel.h:101; m_pIcon at this+0xfc);
  m_pPathShift->setText; QFontMetrics(m_pPathShift->font() — inline fnt at +0x68).width
  (text,-1) < 291 -> m_timer->isActive() (inline id>=0; the vendor reads QTimer::id at +36,
  bgez) -> stop(); else m_timer->start(3000, FALSE) — the 3000 arrives via the beqz DELAY
  SLOT (0x410228) so BOTH paths get it (REPEATING 3 s scroll driver; movingPath then
  steps -2/tick and re-times to 200 ms); updateStateLabel(TRUE). The general-path icon
  default (a global through a zero GOT slot, retained/released with clear-on-last-ref
  thunks) is UNOBSERVABLE — every absolute cd contains '/', so FOLDER always overwrites.
- `cddf808ba` — docs: main's argv[0] launch-identity guard decoded (derives the program
  name from argv[0] via findRev/right, compares a QGList of names against "rmanager"
  (s2 != 0 -> CMP3 0x427e80: (name=="rmanager") ? normal flow : dead latin1 computation ->
  silent return; s2 == 0 -> CMP2 0x427c2c: element vs "rmanager"; match -> normal flow
  0x427efc); the normal flow == ours exactly (NMFileBrowser(0,0,0,0) 264 B,
  slotNames->contains("setDocument(const QString&)"), showMainDocumentWidget vs
  showMainWidget, exec, cleanup). On the device the guard always passes -> kept as a
  deviation (~2.4 KB incl. the dead computation). S5 offset comments corrected (the
  "placeholders kept so the offsets match" claims were FALSE — our members sit 8 bytes
  lower: vendor m_pLineEdit +0xdc, ours +0xd4, verified in our binary). NMFileTypeIconSet
  _ZTV export = VERIFIED NON-ISSUE — the audit's "make the dtor non-virtual" is IMPOSSIBLE
  (QCollection's dtor virtual, qcollection.h:65; virtuality inherited) — the vendor's ctor
  points the vptr at the BASE vtable (_ZTV6QCacheI7QPixmapE+8; GOT slot 0x486a78 holds
  0x4855c8) while ours emits a dedicated one; both D1s structurally IDENTICAL (80 B: reset
  vptr to base, call base D1, tail-call operator delete), dtor body EMPTY -> destruction
  identical either way; class private to the app.

Build green; `make check` NEEDED-identical (export delta pre-existing). GUI behaviour
read-verified only (no QWS/device). The WHOLE rmanager audit list is now addressed.

## Call sweep 2026-12-18 — opie-vendor `74526fc8e`

Method: `scripts/strsweep.py` (string and GOT-call sets per function) plus a full
`scripts/fdiff.sh` table of every common exported function. Before: 208 of 314 identical.
After: **231 of 317 identical**. Exports now differ only by the three dead-code items below.
NEEDED identical. Evidence: disassembly. GUI not run (no QWS).

Behaviour fixes (each one was missed by the earlier rounds):
- **chPerm** (NMFileView 0x418a38, NMResultView 0x431a88): the selected-paths list is not
  dead. The vendor tests its count and asks **only when at least one item is selected**
  (0x418df0 / 0x431e40). NMFileView then calls updateDir() on Yes; NMResultView ignores the
  answer. This corrects the round-4 "never reads it" claims at lines 158/192/366/540.
- **NMFileView::selectAll**: `QListView::setSelected(item, TRUE)` (virtual, vtable +596),
  which repaints and emits selectionChanged. Ours called the item's setSelected. The vendor
  also has two never-used locals (QString, QStringList).
- **NMFileView::updateDir** (0x41891c): inside /mnt/mmc it first calls
  `Global::Np1000_getSdSize`. On failure it evaluates `m_currentDir == "/mnt"` and discards
  the result (a vendor typo for `=`).
- **NMSearchResult::updateStateLabel** (0x42cf88): the title-bar-strip QPaintEvent is posted
  to `topData()->qwsManager`, like NMFileBrowser's. Ours called update().
- **NMFileBrowser::GetButtonTip**: out-of-range buttons get
  `NMTitleButtonsInterface::GetButtonTip()`, which returns `QString("")` (empty, not null).
- **NMFileSearch::search**: the 100 KB `strcat` buffer is not harmless dead code, because
  the strcat is unbounded. Reproduced, together with the unchecked popen. This corrects
  line 554.
- **privateLaunch** (both item classes): `pclose(fp)` runs even when popen failed
  (pclose(NULL) at 0x420f9c/0x4220c8 and 0x4349a4/0x435a18). The unipk loop test is
  `QTextStream::atEnd()`.
- **NMResultView::run / itemDblClicked** call `NMResultItem::launch()` directly. The vendor
  has no NMResultView::launch.

Layout (members were at the wrong offsets):
- NMFileView: the seven enable bytes are the **first** members (+0xc4..+0xca). Declared last,
  they had moved every other member 8 bytes down.
- NMFileRename, NMFileSearch, NMDirectoryCreate: two unused words before m_pLineEdit (+220).
- NMResultView: one unused word at +0xc4. m_reserved is a byte (+0xd8, the bools follow at
  +0xd9) and the constructor does not write it.
- **NMFileTypeIconSet** contains a `QCache<QPixmap>` member (32 bytes, the whole object) and
  does not derive from it. The vendor ctor leaves the QCache vtable in place and there is no
  NMFileTypeIconSet vtable or D0. The round-6 reading ("the vendor compiler shared the base
  vtable", line 56/87 and the old header comment) was wrong. Ctor, dtors and Instance are
  identical now.
- Implicit destructors (D1/D0 only, no D2): NMFileView, NMResultView, NMFileItem, NMResultItem.

Form:
- **main is `OPIE_EXPORT_APP(OApplicationFactory<NMFileBrowser>)`** built with
  `OPIE_NO_DEBUG` (`include/opie2/oapplicationfactory.h`). The "argv[0] launch-identity
  guard" (round 6, `cddf808ba`, kept as a deviation) is that macro: applications() =
  {"rmanager"}, and createMainWindow is called with the basename if listed, else with
  list[0]. The `latin1()` calls on the mismatch path are odebug arguments. main is identical.
- Link without `-rdynamic` (see notes/09). Our extra C2/D2/2-arg-tr/vtable exports are gone.
- SIGNAL/SLOT strings in the vendor spelling (`scripts/sigfix.py`); paste's command literals
  (`"\" " + "\""`) and its inlined confirmation box.

Dead vendor code (documented in the source, not reproduced). These are all the unexported
vendor functions apart from startup code, C2/D2 variants, moc cleanup and 2-arg tr:
- `NMFileItem`/`NMResultItem` **drawThumbnail** (0x414b4c, 0x43ad9c): the upstream filebrowser
  thumbnail cache. No GOT entry, no bal/jal, no vtable slot; the only copy of the address is
  in .pdr. It accounts for the vendor-only imports Config::readNumEntry, DocLnk(QString),
  QImage, smoothScale, QPixmap(int,int,int,Optimization), convertFromImage, imageFormat,
  QPixmap::save, QDateTime::operator==, QFileInfo::dir and QFileInfo::exists.
- `NMFileView::copyFile` (exported only because libnmui defines it; chmod/__xstat/readBlock/
  writeBlock imports).
- Uncalled NMSearchResult forwarders to m_pView: nameFilter, the current-dir getter (+200),
  isMultiSelection, isSelected and setNameFilter (0x42cc80..0x42cdc0). They are why the
  vendor exports NMResultView::nameFilter/setNameFilter.
- Uncalled helpers: NMDirectoryCreate selectAll (0x428cf0); NMFileSearch text/getter/
  selectAll (0x42a470/0x42a4b4/0x42a55c); NMSearchResult firstChild helper (0x42cba8);
  QFileInfo::size, date and type helpers (0x42cee8, 0x42d0b8, 0x42d228); NMShiftLabel text
  getter (0x43d198); a fileView/updateDir helper (0x419468); a setDir forwarder (0x430064).

Remaining differences (source form or codegen):
- QString construction forms in about 30 functions (QString(const char*) vs fromLatin1,
  copies vs assignment).
- NMFileBrowser::ButtonClicked calls showTip where the vendor inlines it (same two calls).
- The `__FILE__` path in qvaluelist.h asserts.
- Stack slots: NMFileSearch::search, chPerm. Scheduling: NMResultView ctor/dtors, selectAll.

## Multiset and immediate-argument passes 2026-12-18 (opie-vendor `4ec7b6cef`, `2164681aa`)

`scripts/refdiff.sh -m` and `-i` over all 317 common functions (notes/09). Behaviour
fixes, all verified by disassembly only (no QWS under qemu):
- **Config domains were all inverted.** "Filebrowser" (NMFileBrowser::init,
  NMSearchResult::init) and "qpe" (NMFileTypeIconSet::icon) are Config::User
  (`li a2,1`), i.e. ~/Settings/*.conf. The `$OPIEDIR/apps/resourcemanager.app`
  association file (NMFileItem/NMResultItem::launch) is Config::File (`move a2,zero`), a
  literal path. Before the fix the view settings and file-type icons came from
  cwd-relative files, and the associations from ~/Settings/<path>.conf, which never exists.
- launch(): the one-argument (const) readEntryDirect, then the launch is gated on
  `lnk.isValid()` (mLinkFile at +64), not on the exec string.
- NMSearchResult::init clears WFlag 0x200 with clearWFlags (an inline AND). Ours called
  setWFlags(getWFlags() & ~0x200), which ORs in Qt 2, so it was a no-op.
- NMFileBrowser::setMultiSelection is an empty body (0x40e328 is `jr ra`).
- NMResultView::del deletes only selectedItem(); there is no loop over the children.
- generateDir stores m_fd and makes both fcntl calls even when open() fails, and builds
  the list iterator without a null check (vendor quirks).

Source form brought to the vendor's: key() return expressions, generateDir structure,
updateDirMenu, the init functions (temporary AppLnk and pixmap paths, `== "TRUE"`).
NMFileBrowser::init fdiff went from 468 to 38 lines; generateDir from 680 to 177.

Still differing, source form only: the vendor's per-message GBK idiom
`QString s("lit"); s = codec->toUnicode("lit");` (paste, privateLaunch, the menus;
each literal is referenced twice, and paste writes the confirm block out twice);
`getFileType().lower()` re-evaluated per test in privateLaunch; and the lastDir
functions, which got worse without being edited (the per-unit inlining budget).

## Virtual-call pass 2026-12-18 (opie-vendor `72a4d92ef`, `a5e70eead`)

`refdiff.sh -v` (notes/09). Disassembly only. Behaviour fixes:
- The tip label gets `setBackgroundPixmap()` (QWidget vptr+84), not QLabel::setPixmap,
  so the tip text is drawn over the image (NMFileBrowser::init, NMSearchResult::init).
- NMFileBrowser::init deletes and clears an existing static `fileView` first.
- NMFileView::setDir ends with `setSorting(0, TRUE)` (vptr+620).
- NMFileView/NMResultView::addToDocuments name the link from `item->text(0)` (vptr+32)
  with everything from the first '.' removed; ours used the full path. No null check on
  currentItem() in the vendor (reproduced).
- NMSearchResult dtor: delete-and-clear icon, title, hlayout, zone, view, vlayout; the
  tip is left to Qt.

Layout: NMFileBrowser declares GetButtonTip first (vtable +424..+436 now match).

Source form: `gbkstring.h` is the vendor's GBK helper, `static inline QString
gbkString(const char*)` { QString r(s); r = codecForName("GBK")->toUnicode(s); return r; }.
Every vendor GBK message is this function inlined into the argument (hence each literal
referenced twice). With it NMFileBrowser::ButtonClicked went from fdiff 421 to identical,
and NMSearchResult::ButtonClicked (a switch) is identical. NMFileView::paste keeps the
old form: with our branch structure the helper exhausts GCC's inline budget there and
imports an out-of-line ~QString.

Identical now also: both addToDocuments, setDir, NMSearchResult D0/D1. Table: 239/317
identical, 50 multiset differences; `-v` differences 0 (two noise hits).

## Multiset pass 2026-12-19 (opie-vendor `3ee628dc8`)

Triage by call/vslot/constant multisets (notes 06 add129 method), then a screen
for non-QString calls and literals. Disassembly, plus the Ghidra scratch decompile
of the vendor binary (imported into the scratch project only).

Behaviour fix:
- **currentItemChanged**: the m_selState store is in a branch delay slot (above),
  so state 1 is saved. Ours re-emitted NMSelectionChanged(TRUE) on every
  selection change at /mnt. (The lesson from notes 16 again: a store "skipped"
  by a branch is often in its delay slot.)

Shape only, all now multiset-equal to the vendor:
- sizeString (both): flat `> limit` chain, `QString().sprintf(...) + "X"`;
  NMResultItem returns from each arm.
- privateLaunch (both): `getFileType().lower()` per test, one script string
  reused by assignment (`QString cmd = ""`-style init then `cmd = ...`), gbkString
  at each use, and a dead `QString` declared after `line` in each arm (ctor/dtor
  only, never read). Frames equal (1016 / 904).
- paste: rewritten from the decompile. `QString cmd` first; rc = -1 unless
  startsWith; `findRev("/")` (const char*, fromLatin1); dirSlash before the name
  copy; one shared abort exit (same-dir cut, or 否 at either replace prompt);
  final check `rc == -1` → "Paste failed!", `256` → 粘贴失败, else "Paste failed!"
  (two separate calls). gbkString now inlines fine here. Frame equal (384).
- parentDir (both) `m_currentDir + "./.."`; showFileMenu `"Open in " + name()`;
  keyReleaseEvent and cut/copy call currentItem()/firstChild() once;
  itemClicked and NMFileBrowser::eventFilter use `compare(QString(...)) == 0`;
  GetButtonImageSrc uses `s += QString(clk ? "X_clk.png" : "X.png")`.
- QMessageBox::warning calls rely on the `QString::null` default arguments.

Accepted as codegen: NMFileItem/NMResultItem::launch (the vendor duplicates the
~AppLnk per return path; an early-return form made no difference), lastDir
(duplicated block), the rest of the 39 flagged are default-QString/GOT noise.

Table: 242/317 identical (was 239), 39 multiset differences (was 48).
Runtime (VM, model=np1501, HOME=/): vendor vs ours pixel-identical over 7
screens: open 本地磁盘, select Noah-IDE, copy, paste (creates 复件_Noah-IDE),
select, paste again. Note: /mnt/UsrDisk is the persistent `vm/virt/img/usrdisk.img`
(raw, not overlaid). Paste tests write to it; the test copies were removed
afterwards with mtools (`mdeltree -i usrdisk.img ::/复件_Noah-IDE`).

## .rodata string-set pass 2026-12-19 (opie-vendor `30b3ec44b`)

Compared the `.rodata` string sets, vendor vs ours (fdiff hides literal
changes). Vendor-only: `/bin/mkdir -p "`, `/bin/touch -r "`, `ThumbSize`,
`/tmp/filebrowserThumbnailCache`, referenced only from the two uncalled
drawThumbnail copies (0x414b4c, 0x43ad9c, 4340 B each; see above,
re-checked: no bal/jal, no GOT page + addiu reference). The rest are
assert paths and merging artefacts. Shape fix: NMFileItem::isLib uses the
inline `qstrncmp("lib", base.latin1(), 3)` (literal first); only an
annotation difference remains. Disassembly only.

