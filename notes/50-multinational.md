# 50 — multinational (多国语, the foreign language dictionaries): reconstruction

One program for ten dictionaries between Chinese and Japanese, Korean, Russian,
French and German. Each is a file `*.lan`, read by libDictEngine's `Mul_*`
functions (note 21) and turned into rich text by libdictDataParser's
`MulLangParser`. The firmware's user disk holds one of them, 汉日.lan.

Sources: `opie-vendor/noah-apps/multinational/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `global.cpp`, `exepath.cpp`: directories, engines, the executable's path
- `cmessagewnd`, `cfindthread`: a message window and a search thread, both unused
- `cbasewnd`: the base class of the five windows
- `cdictlistwnd`: the start window: the list of the dictionaries, and the search for them
- `cinputwnd`: a dictionary's start: input line, word book, history, settings, about
- `cwordlistwnd`: input line, eight words, the text of the selected word
- `cexplainwnd`: the entry; next, previous, pronunciation
- `cversionwnd`: the About text (one for each dictionary)
- `dictlistbox`: a list box with a "selected item" of its own
- `cextmsg`: the receiver of the dictionary query service (`-EXT`)
- `noah-libs/libDictEngine/mulengine.h`: four `Mul_*` declarations and the ids (new)
- `noah-libs/libmadplayer/madplayerinit.h`: `InitMp3()` (new)

It is the sibling of cartondic (notes 39): most helpers and much of the About
and entry windows are the same source with other class names.

## The dictionaries

The id is byte 0x40 of the file.

| id | dictionary | id | dictionary |
|---|---|---|---|
| 74 | 汉日 Chinese-Japanese | 75 | 日汉 Japanese-Chinese |
| 76 | 汉韩 Chinese-Korean | 77 | 韩汉 Korean-Chinese |
| 78 | 汉俄 Chinese-Russian | 79 | 俄汉 Russian-Chinese |
| 80 | 汉法 Chinese-French | 81 | 法汉 French-Chinese |
| 82 | 汉德 Chinese-German | 83 | 德汉 German-Chinese |

- Files are searched below `/mnt/UsrDisk/辞典/其他辞典/多国语/` and
  `/mnt/mmc/辞典/其他辞典/多国语/`, directories included.
- The result is kept in `Settings/muldict.ini` beside the program's directory:
  "dict", an int (number), then records of 516 bytes: int id, char name[256],
  char path[256]. Later starts read this file only; the button in the title
  searches again.
- Only the odd ids have a pronunciation (an mp3 for each entry).

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/multinational` (216,600 bytes), stripped of .symtab,
gcc 4.1.2, 13 objects and 9 moc objects.

## Checks (2026-12-23)

- **Exported functions:** **285 of 290 identical** (strict comparison of the
  instructions with strings and jump tables resolved, sw.py).
- **Unexported functions:** **67 of 67 identical.**
- **References:** 2417 in the identical functions, no mismatch (datarefs.py).
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** .rodata, .data.rel.ro, .data and .bss have the vendor's size;
  .text is 96 bytes smaller, .pdr two entries (inline copies).
- **Other apps:** the two new headers are included by this app only. hdrcheck.sh:
  cartondic, lmdd_dict, newecdic identical; searchall could not be built in its
  clean copy (no rule for `mybutton.o`, also with the committed headers).
- g++ 14 accepts the sources (syntax check only).

### The residues (read block by block)

| function | lines | difference |
|---|---|---|
| `CWordListWnd::event` | 24 | two branches the other way round, one test written as a branch |
| `CWordListWnd::showAScreenWords` | 215 | the block for a Korean headword is at the end; it reads a character twice |
| `CDictListWnd::ShowDictList` | 1204 | QMap's inline copy() is expanded deeper at other places |
| `CDictListWnd::SaveFileNameToStruct` | 1573 | the same |
| `atexit` | 2 | one constant ($gp) that depends on the size of .text; the C runtime's code |

None changes the behaviour. For the two QMap functions 576 combinations of
source forms and the order of the definitions were tried.

### What made functions identical

- **`QChar c; c = text.at(i);`** is not the same code as `QChar c = text.at(i);`.
- **A volatile member:** gcc never puts a store to a volatile into a branch
  delay slot. CFindThread's two flags are volatile.
- **An early return with its own `free()`** instead of one at the end changes
  the scheduling of the whole function (OnBtnTrueVoiceClick).
- **A switch with one body per case**, although several are equal: gcc merges
  them, but the order of the blocks differs from grouped labels.
- **A static function called once** (main's ShowFile): it shows only in a
  `default:` that leaves and in the order of the stack slots.
- **The order of the definitions** can be recovered: move one definition at a
  time and count the symbols out of the vendor's order.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly, and the VM where noted.

- **Endless recursion if muldict.ini can't be written:** reading the list fails,
  so the program searches, fails to write, and reads again, until the stack is
  used up. In the VM the vendor binary and ours both end with SIGSEGV when
  started from a directory without a `Settings` beside it.
- **"Cancel" does nothing during a search:** the search runs without the event
  loop. A thread for it (CFindThread) exists but is never started.
- **fopen is not checked** for a found file, nor for the file given as argument.
  The file stays open if it is not a dictionary.
- **A second file of the same dictionary** is left out of the list.
- **An mp3 shorter than 2000 bytes** is played with 2000 bytes more than it has;
  `/dev/jz-sw` is opened for each playback and never closed.
- **Up from the second word** moves two words: the first row is already selected
  when it is tested.
- **The scroll bar** goes back by one when the list moves on by a word with Down.
- **Word book and history** buttons in the word list are always grey, as are
  zoom and "save" in the entry window; the picture name of "save" is two names
  in one ("save_gry.pngsave_clk.png").
- **The connection of the four main buttons** has unequal arguments (Qt prints a
  warning), but works.
- **Not freed:** the records of the list, and the setup options.

## VM run (2026-12-23)

np1501 VM, order vendor, ours, vendor, ours; same clicks, fresh settings each time. **Two
dictionaries: the real 汉日.lan and a copy of it with the id changed to 83
(德汉)**, so its entries are Japanese and its headwords unsorted.
- 34 frames per round: list, search again, both dictionaries, typing, word list,
  scrolling, settings, entry, next, previous, About with zoom, TTS button and the
  selection popup.
- Two rounds, 68 pairs of frames: 59 equal, the other 9 differ in the blinking
  text cursor only. Same output, same muldict.ini and other settings files.
- Not exercised: sound (the VM has none), the other eight dictionaries, Korean
  input, the keys, the word book, `-EXT`, a file as the argument.

## Open

- The residues.
