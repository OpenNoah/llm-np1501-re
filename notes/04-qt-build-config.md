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

## MT (libqte-mt) build — round mt0/mt1 (2026-12-12)

Vendor ships BOTH libraries (ProgFS/qt-2.3.10/lib/):
- libqte.so.2.3.10 (6,342,115 B) — identical to opt/ copy
- libqte-mt.so.2.3.10 (6,369,248 B), SONAME libqte-mt.so.2,
  NEEDED libpthread FIRST (then libm, libz, libjpeg, libc)
Vendor MT = same tree/source as non-MT (verified: drawFrame 0x484,
fillQueue 0x874, paintCell 0xe38, sendMouseEvent 0x3a0 all identical
sizes between vendor libqte and libqte-mt).

### Build mechanics (NO reconfigure needed)
src/Makefile (configure output, gitignored) carries the thread pass:
TARGET=qte$(QT_THREAD_SUFFIX); CXX=$(SYSCONF_CXX) $(QT_CXX_MT);
LFLAGS += $(QT_LFLAGS_MT). The configure-generated src-mt.mk does:
  cd src; make 'QT_THREAD_SUFFIX=-mt' \
    'QT_LFLAGS_MT=$(SYSCONF_LFLAGS_THREAD) $(SYSCONF_LIBS_THREAD)' \
    'QT_CXX_MT=$(SYSCONF_CXXFLAGS_THREAD) -DQT_THREAD_SUPPORT' \
    'QT_C_MT=$(SYSCONF_CFLAGS_THREAD) -DQT_THREAD_SUPPORT'
configs/linux-mips-g++-shared: SYSCONF_CFLAGS_THREAD=-D_REENTRANT,
SYSCONF_CXXFLAGS_THREAD=-D_REENTRANT, SYSCONF_LIBS_THREAD=-lpthread,
SYSCONF_LFLAGS_THREAD=(empty).
Tree (2026-12-20): **one source tree.** libqte-mt is built from qt-2.3.10 by
`qt-2.3.10/build-mt.sh [make args]`: it mirrors the tree (sources, generated
Makefiles, bin/moc; no objects, rsync keeps mtimes so rebuilds are incremental)
into `build/qt-2.3.10-mt`, runs the make pass above there, and copies
libqte-mt.so* into `qt-2.3.10/lib` next to libqte. `scripts/qt-iterate-mt.sh
--build` calls it with the link environment.
Why this is enough: the separate qt-2.3.10-mt clone (branch llm-mt) differed
from the main tree only by `-thread` in configure-noah.sh, and every file
configure generates (.buildopts, include/qconfig.h, include/qmodules.h, the
Makefiles) was byte-identical between the two trees: this configure hardcodes
AUTOTHREAD=no and never writes the threaded src-mt.mk, so `-thread` had no
effect; the MT build was always the make variables. The clone was also behind:
it lacked ee1abb2/b2db4e1/74d59a4. Built from the main tree, libqte-mt has
11,304 of 11,372 vendor functions at the vendor's size (old MT tree: 11,301;
the three gained are QLineEdit/QMultiLineEdit::qcopReceive and
QRenderedFontFT::render), and NEEDED/SONAME as the vendor's. The llm-mt history
is merged into llm with `-s ours` (its commits are cherry-picks of llm's).
Only `office` in the firmware links libqte-mt.

### Build gotchas hit with the old separate tree (all resolved; build-mt.sh
copies bin/moc and the generated Makefiles itself)
1. bin/moc (host x86-64, gitignored) must exist → cp from main tree.
2. src/Makefile, src/moc/Makefile, src/3rdparty/zlib/Makefile are
   gitignored generated files → cp from main tree (paths are $(QTDIR)-
   relative, no sed needed).
3. ABORTED first build left a 23-byte stub src/allmoc.cpp
   (`#include "kernel/qt.h"`) with fresh mtime → make considered it
   current → allmoc.o linked stub → 851 metaobject symbols missing
   (initMetaObject/staticMetaObject/tr/_GLOBAL__I*). Fix:
   `git checkout src/allmoc.cpp && rm src/allmoc.o` + relink.
   (allmoc.cpp IS tracked in git — 590 KB moc output.)
4. freetype .o + moc/ host-tool .o absent in mt tree = EXPECTED
   (FT_OBJECTS removed from QT_MODULE_OBJ; moc binary committed).

### MT vendor libraries internals (for RE tooling)
- MT lib gp = 0x544F90 (non-MT: 0x540660); PLTGOT/.got = 0x53cfa0;
  .MIPS.stubs = 0x465e10..0x466a80; .rodata 0x466ae0 (vaddr==off);
  .data.rel.ro vaddr=off+0x40000. Stub mechanism identical
  (lw t9,[gp-32752]; move t7,ra; jalr t9; li t8,<dynsym-idx>).
- /tmp/opencode/dynnames-mt.json = MT dynsym names for stub decode.
- MT dynsym count 12495 vs non-MT 12379.

### mt1 status (first full MT comparison)
- same-size 13652, size-diff 73, v-only/l-only 100/100.
- vs non-MT parked-69: 15 non-MT diffs RESOLVED in MT by cgraph luck
  (sendMaxWindowRectEvents +32, QWSServer D0/D1 −32×2, QMap[] +28,
  fillRect<24> +20, layoutItems −16, …), 19 MT-unique small diffs,
  10 flipped deltas (±4-40 cgraph shifts).
- Biggest MT-unique: QFont::insertSubstitution +224 — vendor MT is
  SMALLER than vendor non-MT (3808 vs 4032) with fewer call sites
  (operator< 6v8, makeSharedNull 18v20, QString= 12v13, delete 0v1);
  our MT ≡ our non-MT (4032, calls identical). Same source+defines,
  different duplication decisions → vendor MT build used different
  codegen inputs (toolchain state); parked with setExtensionType +156
  as inlined-QMap/codegen category.
- Our nonMT-vs-MT: 34 functions change; vendor: 40; overlap only 20 —
  the _REENTRANT inlining coin-flips differ; NOT semantic.

### Vendor MT-only symbols (83): QThread/QMutex/QWaitCond/QSemaphore
core (76) + QApplication::lock/locked/unlock + QRMutexPrivate dtor/type
+ start_thread — all from vanilla qthread_p.h/qthread_unix.cpp/
qapplication.cpp QT_THREAD_SUPPORT blocks present in our tree ✓.
