# 34 — newstandard (新课标, the new curriculum standard English dictionary): reconstruction

The seventh app of the second dictionary family (notes 28 to 33; the family
table is in notes 20). Data: `$OPIEDIR/data/NewKeBiao.bin` (in the firmware
at `/mnt/Data/NewKeBiao.bin`, 4049 entries). engspirit reads the same file.

- NKBQueryMain, the start window: the input line and four picture buttons
  (生词库, 回顾, 词典设置, 词典介绍). The first character typed, or Enter,
  opens the word list, made anew each time.
- NKBWordList, the word list:
  - 8 headwords on the left, with a scroll bar over all entries, and the
    current entry's text on the right;
  - title buttons 生词库, 回顾, 设置;
  - Enter on an input that is not found asks whether to search 诺亚词霸.
- NKBDisplay, the entry window:
  - title buttons 发音 (the recorded pronunciation), TTS, 复读, 跟读, 保存
    (word book), zoom, previous, next;
  - a bottom bar 助记, 词块, 联想, 辨析, 考题 (each enabled when the entry has
    that attribute) and 学习 (libStudyEngine's StudyWordList, enabled when
    the user disk's 诺亚词霸（英） dictionary has the headword);
  - the selection popup (屏幕取词, TTS发音, 双向翻译, 诺亚词霸, 句子搜学).
- NKBDisplayText: one attribute's text, or a test's analysis, with zoom, TTS
  and the selection popup.
- NKBDisplayExam: the tests (考题): a question with four answers
  (NKBLabalButton, a picture button and a text), and title buttons for the
  analysis and the previous and next test. NKBAnswerResult is the one-second
  popup with an animated face (right or wrong).
- NKBIntro: the About window (zoom, TTS, selection popup).
- NKBButton: the picture buttons (normal, pressed, disabled).
- NKBListener: the receiver of the dictionary query service
  (`DICT_NEWSTANDARD`). With `-EXT`, main starts only the receiver.

Data access:
- libDictEngine's `Nkb_*` functions, with the 0x705-byte packed entry record
  (headword, mp3 name, six attribute flags and addresses, phonetics,
  explanation), and `CBInit`/`CBSearchWordIndexByEnter` for the extension
  dictionary.
- libdictDataParser's `NkbParser`, and the static
  `ParserBase::ParseInlinePhonetic` for the phonetics.
- In the data every entry has an mp3 name; 358 entries have 助记, 3044 词块,
  3010 联想, 1050 辨析, 1157 tests. The sixth attribute flag is 0 in all of
  them. Verification: all entries read on the host with our nkb.c.

Sources: `opie-vendor/noah-apps/newstandard/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `nkbglobal.h`: the shared globals and the static font family string.
- `translatecanceler_v3.h` comes from `noah-apps/dictcommon/`: a revision
  that does not know the views and only sets `m_bReported` (40 bytes, the
  eventFilter 108 bytes).
- `noah-libs/libDictEngine/nkbengine.h`, new, declares the `Nkb_*` functions
  the apps call and their records. The argument widths, return types and
  layouts are those of the library's code (nkb.c).
  - newstandard was built first with a local copy; all its objects and the
    binary are the same with either.
  - engspirit uses it too; its own nkbdict.h (a partial record with guessed
    sizes) is deleted. The index is unsigned in the library's code, so
    sysdict.cpp's two `int idx` became `unsigned int idx`; with `int` gcc
    -O0 adds a move per call. All 109 objects and the binary are
    byte-identical to the build with nkbdict.h.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/newstandard` (232,040 bytes), stripped of .symtab.

- **Build:** like the rest of the family: -O2 -fno-exceptions -fno-rtti
  -DQWS, g++ 4.1.2, GBK sources.
- **NEEDED:** 24 libraries in its own order: libqpe, libDictEngine,
  libdictDataParser, libCaptureWord, libpcre, libDictSetup,
  libNMCommonWidget, libNMGui, libDictQueryClient, libDictQueryServer,
  libspeakword, libpthread, libSysThread, libmadplayer, libreadafter,
  librecorder, libTTS, libStudyEngine, libfreetype, libqte, libstdc++, libm,
  libgcc_s, libc. It has no libnmui. There are 403 imports.
- **Objects**, 21 in link order: main, wordlist, querymain, display, intro,
  displayexam, displaytext, answerresult, labalbutton, listener, button, then
  the moc objects of all but main in the same order.
- **Functions:**
  - 345 exported T/W functions: 340 to compare, the other 5 are crt symbols;
  - 101 unexported functions, found through .pdr: the C2/D2 copies, the
    static initialisers and their wrappers, and members that nothing calls
    (their names are ours).
- **Class sizes** (operator new):

  | class | bytes |
  |---|---|
  | NKBWordList | 4372 |
  | NKBDisplay | 2112 |
  | NKBIntro | 268 |
  | NKBDisplayText | 264 |
  | NKBDisplayExam | 260 |
  | NKBAnswerResult | 236 |
  | NKBButton | 232 |
  | NKBLabalButton | 172 |
  | NKBListener | 40 |

- **Globals:** `g_NKB_*`, `g_bCanSpeak`, `g_bCanTTSSpeak`, `m_wFontSize`,
  `g_pDispParent`, `g_pDisplay`, `t_SoundModel` and `g_bInitEngine`
  (exported), a 4-byte global that nothing uses (without a dynamic symbol;
  name and type unknown), and a `static QString` font family ("noah") in
  every source object except button and in the mocs of wordlist and
  querymain.

## Checks (2026-12-22)

- **Exported functions:** strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1)
  over the 340 common exported functions gives **338 identical**.
- **Unexported functions:** all **101** match (by acmp.sh with the fix below,
  and by unexp.py).
- **Not identical**, both commented in the source. "emu.py" is differential
  emulation with the calls stubbed and compared, with its synthetic symbols
  at 0x50000000.
  - `NKBWordList::FuzzyDisplayWordList` (57 lines; 240 instructions, the
    vendor 241): the order of the blocks after the loop. The 23 basic blocks
    pair one to one with the same calls, stores and conditions. emu.py: 18000
    seeds, 0 mismatching. Nothing calls it in the vendor binary (see below),
    so the VM cannot show it.
  - `NKBDisplay::GetButtonImage` (763 lines; 1180 instructions, the vendor
    1211, 29 of the 31 being nops): register allocation around a QString the
    vendor never uses, and a stack frame 8 bytes larger. All 81 conditional
    branches pair one to one, with the same conditions, calls and stores;
    ours has one more unconditional jump. emu.py: 500 seeds for each of 12
    buttons and 4 states, in each of four settings of QString::shared_null,
    0 mismatching.
  - In both, emu.py leaves two blocks unreached on either side: a QString
    that is shared_null losing its last reference. They were compared by
    reading: shared_null is set to 0 and the string deleted, in both binaries.
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** .rodata, .data.rel.ro, .data, .got and .bss have the vendor's
  size. .text is 128 bytes shorter (GetButtonImage). .data is identical and
  every exported variable is at the vendor's address.
- **hdrcheck.sh:** eleven other dictionary apps identical. newstandard cannot
  be built against the committed headers alone, because nkbengine.h is new;
  the header is the only difference between the two sides.
- **acmp.sh bug:** awk compared hex addresses such as 0042e508 as numbers
  (42 x 10^508, infinite, so equal to any other of that form) and could take
  the wrong function of ours. Fixed by a string comparison. The unexported
  counts of cedict, newecdic, gradedic, standingdic, newtech, oxforddict,
  ancientchi, modernchi, idiomdic and lmdd_dict were measured again
  (2026-12-22) with a second tool that shares no address lookup with acmp.sh
  (unexp.py: it compares every unexported function's normalised text with all
  of ours, each used once; a flipped branch put into a copy was found): every
  documented count was right.

### Layout

113 of the 443 .pdr entries are at the vendor's address. Neighbours in the
vendor's order, from the order search: querymain 31 of 31, button 20 of 20,
listener 9 of 9, main and answerresult complete, wordlist 47 of 50,
displaytext 39 of 42, displayexam 32 of 35, intro 43 of 46, labalbutton 14 of
17, display 59 of 66. For the large files the search did best from the
reverse of the vendor's address order: gcc 4.1 emits a file's functions
roughly from the last to the first.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly.

- **Wildcards:** an input with `*` or `?` does nothing: the text handler
  returns, and the fuzzy search function has no caller.
- **procBottomBarClick** does not initialise its list pointer. An entry
  without the attribute would read and free a stray pointer; the buttons of
  missing attributes are disabled.
- **procNext** and the title button compare with the constant 4048 instead of
  the entry count.
- **NKBListener:** the connection of the entry window's close signal names the
  slot without "()", so it fails and the window is never deleted there. It
  also reads the bool `g_bInitEngine` as an int; the three bytes after it are
  zero.
- **Not used:** `g_NKB_Opie_Pic_Path`, several members of the windows and two
  arguments of NKBAnswerResult.

## VM run (2026-12-22)

Vendor binary and ours (stripped) in the np1501 VM with the same clicks. A
short smoke run by the user's decision; the two residues are covered by
emulation and reading (above).

- **Runs:**
  - start window, word book, list for "h", four entries, zoom, capture popup:
    31 frames, ours and two vendor runs;
  - list for "l", keys, scroll arrows: 10 frames;
  - lookup, entry window, a test with the answer popup, wildcard input: 21
    frames.
- **Result:** equal except for the blinking text cursor. Output on
  stdout/stderr equal, no crash.
- **Press and hold in the scroll bar trough:** the list stops at different
  places. All of them are whole pages (multiples of 8 entries) apart, that
  is, more or fewer repeats of the held press; the handler is identical code.
- **First answer of a test:** the exam window lays its answers out again while
  the result popup is up, and for about 45 ms the lower part of the popup is
  seen 2 rows too high. In captures of first answers at full rate the vendor
  binary showed it in 7 of 20, ours in 6 of 20.
- **Not exercised in the VM:** speech and the fuzzy search (no caller).

## Open

- The two residues above.
- The function order of display, intro, displayexam, displaytext, wordlist
  and labalbutton.
