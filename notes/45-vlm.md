# 45 — VLM (力学实验室, the mechanics lab, virtuallab suite)

Status 2026-12-23: every function with a name (exported) reconstructed (opie-vendor `noah-apps/VLM`); 112
uncalled ones without a name are not (end of §13). The current numbers and the verification level are in §13. The sections are in the order
of the work; numbers inside them are from their time.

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
VENDORPATHS). The records are real types (vlmrecords.h) without written-out offsets, so
vlrecoff.h and vlreccheck.sh are gone.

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
  field-by-field fread/fwrite) came later (§10, §12).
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

- **vlmpending.cpp is temporary** (removed since, §12). A new experiment calls about 200 KB of code that is not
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
- **FP residue** (solved, §11): after one tick the vendor's s_obj[0].v is exactly -0.49, while its own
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

## 11. Variables, apparatus drawing, vectors, strobe images

vlmdraw.cpp now has every function of the vendor's draw unit (0x5c2310..0x608d20).

- **Variables**: jisuan_du_liang fills myallbl from the model, write_bl_back writes the
  object properties back (myallbl.b[i].i4 == 3, named `<object>.<property>`), text_obj_bl
  evaluates a text's variables. Values travel as 6-digit text, so an object's position and
  velocity are rounded on every tick. **This is the ~1e-14 residue of §10**: with these
  functions in place s_obj is bit-identical to the vendor's after 10 ticks of w7003 (all
  50 records up to the name pointer; qemu-user with gdb).
- **DU_LIANG** lost its explicit pad (copied by assignment, as in §10).
- **Apparatus**: Draw_* for all kinds, _z_line (springs), the fixed-end and corner marks,
  field and equipotential lines (Draw_dianlixian, Draw_deng_shi_mian). Vendor bugs kept
  and commented: the frame of a zero field is drawn at EA[PHY_NO], Draw_gu_ding_dian fills
  a 1000-byte GBK buffer that nothing reads, the name tables are read one past the end, a
  missing sub_struct is index -1.
- **Vectors** (Draw_obj_v): c460..c476 choose them. Velocity, acceleration and forces are
  20 pixels per bili unit, at most 1200. The forces come from s_obj_force; the resultant is
  d0/d8 plus the pressures at rest and m*a while running.
- **Strobe images** (draw_flash): every d416 seconds an object with c412 leaves its picture
  (bitmap_flash), vectors (c443..c459) and labels (c432..c442) on the static pixmap, and a
  block of text (T, x, y, vx, vy, ax, ay) is added to g_strFlashData whether or not the labels
  are on. d424 is the next time. Vendor bugs kept: two ordinates of the arrows use i352
  instead of y, and only the first number of each data line takes abs(text_out_bit).
- **VLMPositionSetWnd** (0x608d20..0x609de0, own moc unit): 位置校正, asked by
  s_obj_TB_CT_position when a ball is put down within 1.5 radii of a track: leave it, put it on the
  surface, or put it on the middle. The unit is byte-identical. s_obj_TB_CT_position needs no
  question for wedges.
- **Canvas**: VLMCanvasView::drawEqualForceFace and drawElectricPowerLine (into
  m_image236/m_image232, with a wait dialog).

- **Associativity in the kernel**: a stop of both programs at the same simulation step showed
  last-bit differences in the rope experiments' records (d200, d312, d320, d336) although every
  frame was identical. Cause: products and sums written as left-to-right chains where the vendor
  groups them. The vendor has `S_movin * (invm * F)` (kernel), `dx * (v * c) / L` (f_Sh, f_gan),
  `dx * (e * k) / L` (f_Th, each_Th), `m * (v * e)` (bump, bump_mukuai), `v * (q * B)` (f_BA),
  `S_movin * (s * u)` (Ct_fun), `y + (h3 + h3)` (the slope's base line), `s * (h * 0.5)`
  (f_moca_with_mukuai) and a right-nested sum for a block kept on its board or slope
  (deal_mukuai_positoin, Draw_obj). All corrected; every arithmetic expression of the kernel and
  draw units was then compared with the vendor's as a tree. What still differs there is
  code the compiler duplicated or merged, with the same grouping. **For VLO's agent:** op
  counts and call sequences do not show a wrong grouping; a multiplication count that is off by
  one was the only hint.

- **Two real bugs** in the kernel as committed with report 05, found by comparing single functions
  on random models (qemu-user, below) and fixed; none of the 44 example experiments reaches them:
  tb_moca_f took sin for cos and cos for sin on a sloping track (the pressure is
  `fy*cos - fx*sin`), and ct_moca_f stored dx*dx in s_obj_force.d1984 where the vendor stores the
  pressure without the centripetal part.
- **Compare senses**: `!(a < b)` and `b <= a` differ for NaN, and the vendor's source has one of
  them on purpose or by accident. 28 kernel functions had the other sense, and seven tests more
  (each_sh_position, need_each_sh_position, deal_mukuai_positoin, Ct_fun_in, pancal, two version
  tests in load) were still wrong after random runs with NaN input: only counting the compare
  opcodes (c.lt against c.le) per function in both binaries showed them.
- **text_obj_bl never finds an object on the device.** It compares `kind == "<GBK bytes>"`;
  libqte's QString == const char* sign-extends the bytes, so a character above 0x7f never
  matches, and `{运动对象,name,property}` in a text always gives 0. It also stops at s.length()
  characters while it indexes GBK bytes. Both are the vendor's and kept.
- **write_bl_back** looks up sibling variables (`.y` while handling `.x`) without a check: a
  file with an incomplete set of an object's variables reads myallbl.b[-1] and crashes, vendor
  and ours alike.
- **How the author wrote the kernel** (found by matching, use it for VLO too): `for (int i = 0; ; i++)
  { if (TAB[i][c] == 0.0) break; ... continue; ... }`, no record pointers (`s_obj[n].d152` spelled out
  every time), x before y (gcc 4.1 reverses the two stores, so the disassembly shows y first),
  no inner loop over table columns, `if (type == 1 && e >= 0)` with the integer test first,
  ends of a line read into x1, y1, x2, y2 first, and `x - (a + b) * 0.5` (gcc turns it into
  `+ -0.5 *`). Text written in the shape of the disassembly never matched; this did, often at once.
- **f_BA** divides by v, which is not set when there is no magnetic field; the kernel only
  calls it with one.
- **VLPainter::calArc** divides by pi for both signs of a1 (0x507d34 is the delay slot of the
  bgez); the "missing /pi" quirk noted for VLE does not exist. **VLPackage::readPackageInfo**
  sets m_errCache = 2 when info.xml is missing (0x525ad4), returns nothing, and is identical now.

- **The kernel in the author's style** (round after report 06): 12 more kernel functions identical and the rest much closer
  (kernel 2497 -> 68 lines, deal_mukuai_positoin 1234 -> 2). What did it: no temporaries at all
  (`s_obj[(int)SH[n][5]].d152` written out each time), one if/else per result, whole-record assignment
  in the table clean-ups, a loop variable per loop, and loops as `for (;;) { if (end) break; ... }`.
  **DING_ZI and HUA_LUN lost their explicit pads** (copied by assignment; the size stays the same through
  alignment). deal_du_liang_data has a small inlined helper, "variable name to index, or -1"; its
  name (`bl_name_to_index`) is ours.
- **The slip to avoid**: `"" == SH_name[j]` and `SH_name[j] == ""` are different operators of libqte. A
  "tidied" comparison showed up only as an import missing in `make check`.

**State**: `make check`: NEEDED and RPATH identical; imports 77 vendor-only, 50 ours-only; exports
871 vendor-only, 0 ours-only. Strict sweep: 1127 of 1292 common functions
identical (kernel unit 65 of 89); of the 1240 names both binaries export, 1083. Host 64-bit check:
56 files, no errors, no int/pointer warnings.

Four functions change their registers when *other* functions of the unit change (ZHU_SHI_S's
destructor and its inlined copies in deal_new_all and deal_zhu_shi_s_data; deal_e_th_data), with the
same source and headers. Judge them last. deal_zhu_shi_s_data and deal_e_th_data matched with an
earlier state of the unit and differ in registers now (51 and 57 lines).

**Verification level**: the identical functions by matching. For the rest: call sequences, grouping
of FP expressions and compare senses against the disassembly, and one run of all 44 example
experiments (qemu-user, vendor and ours, the simulation stepped by a fixed number of ticks, up to
600 or until the experiment stops itself): every QPainter call, the image, PHY_t and s_obj are the
same at every tick. On the VM the same experiments photographed at a wall-clock moment differ by
up to ~2000 pixels in 12 of 44, vendor against vendor too: most likely the moment of the photo, which is
an inference (no run synchronised the photo with the tick).

The kernel functions rewritten after that run were not run on the device or in qemu. They were compared on
the host with the version of report 06 (the one the 44 experiments ran, plus small later changes): both kernels as shared objects in one process, 22
functions, 100000 random states each, all model globals the same (tolerance 1e-7; 2185 of 2278 lines
reached; 168 of 180 planted errors caught). That shows old == new, not new == vendor.

(The numbers above are those of the kernel round; §12 has the current ones.)

## 12. Editing, save(), the property and curve windows

No placeholder is left: vlmpending.cpp is gone, the link has no unresolved symbol, and every
function the vendor exports exists here except ZHU_SHI's weak destructor (always inlined here)
and the unreferenced ones below.

- **Canvas editing** (vlmcanvasview.cpp): one create* function per E_CREATE_KEY; findObject returns what
  is under the pointer as adjust_key + PHY_NO; adjustObject drags it (m_corner is the grabbed
  corner or end, 0 the whole); procObjectAttribute opens the window for adjust_key; deleteObject.
  adjust_key: 1 object, 2 EE, 3 EA, 5 BA, 6 MMM, 7 ZZ, 12 TH, 13 E_TH, 14 TB, 15 CT, 16 SH, 17 E_SH,
  18 GAN, 19 E_GAN, 20 nail, 21 pulley, 51 fixed point, 52 vector tip, 62 note, 101-104 measurements,
  300 curve window, 1000 text note, -1 origin.
- **save()** writes the model field by field; the version is "%f" of 7.0 (10 bytes). The table
  lengths are counted with `for (n = 0; n < 20; n++) { if (NAME[n] == "") break; }`.
- **Dialogs**: vlmSportObjectSet with seven pages (vlmsetitem*.cpp), the measurement windows (VLMDistanceSetup,
  VLMAngleSetup, VLMObjectPara, VLMFuZhuPara), the curve group (VLMCurveSetup, VLMBaseAttr, VLMRelatedVarb,
  VLMVarbCurve, VLMCurveWnd), VLMFlashData, the variable and program windows, four settings dialogs.

Vendor behaviour kept:
- g_strFlashData starts empty. A second static string of vlmflashdata.cpp (0x6de698), which nothing uses, holds the text of an
  old VLMFlashData::initUI.
- The last slot of a 20-row table (index 19) is never used by create*; the rails search 21 rows.
- Deleting asks first, unless jian_qie is 1 (cut); the object's variables go too. A curve window is
  deleted without a question.
- findObject tests the corners of a damping medium twice. draw_flash formats into 50 bytes.

Source shapes (for VLO, VLC, VLP; each found by a match):
- A field with two values can be a `switch` (jisuan_du_liang: 2683 -> 829 lines).
- `pow(a - b, 2)` for squares; `* (M_PI / 180)`; range pairs in parentheses.
- The order of local declarations fixes the stack slots, also in _z_line and Draw_obj_v (1848 -> 68).
- The size of a sprintf buffer shows in the frame: draw_flash 3263 -> 26 with buf[50] instead of [90].
- **A few compares fewer than the vendor means a different test shape, not always a missing test.**
  f_moca_with_mukuai had 69 `c.lt`, the vendor 73. All four were repeated tests of the same values: "is the block on
  the slope" is ONE `||` of four parts (after it gcc no longer knows x is in range, and tests it again
  below), and the check on the change of direction is `if (v > 0) { if ... } else if (v < 0) { if ... }`.
  With both, the counts agree, and the results are the same as before.

**Unreferenced vendor code, not reproduced**: 112 local functions (47 kB) no code in the binary calls. The VLM
ones: a logger that prints the date and time and then its arguments (0x60c230), a stop watch (0x60c428
start, 0x60c4a0 stop), and a wrapper that runs VLMDraw::initCanvas, justing_draw and
VLMDraw::mergeImage (0x5ffa54). The others are in the framework (CTextEdit, NK2*, CTextImage). They
are the reason for nearly all of the last import and export differences (gettimeofday, vsprintf,
QDate::currentDate, justing_draw, ...). read_qstring_from_file is only an export difference: the
vendor's static read_qstringlist_from_file (0x56d99c) calls it through the GOT, ours directly.

**State** (2026-12-23): `make check`: NEEDED and RPATH identical; imports 14 vendor-only, 0 ours-only;
exports 13 vendor-only, 2 ours-only (SUB_STRUCT's destructor and ZHU_SHI's constructor, emitted out of
line). Strict sweep: 1795 of 2035 common functions identical, 56054 differing lines in the other 240; VLMMainWindow::load
(8675), adjustObject (3973) and findObject (2977) are the largest. Host 64-bit check: 120 files, no errors, no
int/pointer warnings. The 64-bit layout switches also test _WIN64; no Windows compiler was tried.

**Verification level**: the 1795 by matching. The other 240 with the reference check: no function or global is
used on one side only. findObject and adjustObject differ by one or two `c.lt` (82/80, 38/39): in
adjustObject the source has the vendor's test in both branches and gcc merged one; in findObject this is
an inference. All 44 example experiments, run once (qemu-user, up to 600 fixed ticks): the
same as the vendor at every tick (painter calls, image, PHY_t, s_obj). They cover loading, the simulation and the drawing, not
editing or saving. Two corrections came after that run: VLMCoordScaleSetupDlg is 280 bytes, not 272 (its last 8
are unused), and VLMRealTimeSetup::procOK is a private slot. **Both hid behind residues of 2 and 9 lines: read the small ones too.**
VM smoke run on the final build (w7005.vlm, vendor against ours): 39 screens compared at the same step, 38 are
pixel-identical and one differs by the blinking text cursor (object window with all pages, curve window, object dialog,
save dialog). The saved files have the same length and, unscrambled, the same content: they differ in the random key
(+52) and in byte 73, where save() writes 10 bytes of the 9-byte string "7.000000" (uninitialised stack, a vendor quirk).

(The numbers of this section are those before the verification round; §13 has the current ones.)

## 13. Verification: every exported function compared with the vendor's

**State** (2026-12-23): strict sweep 2033 common functions, 1825 identical, 208 different (45749 lines; 101 of
them have the same instructions with other registers or another order). `make check`: NEEDED and RPATH identical; imports 12 vendor-only,
0 ours-only; exports 11 vendor-only, 2 ours-only (the uncalled vendor helpers of §12). Host 64-bit check clean.
The framework files are merged with VLE's better versions (two common functions fewer: they are always inlined now).

**The 208, instruction by instruction**: 216233 instructions = 38167 in exception clean-up blocks (unwinding only; not
read, except the three `catch (...)` handlers of vlmcal.cpp, which are the vendor's) + 131959 executed in runs that gave the same results in both programs + 45374 not executed but
equal to ours (registers and stack slots followed) + 733 read by hand. Executed means at least once with random data, not with every value.

The runs (qemu-user, vendor and ours, same random input, all model globals, painter calls and dialogs compared):
random kernel states, the 44 examples, drawing, create/drag/delete, the property dialogs through their real buttons, save and
load (file versions 5, 6, 7, one too new, damaged files), expressions and whole programs of the interpreter.

**Real differences this found** (all fixed; none was visible in the 44 examples):
- the measurement dialogs did not count the variable they add (`myallbl.num++`, two places in saveData_fuzhudian);
- fixed points are picked within a radius² of 16, not 25 (createFuZhuDianPara, createObjectAngle, createObjectDistance);
- g_strFlashData started with that unused text of initUI, so our strobe window showed source code;
- gn_FocusColor starts as 0xffffff; three angle limits of 2 pi in vlmSetItemPhysic had a mistyped digit.

**Start values** are in no function, so a function compare does not show them (two of the bugs above). Compared separately:
the contents of all 377 exported data objects, the constants and strings of all static initialisers, and the rest of .data. All the same now;
the vendor only has more copies of a header's unused `static QString` (the picture path, 129 initialisers against 97).

The compares that were open in §12: findObject's corner loop is an else-if chain (80 of 80 `c.lt` now); adjustObject has the
vendor's test in both branches of the source and gcc merges them (38 of 39, same behaviour).

More vendor behaviour, kept:
- `{运动对象,O0,x}` in a text always gives 0: text_obj_bl takes a number of characters for a number of bytes.
- adjustObject, vector tip (52), with a variable name that does not exist: index -1, the program crashes.
- Creating more than a table holds crashes in some create functions, in others it is refused.
- 判断 passes its closing ')' to the condition parser. A condition without an operator, or pow without a comma,
  computes with uninitialised values.
- One order of events on closing a dialog varies from run to run in both programs (vendor 7 of 65, ours 10 of 65).

The vendor's app that "closed by itself" in an early trial (§12) most likely got a tap on the X of the title bar: 8 random tap sequences
of about 270 taps gave no crash in either program, and one of them ended both programs normally, by that button.

**Second check (2026-12-23), flow graphs.** `cfgall/cfgx.py` listed 27 functions. 25 do the same as the vendor's. createObjectAngle and
createObjectDistance did not: when all measures are in use, the vendor returns after the message in the first loop; ours left the loop
and tested m_step again. Fixed; build md5 806888b7ccef7ebd754ba7fca673f05b, sweep still 1825/2033.

- The long-press menu (procLongPress) opens from a 300 ms real-time timer. That is why random runs differ now and then: the vendor's
  own runs give every one of the variants, and with the timer never firing or firing at once both programs are equal in all runs.
- **Vendor bug: a plate with mark spacing 0 hangs the program.** Draw_BA draws the marks with `for (x = ...; x < ...; x += 2 * i24)`, and
  the same for y; i24 (the spacing) = 0 never ends. Our source keeps it. A host build should guard it (NOAH_HOST_PORT: take 1 if
  i24 <= 0, or skip the marks): there a damaged or hand-made .vlm file would freeze the window with one core at 100 %.
- **Not in our source: 112 vendor functions (47 kB, 49 of them of 36 bytes or less) that nobody calls.** They have no symbol, so the function compare does not show them
  (list: `tmp/work/vlp/cnt_VLM.txt`). Among them read_obj_bl/write_obj_bl, CTextEdit methods, message boxes (about, aboutQt, critical).
  noah-apps/VLP has all of its uncalled framework functions; VLM could take them from there.
- Constants and start values (24 Dec): start values of 282 exported globals after the static initialisers, 147 exported data objects, 300 tables
  over their full size, and the constants of all functions compared: no fault.
- Settings of the qemu-user runs: physics, drawing and editing runs had an empty settings folder (Qt's fallback style on both sides). Menus, dialogs and
  tool bars were run on 24 Dec with the settings of a real first boot: 737 pairs of screens, equal but for the text cursor and one timing (the
  samples window's package search). A tap places most elements; fields and tracks need two taps, springs an object, a block a tap exactly on a plate.
- The uncalled functions (step 2) are written and wait outside the repo for the commit of 806888b7: 1841/2033 identical, imports identical.
