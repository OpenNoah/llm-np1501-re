# 44 — VLO (光学实验室, the optics lab, virtuallab suite)

Status 2026-12-22: survey done; skeleton in opie-vendor `noah-apps/VLO` (the shared layers
copied from VLE, main, the path globals, createDefautDir, vloLoadPixmap). The VLO classes
(762 functions, 512 KB) are not reconstructed yet.

## 1. The reference binary

VLO is not in the np1501 firmware; np1501 only carries its pictures
(`pics/np1000.bak/VLO`, `pics/static/desktop/vlo.png`). The binary is in the np1380 rootfs:
`mnt/ProgFS/QtPalmtop/bin/VLO`, 1,764,628 B, md5 15f953687823ed5fe98760764fb1ed43, with
`apps2/virtuallab/04vlo.desktop` (Exec=VLO, Name[zh_CN]=光学实验室, V1.00 20081008),
`help/zh_CN/html/VLO.html` + `help/zh_CN/html/vlo/` and the pictures. It is the reference.

- MIPS, g++ 4.1.2 (118 objects in .comment), stripped. NEEDED: libqpe libnmui libpthread libnm
  libqte libstdc++ libm libgcc_s libc (no libfreetype, no libmadplayer, unlike VLE). RPATH
  `/home/jiangrd/1380/source/np1380_sdk/qt-2.3.10/lib`; .rodata has the same SDK prefix in
  qvaluelist.h's assert path, so the Makefile has the VENDORPATHS bwrap mode.
- 1682 exported functions (983,836 B), 242 exported data objects, 1191 imports. .pdr has
  2909 entries: like VLE, VLO exports only the globals it reaches through the GOT, so it was
  linked without -rdynamic (notes 16 §107).
- Exceptions on, no RTTI (as VLE).
- Vendor source paths in .rodata: `../nk2public/src/nk2messagebox.cpp`,
  `../vlpublic/vlmath.cpp`, `../vlpublic/pkgbrowser/{vlmainwnd,vlpkgbrowser,vlpackage}.cpp`,
  `vlomainwindow.cpp`, `vlocanvasview.cpp`.

## 2. Shared code with VLE, and which framework revision

Strict sweep (fdiff FD_STRICT=1 FD_DATA=1) of the functions defined in both binaries:

| pair | common | identical |
|---|---|---|
| VLO vs np1380's VLE | 916 | 897 |
| np1501's VLE vs np1380's VLE | 1660 | 1613 |

So VLO and np1380's VLE were built from the same NK2/VL*/CRichText revision. The 19 VLO vs
VLE(np1380) differences are app-specific (main, showMainWindow, createDefautDir, htmlMap,
VLMainWnd::initUI, VLPkgBrowser::toProcSearchPkg, ...: strings, paths, the main window class).
np1380's framework differs from np1501's (the one noah-apps/VLE matches) in:
VLLineEdit (init, both destructors; the np1380 revision has a QDoubleValidator at +204 and a
QIntValidator at +208, setInputDouble(), an (int) instead of a (double) constructor, and no
textChanged -> procTextChanged connection), readRecentFromFile, addRecentItemToList,
NK2SearchFileDialog::start, VLMainWnd::loadRecent, VLPkgBrowser::initTitleWidgets.

VLO-only code: 762 functions, 512,200 B. By class: VLOCanvasView 89, VLOUtensil 52,
DHPWidget 45, vloPropDialog 43, VLODongHuaPro 39, VLOMainWindow 36, VLOAnimationButton 36,
VLODotLampHouse 35, VLOLightObject 24, VLOKernelLight 24, VLOToolBox 22, VLOKernel 20,
VLOWhiteScreenWidget 19, VLODotLampHouseWidget 17, VLOLightBeam 16, VLOCoordItem 16,
VLOTriMedium/VLOSquMedium 15, vloLabSetDialog 14, the lenses and mirrors (VLORealConvex,
VLORealConcave, VLOIdealConvex, VLOIdealConcave, VLOConvexMirror, VLOConcaveMirror,
VLOPlaneMirror, VLOBallMirror, VLOIdealMirror) 8-12 each, VLOLineSegment, VLOProtractor,
VLOWhiteScreen 11, VLORay, VLONote 8, the QList<...> templates, 13 free functions.
Largest: vloPropDialog::saveData 26,872, DHPWidget::savedata 23,808,
VLOCanvasView::startToPlayAnimation 15,576, vloPropDialog::loadData 8,152,
vloLabSetDialog ctor 7,044.

.bss is 0xad0 bytes (VLE: 3.8 MB of simulation arrays); the VLO model is a QList of
VLOUtensil objects (g_utensilList) plus the VLOKernel ray tracer.

## 3. The np2150 build

np2150 has a different VLO (1,760,296 B): RPATH `/home/Murphy/work/np2150_sdk/...`, NEEDED
adds libfreetype, two imports fewer (QIntValidator, QDoubleValidator: np2150's VLLineEdit is
np1501's revision, no setInputDouble). Strict sweep: 1588/1677 identical. Most of the 89
differing functions differ by 2-4 lines of .rodata constant offsets; about 20 differ in code:
vloPropDialog::saveData (26,872 -> 25,448) and loadData, htmlMap, VLLineEdit,
VLOLightBeam/VLOProtractor/VLOLightObject/VLODotLampHouse redraw and readDataFromStringList,
VLOKernelLight::calOutputAngle2/3 and calBallCrossPoint*, VLMainWnd::loadRecent,
addRecentItemToList. So np2150's VLO is a different revision of both the framework and the VLO
code, not just another SDK path. Not used.

## 4. Resources

The binary reads `$OPIEDIR/pics/np1000/VLO/` (PICS_PATH; np1000 is a symlink to np1000.bak),
`$OPIEDIR/pics/np1000/nk2pub/`, `/mnt/Settings/VLO/` (recent.cfg, vlodata.conf),
`/mnt/Data/VLO/` (DATA_PATH; absent in the np1380 tree), `/tmp/vlo/`, `/mnt/vloiso/` (the
example packages, `.gtb`, loop-mounted; none in any firmware tree, so the example browser
is empty), the help file 光学帮助.nwf, and saves `.vlo` files under
`/mnt/UsrDisk/学习/理化实验室/光学实验室/`. np1501's `pics/np1000.bak/VLO` is not np1380's:
26 PNGs differ and 18 are missing (00.png..66.png, close*, title.png), so the np1380 set is
installed for tests.

## 5. Runtime check: the np1380 VLO on the np1501 VM

The np1380 VLO, its pictures, help, desktop file and icon installed into a scratch overlay of
the np1501 VM image (vendor libraries; nothing written to the trees on disk). It runs
(verification: VM runtime, screenshots): welcome screen, create, the five toolbox menus,
placing a point light, a real convex lens (by dragging), a white screen with its window, the
animation-button property window (DHPWidget, tabs 按钮属性/移动动画/转动动画), play/stop
(the ray tracing), 实验设置 (vloLabSetDialog), the lens property dialog (vloPropDialog), help,
the save prompt (是/否/取消), the save dialog, saving tv.vlo (394 B), the recent list,
reopening, and the example browser (empty).

One crash, a vendor bug: placing a lens or mirror with a tap (no drag) gives radius 0;
VLORealConvex::redraw paints into QPixmap(0, 0), the painter is active but has no QGfx, and
QPainter::drawLine dereferences it (SIGSEGV, core backtrace redraw <- createObject <-
toCreateObject <- mouseReleaseEvent). It crashes the same way with np1380's libqte, so it is
not a library-version difference.

## 6. Layout (opie-vendor noah-apps/VLO)

Flat, like VLE: the NK2 framework, the VL* framework, crichtext and ctextedit are copies of
noah-apps/VLE (committed HEAD), with VLO's values (gs_Caption 光学实验室, gs_PackageFlag "gx",
gs_PackageExt ".gtb", gs_isonode "/mnt/vloiso/", 光学帮助.nwf, the VLO_* path globals) and the
np1380 framework revision where it differs. VLO's classes get their own vlo*.cpp files.
The Makefile lists the objects in the vendor's .text order. The moc outputs are separate units
(moc_*.cpp, generated) linked after the sources, as in the vendor's build.

Third round (2026-12-23), files that differ from VLE's layout: vldeps.cpp is gone, its functions are
in the units the vendor has (vlpackage.cpp, vlinstructor.cpp for string2img, ...); new units
nk2pub.cpp, nk2public.cpp, vlodefs.cpp, vlopoint.cpp; ColorPanelButton is in
vlcolordialog.h. VLOPoint and the helpers vloAngle/vloDistance are in vlodefs.h, vloDist in
vlokernel.cpp, vloInRect in vloutensil.h.

## 7. State and numbers (2026-12-23)

Every VLO class is written (first pass), and the build links strictly. `make check`
against the np1380 binary: NEEDED, RPATH, imports and exports all identical. The np1380
framework's uncalled helpers are written out (§9 had them as the 9 vendor-only imports
and 10 vendor-only exports).

Strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1) over every FUNC in the vendor's .dynsym, global and
weak: all 1678 are defined by both builds, 1545 identical, 41 more that differ only in addresses or
in Qt's `__FILE__` path string, 6442 diff lines (2026-12-22: 1403, 36706; second round: 1494, 12550).

| part | functions | identical | address/path only | diff lines |
|---|---|---|---|---|
| VLO classes and functions | 723 | 641 | 30 | 4205 |
| framework (NK2, VL*, CRichText, CTextEdit, main) and templates | 955 | 904 | 11 | 2237 |

(The split is by name this time, templates count as framework; the second round's table split by
object, so its rows do not compare one to one.)

All functions, the unnamed ones included, with addresses resolved to what they point at: 2365 pairs,
none unpaired on the vendor's side, 2240 identical, 125 different. The 125 were compared by symbolic
execution of the two builds in step (calls with target and arguments, stores before each call, branch
conditions, returns, landing pads), then the rest by hand:

- 113 proven equal.
- 7 differ in the order of a load and a store through different pointers, or in how the same value is
  computed (initUI of VLMainWnd and VLPkgBrowser, NK2SearchFileDialog::start, CTextImage's D1, both
  vloLabSetDialog constructor bodies, startToPlayAnimation): read, same effect.
- vloPropDialog::saveData: the vendor compares a string length signed (`<= 0`), ours unsigned
  (`== 0`). No difference for a real length. The signed text costs 573 lines in loadData.
- drawLight: block order, and one load that ours does before a branch and the vendor in the branch.
- dealAhead33Byte, dealTailData: the loops are rotated differently, the same bounds and bytes.
- rotateImage: registers, and the operand order of one FP addition.

Initial data (np1501/scripts/datacmp.py VLO.vendor VLO, 2026-12-23):

    VLO: 141 objects, 0 differ, vendor-only 0
      static ok 26 words

It first reported 12 vendor-only words: the expected bytes of main's integrity check. The bytes were in
our source, but gcc had put the table into .rodata; the vendor's is in .data, 52 bytes after the first
one. Both are string-initialised (49 bytes), and the check compares through a pointer. main had no diff
line either way, only the resolved sweep showed it (4 lines, first taken for a naming limit of the tool).
In .rodata both hold the same strings (but for the SDK path in Qt's `__FILE__`). The vendor has extra
copies of a few, each used by its own function: "/mnt/mmc" and "/mnt/UsrDisk" (local const arrays), "cut",
"copy", "paste", "procTitleButtonClicked" (`__FUNCTION__` by the look of it), "1.0". Not reproduced.

The largest residues: startToPlayAnimation 710, openFromFile 678, saveToFile 525, htmlMap 518,
drawLight 392, CTextImage D1 302, toAdjustObject 282, VLFileBrowser::loadItem 270, animationPlay 255.
All are block placement, register choice and scheduling.

The vendor's uncalled helpers (kept, by decision) had pushed eight functions from identical to
2..316 diff lines in the second round. With the units, includes and definition order of the third
round, seven are identical again; NK2InputDialog::tryAccept has 2 lines. The cause was GCC 4.1's
internal numbering: the declarations a unit sees shift its internal IDs, and with them tied
inlining decisions, block order and registers. CTextImage's D1 is the one that went the other way
(0 -> 302, proven the same but for the order of independent loads and stores).

What the vendor's source looks like, found by the matching (each took a large residue to 0
or near it):

- Three tests in the order middle, high, low with a default (tab 1, 2, 0, else) are a
  `switch`, GCC 4.1's order for three cases. DHPWidget::savedata went from 2842 lines to 0
  as `switch` with cases 0, 1, 2, default. (These notes called it an if chain before.)
- The stack slots of temporaries run downwards in source order, which gives the order of
  branches: the menu loop of VLOMainWindow::procTitleButtonClicked, loadData's cases.
- Spacings are locals (`int gap = 5;`): GCC then keeps `x() + 5` apart from `+ width()`.
- Tables are indexed in the loop (`POP_MENU_TEXTS[i][j]`), not walked with a pointer.
- Coordinates are copied to locals before use; the type, name, id, rect and point1 of a
  utensil are read through inline getters. The pen positions (+368..+380) are four ints.
- The angle of a line has three separate quadrant branches (`sx < 0 && sy > 0`, `sx < 0 && sy < 0`,
  `sx > 0 && sy < 0`), and the point helpers take `const VLOPoint&`; QPoint arguments convert.
- Quadrant and clip tests, loops and `delete` are written out: `if (p) { delete p; p = 0; }`.
- The set and order of a unit's includes decides registers in unrelated functions (readGroupKeys
  452 -> 0). An automatic search over include orders found the ones used here.
- vloDist belongs to the kernel's unit, not to vlokernel.h: in the header it shifted GCC's
  numbering in every canvas unit.
- `long`: VLOCoordItem's origin and size, VLOToolBox::m_state,
  VLOMainWindow::hasInstructor().

Function order: 347 of the 1682 named functions are out of the vendor's relative order (778 at the
second round's commit). The sweep pairs by name, so order does not affect it.

Verification levels: the numbers are from the binaries (disassembly). VM runtime, ours
against the vendor binary on the np1501 VM, pixel-identical screenshots: welcome screen;
new experiment; lens and lamp menus; drag-placing 真实凸透镜 and 点光源; a move animation
(普通线段 + 方形介质 + 动画按钮, 移动动画 一次, 动态运行; before, mid-way, end and a
second run). Also: the 点光源 property dialog; the 动画 dialog's create, reopen, edit, save
and reopen on the move and rotate tabs (DHPWidget::savedata, with its warnings); mid-drag
outlines of a lens, triangle, ray, lamp, protractor and line; white screen and its window;
move, copy, paste, delete; a lamp with 关联实物, whose candle window rescales as the lamp
moves. Text-cursor blink is the only difference seen, and it varies between runs of one
binary. Second round (2026-12-23): rotation animation, the 同时动画 tab,
save, new, reopen and play again, 14 steps. A one-way rotation loops, so a screenshot
catches it at any angle: over 96 shots of the vendor and 96 of ours, all 16 frames of ours
are among the vendor's 17 (the 17th was caught in mid-draw). The other steps are identical
apart from that lens angle and the file size of the previous run's save in the list.

Behaviour bugs of our first pass found by the tuning, now fixed: drawOther placed the
checkboxes from rect().right() (1 px left); DHPWidget::btnClickOk emitted both createButton
and adjustPro when there was no utensil (the vendor emits one); showDotLampHouseRealPic
computed the height ratio only when it created the window, and without a parent (the vendor
recomputes and repaints an existing window); readyToCreateObject passed the two pen positions
to drawReadyGraph in the wrong order; the white-screen window was placed from the utensil's
rect instead of point1.

Second round (2026-12-23), also fixed: VLOLightObject numbers the rays of its foot from 51;
VLPainter::calArc divides by pi on both paths; readPackageInfo reports a missing info.xml;
VLOMainWindow::initUI clears m_bAutoRun; detectWhiteScreenImaging uses `0 <= dx < 5` and
sets the height ratio to 0 when the image is 35 px or more away; the 白屏窗体 menu item keeps
its check when the tenth window shows; calOutputAngle5/6 treat NaN as the vendor; the signal
order of four classes.

Third round (2026-12-23), what changes at run time against the committed text of the second round:

- rotateImage sums `x0 + (c * i + s * j)`, not `(x0 + c * i) + s * j`: a pixel of a rotated picture
  can fall on its neighbour.
- NK2SearchFileDialog's search loop tests for the stopped state before each directory, not after it.
- NK2TabBar::showLast had its first comparison the wrong way round (VLO does not call it).
- CTextImage's two warnings say `CTextImage:`, not `QTextImage:`.

Code moved in the third round (for ports of this source): vldeps.cpp split into vlpackage.cpp and
the units of its callers (string2img and parseRubric in vlinstructor.cpp); NK2 path globals and
picture loader in nk2pub.h/.cpp and nk2public.cpp; VLOPoint and the point helpers in vlodefs.h,
vlodefs.cpp and vlopoint.cpp; vloDist in vlokernel.cpp; vloInRect in vloutensil.h; NK2Config's class in
nk2config.h; ColorPanelButton in vlcolordialog.h (its own files are gone); the .moc includes replaced by moc_*.cpp units.

VM runtime, third round, ours against the vendor binary on the np1501 VM, screenshots compared pixel by
pixel (scripts in tmp/work/vlo/vm):

- The three saved experiments opened, played, stopped, and dragged at fixed coordinates (ex.sh, exr.sh):
  identical. smk.vlo loops its rotation, so it was compared in two parts: the drags without a play before
  them (7 shots identical), and the rotation as a set of frames, 248 shots of each binary: the same 16
  frames in both. A 17th image, seen once in the vendor, is two of the frames torn at row 54.
- file1, lamp1: identical, also with the final binary (the change in main came after the other runs).
- canvas1, save1: 52 of 52 shots identical in two rounds with slow drags. With fast drags the placed objects
  land up to a few px apart, in the vendor against itself too: the medium of save1 was off its usual place
  in 3 of 8 vendor runs and 1 of 8 of ours; the start of a line (pressed at x = 255, usually 259) in 12 of
  40 lines of the vendor and 5 of 40 of ours (alternating runs, host load 32..64). The shift is there before
  VLO gets the press event. Use slow drags for comparisons.
- save2: identical but for two 1 px wide spots the size of a text cursor. smoke1: the shots that catch the looping rotation
  differ in the angle; the others are identical.

## 8. VLO classes

One file per vendor unit, functions in vendor address order. Names the vendor never
exported are ours and are marked "uncalled" in the source.

- Units the survey did not split: the toolbox (VLOToolBox, 0x550630..0x552160) and the model
  globals with their free functions (getNumPrec, utensilNameToType, PtInRegion,
  appendToUtensilList, freeGlobalVar, initGlobalVar; 0x552160..0x552BB8, own static
  initialiser) are separate units (`vlotoolbox.cpp`, `vloglobal.cpp`). The picture loader
  vloLoadPixmap shares a unit with an uncalled icon-set loader (`vloloadpixmap.cpp`).
- The constant tables (FILE_FLAG, FILE_VERSION, IMG_DEPTH, UTENSIL_TYPE_NAME, CNAME,
  UTENSIL_LAYER_LEVEL) are in vlfree's unit (their .rodata follows vlfree's strings).
  FILE_VERSION is the string "1.0".
- The VLStorage unit has four file helpers after VLStorage::save: saveDataToFile,
  readImageFromFile, saveImageToFile, readDataFromFile. VLE has the image pair uncalled and
  unnamed (VLE names them readImageList/saveImageList). VLO calls them, so its dynsym gives
  the vendor names.
- VLNoteEdit: VLO's canvas reads the dialog's line list and colour after exec(), through
  two inline getters we added to VLO's copy (names ours).
- vlColorLabel has setColor(QColor) in VLO's framework revision (not in VLE's copy).
- The virtual at QMultiLineEdit vptr +400 is QFrame::setFrameStyle.
- moc order: signals and slots are declared in the vendor's moc table order.
- Each unit has its own copy of the NK2 picture directory
  (`QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"`), first in its static initialiser.

**The animation step** (VLOCanvasView::startToPlayAnimation, 0x543B60, 15576 B; the
m_animTimer slot, every 100 ms). For each entry of g_utensilStruct:

- Copy the utensil through the clipboard lists, unlink it from g_utensilList (it is never
  deleted), re-create it from the lists (createObject's body without setting
  g_pSelectedOne), and store it back in the entry.
- Move entries: speed 0..10 means 1..11 px per step (anything else 0). The first step puts
  the moved point (point1, or getSomePoint(part)) on the guide line's start. Then it steps
  along the line in one of four direction branches. The moved distance stays below the
  length, else the step is clamped to the full length.
- On arrival: 一次 (moveWay 2) stops the timer, 双向 (1) swaps the line's ends, 单向 (0)
  starts over.
- Rotate entries: speed means 1..11 degrees per step. The first step sets angle1 to
  startAngle and keeps the span. Each step is clamped at endAngle, and the rotation goes on
  while `rotated - |end - start| <= step`. 双向 swaps start and end.
- The entry's +56 is a double (degrees turned so far).
- The vendor fetches g_utensilStruct.at(i) again for every field, and the clamped move
  branch starts with a fetch whose result is unused. Both are kept.
- Residue −24 B: block placement and registers. The calls and branches are the same.

**Vendor bugs and quirks kept** (commented in the source):

- A lens or mirror placed by a tap (no drag) has radius 0. VLORealConvex::redraw then paints
  a 0×0 pixmap and the app crashes (SIGSEGV, also with np1380's libqte; §5).
- startToPlayAnimation returns without redraw() when re-creating fails. The first move step
  does not move a part of a square medium.
- The popup's 删除 does not redraw. detectWhiteScreenImaging picks 1.png below 5 px and
  0.png for 5..9 px. findDHUtensil casts every named utensil to an animation button.
- The DotLampHouse ratio is set only in the constructor. The lab-settings and property
  dialogs start sliders from uninitialised members. The angles of the animation button and
  its dialogs are read back with toInt.

## 9. Open items

- Done: the np1380 framework's uncalled functions behind the former 9 vendor-only imports
  and 10 vendor-only exports, all at the vendor's sizes. They are in NK2Window, NK2Widget,
  NK2Dialog, NK2MessageBox (the rest of Qt's QMessageBox; the shared box builder is Qt's
  textBox), NK2SkinButton, NK2TabItem, MyToolBar, VLPainter, vlmath, CTextEdit and
  CRichText. Smaller framework units still differ in size: nk2inputdialog, nk2table,
  nk2tabbutton, vlcolorlabel, vlfile, nk2spinbox, nk2config.
- What is left of the identity tuning is listed in §7; the framework function order was redone in the
  third round.

## 10. Host 64-bit check

Every source file (110 with the generated moc units, third round) compiles for x86_64, syntax only, with VLE's flags (notes 16 §114:
`-O2 -std=gnu++98 -fpermissive -fexceptions -fno-rtti -DQWS -Wall -Wextra
-Wint-to-pointer-cast`), the noah-qws Qt headers and the libnm/libnmui include paths. There
are 0 errors and no int/pointer cast warnings. Remaining warnings:

- (second round) 180 `offsetof` notes from crichtext's layout asserts (as in VLE).
- 50 Qt 2 moc pointer-to-member casts.
- 49 narrowing notes from a byte table in main.cpp (valid gnu++98).
- 3 strict-aliasing warnings from Opie's applnk.h.

Not linked or run on the host.
