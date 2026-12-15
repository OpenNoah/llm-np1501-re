# rmanager audit (read-only) — PARTIAL, paused on request

Auditor scratch: build copy + tools in
`<scratch>/audit/{build,tools}`
(`tools/ann.py` = annotated objdump with GOT/string/jal resolution; `tools/brief.py` = calls/strings
summary, **includes `jr t9` tail calls**; `tools/strdiff.py`, `tools/constdiff.py`; `tools/vt.py` =
vtable slot -> function name from the vendor binary's own vtables). Vendor = `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/rmanager`.
No repo files were modified; no commits.

Status: Task 1 done. Task 2 done for NMFileView (most functions), NMFileBrowser::ButtonClicked,
and moc tables; the other classes were triaged only from the string/callee diffs (marked TRIAGE).
Task 4 partly done.

---------------------------------------------------------------------------------------------------
## 1. Build / tool re-run (confirmed)

- Copied the tracked files (`git ls-files`, 27 files) to the scratch dir and ran `make`, `make partial` and `make check`
  with absolute LIBDIR/QTDIR/OPIEINC/NMINC. All of them build with no errors.
- `make check`: **NEEDED: identical** (confirmed). Exports differ (expected). The diff matches the notes, except for:
  - ours also exports **`_ZTV17NMFileTypeIconSet`** (vtable) plus D0. The vendor has neither, so the vendor class has
    **no virtual destructor and no vtable**. Ours declares a virtual dtor (`nmfiletypeiconset.h`). The notes
    list "NMFileTypeIconSet D0" but not the vtable. This is an object-layout difference (vptr) in ours. It is only
    harmless because the class is private to the app. Fix: make `~NMFileTypeIconSet()` non-virtual.
  - The export lists also contain linker symbols (`__data_start`, `data_start`, `_gp_disp`, `__start`) that only ours has.
    This is noise, but the notes do not mention it.
- Imports (UND, unique): ours **461**, vendor **500** — confirmed.
- Vendor export count: `nm -D --defined-only` gives 352 (6 of them are `A` symbols, so 346 non-absolute). The `make check` list has 360 lines.
  The notes' "351 dynamic FUNC/OBJECT symbols" **could not be reproduced** with any count I tried. Doc correction needed
  (state the method, or use 352/346).
- Shape counts: the per-class table (87/118/100 of 305; per-class rows) **reproduces exactly**, but only with
  **`cmp-dynfuncs.py --disasm`** (which reports identical=88/differing=121/size=101 of 310 common names; the 5 names
  outside the table are main, _init, _fini, __libc_csu_init, __libc_csu_fini). `--shape` gives identical=162,
  differing=47, size-differs=101, which **does not** match the table. The section header says "`--shape` method"
  and is wrong. Breakdown by my per-name classifier: bytes-identical 28, disasm-identical 61, shape-identical 73,
  same-size different shape 47, size differs 101. Helper row: Q* names are QArray(3), QCString(2), QCache(5), QGList(1),
  QList(5), QStrList(7), QWidget(3) = 26. The notes list only five families; QArray and QList are missing.
- Callee check: `cmp-callseq.py` gives **common=310 identical=228 differing=82**, which confirms the notes. Per-class
  counts match the notes (NMFileView 31, NMFileBrowser 14, NMResultView 10, NMFileItem 7, NMSearchResult 6, NMResultItem 5,
  NMFileSearch 3, NMFileRename 2, NMDirectoryCreate 2, NMFileTypeIconSet 1, main 1). **All 82 are size-differs.**
- **Tool limitation (important):** `cmp-callseq.py` records only `jalr t9`/`jal`. It does **not** record `jr t9` tail calls.
  Several "identical" functions really differ:
  - `NMFileBrowser::toRootDir` (vendor 0x43d6c0: `activate_signal("toRootDir()")` via `jr t9`; ours: tail-calls
    `NMFileView::toRootDir()`).
  - `NMFileView::textViewDeactivated` (vendor 0x43d700: signal emit; ours: empty).
  - `NMFileView::setShowHidden` / `setShowSymlinks` (vendor 8 bytes: store only; ours tail-calls updateDir).
  - `NMFileView::entrySearchDir` (vendor tail-calls generateDir; ours setDir).
  - `NMResultView::run` (vendor NMResultItem::launch(); ours NMResultView::launch(item)).
  - `NMFileItem::isLib` (vendor references the string "lib"; ours does not; not yet examined).
  - `NMFileBrowser::setMultiSelection` (ours has an unresolved tail call; not examined).

  The "identical 228" figure therefore overstates agreement. With tail calls counted, at least **7 more** functions
  differ in callee sequence. Suggest fixing cmp-callseq.py so that it treats `jr t9` (with a preceding `lw t9,N(gp)`) as a call.

---------------------------------------------------------------------------------------------------
## 2. Systemic findings (affect many functions)

S1. **moc tables differ from the vendor (signals vs slots). Several connects in ours will fail at run time.**
Evidence: vendor `staticMetaObject` bodies (strings and new_metadata counts):
  - NMFileView: vendor 22 slots + **7 signals: toRootDir(), endPasting(), endDeleting(), dirChanged(),
    textViewActivated(QWidget*), textViewDeactivated(), NMSelectionChanged(bool)**. Ours has 28 slots and 4 signals:
    toRootDir/textViewActivated/textViewDeactivated are *slots*, and viewAsText/showFileMenu/cancelMenuTimer are extra slots that
    are not NMFileView members in the vendor. Vendor `NMFileView::textViewActivated` @0x43e734 (440 bytes) is the moc
    signal emitter (receivers()/QGListIterator loop). Ours (nmfileview.cpp:503-509) has empty slots.
    Vendor `NMFileView::toRootDir` @0x43d780 is a signal (32 bytes). Ours (nmfileview.cpp:217-220) does setDir("/mnt/").
  - NMResultView: vendor signals clickDirItem(QString), endDeleting(), fileChanged(E_TreatType,QString), **lostFocus(),
    dirChanged(), textViewActivated(QWidget*), textViewDeactivated()**. Ours lacks the last four except dirChanged
    (nmresultview.h:66-70). Slot access also differs: the vendor has run/addToDocuments as *protected*.
  - NMFileBrowser: vendor slots changeCaption, **showTip(const QString&), hideTip()**, cardMessage, updateDirMenu,
    updateStateLabel(bool), dirSelected, cleanUp, accept, movingPath. Vendor signals lostFocus(), **toRootDir()**.
    Ours declares showTip/hideTip/toRootDir as plain methods (nmfilebrowser.h:46-48).
    **Bug:** nmfilebrowser.cpp:119-120 `connect(fileView, SIGNAL(endDeleting()), this, SLOT(hideTip()))` targets a
    non-slot, so Qt prints "No such slot" and the tip is never hidden.
  - NMSearchResult: vendor slots include **showTip(const QString&), hideTip()** (17 slots). Ours has 15 and lacks them.
    **Bug:** nmsearchresult.cpp:115 `SLOT(hideTip())` has the same problem.
  - NMFileSearch: vendor slots showResult(), **setSearchDir(QString)**. Ours has only showResult.

  Severity: LOGIC (broken signal wiring). Fix: move the declarations into the matching `public slots:`/`signals:` sections
  in vendor order. Delete the bodies of functions that become signals (moc generates them). Make NMFileBrowser::toRootDir a signal and
  connect it the way the vendor does (not yet traced).

S2. **Translation context: ours calls `QObject::tr`, the vendor calls `<Class>::tr`.** Examples: NMFileView ctor, setDir,
    endRenaming, del, chPerm, generateDir; NMResultView ctor/setDir/del/chPerm/showFileMenu; NMFileBrowser::init.
    In Qt 2.3, `QObject::tr` translates in the "QObject" context, so the vendor's `rmanager.qm` (class contexts) will **not**
    translate these strings. Severity: LOGIC (UI language). Fix: use `tr()` unqualified inside the members (moc provides
    `Class::tr`). [Speculation: not checked against the .qm contexts.]

S3. **Dialogs: wrong parent and show method.** Vendor NMFileView::newFolder (0x40f86c `lw s0,12(s2)`), rename (0x413344) and
    search create the dialog with parent = `this->parentObj` (QObject +0xc), cache it in a member
    (+0xe0 NMDirectoryCreate, +0xdc NMFileRename, +0xe4 NMFileSearch), and show it through vtable slot 44 =
    **QWidget::showMaximized()** (slot resolved with tools/vt.py from `_ZTV17NMDirectoryCreate`). Ours: parent = `this`,
    newFolder/search create a new dialog on **every** call (leak), and call `show()` (nmfileview.cpp:438,443,465,468,484,487).
    Severity: LOGIC/UI. Fix: cache the dialogs and use `parent()` and `showMaximized()`.

S4. **Debug prints are in the wrong places.** Ours prints qDebug("#%s#\n") in itemClicked/itemDblClicked (nmfileview.cpp:249,260). The vendor
    does not print there; it prints in currentItemChanged ("#%s#\n"), newFolder and endCreating ("####%s####\n"). COSMETIC.

S5. Member layout comments do not match what ours compiles to. For example, ours places NMFileRename/NMDirectoryCreate/NMFileSearch members
    8 bytes lower than the vendor (vendor m_pLineEdit +0xdc, ours +0xd4). nmfilesearch.h's claim "placeholders kept so that the
    offsets match the vendor" is false. NMFileView members are also at different offsets from the nmfileview.h comment
    (ours bools at +0xdc.., vendor +0xf1..). Not an ABI issue: NMQDialog has no data members and QListView is 0xc4 in both. COSMETIC/doc.

---------------------------------------------------------------------------------------------------
## 3. Per-function findings (NMFileView — behaviour-critical; vendor addresses are function starts)

Vendor NMFileView fields recovered: +0xc4..+0xca enable bytes (196 search, 197 delete, **198 paste-available**, 199 cut,
200 copy, 201 rename, 202 new-folder; from NMFileBrowser::ButtonClicked's jump table @0x444768). +0xcc dnotify fd,
+0xd0 currentDir, +0xd4 history list, +0xd8 list, +0xdc rename dlg, +0xe0 mkdir dlg, +0xe4 search dlg, +0xe8 item being
renamed, +0xec last clicked item, +0xf0 saved isSelected, +0xf1..f3 show flags, +0xf4 menuKeepsOpen, +0xf8 nameFilter,
**+0xfc clipboard path (single QString)**, **+0x100 paste mode**, **+0x104 selection state**.

| function | vendor | finding | severity | fix |
|---|---|---|---|---|
| ctor (nmfileview.cpp:45) | 0x41949c | vendor: mode(+0x100)=0 and **state(+0x104)=3**, enable bytes init (196=1, others 0). Ours sets m_pasteMode=3 (wrong field) and has no state/flags. Connect strings with spaces are normalised by Qt (cosmetic). | logic (minor) | m_pasteMode=0; add state=3 and the flags |
| cut()/copy() (342-360) | 0x412920 | vendor: mode=1/2; clears list +0xd8; takes **only the first selected item**: clip(+0xfc)=filePath, byte +0xc6=1, **emit NMSelectionChanged(TRUE)**, return. Ours appends all selected items, sets no flag, emits nothing. | **logic** | single-path clipboard, set +0xc6, emit |
| paste() (362-396) | 0x424184 (9280 B) | Fully decoded (0x424184-0x4264f0). Vendor: if `currentDir.startsWith(clip)` → result -1 → "Paste file"/"Paste failed!"/"Ok". Split clip into parent (left(findRev("/")+1)) and name. **cut:** same dir → no-op; target exists → 提示信息/文件已存在,确定替换?/是/否; **No aborts** (goes to finish); Yes → processEvents → `/bin/mv -f "CLIP" "CURDIR"` (**destination is the directory**). **copy:** same dir → loop prefixing name with **"复件_"** until free; exists → same confirm; `/bin/cp -fpR "CLIP" "CURDIR"` or, if renamed, `/bin/cp -fpR "CLIP" "CURDIR/复件_NAME"`. Finish: system("sync"); clip=null; +0xc6=0; mode=0; updateDir(); endPasting(); **emit NMSelectionChanged(TRUE)**. Then: rc==256 → 粘贴失败/磁盘空间不足!/确定; other non-zero → tr("Paste file")/tr("Paste failed!")/tr("Ok"). Ours: loops a list; target = dir+name (**different semantics when a same-named directory exists**: ours moves/copies *into* it); No skips only that item; no self-paste check; no 复件_; no disk-full text; emits FALSE; never clears the clipboard/mode. | **logic** | reimplement as above |
| del() (398-427) | 0x413e2c | vendor: collect the paths of all selected items; for each `system("/bin/rm -rf \"P\";sync")`; on non-zero: endDeleting(), warning(tr("Delete"), tr("Delete failed!"), tr("Ok")), then falls to endDeleting() **again**. No selectedItem()==0 early-out (empty list → endDeleting), **no removeItem** (refresh is left to dnotify). Ours: no `;sync`, removes items, early-out, single endDeleting. | logic (moderate) | match command and flow |
| rename() (429-444) | 0x412ba0 | vendor: item=currentItem() → +0xe8; item->pixmap(0) (vslot 10); ensureItemVisible; horizontalScrollBar()->setValue(0); saves isSelected → +0xf0; builds the selected list (not decoded); dialog cached at +0xdc, parent=parent(); `dlg->setText(item->text(0))` through **virtual NMFileRename::setText (slot 104)**; selectAll; showMaximized. Ours: show(), parent this, getFileName(); NMFileRename::setText non-virtual in ours. | logic/UI | as vendor |
| endRenaming() (446-461) | 0x41e218 | vendor: requires dlg && item; **if dlg->result()!=Accepted (+156≠1): setSelected(item, saved) and clear +0xe8; return**. Else rename(dlg->text()); on failure warning(tr("**Rename file**"), tr("Rename failed!"), tr("&Ok")). No updateDir. Ours: no result() check, caption "Rename", compares names, calls updateDir. | logic | check result(); caption "Rename file" |
| newFolder() (463-469) | 0x40f764 | see S3; vendor setCurrentDir(currentDir) on each call, connects lostFocus→endCreating once. | logic/UI | |
| endCreating() (471-480) | 0x40f340 | vendor: dlg(+0xe0) && **result()==1** → `path = QString("%1/%2").arg(currentDir).arg(dlg->text())`; `mkdir(path.local8Bit(), 0777)`; on failure `warning(this, dlg->text(), tr("Folder creation failed!"), tr("Ok"))` (**caption = folder name**); on success `system("/bin/sync")`. No updateDir. Ours: uses sender(), **creates the folder even on cancel**, QDir::mkdir, no message, updateDir. **RE item "failure text not recovered" → RESOLVED.** | **logic** | as vendor |
| chPerm() (495-501) | 0x418a38 | vendor: collect selected paths (unused); warning(tr("Change permissions"), tr("Are you sure?"), tr("Yes"), tr("No")); **if Yes → updateDir()** (0x419270). **There is no chmod/system call anywhere in the function.** The notes' claim "vendor changes the mode bits" is **wrong**. Ours lacks only updateDir (and uses QObject::tr). | logic (minor) | add updateDir on 0 |
| search() (482-488) | 0x40f8d4 | vendor also connects `fileChanged(E_TreatType,QString)` → `treatFileChanged(E_TreatType,QString)`; dialog cached (+0xe4), parent(), showMaximized. Ours lacks that connect. | **logic** | add connect |
| treatFileChanged() (511-516) | 0x419418 | vendor: mode(+0x100)=type; clip(+0xfc)=path; updateDir(). This is how cut/copy from search results reaches the file view. Ours ignores the arguments. | **logic** | as vendor |
| entrySearchDir (490-493) | (tail call) | vendor calls generateDir(dir) directly (no history, no /dev check); ours calls setDir. | logic (minor) | |
| itemClicked() (247-256) | 0x423ca4 | vendor: if item == last clicked(+0xec) → itemDblClicked(item). Else if dir and (filePath ends ".." or == "/mnt/UsrDisk" or == "/mnt/mmc") → setDir(filePath) **without** updating +0xec. Else +0xec = item. Ours: setDir for **every** directory on a single click; no second-tap-to-open. | **logic** | as vendor |
| itemDblClicked() (258-275) | 0x4236b0 | same logic as ours (dir → setDir; launch()==-1 → GBK warning). Only the debug print differs. | codegen/cosmetic | |
| keyReleaseEvent() (239-245) | 0x423ae8 | key 0x1005/0x1004; dir → setDir(filePath); file selected → itemDblClicked; file unselected → item->setSelected(TRUE) (QListViewItem vslot 15). Ours always calls itemDblClicked (launches an unselected file). | logic (minor) | |
| currentItemChanged() (306-309) | 0x40f0ec | vendor state machine: state = 1 at /mnt; 3 if no selection; 0 if ".." selected; 2 otherwise. Same as +0x104 → emit(FALSE). Else store and set the enable bytes: s1 all 197..202=0 (198 too); s0/s3: 202=1, 197/199/200/201=0; s2: 197,199,200,201,202=1; then emit(TRUE). Ours: emit(selectedItem()!=0). The buttons' enabled state depends on this. | **logic** | as vendor |
| selectAll() (518-521) | 0x4133a8 | vendor selects **only non-directories** (setSelected(item,TRUE) for !isDir). Ours selects all. | logic (minor) | |
| setDir() (99-111) | 0x418290 | vendor: /dev warning (same strings, NMFileView::tr); history.append(currentDir); generateDir(dir); **setSorting(0, TRUE)** (vslot 155). Ours calls setCurrentItem(firstChild()) instead of setSorting. | logic (minor) | |
| generateDir() (113-194) | 0x416e64 | TRIAGE (not fully decoded). Vendor: the current/selected item is `firstChild()` (vslots 151/149). Ours uses the first *created* item, which differs after sorting. At /mnt the vendor uses the **QString&** overload `Global::Np1000_getSdSize(QString&,QString&)` with puts("#####true##...")/("#####false##...") and an "UsrDisk" special case; ours uses the double& overload. The vendor sets the enable bytes (+0xc6/+0xca) here. Column setup values (170/60/80, 240/60, align 2) match. | logic (partial) | decode fully |
| updateDir() (196-199) | 0x41891c | vendor: if currentDir startsWith "/mnt/mmc", calls getSdSize(double&,double&); the result only feeds an `== "/mnt"` comparison whose result is discarded. In the end it always calls generateDir(currentDir). | codegen (equivalent) | |
| setNameFilter() (89-92) | 0x4193b0 | vendor assigns and then calls **updateDir()**. Ours only assigns. setShowHidden/Symlinks: vendor stores only; ours also calls updateDir (reverse). | logic (minor) | |
| resizeEvent() (222-227) | 0x40e6f4 | vendor: `width() - 2*lineWidth - colW(1) - **colW(2)** - 20`. Ours omits colW(2), which matters for the 3-column /mnt view. Window inventory line in the notes is also missing the col2 term. | logic (layout) | add -columnWidth(2) |
| parentDir() | 0x41cd50 | same (fromLatin1 vs QString(char*)). | codegen | |
| lastDir() | 0x417cfc | the vendor has an extra operator== on the history (not decoded). TRIAGE. | ? | |
| addToDocuments() | 0x40ee28 | same calls (regex "\..*", replace, setName, setFile from filePath, writeLink). | codegen | |
| copyFile() (528-543) | 0x40e7d8 | vendor opens with IO_Raw (0x41/0x42), uses latin1() (ours local8Bit()), checks partial writes. It has no callers in the vendor (not called by any vendor function). | cosmetic | |
| textViewActivated/Deactivated, toRootDir | see S1 | signals in the vendor. | logic | |

---------------------------------------------------------------------------------------------------
## 4. NMFileBrowser (partial)

- **ButtonClicked** (vendor 0x41ce80; ours nmfilebrowser.cpp `ButtonClicked`). The jump table maps 4 search, 5 delete,
  6 paste, 7 cut, 8 copy, 9 rename, 10 new; this matches ours. Differences: (a) **every action is gated** by fileView's enable byte
  (196..202). Ours does not gate. (b) delete: after "确定删除?" Yes, the vendor shows the tip label (+0x100) with "删除中...\n请稍候.."
  (vslot 39 show, 113 setText) before `QTimer::singleShot(0, fileView, SLOT(del()))`. paste likewise with "粘贴中...\n请稍候..".
  Ours shows no tip. (c) `system("sync;cat /proc/jz/ssfdc")` runs **after every button** (all paths reach 0x41d470).
  Ours runs it only in the default case. Severity: LOGIC.
- **GetButtonTip** (vendor 872 B): tips **are recoverable**. NMFileBrowser::tr of "clicked to search", "clicked to
  creat new folder", "clicked to rename the select file", "clicked to copy the select file", "clicked to cut the select
  file", "clicked to paster the file", "clicked to delete the select item"; default → `NMTitleButtonsInterface::GetButtonTip`.
  **RE item nmfilebrowser.cpp:222 → resolvable.** The per-button mapping (jump table) was not yet decoded.
- **GetButtonImageSrc** (vendor 1888 B): names include **"search.png"** and three states: `X.png`, `X_clk.png`,
  **`X_gry.png`** (disabled). Ours has no `_gry` and no search name. **RE item nmfilebrowser.cpp:153 → resolvable.**
  State→suffix mapping not decoded yet.
- GetButtonIntervalWidth: the vendor has a `li 2` constant that ours lacks (constdiff). Not decoded yet. RE item :217 is probably resolvable.
- ctor (vendor 936 B vs 372): vendor compares the name with "RM_html" and creates "/mnt/UsrDisk/娱乐/网页阅览/" with QDir::mkdir, then calls init(). TRIAGE.
- dtor: vendor calls `system("sync")` and has six virtual deletes; ours has neither. TRIAGE.
- eventFilter (832 vs 60), updateDirMenu (2520 vs 180; strings "My Disks", "LOCAL", "FOLDER", "SD_CARD", "local:",
  "storage:", "/mnt/mmc", "/mnt/UsrDisk"; NMFileTypeIconSet icon; font metrics; timer), updateStateLabel (posted
  QPaintEvent), movingPath (vendor calls QTimer::changeInterval): approximations already admitted in the notes, now with more evidence. TRIAGE.
- init: vendor strings "TRUE" vs ours "FALSE" (×2), probably Config defaults. **Unchecked, possibly a logic inversion.**

## 5. Other classes (TRIAGE from string/callee diffs only; not yet verified in disassembly)

- **NMDirectoryCreate::procOK** (vendor 2544 vs 1968): the vendor validates input. Empty → 信息提示 / "请输入文件夹名称!" / 确定;
  existing name → "文件(夹)名已存在，请重新输入!". Ours lacks both. LOGIC.
- **NMFileItem::rename** (2660 vs 2048): the vendor asks "文件重名,确定替换?" (是/否) on a name collision. Ours does not. LOGIC (file op).
- **NMFileSearch::showResult** (2664 vs 2072): the vendor shows "搜索中..." / "请稍候..." / "搜索完毕" / "没有找到相应的文件!" / 确定.
  Ours lacks these. NMFileSearch::search: the vendor uses the "gbk" codec, memset and strcat. LOGIC (UI).
- **NMFileItem::key / NMResultItem::key** (4420 vs 4016): the vendor builds the sort key with `sprintf("%08d", size)` and
  lower(). Ours differs, so sort order may differ. LOGIC (minor).
- NMFileItem::privateLaunch / NMResultItem::privateLaunch: the vendor calls **pclose** twice; ours has no pclose in the
  diff (ours-only fgets/atEnd). **Possible popen leak in ours: unchecked.** The string-count differences are
  codegen (the vendor builds each GBK string as QString(lit) and then codec->toUnicode(lit)).
- NMResultView::showFileMenu (4112 vs 1992): the vendor uses icon menu entries (Resource::loadPixmap ×6, QIconSet, MimeType, "Open in ",
  run/rename/cut/copy/paste/deselectAll, separators). Ours has text-only items with different entries. Already admitted as approximate.
- NMResultView::chPerm: confirmation only, **no updateDir and no chmod** in the vendor. Ours matches apart from tr.
- NMResultView::setDir/lastDir: ours emits dirChanged() and does an assignment that the vendor does not. TRIAGE.
- NMSearchResult::ButtonClicked: the vendor has the same delete confirm + "删除中..." tip as NMFileBrowser. TRIAGE.
- main (2912 vs 464): the vendor uses **showMainDocumentWidget**; ours uses showMainWidget. The vendor compares the argv[0] basename with
  "rmanager" three times. This settles the "Not yet checked: showMainWidget/showMainDocumentWidget" notes item: the vendor uses showMainDocumentWidget.
- NMFileTypeIconSet::icon, NMFileRename/NMDirectoryCreate/NMFileSearch ctors, NMFileItem/NMResultItem ctor/launch/
  sizeString: the diffs are only QString temporaries, readEntryDirect const-overload and AppLnk dtor. These look like codegen. TRIAGE.

## 6. RE: items re-examined

- **NMFileItem/NMResultItem owner window (`listView+0xc`)**: in Qt 2.3.10, `QObject` is laid out as vptr +0, flags
  bitfield +4, objname +8, **parentObj +0xc**, childObjects +0x10 (qt-2.3.10/include/qobject.h:110-125; metaObj is
  static). So `*(listView+0xc)` **is `listView()->parent()`**. This was confirmed from the layout, and the same pattern
  appears in NMFileView::newFolder (0x40f86c) for the dialog parent. The notes' statement "QObject +0xc is childObjects" is
  **wrong**. Status: RESOLVED (static evidence).
- nmfileview.cpp:473 "failure text not recovered": **RESOLVED** ("Folder creation failed!", caption = folder name, "Ok").
- nmfileview.cpp:497 chPerm "vendor changes mode bits": **WRONG**. The vendor does no chmod; it asks and then calls updateDir.
- nmfilebrowser.cpp:153 (search image) and :222 (tips): **RESOLVABLE** (strings above); mapping still to decode.
- nmfilesearch.cpp:9/122 slot 139: tools/vt.py confirms that slot 139 = `QListView::clear()` (on the NMFileView vtable).
- NMDirectoryCreate "accept() is virtual slot 101": confirmed `QDialog::accept()` at slot 101 of `_ZTV17NMDirectoryCreate`
  (102 = reject, 39 = show, 40 = hide, 44 = showMaximized).
- The other RE items were not re-examined (unfinished).

## 7. Notes (15-rmanager.md) corrections

1. Line 6: "351 dynamic FUNC/OBJECT symbols" is not reproducible. Use 352 defined dynamic symbols (346 excluding 6 ABS), or state the method.
2. Line 42: "`cmp-dynfuncs.py --shape` method" → "`cmp-dynfuncs.py --disasm`". With --shape the totals are 162/47/101.
3. Line 59: helper names → "QArray, QCString, QCache, QGList, QList, QStrList, QWidget".
4. Line 62 section: add "cmp-callseq ignores `jr t9` tail calls; at least 7 'identical' functions differ (NMFileBrowser::toRootDir,
   NMFileView::textViewDeactivated/setShowHidden/setShowSymlinks/entrySearchDir, NMResultView::run, NMFileItem::isLib)".
5. Lines 66-67: "The differences are QString temporary order, codecForName calls, and the approximated bodies". This
   understates them. Many are real logic differences (sections 3-5): itemClicked, currentItemChanged, cut/copy, paste,
   endCreating, endRenaming, treatFileChanged, search connect, ButtonClicked gating, procOK validation, NMFileItem::rename confirm.
6. Lines 71-73: replace "Qt 2.3.10 QObject +0xc is childObjects, so the owner is not confirmed" with "+0xc is parentObj;
   owner = listView()->parent() confirmed from the layout".
7. Line 85 / line 89 and audit row nmfileview.cpp:497: "chPerm (confirmation only; the mode change is not reproduced)" and
   "Vendor changes mode bits" → "vendor: confirmation, then updateDir() on Yes (NMFileView) / nothing (NMResultView); no mode change".
8. Line 88-89: newFolder "vendor failure text not recovered" → recovered (see section 3). Audit row nmfileview.cpp:473 → resolved.
9. Lines 92-94: search image name and tips are recoverable ("search.png", `_gry` variants, the "clicked to ..." tips).
10. Line 28/40: also list the missing NMResultView signals lostFocus/textViewActivated/textViewDeactivated and the
    missing NMFileBrowser::toRootDir signal and showTip/hideTip slots (S1). Note that the hideTip connects fail at run time.
11. Line 35-37: add `_ZTV17NMFileTypeIconSet` (ours has a vtable; the vendor class has none).
12. Lines 113-114 (window inventory): NMFileView resizeEvent also subtracts columnWidth(2) (vendor 0x40e760).
13. Line 118: showMainWidget vs showMainDocumentWidget → the vendor uses showMainDocumentWidget (main).
14. Header comments: nmfilesearch.h (offset claim), nmfileview.h (offsets) do not match the compiled layout (S5).
15. Audit round 2 table: 47 rows = 6 N/A + 41 UNRESOLVED. The arithmetic is consistent. Rows that change status per section 6: nmresultitem.cpp:189 and
    nmfileitem.cpp:226 (owner) → CONFIRMED-static; nmfileview.cpp:473 → resolved; nmfileview.cpp:497 → evidence wrong;
    nmfilebrowser.cpp:153/:222 → resolvable; nmdirectorycreate.cpp:92 (slot 101) → confirmed. The table's premise that every
    row needs a run is too strong: several rows are settled statically.
16. Untracked build products exist in the source dir (opie-vendor/noah-apps/rmanager: *.o, *.moc, rmanager,
    librmanager-partial.so, exports/imports/needed.*). There is no .gitignore entry for them; consider adding one.

## 8. Not done / remaining

- Full disassembly comparison of the non-NMFileView classes (section 5 is triage only). This includes NMFileItem::privateLaunch
  (pclose question), NMResultView (10), NMSearchResult (6), NMResultItem (5), NMFileSearch (3), NMFileBrowser remaining (12), main.
- The ≥30-function sample of "identical" functions: only the tail-call scan (all 228) and the constant/offset scan of the 88
  same-size, callee-identical functions were done. Those scans found only the offset shifts (S5), the GetButtonIntervalWidth constant and the items in section 1.
  A line-by-line control-flow comparison of 30 identical functions was **not** done.
- generateDir full decode, lastDir, rename's selected-list loop, GetButtonTip/ImageSrc mapping, NMFileBrowser::init "TRUE" vs "FALSE".
