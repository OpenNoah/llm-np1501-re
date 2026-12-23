# 38 — abbrevdic (缩略语, the dictionary of abbreviations): reconstruction

The second app of the family with the window controller. It started as a copy
of eedic (note 37), over another engine and without recorded pronunciations.
The windows, the way between them and the framework are described there; this
note has the differences only. The dictionary is `Data/breviary.bin`, 7491
entries, read by libDictEngine's `ABBREV_*` functions (note 21).

Sources: `opie-vendor/noah-apps/abbrevdic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `dictcommon/wndframe/`: the framework (abstractwnd, baseparameter,
  wndcontroller, wndfactory, wndglobal.h) and two class headers
  (initthreads.h, eedictextmsg.h), used by eedic and abbrevdic. The code of
  these objects is the same in both vendor binaries; only the size of the
  entry window in wndfactory differs, and that comes from the app's own header.
- The windows, main.cpp, initthreads.cpp and eedictextmsg.cpp are copies in
  each app, because the vendor's texts differ.
- `noah-libs/libDictEngine/abbrevengine.h`: the `ABBREV_*` declarations.
- `dictcommon/translatecanceler_v2.h`; eedic has the revision before it.

## Differences from eedic

- **Entry record:** 0x900 bytes; no field with the name of a sound.
- **NM_WND_EE_Detail:** no 学习 button in the footer, no study list, no
  pronunciation thread, no timer. 2652 bytes, its private struct 132.
- **Search:** the first word of the list is selected when it starts with the
  input. Both are first rewritten by AbbPreprocHeadword(), which drops
  characters such as `-`, `.` and `/`. The list shows ParseHeadword()'s text (with
  subscripts: G₁) instead of the raw headword.
- **Enter on a word that is not listed** closes the input method before it
  asks whether to search 搜词.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/abbrevdic` (171,064 bytes), stripped of .symtab.
Same build, NEEDED list, RPATH and 19 objects in the same order as eedic; 333
imports. The program's caption is `tr("English dictionary")`; the translation
file abbrevdic.qm makes 缩略语 of it.

## Checks (2026-12-23)

- **Exported functions:** strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1):
  **310 of 311 identical**.
- **Unexported functions:** **104 of 104 identical** (unexp.py).
- **References:** 2083 in the identical functions, no mismatch (datarefs.py).
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** every allocated section has the vendor's size except .text (32
  bytes more).
- **eedic** after the move to wndframe and the library headers: the same file,
  byte for byte. The other apps' objects do not change either (hdrcheck.sh).

### The residue

`NM_WND_FollowList::InitActivateData`, 19 lines, the same diff as in eedic: gcc
puts the search behind the return, in the vendor's code it follows in line.
The calls, tests and stores are the same (read). See note 37 for what was tried.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly, and the VM where noted.

- **The pronunciation buttons never work.** 跟读, 复读 and 真人发音 are always
  shown disabled (VM), since nothing sets the flag behind them, and ButtonClicked
  has no case for them. follow(), repeat(), speakword() and autoSound() are
  still there and never run; the word they would play is never set.
- **The entry window opens `EngEng.bin`,** eedic's file, with
  ABBREV_EngineInit(). It has no effect: the word list or the message receiver has
  opened breviary.bin before, and an open engine ignores the call.
- **showFollowWords prints the second word of the list in hex** on stdout, a
  debug line at every scroll.
- **Fixed buffers:** the search copies the input line into 128 bytes with
  strcpy, without a length check.
- **ListNextItem** compares with the constant 7491 instead of asking the engine.
- **Left over from eedic:** a static string for the extension dictionary's word,
  an empty function (our name: checkSound), StrToLower(), members.
- The items of note 37 on the settings dialog, procFontSizeChanged, the PageUp
  key and the typing errors hold here too.

## VM run (2026-12-23)

Vendor binary, ours and the vendor binary again in the np1501 VM, with the
same clicks and settings.
- First sequence, 15 frames: start, typing, scrolling, entry, next, zoom, back
  to the start window, close. Ours equals both vendor runs except for the
  text cursor and, after the app was closed, the desktop's clock. Same output
  (12 lines), same settings and history files in all three.
- Second sequence, 5 frames: the About window and back. Equal except for the
  text cursor; same settings file.
- Not exercised: zoom in the About window, pattern search, sound (TTS), the selection popup, the word book,
  a headword with `-` or `.`, the query service (-EXT).

## Open

- The residue above.
- The order of the functions within the objects: 30 of 315 common symbols are at
  the vendor's address. No effect on the code.
