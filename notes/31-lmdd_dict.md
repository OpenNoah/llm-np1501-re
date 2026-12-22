# 31 — lmdd_dict (朗文当代, the Longman contemporary dictionary): reconstruction

The fourth app of the second dictionary family (notes 28 ancientchi, 29
newtech, 30 oxforddict; the family table is in notes 20), and the one with
the most windows. Data: `/mnt/Data/longmandd.bin` in the firmware.

- LmddMainWindow, the start window: the input line and four picture
  buttons (生词库, 回顾, 词典设置, and About, which opens CHSDictInfo).
  Typing opens the word list.
- LmddWordList: 8 headwords on the left with a scroll bar over all entries,
  the current entry on the right; title buttons 生词库, 回顾, 设置.
  '*' or '?' in the input starts a fuzzy search. A word that is not in the
  dictionary gives "查无此词".
- LmddDisplay, the entry window:
  - title buttons 发音 (MP3), TTS, 复读, 跟读, 保存 (word book), 缩放,
    上一个, 下一个, 帮助, 返回;
  - a footer of ten buttons 例证, 用法, 片语, 反义, 比较, 词根, 双解, 释义,
    插图, 学习, each enabled when the entry has that part;
  - 双解 cycles the explanations shown: both languages, Chinese, English;
  - inline 例 images in the text open that example;
  - the selection popup (capture word, translate, TTS, 搜词, 搜句).
- The part windows:
  - LmddListDlg: a list of related entries (片语, 反义, 比较, 词根, 派生)
    or of the explanations (释义). A related entry opens in a new entry
    window; closing it goes back to the list.
  - LmddContentDlg: the examples (例证, numbered) or the usage note (用法);
    zoom and TTS.
  - LmddPicDlg: the illustration (插图), dragged with the pen when it is
    larger than the screen.
- CHSDictInfo: the About window (the dictionary's introduction, with the
  selection popup, zoom 16→24→12→16 and TTS).
- LmddExtMsg: the receiver of the dictionary query service (`DICT_LMDD`).
  With `-EXT`, main starts only the receiver.
- LmddListBox (signals keyUp/keyDown on the release of Up/Down) and
  LmddWordListKeyEater (an event filter on the word list's list box that
  eats Up, Down, PageUp and PageDown; the list window scrolls itself).

Data access: libDictEngine's `Lmdd*` functions.
- Entries and search: `LmddInit`, `LmddGetEntryCount`, `LmddGetWordByIndex`,
  `LmddGetWordContentByIndex`, `LmddSearchWordIndexByEnter`,
  `LmddFuzzySearchIndex` with `FuzzySearchInit/Final`.
- Parts: the attribute functions `LmddGet{Cig,Pais,Piany,Fany,Bij,Shiy,Lij}Attr`,
  `LmddGetLijContentByIndex`, `LmddGetYongfContent`, `LmddGetShiyContentAll`,
  `LmddGetIlluLen` / `LmddGetIllustration`.
- The entry record `tagLmddWord` (the name is in the mangled names) is
  0x93a4 bytes: the headword (128), the MP3 name, the definition, the parts'
  addresses (−1: none), the attribute tables.
- 学习 is enabled when the headword is in the 诺亚词霸（英） extension
  dictionary on the user disk (`CBInit` / `CBSearchWordIndexByEnter`).
- The parser is libdictDataParser's `LmddEntryParser`: ParseFactory's in
  the entry window, its own `new LmddEntryParser(dir, 16)` in the list,
  content and info windows.
- MP3 pronunciation: libmadplayer (`IsMp3OnIdle`, `StopMp3`, `DestroyMp3`)
  and libspeakword.
- State written by the libraries: `/mnt/Settings/dictSetup.conf`,
  `HistoryRecord.bin`.

Sources: `opie-vendor/noah-apps/lmdd_dict/` (`make`, `make check`,
`make fd F=<mangled>`; `make VENDORPATHS=1` for the vendor's .rodata, see
Checks). One source file per vendor object.
- `lmddglobal.h`: the shared state `struct LmddGlobalVar` and the helpers
  in main.cpp.
- Library headers through `noah-apps/dictcommon/dictinc.mk`;
  TranslateCanceler is `dictcommon/translatecanceler_v2.h`.
- The library declarations are in the library headers:
  - `lmddengine.h` (libDictEngine): the Lmdd* API and tagLmddWord;
  - `lmddparser.h` (libdictDataParser): LmddEntryParser;
  - `madplayer.h` (libmadplayer): the three player functions;
  - `nmcommonwidget.h`: `NMIcon3Button::changeButtonFlag`, declared only
    with `-DNMCOMMONWIDGET_CHANGEBUTTONFLAG` (set in the Makefile).

  The first build had them in four provisional local headers. The switch
  gives byte-identical objects and binary, so here the declaration count
  has no effect.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/lmdd_dict` (208,916 bytes), stripped of .symtab.

- **Build:** like the other second-family apps: -O2 -fno-exceptions
  -fno-rtti -DQWS, g++ 4.1.2, GBK sources.
- **NEEDED:** 24 libraries, in the family's order (libqpe, libnmui,
  libDictQueryServer, libNMCommonWidget, libNMGui, libDictQueryClient,
  libDictSetup, libdictDataParser, libDictEngine, libpcre, libCaptureWord,
  libspeakword, libmadplayer, libSysThread, libTTS, libreadafter,
  librecorder, libfreetype, libStudyEngine, libqte, libstdc++, libm,
  libgcc_s, libc). 457 imports.
- **Objects**, 18 in link order: main, mainwindow, display, wordlist,
  dictinfo, extmsg, listdlg, contentdlg, listbox, picdlg, then the nine moc
  objects in the same order.
- **Functions:** 280 exported T/W functions (275 to compare, the other 5
  are crt symbols). 62 unexported functions, found through .pdr:
  - C2/D2 copies and the nine static initialisers;
  - four functions nothing calls (names ours): LmddTTSSetMode (newtech's
    NTTTSSetMode), LmddHasChinese, LmddListDlg::selected() and the empty
    LmddContentDlg::unused().
- **Class sizes** (operator new; every allocating function is identical):

  | class | bytes |
  |---|---|
  | LmddDisplay | 368 |
  | LmddWordList | 264 |
  | LmddContentDlg | 264 |
  | CHSDictInfo | 252 |
  | LmddPicDlg | 244 |
  | LmddListDlg | 220 |
  | LmddMainWindow | 212 |
  | LmddListBox | 196 |
  | LmddExtMsg | 40 |
  | LmddGlobalVar | 20 |

- **`struct LmddGlobalVar`** (`g_LMDD_GlobalVar`, exported):
  - +0 OPIEDIR;
  - +4 the text typed;
  - +8 the entry index;
  - +0xc/+0xd Speakword / TTS available;
  - +0xe the input method;
  - +0x10 started with `-EXT`.
- **`int bakfontsize`:** a global defined in contentdlg.cpp. The content
  window stores the font size there when it opens and, on closing, passes
  a changed size on to the entry window.

## Compared with newtech and newecdic

Verification: disassembly of the binaries.

- Same as newtech (group A shape):
  - the NEEDED shape;
  - the ListBox class (LmddListBox is NTListBox's);
  - TranslateCanceler v2;
  - the DictInfo window (selection popup, zoom, TTS);
  - the TTS / font-size / Loadbmp helpers.
- Same as newecdic: the word list's fuzzy search (FuzzySearchContext,
  ForewardOne/Page, BackwardOne/Page, the scroll bar range twice the match
  count) and the not-found message, with the same 2-line residue.
- Its own:
  - the footer of part buttons and the three part windows;
  - MP3 pronunciation, alongside TTS;
  - the history of entries opened from parts (closeEvent goes back);
  - the explanation mode (双解) passed to the parser.

## Checks (2026-12-22)

- **Exported functions:** strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1)
  over the 275 common exported functions gives **263 identical**.
- **Unexported functions:** **60 of 62 identical** (tools/acmp.sh, with
  branch targets counted from the range start). The other two, LmddDisplay's
  D2 and LmddContentDlg's C2, have the same differences as their D1/C1
  copies.
- **Not identical**, each commented in the source. "emu.py" is differential
  emulation with the calls stubbed and compared.
  - `LmddWordList::procNotFound` (2 lines): the fifth argument is stored
    two instructions earlier, as in cedict and newecdic. emu.py: 300 seeds,
    0 mismatching, coverage 96 %.
  - `LmddDisplay::GetButtonImage` (6 lines): one store to the frame is
    scheduled across the first branch. emu.py: 300 seeds, and 20 for
    each of the 8 buttons, 4 states and 3 font sizes, 0 mismatching.
  - `LmddContentDlg` constructor (12 lines): s2 and s3 swapped. emu.py:
    300 seeds, 0 mismatching, coverage 84 %.
  - `~LmddDisplay` (14 lines in D1, 25 in the copy D2) and `LmddDisplay::closeEvent`
    (41 lines, most of them shifted branch offsets): register allocation in
    the inlined QValueList node loop. closeEvent: 300 seeds, 0 mismatching,
    coverage 87 %. Destructor: 20 seeds for each copy, 0 mismatching (at most 2 at the step
    limit on both sides).
  - `LmddPicDlg::mouseMoveEvent` (20 lines, block order) and
    `LmddPicDlg::movePixmap` (86 lines, register names): 300 seeds each, 0
    mismatching, coverage 100 %.
  - `LmddContentDlg::event` (22 lines): block order (F5's procSoundTTS
    branch). 0 mismatching: 300 random seeds, plus 40 seeds for each key
    and event type the function handles.
  - `LmddWordList::event` (135 lines; 11 instructions longer):
    - the vendor's compiler merged the three `m_row == -1` blocks of Up
      and Down into one and shared more `initTextView(); break;` tails;
      ours keeps two copies;
    - writing Down's shared tail once, as the vendor's code does, removed
      14 of the 25 extra instructions;
    - emu.py: 0 mismatching over 300 random seeds and 40 seeds for each
      handled key.
  - `LmddListDlg::initialize` (169 lines): the stack slots of the
    explanation loop's QString temporaries and the loop index's register.
    Same calls in the same order. emu.py: 20 seeds, 0 mismatching, coverage
    31 %.
  - `LmddContentDlg::initialize` (406 lines):
    - register allocation: the vendor spills `this` to the frame, ours
      keeps it in s8, so every frame offset moves by 8;
    - the usage note's block is placed later;
    - the same calls in the same order (call-sequence comparison). emu.py
      gave no result within the time limit, so the call comparison is the
      only check of this function.
- **Correction (2026-12-22):** the first version of this note gave 2, 4, 1
  and 1 mismatching seeds for procNotFound, GetButtonImage, `~LmddDisplay`
  and `LmddWordList::event`, with other explanations. All four came from
  the emu.py defect described in notes 32 (synthetic symbols at 0x40000000).
  With them at 0x50000000, the same seeds give 0.
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections** (`make VENDORPATHS=1`): every loaded section has the
  vendor's address and size (.text 0x1db10 at 0x40d100, .rodata 0x18cc,
  .data.rel.ro 0x1430, .got 0xc24, .bss 0xe0).
  - The .rodata size depends on QValueList's `Q_ASSERT` `__FILE__`, the
    vendor SDK's `/home/1500/source/np1500_sdk/qt-2.3.10/include/qvaluelist.h`.
    VENDORPATHS=1 builds with the Qt headers bound at that path in a private
    mount namespace (bwrap), as VLM and engspirit do. The plain build's
    .rodata is 0x20 bytes shorter.
  - Byte-identical: .interp, .reginfo, .dynamic, .init, .fini, .eh_frame,
    .ctors, .dtors, .jcr, .data, .rld_map.
  - .rodata has the same 255 strings, 137 of them at the vendor's offset;
    the others follow their functions, see Layout.
  - .data.rel.ro, .got and the jump tables differ by code addresses.

### Layout

Same function order as the vendor within the object: main, mainwindow,
extmsg, listdlg, contentdlg, listbox and the moc objects. Out of order:
- display: 37 inversions over 62 functions;
- wordlist: 5 inversions;
- dictinfo: 2;
- picdlg: 2.

114 of the 336 labelled functions are at the vendor's exact address. The
order search (one block moved at a time, compiled each time) placed the
first group of objects and improved wordlist and dictinfo. For display (75
blocks) it found no improvement within 15 minutes.

## Findings

- `CHSGetFontSize()` returns `unsigned short`: the callers use the value
  without masking.
- LmddDisplay's explanation mode is an enum member (`m_expOp`), not an int:
  with an int, gcc assumes the parser's int stores alias it and reloads, and
  display()'s scheduling differs.
- **if versus switch:**
  - `switch` for the zoom cycles (16→24→12→16) and CHSDictInfo::event
    (jump table);
  - if-chains for ListDlg::event, ContentDlg::event and MainWindow::event
    (the vendor compares in source order);
  - an if-chain with one display() after it for procExpOp;
  - WordList::event's switch cases in the vendor's order: Escape, Enter,
    Up, Prior/F9, Next/F10, Down.
- **Keys forwarded to the text view:** the vendor builds the QKeyEvent
  before loading the view pointer (`QKeyEvent *ev = new ...;
  postEvent(m_pView, ev)`), as newtech does.
- **Title-button vtables:** `playTTS` comes after the
  NMTitleButtonsInterface overrides, at slot 0x1a0 in CHSDictInfo and 0x1a4
  in LmddContentDlg (GetButtonWidth adds one).
- **Meta objects:** the order and access of slots and signals follow the
  vendor's metaObject tables: CHSDictInfo's slots are public,
  LmddContentDlg's private, LmddMainWindow::closeEvent is a slot.
- **GetButtonImage:**
  - LmddContentDlg's ExtraC picture is the file
    `/pics/np1000/dict/hanjie.png`, not an embedded image;
  - LmddWordList's tests `(state & 1) && (state & 2)` into a named bool
    first.
- **fuzzySearchForewardOne** prints "====WARNING:no fuzzy search context"
  when there is no search.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly unless marked (VM).

- **ContentDlg::initialize:**
  - the examples' `<br>` search is `QRegExp(QString("<br>"), pos)`: the
    position is passed as caseSensitive and the search starts from 0 each
    time, so an example containing `<br>` never ends the loop;
  - the window's text view is 321×215, one pixel larger than the window;
  - the parser is never deleted.
- **Leaks and pointers:**
  - parsers, content and list dialogs are never deleted;
  - LmddExtMsg deletes its previous window without clearing the pointer;
  - procIllustration never frees the buffer when the read fails;
  - the word list's entry window is made once, but its pressCloseButton()
    is connected again on every opening.
- **Event handling:**
  - LmddDisplay::event: F31 starts TTS and falls through into Escape,
    closing the window;
  - Enter queries all dictionaries with the headword;
  - LmddMainWindow's Enter creates the word list without a parent,
    procTextChanged with one.
- **Small defects:**
  - procValueChanged clears 80 bytes of a 120-byte word buffer;
  - ListDlg and ContentDlg set their size again on every paint;
  - members set and never read (four in LmddDisplay, the MP3 flag never
    set).
- **Unused code:** the four uncalled functions (above) and two empty
  functions (one in LmddDisplay, one in CHSDictInfo).
- **Shared font size:** a size changed in the content dialog goes to the
  entry window when the dialog closes (compared with `bakfontsize`, set
  when the dialog opens). In the VM, the entry window after a zoomed
  example shows the larger size.

## VM run (2026-12-22)

Vendor, ours, vendor (ours: the VENDORPATHS=1 build, md5 afa21585…) with
the same soft-keyboard taps, 3 s apart. The data is the firmware's
`/mnt/Data/longmandd.bin`.

- **Sequence a** (25 frames):
  - "good", Enter, 例证 (the example dialog), its zoom, back, back to the
    list;
  - good¹, 反义 (the antonym list), "poor" (an entry from the list);
  - 双解 ×3 (Chinese, English, both), zoom;
  - a tap in the text that selects "having" and opens the capture-word
    popup. The last 7 taps fall behind that popup.
- **Sequence b** (24 frames):
  - "make", Enter, 用法 (the usage note), back;
  - 片语 (the phrase list), "make for sth", back, back;
  - 释义 (the explanation list), an explanation;
  - next ×2, previous, zoom ×3, the Right and Left keys;
  - back (to the explanation list), Escape ×2 (to the main window).

Results:
- Every frame is pixel-identical across the three runs except the
  blinking cursor (the vendor runs differ there too).
- In sequence b, frame 11 of ours caught the entry window half repainted
  after the phrase list closed. A second run of ours matched the vendor
  frame exactly.
- All runs were alive at the end, with no SIGSEGV and no core file. They
  wrote the same files: dictSetup.conf and HistoryRecord.bin have the same
  md5 in all runs, and stdout is identical (2 and 6 lines).
- Not exercised in the VM: TTS and MP3 (no sound device), 插图 (no entry
  with an illustration found among the words tried), 学习, the fuzzy search
  and the word book.

## Open

- The residues above.
- display's and wordlist's layout, and the .rodata order that follows it.
