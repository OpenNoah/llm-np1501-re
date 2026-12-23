# 47 — longman (朗文双解, the Longman English-Chinese dictionary): reconstruction

A dictionary app of newecdic's family (note 20): start window, word list with
a preview, entry window with a footer of attributes, About window, and a
receiver for lookups from other dictionaries. The data is one file,
`$OPIEDIR/data/longman.bin`, read by libDictEngine's `Lmec_*` functions
(note 21, format in `lmec.c`). **The firmware does not have this file.**
Without it the app ends at once, without a message.

Sources: `opie-vendor/noah-apps/longman/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `lmecmainwnd`: the start window: input line, word book, history, settings, about
- `lmeclistwnd`: eight headwords and the preview; `*` or `?` starts a fuzzy search
- `lmecdetailwnd`: the entry: headword, text, footer, pronunciation, TTS, zoom
- `lmecpropertywnd`: the words of one attribute (derivatives, phrases, compare,
  synonyms, see also)
- `lmecdetaiexample` (the vendor's spelling), `lmecdetailusage`: the examples
  and the usage text
- `lmecdictinfo`: the About text
- `lmecextmsg`: the receiver of the dictionary query service (`-EXT`)
- `translatecanceler.h`: local, because this app's filter also eats F5 (the shared
  one in `dictcommon` does not)
- `noah-libs/libDictEngine/lmecengine.h`: the `Lmec_*` declarations (new)

## The family

- From newecdic: the list, start, property and About windows, most of the entry
  window and main.
- Differences from newecdic: one engine without an extension dictionary, the parser
  `LongmanEntryParser`, examples and usage in windows of their own, and pictures in
  the entry text that open one group of an attribute (`preProImageClicked`,
  `ImageClicked`).
- lmdd_dict (朗文当代) is another program. Its file, `longmandd.bin`, is related but
  **not of the same format** (see below).

## longman.bin and longmandd.bin

Both have the same header, the same coding of the texts and the same start of an entry
(headword, sound). `Lmec_*` opens `longmandd.bin` without an error and shows its headwords
and texts, but the rest is wrong:

| | longman.bin (`lmec.c`) | longmandd.bin (`lmdd.c`) |
|---|---|---|
| offsets in an entry | 8: examples, usage, (2: no window), derivatives, phrases, compare, synonyms, see also | 10, 6 single bits, picture: usage, phrases, antonyms, compare, derivatives, word roots, explanations, examples, 2 not used |
| texts after them | phonetic, part of speech, text | phonetic, part of speech, one more, text |
| order of the parts in the header | as the offsets | usage, explanations, examples, phrases, derivatives, word roots, compare, antonyms |
| compare, synonyms, see also | groups of lists | one list |
| sort table | yes | no |

With `longmandd.bin` in place of its own file (only the sort table added), the usage
window is empty and "see also" ends the program, the vendor's and ours alike: the library
reads a wrong number of groups, and it does not limit them to the 32 it has room for.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/longman` (206,716 bytes), stripped of .symtab,
gcc 4.1.2, 9 objects and 8 moc objects.

## Checks (2026-12-23)

- **Exported functions:** strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1):
  **256 of 259 identical**.
- **Unexported functions:** **77 of 77 identical** (unexp.py).
- **References:** 3171 in the functions compared, no mismatch (datarefs.py).
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** .rodata, .data, .data.rel.ro, .got and .bss have the vendor's size;
  .text is 0xb0 bytes shorter.
- **The other dictionary apps:** no existing header is changed, one new one added.

### The residues (read)

| function | lines | difference |
|---|---|---|
| `main` | 308 | the place of the early return's clean-up and the stack slots of saved addresses, as in newecdic and cedict; 11 forms tried |
| `LmecDetailWnd::MarkItalic` | 55 | the place of one block, as in the library's `ParserBase::MarkItalic` (note 21) |
| `LmecDetailWnd::event` | 31 | the vendor binary has a second copy of the code for the next entry; gcc merges the two here for all 840 case orders tried |

None changes the behaviour.

What made others identical:
- a store that gcc moves less than in ours is to an `unsigned char`, not a `bool`
- `offset = off[iFlag]` in a local variable before the `new` of the window
- the table of the pictures is one flat `m_images[128]`, not an array of pairs
- a scan over a text counts `left = len - i` down
- `LmecEntry` is a packed struct (gcc then loads its words unaligned)

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly.

- **A headword too long for three lines** gets a wrong height: `markEllipsis` reads
  `s_headHeights[font][2]` instead of `[2][font]`. One that only just fits reads a row
  behind the table, which gives a height of 6, 8 or 12 pixels.
- **The pictures in a text** go into a table for 64 without a check, and the scan for
  their GBK codes does not keep to character boundaries.
- **autoScreen()**, which steps through the entries, is never started. Stopped, it
  would loop without end.
- **Enter in the entry window** leaves the engine's sort option changed.
- **The example window** clears 4 bytes of its buffer (the size of the pointer). With an
  example count of -1 its constructor returns without a view, and the next call would
  use it.
- **TTS** gets a buffer of 2 * length - 1 bytes: a text of only double-byte characters
  loses its last byte and has no end.
- **Fuzzy search:** the context is kept when a plain input follows, until the next
  search or the end.
- **The word lists** of an attribute have room for 64 entries (`LmecAttr`), but the file's
  count (a byte) is not checked, here or in the library.
- **SetupDialog** is never deleted.
- **event()** of the entry window reads a WindowDeactivate event as a key event, and
  prints its own name.
- Spellings: "pharse", "Cature Word", `LmecDetaiExample`.

## VM run (2026-12-23)

Vendor binary, ours and the vendor binary again in the np1501 VM, same clicks and
settings.

### With the vendor's data file

The `longman.bin` of the NP2150 1.4.55 (see Open). 80 frames, four scripts:
- "sharp": typing, list, entry, examples and scrolling them, word family, compare, opposites,
  each with an entry chosen and back;
- "take": scrolling, a picture tapped in the text (examples), phrases and "see also" with an
  entry chosen, zoom in and out, next and previous, the window that saves a word;
- "boat": usage note and scrolling it, compare, see also;
- "s": scrolling the list both ways, an entry, next, back, the word book window.

69 frames of ours equal a vendor run. 8 differ in the blinking text cursor only (one pixel wide),
as the vendor runs do between themselves. 3 show a text that was scrolled one step further:
the scroll bar repeats while the button is held, and the VM was busy. The vendor binary did the
same in another run under load; in six more pairs on an idle machine all frames were equal.
Same output, settings, history and word book files. No crash.

### With a converted file

**The data file was converted** from the firmware's `longmandd.bin`: 51,255 entries with the
real texts, examples, usage and lists, coded again in the layout above. Made up: the sort
table (order of the entries), one group for each list, and "see also" (the word roots).
- Five runs, 55 frames: start, typing, list, entry; examples; phrases, an entry chosen and
  back; compare; see also, an entry chosen and back; usage; a picture tapped in the text;
  next, zoom, and a word captured by tapping. Every frame of ours equals a vendor run, or
  differs from it by the blinking text cursor only. Same output, settings and history files.
- An earlier run over the unconverted file: list scrolling, About, zoom and back there.
  Equal as well.

Not exercised in either: sound, TTS, read-after, the selection popup, the words in the word
book, the settings dialog, the study list, the query service (-EXT).

## Open

- The three residues above.
- The np1501 firmware has no `longman.bin`, but that of the NP2150 1.4.55 has one (4,832,082 bytes,
  SHA-256 `00963672a08447a7...`, 25,506 entries). Checked with libDictEngine only (2026-12-23,
  qemu-user, vendor's library against ours): every entry with its headword, sort place, examples,
  usage and word groups, and a search for every fourth headword give the same results.
  The program was run with it in the VM, see above.
- The order of the functions in the program differs; no effect on the code.
