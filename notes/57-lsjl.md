# 57 — lsjl (回顾, the history of looked-up words): reconstruction

The words looked up last, newest first, with the marked word's entry; a click opens it
in its dictionary. The dictionaries write the history,
`$OPIEDIR/Settings/HistoryRecord.bin`, through libDictEngine's `HR*` functions
(format in `history.c`); lsjl reads it and can clear it.

Sources: `opie-vendor/noah-apps/lsjl/` (`make`, `make check`, `make fd F=<mangled>`).
- `hrmainwindow`: the window
- `hrglobal`: start-up and shut-down of the history and the dictionaries

Unlike newword, the vendor built it without optimisation.

## Checks (2026-12-23)

- **All 77 functions identical** (strict comparison), and at the vendor's addresses.
- **.text, .rodata and .data.rel.ro are byte-identical**, and so are the other loaded sections but for
  one number in .dynamic that the loader does not use (an index of the MIPS linker, 36 and
  ours 32).
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- g++ 14 accepts the sources for a 64-bit host (syntax check only), without
  pointer/integer warnings.

### What made functions identical

- **Function order without optimisation is source order**, so the vendor's is known.
- **A cast that changes nothing** (`Parse((unsigned char *)entry)`) costs a register move at -O0.
- **A named `QString dir`** in `HRInit`: the vendor destroys it at the end, not after the statement.

## Vendor behaviour (kept literally)

Verification: disassembly, and the VM where noted.

- **The scroll bar means two things:** keys and clicks set it to the marked word, but moving it takes
  its value as the first word shown. After a key, an arrow of the scroll bar can
  jump by several words.
- **The last page** can be shorter than 10 rows; the scroll bar can go down to the last
  word alone.
- **No NULL checks** for the entry and the parser: a word of an unknown dictionary
  crashes.
- **A dictionary's message** closes and reopens the history and all dictionaries.
- **`HRDeleteAll` and `HR_UnInit` can close a file twice** (see `history.c`); it stops a host's
  glibc. The same if `$OPIEDIR/data/` can't be opened: `HRInit` closes the history and
  `main` does it again.
- **Without words** it shows a message for 0.8 s and ends (VM).
- `HRFindPicture` (our name) and the slots `procSelectionChanged` and `procValueChanged`
  are never used.

## VM run (2026-12-23)

Same VM and method as newword (note 56), 37 words of five dictionaries.
- Two rounds: keys, pages, scroll bar, opening a word, clearing the history. One round without a
  history file.
- **The history file is identical** in every pair (gone after clearing), and so are output
  and exit codes. Screens: counted in note 56.
- Not exercised: a dictionary's message while lsjl is open.

## For a port

- **Files:** `$OPIEDIR/Settings/HistoryRecord.bin`, `$OPIEDIR/data/`. An unset `OPIEDIR` gives a null string.
- **`char path[256]`** takes `$OPIEDIR/data/` unchecked, as in newword.
- **Memory:** `HRWord` is the file's record; it has no pointers.
- **Text, Qt changes, pictures, QCop:** as newword. `tr` goes through `QObject::tr`, so the
  translations are in the context "QObject".
- **Worth fixing on a host:** the file closed twice, the missing NULL checks.
