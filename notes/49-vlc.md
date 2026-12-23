# 49 — VLC (化学实验室, the chemistry lab, virtuallab suite)

Status 2026-12-23: complete. opie-vendor `noah-apps/VLC` has every function the vendor exports by
name and that anything calls; 1610 of the 1791 are identical, and it behaves as the vendor's in
everything run under qemu-user (section 8).

## 1. The binary

np1501 firmware `mnt/ProgFS/QtPalmtop/bin/VLC`, 2,354,972 B, md5
1c06c4a2a4c6d6718dfe871e64e82dad. Launcher entry `apps2/virtuallab/*vlc.desktop` (Exec=VLC,
Name[zh_CN]=化学实验室, V1.00 20081008).

- MIPS, g++ 4.1.2, stripped. NEEDED: VLE's list without libmadplayer (libqpe libnmui libpthread
  libfreetype libnm libqte libstdc++ libm libgcc_s libc). RPATH
  `/home/1500/source/np1500_sdk/qt-2.3.10/lib`, as VLE and VLM.
- 1791 exported functions (1,415,504 B). .pdr has 2565 distinct function starts, so 776 more have
  no name (static, or defined but never referenced).
- Exceptions on, no RTTI (as VLE).
- Vendor source names in .rodata: `../nk2public/src/nk2messagebox.cpp`, `../vlpublic/vlmath.cpp`,
  `../vlpublic/pkgbrowser/{vlmainwnd,vlpkgbrowser,vlpackage}.cpp`, `vlcmainwindow.cpp`,
  `vlccanvasview.cpp`.
- main has VLE's integrity gate (syscall 4322, the same two 48-byte blobs). The noah-virt kernel
  implements it (notes 44), and VLC runs on the VM.

## 2. Shared code

VLC was built from np1501's framework revision, as VLM (notes 45 §2). Rebuilt from their committed
sources, with VLE/VLM/VLO renamed to VLC in the symbol tables, and compared with VLC function by
function (fdiff FD_STRICT=1 FD_DATA=1):

| source | common functions | identical | differing lines |
|---|---|---|---|
| VLE (ba4b43ccd) | 1217 | 979 | 33109 |
| VLM | 1019 | 861 | 29735 |
| VLO (np1380 framework) | 1020 | 880 | 24776 |

These counts include each app's own classes. Unit by unit VLE's text is the best or equal choice for
every framework unit, so the framework is VLE's. Where VLM or VLO scored better in one function
(CTextRichString::operator=, CTextParagraph::init, CRichTextFormatter::atEndOfLine, ~CTextImage,
QMap<QString,QString>::operator[], NK2Config::groupIsEmpty, NK2MessageBox::standardIcon) the C++
text of that function is the same in all three apps: only the compiler's register allocation differs, with
the unit around it. Taken from elsewhere:

- vlcLoadPixmap (`vlcloadpixmap.cpp`): VLO's, two separate tests, .png then .bmp (VLE: 346 lines);
- NK2SkinButton::setIconSet with three pixmaps: VLM's and VLO's (VLE has no such function);
- main: VLE's, plus the reagent and equation tables (cleared before the event loop, deleted after it);
- the path globals and package values: VLC's own.

For VLC's own units the closest relatives are (same measure, renamed):

| VLC unit | start from |
|---|---|
| program, variable, curve windows (VLCVariantWnd, VLCVariantEditWnd, VLCProgramWnd, VLCRelatedVarb, VLCBaseAttr, VLCCurveSetup, VLCVarbCurve), vlcNoteEdit, vlcTabLabel, VLCDraw's shared part, the interpreter (runcx, jdpd, sto01, stotree) | VLE |
| VLCMainWindow (constructors, open, save, new, instructor), VLCCanvasView (findObject, paintEvent, mouse events, procTiming, procLongPress, play) | VLO |
| VLCToolBox, setWidgetUI, setRunAndPauseButtonIcon, play/pause, createObject, alltreecal, VLMNumLineEdit (the vendor kept VLM's class name) | VLM |

## 3. Unit order

From .text, the static initialisers and .ctors:

1. the NK2 framework (nk2window ... mytoolbar), VLKeyboardPanel, VLLineEdit;
2. VLC's dialogs: vlcExeSet, vlcButtonSet, vlcAddLeechdom, vlcCaseAttr (with the compiler's
   RONGQI/FANGCHENGSHI constructors), vlcNoteEdit, vlcMeteEdit, vlcEquationEdit, vlcAddLeechdomItem,
   vlcSetValue, vlcMatAmend, vlcMeteAmend, vlcSearchOnName, vlcSearchEquation, vlcEquationAmend,
   vlcEquationAdd, vlcEquationAmendMain, vlcEquationSearch, VLMNumLineEdit, vlcTable, vlcEditTable,
   qcolorToInt with zuHeFangChengShi, vlcTabLabel, VLCVariantWnd, VLCVariantEditWnd, VLCProgramWnd,
   VLCRelatedVarb, VLCBaseAttr, VLCCurveSetup, VLCVarbCurve;
3. vlcrypt, vlmath, VLPainter, VLStorage, the colour family, VLNoteEdit, the file/recent/mount
   layer, VLMainWnd, the package and file browsers, VLInstructor, CTextEdit, CRichText;
4. main, VLCMainWindow, vlcLoadPixmap, VLCCanvasView, VLCToolBox, the chemistry kernel
   (0x56ddd0..0x588d20), VLCDraw, the picture effects (ControlButton, QingDao, TDeposit, TBuble,
   TouMing, drawFlame, Lines, Pipe), the program interpreter, VLCYpManager, the path globals with
   showMainWindow and createDefautDir;
5. the moc outputs, every one a unit of its own, in the order of the classes above;
6. the model globals and more kernel functions (0x5dec90..0x5e63f0: run_rongjie,
   add_yp_by_all_fcs, add_yp_by_fcs, ...).

## 4. Classes and functions to write

758 exported functions, 938,932 B (plus the unnamed ones). Sizes of the objects are from the
vendor's `operator new` calls.

| class | base | object | functions | bytes | what it is |
|---|---|---|---|---|---|
| (free) |  |  | 84 | 240920 | chemistry kernel, picture effects, interpreter |
| VLCCanvasView | QWidget | 600 | 90 | 228108 | the canvas: editing, save/load, the clock |
| VLCDraw |  | 304 | 39 | 64448 | draws everything on the canvas (member of the canvas) |
| vlcCaseAttr | NK2Dialog | 928 | 29 | 36592 | a container's properties: reagents, automatic reactions |
| VLCYpManager |  |  | 19 | 28840 | static functions: the reagent file, which equations fit a container |
| VLCMainWindow | NK2Dialog | 556 | 42 | 27860 | the editor window |
| vlcAddLeechdomItem | QWidget | 528 | 17 | 27212 | the page to choose and add a reagent (药品) |
| vlcMeteEdit | NK2Dialog |  | 19 | 23788 | 药品编辑器, the reagent editor |
| vlcEquationAmendMain | NK2Dialog |  | 13 | 21668 | add or change an equation |
| QingDao |  |  | 12 | 20388 | pouring |
| vlcEquationEdit | NK2Dialog |  | 19 | 18012 | 方程式编辑器, the equation editor |
| VLCVariantWnd | NK2Dialog |  | 20 | 12740 | variable editor (VLE's) |
| vlcMeteAmend | NK2Dialog |  | 14 | 10560 | add or change a reagent |
| VLCVarbCurve | QWidget | 512 | 35 | 10280 | curve widget (VLE's) |
| vlcSetValue | NK2Dialog |  | 9 | 10000 | define a variable for a reagent's amount |
| vlcNoteEdit | NK2Dialog |  | 11 | 9996 | the note editor (VLE's) |
| VLCProgramWnd | NK2Dialog |  | 23 | 9860 | program editor (VLE's) |
| RONGQI |  | 18016 | 3 | 9832 | container record (compiler-made members) |
| vlcEquationSearch | NK2Dialog |  | 11 | 9748 | search equations by reagent |
| vlcEquationAmend | NK2Dialog |  | 10 | 9460 | an equation's condition, direction, constant and rate |
| TDeposit |  | 38664 | 11 | 9000 | sediment particles |
| vlcTable | QTable | 384 | 22 | 8864 | table with sorting headings |
| VLCVariantEditWnd | NK2Dialog |  | 15 | 8236 | (VLE's) |
| VLCToolBox | QWidget | 244 | 20 | 7700 | the floating apparatus box (six menus) |
| vlcAddLeechdom | NK2Dialog |  | 11 | 7240 | dialog around vlcAddLeechdomItem |
| vlcButtonSet | NK2Dialog |  | 10 | 7052 | properties of a button object |
| VLCBaseAttr | QWidget | 200 | 13 | 6904 | curve settings page (VLE's) |
| vlcMatAmend | NK2Dialog |  | 11 | 6220 | amount of a reagent |
| VLCRelatedVarb | QWidget | 280 | 10 | 6120 | curve settings page (VLE's) |
| vlcExeSet | NK2Dialog |  | 10 | 5492 | 实验设置: 光影 or 黑白 pictures |
| vlcEquationAdd | NK2Dialog |  | 12 | 4960 | add equations (方程式) to a container |
| ControlButton |  |  | 11 | 4872 | taps and droppers: 分液漏斗, 酸式/碱式滴定管, 胶头滴管 |
| TBuble |  | 22208 | 6 | 4696 | gas bubbles |
| vlcSearchOnName | NK2Dialog |  | 10 | 3856 | search by name |
| vlcSearchEquation | NK2Dialog |  | 10 | 3740 | equation search options |
| FANGCHENGSHI |  | 240 | 2 | 3436 | equation record (compiler-made members) |
| VLCCurveSetup | NK2Dialog |  | 10 | 3428 | curve settings (VLE's) |
| vlcTabLabel | QLabel | 232 | 9 | 1524 | heading label (VLE's) |
| VLMNumLineEdit | VLLineEdit | 224 | 9 | 1392 | number entry (VLM's) |
| vlcEditTable | QTable | 336 | 11 | 1172 | editable table |
| VLCVariantItem | QListViewItem | 44 | 7 | 716 | its list entry (VLE's) |

Largest functions: drawFlame 48,768; VLCCanvasView::saveDataList 37,616, set_rq_bitmap 24,984,
readDataList 18,548, procQingDao 17,296; Lines 20,324; make_dg_cong_shu 16,260;
make_cong_shu 11,448; VLCYpManager::readData 10,924; read_all_fcs 10,628; QingDao::getDot1 10,552.

## 5. The data model

Global arrays, as in VLE, but the objects are allocated (`vlcdata.h`):

| global | contents |
|---|---|
| `all_yp[1000]`, `all_yp_count` | the reagents (YAOPIN*, 80 B), from `/mnt/Data/VLC/vlcyp.con` (502) |
| `all_fcs[1000]`, `all_fcs_count` | the equations (FANGCHENGSHI*, 240 B), from `vlcfcs.con` (656) |
| `myrq[100]`, `myrq_count` | the containers on the canvas (RONGQI*, 18,016 B): position, up to 100 reagents (with pointers into all_yp), up to 50 possible reactions |
| `mydg[100]`, `mydg_count` | the tubes (导管, 128 B) |
| `big_dg[100]` | the connections used while gas is moved (48 B) |
| `zhu_shi_s[102]`, `mybutton[102]`, `fun_graph[10]` | notes (52 B), buttons (92 B), curve windows (328 B) |
| `myallbl`, `myallcx`, `myallcaltree` | variables (300, VLE has 10000), programs, the expression tree: VLE's records |
| `myrq_bitmap*[100]`, `myrq_buble[100]`, `myrq_deposit[100]` | each container's pictures, bubbles (TBuble) and sediment (TDeposit) |

Both `.con` files are NK2Config text in GBK: a `[count]` group, then `[yp000]`... with name,
symbol, fenziliang (molar mass), huahejia (valence), color, midu (density), rongdian, feidian,
d_rongjiedu; `[fcs000]`... with a_source/a_target, i_source/i_target, tiaojian (condition),
fanying_type (普通, 离子, ...), balance, balance_type, d_mol, fanyingre, a_data1..3. The state of a
reagent is the suffix of its symbol: (固体) 1, (液体) 2, (气体) 3, ... (ypBiaoShiToWuTai).
readData finds H2O, 惰性气体 and CuSO4 and adds them when the file has none.

One step of the simulation (VLCCanvasView::procTiming): advance TTT by the clock, update the lamps
(set_jiujd) and temperatures (rongqi_wendu), then for every container procAutoFcs (choose the
reactions its reagents allow) and run (run_rongjie: dissolving; run_fcs: the reactions, by
runDanXiangFcs or runKeNiFcs), move gas (send_by_rq, set_dg_before_send, send_by_big_dg), run the
user's programs (execScript), update the curves, redraw. stop() restores the state from before
play() by reading its saveDataList back; the containers' equation lists are carried over
(t_myrq_fcs).

Left in the vendor binary: a developer's test in vlcExeSet's unit (0x46631c, no caller among the
exported functions) that encrypts and decrypts `/mnt/UsrDisk/test.bin`.

## 6. Files and resources

- `$OPIEDIR/pics/np1000/VLC/` (PICS_PATH) with the pictures of the apparatus in `res/`,
  `$OPIEDIR/pics/np1000/nk2pub/`, help `VLC.html` and 化学帮助.nwf.
- `/mnt/Settings/VLC/` (recent.cfg, vlcdata.conf), `/mnt/Data/VLC/` (vlcyp.con, vlcfcs.con),
  `/tmp/vlc/`, `/mnt/vlciso/` (the mounted package).
- Saves are `.vlc` files under `/mnt/UsrDisk/学习/理化实验室/化学实验室/`: a VLStorage container
  with the data stream (saveDataList: a list of strings headed "NOAH VLC V<version>"; VLStorage
  encrypts it, as VLE's) and a resource stream (the pasted
  pictures, object 318, as PNG).
- Nine example packages `同步试题/*.htb` in that directory (ISO 9660). Package flag `hx`.

## 7. Layout (opie-vendor noah-apps/VLC)

Flat, like VLE, VLM and VLO. The framework files keep VLE's names and split, without VLE's
decode comments (their addresses mean nothing here); VLC's values are in vlfile.cpp
(gs_Caption 化学实验室, gs_PackageFlag "hx", ".htb", "/mnt/vlciso/", 化学帮助.nwf) and vlfree.cpp (the
path globals in VLC's order; DATA_PATH and g_bLoadYpFcsOK are new against VLM).
Every moc output is compiled as its own unit (`MOCUNITS`), as in the vendor binary; the .cpp files
do not include a .moc. That puts the vtables and the weak destructors of classes such as NK2Table
where the vendor has them.

VLC's own units, in the vendor's order: the dialogs (`DLGGROUPS`, a file for each class;
vlcguifun has the helpers qcolorToInt and zuHeFangChengShi), vlcmainwindow, vlccanvasview,
vlcloadpixmap, vlctoolbox, vlckernel (the chemistry), vlcdraw, vlceffect (pouring, dripping, bubbles,
deposits, flames, pipes), vlccal (the interpreter), vlcypmanager; vlcmodel (the model unit after the
moc units) is compiled with `-fno-exceptions`, as its code has no unwind calls.

Different from VLE's framework text besides section 2: DEFAULT_TAG in vldeps.cpp. The chemistry lab
knows 16 tags in a lesson's description (syyl, syqc, sybz, syxx, syjl, zysx, tblx, dyjh besides the
others), and loadDefaultTag runs over 16.

## 8. State and numbers

`make check`: NEEDED and RPATH identical; imports 8 and exports 10 vendor-only, none ours-only. All 18
are referenced only from unnamed vendor functions that nothing reachable calls (a file test in
vlcExeSet's unit, unused framework members and picture helpers); those are not written.
Host x86_64 syntax check: 0 errors.

Strict sweep (FD_STRICT=1 FD_DATA=1), 1791 functions in both: 1616 identical, 15986 differing lines.

| unit | identical | lines | larger residues |
|---|---|---|---|
| vlckernel | 28/42 | 6821 | make_dg_cong_shu 2480, make_cong_shu 1885, runKeNiFcs 1753, fcsTiaoJianIsValid 392 |
| vlceffect | 39/50 | 3040 | drawFlame 1862, Lines 433, TDeposit::Draw_Particle 313 |
| vlcdraw | 33/46 | 1144 | drawZhuShi 314, draw_wendj 260, str_bl_to_str 162, draw_rq_deposit 148 |
| vlccanvasview | 57/92 | 919 | adjustRongQi 132, play 124, readDataList 108 |
| crichtext | 191/197 | 830 | htmlMap 518, ~CTextImage 302 |
| vlccal | 5/10 | 470 | pancal 197, runcx 114, stotree 91 |
| vlccaseattr | 21/29 | 396 | addLeechdom 152, initWinC 119 |
| vldeps | 32/40 | 381 | string2img 182 |
| vlfilebrowser | 19/21 | 328 | loadItem 270 |
| vlcprogramwnd | 19/22 | 243 | initUI 183 |
| vlctoolbox | 12/15 | 241 | procPopButtonClicked 203 |
| the other units | | 1173 | vlcAddLeechdom's constructor 181 |

(Units count their inline copies and destructor thunks too.)

**All 175 functions that are not identical were proved equal or read.** Two tools walk the vendor's function
and ours in step with symbolic values: calls with their arguments, stores, branch conditions, results. Registers,
stack slots and block order do not matter there. Where a tool could not finish (loops with many paths, the big
kernel functions), every leftover instruction was read by eye. Behaviour differences found that way, now fixed:

- vlcAddLeechdomItem::saveData set the focus before its warnings; the vendor sets it after them.
- write_bl_back's return value.
- vlcCaseAttr::add with a volume of 0.
- play() sets `doing_key` before it reads the clock.
- `gs_ModuleFlag` (vlfile.cpp) was `wl`, the physics lab's; the vendor's is `hx`. With `wl` the lessons
  lost the tabs 实验原理, 实验现象, 实验结论 and 注意事项 (found and fixed 2026-12-23).
- VLCVarbCurve::mousePressEvent takes a press within 4 pixels of the origin as a drag of the origin; ours
  had 6, the value of VLE and VLM (found and fixed 2026-12-23).

The last two are data, not code: a comparison of instructions with masked addresses does not show them. They
came from comparing the initialised globals and each function's constants (floating point, strings).

What is left is registers, order, blocks the compiler merged or copied, and constants loaded once or several times.

### Run against the vendor binary

Harness: qemu-user with a preloaded library that holds the clock, calls the 60 ms step itself,
sends mouse events at fixed places and writes out all model fields, the pictures' checksums, every
dialog's picture and texts, and the decrypted saves. Fields the vendor leaves unset are masked.

- The 197 different experiments of the nine example packages: opened, the objects clicked and
  dragged, their menus and property dialogs opened, played, paused, stopped, saved, reopened, objects
  deleted. All 197 are equal to the vendor in about 314,000 compared states. That ran on an earlier build;
  every eighth experiment (25), the parts, joining, interpreter and dialog runs were repeated with the final one.
- **Correction (2026-12-23):** the harness passed the choice of our binary to the vendor's side too, so runs
  reported equal until then had compared our build with itself. The whole vendor side was run again
  from the vendor's binary and compared with the stored output of ours.
- Differences in these runs are only in saved fields the vendor never sets (next section): the vendor gives
  different values from run to run. In two of the 197 a saved equation's `index` was 0 in one vendor run and
  the harness masked every 0 of the list; at least four more runs of each side were equal, and the odd checksums
  follow exactly from that.
- The checksum of a saved list covered only its beginning, up to the first text that starts with a NUL.
  Complete lists (every item) were then compared for every eighth experiment: 25 of 25 equal.
- The parts box: all 41 parts created, saved and reopened (the U-shaped drying tube crashes both
  programs on reopening, see below); the saves of some runs differ only in fields
  neither program sets, among them a new tube's `w24` to `w36`.
- Every dialog of the main window and of the parts, each of its controls used (about 11,000 lines);
  vlcAddLeechdom, vlcEquationAmend, vlcEquationAdd, vlcEquationAmendMain, vlcMeteAmend, vlcMatAmend,
  VLCCurveSetup and VLInstructor (with seven lesson files) built directly (6,608 lines).
- Joining parts: 1,968 combinations of containers and tubes over a grid of distances, 4.16 million
  calls of make_cong_shu and make_dg_cong_shu.
- The interpreter: 3,000 random expressions with conditions and assignments, 52 program runs, 9,090
  reaction conditions. Crashes and endless loops (unbalanced brackets, inf) happen on the same
  input in both.

Not run: writing to a real card, sound, the welcome screen's package browser beyond the 18 screenshots
of the first VM run (vendor / ours / vendor).

### Vendor faults, kept

- A new equation's `index` and `fanyingre` (reaction heat) are never set; both are saved to the file.
  Loaded equations and reagents have no `index` either; new_myrq_i_data leaves `zhu_shi.w12`.
- runKeNiFcs reads unset stack and d2256[-1] for a reagent that is not in the container; amounts can
  become negative.
- addOneYP stores the added amount instead of the sum.
- vlcCaseAttr::deleteAll and deleted use `page` as the loop counter; deleted does not move the
  variable names s3456/s3856 nor d1456.
- VLCYpManager::modified compares instead of assigning.
- adjustObject: at a tube's second end the horizontal and vertical cases are exchanged (without effect).
- Lines blends the pixels 2 to 4 with the second weight only; drawFlame scales its tables in place.
- An expression with unbalanced brackets hangs the program; some expressions with tan crash it.
- The U-shaped drying tube (108): the parts box makes it with size 50, but set_rq_bitmap loads its
  picture only for size 100. An experiment saved with one crashes the program when it is opened;
  playing and stopping are fine (the picture stays loaded).

Finding for the other three apps: part of these residues depends on the number and order of the
declarations a unit sees, not on its code. One more or less `#include` flips them (nk2tabbar with
qlayout.h: 493 -> 24 lines, and QMap<long,NK2TabItem*>::operator[], open with 115 lines in VLE, VLM and
VLO, becomes identical). The includes added for this reason are guesses at the vendor's list, chosen by
score: qlayout.h (nk2tabbar), qpopupmenu.h (nk2searchfiledialog), qpe/qpeapplication.h (vlmainwnd,
mytoolbar), qapplication.h (vlpkgbrowser, mytoolbar, crichtext), stdlib.h (vlpkgbrowser), qiconview.h (ctextedit,
nk2messagebox), qpe/config.h (vlnoteedit). A new declaration in a shared header can flip them back.

Tried on scratch copies of VLE and VLM (all of these includes at once; strict lines of the unit, before -> after):

| unit, include | VLE | VLM |
|---|---|---|
| nk2tabbar, qlayout.h | 139 -> 82 | 493 -> 24 |
| nk2searchfiledialog, qpopupmenu.h | 271 -> 159 | 311 -> 134 |
| vlnoteedit, qpe/config.h | 18 -> 2 | 18 -> 2 |
| crichtext, qapplication.h | 1051 -> 1045 | 834 -> 828 |
| nk2messagebox, qiconview.h | 10 -> 8 | 12 -> 8 |
| ctextedit, qiconview.h | 256 -> 286 | 112 -> 0 |
| mytoolbar, qapplication.h and qpe/qpeapplication.h | 4 -> 4 | 4 -> 0 |
| vlpkgbrowser, qapplication.h and stdlib.h | 241 -> 217 | 436 -> 440 |
| vlmainwnd, qpe/qpeapplication.h | 40 -> 40 | 40 -> 363 |

## 9. For a port (64-bit Linux, Windows)

Shared with VLE and VLO, which are ported: the NK2 and VL* framework files, CTextEdit, CRichText, VLStorage,
vlcrypt, main's check and the package browser are the same text except for names and paths. The changes of
2026-12-23 in these files (note 16, section 117) only change shape, not behaviour.

New in VLC: vlckernel, vlcdraw, vlceffect, vlccal, vlcypmanager, vlcmodel, vlccanvasview, vlctoolbox,
vlcmainwindow and the dialogs. The data model is structs with named members (vlcdata.h); no pointer is kept in an
integer. The host x86_64 syntax check has no errors and no pointer warnings.

| where | what |
|---|---|
| main | `syscall(4322, buf, 48, 0)`, the device's decryption check: as in VLE, skip it. Argument `*.vlc` opens the editor, anything else the package browser |
| vlfile, vldeps | `system()`: mount -o loop (ISO 9660), umount and `rm -rf` of /mnt/vlciso/, losetup -d, mkdir, find: as in VLE, only the names differ (`.htb`, package flag `hx`, /tmp/vlc/) |
| vlfile execNEPlayer | the 学习指引 button starts apps2/undisplay/neplayer.desktop with 化学帮助.nwf |
| paths | $OPIEDIR/pics/np1000/VLC/ and nk2pub/, $OPIEDIR/help/zh_CN/html/VLC/VLC.html; /mnt/Data/VLC/vlcyp.con and vlcfcs.con (reagents, equations; read at the start, **rewritten when the user edits the libraries**, so a writable copy is needed); /mnt/Settings/VLC/ (recent.cfg, vlcdata.conf); /mnt/UsrDisk/学习/理化实验室/化学实验室/; screenshots in /mnt/UsrDisk/娱乐/; /tmp/tmpimg.png |
| vlccanvasview, step time | `clock()` is processor time, and the reaction's step `step_t` is computed from it. The device is busy all the time, so there it is nearly wall time; on a fast host the reactions would run many times slower. Use a wall clock in microseconds (keepOn, play, the timer step, the end of a drag) |
| vlccanvasview, vlstorage | the resource stream: for each pasted picture a 4-byte little-endian length and the PNG. `fwrite(&size, 4, 1, f)` with `long size` is right on little-endian hosts only |
| vlstorage | GetDiskFreeSize multiplies in `long`: 32 bits on Windows, wraps above 2 GB as on the device; no statfs there |
| vlcypmanager, vlckernel | the libraries are GBK configuration files of NK2Config; numbers are written with QString::number, so 6 digits |
| vlceffect | drawing goes directly into QImage scan lines of 32-bit pixels; colours are the union COLOR (b, g, r, a bytes), little-endian |
| vldeps | string2img: pictures in lesson texts, hexadecimal PNG |

Vendor faults that hurt on a host, and what a port can do:

- The U-shaped drying tube (108) crashes when an experiment with one is opened: make set_rq_bitmap load its
  picture for size 50 too (the parts box creates it with 50).
- An expression with unbalanced brackets, or a variable that has become `inf`, hangs the interpreter; some
  expressions with `tan` overrun a buffer. Check the brackets and isfinite() before runcx, or limit the loop.
- Fields that are saved without having been set: `index` and `fanyingre` of a new equation, `index` of loaded
  equations and reagents, `zhu_shi.w12`, a new tube's `w24` to `w36`, its `qipao` before the first play. Zero them in the constructors;
  the files stay readable for the device.
- runKeNiFcs reads d2256[-1] when a reagent is not in the container, and uninitialised concentrations when a
  volume is 0: skip such a reagent and start the arrays with 0.
- The arrays have fixed sizes without checks: 1000 reagents and 1000 equations in the libraries; 100 containers,
  100 tubes, 102 buttons; 100 reagents and 50 equations in a container; the interpreter's buffers of 100 to
  1000 characters.
