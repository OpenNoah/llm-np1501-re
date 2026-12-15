# rmanager (NP1501 file manager) reconstruction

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
| NMDirectoryCreate | 19 | nmdirectorycreate.{h,cpp} (moc) | ccbb7b8a7 | reconstructed |
| NMResultItem | 8 | nmresultitem.{h,cpp} | e526a8203 | privateLaunch = NMFileItem ipk/unipk; ctor/sizeString reconstructed |
| NMFileSearch | 21 | nmfilesearch.{h,cpp} (moc), nmtreattype.h | 733450395 | reconstructed |
| NMSearchResult | 41 | nmsearchresult.{h,cpp} (moc) | c6b34ffc2 | reconstructed; vtable slot 139 call and dtor order RE |
| NMResultView | 36+3 | nmresultview.{h,cpp} (moc) | cef219562 | approximate (showFileMenu, chPerm, history); textViewActivated/Deactivated/lostFocus not exported by ours |
| NMFileView | 54 | nmfileview.{h,cpp} (moc) | a82bb0216 | approximate (paste, del, rename, newFolder, search, chPerm, menu) |
| NMFileBrowser | 47 | nmfilebrowser.{h,cpp} (moc) | 6cb95e0fe | init reconstructed; button images/tips/interval, eventFilter, updateDirMenu approximate |
| main | 1 | main.cpp | 6cb95e0fe | reconstructed |

NEEDED: identical to the vendor (`make check`).
Imports: ours 461, vendor 500 (the vendor's bodies use more Qt entry points).
Exports (`make check`): not identical. Ours-only: C2/D2 aliases for NMShiftLabel, NMSearchResult,
NMDirectoryCreate, NMResultView, NMFileSearch, NMFileView, NMFileItem, NMResultItem; NMFileTypeIconSet D0
and vtable `_ZTV17NMFileTypeIconSet` (the vendor class has no virtual dtor; audit 2026-12-15); linker
symbols (`__data_start`, `data_start`, `_gp_disp`, `__start`);
NMFileView::showFileMenu/cancelMenuTimer/viewAsText; NMResultView::launch; tr helpers.
Vendor-only: Opie::Core::OApplicationFactory<NMFileBrowser> (queryInterface, createMainWindow,
addRef, release, applications), QPaintEvent and QUnknownInterface vtables and dtors,
NMResultView::textViewActivated/textViewDeactivated/lostFocus.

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
  recovered). The vtable slot 139 call on the result view (QListView::clear) in NMFileSearch::showResult
  is not reproduced.
- NMResultView: showFileMenu entries and conditions; chPerm (confirmation only; the mode change is not
  reproduced); setDir/lastDir QStringList bookkeeping; del ends with endDeleting on success (assumed).
- NMFileView: paste (vendor 860-line body; /bin/mv -f and /bin/cp -fpR with collision handling; the
  common path only); del; rename/endRenaming; newFolder/endCreating (vendor failure text not recovered);
  search; chPerm (confirmation only) [audit 2026-12-15: the vendor never changes permissions
  either; NMFileView shows the confirmation and calls updateDir() on Yes, and NMResultView does
  nothing further]; newFolder failure text [recovered: "Folder creation failed!", caption = the
  folder name, button "Ok"]; showFileMenu; generateDir root-column setup (/mnt root: TotalSize
  and UsableSize columns; widths approximate); the SD entry shown only when Global::Np1000_getSdSize
  succeeds (vendor order of the three calls reproduced as one call in NMFileItem only).
- NMFileBrowser: GetButtonImageSrc: search (button 4) image name not recovered (the other names are the
  vendor's: delete, paste, cut, copy, rename, new); GetButtonIntervalWidth returns 0 and GetButtonTip is
  empty (vendor values not recovered); updateStateLabel, updateDirMenu, eventFilter approximate;
  SIGRTMIN+1 action installed with SIG_IGN (vendor sa_handler not recovered); movingPath scroll step -1.
  [Audit 2026-12-15: the images and tips are recoverable. The image names include "search.png",
  with `X.png`/`X_clk.png`/`X_gry.png` (disabled) states. The tips are NMFileBrowser::tr of
  "clicked to search", "clicked to creat new folder", "clicked to rename the select file",
  "clicked to copy the select file", "clicked to cut the select file", "clicked to paster the
  file" and "clicked to delete the select item". The per-button mapping is not yet decoded.]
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
  showMainWidget.]

## Open items

1. Runtime test (QWS and the device needed): not done. Every class is untested.
2. Exports: C2/D2 aliases and the missing OApplicationFactory and textView/lostFocus exports (see above).
3. Approximated bodies (above): NMFileView paste/del/rename/newFolder/search/chPerm/menu;
   NMResultView menu and chPerm; NMFileBrowser images/tips/updateDirMenu/eventFilter.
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
