# 20 — newecdic (新英汉, New English-Chinese dictionary): reconstruction

The English-Chinese dictionary app, a sibling of cedict (notes 19): the same
seven classes (NECMainWnd, NECListWnd, NECDetailWnd, NECSXDetailWnd,
NECPropertyWnd, NECDictInfo, NECExtMsg; cedict's HYDCD*), a different engine
API and more entry attributes. The main window has an input line and the
word book / review / settings entries. Typing opens the word list
(NECListWnd: headwords left, a preview right; '*'/'?' start a fuzzy search). A
headword opens the entry window (NECDetailWnd) with a footer of attribute
tabs: 例证 examples, 习语 phrases, 词根 word root, 复合 compounds, 同义 synonyms,
反义 antonyms, 辨析 discrimination, 构词 word building, 分类 classification,
学习 study (extension dictionary). Text attributes (examples, discrimination,
classification) open NECSXDetailWnd; list attributes open NECPropertyWnd.
NECDictInfo is the About window; NECExtMsg (with `-EXT`) receives lookups
from other dictionaries over the query server.

Data: `$OPIEDIR/data/NewNec.bin` and `NecSpd.bin` (= `/mnt/Data/`), read
through libDictEngine (`NEC_*`; `NEC_*_Add` for a second, extension
dictionary). State written by the libraries: `/mnt/Settings/dictSetup.conf`
(font size, options), `HistoryRecord.bin`, `WordBook.bin`.

Sources: `opie-vendor/noah-apps/newecdic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object. Library headers:
`opie-vendor/noah-libs/<lib>/` (notes 21), shared with cedict through
`noah-apps/dictcommon/dictinc.mk`; `translatecanceler.h` is in
`noah-apps/dictcommon/`.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/newecdic` (196,292 bytes), stripped of .symtab.

- Built like cedict: -O2 -fno-exceptions -fno-rtti -DQWS, g++ 4.1.2, GBK
  sources (ours: UTF-8 with `-fexec-charset=GBK`). Same RPATH as cedict.
- 15 objects in link order: main, neclistwnd, necmainwnd, necdetailwnd,
  necpropertywnd, necsxdetailwnd, necdictinfo, necextmsg, then the moc
  objects (list, main, property, detail, sx, dictinfo, extmsg).
- 235 exported T/W functions (230 of ours to compare, the other 5 are crt
  symbols) and 68 unexported ones found through .pdr (C2/D2 copies, static
  initialisers, moc tr()). All 68 are labelled with ours: 66 by the
  address-range compare, the two SX static-initialiser entries by an objdump
  compare (identical except the address of the "noah" string; the range
  tool picks the wrong local symbol there).
- Every object has a static initialiser: each class header includes a
  `static QString g_necFontFamily("noah");` (`necfont.h`), so every TU,
  moc ones included, constructs its own copy.
- Class sizes (operator new): NECDetailWnd 324, NECListWnd 260,
  NECSXDetailWnd 236, NECPropertyWnd 220, NECDictInfo 216.

## cedict, newecdic, gradedic and standingdic compared

For the rest of the family (gradedic added, notes 26; standingdic, notes 27).
Verification: disassembly of the binaries.

| | cedict (notes 19) | newecdic | gradedic (notes 26) | standingdic (notes 27) |
|---|---|---|---|---|
| Engine API | `Lmce_*` | `NEC_*`, `NEC_*_Add` (extension dictionary), `NEC_Fuzzy*`, `FuzzySearchInit/Final` | `GRADE_*` with a level argument (1..16, 0 = all), `GRADE_FuzzySearchIndex` | `STD_*`: one list file open at a time (`STD_DictInit(path)`, `STD_DictFinal`), no fuzzy search |
| Parser | dictdataparser (HYDCD) | `NECEntryParser`, `ParseFactory::Produce(DICT_NEC)` | `ParseFactory::Produce(20)` at every use, never deleted | `ParseFactory::Produce(id)` at every use, never deleted: 12 for the headword column, 13..18 per list |
| NEEDED | incl. pcre, freetype, madplayer, SysThread, speakword | adds libreadafter, librecorder.so.1; no libpthread; different order (vendor list kept) | as newecdic | as gradedic |
| Imports | 328 | 356 (Speakword*, ReadAfter, CDictSetup::GetOptions, QLabel/QGridLayout/QPalette, Global::showInputMethod) | 356, another set (GRADE_*, CB*, StudyWordList, NMMainfunWidget; no NEC_*, HR_*, query server) | 316 (STD_*, strcat/strlen, QWidget::repaint(x,y,w,h), QPainter::drawText(x,y,…); no GRADE_*, CB*, Speakword*, ReadAfter, StudyWordList) |
| ExtMsg | semaphores and timers | none: deletes and recreates the entry window per message | none | none |
| Static font family | no | `static QString("noah")` in every TU | `static QString("noah")` in every TU (gradefont.h) | `static QString("noah")` in every TU (cbfont.h) |
| Detail | changeflag, keyPressEvent, SetTTSStateFlag, … | GetSearchWord, markEllipsis(QString,QFont), procFollow/Repeat/SoundPressed, stopTTS; 11 attribute buttons (E_ButtonFlag ids 1,3,5,6,7,8,14..18) | GetSearchWord, procFollow/Repeat/SoundPressed, stopTTS; no attribute buttons; footer 学习 = libStudyEngine's StudyWordList via the 诺亚词霸 extension (`CBInit`) | stopTTS, playTTS; title buttons TTS, zoom, previous, next only (read-after/repeat pictures always grey); no footer button |
| List | changeflag, paintEvent | fuzzy search (doFuzzySearch, fuzzySearch{Backward,Foreward}{One,Page}, fuzzySearchScroll), procEnterFound | newecdic's fuzzy search; no procEnterFound | no fuzzy search; procEnterFound (Enter without a match asks to search 诺亚词霸) |
| Main | keyPressEvent | event, initLineEdit | a 4×4 level grid (GRADEEntryWnd, GRADEItembtn) and an input window (LineEdit, NMMainfunWidget menu) | six painted list buttons with a hand marker (CBEntryWnd), then gradedic's input window |
| Property | see-also list | all list attributes, plus zoom/TTS title buttons and a text view | none | none |
| SX attribute buffer | m_count × 2048 | m_count × 800 | no SX window | no SX window |
| DictInfo | paintEvent, s_ttsState | no paintEvent, no TTS state static | newecdic's plus a stopTTS() wrapper and a background picture, no closeEvent | gradedic's (F5 tested before Enter/Escape) |
| Keys | Left/F9, Right/F10 | the same, F5 = pronunciation / TTS everywhere | the same as newecdic | as gradedic; the start window: Up/Down/Enter, Escape closes |

Shared shape: the title-button handlers are switches, the TTS code
(`procTtsPressed`, `tts`) is the same text in every window, the zoom cycle
12→16→24 points is stored in the setup, and TranslateCanceler is the same
event filter (gradedic's and standingdic's entry windows have its older
revision, `dictcommon/translatecanceler_v1.h`).

## The second family (Display / WordList / DictInfo)

ancientchi (notes 28), newtech (notes 29), oxforddict (notes 30), modernchi (notes 32), idiomdic (notes 33),
newstandard (notes 34), prodic (notes 35) and lmdd_dict (notes 31): an entry window `*Display`, a word list
`*WordList`, an About window and a query-service receiver `*ExtMsg`. One
column per reconstructed app. Verification: disassembly of the binaries.

| | ancientchi (notes 28) | newtech (notes 29) | oxforddict (notes 30) | lmdd_dict (notes 31) | modernchi (notes 32) | idiomdic (notes 33) | newstandard (notes 34) | prodic (notes 35) |
|---|---|---|---|---|---|---|---|---|
| Engine API | `GC*` (`GCInit`, `GCGetWordListByIndex`, `GCGetWordContentByIndex`, `GCSearchWordIndexByEnter`, `GCGetAttrNum/Content`); the 诺亚词霸 extension through `CBInit`/`CBSearchWordIndexByEnter` | `NT*` and `NTCE*` (EC and CE: `NTInit`, `NTGetWordListByIndex`, `NTGetWordContentByIndex`, `NTSearchWordIndexByEnter`, `NTCEGetAttrIndex` for the equivalents), `StartsWith`/`IsSubString`; no extension dictionary | `OX*` on a user dictionary (.ox; `OXInit(file)`, `OXGetWordCount`, `OXGetWordListByIndex`, `OXGetWordContentByIndex`, `OXSearchWordIndexByEnter`, `OXConvertString`, `OXFuzzySearchIndex` with `FuzzySearchInit/Final`); IsSubString its own (int result); no extension dictionary | `Lmdd*` (`LmddInit`, `LmddGetEntryCount`, `LmddGetWordByIndex`, `LmddGetWordContentByIndex` into `tagLmddWord` (0x93a4 bytes), `LmddSearchWordIndexByEnter`, `LmddFuzzySearchIndex`; the part functions `LmddGet*Attr`, `LmddGetLijContentByIndex`, `LmddGetYongfContent`, `LmddGetShiyContentAll`, `LmddGetIlluLen/Illustration`); `CBInit`/`CBSearchWordIndexByEnter` on the 诺亚词霸（英） extension dictionary (学习) | `XH_*` (`XH_EngineInit(file, 1)`, `XH_GetWordCount`, `XH_GetNextNFrmIndex` (0x101-byte headwords), `XH_GetIndexFromWord`, `XH_GetExplFromIndex` into `XHEntry` (0x3270 bytes), `XH_Get{See,Syno,Reve}{Num,Data}FromAddr` for the lists); `CBInit`/`CBSearchWordIndexByEnter` on the 诺亚词霸（汉） extension dictionary (学习) | `Idiom*` (`IdiomInit`, `IdiomGetWordCount`, `IdiomGetWordListByIndex` (32-byte headwords), `IdiomGetWordContentByIndex` into `IdiomEntry` (0x620 bytes, packed), `IdiomSearchWordIndexByEnter`); the 诺亚词霸（汉） extension dictionary through `CBInit`/`CBSearchWordIndexByEnter`/`CBGetWordContentByIndex`/`CBGetDirAttrContentByIndex` for the attributes | `Nkb_*` (`Nkb_DictInit`, `Nkb_GetEntryCount`, `Nkb_GetWordlistByIndex` (0x101-byte records), `Nkb_GetEntryByIndex` into `NkbEntry` (0x705 bytes, packed), `Nkb_GetEntryIndexByHeadword`, `Nkb_GetAttrByAddrOffset`; the `Nkb_FuzzySearch*` calls are in a function nothing calls); `CBInit`/`CBSearchWordIndexByEnter` on the 诺亚词霸（英） extension dictionary (学习) | `ECNET_*` and `CENET_*` (libNETEngine_EC/CE; `GetEntryCount`, `GetEntryByIndex`, `GetWordlistByIndex`, `GetEntryIndexByHeadword`) on the `*.dic` files of the user disk and the memory card: CE is tried first; no extension dictionary |
| Parser | `GCParser`, `ParseFactory::Produce(DICT_ANCIENTCHI)` at every use, never deleted | `ParseFactory::Produce(DICT_NEWTECH / DICT_NEWTECH2)` at every use, never deleted | its own `OXParser : ParserBase` (ParseGbkToUnicode, ParseInlinePhonetic with mark U+0003); the word list keeps one, the entry window news one per display(), never deleted | `LmddEntryParser` (its +0x14: the explanations shown, 双解); the entry window takes ParseFactory's, the list/content/info windows `new` their own (never deleted) | `XHSYParser` (+0x10 `m_delEnglish`; `m_parts` 1 / 10 / 11 for the views); every window `new`s its own and deletes it | `IDIOMParser` (`m_parts` 10 in the entry window); the entry and list windows `new` their own and delete it; the copyright window has an `XHSYParser`; attribute text through the static `ParserBase::ParseInlineColorPinyin` | `NkbParser` (an object on the stack at every use) in the entry, attribute and About windows; the phonetics through the static `ParserBase::ParseInlinePhonetic` | `NkbParser` on the stack, as newstandard |
| NEEDED | 21, own order: adds libDictQueryServer and libStudyEngine, no libreadafter/librecorder | 24, own order: ancientchi's plus libnmui, libreadafter, librecorder | 21, own order: libnmui and libDictQueryServer, no libStudyEngine/libreadafter/librecorder | 24, the family shape plus libmadplayer, libreadafter, librecorder and libStudyEngine | 22, own order: libpcre and libDictEngine early, libDictQueryServer, libmadplayer, libpthread before libSysThread, libStudyEngine; no libnmui/libreadafter/librecorder | 23, own order: libpcre and libDictEngine early, libDictQueryServer, libreadafter, librecorder, libmadplayer, libpthread before libSysThread; no libnmui/libStudyEngine | 24, own order: libDictEngine and libdictDataParser first, libDictQueryServer, libpthread before libSysThread and libmadplayer, libreadafter, librecorder, libStudyEngine; no libnmui | own order: newstandard's plus the three libNETEngine libraries after libDictEngine |
| Imports | 304 | 391 | 305 | 457 | 312 | 337 | 403 | 427 |
| ExtMsg | GCExtMsg: a query by entry index opens the entry window maximised (never deleted); `-EXT` starts only the receiver | NTExtMsg: by index (EC or CE window) or by word, maximised; the previous window deleted, the pointer kept; `-EXT` starts only the receiver | OXExtMsg: registers under DICT_NEWTECH (39); the by-index connect names a 2-argument slot that takes 3 (fails at run time); by word: no dictionary opened; an 8 s exit timer never started; `-EXT` starts only the receiver | LmddExtMsg: registers under DICT_LMDD; deletes its previous window without clearing the pointer; `-EXT` starts only the receiver | XHSYExtMsg: registers under DICT_MODERNCHI; by entry index: one entry window (no parent) made once, deleted in the destructor; `-EXT` starts only the receiver | IDIOMEXTMSG: registers under DICT_IDIOM; by entry index: deletes its previous window and makes a new one; `-EXT` starts only the receiver | NKBListener: registers under DICT_NEWSTANDARD; by entry index: shows the existing entry window or makes one; its close signal is connected to a slot named without "()" (fails); `-EXT` starts only the receiver | none |
| Static font family | `static QString` in every TU (gcglobal.h) | `static QString` in every TU (ntglobal.h) | none (the "noah" QFont built in each constructor) | none (.ctors has only the nine moc initialisers) | `static QString` in every TU (xhsyglobal.h) | `static QString` in every TU (idiomglobal.h) except the mocs of the copyright and attribute windows | `static QString` in every source object except the picture button (nkbglobal.h) and in the mocs of the word list and start windows | none |
| Detail | GCDisplay: headword view (cut with "..."), text view, title buttons word book/zoom/previous/next, footer 例证 (attributes) and 学习 (extension study); delSomeWord, isExtendExist, extendStardy | NTDisplay (EC): headword view (cut with "..." after three lines), text view, title buttons next/previous/zoom/word book/TTS (read-after, repeat, pronunciation: no-ops); NTCEDisplay (CE): headword and an equivalents list, each opening an EC window | OXDisplay: headword view sized by its line count, text view, title buttons next/previous/zoom/TTS | LmddDisplay: title buttons MP3/TTS/复读/跟读/保存/zoom/previous/next; a footer of ten part buttons (例证 用法 片语 反义 比较 词根 双解 释义 插图 学习), each enabled when the entry has the part; inline 例 images; a history of entries opened from parts | XHSYDisplay: headword view and text view, title buttons TTS/保存/zoom/previous/next; footer 另见 反义 同义 汉解/双解 学习; inline 见 images open the see-also entry | IdiomDisplay: headword view (cut with "..." after three lines) and text view, title buttons next/previous/zoom/word book/TTS; footer 提示 出处 同反义辨析 典故 (extension dictionary) and 另见; closing a 另见 entry returns to the entry it came from | NKBDisplay: headword view and text view, title buttons 发音/TTS/复读/跟读/保存/zoom/previous/next; footer 助记 词块 联想 辨析 考题 (attributes) and 学习 (extension study) | NETDisplay: headword view and text view, title buttons previous/next/zoom/TTS (跟读, 复读, 真人发音 always grey); no footer buttons |
| Attributes | GCAttrDisplay: one attribute (a 例 image) or all of them, zoom 24↔16 | none (the CE equivalents list instead) | none | LmddListDlg (related entries: 片语 反义 比较 词根 派生, or the 释义 explanations), LmddContentDlg (例证 numbered, 用法), LmddPicDlg (插图, dragged) | XHSYReferToDialog: the 另见/反义/同义 list (up to 100 headwords; an item opens an entry window, closing it returns to the list) | IdiomDisplayText: one attribute's text, zoom, TTS, a selection popup | NKBDisplayText: one attribute's text or a test's analysis, zoom, TTS, a selection popup; NKBDisplayExam: the tests (four answers, analysis, previous/next) with NKBAnswerResult, a one-second right/wrong popup | none |
| List | GCWordList: 8 headwords, a scroll bar over all entries, the current entry on the right; title buttons 生词库/回顾/设置; no fuzzy search | NTWordList: 8 headwords (NTListBox), scroll bar over the direction's entries, current entry on the right; title buttons 生词库/回顾/设置; not-found question → all-dictionary search | OXWordList (the start window): 8 headwords (NMListBox), scroll bar over all entries, current entry on the right; no title buttons; fuzzy search ('*', '?'); not-found question → all-dictionary search | LmddWordList: 8 headwords, scroll bar over all entries, current entry on the right; title buttons 生词库/回顾/设置; fuzzy search ('*', '?'); "查无此词" | XHSYWordFollowWindow: 8 headwords (NMListBox), scroll bar over all entries, current entry's text on the right (a QLabel); title buttons 生词库/回顾/设置 (settings non-modal, made once); not-found question → all-dictionary search; no fuzzy search | IdiomWordList: 8 headwords (NMListBox), scroll bar over all entries, current entry's text on the right (a QLabel); title buttons 生词库/回顾/设置; not-found question → all-dictionary search; no fuzzy search | NKBWordList: 8 headwords (NMListBox), scroll bar over all entries, current entry's text on the right; title buttons 生词库/回顾/设置; not-found question → all-dictionary search; an input with '*' or '?' is ignored (the fuzzy search is never called) | NETWordList: 8 headwords, scroll bar over all entries, current entry's text on the right; title buttons 生词库/回顾/设置; not-found question → all-dictionary search |
| Main | GCMainWindow: input line and four picture buttons (生词库, 回顾, 词典设置, 词典介绍) | NTMainWindow: input line and four picture buttons; the first character typed picks the direction | none (main opens the word list) | LmddMainWindow: input line and four picture buttons (生词库, 回顾, 词典设置, About) | XHSYMainWindow: input line and four picture buttons (生词库, 回顾, 词典设置, 词典介绍); hands the typed text to the list (setCommonText) | IdiomMainWindow: input line and four picture buttons (生词库, 回顾, 词典设置, 词典介绍) | NKBQueryMain: input line and four picture buttons (生词库, 回顾, 词典设置, 词典介绍) | NETList: the dictionary files found; then NETQueryMain: input line and four picture buttons (生词库, 回顾, 词典设置, 词典介绍) |
| DictInfo | GCDictInfo: selection popup, zoom 16→24→12→16, TTS (the stop sequence written out at each place, no stopTTS helper) | NTDictInfo: selection popup, zoom 16→24→12→16 (an if chain), TTS, stopTTS() a slot | none | CHSDictInfo (the About window): selection popup, zoom 16→24→12→16, TTS | XHSYDictIntroWindow: selection popup, zoom, TTS | CopyrightIntroduction: selection popup, zoom 16→24→12→16, TTS | NKBIntro: selection popup, zoom 16→24→12→16, TTS | NETIntro: selection popup, zoom, TTS |
| TranslateCanceler | the second-family revision, `dictcommon/translatecanceler_v2.h` (display, attribute and About windows) | `dictcommon/translatecanceler_v2.h` (both entry windows and the About window) | `dictcommon/translatecanceler_v2.h` (entry window) | `dictcommon/translatecanceler_v2.h` (entry, content and About windows) | its own revision: `translatecanceler_v2.h` with the debug string "********TranslateCanceler" (local `translatecanceler.h`, entry window) | `dictcommon/translatecanceler_v2.h` (entry window) | its own revision, `dictcommon/translatecanceler_v3.h`: only sets m_bReported (entry, attribute and About windows) | `dictcommon/translatecanceler_v3.h` (entry and About windows) |
| Keys | entry window: Left, PageUp/F9 → previous entry, Right, PageDown/F10 → next entry, Escape closes; attribute and About windows: Left/F9, Right/F10 → page up/down; F5 TTS in the About window | entry windows: Left, PageUp/F9 → previous entry, Right, PageDown/F10 → next, Escape closes, Enter: EC → all-dictionary search of the headword, CE → opens the current equivalent; word list: Up/Down, PageUp/F9, PageDown/F10, Enter; About: Left/F9, Right/F10 → page, F5 TTS | entry window: Left/F9 → previous, Right/F10 → next, Escape closes, Enter → all-dictionary search of the headword; word list: Up/Down, Enter, Escape | entry window: Left/F9 and PageUp → previous, Right/F10 and PageDown → next, Escape closes, F31 → TTS then closes (falls through), F5 → MP3, Enter → all-dictionary search; word list: Up/Down, PageUp/F9, PageDown/F10, Enter, Escape; list windows: Left/F9 and Right/F10 page (Left/Right not in the 释义 list), Enter opens, Escape closes; content window: Menu/Escape/Left/Right close, F9/F10 page, F5 TTS | entry window: Left, PageUp/F9 → previous, Right, PageDown/F10 → next, F5 → TTS, Enter → all-dictionary search, Escape closes; word list: Up/Down, PageUp/F9, PageDown/F10, Enter (entry window, or the not-found question), Escape; About: Left/F9, Right/F10 → page, F5 TTS, Escape | entry window: Left/F9 and PageUp → previous, Right/F10 and PageDown → next, F5 → TTS, Enter → all-dictionary search, Escape closes; word list: Up/Down, PageUp/F9, PageDown/F10, Enter, Escape; copyright and attribute windows: Left/F9, Right/F10 → page, F5 TTS, Escape | entry window: Left/F9 and PageUp → previous, Right/F10 and PageDown → next, F5 → 发音, Enter → all-dictionary search, Escape closes; word list: Up/Down, PageUp/F9, PageDown/F10, Enter, Escape; attribute, test and About windows: Left/F9, Right/F10 → page, Escape; F5 TTS except in the test window | entry window: Left/F9 and PageUp → previous, Right/F10 and PageDown → next, Enter → all-dictionary search, Escape closes; word list: Up/Down, PageUp/F9, PageDown/F10, Enter, Escape; About: Left/F9, Right/F10 → page, Escape |

## Checks (2026-12-21)

- Strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1) over the 230 common
  exported functions: **226 identical**. The 68 unexported functions are all
  identical (see above). Re-sweep 2026-12-22 (fdiff.sh with branch lines compared, np1501 9953cce): 224/230
  (NECPropertyWnd::initWordList `blez` vs `beqz` on an unsigned byte;
  procWordListClicked `bne` operand order); unexported still 68/68.
- `make check`: NEEDED, RPATH, imports and exports identical.
- Sections: .data, .bss, .data.rel.ro, .got have the vendor's size and
  address. .data is byte-identical. Every .bss variable has the vendor's
  address: the exported ones (dynamic symbol table) and every file static
  (checked against the vendor code's references). Two needed a fix: in
  main.cpp the definition order of the globals is the .bss order
  (g_isAddEngineFlag before NEC_opiepath), and NECDetailWnd needed the
  layout step for s_cbIndex/s_autoSound. .text is 0x10 bytes longer (main
  −0x20, NECListWnd +0x30: its event is 52 bytes longer, then the object
  alignment), so .rodata and everything after it are 0x10 higher.
  .data.rel.ro, .ctors and .dtors differ only in code addresses and in the
  order of three comdat vtables (see Layout).
- Not identical (each commented in the source), all checked with emu.py
  (the differential emulator, newecdic copy):
  - `main` (82 lines): same instructions as the vendor's; the
    `NEC_DictInit` failure return is laid out after the main path and three
    spills use other stack slots. As in cedict, the result stays `int`
    (cedict decision). emu: 0 of 40 seeds differ.
  - `NECListWnd::event` (67): same blocks and branches, different tail
    merging (the vendor keeps a separate initTextView() tail for the fuzzy
    Prior path). emu: event type pinned to Accel, every key code
    0x1000..0x1040 plus two letters, 30 seeds each: no difference in
    stores, calls or result (corrected 2026-12-22, see below). With the
    `Global::hideInputMethod` call corrected to take no `this` in emu's table,
    the PageUp/PageDown/F9/F10 paths match.
  - `NECDetailWnd::event` (18): the F5 block is placed elsewhere; neither
    the case order nor the definition order changes it. emu: every key code
    0x1000..0x1040, 12 seeds each: no difference.
  - `NECListWnd::procNotFound` (2): one stack-argument store two
    instructions earlier (same as cedict). emu: 200 seeds, no
    difference.
  - Correction (2026-12-22): this note first gave 3 differing seeds for
    procNotFound and one Escape seed for `NECListWnd::event`, explained by
    unnamed ELF bytes. Both came from the emu.py defect described in notes
    32 (synthetic symbols at 0x40000000). With them at 0x50000000, the same
    seeds show no difference.
- `NECPropertyWnd::procWordListClicked` became identical when dictquery.h's
  E_NM_DICTNAME was extended (ids 12..20); before, the operands of one addu
  were swapped (emu: 0 of 60 seeds differed).
- `NECPropertyWnd::initWordList` became identical once dictengine.h
  declared `unsigned int NEC_GetDuplicatedEntryCount();` without an
  argument (the call through a cast had compiled to a GOT address load).
  Before that, emu showed only differences in unused argument registers;
  the newecdic emu.py now takes `EMU_NARGS=name:n` for unprototyped C
  callees.

## Method

As notes 19: strict sweep after each object; unified diffs to find the
source shape; library return types and arities checked in the library
code; definition-order search with the compiler as oracle; VM run
vendor/ours/vendor. Header needs went to the library agent (notes 21):
FuzzySearchContext, `NEC_GetDuplicatedEntryCount()`, the E_ButtonFlag ids.

### -O2 source patterns learned here (each confirmed by fdiff)

Besides those of notes 19:

- `(unsigned char)c >= 0x80` gives the vendor's sign test for GBK lead
  bytes (GetSearchWord).
- A uchar flag passed to a bool parameter gives `sltu …,0`
  (`setEnabled(m_pAttr->hasX)`); the attribute block is a packed struct
  (unaligned loads).
- `if (g_isAddEngineFlag && flag != BTN_EXTEND) return;` before the
  procButtonClicked switch: jump threading then gives the vendor's shared
  extendStardy call.
- The order of temporaries decides the stack slots: NECSXDetailWnd's
  initTextView needs the final `text` at function scope after an early
  `if (!m_pView) return;` and a separately named QString in the iFlag 0
  block; `if (m_count != 1)` (not `== 1`) puts the numbered branch first.
- `new X` evaluated into a named variable before the call changes the
  argument load order; `for (i = 0; i < n; i++) f(i + 1)` and `i <= n`
  compile differently.

## Layout

Method of notes 19 (osearch: hill climbing over the definition order,
scored by the LCS against the vendor's labelled .pdr order, .bss order as an
extra target). Result per object, the class's own functions (LCS of ours
against the vendor's order):

| object | in order |
|---|---|
| main | 5 / 5 |
| necextmsg | 4 / 4 |
| necpropertywnd | 22 / 23 |
| necmainwnd | 15 / 16 |
| neclistwnd | 34 / 38 |
| necdictinfo | 30 / 34 |
| necdetailwnd | 42 / 47 |
| necsxdetailwnd | 27 / 32 |

What is left is the placement that notes 19 left open as well: the static
initialiser emitted earlier than ours (property, detail), the C2
constructor apart from C1 (mainwnd, sx), and a few functions the search
could not move without breaking more (dictinfo magButtonClicked; detail
extendStardy, GetButtonImage, InitConstructData; list procEnterFound,
initWordList). The comdat vtables and weak functions of neclistwnd.o come
in another order as well: the vendor emits QCString's and QArray<char>'s
(vtables and inline functions) before NECWordListKeyEater's; no single
block move reproduces it. The reorders changed no code (sweep unchanged)
and fixed the NECDetailWnd .bss order. osearch's block splitter drops lines between
blocks that are neither statics nor functions: type declarations have to
come before the statics, and comments must not contain blank lines.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly unless marked (VM).

- NECSXDetailWnd: the example numbers are closed with `"<\b>"` (a
  backspace, not `</b>`); the attribute buffer is m_count × 800 bytes and the
  numbered examples, with their markup, are copied back into it (overflow
  when the examples come close to 800 bytes each); closeEvent redraws the
  parent only when the font size changed; procTtsPressed frees the NULL
  it just got from malloc.
- procTtsPressed (dictinfo, sx, property, detail) copies the GBK text into
  2 × len − 1 bytes: no terminating NUL when every character is double-byte.
- NECDictInfo::event and NECDetailWnd::event treat WindowDeactivate (25) as
  a key event (they read past a plain QEvent).
- magButtonClicked (all windows): the setup size is left unset for a font
  size other than 12/16/24.
- NECDetailWnd: the antonym button is enabled by the antonym offset, not
  its flag; initTextView parses the headword into an unused QString.
- NECPropertyWnd: a parser is produced (and leaked) per list row; the key
  events sent to the list are new'd and never deleted; the click path's
  debug line prints the entry after the chosen one.
- NECListWnd / NECMainWnd: the setup dialogs from the title button are never
  deleted; NECListWnd's key eater also eats F9/F10.
- The text views get setUpdatesEnabled(FALSE) in the constructors.

## VM run (2026-12-21)

vm/virt, vendor rootfs on a fresh qcow2 overlay, the user disk behind an
overlay, virtio-net for the file transfer (md5 checked in the guest). One
session: vendor, ours, vendor again, each started from the shell after
deleting `/mnt/Settings/{dictSetup.conf,HistoryRecord.bin,WordBook.bin}`
(none exist on the fresh image).

Clicks (raw-screenshot coordinates): "good" on the on-screen keyboard, ×
(hides the keyboard), the second headword (entry window "good and..."),
zoom, next, previous, 例证 (examples window) and its back button, 同义, back,
back to the list, Down, Down, Enter, back (the app closes to the launcher).

Result: no crash (no SIGSEGV in dmesg, no core file); stdout byte-identical
in all three runs (32 lines, same md5); dictSetup.conf and HistoryRecord.bin
have the same md5 after each run. Screenshots: 14 of 19 frames
pixel-identical; frames 2-5 differ by 19 pixels in a 1×19 column of the
input line (the blinking cursor) and frame 18 (the launcher) by the clock,
by the same amounts between the two vendor runs; ours equals the second
vendor run in frames 2-5.

Not exercised in the VM: the fuzzy search, the extension dictionary, TTS
and speakword (no audio), the About window, `-EXT`.

## Open

- The layout residues above (static-initialiser and C2 placement, a few
  functions per object, the neclistwnd comdat order).
- The three code differences (list event, detail event, procNotFound)
  and main (recorded decision); all
  behaviour-equivalent per emu.py.
