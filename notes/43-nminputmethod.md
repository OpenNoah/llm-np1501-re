# nminputmethod: the input-method stack (NP1501, MIPS o32)

qpe's input methods: the mode bar plugin `libimemodule`, 13 input-method plugins in
`QtPalmtop/plugins/nminputmethod/`, the candidate-bar library `lib/libkeymode.so.1` and the
engine libraries `lib/libnmime_*.so.1`. Source: `opie-vendor/noah-libs/nminputmethod/`.

Status (2026-12-22): step 2 done — libimemodule, libkeymode, libnmime_pinyin and
libtouch-pinyin reconstructed and checked end to end (pinyin input on the VM). The other
plugins and engines follow (same plugin shape; one directory per vendor .so).

## The vendor files

All MIPS o32, g++ 4.1.2, `-O2 -fPIC`, linked with the crti.o/crtn.o of the vendor's glibc
build (`np1501/fullrootfs/usr/lib`).

| .so | size | .symtab | objects (FILE order) | NEEDED beyond Qt/qpe | Qt tree in the qvaluelist assert |
|---|---|---|---|---|---|
| plugins/nminputmethod/libimemodule | 40223 | yes | imemodule moc_imemodule | — | none |
| libengnum | 77495 | yes | enginput enginputimpl moc | — | none |
| libtouch-pinyin | 93153 | yes | pinyinputimpl pinyinput moc | nmime_pinyin keymode | /home/log/gui |
| libtouch-wubi | 90243 | yes | wubinputimpl wubinput moc | nmime_wubi keymode | /home/log/gui |
| libtouch-bihua | 84988 | yes | bihinputimpl bihinput moc | nmime_bihua keymode | /home/np2150/source (RPATH root /home/np1500) |
| libtouch-bushou | 90182 | yes | businputimpl businput moc | nmime_bushou keymode | /home/log/gui |
| libtouch-gupinyin | 90281 | yes | ancientinputimpl ancientinput moc | nmime_gupinyin keymode | /home/log/gui |
| libtouch-handpanal | 116239 | yes | hwinput hwwidget hwinputimpl moc_hwinput moc_hwwidget | nmime_pinyin chshw | /home/np1500 (no /opt RPATH entry) |
| libtouch-japan | 89476 | yes | japaninputimpl japaninput moc | nmime_japan keymode | /home/log/gui |
| libtouch-korea | 85696 | yes | korinputimpl korinput moc | nmime_korea keymode (imports nothing from it) | /home/log/gui |
| libtouch-mode | 134211 | yes | touchmode touchmodeImpl moc | — | /home/log/gui |
| libtouch-russia | 70586 | yes | russinput russinputimpl moc | — | none |
| libtouch-specific | 83629 | yes | specinput specinputimpl moc | — | none |
| libtouch-symbol | 87515 | yes | symbinput symbinputimpl moc | keymode | none |
| lib/libkeymode | 35308 | stripped | keywidget moc_keywidget | — | /home/log/gui |
| lib/libnmime_pinyin | 11500 | stripped | 2 C objects | — | — |
| lib/libnmime_wubi, bihua, bushou, gupinyin, japan | 6.6–8.3 K | stripped | 1 C object | — | — |
| lib/libnmime_korea | 7236 | stripped | 1 C object | — (RPATH root /home/np1500) | — |
| 3rdParty/libchshw.so(.mips) | 24180 | stripped | — | libc only | — |

- Load path: qpe's `Launcher::createIMEGUI` dlopens `plugins/nminputmethod/<qpe.conf
  Appearance/NMIME, default libimemodule.so>` and calls `createIME(Launcher*)`. libimemodule's
  imeInputModeManager scans `plugins/nminputmethod/lib*.so` (QLibrary, queryInterface
  IID_InputMethod).
- Plugin shape (all 13): `<X>InputImpl : InputMethodInterface`, `<X>Input : QWidget,
  QWSServer::KeyboardFilter` (moc) and `<X>InputQWS : QWSServer::KeyboardFilter`. The key
  tables (`s_tKeymap_trans[]` of T_NMSoftKeymap) are `static` in the plugin header, so every
  object of the plugin has its own copy and static initialiser.
- No code is shared between plugins at object level (normalised cross-comparison): only Qt
  inlines, Impl::icon/queryInterface/addRef/release, the QWS filter and the moc stubs are
  byte-identical; the rest exists in 7–11 plugins as per-plugin variants of the same source.
- Engines read `$OPIEDIR/3rdParty/{lianXiang,wubi,bihua,bushou,gupinyin}.mb`, `Japan.txt`,
  `Koe_input.bin`; the pinyin plugin copies `lianXiang.mb` to `/mnt/Settings` (the user word
  list). Data files are not in git.
- libchshw is the Hanwang handwriting recogniser (HWRecognize, HWX_*; MontaVista gcc 3.3.1;
  an i386 build ships next to it): third-party engine, not reconstructed. libtouch-handpanal
  links the vendor's copy, named by `LIBCHSHW=` at build time (never committed).

## Source layout and build

- `common.mk`: shared rules — `make`, `make check` (NEEDED, SONAME, RPATH, exports, imports,
  and the .symtab FUNC/OBJECT/FILE names of unstripped vendor files), `make sweep` (strict
  per-function diff of every vendor function: `np1501/scripts/symsweep.py`, `fdiff.sh
  FD_STRICT=1 FD_DATA=1`; stripped libraries: `tools/dynsweep.py` over the exports), `make fd
  F=sym`, `make NATIVE=1` (host build).
- `make VENDORPATHS=1`: QValueList's Q_ASSERT puts `__FILE__` (the Qt include path) into
  .rodata, so the comparison build mounts our qt-2.3.10 at the vendor's path (bwrap) for
  libkeymode and the plugins.
- `include/qpe/inputmethodinterface.h`: the library header plus the vendor's `caption()` and
  `id()` virtuals (see "Changes needed elsewhere").
- One directory per .so with a hand-written Makefile and a `.gitignore` (`!Makefile`); file
  names from the FILE symbols. Plugins take `keywidget.h` from `../libkeymode` and the engine
  header from `../libnmime_<x>`; they link our engine and libkeymode by file path (in LIBS,
  which keeps the vendor's NEEDED order).
- Sources are UTF-8, compiled with `-finput-charset=UTF-8 -fexec-charset=GBK` (the vendor's
  were GBK; the toolchain's i386 cc1plus needs the gconv modules of its host sysroot).

## Results (step 2)

Verification levels: "identical" = strict per-function disassembly diff; VM = runtime on the
np1501 VM; qemu-user = harness under qemu-mipsel.

- **libimemodule** (imemodule.{h,cpp}): `check` identical (exports differ in sizes only);
  23/25 functions identical; .rodata/.data/.data.rel.ro identical. D0/D2 of
  imeInputModeManager: one register choice in the same body (a block-order search found no
  order that changes it).
- **libkeymode** (keywidget.{h,cpp}; stripped like the vendor's, the unstripped link is kept
  for the sweep): `check` identical (dynamic, imports, symtab names, sections); 39/42 exported
  functions identical; the static initialiser identical apart from a 16-byte .text shift.
  Residue: drawCandidatesChars +4 instructions (gcc keeps `&m_candList` in a register, the
  vendor folds it into this-relative loads), D1 and splitCandidates register choices.
  Semantics worth knowing: `keyWidget::filter()` acts on key releases (returns FALSE for
  presses); candidateClicked bounds the index by the candidate string's length.
- **libnmime_pinyin** (C: nmime_mmapfile.c, nmime_pinyin.c, nmime_pinyin.h; `CFLAGS
  -fno-unit-at-a-time`, which gives the vendor's source-order emission and its reloads of the
  statics around calls): dynamic/imports identical; .bss/.sbss layout identical; 1/10
  functions identical and 8 identical except for the section-layout shift. Residue:
  nmime_search and NMIME_LianXiangImeApp, whose final test of the state is compiled another
  way (about 15 and 10 instructions; the rest are shifted addresses).
  **Improved 2026-12-23** with libNMqHWInput (notes 58), which has an older copy of the same file:
  .data.rel.ro with its 8-byte constant pool is there now, and a vendor bug was found that the first version had missed:
  the last step of the search takes the middle byte of the offset for the high one too, so the
  association of the table's last character (GBK fb 6e) reads far outside the file and crashes.
  All 65,536 codes under qemu-user: 3,993 found, same output and same crashes as the vendor's; 531,758 key
  sequences into NMIME_PLianXiangImeKeyApp: same output. qemu-user harness
  (key sequences into NMIME_PLianXiangImeKeyApp / NMIME_LianXiangImeApp, and the
  lianXiang.mb bytes after NMIME_UpdateLianXiangLib): output identical to the vendor library.
- **libtouch-pinyin** (pinyinput.{h,cpp}, pinyinputimpl.{h,cpp}): `check` identical
  (dynamic, imports, .symtab names incl. the moc `C.N` constants, sections; exports differ in
  sizes only); file size identical; 79/92 functions identical. Residue (all commented in the
  source): drawKeyPixmap (same structure and frame layout, register/spill choice),
  charFeedback, acceptByImeEngine (block layout), CheckClickArea 8 lines, toggleKey/
  Invert/UnInvertSelectArea 2 lines each (compare operand order), updateCandidatesBar 14 lines
  (two QChar temporaries in swapped stack slots), and D0/D1/D2, initPics, HWReset,
  mouseReleaseEvent, which each matched in some state of the rest of the file (see below).
  The .bss order of acPinyin/acResult is the reverse of the vendor's (open).
  **Correction (found while doing libtouch-wubi):** the order of the functions in pinyinput.o
  is not the vendor's. The source defines them in the vendor's .text order, but gcc emits
  them in another order (see "Emission order" below); the per-function sweep and the equal
  file size did not show it. Kept as a layout residue (accepted project-wide when the code of
  each function is unaffected); the acPinyin/acResult .bss swap most likely follows from it
  (gcc 4.1 outputs statics as the emitted functions first reference them; not tested).
- **libnmime_wubi** (C: nmime_wubi.c, nmime_wubi.h; `-fno-unit-at-a-time` like the pinyin
  engine): `check` identical (dynamic, exports, imports, symtab, sections); .rodata
  identical; 2/4 exported functions identical and 2 identical except for the section-layout
  shift; nmime_compare at the vendor's address and size, 12 lines differ; nmime_search 0x550
  vs the vendor's 0x564 bytes (residue: register allocation; the vendor keeps its two
  "查无此字" exits as separate copies, ours are cross-jumped into one). qemu-user harness
  (every 1- and 2-letter code, 3000 pseudo-random key sequences with Backspace and ignored
  keys; 18618 result lines): output identical to the vendor library.
- **libtouch-wubi** (wubinput.{h,cpp}, wubinputimpl.{h,cpp}; copy-paste of the pinyin
  plugin): `check` identical (dynamic, imports, symtab names, sections; exports differ in
  sizes only); 78/92 functions identical. Differences from pinyin found in the binary: 32-byte
  key entries (two pixmaps, no gray one), a QWERTY table with ! , 。 ? keys (extracted from the
  static initialiser with tools/keymap.py), `m_bNoCandidates` (the engine's "查无此字" is shown
  as one entry that cannot be picked; updateCandidatesBar(bool) appends it whole),
  InvertSelectArea/UnInvertSelectArea draw page-arrow pixmaps that are never loaded (kept),
  a real screenFormatUpdate (keymap pointers as a two-entry array, `setGeometry(rect)`), no
  associations and no QCopChannel (charFeedback/qcopReceive are unconnected), candidate slots
  at `x + 10` with the full area width. Residue (commented): drawKeyPixmap, charFeedback,
  acceptByImeEngine, CheckClickArea, toggleKey/Invert/UnInvertSelectArea/releasePics
  (operand order), DrawCandidate (one more spill slot in the vendor's frame), initPics (the
  .bss shift and one load order), D0/D1/D2 and updateCandidatesBar (register coalescing in
  the inlined QStringList teardown). Function order: layout residue as for pinyin (the
  vendor's .text order defined in the source gives the most identical functions, 73 vs 72 for
  the pinyin order, at the time of the test).
- **libnmime_bushou** (C: nmime_bushou.c, nmime_bushou.h; `-fno-unit-at-a-time`): the
  radical (部首) lookup over $OPIEDIR/3rdParty/bushou.mb (format in the header: a
  stroke-count index, 8-byte radical entries, per remaining-stroke-count offset tables,
  3-byte character records). `check` identical (dynamic, imports, symtab, sections; exports
  differ in one size); .rodata and .data identical, .text the same size; 7/8 functions
  identical. Residue: BUSHOU_GetCharsBufferSize, block layout only (gcc gives the
  `rest < count - 1` test even odds and puts the counting loop inline, the vendor the
  lookahead loop; about 17 source forms tried). qemu-user harness (every stroke count 1..N+2,
  every radical and remaining-stroke count, 5621 lookups of which 3529 non-empty, the NULL
  and closed-file paths, re-initialisation; 6427 lines): output identical to the vendor
  library. The harness emulates the unaligned loads in a SIGBUS handler (see the quirks).
- **libtouch-bushou** (businput.{h,cpp}, businputimpl.{h,cpp}; copy-paste of the wubi
  plugin): `check` identical (dynamic, imports, symtab names, sections; exports differ in 6
  sizes); 81/93 functions identical. Differences from wubi found in the binary: 36-byte key
  entries (down, up, gray), a digit keypad (1-9, 0, Backspace, Space, Enter, a prompt box and
  one key 0), `s_aMaxCountPerpage` {9, 9}, a step state `m_state` (0 radical stroke count,
  2 radicals listed, 1 remaining stroke count, 3 characters listed) driven by
  signalUpdate/signalSearchByStrokeCnt/signalSearchByRestCnt, the prompts "请输入部首画数：" /
  "请输入余画数：" as one unpickable entry, acceptByImeEngine() returning int, a keyWidget bar
  with per-step prompts, the radical's glyph kept in acPinyin, and the shift/caps cases
  (0x1020/0x1024) in mouseReleaseEvent with no keys for them (the vendor wrote the reset block
  in both branches; gcc cross-jumps them). Residue (commented): drawKeyPixmap (355 lines,
  register/spill), updateCandidatesBar (186; block placement and QStringList coalescing, case
  order 0, 2, 1, 3 the best of the 24), updateCandidateRegion (106; register allocation: the
  vendor loads the table address from a constant-pool word in .data.rel.ro, 8 bytes that ours
  lacks, which shifts .data/.got/.bss by 16), D0/D1 and HWReset (QStringList coalescing),
  slotSearchByStrokeCnt (s4/s5 and the ptParts .bss offset), initPics 6 lines, CheckClickArea
  8, InvertSelectArea 4, UnInvertSelectArea and toggleKey 2 (same source as wubi, where they
  are identical). Layout residue: function order, the .bss order (acPinyin, ptCurPart, ptParts)
  and the .rodata string order.
- **libnmime_gupinyin** (C: nmime_gupinyin.c, nmime_gupinyin.h; `-fno-unit-at-a-time`): the
  classical-Chinese (古汉语) pinyin lookup over $OPIEDIR/3rdParty/gupinyin.mb (format in the
  header: 544 9-byte entries at 0x42, a 6-byte spelling and a 24-bit candidate-list offset
  relative to 0x40; a 27-entry per-letter index is built at initialisation). `check`
  identical (dynamic, imports, symtab, sections; exports differ in one size); .rodata, .data
  and .data.rel.ro identical (including the constant-pool word holding &gupin_compare, which
  depends on the loop structure); .text the same total size only through the alignment
  padding. Identical: GUPIN_Uninitialise, GUPIN_ImeKeyApp, GUPIN_ResetStack (the last only
  shifted, 8 bytes). Residue (commented; strict diff lines on the exact vendor ranges, the
  statics having no vendor symbols): gupin_compare 160 vs 152 bytes, 22 lines (the loop
  constant 6 hoisted); gupin_search 1080 vs 1104 bytes, 128 lines (registers, scheduling and
  jump threading of the binary search); GUPIN_Initialise 1084 vs 1076 bytes, 38 lines (one
  register copy; the declaration order used is the best of the 720). `-fno-loop-optimize` fixes gupin_compare but
  makes GUPIN_ImeKeyApp and gupin_search worse (rejected). qemu-user harness (key sequences
  with Backspace, every spelling prefix, unknown spellings; 48514 lines): output identical to
  the vendor library.
- **libtouch-gupinyin** (ancientinput.{h,cpp}, ancientinputimpl.{h,cpp}; class ancientInput,
  name "GuHanYu", id 0x100, title 古汉; copy-paste of the pinyin plugin): `check` identical
  (dynamic, imports, symtab names, sections; exports differ in 5 sizes); 76/89 functions
  identical. Differences from pinyin found in the binary: GUPIN_* calls instead of NMIME_*,
  a 2048-byte acResult, no associations (slotUpdate empty, candidateClicked ends with
  `signalSearchByChar(0)` and slotSearchByChar only clears the spelling and candidates;
  m_bLianXiang is still tested but never set), no QCopChannel and no charFeedback,
  qcopReceive or screenFormatUpdate, initKeyEngine just GUPIN_Initialise(), the Impl
  destructor's `-----%s()` printf. Only the ancientchi (古汉语) dictionary enables the method
  (input-method mask 0x3910 includes 0x100); there it takes the "拼音" slot. Source forms the
  binary pins down: slotSearchByPinyin's switch needs case '0' first (two of the six orders
  are identical, the other four differ in 15 lines); releasePics sets `last` before the
  deletes. Residue (commented): drawKeyPixmap and acceptByImeEngine (the same as pinyin's),
  updateCandidatesBar 93 lines (QChar slots and QStringList coalescing), D0/D1 and HWReset
  (QStringList coalescing; which destructors match follows the include list: dropping the
  includes the pinyin code needed gave 76 instead of 75), CheckClickArea 8, initPics 6,
  toggleKey/Invert/UnInvertSelectArea/releasePics/updateCandidateRegion 2 each (operand
  order). Layout residue: function order, the acPinyin/acResult .bss order and the .rodata
  string order (16 bytes more padding; the file is 16 bytes larger).
- **libnmime_bihua** (C: nmime_bihua.c, nmime_bihua.h; `-fno-unit-at-a-time`): the
  stroke-count (笔画) lookup over $OPIEDIR/3rdParty/bihua.mb (format in the header: a 16-bit
  count N of stroke counts and N 16-bit list offsets, the first of which is the header
  size; the 3-byte character lists follow to the end of the file, which the engine stores
  after the N offsets). `check` identical (dynamic, imports, symtab, sections; exports differ
  in one size); .rodata and .data identical, .text the same size. Identical:
  bihua_getMaxStrokeCount; BIHUA_Uninitialize shifted only. Residue (commented):
  bihua_getCharsBufferSize 15 lines and BIHUA_GetCharsByStrokeCnt 24 (the vendor loads the
  next offset with a sign-extending `lh` before the start test and masks it afterwards;
  probes reproduce that only with a `short` source value, which then also changes the start
  load), BIHUA_Initialize 18 (`end = 0` scheduling, and the vendor addresses the last slot as
  &s_index[N - 1] + 2 bytes where every source form folds to &s_index[N]). A separate copy
  pointer in GetCharsByStrokeCnt took it from 89 to 24 lines. qemu-user harness (every stroke
  count 1..N+3, NULL buffers, the closed state, re-initialisation, private 0xff glyphs; 145
  lines): output identical to the vendor library.
- **libtouch-bihua** (bihinput.{h,cpp}, bihinputimpl.{h,cpp}; class bihInput, name "BiHua",
  id 0x1000): built in other trees than the rest: the RPATH names /home/np1500, the
  QValueList assert string /home/np2150 (VENDORQT in its Makefile). `check` identical
  (dynamic, imports, symtab names, sections; exports differ in 5 sizes); 77/89 functions
  identical. The vendor's source is a mixture that places it between wubi and bushou:
  wubi's function set, constructor, filter, show/hide and candidateClicked, and bushou's
  36-byte key entries, digit keypad and keypad code (releasePics, mouseReleaseEvent,
  leafCandidate, updateCandidateRegion, sendKeyEvent, callKeyInputWidget) — bushou is
  most likely a copy of this plugin. Found in the binary: 28 key entries (0 two rows high,
  Space 59 wide), a one-entry s_tKeymap_erect with toggled/enabled set, the gray picture
  shared (bushou's is not), acPinyin holding the digits typed (a leading 0 ignored),
  slotSearchByPinyin looking the count up (36 and more: the prompt again; an unused
  QPainter), slotUpdate showing "请输入笔画数:" as one unpickable entry, the bar's 笔画 title
  and "请输入汉字笔画数" prompt, digits (not letters) bringing up the bar, and a
  slotSearchByChar that nothing triggers. Source forms the binary pins down: the `>= 36`
  branch first, `box` taken before the QPainter, `key` stored before `enabled`, the
  QPainter of updateCandidatesBar after the page resets, `<qfile.h>` in the include list
  (76 -> 77 and fewer lines in the destructors). Residue (commented): drawKeyPixmap (394,
  pinyin's), updateCandidatesBar 113 and D0/D1/D2 59/51/48 (QStringList coalescing),
  updateCandidateRegion 106 (bushou's constant-pool word; .data.rel.ro 8 bytes short),
  CheckClickArea 8, initPics 6, Invert/UnInvertSelectArea and acceptByImeEngine2 4,
  toggleKey 2. Layout residue: function order, .bss and .rodata order.
- **libnmime_japan** (C: nmime_japan.c, nmime_japan.h; `-fno-unit-at-a-time`): romaji to
  kana. $OPIEDIR/3rdParty/Japan.txt is read whole into the exported ImeBuffer (5120 bytes):
  27 little-endian 16-bit offsets (the entries that start with the small-kana mark 0x05, then
  A..Z) and 14-byte entries (6 bytes of upper-case romaji, 8 bytes of GBK kana). JHImeKeyApp
  keeps up to 6 romaji in the engine and writes a status byte and text (0 still typing: the
  romaji; 1 a syllable: its kana). A doubled consonant is an entry whose text ends in the
  letter, which the engine types again. Shift (0x1020) adds the mark, 0x1003/0x1007 erase,
  and a romaji not in the table drops everything typed. `check` identical (dynamic, exports,
  imports, symtab, sections); .rodata and .data identical, .text the same size. InitImeBuff
  is identical. JHImeKeyApp residue (commented): 212 lines at the same size: the compare
  loop (the vendor steps two pointers; the index form is the only one found that reuses the
  first letter's register), the clear loop of a completed syllable, shared strcpy tails and
  register allocation. Source forms the binary pins down: the 14-byte entry copied byte by
  byte (a struct copy or memcpy gives lwl/swl), `s_len != 0` tested first for 0x1007/0x1003,
  and s_key stored before s_last. qemu-user harness (every table entry typed in lower and
  upper case, fixed mark/erase/doubled-consonant sequences, 40000 random keys including
  Shift, the erase keys and non-letters, re-initialisation; 43499 lines, plus runs with a
  missing and an oversized data file): output identical to the vendor library.
- **libtouch-japan** (japaninput.{h,cpp}, japaninputimpl.{h,cpp}; class japanInput, name
  "Japan", id 0x20; the bihua/pinyin member layout): `check` identical (dynamic, imports,
  symtab names, sections; exports differ in 6 sizes, the residue functions'); 77/89 functions
  identical. The plugin has no candidate row: each completed kana goes straight to the focus
  widget as an IM event (IMCompose + IMEnd; the letter left by a doubled consonant as an
  IMCompose only). The candidate code of the other plugins (slots, pages, the keyWidget
  bar) is still there but nothing reaches it (m_candList is never filled, m_keyWidget never
  created, m_skip never set). Found in the binary: two key tables (trans 43 entries, erect 46,
  450x144), s_aMaxCountPerpage {7,7}, a 1024-byte acResult, the candidate layout (x from 90
  up to 309, 8 apart), text at y+15 (+17 when down; a disabled key gets only its frame),
  Invert/UnInvertSelectArea skipping the page keys, and the 请输入日文拼音 prompt. Source forms
  the binary pins down: acceptByImeEngine/2's release path ends in `return key == Key_Shift`;
  filter returns FALSE for digits, Backspace, Space and Enter and hides the keyboard
  otherwise; slotSearchByPinyin's IMEnd uses a named `QString s("")`; `w += 8; x += w;` in
  the layout loops (updateCandidateRegion 233 -> 123 lines, leafCandidate 64 -> 23);
  updateCandidatesBar with signed n/i, the letter case first and m_pageEnd stored before
  m_pageStart (gcc 4.1 emits the two stores the other way round); the page-key test of
  Invert/UnInvertSelectArea as a separate `if`. Residue (commented): drawKeyPixmap 356
  (pinyin's), updateCandidateRegion 123 (bushou's constant-pool word: .data.rel.ro 8 bytes
  short, so .bss sits 16 bytes lower: 2 lines each in initPics and slotSearchByPinyin),
  D1/D2 105/97 and HWReset 38 (QStringList coalescing; the include list only moves it
  between D0, D1, D2 and HWReset), leafCandidate 23, CheckClickArea 8,
  toggleKey/Invert/UnInvertSelectArea 2 each (operand order). Layout residue: function and
  .rodata order; the file is 16 bytes smaller.
- **libnmime_korea** (C: nmime_korea.c, nmime_korea.h; `-fno-unit-at-a-time`; RPATH root
  /home/np1500): two-set (dubeolsik) keys to Hangul syllables. $OPIEDIR/3rdParty/
  Koe_input.bin is read whole into a 20480-byte buffer: 26 little-endian 16-bit list offsets
  (a..z) and 7-byte entries (5 bytes of keys, a UTF-16LE character), sorted without regard to
  case. Kor_keyProc keeps up to 5 keys; when a key does not extend the syllable it returns the
  finished one and starts the next, taking a final consonant along before a vowel. `check`
  identical but for one export size (Kor_keyProc); .rodata identical; the other functions
  identical. Kor_keyProc residue (commented): 226 lines, 0x444 bytes to 0x47c (register
  allocation, a shared strcpy tail). It keeps values in registers over the calls of the
  consonant test, so the vendor's compiler knew that function has no side effects; our source
  says so with `__attribute__((const))`, a stand-in for whatever the vendor wrote. qemu-user
  harness (62991 lines, plus runs with a missing and an oversized data file): output identical
  to the vendor library.
- **libtouch-korea** (korinput.{h,cpp}, korinputimpl.{h,cpp}; class korInput, name "Korean",
  id 0x40): `check` identical (dynamic, imports, symtab names, sections; exports differ in 5
  sizes, the residue functions'); 78/91 functions identical, .rodata and .data.rel.ro the same
  size, .text 32 bytes larger. The bar shows the syllable being typed as the only candidate;
  a finished one goes to the focus widget as IM events. Found in the binary: a third table,
  s_tKeymap_trans_diff (19 entries), with the codes of the keys that have no other letter with
  Shift: setUpBarsChars() (signal signalSetUpbars(bool)) disables them while Shift is on and
  puts them back from it; an own _gray picture for them (korea_{lower,upper}_{down,up,
  gray}.png); s_aMaxCountPerpage {1,1}. Source forms the binary pins down: trans declared
  before trans_diff, signalSetUpbars the first signal, `key` stored before `enabled` in
  setUpBarsChars, no `<qpe/resource.h>` in the include list (HWReset identical without it), and
  in mouseReleaseEvent a nested `if` for Space, the letter lower-cased in the key variable and
  one shared emit at the end (161 -> 130 lines). Residue (commented): drawKeyPixmap 351
  (pinyin's), mouseReleaseEvent 130 (s0/s1 swapped, the same size), D0/D1 88/71,
  slotSearchByPinyin 40 and updateCandidatesBar 20 (QStringList coalescing),
  updateCandidateRegion 38, leafCandidate 23, CheckClickArea 8, toggleKey/Invert/
  UnInvertSelectArea and initPics 2 each. Layout residue: function and .bss order.
- **libtouch-handpanal** (hwinput, hwwidget, hwinputimpl; classes HWinput and HWWidget, id
  0x10): `check` identical (dynamic, imports, symtab names, sections; exports differ in 4
  sizes); 119/138 functions identical. libchshw is linked with `LIBCHSHW=<vendor copy>`
  (default: the unpacked rootfs); its prototypes and context structure in chshw.h are ours,
  read off this plugin's calls. The first candidate is sent by itself when the next character
  is begun; a Chinese character picked brings up its associations (libnmime_pinyin's
  lianXiang.mb); a second key table is the full-screen layout. Residue (commented):
  drawKeyPixmap 144 (spills), D2 107, D0/D1 6/2, mouseReleaseEvent 75 and HWReset 20
  (QStringList coalescing), candidateClicked 21 (one load scheduled differently), CheckClickArea
  8, ShowHandWrite, initHanWang and qcopReceive 4 each, seven functions 2 each,
  HWinput::staticMetaObject 10 (scheduling in moc's output).
- **libtouch-mode** (touchmode.{h,cpp}, touchmodeImpl.{h,cpp}; classes touchModeFrame,
  touchModeFrameChn, touchModeFrameSpec; id 1): `check` identical (dynamic, imports, symtab
  names, sections; exports differ in 2 sizes); 158/179 functions identical. The bar the user
  sees: a column of five tabs (handwriting, A/1, Chinese, symbols, ★) and, for Chinese and ★,
  a second column; libimemodule loads this plugin first, and the frames load the keyboard
  plugins, one at a time, as their children. The applications drive it over QCop QPE/IME
  (show, hide, enable, the mask of accepted input methods, `swicthIME()`). The input-method
  ids are the bits of that mask: 1/2 engnum, 4 symbol, 8 pinyin, 0x10 handwriting, 0x20
  Japanese, 0x40 Korean, 0x80 Russian, 0x100 ancient pinyin, 0x800 wubi, 0x1000 strokes, 0x2000
  radicals. Source forms that the binary pins down: `InputMethod::releaseInterface()` as in
  the launcher (`newIM ? ext : plain`), which made the loaders and destructors identical; the
  `__LINE__` values of the vendor's messages are literal constants. Residue (commented):
  drawKeyPixmap 50 (block layout), Spec::switchIME 22 (registers), CheckClickArea 8 in each
  class, Spec::releasePics and Chn::switchIME 4, Frame::switchIME 1 (a repeated store), nine
  key searches 2 each (compare operands), getIdByDefRule and setInputMethods 2 each (only the
  address of s_wAvailableId). Layout residue: function and .data/.bss order.

### gcc 4.1 behaviour found on the way

- **Choices depend on the whole file.** Register allocation, scheduling and commutative
  operand order in one function change with the number of declarations and temporaries the
  compiler created before it (DECL_UID-keyed hash tables), i.e. with the headers and with the
  bodies of the functions gimplified earlier — in unit-at-a-time mode the later functions of
  the file. A probe: the moc file's `staticMetaObject` constants are named `C.<n>` from a
  per-file temporary counter. The vendor's first is C.227 (most touch-* plugins; symbol and
  specific have 217); ours was 215. `<qpe/qpeapplication.h>` in pinyinput.h gives exactly 227,
  and with it the destructors matched — so the vendor header included it. pinyinputimpl.cpp
  includes `<qcopchannel_qws.h>` only for the same reason (queryInterface's operand order;
  qfile.h, qdir.h, qtextstream.h or applnk.h do the same — the choice is a guess). Beyond
  that, the include list does not help: it moves functions both ways.
- **Emission order** (C++ is always unit-at-a-time in gcc 4.1: cp/lex.c forces it, so
  `-fno-unit-at-a-time` changes nothing): functions are emitted by `cgraph_expand_all_functions`
  in the reverse of `cgraph_postorder` (ipa.c), a depth-first walk up the *caller* edges that
  starts from each node of `cgraph_nodes` in turn, newest node first. Nodes are created in
  definition order while parsing; the called external functions get theirs later, when the
  bodies are analysed (last-defined function first), so they sit at the front of the list
  and pull their callers out early. A function that calls nothing outside the file stays at
  its definition place; the others move. `-fdump-ipa-cgraph` prints the node list and the
  caller edges ("Optimized callgraph"), and replaying the walk on it reproduces our .o order
  exactly. Small runs come out reversed: pinyinputimpl.cpp defines the destructor, inputMethod, resetState, name, caption in that
  order to get the vendor's caption, name, resetState, inputMethod, destructors. QGList::count
  (linkonce) still lands after release instead of before addRef. Unlike the C engine,
  `-fno-unit-at-a-time` does not give source order in C++ here.
- Source forms that the binary pins down: keymap walks are indexed (`m_pKeymap[i]`, the
  table reloaded each step), not pointer walks; initPics hoists the three shared pixmaps and
  resizes with `m_buffer.size() != size()` / `resize( size() )`; DrawCandidate tests
  `m_pageStart > 0` and `m_pageEnd + 1 >= count()` with a per-branch `T_NMSoftKeymap *k`;
  the mouse handlers are switches with a `KEY_CAND0 ... KEY_CAND0 + 10` case run; the
  updateCandidatesBar keyWidget branch returns early (not in libtouch-bushou, see below).

### Flow graph comparison (2026-12-23)

All 22 libraries of this directory were compared with `cfgx.py` (walks the flow graphs of both sides in step), the unexported
functions too. What it found:

- **libtouch-bushou `updateCandidatesBar`: a real fault, corrected.** With the keyWidget bar up, ours skipped
  `updateCandidateRegion()` and `DrawCandidate()`; the vendor does both in either case, unlike the other keyboards. The
  screenshots of step 3 had not shown it (the keyboard is hidden then). Not run in the VM again since.
- libtouch-mode `touchModeFrame::switchIME`: the vendor stores `m_pressedKey` twice with the same value.
- libnmime_bihua `BIHUA_Initialize`: the same address, reached as entry N-1 plus 2 bytes. All counts 1 to 69: same output.
- libnmime_japan `JHImeKeyApp`, and the unexported searches of libnmime_pinyin, _wubi and _gupinyin, and
  `NMIME_LianXiangImeApp`: the same tests laid out in another order, where the tool loses its place. Run against the
  vendor's under qemu-user, same output: japan every sequence of 4 letters and 3 million random keys, wubi 1.3
  million keys, gupinyin 1 million (every spelling of its table included), pinyin 531,758 key sequences and all 65,536 characters.

### Vendor quirks kept

- "ü" is the Latin-1 byte `"\xfc"` through `QString(const char *)` (not GBK).
- `slotSearchByPinyin(int)` is declared `int` and returns 0 (vendor slot signature).
- callKeyInputWidget passes `isPress = FALSE` to `keyWidget::filter()` for presses (the bar
  acts on releases).
- The F2 key toggles: `swicthIME()` (sic, the QCop message) when the method or the bar is
  visible, else `showInputMethod()`.
- The `pm[]` pixmaps of the keymap table are shared by all keys (released once).
- libnmime_bushou reads a radical entry's 24-bit offset as `*(unsigned int *)` at byte 3 of
  the entry, an unaligned `lw` that works only through the kernel's unaligned-access fixup
  (qemu-user raises SIGBUS). Other quirks there: a NULL output buffer is only reported, the
  character-list size is the distance to the next list only when the following entry is
  empty, and the messages keep their spelling.
- libnmime_gupinyin also reads its 24-bit offsets with an unaligned `lw`; the binary search
  probes `mid + 1` where `mid` may be uninitialised (harmless: no letter has exactly two
  entries); the first letter's index entry is taken to be at 'a'; the candidate buffer is
  left unchanged when a spelling is not found.
- libnmime_bihua: the lookup sizes its buffer 0x40 short and adds the 0x40 back; a failed
  index malloc closes the file but leaves the pointer set; a count with no characters takes
  the next count's offset as its end, without trying further.
- libnmime_japan: the file stays open when it is too large or a read fails; 0x1007 with
  nothing typed writes status 1 and then overwrites it; status 2 and the mark branch of the
  not-found path cannot be reached. libtouch-japan: m_skip is tested but never set; the
  pending romaji is not shown (completed kana appear in the field), except the letter left
  over from a doubled consonant, which stays there as composing (highlighted) text.
- libnmime_korea: the file stays open when it is too large or a read fails; 0x1003 writes the
  spelling without the NULL test the other keys have; a list runs on into the next one (only
  the last ends, at '\r'). libtouch-korea: a syllable sent with Space or a touch on the bar
  comes back in the bar when Shift redraws the keyboard (the result buffer is not cleared;
  typing on does not send it again, but by the source Space or the bar would); hiding the keyboard
  drops the syllable being typed; the hardware-key filter compares characters with key codes,
  so Backspace and Enter hide the keyboard and only Space does not.
- libtouch-handpanal: a missing recogniser dictionary is not noticed (fseek on a NULL FILE);
  buffers from `new[]` are freed with `delete`; ShowHandWrite(FALSE) acts only when the panel
  is already hidden; Backspace with a composed candidate empties the list and then reads its
  entry 0; hardware Backspace and Enter hide the keyboard; m_timer is stopped but never
  started.
- libtouch-mode: slotMenuClick() clears m_curIM through a pointer to a list node that
  releasing the plugin has removed; touchModeFrame's destructor skips every other record and
  does not release the interfaces; the second columns' records stay in the list until clear();
  the imename_special pictures' name is unused; a leftover test, switchTest() (sent by
  libtouch-russia for "TTTTTT"), makes the bar click a random tab every 200 ms.

## VM verification (step 2)

np1501 rootfs image copy with our libimemodule, libkeymode, libnmime_pinyin and
libtouch-pinyin written in (debugfs), compared with the unmodified image; the md5 of the four
files was checked in the guest. Fresh boot each run; 开放搜索 (open search) text field, F2,
中 → the pinyin keyboard. Two scenarios (23 + 24 screenshots each): typing n/ni (candidates),
nihao (no candidates), picking 你 then an association candidate (你看), zhong with paging
forward/back and a pick, shi with backspaces into the field, space, the ü key, hide, F2,
hardware keys into the keyWidget bar (l, i, 2 to pick, m, a, Backspace, 1), and switching to
部首/五笔/笔画/A/1 and back.

Result: all screenshots pixel-identical except a 2-pixel column at the text cursor in some
frames (blink phase; the column moves with the cursor position). qpe alive, no SIGSEGV in
dmesg, in all runs.

Wubi (step 3): image with our libimemodule, libkeymode, libnmime_pinyin, libtouch-pinyin,
libnmime_wubi and libtouch-wubi (md5 checked in the guest) against the unmodified image; 28
screenshots: 五笔 mode, g/gg, picks, wqiy (你), zz (查无此字) and xxx, a click on the
"no candidates" entry, backspaces, a, page arrows, ! , 。 ?, space, ee/eer, hide, hardware keys
w q 1 z z Backspace into the field, F2, Enter. Pixel-identical except the 1-pixel text-cursor
column (20 frames); qpe alive, no SIGSEGV.

Bushou (step 3): image with our libimemodule, libkeymode, libnmime_bushou and
libtouch-bushou (md5 checked in the guest) against the unmodified image; 32 screenshots: 部首
mode, 1 (one-stroke radicals), a radical pick (remaining-stroke prompt), 2 (characters), page
arrows, a character pick, 3, Backspace, 10, Backspaces back to step 0 and into the field, 2 +
third radical + 4 + pick, space, 111 (out of range), the unused key, 6 + pick + Backspace back
a step, hide, hardware 2 1 3 1 Backspace (into the field, the keyboard being hidden), F2, Enter.
Pixel-identical except the 1-pixel text-cursor column (17 frames); qpe alive, no SIGSEGV.

Gupinyin (step 3): image with our libimemodule, libkeymode, libnmime_gupinyin and
libtouch-gupinyin (md5 checked in the guest) against the unmodified image, run vendor, ours,
vendor; 32 screenshots from a fresh boot: 辞典 → 古汉语 (the keyboard comes up as 古汉), g/gu,
a pick, zh/zhong with page arrows and a pick, shi with backspaces into the field, v (no
spelling), aes, zhuangx (7 letters) and backspaces, a pick, space, hide, hardware keys x i 1 n
i Backspace (into the field, the keyboard being hidden), F2 x5, p a, Enter (the app's "not
found" dialog). Ours against the first vendor run: 22 identical, 10 differ only in the 1-pixel
text-cursor column; the two vendor runs differ from each other the same way (14 frames). qpe
alive, no SIGSEGV, in all three runs.

Bihua (step 3): image with our libimemodule, libkeymode, libnmime_bihua and libtouch-bihua
(md5 checked in the guest) against the unmodified image, run vendor, ours, vendor; 27
screenshots from a fresh boot: 开放搜索, F2, 中, 笔画 (prompt), 1 and a pick, 5 with the page
arrows and a pick, 12 and Backspaces into the field, a leading 0, 36 (prompt again), 35, 33,
34 (no characters) and a click on the empty slots, 9, space, hardware 7 with the keyboard up
(the keyWidget bar), 1 (a pick from the bar), 8, 2, 4, Backspace, F2, Enter. Ours against
the first vendor run: 21 identical, 6 differ only in the 1-pixel text-cursor column; the two
vendor runs differ from each other the same way (16 frames). qpe alive, no SIGSEGV, in all
three runs.

Japan (step 3): image with our libimemodule, libkeymode, libnmime_japan and libtouch-japan
(md5 checked in the guest) against the unmodified image. The ★ button (日语/韩语/俄语) is
enabled only when the text field's input-method mask has a bit of 0xe0; the 开放搜索 field's
has none, so the runs use the email application's SMTP account dialog (a plain QLineEdit,
default mask 0x3fff). Two scenarios, each from a fresh boot. First (18 screenshots): ka, kka,
nihonngo, Aa with following letters (small ぁ), Space, a pending k erased with Backspace,
Backspace into the field, 1 2 3, kyo, hide, F2 (which brings up the Korean keyboard, the
vendor's too), a hardware letter there. Run vendor, ours, vendor, ours, vendor: all frames
agree but for the 1-pixel text-cursor column (against the first vendor run: ours 15 and 8
frames, the other vendor runs 3 and 8). Second (13 screenshots): qq (っ and the composing q),
ka, L, Aa L, Space, a pending k and Enter, then hardware 1, Backspace, Space and Enter with
the Japanese keyboard up (passed on) and k (hides it): ours identical to the vendor in all 13.
qpe alive and no SIGSEGV where checked (one run of ours and one of the vendor's per scenario).
Not exercised: the erect (450x144) layout.

Korea (step 3): image with our libimemodule, libkeymode, libnmime_korea and libtouch-korea
(md5 checked in the guest) against the unmodified image, run vendor, ours, vendor; the same
SMTP field, ★, 韩语; 27 screenshots from a fresh boot: ㄱ, 가, 간, a vowel that takes the final
consonant along (가 sent, 나 begun), more consonants, Backspace on a typed key, Shift (grayed
keys), ㄲ and 까, Space with a syllable and without, 화 and a touch on the bar, Shift on and off,
a touch on a grayed key, 째, Enter, Backspace, 안녕, hardware Space, hardware 1 (hides), F2,
hardware Backspace (hides). Ours against the first vendor run: 22 identical, 5 differ only in
the 1-pixel text-cursor column; the second vendor run differs from the first the same way in 1
frame. qpe alive, no SIGSEGV, in all three runs.

Handwriting (step 3): image with our libimemodule, libkeymode, libnmime_pinyin and
libtouch-handpanal (md5 checked in the guest; the vendor's libchshw in all runs) against the
unmodified image, run vendor, ours, vendor; the SMTP field; 36 screenshots from a fresh boot,
the strokes sent as pen events: 一, 人, a pick, an association, page down/up, 十, Space with
candidates and without, Backspace, the letter, digit and symbol sets (A, 1, 一 for the dash),
Enter, full screen (十, pick, paging, Space, Backspace, digits) and back, hide, F2, hardware
Space and hardware 1 (hides). Ours against the first vendor
run: 21 identical, 12 differ only in the 1-pixel text-cursor column, 3 also in the candidates
(人 twice: the last one; A: M and K swapped in places 3 and 4). The second vendor run against
the first: 19, 13 and 4 (人 twice, 十: later candidates). So the recogniser's list does not
repeat from run to run for the same strokes, with the vendor's plugin either (probably the
number of pen samples; not looked into); the texts entered are the same in all three.
qpe alive, no SIGSEGV, in all three runs. Not exercised: the QCop messages of QPE/handwrite
other than hideFullScreenWidget().

Mode bar (step 3): image with our libimemodule, libkeymode and libtouch-mode (md5 checked in
the guest) against the unmodified image, run vendor, ours, vendor; the SMTP dialog; 43
screenshots from a fresh boot: F2, every tab, all four Chinese and all three special second-
column tabs, going back to a group (its last tab is kept), a tab pressed and released
elsewhere and on another tab (nothing happens), twelve F2 steps through all methods and round,
hide and F2, two other fields, the QCop messages hideInputMethod, imeUnableShow (showInputMethod
then does nothing), imeEnableShow and showInputMethod, and a field low on the screen (the bar
moves to the top), with F2 and a tab there. Ours against the first vendor run: 26 identical, 17
differ only in the 1-pixel text-cursor column; the second vendor run differs from the first
the same way in 19. qpe alive, no SIGSEGV, in all three runs. Not exercised: the 0x100 variant
(ancient pinyin in place of pinyin), switchTest(), a field whose mask disables tabs.

## Changes needed elsewhere (not made here)

- `opie-vendor/library/inputmethodinterface.h` lacks the vendor's `caption()` and `id()`
  virtuals (the vendor's copy has them, after `name()`); nminputmethod/include/qpe/ carries the
  vendor form meanwhile.
- `QWidget::event`'s symbol size in our libqte (2324) differs from the vendor's (2332); it
  shows in the plugin's dynamic symbol sizes only.
- `np1501/scripts/fdiff.sh` (commit 2942060, 2026-12-22 04:14) quotes `"$2"` in `norm()`:
  in address-range mode (`FD_ADDR1/FD_ADDR2="start end"`, used by symsweep.py and
  tools/dynsweep.py for local and stripped functions) mipsdis then gets the range as one
  argument and prints nothing ("no such symbol"); both sides are empty, the new `_ad[0]` line
  raises IndexError and fdiff reports `IDENTICAL`. Every address-range result since then is
  a false "identical" (here: imemodule 25/25, keymode 42/42, engines all identical). Fix:
  `$2` unquoted there (or split it), and fail when a side is empty. **Fixed in np1501
  7fc5ce7**; the figures in this file are from fixed runs.
