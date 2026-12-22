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
  links the rootfs copy at build time (not committed); the final handling is the user's
  decision.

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
  nmime_search and NMIME_LianXiangImeApp (loop shape and registers; the vendor's
  LianXiangImeApp loads two addresses from an 8-byte .data.rel.ro constant pool that no source
  form reproduced, so that section is missing and the later ones shift). qemu-user harness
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
  register/spill), updateCandidatesBar (242; block placement and QStringList coalescing, case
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
  updateCandidatesBar keyWidget branch returns early.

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

## Changes needed elsewhere (not made here)

- `opie-vendor/library/inputmethodinterface.h` lacks the vendor's `caption()` and `id()`
  virtuals (the vendor's copy has them, after `name()`); nminputmethod/include/qpe/ carries the
  vendor form meanwhile.
- `QWidget::event`'s symbol size in our libqte (2324) differs from the vendor's (2332); it
  shows in the plugin's dynamic symbol sizes only.
- libchshw: decision pending (see above).
- `np1501/scripts/fdiff.sh` (commit 2942060, 2026-12-22 04:14) quotes `"$2"` in `norm()`:
  in address-range mode (`FD_ADDR1/FD_ADDR2="start end"`, used by symsweep.py and
  tools/dynsweep.py for local and stripped functions) mipsdis then gets the range as one
  argument and prints nothing ("no such symbol"); both sides are empty, the new `_ad[0]` line
  raises IndexError and fdiff reports `IDENTICAL`. Every address-range result since then is
  a false "identical" (here: imemodule 25/25, keymode 42/42, engines all identical). Fix:
  `$2` unquoted there (or split it), and fail when a side is empty. **Fixed in np1501
  7fc5ce7**; the figures in this file are from fixed runs.
