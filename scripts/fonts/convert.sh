#!/bin/bash
# convert.sh [OUTDIR]: convert the NP1501's HiFont MiniType fonts (.mtf) to
# TrueType. Builds mtfdump against the vendor libfreetype (MIPS), runs it
# under qemu-mipsel to dump outlines, cmap and embedded bitmaps, then builds
# .ttf files with mtf2ttf.py (fontTools). The fonts are commercial (HiFont):
# the output is for local use only; keep it out of the repositories.
#
# Needs: the MIPS toolchain (mipseltools-gcc412-lnx26), qemu-mipsel,
# python3 with fontTools, the extracted firmware (np1501/fullrootfs) and the
# FreeType headers (freetype-2.10.0/include; only public API is used).
set -e
H=$(cd "$(dirname "$0")/../../.." && pwd)
S=$H/np1501/scripts/fonts
OUT=${1:-$H/build/mtf-fonts}
FR=$H/np1501/fullrootfs
QL=$FR/mnt/ProgFS/qt-2.3.10/lib
FONTS=$QL/fonts
export PATH=$H/mipseltools-gcc412-lnx26/bin:$PATH
mkdir -p "$OUT"

mipsel-linux-gcc -O1 -I"$H/freetype-2.10.0/include" -o "$OUT/mtfdump" "$S/mtfdump.c" \
    -L"$QL" -lfreetype -Wl,-rpath-link,"$FR/lib:$FR/usr/lib"
# the same dumper against the host FreeType, to verify the converted fonts
HOSTFT=${HOSTFT:-$(ls /usr/lib/x86_64-linux-gnu/libfreetype.so.6 /usr/lib64/libfreetype.so.6 2>/dev/null | head -1)}
[ -n "$HOSTFT" ] && gcc -O1 -I"$H/freetype-2.10.0/include" -o "$OUT/mtfdump-host" "$S/mtfdump.c" "$HOSTFT"
run() { qemu-mipsel -L "$FR" -E LD_LIBRARY_PATH="$QL:$FR/usr/lib:$FR/lib" "$@"; }

# file  family  output name  [embedded bitmap sizes]
while read -r f fam name sizes; do
    [ -f "$FONTS/$f" ] || continue
    echo "== $f"
    run "$OUT/mtfdump" "$FONTS/$f" "$OUT/$name.bin" $sizes
    python3 "$S/mtf2ttf.py" "$OUT/$name.bin" "$FONTS/$f" "$fam" "$OUT/$name.ttf"
    if [ -x "$OUT/mtfdump-host" ]; then
        "$OUT/mtfdump-host" "$OUT/$name.ttf" "$OUT/$name.check.bin" $sizes
        python3 "$S/verify.py" "$OUT/$name.bin" "$OUT/$name.check.bin"
    fi
done <<'EOF'
hifont_zhihei_gb18030_noah_a1_jm.mtf HF_ZhiHei HF_ZhiHei
hifont_song_gb18030_WT_noah_ebx_s121624_a3_jm.mtf HF_Song HF_Song 12 16 24
hifont_song_gb18030_WT_noah_ebx_s121624_a2_jm.mtf HF_Song HF_Song-a2 12 16 24
EOF
ls -la "$OUT"/*.ttf
