# 36 — searchall (诺亚词霸, the search across all dictionaries): reconstruction

The program that looks a word up in all the dictionaries at once. It opens the
engines itself (libDictEngine, notes 21) and starts the dictionary's own
program only when a match is chosen (libDictQueryClient). It belongs to the
second dictionary family (notes 28 to 35; the table is in notes 20), and from
its cbdisplay object on it is an older copy of libStudyEngine (notes 21).

- KSMainWindow, the start window: the input line and what to search: 词条
  (entries), 例句 (example sentences), 短语 (phrases), 同义词 (synonyms),
  反义词 (antonyms).
- KSSelectDict, the settings: the default dictionaries, all, or the selected
  ones of 13.
- KSSearchDict, the result of 词条: the matches on top, the text of the
  selected one below. If the 诺亚词霸 dictionary (the two `.bin` files in
  辞典/诺亚词霸 on the user disk) has the word, its attributes stand beside the
  list.
- CBDisplay, CBDisplayExam, CBDisplayText, CBAnswerResult: the texts of one
  such attribute, or its exam questions, their analysis, and right or wrong. A
  tap on a word opens MyCaptureWord (屏幕取词).
- KSAttrListWnd: the phrases, synonyms or antonyms found. KSAttributeWnd: one
  of them, or the example sentences.
- KSExtMsg: with the argument `-EXT` there is no start window; the program
  waits for another program's query and shows the result window.
- The multi-language dictionaries are the `*.lan` files under
  辞典/其他辞典/多国语 on the user disk and on the memory card.

Sources: `opie-vendor/noah-apps/searchall/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `mybutton`, `mynmqtextview` and `mycaptureword` are compiled from
  `noah-libs/libStudyEngine/` (vpath): the program has its own copy of them.
- `noah-libs/libDictEngine/metaengine.h` (`Meta_*`) and
  `noah-libs/libdictDataParser/mulparser.h` (`MulLangParser`) are new. They are
  headers of their own because more declarations in the existing ones would
  change other programs' code (notes 21).

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/searchall` (321,256 bytes), stripped of .symtab.

- **Build:** like the rest of the family: -O2 -fno-exceptions -fno-rtti
  -DQWS, g++ 4.1.2, GBK sources.
- **Objects**, 28 in link order: main, ksmainwindow, kssearchdict,
  ksselectdict, ksattributewnd, ksattrlistwnd, ksextmsg, kswaiting, cbdisplay,
  cbdisplayexam, cbanswerresult, cbdisplaytext, mybutton, mynmqtextview,
  mycaptureword, then the moc objects (list in the Makefile), with a second
  copy of NMQTextView's metaobject among them.
- **Functions:** 338 exported ones to compare and 85 unexported ones.
- **Class sizes** (operator new): CBDisplayExam 0x5110, CBDisplay 0x510c,
  KSSearchDict 536, KSMainWindow 264, CBAnswerResult 236, KSSelectDict 228,
  CBDisplayText 220, KSAttrListWnd 216, KSAttributeWnd 204, KSWaiting 172.

## Checks (2026-12-23)

- **Exported functions:** strict sweep: **331 of 338 identical**.
- **Unexported functions:** **85 of 85 identical**.
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** all have the vendor's size except .text, which is 64 bytes
  short (56 of them in the seven functions below). .data, .rel.dyn, .hash and
  .MIPS.stubs are byte-identical.
- **Layout:** 321 of the 341 functions compared for order are in the vendor's
  order. The others are out of place inside their own object.
- **hdrcheck.sh:** 16 other programs are identical with the two new headers (longman was
  being written and did not build against the old ones).
- **g++ 14 -fsyntax-only -Wall -Wextra:** no cast between pointer and int, no
  missing return.

### Residues

Diff lines of the strict comparison. Each is commented at its function.

| function | lines | what differs |
|---|---|---|
| KSAttrListWnd::procSearchByPhrase | 2 | the operands of one compare |
| KSAttrListWnd::procSearchByReverse | 2 | the same |
| KSSearchDict::init | 4 | the operands of two compares |
| KSSelectDict::ActiveDictListActive | 24 | the vendor has the end of the loop body twice |
| KSSearchDict::SearchInOtherDict | 62 | two registers exchanged throughout (checked by a script) |
| KSSearchDict::procCBSelectionChanged | 156 | registers and copies in the inlined QMap::operator[] |
| MyCaptureWord::showWordDetail | 920 | one block at another place, and registers; same calls, strings and constants (read) |

showWordDetail is libStudyEngine's source, where it has the same kind of
residue (notes 21).

### What made functions identical

Useful for other programs:

- **The order of the functions in a file** decides whether gcc inlines the
  QMap functions. kssearchdict.cpp needs constructor, destructor, init,
  SearchInOtherDict and only then the ftw callback `fn`; ksattrlistwnd.cpp has
  the constructor first and the destructor after procClicked.
- **An unusual access:** KSSearchDict's constructor writes `gs_bHideflag` as a
  byte although it is a bool elsewhere. Only so are both copies of the
  constructor identical.
- **Types:** `tagIndexMode::dict` is a plain int, not the enum; entry indices
  are unsigned int.
- **Written-out arguments:** QListViewItem with explicit `0`s, not defaults.
- **Stack slots** follow the order of the declarations, also of variables that
  are used much later.
- **.pdr counts the inline copies:** it has one entry for each function of each
  object, also for the copies the linker drops. Ours had one `QGList::count()`
  less, which showed that kswaiting.cpp includes one more header. Which one
  can't be known; `<qpe/qpeapplication.h>` is a stand-in.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly, unless noted.

Memory and files:
- **`fn`** (the callback for `*.lan` files): a file that can't be opened leads
  to `fclose(0)`, which crashes. One of a wrong version is closed and then read
  on. A path shorter than ".lan" is read before its start.
- **procSearchByPhrase** clears 256 bytes of a buffer of 128.
- **GetExampleDataFrmNewNEC** writes one byte into a block of 0 bytes when
  there are no examples, and its `<br>`s can make the text longer than its
  buffer.
- **KSInit** does not check the config file: without a writable user disk the
  program reads from a null FILE.
- **Not freed:** the records in m_paths and m_items, most parsers from
  ParseFactory, and some buffers on early returns.
- **`memset(buf, 0, sizeof(char *))`** clears 4 bytes of the attribute buffers.

Behaviour:
- **The kind of search is not saved**, although the config file has a place
  for it.
- **A query from another program** switches the settings to the default
  dictionaries, and that is saved.
- **Example sentences:** the word is not set for 新英汉 when 朗文 is off.
- **Leaving "default" or "all"** in the settings does not bring the old
  selection back.
- **CBDisplay's title** goes through latin1(), so a Chinese word is not shown.
- **Fixed paths:** the pictures of some windows come from `/opt/QtPalmtop`, not
  from `$OPIEDIR`.

## VM run (2026-12-23)

Three variants in the np1501 VM (vendor rootfs) with the same clicks: the
vendor's program and library, our program with the vendor's libDictEngine, and
our program with ours (477 identical functions, notes 21). `/proc/<pid>/maps`
showed which program and library were loaded.

- **Exercised:** entries, sentences, phrases, synonyms and antonyms of an
  English word; entries, synonyms and antonyms of a Chinese one; the 诺亚词霸
  attributes, the exam window with analysis and answer, the word capture popup
  and its help; the settings; a match opened in 朗文当代 and 现代汉语.
- **Result:** no difference in behaviour found. In the first pass (127 frames
  per variant) 91 and 95 frames were pixel-equal to the vendor's, 23 and 27
  differed only in the text cursor, 13 and 5 otherwise. Apart from the desktop
  clock, those were frames caught while a window was loading, and clicks that
  then met another window. Repeats showed the same settled screens.
- **朗文当代 not opening:** in some runs its window did not come within 12
  seconds. The vendor's program does the same (1 of 5 runs of a test of only
  this step, ours 2 of 5). All three were the first three runs
  (ours, vendor's, ours) after lmdd_dict had been started anew; it stays
  resident, and the window came in all seven runs after that, with either
  program. Why it takes three runs was not looked into.
- **Not exercised:** the `-EXT` start, and opening a match in the other
  dictionaries. The reading errors above were not provoked.

## Open

- The seven residues and the order of about 20 functions.
