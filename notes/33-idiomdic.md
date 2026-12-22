# 33 — idiomdic (成语大辞典, the idiom dictionary): reconstruction

The sixth app of the second dictionary family (notes 28 to 32; the family
table is in notes 20). It is closest to modernchi (notes 32).
Data: `$OPIEDIR/data/idiom.bin` (in the firmware at `/mnt/Data/idiom.bin`).

- IdiomMainWindow, the start window: the input line and four picture
  buttons (生词库, 回顾, 词典设置, 词典介绍). The first character typed, or
  Enter, opens the word list (made once).
- IdiomWordList, the word list:
  - 8 headwords on the left, with a scroll bar over all entries, and the
    current entry's text on the right (a QLabel);
  - title buttons 生词库, 回顾, 设置;
  - Enter on an input that is not found asks whether to search all
    dictionaries.
- IdiomDisplay, the entry window:
  - title buttons next, previous, zoom, 保存 (word book), TTS;
  - a footer 提示, 出处, 同反义辨析, 典故: each is enabled when the headword's
    record in the user disk's 诺亚词霸（汉） dictionary has that attribute;
  - 另见 (and the inline 见 image) shows the referred entry in the same
    window. Closing then goes back to the entry it was opened from;
  - the selection popup (capture word, TTS, translate, 搜词, 搜句).
- IdiomDisplayText: the attribute window, one attribute's text with zoom,
  TTS and a selection popup.
- CopyrightIntroduction: the About window (zoom, TTS, selection popup).
- MyButton: the footer's picture buttons (normal, pressed, disabled).
- IDIOMEXTMSG: the receiver of the dictionary query service (`DICT_IDIOM`).
  With `-EXT`, main starts only the receiver.

Data access:
- libDictEngine's `Idiom*` functions, with the 0x620-byte packed entry
  record, and its `CB*` functions for the extension dictionary (a
  0x83c8-byte record with four attribute flags and addresses).
- libdictDataParser's `IDIOMParser`, and the static
  `ParserBase::ParseInlineColorPinyin` for the attribute text.

Sources: `opie-vendor/noah-apps/idiomdic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `idiomglobal.h`: the shared globals and the static font family string.
- `translatecanceler_v2.h` comes from `noah-apps/dictcommon/`.
- The library declarations are in the library headers (since 2026-12-22;
  before that in two provisional local headers, now deleted):
  - libDictEngine/idiomengine.h: the `Idiom*` functions, the missing `CB*`
    functions and both records (argument widths and return values read in
    the library's code);
  - libdictDataParser/idmparser.h: `IDIOMParser`. It also defines
    `DICTDATAPARSER_COLORPINYIN`, which makes dictdataparser.h declare
    `ParserBase::ParseInlineColorPinyin`.
  The declaration is conditional because it changes gcc's code where it is
  not needed: copyright.cpp's `GetButtonImage` (identical without it, 6
  lines off with it), ancientchi, lmdd_dict and newecdic (notes 21).
  With the library headers the binary is unchanged (md5 cf743aba…).

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/idiomdic` (187,064 bytes), stripped of .symtab.

- **Build:** like the rest of the family: -O2 -fno-exceptions -fno-rtti
  -DQWS, g++ 4.1.2, GBK sources.
- **NEEDED:** 23 libraries in its own order: libqpe, libpcre, libDictEngine,
  libDictQueryServer, libDictQueryClient, libdictDataParser, libDictSetup,
  libNMCommonWidget, libNMGui, libCaptureWord, libTTS, libspeakword,
  libreadafter, librecorder, libmadplayer, libpthread, libSysThread,
  libfreetype, libqte, libstdc++, libm, libgcc_s, libc. It has no libnmui
  or libStudyEngine. There are 337 imports.
- **Objects**, 14 in link order: main, mainwindow, wordlist, display,
  extmsg, copyright, displaytext, mybutton, then the moc objects of
  mainwindow, wordlist, display, copyright, extmsg, displaytext.
- **Functions:**
  - 231 exported T/W functions: 226 to compare, the other 5 are crt symbols;
  - 64 unexported functions, found through .pdr. Two of them are
    IdiomDisplay members that nothing calls (names ours: `delBraces`,
    `loadBtnPic`).
- **Class sizes** (operator new, or the member layout):

  | class | bytes |
  |---|---|
  | IdiomDisplay | 340 |
  | IdiomWordList | 264 |
  | CopyrightIntroduction | 248 |
  | IdiomDisplayText | 248 |
  | IdiomMainWindow | 228 (on main's stack) |
  | MyButton | 184 |
  | IDIOMEXTMSG | 40 |

- **Globals:** `g_CHS_bQueryFlag` and `currentMethod` (exported, .bss), and
  a `static QString` font family ("noah"). Every object has its copy of the
  string except the mocs of copyright and displaytext, so those two headers
  do not include `idiomglobal.h`.

## Checks (2026-12-22)

- **Exported functions:** strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1)
  over the 226 common exported functions gives **222 identical**.
- **Unexported functions:** all **64** match (tools/acmp.sh).
- **Not identical**, each commented in the source. "emu.py" is differential
  emulation with the calls stubbed and compared, here with its synthetic
  symbols at 0x50000000 (see the correction in notes 32).
  - `IdiomWordList::procSliderMoved` (8 lines; 81 instructions, the vendor
    87): the vendor repeats the setCurrentItem call in the clamping branch,
    as in modernchi. emu.py: 300 seeds, 0 mismatching, coverage 100 %.
  - `IdiomWordList::nextWord` (22 lines; 121 instructions, the vendor 119):
    register allocation and one gp reload, as in modernchi. emu.py: 300
    seeds, and 100 for each of six m_row / m_bInInput / m_bFound
    combinations that reach every branch, 0 mismatching.
  - `IdiomWordList::event` (135 lines; 323 instructions, the vendor 324):
    `this` and `e` are in each other's saved registers, and the vendor
    copies m_pDisplay before the call in the Enter case. emu.py: 40 seeds
    for each of the 8 handled keys, another key, WindowActivate,
    WindowDeactivate and another event type, 0 mismatching.
  - `IdiomDisplay::soundTTS` (285 lines; 1524 instructions, the vendor
    1523): register allocation and block order around the "~" replacement,
    as in modernchi. emu.py: 100 seeds for each mode, 0 mismatching,
    coverage 63 % and 73 %.
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** every loaded section has the vendor's address and size.
  - .data is identical, and so are .interp, .hash, .init, .fini, .eh_frame,
    .jcr and .rld_map;
  - the exported .bss variables and the entry window's two file statics are
    at the vendor's addresses.
- **hdrcheck.sh:** idiomdic and modernchi identical.

### Layout

201 of the 341 .pdr entries are at the vendor's address. Functions in the
vendor's relative order (longest common subsequence, from the order search):
mainwindow 16 of 17, wordlist 58 of 77, display 53 of 70, extmsg 6 of 6,
copyright 33 of 36, displaytext 30 of 31.

## Findings

- **Position in the file changes the code.** With the same source text,
  moving one function's definition within its file changed gcc 4.1's output:
  - `CopyrightIntroduction::GetButtonImage` and
    `IdiomDisplay::GetButtonImage` differed by 6 lines at most positions and
    became identical at others;
  - `IdiomDisplay::event` had s4 and s5 swapped (34 lines) and became
    identical with the final order of display.cpp.

  ancientchi's GetButtonImage (notes 28) showed the same. The same search
  did not fix the four residues above.
- **.bss order of file statics** follows the source order of the functions
  that use them (as in newtech): the final order of display.cpp also put
  the extension index and the traced word at the vendor's addresses, which
  made `LoadImage` identical.
- **Packed records:** the vendor reads the int fields of both engine records
  with unaligned loads (lwl/lwr), so the structures are packed.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly.

- **Strings:** "Cature Word"; "<\font>" (a form feed) in the TTS clean-up;
  the pattern "0x0a" (the text, not a newline) for the Enter key's search;
  `puts("X iaohf*************Query!")` with `-EXT`.
- **No effect:**
  - the Enter key's trace prints a static array that is never written;
  - `setInputMethods` ignores its argument and uses the shared
    `currentMethod`;
  - the attribute window builds an image directory string it never uses.
- **Memory:** `parseString` clears 4 bytes of its 0x5000-byte buffer.
- **Copyright window:**
  - it makes an XHSYParser (modernchi's), only for `StripHeadword`;
  - it does not stop the reading when it is deactivated. The other windows
    do.
- **Word list:** Enter connects the entry window's `pressCloseButton` again
  each time, so `captureFocus` runs once per connection.

## VM run (2026-12-22)

Vendor, ours, vendor (ours md5 cf743aba…, stripped for the run) with the
same taps, 3 s apart, each run started after restoring the settings files.
The data is the firmware's idiom.bin, plus the user disk's 诺亚词霸（汉）.bin
under its GBK path (without it the four attribute buttons are disabled).

- **Sequence a** (30 frames):
  - "hao", 好 (the list), the first row (entry 好吃懒做);
  - 提示: zoom, a drag selection with its popup, close it, back; 出处, back;
    同反义辨析, back;
  - zoom ×3, a tap selection (the capture window), close it;
  - next ×4 to 好善乐施, its inline 见 image (乐善好施), back (好善乐施
    again), 另见, back, previous, back to the list.
- **Sequence c** (23 frames, the first 19 of them effective):
  - "da", 大, the scroll bar's down arrow ×2 and its page area, a row
    (entry 大处落墨), zoom, back;
  - 回顾 (the history program), close it, close the list;
  - 词典介绍 (the copyright window), zoom, a tap selection (the capture
    window, which then stayed open for the last frames).
- **Sequence d** (9 frames): 词典介绍, a drag selection with its popup, close
  it, zoom ×2, back, Escape (the launcher).

Results:
- Every frame of ours is pixel-identical to a vendor run except the blinking
  cursor and the launcher's clock. In one frame of sequence c the second
  vendor run caught 回顾 halfway through painting; the first vendor run and
  ours are equal there.
- The runs of each sequence wrote the same dictSetup.conf and
  HistoryRecord.bin (same md5). No core file. stdout was empty: it is
  buffered and the process was killed.
- Not exercised in the VM: TTS (no sound device), 典故 (no entry with it
  found among those tried), the not-found question, the word book, the
  settings dialog, the keys and `-EXT`.

## Open

- The four residues above.
- The function order of wordlist and display.
