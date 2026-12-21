# 26 — gradedic (分级词典, graded dictionary): reconstruction

The graded English vocabulary dictionary, a member of the cedict/newecdic
family (notes 19, 20) with a different window set. The start window
(GRADEEntryWnd) is a 4×4 grid of level buttons (GRADEItembtn): 小学, 初中,
高中, 新课标, 星火四级, 星火六级, 成考, 自考专科, 自考本科, 专四, 专八, 雅思,
研究生, 托福, GRE, GMAT. A level opens the input window (GRADEInputWnd): an
input line (LineEdit) and a picture menu (NMMainfunWidget: 生词库 new words,
回顾 history, 词典设置 settings, about). Typing opens the word list of the
level (GRADEListWnd: headwords left, a preview right; '*'/'?' start a fuzzy
search). A headword opens the entry window (GRADEDetailWnd) with the
title-bar buttons (pronunciation, TTS, read-after, repeat, zoom, previous,
next) and a footer button 学习 (study). 学习 looks the headword up in the
诺亚词霸 (English) extension dictionary on the user disk (`CBInit`,
`CBSearchWordIndexByEnter`) and opens libStudyEngine's StudyWordList for it.
GRADEDictInfo is the About window.

Data: `$OPIEDIR/data/FenJDict.bin` (= `/mnt/Data/`), read through
libDictEngine's `GRADE_*` functions. Each one takes the level (1..16, 0 = all
levels). State written by the libraries: `/mnt/Settings/dictSetup.conf`,
`HistoryRecord.bin`, `WordBook.bin`.

Sources: `opie-vendor/noah-apps/gradedic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object. Library headers:
`opie-vendor/noah-libs/<lib>/` (notes 21) through
`noah-apps/dictcommon/dictinc.mk`. Until the library headers declare them,
`gradeengine.h` holds PROVISIONAL `GRADE_*` declarations and list/detail use
a PROVISIONAL `GRADE_DICT` (E_NM_DICTNAME 20); both are requested from the
library agent.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/gradedic` (174,512 bytes), stripped of .symtab.

- Built like cedict and newecdic: -O2 -fno-exceptions -fno-rtti -DQWS,
  g++ 4.1.2, GBK sources (ours: UTF-8 with `-fexec-charset=GBK`). The same
  NEEDED list and RPATH as newecdic.
- 15 objects in link order: main, lineedit, gradeentrywnd, gradeinputwnd,
  gradelistwnd, gradedetailwnd, gradedictinfo, gradeitembtn, then the moc
  objects (lineedit, list, entry, input, detail, dictinfo, itembtn).
- 207 exported T/W functions (202 of ours to compare, the other 5 are crt
  symbols) and 73 unexported ones found through .pdr: C2/D2 copies, the
  static initialisers and their `_GLOBAL__D_/_I_` wrappers, moc tr(), and
  members that nothing calls (below). All are labelled with ours.
- Members that nothing calls, kept in the binary without a dynamic symbol:
  GRADEInputWnd::resetInput(); GRADEItembtn's second constructor (text, id,
  two QPixmaps), setPixmapShown, pixmapShown, setNormalPixmap,
  setActivePixmap, setNormalPixmapPath, setActivePixmapPath, text();
  LineEdit's constructor. .text was 0x420 bytes short until they were added.
- Every object has a static initialiser: `gradefont.h` defines
  `static QString g_gradeFontFamily("noah")` (as newecdic's necfont.h).
- Two TranslateCanceler versions: gradedetailwnd.o has an older one
  (`dictcommon/translatecanceler_v1.h`, shared with standingdic, notes 27:
  no debug output, no key filter). gradedictinfo.o was
  built with the newer `dictcommon/translatecanceler.h`. The linker kept
  detail's weak eventFilter (detail.o comes first), but dictinfo's
  "TranslateCanceler" string stayed in .rodata, referenced by no code. Only
  this string shows the second header: with one header, .rodata is 16
  bytes short.
- Class sizes (operator new; every allocating function is identical):
  GRADEDetailWnd 264, GRADEListWnd 256, GRADEEntryWnd 236, GRADEInputWnd
  216, GRADEDictInfo 216, LineEdit 208, GRADEItembtn 160.

## Compared with newecdic

Verification: disassembly of both binaries. The gradedic column of the
family table is in notes 20.

- Same: the list window (fuzzy search with `GRADE_FuzzySearchIndex`, the
  same fuzzySearch{Backward,Foreward}{One,Page}/Scroll/doFuzzySearch set),
  the TTS code (`procTtsPressed`, `tts`, AutoScreen/TTSPlayer), the zoom
  cycle 12→16→24, the F5/F9/F10 keys, the About window (plus a stopTTS()
  wrapper and a background picture, no closeEvent), the detail `event`
  shape, and the procNotFound residual.
- Missing: the ExtMsg receiver, the property and SX windows, the attribute
  buttons, history writes from the app (`HR_*`), `DictQueryServer`,
  `AddWordToNewWord`.
- New: the level grid with its own button class, the NMMainfunWidget menu,
  the StudyWordList extension, and the `GRADE_*` level argument. The
  parser comes from `ParseFactory::Produce(20)` at each use and is never
  deleted.
- Imports: 356, as newecdic, but a different set (GRADE_*, CB*, StudyWordList,
  NMMainfunWidget, QLineEdit virtuals; no NEC_*, HR_*, NECEntryParser).

## Checks (2026-12-21)

- Strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1) over the 202 common
  exported functions: **199 identical**. The 73 unexported functions are
  all identical (tools/acmp.sh, strict, normalised addresses).
- `make check`: NEEDED, RPATH, imports and exports identical.
- Sections: every section has the vendor's size and address (.text 0x18c60,
  .rodata 0x1848, .data, .data.rel.ro, .got, .bss). .data is
  byte-identical. The file statics in .bss are at the vendor's addresses
  (s_cbIndex/s_autoSound needed the layout step, as in newecdic).
  .rodata differs in jump-table entries (code offsets) and in the position
  of two detail strings; .data.rel.ro, .got, .ctors, .dtors differ only in
  code addresses.
- Not identical (each commented in the source), all checked with emu.py:
  - `GRADEDetailWnd::event` (18 lines): the F5 block is placed elsewhere,
    as in newecdic. emu: event types 30 and 25, every key code
    0x1000..0x1040 plus 'A' and 'a', 8 seeds each: no difference.
  - `GRADEListWnd::procPrevWord` (18): the same blocks, a different tail
    merging. emu: 900 seeds (15/40/70 % zero words): one difference, seed
    96 (below).
  - `GRADEListWnd::procNotFound` (2): the fifth-argument stack store two
    instructions earlier, as in cedict and newecdic. emu: 300 seeds, one
    difference, seed 144 (below).
  - The two emu differences are an emulator artefact (traced with
    `tools/emutrace.py`): a random "float-like" initial word 0x40200000 is
    used as a pointer and falls into emu's synthetic-object range. Slot 2
    is still unallocated during the vendor pass but is `tr()` during ours
    (the name list is shared), so the two sides read different keys. The
    instructions up to that point are identical.

## Method

As notes 19 and 20: skeleton, then one object at a time with a strict
sweep after each; unified diffs to find the source shape; definition-order
search with the compiler as oracle; VM run vendor/ours/vendor. Header needs
went to the library agent (notes 21): the `GRADE_*` declarations and a
gradedic E_NM_DICTNAME. The tools named below (osearch, `bf.py`,
`bfstr.py`, `acmp.sh`, `emu.py`, `emutrace.py`) are working scripts of
this reconstruction and are not in the repository; the notes describe what
each one does.

### Layout

gcc 4.1's order (gcc/cgraphunit.c `cgraph_expand_all_functions`, ipa.c
`cgraph_postorder`): it walks the call graph nodes newest first, follows
each node's callers depth-first, and emits the reverse of that postorder.
A callee therefore comes before its callers, and a file without calls
between its functions comes out last-defined first (lineedit.cpp is written
in reverse address order). The static initialiser lands right after the
first emitted function. The vendor has it first in gradeentrywnd.o.
`tools/bf.py` compiled all 5040 orders of entry's 7 blocks: 189 put the
initialiser first, and one of those with all 26 strings in the vendor's
order (`tools/bfstr.py`) put entry at the vendor's addresses. This settles
the "static initialiser placed earlier" residue that notes 20 left open for
small objects.

Larger objects use osearch (hill climbing over the definition order).
`osearch2.py` adds a .rodata target: string order follows the definition
order in the source, not the .text order. Each string counts for the
first object in link order that contains it, since that is the copy the
linker's string merge keeps. The score is the LCS of the object's strings
against the vendor's .rodata order. Result, the class's own functions in
the vendor's order (strings in the vendor's order):

| object | functions | strings |
|---|---|---|
| main | 6 / 6 | 15 / 15 |
| lineedit | exact | — |
| gradeentrywnd | exact (incl. static initialiser) | 26 / 26 |
| gradeinputwnd | 17 / 17 | 27 / 27 |
| gradeitembtn | 23 / 23 | — |
| gradelistwnd | 41 / 45 | 30 / 30 |
| gradedetailwnd | 54 / 55 | 66 / 68 |
| gradedictinfo | 32 / 35 | 11 / 11 |

234 of the 256 uniquely named functions are at the vendor's exact address.
The rest are in list (C1/C2 swapped: the vendor has C2 before the static
initialiser and C1 after initWordList; the vendor emits doFuzzySearch after
fuzzySearch{Backward,Foreward}One and procNextWord before
procWordListClicked/inputChanged, ours the other way round), detail (ours
emits playTTS before isExtendExist..procButtonClicked, the vendor after)
and dictinfo (GetButtonImage and the thunks after it). No block order the
search tried reproduces them. The
reorders changed no code (sweep unchanged).

### -O2 source patterns learned here (each confirmed by fdiff)

Besides those of notes 19 and 20:

- `QString path = g_tGrade.opiePath + "/data/"; path += QString("FenJDict.bin");`
  gives main's frame (760 bytes) and the vendor's init test.
- The entry grid's row is `i >> 2` (no signed-division fix-up), the column
  `i % 4`.
- `static QString s = "";` and `static QString s("");` compile the same;
  osearch's splitter only recognises the first.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly unless marked (VM).

- GRADEEntryWnd: Left/Right do not update the row/column, so Up/Down after
  them start from the old position. In the VM, Right then Enter on the
  grid opened 雅思 (level 12) while 初中 was highlighted; ours does the same.
- GRADEInputWnd shows itself twice from its constructor; the settings dialog
  from the menu is never deleted.
- GRADEListWnd: the parser from ParseFactory::Produce is never deleted; in
  fuzzy mode procNextLine compares the row with the level's last entry
  instead of 7; fuzzySearchForewardOne's message prints m_index, not the
  match.
- GRADEDetailWnd: the tips of the read-after, repeat and TTS buttons are
  shifted by one ("TTS", "follow", "repeat"); event reads the key of a
  WindowDeactivate event as well; the zoom size is left unset for a font
  size other than 12/16/24 (also GRADEDictInfo).
- GRADEDictInfo: the TTS copy has no terminating NUL (strncpy), so TTS can
  read past the buffer.

## VM run (2026-12-21)

vm/virt, vendor rootfs on a fresh qcow2 overlay, the user disk behind an
overlay, virtio-net for the file transfer (md5 checked in the guest). One
session: vendor, ours, vendor again, each started from the shell after
deleting `/mnt/Settings/{dictSetup.conf,HistoryRecord.bin,WordBook.bin}`.

Clicks (raw-screenshot coordinates): 初中 on the grid, "ho" on the on-screen
keyboard, × (hide the keyboard), the second headword (hold), next, previous,
zoom, 学习, ? (the title bar's help window, from the library) and its ×, back
(to the list), Down, Down, Enter, back, back (to the grid), Right, Enter
(opens 雅思), ×, 生词库, back, 回顾, back, back, close (to the launcher).

Result: no crash (no segfault lines in dmesg, no core file). stdout is
byte-identical in all three runs (38 lines, same md5).
dictSetup.conf, HistoryRecord.bin and WordBook.bin have the same md5 after
each run. Screenshots: 21 of 27 frames pixel-identical. Frames 1-4 differ
by 19 pixels in a 1×19 column (the input line's blinking cursor), and
frames 25-26 (the launcher) by the clock. Both differ between the two
vendor runs in the same way.

Not exercised in the VM: the fuzzy search, a present extension dictionary
(学习 found none), TTS and speakword (no audio device), the About window
from the menu.

## Open

- The layout residues above (list C1/C2 and two callee placements, detail
  playTTS, dictinfo GetButtonImage, two detail string positions).
- The three code differences (detail event, procPrevWord, procNotFound),
  all behaviour-equivalent per emu.py.
- PROVISIONAL `GRADE_*` declarations and `GRADE_DICT` until libDictEngine's
  and the query client's headers carry them (requested).
