# 37 — eedic (英英词典, the English-English dictionary): reconstruction

The first app of a third dictionary family. The windows are not main windows
of their own but subclasses of one base, AbstractWnd, and one object,
WndController, creates them, switches between them and knows the way back.
abbrevdic (缩略语) has the same framework over another engine. The
dictionary is `Data/EngEng.bin`, read by libDictEngine's `EE_*` functions
(notes 21).

- NM_WND_MainEntry, the start window: the input line and four picture buttons
  (生词库, 回顾, 词典设置, 词典介绍). Typing opens the word list, which takes
  over the text and the input method.
- NM_WND_FollowList, the word list: eight headwords, a scroll bar over all
  entries, a preview of the selected entry; title buttons 生词库, 回顾, 设置.
  A `*` or `?` in the input shows the matches of the pattern. Enter on a word
  that is not listed asks whether to search 搜词.
- NM_WND_EE_Detail, the entry window: title buttons next, previous, zoom, save
  to the word book, 跟读, 复读, TTS, 真人发音; the footer button 学习 opens
  the 诺亚词霸 study list; the selection popup.
- NM_WND_Version: the About window (zoom, TTS, selection popup).
- EEDictExtMsg: the receiver of the dictionary query service. With `-EXT` the
  program waits for a message without a window.

Sources: `opie-vendor/noah-apps/eedic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `wndglobal.h`, `baseparameter.*`, `abstractwnd.*`, `wndcontroller.*`,
  `wndfactory.*`, `initthreads.*`: the framework. Only wndfactory.cpp knows
  the window classes.
- `eeengine.h` (the `EE_*` declarations) and `nmfollowlist.h` (the library's
  header plus one accessor) are provisional; both are requested for noah-libs.
- `dictcommon/translatecanceler_v1.h`, as the first family.

## The framework

- **T_WndFlag** names a window: 0 word list, 1 entry, 2 start window, 3 About,
  4 none. (The type name is the vendor's, from the mangled names; the value
  names are ours.)
- **BaseParameter** (28 bytes) is what one window hands to the next: the entry
  index, "opened by a query message", "coming back". The other fields are
  copied but not used.
- **WndController::SetActiveWndAndBackupSelf** saves the active window's
  parameter in that window, puts the window on a stack and activates the next
  one. **ReturnWnd** goes back; Activate() then finds the saved parameter.
- A window's life has four steps: InitConstructData, InitActivateData,
  FreeActivateData, FreeConstructData.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/eedic` (174,288 bytes), stripped of .symtab.

- **Build:** -O2 -fno-exceptions -fno-rtti -DQWS, g++ 4.1.2, GBK sources.
- **NEEDED:** 24, its own order (list in the Makefile); libSysThread is new.
  RPATH `/home/1500/source/np1500_sdk/qt-2.3.10/lib`. 339 imports.
- **Objects**, 19 in link order: main, abstractwnd, baseparameter, followlist,
  mainentry, ee_detail, version, wndcontroller, wndfactory, initthreads,
  eedictextmsg, then the moc objects of abstractwnd, followlist, mainentry,
  ee_detail, version, wndcontroller, initthreads and eedictextmsg.
- **Functions:** 319 exported ones to compare and 100 unexported ones.
- **Class sizes** (operator new):

  | class | bytes |
  |---|---|
  | NM_WND_EE_Detail | 2664, and 180 for its private struct |
  | NM_WND_MainEntry | 228 |
  | NM_WND_Version | 228 |
  | NM_WND_FollowList | 216, and 72 for its private struct |
  | WndController | 48 |
  | the four init threads | 44 each |

- **Static font family:** `static QString("noah")` in every object that sees
  wndglobal.h, not in baseparameter and two of the mocs.
- **`TTS_Init failed.%s:%d`** carries the vendor's `__LINE__`, 127, written as
  a constant.

## Checks (2026-12-23)

- **Exported functions:** strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1):
  **318 of 319 identical**.
- **Unexported functions:** **100 of 100 identical** (unexp.py).
- **References:** in the identical functions every address formed from a GOT
  page points to the same string, table or variable (datarefs.py: 2120
  references, no mismatch).
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** every allocated section has the vendor's size except .text (16
  bytes more, from the residue).
- **hdrcheck.sh:** identical.

### The residue

`NM_WND_FollowList::InitActivateData`, 19 lines. Same calls, tests and stores.
After the test of `m_bRestored` gcc puts the search behind the function's
return, in the vendor's code it follows in line, and the vendor's code loads
the private struct before the branch. About 100 forms of the
statement, extra headers and the max-aliased-vops limit did not change this. A
`switch` over the bool comes to 6 lines (two registers swapped); that is not
plausible source, so the plain `if` stays.

### What the others needed

- **The order of the branches:** nextWord, prevWord, closeEvent, ListNextItem
  and ListPrevItem became identical by writing the condition the other way
  round, or as one if/else chain in place of early returns. In nextWord and
  prevWord the difference had been two registers and one store, nothing that
  looked like a branch.
- **The place of a nested `if`:** in NM_WND_FollowList::event `if (a && b)`
  and `if (a) if (b)` give the same instructions but other block frequencies,
  and so another order of the cold blocks.
- **Unused functions:** three of the unexported functions are global
  functions nobody calls (a second BaseParameter constructor, twice, and a
  variant of SetActiveWndAndBackupSelf). An executable does not export them,
  so only the comparison of the unexported functions shows that they are
  missing.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly.

- **NM_WND_FollowList::ListNextItem** compares with the constant 9883, the
  number of entries in EngEng.bin, and does not ask EE_GetWordCount().
- **Uninitialised members:** `canSpeak` in the entry window is not set before
  the pronunciation thread ends. checkSound() waits for that thread, so the
  first entry is not affected.
- **checkSound** waits in a usleep loop: the entry window does not react until
  libspeakword is ready.
- **The settings dialog** is allocated at every click and never deleted.
- **NM_WND_EE_Detail::repeat** reads the headword and does not use it.
- **procFontSizeChanged** (entry and About) saves an unset value for a size
  other than 12, 16 and 24. This does not happen.
- **PageUp** from the input line leaves the input method open, PageDown closes
  it.
- **Typing errors:** the tip "Click to open wordbood.", the file name
  `tts_clk_gry.png`, several function names.
- **Not used:** UIBuildingThread and EngineInitThread, the message slot with
  a word, several members.

## VM run (2026-12-23)

Vendor binary, ours and the vendor binary again in the np1501 VM, with the
same clicks and settings.
- First sequence, 15 frames: start, typing, scrolling, entry, next, zoom, back
  to the start window, close. Ours equals the first vendor run except for the
  blinking text cursor and the desktop's clock; same output, same settings and
  history files. The second vendor run missed a click and went another way, so
  it does not count.
- Second sequence, 10 frames: About, an entry, the 学习 study list, back. Ours
  equals both vendor runs except for the text cursor.
- Not exercised: pattern search, sound (TTS, 跟读, 复读, 真人发音), the selection
  popup, the word book, the query service (-EXT).

## Open

- The residue above.
- The order of the functions within the objects: 19 of the 323 common exported
  symbols are at the vendor's address. No effect on the code.
- `eeengine.h` and the scroll bar accessor move to noah-libs when the
  library's side is done.
