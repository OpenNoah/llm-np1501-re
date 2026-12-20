# HiFont MiniType (.mtf) to TrueType

The NP1501 firmware's Chinese fonts (`mnt/ProgFS/qt-2.3.10/lib/fonts`) are in HiFont's
proprietary MiniType format:

| file | fontdir name | Chinese name | glyphs |
| --- | --- | --- | --- |
| `hifont_song_gb18030_WT_noah_ebx_s121624_a3_jm.mtf` (via `hfhei.mtf`) | HF_Song | 汉风宋体 | 52,785; 12/16/24 px bitmaps |
| `hifont_zhihei_gb18030_noah_a1_jm.mtf` (via `hfhei_zh.mtf`) | HF_ZhiHei | 汉风直黑体 | 28,684; outlines only |
| `hifont_song_..._a2_jm.mtf` | (unused) | an earlier HF_Song revision | |

They are read only by a driver ("minitype") that the vendor added to its own FreeType,
`qt-2.3.10/lib/libfreetype.so.6.3.8` (FreeType 2.1.10). The conversion does not decode the
format itself: it lets that library load every glyph under qemu and rebuilds a standard font.

```sh
bash convert.sh [OUTDIR]       # default OUTDIR: <repo root>/build/mtf-fonts
```

- `mtfdump.c`: built for MIPS against the vendor libfreetype, run with `qemu-mipsel`. It dumps
  the metrics, the character map, every outline and the embedded bitmaps (format: comment at the
  top of the file).
- `mtf2ttf.py`: builds the `.ttf` with fontTools (`glyf`, `cmap` 4+12, `hmtx`, `OS/2`, `name`
  with the English and Chinese names, `EBLC`/`EBDT` bitmap strikes).
- `verify.py`: compares the original dump with a dump of the converted font made by the same
  `mtfdump.c` compiled natively against the host FreeType (`convert.sh` runs it).

The fonts are commercial (© HiFont System Corp. 2005-2008). Converted fonts are for local use:
keep them out of the repositories.

## What the format holds (as the vendor FreeType reports it)

- 256 units per em, ascender 220, descender -36, height 294; one Unicode cmap.
- Outlines are TrueType-style quadratic contours. The driver cannot load unscaled glyphs
  (`FT_LOAD_NO_SCALE` returns all-zero points), so they are loaded unhinted at 2048 px per em,
  where every coordinate is an exact multiple of one font unit: the conversion is lossless.
- Embedded bitmaps (Song only) are 1-bit, at exactly 12, 16 and 24 px. They are not listed as
  fixed sizes; `FT_Load_Glyph` returns them at those pixel sizes. Their advances are narrower
  than the outlines' (e.g. 中: 11/13/21 px instead of 12/16/24).
- Song's glyphs from 32,835 up (19,950) have **no outline**: they exist only as bitmaps (mostly at
  16 px). They cover Latin extensions, symbols, CJK punctuation and Hangul. On the device they
  appear only at the bitmap sizes; the converted font behaves the same (empty outline, bitmap
  strikes), with the advance taken from the largest strike.
- The driver's cmap iterator (`FT_Get_First_Char`/`FT_Get_Next_Char`) misses about a third of
  the map (Song: 33,131 of 50,802 characters, e.g. all of Hangul), so the dump looks up every
  code point instead.
- Container: little-endian; version 0x00010000, u16 table count, "MiniType"; then 16-byte
  entries (tag, 0, offset, length) for `info` (date, charset, copyright, English and UTF-16LE
  Chinese names), `head`, `cmap`, `glyf` (glyph classes 999/1000/1001/1002/2000 with their glyph
  ranges, then the encoded outlines), `cbox`, and for Song `lsbw`, `ebdt`, `ebct`. The internal
  encodings are not decoded (not needed for the conversion).
