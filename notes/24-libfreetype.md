# libfreetype.so.6.3.8 reconstruction (NP1501, JZ4740, MIPS o32)

Vendor binary: `np1501/fullrootfs/mnt/ProgFS/qt-2.3.10/lib/libfreetype.so.6.3.8` (524,092
bytes, stripped; `libfreetype.so`, `.so.6` and `.so.6.3` are symlinks to it). SONAME
`libfreetype.so.6`, NEEDED `libz.so.1 libc.so.6`, no RPATH. Users: every Qt application, through
libqte's FreeType font factory (notes 18 "Who reads the .mtf files"). In practice it renders the
two HiFont MiniType fonts, HF_Song (`hfhei.mtf`) and HF_ZhiHei (`hfhei_zh.mtf`).

Source: `opie-vendor/noah-libs/libfreetype/` (Makefile; `make`, `make check`, `make fd F=sym`).

**Result: upstream FreeType 2.1.10, unmodified apart from one added module, plus the vendor's
`minitype` driver, reconstructed from disassembly.** The driver behaves exactly like the vendor's:
qemu-user output from all three .mtf fonts is byte-identical, and so are VM screenshots. 21 of its
34 functions compile to the vendor's code. The other 13 do not yet, see "Status of the minitype
code" below.

## Upstream

`freetype-2.1.10.tar.bz2` (savannah/nongnu FreeType releases), SHA256
`fed2ed148d7d105b95493c5e95561c8b05ee7909e00f828f036d8ed1be6a5e53`. Its detached signature
(`.sig`) verifies with Werner Lemberg's key, fingerprint `58E0 C111 E39F 5408 C5D3 EC76 C1A6
0EAC E707 FDA5`. The version is confirmed by `FT_Library_Version` (notes 18), and no
`FT_Select_Size` exists.

The tree is minimal: only the files the unix build of 2.1.10 reads (`include/`, `src/` of the
modules, `builds/unix/ftsystem.c`, `ftconfig.h`), unchanged, plus our Makefile:
- `include/freetype/config/ftmodule.h`: the vendor added `FT_USE_MODULE(mt_driver_class)` as the
  last entry (commented). The module list is otherwise upstream's default: truetype, type1, cff,
  cid, pfr, type42, winfonts, pcf, bdf, autofit, psaux, pshinter, raster, smooth, gzip and lzw.
  `FT_Get_Module` resolves `minitype`.
- `builds/unix/ftconfig.h`: configure output of `ftconfig.in` for this target. The library uses
  the system zlib (`-DFT_CONFIG_OPTION_SYSTEM_ZLIB`, libz NEEDED) and the mmap-based
  `builds/unix/ftsystem.c` (mmap is imported).
- Compile: as the upstream unix build with a cross CC, `gcc -c -g -O2 -fPIC -DPIC
  -DFT_CONFIG_OPTION_SYSTEM_ZLIB -DDARWIN_NO_CARBON "-DFT_CONFIG_CONFIG_H=<ftconfig.h>"`,
  one object per module. Link: `gcc -shared <objs> -lz -Wl,-soname,libfreetype.so.6`. The objects
  are in upstream's order (base, then the modules sorted by directory), which puts
  `src/minitype` between lzw and otvalid, as in the vendor's `.text`.

## Verification

Disassembly level:
- `make check`: NEEDED/SONAME/RPATH, exports and imports are identical.
- Strict sweep over the 278 exported functions: 269 identical. The 9 others are minitype
  functions (below), plus `FT_Raccess_Guess`. Its code is identical, but one address lands
  differently because our `.data.rel.ro` is one word short: the vendor keeps a static
  function-pointer variable there (`mt_byte_getter`, see below), and in our build gcc folded it
  away.
- The upstream objects therefore match. Section-level byte identity is not reached, because the
  minitype `.text` differs in size and code.

Behaviour (qemu-user, `qemu-mipsel -L fullrootfs`): a harness (not committed; scratch tool)
dumps, through a given libfreetype:
- the face fields and the cmap (`FT_Get_Char_Index` for every code point up to U+2FFFF, plus
  `FT_Get_First_Char`/`FT_Get_Next_Char`);
- per pixel size and glyph: `FT_Load_Glyph` with 5 flag sets (default, NO_HINTING, NO_BITMAP,
  both, NO_SCALE), with the error code, metrics, advances, the raw outline (contours, points,
  tags) or the embedded bitmap;
- `FT_Render_Glyph` in normal and mono mode, then the driver's `do_hinting` service and the
  bitmap after it. In 2.1.10, `FT_Get_Module_Interface` has no service argument, so the harness
  calls the module class's `get_interface(module, "do_hinting")`. Nothing on the device uses
  this service (no other binary references it).

Run on all three .mtf files (HF_Song a3 and a2, HF_ZhiHei): every glyph at 20 px, and every
37th glyph at 12, 16, 24, 9, 13, 32, 48 and 100 px (12/16/24 include the Song embedded bitmaps).
The vendor library and ours produce byte-identical output, about 900 MB per library, covering
12.7-17.8 million outline points per font at 20 px.

VM (vendor rootfs, fresh overlay, 2026-12-21): SciCal, whose display font (`Helvetica` 32 bold)
Qt/Embedded matches to HF_Song outlines, was started three times in one session with
`LD_LIBRARY_PATH` pointing first at the vendor library, then ours, then the vendor's again, in
the environment of the running `qpe`. `/proc/<pid>/maps` showed the intended library and the
mapped Song .mtf. The start screen and the display after typing `123456789.0` are
byte-identical between ours and the vendor runs. The only difference is the blinking text
cursor, which also differs between the two vendor runs.

Not covered by any test: glyph data format 4 and classes with `indexed == 0` (the sub-font
lookup). None of the shipped fonts uses them: all `glyf` classes are format 0 or 1, and all are
indexed. Format 4 reads its records with unaligned 32-bit loads (bitfield structs). On the
device the kernel fixes those up, while qemu-user raises SIGBUS. These paths are checked against
the disassembly only.

## The minitype driver

`src/minitype/minitype.c` and `mttypes.h`. The exported names (`mt_driver_class`,
`mt_cmap_class`, `mri`, `MTF_Parser_File`, `mtf_load_font`, `mt_face_init`, `MT_Load_Glyph`,
`MT_Load_EmbeddedGlyph`, `MT_do_hinting`, `get_glyph`, `get_glyph_index_by_encode`,
`get_embeded_index_by_glyph_index`, `new_*`/`free_*`, `mt_size_*`, `mt_driver_*`) are the
vendor's. The file, static function, structure and field names are ours. About 19 KB of code.

Pipeline:
- `mtf_load_font` → `MTF_Parser_File` reads the table directory and the tables (info, head,
  glyf, cmap, cbox, lsbw, ebdt, ebct, hint; notes 18 has the container format), one inlined
  loader per table. A failed read makes it return 1, because the vendor assigns the comparison
  instead of the error code (`RE:`). Missing `info`, `head` or `cmap` tables are an invalid file;
  the others are optional.
- `mt_face_init`: fixed metrics (256 units/EM, ascender 220, descender -36, height 294,
  underline -22/12, bbox 0,-36..256,220). The family name comes from the info name record,
  style "Regular", one Unicode cmap (`mt_cmap_class`). Glyph indices are the font's plus 4, and
  `char_next` stops at U+9FFF.
- `mt_load_glyph` (the driver's load_glyph): unless `FT_LOAD_NO_BITMAP`, tries
  `MT_Load_EmbeddedGlyph` (ebdt/ebct strikes at their pixel size). On "not found", and if the
  font has `glyf` classes, it calls `MT_Load_Glyph`, which builds the outline in font units
  with `get_glyph` and scales it into the glyph loader.
- `get_glyph`: finds the glyph's class (`head`), the matching `glyf` class, and from the class
  data header the index, component, stroke and part tables. If no `glyf` class matches, the
  vendor uses the first one with the in-class index reset to 0 (`RE:`). The glyph box comes
  from `cbox`; the class size is stored as the advance and then overwritten with 256 (`RE:`).
  Then per format:
  - 1: a part list. Its 3-byte offsets and counts are permuted inside 64-byte blocks by the
    `mri` table, except in the last partial block.
  - 0: index records naming a group of components in the component table, each with its own
    scale, offset and point scales (1/64), or one component with the record's own values.
  - 4: header and per-sub-font bitfield words.

  Each component is decoded by `mt_decode_glyph`. Finally the `lsbw` table shifts the points
  by the left side bearing and sets the advance.
- `mt_decode_glyph` (2,900 bytes in the vendor's build): a component is a skeleton of points (signed bytes
  scaled by xscale/yscale /128), each with 0-3 control points. Special points can be adjusted
  by the component's dx/dy, chosen by a type byte through three jump tables. Several types add
  dx to y or dy to x; this is kept literally (`RE:`). Strokes then run along the skeleton and
  back: each gives a start and end point around a skeleton point plus optional extra points.
  They become line or conic segments (`mt_add_lines`/`mt_add_conics` → `mt_add_point`, origin
  at the em-box centre, x shifted by the box's xMin). The contour is closed at the last point,
  or at the first stroke's start.
- `MT_do_hinting` adjusts the rendered bitmap from the `hint` table records of the glyph's
  class.

Structure facts that the code generation shows, kept in the reconstruction:
- The glyph record has an outline sub-record at offset 12 (counts, size, points, tags,
  contours, box), accessed through a pointer in `mt_add_point`. Its width and height are
  `FT_UInt`, so they cannot alias `FT_Pos`. `cbox` entries are copied as a struct.
- The format 0 component loop calls the byte getter through a static function pointer (the
  vendor's `.data.rel.ro` word holding `mt_get_byte`).
- gcc 4.1 orders commutative operands by SSA version numbers, so struct shapes change the code
  of unrelated functions. For example, a nested table sub-record flips one `addu` in
  `mt_add_point`. The table pointers are therefore kept flat. More generally, operand order and
  register choice depend on the global declaration numbering (DECL_UID), so editing one function
  can flip an operand pair in another.
- Return types decide the block layout. This gcc predicts that a path returning a negative
  constant is not taken, but one returning another constant (not 0 or 1) is taken. It marks the
  edge into the block that owns that return. The vendor's layout fits `FT_ULong` errors in
  `MTF_Parser_File` and its table loaders, and in `get_glyph` and
  `get_glyph_index_by_encode`, so the `MT_Err_*` codes are positive there. `MT_Load_Glyph` and
  `MT_Load_EmbeddedGlyph` return `FT_Error`.
- `MTF_Parser_File` has a separate loader for every table, including `info`, `head` and
  `hint`: the error constants pass through each loader's return value (copied into the
  parser's error once), and the parser's own prediction depends on it.
- `mt_decode_glyph` reads its byte stream through an `FT_Char` pointer (the vendor's code has no
  unsigned byte load at all), and its stroke loop is `while ( j != 0 || dir != -1 )` with the
  contour closed after the loop. With `for (;;)` and a `return` inside, the RTL PRE pass places
  a hoisted address after the loop's start note. The old RTL loop optimizer then rejects the
  loop and does not keep `&points[j]` as a pointer stepped with `j`, which the vendor's code
  does.
- The stack slots of spilled locals follow their declaration order (gcc allocates them in
  reverse), so `mt_decode_glyph` declares its locals in the order that gives the vendor's
  slots (`RE:` comment). Slots of compiler temporaries follow gcc's internal expression hash
  table, whose size depends on the function's instruction count. Those settle only when the
  rest of the function matches.

## Status of the minitype code (strict per-function diff, disassembly)

- Identical (24): mt_get_value, mt_do_hinting_service, mt_get_byte, mt_cmap_init/done/
  char_index/char_next, mt_driver_init/done, mt_size_init/done/reset, mt_set_char_sizes,
  free_glyph_slot, free_font_record, mt_face_done, new_glyph_slot, new_font_record,
  mt_add_lines, mt_add_conics, mt_face_init, mtf_load_font, mt_load_glyph and
  mt_get_interface. In some of them only addresses that follow from the layout differ (the
  `gp` setup, a string, a static function).
- Same instructions and control flow, differing only in operand order or register choice
  (4): mt_add_point (one `addu`), MT_do_hinting (one `beq`), get_embeded_index_by_glyph_index
  and mt_get_range (registers). These follow the declaration numbering (above) and are left
  for a final pass.
- Not identical yet (6), counted as differing lines of a register-masked compare:
  get_glyph_index_by_encode (18: loop induction variables), MT_Load_EmbeddedGlyph (35: store
  order, placement of one call block), MT_Load_Glyph (12: induction variables of the first point
  loop), mt_decode_glyph (184 of about 725 instructions: register allocation, two stack
  slots), MTF_Parser_File (439 of about 1,100 instructions) and get_glyph (644). The last two
  differ in block layout and register allocation.

These 10 functions are covered by the behaviour tests above, except for the format 4 and
non-indexed paths of `get_glyph` and the table-missing paths of `MTF_Parser_File`. Byte
matching is in progress (the goal is identical code for all of them), function by function
with `make fd F=<sym>` (exported) or a per-function compare of the static ones.

A correction found this way: the vendor's parser rejects a font without a `head` table. An
earlier version of the reconstruction used the last table instead. That path is not exercised
by the firmware fonts.
