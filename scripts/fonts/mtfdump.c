/*
 * mtfdump.c: dump a HiFont MiniType (.mtf) font through the NP1501's own
 * FreeType (vendor libfreetype.so.6.3.8 = FreeType 2.1.10 plus a "minitype"
 * driver), so that mtf2ttf.py can rebuild it as a TrueType font.
 *
 * The driver cannot load unscaled glyphs (FT_LOAD_NO_SCALE gives empty
 * outlines), so outlines are loaded unhinted at 8 x units_per_EM pixels per
 * em: one font unit is then exactly 8 px = 512 in 26.6, and every coordinate
 * is checked to be a whole number of font units (the conversion is exact).
 * Embedded bitmaps are not listed as fixed sizes; the driver returns them
 * from FT_Load_Glyph at their pixel size, so each requested size is probed.
 * Glyphs past the outline classes (Song: 32835 and up) are bitmap-only.
 *
 * The driver's cmap iterator (FT_Get_First_Char/FT_Get_Next_Char) misses
 * most of the map (Song: 33,131 of 50,802 characters, e.g. all of Hangul),
 * so the cmap is built by looking up every code point 0..0x10FFFF.
 *
 * Build (MIPS toolchain) and run under qemu-mipsel: see convert.sh.
 * Usage: mtfdump FONT.mtf OUT.bin [bitmap pixel sizes...]
 *
 * Output (little-endian):
 *   "MTFD" u32 version(1)
 *   u32 num_glyphs, u32 units_per_EM, i32 ascender, i32 descender, i32 height
 *   str family, str style            (str = u16 length + bytes)
 *   u32 ncmap, ncmap x {u32 code, u32 glyph}   (every code point with a glyph)
 *   num_glyphs x {i32 advance, u16 ncontours, u16 npoints,
 *                 u16 ends[ncontours], npoints x {i32 x, i32 y}, u8 tags[npoints]}
 *   u32 nsizes, nsizes x {u32 ppem, u32 count,
 *       count x {u32 glyph, i32 advance, i32 left, i32 top, u32 width, u32 rows,
 *                u8 pixels[width*rows] (0..255, row-major)}}
 *   u32 inexact (coordinates or advances that were not whole font units)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ft2build.h>
#include FT_FREETYPE_H

static FILE *out;

static void u32(unsigned long v)
{
    unsigned char b[4] = { v, v >> 8, v >> 16, v >> 24 };
    fwrite(b, 1, 4, out);
}

static void u16(unsigned v)
{
    unsigned char b[2] = { v, v >> 8 };
    fwrite(b, 1, 2, out);
}

static void str(const char *s)
{
    size_t n = s ? strlen(s) : 0;
    u16(n);
    fwrite(s ? s : "", 1, n, out);
}

int main(int argc, char **argv)
{
    FT_Library lib;
    FT_Face face;
    FT_ULong code;
    FT_UInt gi;
    long g, ncmap = 0, inexact = 0;
    long scale, unit;
    int i, a;

    if (argc < 3) {
        fprintf(stderr, "usage: %s FONT.mtf OUT.bin [bitmap ppem...]\n", argv[0]);
        return 2;
    }
    if (FT_Init_FreeType(&lib) || FT_New_Face(lib, argv[1], 0, &face)) {
        fprintf(stderr, "cannot open %s\n", argv[1]);
        return 1;
    }
    out = fopen(argv[2], "wb");
    if (!out) { perror(argv[2]); return 1; }

    fwrite("MTFD", 1, 4, out);
    u32(1);
    u32(face->num_glyphs);
    u32(face->units_per_EM);
    u32(face->ascender);
    u32(face->descender);
    u32(face->height);
    str(face->family_name);
    str(face->style_name);

    {
        long pos = ftell(out);
        u32(0);                             /* count, patched below */
        for (code = 0; code < 0x110000; code++) {
            gi = FT_Get_Char_Index(face, code);
            if (gi) {
                u32(code);
                u32(gi);
                ncmap++;
            }
        }
        fseek(out, pos, SEEK_SET);
        u32(ncmap);
        fseek(out, 0, SEEK_END);
    }

    scale = 8;                              /* ppem = 8 x upem */
    unit = scale * 64;                      /* one font unit in 26.6 */
    if (FT_Set_Pixel_Sizes(face, 0, face->units_per_EM * scale)) {
        fprintf(stderr, "cannot set size\n");
        return 1;
    }
    for (g = 0; g < face->num_glyphs; g++) {
        FT_Outline *o;
        long adv;
        if (FT_Load_Glyph(face, g, FT_LOAD_NO_HINTING | FT_LOAD_NO_BITMAP)
            || face->glyph->format != FT_GLYPH_FORMAT_OUTLINE) {
            fprintf(stderr, "glyph %ld: no outline\n", g);
            u32(0); u16(0); u16(0);
            continue;
        }
        o = &face->glyph->outline;
        adv = face->glyph->metrics.horiAdvance;
        if (adv % unit) inexact++;
        u32(adv / unit);
        u16(o->n_contours);
        u16(o->n_points);
        for (i = 0; i < o->n_contours; i++)
            u16(o->contours[i]);
        for (i = 0; i < o->n_points; i++) {
            if (o->points[i].x % unit || o->points[i].y % unit) inexact++;
            u32(o->points[i].x / unit);
            u32(o->points[i].y / unit);
        }
        for (i = 0; i < o->n_points; i++)
            fputc(o->tags[i], out);
    }

    u32(argc - 3);
    for (a = 3; a < argc; a++) {
        int ppem = atoi(argv[a]);
        long count = 0, pos;
        FT_Set_Pixel_Sizes(face, 0, ppem);
        u32(ppem);
        pos = ftell(out);
        u32(0);                             /* count, patched below */
        for (g = 0; g < face->num_glyphs; g++) {
            FT_Bitmap *b;
            int x, y;
            if (FT_Load_Glyph(face, g, FT_LOAD_DEFAULT)
                || face->glyph->format != FT_GLYPH_FORMAT_BITMAP)
                continue;
            b = &face->glyph->bitmap;
            u32(g);
            u32(face->glyph->metrics.horiAdvance >> 6);
            u32(face->glyph->bitmap_left);
            u32(face->glyph->bitmap_top);
            u32(b->width);
            u32(b->rows);
            for (y = 0; y < b->rows; y++)
                for (x = 0; x < b->width; x++) {
                    int v;
                    if (b->pixel_mode == FT_PIXEL_MODE_MONO)
                        v = (b->buffer[y * b->pitch + x / 8] >> (7 - x % 8)) & 1 ? 255 : 0;
                    else
                        v = b->buffer[y * b->pitch + x];
                    fputc(v, out);
                }
            count++;
        }
        fseek(out, pos, SEEK_SET);
        u32(count);
        fseek(out, 0, SEEK_END);
        fprintf(stderr, "%dpx: %ld embedded bitmaps\n", ppem, count);
    }
    u32(inexact);
    fclose(out);
    fprintf(stderr, "%ld glyphs, %ld cmap entries, %ld inexact values\n",
            face->num_glyphs, ncmap, inexact);
    return 0;
}
