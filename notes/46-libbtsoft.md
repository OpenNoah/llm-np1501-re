# libbtsoft.so reconstruction (NP1501, JZ4740, MIPS o32)

Vendor binary: `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libbtsoft.so` (= `libbtsoft.2.0.0.so`,
1,171,412 bytes, stripped). SONAME `libclucene.so.0`, RPATH
`/opt/mipseltools-gcc4-lnx26/mipsel-linux/lib`, NEEDED libstdc++, libm, libc, libgcc_s. It is the
search engine of the 搜学 book packs (`*.ssl`). HandBookcase, ChineseSearch, WikipediaSearch, WDJK
and GDK name it, and so do libqview and libtutorship; it is loaded with dlopen
(noah-apps/nk2public/src/nk2noh.cpp).

Source: `opie-vendor/noah-libs/libbtsoft/`: the vendor's own classes, patches for the upstream
sources and a Makefile (`make`, `make host`, `check`, `fd F=sym`, `tests`).
The upstream library sources are in `upstream/clucene-0.9.10`, unmodified; the build patches a copy.

**Result (2026-12-23): CLucene 0.9.10 with vendor changes. 2056 of 2130 exported functions
strictly identical, all 979 data symbols equal, `make check` identical. The vendor library, our
MIPS build and the x86-64 build give the same results in 1898 searches on 13 real packs.**

## Upstream

- `clucene-0.9.10.tar.gz` (8 Nov 2005), SourceForge project clucene. SHA256
  `85fcc9f3ddf2135254f5a915b6b7534cd1c3e14ee0496e3177f1256c6235fc92` (of the downloaded file;
  not checked against a published sum).
- Licence: LGPL 2.1 or Apache 2.0, at the user's choice (COPYING, APACHE.license).
- `configure` is not run: the release has a generated `clucene-config.h`, and the vendor used it.
- Flags `-g -O2 -fPIC -DPIC`; the link line is libtool's (`-lstdc++ -lm -lc -lgcc_s`).
- Plain 0.9.10 already had 1966 of the 2059 functions it shares with the vendor identical.
- The StandardTokenizer is the later one of CLucene 0.9.16a, changed again by the vendor. Patch 01
  therefore contains upstream lines of 0.9.16a (same licence).
- Vendor bug, kept: the tokenizer does not set the start of a Chinese character, so such a token
  carries the start offset of the last word (`Token::startOffset`). Ours set it until 2026-12-23.

## What the vendor changed (patches/)

- 01 tokenizer: words up to 900 characters (was 255); own character classes: each CJK character is
  a token, letters, digits and formula signs make words, punctuation is skipped; a decimal point
  after a digit becomes "dot" (1.5 is indexed as 1dot5); a dot after a letter ends the word. The
  stop word list is replaced by three dummies, so "the" and "of" can be found.
- 02 query lexer: no operators or wildcards, a term ends only at a space. AND, OR and NOT are
  written OZZ (or &&), PY (or ||) and SZU.
- 03 hits: `Hits::doc()` returns the number in the field docNu instead of the document; scoring
  stops after 10001 documents.
- 04 `CompoundFileReader::close()` only deletes its stream (it would be closed twice).
- 05 is ours: `float_t` is double with the vendor's libc and float on x86-64. Without the patch the
  scores are rounded differently and hits with nearly equal scores change places (seen in one of
  the 1898 searches). No effect on the MIPS code.

## The vendor's part

- `create()` / `destroy()`: C entry points. `create()` has the integrity check of the VL* apps
  and HandBookcase (syscall 4322, same 48-byte blocks); ours is compiled for MIPS only.
- `read_zip` (interface `SearchQuestion`): `Search(file, text, mode, type, status)` and
  `NextResult(offset, size)`. Mode 0 searches the titles (field zsd), type '1'..'6' limits it
  (field nandu); mode 1 searches the contents: English words as one phrase query with slop 200,
  the rest through the query parser. status: 10001 cannot open, 10005 nothing found, 10006 bad
  arguments or blank text.
- `TcharAnalyzer`: takes the English words out of the text, skips `<tag>...</tag>`, joins the rest
  with OZZ.
- `ZIPDirectory`: the index in the pack as a read-only CLucene directory. The last 20 bytes of a
  pack are offset and size of `_0.cfs`, offset and size of `segments`, and the index size (32 bits
  each). Nothing is compressed in spite of the name.

Vendor bugs kept, commented in the source: the term count is not reset between searches and the
previous FILE is overwritten, so a second search with the same engine leaks or crashes (the callers
make a new engine each time; both libraries crash in the same way); a wrong mode leaves directory
and searcher allocated; paths are copied into 256/260 bytes without a check; a pack with more than
320000 topics ends the program.

## Verification

- `make check`: NEEDED, SONAME, RPATH, exports, imports identical. .data, .bss, .got, .data.rel.ro
  have the vendor's size; .text is 0x50 and .rodata 0x18 longer.
- Strict sweep: 2056/2130 identical. The other 74:
  - Vendor's part, 5 functions: isMath 12 lines, analyzer 6, Search 4,
    openFile 2, ~Lexer 25 (deleting destructor). Register, operand order, delay slot or the place of
    a shared tail; read line by line.
  - Upstream code the vendor did not change, 69 functions, most with 2 to 6 lines of operand
    order. The larger ones (MultiSearcher::_search 173, two std::map inserts 118, MultiTermEnum::next
    100, ...) are the inlined heap of PriorityQueue, loop addressing and turned loops. Cross-checked
    with refcheck (calls, strings, constants: only induction-variable constants and duplicated blocks
    differ) and with the counts of the floating point compares (no difference). The two map inserts
    were not read line by line.
- Search test (`tests/btsearch.cpp`, `tests/queries.txt`): 146 queries on each of the 13 packs of
  the firmware that have an index: titles and contents, types, Chinese, English, mixed, numbers,
  formulas, tags, operators, very long and blank texts. 318 with hits, 1502 without (10005), 78 bad
  (10006). Count, status and every offset and size are the same, in the same order, for the vendor's
  library and ours (qemu-user) and for x86-64. A missing file (10001) and one pack of another format
  give the same output too. An x86-64 build with ASAN and UBSAN reports nothing.
- `create()` is not run in this test (its syscall exists only on the device); its code is identical.
- Not tested: the x86-64 library inside a program, and the write side of CLucene (indexing), which
  the vendor's programs do not use through this library.

## x86-64

Works. The pack is read with 32-bit integers, wchar_t has 32 bits on both systems, and the index
format has fixed widths. Two changes were needed: `float_t` (above) and the return type of
`Search()`, which is long on 64-bit systems because the callers read an unsigned long.
