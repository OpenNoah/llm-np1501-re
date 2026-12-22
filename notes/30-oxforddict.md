# 30 — oxforddict (牛津词典, the Oxford dictionary): reconstruction

The third app of the second dictionary family (notes 28 ancientchi, notes 29
newtech; the family table is in notes 20). Unlike the others it reads a
*user dictionary*: a 牛津词典.ox file (userdictV0.3, 90.5 MB) that is not
part of the firmware but sits on the user disk / TF card under
辞典/用户词典/. The launcher entry (`apps2/undisplay/oxforddict.desktop`,
`Exec=oxforddict`) passes no argument; without one main uses
`/mnt/UsrDisk/辞典/用户词典/oxford.ox`. No library of the firmware names
`.ox` or 用户词典, so how a 牛津词典.ox file reaches the app (renamed, or
passed as the first argument) is not visible here.

- OXWordList, the only start window: the input line on top, 8 headwords on
  the left (NMListBox) with a scroll bar over all entries, the current
  entry on the right (NMQTextView). No title buttons of its own (only help
  and close). '*' or '?' in the input starts a fuzzy search. A word that is
  not in the dictionary gives "单词没有找到 / 是否进入诺亚词霸搜索?" on Enter
  and, with 是, the all-dictionary search (`DICT_SOUCI`).
- OXDisplay, the entry window: the headword ("Head", its height from the
  number of lines at the font size) and the entry ("Detail"); title buttons
  next, previous, zoom (16→24→12→16, stored in the setup) and TTS (reads
  the visible text, scrolling); the selection popup (capture word,
  translate, TTS, 搜词, 搜句). Enter looks the headword up in all
  dictionaries.
- OXParser: the app's own entry parser, a ParserBase of libdictDataParser
  (headword, phonetics, definition as rich text).
- OXExtMsg: the receiver of the dictionary query service; with `-EXT` main
  starts only the receiver.

No main window and no About window (unlike ancientchi and newtech).

Data: the .ox file through libDictEngine's `OX*` functions (`OXInit`,
`OXGetWordCount`, `OXGetWordListByIndex`, `OXGetWordContentByIndex`,
`OXSearchWordIndexByEnter`, `OXConvertString`, `OXFuzzySearchIndex` with
`FuzzySearchInit/Final`). An entry record is 0x538c bytes: the headword
(128), the phonetics (256), the definition. The text marks italics with
`\x05` (toggling); `\x02` and `\x03` are removed, `\r` is a line break.
State written by the libraries: `/mnt/Settings/dictSetup.conf` (the font
size).

Sources: `opie-vendor/noah-apps/oxforddict/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object. Library headers
through `noah-apps/dictcommon/dictinc.mk`; TranslateCanceler is
`dictcommon/translatecanceler_v2.h`. `oxglobal.h` has the shared state
`struct OXGlobalVar` and the helpers in main.cpp. The `OX*` API is in
libDictEngine's `dictengine.h` (C linkage), ParserBase's constructor and
the statics `ParseGbkToUnicode` and `ParseInlinePhonetic` that OXParser
uses are in libdictDataParser's `dictdataparser.h` (notes 21). The first
build had them in two provisional local headers; the switch to the
library headers gives the identical binary (same md5), so here the
declaration count has no effect.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/oxforddict` (100,684 bytes), stripped of
.symtab.

- Built like ancientchi and newtech: -O2 -fno-exceptions -fno-rtti -DQWS,
  g++ 4.1.2, GBK sources (ours: UTF-8 with `-fexec-charset=GBK`). 21 NEEDED
  libraries in their own order (libqpe, libnmui, libDictQueryServer,
  libNMCommonWidget, libNMGui, libDictQueryClient, libDictSetup,
  libdictDataParser, libDictEngine, libpcre, libCaptureWord, libspeakword,
  libmadplayer, libTTS, libSysThread, libfreetype, libqte, libstdc++, libm,
  libgcc_s, libc); 305 imports.
- 8 objects in link order: main, display, wordlist, extmsg, parser, then
  the moc objects (display, wordlist, extmsg).
- 131 exported T/W functions (126 to compare, the other 5 are crt
  symbols) and 21 unexported functions found through .pdr: C2/D2 copies,
  the moc static initialisers with their `_GLOBAL__D_/_I_` wrappers and
  tr(), and two member functions nothing calls (so the old ld left them
  out of the dynamic symbols): `OXWordList::fuzzySearchScroll(unsigned)`
  and an `OXExtMsg` function that restarts its timer for 8 seconds (ours:
  `restartTimer()`). All are labelled with ours.
- Class sizes (operator new; every allocating function is identical):
  OXDisplay 268, OXWordList 276, OXParser 16, OXExtMsg 48 (on main's
  stack), OXGlobalVar 24.
- `struct OXGlobalVar` (`g_OX_ptGlobalVar`, exported): +0 OPIEDIR, +4 the
  initial input (never set), +8 the entry index, +0xc the entry count,
  +0x10/+0x11 TTS available / playing, +0x14 a query flag (written only).
- No static font-family QString (ancientchi/newtech have one per TU): the
  "noah" QFont is built in each constructor; the only .ctors entries are
  the three moc objects'.

## Compared with newtech

Verification: disassembly of the binaries.

- Same: OXDisplay is NTDisplay's shape (TTSPlayer second base,
  AutoScreen, TranslateCanceler, the selection popup, markEllipsis,
  soundTTS with the headword prefix, the key handling); OXWordList is
  NTWordList's (8 rows, `m_index`/`m_row`, the not-found flag and
  IsSubString, prevPage/nextPage/nextWord/prevWord); the OXTTSSetMode,
  OXSetFontSize/OXGetFontSize and OX_Loadbmp helpers are newtech's.
- Different: one direction, no main window, no About window, no word book
  or history; the word list has newecdic's fuzzy search (FuzzySearchContext,
  ForewardOne/Page, BackwardOne/Page, the scroll bar range twice the match
  count); the app has its own parser class instead of ParseFactory; the
  entry window has four title buttons (next, previous, zoom, TTS);
  markEllipsis does not cut the headword, it sizes the headword view
  (lines × {16, 20, 28}[size/8 − 1] + 10) and gives the rest to the entry.

## Checks (2026-12-22)

- Strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1) over the 126 common
  exported functions: **124 identical**. The 21 unexported functions are
  all identical (tools/acmp.sh, strict, normalised addresses; for
  OXWordList's C2 the vendor range includes one alignment `nop`, ours is 4
  bytes later).
- Not identical (each commented in the source):
  - `OXWordList::displayWordList` (15 lines): register allocation only;
    the vendor keeps the row counter in one register, ours copies it to a
    second. Equivalent under differential emulation (emu.py, calls
    stubbed and compared): 300 seeds, 0 mismatching, coverage 98 %.
  - `OXParser::Parse` (63 lines): the vendor tests the headword bit as
    `(m_parts & 1) == 1` without folding it (`andi`, `li 1`, `beq`); ours
    folds it to a `bnez`, and the register choice of the prologue follows
    (m_parts in a3 instead of t0, the "000000" pieces in other
    registers). Same blocks and order. `m_parts % 2 == 1` (signed) gives
    the vendor's registers but adds the sign test; a local mask variable,
    an inline helper, casts and other comparisons did not give the
    vendor's code. emu.py cannot check it: with stubbed calls the
    QString lengths of the character loops are read through invalid
    pointers, and all 60 seeds hit the step limit in both binaries.
    Instead the two listings were aligned instruction by instruction
    (difflib over the instruction shapes, registers abstracted): about
    930 of the ~936 instructions align, with one consistent register
    renaming. What is left is the first block (the same five loads of
    m_parts and the "000000" pieces, in another order and other
    registers), the unfolded compare, and two .rodata addresses (the
    layout residue below). The VM run renders the parser's output on 17
    entries at three sizes identically.
- `make check`: NEEDED, RPATH, imports and exports identical.
- Sections: every loaded section has the vendor's address and size (.text
  0xcef0 at 0x406ea0, .rodata 0xcb0, .data.rel.ro 0x640, .got 0x724,
  .bss 0xd0). Byte-identical: .data, .ctors, .dtors, .eh_frame, .init,
  .fini, .dynamic, .hash, .MIPS.stubs. Every .bss variable is at the
  vendor's address (g_OX_ptGlobalVar, the three metaObj, the file static
  s_head at 0x456e00). .data.rel.ro and .got differ only in code
  addresses (the display layout residue below); .rodata has the same
  strings, display()'s and GetButtonTip's later than the vendor's (they
  follow their functions).

### Layout

| object | emitted in the vendor's order |
|---|---|
| main, wordlist, extmsg, parser | all |
| display | all but D2, paintEvent and the two constructors, which come right after procTranslate (the vendor has them after event/GetButtonTip) |

116 of the 149 labelled functions (100 of 128 exported, 16 of 21
unexported) are at the vendor's exact address. display's order: no single
move of any block, no move of the constructor/paintEvent/destructor group
(all internal orders, every position) and no position of the two static
declarations changes the place where gcc emits those four; wordlist's
later functions are 4 bytes off (displayWordList's residue).

## Findings

- The vendor's `IsSubString` returns an `int` (a BOOL; the return type is
  not in the mangled name). Its callers keep the result normalised
  (`sltu s0,zero,v0`) where the source is `if (!m_bNotFound ||
  IsSubString(...))`; with a `bool` result gcc keeps it as is. (newtech's
  one residue, the negated test in NTWordList::event, is not this: an int
  result and the `||`/negated forms there gave the same code as before.)
- QChar under QWS stores the row byte first (`uchar rw; uchar cl;`): the
  bytes 03 00 on the stack are `QChar(0x0003)`, not U+0300. The parser's
  phonetic mark is the `\x03` control character the text also uses.
- procZoom's size cycle as a `switch` (the vendor's block order),
  `int ret` with both failure paths in OX_Init (the shared tail), the
  `w % width == 0 ? w/width : w/width + 1` form in markEllipsis, the fuzzy
  functions' `unsigned int current = m_index;` (as newecdic's), a named
  `QString s` in each of Parse's three blocks (one shared stack slot) and
  the italic toggle as a counter (`n++`, `n % 2`).

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly unless marked (VM).

- main: with `-EXT` it skips the event loop and returns an uninitialised
  value; `printf("DictPath========%s\n", argv[1])`; OX_Init builds a QString
  it never uses; the receiver is created before the dictionary is opened.
- OXExtMsg registers under newtech's id (`DICT_NEWTECH`, 39). Its connect
  for the by-index query names `procReceiveMessage(E_NM_DICTNAME&,UINT32&)`,
  but the slot takes a third argument (the file): the connection fails at
  run time. The by-word query does not open the dictionary. The exit timer
  (procTimeout → exit(0)) is created and connected but only the uncalled
  restartTimer would start it. A new OXDisplay per query, never deleted.
- OXDisplay: a new OXParser on every display(), never deleted; a 500 ms
  single-shot timer started by display() whose slot does nothing;
  autogonext/stopgonext use a QTimer* member that is never created
  (connected to nothing); a bool member written, never read; Enter queries
  all dictionaries with the GBK headword taken as Latin-1; paintEvent
  draws the banner at y 214, the window's height.
- OXWordList: the destructor deletes a member that is never set (0); two
  flags set and never read; the fuzzy search sets m_index to the first
  match only while looking for the first one, then to 0, so the preview
  shows entry 0 ("A, a" for `good*`, VM) and Enter opens an empty entry
  window (VM); fuzzySearchScroll is never called.

## VM run (2026-12-22)

The dictionary data: a 牛津词典.ox user dictionary (userdictV0.3,
90.5 MB) copied to the VM's user disk overlay as
`/mnt/UsrDisk/辞典/用户词典/oxford.ox` (GBK directory names), never in the
repository. Vendor, ours, vendor with the same soft-keyboard taps, 3 s
apart:

- Sequence a (25 frames): type "good", Enter (entry window), next, next,
  zoom, previous, zoom, zoom, close, `good*` (fuzzy), Enter, close,
  backspace, "goodqq" and Enter (the not-found question), 否.
- Sequence b (22 frames): "g", Enter, 12 × next, zoom, next ×2, zoom,
  next ×2 (the parser on 17 consecutive entries at three sizes).

Every settled frame is pixel-identical across the three runs; the
differences are the blinking cursor and two early frames that differ
between the two vendor runs too (the first look-up on a cold file cache,
the entry window opening). All three alive at the end, no SIGSEGV, the
same files written (dictSetup.conf with the same md5). stdout is empty in
all three (buffered, the app is killed). Sequence a repeated with the
final binary (md5 1e4da301…): identical except the cursor. TTS was not
pressed (no sound device to compare).

## Open

- `OXWordList::displayWordList` and `OXParser::Parse` (above).
- display's layout residue and the .rodata string order that follows it.
