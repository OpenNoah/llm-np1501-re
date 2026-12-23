# 52 — classdic (分类百科, vocabulary by subject): reconstruction

English words with Chinese translations, ordered by subject: a list of 12
subjects, a list of topics, then the text. The data is
`$OPIEDIR/data/FenLDict.bin`, read by libDictEngine's `Clsfy*` functions (note 21;
the file format is described in `clsfy.c`).

Sources: `opie-vendor/noah-apps/classdic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `listbox`: a list box that reports Enter and Return
- `cdentrywnd`: the main window, the subjects
- `cdclassifywnd`: the topics; opens itself again for a deeper level
- `cddetailwnd`: a text, with the selection menu (capture, TTS, translate, search)
- `cdglobal.h`: the font name each object has a copy of
- `noah-libs/libDictEngine/clsfyengine.h`: the `Clsfy*` declarations (new)

`main.cpp` is standingdic's (notes 27) with other
translators. The text window shares its functions with cedict's About window and
uses `dictcommon/translatecanceler_v1.h`.

## The data file

Read with a script (2026-12-23): 206,799 bytes, 12 subjects, 180 texts, at most 29
items in a list, two levels of lists.
- **The first byte of an item** (its meaning was open in `clsfy.c`): 1 is another
  list, 2 a text. The app only tests for 1.
- **The address of an item** is a list's offset or a text's index.
- The longest text has 9,456 bytes; the engine refuses more than 9,461 and the
  app's buffer holds 9,462.
- Texts use tab, newline, U+0014 and U+0018. The last two become private-use
  characters of the firmware's font (as in libdictDataParser), tab and newline
  `<br>`.

## Checks (2026-12-23)

- **Functions:** 91 of 93 exported and 37 of 37 unexported identical (strict
  comparison, sw.py). 928 data references, no mismatch (datarefs.py).
- **Residues:** `CDEntryWnd::initList` and `CDClassifyWnd::initList`, 8 lines each:
  two registers are swapped in the reading of the number of items. About 55 other
  ways to write it gave the same or worse.
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** all loaded sections have the vendor's address and size, .rodata is
  byte-identical. Some functions of cdentrywnd and cdclassifywnd are in
  another order (about 4000 orders tried); no effect on behaviour.
- g++ 14 accepts the sources (syntax check only). standingdic builds identically
  with the new header present.

### What made functions identical

- **`memset(p, 0, sizeof(p))`** in CDEntryWnd: only the first four bytes.
- **An int as the result of ClsfyGetTextContByAddr** (the library returns a
  pointer): with a pointer the compiler expects the other branch.
  `clsfyengine.h` declares the pointer on 64-bit hosts.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly.

- **ListBox passes its events to QWidget**, not to QListBox, and reports a key
  *press* although its signals and messages say release.
- **The number of items is not limited:** the engine writes as many as the file
  says into room for 256.
- **A missing data file is not noticed:** the result of ClsfyInit is ignored, and
  the engine then reads from a null FILE pointer.
- **The buffer of a text leaks** if the engine refuses it.
- **Closing with Return or Esc closes the data file twice**; harmless.
- **The menu's captions** are GBK strings in the source (`tr("屏幕取词")`).
- **WindowDeactivate is handled like a key**, and reads a key code the event does
  not have (as in cedict).

## VM run (2026-12-23)

np1501 VM, order vendor, ours, vendor, ours; same input, fresh settings each time.
- Four runs per binary: the keys in all three windows; selecting text and the
  menu's capture, TTS and translate; its two search items (诺亚词霸, 句子搜学).
- 78 pairs of frames: 75 equal. The other 3 were taken while another program was
  starting (its busy animation or its notice). Both search items repeated
  with a longer wait, vendor then ours: the last frames are equal.
- Same output of the programs.
- Not exercised: sound (the VM has no /dev/dsp).
