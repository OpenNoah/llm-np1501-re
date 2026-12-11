# Vendor libqte.so build configuration (evidence-based)

## configure invocation (reproduced)
```
yes yes | ./configure -xplatform linux-mips-g++ -depths 16,24 -vnc -gif \
    -system-zlib -system-jpeg -no-xft -qconfig ""
```
- license prompt needs `yes yes |` (plain `yes` sends "y" and loops!)
- depths: configure quirk `24) D24=y; D32=y` → `-depths 16,24` yields
  {1,16,24,32} (depth 1 always on; no DEPTH_1 define exists)
- -gif → QT_BUILTIN_GIF_READER=1 (full QGIFFormat + qt_builtin_gif_reader)
- no -tslib (vendor has none), no -no-qvfb, -vnc present
- build: `make -C src SYSCONF_LFLAGS="-B$LE -L$LE -L$RF/usr/lib -L$RF/lib" -j20`
- after configure: src/Makefile QT_MODULE_OBJ had $(FT_OBJECTS) removed
  manually (regenerate concern: reconfigure re-inlines it — edit generated
  Makefile, not .buildopts; tmake inlines .buildopts)
- Qt2 builds host tools with host g++ (src/moc/Makefile SYSCONF_CXX=g++;
  bin/moc = x86-64) ✓
- AUTOTHREAD hardcoded "no" in configure → -thread passes the check; mt tree
  = same repo + `-thread` appended (configure-noah.sh)

## Evidence per feature
- zlib: -system-zlib (NEEDED libz.so.1; deflate/inflate UND; bundled zlib
  NOT compiled — 2020 build had it static)
- jpeg: -system-jpeg (NEEDED libjpeg.so.62; jpeg_* UND; qjpegio with
  qt_* mgr funcs + qt_jpeg_quality; jpegSmoothScaler)
- libpng: bundled 1.0.9 static ("libpng version 1.0.9" string; png*.c FILE
  syms in both builds)
- freetype: NOT compiled/linked (no ft*.c FILE syms; FT_* UND) BUT
  QFontFactoryFT/QRenderedFontFT ARE compiled (10/5 symbols calling FT_*)
  ⇒ QT_NO_FREETYPE NOT defined; FT=no via configure's embedded-file check
  false in vendor tree. Reproduce: freetype include paths present, no
  FT_OBJECTS in link.
- tslib: NOT used (QT_QWS_TSLIB undefined; QTSLibHandler bodies gutted;
  no -lts; no libts in rootfs). Mouse factory: TPanel →
  QNP1000TPanelHandlerPrivate UNCONDITIONALLY.
- QVFB screen enabled (QGfxVFb<1,16,32>, qt_get_screen_qvfb, QVFbScreen)
- VNC enabled (QGfxVNC<16,32>, QVNCServer, qt_get_screen_vnc)
- LinuxFB enabled (QLinuxFbScreen; runtime QWS_DISPLAY=LinuxFb:0)
- SNAP off (0 symbols), SM off, XKB off, MNG off (-DQT_NO_IMAGEIO_MNG in
  CXXFLAGS from configure)
- Single-threaded libqte (no libpthread NEEDED, 0 pthread_mutex syms)
- MIME clipboard ON (QT_NO_MIMECLIPBOARD undefined: QClipboard::setData/
  image/pixmap + QClipboardData in vendor)
- Link driver: mipsel-linux-gcc NOT g++ (no libstdc++/libgcc_s NEEDED)

## qconfig define set (round 1b/1c — full evidence in re/libqte-trim-map.md)
QT_NO_PROPERTIES, QT_NO_DRAGANDDROP, QT_NO_UNICODETABLES, QT_NO_IMAGE_TEXT,
QT_NO_STYLE_{MOTIF,PLATINUM,CDE,SGI,MOTIFPLUS,INTERLACE}, QT_NO_BDF,
QT_NO_PICTURE, QT_NO_NETWORKPROTOCOL, QT_NO_NETWORKPROTOCOL_FTP,
QT_NO_SEMIMODAL, QT_NO_SIZEGRIP, QT_NO_DIAL, QT_NO_SPLITTER, QT_NO_EFFECTS,
QT_NO_WIZARD, QT_NO_WORKSPACE, QT_NO_INPUTDIALOG, QT_NO_FONTDIALOG,
QT_NO_PRINTER, QT_NO_QWS_{WINDOWS,KDE,KDE2,BEOS}_WM_STYLE,
QT_NO_COLORNAMES, QT_NO_IMAGEIO_PPM
+ qglobal.h edit: remove the `#ifdef _WS_QWS_ / #define QT_NO_MIMECLIPBOARD`
force-define. qfeatures.h cascades cover FILEDIALOG/PRINTDIALOG/
PROGRESSDIALOG. All gates verified vanilla (decls+regs+defs spanned).

## FILE symbol comparison (vendor vs 2020 build — key evidence)
- Same ~200 Qt source FILE symbols in BOTH → tree source composition matches.
- 2020 build EXTRA: zlib sources + freetype sources statically linked
  ⇒ vendor: -system-zlib, no static freetype.
- Both: atexit.c, crtstuff.c ×2, initfini.c ×2 + crti.S/crtn.S FILE syms
  (paths differ: zhaoyf vs jlwei).
- Vendor FILE syms include png*.c + all codecs (qbig5codec, qgbkcodec,
  qsjis...), qgifimageformat, qjpegio, qmngio.
- Section sizes: vendor much smaller (.text 0x393920 vs 0x48fc50,
  .rodata 0x809a8 vs 0xac014...) — 2020 had freetype+zlib+more features.
- .init/.fini same sizes; .eh_frame empty (4B) both.

## Build-iteration results (round log summary; details in re/libqte-trim-map.md)
| round | size | v-only | l-only | sz-diff | same-size | change |
|---|---|---|---|---|---|---|
| 0 (2020 build) | 8,079,100 | — | — | — | — | wrong config |
| 1a | 6,921,292 | 4138→ | | | | gut dead .cpp (reverted) |
| 1b | 6,326,272 | 461 | 409 | 397 | 12868 | define-driven trim |
| 1c | 6,304,185 | 461 | 404 | 393 | 12872 | +COLORNAMES/+IMAGEIO_PPM |
| 1d | 6,310,042 | 447 | 405 | 389 | 12890 | qwsmouse batch |
| 1e | 6,310,042 | 446 | 404 | 387 | 12893 | micro-fixes |
| 1f | 6,310,700 | 442 | 400 | 382 | 12902 | qkeyboard batch |
| 1g/1h | 6,310,700 | 442 | 400 | **381** | 12903 | readKeyboardData exact |
| vendor | 6,342,115 | — | — | — | — | target |

Vendor (Δ −31,415): remaining Δ is dominated by vendor additions not yet
rebuilt (IME code, doKey rewrite, iconview/qrichtext/qxml edits, vendor-only
symbols) — we are missing ~more than we carry extra.
