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
The Makefile lists the objects in the vendor's .text order. The vendor compiled the moc
outputs as separate units after the sources (their code is at the end of .text, in source
order); the copies still include their .moc files, as VLE does.

## 7. State and numbers (2026-12-22)

Every VLO class is written (first pass), and the build links strictly. `make check`
against the np1380 binary: NEEDED and RPATH identical; imports 9 vendor-only, 0 ours-only;
exports 10 vendor-only, 0 ours-only. All 19 missing names are reached only from unnamed
(uncalled) functions of the np1380 shared framework (§9).

Strict sweep (fdiff.sh 7fc5ce7, FD_STRICT=1 FD_DATA=1) over every FUNC in the vendor's
.dynsym, global and weak: all 1678 are defined by both builds (only the crt
`__libc_csu_*` are not paired), 1353 identical, 48519 diff lines.

| part | identical | diff lines |
|---|---|---|
| shared framework (NK2, VL*, CRichText, CTextEdit, mytoolbar, main) | 925/1003 | 6950 |
| VLO classes (vlo*, dhpwidget, vlokernel) | 428/675 | 41569 |
| weak (templates, inline Qt), counted in the rows above | 320/326 | |

The framework residues are VLE's open residues plus the np1380 revision deltas of §2.
The VLO classes are a first pass: same calls, with register allocation, scheduling, block
layout and inlining left to tune. The largest are DHPWidget::savedata (4143 lines),
VLOCanvasView::startToPlayAnimation (2413) and vloPropDialog::loadData (1487).

Unnamed functions (.pdr starts with no dynsym name), diffed in address-range mode: a vendor
unit's range is the densest cluster of the vendor addresses of the strong names one of our
objects defines (the vendor's moc code sits at the end of .text). In each unit, every
vendor-unnamed function is diffed against each of the object's functions the vendor does not
name, and pairs are taken greedily by fewest diff lines. Result: 366 paired, 257 identical,
14 unpaired (NK2TabItem, CRichText). The pairing is a heuristic. Where ours lacks the
np1380 function, the vendor function is paired with the wrong one of ours, so the 109
non-identical pairs are an upper bound, not a residue count.

Function order: 765 of the 1680 named functions are not in the vendor's relative order,
nearly all in the shared framework (np1380's order differs from the np1501 VLE we copied).
The sweep pairs by name, so order does not affect it.

Verification levels: the numbers are from the binaries (disassembly). VM runtime, ours
against the vendor binary on the np1501 VM, pixel-identical screenshots: welcome screen;
new experiment; lens and lamp menus; drag-placing 真实凸透镜 and 点光源; a move animation
(普通线段 + 方形介质 + 动画按钮, 移动动画 一次, 动态运行; before, mid-way, end and a
second run). The rotation animation is checked against the disassembly only.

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
- VLNoteEdit: VLO's canvas reads the dialog's line list and colour after exec(), so they are
  public in VLO's copy.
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
- Residue −36 B: the vendor's block reordering copies the part check into three of the four
  moved-distance paths and shares one rotation clamp block. The calls are the same.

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

- The np1380 framework's uncalled functions that our VLE-derived copies lack or write
  differently. They are behind the 9 vendor-only imports (pow, QImageDrag::decode,
  QLabel::setTextFormat/textFormat, QRegion(QBitmap), ...) and the 10 vendor-only exports
  (NK2MessageBox(QWidget*, const char*), NK2SkinButton::setIconSet(QIconSet),
  NK2TabItem::setPixmapData, CRichText::append, MyToolBar::setChildNo, VLPainter::Arc/Pie,
  CTextCharFormat(), CRichTextIterator::format, CTextHorizontalLine's vtable). They are in
  NK2MessageBox, NK2SkinButton, NK2TabItem, MyToolBar, VLPainter, vlmath, CTextEdit and
  CRichText.
- Identity tuning of the VLO classes; the framework function order (§7).
- The moc output as separate units at the end of .text (the copies still include it).

## 10. Host 64-bit check

Every source file (72) compiles for x86_64, syntax only, with VLE's flags (notes 16 §114:
`-O2 -std=gnu++98 -fpermissive -fexceptions -fno-rtti -DQWS -Wall -Wextra
-Wint-to-pointer-cast`), the noah-qws Qt headers and the libnm/libnmui include paths. There
are 0 errors and no int/pointer cast warnings. Remaining warnings:

- 180 `offsetof` notes from crichtext's layout asserts (as in VLE).
- 50 Qt 2 moc pointer-to-member casts.
- 49 narrowing notes from a byte table in main.cpp (valid gnu++98).
- 3 strict-aliasing warnings from Opie's applnk.h.

Not linked or run on the host.
