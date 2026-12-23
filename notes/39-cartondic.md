# 39 — cartondic (动漫词典, the cartoon dictionary): reconstruction

An English-Chinese dictionary whose words have a small cartoon: a list of
pictures shown one after the other, with music. The data is one file, read by
libDictEngine's `NMD_*` functions (note 21, format in `nmd.c`). **The firmware
does not have this file**, only an empty directory for it. The app then shows
a window that names the vendor's site for the download.

Sources: `opie-vendor/noah-apps/cartondic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `global.cpp`, `exepath.cpp`: directories, engines, the executable's path
- `dmmessagewnd`: the window shown without a data file
- `dmmainwnd`: the start window: input line, word book, history, settings, about
- `dmwordlistwnd`: input line, eight words, the cartoon of the selected word
- `dmexplainwnd`: the entry: text on the left, cartoon on the right
- `dmplaywnd`: the player of the pictures and the music
- `dmversionwnd`: the About text
- `dmextmsg`: the receiver of the dictionary query service (`-EXT`)
- `noah-libs/libDictEngine/nmdengine.h`: the `NMD_*` declarations (new)
- `noah-libs/libmadplayer/madplayerbuf.h`: `PlayMP3_Buf()` (new; in
  `madplayer.h` it would change gcc's code for a function of lmdd_dict)

## The family

cartondic shares nothing with the framework of eedic and abbrevdic (notes 37,
38). It belongs with two apps that are not reconstructed yet:
- `multinational` (多国语): most helpers and the parts of the About and entry
  windows are identical or nearly so, with `C*Wnd` class names.
- `graphicdic` (图解词典): the message window, InitGlobalDir, getexename,
  NMGetExePath, MessageOutput and most of main.

A message in the entry window still says `CExplainWnd::showWordDetail`.

## The data file

The first that exists and is writable:
1. `/mnt/UsrDisk/辞典/其他辞典/动漫词典/动漫词典.bin`
2. `/mnt/mmc/辞典/其他辞典/动漫词典/动漫词典.bin`
3. `<directory of the executable>/../lib/ndf.ndf`

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/cartondic` (167,792 bytes), stripped of .symtab,
gcc 4.1.2, 10 objects and 7 moc objects.

## Checks (2026-12-23)

- **Exported functions:** strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1):
  **240 of 242 identical**.
- **Unexported functions:** **56 of 56 identical** (unexp.py).
- **References:** 2384 in the identical functions, no mismatch (datarefs.py).
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** every allocated section compared has the vendor's size, .text included.
- **The other dictionary apps:** no existing library header is changed, only two new
  ones added.

### The residues (read)

| function | lines | difference |
|---|---|---|
| `DMExplainWnd::ReadDictSetup` | 4 | after the call of GetOptions(), the load of its first field and the reload of $gp are swapped |
| `DMPlayWnd::GetPicListByIndex` | 4 | the operands of two compares for equality (counter, number of pictures) are swapped |

Neither changes the behaviour. About 130 source forms and include sets were tried.

What made others identical: `m_bTranslate` is an `unsigned char`, not a `bool`
(gcc must assume that a store to a char may change anything, so it moves less
code across it); all of DMPlayWnd's members but `m_pSound` are set in the
initialiser list; the `-EXT` test in main has the
`lastWindowClosed` connection in both branches; the case order in GetButtonTip.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly, and the VM where noted.

- **A word without music crashes the program** if the settings have the cartoon
  sound on (the default): PlayAudio reads `m_pSound`, which is null then. In
  the VM the vendor binary and ours both end at such a word in the list.
- **`-EXT`:** the message receiver ends the program (`exit(0)`) when the word
  is not in the dictionary.
- **TrimSoundString** compares the first character with `'.'`, which makes an
  empty QCString of 46 bytes instead of `"."`. The test is true for an empty
  text only; a leading full stop stays.
- **The entry window connects `imageClicked` to `handleImageClicked`,** a slot
  that does not exist (Qt prints a warning).
- **query()** (never called) shows the second entry for an unknown word.
- **Setup options** are malloc'ed by the library and never freed.
- Unused: Pause and Resume of the player, two identical functions for the previous
  word, the F1..F4 slots of the start window, two CheckStrRight slots.

## VM run (2026-12-23)

Vendor binary, ours and the vendor binary again in the np1501 VM, same clicks
and settings.

### With the vendor's data file

The NP1500 file (see Open). 79 frames, four scripts:
- "apple": typing, scrolling the list, an entry, next and previous, zoom both ways, back, the
  settings window;
- "boat": an entry, saving it in the word book, and saving it again ("already there");
- the start window: word book, review, settings, close;
- "s": scrolling, an entry, next, back.

The binaries can differ by themselves in two places: the blinking text cursor, and the cartoon,
which changes its picture by a timer (x from 163). Two vendor runs differ there in nearly every
frame of "boat". Ours against the first vendor run: "boat" 28 of 28 frames equal, "apple" 11 of
27, start window 7 of 8, "s" 9 of 16; **every difference lies in those two places**. (After
the program is closed the frames show the desktop; they are not counted.) In "apple" two other
vendor runs lost a key while typing ("appl", "aple"), so only the first one counts there.
Same settings, history and word book files as the first vendor run. No crash. The text output
has another length in every run, between the vendor runs too; its lines were not compared.

### With a synthetic file

41 words with drawn pictures and a tone as music.
- Without a data file, 2 frames: the message window. All three equal.
- With it, 14 frames: start, typing, list, scrolling, entry, next, zoom, back,
  About, zoom there, back. Ours equals a vendor run in 9 frames; the other 5
  differ in the text cursor or in the picture of the cartoon shown at that moment,
  as the vendor runs do between themselves. Same settings and history files.
  Same output but for the number of "/dev/dsp" errors: the VM has no sound
  device, and the player tries again every 60 ms.
- A word without music: both end (see above).

Not exercised in either: sound (the VM has no device), TTS, read-after, the selection
popup, the words in the word book, changed settings, the query service (-EXT).

## Open

- The two residues above.
- The np1501 firmware has no data file, but the vendor's download site had one for the NP1500
  (89,406,952 bytes, MD5 `0c4b6cc22784ee973f90ab68a42a5379`, 3,479 words, 9,352 pictures). Checked
  with libDictEngine only (2026-12-23, qemu-user, vendor's library against ours): every word with
  its texts, pictures and music, and the search for it, give the same results.
  The program was run with it in the VM, see above.
- The order of the functions within the objects: 129 of 247 common symbols are
  at the vendor's address. No effect on the code.
