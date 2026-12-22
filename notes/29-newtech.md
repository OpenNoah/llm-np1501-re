# 29 — newtech (新科技英汉/汉英词典, science and technology): reconstruction

The second app of the second dictionary family (notes 28 has the first,
ancientchi; the family table is in notes 20). Two directions in one
binary: English→Chinese (EC, entries 0..283697) and Chinese→English (CE,
entries 0..226779), chosen by the first character typed in the start
window (ASCII: EC).

- NTMainWindow, the start window: the input line and the picture buttons
  生词库 (word book), 回顾 (history), 词典设置 (settings), 词典介绍 (about).
  Typing opens the word list.
- NTWordList: the input line on top, 8 headwords on the left (NTListBox)
  with a scroll bar over all entries of the direction, the current entry
  on the right; title buttons 生词库, 回顾, 设置. A word that is not in the
  dictionary gives "本词典未找到该词 / 进入诺亚词霸查询?" and, with 是, the
  query service's all-dictionary search (`DICT_SOUCI`).
- NTDisplay, the EC entry window: the headword ("Head", cut with "..."
  when longer than three lines) and the entry text ("Detail"); title
  buttons next, previous, zoom, word book, read-after, repeat, TTS and
  pronunciation (read-after, repeat and pronunciation do nothing here).
  Enter looks the headword up in all dictionaries.
- NTCEDisplay, the CE entry window: the headword and a list of its English
  equivalents (NTListBox); pressing one opens an EC entry window (a new
  NTDisplay per press, never deleted).
- NTDictInfo: the About window (selection, zoom, TTS).
- NTListBox: a QListBox that reports Up/Down at the ends and the releases
  as signals and ignores Page Up/Page Down.
- NTExtMsg: the receiver of the dictionary query service (`DICT_NEWTECH`
  EC, `DICT_NEWTECH2` CE); with `-EXT` main only starts the receiver.

Data: `$OPIEDIR/data/NTechCE.bin` through libDictEngine's `NT*` functions
(`NTInit`, `NTGetWordListByIndex`, `NTGetWordContentByIndex`,
`NTSearchWordIndexByEnter`, `NTGetWordByIndex` and the `NTCE*` set with
`NTCEGetAttrIndex` for the equivalents), and the headword helpers
`StartsWith`/`IsSubString`. Entries are formatted by
`ParseFactory::Produce(DICT_NEWTECH / DICT_NEWTECH2)`. State written by
the libraries: `/mnt/Settings/dictSetup.conf`, `HistoryRecord.bin`,
`WordBook.bin`.

Sources: `opie-vendor/noah-apps/newtech/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object. Library headers
through `noah-apps/dictcommon/dictinc.mk`; TranslateCanceler is
`dictcommon/translatecanceler_v2.h` (notes 28). The `NT*` API is in
libDictEngine's `dictengine.h` (C linkage; `NTCEGetAttrIndex(long,
unsigned short, unsigned int *)`; `bool StartsWith`; notes 21).
`ntglobal.h` has the shared state `struct NTGlobalVar` and the helpers in
main.cpp.

The first build declared the `NT*` API in a provisional local
`ntengine.h`. Without its redeclarations, `NTWordList::GetButtonImage`
changed: one store (`sw a0,72(sp)`) moved, the same position-sensitive
schedule as in notes 28 (the redeclarations shift gcc's internal
numbering). `display.h` including `readafter.h` for its `ReadAfter *`
member, instead of a forward declaration, gives the identical binary
again (same md5). Some other headers did too (speakword.h,
captureword.h, mainwindow.h, qpe/config.h); readafter.h is the one the
class uses.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/newtech` (158,724 bytes), stripped of .symtab.

- Built like ancientchi: -O2 -fno-exceptions -fno-rtti -DQWS, g++ 4.1.2,
  GBK sources (ours: UTF-8 with `-fexec-charset=GBK`). 24 NEEDED libraries
  in their own order (ancientchi's plus libnmui, libreadafter and
  librecorder); 391 imports.
- 15 objects in link order: main, mainwindow, display, wordlist, dictinfo,
  cedisplay, extmsg, listbox, then the moc objects (mainwindow, display,
  wordlist, dictinfo, cedisplay, extmsg, listbox).
- 225 exported T/W functions (220 to compare, the other 5 are crt
  symbols) and 69 unexported functions found through .pdr (C2/D2 copies,
  static initialisers and their `_GLOBAL__D_/_I_` wrappers, moc tr(), and
  `NTDisplay::resizeView`: 8 bytes, `jr ra`, nothing calls it, so the old
  ld left it out of the dynamic symbols). All are labelled with ours.
- Class sizes (operator new; every allocating function is identical):
  NTDisplay 288, NTCEDisplay 360, NTWordList 244, NTDictInfo 252,
  NTMainWindow 220, NTExtMsg 44 (on main's stack), NTGlobalVar 24.
- `struct NTGlobalVar` (`g_NT_ptGlobalVar`, exported): +0 OPIEDIR, +4 the
  input text, +8 the entry index, +0xc the direction, +0x10/+0x11 the
  speakword and TTS flags, +0x12 the input method, +0x14 a query flag.
  The direction is a `long` and the two flags `unsigned char`: with `int`
  or `bool` gcc's alias analysis keeps other stores in place and the
  schedules differ (an `int` direction may alias a QString's refcount).

## Compared with ancientchi

Verification: disassembly of the binaries.

- Same: the class split (Display / WordList / DictInfo / ExtMsg), the
  title-button switches, the selection popup (capture word, sentences,
  translate, 搜词 (souci), TTS), the settings dialog, TranslateCanceler.
- Different: two directions and the CE entry window with its equivalents
  list instead of the attribute window; no extension dictionary; the
  not-found question in the word list (the input is compared with the
  first list entry by `IsSubString`); NTListBox; zoom cycles 16→24→12→16
  in all three windows (switches in the entry windows, an if chain in the
  About window) and is stored in the setup; the entry window has the
  read-after, repeat and pronunciation buttons (no-ops) and a slot that
  speaks the headword when the setup's first option is 0, connected to
  nothing (its QTimer member is never created).

## Checks (2026-12-21)

- Strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1) over the 220 common
  exported functions: **219 identical**. The 69 unexported functions are
  all identical (tools/acmp.sh, strict, normalised addresses; four of
  them, at the same address in both binaries, by their bytes, as acmp's
  vendor range includes the alignment padding there).
- Not identical: `NTWordList::event`, 2 lines in the Enter case. The
  source is `bool found = TRUE; if (m_bNotFound) found = IsSubString(...);
  if (!found) ...`. The vendor keeps `!found` in s0 (`sltiu s0,v0,1`) and
  branches with `beqz`; ours keeps `found` (`move s0,v0`) and branches the
  other way. Same blocks, same order; the other source forms tried
  gave other code. Equivalence: emu.py (differential
  execution, calls stubbed and compared) with a KeyPress/Accel event and
  Enter, `m_bNotFound` pinned to 1 and to 0, 600 seeds each: 0
  mismatching, same calls with the same arguments; the other keys and
  event types 300 seeds each: 0 mismatching. Corrected 2026-12-22: Escape
  and WindowActivate first needed a pinned vptr, explained by reads of each
  binary's own image. The cause was the emu.py defect described in notes 32
  (synthetic symbols at 0x40000000). With them at 0x50000000 and the vptr
  not pinned, 300 seeds each give 0 for both events in NTWordList,
  NTMainWindow, NTDisplay and NTCEDisplay (before: 8 and 7 in NTWordList, 8
  and 2 in the strictly identical `NTMainWindow::event`, 0 and 0 in
  NTDisplay, 9 and 0 in NTCEDisplay).
- `make check`: NEEDED, RPATH, imports and exports identical.
- Sections: every loaded section has the vendor's address and size (.text
  0x14bc0 at 0x40af20, .rodata 0x138c, .data.rel.ro 0xf68, .got 0xa1c,
  .bss 0x170). Byte-identical: .data, .eh_frame, .hash, .dynamic,
  .MIPS.stubs, .init, .fini. The file statics in .bss are at the
  vendor's addresses (`s_autoSound` 0x463a88, `s_head` 0x463a8c, the
  font-family copies). The other differences come from the layout
  residues below: code addresses in .ctors/.dtors/.got/.data.rel.ro and
  .dynsym, and .rodata/.dynstr (string order). Ours is not stripped.

## Method

As notes 28: written from the decompiled vendor code, adapted from the
ancientchi sources where the classes match, one object at a time with a
strict sweep after each; unified diffs and source-shape searches (the
compiler as oracle) for the last differences; the definition-order
searches for the layout; VM run vendor/ours/vendor. The tools named below
are working scripts of this reconstruction and are not in the repository.

Source shapes this binary needed (each confirmed by the sweep):

- Zoom in the entry windows and the font-size helpers: switches (16, 24,
  12); the About window: an if chain. `int size = NTGetFontSize()` then a
  switch for the font index.
- NTDisplay::event and NTCEDisplay::event: separate Left and Right cases
  plus the Prior/F9 and Next/F10 groups.
- The word list's flags at +0xec..+0xee are `unsigned char` (char stores
  may alias, which pins the schedule).
- The zoom button picture: `if (m_fontSize == 24) zoom-out picture else
  zoom-in picture` (CE window).
- A named QString before `setText`/`markEllipsis`, not a temporary.
- The equivalents loop counts in a `short` passed to the `unsigned short`
  parameter of `NTCEGetAttrIndex`.
- `m_row = 0` before `m_count = ...` (CE window).
- `else if (type == X) { if (isVisible()) ... }` in the event handlers.
- GetButtonTip/ButtonClicked of the word list: one switch, A, B, C.
- procSelected: `unsigned int index = m_index; index += row;`.
- NTDisplay's constructor body starts `m_fontIndex = 1; m_bUnused = TRUE;
  m_pTimer = 0;`; NTDictInfo's stopTTS() is a slot declared last; the list
  box declares keyUp before keyDown; the SIGNAL/SLOT strings keep the
  vendor's spacing (they are in .rodata).
- markEllipsis: `for (int x = -w; x < -300; x += 310) lines++;`.

### Layout

| object | emitted in the vendor's order |
|---|---|
| main, mainwindow, cedisplay, extmsg, listbox | all, incl. the static initialiser |
| display | all but the static initialiser (three places early) and QCString's D0/D1 (swapped) |
| wordlist | 31 of 36: the static initialiser, procSelected/procPressed early, nextWord late |
| dictinfo | 25 of 26: playTTS late |

181 of the 225 exported and 60 of the 69 unexported functions are at the
vendor's exact address. The functions between the vendor's and our place
of a moved function shift; display's two QCString destructor copies
(the deleting one, 0x50 bytes, comes first in the vendor) shift the weak
copies between them by 0x30.

Findings about the order:

- The .bss order of file statics is the reverse of the source order of
  the first functions that reference them (checked on a small file:
  definition order and initialisers change nothing). `s_autoSound` before
  `s_head` needs procQTimerTimeout after procRepeat/procSound in the
  source; every such place moves the static initialiser three places
  early. The search with the .bss order in its score found no order with
  both, so the .bss addresses won (the initialiser is the same residue as
  ancientchi's wordlist).
- The weak inline copies (QArray<char>, QCString, QPaintEvent,
  TranslateCanceler, QObject::metaObject) and the thunks at the end of
  display.o follow the definition order too; with them in the score the
  search found the vendor's order for all but the QCString pair. The
  order of QCString's D0 (from its vtable) and D1 (the temporaries in
  soundTTS and markEllipsis) did not change with the source forms tried
  (named QCString, `.data()`, a cast).
- dictinfo's GetButtonImage, which differed like ancientchi's (`sw
  a0,64(sp)` scheduled one instruction earlier), became identical at the
  place the order search put it: the schedule depends on the position in
  the file, as in notes 28.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly unless marked (VM).

- NTMainWindow: the settings dialog is never deleted; a QWidget* member is
  never used.
- NTDisplay: `resizeView()` is empty and never called; the auto-speak
  slot procQTimerTimeout is connected to nothing; the ReadAfter
  object is never deleted; a QTimer* member is never created; a bool
  member (zoomed) and another (set TRUE) are never read; the entry buffer
  (malloc 0x2d0) is never freed; a QString static is never used; initData
  builds a QFont it does not use; markEllipsis' over-long branch indexes
  the height table with row and column swapped
  (`s_headHeights[fontIndex][2]`); Enter queries all dictionaries with the
  headword's GBK bytes taken as Latin-1; read-after, repeat and
  pronunciation buttons do nothing.
- NTWordList: connects `textChanged` to a slot `inputChanged` it does not
  have (Qt prints a warning); two unsigned char members are set and never
  read; a QPalette and a QColorGroup are built and not used.
- NTCEDisplay: a new NTDisplay per pressed equivalent, never deleted; the
  number of equivalents is stored and never read; initData reads the font
  size twice; a QString static is never used.
- NTExtMsg: the previous window is deleted but the pointer not cleared;
  the query by word does not call initData() (the query by index does).

## VM run (2026-12-21)

As notes 28: vm/virt, vendor rootfs on a fresh qcow2 overlay, the user
disk behind an overlay, the binaries over virtio-net (md5 checked in the
guest). One session: vendor, ours, vendor again for each click sequence,
each run started from the shell after deleting
`/mnt/Settings/{dictSetup.conf,HistoryRecord.bin,WordBook.bin}` and
restoring the boot-time settings.

Sequence a (taps 5 s apart): "go" on the keyboard (the word list
opens), Enter (EC entry window), next, previous, zoom twice, word book
(the group chooser, 我的生词本, the message 生词保存成功!, OK, close the
chooser), back to the list, the list's 生词库, 回顾, 设置 and ? (help), each
closed again.

Sequence c: "gomi1" (no such word), Enter: the not-found question, 否;
then "go" and Enter (entry window), back; "go1" and Enter (the question
again), a tap next to 是 (the question stays).

Results: no crash in any run (no segfault lines in dmesg, no core file).
The files written and their md5 are the same in all three runs of each
sequence (a: dictSetup.conf, HistoryRecord.bin, WordBook.bin; c:
dictSetup.conf, HistoryRecord.bin). stdout empty in all runs. Screenshots:
sequence a, 21 frames, and sequence c, 16 frames, pixel-identical in the
three runs except the input line's blinking cursor (one column of 19
pixels, in the vendor runs too). (A first run of sequence a with 3 s
between taps differed in two frames: the help window had not opened yet
in ours. Tried by hand the help opens in both, and with 5 s every frame
matched.)

Not exercised in the VM: the Chinese→English direction and its entry
window (it needs a Chinese first character; the keyboard's 中 key is
disabled in the VM), key handling, TTS and speakword (no
audio device), the query service (`-EXT`) and its all-dictionary search.

## Open

- `NTWordList::event` (2 lines, emu.py-equivalent).
- The layout residues above (display's static initialiser and QCString
  D0/D1, wordlist's three moves, dictinfo's playTTS, the .rodata string
  order).
