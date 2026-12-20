#!/usr/bin/env python3
"""verify.py ORIG.bin CONV.bin

Compare two mtfdump dumps: ORIG from the .mtf through the vendor FreeType
(qemu), CONV from the converted .ttf through the host FreeType (mtfdump.c
compiled natively). Checks font metrics, the full character map, every
outline (points, tags, contours, advance) and every embedded bitmap (metrics
and pixels). Advances of bitmap-only glyphs are expected to differ: the
original reports 0 (no outline), the conversion carries the strike advance.
Character-map entries that point past the last glyph (the Song fonts map
U+FFED, U+FFEE, U+FFFC and U+FFFD to non-existent glyphs) cannot be kept in
a TrueType cmap; they are expected to be missing from the conversion.
"""
import sys
sys.path.insert(0, __import__('os').path.dirname(__file__))
from mtf2ttf import read_dump


def main():
    a, b = read_dump(sys.argv[1]), read_dump(sys.argv[2])
    bad = 0

    def fail(msg):
        nonlocal bad
        bad += 1
        if bad <= 20:
            print('DIFF', msg)

    for k in ('nglyphs', 'upem', 'asc', 'desc', 'height'):
        if a[k] != b[k]:
            fail('%s: %r vs %r' % (k, a[k], b[k]))
    ca, cb = dict(a['cmap']), dict(b['cmap'])
    dangling = {c: g for c, g in ca.items() if g >= a['nglyphs']}
    for c in dangling:
        del ca[c]
    if dangling:
        print('cmap entries to non-existent glyphs (dropped): %s'
              % ', '.join('U+%04X->%d' % (c, g) for c, g in sorted(dangling.items())))
    if ca != cb:
        only_a = set(ca) - set(cb)
        only_b = set(cb) - set(ca)
        diff = [c for c in set(ca) & set(cb) if ca[c] != cb[c]]
        fail('cmap: %d only in original, %d only in conversion, %d mapped differently'
             % (len(only_a), len(only_b), len(diff)))
    bitmap_only = set()
    for p in a['strikes'].values():
        bitmap_only |= set(p)
    adv_expected = 0
    for g, (ga, gb) in enumerate(zip(a['glyphs'], b['glyphs'])):
        adv_a, ends_a, pts_a, tags_a = ga
        adv_b, ends_b, pts_b, tags_b = gb
        if ends_a != ends_b or pts_a != pts_b or \
                [t & 1 for t in tags_a] != [t & 1 for t in tags_b]:
            fail('glyph %d outline differs (%d/%d points)' % (g, len(pts_a), len(pts_b)))
        if adv_a != adv_b:
            if not pts_a and adv_a == 0 and g in bitmap_only:
                adv_expected += 1
            else:
                fail('glyph %d advance %d vs %d' % (g, adv_a, adv_b))
    for ppem in sorted(set(a['strikes']) | set(b['strikes'])):
        sa, sb = a['strikes'].get(ppem, {}), b['strikes'].get(ppem, {})
        if set(sa) != set(sb):
            fail('%dpx: %d vs %d bitmaps' % (ppem, len(sa), len(sb)))
        n = 0
        for g in set(sa) & set(sb):
            if sa[g] != sb[g]:
                n += 1
                if n <= 3:
                    fail('%dpx glyph %d: %r vs %r' % (ppem, g, sa[g][:5], sb[g][:5]))
        print('%dpx: %d bitmaps compared, %d differ' % (ppem, len(set(sa) & set(sb)), n))
    print('glyphs %d, characters %d, outlines compared %d; bitmap-only advances filled: %d'
          % (a['nglyphs'], len(ca), len(a['glyphs']), adv_expected))
    print('RESULT:', 'IDENTICAL' if not bad else '%d differences' % bad)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
