# 28 — ancientchi (古汉语词典, classical Chinese): reconstruction

The first app of the second dictionary family (Display / WordList /
DictInfo classes; newtech, oxforddict, modernchi, idiomdic, newstandard,
prodic and lmdd_dict follow). 简明古汉语字典 (修订本), 12074 entries.

- GCMainWindow, the start window: the input line and four picture
  buttons, 生词库 (word book), 回顾 (history), 词典设置 (settings), 词典介绍
  (about). Typing opens the word list.
- GCWordList: the input line on top, 8 headwords on the left with a scroll
  bar over all entries, the current entry on the right; title buttons
  生词库, 回顾, 设置.
- GCDisplay, the entry window: the headword ("Head", shortened with "..."
  when wider than the view) and the entry text ("Detail"); title buttons
  word book, zoom, previous, next; the footer 例证 (all attributes) and 学习
  (study the headword in the extension dictionary 诺亚词霸（汉） on the user
  disk, `CBInit`/`CBSearchWordIndexByEnter`). A 例 image in the text opens
  that one attribute.
- GCAttrDisplay: one attribute (an example quotation) or all of them, with
  zoom.
- GCDictInfo: the About window (selection, zoom, TTS).
- GCExtMsg: the receiver of the dictionary query service
  (`DICT_ANCIENTCHI`); with `-EXT` main only starts the receiver, and a
  query by entry index opens the entry window maximised.

Data: `/mnt/Data/GuChnDic.bin` through libDictEngine's `GC*` functions
(`GCInit`, `GCGetWordListByIndex`, `GCGetWordContentByIndex`,
`GCSearchWordIndexByEnter`, `GCGetAttrNum`, `GCGetAttrContent`). Entries
are formatted by `GCParser` (`ParseFactory::Produce(DICT_ANCIENTCHI)`, at
every use, never deleted). State written by the libraries:
`/mnt/Settings/dictSetup.conf`, `HistoryRecord.bin`, `WordBook.bin`.

Sources: `opie-vendor/noah-apps/ancientchi/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object. Library headers
through `noah-apps/dictcommon/dictinc.mk` (notes 21); the `GC*` API is in
libDictEngine's `dictengine.h`, `GCParser` in libdictDataParser's
`dictdataparser.h`. TranslateCanceler is the family's revision,
`dictcommon/translatecanceler_v2.h` (below).

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/ancientchi` (140,552 bytes), stripped of .symtab.

- Built like the first family: -O2 -fno-exceptions -fno-rtti -DQWS, g++
  4.1.2, GBK sources (ours: UTF-8 with `-fexec-charset=GBK`). 21 NEEDED
  libraries in their own order (libDictQueryServer and libStudyEngine
  added, no libreadafter or librecorder); RPATH as the first family.
- 13 objects in link order: main, mainwindow, display, attrdisplay,
  wordlist, dictinfo, extmsg, then the moc objects (mainwindow, display,
  attrdisplay, dictinfo, wordlist, extmsg).
- 205 exported T/W functions (200 to compare, the other 5 are crt
  symbols), 304 imports, and 62 unexported functions found through .pdr
  (C2/D2 copies, the static initialisers and their `_GLOBAL__D_/_I_`
  wrappers, moc tr(), and `GCAttrDisplay::buttonTip`, which nothing calls;
  the name is ours). All are labelled with ours.
- Every object has a static initialiser: `gcglobal.h` defines the windows'
  font family as a static QString, so each object builds its own copy.
  display.o also builds `s_extendWord` (the headword looked up in the
  extension dictionary).
- Class sizes (operator new; every allocating function is identical):
  GCDisplay 292, GCWordList 240, GCDictInfo 252, GCAttrDisplay 220,
  GCMainWindow 224 (on main's stack), GCExtMsg 40 (on main's stack).
- display.o, attrdisplay.o and dictinfo.o inline the family's
  TranslateCanceler revision: the "TranslateCanceler" debug message of the
  newest first-family revision, without its Left/Right key filter. The
  weak eventFilter (336 bytes) is identical in ancientchi, newtech,
  oxforddict, idiomdic and lmdd_dict (strict compare, normalised
  addresses); modernchi's differs only in its debug string. It is shared as
  `dictcommon/translatecanceler_v2.h`.

## Compared with the first family

Verification: disassembly of the binaries. The family table is in notes 20.

- Same: the title-button handlers are switches, the selection popup
  (capture word, sentences, translate, 搜词 (souci), TTS), the query-service
  launch, the settings dialog from libDictSetup.
- Different: no fuzzy search; the entry has attributes (例证) in their own
  window; the zoom of the entry window toggles 16↔24 (any other size gives
  16), the attribute window's 24→16, else 24, the About window cycles
  16→24→12→16; the headword
  is cut down for the extension lookup by `delSomeWord` (it leaves out
  brackets, pinyin letters, punctuation and toned vowels); `delSomechar`
  (attribute window and list) turns the inline pinyin of a text (between
  `\b` marks) into 0xff-prefixed triples for the parser.

## Checks (2026-12-21)

- Strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1) over the 200 common
  exported functions: **199 identical**. The 62 unexported functions are
  all identical (tools/acmp.sh, strict, normalised addresses).
- Not identical: `GCDictInfo::GetButtonImage`, 2 lines: the vendor stores
  the path QString's pointer (`sw a0,64(sp)`) in the delay slot of the
  first `bnez v1`, ours one instruction earlier. Equivalence: emu.py
  (differential execution, the calls stubbed and compared) with the button
  0, ExtraA and ExtraB, the state varied, `m_fontSize` random and pinned to
  24 (both picture arms), 900 seeds: 0 mismatching, same calls with the
  same arguments.
- `make check`: NEEDED, RPATH, imports and exports identical.
- Sections: every loaded section has the vendor's address and size (.text
  0x12fb0 at 0x4093f0, .rodata 0x11d8, .data.rel.ro 0xc98, .got 0x894,
  .bss 0x5e0). Byte-identical: .data, .eh_frame, .hash, .dynamic,
  .MIPS.stubs, .init, .fini. The file statics in .bss are at the vendor's
  addresses (`s_attrBuf` 0x45f7d4, `s_extendWord`, `s_extendIndex`,
  `s_entryHead`, the font-family copies). The weak vtables (TranslateCanceler,
  QPaintEvent, QCString, QArray<char>) are in the vendor's order. The other
  differences come from the layout residues below: code addresses in
  .ctors/.dtors/.got/.data.rel.ro, and .rodata (string order and
  gp-relative jump-table entries). Ours is not stripped (.symtab, and
  .debug_* from the crt objects).

## Method

As notes 26/27, written fresh from the decompiled vendor code: skeleton,
then one object at a time with a strict sweep after each; unified diffs and
small source-shape searches (the compiler as oracle) for the last
differences; the definition-order search for the layout; VM run
vendor/ours/vendor. Header needs went to the library agent (notes 21). The
tools named below are working scripts of this reconstruction and are not
in the repository.

Source shapes this binary needed (each confirmed by the sweep):

- resizeView: a switch with grouped cases (16 and 12 together); the entry
  window's procZoom: a three-way if (16→24, 24→16, else 16);
  procButtonClicked: a switch.
- GCDisplay::event: separate Left and Right cases plus the Prior/F9 and
  Next/F10 groups; `QKeyEvent *ev = new QKeyEvent(...);
  postEvent(m_pView, ev)` in the attribute and About windows.
- markEllipsis: `for (int x = -w; x < -320; x += 320) lines++;`.
- The entry record's start as a packed `struct GCEntryHead { char
  headword[51]; unsigned char attrFlag; long attrAddr; }`.
- delSomechar (attribute window and list): `int i = 0, j = 0` first, the null check,
  then `char src[N] = {0}`; the first GBK pair copied with
  `dst[j++] = 0xff; dst[j++] = src[++i]; dst[j++] = src[++i]; i++;`, then
  the loop.
- delSomeWord: `memcpy(src, s, strlen(s))`, `for (i = 0; (c = src[i]) != 0;
  i++)`, the two-byte candidate in `tmp` (`memset(tmp, 0, 3); memcpy(tmp,
  src + i, 2)`), the lookups declared inside the loop.
- displayWordList: `int n`, `for (unsigned short i = 0; i != n; i++)` and
  `list + (unsigned int)i * 51`.
- GCAttrDisplay::display: `unsigned short num; int ok = GCGetAttrNum(...)`;
  `if (ok == 0 || num < index) return;` then one branch per case, each
  with its own QString and setText.
- The word list's Enter tests `!m_bNotFound` first, the navigation
  functions `if (m_bNotFound)` first; prevPage tests `m_index >= 8` first.
- `GCGetAttrNum(long, unsigned short *)`: the vendor passes an unsigned
  short (the library reads one byte into it); declared so in
  `dictengine.h`.

### Layout

osearch (hill climbing over the definition order, the compiler as oracle),
then searches scored by exact order (`exactmove.py`, `exactpair.py`,
`exactclimb.py`):

| object | emitted in the vendor's order |
|---|---|
| main, mainwindow, attrdisplay, extmsg | all, incl. the static initialiser |
| dictinfo | all |
| display | all but one constructor copy (emitted early; the vendor emits C1/C2 last) |
| wordlist | all but GetButtonImage and the static initialiser (both a few places early) |

171 of the 205 exported and 57 of the 62 unexported functions are at the
vendor's exact address: display's early constructor copy shifts the 12
class functions after it, its thunks and the weak inline copies at the end
of display.o; in wordlist the five functions between the vendor's and our
place of GetButtonImage and the initialiser move.

Two findings about the order:

- An inline helper changes it. dictinfo.cpp first had a member `inline
  void stopTTS()` for the six-fold `if (m_pAutoScreen)
  m_pAutoScreen->stopTimer(); TTS_PlayStop();`. With it, no definition
  order gave the vendor's emission order (event() and ButtonClicked stayed
  swapped). Written out at each place, the search found the vendor's order.
  So the vendor had no such inline helper (a macro is not visible to the
  compiler and would be equivalent).
- The instruction schedule of GetButtonImage depends on where the function
  stands in its file. The `sw` of the path pointer before or in the delay
  slot of the first branch changed with the position of the block alone
  (`schedpos.py`: positions 5..10 of 16 in attrdisplay.cpp give one
  schedule, the others the other), probably through gcc's insn UIDs. For
  GCAttrDisplay and GCWordList a position gives both the vendor's schedule
  and the vendor's emission order. For GCDictInfo no single move does
  (the only position with the vendor's schedule costs one place in the
  order), so that 2-line residue is left.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly unless marked (VM).

- GCMainWindow: the settings dialog is never deleted; an object member is
  deleted by the destructor but never set.
- GCDisplay: the attribute window opened from a 例 image or 例证 is never
  deleted; display() copies the start of the entry into a static buffer
  that nothing reads; a QString member is never used; the parser is never
  deleted; procZoom has two branches that both give 16.
- GCAttrDisplay: the bold tag is closed with `"<\b>"` (a backspace, not
  `</b>`); the parser is never deleted; the selected text is not kept
  (m_selText is cleared before use); buttonTip() is never called.
- GCWordList: the settings dialog is never deleted; two bool members are
  set and never read; an object member is deleted but never set.
- GCExtMsg: the entry window it opens is never deleted.
- `g_GC_EnterMethod` (1 with `-EXT`) is never read.

## VM run (2026-12-21)

vm/virt, vendor rootfs on a fresh qcow2 overlay, the user disk behind an
overlay, virtio-net for the file transfer (md5 checked in the guest). One
session: vendor, ours, vendor again for each click sequence, each run
started from the shell after deleting `/mnt/Settings/{dictSetup.conf,
HistoryRecord.bin,WordBook.bin}` and restoring the boot-time settings.

Sequence a: "gu" on the pinyin keyboard, the first candidate (the word
list opens), hide the keyboard, a headword twice (entry window), next,
previous, zoom, a 例 image (attribute window) and back, 例证 (all
attributes) and back, 学习, back to the list, the list's 回顾 (history
window), ? (help), close the help, the history and the list, close the
app.

Sequence c: hide the keyboard, 回顾 (message "没有回顾的单词!") and dismiss
it, 词典介绍 (About) with zoom and back, 词典设置 (settings dialog) and 确定,
生词库 (the word-book chooser) and back.

Results: no crash in any run (no segfault lines in dmesg, no core file).
The files written and their md5 are the same in all three runs of each
sequence (a: dictSetup.conf, HistoryRecord.bin; c: dictSetup.conf,
HistoryRecord.bin, WordBook.bin). Sequence c: stdout identical (empty) and
all 14 screenshots pixel-identical in the three runs. Sequence a: the 22
screenshots identical except the input line's blinking cursor (19 pixels)
and the launcher's clock, in the vendor runs too; stdout the same lines in
all three runs except the number of `iLaunchTimes++ < MAX_LAUNCH_TIMES`
lines from libDictQueryClient while it starts the 诺亚词霸 study app for 学习
(2, 4 and 5: timing, it differs between the two vendor runs as well).
(A first sequence b ended early: a tap meant for the next button closed
the app while the history message was still up; its frames before that
were identical too.)

Not exercised in the VM: key handling, TTS (no audio device), the
extension dictionary's study list (诺亚词霸（汉） is not on the user disk),
the query service (`-EXT`).

## Open

- `GCDictInfo::GetButtonImage` (2 lines, emu.py-equivalent).
- The layout residues above (display's constructor copy, wordlist's
  GetButtonImage and static initialiser, the .rodata string order).
