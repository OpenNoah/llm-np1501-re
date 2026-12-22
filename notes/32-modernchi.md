# 32 — modernchi (现代汉语, the modern Chinese dictionary): reconstruction

The fifth app of the second dictionary family (notes 28 ancientchi, 29
newtech, 30 oxforddict, 31 lmdd_dict; the family table is in notes 20).
Data: `$OPIEDIR/data/NewXHSJ.bin` (in the firmware at `/mnt/Data/NewXHSJ.bin`).

- XHSYMainWindow, the start window: the input line and four picture
  buttons (生词库, 回顾, 词典设置, 词典介绍). The first character typed, or
  Enter, opens the word list (made once), which takes the text over
  (`NMInputWidget::setCommonText` / `resetCommonText`).
- XHSYWordFollowWindow, the word list:
  - 8 headwords on the left, with a scroll bar over all entries
    (`XH_GetWordCount`), and the current entry's text on the right (a QLabel);
  - title buttons 生词库, 回顾, 设置 (the settings dialog is made once and
    shown non-modal);
  - Enter on an input that is not found asks whether to search all
    dictionaries.
- XHSYDisplay, the entry window:
  - title buttons TTS, 保存 (word book), zoom, previous, next;
  - a footer 另见, 反义, 同义, 汉解/双解 (Chinese-only or bilingual text),
    学习 (the user disk's 诺亚词霸（汉） extension dictionary, as in
    ancientchi);
  - inline 见 images open that see-also entry;
  - the selection popup (capture word, translate, TTS, 搜词, 搜句);
  - Enter searches all dictionaries for the headword.
- XHSYReferToDialog: the 另见 / 反义 / 同义 list (up to 100 headwords). An
  item opens in an entry window; closing that window returns to the list.
- XHSYDictIntroWindow: the About window (the introduction, with the
  selection popup, zoom and TTS).
- XHSYExtMsg: the receiver of the dictionary query service
  (`DICT_MODERNCHI`). With `-EXT`, main starts only the receiver.

Data access:
- libDictEngine's `XH_*` functions (`XH_EngineInit/Uninit`,
  `XH_GetWordCount`, `XH_GetNextNFrmIndex`, `XH_GetIndexFromWord`,
  `XH_GetExplFromIndex` into a 0x3270-byte record, and the
  `XH_Get{See,Syno,Reve}{Num,Data}FromAddr` list functions).
- libdictDataParser's `XHSYParser`. Every window constructs its own
  (`new XHSYParser(dir, 16)`) and deletes it.
- 学习: `CBInit` / `CBSearchWordIndexByEnter`, as in ancientchi.
- TTS: libTTS, with the text built by `soundTTS`.

Sources: `opie-vendor/noah-apps/modernchi/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `xhsyglobal.h`: the shared globals, the static font family string and
  `typedef int INT32` (the slots' signatures use it).
- Library headers come through `noah-apps/dictcommon/dictinc.mk`:
  - `xhsyengine.h` (libDictEngine): XH_* and `struct XHEntry`;
  - `xhparser.h` (libdictDataParser): XHSYParser (+0x10 `m_delEnglish`);
  - `nmcommonwidget.h`: setCommonText / resetCommonText, declared only with
    `-DNMCOMMONWIDGET_COMMONTEXT` (set in the Makefile).

  The first build had them in provisional local headers. The switch gives
  byte-identical objects and binary.
- `translatecanceler.h`: a local TranslateCanceler. It is
  `dictcommon/translatecanceler_v2.h` with another debug string
  ("********TranslateCanceler"), so the vendor objects differ from the
  shared revision.
- The plain build gives the vendor's .rodata. No QValueList `Q_ASSERT` is
  instantiated, so lmdd_dict's VENDORPATHS build is not needed.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/modernchi` (161,304 bytes), stripped of .symtab.

- **Build:** like the rest of the family: -O2 -fno-exceptions -fno-rtti
  -DQWS, g++ 4.1.2, GBK sources.
- **NEEDED:** 22 libraries in its own order: libqpe, libpcre, libDictEngine,
  libNMCommonWidget, libNMGui, libDictSetup, libDictQueryClient,
  libDictQueryServer, libdictDataParser, libCaptureWord, libTTS,
  libspeakword, libmadplayer, libpthread, libSysThread, libStudyEngine,
  libfreetype, libqte, libstdc++, libm, libgcc_s, libc. It has no libnmui.
  There are 312 imports.
- **Objects**, 13 in link order: dictintrowindow, display, main, mainwindow,
  wordfollowwindow, refertodialog, extmsg, then the six moc objects in the
  same order (without main).
- **Functions:**
  - 207 exported T/W functions: 202 to compare, the other 5 are crt symbols;
  - 59 unexported functions, found through .pdr: the C2/D2 copies, the 13
    static initialisers and their wrappers, and an 8-byte empty member of
    XHSYDisplay that nothing calls (ours: `XHSYDisplay::unused()`).
- **Class sizes** (operator new, or the member layout):

  | class | bytes |
  |---|---|
  | XHSYDisplay | 356 |
  | XHSYReferToDialog | 252 |
  | XHSYWordFollowWindow | 244 |
  | XHSYDictIntroWindow | 244 |
  | XHSYMainWindow | 220 (on main's stack) |
  | XHSYExtMsg | 40 |
  | XHSYParser | 20 |

- **Globals:**
  - `bool g_isListWndFlag` (exported, .data, initialised TRUE): whether the
    word list is up. The entry and refer windows clear it, and the list's
    WindowDeactivate reads it;
  - `unsigned short currentMethod` (exported, .bss): the input method the
    start window hands to the list;
  - a `static QString` font family ("noah") in every object (from the
    shared header), as in ancientchi and newtech.

## Compared with ancientchi and lmdd_dict

Verification: disassembly of the binaries.

- Same as ancientchi:
  - the static font family in every object;
  - the 学习 extension check (`isExtendExist`, `extendStardy`);
  - the main window's four picture buttons.
- Same as lmdd_dict and newtech: the About window (selection popup, zoom,
  TTS) and the title-button helpers.
- Its own:
  - the refer dialog (另见/反义/同义, also reached through inline 见
    images);
  - the 汉解/双解 switch passed to the parser (`m_parts` 1 or 10/11,
    `m_delEnglish`);
  - the word list's text pane is a QLabel, and the list's navigation state
    is kept as the current entry, not the first row;
  - TranslateCanceler's own debug string.

## Checks (2026-12-22)

- **Exported functions:** strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1)
  over the 202 common exported functions gives **194 identical**.
- **Unexported functions:** all **59** match (tools/acmp.sh). The vendor's
  .pdr labels for the static initialisers repeat the same name and two of
  their wrappers are swapped, so those were paired by object order.
  XHSYDisplay's C2 range ends with one alignment nop that ours lacks (layout).
- **Not identical**, each commented in the source. "emu.py" is differential
  emulation with the calls stubbed and compared.
  - `XHSYDisplay::PreProcWordHead` (2 lines): one .rodata address (the "，"
    literal), because the object's strings are in a different order.
  - `XHSYWordFollowWindow::procSliderMoved` (8 lines): the vendor repeats
    the setCurrentItem call in the clamping branch. emu.py: 300 seeds, 0
    mismatching, coverage 100 %.
  - `XHSYWordFollowWindow::displayPrevPage` (15 lines): load order and one
    register. emu.py: 300 seeds, 0 mismatching, coverage 100 %.
  - `XHSYWordFollowWindow::nextWord` (24 lines): register allocation and a
    shared tail. emu.py with EMU_VSLOTS=2 (the only virtual call is
    setCurrentItem(int), two argument words): 300 seeds, and 100 for each
    of six m_row / m_bInInput / m_bFound combinations that reach every
    branch, 0 mismatching. With the default argument count a leftover a2
    is compared as well, and 245 of 300 seeds differ in it.
  - `XHSYReferToDialog::display` (68 lines): s2/s3 swapped. emu.py: 60
    seeds for each list id, 0 mismatching.
  - `XHSYDisplay::event` (122 lines, same length): the order of the switch's
    case blocks (the vendor puts Escape last). emu.py: 40 seeds for each
    handled key and for WindowActivate/Deactivate, 0 mismatching.
  - `XHSYDisplay::display` (139 lines; 363 instructions, the vendor 372):
    the vendor repeats the detail string's destructor at each exit. emu.py:
    200 seeds, 0 mismatching, coverage 88 %.
  - `XHSYDisplay::soundTTS` (289 lines; 1549 instructions, the vendor
    1548): register allocation and block order around the "~" replacement.
    emu.py: 40 seeds for each mode, 0 mismatching, coverage 56 % and 69 %.
- **Correction (2026-12-22):** the first version of this note gave 8, 7
  and 3 mismatching seeds for procSliderMoved, nextWord and display, and
  explained them by differing ELF bytes and aliasing pointers. The cause
  was a defect in emu.py. Its synthetic symbols started at 0x40000000, 1 MB
  apart, and its random memory contains the constant 0x40200000 (2.5f),
  which is the address of the third symbol. That symbol is registered
  while the vendor side runs, so the same pointer resolved to an ELF
  address there and to the symbol on our side. With the symbols at
  0x50000000 and the same seeds, none of the 18 seeds mismatches. The
  source comments are corrected; the binary is unchanged.
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:**
  - same sizes as the vendor's for .rodata (0x11e8), .data.rel.ro, .got,
    .data and .bss (0x270);
  - .text is 0x30 bytes shorter (the residues), so everything after it is
    0x30 lower;
  - every .bss variable and g_isListWndFlag have the vendor's offset within
    their section;
  - byte-identical: .interp, .fini, .eh_frame, .jcr, .rld_map. .data,
    .ctors, .dtors, .got and .data.rel.ro differ only by the shifted
    addresses.
- **hdrcheck.sh:** every app identical with the library headers.

### Layout

Same function order as the vendor within dictintrowindow, refertodialog
(1 inversion), extmsg (1) and main. Out of order:
- display: 66 inversions over 47 functions;
- wordfollowwindow: 77 over 43;
- mainwindow: 5 (the constructor and destructor copies).

55 of the 263 labelled functions are at the vendor's exact address (.text
being 0x30 shorter moves everything after the first residue). The order
search (one block moved at a time, compiled each time) placed
dictintrowindow and refertodialog and improved display. For
wordfollowwindow it made 3 rounds in 10 minutes.

## Findings

- **Hidden slot:** procPrevWord is a slot. Ghidra shows the eighth entry
  of XHSYWordFollowWindow's slot table as an address, not a string. Without
  it as a slot, `make check` lacked the export.
- **Merged byte tests:** the word list's `m_bInInput` and `m_bFound` are
  `unsigned char`. With bool, gcc does not merge `m_bInInput == 1 &&
  m_bFound == 0` into the vendor's single halfword test (`& 0xffff0000 ==
  0x10000`).
- **Per-case tails:** XHSYWordFollowWindow::event is an if-chain whose
  cases each end with their own `m_bInInput = FALSE; hideInputMethod();
  return FALSE`. The vendor's cross-jumped gp reloads need the repeated
  tails. prevWord needs the same.
- **Operand order:** the comparisons are written with the operand the
  vendor loads first on the left (`m_pList->count() > (unsigned)m_row`, or
  `(unsigned)m_row > m_pList->count()`), which decides several functions.
- **Unsigned counts:** `XH_GetNextNFrmIndex`'s result is compared as
  `unsigned int` by the list; with int the loop takes another register.
- **Strings:** the handleTextSelected SLOT string has the vendor's spacing
  (`const QString& , const QRect& , ...`); the strings are shared, so
  display.o and dictintrowindow.o both need it.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly unless marked (VM).

- **Strings:**
  - the word list's input clean-up pattern is the literal `"\0xa3ac"`,
    meant as `"\xa3\xac"` (GBK "，"). The `\0` ends it, so the regex is
    empty (a `\0` and "xa3ac" in .rodata);
  - "Cature Word";
  - "<\font>" (a form feed) and the pattern "0x0a" (the text, not a
    newline) in the entry window;
  - printf `__PRETTY_FUNCTION__` with fixed line numbers.
- **Memory:**
  - the refer dialog's index array is 100 ints but cleared with
    `memset(…, 0, 100)` (the first 25);
  - it leaks the headword buffer when the image index is past the list;
  - soundTTS collects the headword's characters into a 4-QChar buffer that
    a longer headword overruns;
  - the entry window's destructor deletes neither the refer dialog nor the
    study list window.
- **Unused:** empty paintEvent, procFollow, procRepeat and the unnamed
  8-byte function in XHSYDisplay; members set and never read.

## VM run (2026-12-22)

Vendor, ours, vendor (ours md5 c8e054a3…) with the same taps, 3 s apart,
each run started after restoring the settings files. The data is the
firmware's NewXHSJ.bin.

- **Sequence a** (25 frames):
  - "hao" on the pinyin keyboard, 好 (the list), the first row (entry 好);
  - 另见 (the refer dialog), its item (entry 好 hào), back ×2;
  - 汉解→双解, next, previous, zoom ×2, next ×2, back to the list;
  - the scroll bar's up arrow ×2 and its page area (the list moves to 濠),
    a row (entry 濠沟), back, close the list, Escape.
- **Sequence b** (18 frames):
  - "da", 大, the first row;
  - an inline 见 image (the refer dialog), back, next ×2 (大夫), its 见
    image, back;
  - 双解, zoom, back to the list;
  - 设置 (the settings dialog), close, close the list, Escape.

Results:
- Every frame is pixel-identical across the three runs except the blinking
  cursor and the launcher's clock.
- The runs wrote the same dictSetup.conf and HistoryRecord.bin (same md5)
  and the same stdout (2 and 3 lines). No SIGSEGV, no core file.
- Arrow keys were not compared. In the VM they auto-repeat by a varying
  amount: Right moved 3 or 4 entries in different runs, the two vendor runs
  included. The keys are covered by emu.py instead.
- Enter in the entry window starts the all-dictionary search, which
  launches 诺亚词霸. That depends on timing, so it was left out.
- Not exercised in the VM: TTS (no sound device), 学习, 同义/反义 (no entry
  with them found among the words tried; the same dialog was exercised
  through 另见), the word book and the About window.

## Open

- The residues above.
- display's and wordfollowwindow's layout, and the .rodata order that
  follows it.
