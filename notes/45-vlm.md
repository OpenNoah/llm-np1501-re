# 45 — VLM (力学实验室, the mechanics lab, virtuallab suite)

Status 2026-12-22: survey done; skeleton in opie-vendor `noah-apps/VLM` (the shared layers
copied from VLE, the path globals, createDefautDir, a placeholder VLMMainWindow). The VLM
classes are not reconstructed yet.

## 1. The binary

np1501 firmware `mnt/ProgFS/QtPalmtop/bin/VLM`, 2,852,716 B, md5
1999095876cc67e8d137f7301e11ced5. Launcher entry `apps2/virtuallab/00vlm.desktop` (Exec=VLM,
Name[zh_CN]=力学实验室, V1.00 20081008).

- MIPS, g++ 4.1.2 (157 objects in .comment), stripped. NEEDED: libqpe libnmui libpthread
  libfreetype libnm libqte libstdc++ libm libgcc_s libc (VLE's list without libmadplayer).
  RPATH `/home/1500/source/np1500_sdk/qt-2.3.10/lib`, the same SDK as VLE.
- 2036 exported functions (1,865,956 B), 377 exported data objects, 1235 imports. .pdr has
  2863 distinct function starts, so not every function is exported (like VLE: linked
  without -rdynamic).
- Exceptions on, no RTTI (as VLE). .bss 1.5 MB: like VLE, the model is a set of global
  arrays (s_obj 24,400 B, s_obj_force 103,200 B, protect 56,800 B, sh_ding 37,280 B,
  du_liang 8,800 B, gu_ding_dian 11,200 B, maincx 50,000 B, ...), all exported.
- Vendor source names in .rodata: `../nk2public/src/nk2messagebox.cpp`,
  `../vlpublic/vlmath.cpp`, `../vlpublic/pkgbrowser/{vlmainwnd,vlpkgbrowser,vlpackage}.cpp`,
  `vlmdraw.cpp`.

## 2. Shared code with VLE

Function-by-function strict compare (fdiff FD_STRICT=1 FD_DATA=1) of np1501's VLE and VLM,
pairing functions by name, or by VLE's class renamed with VLM's prefix (VLECanvasView ->
VLMCanvasView, vleX -> vlmX; calls into renamed classes are mapped back before diffing):

| | functions | bytes | identical |
|---|---|---|---|
| framework (same name) | 933 | 484,964 | 912 (431,940 B) |
| VLE classes, renamed | 258 | 202,204 | 147 (23,624 B) |
| VLM only | 845 | 1,178,788 | |

So VLM was built from np1501's framework revision, the one noah-apps/VLE matches (VLO is
np1380's, notes 44 §2). The framework functions that differ are app-specific: htmlMap,
main, createDefautDir, showMainWindow, VLMainWnd::initUI, VLPkgBrowser::toProcSearchPkg and
initTitleWidgets, VLFileBrowser::initTitleWidgets/loadItem, the recent list
(readRecentFromFile, addRecentItemToList) and the program interpreter (runcx, jdpd, sto01,
stotree, nowzx). Many differ only in data addresses (2-6 lines). VLE's own classes exist in
VLM under VLM names (program/variant windows, VarbCurve, BaseAttr, CurveSetup/Wnd, ToolBox,
Draw, MainWindow, CanvasView); the large ones are adapted (e.g. VLMVarbCurve has other
member offsets). A few framework functions VLE never linked are new here: VLLineEdit's
base-object constructor/destructor (VLMNumLineEdit derives from it), NK2Merge2Image,
NK2SkinButton::setIconSet, NK2MultiLineEdit's constructor.

VLM-only code by class: the free functions 226 (398 KB: the kernel and the Draw_* family),
vlmSetItemPhysic 107, VLMCanvasView 51 (+ the renamed ones), vlmSetItemFace 57,
VLMMainWindow 23, vlmSetItemVariable 13, vlmLabSetClass 16, VLMRealTimeData 24,
vlmSportObjectSet 30, vlmSetItemBlink 17, VLMFuZhuPara, VLMAngleSetup, vlmVectorShowSet,
VLMObjectPara, VLMDistanceSetup, vlmSetItemDynamic, vlmSetItemVector, vlmSetItemHelp,
VLMCoordScaleSetupDlg, VLMSelectObject, VLMFlashData, vlmDengShiMian, vlmEleWin,
vlmBackPixmapSet, VLMCoordItem, VLMPositionSetWnd, VLMRealTimeSetup. Largest:
jisuan_du_liang 44,012, draw_flash 37,432, VLMMainWindow::load 31,176, Draw_obj_v 27,768,
vlmSetItemVariable::init 25,368.

## 3. Unit order

The vendor's .text, by address: the NK2 framework, VLKeyboardPanel, VLLineEdit; VLM's
windows and dialogs (variant and program windows, the vlmSetItem* pages and the other
setting dialogs, the curve windows, VLMFlashData); vlcrypt, vlmath, VLPainter, VLStorage, the
colour family, VLNoteEdit, the file/recent/mount layer, VLMainWnd, the package and file
browsers, VLInstructor, CTextEdit, CRichText; main, VLMMainWindow, VLMCanvasView, VLMToolBox,
VLMCoordScaleSetupDlg, VLMDraw with the Draw_* free functions (vlmdraw.cpp), VLMPositionSetWnd,
VLMPainter, VLMCoordItem, the path globals with showMainWindow and createDefautDir,
VLMRealTimeSetup/Data, the program interpreter; the moc outputs (separate units); last the
simulation kernel (kernel, deal_*, f_*, each_*, Tb_fun*, Ct_fun*).

## 4. Resources

`$OPIEDIR/pics/np1000/VLM/` (PICS_PATH; 107 files in np1501's pics/np1000.bak/VLM),
`$OPIEDIR/pics/np1000/nk2pub/`, `/mnt/Settings/VLM/` (recent.cfg, vlmdata.conf), `/tmp/vlm/`,
`/mnt/vlmiso/` (the example packages, `.ltb`, loop-mounted), the help file 力学帮助.nwf,
saves `.vlm` files under `/mnt/UsrDisk/学习/理化实验室/力学实验室/` (VLM_DEFAULT_DIR) with
pasted pictures in its `贴图/` sub-directory (VLM_PASTEPICTURE_DIR, new in VLM). Unlike VLO,
the firmware ships example packages: eight `同步试题/力学-*.ltb` and 力学帮助.nwf in that
directory. Package flag `lx`, extension `.ltb`.

## 5. Layout (opie-vendor noah-apps/VLM)

Flat, like VLE and VLO. The framework files are copies of noah-apps/VLE (committed HEAD)
with VLM's values (gs_Caption 力学实验室, gs_PackageFlag "lx", gs_PackageExt ".ltb",
gs_isonode "/mnt/vlmiso/", 力学帮助.nwf, the VLM_* path globals). The path-globals unit
(vlfree.cpp) follows VLM's static initialiser: PICS_PATH first, no DATA_PATH, the new
VLM_PASTEPICTURE_DIR, and createDefautDir also creates that directory. The Makefile is
VLO's form (vendor link order, PARTIAL link, `make check` with RPATH, `make fd`,
VENDORPATHS) plus the record check. 64-bit conventions as VLE (notes 16 §114-115):
vlrecoff.h and vlreccheck.sh, with VLM's records in vlmrecords.h.

## 6. State and numbers

`make check`: NEEDED and RPATH identical; imports 152 vendor-only, 0 ours-only; exports
1398 vendor-only, 0 ours-only. Strict sweep of the 930 functions both builds define: 854
identical. Of the 76 others, 68 differ exactly as VLE's build differs from np1501's VLE
(same line counts: VLE's open residues, inherited; 3 of them are the weak symbols named
below); 4 are the placeholder VLMMainWindow
constructors and destructors. The VLM-specific rest: VLPkgBrowser::toProcSearchPkg (213
lines: same calls, the QStringList cleanup blocks placed differently; the same family as
notes 44's QMap case), VLFileBrowser::loadItem (270, VLE 274), VLMainWnd::initUI (22: the
register allocation around the pointer table; VLE's build differs from VLE by 341 there),
and a QMap clear whose only difference is the decoded string at a data address.

For VLO (np1380 framework): three inherited VLE residues are weak symbols, so VLE's sweep
list (strong symbols) never showed them: PKGIconViewItem's constructor (76 lines),
VLRecentListItem's constructor (64) and QMap<long,NK2TabItem*>::operator[] (115). VLE's own
build differs from np1501's VLE by the same counts there. Also, np1501's scripts/fdiff.sh
changed on 2026-12-22 (branch lines are kept now): VLE's sweep went from 1074 identical /
31,533 lines to 1066 / 49,567 for the same binary, so sweep numbers from before that date
are not comparable with later ones.

Host x86_64 syntax check (notes 16 §114 flags): every file compiles, 0 errors, no
int/pointer cast warnings.

Verification levels: survey numbers and the sweep are from the binaries (disassembly).
Runtime checks start in §9 (qemu-user, then the VM).

## 7. VLMMainWindow (vlmmainwindow.h/.cpp)

VLE's VLEMainWindow (notes 16) adapted: a 340-byte NK2Dialog with eleven title buttons
(four menu buttons 文件/编辑/度量/程序, a spacer, 实验指导, 变量曲线, 实时数据输出, 运行, 停止,
删除), four lazily built popup menus (MENU_TEXTS, 144 B at 0x6da420), a VLMCanvasView body
with a floating VLMToolBox, run/pause/stop, a QString file path and a background picture.
The header lists the field offsets.

- One vendor unit, 0x56a5c0..0x57faa0. The static initialiser (0x56d5e0) sits in the
  middle of it, after read_qstring_from_file. The menu popup points s_menuPos are built
  there and read by the dispatcher at the end of the unit through local GOT entries. The
  class's weak thunks follow procTitleButtonClicked. vlmLoadPixmap (0x57faa0) is its own
  unit; it stays in vldeps.cpp, as in VLE.
- The moc output is compiled as a separate unit (Makefile `MOCUNITS`, rule `moc_%.cpp`),
  as the vendor built it. `#include "x.moc"` at the end of the .cpp changes gcc 4.1's
  register allocation in initTitleWidgets. **For VLO's agent:** any class whose moc code
  sits apart from its unit needs the same treatment.
- save/saveCurrentFile/procSave return `int`, not bool. The callers test `r == 1`
  (`xori; sltiu`), not `r != 0`.
- NK2SkinButton::setIconSet(QPixmap, QPixmap, QPixmap) (0x444f00) is new to the copied
  framework (VLE never linked it). It matches the vendor exactly.
- Strict fdiff: 54 of the 57 functions match. Differences: procSave (174 lines, register
  and stack-slot allocation only, the same family as VLE's procSave residue);
  initTitleWidgets (2, decoded-data annotation); write_qstringlist_to_file (2, the
  qvaluelist.h path, which VENDORPATHS=1 resolves). save() and load() (22 KB and 31 KB of
  field-by-field fread/fwrite) are not written yet; they come with the typed model records.
- Skeleton headers for the classes it calls (canvas, toolbox, dialogs) declare only the
  members used so far. Their padding to the vendor sizes is compiled only on 32-bit builds
  (`!__LP64__`; gcc 4.1 has no `__SIZEOF_POINTER__`).
- qemu-user finding: functions resolve lazily, but an undefined *data* symbol (PHY_S)
  aborts loading. A VM run therefore needs every referenced model global defined.

State on 2026-12-22: `make check` shows NEEDED and RPATH identical; imports 129
vendor-only and 50 ours-only (the canvas/toolbox/dialog/model symbols the main window
references and nothing defines yet); exports 1335 vendor-only, 0 ours-only. The sweep
finds 909 of 985 common functions identical. The host 64-bit check is clean.
Verification: disassembly only.

## 8. Model globals, records, toolbox

- **Kernel unit** (vlmkernel.cpp, 0x633950..0x6551c0): the model globals in address order
  with the vendor's initial values (.data 0x6da580..0x6da644, .bss 0x72aaa0..0x84dc64); the
  unit includes <iostream>, so its static initialiser starts with ios_base::Init. The
  vendor's .bss has two unreferenced 4-byte holes, before jian_qie (0x72aac0) and PHY_NO
  (0x72aac8); ours are packed.
- **Records** (vlmrecords.h) are generated from save()'s fwrite field map; field names are
  offsets (i0, d8, s24, padNN). Vendor struct names where symbols exist (GU_DING_DIAN,
  DU_LIANG, ZHU_SHI, ZHU_SHI_S, OPERATE). The variable/program tables reuse VLE's bl/allbl
  and cx/allcx layouts as plain structs. Size asserts only on 32-bit. S_OBJ_FORCE (2064 B,
  s_obj_force[50]) is runtime-only and laid out from deal_new_all's reset.
- **VLMToolBox** (vlmtoolbox.cpp, moc separate): VLE's toolbox with six menus, 29x163.
  The menu buttons' rects are 2 px wider than VLE's ((0,y)-(29,y+22)); the popup's x comes
  from them. The static initialiser is a local symbol, so the symbol sweep did not see the
  difference; the VM screenshot did (§9).

## 9. Canvas startup, the qemu-user harness and the VM run

Written: VLMCanvasView's startup path (constructor, initUI, newProject, initGlobalVar,
initLianData, prepareObjects, paintEvent, destructor, setKey, redrawAll, the VLMCoordItem
forwarders), VLMDraw's methods with prepar_obj/drawStaticObj/drawDynamicObj and
NK2Merge2Image (defined in the VLMDraw unit, 0x5c25b0), the VLMPainter unit with
setGndColor, the whole VLMCoordItem unit, deal_new_all, and VLMRealTimeData's static
window functions.

- **vlmpending.cpp is temporary.** A new experiment calls about 200 KB of code that is not
  written yet: 24 Draw_* functions, jisuan_du_liang (44 KB), write_bl_back (21 KB),
  kernel(), runcx, deal_mukuai_*, jisuan_sheng_ding_c. The canvas slots and mouse handlers
  are also there, because the moc table and the vtable reference them. Each has an empty
  body. On an empty model the vendor's versions do nothing visible either. Entries are
  removed as the real functions are written; the file goes when it is empty.
- setGndColor is declared `throw()`. VLMCoordItem's constructor tail-calls it, and gcc 4.1
  only tail-calls from inside a constructor's cleanup region when the callee cannot throw.
- Source shapes the vendor code needs: drawAxes uses one loop variable per axis (gcc makes
  the second induction variable); VLMDraw::initCanvas has the `new` in both arms of each
  test; paintEvent tests the running case first.
- **qemu-user harness** (scratch tools, not committed): the patched qemu-mipsel inside
  bwrap (no network, private IPC/PID, the rootfs read-only with a throw-away overlay), on a
  QVFb framebuffer. The vendor's VNC driver is unusable: it binds 0.0.0.0 and sends a
  garbled frame. Under qemu-user the canvas stays black for both builds (no axes), so
  qemu-user screenshots do not show the coordinate drawing.
- **VM run** (np1501 vendor rootfs on scratch overlays; the binary fetched over HTTP;
  started from the serial debug shell with qpe's environment). Input lags about 10 s behind
  the VNC events. Vendor, ours, vendor, ours (after the toolbox fix), vendor: the welcome
  screen, the main window after 创建新实验 (axes and scale labels), and the first toolbox
  menu (运动对象/滑块/平板/斜面) are pixel-identical.

State on 2026-12-22: `make check` shows NEEDED and RPATH identical; imports 117
vendor-only, 31 ours-only (the functions not written yet); exports 1072 vendor-only, 5
ours-only. Those 5 are SUB_STRUCT/S_OBJ/OPERATE destructors and PROTECT's constructor and
destructor, emitted out of line because the kernel unit's inlining differs from the
vendor's while most of the unit is missing. The sweep finds 997 of 1126 common functions
identical. Every placeholder differs, of course. Among the real new code: deal_new_all
(630 lines), prepar_obj (326, register allocation and loop-invariant placement),
VLMCoordItem::draw (20), initLianData (4, store order).
The host 64-bit check is clean.
Verification: VM runtime (the screens above), qemu-user, disassembly.

## 10. Kernel, run path, notes, the interpreter

- **Kernel unit complete** (vlmkernel.cpp, vendor order through kernel()). All call
  multisets match. kernel() is 0x2488 B against the vendor's 0x2554, and its call order differs only
  by block layout. The unit is built with `-fno-exceptions` (Makefile rule): the vendor
  unit has no FDEs. Functional fidelity first (same FP expression order, same call set).
  Vendor bugs stay literal and commented (Tb_fun index mix-ups, ji_suan_jing_ding, force_z,
  f_BA's uninitialised speed, bare unused libm calls, the slope friction reading the
  slope's mukuai_ya).
- **Records copied by the implicit operator=.** play/stop save and restore the model
  tables with plain struct assignment. The vendor's implicit operator= copies member by
  member and skips the alignment holes, so S_OBJ and GU_DING_DIAN have no pad members
  (the compiler leaves the holes). The sizes are still asserted on 32-bit. **For VLO's
  agent:** a record copied by assignment must not carry explicit pad members, or the copy
  differs.
- **Run path**: VLMCanvasView::play, stop and procTiming, and VLMDraw::runStep, are
  byte-identical. runStep returns movin's result as int. procTiming treats runcx() == 0 as a
  program error and stops after one tick.
- **Notes**: str_bl_to_str (vlmdraw.cpp, @0x5f59a8) is VLM's own, not VLE's: GBK bytes,
  `{name}` replaced by the variable's value (text_out_bit > 0: gcvt, < 0: xiaoshu_bit), the
  scan restarting after each replacement. An unknown name returns the text unchanged and
  drops the text_obj_bl result. Draw_zhu_shi draws the zhu_shi table (kind 2 boxed with a
  shadow); Draw_zhu_shi_s draws the text boxes (zhu_shi_s, one QStringList line per row)
  into the static pixmap and does not restore the painter. allbl::nametoindex is inline
  in VLM.
- **Interpreter unit** (vlmcal.cpp, 0x6150c0..0x619b40, after VLMRealTimeData): VLE's
  vlcal.cpp moved to doubles and char buffers. alltreecal uses atof and
  `QString::number(v)` (6 digits), with no try around a second toDouble. Division by 0 is
  an error. pd, jdpd and pancal take GBK bytes; pancal(QString) wraps pancal(const char*). runcx copies the
  program's lines into a local char[500][100] first (program 0 from maincx, which load()
  fills) and knows 暂停/停止 (only while running; end the program), 运行/继续运行 (not
  from program 0) and 退出. Vendor quirk kept: 判断 passes its condition to pd with the
  closing ')' still on it (循环 cuts it); atof stops there. VLE's renamebl is
  change_name_in_mybl here. All 13 functions have the vendor's call sequence; 6 are
  byte-identical.
- **Test files**: the `.ltb` packages are ISO images. In 力学-高中人教v1.16.ltb, v1/c2/w7003
  (自由落体) has no program (program 0 has 0 lines). Its stop at T=3 with seven strobe images
  comes from the strobe code (draw_flash), not from a program. Programs that use 暂停:
  v2/c7/w7017. The programs work on object variables (运动对象1.x, ...), which jisuan_du_liang
  fills and write_bl_back applies.
- **FP residue**: after one tick the vendor's s_obj[0].v is exactly -0.49, while its own
  start-vy (d320) is -0.49000000000000044, the same as ours. The vendor therefore rewrites
  v after the kernel, most likely through the variable round trip (jisuan_du_liang →
  myallbl strings → write_bl_back). Ours differs by ~1e-14 until those land.
- **qemu-user caveat**: screens are black under qemu-user for both builds (§9). An
  "identical" qemu-user screenshot says nothing about the drawing; use the VM.

State on 2026-12-22 (later): `make check` shows NEEDED and RPATH identical; imports 84
vendor-only, 53 ours-only; exports 901 vendor-only, 1 ours-only (ZHU_SHI::ZHU_SHI(), which
the vendor inlines in the kernel unit's static initialiser). Sweep list: the vendor's
.pdr/dynsym function list intersected with every FUNC symbol of our build: 1063 of 1263
identical. Host 64-bit check clean (54 files). VM: the w7003 loaded screen is pixel-identical
to the vendor's, notes included; play makes the ball fall with its trace, and stop
restores the start state. w7001 lacks the dotted path and the 起点 label (Draw_* not
written yet). Verification: VM runtime (screens), qemu-user with gdb (s_obj values),
disassembly.
