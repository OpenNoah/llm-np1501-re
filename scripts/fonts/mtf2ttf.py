#!/usr/bin/env python3
"""mtf2ttf.py DUMP.bin FONT.mtf FAMILY OUT.ttf

Build a TrueType font from an mtfdump dump of a HiFont MiniType font (see
mtfdump.c). Outlines are copied exactly (quadratic contours on the font's own
256-unit grid); embedded bitmaps (1 bit, e.g. Song's 12/16/24 px strikes)
become EBLC/EBDT strikes, so FreeType and Windows use them at those sizes as
the device does. Glyphs that exist only as bitmaps (no outline in the font)
keep an empty outline; their advance comes from the largest strike that has
them. Names come from the .mtf `info` table (English and Chinese).
"""
import struct
import sys
from collections import defaultdict

from fontTools.fontBuilder import FontBuilder
from fontTools.ttLib import newTable
from fontTools.ttLib.tables._g_l_y_f import Glyph, GlyphCoordinates
from fontTools.ttLib.tables import ttProgram
from fontTools.ttLib.tables import E_B_L_C_, E_B_D_T_
from fontTools.ttLib.tables.BitmapGlyphMetrics import BigGlyphMetrics


class Reader:
    def __init__(self, data):
        self.d, self.p = data, 0

    def get(self, fmt):
        v = struct.unpack_from('<' + fmt, self.d, self.p)
        self.p += struct.calcsize('<' + fmt)
        return v

    def str(self):
        n, = self.get('H')
        s = self.d[self.p:self.p + n]
        self.p += n
        return s.decode('latin1')


def read_dump(path):
    r = Reader(open(path, 'rb').read())
    if r.d[:4] != b'MTFD':
        sys.exit('not an mtfdump file')
    r.p = 8
    f = {}
    f['nglyphs'], f['upem'], f['asc'], f['desc'], f['height'] = r.get('IIiii')
    f['family'], f['style'] = r.str(), r.str()
    n, = r.get('I')
    f['cmap'] = [r.get('II') for _ in range(n)]
    glyphs = []
    for _ in range(f['nglyphs']):
        adv, nc, npt = r.get('iHH')
        ends = list(r.get('%dH' % nc)) if nc else []
        pts = r.get('%di' % (2 * npt)) if npt else ()
        tags = r.d[r.p:r.p + npt]
        r.p += npt
        glyphs.append((adv, ends, [(pts[2 * i], pts[2 * i + 1]) for i in range(npt)], tags))
    f['glyphs'] = glyphs
    strikes = {}
    nsz, = r.get('I')
    for _ in range(nsz):
        ppem, cnt = r.get('II')
        bm = {}
        for _ in range(cnt):
            g, adv, left, top, w, h = r.get('IiiiII')
            px = r.d[r.p:r.p + w * h]
            r.p += w * h
            bm[g] = (adv, left, top, w, h, px)
        strikes[ppem] = bm
    f['strikes'] = strikes
    f['inexact'], = r.get('I')
    return f


def read_info(mtf):
    """English name, Chinese name, copyright and date from the info table."""
    d = open(mtf, 'rb').read()
    if d[6:14] != b'MiniType':
        sys.exit('not a MiniType font')
    n, = struct.unpack_from('<H', d, 4)
    tabs = {}
    for i in range(n):
        tag, _, off, ln = struct.unpack_from('<4sIII', d, 16 + 16 * i)
        tabs[tag.decode('latin1')] = (off, ln)
    off, ln = tabs['info']
    inf = d[off:off + ln]
    cstr = lambda b: b.split(b'\0')[0].decode('latin1')
    return {
        'date': cstr(inf[0:8]),
        'charset': cstr(inf[8:24]),
        'copyright': cstr(inf[36:100]),
        'name': cstr(inf[104:120]),
        'name_zh': inf[120:152].decode('utf-16le').split('\0')[0],
    }


def pack_bits(w, h, px):
    """Bit-aligned image data (EBDT formats 5/7): rows packed MSB first,
    continuing across row ends, padded to a byte at the end."""
    out, acc, n = bytearray(), 0, 0
    for y in range(h):
        row = px[y * w:(y + 1) * w]
        for v in row:
            acc = (acc << 1) | (1 if v >= 128 else 0)
            n += 1
            if n == 8:
                out.append(acc)
                acc, n = 0, 0
    if n:
        out.append(acc << (8 - n))
    return bytes(out)


def build_bitmaps(font, f, names):
    eblc = newTable('EBLC')
    ebdt = newTable('EBDT')
    eblc.version = 2.0
    ebdt.version = 2.0
    eblc.strikes = []
    ebdt.strikeData = []
    for ppem in sorted(f['strikes']):
        bm = f['strikes'][ppem]
        if not bm:
            continue
        gids = sorted(bm)
        data = {}
        for g in gids:
            adv, left, top, w, h, px = bm[g]
            glyph = E_B_D_T_.ebdt_bitmap_format_7(b'', font)
            m = BigGlyphMetrics()
            m.height, m.width = h, w
            m.horiBearingX, m.horiBearingY, m.horiAdvance = left, top, adv
            m.vertBearingX, m.vertBearingY, m.vertAdvance = -(w // 2), 0, h
            glyph.metrics = m
            glyph.imageData = pack_bits(w, h, px)
            del glyph.data              # built, not decompiled
            data[names[g]] = glyph
        ebdt.strikeData.append(data)

        strike = E_B_L_C_.Strike()
        st = strike.bitmapSizeTable = E_B_L_C_.BitmapSizeTable()
        hori = E_B_L_C_.SbitLineMetrics()
        hori.ascender = round(f['asc'] * ppem / f['upem'])
        hori.descender = round(f['desc'] * ppem / f['upem'])
        hori.widthMax = max(b[0] for b in bm.values())
        hori.caretSlopeNumerator, hori.caretSlopeDenominator, hori.caretOffset = 0, 0, 0
        hori.minOriginSB = min(b[1] for b in bm.values())
        hori.minAdvanceSB = min(b[0] - b[1] - b[3] for b in bm.values())
        hori.maxBeforeBL = max(b[2] for b in bm.values())
        hori.minAfterBL = min(b[2] - b[4] for b in bm.values())
        hori.pad1 = hori.pad2 = 0
        vert = E_B_L_C_.SbitLineMetrics()
        for k in hori.__dict__:
            setattr(vert, k, getattr(hori, k))
        st.hori, st.vert = hori, vert
        st.colorRef = 0
        st.startGlyphIndex, st.endGlyphIndex = gids[0], gids[-1]
        st.ppemX = st.ppemY = ppem
        st.bitDepth = 1
        st.flags = 1                    # horizontal metrics
        strike.indexSubTables = []
        # one index subtable (format 1: 4-byte offsets) per run of glyph ids
        run = [gids[0]]
        for g in gids[1:] + [None]:
            if g is not None and g == run[-1] + 1:
                run.append(g)
                continue
            sub = E_B_L_C_.eblc_index_sub_table_1(b'', font)
            del sub.data
            sub.indexFormat, sub.imageFormat = 1, 7
            sub.firstGlyphIndex, sub.lastGlyphIndex = run[0], run[-1]
            sub.names = [names[x] for x in run]
            strike.indexSubTables.append(sub)
            if g is not None:
                run = [g]
        eblc.strikes.append(strike)
    font['EBLC'] = eblc
    font['EBDT'] = ebdt


def main():
    dump, mtf, family, out = sys.argv[1:5]
    f = read_dump(dump)
    info = read_info(mtf)
    if f['inexact']:
        print('warning: %d values were not whole font units' % f['inexact'])
    upem = f['upem']
    n = f['nglyphs']
    names = ['.notdef'] + ['g%05d' % i for i in range(1, n)]

    # advances for bitmap-only glyphs: from the largest strike that has them
    bmadv = {}
    for ppem in sorted(f['strikes']):
        for g, b in f['strikes'][ppem].items():
            bmadv[g] = round(b[0] * upem / ppem)

    glyf, hmtx = {}, {}
    outlines = bitmap_only = 0
    for i, (adv, ends, pts, tags) in enumerate(f['glyphs']):
        g = Glyph()
        if pts:
            g.coordinates = GlyphCoordinates(pts)
            g.endPtsOfContours = ends
            g.flags = bytearray(1 if (t & 1) else 0 for t in tags)
            g.numberOfContours = len(ends)
            g.program = ttProgram.Program()
            g.program.fromBytecode(b'')
            outlines += 1
        else:
            g.numberOfContours = 0
            if adv == 0 and i in bmadv:
                adv = bmadv[i]
                bitmap_only += 1
        glyf[names[i]] = g
        hmtx[names[i]] = (max(adv, 0), 0)

    cmap = {}
    for code, gid in f['cmap']:
        if gid < n:
            cmap[code] = names[gid]

    fb = FontBuilder(upem, isTTF=True)
    fb.setupGlyphOrder(names)
    fb.setupCharacterMap(cmap)
    fb.setupGlyf(glyf)
    gl = fb.font['glyf']
    for nm in names:
        g = gl[nm]
        g.recalcBounds(gl)
        hmtx[nm] = (hmtx[nm][0], getattr(g, 'xMin', 0))
    fb.setupHorizontalMetrics(hmtx)
    line_gap = f['height'] - (f['asc'] - f['desc'])
    fb.setupHorizontalHeader(ascent=f['asc'], descent=f['desc'], lineGap=line_gap)
    version = 'Version 1.%s' % info['date']
    fb.setupNameTable({
        'copyright': info['copyright'],
        'familyName': family,
        'styleName': 'Regular',
        'uniqueFontIdentifier': '%s %s' % (info['name'], info['date']),
        'fullName': family,
        'version': version,
        'psName': family.replace(' ', '').replace('_', '-'),
        'description': 'Converted from the NP1501 firmware\'s HiFont MiniType font '
                       '(%s, %s, %s) for local use.' % (info['name'], info['charset'], info['date']),
    })
    zh = fb.font['name']
    zh.setName(info['name_zh'], 1, 3, 1, 0x804)
    zh.setName('Regular', 2, 3, 1, 0x804)
    zh.setName(info['name_zh'], 4, 3, 1, 0x804)
    fb.setupOS2(sTypoAscender=f['asc'], sTypoDescender=f['desc'], sTypoLineGap=line_gap,
                usWinAscent=max(f['asc'], max((getattr(gl[x], 'yMax', 0) for x in names))),
                usWinDescent=max(-f['desc'], -min((getattr(gl[x], 'yMin', 0) for x in names))),
                fsType=0, achVendID='HIFO', usWeightClass=400,
                ulCodePageRange1=(1 << 18),   # GB2312 (simplified Chinese)
                sxHeight=0, sCapHeight=0)
    fb.font['OS/2'].recalcUnicodeRanges(fb.font)
    fb.setupPost(keepGlyphNames=False)
    fb.font['head'].fontRevision = 1.0
    if f['strikes']:
        build_bitmaps(fb.font, f, names)
    fb.save(out)
    print('%s: %d glyphs (%d outlines, %d bitmap-only with advance), %d characters, '
          'strikes %s' % (out, n, outlines, bitmap_only, len(cmap),
                          ', '.join('%dpx:%d' % (p, len(b)) for p, b in sorted(f['strikes'].items()))))


if __name__ == '__main__':
    main()
