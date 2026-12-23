# 35 — prodic (专业词典, the reader of the *.dic subject dictionaries): reconstruction

The eighth app of the second dictionary family (notes 28 to 34; the family
table is in notes 20). It is newstandard (notes 34) cut down and moved to
other engines: libNETEngine_EC and libNETEngine_CE (notes 21). It has no
dictionary of its own but opens the `*.dic` files on the user disk and the
memory card. The only sample is 计算机.dic (EC).

- NETList, the start window: the files found by `find` (written to
  `/tmp/netdic.lst`) in 辞典/其他辞典/专业词典 on the user disk and in
  辞典/专业词典 on the memory card; a title button searches again.
- NETQueryMain, a dictionary's window: the input line and four picture
  buttons (生词库, 回顾, 词典设置, 词典介绍). It is the first window when the
  program gets a file as its only argument. It tries the CE engine, then the
  EC engine, and says so when neither takes the file.
- NETWordList: 8 headwords, a scroll bar over all entries, the current
  entry's text on the right; title buttons 生词库, 回顾, 设置. A word not
  found: the question whether to search 诺亚词霸.
- NETDisplay, the entry window: title buttons previous, next, zoom, TTS and
  跟读, 复读, 真人发音 (always grey: `m_bHasSound` is never set); the selection
  popup. No attributes, no footer buttons.
- NETIntro: the About window (zoom, TTS, selection popup).
- MapStrListBox: a list box that keeps a string (the file's path) per item.
- There is no receiver of the dictionary query service.

Sources: `opie-vendor/noah-apps/prodic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `netglobal.h`: the shared globals, and the `NET_*` inline functions that
  choose between `CENET_*` and `ECNET_*` (names ours). That such functions
  returning int existed shows in how the results are converted.
- `noah-libs/libNETEngine/netengine.h` (the engines),
  `dictcommon/translatecanceler_v3.h` (as newstandard) and libdictDataParser's
  `NkbParser` for the text.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/prodic` (179,204 bytes), stripped of .symtab.

- **Build:** like the rest of the family: -O2 -fno-exceptions -fno-rtti
  -DQWS, g++ 4.1.2, GBK sources.
- **NEEDED:** its own order, the three libNETEngine libraries after
  libDictEngine (list in the Makefile). 427 imports.
- **Objects**, 13 in link order: main, wordlist, display, mapstrlistbox,
  querymain, intro, list, then the moc objects of all but main in the same
  order.
- **Functions:** 247 exported T/W functions (242 to compare, the other 5 are
  crt symbols) and 46 unexported ones.
- **Class sizes** (operator new):

  | class | bytes |
  |---|---|
  | NETWordList | 5140 |
  | NETDisplay | 2836 |
  | NETIntro | 264 |
  | NETQueryMain | 220 |
  | NETList | 208 |
  | MapStrListBox | 200 |

- **Static initialisers** only in main, display and the mocs; there is no
  static font family string.

## Checks (2026-12-22)

- **Exported functions:** strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1):
  **242 of 242 identical**.
- **Unexported functions:** **46 of 46 identical** (unexp.py).
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** every one compared (.init to .bss) has the vendor's size; .text,
  .rodata, .data.rel.ro, .data, .got and .bss are also at its address.
  .init, .fini, .data, .MIPS.stubs, .rel.dyn, .hash and .dynamic are
  byte-identical. The rest differ by the layout below.
- **Layout:** 225 of the 243 common exported symbols are at the vendor's
  address. main, mapstrlistbox, querymain, intro and list are in the vendor's
  order. Out of place: NETDisplay::GetButtonImage (and its thunk), and in
  wordlist the inline QArray/QCString destructors against the class's thunks.
  In .rodata, list has two groups of strings the other way round.
- **hdrcheck.sh:** identical.

### What the last functions needed

Six functions differed only in block order, registers or operand order while
all their paths did the same. All six became identical, each for another
reason; the same may help with residues of other apps.

- **The number of declarations** before a function (notes 21):
  MapStrListBox::insertItem (operands of one `bne`) and main (two list
  destructors) needed one more Qt header, `<qtextcodec.h>` and
  `<qfileinfo.h>`. Neither is used.
- **Two returns or one:** main's cold blocks were in the vendor's order only
  with `int ret; if ... else ...; return ret;`.
- **Code written twice:** in NETWordList::event the click on the current item
  stands in two branches. gcc merges the copies, but orders the blocks by the
  frequencies from before.
- **Early return:** NETWordList::procValueChanged sets its two flags and
  returns first when scrolling is off.
- **Access type:** the NETDisplay constructor reads `g_engine` through a
  character pointer.
- **max-aliased-vops:** gcc 4.1 groups the alias sets of a function with 500 or
  more virtual operands, which changes the jump threading and so the
  branch probabilities and the block order.
  - NETDisplay::GetButtonImage had 374. With `--param
    max-aliased-vops=350` the unchanged source gave the vendor's code: the
    source was right except for something that leaves no instructions.
  - `-fdump-tree-alias1-details` prints the number ("Total number of aliased
    vops").
  - One unused statement brings it over the limit: `int w = rect().width(), h =
    rect().height();`. The same statement makes newstandard's GetButtonImage
    identical (289 vops there). What the vendor had can't be known: it is a
    stand-in, and commented as such in both.
  - The limit has to be tried close to the function's own number.
    newstandard's gives the vendor's code from 256 to 288, but not at 240 or
    below, so a coarse scan missed it at first.

A second round over newtech, ancientchi, oxforddict, newstandard and
libStudyEngine (2026-12-22) added three more causes:

- **int or long:** they are the same size here, but different types to gcc's
  alias analysis. A field declared `int` conflicts with every QString
  reference count, a `long` one does not (oxforddict's Parse, notes 30).
- **An array inside a struct or a plain pointer:** `p->attr[i]` hides the
  multiplication from gcc's tree passes, `p[i]` does not. This decides loop
  registers and whether an offset is computed twice (libStudyEngine, notes 21).
- **Equal priorities:** in a cold loop all registers get priority 0, and the
  pseudo number decides. The cause is then in the tree form, not in the
  allocation.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly.

- **'<' and '>' in an entry's text** (wordlist, display): the replacement of a
  '<' moves the '>' found before, so a later one can hit the wrong place.
- **NETWordList::getDataAndDsp** searches '.' and '(' in the wrong string.
- **NETDisplay::markEllipsis** takes the headword view's height for three
  lines with the indices swapped.
- **NETIntro::disposeString** drops its result.
- **Pronunciation** is prepared (the word is cut out), but nothing plays it.
- **NETDisplay::initEngine** would open newstandard's NewKeBiao.bin; nothing
  in prodic asks for it.
- **The tip of the word book button** is 生存库 (for 生词库).
- **Not used:** `g_NET_Opie_Pic_Path`, several members, and two local
  functions nothing refers to (names ours).

## VM run (2026-12-22)

Vendor binary and ours in the np1501 VM with the same clicks and the same
saved font size: list, query window, word list, keys, entry, next and
previous, zoom, TTS, About, close.
- 20 frames, equal except for the blinking text cursor; both print nothing.
- Ours was the build before the last six functions became identical. It was
  not repeated: since then every function's code is the vendor's.
- Not exercised: a CE dictionary (no sample).

## Open

- The layout differences above.
