# 18 — Fonts: the firmware's font set, HiFont MiniType, conversion to TrueType

Status 2026-12-20: the two HiFont MiniType fonts (HF_Song 汉风宋体, HF_ZhiHei 汉风直黑体) and
the unused older Song revision convert to standard TrueType. The converted fonts verify
**identical** to the originals: outlines, character map, metrics and every embedded bitmap,
read through the host FreeType 2.13 versus the vendor FreeType 2.1.10.
Tools: [`../scripts/fonts/`](../scripts/fonts/) (`convert.sh`, `mtfdump.c`, `mtf2ttf.py`,
`verify.py`, README). The fonts are commercial, so only the scripts are committed; the `.ttf`
files are built locally from the firmware.

## The font directory

`/mnt/ProgFS/qt-2.3.10/lib/fonts` (= `$QTDIR/lib/fonts`; all files dated 2010-11-02):

| file(s) | format | in `fontdir` as | notes |
| --- | --- | --- | --- |
| `hfhei.mtf` → `hifont_song_gb18030_WT_noah_ebx_s121624_a3_jm.mtf` (5.9 MB) | HiFont MiniType | `HF_Song hfhei.mtf FT n 50 0 us` | 汉风宋体; scalable, 12/16/24 px bitmaps |
| `hfhei_zh.mtf` → `hifont_zhihei_gb18030_noah_a1_jm.mtf` (1.3 MB) | HiFont MiniType | `HF_ZhiHei hfhei_zh.mtf FT n 50 0 us` | 汉风直黑体; outlines only |
| `hifont_song_..._a2_jm.mtf` (5.9 MB) | HiFont MiniType | — | an earlier Song revision; not referenced |
| `noah_{12,16,24}{,_I,_B}.bdf` | X11 BDF, ISO10646 | `noah noah_12.bdf BDF n 50 120 u` etc. (regular, italic `y`, bold 75) | family "Chinese Character"; 24,729 / 64,260 / 27,031 glyphs at 12 / 16 / 24 px |
| `noah_{120,160,240}_{50,50i,75}.qpf` | Qt/Embedded pre-rendered font | — | the same noah sizes pre-rendered (Qt 2 QWS names them `family_size_weight[i].qpf`) |
| `simsun_{130,150,170}_50.qpf` | pre-rendered | — | SimSun at 13/15/17 pt |
| `Desk_top_.ini` | 8 bytes, `2003-1-7` | — | a stray file |

`fontdir` keeps a commented-out `zysong.ttf` line from the stock Qtopia setup. The `.mtf` symlinks
are part of the firmware image (the names `hfhei`/`hfhei_zh` are what `fontdir` uses; `hfhei` is
the Song font despite its name).

`QApplication::font()` falls back to `QFont("noah", 16)` (notes 05). The noah bitmap fonts serve
the common 12/16/24 px sizes; in the noah-port work, Qt/Embedded's font matching was seen to
pick HF_Song for large requests (about 27 px and up, e.g. SciCal's `Helvetica` 32 bold
display). HF_ZhiHei was not seen in use.

## Who reads the .mtf files

- libqte's FreeType font factory (`kernel/qfontfactoryttf_qws.cpp`, `QFontFactoryFT`, built
  in: see notes 04/05) opens every `FT` line of `fontdir` with `FT_New_Face`. libqte itself does
  not list libfreetype as NEEDED: its `FT_*` references are resolved by the `libfreetype.so.6`
  that each application links (rmanager, engspirit, ...).
- The device has two FreeTypes. `/usr/lib/libfreetype.so.6.3.16` is FreeType 2.3.5 and cannot
  open MiniType ("Error 2 opening face"). `$QTDIR/lib/libfreetype.so.6.3.8` is the vendor's
  **FreeType 2.1.10** (`FT_Library_Version`; it has no `FT_Select_Size`), with all the usual
  modules (truetype, type1, cff, cid, pfr, type42, winfonts, pcf, bdf, autofit, psaux,
  pshinter, raster, smooth) plus a vendor driver **`minitype`** (the strings `MiniType`,
  `minitype`, `MobiType`, `mobitype`). The start-up scripts put `$QTDIR/lib` before `/usr/lib`
  in `LD_LIBRARY_PATH`, so applications get 6.3.8. Our `qt-2.3.10/lib/libfreetype.so.6.3.8` is
  byte-identical to the vendor's.
- Driver functions (exported): `mt_driver_class`, `mt_driver_init/done`, `mt_face_init` (432 B)
  / `mt_face_done`, `mt_size_init/reset/done`, `mtf_load_font` (116 B), `MTF_Parser_File`
  (4,504 B), `MT_Load_Glyph` and `MT_Load_EmbeddedGlyph` (1,020 B each), `MT_do_hinting` (784 B),
  `mt_cmap_class`. The conversion does not need its internals; the driver has since been
  reconstructed (notes 24).

## The MiniType format (as far as the conversion needed it)

Container (little-endian):

```
u32 version 0x00010000; u16 number of tables (Song 8, ZhiHei 5); "MiniType" (8 bytes)
per table, from offset 16: char tag[4]; u32 0; u32 offset; u32 length
```

| table | Song a3: offset, length | ZhiHei: offset, length | contents |
| --- | --- | --- | --- |
| `info` | 0x90, 152 | 0x60, 152 | [0:8] build date (20081128 / 20080616), [8:24] charset "GB18030", two u32 1, [36:100] copyright ("(c) Copyright Hifont System Corp. 2005-2008" / "HiFont ... 2005-2007"), u32 5000, [104:120] English name (`hifont_song` / `hifont_zhihei`), [120:152] UTF-16LE Chinese name (汉风宋体 / 汉风直黑体) |
| `head` | 0x128, 80 | 0xf8, 68 | u32 version, u32 number of glyphs (Song 52,785 / ZhiHei 28,684), then per glyph class {u16 class, u16 5000, u32 first, u32 last glyph} |
| `cmap` | 0x178, 101,372 | 0x13c, 4,524 | one subtable tagged format 12, with HiFont's own group layout (not standard format 12) |
| `glyf` | 0x18d74, 1,459,824 | 0x12e8, 1,269,492 | a class table {class, 8, 256, 256, 5000, ...}, then the encoded outlines |
| `cbox` | 0x17d3e4, 16,744 | 0x1371dc, 1,868 | bounding boxes |
| `lsbw` | 0x18154c, 972 | — | side bearings / widths |
| `ebdt` | 0x181918, 4,350,385 | — | embedded bitmaps |
| `ebct` | 0x5a7ac9, 18,950 | — | the bitmaps' index (3 strikes) |

Glyph classes (Song a3): 999 (glyphs 0-2087), 1000 (2088-2278), 1001 (2279-3790), 1002
(3791-3792), 2000 (3793-32830, the CJK block). ZhiHei: 1000/1001/1002/2000 for 0-28683. The
internal encodings of `cmap`, `glyf`, `cbox`, `lsbw`, `ebdt` and `ebct` are not decoded.

What the vendor FreeType reports (both fonts): units_per_EM 256, ascender 220, descender -36,
height 294, bbox (0,-36)-(256,220), face flags 0x11 (scalable, horizontal), one charmap
(platform 3, encoding 1, Unicode), style "Regular", family = the English name.

## Behaviour found while dumping

- **No unscaled loads.** `FT_LOAD_NO_SCALE` returns outlines whose points are all (0,0) and
  zero metrics. Scaled loads work. At 8 × units_per_EM = 2048 px per em, unhinted, every
  coordinate and advance is an exact multiple of 512 (one font unit in 26.6), so the dump is
  lossless (0 inexact values in all three fonts). Hinting changes nothing at that size.
- **Outlines are TrueType-style:** on-curve and conic (quadratic) points only, no cubics, so
  they go into a TrueType `glyf` unchanged. Some contours repeat a point (zero-length segments);
  kept as they are.
- **Embedded bitmaps (Song only):** not listed as fixed sizes (`num_fixed_sizes` 0). The driver
  returns them from `FT_Load_Glyph` when the pixel size is exactly 12, 16 or 24 (`s121624` in
  the file name), and outlines at every other size. They are 8-bit grey buffers holding only 0
  and 255, i.e. 1-bit art. Their advances are narrower than the outlines' (中: 11/13/21 px
  against 12/16/24). Counts: 23,717 at 12 px, 43,202 at 16 px, 26,019 at 24 px.
- **Bitmap-only glyphs:** Song's glyphs from 32,835 up (19,950, past the outline classes) have
  no outline. Loading them fails with error -65536 at any size except a bitmap size that has
  them (16 px: 18,297 of them; 24 px: 2,849; 12 px: 586). They hold Latin extensions, symbols,
  CJK punctuation and Hangul. On the device these characters appear only at the bitmap sizes.
  A few low glyphs (e.g. 1430, 2460) also have an empty outline but bitmaps.
- **The cmap iterator is incomplete.** `FT_Get_First_Char`/`FT_Get_Next_Char` return 33,131
  characters for Song, but `FT_Get_Char_Index` over every code point finds 50,802: all of
  Hangul (U+AC00 → glyph 37517, a 16 px bitmap glyph) and more are missing from the iteration.
  ZhiHei: 28,628 characters. The dump scans 0..0x10FFFF (about 4 minutes per font under qemu).
- **Dangling cmap entries:** both Song revisions map U+FFED, U+FFEE, U+FFFC and U+FFFD to glyph
  ids just past the last glyph (52,785-52,788 for a3). The device cannot draw them; the
  conversion drops them.
- a2 against a3: 51,987 glyphs (32,029 outlines) and 50,004 cmap entries; the bitmap strikes are
  the same size.

## The conversion

`bash np1501/scripts/fonts/convert.sh [OUTDIR]` (default `<repo root>/build/mtf-fonts`; about 10
minutes for all three fonts):

1. `mtfdump.c` is built for MIPS against the vendor libfreetype and run with `qemu-mipsel` on the
   extracted firmware. It writes a binary dump: metrics, names, the full cmap (by lookup), every
   glyph's contours/points/tags/advance in font units, and the bitmaps at the sizes given.
2. `mtf2ttf.py` (fontTools) builds the TrueType font:
   - `glyf` from the contours (upem 256, as in the original; no hinting instructions);
   - `hmtx` with the outline advances; bitmap-only glyphs get the advance of their largest
     strike, scaled to units (the original reports 0 for them);
   - `cmap` formats 4 and 12;
   - `hhea`/`OS/2`: ascender 220, descender -36, line gap 38 (height 294), GB2312 code page,
     Unicode ranges recalculated, fsType 0;
   - `name`: family = the `fontdir` name (HF_Song / HF_ZhiHei), plus the Chinese name in
     Windows language 0x804, HiFont's copyright string, version "1.<build date>";
   - `EBLC`/`EBDT`: one 1-bit strike per bitmap size, image format 7 (big metrics, bit-aligned),
     index subtables format 1 per run of consecutive glyph ids. FreeType and Windows use them at
     exactly 12/16/24 px, as the device does.
3. Verification: the same `mtfdump.c`, compiled natively against the host libfreetype (2.13.3,
   with the repo's freetype-2.10.0 headers; only public, ABI-stable fields are used), dumps the
   converted `.ttf`. `verify.py` compares the two dumps.

Results (2026-12-20):

| output | glyphs | outlines | characters | strikes (12/16/24 px) | size | verify |
| --- | --- | --- | --- | --- | --- | --- |
| `HF_Song.ttf` (a3) | 52,785 | 32,827 | 50,798 | 23,717 / 43,202 / 26,019 | 15.3 MB | IDENTICAL |
| `HF_ZhiHei.ttf` | 28,684 | 28,684 | 28,628 | — | 7.4 MB | IDENTICAL |
| `HF_Song-a2.ttf` | 51,987 | 32,029 | 50,000 | 23,717 / 43,202 / 26,019 | 15.0 MB | IDENTICAL |

"IDENTICAL" covers metrics, the whole character map (apart from the 4 dangling entries), every
outline and every bitmap's metrics and pixels. The only expected difference is the filled-in
advance of the 18,299 bitmap-only glyphs. A Pillow sample sheet (12-48 px) renders as
expected: Song uses the bitmaps at 12/16/24 px and outlines elsewhere.

Fidelity limit: on the device, outline sizes go through the driver's `MT_do_hinting`; the
converted font has no hinting instructions, so outline sizes render unhinted (FreeType's
autohinter or plain anti-aliasing instead). The bitmap sizes are exact.

## Earlier attempt (noah-port, `docs/hifont-mtf.md`)

It took the same route (dump through the vendor FreeType) and stopped before building a font.
Corrections from this work:
- The vendor library is FreeType 2.1.10, not 2.3.x.
- The "failing" glyphs 32,835-52,784 are bitmap-only; they load at their bitmap sizes with
  bitmaps allowed. They are not a driver limit.
- Its coverage came from the cmap iterator, which misses 17,671 of Song's 50,802 characters.
- `glyf` being "probably a stroke/delta encoding" is unverified and irrelevant: the driver
  returns standard quadratic outlines.
- Its remaining-work items 1 (the failing range) and 2 (the host converter) are done here;
  hooking the fonts into noah-port's asset import and font mapping is not.

## Open

- noah-port: build the fonts with `convert.sh` during asset import and map HF_Song /
  HF_ZhiHei to them (replacing the 32 px glyph capture).
- Done (notes 24): the `minitype` driver (about 19 KB) is reconstructed, including
  `MT_do_hinting`.
- Optional: the `noah` BDF/QPF and `simsun` QPF fonts are already standard or Qt formats; BDF
  converts with common tools if a TrueType wrapper is wanted.
