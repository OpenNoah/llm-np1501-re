# libnmdesktop: the np1000 desktop plugin (NP1501, MIPS o32)

Vendor binary: `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nmdesktop/libnmdesktop.so.1.0.0`
(229,427 bytes; `.so`, `.so.1`, `.so.1.0` are symlinks to it).

| SONAME | NEEDED | RPATH |
|---|---|---|
| libnmdesktop.so.1 | libnmdesktopbase librecorder libpthread libqte libstdc++ libm libgcc_s libc | `/home/1500/source/np1500_sdk/qt-2.3.10/lib:/home/1500/source/np1500_sdk/opie-1.2.0/plugins/nmdesktop` |

bin/qpe dlopens it (`Launcher::newDesktop`, notes 06) and calls `createNMDesktop(QWidget*)`,
which returns the `NMDesktopBase` (notes 10) the launcher drives: newView, applicationAdded,
setStatusIcon, setTask, resetDesktopBg, clickStatusIcon. libqpe is not in NEEDED: Config,
AppLnk and friends resolve through qpe's libqpe, and `B_IS_SXC_DESKTOP_SOUND_OPENG` (bool, "the
desktop holds the sound device") through qpe itself. The PlayWAV* functions come from
librecorder (there is no libnmrecorder).

Not stripped: `.symtab` has local and weak functions, sizes and the FILE symbols, which give
the link order: `nsdsubiconareaview nsdapplistview nsdsubmenuview nsdanimateview desktopbar
nsdiconareaview nsdiconareaviewitem nsdtabview nsdtabviewitem nsdesktop`, then the moc
objects of the eight headers with Q_OBJECT. 373 `.symtab` functions.

Source: `opie-vendor/noah-libs/libnmdesktop/` (new): one .h/.cpp per vendor unit, a
hand-written Makefile (`make`, `make check`, `make sweep`, `make fd F=sym`, `NATIVE=1`), own
.gitignore. Members are public with their vendor offsets in comments; no numeric offsets in
code.

**Result (disassembly level; VM runtime: see Verification):**
- 363/373 `.symtab` functions identical (strict sweep with fdiff.sh 18d0cdd or later,
  locals and weak included; missing 0, extra 0).
- `check` identical: NEEDED/SONAME/RPATH, exports, imports, `.symtab` FUNC/OBJECT/FILE names
  (including moc's `C.NNN` locals and the three `std::__ioinit`). File size identical.
- `.data` identical. `.rodata` and `.data.rel.ro` have the vendor's sizes; they differ in
  319 and 12 bytes: our `.text` is 0x30 longer (the residue below), which moves the jump
  tables' targets; desktopbar emits its static initialiser mid-unit (the vendor's is last),
  so the `"/pics/np1000/system/tray/"` string moves; nsdiconareaview's constant tables
  (DIconCur, DIFloatZoom, setBigZoomIcon's `__PRETTY_FUNCTION__`) are in a different order.
  Function and string order match the vendor in every other unit, table order in all but
  nsdiconareaview.
- Residue (10 functions, register allocation / scheduling / block layout; the instructions do
  the same thing):
  - DesktopBar::drawBattery (6 diff lines: argument set-up order before `repaint`; every
    call spelling and branch order tried) and DesktopBar::setStatusIcon (115 lines, 0x1c
    longer: the vendor tests icon 7, 6, 8; a switch gives 7, 8, 6 whatever the case order,
    and if-chains give the vendor's test order with the case bodies in the wrong place).
  - NSDIconAreaView: setToMoveDownPg 2, initVariable 2, mousePressEvent 2, keyPressEvent 2
    (store/argument scheduling), moveReleaseIAPage 17 (+4 bytes), mouseReleaseEvent 22
    (tail-call block order; all 8 branch orders and an early-return wrapper tried),
    iconMovingActive 34 (loop registers; loop and declaration forms tried),
    icon_mouseMoveEvent 104 (+8 bytes; the start/dir selection and a register copy).

## Build details

- Flags (qmake release build): `mipsel-linux-g++ -O2 -fPIC -DQWS -fno-exceptions -fno-rtti`.
- Strings: the vendor sources were GBK. Ours are UTF-8 and compile with
  `-finput-charset=UTF-8 -fexec-charset=GBK`; the toolchain's i386 cc1plus needs the gconv
  modules of the host-i386 sysroot (`GCONV_PATH`, set by the Makefile).
- Link: `g++ -shared -nodefaultlibs <objs> -Wl,-soname,libnmdesktop.so.1 -Wl,--no-as-needed
  -Wl,-rpath,<vendor RPATH>` with the libraries in the vendor's NEEDED order; the crti/crtn of
  the vendor's glibc build from the rootfs (`.vendorcrt/`, as notes 40), which makes the FILE
  symbols and the file size identical.
- Native builds: `NATIVE=1 TC= QTDIR=... OPIEDIR=...` drops the RPATH and crt files.
- 64-bit: all ten sources pass `g++ -m64 -fsyntax-only -DQWS -Wint-to-pointer-cast
  -Wpointer-to-int-cast` with no diagnostics in our files.

## The classes

Sizes are the vendor's (o32; `sizeof(QWidget)` 156).

- **NSDesktop** (188; nsdesktop.cpp). `createNMDesktop(parent)` = `new NSDesktop(parent, 0,
  WStyle_Customize)`; the constructor passes `f | WStyle_Customize` on. It loads
  `$OPIEDIR/i18n/<locale>/libnmdesktop.qm` into a *local* QTranslator (vendor bug: the
  translator removes itself from qApp when the constructor returns), sets 320x240, white
  background, resetDesktopBg (`Config("qpe")` `[Appearance] DesktopBg`, default
  `data/system/turnon/bg/bg1.png`, then every child's resetDesktopBg), initUI. initUI: a
  QVBoxLayout with the DesktopBar (320x24) over a QHBoxLayout of NSDTabView (69x216) and
  NSDIconAreaView (251x216, `WStyle_Customize | WRepaintNoErase`), the signal wiring (the
  vendor's SIGNAL/SLOT spellings, spaces included, because they are string literals), and three
  hidden top-level windows: NSDSubMenuView, NSDAnimateView, NSDAppListView. setTask(app,
  status) 0..4: animation status 2 + task list add, task list remove, animation 0, 1, 3.
  Escape closes whichever top-level window is visible.
- **DesktopBar** (272; desktopbar.cpp): status bar. Task button (shown while applications
  run; opens the task manager), status icons (`pics/np1000/system/tray/`), clock (12/24 h from
  `Config("qpe")`), battery. `dbLoadPixmap`/`dbLoadImage` are free functions (exported).
- **NSDTabView** (288) + **NSDTabViewItem** (24): the page wheel; see nsdtabview.h. Rows of 29
  pixels in a 203-pixel endless strip; taps turn the tapped row into the frame (5-pixel steps
  every 10 ms), drags snap to the nearest row in the drag direction; a click sound
  (`IPhone.wav`) as rows pass, the sound device and amplifier (`echo 1 > /proc/jz/amp`) closed
  2 s after the wheel stops. Vendor quirks kept: `slotShowWA` mirrors a negative row
  (`iPressItem = -iPressItem`, not `+= n`) and leaks a `qstrdup` in its error message.
- **NSDIconAreaView** (388) + **NSDIconAreaViewItem** (8): one page of up to 12 icons per
  tab, pages scroll vertically (drag, Prior/Next, or the wheel's tabChange), a long press
  makes the icons wobble and draggable. Vendor quirks kept: iCurPage starts at 3;
  getIAImage clamps a negative buffer index to 3 (past `pPgPix[3]`; never reached, every
  caller passes 0..2); addItem with no AppLnk pushes a second focus entry.
- **NSDSubMenuView** (252) + **NSDSubIconAreaView** (352): the sub-menu window (an apps2/
  sub-directory). **NSDAppListView** (180) + **NSDTaskIconAreaView** (356): the task manager
  (switch / end task / end all). **NSDAnimateView** (292): the launch animation.

## How the identical code was reached (gcc 4.1.2 notes)

- Function output order is cgraph order (a DFS over the call graph; nodes are created on
  first use, inline helpers included), so source order is not address order, and a change to
  one body (a new inline call) can move other functions. The definition orders were found by a
  hill-climb over orders (a unit compiles in <1 s), scored on: function order, the unit's
  string order (gcc emits strings in output order), its static const table order (analysis
  order), and per-function code identity against the vendor (opcodes and registers, immediates
  masked).
- String order also follows branch order within a function: NSDTabView's playSound and
  initPlaySound emitted their error strings first until written as `if (ok) {...} else
  puts(...)`; the code was identical either way.
- The "global constructors keyed to X" name is the first public function *defined*
  (dbLoadPixmap, NSDIconAreaView's constructor, createNMDesktop).
- moc's `C.NNN` local names count gimplifier temporaries over the whole translation unit, so
  they depend on what the header includes. Reproduced with: desktopbar.h `<qdatetime.h>
  <qtimer.h> <stdio.h>`, nsdanimateview.h `<qimage.h>`, nsdesktop.h `<qlayout.h>`,
  nsdiconareaview.h `<iostream>` (the vendor's moc_nsdiconareaview has its own `__ioinit`)
  `<qtextstream.h> <qpe/resource.h>`. These are minimal sets that reproduce the numbering,
  not recovered facts (other sets also do). The includes also move register allocation in the
  .cpp files.
- Register allocation in a function depends on which definitions come before it, not only on
  the output order: NSDIconAreaView::addItem is identical with one definition order and not
  with another that gives the same output order.
- Branch order of if/else decides block layout and the stack slots of temporaries (e.g.
  NSDIconAreaViewItem's constructor: `if (img.load(...)) {...} else printf(...)`;
  NSDTabView::WMovingActive: `if (--count > 0) step; else stop;`).
- Other shapes that mattered: named locals (`int iPgTotal = pageList.count();`; a hoisted
  `int bpl = bw * 4;` in NSDIconAreaViewItem::drawImageInTransparentBg), operand order
  (`iWheelStart = iLastY - y + iWheelStart`), `(unsigned char)IsPlayWAVOnIdle() == 1`
  (librecorder returns int; the vendor compares a byte).
- Search loops are `for (i = 0; i < n; i++) if (match) break;` with the work after the loop
  (NSDIconAreaView::slotShowIA). Work inside the loop gets its constants hoisted into saved
  registers.
- A bool tested after being stored to a member shows up as `andi 0xff` on every test: the
  vendor tests the member (`bMoveDown`), not the parameter.
- `std::vector` indexing: `v[i]` gives `addu idx,base`; NSDIconAreaView::keyPressEvent has
  `addu base,idx` throughout, reproduced with `(&iFocusList[0])[iCurPage]` (the vendor's
  spelling is unknown; `iFocusList.begin()[iCurPage]` gives the same code but adds inline
  nodes that move the unit's function order).

## Verification

- Disassembly level: `make check` (identical), `make sweep` (363/373, above). The sweep
  needs fdiff.sh from np1501 18d0cdd or later: a5c25dd broke address-range mode and printed
  IDENTICAL for every function.
- 64-bit: syntax check above.
- VM runtime (np1501 VM, qemu-system-mipsel, rootfs image with our plugin written over the
  vendor's): a 32-step scripted scenario at 320x240. Steps: wheel taps (single rows, six in a
  row, three rows up) and drags both ways, a sub-directory icon opening the sub-menu window,
  Down/Right/Prior/Next keys, launching an application (animation), F1 back to the desktop,
  the task icon opening the task manager, ending a task, icon-area drags both ways, a long
  press, a tap on an empty area, a status icon, Escape, and the `desktopBgChanged()` QCop
  message. Vendor vs ours: 29/32 screenshots pixel-identical (clock masked); two vendor runs
  differ from each other on the same kind of steps. The three that differ are timing: shot 0
  (our screenshot caught the start-up progress bar still on screen; the desktop under it
  matches), 8 (focused icon blink phase) and 9 (launch animation frame vs application already
  up). qpe stayed up, no SIGSEGV in either run.
- Not covered: the extended-applications sub-menu ("1Search"), the battery/WiFi status
  updates (no driver in the VM), and the sound paths (librecorder plays nothing in the VM).
