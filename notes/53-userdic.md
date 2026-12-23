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
- `noah-libs/libNMPhoneticEdit/nmphoneticedit.h`: the phonetics input line and its
  keyboard (new). Declarations only, from the library's symbols and the two
  sizes in userdic; the library is not reconstructed.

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

- **An `#include <unistd.h>`** in `udadd.cpp`: without it two registers are swapped
  in `UDAdd::proSave`. Other headers or 100 unused declarations have the
  same effect: with this compiler a small register swap can come from the
  headers and not from the code.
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
