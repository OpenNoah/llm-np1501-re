# libnmui.so.1 reconstruction (NP1501, JZ4740, MIPS o32, Qt/Embedded 2.3.10 + Opie)

Vendor binary: `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libnmui.so.1.0.0` (251,680 bytes,
stripped; `libnmui.so`, `.so.1`, `.so.1.0` are symlinks). SONAME `libnmui.so.1`, NEEDED
`libqte.so.2 libstdc++.so.6 libm.so.6 libgcc_s.so.1 libc.so.6` (no libqpe: the library's
Config/DocLnk/Global/QPEApplication imports resolve through the application's libqpe), RPATH `/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/lib`.
It holds the file browser (NMFileItem, NMFileView, NMFileBrowser), the rename dialog
(NMFileRename), the save-file dialog (NMSaveFileItem, NMSaveFileView, NMSaveFileDialog), the
icon-view item NMQIconViewItem and the file-type icon cache NMFileTypeIconSet.

Source: `opie-vendor/noah-libs/libnmui/` (Makefile: `make`, `make VENDORPATHS=1`, `make check`,
`make fd F=sym`). Public headers under the vendor's names: `nmfilebrowser.h`, `nmfilerename.h`,
`nmqiconviewitem.h`, `nmfiletypeiconset.h`, `nmsavefiledialog.h` (no vendor header exists for the
last two; names guessed); private `gbkstring.h`.

**Result (strict fdiff, FD_STRICT=1 FD_DATA=1): 255 of 263 exported functions identical (Re-sweep 2026-12-22 (fdiff.sh with branch lines compared, np1501 1997e8e): 254; NMSaveFileView::lastDir's `beq` operand order); the 2 unexported dnotify signal handlers, all
13 vtables, the moc statics, exports, imports, NEEDED/SONAME/RPATH identical (`make check`). The 8
remaining functions have the same or nearly the same size and match the vendor's behaviour under
emu.py (below); runtime behaviour in the VM identical (VLE, rmanager, photo)**

## Users

56 ELF files in the rootfs NEED libnmui, 33 import NM* symbols: NMFileBrowser (photo, audio, VLE,
...), NMSaveFileDialog (VLE; libide.so derives from it), NMQIconViewItem (photo, ...). rmanager
NEEDs it but imports nothing from it: it carries its own (later) copy of the file-browser classes
(notes 15).

## Objects, link order, flags

| # | unit | vendor range | contents |
|---|---|---|---|
| 1 | filebrowser.cpp | 0xcfd0-0x1ef64 | NMFileItem, NMFileView, NMFileBrowser (interleaved); static `dirChangedSignal` 0x1bc44 |
| 2 | nmfilerename.cpp | 0x1ef70-0x2065f | NMFileRename |
| 3 | nmqiconviewitem.cpp | 0x20660-0x20cff | NMQIconViewItem |
| 4 | nmfiletypeiconset.cpp | 0x20d00-0x2185f | NMFileTypeIconSet + QCache<QPixmap> |
| 5 | savefiledialog.cpp | 0x21860-0x35267 | NMSaveFileItem/View/Dialog; static `dirChangedSignal` 0x2fe50 |
| 6-8 | moc_nmfilebrowser, moc_nmfilerename, moc_nmsavefiledialog | 0x35270-0x377d3 | moc output as separate objects linked last (each with its static init/fini; the vtables live there: key function className) |

Boundaries from address ranges, the weak/thunk tails of each unit, alignment and the three
.ctors entries. Flags: `-O2 -fPIC -DQWS -fno-exceptions -fno-rtti` (no .eh_frame entries for the
code, no typeinfo). The GBK literals are written as UTF-8 and converted by
`-finput-charset=UTF-8 -fexec-charset=GBK`. `.bss` order: NMFileBrowser::fileView (a static
member in the 2010 library), NMFileTypeIconSet::iconSet, NMSaveFileDialog::fileView, then the five
metaObj pointers.

VENDORPATHS=1: QValueList's Q_ASSERT puts `__FILE__` = the vendor's
`/home/log/gui/np1500/source/qt-2.3.10/include/qvaluelist.h` into .rodata. The Makefile then
re-runs itself under bwrap with our Qt tree bound at that path (nothing is created on the real
filesystem), so the string and the .rodata layout match. The RPATH is always the vendor's.

## Sizes, members, vtables

Class sizes from the apps' operator new: NMFileBrowser 260, NMSaveFileDialog 268, NMFileView /
NMSaveFileView 236, NMFileRename 228, NMFileItem / NMSaveFileItem 48. Member offsets from the
stores (listed in the headers). The 2007 vendor SDK header (noahmobile/nmfilebrowser.h) is older
than the library: there fileView is an instance member and 16 members exist; the 2010 library
has the static fileView, sizeString(double), setNeedConfirm, updateStateLabel and the four title
button overrides in the order GetButtonTip, GetButtonImageSrc, ButtonClicked,
GetButtonIntervalWidth (vtable order). All 13 vtables and the 5 staticMetaObject functions are
identical. NMFileView +200 is the dnotify descriptor (`fd`).

## Sources and method

- Ghidra decompile of the vendor library (imported into the shared project) with refcount noise
  removed and GOT-relative strings resolved; vendor disassembly (mipsdis).
- rmanager's filebrowser.cpp / nmfilerename.cpp / nmfiletypeiconset.cpp (notes 15): functions
  of the same size were taken over (69 same-size pairs; most compiled identically at once).
- The upstream Opie file browser (`noncore/unsupported/filebrowser`): the library still carries
  FileView::cut/copy/paste/del/newFolder/chPerm/lastDir (upstream strings "Cut file",
  "/Copy of ", "/bin/cp -fpR", "Can't show /dev/ directory."), with the shell commands run
  through local8Bit() and without the updateDir() calls after cut/del/newFolder (the dnotify
  signal refreshes the list), plus the dead FileItem::drawThumbnail in the save unit.
- savefiledialog.cpp is the vendor's copy of the file-browser classes (all common functions
  have the same sizes): it was generated from filebrowser.cpp with the classes renamed, then the
  save-specific functions were written.
- Strict sweep of all 263 exported functions after each batch; the 2 unexported signal handlers
  and the moc statics by address range.

## Library vs rmanager (the two copies of the classes)

- Title buttons: the library has 4 delete, 5 rename, 6 select all/none (SetCustomButtons 2, or 3
  with multi-selection); every ButtonClicked exit runs `system("sync;cat /proc/jz/ssfdc")`.
  rmanager has 4..10 (search, delete, paste, cut, copy, rename, new folder).
- itemClicked: library = a click on a directory opens it, nothing else. rmanager = a second
  click on the same item acts as a double click, a click opens only "..", /mnt/UsrDisk and
  /mnt/mmc.
- itemDblClicked: library = launch, "Launch failed!" warning; directories are not opened here.
  rmanager opens directories and shows a GBK warning.
- NMFileItem::launch: library = `DocLnk(path, FALSE).execute()` and clear the selection,
  returns 1. rmanager reads resourcemanager.app's MineType table (privateLaunch etc.).
- newFolder: library = upstream (creates "NewFolder", "NewFolder (n)", then starts renaming
  it); rmanager opens its NMDirectoryCreate dialog.
- cut/copy/paste/del: library = upstream FileView forms (/tmp/qpemoving, "Copy of", `cp -fpR`);
  rmanager has its own implementations (different sizes: cut 0x1b68 vs 0x280, paste 0x12d8 vs
  0x2440).
- NMFileRename: the library's clickedOk asks before changing an existing extension
  (提示信息 / 如果改变文件扩展名,可能导致文件不可用,确实要更改吗? / 是 / 否; 否 keeps the
  dialog open); rmanager's dialog accepts directly. The library's dialog is created with
  hasTaskBar TRUE.
- Library only: NMFileBrowser::updateStateLabel/setNeedConfirm/accept's confirmation,
  NMQIconViewItem, the save dialog.

## Behaviour notes and vendor quirks (kept literally, commented in the source)

- NMFileView ctor connects `selectionChanged()` to `SLOT(cancelMenuTimer())`, which is not a
  slot of the library's class (Qt prints "No such slot" at run time).
- NMFileBrowser's cancel button connects `clicked()` to `SLOT(lostFocus())`, a signal (Qt
  accepts it).
- updateDir: when the card probe fails it evaluates `currentDir == "/mnt"` and discards it.
- generateDir: at /mnt only "mmc" (when the card probe succeeds) and "UsrDisk" are listed; the
  dnotify descriptor is opened for every listed directory and never closed or checked.
- NMFileItem: the user-disk row shows "1.0G" unless the total is above 1 GiB (tested with
  c.le.d, i.e. `!(total <= 1 GiB)`; in the VM the 1.2 GB image shows "1.2G").
- updateStateLabel returns early for an empty view, so the title-button states keep the
  previous directory's values; it also records a never-used "first selected" item.
- NMFileView::rename opens the dialog only with exactly one selected item.
- NMSaveFileDialog: init calls SetCustomButtons(2), zone C (FileName label, line edit, Save)
  sits above the list, the base dialog has a task bar; ButtonClicked tests bSelAllOn before
  toggling it (NMFileBrowser toggles first); accept: empty name -> "Please input filename
  first.", a single selected directory is opened, in /mnt "Can't save here.", a name that is a
  directory opens it and clears the line edit, an existing file asks "replace?", a name that is
  not a valid QUrl is silently ignored; GetSaveFileName = cd() + "/" + the line edit text.
- init (both dialogs) sets libqte's byte +0x30 (`qt_vendor_reserved = TRUE`).

## Source-form findings (each confirmed by strict fdiff)

- NMFileItem ctor: `double avail, total;` and `if ( !( total <= 1073741824.0 ) )`.
- The bools of NMFileBrowser's ctor in the initialiser list; setMultiSelection with an if/else
  and two SetCustomButtons calls.
- updateStateLabel: the positive condition first (`count && cd() != "/mnt/" && cd() !=
  "/mnt"`), explicit if/else stores for the three flags, the early return, the unused
  "first" local.
- accept (both dialogs): gotos into the selected path, an explicit `if (i) do { } while (i)`
  loop and two accept()/lostFocus() tails (merged by the compiler). The save dialog's tail
  tests `compare("/mnt") == 0` first (early warning) and `fi.isDir()` positive first.
- itemClicked (save): `if (isDir) setDir(); else emit selectedFileChanged(fileName)`.
- chPerm: the UPSTREAM form (early return on an empty view, while loop, `fl +=`,
  `count() < 1`, an unused `QString cmd`) compiles identically; the shorter for-loop form
  leaves the inlined ~QString block in a different place (this is also rmanager's open chPerm
  residue, notes 15).

## Layout (function order)

Function order inside a unit changes g++ 4.1's unit-wide inlining decisions (which
inlined QString/QValueList release blocks stay out of line, spill-slot numbering). After step 3
(user's sweep 246/263) an insertion-move hill climb over real builds was run per unit (score =
identical functions in the unit, then fewer strict-diff lines; each candidate built in a scratch
copy, scored with the batch fdiff):

| unit | start | after search |
|---|---|---|
| filebrowser.cpp (73 functions) | 66 identical, 514 diff lines | 69, 100 lines |
| savefiledialog.cpp (75 functions) | 65 identical, 552 diff lines | 71, 267 lines |

(two passes each; the second started after the chPerm source change.) The resulting order is not
the vendor's address order (emission-order LCS with the vendor's export order 50/81 and 49/74).
The order is a search optimum and says nothing about the vendor's source file.
The NMFileItem/NMFileView/NMFileBrowser functions stay interleaved as in the vendor binary.

## Remaining differences

Strict diff lines (vendor size / ours in bytes). Each is commented in the source.
Each was checked with emu.py, 40 seeds (random memory, 15 % zero words): writes and the
call sequence compared.

| function | lines | size | emu.py |
|---|---|---|---|
| NMFileView::cut | 37 | 7016 / 7032 | 0 mismatching |
| NMSaveFileView::cut | 202 | 7000 / 7000 | 1 of 40: one side runs the inlined ~QString, the other calls the out-of-line one (call multiset identical: 10 ~QString, 24 deleteSelf on both sides); not a behaviour difference |
| NMFileView::rename, NMSaveFileView::rename | 30 each | 2056 / 2048 | 0 mismatching |
| NMFileView::~NMFileView (D1) | 19 | 920 / 916 | 0 mismatching |
| NMSaveFileView::~NMSaveFileView (D0) | 27 | 944 / 940 | 0 mismatching |
| NMFileBrowser::accept | 10 | same | 0 mismatching (register choice: the vendor keeps &fileView in a saved register) |
| NMSaveFileDialog::accept | 4 | same | 0 mismatching (same cause) |

The destructors first showed 15/40 mismatching seeds. The cause was in the harness: synthetic
objects were numbered lazily, so a random pointer could name an object on one side only.
With `EMU_PRENAMES=1`, both sides run once first so the objects are numbered the same, and the
result is 0. Negative control: a scratch build with
NMFileBrowser::ButtonClicked's select-all case changed (bSelAllOn tested before the toggle, like
the save dialog) gives 30/30 mismatching seeds for button 6 (with and without EMU_PRENAMES), the
real build 0. Source shapes tried without gain: for/while loops, pixmap
temporaries and tail variants (rename); the cut/destructor residues did not move under any function
order.

## Runtime (VM)

qemu NP1501 VM, a fresh overlay per run, the library replaced by copy + rename before the
app starts, vendor and ours run with the same script and compared pixel by pixel (screenshots of
the 320x240 framebuffer):

- VLE (save dialog: navigate, enter directory, save, select a file -> name, replace? No, rename
  dialog + extension warning + rename, delete? No, empty-name warning, up to /mnt "Can't save
  here", close; open dialog (NMFileBrowser): OK with nothing selected, open a file, up to /mnt,
  enter, Cancel). 34 shots. Final build: 33 identical, 1 differs only in the blinking text cursor
  column. VLE alive, no SIGSEGV. The saved .vle has the same name and size (285 B). Decrypted
  with VLE's vlcrypt (key byte at offset 52, data from 64), the files differ only in the
  `[时间变量]` value (elapsed simulation time at save, 1.55 vs 2.21; see notes 16).
- rmanager (it only loads libnmui): open disk, new folder, rename, copy + paste (复件_nmB),
  delete, enter a directory, "..": 12 shots, identical except cursor blink; same resulting files.
- photo (extra coverage: album icon view = NMQIconViewItem, slideshow settings "browse" =
  NMFileBrowser; the user-disk image has UTF-8 directory names, so the GBK album directory is
  created first): 8 shots, identical except cursor blink; alive.

## VLE and rmanager against our libnmui

In a scratch copy of the tree (git archive of noah-apps/VLE, noah-apps/rmanager,
noah-libs/libnm, noah-libs/libnmui + the current libnmui sources; include/library from the real
tree via make variables), VLE and rmanager were linked once against a lib directory with the
vendor libnmui and once with ours: the executables are byte-identical in both cases. The real
apps' Makefiles were not changed. In the VM, the scratch-built VLE with our library vs vendor VLE with
the vendor library: 33/34 shots identical (1 cursor blink); the scratch-built rmanager with ours:
12/12 identical, same files.

## Tools (in the working directory, not committed)

fastdiff.py (batch strict fdiff, one objdump per ELF; its identical/differing split equals
fdiff.sh's on all 263 functions), an order hill climb over real builds in scratch copies,
emu.py (cedict's copy with the address range of a shared object at 0), VM scripts (fresh
overlays per run, library switched by copy + rename).

## Open items

- 8 functions not instruction-identical (table above); further source shapes for cut/rename/
  the destructors could still be tried.
- The function order is a search result (see Layout).
- Not exercised in the VM: NMFileBrowser's multi-selection mode (select all/none button).
  cut/copy/paste/newFolder are not reachable from the library's title buttons (4 delete,
  5 rename, 6 select), and no rootfs binary imports NMFileView symbols. They are only reachable as slots,
  and only emu.py and the diff cover them.

## Strict comparison (2026-12-23)

249 of 265 functions identical, local functions included. All 16 others were read again: they
are artefacts of the comparison (strings at offset 0, pairing of the static initialisers), or
inlined destructors and block order in rename, accept, cut and the NMFileView destructors.
No source change.
