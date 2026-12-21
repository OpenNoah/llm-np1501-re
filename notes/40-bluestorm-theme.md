# libbluestorm and libtheme: the window decoration and style plugins (NP1501, MIPS o32)

Vendor binaries (`np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/`):

| plugin | file | size | SONAME | NEEDED | RPATH |
|---|---|---|---|---|---|
| decoration | `decorations/libbluestorm.so.1.0.0` | 29,114 | libbluestorm.so.1 | libqpe libqte libstdc++ libm libgcc_s libc | `/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/plugins/decorations` |
| style | `styles/libtheme.so.1.0.1` | 201,687 | libtheme.so.1 | libqpe libopiecore2 libqte libstdc++ libm libgcc_s libc | the same with `.../plugins/styles` |

Neither file is stripped: `.symtab` has the local and weak functions, their sizes and the FILE
symbols (`bluestorm.cpp`; `ogfxeffect othemestyle othemebase themeset plugin moc_othemebase
moc_othemestyle moc_themeset`, which is theme.pro's SOURCES then HEADERS order). Our builds
stay unstripped too. qpe and every application load both (VM: `/proc/<pid>/maps`).

Source:
- `opie-vendor/noncore/decorations/bluestorm/` (new; bluestorm.{h,cpp}, bluestorm.pro,
  config.in, registered in `packages` as CONFIG_DECO_BLUESTORM).
- `opie-vendor/noncore/styles/theme/` (upstream, edited in place; every change carries an
  `np1501 vendor:` comment).
- Build: `np1501.mk` in each directory (the top-level qmake build owns `Makefile` there).
  `make -f np1501.mk [check|sweep|fd F=sym]`; libtheme needs `VENDORPATHS=1` for the comparison
  build (below).

**Result (disassembly level; VM runtime: screenshots identical to the vendor plugins under both themes, see Verification):**
- bluestorm: 21/21 `.symtab` functions identical (strict, locals and weak included);
  `check` identical (NEEDED/SONAME/RPATH, exports, imports, `.symtab` FUNC/OBJECT/FILE names);
  `.data`, `.data.rel.ro` identical; file size identical. Only the function order in `.text`
  differs, and with it the `.rodata` string order (same 528 bytes).
- libtheme: 184/185 functions identical; `check` identical; `.data`, `.data.rel.ro` identical,
  `.rodata` identical except one jump table (its targets follow the function order); file size
  identical. `OThemeBase::readConfig` differs in where gcc puts one cold block (2 lines of the
  strict diff); about a dozen functions of othemebase.cpp come out in a different order.

## Build details

- Flags (Opie release build: qmake `-O2 -fPIC`, Qt's `-DQWS -fno-exceptions -fno-rtti`,
  Rules.make's `-DOPIE_NO_DEBUG`): `mipsel-linux-g++ -O2 -fPIC -DQWS -fno-exceptions -fno-rtti
  -DOPIE_NO_DEBUG`.
- Link: `g++ -shared -nodefaultlibs <objs> -Wl,-soname,... -Wl,--no-as-needed -Wl,-rpath,<the
  vendor RPATH> <libs in the vendor's NEEDED order>`. The vendor linked the crti.o/crtn.o of its
  own glibc build (their FILE symbols and DWARF carry its build path); the rootfs has them in
  `/usr/lib`, and np1501.mk links them through a `.vendorcrt/` symlink directory and `-B`. That
  makes the `.symtab` FILE symbols and the file sizes identical.
- libtheme only: `QValueList`'s `Q_ASSERT` puts `__FILE__` =
  `/home/log/gui/np1500/source/qt-2.3.10/include/qvaluelist.h` into `.rodata`. `VENDORPATHS=1`
  compiles with the Qt headers at that path: np1501.mk reruns itself under `bwrap` with the Qt
  tree bound there (as libnmui, notes 22). bluestorm has no `__FILE__` strings.
- Native builds: `NATIVE=1 TC= QTDIR=... OPIEDIR=...` drops the vendor RPATH and crt files.
  libtheme's `ODEBUG=0` builds without libopiecore2: with OPIE_NO_DEBUG every odebug line is
  already the header-only no-op stream, and the one `owarn` left (OThemePixmap::setBorder,
  othemebase.h) becomes that stream too (`-DTHEME_NO_OPIECORE`, othemebase.h). The MIPS build
  keeps the vendor's owarn (imports odWarning/odbgstream). Checked: the ODEBUG=0 MIPS build has
  no libopiecore2 in NEEDED and no odebug imports.
- 64-bit: both plugins pass `g++ -m64 -fsyntax-only -std=gnu++98 -fpermissive -DQWS
  -DOPIE_NO_DEBUG -Wall` (libtheme with THEME_NO_OPIECORE). The only warnings are upstream
  `-Wmisleading-indentation` ones in ogfxeffect.cpp. No numeric offsets; bluestorm's switch on
  the button id uses `(int)b` because of id 20 (below).

## libbluestorm: the BlueStorm decoration

Derived from upstream `noncore/decorations/flat` (sizeof 40: vptr, ref, `QCache<QImage>
buttonCache(16)` with autoDelete; constructor, destructors, queryInterface, the
Q_EXPORT_INTERFACE glue, icon() and mask() have Flat's shape). The vendor's changes:

- `name()`: `qApp->translate("Decoration", "BlueStorm")`.
- `metric()`: TitleHeight 26; Left/Right 2; Top 1; Bottom 4; OK/Close/Help 32. Maximize,
  Minimize and ExtraA..O return a `static int btWidth`, read once per process from
  `Config("qpe")` `[Appearance] DesktopTheme` (default 0): 1000 gives 19, anything else 26. The
  other metrics go to `WindowDecorationInterface::metric`. (The Minimize/Extra metrics are the
  vendor's additions to windowdecorationinterface.h, already in the tree.)
- `drawButton()`: Flat's cache key `"%1-%2-%3-%4"` (button, title height, colour name,
  pressed). On a miss the image is loaded from `qpeDir() + "pics/np1000/system/title/"`:
  OK `title_btn_ok(_down).png`, Close `BTN_CLOSE(_CLK).png`, id 20 `back(_clk).png`, Help
  `HELP(_CLK).png`, Maximize `title_btn_max(_down).png`, Minimize `BTN_MIN(_CLK).png`, and
  every ExtraA..O the OK images (vendor copy-paste: applications draw their own extra buttons
  through NMTitleButtonsInterface). Id 20 is not in the Button enum: libqpe's
  QPEDecoration::paintButton passes it for the "back" close button (notes 06). Flat's
  colorize() runs as before; then `img = new QImage(tmp)` is cached only when not null (a
  null image leaks, as in the vendor code). Drawing: `smoothScale(min(w,iw), min(h,ih))`,
  centred in the button. The case order in the source (OK, Close, 20, Help, Maximize,
  Minimize, ExtraA..O) follows from the stack-slot order of the temporaries.
- `drawArea()`: Border as Flat. Title (height >= 2): `title_bar_bg.png` from the same
  directory, tiled across the title bar. Vendor quirk kept: `img.smoothScale(pm.width(), th)`
  is called and its result discarded; `pm.resize(pm.width(), th)` then crops or pads. TitleText:
  the caption is cut to fit `r.width() - HelpWidth - CloseWidth - 3` by a static helper
  `cutText()` (left(i) + "..." until too wide; gcc inlines it, and only a separate helper gives
  the vendor's stack-slot layout). Flat's recursive `default:` branch is kept.

Residue: the vendor's function order in `.text` is icon, name, mask, ~C2, queryInterface,
~C1, ucm_instantiate, ~D1, ~D2, ~D0, drawButton, metric, drawArea; ours swaps a few of these.
gcc 4.1 emits in cgraph order, which depends on source order; a search over definition orders
(13 functions) found at most 12/13 in place, and declaration order in the header has no
effect. Layout only; every function body is identical.

## libtheme: the Opie theme style

Upstream `noncore/styles/theme` (the vendor snapshot of notes 06). An unmodified build already
gives 171/185 identical functions. The vendor's changes, all now identical:

- othemebase.cpp
  - `#include <qpe/resource.h>` before `othemebase.h`. The include position alone changes
    gcc's register allocation in OThemePixmap's destructor and readConfig.
  - loadPixmap/loadImage: `Resource::loadImage(QString("np1000/system/style/%0").arg(name))`
    instead of the theme directory.
  - readConfig: when no file was given, the theme comes from `Config("qpe")` `[Appearance]
    DesktopTheme` (default 1100): 1000 gives bluestorm, 1100 blackstorm, any other value
    blackstorm (upstream: `[Appearance] Theme`, default "default"). So orangestorm.themerc,
    which ships in `plugins/styles/themes/`, is never selected. Source shape: nested
    if/else with `configFileName = QString("...")` (a `const char*` assignment or a switch
    compile differently).
- othemestyle.cpp
  - polish(QPalette&): Light, Midlight, Dark and Shadow also set to the selection
    background colour, unconditionally.
  - polish(QWidget*): no `setBackgroundOrigin(ParentOrigin)` (the inherits() tests stay).
  - drawBaseButton: no drawShade() for PushButton/PushButtonDown (their pixmaps have the
    border).
  - drawScrollBarControls: the slider is drawn with `rounded = true`.
  - drawPushButtonLabel: the label text is white (`QColor(255,255,255)`) in both branches.
  - drawPopupMenuItem: disabled items are drawn once, in Qt::gray, offset by one pixel
    (upstream: a g.light() shadow under the normal text, only when not active).
  - drawFocusRect: empty (no focus rectangles).
- othemebase.h: the THEME_NO_OPIECORE switch (ours, for native builds).

## Verification

Disassembly/byte level: as in the result above (`make -f np1501.mk [VENDORPATHS=1] check`,
`sweep`; the sweep is `np1501/scripts/symsweep.py`, a strict fdiff over every `.symtab`
function paired by name). The VENDORPATHS build is byte-reproducible.

VM runtime (np1501 rootfs in the VM; an image copy with our two plugins written in with
debugfs, compared with the unmodified image; md5 of the plugins checked in the guest and both
mapped in qpe):
Two scenarios, each on a fresh boot of each image: (a) launcher tabs, the schedule app (custom
title buttons, the add dialog with combo boxes and line edits, the save? message box, the help
window with its scroll bar), the resource manager (list view, header), the time tools; (b)
system settings, screen settings (sliders, push buttons, tab list), desktop background (radio
buttons).
- DesktopTheme 1000 (bluestorm, the first-boot default): (a) 16 + (b) 7 screenshots. All
  identical except the clock (the add dialog shows the current time; the two runs were a
  minute apart) and, in one run, a transient blue bar at the bottom of our first launcher
  shot (a progress bar shown during start-up; an earlier run of the same image had that shot
  identical to the vendor's). 
- DesktopTheme 1100 (blackstorm; `/mnt/Settings/qpe.conf` preset in both image copies, qpe's
  initEnvironment then writes Theme = blackstorm and the np1100 picture link): (a) 16 + (b) 7
  screenshots identical except the status-bar clock minute in one. This also covers
  bluestorm's 26-pixel button width (the schedule app's custom buttons move left).
- Behaviour seen in both (vendor and ours): under blackstorm the schedule app's list text is
  drawn black on black.
- No crash (dmesg SIGSEGV count 0) in any run.

Tools (scratch, not committed): image copy + debugfs write of the two plugins and optional
qpe.conf; VNC taps/screenshots; pixel compare per screenshot.
