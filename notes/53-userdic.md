# 53 — userdic (自建词典, the user's own words): reconstruction

The user's dictionary: a word list with an input line, a window for an entry, a
window to add or change one. The data is `$OPIEDIR/Settings/userdict.bin`, read
and written by libDictEngine's `Usr_*` functions (the file format is described
in `usr.c`).

Sources: `opie-vendor/noah-apps/userdic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `udmainwindow`: the word list, a relative of ancientchi's
- `uddisplay`: the entry window, a relative of prodic's
- `udadd`: add or change a word
- `udglobal.h`: the table of phonetic characters each window has a copy of
- `noah-libs/libDictEngine/usrengine.h`: the `Usr_*` declarations (new)
- `noah-libs/libNMPhoneticEdit/`: the phonetics input line and its keyboard, see
  "libNMPhoneticEdit" below

**Phonetics** are stored as one byte per character, 33 to 78, and shown with
characters of the firmware's font in a user-defined part of GBK (0xA64E to
0xA684, one of them 0xA643).

## Checks (2026-12-23)

- **All functions identical:** 118 of 118 exported and 21 of 21 unexported
  (strict comparison, sw.py). 1105 data references, no mismatch (datarefs.py).
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** the vendor's addresses and sizes, .rodata byte-identical. In .text
  16 compiler-made copies (destructors, thunks) are in another order; no
  effect on behaviour.
- g++ 14 accepts the sources (syntax check only).

### What made functions identical

- **An `#include <qdir.h>`** in `udadd.cpp`: without it two registers are swapped
  in `UDAdd::proSave`. Which header it takes depends on the others: it was
  `<unistd.h>` until `nmphoneticedit.h` got its real members. With this compiler a
  small register swap can come from the headers and not from the code.
- **`unsigned char` instead of `bool`** for two members: a store to it may alias, so
  it stays before the next load.
- **Strings show the order of the definitions:** gcc puts them into .rodata in
  source order.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly, and the VM where noted.

- **Renaming a word to one that exists loses the entry** (VM):
  `Usr_ModifyWord` deletes the old entry and only then finds that the new one
  can't be added. The app reports a duplicate but updates neither its list nor
  its word count, so the list is one off from there on: deleting the
  "banana" shown removed "cherry".
- **A refused word closes the window:** if it exists or the dictionary is full, the
  input is lost after the message (VM for the duplicate).
- **One byte too many:** an explanation of 128 Chinese characters, the most the field
  takes, is 256 bytes plus the NUL in 256 bytes of room, here and in the engine.
- **Text goes into rich text as it is:** "<" in an entry starts a tag, and line ends in
  the explanation are lost.
- **The words' height for a text cut to three lines** uses swapped indices (as in
  prodic).
- **The engine's own faults** are described in `usr.c`; the app meets two of them:
  each word found while typing leaves the file open, and a stored word with
  capitals can be added again.
- Two functions of the main window and an empty one of the entry window are
  never called; their names are not in the binary.

## VM run (2026-12-23)

np1501 VM with a prepared dictionary of 14 words, order vendor, ours, vendor, ours;
same input, fresh settings and dictionary each time.
- Four runs per binary: browsing, the entry window with its three font sizes and
  the search while typing; adding a word (with phonetics) and a duplicate;
  renaming to an existing word, deleting, cancelling; starting without a
  dictionary.
- **The dictionary files written are identical** in all four pairs, and so are the
  output and the exit codes.
- 148 pairs of frames: 116 equal. The other 32: the blinking text cursor (27), the
  desktop's clock (4), an input panel still opening (1; equal in the other
  round).
- Not exercised: a full dictionary (1000 words), the overlong explanation.

# libNMPhoneticEdit.so (the phonetics input line and keyboard)

Only userdic uses it. Sources: `opie-vendor/noah-libs/libNMPhoneticEdit/`
(`make`, `make check`, `make sweep`, `make fd F=<mangled>`), one source file and
one header with two classes.
- `NMPhoneticInput`: a `QLineEdit` that takes the keyboard's keys
- `NMPhoneDsp`: the keyboard, a picture with 4 rows of 12 keys

## Checks (2026-12-23)

- **All 45 exported functions identical** (strict comparison); definition and link order
  as the vendor's.
- **Every loaded section is byte-identical** but for one number: the size .dynsym records
  for the imported `QLineEdit::setText` (1196, ours 1184), which comes from the
  libqte it was linked with. This covers the unexported functions,
  the strings and all data. The stripped file has the vendor's size and
  differs in 2 bytes: that number and one in the header of an empty section.
- **`make check`:** NEEDED, SONAME (none), RPATH, exports and imports identical.
- **userdic** is the same binary with the new header, linked with either library.
- Compiles for a 64-bit host (g++, syntax check only). The classes have their real
  members, no padding, so nothing depends on the pointer size.

### What made functions identical

- **`position()` is declared `const`** (gcc's attribute): the compiler knows that the call
  has no side effects, and only then orders the loads in the two mouse handlers as
  the vendor's. How the vendor's source said so is not known.
- **`QPoint p(e->x(), e->y())`** in both handlers gives the vendor's order of all functions
  in .text; the order depends on the inline functions used, not only on the
  source's order.
- **Table index `(i << 1) + 1`**, not `i * 2 + 1`: the loop is compiled differently.

## Characters

libfreetype is only on the link line; the library uses nothing of it. The
characters come from a table: key number (1 to 46), byte in the dictionary (key + 32) and
GBK code. The codec turns the codes 0xA640 to 0xA6A0 into U+E6A6 to U+E705
(U+E6A6 + n for 0xA640 + n, one less above 0xA67F; checked with the vendor's libqte
in the VM).

**Font:** only the firmware's "noah" bitmap fonts (12, 16 and 24 pixels; `.bdf` and `.qpf`)
have these characters, all 42 of them in every size and style. simsun has none of
them. Which characters the two HiFont files have was not checked here.

A host can use the noah fonts or show the usual Unicode characters instead. The
last column is our reading of the key picture and of the font's glyphs:

| Key | Byte | GBK | Unicode (codec) | Sign |
|---|---|---|---|---|
| 1 | 33 | A657 | U+E6BD | æ U+00E6 |
| 2 | 34 | A66A | U+E6D0 | a U+0061 |
| 3 | 35 | A652 | U+E6B8 | ɔ U+0254 |
| 4 | 36 | A651 | U+E6B7 | ə U+0259 |
| 5 | 37 | A67A | U+E6E0 | ʌ U+028C |
| 6 | 38 | A659 | U+E6BF | ɒ U+0252 |
| 7 | 39 | A65A | U+E6C0 | ɛ U+025B |
| 8 | 40 | A65F | U+E6C5 | ŋ U+014B |
| 9 | 41 | A65D | U+E6C3 | ʃ U+0283 |
| 10 | 42 | A65E | U+E6C4 | ʒ U+0292 |
| 11 | 43 | A650 | U+E6B6 | ɑ U+0251 |
| 12 | 44 | A66B | U+E6D1 | b U+0062 |
| 13 | 45 | A653 | U+E6B9 | u U+0075 |
| 14 | 46 | A66D | U+E6D3 | d U+0064 |
| 15 | 47 | A66E | U+E6D4 | e U+0065 |
| 16 | 48 | A66F | U+E6D5 | f U+0066 |
| 17 | 49 | A670 | U+E6D6 | g U+0067 |
| 18 | 50 | A671 | U+E6D7 | h U+0068 |
| 19 | 51 | A672 | U+E6D8 | i U+0069 |
| 20 | 52 | A673 | U+E6D9 | j U+006A |
| 21 | 53 | A674 | U+E6DA | k U+006B |
| 22 | 54 | A675 | U+E6DB | l U+006C |
| 23 | 55 | A676 | U+E6DC | m U+006D |
| 24 | 56 | A677 | U+E6DD | n U+006E |
| 25 | 57 | A679 | U+E6DF | p U+0070 |
| 26 | 58 | A65B | U+E6C1 | θ U+03B8 |
| 27 | 59 | A67B | U+E6E1 | r U+0072 |
| 28 | 60 | A67C | U+E6E2 | s U+0073 |
| 29 | 61 | A67D | U+E6E3 | t U+0074 |
| 30 | 62 | A67E | U+E6E4 | u U+0075 |
| 31 | 63 | A680 | U+E6E5 | v U+0076 |
| 32 | 64 | A681 | U+E6E6 | w U+0077 |
| 33 | 65 | A682 | U+E6E7 | x U+0078 |
| 34 | 66 | A64E | U+E6B4 | ɪ U+026A |
| 35 | 67 | A65C | U+E6C2 | ð U+00F0 |
| 36 | 68 | A684 | U+E6E9 | z U+007A |
| 37 | 69 | A655 | U+E6BB | ɚ U+025A |
| 38 | 70 | A656 | U+E6BC | ɝ U+025D |
| 39 | 71 | A658 | U+E6BE | ʊ U+028A |
| 40 | 72 | A64F | U+E6B5 | ɜ U+025C |
| 41 | 73 | 2C | U+002C | , U+002C |
| 42 | 74 | A669 | U+E6CF | ˈ U+02C8 |
| 43 | 75 | 5B | U+005B | [ U+005B |
| 44 | 76 | 5D | U+005D | ] U+005D |
| 45 | 77 | A643 | U+E6A9 | ː U+02D0 |
| 46 | 78 | 20 | U+0020 | space |

Key 47 is backspace, key 48 delete. Keys 13 and 30 are both "u" (the picture has a
larger one on key 13), with different codes. The font's glyph for key 42 leans the
other way than the one on the key.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly, and the VM where noted.

- **Typing over marked text** puts the sign in the wrong place (VM): the position is taken
  before the marked text is deleted. With the mark left of the cursor the
  sign goes too far to the right, and past the end the gap is filled with spaces,
  which are saved.
- **A character not in the table ends the text** when it is saved. The field takes no
  other input method, but a hardware keyboard can type any character.
- **256 signs would leave no room for the NUL** in `getText`. userdic allows 18.
- **The key under the pen at the release counts**, not the one pressed (VM).
- `initContent` and `delChar` work on a buffer that nothing reads; `delChar` has no
  caller, and a position past the text writes there unchecked.
- `getText` converts the whole table again for each sign (up to 46 codec look-ups
  per sign).

## VM run (2026-12-23)

np1501 VM, the vendor's userdic with the vendor's library and with ours, order vendor,
ours, vendor, ours; fresh settings and dictionary each time.
- **Input:** every key pressed once (three words, as the field takes 18 signs) with a
  screenshot while it was down, and the two editing keys. Then inserting in the
  middle, typing over marked text in both directions, pressing on one key and
  releasing on another, pressing between two keys.
- **The dictionary files saved are identical** in all four pairs. They hold the bytes 33
  to 77; the 46th sign (space, 78) was deleted by the backspace key there and is in
  the second file.
- 318 pairs of frames: 185 equal, 128 differ in the blinking text cursor only, 5 caught
  the question before saving while it opened or closed.
- The spaces after typing over marked text at the end of the line were seen in a
  separate run with the vendor's library only.
