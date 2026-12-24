# 54 — VLP (初中物理实验室, the middle-school physics lab, virtuallab suite)

Status 2026-12-24: complete in noah-apps/VLP. 1790 of the 1909 common functions are identical, the
other 119 were compared as flow graphs or read (§5). Compared with the vendor in qemu-user with
real settings (323 pairs of screens, only the random flame differs); not in the VM.

## 1. The binary

np1501 firmware `mnt/ProgFS/QtPalmtop/bin/VLP`, 1,960,956 B, md5
c482f35d3f06c3a3e2684f8b498682e3. MIPS, g++ 4.1.2, stripped, exceptions on, no RTTI; the
libraries and the RPATH as VLC (notes 49). 1911 exported functions.

- Names: package flag "czwl", module "wl", package extension ".wtb", experiment extension ".vlp",
  mount point "/mnt/vlpiso/", file header "NOAH VLP V" + "1.1", help 初中物理帮助.nwf.
- .rodata names some source files: `utensil/vlpvessel.cpp`, `utensil/vlpstopwatch.cpp`,
  `utensil/vlppoisebox.cpp`, `edit/vlpShiTou.cpp`, `vlpmainwindow.cpp`, `vlpcanvasview.cpp`.
- VLP has no kernel, interpreter, variables or curves like VLE/VLM. The model is a class tree:
  VLPUtensil and its subclasses, in `g_utensilList` (a QList). Each apparatus is one unit in
  `utensil/`, each property dialog one unit in `edit/`.

## 2. Shared code

924 exported functions (472,144 B) have the name of a function in VLE, VLM or VLC; 987 (562,724 B)
exist only in VLP. Built from VLC's framework units (VLC -> VLP renamed, VLP's own strings, its link
order): 866 of 916 common functions identical, 2897 differing lines in the other 50, nearly all of
them VLE's known residues (htmlMap 518, VLMainWnd::initUI 343, ~CTextImage 302).

With VLE renamed to VLP, VLPMainWindow, VLPCanvasView, VLPToolBox and vlpNoteEdit follow
VLE's classes (open, save, pop-up menu, mouse events); that is where their text starts from.

## 3. Unit order (.text)

1. the NK2 framework without VLKeyboardPanel/VLLineEdit; vlcrypt ... vlinstructor, CTextEdit, CRichText,
   then VLKeyboardPanel and VLLineEdit (in VLC and VLM they come before vlcrypt);
2. utensil/: VLPUtensil, VLPVessel, VLPRuler, VLPBalance, VLPSpringBalance, VLPGraduatedFlask, VLPThermometer,
   VLPMercuryBaro, VLPLiquidPiez, VLPStopwatch, VLPLever, VLPPulleyGroup, VLPGrapnel, VLPBeaker, VLPOverflowCup,
   VLPAlcoholBurner, VLPHobDais, VLPWood, VLPStone, VLPMovingObject, VLPFireBallon, VLPPigboat, VLPTempCard,
   VLPNote, VLPPicture, VLPPoiseBox, VLPPoise, VLPFoam, VLPTable, VLPTinsel;
3. edit/: vlpLiangTong, vlpShaoBei, vlpYiShuiBei, vlpTieJiaTai, vlpMuKuai, vlpShiTou, vlpReQiQiu, vlpYunDong,
   vlpHuaLun (with VLPGroupPrivate), vlpZhongWu, vlpChoiceHuaLun, vlpLabSetDialog, vlpTuPian, vlpNoteEdit,
   vlpWenDuKa, vlpQianShuiTing, vlpGouMa;
4. main and free functions, VLPMainWindow, vlpLoadPixmap, VLPCanvasView, VLPToolBox, the path globals, VLPBuble;
5. the moc outputs in the same order.

## 4. The larger classes (exported functions, bytes; object size from the vendor's `operator new`)

| class | functions | bytes | object |
|---|---|---|---|
| VLPAlcoholBurner | 20 | 62524 (drawFlame alone 48800) | 72 |
| VLPCanvasView | 79 | 62136 | 264 |
| vlpHuaLun | 36 | 27808 | |
| VLPBalance | 28 | 27384 | 200 |
| VLPMainWindow | 37 | 26356 | 564 |
| VLPUtensil | 48 | 21208 | |
| VLPPulleyGroup | 36 | 20108 | 248 |
| VLPVessel | 38 | 15972 | |
| VLPLiquidPiez | 27 | 15572 | 84 |
| VLPThermometer | 25 | 13156 | 136 |
| VLPHobDais | 21 | 12652 | 88 |
| vlpLabSetDialog | 13 | 11492 | |
| VLPNote | 9 | 11028 | 60 |
| vlpNoteEdit | 15 | 10228 | |

The other apparatus and dialogs are below 10 KB each. drawFlame is also in VLC (48,768 B).

## 5. The reconstruction

- `make check`: NEEDED, RPATH, imports and exports identical. `.data` is equal word for word, `.data.rel.ro`
  but for two words of alignment.
- 119 functions differ in 11983 lines; 63 of them have the same instructions with other registers or in
  another order. Largest: drawFlame 2913 of 48800 B (as VLC's), VLPBalance::initData 642,
  VLPCanvasView::openFromFile 639, VLPPulleyGroup::redrawGroup 577, vlpHuaLun::saveData 523.
- `cfgx.py` (flow graphs) lists 20 of the 119. All were read: rotated loops, tails that are merged on one side,
  another base register for a store, QString shared_null tests, and the path string of qvaluelist.h.
- The framework is VLO's where that compares better (VLO's holds the functions nobody calls), else VLC's.
  VLLineEdit stays VLC's: VLO's has validators, VLP's has none.
- Functions nobody calls have no name in the binary (no dynamic symbol); they were found through `.pdr`, which
  has an entry for each function. 812 vendor functions have no name (uncalled ones, static initialisers, second
  copies of constructors); all are in the source. Among them:
  the constructor of vlpTieJiaTai (铁架台设置, a dialog nobody makes and whose 确定 only closes it), five VLPBuble
  methods and its second constructor, a third VLPPoise constructor, currentTime() of the canvas. Their
  names are ours.

Faults that the comparison of the exported functions did not show, found by other means and fixed:

| found by | fault |
|---|---|
| flow graphs | vlpQianShuiTing's constructor drew the picture without a boat |
| flow graphs | VLPLever::freeOriginImages kept the lever pictures if there was no base picture |
| strings of .rodata | the third tab of vlpHuaLun is 组装滑轮组, not 滑轮组 |
| .data | main's two 48-byte tables are writable char arrays (49 bytes, strings) |
| .data.rel.ro | VLFileBrowser's button table has a second, unused entry (procEnter) |
| constants | the fourth pop-up menu's width was 82, the vendor's s_popWidths is 106, 106, 106, 106, 82, 140 (VLM's six) |
| static initialisers | rectangles of the stopwatch, vlpZhongWu and vlpChoiceHuaLun: same values, built by QRect(x, y, w, h) |

Host 64-bit check (`tmp/work/x64/x64all.sh`, LP64 and _WIN64): nothing found in 92 units.

## 6. Runs and saved files

- 24 Dec, vendor against ours with the settings of a real first boot (`tmp/work/settings`, theme bluestorm): 323 pairs of screens over menus, all 27
  pieces, dialogs, save and load; equal but for the random flame. (A round before that had an empty settings folder and Qt's fallback style.)
- Calculator, help and instructor buttons open nothing under qemu-user, on both sides. Not run: a data package's samples, linked pieces.
- drawFlame flickers with `random()`: 8 different pictures, the same 8 on both sides.
- A .vlp file: 64-byte header (VLStorage; size of the text at +40, vlEncrypt key at +52, random, so equal lessons give different bytes),
  then the encoded text: `NOAH VLP V1.1`, a ctime() line, temperature, pressure, air density, g, background, ..., then per piece the type
  name (`UT_BEAKER`), number, position, link data and its own values, and `<<END>>`. To compare two files: vlDerypt the text, skip line 2.
- The open dialog does not list the saved lessons in the vendor's program either (under qemu-user); a lesson loads as a command line argument.
- Build md5 64f6da0fc8da148db94266a66235b663.
