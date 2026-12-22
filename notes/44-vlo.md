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

## 7. State and numbers

`make check` against the np1380 binary: NEEDED and RPATH identical; imports 107
vendor-only, 2 ours-only (the two VLOMainWindow constructors, not written yet); exports 909
vendor-only, 0 ours-only. Strict sweep: 839/912 of the functions both builds define are
identical. All but 6 of the 73 differing functions differ from the np1380 VLO exactly as
VLE's build differs from np1501's VLE (same line counts): VLE's open residues, inherited.
The 6: VLPkgBrowser::toProcSearchPkg/initTitleWidgets, NK2SearchFileDialog::start and a
QMap clear (the inlined ~QValueListPrivate sentinel delete lands in a different block in the
np1380 binary), VLFileBrowser::loadItem, VLMainWnd::initUI (a pointer table). (VLE's
readRecentFromFile residue does not occur here: VLO's copy is identical.)

Verification levels: the survey numbers are from the binaries (disassembly); §5 is VM
runtime of the vendor binary; our build has not been run.
