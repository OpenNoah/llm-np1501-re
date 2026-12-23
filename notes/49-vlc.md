# 49 — VLC (化学实验室, the chemistry lab, virtuallab suite)

Status 2026-12-23: survey done; opie-vendor `noah-apps/VLC` has the shared layers, main, the path
globals and the main data records. VLC's own classes are not written yet.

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
  implements it (notes 44), so VLC should run on the VM; not tried yet.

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

`vlcmainwindow.h` has the vendor's declarations; `vlcpending.cpp` holds the globals main needs
until their unit is written.

## 8. State and numbers

`make check`: NEEDED and RPATH identical; imports 138 vendor-only, 2 ours-only; exports 1073 vendor-only,
0 ours-only (VLC's own classes are missing). Strict sweep of the 930 functions both builds define: 882
identical, 2244 differing lines in 48 (one is the C runtime's `_init`). The larger ones: htmlMap 518, CTextImage::~CTextImage 302, VLFileBrowser::loadItem 270, string2img 182, NK2SearchFileDialog::NK2SearchFileDialog 120, parseRubric 86, PKGIconViewItem::PKGIconViewItem 76, NK2SkinLabel::drawContents 71, dealTailData 65, VLRecentListItem::VLRecentListItem 64, VLPkgBrowser::initTitleWidgets 58, VLFileBrowser::initTitleWidgets 58, readRecentFromFile 57, getTailKey 38, NK2SkinButton::drawButton 28, VLMainWnd::initUI 22, VLPackage::parseTagConfig 20, VLPackage::parseInfo 18, main 16, addRecentItemToList 16, NK2TabBar::rightKeyPress 16, dealAhead33Byte 15, VLPackage::isValidPkg 13, VLLineEdit::init 12, NK2SearchFileDialog::run 12; 22 more with 10 lines or fewer. For
all of them the referenced symbols, strings, compares and FP operations were compared with the vendor's:
equal, apart from duplicated or merged tail blocks and exception clean-up.

Nothing of VLC has been run yet. Host x86_64 syntax check (notes 16 §114 flags): 0 errors, no
int/pointer cast warnings.

Finding for the other three apps: part of these residues depends on the number and order of the
declarations a unit sees, not on its code. One more or less `#include` flips them (nk2tabbar with
qlayout.h: 493 -> 24 lines, and QMap<long,NK2TabItem*>::operator[], open with 115 lines in VLE, VLM and
VLO, becomes identical). The includes added for this reason are guesses at the vendor's list, chosen by
score: qlayout.h (nk2tabbar), qpopupmenu.h (nk2searchfiledialog), qpe/qpeapplication.h (vlmainwnd,
mytoolbar), qapplication.h (vlpkgbrowser, mytoolbar, crichtext), stdlib.h (vlpkgbrowser), qiconview.h (ctextedit,
nk2messagebox), qpe/config.h (vlnoteedit). A new declaration in a shared header can flip them back.
