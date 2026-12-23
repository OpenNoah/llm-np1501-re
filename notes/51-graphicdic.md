# 51 — graphicdic (图解词典, the picture dictionary): reconstruction

Pictures with numbered objects. A tap on an object shows its name in English and
Chinese and plays its sound; some objects lead to a picture of their own. The
data is one file, `图解词典.tjd`, read by libDictEngine's `TJ_*` functions
(note 21; the file format is described in `tj.c`). The firmware's user disk
holds it: 18 subjects, 307 pictures, 17 more reached from objects.

Sources: `opie-vendor/noah-apps/graphicdic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `global.cpp`, `exepath.cpp`: directories, the executable's path
- `cbasewnd`: the base class of the list windows and of the notice
- `cclasslistwnd`: the start window: the subjects as folders
- `cpiclistwnd`: the pictures of a subject
- `cshowpicwnd`: a picture on the whole screen
- `cshowsubpicwnd`: the picture of an object
- `cmessagewnd`: the notice shown without a data file
- `noah-libs/libDictEngine/tjengine.h`: the `TJ_*` declarations (new)

A relative of cartondic (notes 39) and multinational (notes 50): the helpers,
the notice and `CBaseWnd` are the same source with small changes.

## A picture's record

| bytes | contents |
|---|---|
| 600 | the map: 30 rows of 40 squares (8 x 8 pixels), 4 bits each, first the high ones: the object there, 0: none |
| 1 | the number of objects, at most 15 |
| 74 each | object: x, y of its number (1 byte each, in squares), its own picture (32 bits, 0: none), name (31, GBK), second name (31), sound offset (32 bits), sound length (16 bits) |
| 4 | the picture's size |
| | the picture (PNG) |

In the firmware's file: at most 15 objects, the largest record 49,061 bytes (the
app reserves 215,040), the longest sound 7,968 bytes (read with a script).

## Checks (2026-12-23)

- **All functions identical:** 138 of 138 exported and 39 of 39 unexported
  (strict comparison, sw.py). 1070 data references, no mismatch (datarefs.py).
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** all loaded sections have the vendor's address and size. They are
  not byte-identical for one reason: the compiler's copies of CBaseWnd's
  constructor and destructor are in another order in `cbasewnd.o` (so addresses
  differ). 700 random orders of the declarations and definitions gave only two
  layouts, neither the vendor's.
- **Other apps:** the new header is included by this app only; hdrcheck.sh:
  cartondic and searchall build identically with it present.
- g++ 14 accepts the sources (syntax check only).

### What made functions identical

- **`(b & 0xf0) >> 4`** instead of `b >> 4` for an unsigned char: the same
  machine code for the shift, but the longer loop header is no longer copied
  in front of the loop.
- **`m_nameNum > i`** instead of `i < m_nameNum`: other registers in the whole
  loop.
- **A pointer and a counter in one `for`**, the counter declared before it.
- **`else if` with empty bodies** keeps comparisons that a switch drops.
- **bool or int as result** of CheckFileIsExist shows at the caller.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly, and the VM where noted.

- **The program ends with SIGSEGV each time:** the window is a static object and
  is destroyed after libqte's own static objects (`~QIconViewItem` reads a null
  pointer). In the VM the vendor binary and ours both exit with 139.
- **Page Down is wrong:** the test is the wrong way round. It goes to the last
  page, and from beyond that back by a page. With fewer than 14 subjects the
  index would be a huge unsigned number.
- **The engine's result is not checked**, and a record with more than 15 objects
  leaves the picture before in place (a null pointer the first time).
- **A leak:** each picture shown leaks one QPixmap.
- **`m_bTTS` is never initialised**; it only decides about a harmless
  TTS_PlayStop.
- **A read-only data file counts as missing** (access with W_OK).
- **Page Up and Page Down in the list of the pictures** only print a line.
- Both branches of "the first nine names" in the two lists are the same.

## VM run (2026-12-23)

np1501 VM with the firmware's data file, order vendor, ours, vendor, ours; same
input, fresh settings each time.
- 25 frames per round: the classes, a list of pictures, two pictures (one through
  a link) with the word box, all keys in the class list, the list and picture
  keys, leaving with Esc; plus one run without the data file (the notice).
- 50 pairs of frames: 48 equal, the other 2 show the desktop after the app has
  quit and differ in its clock only. Same output and exit codes; **both binaries
  crash (SIGSEGV) on a normal quit**, at the same place in libqte.
- Not exercised: sound (the VM has no /dev/dsp), the other pictures.
