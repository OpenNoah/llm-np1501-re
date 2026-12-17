# 16 — VLE (电学实验室, "Electricity Lab") — baseline + reconstruction plan

Status 2026-12-17: **round 8fK (§38ev)** — THE CAMPAIGN STATE:
vendor-only **743** / skeleton **1078** T/W / skeleton-only 156 (baseline
2026-12-15: 1665 vendor T/W). The integrity gate (exit 2 + "decode bad" ×1
+ identical sorted output) green EVERY round. Nothing pushed; both trees
clean at every commit.

**THE NK2 FRAMEWORK + FAMILY: COMPLETE** — every NK2* symbol name-matched
(NK2Dialog/Widget/Window/TabBar/TabItem/MessageBox/Table/SkinButton/
SkinLabel/MultiLineEdit/SpinBox/WaitDialog/Config/InputDialog/**Mp3** —
8eZ/§38ej: the +40 block = QValueList<QString>, stop's teardown =
clear() inlined, playMp3 STATIC, the delay-slot/stub-trampoline argument
mechanism; 8fA/§38ek: play's gate EXACT + the UNREACHABILITY PROOF —
m_state == 1 never legitimately set → the 5300-B body is dead code).
The 7 NK2-adjacent vendor-only symbols remain scoped: the 3
QValueList<QString> play-body-only template symbols (dead code) + the
HLS cluster 3 (canvas round) + isSelected 1 (dead).

**VLECanvasView (the electrical-lab canvas — 96 vendor-only → 21)**:
the skeleton (8fB/§38el — QWidget : QObject, QPaintDevice MI; sizeof 616;
**the QObject = 36 discovery** — the Qt base — which also fixed 8eZ's
NK2Mp3 member offsets) + 22 methods REAL: C1/D1, run/stop (the 50-ms
timer), paintEvent (the double-buffer bitBlt), setBackgroundColor/
backgroundColor (EXACT), initGlobalVar (EXACT — the 4 named memsets),
changePictureOrSymbol, toCreateObject (the createObject INT-return
chain), repairObject, do_found_lian1/2 (the wire segment — the
float/raw-word type confusion), newProject, findHeiHeZi, createObject
(THE 26-CASE DISPATCHER — the mini-emulator trace — §38em), saveToFile/
openFromFile (the TWO-output save — the VLStorage pair already
reconstructed), createQuXian (the fun_graph claim), createHeiHeZi,
createErJiGuan (the diode 二极管), createJiuLiuFaDianJi (the AC-generator
交流发电机) + the 2 signals (the moc-generated bodies EXACT) + the moc
surface (vtable 452 = 452 EXACT). **The data model is NAMED + partially
typed** (§38em/§38er/§38ev): the control block (creat_key/adjust_key/
jie_dot_no/just_obj_no/show_sign/now_file/first_do/dot_x/dot_y/old_x/
old_y/d_x/d_y/moving/dianxian_lian1/adjust_*/moving_* + make_heihezi/
heihezi_x1/y1/ddszkg_station) + the arrays (heihezi[2800] = 100×{flag,
x,y,w,h,QString name@24}, pic[3200] = 200×{QImage-like,ptr}, dianxian
424064 stride-848 + the marker 0xff9696fa, fact_two_obj 62400 stride-312
{QString name@0, type@4, scanFlag@8, x@20, y@24, jd@28/32/36, attrs@
40..276}, fun_graph 3840 = 10×384, fun_graph_map[10], bmp_fact_two_obj
[200] QImage* map, a[500002]/b/answer/over/I/J) + the float coords
@+576..+607 + the clock @+612. The claim pattern (×3 confirmed): scan →
i<N gate → the attribute block → tr(name) → the globals tail → return 1
/ the NK2MessageBox::warning (the caption="" + text=msg slot-pair rule —
§38es). **Remaining 21**: the find/move + HLS FP cluster (moveCiTie/
moveHuaPian/moveWenDuJiYeMian/moveShuiWeiJiYeMian/moveOther/findObject/
find_dianxian_xy/find_obj_to_move + NK2_Write_hls/NK2_HLS_fun/
write_hls — the blueprints §38er/§38et), ~9 non-dispatched create*,
deleteObject 9264, initPopupMenu 2824, do_creat_dianxian 5936.

**THE MECHANISMS CATALOGUED** (reproduced literally or documented):
the §9c GOT→dynsym import scheme (sym = got_idx − 88 for the function
slots; the DATA-relocation slots hold baked .bss addresses; the zero
slots = the loader-filled UND symbols); the **delay-slot/stub-trampoline
argument mechanism** (the import stubs preserve a0-a3 → the vendor's
JALR-delay-slot setups are VALID); the **dead-setup pattern** (a0/a1 set
for VOID-ignoring calls — pici ×2, doing, setKey's resize, the +580
counter); the type confusions (float/raw-word at +584/588; the cvt.s.w
on lwc1 bits); the dead li artifacts (createObject's tree); the div-by-
0.0 FP constants (moveHuaPian); the a0 = 12 copy-ctor bug (timerEvent's
COW); the tr-sret slot reuse + the warning-slot-pair rule; the vendor
Qt patch differences (the QValueListPrivate sentinel-data init).

**THE EARLIER ARCS** (detail in §38aa-§38ev): the rich-text cluster
(16/16) + CTextEdit (42/42) COMPLETE; the +36 secondary-vptr mystery
SOLVED (8eB/§38dl — QWidget : QObject, QPaintDevice — standard MI); the
vendor vtable-encoding mystery SOLVED (8eF/§38do — locals baked, imports
relocated); the cfc1-dance mystery SOLVED (the vendor's double→int =
this toolchain's trunc.w.d macro — plain C casts compile identically);
THE §9c MYSTERY SOLVED (8eP/§38dz — the import stubs + the GOT→dynsym
mapping) + the FORWARD-FIX APPLIED (8eQ/§38ea — 9 sites/5 classes; the
QMultiLineEdit : QTableView CORRECTION — the 8eO type-confusion claim
was WRONG; the crash-if-run theory retracted); the colour-dialog family
COMPLETE (8eI-8eK); NK2SkinButton COMPLETE (8eN); MyToolBar/NK2LineEdit/
VLPainter/NK2Widget/NK2Window done (8eC-8eF).

**THE REMAINING FRONT** (complex/messy — MULTI-SESSION): VLECanvasView
21 (above) → VLEDraw (50 — incl. the Draw_baoxiansi→playMp3 caller +
the vledraw.h placeholder fill) → VLEMainWindow (32 — the canvas's
owner; new(616) → [mainWindow+288]) → VLEVarbCurve (42) → the vle*
family (vleHeiHeZi/vleInputPassword — the clieckOk twins) → the 243
free functions (auto_make_dotxy/make_fact_two_obj_pici/
make_fun_graph_bitmap/new_all_data/free_all_data/deal_heihezi_data/
makeFactImageTurn_90/180 + the saveDataList 48964/readDataList 19644
monsters pending) → readDataFromFile-adjacent. Round log: §9 onward +
the §38aa-§38ev lettered sections. Everything in §1-§8 is from the
vendor binary, the firmware resources and the help HTML (verification
level: read-only inspection unless marked otherwise).

## 1. Identity and suite context

VLE is one of four apps in the **virtuallab** suite
(`mnt/ProgFS/QtPalmtop/apps2/virtuallab/*.desktop`, all `Comment=V1.00 20081008`):

| desktop | binary | Name[zh_CN] | size (B) |
|---|---|---|---|
| 00vlm | VLM | 力学实验室 (mechanics) | 2,852,716 |
| 01vlc | VLC | 化学实验室 (chemistry) | 2,354,972 |
| 02vle | **VLE** | **电学实验室 (electricity)** | **2,219,308** |
| 03vlp | VLP | 初中物理 (junior-high physics) | 1,960,956 |

`Exec=VLE`, `Icon=static/desktop/vle` (focus icon `fvle`), `WifiCheck=0`.

Help: `help/zh_CN/html/VLE.html` (+ `vle_dev.html`, screenshots `vle1..8.jpg`,
`images/vle_*.jpg`). The app description: build electric circuits on an experiment
canvas from a component palette (six categories), with the physics laws built in —
series/parallel circuits, 伏安法测电阻 (volt-ampere resistance measurement), relay
control, animation playback, variable-curve plots, and 实物图↔电路图 conversion
(photo-realistic ↔ schematic symbols).

**Component catalog** (from `vle_dev.html` — maps onto the `vle*` classes and the
`VLEDraw::Draw_*` routines):

- 电源类: 干电池, 干电池组, 蓄电池, 蓄电池组, 9v电池, 无限电源(理想电源)
- 电阻类: 普通电阻, 滑动变阻器, 电阻丝, 变阻箱
- 仪表类: 普通安培表, 普通伏特表, 灵敏电流计, 微安表, 数字安培表, 数字伏特表,
  数字欧姆表, 万用表
- 开关类: 单刀单掷, 单刀双掷
- 输出类: 灯泡, 信号灯, 电铃
- 电磁感应类: 线圈与磁铁, 切割磁力线, 直流电动机, 直流发电机, 交流发电机
- 百宝箱: 保险丝, 二极管, 电磁继电器, 引出导线, 水位计, 温度计
- 其它类: 注释, 黑盒子, 导线

Behaviour notes in the help confirm realistic component semantics: the rheostat's
slider must start at maximum resistance (circuit protection); 电阻丝 has
resistivity/length/cross-section attributes with a "计算阻值" formula button;
灯泡 **burns out** when the circuit current exceeds its maximum.

## 2. Binary baseline

- `bin/VLE`: 2,219,308 B, stripped, MIPS-I, `/lib/ld.so.1`, "for GNU/Linux 2.4.0"
  (same fingerprint family as the other vendor binaries).
- **NEEDED (11)**: libqpe.so.1, libnmui.so.1, libpthread.so.0, libfreetype.so.6,
  libnm.so.1, libmadplayer.so, libqte.so.2, libstdc++.so.6, libm.so.6,
  libgcc_s.so.1, libc.so.6.
- **1664 defined FUNC symbols = 1,341,808 code bytes** (incl. 187 multi-inheritance
  thunks); **1195 imports**.
- Import→library map (resolved against each NEEDED lib's dynsym):
  libqte **1073**, libqpe 42, libc 32, libnmui 13, libstdc++ 12, libm 12,
  libmadplayer 6, libnm 1, libgcc_s 1, libpthread 1; 2 weak unresolved
  (`_Jv_RegisterClasses`, `__gmon_start__`). libfreetype is NEEDED but has **0**
  direct imports (link-flag leftover, same pattern as the libqte FT_* note).
- **Dependency readiness**: libqte ✓ tree-built, libqpe ✓, libnm ✓, libmadplayer ✓
  (toolchain libs obvious). **libnmui = vendor-only** (251,680 B, 265 FUNC — NMQ*/
  NMFileBrowser/NMSaveFileDialog; same vendor-only status rmanager/scical already
  link against). libfreetype = the vendor's own version (tree 2.10.0 is a different
  ABI — link the vendor's, as the other apps do).

## 3. Code-family breakdown (defined FUNCs, by class prefix)

| group | funcs | bytes | contents |
|---|---|---|---|
| `VLE*` app classes | 395 | 507,460 | VLECanvasView 91 fn/221 KB, VLEDraw 50/176 KB, VLEMainWindow 32/22.5 KB, VLEToolBox, VLEVariantWnd, VLEVariantEditWnd, VLECurveWnd, VLECurveSetup, VLEProgramWnd, VLEVarbCurve, VLEBaseAttr, VLERelatedVarb |
| free functions | 218 | 253,224 | **dingyiblii 91,592 B — the largest single function in the binary**, main 3,680, htmlMapv 10.8 KB, string2img 7.4 KB, makeFactImageSymbol 6.9 KB, addRecentItemToList 5.7 KB, pancal 3.6 KB, execNEPlayer 2.5 KB, stotree/runcxi/alltree, parseRubric, write_answer, readDataFromFile, changeBlName, fact_to_obj, loadFactImage, vltan, pd, nk |
| `vle*` component classes | 263 | 191,888 | pinyin physics components: vleDianZu 电阻 18 fn/29.4 KB, vleYiBiao 仪表 15/26 KB, vleYiBiaoPan 11, vleCellSet 电池组 13/18.9 KB, vleOutWin 13/17.1 KB, vleBaoXianSi 保险丝, vleBulbChoice 11, vleXianQuanCiTie 线圈磁铁 (ctor 10.3 KB), vleQieGeCiLiXian 切割磁感线 (ctor 7.7 KB), … |
| `CRichText*`/`CText*` | 200 | 145,628 | **vendored KOffice/Trinity rich-text engine**: CRichText::parse 16 KB, CRichTextFormatter::drawLine 6.5 KB, CTextEdit 39 fn, CTextParagraph, CTextTableCell, CTextRichString, CTextOptions (QStyleSheetItem refs). No source in any tree here; VLM/VLC/VLP each carry ~128 of the same symbols → suite-shared engine |
| `VL*`/`vl*` framework | 216 | 127,960 | **suite-shared framework**: VLMainWnd 13/17.8 KB, VLFileBrowser 14, VLKeyboardPanel 13, VLLineEdit, VLInstructor, VLPkgBrowser 18, VLStorage 11, VLPackage 7/19.8 KB (parseTagConfig 7.3 KB, parseInfo 6.1 KB — the courseware-package parser), vlColorDialog 11. Every sibling binary defines ~166 VL symbols |
| `NK2*` framework | 372 | 115,648 | statically linked NK2 UI framework: NK2Window/Dialog/Widget/Table/Config/MessageBox/InputDialog/SearchFileDialog/SkinButton/SkinLabel/SpinBox/TabBar/TabButton/TabItem/WaitDialog/Mp/MultiLineEdit/LineEdit. **NK2LineEdit + NK2MultiLineEdit overlap libscical — already reconstructed there (noah-libs/libscical/nk2lineedit.*) → reusable.** VLM carries 51 NK2 symbols; rmanager has none. No NK2 framework source in tree |

Largest single functions (defined): dingyiblii 91,592 · VLECanvasView::saveDataList
48,964 · VLEDraw::Draw_qiege_and_jinshugan 20,380 · VLECanvasView::readDataList
19,644 · CRichText::parse 16,040 · VLECanvasView::loadOriginalImage 15,512 ·
VLECanvasView::update_v 12,604 · VLEDraw::Draw_ZLFDJE 12,168 · Draw_JLFDJE 12,044 ·
htmlMapv 10,776 · vleXianQuanCiTie ctor 10,284 · vleYiBiaoPan::choiceType 10,120.
(`tan` at 18,848 is an **import** from libm, not app code — easy to misread with
wrong readelf field offsets.)

## 4. Data / format clues

- Runtime dir `/data/vle/` (string); constants VLE_DEFAULT_DIR / VLE_PICTURE_DIR /
  VLE_TEMP_DIR.
- **Courseware package format**: VLPackage::parseTagConfig/parseInfo +
  VLStorage::setGeneralURLE(`tagVLData*`, const char*) → a tag-based package
  (VLP = Virtual Lab Package?). Circuit state serialises through
  VLECanvasView::saveDataList/readDataList(QStringList&); plus write_answer,
  readDataFromFile. **No sample package files in the rootfs** (user-generated on
  device) — the format must come from the parsers.
- Image filter string `*.bmp;*.png;*.gif;*.jpg`.
- 实物图↔电路图 pipeline: makeFactImageSymbol / fact_to_obj / loadFactImage /
  string2img / htmlMapv (exact roles TBD — "fact" = 实物 photo-realistic images).
- execNEPlayer — an "NE player" call (sound/animation? TBD).

## 5. Resources (already in the firmware — no need to recreate)

- 92 UI icons `pics/np1000.bak/VLE/*.png` (numbered, with `_clk` pressed variants).
- 78 component bitmaps `pics/np1000.bak/VLE/obj/*.bmp` (pinyin names:
  dianniubiao00/01 电流表, dianyabiao00/01 电压表, dianniubiao/dianyabiao variants,
  9Vdianchi, gandianchi1 干电池, guandianchizu 干电池组, chaojidianyuan1 超级电源,
  citie0/1 磁铁, erjiguan1 二极管, fuze1/2 保险丝?, bianzuxiang 变阻箱, dianzusi1
  电阻丝, ddszkg_k/y/z, djct_n/s, dl_bz/bz1, …).
- Shared suite decoration `pics/np1000.bak/virtuallabpic`, desktop icon
  `pics/static/desktop/vle*`.

## 6. Suite-architecture findings (reconstruction leverage)

1. Each of the four binaries **statically links the same three shared layers**:
   the VL* framework, the CRichText engine, and an NK2 subset — plus its own app
   classes. The vendor ships monolithic binaries; the tree equivalent is per-app
   static sources (noah-apps pattern) or shared noah-libs sources.
2. **NK2LineEdit/NK2MultiLineEdit are already reconstructed** in noah-libs/libscical
   and reappear verbatim-ish in VLE (and VLM) — decode-verify against the libscical
   versions before writing new code.
3. The VL* framework and CRichText engine reconstructed for VLE benefit VLM/VLC/VLP
   later (they are the same code — verify by symbol/size overlap when we get there).
4. No VL/VLE/CRichText/NK2-framework source exists in opie/, opie-vendor/ or
   vendor-src/ (checked) — everything is binary RE, except the two libscical NK2
   classes noted above.

## 7. Proposed plan

Verification levels are the established ones: build-green + NEEDED/imports/exports
vs the vendor binary (noah-apps `check` pattern) + disassembly read-verification;
no QWS/device for GUI runtime. **But** non-GUI logic may be runtime-testable under
qemu-user exactly like the libscical difftest harness (precedent:
noah-libs/libscical/tests/) — candidates: saveDataList/readDataList round-trip,
VLPackage parsers, pancal, the 电阻丝 resistivity formula.

- **Phase 0** — baseline (this note). DONE.
- **Phase 1** — noah-apps/VLE skeleton: Makefile + check targets (rmanager/scical
  pattern) + `main()` (3,680 B @0x51af80) — the entry structure unlocks the build
  loop early.
- **Phase 2** — shared layers: VL* framework, NK2 (reusing the libscical NK2LineEdit/
  NK2MultiLineEdit sources where they verify identical), CRichText decision
  (binary RE vs hunting the upstream KOffice/Trinity richtext source — it is a known
  open-source engine, but it is not in any local tree).
- **Phase 3** — VLE app classes, starting with VLECanvasView (saveDataList/
  readDataList first — they define the data format everything else depends on) and
  VLEDraw (pairs 1:1 with the obj/*.bmp resources).
- **Phase 4** — `vle*` component classes (263 funcs; many small attr/draw/simulate
  trios; the help catalog §1 is the checklist).
- **Phase 5** — free-function cluster. **Decode dingyiblii (91.6 KB) early** — the
  app "has the physics laws built in", so this giant is very likely the circuit
  solver/simulation core; its shape decides how phases 3-4 are organised.

Scale warning: 1664 funcs / 1.34 MB ≈ 5× rmanager (which took 6 fix-pass rounds with
subagents). A full reconstruction is a multi-round program, not one pass.

## 8. Open questions

1. Scope: full VLE reconstruction vs skeleton+main first vs a subsystem slice —
   needs a decision (this note is the baseline either way).
2. Where shared layers live: per-app copies under noah-apps/VLE/ vs shared
   noah-libs/ sources (matters for VLM/VLC/VLP reuse).
3. CRichText: RE from binary vs upstream-source hunt (offline trees don't have it).
4. dingyiblii's true name/role (pinyin guess: 定义…? — decode will tell).

## 9. Round 1 (2026-12-16): skeleton + main-TU decode (opie-vendor noah-apps/VLE)

`noah-apps/VLE/{Makefile,main.cpp}` — round-1 scope: the main translation unit
(main + createDefautDir + the globals + the dispatch skeleton with marked
VLMainWnd/VLEMainWindow stubs), build loop, and the integrity-gate finding
below. Build flags: `-O2 -fno-rtti -DQWS` — **exceptions ON** (the vendor has
`.gcc_except_table` 13,940 B + `_Unwind_Resume` landing pads inside main @
0x51ba14) but **no typeinfo symbols** (RTTI off) — unlike the rmanager/SciCal
`-fno-exceptions -fno-rtti` pair.

### 9a. THE suite-wide dead gate (qemu-verified, vendor rootfs as sysroot)

main's first act (0x51afac) is an integrity gate: copy a 48-byte .data blob
(0x6444F0) to the stack, call **`syscall(4322, buf, 48, 0)`** — which must
return 0 — then compare buf byte-for-byte against a second 48-byte blob
(0x644524). Failures: `puts("decode bad")` + banner + **exit(2)** (syscall) or
`puts("cmp bad")` + banner + **exit(1)** (mismatch). The banner (vendor strings
verbatim, typos included): "WARING!!!", "NO COPYRIGTH BY NOAH (www.noahedu.com)
FROM 2007 TO 2010", "PLEASE CALL FANYOOU,A SKYPE ACCOUNT,YOU WILL GET SOME
HELP.", "BY FANYOOU@126.COM SKYPE:FANYOOU", "2007-07-18". Success: "cmp ok"
(stdout, buffered — it flushes only at exit; that is why it appears last in
strace).

**syscall 4322 does not exist**: the JZ vendor kernel tree (linux-2.6.24.3,
notes/01) ends its o32 table at 4320 (fallocate; timerfd 4318, eventfd 4319),
and 4322 appears nowhere in the tree. → the syscall returns -ENOSYS → **the
vendor app always exits(2) before anything else runs**. Verified by running the
unpatched vendor binary under qemu-mipsel with the device rootfs as sysroot:
"decode bad" + banner + exit 2. The same gate strings are in **VLM/VLC/VLP** —
the whole virtuallab suite is dead on arrival on the known kernel (qpe does NOT
have the gate). Consequence: everything after the gate in all four binaries —
including the zero-reference tr.load call and the VLMainWnd dispatch — is
unreachable on the device; the reconstruction reproduces the gate exactly and
dies identically (verified: our build prints the identical banner + exit(2)
under the same qemu setup).

### 9b. main() decode (0x51af80, 3680 B) — now in main.cpp

After the gate: `createDefautDir()` (0x55c550, the vendor typo "Defaut" kept) =
`QTextCodec::codecForName("GBK", 0)` then, for each of VLE_DEFAULT_DIR /
VLE_TEMP_DIR / CONFIG_PATH: `QCString s = codec->fromUnicode(DIR)` (block 1
constructs in place — NRVO; blocks 2/3 assign through temporaries via
QGArray::assign) + `sprintf(buf, "mkdir -p %s", s.data())` + `system(buf)`.
Observed dirs (patched-gate qemu run): VLE_DEFAULT_DIR = a **GBK-encoded
Chinese path** `/mnt/UsrDisk/学习/…/电学实验室/…` (hence fromUnicode(GBK) —
the shell needs GBK bytes), VLE_TEMP_DIR = `/tmp/vle/`, CONFIG_PATH =
`/mnt/Settings/VLE/`.

Then: `QPEApplication app(argc, argv, QApplication::GuiClient)` (Type=1 — the
enum is {Tty, GuiClient, GuiServer}; matches the observed client-mode QWS
failure); `if (QString(QTextCodec::locale()).contains("zh_CN", true))
app.setDefaultCodec(codecForName("GBK", 0))` (member — a0=app observed);
`QTranslator tr(0,0)` + `tr.load(qpeDir() + QString("i18n/") +
QString::fromLatin1(locale()) /* a SECOND locale() call — profile shows 2 */ +
QString::fromLatin1("/libnmui.qm"), …)` + `app.installTranslator(&tr)` — the
path uses the (QString,QString) operator+ overload (three copy-ctor++=
temporaries observed; the "i18n/" operand goes through QString(char*), the
other two through fromLatin1 — mixed, as compiled). **libnmui.qm does not
exist** in the firmware's i18n dirs (zh_CN has libhomeapplet/gradedic/… .qm
files, no libnmui).

Dispatch (via the **inline** `app.argc()`/`app.argv()` accessors — the
app_argc/app_argv members at +36/+40, which is why main reads them as direct
field reads): `argc < 2` → `VLMainWnd w(0, "vlmainwnd")` (ctor #2
(QWidget*,const char*)); else `QString s = codecForName("GBK",0)->toUnicode(argv[1])`
(the 1-arg `_ZNK10QTextCodec9toUnicodeEPKc`), `if (s.right(4) ==
FILE_EXTENDED_NAME)` → `VLEMainWindow* w = new VLEMainWindow(argv[1], 0, 0)`
(ctor (const char*,QWidget*,char*); sizeof 552), `g_pMainWindow = w`,
`app.setMainWidget(w)`, a vtable-slot-44 call (plausibly show()), `app.exec()`;
else `VLMainWnd w(argv[1], 0, 0)` (ctor #1) + the same two mystery calls +
exec. Cleanup: `if (g_pMainWindow) { delete g_pMainWindow; g_pMainWindow = 0; }`
(vtable D0 observed), ~tr, ~app, return exec's rc.

### 9c. The vendor linker's zero-slot artefacts (documented, NOT reproduced)

**Zero of the .got relocations in ALL FOUR suite binaries** (and in bin/qpe —
checked; their 5933/6040ish R_MIPS_REL32 relocs all target .data.rel.ro
vtables). Local data is reached through **statically-resolved address slots**
(e.g. g_pMainWindow via slot 0x645ea4 = 0x647f00; the dir globals via slots
holding 0x64849x/0x6484ax). But three slots used by main/NK2Window are
**permanently 0**: 0x6451bc (the tr.load directory/delims/suffix references),
0x645710 (147 readers, incl. NK2Window::hide's tail-path and both VLMainWnd
dispatch paths — a vtable[15] call on [[slot]] with a1=w), 0x6465a8 (2 readers —
a call with a0=w). Verified: no writes of any form anywhere in the binary (no
gp-relative sw/swl/swr/sb/sh, no addiu-based addressing, no absolute
materialisation, no pointer tables holding their addresses). QTranslator::load
dereferences search_delimiters unconditionally (`delims =
search_delimiters.isNull() ? …` — first use at libqte 0x287fa4, before any
file check), so the vendor's own zero-reference load() call **would trap if
ever reached** — it never is, because the gate kills the app first. Our
main.cpp passes the intended `QString::null` defaults instead (documented
defensive deviation — identical behaviour where it matters, safe where it
isn't). The two dispatch-path mystery calls (0x645710/0x6465a8) are left as
TODO(round 2) comments — not guessed.

### 9d. Static-init side effects around the gate (later rounds)

Observed under qemu around the dead gate (global-object ctor/dtor code — NOT
yet attributed to classes): ctor: `system("mkdir -p /mnt/vleiso/")` (the ISO
courseware mount point); stderr "LANG isn't zh_CN, maybe cause to some error!"
when LANG≠zh_CN; reads `/mnt/Settings/VLE/recent.cfg` (warns on miss).
atexit/dtors after exit(2): `system("umount /mnt/vleiso/*")`, **7× losetup**
detach attempts, `system("rm -rf /mnt/vleiso/*")`, recent.cfg write (warns on
miss). So the suite's courseware mechanism = ISO images loop-mounted at
/mnt/vleiso. Another static ctor (0x55bf4c, via thunk 0x55c358 in .ctors)
builds `getenv("OPIEDIR") + "/pics/np1000/nk2pub/"` into a global at 0x6483e0
(NK2 skin path). The dir globals themselves (VLE_DEFAULT_DIR etc.) are .bss
QString never written by any code found so far (their initialisers are in the
0x55c7xx-0x55cxxx region — round 2).

### 9e. Round-1 verification + TODO

- Build green (single TU); `main` = 3940 B vs vendor 3680 (frame/inlining
  deltas: stub classes, inlined warn-exit helper, QTranslator/app layout).
- **The gate block is instruction-identical in shape**: same unaligned 16-byte
  lwl/lwr memcpy loop (register-for-register), same `li a0,4322; move a1,s0;
  li a2,48; jalr syscall; move a3,zero; lw gp; bnez` sequence, same branch
  polarity; blobs byte-exact.
- qemu run of our build (device rootfs sysroot): identical output to the
  vendor's — "decode bad" + the 5-line banner + exit(2). (The vendor additionally
  shows the §9d side effects — our build lacks them until the global-object
  rounds.)
- TODO round 2: VLMainWnd + VLEMainWindow classes (ctors, the mystery
  vtable[15]/call slots stay documented-unreproduced), the static-init global
  objects (§9d), the dir-global initialisers + FILE_EXTENDED_NAME's value
  (0x55c7xx-0x55cxxx region), then the VLE* app classes per §7.

## 10. Round 2 (2026-12-16): the static-init layer (opie-vendor 6c96c3dc9)

`noah-apps/VLE/vlfile.cpp` — the framework globals, the exported manager
functions, the file-I/O helpers and the static-init wiring. main.cpp now
externs the path globals (defined in vlfile.cpp). Build green; qemu-verified
from a scratch cwd.

### 10a. What was decoded

- **The 12 framework globals** (vendor dynsym cluster @0x647e10-3c) with
  values from the init function @0x4c2cf8+: gs_Recent="recent.cfg",
  PACK_CONFIG_NAME="package.cfg", PACK_CONTENT_NAME="content.xml",
  PACK_CONFIG_INFO_NAME="info.xml", PACK_CONFIG_TAG_NAME="config.xml",
  PACK_ICON_NAME="icon.png", gs_Caption=**电学实验室** (GBK via
  codecForName("GBK")->toUnicode), gs_PackageFlag="dx", gs_ModuleFlag="wl",
  gs_PackageExt=".dtb", gs_isonode="/mnt/vleiso/", gs_flashHelp=**电学帮助.nwf**.
- **The 8 path globals** (@0x648490-ac, dir-init @0x55c7ec): CONFIG_PATH=
  "/mnt/Settings/VLE/", CONFIG_NAME="vledata.conf", PICS_PATH=
  "/pics/np1000/VLE/", DATA_PATH="/data/vle/", VLE_DEFAULT_DIR=
  **/mnt/UsrDisk/学习/理化实验室/电学实验室/** (GBK — hence createDefautDir's
  fromUnicode(GBK) before the shell), VLE_TEMP_DIR="/tmp/vle/",
  FILE_EXTENDED_NAME=**".vle"** (closes the round-1 open question: the
  right(4) courseware extension), VLE_PICTURE_DIR=**/mnt/UsrDisk/娱乐/电子相册/**.
- **The 6 managers + getRecentList** (all exported free functions):
  losetuploop = `losetup -d /dev/loop%d` for i=0..7 (8 iterations — the
  qemu runs show 7-8 "not found" lines); cleanMountNode = umount gs_isonode*
  → rm -rf gs_isonode* → losetuploop; createMountRoot = mkdir -p
  gs_isonode; read/saveRecentFromFile = read/saveDataToFile(CONFIG_PATH +
  gs_Recent, recent-list). getRecentList returns the vendor-local recent
  list @0x647e44 (not exported itself).
- **readDataFromFile @0x46583C / saveDataToFile @0x464860** (next to
  VLStorage::save): the **LANG gate lives HERE** —
  `if (QString(getenv("LANG")) != "zh_CN") qWarning("LANG isn't zh_CN,
  maybe cause to some error!")` (operator!=(QString,const char*) per the
  _ZneRK7QStringPKc import) — then QFile::open(ReadOnly/WriteOnly=1/2), the
  13-dot failure qWarnings (".............Open file %s for read/write
  failed!"), QTextStream::readLine loop / GBK fromUnicode + manual '\n' +
  writeBlock lines. Return type not encoded in the mangled names and every
  caller ignores it → void (documented).
- **The vendor's static-init structure**: a family of ≈15 local dispatcher
  functions (0x4a95e8, 0x4aecdc, 0x4b1888, 0x4b3308, 0x4b3f80, 0x4b630c,
  0x4b7030, 0x4baaf4, 0x4c0128, 0x4c1acc, 0x4c2c98, …) called from .ctors
  thunks with (a0,a1) pairs — (1,1)=init, (0,-1)=cleanup for 0x4c2c98;
  the cleanup thunk 0x4c3858 is referenced nowhere as data (runtime-built
  registration). Reconstructed as ONE class-based global object (ctor =
  init sequence, dtor = cleanup) — documented deviation (the vendor's
  dispatch structure emits no ctor/dtor symbols; ours leaks
  VLFrameInit C1/C2/D1/D2 — known, 4 export diffs).

### 10b. The destructive-order incident (lesson recorded in vlfile.cpp)

An intermediate experiment used `__attribute__((destructor))` functions
instead of the class object. Attribute destructors run from .fini_array —
**after** the __cxa_atexit-registered QString global dtors — so
`VLE_TEMP_DIR.latin1()` read a destroyed QString, returned empty, and the
cleanup's `system("rm -rf %s*")` degenerated to `rm -rf *` **in the test's
cwd — wiping the uncommitted noah-apps/VLE sources**. Recovered from git
+ rewrite; the class-based object (defined AFTER the QStrings → destroyed
BEFORE them, LIFO) is the correct form and is now guarded by a
DESTRUCTIVE-ORDER WARNING comment in vlfile.cpp. Rule adopted: **commit
before running system()-heavy tests, and run them from a scratch cwd.**

### 10c. Verification

- qemu run (device rootfs, scratch cwd): startup mkdir/LANG/recent-read +
  gate "decode bad" + banner + **exit(2)** + exit-time umount/losetup×8/
  recent-write/rm-tmp — the full vendor side-effect sequence, paths valid.
- **Exports: all 28 round-2 symbols match the vendor exactly** (managers,
  globals, helpers). Ours-only: the 4 linker artifacts (__data_start/
  data_start/_gp_disp/__start — same class as rmanager's), the 4
  VLFrameInit leaks, _ZNK7QWidget10metaObjectEv (stub-class artefact).
  Vendor-only: 1917 (the not-yet-reconstructed classes).
- Imports: 171/1195 (1025 vendor-only — the app classes, rounds 3+).
- **Unexplained vendor quirk (documented, no app-level impact)**: in the
  merged-capture logs the vendor's banner (stdout) appears BEFORE its
  cleanup child output, ours appears after. Strace shows the vendor's
  parent writes the 182-byte banner between the stdout-buffer creation and
  the first system() fork; ours flushes at exit (after the handlers).
  Tested and ruled out: system() flushing stdio (device glibc 2.3.6
  doesn't — minimal test forks first), interposed puts/printf/fflush in
  libqpe/libnmui/libnm/libqte/libmadplayer (none export them), atexit vs
  .fini vs __cxa_atexit ordering (device-glibc tests: handlers → .fini →
  flush, standard), __libc_atexit hooks (only _IO_cleanup), the exit slot
  (real libc exit via stub 675), and a minimal puts×6+atexit{system}+exit
  repro (shows OUR ordering, not the vendor's). The vendor's early-flush
  mechanism stays unexplained; every app-level behaviour (side-effect
  sequence, content, exit code) matches.

### 10d. Round 3 next

VLMainWnd (13 fn/17.8 KB incl. loadRecent 5692 B + procRecentClicked
4848 B — the recent-list UI), then the other suite-framework classes
(VLLineEdit etc. — each with its own dispatcher in the ≈15 family), then
the VLE* app classes. The VL*/CRichText/NK2 layers are shared by all four
suite binaries — promotion to a shared source location is a round-3
decision (per-app for now, matching the vendor's monolithic binaries).

## 11. Round 3a (2026-12-16): NK2Dialog + the vendor's linkage scheme decoded (opie-vendor 898dad97e)

`noah-apps/VLE/nk2dialog.{h,cpp}` — the NK2 framework dialog base, the
suite-wide window class family's dialog branch. Plus partial
`mytoolbar.{h,cpp}` / `nk2skinbutton.{h,cpp}` (surface-only declarations +
documented stub bodies — full classes = later rounds) and Makefile moc
support. Build green; qemu gate path intact (exit 2, 19 side-effect lines).

### 11a. The vendor's linkage scheme (corrects the round-1 note)

The earlier "zero .got relocations" claim was a parsing artefact: the
binary HAS 6040 R_MIPS_REL32 relocations — **all targeting .data.rel.ro/
.data (vtables + imported virtuals), NONE targeting .got**. The .got
function slots instead hold **baked-in stub addresses**, and every
imported call goes through the toolchain's indexed-stub mechanism:

- `.MIPS.stubs` (0x5c8730, 697 stubs): `lw t9,-32752(gp)` → **[0x6446f0]
  = DT_PLTGOT slot**, `move t7,ra`, `jalr t9`, `li t8,<idx>` — t8 = the
  **dynsym index** of the function (max observed 3177 ≈ MIPS_SYMTABNO
  3179; verified: exit stub t8=675 → dynsym[675]="exit", syscall stub
  t8=1944 → "syscall", NK2Dialog's base ctor → dynsym[2014] =
  NMQDialog::NMQDialog). The resolver at PLTGOT is filled at load time
  (the slot is 0 in the file; our qemu runs of the vendor binary prove
  the mechanism works under the device loader).
- Our toolchain (mipseltools-gcc412) emits the SAME stub pattern for our
  builds — but our link also emits standard .got relocations (215 in
  round 2), so ours resolve via ld.so directly. Behaviourally equivalent;
  structurally different (.got contents + relocation count). Documented
  deviation class.
- GOT head layout: [0]=PLTGOT/resolver (0 in file), [1]=0x80000000
  (MIPS magic), then **page anchors** (0x430000, 0x640000, 0x5d0000,
  0x440000…) for %hi/%lo distant-data access (`lw v0,[anchor]; addiu
  a0,v0,lo` — e.g. the rodata string base 0x5d0000 and the .text-adjacent
  anchor 0x440000 used by the Thn thunks).
- gp scheme: every function's prologue `lui/addiu/addu gp,gp,t9` computes
  gp = 0x64c6e0 because callers `jalr t9` with t9 = target address and
  each function's K = 0x64c6e0 − own address (self-compensating PIC).
- MIPS_LOCAL_GOTNO=101, MIPS_GOTSYM=13; .rld_map @0x6446e0 (standard
  DT_MIPS_RLD_MAP, zero for non-PIE).

### 11b. The "NULL slot" family — identities resolved

- **[0x645710] = &qApp** (the libqte global `QApplication *qApp`,
  qapplication.h:57 `extern Q_EXPORT`). The round-1/2 note "147 readers
  incl. NK2Window::hide" = every NK2 widget's close/hide path touching
  qApp: NK2Dialog::initUI `connect(qApp,"aboutToQuit()",this,"close()")`,
  closeEvent's mirror disconnect, keyPress's `qApp->quit()`, exec's
  `qApp->enter_loop()`, hide()'s second call. Imported DATA slot — zero
  in the file, loader-filled (no relocation).
- **[0x6451bc] = the shared-null QStringData** (Qt2 QString null
  sharing): GetButtonTip's null fallback copies it; the round-1 "tr.load
  nulls" note refines to this.
- **[0x6467d4] = &the lazily-created shared-null QStringData**: ctors do
  `a1 = [[0x6467d4]]; if (!a1) a1 = QString::makeSharedNull(); ref++;
  member = a1`; dtors do the Qt2 inlined null-release (ref--; if data ==
  the global → reset it; deleteSelf). Our QString default-ctor/member-dtor
  generate the same pattern via the library.
- **Zero function slots in dead paths**: [0x646e10] (hide's double call),
  [0x647794] (closeEvent tail), [0x645e50] (resizeEvent tail), [0x64509c]
  (resetCaption's final base-setCaption call) — zero in the file, no
  relocations, no stores anywhere in .text; the vendor's loader either
  fills them or those paths are dead-broken (they never run on the device
  — gate). Reconstructed as named base chains (intent-level fidelity),
  documented in nk2dialog.cpp.

### 11c. The NK2 inheritance chain + library verification

Vtable forensics (320 vtables scanned; _ZTV9NK2Dialog @0x63d048 528 B,
_ZTV9NK2Window @0x63ce20 524 B, _ZTV9NK2Widget @0x63e460 524 B):

- QPaintDevice sits at **+36** (QObject subobject = 36 B; Thn36 dtor
  thunks everywhere) — matches the tree's `QWidget : QObject, QPaintDevice`.
- **NK2Dialog : NMQDialog** (slot 2 = NMQDialog::event import; done/
  accept/reject/setDefault = QDialog's) with **NMTitleButtonsInterface as
  secondary base @+168** (Thn168 vtable: D1/D0 thunks + GetButtonImageSrc
  unoverridden + 5 override thunks). NK2Window/NK2Widget : NMQWidget with
  the interface @+156 (Thn156) + their own done/accept/reject overrides.
- **Our opie-vendor/library headers verify exactly against the vendor
  libqpe**: NMQDialog/NMQWidget ctor signatures (PKc b j b / PKc j b),
  event(), _ZTV sizes, Thn36/156/168 thunk offsets, NMTitleButtonsInterface
  (40 B vtable = D1/D0 + 6 virtuals; full method surface incl. drawButton
  1912 B). The library reconstruction is sound.
- **sret ABI**: GetButtonImage (QImage) and GetButtonTip (QString) return
  non-trivial classes → hidden return pointer in a0, **this in a1** —
  which is exactly why their Thn168 thunks adjust a1 while the
  int/void-returning ones adjust a0. (Explains the otherwise bizarre
  register convention in those two methods.)
- **The 5 redundant primary vtable slots** (NK2Dialog primary = 109 =
  NMQDialog's 104 + 5 duplicating the interface overrides; NK2Window/
  Widget primary = 108 = NMQWidget's 100 + 8): not reproducible by
  conforming C++ (overrides live only in the secondary vtable). Root
  cause: the app-side compile evidently saw the interface virtuals
  differently than libqpe's header (build artefact). Our conforming build
  emits 508 B (vs vendor 528 B); dispatch behaviour identical (the vendor's
  extra slots are inert). Documented deviation.

### 11d. NK2Dialog decoded (opie-vendor 898dad97e)

Members (vendor offsets): +156 exec-result (base region, unmapped →
m_execResult), +212 flags (bit0 = !taskbar-visible, bit2/3 = WType_
Popup/Desktop-ish style selectors, bit6 = quit-app-on-Esc-close), +216
btnBase (0 in initUI; buttonNo index base), +220 MyToolBar* customBar,
+224 central QBoxLayout* (lazy `new QHBoxLayout(this,0,-1,0)`), +228 state
(bit0 = inside exec loop; bit1 cleared by ctor/hide), +232 QString
caption. All 21 methods + moc reconstructed; WFlags constants confirmed
against the tree: 512 = WStyle_Minimize, 16384 = WStyle_ContextHelp,
2 = WType_Modal (exec's modeless warning), 4/8 = WType_Popup/Desktop.
keyPressEvent's 4096/4100 = NP1000-specific key codes (outside the
standard Qt Key_ range). resetCaption's elision: budget = width() + 1 −
22·GetCustomButtons() − 44 (the 22 folded from the ×16−×4 ≪1 sequence),
"..." suffix (rodata 0x5ce8f4 — bytes shared with the '......' string),
16pt metrics. Static-init layer: two global QStrings (0x647a30 =
getenv("OPIEDIR")+"/pics/np1000/nk2pub/", 0x647a34 = "  ") + helper
@0x43b358 + thunks 0x43b6c0/0x43b6e0 — reproduced, NOT wired (NK2
static-init round pending; no observable effect).

Verification: build green; qemu exit 2 + full side-effect sequence;
**every vendor NK2Dialog export present in ours** (missing: none — incl.
all 9 Thn36/Thn168 thunks + moc). Ours-only deltas (documented):
NK2Dialog tr×2 (our tree's moc emits tr; the vendor's NK2 classes export
none), C1 (vendor's link dropped the unused complete ctor; C2 matches),
MyToolBar C2/D2 (same), _ZNK7QWidget10metaObjectEv + QWidget::
initMetaObject import (round-1 stub-class artefacts). Imports 235/1195
(+64 this round: strcmp, getenv, qWarning, QFont/QFontMetrics/QHBoxLayout/
QPaintEvent/QTimer/QApplication postEvent/enter_loop/quit, testWState,
className…). Exports 139/1984.

### 11e. Round 3b next

VLMainWnd (13 fn/18.5 KB: initUI 3572, loadRecent 5692, procRecentClicked
4848, procFlashHelpClick 1404, procDirectLoadFile 924, ctors/dtors, the
small proc* slots; ctor calls NK2DialogC2(this,parent,name,1,1,0) →
flags=1 (taskbar hidden), modal=1, f=0; members +256 QString caption
(same shared-null init), +232 inherited) → then NK2Window/NK2Widget +
MyToolBar/NK2SkinButton full rounds → VLEMainWindow → VLECanvasView.

## 12. Round 3b IN PROGRESS (2026-12-16): VLMainWnd — first half decoded

VLMainWnd (电学实验室 suite main window, : NK2Dialog). 13 hand-written
funcs (18.5 KB) + moc. Decoded so far (this checkpoint); the three big
functions (loadRecent 5692 B, procRecentClicked 4848 B, initUI 3572 B)
+ moc are the next batch — code lands when they're done.

### 12a. Class facts

- Members: **+248** = the recent-list view object (loadRecent's first
  call: `[this+248]->vtable[139]()` — a clear-ish virtual), **+252** =
  VLPkgBrowser* (lazy in procOpenAllClick, virtual-deleted in dtor +
  procOpenAllClick), **+256** = QString package path.
- Ctors both call NK2DialogC2(this, parent, name, **1, 1, 0**) →
  flags=1 (taskbar hidden), modal=1, f=0. Ctor1 (QWidget*, char*):
  +256 = QString(""). Ctor2 (const char*, QWidget*, S1_=QWidget*):
  +256 = codecForName("GBK")->toUnicode(param1) — param1 = GBK path;
  param3 goes to NK2Dialog's char* name slot — TYPE-CONFUSED (S1_ =
  P7QWidget per the mangling; dead path, vendor quirk, documented).
  Both end with VLMainWnd::initUI (local GOT slot).
- closeEvent (28 B) = pure tail-call NK2Dialog::closeEvent.
- D0/D1/D2: delete +252 (virtual), release +256 (Qt2 shared-null
  pattern), NK2Dialog::D2.

### 12b. Decoded methods

- **procDirectLoadFile** (924 B): `pkg = new VLPackage(m_path@+256)`;
  `err = pkg->isValidPkg()` (0 = OK); err != 0 →
  `NK2MessageBox::message(QString(""), tr(VLPKG_ERROR_MSG[err]),
  QString::null, 0, 0)` + delete pkg + return; else
  `VLFileBrowser* b = new VLFileBrowser(300 B); VLFileBrowser(b, pkg,
  this, "vlfilebrowser"); b->exec(true); delete b; delete pkg;
  losetuploop()` (round-2's vlfile function — the ISO mount/umount
  lifecycle closes here).
- **VLPKG_ERROR_MSG** (exported char*[5] @0x6444a0): {正常, 数据包文件
  不存在, 数据包格式错误, 未知错误} — isValidPkg's error codes.
- **procFlashHelpClick** (1404 B): trace macro (line 178);
  `s = VLE_DEFAULT_DIR + gs_flashHelp` (电学帮助.nwf); `QFile(s).exists()`
  → `codecForName("GBK")->fromUnicode(s)` → **execNEPlayer(gbkBytes)**
  (the round-2 inventory's 0x4c388c, 2508 B); else →
  `NK2MessageBox::warning(this, QString(""), tr("学习指导文件不存在!"),
  null, null, 0, -1)` — behind a TAUTOLOGICAL `if (s == "")` check
  (vendor quirk, reproduced faithfully).
- **procNewClick** (120 B): trace (171); `showMainWindow(0)`;
  `loadRecent()` (tail).
- **procOpenAllClick** (312 B): trace (160); lazy
  `m_browser = new VLPkgBrowser(this, "all")` (280 B object);
  `exec(true)`; `loadRecent()`; `delete m_browser; m_browser = 0`.
- **The qDebug trace macro**: `qDebug("[%s:%d]%s",
  "../vlpublic/pkgbrowser/vlmainwnd.cpp", LINE, "FUNC")` — the vendor's
  SOURCE PATH + line numbers (160/171/178 so far) — fidelity gold;
  reproduced with literals.

### 12c. Dependency surfaces (mapped, not yet reconstructed)

- **VLPackage**: C1(QString const&) 76-B object, isValidPkg, parseInfo,
  parseTagConfig, readPackageInfo, mountISO, umountISO,
  getItemListByNode(VLNodeItem&, QList<VLNodeItem>&), D1. The courseware
  package loader (ties into the /mnt/vleiso loop-mount layer).
- **VLPkgBrowser** (~15 methods, 12 KB): initIconView, initTitleWidgets,
  addOnePackage/addPackageToView, procSearchPkg/toProcSearchPkg (3584),
  loadPkgFromConfig, procLoadPkg, showFileBrowser,
  procIconViewItemClicked(QIconViewItem*) (3216), procTitleButtonClicked
  + moc. The "open all" package browser dialog.
- **VLInstructor** (big): initUI 2280, procEnterLab 3540, procSelectTab,
  initTabBar, C1(QString&, bool, VLPackage*, QWidget*, char*) — the
  进入实验室 flow.
- **NK2MessageBox**: static message(QString,QString,QString,QWidget*,
  char*) + warning(QWidget*,QString×4,int,int) — parameter semantics
  unconfirmed (NK2MessageBox round).
- Free functions: **showMainWindow(char*)** @0x55c3d0 (384 B — sits in
  the static-init region!), **execNEPlayer(char*)** 2508 B,
  **addRecentItemToList(QString,QString,QString)** 5696 B,
  **isExistsSDCard()** 232 B. **VLRecentListItem**: C1(QString&,
  QString&, QString&, QListView*) 2764 B, D1/D0, _ZTV 104 B.

### 12d. The recent-list structure (open puzzle → next deep-dive)

getRecentList() (vendor @0x4c26a0) = `return 0x647e44` — round-2's
recent-list global ✓ (our QStringList* reconstruction stays). But
loadRecent treats it as: `[ret] → [x+8] / 3` (the 0xaaaaaaab magic =
divide-by-3) item count, then walks/builds **12-byte intrusive nodes
{next, prev, QString@+8}** with circular self-links and Qt2 null-shared
refcounting — while VLRecentListItem is a QListViewItem-family class
holding THREE QStrings + a QListView*. addRecentItemToList(QString,
QString, QString) (5696 B) + readRecentFromFile + VLRecentListItem's
ctor are the intertwined pieces. The /3 + 3-strings-per-item pattern
suggests each recent entry = {icon-ish, caption, path} — to be settled
by decoding addRecentItemToList + readRecentFromFile against the node
structure (next batch, together with loadRecent itself).

### 12e. Remaining round-3b work

1. loadRecent (5692 B) + the recent-list structure (addRecentItemToList,
   readRecentFromFile re-check, VLRecentListItem).
2. procRecentClicked (4848 B).
3. initUI (3572 B — builds the whole window: identifies +248's class,
   menus, toolbar, the recent view).
4. moc region (VLMainWnd signals/slots — proc* are connect targets).
5. Partial headers + stub bodies: VLPackage, VLFileBrowser, VLPkgBrowser,
   NK2MessageBox, showMainWindow, execNEPlayer, isExistsSDCard,
   VLRecentListItem (full rounds later); then vlmainwnd.{h,cpp} +
   build + qemu + export check + commit.

### 12f. ADDENDUM (same day): the recent-list container RESOLVED + initUI skeleton

**The 12-byte "intrusive node" mystery is a non-mystery — it is stock Qt
2.3 QValueList** (verified against the tree, src/tools/qvaluelist.h):

- Qt 2.3's `QValueList<T>` is NOT Qt3's array QList — it is a node-based
  circular doubly-linked list: `QValueListNode<T> { next@0, prev@4, T
  data@8 }` = **12 bytes** ✓, and `QValueListPrivate : QShared { ref@0,
  node(sentinel)@4, nodes(count)@8 }` ✓ — an exact 1:1 match with every
  "node"/"header" operation decoded in readDataFromFile/loadRecent
  (COW detach at ref≥2, insert = new(12) per element, remove = unlink +
  delete + nodes--).
- Therefore 0x647e44 = a plain **QStringList** ({d@0} → QValueListPrivate),
  readRecentFromFile/saveRecentToFile/readDataFromFile treat it as such
  (mangled R11QStringList ✓), and **round 2's vlfile.cpp reconstruction is
  exactly right** — same header, same COW semantics, zero deviation.
- loadRecent's `/3` (0xaaaaaaab magic): each recent ITEM = **3 QString
  nodes** (VLRecentListItem's three QStrings — ctor
  VLRecentListItem(QString&, QString&, QString&, QListView*) confirms),
  so item count = nodes/3; recent.cfg = 3 lines per item.
- The "makeSharedNull / [0x6467d4]" noise in every block = QShared's
  null-data handling inside QValueList's inline copy/dtor paths.

**initUI (0x4c8f28, 3572 B) skeleton** (full read = next batch):
- window caption = gs_Caption (电学实验室);
- toolbar buttons = **NK2SkinLabel(QWidget*, QPixmap, QPixmap, QPixmap,
  QString const&, char const*)** — three-state pixmaps loaded via the free
  function **vleLoadPixmap(QString const&)** with "_clk"/"_gry" suffixes
  (clicked/gray states) — another partial-header dependency;
- connects: button signals → "procNewClick()" / "procOpenAllClick()" /
  "procFlashHelpClick()" (Qt2 moc length-prefixed strings: '1'/'2' =
  arg-count encoding in the moc string table);
- **+248 = QListView*** (QListView::QListView(QWidget*, char*),
  header() — "icon"/"name" column strings, setSelectionMode, connects
  "clicked(QListViewItem *)"/"returnPressed(QListViewItem *)" →
  procRecentClicked side) — this identifies loadRecent's opening
  `[this+248]->vtable[139]()` as a QListView clear-family virtual;
- initUI sets +252 = 0 (VLPkgBrowser* lazy member) and ends with
  loadRecent().

**Remaining round-3b work** (unchanged): full initUI/procRecentClicked/
loadRecent reads, VLMainWnd moc table (proc* slots confirmed as connect
targets; signal list pending), then partial dependency headers
(VLPackage, VLFileBrowser, VLPkgBrowser, NK2MessageBox, NK2SkinLabel,
vleLoadPixmap, showMainWindow, execNEPlayer, isExistsSDCard,
VLRecentListItem) + vlmainwnd.{h,cpp} + build/qemu/export check + commit.

### 12g. ADDENDUM: initUI full call flow (0x4c8f28-0x4c9d0c)

Sequence (tail 0x4c9908+ = exception/cleanup paths — QPixmap dtors ×6,
deleteSelf, _Unwind_Resume, operator delete):

1. caption: gs_Caption ([0x645708]) — setCaption-side.
2. +252 = 0 (VLPkgBrowser* lazy member).
3. toolbar button path assembly: anchor strings + QString operator+=
   suffix concatenation (the "_clk"/"_gry" state suffixes), each state
   loaded via vleLoadPixmap(QString const&) → QPixmap.
4. NK2SkinLabel::NK2SkinLabel(QWidget*, QPixmap, QPixmap, QPixmap,
   QString const&, char const*) — three-state label/button; tr() for its
   text; THREE button connects → "procNewClick()" / "procOpenAllClick()"
   / "procFlashHelpClick()".
5. QListView::QListView(QWidget*, char*) → +248 (recent view);
   header() + "icon"/"name" column strings; setSelectionMode(…).
6. one more vleLoadPixmap (list-view-related icon) + TWO connects:
   "clicked(QListViewItem *)" / "returnPressed(QListViewItem *)" →
   the procRecentClicked side.
7. loadRecent() (via local slot 0x644e10).
8. +256 path-member QString ops + makeSharedNull paths (caption/path
   member handling), then cleanup tails.

Annotated skeleton preserved at /tmp/opencode/initui_skeleton.txt
(160 lines — regenerable via annotate2.py 0x4c8f28 0x4c9d0c).

Still to decode (next batch): initUI register-level detail (exact
strings/members per button), procRecentClicked (4848 B), loadRecent
remainder (SD-card filter + item extraction + view population), VLMainWnd
moc table, then the partial dependency headers + vlmainwnd.{h,cpp}.

## 13. Round 3b COMPLETE (2026-12-16): VLMainWnd code landed (opie-vendor ac095e7f7 + ec436f28a)

`noah-apps/VLE/vlmainwnd.{h,cpp}` + `vldeps.{h,cpp}` (partial dependency
declarations + documented stub bodies). Build green; qemu gate intact
(exit 2 + banner); **every vendor VLMainWnd export present** (vendor-
only: none; ours-only = tr(const,char*) + C2×2 + D2 — the vendor's link
dropped the unused base-object ctor/dtor and emitted no 2-arg tr).
Exports 203/1984, imports 240/1195.

### 13a. CORRECTION to §12a (ctor2)

§12a called ctor2's third parameter a "type-confused QWidget* in the
name slot". WRONG: the vendor's gcc substitutes the FIRST param (PKc →
S1_), so `_ZN9VLMainWndC1EPKcP7QWidgetS1_` = VLMainWnd(**const char\***
path, QWidget* parent, **const char\*** name) — a normal signature.
With the corrected declaration our mangled name matches the vendor
byte-for-byte. (Substitution-table numbering is compiler-implementation
detail — read mangled suffixes via c++filt, not by hand.)

### 13b. The shared meta-string table @0x5d3c00-0x5d4020 (suite-wide gold)

One rodata region holds the moc slot/signal names + class names for
many framework classes: **VLMainWnd's 5 slots** (procOpenAllClick,
procNewClick, procFlashHelpClick, procRecentClicked(QListViewItem*),
procDirectLoadFile — the listview's returnPressed target; no own
signals); **VLPkgBrowser** (procSearchPkg, procLoadPkg,
procIconViewItemClicked(QIconViewItem*), addOnePackage(QString const&),
showFileBrowser, toProcSearchPkg); **VLFileBrowser**
(procIconViewItemClicked(QListViewItem*), procEnter, procUp);
**VLInstructor** (procEnterLab, procSelectTab(int)); **CTextEdit**
(copy, selectAll, doResize, clipboardChanged, doAutoScroll —
QScrollView-based); **VLECanvasView** (procToolBoxShowOrHide,
procAdjustObject(int), procBackgroundColor, openFromFile, adjustObject,
stepRepaint, newProject, procLongPress, procObjectAttribute, redraw,
doing, setKey(E_CREATE_KEY), loadOriginalImage, toCreateObject);
**VLEToolBox** (showOrHide, ...); VLEDraw; VLKeyboardPanel
(signalHide/signalShow); VLLineEdit (showKbPanel, recoverTaskBar,
procTextChanged(QString const&)); NK2Mp3; widgetResized/procTiming/
VLECurveWnd fragments. These are the future rounds' slot checklists.

### 13c. String-region decode (initUI/procs/isExistsSDCard)

- Buttons: objectNames **createnew/openall/flashhelp**, texts (GBK,
  byte-verified) **创建新实验/打开实验范例/学习指引** (@0x5cf734-50),
  pixmap base **"labsmall"** (@0x5cf590) + ".png" (@0x5cf500) with the
  _clk/_gry state fragments (@0x5ccf34/40 — NOTE: these live in the
  VLKeyboardPanel string neighborhood "left_clk"/"left_gry"; the
  vendor's linker tail-merged the suffixes).
- QListView name **"mainwndbackground"** (@0x5cf634); header items
  **"icon"** (@0x5cb64c) / **"name"** (@0x5cf684).
- VLPkgBrowser objectName = **"vlpkgbrowser"** (@0x5cf704 — the earlier
  "all" was an openall fragment; §12b corrected).
- procFlashHelpClick warning = **学习指引文件不存在!** (@0x5cf5d4 —
  指引, §12b's 指导 corrected).
- isExistsSDCard internals: "存储卡:" + 'find %1 -name "*%1" -print >
  /tmp/sslfile.lst' + "cmd: %s\n" + "/tmp/sslfile.lst" + /mnt/UsrDisk +
  /mnt/mmc — the SD-card scan runs `find` and caches the list.
- Vendor SDK path confirmed: /home/1500/source/np1500_sdk/qt-2.3.10/
  include/qvaluelist.h (the ASSERT "i <= nodes" source).
- "PACK%1", "%1######%2", "neplayer######%s", "gbk",
  "neplayer.desktop", "apps2/undisplay/" — addRecentItemToList/
  execNEPlayer region strings.

### 13d. procRecentClicked decoded flow (0x4c7c38, 4848 B)

Trace variant: qDebug("procRecentClicked(QListViewItem *pItem)") (the
full-signature literal, not the [%s:%d]%s macro). Item strings read
from VLRecentListItem +36/+40/+44. Check cascade: isExistsSDCard +
QFile.exists → 试验文件不存在 message + loadRecent; contains
("/mnt/mmc") + exists → 数据包文件不存在 message + loadRecent (×2
sites); VLPackage.isValidPkg ≠ 0 → VLPKG_ERROR_MSG[code] message +
delete + loadRecent. Success path: **addRecentItemToList(s1,s2,s3)**
(promote the clicked item to the recent list), codecForName("GBK") →
fromUnicode(path) → **showMainWindow(gbkPath)** (open the lab),
loadRecent, VLPackage cleanup + losetuploop; a fromLatin1 + operator+=
×2 path-assembly block @0x4c86d4 (branch placement pending).

### 13e. Fidelity status + remaining round-3b polish

Instruction-level: ctors, dtor, closeEvent, procDirectLoadFile,
procFlashHelpClick, procNewClick, procOpenAllClick. Call-flow-level
(marked APPROXIMATE in vlmainwnd.cpp): initUI (pixmap path assembly +
header insertion sequence pending), loadRecent (loop registers;
firstChild-based view clearing), procRecentClicked (branch structure;
item member extraction needs the VLRecentListItem round). These land
with the dependency rounds (VLPackage → VLFileBrowser → VLPkgBrowser →
NK2MessageBox/NK2SkinLabel/VLRecentListItem → VL free functions).

## 14. Round 3b++ (2026-12-16): vlfree.cpp — the VL free functions start landing (opie-vendor 0ee5c2e04 + 8665dfec6)

`noah-apps/VLE/vlfree.cpp` (new) — three of the five VL free functions
off stub:

- **isExistsSDCard @0x4643c8 — INSTRUCTION-LEVEL**: the JZ4740 MMC/SD
  proc check — `fopen("/proc/jz/mmc","rb")`, `fread(buf,1,6,f)` (6 =
  strlen("INSERT")), NUL-terminate, `fclose`, `strcmp(buf,"INSERT")==0`;
  the vendor's failure literal `puts("open '/proc/jz/mmc'file fail ")`
  verbatim (sic). The related strings decode the SD scan: "存储卡:",
  'find %1 -name "*%1" -print > /tmp/sslfile.lst', "cmd: %s\n",
  "/tmp/sslfile.lst" (the find-cache list — addRecentItemToList/
  isExistsSDCard neighbours).
- **showMainWindow @0x55c3d0 — INSTRUCTION-LEVEL**: parent = `*P1 ?:
  *P2 ?: g_pMainWindow` (P1/P2 = got slots 0x6475c4/0x6466c4, runtime-
  filled, identity unresolved — g_pMainWindow = the resolvable last
  resort); `new VLEMainWindow` (552-B object) via
  **C1EPKcP7QWidgetS1_ = (char\* path, QWidget\* parent, char\* name)**
  when path != 0 — decoded with the §13a S1_=PKc substitution rule —
  else via C1EP7QWidgetPKc (parent, name=0); `g_pMainWindow = w`;
  `w->exec(true)` (devirtualised NK2Dialog::exec); `delete w`;
  `g_pMainWindow = 0`. Ties into main.cpp's round-1 g_pMainWindow
  global.
- **execNEPlayer @0x4c388c — CALL-FLOW-LEVEL (APPROXIMATE)**:
  `QPEApplication::qpeDir() + "apps2/undisplay/neplayer.desktop"` →
  `AppLnk lnk(desktop)` → `Global::terminate(&lnk)` →
  `"%1######%2".arg(lnk.exec(), GBK path)` (codecForName("gbk") —
  lowercase) → `Global::xxExecute(cmd)`; plus the vendor's second
  launch path (memset + `sprintf("neplayer######%s", GBK path)` →
  xxExecute) reproduced linearly — the branch condition between the
  two AppLnk blocks (dtors @0x4c3d50/0x4c3fe4) is pending the register
  pass. libqpe headers verified exact: AppLnk(const QString&),
  Global::xxExecute(exec, document=QString::null), Global::terminate
  (const AppLnk\*), QPEApplication::qpeDir().

vldeps: partial **VLEMainWindow** (: NK2Dialog, both ctor signatures);
remaining stubs: addRecentItemToList (5696 B), vleLoadPixmap,
VLRecentListItem's real body.

Build green; qemu gate intact (exit 2 + banner). Exported free
functions (isExistsSDCard/execNEPlayer/showMainWindow are vendor
GLOBAL dynsym) now carry real implementations.

## 15. Round 3b+++ (2026-12-16): loadRecent PROMOTED to instruction-level (opie-vendor — this commit's sibling)

### 15a. QListView vtable slots identified (vendor libqte _ZTV9QListView relocations)

- **slot 139 = QListView::clear()** — loadRecent's opening call.
- **slot 151 = QListView::setCurrentItem()** — loadRecent's trailing
  call `view->setCurrentItem(view->firstChild())` (select the first
  recent item after population). Neighbors also mapped (135
  setTree..., 136 insertI..., 138 removeI..., 140 addColum...,
  150 setOpenE..., 152 setAllC...) — the vtable-forensics method
  (libqte _ZTV + .rel.dyn) works for any QListView-slot question.

### 15b. loadRecent (0x4c65fc, 5692 B) — full decode

1. `view->clear()` (slot 139).
2. `recent = getRecentList()`; `itemCount = QValueListPrivate.nodes/3`
   (0xaaaaaaab divide magic; 3 QStrings per item).
3. `sd = isExistsSDCard()`; **itemCount <= 0 → return** (the vendor
   jumps past the loop AND the trailing setCurrentItem).
4. Per item: the repeated new(12)/circular-link blocks are QValueList
   **copy/detach semantics inlined by the compiler** at its source-level
   copy sites (Qt2 QValueList = COW node list, §12f) — read-only
   indexing is behaviourally identical.
5. Filter: skip when `(!sd && path.contains("/mnt/mmc", true))` (SD-only
   item, no card) **or** `!QFile(path).exists()`.
6. Survivor: `new VLRecentListItem(s2, s6, s3, view)` — **48-byte
   object** (@0x4c75bc).
7. After the loop: `view->setCurrentItem(view->firstChild())` (slot 151).
8. The ASSERT warnings the vendor carries decode exactly:
   `qWarning("ASSERT: \"%s\" in %s (%d)", "i <= nodes"|"it.node != node",
   "/home/1500/source/np1500_sdk/qt-2.3.10/include/qvaluelist.h",
   284|226)` — the **vendor SDK build path confirmed again** + the
   qvaluelist.h line numbers (asserts ON in the vendor build; our
   asserts-enabled build reproduces the same warnings from the same
   header).
9. Pending register detail: which of the three stored strings is the
   path (s2 = the QFile'd/contains-checked one — its node index within
   the 3-string item is pending).

### 15c. addRecentItemToList (0x4c4258, 5696 B) — skeleton

Pure **in-memory list manipulation**: operator==(QString,QString) ×3
(dedup comparisons), QValueList ASSERT-guarded indexing (the same
"i <= nodes"/"it.node != node" warnings), makeSharedNull paths
(QString null handling) — **no file I/O, no system() calls**. The list
persists via the framework dtor's saveRecentToFile (VLFrameInit
cleanup, round 2). Dedup field + the trim cap are register-level
pending.

### 15d. VLRecentListItem ctor (0x4cac54, 2764 B) — skeleton

QListViewItem(QListView*) base + _ZTV16VLRecentListItem store +
**QString operator= ×3** (the three members) + operator!=(QString,
char*) + **caption elision** (QFont/QFontMetrics/width/"..." — the same
pattern as NK2Dialog::resetCaption) + **"labsmall" via vleLoadPixmap**
(the item's icon!) + findRev(QChar)/left/right path manipulation +
QListViewItem::~QListViewItem. Anomalous strings in the body:
"tilde"/"Atilde"/"Aring"/"g"/"ng"/"ing"/"ring" — interpretation
pending (diacritic-name fragments? icon variants?). 48-byte object
(§15b.6).

### 15e. Code state

vlmainwnd.cpp loadRecent promoted to instruction-level (fidelity list
updated in vlmainwnd.{h,cpp}); only initUI + procRecentClicked remain
call-flow-level. Build green; qemu gate intact (exit 2 + banner).

### 15f. ADDENDUM: VLRecentListItem ctor detail + functional upgrade (opie-vendor 7f9e80118)

- The "tilde"/"Atilde"/"Aring"/"lde"/"ilde" strings from §15d were
  **anchor-tracker artifacts** (addiu on non-anchor registers) — the
  ctor's real strings: "" (empty-check), "..." (elision), **"labsmall"
  → vleLoadPixmap** (the item icon @0x4cb020).
- The findRev block (@0x4cb13c-0x4cb230) decodes as **path→name
  derivation**: `findRev('/', -1, 1)` + `right(memberLen - pos - 1)`,
  then `findRev('.', -1, 1)` + `left(dotPos)` — stripping directory +
  extension from the path string (members read from +36; QStringData
  len @+12).
- **Code**: VLRecentListItem upgraded to a functional partial — real
  `QListViewItem` base (auto-inserts into the view) + the three QString
  members (m_str1 = +36 = path, m_str2, m_str3); the elision/icon/
  derivation work documented in-file as pending the register pass.
  loadRecent's `new VLRecentListItem(...)` now builds genuine view
  items. 48-B object = QListViewItem base + 3×QString ✓.

## 16. Round 4 (2026-12-16): the VLMainWnd suite completes — all bodies instruction-level (opie-vendor d5b3c9c21 / d611c67e7 / 0aac9097e / fc28128fe)

### 16a. addRecentItemToList (0x4c4258, 5696 B) — the MRU writer

Every repeated new(12)/link block = gcc inlining QValueList template
code from qvaluelist.h: **detach() = `if (sh->count > 1) { sh->deref();
sh = new QValueListPrivate<T>(*sh); }`** with the copy-ctor inlined
(new private count=1, new sentinel Node with shared-null data + ref++,
insert(i,*b++) per element); gcc dropped deref's dead delete branch
(count >= 2 → post-decrement >= 1). Semantics:

1. itemCount = sh->nodes/3 (0xaaaaaaab magic; 3 QStrings/item), <= 0 skips.
2. Dedup scan: list[i*3]==p3 && list[i*3+1]==p2 && list[i*3+2]==p1
   (operator[] = detach + at(j), "i <= nodes" ASSERT @284).
3. Triple match → remove the item node-by-node: 3× list.remove(at(i*3))
   with counter @sp+28 (each removal shifts the list so at(i*3) hits
   the next field; "it.node != node" ASSERT @226; QStringData
   deleteSelf when ref→0 and not the shared null).
4. Append p3, p2, p1 (each append = detach() + end()'s own detach() —
   the paired consecutive detach checks — + insert(end(),x)). Item
   layout in the list: **[p3, p2, p1]**.
5. Trim cap: while (nodes >= 16) remove(begin()) — **15 nodes = 5
   items**, MRU at the end, oldest evicted from the front.

The list global = vlfile.cpp's s_recentList (0x647e44, unnamed .bss
between gs_flashHelp and g_nodeTagList; getRecentList @0x4c26a0 = 24 B
return &s_recentList). Mangled _Z19addRecentItemToList7QStringS_S_
(by-value; caller constructs+destroys the temporaries). The
O(n²)-under-sharing detach-per-access quirk reproduces naturally.

### 16b. VLRecentListItem ctor (0x4cac54, 2764 B) — display name + icon

- QListViewItem(view) base; members default-init to the shared-null
  QString (ref ×3 via lazy [0x6467d4]), then m_str1/2/3 = s1/s2/s3.
- Display name: m_str3 when non-empty (operator!=(QString,"")
  @0x5cf380), else derived from the path:
  `name = m_str1.right(len - findRev('/',-1,1) - 1)` (dir stripped;
  the leading `name = m_str1` is a vendor dead assignment), then
  `name = name.left(name.findRev('.',-1,1))` (extension stripped —
  the second findRev runs on the right()-result).
- Elision to **101 px**: QFontMetrics(view's font — vendor copies the
  QFont at QListView+104 = QWidget::fnt, qwidget.h:585); char-
  accumulation loop while width("...")+width(res) < 101 (the
  overflow-causing char STAYS in res), then res += "...".
- **setText(1, name)** + **setPixmap(0, vleLoadPixmap("labsmall"))**
  — column layout: col 0 = icon, col 1 = display name.
- VENDOR QUIRK: those two calls are `lw t9,[got]; jalr t9` through
  GOT slots 0x645274/0x644a24 that are ZERO in file with no reloc and
  no writer anywhere — QListViewItem::setText/setPixmap are UND
  imports (dynsym 362/1100, present in the vendor libqte) the modified
  linker left WITHOUT indexed stubs (latent jump-to-zero or
  loader-pre-filled; unreachable behind the dead gate either way).
  FileIconItem's ctor @0x4dc728 uses the same slots (setText(0,
  name)), confirming targets. We emit plain calls (deviation:
  strictly correct).
- The QListViewItem::~QListViewItem call inside the ctor range
  (0x4cb524) = exception cleanup landing pad (exceptions ON, no
  typeinfos — consistent with §11).

### 16c. Item field roles RESOLVED + procRecentClicked (0x4c7c38, 4848 B)

Cross-referencing the ctor, addRecentItemToList's re-append and
VLPackage's construction source:

| offset | member   | list field | role |
|--------|----------|------------|------|
| +36    | m_str1   | [i*3+2]    | 试验文件 lab-file path (the QFile filter target) |
| +40    | m_str2   | [i*3+1]    | 数据包 package path (VLPackage's source) |
| +44    | m_str3   | [i*3]      | caption (display name when non-empty) |

→ **recent.cfg item layout [caption, pkg, labfile]**; the re-append
(p1,p2,p3)→[p3,p2,p1] is field-IDENTITY with the vendor's
(m_str1, m_str2, m_str3) call. **Corrects §15b**: the QFile'd string
is list[3k+2], not [3k+1]; loadRecent updated accordingly (ctor args
(labfile, pkg, caption)).

procRecentClicked flow: qDebug trace; !item → return; three member
copies; sd = isExistsSDCard(). pkg != "" branch: !sd &&
contains("/mnt/mmc",true) → message(tr(数据包文件不存在)) + loadRecent;
!QFile(pkg).exists() → same; pkg = new VLPackage(pkg) (76 B);
isValidPkg() != 0 → message(tr(VLPKG_ERROR_MSG[err])) + delete —
**NO loadRecent** (0x4c8380 → 0x4c7e94 skips it — corrects §12g);
success → labfile = pkg->m_strMountDir (vendor +52) + "/" + labfile,
QFile(pkg) dtor, **rejoin** the shared labfile check @0x4c7d34
(delay-slot s8 = sp+120). pkg == "" branch: !sd &&
contains("/mnt/mmc") → message(tr(试验文件不存在)) + loadRecent.
Shared !QFile(labfile).exists() → delete pkg first (@0x4c7d70
beqz s2) + message + loadRecent. Success @0x4c8468:
addRecentItemToList(original members) → codecForName("GBK") →
showMainWindow(fromUnicode(labfile).data()) (modal — the joined path
for pkg items) → loadRecent → if (pkg) delete (@0x4c8630) →
losetuploop() (@0x4c26b8, 140 B). VLPKG_ERROR_MSG[err] indexed
WITHOUT bounds check (sll err*4). Table @0x6444a0 (dynsym OBJECT,
size 20): {正常, 数据包文件不存在, 数据包格式错误, 未知错误} + NULL.

### 16d. initUI (0x4c8f28, 3572 B) — vtable-slot forensics + the macro codes

Slot identifications via the vendor libqte _ZTV* + .rel.dyn method
(same technique as §15a — reusable): QWidget[21] =
setBackgroundPixmap, [30] = setCaption, [37] = setFocusPolicy,
[49] = setGeometry — **all VIRTUAL in this Qt build**; QHeader[40] =
QWidget::hide; QListView[100] = QFrame::setFrameStyle, [113] =
setVScrollBarMode, [114] = setHScrollBarMode, [140] = addColumn,
[144] = setColumnWidth, [152] = setAllColumnsShowFocus, [153] =
setItemMargin, [155] = setSorting.

- m_pkgBrowser = 0 (+252 @0x4c8f70 — the CTORS do not zero it);
  setCaption(gs_Caption); window background
  setBackgroundPixmap(vleLoadPixmap("mainwndbackground")).
- Button loop (s7 = 40/95/150, stride 55, exit 205): names table
  {createnew, openall, flashhelp} @0x63c5b4 (.data.rel.ro), texts
  {创建新实验, 打开实验范例, 学习指引} @0x63c5c0; base/clk/gry
  function-scope null QStrings (ref ×3); clk += "_clk" (@0x5ccf34),
  gry += "_gry" (@0x5ccf40) behind a defensive isEmpty() guard;
  vleLoadPixmap(base/clk/gry) — **no ".png"** (vleLoadPixmap
  appends it); new(280) NK2SkinLabel(this, pm_norm, pm_clk, pm_gry,
  tr(text), 0) → +236/+240/+244 (new m_btn[3] members);
  setGeometry(15, 40+55i, 123, 35).
- **The "1"/"2" string prefixes are Qt 2.3's SIGNAL/SLOT macro
  codes** (qobjectdefs.h:102-107: SIGNAL(a)="2"a, SLOT(a)="1"a;
  qobject.cpp: `signal++ // skip member type code`,
  `membcode = member[0] - '0'`) — the moc-table strings (0x5d3c00+)
  are clean. Reconstruction uses the macros → byte-identical.
  (The earlier "numbered connect strings" mystery: resolved.)
- QListView(this, **0**) — 196 B, name = 0 ("mainwndbackground" is
  the background pixmap, not the object name — corrects §12g);
  setGeometry(160,72,130,100); header()->hide(); addColumn
  ("icon",-1)/("name",-1); setAllColumnsShowFocus(1);
  setH/VScrollBarMode(**AlwaysOff**=1 — {Auto=0,AlwaysOff=1,
  AlwaysOn=2}); setColumnWidth(0,10)/(1,100) — icon 10 px, name
  100 px; setSelectionMode(Single) (direct, non-virtual);
  setSorting(-1,1); setItemMargin(1); setFrameStyle(0); view's own
  setBackgroundPixmap("mainwndbackground").
- VENDOR QUIRK @0x4c974c: setFocusPolicy called with the VIEW
  POINTER ([this+248]) as the FocusPolicy argument — reproduced with
  the cast (runtime value = heap address, bit-masked; dead-gated).
- **Both** clicked(QListViewItem *) AND returnPressed
  (QListViewItem *) connect → procRecentClicked (@0x4c9764/0x4c9784,
  same a3 string @0x5cf6a8) — corrects §12g. The signal strings
  carry the source's spaces ("clicked(QListViewItem *)").
- loadRecent() closes initUI.

### 16e. ctor2's deferred direct-load — the procDirectLoadFile connection

procDirectLoadFile had NO connect anywhere: it fires via
**QTimer::singleShot(0, this, SLOT(procDirectLoadFile()))** in
ctor2 (path ctor) @0x4c9e9c — `if (m_path != "")`, a0 = 0 from the
branch delay slot; "1procDirectLoadFile()" @0x5cf6ec is referenced
only there + the C2 mirror @0x4ca164 (the vendor's C2 = 704-B local
duplicate of C1, link-dropped from dynsym). ctor1 = base +
m_path = "" + initUI (no singleShot — constant-folded; the check's
absence is indistinguishable from folding). ctor2 = base +
m_path = gbk->toUnicode(path) + initUI + the singleShot. NK2DialogC2
= _ZN9NK2DialogC2EP7QWidgetPKcjbj @0x43b1ec ✓ (round-3a signature
re-confirmed).

### 16f. Code state

VLMainWnd: **every body instruction-level**. New members m_btn[3]
(+236/240/244). VLPackage partial gains m_strMountDir (+52).
vldeps: VLRecentListItem ctor implemented; addRecentItemToList
implemented (vlfree.cpp). Build green; qemu gate intact (exit 2 +
19 side-effect lines + banner) on every commit. Next: the
dependency-class rounds — VLPackage (ctor 728 B / isValidPkg 136 B /
D1 696 B + mountISO/umountISO + the node-list methods), then
NK2MessageBox, VLFileBrowser, VLPkgBrowser.

## 17. Round 4b (2026-12-16): VLPackage — layout resolved, core lifecycle instruction-level (opie-vendor 43324c455)

### 17a. The 76-byte layout

| off | member | set by | notes |
|-----|--------|--------|-------|
| +0  | QString m_strPath | ctor operator=(path) | the package file path |
| +4  | tagPackag m_tag (48 B) | tagPackag() | 12 QStrings — vendor WEAK inline ctor @0x4d91e8 (1856 B: 12× null-init + 12× operator=("") → shared-null state) / dtor @0x4d8868 (1712 B) |
| +16 | (tagPackag+12) subject | parseInfo 'subject' → QDomElement::text() | |
| +36 | (tagPackag+32) module | parseInfo 'module' → attribute("code") | isValidPkg compares with gs_PackageFlag = **"dx"** (电学); **never destroyed** (vendor leak quirk) |
| +52 | QString m_strMountDir | mountISO assembly | procRecentClicked joins mountDir + "/" + labfile |
| +56 | QDomDocument* m_pContentDoc | getItemListByNode: new(8) + QDomDocument("content") | |
| +60 | QDomDocument* m_pInfoDoc | parseInfo: QDomDocument("info") | |
| +64 | QDomDocument* m_pTagDoc | parseTagConfig: QDomDocument("taginfo") | |
| +68 | int m_errCache | isValidPkg | |
| +72 | FILE* m_file | ctor fopen(path_gbk, "rb") when valid | dtor fclose |

QDomDocument verified polymorphic in this Qt (vendor libqte
_ZTV12QDomDocument: vtable[0] = D1Ev, **[1] = D0Ev = the DELETING
dtor** — so the VLPackage dtor's `lw v0,0(p); lw t9,4(v0); jalr`
sequence = plain `delete` semantics, each pointer nulled after; no
leak, no quirk). QDomDocument = 8-byte object (thin wrapper).

### 17b. Core methods

- **ctor @0x4d77c8 (728 B)**: m_strPath = path; readPackageInfo()
  (@0x4d7884); if (isValidPkg() == 0) m_file = fopen(gbk->fromUnicode
  (m_strPath).data(), "rb") (@0x4d78dc-0x4d7930 — fromUnicode's arg is
  `this` = &first-member); invalid → m_file stays NULL. Tail 0x4d7994+
  = exception-cleanup landing pad (tagPackag/path dtors + _Unwind).
- **isValidPkg @0x4d0620 (136 B)** — the delay-slot trick: `li v0,2`
  sits in the `bnez` delay slot (executes on BOTH paths, overwriting
  operator!='s 1 before the store at 0x4d0698):
  `if (m_errCache) return m_errCache; if (module != gs_PackageFlag)
  m_errCache = 2; return m_errCache;` — error 2 = 数据包格式错误
  (VLPKG_ERROR_MSG[2] ✓). The cache short-circuit explains the
  beqz-early-return shape.
- **umountISO @0x4d06a8 (196 B)**: fromUnicode(m_strMountDir) →
  `sprintf(buf, "umount %s ", ba.data())` (@0x5cf9f0 — trailing space
  verbatim) → `system(buf)`.
- **D1 @0x4d076c (696 B)**: **[zero GOT slot 0x644d9c](&g_nodeTagList)
  — VENDOR QUIRK #2**: unresolved import (value zero in file, no
  reloc, no writer in the binary, 99 read sites — setText/setPixmap
  quirk class) with a0 = &g_nodeTagList (0x647e70, 32-B .bss object);
  semantically a node-tag-list reset; parseTagConfig also references
  g_nodeTagList (@0x4d3160 early = clear-before-reparse, @0x4d3544).
  Then: delete ×3 QDomDocuments (nulled), fclose(m_file)+null,
  **umountISO() UNCONDITIONALLY** (@0x4d0858), member destruction
  order mountDir → tagPackag → path ✓.

### 17c. The five content methods — skeletons (rounds pending)

- **mountISO @0x4d2bb8 (1324 B)**: mount-dir path assembly (copy ctor
  + fromLatin1("/") + operator+= ×2) → QFileInfo.exists gate → 2×
  GBK fromUnicode → `sprintf("mount -t iso9660 \"%s\" %s -o loop ",
  src, dst)` (@0x5cfa24) → `printf("[%s:%d]%s\n",
  "../vlpublic/pkgbrowser/vlpackage.cpp", LINE, …)` (source path
  re-confirmed!) → system() → on failure: `puts("mount error")`
  (@0x5cfa7c) + umount ROLLBACK (second fromUnicode + sprintf
  "umount %s " + system).
- **readPackageInfo @0x4d70f4 (1748 B)**: contains("/mnt/mmc")
  gate (@0x5cfd20) → QFileInfo.exists → memset → QFileInfo::size() +
  lastModified()×4 → QTime hour/min/sec/msec →
  `sprintf("%d_%02d%02d%02d%03d")` (@0x5cfb80) — a size/timestamp
  cache-key string → QString assembly + latin1().
- **parseInfo @0x4d5940 (6068 B)**: info.xml — fopen "rb", tags
  root/ver/name/info/stage/**subject**(→text→obj+16)/data_size/
  index_size/publisher/code/**module**(→attribute("code")→obj+36)/
  tags_type; QDomDocument("info") → obj+60.
- **parseTagConfig @0x4d30e4 (7284 B)**: config.xml — tags
  taginfo/ver/taglist/tags/type/tag/detail/'true'; error literals
  'Error: parse config.xml failed' (@0x5cfa90) / 'Error: open
  config.xml failed' (@0x5cfab0); g_nodeTagList interactions;
  QDomDocument("taginfo") → obj+64.
- **getItemListByNode @0x4d4d58 (3048 B)**: the content tree —
  grade/chapter/section/item/content tags; QDomDocument("content") →
  obj+56; fills QList<VLNodeItem>&.

### 17d. Code state + export delta

vldeps: tagPackag partial (inline weak ctor/dtor — matches the
vendor's WEAK linkage), VLNodeItem partial (5 exports, stub bodies),
VLPackage full member layout + 4 implemented methods + 5 documented
stubs. Export delta vs vendor: tagPackag + VLNodeItem **exact**;
VLPackage carries only the known C2/D2 vendor-link-drop extras.
Build green; qemu gate intact (exit 2 + banner).

### 17e. ADDENDUM: mountISO + readPackageInfo instruction-level (opie-vendor f7bf7e437)

- **mountISO @0x4d2bb8**: infoPath = m_strMountDir + fromLatin1("/") +
  PACK_CONFIG_INFO_NAME ("info.xml") → exists → return (already
  mounted); else: fromUnicode(m_strPath — vendor passes `this` =
  &first-member) + a SECOND codecForName + fromUnicode(m_strMountDir)
  → `sprintf("mount -t iso9660 \"%s\" %s -o loop ")` @0x5cfa24 →
  `printf("[%s:%d]%s\n", "../vlpublic/pkgbrowser/vlpackage.cpp", 609,
  buf)` — **LINE 609** → `system(buf) == -1` ONLY (spawn failure —
  not exit status; quirk) → puts("mount error") + THIRD codecForName
  re-conversion + `sprintf("umount %s ")` + system rollback.
- **readPackageInfo @0x4d70f4**: errCache short-circuit @0x4d7128 →
  `!isExistsSDCard() && m_strPath.contains("/mnt/mmc", true)` →
  errCache = **1 (数据包文件不存在** — SD package, no card) →
  `!QFileInfo(m_strPath).exists()` → errCache = 1 → tsbuf[256] zeroed
  (vendor: leading rodata-zero byte + memset 255) →
  `sprintf("%d_%02d%02d%02d%03d" @0x5cfb80, fi.size(),
  lastModified().time().hour/minute/second/msec)` — FOUR
  lastModified() calls, one temporary per field; the vendor's
  [sret+8] extraction matches QDateTime = {QDate d; QTime t} with
  t@+8 (QDate carries a vptr — virtual monthName/dayName). →
  `m_strMountDir = gs_isonode ("/mnt/vleiso/") += QString(tsbuf)` →
  `sprintf("mkdir -p %s", m_strMountDir.latin1())` + system →
  **mountISO() @0x4d7428** → infoPath = mountDir+"/"+info.xml;
  QFileInfo.exists result **DISCARDED** (both paths merge at parseInfo;
  the `li v0,2` sits in the beqz delay slot — dead; quirk
  reproduced) → parseInfo() + parseTagConfig() @0x4d7580/0x4d7598 →
  success return unspecified (v0 clobbered by the dtor chain; no
  caller checks — the ctor validates via isValidPkg).
- **The mount-dir scheme closes the loop**: each package gets its own
  /mnt/vleiso/<size>_<hhmmssmmm>; losetuploop() (vlfile.cpp, round 2)
  umounts/rm -rf/mkdir -p /mnt/vleiso/* at teardown. Error codes
  confirmed: 1 = 数据包文件不存在 (SD-no-card / file-missing), 2 =
  数据包格式错误 (module != "dx").

### 17f. ADDENDUM: parseInfo instruction-level + tagPackag typed (opie-vendor 2b60c6f02)

- **parseInfo @0x4d5940 (6068 B)**: execution order (linear layout
  scrambled — the doc-creation block @0x4d6068 jumps BACK to the fopen
  region @0x4d5a98): `m_pInfoDoc = new QDomDocument("info")` →
  infoPath = mountDir+"/"+info.xml → fopen(GBK, "rb") (null → cleanup)
  → whole-file read: fseek(END)/ftell/SEEK_SET, **new char[size+1]**
  (the `addiu a0,s1,1` DELAY-SLOT a0 trick — visible to the callee),
  fread(buf,1,size,f), **buf[size]=0** NUL-term @0x4d5b9c, fclose →
  fromUtf8 (content is UTF-8 — GBK is paths-only) → setContent →
  delete[] → documentElement → tagName=="root" →
  `ver = root.attribute("ver")` + child dispatch (firstChild/isNull/
  toElement/nextSibling loop):
  - name/stage/subject → text() → tagPackag +4/+8/+12
  - data_size/index_size → text().toInt(**0, 10**) (null bool*, base
    10 verified) → +16/+20 (raw int stores `sw v0,20(s4)`)
  - publisher/module/tags_type → attribute("code") + attribute("name")
    pairs → +24/+28, +32/+36, +40/+44 (the +32/+40/+48 blocks are
    continuations of the same element handlers — each element carries
    TWO attributes)
  - 'grade' @0x5cfb18 appears at 0x4d689c in the cleanup region with
    no member destination — dispatch tail pending.
- **tagPackag typed**: 10 QStrings + 2 ints = 48 B (the ctor's 10×
  operator=("") matches exactly — the earlier "12 QStrings" count was
  wrong). Members: ver/name/stage/subject/data_size/index_size/
  publisher_code/publisher_name/module/module_name/tags_type_code/
  tags_type_name. **module = <module code="..">** — the "dx" field
  isValidPkg checks.
- The info.xml shape: `<root ver="..."><name/><stage/><subject/>
  <data_size/><index_size/><publisher code name/><module code name/>
  <tags_type code name/>…</root>`.

### 17g. ADDENDUM: zero-slot #2 RESOLVED — the QList::clear thunk family + loadDefaultTag

The zero GOT slot 0x644d9c (99 read sites, no writer/reloc) is the
shared tail-call target of the **QList<T>::clear() thunk family**:
e.g. `_ZN5QListI7QObjectE5clearEv` @0x45ff78 =
`lw t9,[0x644d9c]; jr t9` (28-byte thunks — the exported
QList<VLNodeItem>::clear() @0x4dc48c is one too). The slot's target
is zero in file with no reloc — the vendor linker failed to resolve
the shared clear body (same failure mode as setText/setPixmap slots
0x645274/0x644a24: latent jump-to-zero or vendor-loader-pre-filled;
all paths dead-gated). The two REAL call sites through it:
VLPackage's D1 and parseTagConfig's entry, both with a0 =
**&g_nodeTagList** (0x647e70, 32-B .bss OBJECT).

parseTagConfig's entry block (@0x4d3160): `g_nodeTagList.byte@+4 = 1`
(sb) THEN clear() — a flag set + list reset before reparse. Second
reference (@0x4d3544): `if (g_nodeTagList.@+24 == 0)
loadDefaultTag();` — slot 0x644dac RESOLVES to **loadDefaultTag()
@0x4d2254 (1432 B, no params — the a0 is ignored)**: when the tag
list carries no entries, the default tags load. g_nodeTagList's exact
type stays open (QList-family candidate: 32 B; the +4 byte + +24
field don't match a plain QGList public layout — the VLNodeItem/
loadDefaultTag rounds will pin it down).

**loadDefaultTag()** joins the pending-rounds checklist (1432 B,
exported GLOBAL, near parseTagConfig in the 0x4d2xxx region).

### 17h. ADDENDUM: parseTagConfig structure (opie-vendor — vldeps.h skeleton commit)

The config.xml shape + full call structure decoded (7284 B):

```
entry:  g_nodeTagList.byte@+4 = 1 (sb); [zero slot](clear)(&g_nodeTagList)
        configPath = m_strMountDir + "/" + PACK_CONFIG_TAG_NAME ("config.xml")
        f = fopen(GBK(configPath), "rb")
        if (!f) { puts("Error: open config.xml failed"); loadDefaultTag(); return; }
        whole-file read (fseek/ftell/new[]/fread/fclose — parseInfo pattern)
        m_pTagDoc = new QDomDocument("taginfo") (+64)   [scrambled order]
        xml = fromUtf8(buf, size); m_pTagDoc->setContent(xml); delete[] buf
        root = documentElement()
        if (root.tagName() != "root") { puts("Error: parse config.xml failed");
                                        loadDefaultTag(); return; }
        if (g_nodeTagList.@+24 == 0) loadDefaultTag();
        ver = root.attribute("ver")
        <taglist> search loop (firstChild/isNull/toElement/nextSibling):
          <tags type=".."> loop:   type = attribute("type")
            <tag> loop:            detail = attribute("detail")
                                   if (detail == "true") …
                                   code/name/index/detail = attribute(...)
                                   → operator= ×4 (VLNodeItem fields — pending)
                                   [slot 0x64631C](&g_nodeTagList, item)  per tag
```

XML shape: `<root ver=".."><taglist><tags type=".."><tag detail code
index name/>…</tags></taglist></root>`. Both error paths funnel
through loadDefaultTag() — the default-tag fallback is the safety net
for every config failure. loadDefaultTag @0x4d2254 (1432 B) joins the
pending checklist with getItemListByNode/VLNodeItem/PKGIconViewItem/
FileIconItem/VLFileBrowser/VLPkgBrowser/VLInstructor.

## 18. Round 4f/4g (2026-12-16): VLNodeItem + g_nodeTagList/loadDefaultTag + getItemListByNode skeleton (opie-vendor ed625fc22 / 00a60c52d / b01c8b891)

### 18a. VLNodeItem — layout + ctors/dtor/setNode instruction-level

Layout: **+0 QDomNode m_node** (constructed IN PLACE at `this` — the
vendor calls QDomNode::QDomNode(this)), **+8/+12/+16 QStrings** = 16 B:

- **VLNodeItem()** @0x4d0cdc (664 B): members = "" (null-init ×3 via
  the lazy global + operator=(const char*, "") ×3).
- **VLNodeItem(QDomNode&)** @0x4d1d9c (604 B): m_node = node +
  members stay **NULL** — no "" assignment (vendor asymmetry vs the
  default ctor — reproduced).
- **~VLNodeItem** @0x4d120c (640 B): **qDebug("~VLNodeItem") trace**
  (@0x5cf9fc — the vendor traces every node destruction) + the three
  QStrings + ~QDomNode tail call.
- **setNode** @0x4d148c (1680 B): m_node = node; isNull → the
  vendor's **no-op pair** (VLNodeItem construct+destruct of a stack
  local @0x4d1798 — only observable via the dtor trace; reproduced
  literally); else tagName → +8, attribute("name") → +12, and +16 =
  attribute("dms_id") when tagName == "item" (compared via the STORED
  member) else attribute("dir").
- **dirPath** @0x4d7d78 (2444 B): ancestor dir-path builder —
  parentNode() walk upward, prepend attribute("dir") + "/" per level,
  "root"-terminated, "item"-special-cased at the head; skeleton
  documented, body pending.

### 18b. g_nodeTagList = QList<VLTagItem> + loadDefaultTag + DEFAULT_TAG

- **g_nodeTagList** (vendor .bss 0x647e70, size 32) = **QList<T>** —
  QList adds nothing to QGList: {vptr@0, **del_item@4**, firstNode@8,
  lastNode@12, curNode@16, curIndex@20, **numNodes@24**, iterators@28}
  = exactly 32 B. The vendor's call sites all resolve through
  QList's PUBLIC inline wrappers: clear() → QGList::clear (UND import
  193; the vendor linker anomalously routed it through the **zero GOT
  slot 0x644d9c** — quirk #2's real identity: the weak
  QList<QObject*>::clear @0x45ff78 and the QList<VLNodeItem>::clear
  @0x4dc48c 28-B thunks are the same family — `lw t9,[slot]; jr t9`);
  **append(const T\*) → QGList::append(void\*)** (the vendor's stub
  call — QList<T> appends POINTERS in Qt 2.3!); count() inlined from
  numNodes@+24; setAutoDelete public (QCollection).
- **parseTagConfig's entry `sb 1,4(v1)` = the inlined
  setAutoDelete(TRUE)** (del_item = ownership of the heap items);
  its @0x4d354c check = **count() == 0 → loadDefaultTag()**.
- **VLTagItem** — the 16-B heap item (NOT VLNodeItem: loadDefaultTag
  inlines FOUR QString null-inits at +0/+4/+8/+12 — no QDomNode ctor):
  {code, name, f8 = tr("true"), f12 = tr("true")} — working names,
  consumer rounds finalize.
- **loadDefaultTag** @0x4d2254 (1432 B, GLOBAL): clear → 6 iterations:
  new(16) item, code = **QObject::tr**(DEFAULT_TAG[2i]), name =
  QObject::tr(DEFAULT_TAG[2i+1]), f8/f12 = QObject::tr("true") (the tr
  context is QObject itself), QGList::append.
- **DEFAULT_TAG** — vendor .data 0x6444b4 (= right after
  VLPKG_ERROR_MSG), 48 B = 12 ptrs = the 实验默认标签 {symd/实验目的,
  syqc/实验器材, sybz/实验步骤, xgzs/相关知识, tblx/同步练习,
  dyjh/答疑解惑} — GBK byte-exact from 0x5cfba4-0x5cfc10.
- VLPKG_ERROR_MSG declaration switched to a non-const array → .data
  like the vendor's (was .rodata — section-fidelity fix).

### 18c. getItemListByNode (0x4d4d58, 3048 B) — structure only

(1) isNull-guarded child loop @0x4d4da0: new VLNodeItem(child) via the
QDomNode-ctor slot @0x4d4e1c → append to the QList<VLNodeItem>& param
→ nextSibling; tail branches back (@0x4d55b4 = recursion/iteration).
(2) tagName dispatch chain grade/chapter/section/item
@0x4d4f4c-0x4d4fb0. (3) documentElement() + node.setNode()
@0x4d5010/0x4d502c. (4) contentPath assembly + m_pContentDoc = new
QDomDocument("content") (+56) @0x4d51ac + fopen(GBK,"rb") whole-file
read (new char[size+1] pattern) + fromUtf8 + setContent. (5) cleanup +
loop-back. Body pending — the recursion reads best with the
VLFileBrowser round.

### 18d. Code state

VLMainWnd: 100% instruction-level. VLPackage: 7/9 methods implemented
(all but parseTagConfig/getItemListByNode bodies — structures
documented), VLNodeItem 4/5 + loadDefaultTag + the tag-list globals.
Export delta clean (loadDefaultTag/DEFAULT_TAG/g_nodeTagList present;
known C2/D2 link-drop extras only). Build green; qemu gate intact
(exit 2 + banner) on every commit. Next: getItemListByNode body +
parseTagConfig body (with the VLFileBrowser round), then NK2MessageBox
→ VLPkgBrowser → PKGIconViewItem/FileIconItem → VLInstructor.

## 19. Round 4g++ (2026-12-16): NK2MessageBox static family decoded (opie-vendor 9965e4b70)

- **message @0x441460 (388 B)**: `btn = button.isEmpty() (data len@+12
  check) ? NK2MessageBox::tr("OK") : button` →
  **information(parent, caption, text, btn, null, null, 0, -1)** — the
  name param is DISCARDED. The per-class tr symbols (NK2MessageBox::tr
  @0x5af698, VLMainWnd::tr @0x5c05d4 — 92 B each) take the destination
  buffer in a0 (sret pattern — no store between the jalr and the next
  use).
- **information @0x441270 / warning @0x441204 (108 B twins)**: tail
  into the **LOCAL common impl @0x440DF4** (right after C1 — the call
  = [0x644704] = 0x440000 page anchor + addiu 0xDF4; the
  0x644700/04/08 slot trio = 0x5d0000/0x440000/0x450000 page anchors)
  with **a1 = TYPE CODE (information=1, warning=2)**; the 9th arg slot
  reads one past the parameter area (vendor sloppiness — the callee
  ignores it). The common impl builds + shows the box (len@+12 checks).
- **query @0x4412dc (388 B)** — the third static (message-shaped).
- **The class**: NK2MessageBox is a full QObject dialog — ctor @0x440b34
  (704 B — (QString const&, QString const&, Icon, int, int, int,
  QWidget*, char const*, bool, uint)), D0/D1, init(int,int,int)
  @0x43fd50 (3556 B), standardIcon(Icon, Qt::GUIStyle) @0x43f308
  (1520 B), setText/setIcon/setBackgroundColor/setBackgroundPixmap,
  key/mouse/resize handlers, staticMetaObject @0x5af504, tr @0x5af698.
  Full round pending — the common impl needs the ctor + show machinery.

### Session state (round 4 complete segment)

VLMainWnd 100% instruction-level; VLPackage 7/9 methods implemented +
both remaining bodies structured; VLNodeItem 4/5; g_nodeTagList/
DEFAULT_TAG/loadDefaultTag done; NK2MessageBox statics decoded.
Commits: opie-vendor d5b3c9c21/d611c67e7/0aac9097e/fc28128fe/
43324c455/f7bf7e437/2b60c6f02/a4df6317d/ed625fc22/00a60c52d/
b01c8b891/9965e4b70; np1501 0dece60/d84ca23/c138754/b1144a4/c16f3fc/
166b76b/5c666b6 + this. Build green; qemu gate intact throughout;
nothing pushed. Next: the NK2MessageBox class round (ctor/init/
standardIcon/common impl + the three statics' bodies), then
VLFileBrowser/VLPkgBrowser (which light up getItemListByNode/
parseTagConfig bodies), PKGIconViewItem/FileIconItem, VLInstructor.

## 20. Round 4h (2026-12-16): NK2MessageBox common impl @0x440DF4 — partial decode (opie-vendor 11b9ae06f)

The 1040-B common impl behind information/warning, decoded so far:

- **the box object = new(188)** (@0x440ecc) — NK2MessageBox is a
  188-byte QDialog descendant; **QDialog::exec** @0x441034 (modal);
  delete @0x441170.
- **vendor source path: `../nk2public/src/nk2messagebox.cpp`**
  (@0x5cb5f8) + **qt_check_pointer(bool, path, LINE)** — the nk2
  public-source layout joins vlpublic (vlmainwnd.cpp/vlpackage.cpp).
- **button-slot selection**: Q3.len/Q4.len (data len@+12) → 3-entry
  flag array {(Q3.len>0), (Q4.len>0)*2, 0} @sp+60 + a 3-iteration
  loop comparing the flags against i2 and X (branches @0x4410c4/
  0x4410d8).
- **the type-punned i1**: warning/information's mangled `int` 6th/7th
  args are **QString\*** at real call sites — the common impl derefs
  i1 ([[i1]+12] = len; non-empty → alternate layout @0x441098).
  Verified at VLNoteEdit::saveData @0x46aaf0: the call passes the
  [0x6451bc] shared-null value for Q4/i1 and **parks -1 in the EXTRA
  stack slot** — which warning/information then read (their own
  incoming sp+84) as the common impl's 9th (X) arg. The -1 is
  intentional, not sloppiness.
- "OK" @0x5cb7a0 + "information" @0x5cb794 (the objectName for the
  new'd box).
- ~90 warning + ~25 message + ~8 information call sites across the
  binary (the box is the app's universal feedback channel).

Class-round scope (next): C1 @0x440b34 (704 B — (QString const&,
QString const&, Icon, int, int, int, QWidget*, char const*, bool,
uint)), init(int,int,int) @0x43fd50 (3556 B), standardIcon(Icon,
Qt::GUIStyle) @0x43f308 (1520 B), setText/setIcon/setBackground*/
key/mouse/resize, staticMetaObject @0x5af504, tr @0x5af698, query
@0x4412dc, D0/D1 — plus the common impl's remainder (button layout,
exec result handling). The Icon enum values (information=1,
warning=2) suggest Icon{...} ordering shared with standardIcon.

## 21. Round 5a (2026-12-16): NK2MessageBox class round + TWO toolchain discoveries (opie-vendor b1f0efafc)

### 21a. The vendor PLT/resolver scheme (qemu -g + sdbbp-at-main + gdbstub probe)

The .got (0x6446f0-0x6479fc) has **NO relocations at all** — yet every
import resolves. Mechanism (verified empirically):

- **DT_PLTGOT = 0x6446f0**; [0x6446f0] = the resolver, filled by
  ld.so at load (probe: 0x2b2bba50 inside ld-2.3.6.so).
- Each .MIPS.stubs entry = `lw t9,[resolver]; move t7,ra; li t8,SYMID;
  jalr resolver` — a **unique symbol id in t8**. The resolver fills
  the GOT **EAGERLY at load time** (probe at main: every slot already
  resolved, including symbols never called before main).
- File-zero slots are NOT broken — they are pre-resolution state.
  The probe method: copy the binary, patch main's first word with
  sdbbp (0x0000000D), run `qemu-mipsel -g PORT`, minimal GDB RSP
  client (qemu 10 dropped `-gdb`; the option is `-g`; Z0 software
  breakpoints do NOT trap in qemu-user — sdbbp works).
- **Slot identities resolved** (runtime addresses → libqte
  symtab): [0x6451bc] = **&QString::null** (libqte .bss 0x5432d4),
  [0x6467d4] = **&QString::shared_null** (0x5432d0), [0x645710] =
  **&qApp** (0x543f60), [0x645f60] = **&QApplication::main_widget**
  (0x543f84), [0x644d30] = **&Qt::arrowCursor** (libqte .data
  0x525600), [0x64509c] = **QWidget::setCaption(QString const&)**
  (libqte 0x1dbc04), [0x646844] = **QWidget::setIcon(QPixmap const&)**
  (0x1dcc48), [0x647730] = **QWidget::setBackgroundPixmap**. The
  round-4 "shared-null QString"/"lazy null slot" readings are
  CONFIRMED at pointer level: every [[P]+12] deref in the common impl
  is valid (QString::null's data = shared_null, len@+12 = 0).
- The GOT layout: [0x6446f0] resolver, [0x6446f4] link_map, then
  MIPS_LOCAL_GOTNO=101 anchor words (0x430000/0x640000/0x5d0000/
  0x440000/0x450000... page anchors for local calls), then the
  function slots (2380 static local addrs, 571 resolver-filled).

### 21b. The +16 stack-argument convention

This whole toolchain (VLE + vendor libqte/libqpe) shifts stack
arguments by **+16**: the 5th arg lives at in_sp+16, not in_sp+0.
Verified three ways: bitBlt caller writes sp+16..+36 and libqte
bitBlt reads in_sp+16..; NK2MessageBox C1 reads its QWidget* at
in_sp+28 per its 7-stack-arg prototype; **the reconstruction
toolchain (mipseltools-gcc412) uses the SAME convention** (`.frame
args=24` for a 2-stack-arg function = 16 pad + 8). So reconstructed
calls interoperate with the vendor libraries both ways — no shims
needed for bitBlt/qDrawShadePanel-class calls in future rounds.
Consequence for reading vendor code: a function's Nth stack arg sits
at in_sp+16+4(N-5); "extra slot" reads (the warning/information X
word) are simply args past the declared prototype.

### 21c. NK2MessageBox class — implemented (nk2messagebox.{h,cpp})

Vendor map: C1 @0x440b34 (704 B), C2 @0x442000 (448 B), D0 @0x43f140
(208)/D1 @0x43f210 (188), init @0x43fd50 (3556), standardIcon
@0x43f308 (1520), setText @0x43e2f4 (32), setIcon(QPixmap) @0x43e608
(28 = PURE TAIL to base — not reproduced; base virtual serves vtable
slot 31), setIconPixmap @0x43e624 (80), setIcon(Icon) @0x43f8f8
(212), setButtonText @0x43ebf4 (164), indexOf @0x43e290 (100),
setBackgroundColor @0x43e550 (120), setBackgroundPixmap @0x43e4d8
(120), resizeButtons @0x43e674 (324), adjustSize @0x43e7b8 (1084),
buttonClicked @0x43e33c (120), setCloseTime @0x43e3bc (24),
keyPress @0x43f078 (200), mousePress @0x43f2cc (60), resizeEvent
@0x43ed54 (804), query @0x4412dc (388), metaObj .bss 0x7653a0,
s_iCloseTime .data 0x6442c0, 2 secondary thunks @0x43dbc/0x43de0.

- **vtable** (_ZTV13NK2MessageBox @0x63d490, 468 B): standard Qt 2.3
  QWidget/QDialog table verified slot-by-slot vs libqte REL32s;
  slot 20/21 = local background setters, 26 = setCursor, 30 =
  setCaption, 31 = the setIcon tail, 100 = **QDialog::done(int)**,
  101-103 = accept/reject/setDefault. At _ZTV+432: a secondary
  vtable (7 slots, _ZThn36_ QPaintDevice virtuals: scanLine/
  bytesPerLine/graphicsContext/cmd/fontInf) with offset-to-top -36,
  stored at [this+36] — geometrically impossible MI (secondary inside
  the QDialog primary); NOT reproduced (documented).
- **Layout**: 188 B; +32 clicked-widget (base-region field reuse!),
  +168 text-widget ptr (its vtable[113]=setText, [21]=setBgPixmap,
  [20]=setBgColor), +172 button container {count@0, ids@236,
  widgets@264 — 7 slots each}.
- **buttonClicked**: scan widgets[i] == [this+32] → done(ids[i]) —
  the modal exec() result = the clicked button's id.
- **C1**: window flags (w & ~0x41)|0x190 when the caption is EMPTY
  (clears bits 0+6 — vendor quirk) else w|0x190; icon inheritance
  (parent, then QApplication::main_widget — the vendor's [[icon+12]+4]
  check == the patched QPixmap::isNull() "!data || data->w == 0");
  init(flags) → setCaption → setText → setIcon(Icon) →
  qApp->processEvents() → adjustSize() → **setFixedSize(205, 79)** →
  qApp->processEvents().
- **Common impl @0x440df4** (call-flow level): flags = {btn.len>0,
  d1.len>0 ? (d2.len>0 ? 1 : 2) : 0, 0}; loop `if flags[i] && i==sel1
  → flags[i] |= 256` (the +=512/a1-walk stores are dead); new box
  (objectName ALWAYS "information" @0x5cb794 — even for warning);
  setButtonText(1, btn-or-tr("OK")), (2, d1) if flags[1], (3, d2) if
  flags[2] — DEAD (always 0); setCursor(Qt::arrowCursor); exec() —
  result DISCARDED (void API); delete via D0. Deviation: the vendor's
  in-place tr("OK") write into the caller's QString (corrupts
  &QString::null on direct information/warning calls with an empty
  button — latent vendor bug) → local copy.
- **ODR quirk**: information/warning mangled 7-param
  (QWidget*,Q,Q,Q,Q,int,int) but every call site writes 4 stack words
  and the common impl reads 5 (detail2 as QString* type-punned
  through the int slot; sel2 one past the declaration). The
  reconstruction uses honest 8-param prototypes (…PS3_ii) with
  identical runtime values; the vlmainwnd warning call site updated
  to the 8-arg form (&QString::null, 0, -1).
- **query** = the detail-string variant of message:
  information(parent, caption, text, btn, detail, &null, 0, -1);
  name discarded (as in message).
- Skeletons pending the init round: init/standardIcon/adjustSize/
  resizeButtons/C2/D0/D1/events/setIconPixmap/setIcon(Icon)/
  background setters (patterns decoded; bodies documented in-file).

### 21d. Code state

Export delta: 26 NK2MessageBox symbols IDENTICAL; ours-only =
information/warning ODR twins + showBox (named common impl) + tr
2-arg + C2 pairs (known classes); vendor-only = the 7-param twins +
setIcon(QPixmap) tail. Imports: +2 (QGArray copy ctor,
QWidget::initMetaObject). NEEDED identical. Makefile: check target's
diffs now carry make's '-' prefix (a failing diff aborted the recipe
before the exports stage — the "empty files" mystery). Build green;
qemu gate exit 2 + banner, output identical to round 4.

Next: NK2MessageBox init (3556 B — the layout builder: text-widget
class, container type, button creation, the flags→layout mapping) +
standardIcon (1520 B — the Icon enum) → then VLFileBrowser
(@0x4dc2c8 ctor 432 B, loadItem @0x4da8e4 2656 B — lights up
parseTagConfig/getItemListByNode bodies + VLNodeItem dirPath) →
VLPkgBrowser/PKGIconViewItem/FileIconItem → VLInstructor.

## 22. Round 5b (2026-12-16): NK2MessageBox init() structure + the container layout verified (opie-vendor bdd083ef0)

### 22a. init(int,int,int) @0x43fd50 (3556 B) — decoded structure

1. **about-Qt global**: gate = [0x647a98] == 0 (@0x43fd94); build path
   @0x440674: new(4) QString ← shared_null → tr("<h3>About Qt</h3>...")
   (@0x5cb4b0 — the standard Trolltech about text) + .arg("2.3.10"
   @0x5cb5e8). **C2 @0x4422f4 reads the global and tails into
   setText** — C2 is the "about box" constructor.
2. **text label**: new(228) QLabel(this, "text", 0) → +168
   (qt_check_pointer line **729**); then vtable[110] =
   QLabel::setAlignment(**1057**).
3. **spec gate** (@0x43fe20 → 0x4404e0/0x4404e8): the trio is valid
   **iff f0 != 0 OR (f1 == 0 && f2 == 0)**; else
   qWarning("NK2MessageBox: Inconsistent button parameters") +
   f0 = f1 = f2 = 0.
4. **container**: new(**276**) @0x43fe54 → +172. The icon QLabel is
   **placement-constructed at container+8** (QLabel(this, "icon", 0),
   line 747). Layout VERIFIED field-by-field:
   count@0 (buttons created), [pad@4], QLabel icon@8..236 (228 B),
   specs@236 (f0/f1/f2), defIndex@248 (-1), escIndex@252 (-1),
   -1@256, -1@260, widgets@264 (3 ptrs) — 8+228+12+16+12 = 276 exact.
   **Spec encoding**: low 3 bits = button TYPE, 0x100 = default,
   0x200 = escape. The common impl's `flags[i] |= 256` = setting the
   default bit on button 0 (sel1 = 0) — the whole loop now makes
   sense.
5. **validation loop** (@0x43fed4): default bit → defIndex = i
   (@0x440564) else qWarning("...at most one default button");
   escape → escIndex (@0x44056c) else "...at most one escape button";
   type = spec & 7: 0 → clear specs[i]; valid → **specs[i] = type
   (NORMALISED — bits stripped, @0x440554)** + count++. Unresolved
   vendor reads (documented): [container+232+4i] (the embedded
   QLabel's last field for i=0!) → qWarning("...Inconsistent button
   parameters; button %d def..." @0x440630); "Invalid button
   specifier" (@0x4405a0) → specs[i] := 1 (@0x440590).
6. **button creation** (count != 0 → @0x43ffc8): text =
   **tr(labelTable[specs[i]])** — the table @0x63c320 (.data.rel.ro,
   no relocs — static .rodata strings) = {NULL, **OK, Cancel, Yes,
   No, Abort, Retry, Ignore**}; entries 9+ = 32x32 XPM icon art
   ("32 32 5 1", ". c None", ...). name = QCString::sprintf
   ("button%d", i+1); NMPushButton(text, this, name, 0) via new(184)
   = sizeof(NMPushButton) — **libnm's NMPushButton** (the
   noah-libs/libnm reconstruction's header; ctor @libnm 0x283a4);
   widgets[i] = btn; **connect(btn, SIGNAL(clicked()), this,
   SLOT(buttonClicked()))** — the macro-generated "2clicked()"/
   "1buttonClicked()" match the vendor strings @0x5cb764/0x5cb770
   exactly; Resource::loadPixmap("np1000/system/calibrate")
   (@0x4400d4/0x4400f4) → vtable[114]/[34] calls onto the button
   (@0x4405cc/0x440608 — exact roles pending). The vendor iterates
   the count; the gate guarantees specs[0] != 0 whenever any button
   exists → gaps only at the tail → a sparse 0..2 scan is
   behaviourally identical.
7. **post-creation** (@0x44026c): resizeButtons();
   **setFontPropagation(SameFont) + setPalettePropagation(SameFont)**
   (vtable[24]/[25](2) — the enum resolved: PropagationMode
   {NoChildren, AllChildren, SameFont = 2}); m_w180 = m_w176 = 0;
   text label setBackgroundOrigin(**ParentOrigin = 1**); container
   origin call pending.
8. **palette + background** (@0x4402e8-0x44044c): QPalette copy-ctor
   from [0x644f10] + setColor — sources pending;
   QString("bg_popup_large" @0x5cb784) → Resource::loadPixmap;
   qApp->processEvents() ×3 (@0x440350/0x440384/0x44044c — progressive
   paint).
9. **auto-close** (@0x44064c): [box+184] = v0 (sb @0x440650 — source
   pending) + **QTimer::singleShot(msec, this, SLOT(close()))**
   ("1close()" @0x5cb368; the msec source is set before @0x44064c —
   pending; s_iCloseTime is the plausible owner).

### 22b. Consequences for earlier readings

- **+168 = QLabel\*** (not an unknown widget): setText =
  QLabel::setText — **virtual in this build** (libqte _ZTV6QLabel
  slot 113 @0x52be0c) → the reconstruction's setText is now REAL.
  setBackgroundPixmap/Color = QLabel slots 21/20 = QWidget's (QLabel
  adds virtuals only from ~106 up) → the label legs are wired; the
  vendor's devirtualized base-on-box + container legs are documented
  deviations (a qualified base call would re-enter our override).
- **buttonClicked → QDialog::done(specs[i])** (vtable[100]): the
  modal exec() result = the clicked button's TYPE code (1-7).
- The members map completes: +168 QLabel*, +172 Nk2BtnCont*, +176
  int, +180 int, +184 uchar → 188 B total.

### 22c. Code state

nk2messagebox.{h,cpp}: C1 instruction-level; statics + common impl
call-flow-level; init call-flow-level with 4 documented PENDING
sources (palette [0x644f10], bg setter, singleShot msec, the +232+4i
check); setText/real; setButtonText/indexOf/buttonClicked/setCloseTime
instruction-level; skeletons: standardIcon (1520 B — the Icon enum),
adjustSize (1084), resizeButtons (324), resizeEvent (804), events,
setIconPixmap/setIcon(Icon), D0/D1, C2 (about-setText leg wired).
Makefile: INCPATH += noah-libs/libnm. Gate: exit 2 + banner, output
identical; export delta: +s_pAboutQt (vendor's 0x647a98 is unnamed
local); imports +2 (unchanged class).

Next: standardIcon (1520 B — the Icon enum + the pixmap sources) +
the pending init sources (palette/singleShot) → then VLFileBrowser
(@0x4dc2c8 ctor, loadItem @0x4da8e4 2656 B — lights up
parseTagConfig/getItemListByNode bodies + dirPath).

## 23. Round 5c (2026-12-16): standardIcon — the icon art, the Icon enum, and a vendor data bug (opie-vendor 68ded54ba)

standardIcon(Icon, Qt::GUIStyle) @0x43f308 (1520 B):

- **Icon dispatch**: 2 → XPM @0x63C3DC = 32x32 None/#ffff00/#000000/
  #999999 (the yellow warning badge); 3 → @0x63C470 = 32x32
  None/#999999/#ff0000/#ffffff (the red error disc); 1 → @0x63C33C;
  else → empty QPixmap (@0x43f35c).
- **THE VENDOR DATA BUG**: the Icon-1 base @0x63C33C is off by 8 —
  the array there is {"Ignore", NULL} (the label table's last entry)
  while the real 5-colour information art (black/gray/white/blue)
  starts @0x63C344. QImage's XPM parser fails on the "Ignore" header
  → **standardIcon(Icon 1) = empty pixmap in the vendor**. Confirmed
  at runtime against the vendor libqte (qemu smoke test: icon2/
  icon3 = 32x32 null=0, icon1 = 0x0 null=1). Reproduced as-is —
  information boxes lack icons exactly like the vendor.
- The XPM runs are contiguous in .data.rel.ro — the parser consumes
  header+4 colours+32 rows and ignores the trailing strings (the
  runs continue into the toolbar names xianquan0/1, citie0/1,
  add/edit/delete + the GBK 添加/编辑/删除/变量编辑器/变量选择器/
  名称/初始值/说明/修改变量/新增变量/判断1.../循环1... labels —
  shared app art). Both arrays extracted programmatically; every
  pixel row verified 32 chars; truncated-array segfault noted (the
  parser over-reads short arrays — the full runs are required).
- **Style 4 = the palette path** (@0x43f4c4): QApplication::
  palette(0) → QColorGroup copy-ctor from the palette's +28 group →
  per-icon recolour with EIGHT QImage::warningIndexRange("setColor",
  i) guards (@0x43f668-0x43f814) — the XPM colour indices map onto
  the app palette. Per-index colour selection PENDING.
- **Scale path** (other styles): [0x647610] = **&qt_maxWindowRect**
  (libqte QRect @0x5435d0; resolver slot — probe at main:
  QRect(0,0,-1,-1)); avail = [obj+8] - [obj+0] + 1 — note the vendor
  reads the PACKED w|h word (32-bit lw over two 16-bit fields —
  degenerate-rect arithmetic; effectively never scales on real
  screens); if avail < image.width*8 → smoothScale(avail>>3,
  avail>>3) (square, 1/8 of avail); then convertFromImage(image,
  Auto). Reproduced with width() + documented deviation.
- **Icon enum**: {1 = Information, 2 = Warning, 3 = Error(red disc)};
  the vendor enumerator names pending the setIcon(Icon) round.

Class state after 5c: C1/init/standardIcon/statics/common impl/
setText/setButtonText/indexOf/buttonClicked/setCloseTime implemented
(instruction- or call-flow-level); remaining skeletons: setIcon(Icon)
212 B, setIconPixmap 80 B, resizeButtons 324 B, adjustSize 1084 B,
resizeEvent 804 B, key/mousePress, D0/D1, C2 (about-leg wired), the
palette path + the init sources ([0x644f10] palette, bg_popup_large
setter, singleShot msec). Gate identical throughout; next: the
remaining small methods + D0/D1, then VLFileBrowser.

## 24. Round 5d (2026-12-16): the devirtualized-base-call technique + keyPress/mousePress/dtor/setters (opie-vendor 4702022e2)

### 24a. The technique: base calls via exported vtables

The vendor's keyPress/mousePress tail into libqte's
QWidget::mousePressEvent / QDialog::keyPressEvent — **symbols absent
from EVERY dynsym** (libqte/libqpe/libnmui/libnm all checked; the
vendor's custom resolver reads full symtabs, standard linking cannot
import them). The reconstruction solution: the base **vtables ARE
exported** (_ZTV7QWidget @libqte 0x52e2a8 452 B, _ZTV7QDialog
@0x52d750 468 B — WEAK OBJECTs, REL32-filled at load). Read the
function pointers from them at runtime:

    extern const void* nk2_qwVtable[] __asm__("_ZTV7QWidget");
    extern const void* nk2_qdVtable[] __asm__("_ZTV7QDialog");
    ((Nk2WmpFn)nk2_qwVtable[2 + 62])(this, e);   /* mousePress  */
    ((Nk2QdkpFn)nk2_qdVtable[2 + 67])(this, e);  /* keyPress    */

Slot indices 62/67 from libqte's relocation table. Layout-compatible:
the QWidget subobject sits at +0 of every descendant. The EXACT
vendor library code executes — no source-re-implementation drift.
(This also solves the general "qualified base call would re-enter
the override" recursion trap the reconstruction hit in
setBackground{Color,Pixmap}.)

### 24b. The methods (all INSTRUCTION-LEVEL now)

- **D1 @0x43f210**: vtable reset (compiler-generated); if container:
  QLabel::~QLabel(container+8 — the delay-slot addiu a0,s0,8
  @0x43f25c) + operator delete(container); tail ~QDialog. D0 =
  D1 + delete.
- **setIconPixmap @0x43e624**: QLabel::setPixmap(container+8, pm) —
  the [0x646100] slot probe → libqte 0x323998; the +8 from the delay
  slot @0x43e654; then [container+4] = 0 (flag4 — Nk2BtnCont pad
  renamed to the real field).
- **setIcon(Icon) @0x43f8f8**: setIconPixmap(standardIcon(icon,
  (Qt::GUIStyle)style())) — [style+36] = QStyle's gs field (the
  conversion operator); QWidget::style() returns QStyle& here.
- **keyPressEvent @0x43f078**: key = e->key() (vendor: lhu of the
  ushort k field @QKeyEvent+16); if m_b184 && key != 0xffff →
  close(false) (vtable[51] = QWidget::close(bool); 0xffff =
  (ushort)-1 — the synthetic key exempted from close-on-key); if
  key == 0x1000 (Key_Escape) && escIndex >= 0 →
  widgets[escIndex]->animateClick() (QButton::animateClick — the
  [0x645318] stub → dynsym index) + [event+20] |= 0x100 = the accpt
  byte = e->accept(); else → QDialog::keyPressEvent (vtable slot 67).
- **mousePressEvent @0x43f2cc**: m_b184 → close(false); else →
  QWidget::mousePressEvent (vtable slot 62; [0x647574] probe =
  libqte 0x2ec8a0).
- **m_b184 = the click/any-key-to-close flag** (set near the init
  auto-close singleShot @0x440650 sb v0,184).

### 24c. Slot probe results (batch, round 5d)

[0x645318] = QButton::animateClick (stub → dynsym idx);
[0x646100] = QLabel::setPixmap (libqte 0x323998);
[0x647574] = QWidget::mousePressEvent (libqte 0x2ec8a0);
[0x644f10] = &Qt::white (libqte .data 0x5262e8 — the init palette
setColor source uses Qt::white!);
[0x645594] — mis-probed slot (the actual setBackgroundColor base
slot = 0x6453EC; pending).

### 24d. Code state

NK2MessageBox: C1/init(structure)/standardIcon/statics+common
impl/setText/setButtonText/indexOf/buttonClicked/setCloseTime/D1/
setIconPixmap/setIcon(Icon)/keyPress/mousePress done. Skeletons:
resizeEvent 804 B, adjustSize 1084 B, resizeButtons 324 B, C2 rest,
the init palette/bg_popup_large/singleShot-msec sources, setIcon(Icon)
call-site naming. Imports +2 (the vtables). Gate identical.
NOTE: a commit-message backtick got command-substituted by bash in
4702022e2 ("makes  layout-compatible" — the word `this` dropped);
per the no-rewrite rule the commit stands, this section carries the
full text. Next: the remaining skeletons (resizeEvent/adjustSize/
resizeButtons + init sources) or VLFileBrowser.

## 25. Round 5e (2026-12-16): resizeButtons + the init tail + the auto-close mechanism (opie-vendor a2c4623d7)

- **resizeButtons @0x43e674 (324 B) INSTRUCTION-LEVEL**: per-button
  sizeHint() (vtable[52]) → max width; maxW == 0 → **45** fallback
  (@0x43e73c); container+256 = btnWidth, +260 = btnHeight = **fixed
  22** (s1 @0x43e6c0); every button resized to (btnWidth, 22) via
  QPushButton::resize. The container's pad256_/pad260_ renamed
  btnWidth/btnHeight (init's -1s are overwritten here).
- **init tail**: iconLabel.setBackgroundOrigin(ParentOrigin)
  (@0x4402cc — the "container origin" call was the icon label's);
  palette block @0x4402e8: QPalette copy of the box's own palette +
  **setColor(QColorGroup::Foreground, Qt::white)** ([0x644f10] =
  &Qt::white, libqte .data 0x5262e8 — white text on the dark popup)
  + setPalette (vtable[22]); the vtable[50] call @0x440324 pending.
  Background block: processEvents → **setBackgroundMode(2)**
  (vtable[19]) → processEvents → **setBackgroundPixmap
  (nk2LoadPixmap("bg_popup_large"))** (vtable[21] = the vendor's own
  override) → processEvents #3.
- **The auto-close mechanism RESOLVED** (@0x440464-0x440664):
  if count != 0 → **m_b184 = (unsigned char)count** (sb v0,184 —
  the click/any-key-to-close flag is the button count!) +
  **QTimer::singleShot(s_iCloseTime, this, SLOT(close()))**; else
  m_b184 = 0. **s_iCloseTime initial = 2000 ms** (.data 0x6442c0 =
  0x7d0 — the reconstruction's 0 corrected); the app overrides via
  setCloseTime at 0x44fd18/0x450324.
- **nk2LoadPixmap @0x4545a4 (2012 B)** — the nk2public shared
  pixmap loader (bg_popup_large consumer): forward-declared +
  skeleton; PENDING (likely Resource::loadPixmap + fallback/scaling).

Class state: every small method instruction-level; remaining
skeletons: nk2LoadPixmap 2012 B, adjustSize 1084 B, resizeEvent
804 B, C2 body, the vtable[50] init call, the init palette-path
detail in standardIcon (style 4). Gate identical; next: nk2LoadPixmap
+ adjustSize/resizeEvent, then VLFileBrowser.

## 26. Rounds 5f/5f+/6a (2026-12-16): nk2LoadPixmap + adjustSize structure + VLFileBrowser skeleton (opie-vendor b08b6e802 / 0c6059ff3 / 909aa734d)

### 26a. nk2LoadPixmap @0x4545a4 (2012 B) — call-flow level

pm = QPixmap(name) direct (sret = the return buffer); valid (the
[pm+12]/[data+4] isNull pair) → return; else PREFIX + name + ".png"
(fromLatin1 @0x5cf500) → load; else PREFIX + name + ".bmp"
(@0x5d1928) → load → return. **PREFIX = "/pics/np1000/nk2pub/"** —
the QString global at vendor .bss 0x647a70 (ctor-initialized;
runtime probe: UCS-2, len 20). QStringData layout CONFIRMED from the
vendor tree (qstring.h:337 — QShared ref@0, unicode@4, ascii@8,
**len@12**, maxl/dirty@16) — the len@+12 isEmpty reads check out.
(QSql... the probe harness read the UCS-2 bytes directly.)

### 26b. adjustSize @0x43e7b8 (1084 B) — structure only

A text-metric + style-metric size calculator: the text label's
measurement ([box+168] + its +76/+8/+4 size fields),
QStyle::buttonDefaultIndicatorWidth(), a style-number check (4 → 7),
the container contribution, width arithmetic s3 = s0*3 + s3 + s2,
TWO QDialog::resize(QSize) calls + sendPostedEvents(0,...) flush.
BEHAVIOURALLY ABSORBED: C1 pins setFixedSize(205,79) right after.
resizeEvent (804 B) = the same machinery for live resizes (the box
never resizes). Skeletons stand, documented.

### 26c. VLFileBrowser — skeleton + ctor (round 6a)

The 12-method map (~12.5 KB) in vlfilebrowser.h: C1 @0x4dc2c8 (432),
D1 @0x4dbe0c (420)/D0 @0x4dbfb0 (396), initUI @0x4da374 (520),
initIconView @0x4d99dc (568), initTitleWidgets @0x4d9c14 (1888),
loadItem @0x4da8e4 (2656), procUp @0x4db344 (728), procEnter
@0x4dbbd4 (136), keyPress @0x4db61c (84), procTitleButtonClicked
@0x4d9930 (172), procIconViewItemClicked @0x4db670 (1380).

**C1 INSTRUCTION-LEVEL**: NK2Dialog(parent, name, 1, true, 0) —
vendor mangled (QWidget*, char const*, char, bool, uint); vtable
stores [this]=_ZTV+8 / [this+36]=_ZTV+452 / [this+168]=_ZTV+496 (the
nk2 MI pattern — conforming single inheritance, documented); members
**+244 VLPackage\*, +248 QList<VLNodeItem>** (QGList ctor @0x4dc344
+ the _ZTV5QListI10VLNodeItemE vtable @0x4dc360 — the QList<T>-with-
own-vtable pattern; Qt 2.3: template QList : public QGList, qlist.h:46),
**+280 VLNodeItem root** (the DEFAULT ctor — ""×3); then initUI() +
**loadItem(m_root)** — the ctor loads the root node.

**loadItem structure** (6b lights it up): QGList local + new +
QListView::ensureItemVisible + QGList::locate + childCount +
QDomNode::isNull + firstChild walks + verticalScrollBar/setValue +
**the QList<T>::clear quirk slot [0x644d9c] ×2** + QGList dtors ×3 +
QString copy/== ×6/×4 + currentItem/itemPos + operator delete.

Gate identical; export delta = known artifact classes only. Next:
6b = initUI + initIconView + initTitleWidgets + loadItem body (which
completes VLPackage 9/9 via getItemListByNode and VLNodeItem 5/5 via
dirPath), then procIconViewItemClicked/procUp/procEnter/keyPress.

## 27. Rounds 6b/6c (2026-12-16): VLFileBrowser init methods + loadItem (opie-vendor d652ce937 / a7e5eb26d)

### 27a. initUI @0x4da374 (520 B) — call-flow level

setCaption(tr("实验范例浏览") @0x5cf8bc — "Experiment Example
Browser"); setFixedSize(320, 240); initTitleWidgets();
m_view = new QListView(this, 0) (new(196), member +240);
m_view->move(0,0) (vtable[47] = QWidget::move); setFixedSize(320,214);
initIconView().

### 27b. initIconView @0x4d99dc (568 B) — instruction level

setFocusProxy(view) (vtable[37]); header()->hide() (vtable[40]);
addColumn("Name", -1) (vtable[140], "Name" @0x5cfd30);
setAllColumnsShowFocus(1) (vtable[152]); setColumnWidth(0, 300)
(vtable[144]); setSelectionMode(Single=0, qlistview.h:247);
setSorting(-1, true) (vtable[155]); connect clicked(QListViewItem*) →
procIconViewItemClicked (SLOT codes "2clicked(...)"/"1proc..."
@0x5cf68c/0x5cfd38) AND connect returnPressed(QListViewItem*) → the
SAME slot (@0x5cf6cc — Enter routes identically).

### 27c. initTitleWidgets @0x4d9c14 (1888 B) — call-flow level

The UP button: parent = customBar() (NK2Dialog +220); pixmaps =
vleLoadPixmap("up"/"up_clk"/"up_gry") (names via += "_clk"
@0x5ccf34 / "_gry" @0x5ccf40); caption = tr("向上") (@0x5cfd68 —
VLFileBrowser::tr); new(256) NK2SkinButton → member +236;
connect(clicked() → procTitleButtonClicked()) @0x5cb764/0x5cecc0.
The rest = QString cleanup + makeSharedNull fallback paths.
**NK2SkinButton ctor ODR mismatch** (documented in nk2skinbutton.h):
the mangled form takes 7 params (QWidget*, QPixmap&×3, QString&,
bool, char*) but the call site writes FOUR stack words {gry, caption,
0, 0} and never sets a4-a6 — same class as NK2MessageBox
information/warning.

### 27d. loadItem @0x4da8e4 (2656 B) — call-flow level

1. m_view->clear() (QListView::clear, vtable[139]).
2. !m_pkg → tail cleanup @0x4dab40.
3. Local QList<VLNodeItem> at sp+68 (QGList ctor + the
   _ZTV5QListI10VLNodeItemE vtable store) — cleanup-tail food,
   PENDING.
4. **m_pkg->getItemListByNode(node, m_items)** — the mangled
   (VLNodeItem&, QList<VLNodeItem>&) confirms the round-4g signature
   at the call-site level; fills the +248 member list.
5. Creation loop: new(40) **FileIconItem**(n, m_view, prev) +
   ensureItemVisible. **FileIconItem** (new in vldeps.h, stub ctor):
   the vendor @0x4dc6b4 (1076 B) — body pending (setText(0)/
   setPixmap via the zero-slot family).
6. Selection: QDomNode::isNull gate → firstChild → setCurrentItem
   (vtable[151]) → setOpen(firstChild, true) (vtable[149]) →
   verticalScrollBar()->setValue(itemPos(...)).

**QLNode layout RESOLVED**: {data@0, prev@4, next@8} (qglist.h:50 —
DATA FIRST; the doc-comment order prev/next/data lies) — the vendor's
[locate(i)+0] = the VLNodeItem*. The vendor calls the PRIVATE
QGList::locate; the reconstruction uses the public QListIterator
(same order — deviation documented; the vendor's headers evidently
differed).

PENDING (documented in-file): the current-dir-restore text-compare
phase (QString copy/== ×6/×4 + currentItem @0x4dac0c-0x4dae3c), the
0x647ea4 .bss global, the [0x644d9c] QList<T>::clear quirk slots,
QGList dtor ×3 + operator delete tail, the isNull-true else path.

### 27e. Session state

Rounds 5a→6c: NK2MessageBox essentially complete (C1/init
structure/standardIcon/statics+common impl/all small methods;
remaining: nk2LoadPixmap 2012 B, adjustSize/resizeEvent absorbed by
setFixedSize, C2 body, the standardIcon style-4 palette path);
VLFileBrowser: ctor/initUI/initIconView/initTitleWidgets/loadItem in;
remaining: loadItem's tail phase, procIconViewItemClicked (1380 B),
procUp/procEnter/keyPress/procTitleButtonClicked, D0/D1,
FileIconItem body, vleLoadPixmap (1216 B), then VLPkgBrowser (~15
methods, 12 KB) + PKGIconViewItem. Commits: opie-vendor b1f0efafc/
bdd083ef0/68ded54ba/4702022e2/a2c4623d7/b08b6e802/0c6059ff3/
909aa734d/d652ce937/a7e5eb26d; np1501 a1ef7b5/0fc756e/68964ad/
f3e9740/f9c149f/64a591b + this. Gate identical on every commit;
nothing pushed.

## 28. Rounds 6d/6e (2026-12-16): VLFileBrowser keyPress/procEnter/procTitleButtonClicked/procIconViewItemClicked + the NK2Dialog recursion fixes (opie-vendor dc8230d23 / 40b504269)

### 28a. The methods

- **keyPressEvent @0x4db61c (84 B) INSTRUCTION-LEVEL**: !e → return;
  **Escape (4096) or Return (4100) → procUp()**; else
  NK2Dialog::keyPressEvent. (The browser's own keys — the view holds
  the focus proxy.)
- **procEnter @0x4dbbd4 (136 B) INSTRUCTION-LEVEL**: currentItem() →
  else firstChild() → else return → tail procIconViewItemClicked(it).
- **procTitleButtonClicked @0x4d9930 (172 B) INSTRUCTION-LEVEL**:
  qDebug("%s","procTitleButtonClicked") trace; if [box+32] == the up
  button → tail procUp (via the vendor's {func,X} pair @0x63CB58 =
  {procUp, 0} — X = 0 → direct tail; the X&1 indirection
  ([[box+X>>1]+func][0]) is vestigial — it would fault with the
  shipped data); else return. The +32 field = NK2Dialog::
  m_titleClicked (new protected member; setter pending the
  title-button round).
- **procIconViewItemClicked @0x4db670 (1380 B) CALL-FLOW-LEVEL**:
  the activation dispatcher — QDomNode from the FileIconItem's +36
  field; **m_root.setNode(node)** (the round-4f setNode refreshes
  tag/name/dir); the **m_root.m_strTag != "item"** dispatch:
  - DIR path (@0x4db99c): **g_vlCurrentNode = node** (the vendor .bss
    0x647ea4 shared "current node" tracker — procUp writes it
    @0x4db460, loadItem reads its region @0x4daa64) +
    **loadItem(m_root)** (the ctor's slot -20124) — the view rebuilds
    under the new node; merge/focus tail @0x4db95c pending.
  - ITEM path (@0x4db754) pending: QString(m_pkg->mountDir(+52)) +
    the **" -o loop "** (@0x5cfa3c) + "/" (@0x5d23b4) assembly +
    **VLInstructor("vlinstructor" @0x5cfd7c)** (ctor @0x4e2468
    1960 B — the experiment-opening path) + the 'l'/'ll'/'all' mode
    strings (@0x5cfd78-7a).
  FileIconItem now stores the VLNodeItem* (+36, nodeItem() accessor).

### 28b. The NK2Dialog base-chain recursion fixes

Two latent infinite-recursion paths in the reconstruction (a qualified
base call re-dispatches virtually into the override):
- **NK2Dialog::keyPressBase** — non-virtual extract of the
  keyPressEvent body; derived overrides (VLFileBrowser) chain through
  it.
- **QDialog::keyPressEvent tail** → the round-5d vtable technique:
  exported _ZTV7QDialog slot 67 (the symbol is absent from every
  dynsym — the vendor's resolver reaches full symtabs).

### 28c. procUp @0x4db344 (728 B) — fragments only (pending full trace)

- source = m_root (+280): QDomNode::operator= copies m_root.m_node
  into the **global @0x647ea4**;
- toElement → tagName → **== "root"** (@0x5cfad0) branch;
- QDomNode parent navigation + QString cleanup;
- the tail @0x4db490 = **vtable[101] = QWidget::focusNextPrevChild**
  (VLFileBrowser vtable @0x643528, slot 101 via REL32);
- NO loadItem/VLPackage calls — procUp moves DOM node state only.

### 28d. Code state

VLFileBrowser: ctor/initUI/initIconView/initTitleWidgets/loadItem/
procEnter/keyPress/procTitleButtonClicked/procIconViewItemClicked(dir)
in; pending: procUp full, procIconViewItemClicked item path +
VLInstructor, D0/D1, FileIconItem body (1076 B), vleLoadPixmap
(1216 B), the loadItem text-compare tail. Next: VLInstructor ctor
@0x4e2468 (1960 B — the experiment window, needed by the item path),
then VLPkgBrowser (~15 methods, 12 KB) + PKGIconViewItem.

## 29. Round 7a (2026-12-16): VLInstructor skeleton + ctor fragments (opie-vendor 1964ab531)

VLInstructor — the experiment instructor window (the app's core view;
opened by procIconViewItemClicked's ITEM path, objectName
"vlinstructor"). 10 exports, ~12.9 KB: C1(QString&, bool, VLPackage*,
QWidget*, char const*) @0x4e2468 (1960), D1 @0x4e33b8 (2068)/D0
@0x4e3bcc (2048), initTabBar @0x4dcb80 (408), initUI @0x4ddb54
(2280), **procEnterLab @0x4de43c (3540 — the biggest method)**,
procSelectTab(int) @0x4e202c (328) + moc.

C1 fragments: NK2Dialog(parent, name, 1, true, 0) (the [0x647648]
slot = NK2Dialog::C1 @0x43b1ec — file value verified); m_path = arg1;
**m_xmlPath = path + ".xml"** (@0x5cf4e8); **six QString members = ""**
(@0x5cf380 ×6); a byte flag + the [0x644d9c] QList-clear quirk on an
s2(+16 QList/+24 flag) structure (pending); &QString::shared_null
null-inits; **initUI(this)** (@0x4e2690 — [0x6462B8] = 0x4ddb54
verified); QGList dtors ×2. Skeleton bodies for the five methods.

Next: the procIconViewItemClicked ITEM path wiring (mountDir +
" -o loop " + "/" → VLInstructor construction), then initUI/initTabBar/
procEnterLab/procSelectTab, D0/D1.

## 30. Round 6f (2026-12-16): the ITEM path — the experiment-opening action wired (opie-vendor 69b8d5d45)

procIconViewItemClicked's ITEM branch (@0x4db754) fully traced and
implemented:

    s3 = QString(m_pkg->m_strMountDir(+52))      (@0x4db75c)
    s3 += "/"                                    (@0x5d23b4)
    s0 = m_root.dirPath()                        (@0x4db800 — the
                                                  [0x64745C] slot =
                                                  0x4d7d78 =
                                                  VLNodeItem::dirPath —
                                                  the round-4f skeleton's
                                                  CORE consumer: the
                                                  ancestor dir-path
                                                  builder now feeds the
                                                  main action)
    s3 += s0                                     (@0x4db818)
    VLInstructor ins(s3, true, m_pkg, this,
                     "vlinstructor")             (@0x4db888 — the
                                                  [0x6459D0] slot =
                                                  0x4e2468; STACK-
                                                  constructed at sp+72 —
                                                  the vendor's sret
                                                  buffer; reproduced as
                                                  a stack object)
    ins.exec()                                   (@0x4db8a0 —
                                                  NK2Dialog::exec()
                                                  @0x43a5f4, 28 B —
                                                  modal)

Then the QDomNode-impl vtable[6] call @0x4db8c8 (sret sp+64, arg =
[item+36]) + cleanup tail — pending (QDomNode impl internals).

**The app's core action now exists end to end in the reconstruction:**
item click → m_root.setNode(node) → tag dispatch → dir path assembly
(mountDir + "/" + dirPath) → VLInstructor(path, true, pkg, this,
"vlinstructor") → exec().

Session state: rounds 5a→6f + 7a landed (15 opie-vendor commits,
10 np1501 notes). Gate identical on every commit; nothing pushed.
Next: VLInstructor initUI/initTabBar/procEnterLab/procSelectTab +
D0/D1 (7b), the dirPath body (now core), VLPkgBrowser +
PKGIconViewItem, FileIconItem body, vleLoadPixmap, nk2LoadPixmap
body, the loadItem/procUp tails.

## 31. Rounds 7b/8a/8b/8c (2026-12-16): dirPath + VLPkgBrowser skeleton/initUI/showEvent (opie-vendor e60e5d485 / 13d936380 / c69b8dede / b881e2b95)

### 31a. VLNodeItem::dirPath @0x4d7d78 (2444 B) — implemented (call-flow)

result = ""; if (m_strTag == "item") result = m_strDir; else if
!m_strDir.isEmpty() result = m_strDir + "/"; isNull(m_node) → return;
walk upward: parent = n.parentNode(); null → stop; toElement;
tagName == "root" (@0x5cfad0) → stop; dir = attribute("dir",
QString::null) (@0x5cfa18); if !dir.isEmpty() → result = dir + "/" +
result (prepend); n = parent; loop. The ITEM path's core consumer
(mountDir + "/" + dirPath()).

### 31b. VLPkgBrowser — skeleton + C1 + initUI + showEvent

17 exports, ~17 KB (map in vlpkgbrowser.h): C1 @0x4cd738 (248), D0
@0x4cbb44 (240)/D1 @0x4cbc34 (216), showFileBrowser @0x4cb9d8 (192),
procTitleButtonClicked @0x4cba98 (172), showEvent @0x4cbde4 (260),
addPackageToView @0x4cbee8 (368), initIconView @0x4cc34c (916),
procSearchPkg @0x4cc6e0 (1564), initTitleWidgets @0x4cccfc (1924),
initUI @0x4cd480 (696), loadPkgFromConfig @0x4cd928 (1520),
procLoadPkg @0x4cdf18 (240), addOnePackage @0x4ce008 (1220),
toProcSearchPkg @0x4ce4cc (3584), procIconViewItemClicked
(**QIconViewItem***) @0x4cf2cc (3216) + moc.

- **C1**: NK2Dialog(parent, name, 1, true, 0) (the VLFileBrowser
  pattern) + the **NK2Config member at +244** (NK2Config::C1
  @0x4463e4) + initUI(). NK2Config stub class added (8-method vendor
  map: C1 284/D0 148/removeGroup 112/createDir 712/write 560/
  initGroup 1716/load 1556/groupIsEmpty 2800 — NOT a QObject).
- **initUI**: caption tr("实验范例浏览") (SAME as VLFileBrowser) +
  setFixedSize(320,240) + initTitleWidgets() + **m_config.load
  (CONFIG_PATH + PACK_CONFIG_NAME)** — the two .bss QString globals
  runtime-probed: 0x648490 = "/mnt/Settings/VLE/" + 0x647e14 =
  "package.cfg" (= the reconstruction's CONFIG_PATH/PACK_CONFIG_NAME
  from round 2!) — the load slot [0x6472D8] = NK2Config::load +
  m_iconView = new QIconView(this,0,0) (new(196), member +240) +
  move(0,0) + setFixedSize(320,214) + initIconView() tail. Members:
  +240 icon view, +276 byte flag.
- **showFileBrowser**: exec(true) on the nested dialog (+272);
  accept(1) → pending path; else focusNextPrevChild (vtable[101]) +
  delete nested + clear; tail **losetuploop()** (the round-2 function).
- **showEvent**: if (m_nested): currentItem → item->[+112] = the
  PKGIconViewItem's VLPackage* → mountISO() + parseTagConfig() →
  singleShot(0, SLOT(showFileBrowser())); if (!iconView->count()) →
  singleShot(50, SLOT(procLoadPkg())) (the empty-view auto-populate);
  tail QWidget::showEvent — probed [0x645DB8] = libqte 0x2eaef8
  (absent from dynsym → the _ZTV7QWidget slot-77 technique).
- **procTitleButtonClicked**: the qDebug trace + the [this+32]==
  [this+236] fragment (the {func,X} pair dispatcher @0x63CBB8 — the
  VLFileBrowser pattern; func pending).

### 31c. Session state

Rounds 6f→8c landed (21 opie-vendor commits, 12 np1501 notes). Gate
identical throughout; nothing pushed. The reconstruction now covers:
VLMainWnd 100%, VLPackage 7/9+bodies, NK2MessageBox ~95%,
VLFileBrowser ~80%, VLPkgBrowser ~30% (C1/initUI/showEvent/skeleton).
Next: PKGIconViewItem @0x4d01a4 (1148 B — the +112 package field) +
VLPkgBrowser initIconView/procLoadPkg/loadPkgFromConfig/addOnePackage/
addPackageToView/toProcSearchPkg/procSearchPkg/procIconViewItem
Clicked, then VLInstructor initUI/initTabBar/procEnterLab/
procSelectTab + D0/D1, FileIconItem body, vleLoadPixmap, nk2LoadPixmap.

## 32. Rounds 8d/8e/8f (2026-12-16): PKGIconViewItem + the VLPkgBrowser populate chain + initIconView (opie-vendor 0d5161a61 / f40b6c7ac / 2ec423d0d)

### 32a. PKGIconViewItem (round 8d)
- `PKGIconViewItem @0x4d01a4` (1148 B) : QIconViewItem — vendor vtable
  `_ZTV15PKGIconViewItem @0x63c9f0` (148 B) = the standard QIconView
  table with D1 @0x4d0044 (208)/D0 @0x4cff60 (228) swapped in — **no
  virtual overrides**. C1(VLPackage*, QIconView*) INSTRUCTION-LEVEL:
  base + `[this+112] = pkg`; `setText(pkg->m_tag.name)` — [0x647260]
  runtime-probed = libqte `QIconViewItem::setText`, arg = pkg+8 =
  tagPackag.name; `pm = QPixmap(mountDir + "/" + PACK_ICON_NAME, 0,
  Auto)` — PACK_ICON_NAME = "icon.png" @0x647e24 (probed; already in
  vlfile.cpp); valid → `setPixmap(pm)` ([0x645de4] probed =
  `QIconViewItem::setPixmap`); else `vleLoadPixmap("folder")`
  ([0x64611C] = 0x522240) → valid → setPixmap; else
  `pkg->umountISO()` ([0x646F84]) + `losetuploop()` ([0x647434]) —
  no icon, cleanup + return. The validity check = the [pm+12]/[data+4]
  isNull pair.

### 32b. The populate chain (round 8e)
- **NK2Config : Config** (libqpe `config.h` via the rmanager pattern,
  `include/qpe/config.h` symlink): NK2Config::C1 @0x4463e4 =
  `Config(this, QString(""), Domain(0) = File)` via the [0x644B68]
  stub → `Config::Config` (verified). NK2Config is NON-polymorphic (no
  `_ZTV9NK2Config`; Config has no virtuals) — `addOnePackage` calls
  the inherited `Config::writeEntry` on the +244 member.
- **procLoadPkg** @0x4cdf18: `loadPkgFromConfig()`;
  `count() != 0` → `setCurrentItem(firstItem())` (QIconView vtable
  [137] via the libqte reloc table) +
  `verticalScrollBar()->setValue(0)` ([0x6475A4] = QScrollView::
  verticalScrollBar); `count() == 0` → tail `procSearchPkg()`.
- **addPackageToView** @0x4cbee8 (returns int): `new VLPackage(path)`
  (new(76) = sizeof ✓) → `isValidPkg() != 0` → delete + return 0
  (0 = OK semantics) → `new PKGIconViewItem(pkg, m_iconView)`
  (new(116) = sizeof ✓; the QIconViewItem ctor ADDS to the view) →
  `ensureItemVisible` → return 1.
- **addOnePackage** @0x4ce008 — the config-WRITE side:
  `if (!addPackageToView(path)) return` ([0x644DEC] = 0x4cbee8);
  `count = iconView->count()` (includes the new item);
  `m_config.writeEntry("PACK%1".arg((ulong)(count-1), 0, 10), path)` —
  `QString::arg(ulong, fw, base)` (qstring.h:388);
  `writeEntry("PACK_NUM", "%1".arg((ulong)count, 0, 10))`.

### 32c. loadPkgFromConfig + initIconView (round 8f)
- **loadPkgFromConfig** @0x4cd928: `iconView->clear()` (vtable[144]);
  `num = m_config.readEntry("PACK_NUM", null).toInt(&ok, 10)`;
  `ok && num > 0` → for i: `key = "PACK%1".arg((long)i, 0, 10)` —
  the **LONG** arg overload (addOnePackage used ulong — vendor
  inconsistency, same values); `path = readEntry(key, null)`;
  `!path.isEmpty()` — the check is `[path.data+12]` = len, the
  compiler-inlined `isEmpty()` (`length() == 0`, qstring.h:674) →
  `addPackageToView(path)` — the READ side never writes config.
  Vendor quirk: the key temp pre-init to QString("") so the epilogue
  releases (sp+56/52/40) are unconditional.
- **initIconView** @0x4cc34c: the first call is on **THIS**:
  `[[this]+148]` = QWidget vtable slot 37 = `setFocusProxy` (verified
  via the libqte `_ZTV7QWidget` reloc table) →
  `setFocusProxy(m_iconView)`. Then the view (all slots via the
  libqte `_ZTV9QIconView` reloc table):
  `setFrameStyle(0 = NoFrame)`, `setShowToolTips` — **VENDOR ARG
  QUIRK**: no a1 setup between the two calls; the arg passes THROUGH
  `QFrame::setFrameStyle`, which clobbers a1 (libqte @0x315034
  `li a1,1`/@0x315064 `li a1,325` + nested calls) → the vendor's
  tooltip flag is indeterminate; reproduced as the intended FALSE
  (zero QWS observable); `setUpdatesEnabled(FALSE)`,
  `setItemsMovable(TRUE)`, `setAutoArrange(FALSE)`,
  `setSelectionMode(Multi = 1)` (literal; Single is 0 in this Qt —
  qiconview.h:298), `setMargin(0)`, `setSpacing(0)`,
  `setSorting(8, TRUE)` (the delay-slot `li a1,8` literal; 8 =
  nonzero bool; the header signature is `setSorting(bool,bool)`),
  `setWordWrapIconText(FALSE)`.
- **The font-metrics leg**: `QFontMetrics fm(m_iconView->font())` —
  the vendor copies the QFont from view+104 = the inlined
  `QWidget::font()` `return fnt` (fnt = the DIRECT member,
  qwidget.h:585/732 — QFont = one `QFontData *d`); the QFont temp
  dies right after the fm ctor = end of the init full-expression.
  `w = fm.width(QTextCodec::codecForName("GBK")->toUnicode("\xb9\xfa"),
  -1)` — codecForName = the 2-param (hint, accuracy = 0) signature;
  toUnicode = the 1-PARAM `_ZNK10QTextCodec9toUnicodeEPKc` overload;
  the literal bytes @0x5cf80c = **B9 FA = GBK "国"** (the source is
  UTF-8 — the reconstruction uses the raw `"\xb9\xfa"` escapes to
  match the vendor bytes exactly; a UTF-8 literal would decode to
  garbage under the GBK codec and change the width).
  `setMaxItemWidth(w * 5)` — `sll a1,s1,2 + addu a1,a1,s1`.
  `connect` clicked + returnPressed → `1procIconViewItemClicked
  (QIconViewItem *)` (@0x5cf810/0x5cf82c/0x5cf858 — the same
  slot-string scheme as VLFileBrowser; ~QFontMetrics AFTER the
  connects — the fm scope covers them).
- The gate exercises this path for real: VLPkgBrowser is constructed
  in the VLMainWnd ctor (vlmainwnd.cpp:184) → initUI → initIconView
  runs before the exit-2; the GBK codec resolves in qemu (no crash).

### 32d. Session state
- opie-vendor HEAD `2ec423d0d`; np1501 notes current; trees clean.
- Remaining VLPkgBrowser: toProcSearchPkg @0x4ce4cc (3584 B),
  procSearchPkg @0x4cf2cc?? — correction: procSearchPkg @0x4cf...
  (1564 B), procIconViewItemClicked @0x4cf2cc (3216 B),
  initTitleWidgets @0x4cdff8?? (1924 B), procTitleButtonClicked,
  D0/D1. Then VLInstructor body, FileIconItem, vleLoadPixmap/nk2
  LoadPixmap bodies, loadItem/procUp tails.

## 33. Rounds 8g–8j (2026-12-16): the VLPkgBrowser search/click/title family — the class completes (opie-vendor a2f0ef4c7 / e5b6f7ad3 / c659c364f / 9d8df6116)

### 33a. procSearchPkg + NK2Config::write (8g)
- **NK2Config::write** @0x4467c8: `if (name.len()) filename = name`
  (the +8 member = **Config::filename — the PROTECTED opie config.h
  member** (groups@0, git@4, filename@8) — NK2Config derives, so the
  access is legal); `i = filename.findRev(QString::fromLatin1("/",-1),
  -1, TRUE)`; `if (i > 0) createDir(filename.left(i))`;
  **`Config::write(filename)` — QUALIFIED** (NK2Config::write shadows
  the non-virtual Config::write); **`system("sync")`** @0x5ccd90 —
  the FS flush.
- **NK2Config::load head**: `groups.clear()` ([0x6450B4] = 0x44d0c4 =
  QMap<QString,QMap<QString,QString> >::clear — the ConfigGroupMap) +
  `filename = path` — confirms the +8 reading.
- **procSearchPkg** @0x4cc6e0: VL_TRACE(180); iconView->clear();
  `num = readEntry("PACK_NUM", null).toUInt(&ok, 10)` (UINT — toInt
  in loadPkgFromConfig); `if (ok) { for i<num: removeEntry("PACK%1"
  .arg((ulong)i,0,10)); removeEntry("PACK_NUM") }` (!ok jumps PAST
  the removals); `m_config.write(QString::null)`; `singleShot(10,
  this, SLOT(toProcSearchPkg()))`.
- **The singleShot msec VENDOR UB**: no a0 setup — the register
  passes through NK2Config::write (last call = system("sync")) → the
  vendor msec = the libc residual, run-dependent; the dead
  `li a0,10` in the call's delay slot = the intent signal → 10
  (documented deviation).
- **Slot-string format RESOLVED**: qobjectdefs.h:102 — `SLOT(a)` =
  "1"a, `SIGNAL(a)` = "2"a — the leading digit is the **TYPE CODE**
  (connect does signal++/member++ — qobject.cpp:1517/1561), NOT an
  arg count; qt_rmWS normalizes the " &" spacing away.

### 33b. toProcSearchPkg + the NK2SearchFileDialog skeleton (8h)
- **toProcSearchPkg** @0x4ce4cc CALL-FLOW-LEVEL: new
  NK2SearchFileDialog(this, 0) (new(208) = sizeof; C1 @0x450170);
  connect SIGNAL(oneFileHaveFound(const QString&)) →
  SLOT(addOnePackage(const QString&)) — every found ".dtb" becomes a
  package; QStringList {"/mnt/mmc"@0x5cf9a0, "/mnt/UsrDisk"@0x5cf9ac}
  — the vendor ~10 new(12) + 6 QString-copy blocks = the INLINED
  QValueList append/copy mechanics (12-B nodes {prev, next,
  QString@8}, circular insert, count field); `dlg->start(paths,
  gs_PackageExt)` ([0x647228] = 0x44f96c = start(QStringList const&,
  QString const&); a2 = [0x645C7C] = &gs_PackageExt ".dtb"); exec();
  delete dlg (vtable[1] D0, beqz-guarded gcc2 pattern); count != 0 →
  the selection triple; else tr(GBK_NOPKGFOUND) →
  NK2MessageBox::information(this, null, msg, msg, null, &null, 0, -1)
  (the a3 = the tr result → the SAME QString for text AND button) →
  **close(FALSE)** (vtable[51] = QWidget::close(bool) — the browser
  closes itself when nothing is found).
- **GBK_NOPKGFOUND** = 没有发现数据包,请登录以下网站下载\nwww.noahedu
  .com @0x5cf910 — byte-exact (ASCII ',' + real 0x0A verified; the
  compiled bytes hex-diffed against the vendor).
- **NK2SearchFileDialog skeleton** (new files + moc): the full vendor
  map in the header — C1 @0x450170 (1548 B) = QDialog(parent, name,
  TRUE, **0x10** WFlags) via the [0x644EC0] stub + UI build; start
  @0x44f96c (504); run @0x44f6bc (688); getShortPathInfo @0x44e368
  (1988); stop @0x44db90 (132); timerEvent @0x44dd30 (192);
  oneFileHaveFound @0x5b0584 (36 — the signal body); D1 @0x451078
  (1432)/D0 @0x451dbc (244) + thunk. addOnePackage/toProcSearchPkg
  moved to public slots (the connect/singleShot strings target them).

### 33c. procIconViewItemClicked + the vtable[101] correction (8i)
- **procIconViewItemClicked** @0x4cf2cc INSTRUCTION-LEVEL — the
  browser core action: qDebug plain trace; item==0 guard;
  `pkg = (PKGIconViewItem*)item->m_pkg`; `path = pkg->m_strPath`;
  `QFile f(path)`.
  NOT-exists: setCloseTime(4000) (the delay-slot li a0,4000 —
  [0x644B44] = 0x43e3bc = NK2MessageBox::setCloseTime); disp.replace
  over the three QRegExp(pattern, caseSensitive=1, wildcard=0) pairs
  — "/mnt/UsrDisk"→tr(本地磁盘:), "/mnt/mmc"→tr(存储卡:), "/"→the
  single 0x5C byte; msg = tr(“) + disp + tr(”文件不存在);
  NK2MessageBox::warning(this, "", msg, null, null, &null, 0, -1)
  ([0x645C40] = 0x441204); setCloseTime(2000); **m_flag276 = 1**
  (the flag's ONLY setter — nothing in the class reads +276);
  **accept()** (vtable[101]).
  Exists: `pkg->mountISO()`; m_nested == 0 → `m_nested = new
  VLFileBrowser(pkg, this, "vlfilebrowser")` — new(300) = sizeof;
  **the m_nested store is the b's DELAY SLOT @0x4cfa68**;
  showFileBrowser() — BOTH paths reach it.
- **vtable[101] = QDialog::accept** — the round-8a "focusNextPrev-
  Child" note was WRONG (focusNextPrevChild = slot 97/byte 388; the
  QWidget table has a reloc GAP at 400/404 — **QDialog adds
  done/accept/reject/setDefault at slots 100–103** — verified via
  the VLE _ZTV12VLPkgBrowser relocs @0x643478-0x643484).
- **showFileBrowser completed**: exec(true) with NO null guard (every
  call site guarantees m_nested != 0); exec == 1 → cleanup only; else
  → accept() + cleanup; cleanup = delete m_nested + clear; tail
  losetuploop().

### 33d. The title family + VLPkgBrowser COMPLETE (8j)
- **initTitleWidgets** @0x4cccfc: base = "fresh"@0x5cf8ac (the
  opening shared-null refcount dance = the three null QString temps;
  the len guard dead for the literal); `m_ownButton = new
  NK2SkinButton(256 B)(customBar(), vleLoadPixmap("fresh"),
  vleLoadPixmap("fresh"+"_clk"), vleLoadPixmap("fresh"+"_gry"),
  tr("刷新"))` — the runtime operator+ reproduced; [24]/[28] = the
  7-param ctor defaults; [this+236] = button; connect clicked →
  1procTitleButtonClicked().
- **procTitleButtonClicked** @0x4cba98: qDebug; `m_titleClicked ==
  m_ownButton` → **tail procSearchPkg()** via the {func,X} pair:
  a1 = **[0x6446FC] = 0x640000** (the -32740(gp) slot — the round-5a
  page anchor); a0 = 0x640000-13688 = **0x63CA88 = {0x4CC6E0 =
  procSearchPkg, X = 0}**; X&1 == 0 → the generic tail. (Mid-round
  arithmetic slip: reading -32740 as 0x644704 → 0x440000-13688 =
  0x43CA98 landed in NK2SkinButton::click CODE (0x1000FFCA = a b
  instruction) → a false "corrupt pair/crash" theory — corrected:
  0x64C6E0-32740 = 0x6446FC. The same anchor serves VLFileBrowser
  0x640000-13480 = 0x63CB58 = {procUp, 0} — 6d consistent.)
- **D0 @0x4cbb44 / D1 @0x4cbc34**: the MI vtable-reset pattern
  ([this]/[this+36]/[this+168] = _ZTV+8/+452/+496 — compiler
  machinery) + **losetuploop() — THE DESTRUCTOR DETACHES THE LOOP
  DEVICES** + ~NK2Config + ~NK2Dialog + D0 tail operator delete.
  m_iconView = child (Qt cleanup); m_nested NOT deleted here
  (showFileBrowser owns it — live-at-destruction leaks).
- **VLPkgBrowser COMPLETE** — every method reconstructed. Open item:
  the m_titleClicked (+32) setter — NK2Dialog title-button mechanism
  round (the 104 binary-wide `sw r,32(r)` scan found no NK2Dialog
  writer yet).

### 33e. Session state
- opie-vendor HEAD `9d8df6116`; np1501 notes current; trees clean.
- Remaining VLE: VLInstructor (C1 full body + initUI @0x4ddb54 2280
  + initTabBar @0x4dcb80 408 + procEnterLab @0x4de43c 3540 +
  procSelectTab @0x4e202c 328 + D0/D1), FileIconItem body @0x4dc6b4
  (1076), vleLoadPixmap/nk2LoadPixmap bodies, loadItem text-compare
  tail + procUp full trace, NK2SearchFileDialog bodies, the NK2Dialog
  title-button mechanism (+32 setter), NK2Config load/createDir/
  groupIsEmpty/initGroup bodies, NK2MessageBox leftovers (nk2LoadPixmap
  leg, adjustSize, C2, style-4 palette).

## 34. Rounds 8k–8n (2026-12-16): VLInstructor C1/initUI/procSelectTab/initTabBar/procEnterLab + the tagRubric/NK2TabBar/CTextEdit skeletons (opie-vendor 8d00bd72d / e9a3218c6 / 8e9fc9113 / 516676c20)

### 34a. C1 + the tagRubric layout (8k)
- **VLInstructor::C1** @0x4e2468 INSTRUCTION-LEVEL: NK2Dialog(parent,
  name, 1, true, 0) — parent/name from the caller [16]/[20] stack
  words (the vendor 6-slot call layout vs the 5-param mangled form =
  ODR/declaration drift; both call sites @0x4db888/0x51fd68 and the
  callee agree on [16]/[20], a4 ignored); m_path = path (the manual
  d-store + refcount++ @0x4e2508; the null guard → makeSharedNull
  @0x4e2700 = the null-safe copy); [tagRubric member ctor @0x4e2510
  — [0x644A28] = 0x4e4dcc]; m_pkg = pkg @0x4e253c (+300); m_b = b
  (byte) @0x4e2540 (+240); xml = m_path + ".xml" — a TEMPORARY (the
  7a "xml member" was WRONG); if (!parseRubric(xml, m_rubric)) {
  str1..str5 = "" (the 7a "six members" = FIVE — all tagRubric
  QStrings); items.del_item = 1; items.clear() }; initUI() — both
  paths reach it.
- **tagRubric layout RESOLVED**: +0..+16 five QStrings; +20 embedded
  QGList (vptr@+20, **del_item@+24** — the QCollection protected
  byte, C1's "byte flag = 1" = del_item!), firstNode@+28 …
  **numNodes@+44** (= initTabBar's [list+24] count read ✓),
  iterators@+48. The 7a "[0x644d9c] quirk slot" runtime-probed =
  **QGList::clear** (libqte 0x1371ec).
- **tagRubricList** — the QGList subclass (QGList ctor/dtor/clear all
  PROTECTED — qglist.h:80/82/104; the vendor embeds/calls via stubs).
- **parseRubric** @0x4dcd18 (3644 B) + **converRichText** @0x4e0ee8
  (4420 B) — declared + skeleton stubs.
- **NK2TabBar skeleton**: : QWidget (verified via the C1 first call —
  [0x644FB8] = QWidget::QWidget(QWidget*, char const*, uint)); the
  full vendor map in the header (C1 @0x459020 2384 B, appendItem
  @0x45c1b0 672, …D1 1460/D0 1436).

### 34b. initUI + the CTextEdit skeleton (8l)
- **initUI** @0x4ddb54 CALL-FLOW-LEVEL: setFixedSize(320,214);
  move(0,0) (vtable[47] = QDialog::move via the _ZTV12VLInstructor
  reloc); caption = **m_rubric.str4** + "－－实验指导" when str4
  non-empty (str4 = the +260 member = tagRubric+12 — the lab title;
  [vtable+120] = slot 30 = setCaption); new QAccel(this,0) (40 B);
  **m_tabBar = new NK2TabBar(TRUE,TRUE,this,0)** (new(244) =
  sizeof; [0x64550C] = 0x459020 verified); setFixedSize(320,30);
  move(0,0); connect selected(int) → procSelectTab(int); QAccel keys
  4114/4116 (0x1012/0x1014) → m_tabBar leftbtnClicked/rightbtn
  Clicked; **m_textEdit = new CTextEdit(this,0)** (new(196) =
  sizeof; [0x644EC8] = 0x4e6564); move(10,35); setTextFormat(1 =
  RichText — [0x645B1C] = 0x4e5374); setFixedSize(300, [this+88]-79
  — APPROXIMATE: the vendor-QWidget inline-geometry cluster +72..+88,
  214-hypothesis → 135); **new QPushButton("进入实验", this, 0)**
  (176 B); setFixedSize(70,24); move((( [this+84]-[this+76] ) -
  ([btn+84]-[btn+76]) )/2, [textEdit+72]+([textEdit+88]-
  [textEdit+80])+11 — APPROXIMATE, same cluster); connect clicked →
  procEnterLab; QAccel key 4101 (0x1005) → this procEnterLab. The
  tail @0x4ddfbC: the m_path findRev("/",-1,TRUE)/left directory
  extraction + the CTextEdit content fill — PENDING detail.
- **CTextEdit skeleton**: : QScrollView (verified — C1 @0x4e6564
  calls QScrollView::QScrollView via [0x6460C4] + the +568 secondary
  vtable); setText @0x4e52e0, setTextFormat @0x4e5374,
  paperColorGroup — the vendor addition; the CRichText cluster
  (converRichText 4420 B) its own round.
- **NK2TabBar**: Q_OBJECT + selected(int) signal + leftbtnClicked/
  rightbtnClicked slots (the connect strings need them in the
  meta-object).

### 34c. procSelectTab + initTabBar (8m)
- **procSelectTab** @0x4e202c INSTRUCTION-LEVEL: rubric-list
  locate(index) → data → converRichText(*(QString*)(data+4)) (the arg
  ALIASES the list rich text) → **m_textEdit->setText** ([0x645F20]
  = 0x4e52e0 — the "operator= on [this+244]" mid-round read was the
  adjacent slot misfiled). The vendor operator=(s0,s0) self-assign =
  gcc2 artifact.
- **initTabBar** @0x4dcb80 INSTRUCTION-LEVEL: for i < rubric count
  (re-read [list+24] = numNodes each iteration): data =
  items.locate(i)->data; data2 = **g_tabNames**.locate((uint)data[0])
  ->data; name = *(QString*)(data2+4); m_tabBar->appendItem(name).
  The item/registry struct = {int id@0, QString@4} — pending
  parseRubric/loadDefaultTag. The vendor reads data2+4 UNGUARDED
  when locate returns 0 (crash shape) — ours guards (documented).
- **g_tabNames** — the vendor global QGList @0x647e70 (.bss): the
  tab-name registry (loadDefaultTag fills; VLPackage::~VLPackage
  clears; initTabBar looks up).

### 34d. procEnterLab (8n)
- **procEnterLab** @0x4de43c CALL-FLOW-LEVEL: p = m_path +
  FILE_EXTENDED_NAME (the [0x6457CC] slot = 0x6484a8 =
  &FILE_EXTENDED_NAME — **runtime-probed: ".vle"** — already in
  vlfile.cpp); QFile f(p); !exists → NK2MessageBox::information
  (this, "", 实例试验文件不存在，是否创建新的试验?, **是, 否**, &null, 0,
  -1) — the query function (0x4412dc) is NOT used here; the 是/否
  strings are the button/detail1 params → return. exists → p rebuild
  (s4 = sp+88 via the b-NE DELAY SLOT @0x4de52c); if (m_pkg)
  p.replace(0, m_pkg->m_strMountDir.length()+1, "") — v1 =
  [mountDir.d+12] = len @0x4de83c, X = len+1 strips the "mountDir/"
  prefix; **addRecentItemToList(p, "", m_rubric.str4)** ([0x645578]
  = 0x4c4258 = the round-4 vlfree function — the STRIPPED path +
  the rubric title); bytes = codecForName("GBK")->fromUnicode(m_path
  + ".vle") — the UNSTRIPPED path; **showMainWindow(bytes.data())**
  ([0x6470AC] = 0x55c3d0 = the round-3b function — VLEMainWindow
  (path, parent, 0) + exec — the lab opens in the main window).
- **QUIRK CORNER**: the vendor captures the information v0 residual
  and branches s0 == 0 → showMainWindow(0) @0x4dec24 (the bare main
  window). The vendor information returns the dialog result; ours is
  void — the return-value convention lands with the NK2MessageBox
  return round.
- **vleBytes** — the QGArray subclass (copy ctor/dtor/data() all
  PROTECTED — qgarray.h:60/61/67; array_data = {ref@0, data@4,
  len@8}).
- GBK strings byte-verified: 实例试验文件不存在，是否创建新的试验? (the
  fullwidth ，+ ASCII ?) + 是 + 否.

### 34e. Session state
- opie-vendor HEAD `516676c20`; trees clean.
- Remaining VLE: VLInstructor D0/D1 (QGList clear ×2 + ~QGList ×4 +
  delete) + the initUI content tail + the initTabBar call site;
  parseRubric/converRichText/NK2TabBar/CTextEdit/NK2SearchFileDialog
  bodies; the NK2Dialog title-button mechanism (+32 setter);
  NK2Config load/createDir/groupIsEmpty/initGroup; NK2MessageBox
  leftovers (the return-value convention, nk2LoadPixmap leg, adjust-
  Size, C2, style-4 palette); loadItem text-compare tail + procUp
  full trace; the vendor-QWidget inline-geometry layout (+72..+88).

## 35. Rounds 8o–8q (2026-12-16): initUI tail + the CTextEdit vtable-corruption find + VLInstructor complete + FileIconItem (opie-vendor c7d23f035 / e65e5d4da / 57f7be14a)

### 35a. initUI tail + the vtable corruption (8o)
- **initUI tail**: the caption else-branch (the vendor laid str4 == ""
  at 0x4de158 — setCaption("实验指导" @0x5cfdd0 = CAB5 D1E9 D6B8
  B5BC, byte-verified) then b back into the accel section); QBrush
  (paper-color global, PatternBrush = 1) + setPaper ([0x6463F8] =
  0x4e5854 — APPROXIMATE: [0x644F10] probed = 0x2bc982e8 (libqte) →
  the pointee pointer run 0x2bcb600c/14/1c/24 — a libqte internal
  global, the exact color pending); f = mimeSourceFactory()
  ([0x6476B0] = 0x4e5920); dir = m_path.left(m_path.findRev('/', -1,
  TRUE) + 1); f->addFilePath(dir) (the lab image directory);
  setMimeSourceFactory(f) ([0x646EB4] = 0x4e540c); **initTabBar()**
  ([0x6456A0] = 0x4dcb80 — the call site); if (count() != 0)
  setCurrentItem(0) ([0x646E30] = 0x4588b8; [0x6457E0] = 0x4588fc).
- **THE CTextEdit VTABLE CORRUPTION** (vendor bug): CTextEdit::C1
  @0x4e659c sets the vptr from [0x645960] — runtime-probed = 0x5ca390
  = the QString::find PLT stub (SYMID 0x444 = dynsym 1092) instead
  of the real vtable (vtable for CTextEdit @0x643978, 604 B — the
  [this+36] = vtable+576 secondary store fits the 604-B range) — a
  vendor GOT-slot collision. EVERY virtual call on the vendor's
  CTextEdit jumps into instruction bytes (initUI move(10,35):
  [vptr+188] = [0x5ca454] = 0x03e07821 = "move t7,ra"). Our conforming
  CTextEdit : QScrollView carries a valid vtable — documented
  deviation. The [vtable+136](m_textEdit, f) call (slot 34 — a
  libqte-internal virtual, no dynamic reloc) skipped. QMimeSource-
  Factory lives in qmime.h in this tree.

### 35b. VLInstructor complete (8p)
- **D1 @0x4e33b8 / D0 @0x4e3bcc** scanned: vtable resets + the
  [this+268] = _ZTV+460 QGList-vptr surgery + m_rubric.items
  QGList::clear ×2 + ~QGList ×4 + QString releases + operator delete
  — pure RAII; no non-RAII action (no losetuploop — contrast
  VLPkgBrowser). Documented deviation: the vendor del_item = 1 frees
  the item structs; ours keeps the default (no difference while
  parseRubric is a stub). **VLInstructor: C1/initUI/initTabBar/
  procSelectTab/procEnterLab/D0/D1 all reconstructed.**

### 35c. FileIconItem (8q)
- **FileIconItem::C1** @0x4dc6b4 INSTRUCTION-LEVEL: QListViewItem
  base; [this+36] = node; setText(0, node->m_strName) ([0x645274] =
  setText(int, QString const&) — qlistview.h:105); tag == "item"
  (the node+8 copy vs "item" @0x5cfa08) → setPixmap(0,
  vleLoadPixmap("labsmall"@0x5cf590)) else "foldersmall"@0x5cfd70
  (setPixmap via the [0x644A24] resolver slot = setPixmap(int,
  QPixmap const&) — qlistview.h:108).

### 35d. Session state
- opie-vendor HEAD `57f7be14a`; trees clean.
- Remaining VLE: vleLoadPixmap/nk2LoadPixmap bodies; loadItem
  text-compare tail + procUp full trace; the NK2Dialog title-button
  mechanism (+32 setter); NK2Config load/createDir/groupIsEmpty/
  initGroup; NK2MessageBox leftovers (return-value convention,
  nk2LoadPixmap leg, adjustSize, C2, style-4 palette); parseRubric/
  converRichText/NK2TabBar/CTextEdit/NK2SearchFileDialog bodies;
  the vendor-QWidget inline-geometry layout (+72..+88).

## 36. Rounds 8r–8u (2026-12-16): the pixmap loaders + loadItem tail + procUp (opie-vendor ea244533b / f7712e99f / d142a96ec / c0a4a5629)

### 36a. vleLoadPixmap + nk2LoadPixmap (8r/8s)
- **vleLoadPixmap** @0x522240 INSTRUCTION-LEVEL: QPixmap pm(name, 0,
  Auto) (the [0x644B5C] stub); !isNull → return (the [pm+12]/
  [data+4] pair); else path = **PICS_PATH** + name + fromLatin1
  (".png", -1) (the [0x645E2C] slot = 0x648498 = &PICS_PATH
  "/pics/np1000/VLE/" — runtime-probed len 17; the vendor
  operator=-overwrites the name buffer — quirk); pm.load(path, 0,
  Auto). NO ".bmp" leg.
- **nk2LoadPixmap** @0x4545a4 — the round-5f implementation VERIFIED
  instruction-by-instruction: the direct-ctor isNull pair @0x454604;
  the png leg gate @0x4547b8-0x4547d0 = the isNull pair ALONE (the
  load() retval IGNORED — the round-5f "load() &&" fixed); the bmp
  leg final. The vendor prefix global = 0x647AB0 ([0x6446FC]+31408)
  — a THIRD copy of "/pics/np1000/nk2pub/" (0x647a70/0x647a90/
  0x647ab0 all hold it len 20 — probed; same value — kNk2PicPrefix
  stands).

### 36b. loadItem tail + procUp (8t/8u)
- **loadItem tail** (@0x4dab70-0x4db344) — decoded structure: the
  m_items QGList cleanup; s2 = firstChild(); the STACK VLNodeItem
  curNode(g_vlCurrentNode) (@0x4dab9c — [0x6462F4] = 0x4d1d9c =
  VLNodeItem(QDomNode&); the a1 = 0x647EA4); the currentItem branch +
  the firstChild fallback (scroll-to-top); the comparison state
  machine (operator==(QString,QString) ×3 — node->m_strName/m_strDir
  vs the current-text copies; the s4/s6/s7/s8 flags = the RELEASE
  guards; s0 = the last comparison result — sltu @0x4dae50); the
  match action @0x4daf14 INSTRUCTION-LEVEL: setCurrentItem(s2)
  (QListView vtable[151]) + setSelected(s2, TRUE) (vtable[149]) +
  verticalScrollBar()->setValue(itemPos(s2)). PENDING: the comparison
  operands — the implementation keeps the round-6c approximation. The
  vendor loadItem has NO setOpen.
- **procUp** @0x4db344 INSTRUCTION-LEVEL: g_vlCurrentNode = m_root
  .m_node; toElement; tagName == "root" (@0x5cfad0) → g_vlCurrent
  Node = QDomNode() + **accept()** (vtable[101] — the up-button at
  the root CLOSES the browser) + return; else parent = m_root.m_node
  .parentNode() (@0x4db4cc — the [[m_root]+24] = QDomNode vtable
  slot 6 = parentNode() const — VERIFIED via the libqte _ZTV8QDomNode
  reloc; **QDomNode IS polymorphic** — the m_node vptr at VLNodeItem
  +0); isNull → accept(); else setNode(parent) ([0x645BE0] = 0x4d148c)
  + loadItem(m_root) ([0x647844] = 0x4da8e4). VENDOR LAG reproduced:
  g_vlCurrentNode keeps the OLD node (setNode scanned: zero 0x7ea4
  references).

### 36c. Session state
- opie-vendor HEAD `c0a4a5629`; trees clean.
- Remaining VLE: the NK2Dialog title-button mechanism (+32 setter);
  NK2Config load/createDir/groupIsEmpty/initGroup; NK2MessageBox
  leftovers (return-value convention, adjustSize, C2, style-4
  palette); parseRubric/converRichText/NK2TabBar/CTextEdit/
  NK2SearchFileDialog bodies; the vendor-QWidget inline-geometry
  layout; VLFileBrowser D0/D1; the loadItem comparison operands;
  procIconViewItemClicked's !item path + merge/focus tail.

## 37. Rounds 8v–8x (2026-12-16): VLFileBrowser dtors + the NK2Config load/createDir (opie-vendor cf8fa5d0d / e81588404 / 4534f4acf)

### 37a. VLFileBrowser D0/D1 (8v)
- D1 @0x4dbe0c (420 B) / D0 @0x4dbfb0 (396 B) scanned: QGList::clear
  (the m_items list) + ~QGList ×3 + operator delete + the QString
  release tails — pure RAII. No losetuploop (contrast VLPkgBrowser),
  no widget deletes — the empty C++ dtor is complete.

### 37b. NK2Config::load + createDir (8w/8x)
- **NK2Config::load** @0x4471d4 (1556 B) CALL-FLOW-LEVEL:
  groups.clear() (the [0x6450B4] slot = 0x44d0c4 = QMap<QString,QMap
  <QString,QString> >::clear) + filename = path (the PROTECTED
  Config::filename — the 8g finding) + Config::read() (the [0x646144]
  slot → libqpe Config::read() — opie library/config.cpp:761: the
  missing-file path returns silently — gate-safe; the gate now
  exercises the real read). The new(12)/new(24)×2 + threading cluster
  @0x447264-0x4472d4 = the inlined QMap/iterator housekeeping —
  PENDING the detail trace.
- **NK2Config::createDir** @0x446500 (712 B) INSTRUCTION-LEVEL
  (return type corrected void → int): the recursive mkdir -p —
  dir.exists(path, TRUE) → 1 (qdir.h:162); i = path.findRev
  (fromLatin1("/",-1), -1, TRUE); if (!createDir(path.left(i)))
  return 0 (the [0x645DC8] slot = 0x446500 = ITSELF — the recursion;
  the failure path @0x446670 skips the mkdir); return
  dir2.mkdir(path, TRUE) (qdir.h:143).

### 37c. Session state
- opie-vendor HEAD `4534f4acf`; np1501 notes current; trees clean.
- Remaining VLE (the next session's queue):
  - NK2Config: groupIsEmpty @0x4499cc (2800 B) / initGroup @0x446b20
    (1716 B) / removeGroup @0x446140 (112 B) / D0 @0x4469cc (148 B);
    the load's inlined QMap cluster detail.
  - NK2MessageBox: the information/warning RETURN-VALUE convention
    (procEnterLab's beqz-s0 → showMainWindow(0) corner needs it);
    adjustSize @0x43e7b8 (1084 B); the C2 body; the style-4 palette
    path.
  - The big class group: parseRubric @0x4dcd18 (3644 B),
    converRichText @0x4e0ee8 (4420 B), NK2TabBar (~11 KB — C1 2384 /
    initUI 1516 / reNew 2656 / D1 1460 / D0 1436 / appendItem 672 /
    …), CTextEdit (the CRichText cluster), NK2SearchFileDialog
    (~6 KB — C1 1548 / start 504 / run 688 / getShortPathInfo 1988).
  - The NK2Dialog title-button mechanism (the +32 m_titleClicked
    setter — both browsers' procTitleButtonClicked dispatchers wait).
  - The vendor-QWidget inline-geometry layout (+72..+88 — the
    initUI APPROXIMATE move/setFixedSize arithmetic).
  - loadItem's comparison operands (the selection-restore state
    machine); procIconViewItemClicked's !item path + the merge/focus
    tail (@0x4db95c).

### 37d. Rounds 8y/8z addendum
- **initGroup** @0x446b20 (1716 B) PARTIAL (8y): the load's post-read
  group-cursor setup (the [0x644DD0] slot, called @0x4473f8 right
  after Config::read); the entry checks [[this]+4] (the
  QMapPrivateBase header region) — null → setGroup("DefaultGroup"
  @0x5ccda0); else the new-cluster → setGroup(<node+20 string>). The
  cluster detail pending the focused retrace — the stub no-ops.
- **removeGroup** @0x446140 (112 B) INSTRUCTION-LEVEL (8z): name.len()
  == 0 → tail Config::removeGroup() (the 0-arg libqpe version); else
  Config::removeGroup(name) + changed = TRUE (the PROTECTED Config::
  changed @+20; the tail path does NOT set it).
- **groupIsEmpty** @0x4499cc (2800 B) — the last NK2Config method
  pending (the [0x6455CC] slot — called @0x44a5cc from the neighboring
  class).

## 38. Rounds 8aa–8ad (2026-12-16): the return convention, the DIR-path null, the loadItem restore, the +32 finding (opie-vendor baaa6c12d / 68e67b1bf / d9facf839 / 6c4df067c)

### 38a. NK2MessageBox return convention + procEnterLab corner (8aa)
- The common impl @0x440DF4 ends: exec() → s0 = result (@0x441044) →
  delete the dialog (@0x441058) → **return s0 - 1** (@0x441060) →
  jr ra (@0x441090); the information/warning thunks (type 1/2 via
  the li a1 + the [0x644704]+3572 call) pass v0 through. So
  information/warning return **exec_result - 1** (0 = ACCEPTED).
  showBox returns the exec result; the wrappers return showBox(...) - 1.
- **procEnterLab corner RESOLVED** (the 8n documentation): the caller
  captures the v0 (move s0,v0 @0x4de5dc) BEFORE the releases; beqz s0
  @0x4de6f8 → showMainWindow(0) @0x4dec24. ACCEPTED → the bare main
  window opens; otherwise the QFile D1 + return.

### 38b. The DIR-path null + the loadItem restore (8ab/8ac)
- **procIconViewItemClicked DIR-path correction** (the 6e misread):
  the vendor @0x4db99c-0x4db9fc = QDomNode() default-ctor →
  operator=(&g_vlCurrentNode, **null**) (@0x4db9bc — the a1 = s0 =
  the FRESH NULL node, not the clicked one) → ~QDomNode → loadItem
  (m_root) → the 0x4db95c tail = cleanup ONLY (the 6d "merge/focus"
  note was speculative). **Entering a directory NULLS the tracker.**
  The !item guard confirmed (beqz @0x4db6a4 → the epilogue). The
  " -o loop " @0x5cfa3c misattribution (the real user = mountISO) and
  the "l"/"ll"/"all" @0x5cfd78-7a = DEAD .rodata strings (the 6d
  "pending sites" = refcount-op misattributions).
- **VLNodeItem(QDomNode&) correction** (the 4f note incomplete): the
  ctor @0x4d1dcc-0x4d1e44 = members ← shared_null THEN **setNode
  (node)** (@0x4d1e40 — the [0x645BE0] slot) — the ctor DERIVES
  tag/name/dir from the node.
- **The loadItem selection-restore RESOLVED** (the 8t PENDING
  cleared): curNode = VLNodeItem(g_vlCurrentNode) carries the
  tracker's derived properties; the MATCH LOOP walks the sibling
  chain (s2 = [s2+24] = the delay-slot nextSibling read @0x4dad60)
  with the THREE chained gates — tag (@0x4dac14) AND name
  (@0x4dade4) AND dir (@0x4dae3c; s0 = (v0>0) via the sltu
  @0x4dae50; the s4/s6/s7/s8 flags = the release guards); the match
  action @0x4daf14: setCurrentItem(s2) (vtable[151]) + setSelected
  (s2, TRUE) (vtable[149]) + setValue(itemPos(s2)); no match → the
  currentItem region → the fallback @0x4dafa8:
  setCurrentItem(firstChild()) + setSelected(firstChild(), TRUE) +
  setValue(0). The round-6c approximation (firstChild + setOpen)
  REPLACED — no setOpen in the vendor loadItem. The tracker writers
  complete: the DIR path NULLS it (→ the fallback), procUp keeps the
  old node (→ the match loop restores the pre-up item).

### 38c. The +32 setter FINDING (8ad)
- **The setter DOES NOT EXIST**: the binary-wide +32 object-store
  scan found ONLY stack spills (the one 0x44250c store = NK2MessageBox
  own field); NK2Dialog::ButtonClicked @0x43a888 doesn't write it.
  The field stays 0 → both procTitleButtonClicked dispatchers never
  fire → **the up/刷新 title buttons are VESTIGIAL**; the up
  navigation rides keyPress (Escape/Return → procUp — 6d). The queue
  item closes.

### 38d. Session state
- opie-vendor HEAD `6c4df067c`; trees clean.
- Remaining VLE: the big class group (parseRubric @0x4dcd18 3644 B,
  converRichText @0x4e0ee8 4420 B, NK2TabBar ~11 KB incl. NK2TabItem,
  CTextEdit/CRichText cluster, NK2SearchFileDialog ~6 KB); the
  vendor-QWidget inline-geometry layout (+72..+88 — the initUI
  APPROXIMATE arithmetic); the NK2Config initGroup/load inlined QMap
  clusters; NK2MessageBox C2 + style-4 palette (adjustSize/resizeEvent
  = absorbed, documented); groupIsEmpty = dead-in-flow (documented).

### 38e. The QWidget inline geometry RESOLVED (8ae)
- The layout (qwidget.h:579-580): **fpos@68 (x@68, y@72) + crect@76 =
  {x1@76, y1@80, x2@84, y2@88}** — QRect = {x1,y1,x2,y2}, QCOORD =
  Q_INT32 (qwindowdefs.h:150; qrect.h:130-133; geometry() = crect —
  qwidget.h:676; QColor = 8 B {pix, rgbVal} — qcolor.h).
- The initUI field reads: [this+72] = fpos.y, [this+76] = crect.x1,
  [this+84] = crect.x2, [this+88] = crect.y2.
- The exact formulas: setFixedSize(300, geometry().y()+height()-1-79)
  = **134** (the 8l "135" 1-px off — y2 inclusive); enter->move
  ((geometry().width()-enter->width())/2, textEdit.y()+textEdit.height
  ()-1+11) = **(125, 179)** (the 8l (125,181) 2-px off). The last
  APPROXIMATE in VLInstructor::initUI clears.

### 38f. The C2/about-box finding (8af)
- The (QWidget*, char const*) ctor @0x442000's ONLY caller = the
  unnamed factory @0x4421c0 (the new(188) + C1 + about-Qt-global
  setText path @0x442244/0x4422f4 — the "about box" builder) — and
  THAT factory has NO caller in the binary (no direct call, no GOT
  slot, no data reference beyond the .eh_frame FDE entries; not in
  dynsym) → **the about-box feature is DEAD CODE**. The queue item
  closes as dead.

### 38g. converRichText FULLY DECODED + string2img found (8ag; opie-vendor 362d55100)
- **converRichText @0x4e0ee8 (4420 B)** — CALL-FLOW-LEVEL complete:
  the return QString is built IN PLACE from rich @0x4e0f24 (o32 hidden
  return ptr); the body converts every <sub>x</sub>/<sup>y</sup> pair
  via string2img(x, VLE_TEMP_DIR, 0/1) and replaces the WHOLE pair
  span (open .. close+len(closing tag)) @0x4e1124/0x4e165c; the
  re-search index = open + img.length() @0x4e11c0/0x4e16f8;
  unterminated tag → skip to the next block @0x4e1348/0x4e188c;
  tail 0x4e1a00-0x4e202c = exception landing pads. String base
  [0x644700] = 0x5d0000 (probe); tags at base-368/-360/-352/-344.
  QRegExp ctor = (pattern, caseSensitive TRUE, wildcard FALSE).
- **string2img @0x4df210 (7384 B) DISCOVERED** — symtab:
  string2img(QString, QString, int); EXACTLY TWO callers, both in
  converRichText (the -27652(gp) slot 0x645adc scan) — the private
  sub/sup text→image renderer. PREFIX instruction-level
  @0x4df24c-0x4df514: replace(<br/>|&nbsp|;, QString::null) ×3 —
  X = [0x6451bc] = **QString::null** (libqte 0x5432d4; runtime probe
  0x2bcb52d4; data unicode=0 len=0) — then stripWhiteSpace == null →
  return null; the out-of-line second check @0x4e02ac (strip again,
  == "") is redundant-total. RENDER CORE @0x4df5ac+ PENDING 8ah:
  fontMetrics/QColor/QPixmap fill+save PNG/QPainter pen/'PNG' sig/
  QFileInfo::isFile/currentDateTime×7+arg×7 over %1%1%1%1%1%1 +
  %1%1%1%1/'<img src = "'+path+'" />'/'-'+'' strings; flag 0/1 =
  sub/sup variants.
- **Segment-map insight** (corrects a mid-session false alarm):
  LOAD#1 R+E VA = off+0x400000 (.text/.rodata/.MIPS.stubs — the
  dumpfn str@ 0x5cxxxx annotations are CORRECT), LOAD#2 R+W
  VA = off+0x440000 (.data/.got/.bss). The GP idiom re-verified by
  raw decode: lui 0x17 / addiu -18440 / addu t9 → GP = 0x64c6e0.
  The gdb-probe harness works: re-patch VLE.bp main @0x51af80 with
  0x0000000D (the patch had been lost), qemu -g, Z0 + c, m-reads.

### 38h. string2img FULLY DECODED (8ah; opie-vendor c0519ff9f)
- The complete render core @0x4df5ac+ (CALL-FLOW-LEVEL):
  - **Metrics**: the vendor QApplication::fontMetrics() returns
    QFontMetrics BY VALUE (qapplication.h:114 — vendor Qt). Two
    temps: h = height()+4 @0x4df5c8; w = width(s,-1) @0x4df614.
    QPixmap(w, h, -1) — the Optimization arg rides the stack 16(sp).
  - **Fill**: [0x6475c4] = &QApplication::active_window (libqte
    0x543f8c — probe + symbol verified); the PRIVATE static read
    DIRECTLY (the inlined activeWindow() pattern) — the reconstruction
    externs the mangled symbol _ZN12QApplication13active_windowE.
    Active → fill(colorGroup.background()) = [br+40]=br[Background
    =10].data+8 = QBrushData::color (QShared ref@0, style@4,
    color@8); else QColor temp + setRgb(240,243,248) (a1=240 from
    the 0x4df67c delay slot).
  - **Font**: the vendor copies the painter's internal cfont at
    QPainter+28 = 428(sp) — layout: uint flags@0, pdev@4, QColor
    bg_col@8 (8 B), bg_mode/rop/pu@16-18, QPoint bro@20 (8 B),
    cfont@28. QFont f = p.font(); f.setPointSize(12); p.setFont(f).
  - **Pen**: colorGroup.foreground() = [br+0].data+8; else
    setRgb(0,0,0) @0x4e03cc (a1=0 from the 0x4df71c delay slot).
  - **drawText**(0, 0, pm.width(), pm.height(), flags, s, -1, 0, 0)
    — w/h = the INLINE data->w/h reads via [392(sp)] = **pm.data**
    (the QWS QPaintDevice carries HANDLE hd → QPixmap = {vptr@0,
    hd@4, devFlags@8, painters@10, data@12}; QPixmapData : QShared
    {w@4, h@8}). Flags: sub = 20 = AlignBottom|AlignHCenter;
    sup = 12 = AlignTop|AlignHCenter — the +4 height is the offset.
  - **Filename**: `QString path;` default-ctor hoisted to 0x4df7a4
    (shared_null ref++, lazy makeSharedNull @0x4e03b0). Name =
    QString("%1%1%1%1%1%1") + SEVEN chained arg(value, 0, **10**) —
    the Qt 2.3.10 arg third param is the NUMBER BASE (qstring.h:387),
    not a fill; the stub = argElii. EACH call has its OWN fresh
    currentDateTime (six live: year/month/day/hour/minute/second +
    the SEVENTH DEAD msec arg — no %1 left, arg is a no-op; the
    cross-call skew = vendor timing quirk). The vendor QDate is
    POLYMORPHIC (virtual monthName/dayName — qdatetime.h:67-68;
    QDate = {vptr@0, jd@4}, QTime = {ds}, QDateTime = 12 B) — the
    object copies = {vptr = _ZTV5QDate+8, jd}. Path = dir + name +
    "-" + QString::number((unsigned long)(rand()*1000000000), 10)
    (SIGNED mult, mflo low-32, bit-preserving o32 conversion —
    negative products render huge) + ".png", regenerated while
    QFile::exists && QFileInfo::isFile (collision loop; the datetime
    part stays, only the rand part changes).
  - **Save/return**: pm.save(path, "PNG") — return IGNORED (vendor
    quirk); return = "<img src = \"" + path + "\" />"; cleanups
    @168/@164/@160, QFont/QPainter/QPixmap D1, shared @152 cleanup +
    epilogue @0x4df530. '%1%1%1%1' @0x5cfe5c = DEAD string.
- Toolchain lesson: the gdb-probe harness needed the VLE.bp re-patch
  (the sdbbp word had been lost); pre-main output (static-init) is
  expected in the log — the stop IS at main.

### 38i. parseRubric FULLY DECODED + the registry consolidation (8ai; opie-vendor 19b822895)
- **parseRubric @0x4dcd18 (3644 B)** — CALL-FLOW-LEVEL; the tail
  0x4dd710+ = exception cleanup pads:
  - QDomDocument doc("rubric") — the vendor name-ctor extension
    (qdom.cpp:5089). The PATH is GBK-encoded (codecForName("GBK",
    FALSE) — caseSensitive explicitly 0, vendor quirk) →
    fromUnicode → fopen(b.data(), "rb"); the CONTENT is UTF-8
    (fromUtf8) — the vendor asymmetry, literal. Whole-file
    fseek/ftell/rewind + new char[size+1] + fread + NUL + fclose.
  - Exits: fopen fail / setContent fail / root.tagName != "root" →
    return 0; loop end → return 1 (0x4dd69c).
  - str1 = root.attribute("ver", QString::null) — the explicit null
    via the 0x6451bc slot.
  - The sibling walk: row_id→str2, dms_id→str3, title→str4,
    kp→str5 (elem.text() each); then nextSibling.
  - The else branch = the REGISTRY SCAN: g_nodeTagList empty →
    loadDefaultTag once → re-check → still empty → skip the node;
    per index: locate(i)->data = VLTagItem; tag == it->code →
    text = elem.text(); text != "" → new rubricItem{idx, str} →
    rubric.items.append — ONE append per element (first non-empty
    match wins); text == "" → the scan CONTINUES.
  - **rubricItem** = the vendor new(8): {int idx@0, QString str@4}
    (0x4dd578 / 0x4dd56c+0x4dd59c — the shared_null init then the
    operator=). initTabBar maps idx → VLTagItem → name@+4.
- **CONSOLIDATION**: the round-8k `tabNameList g_tabNames` and the
  round-4g `QList<VLTagItem> g_nodeTagList` were TWO rebuild globals
  for the ONE vendor object @0x647e70 (symtab g_nodeTagList; the
  0x6468bc slot = its address — all 15 -24100(gp) sites). Now ONE:
  g_nodeTagList; initTabBar rewritten onto it (the documented guard
  deviation kept); tagRubricList gains the public append wrapper
  (QGList::append protected — qglist.h:88).
- **VLTagItem finalized**: code@0 = the parseRubric scan match field
  (the pinyin codes), name@4 = the initTabBar tab label.
- Arithmetic lesson (again): 0x64C6E0 − 24100 = **0x6468BC** — a
  mid-session mis-computation briefly "discovered" a phantom
  vleBulbChoice-thunk slot (0x6468B4); the probe confirmed the true
  slot. Always decode GP slots from the raw instruction word.

### 38j. The NK2TabBar small-method cluster + NK2TabItem core (8aj; opie-vendor 5bd1a2b55)
- **NK2TabBar fields**: +156 QMap<long,NK2TabItem*>, +168 the
  rightKeyPress gate int (semantics pending reNew/C1), +192 the
  carousel edge int, +208 the insert counter (= count() — `lw
  v0,208(a0)`), +240 the current.
- **Implemented**: count/insertItem (map[counter++] = item)/
  setCurrentItem (deactivate old, activate new, cur =, TAIL selected)/
  appendItem (new NK2TabItem(text, count, "nk2tabitem",
  "nk2tabitem_clk", 0,0,0) + insertItem + reNew)/selectionChanged
  (tail setCurrentItem)/leftbtnClicked (tail leftKeyPress)/
  keyPressEvent+focusInEvent (PURE QWidget base tails — probe
  [0x646fc0]/[0x646c3c])/leftKeyPress/rightKeyPress (the carousel:
  left — no wrap at 0, edge path --192; right — no wrap at count-1,
  special = gate168 < count && gate168 < count-edge192 → ++192).
- **NK2TabItem**: the 48-B priv {pxClicked@0, pxNormal@16, parent@32,
  active@36, pressed@37, text@40, id@44}; C1 @0x45e64c = QWidget
  base + init_param + setPixmap + setFixedWidth(63)/Height(25); the
  second vtable store at +36 = _ZTV+416 (the MI quirk, documented
  not reproduced); setPixmap: nk2LoadPixmap(base)→+16,
  nk2LoadPixmap(clicked)→+0; setPixmapData CROSSED (p2→+0, p1→+16);
  setActive; mousePress (pressed=1, base tail); mouseRelease
  (clicked(id) + pressed=0 + base tail); **clicked(int) = the SIGNAL**
  (activate_signal "clicked(int)" @0x5d35c0).
- **TWO LOAD-RESOLUTION ARTIFACTS** (zero-file-value slots resolved
  at load to WRONG symbols): rightbtnClicked tail =
  QListViewItem::setOpen (probe 0x2babfec4 = libqte 0x34dec4 — broken
  self-call; intent = rightKeyPress by leftbtn symmetry);
  mouseRelease tail = QWidget::setFocusProxy (probe 0x2ba5be84 —
  broken; intent = mouseReleaseEvent). Both → the intended target in
  the reconstruction, documented deviations. (leftbtnClicked's slot
  was PRE-FILLED 0x45c020 = leftKeyPress — internal targets fine;
  the zero-slot runtime resolution is the buggy path.)
- **The appendItem INT-ARG artifact**: the vendor libqte's sret
  QString ctors return the new QStringData* in v0 (NOT the dest —
  verified at libqte 0x13e934's epilogue: `sw v0,0(s1)` then no v0
  set) — so the vendor's NK2TabItem id = the QStringData* of
  'nk2tabitem' (a heap pointer); the count() call at 0x45c1e0 exists
  and its result is dropped — the source intent = count(). The id's
  ONLY consumer = the clicked(int) emit (0x45df78). We pass count()
  (documented deviation).
- **Arithmetic lessons** (again): 26816 = 0x68C0 → the setCurrentItem
  signal slot = 0x645E20 (NK2TabBar::selected @0x5b2774) — a mental
  slip briefly produced a phantom QVBoxLayout tail call; dumpfn's
  annotations were right. ALWAYS decode GP slots from the raw word /
  python, never mentally.
- **PENDING (NK2Tab family)**: C1 @0x459020 (2384 B) + initUI
  @0x458a34 (1516 B) + reNew @0x45b3ac (2656 B) + D1/D0 + NK2TabItem
  D1 + NK2TabButton (drawButton @0x45d180, C1 @0x45d27c, D1
  @0x45ddb8).

### 38k. NK2TabBar C1 + initUI + the NK2TabButton skeleton (8ak; opie-vendor 048f7026a)
- **C1 @0x459020 (2384 B)** — IMPLEMENTED:
  - QWidget(parent, name, **0x100000 = WResizeNoErase**) @0x459070
    (the lui a3,0x10).
  - The field inits @0x459124-0x45918c: +160/+161 = 1; +162 = arg2
    (the left-reparent guard); +163 = arg3 (the compact path);
    +164 = 1; +168 = 4; +172 = the null QString (the shared_null
    ref++ @0x459110-0x459174); +176/+180 = 0; +184 = 63 (btnW);
    +188 = 25 (btnH); +192/+208/+212/+232/+240 = 0.
  - The map init (new(12) {ref=1,0,header} + new(24) node + the
    inline tree-clear @0x459198-0x4593a4) = the QMap member default
    ctor (behaviourally). **The ref!=1 twin @0x459570 = UNREACHABLE**
    (a fresh map is always ref 1). The second vtable at +36 =
    _ZTV9NK2TabBar+416 @0x45908c — the MI quirk, not reproduced.
  - **initUI @0x458a34 (1516 B)** — IMPLEMENTED: the two NK2TabButton
    arrows (new(188)): nk2tableft/_clk/_gry → +200; nk2tabright/
    _clk/_gry → +196; connect(button, SIGNAL(clicked()), bar,
    SLOT(left/rightbtnClicked())) — clicked is QButton's signal.
    **PREFIX CORRECTION: SLOT="1", SIGNAL="2" (qobjectdefs.h:102-104)
    — the earlier session note had them swapped.**
  - The points: +224 = (176+30+164+180, 0) = (31,0); +216 = (-1,0)
    (written AFTER the 0-init — the final value wins). The left
    reparent (vslot 57 = **QWidget::reparent** — probe) guarded by
    arg2.
  - **QScrollView(this, "scroll", 2064 = WStyle_Tool|WStyle_Customize)
    → +204**; setVScrollBarMode(AlwaysOff=1) vslot 113,
    setHScrollBarMode(AlwaysOff=1) vslot 114, setResizePolicy
    (Manual=1) vslot 110 — all three probe-verified via the RUNTIME
    libqte vtables (the file vtables are zero — load-resolved).
  - The bool#2 branch: compact → +232 = ((63+1)+1)*4 + 31 = (291,0),
    setFixedWidth((1+63)*4+3 = 259), setFixedHeight(25+4 = 29);
    else setFixedWidth(259), setFixedHeight(63+2 = 65). The delay-slot
    adds land IN the callee. Then the scrollview reparent(bar,
    (31,0), TRUE).
- **NK2TabButton : QButton** — qbutton.h EXISTS in the vendor tree;
  libqte exports the full QButton class (drawButton/clicked/pressed/
  animateClick/...). The skeleton: the ctor saves the three state
  names; PENDING: the 3 QImage ctors, the [0x64735c] call,
  setBackgroundOrigin, the name comparisons + image loads (C1 1116 B),
  drawButton @0x45d180, D1 @0x45dbfc. No Q_OBJECT (no NK2TabButton::
  staticMetaObject — QButton's serves).
- **VLInstructor::initUI: new NK2TabBar(TRUE, TRUE, this, 0)** — both
  guards active in the vendor flow.
- **Delay-slot trap #3**: [68(sp)] = this+156 (the sw is the jalr's
  DELAY slot — stores the PRE-call v0 = this+156, not the new()
  result) — the s3 chain = the map d-pointer, ref==1 fast path.
  ALWAYS check jalr delay slots before attributing v0.
- **PENDING (NK2Tab family)**: reNew @0x45b3ac (2656 B — the
  +168/+192 semantics, the +212 save, the connect/disconnect churn
  with "2clicked(int)"/"1selectionChanged(int)" @0x5cd03c/4c), the
  NK2TabItem D1, the NK2TabBar D1/D0, NK2TabButton C1/drawButton/D1.

### 38l. reNew @0x45b3ac — SKELETON decoded (round 8ak follow-up; no commit — groundwork)
The 2656-B renderer's structure (the inlined QMap internals = the
bulk; the semantic core extracted):
- **The edge buttons** (0x45b3e4-0x45b448 + 0x45bd0c/0x45bd38):
  vtable slot 15 = **QWidget::setEnabled** (probe: runtime
  _ZTV7QWidget+8+60 = setEnabled — VIRTUAL in the vendor Qt):
  `cur == 0 → left.setEnabled(FALSE) else left.setEnabled(TRUE);
   cur >= count-1 → right.setEnabled(FALSE) else right.setEnabled(TRUE)`.
- **QMapNode layout** (qmap.h:47-82): left@0, right@4, parent@8,
  color@12, **data@16 (the NK2TabItem*)**, key@20 (long) — the
  new(24) node of the C1 map init; the copy-churn at 0x45b4d0+ copies
  +12/+16/+20 = color/data/key.
- **The per-node block** (0x45bb00-0x45bb5c): 
  `connect(node->data, SIGNAL(clicked(int)), bar, SLOT(selectionChanged(int)))`
  — '2clicked(int)' = SIGNAL, '1selectionChanged(int)' = SLOT
  (the corrected prefixes); `[bar+212] = node->data` (the x212 = the
  LAST item); then **vslot 111 = QScrollView::addChild(QWidget*, int,
  int)** (probe: runtime _ZTV11QScrollView+8+444) — 
  `addChild(item, s7 * (m_btnW184 + m_x164) = s7*64, 0)` — the
  horizontal 64-px tab strip; s7 = the per-node counter (0x45bb90/
  0x45bc00 += 1).
- **The edge192 walk** (0x45b958-0x45b9a4): `a3 = m_edge192;
  blez → skip; walk the node chain a2 times (a2 != edge192) → s4 =
  the node at the edge192 offset` — the carousel window start.
- **The disconnect** (0x45b738-0x45b74c):
  `QObject::disconnect(node->data, SIGNAL(clicked(int)), bar,
  SLOT(selectionChanged(int)))` — the churn around the connects.
- **The tail** (0x45bc88-0x45bcd4): vslot 57 reparent(?, bar, 0,
  m_pt232, TRUE) + TAIL QWidget::update(bar).
- **PENDING full trace**: the 2-3 map-copy regions (the compiler's
  per-path duplication), the exact loop nesting (the edge192 walk vs
  the s7 counter vs the disconnect/connect ordering), the reparented
  object at the tail, the +212 consumer.

### 38m. NK2TabButton C1 IMPLEMENTED (8al; opie-vendor dcef17e83)
- The vendor @0x45d27c (1116 B): QButton(parent, name, **0**) base;
  the vptr + the second vtable at +36 = _ZTV12NK2TabButton+464 (the
  MI quirk family — NK2TabBar +416, NK2TabItem +416, NK2TabButton
  +464 — all not reproduced).
- The three **QImage = the 4-B pointer** (Qt2) at +172/+176/+180
  (default ctors); +184 = the null QString (the shared_null ref++,
  consumer pending).
- **setFocusPolicy(NoFocus=0)** via the [0x64735c] slot @0x45d364 —
  probe: QWidget::setFocusPolicy (a direct PLT call — the zero-slot
  family resolves to library functions); the tab buttons are NOT
  focusable. **setBackgroundOrigin(1 = ParentOrigin)** @0x45d380
  (qwidget.h:413 — WidgetOrigin=0, ParentOrigin=1).
- The per-name loads — the null tests = operator==(QString,
  QString::null) (the [0x6451bc] slot — the isNull semantics: a
  GENUINE null skips): clickedName != null → imgClicked; normal !=
  null → imgNormal; **gray ALWAYS** → imgGray = nk2LoadPixmap(gray)
  via the QImage::operator=(QPixmap const&) (qimage.h:90). The
  initUI literals are never null — all three always load. The
  null-branch empty-temp churn (0x45d3b0-0x45d3f8) = the
  already-default images (no-ops). The exception path 0x45d594+
  (the QImage D1 ×3 + QButton D2 + rethrow) — landing pads.
- **QMapNode layout** (qmap.h:47-82 — for the reNew round): left@0,
  right@4, parent@8, color@12, **data@16 (the NK2TabItem*)**, key@20.
- **PENDING (NK2Tab family)**: reNew full trace (§38l skeleton),
  drawButton @0x45d180 (252 B — the three-state render), the dtors
  (NK2TabButton D1 @0x45dbfc 408 B, NK2TabItem D1 @0x45e8e4 376 B,
  NK2TabBar D1/D0 @0x45a2c0/0x45a874).

### 38n. NK2TabButton::drawButton IMPLEMENTED (8am; opie-vendor 771f597ff)
- The vendor @0x45d180 (252 B) — the three-state render; every
  private-field check maps to an EXACT public accessor:
  - [+56]&2 = widget_state & **WState_Disabled** (qnamespace.h:119)
    — the QWidget layout: winid@52, widget_state@56, widget_flags@60,
    bitfields@64, fpos@68 (the geometry-round anchor confirms) —
    = **!isEnabled()** (the inline testWState qwidget.h:673 — the
    exact local bit test, no parent walk).
  - [+164]&4 = the QButton bitfield word (btext@156, bpixmap@160,
    bitfields@164, d@168; toggleTyp:2/buttonDown:1) = **isDown()**
    (qbutton.h:183 — `return buttonDown`).
  - [img.data+32] = **QImageData::bits** (qimage.h:200-208: QShared
    ref@0, w@4, h@8, d@12, ncols@16, nbytes@20, bitordr@24, ctbl@28,
    bits@32) = **!isNull()** (qimage.h:99 — `data->bits == 0`).
- The three drawImage(2, 0, img, 0, 0, -1, -1): dx=2 pre-branch
  @0x45d1ac; the dy=0 + the x1/y1/w/h stack args @0x45d1ec/0x45d24c.
  The GRAY path UNCONDITIONAL (no bits check, no base fallback); the
  clicked/normal paths fall back to the TAIL QButton::drawButton on
  the null image (0x45d240).
- Structure: disabled → gray; else isDown → clicked-if-loaded else
  base; else normal-if-loaded else base.

### 38o. reNew FULLY DECODED + IMPLEMENTED (8an; opie-vendor 2c2392268)
- **The structure** (the inlined QMap detach/copy churn @0x45b450-
  0x45b94c = the copy-on-write guards, invisible at ref 1):
  1. The edge buttons: vtable **slot 15 = QWidget::setEnabled**
     (runtime-probed) — cur==0 → left disabled; cur>=count-1 → right
     disabled (the else arms enable).
  2. **PHASE 1** (L2, 0x45b5b0-0x45b7ec): s4 = the MINIMUM
     (header->left — the Qt2 QMap sentinel: header->parent = root,
     header->left = minimum, header->right = maximum — qmap.h:340);
     per node: m_x212 = item; **disconnect(item, SIGNAL(clicked(int)),
     bar, SLOT(selectionChanged(int)))** (Block A — the 0x6470ec slot
     = QObject::disconnect, the strings @0x5cd03c/4c); the plain
     in-order successor; s4 == header → Phase 3. **EVERY node loses
     its clicked connection.**
  3. **PHASE 3** (L1, 0x45b950-0x45b9a4): edge192 <= 0 → the window
     starts AT the minimum (the blez @0x45b960 **SKIPS the s7=0** at
     0x45b964 — the vendor runs Block B on the CALLER's s7 register
     there — register-garbage path; the source intent = x = 0 —
     documented deviation); else s4 = succ^edge192(minimum), s7 = 0.
  4. **PHASE 4** (L3, 0x45b9a8-0x45bbf8): per node: **connect**(item,
     clicked(int), bar, selectionChanged(int)) (Block B — the
     0x64706c slot); m_x212 = item; **m_scroll204->addChild(item,
     s7*(btnW184+x164) = s7*64, 0)** (vtable slot 111 =
     **QScrollView::addChild** — probe); s7++; successor; s4 == header
     → tail. **Only the WINDOW items keep their connections** — the
     scrolled-off-left ones stay disconnected (vendor quirk,
     literal).
  5. **THE TAIL** (0x45bc80): **m_right196->reparent(this, 0,
     m_pt232, TRUE)** + TAIL update() — the carousel layout complete:
     left@(-1,0) [C1], scroll@(31,0) [C1], right@m_pt232=(291,0)
     compact — [◄][tabs][►].
- **The traversal rebuild**: the keys = the DENSE insertion counters
  (insertItem map[count++], no removals) → the in-order walk = the
  key order 0..count-1. **Qt 2.3.10's QMapIterator has NO toFront/
  isNull and NO QMap ctor** (qmap.h:102-104 — only (), (QMapNode*),
  copy) — the vendor source reached the tree internals; the rebuild
  walks the dense keys (identical order/effects). The per-iteration
  detach checks not reproduced (content-identical). The vendor's
  edge192-walk past the end WRAPS the tree (no header check in L1);
  ours clamps (defensive, documented).
- **m_x212 retyped NK2TabItem*** — the +212 slot = the item pointer
  (Phase 1: the pre-disconnect store @0x45b73c; Phase 4: the
  post-connect store @0x45bb30 — addChild reads it back @0x45bb4c).
- **Branch-target arithmetic note**: this objdump computes targets
  as PC+4+off*4 (the standard MIPS formula — the offset is relative
  to the delay-slot PC); a mental PC+8 slip once produced a phantom
  4-byte mismatch. Use objdump's targets; verify words in python.
- **PENDING (NK2Tab family)**: the dtors (NK2TabButton D1 @0x45dbfc
  408 B, NK2TabItem D1 @0x45e8e4 376 B, NK2TabBar D1 @0x45a2c0
  1460 B / D0 @0x45a874 1436 B).

### 38p. The NK2Tab family dtors DECODED — the family is COMPLETE (8ao; opie-vendor 14731592c)
- **NK2TabButton D1 @0x45dbfc (408 B)**: vtable reset; the QString@184
  release; the QImage D1 ×3 @0x45dc78-0x45dcb0; QButton D2 @0x45dcc0;
  operator delete @0x45dcd8 — ALL automatic in C++ (members + base) —
  the empty body stands.
- **NK2TabItem D1 @0x45e8e4 (376 B)**: vtable reset; if (priv) (the
  priv==0 guard @0x45e920 = the delete-null no-op): the QString text
  release (priv+40), the QPixmap D1 ×2 (priv+0/+16), operator
  delete(priv) @0x45e9a4; QWidget D2 — IMPLEMENTED as
  `delete m_priv` (the priv holds every member).
- **NK2TabBar D1 @0x45a2c0 (1460 B) / D0 @0x45a874 (1436 B)**:
  vtable reset; the QString@172 release (deleteSelf @0x45a350); the
  QMap teardown (the ref-- guard @0x45a36c-0x45a380, the
  QMapPrivate::clear recursive node free @0x45a438-0x45a594, the priv
  free); QWidget D2 @0x45a5a4 — which destroys the CHILDREN (the two
  arrows + the QScrollView; **the items live under the scrollview
  viewport via addChild** — the whole widget tree goes with it);
  operator delete @0x45a5bc. All automatic — the empty body stands.
- **THE NK2TAB FAMILY IS COMPLETE**: C1/initUI, appendItem,
  insertItem, setCurrentItem, count, reNew (the carousel), the
  keyPress/button handlers, the NK2TabItem core, NK2TabButton
  C1/drawButton, the dtors. The only deviations: the two
  load-resolution artifacts (rightbtn→setOpen, mouseRelease→
  setFocusProxy) + the reNew blez-path s7 garbage + the edge192
  wrap-clamp — all documented.

### 38q. The CTextEdit vtable-corruption PHANTOM corrected + slot 34 = setFocus (8ap; opie-vendor 9a6a33cf2)
- **§35a CORRECTION**: the "CTextEdit vtable corruption" was a
  MISREAD — the raw word at C1 0x4e659c = `lw v0,-28064(gp)` →
  slot 0x64C6E0 − 0x6DA0 = **0x645940** (not 0x645960 — the old
  session's slot arithmetic slipped by 0x20), and [0x645940] =
  0x643978 = **_ZTV9CTextEdit**. C1 sets the CORRECT vptr
  0x643980 = _ZTV+8. (The old "runtime probe = 0x5ca390" probed the
  WRONG slot — 0x645960 does hold the QString::find PLT, but nothing
  reads it.)
- **The vtable map** (vptr 0x643980): [0]/[1] ~CTextEdit D1/D0;
  [4]/[5]/[9] metaObject/className/initMetaObject — **CTextEdit IS A
  Q_OBJECT**; [50] setGeometry(QRect) weak; [55] heightForWidth;
  [67] keyPressEvent; [69]/[70] focusIn/Out; [75] resizeEvent;
  [77] showEvent; [88] paletteChange; [93]/[94] setWState/setWFlags
  weak; [124]-[128] the viewport*Event overrides; [130]
  drawContentsOffset; **[135] the VIRTUAL setText(QString const&,
  QString const&) @0x4ed5dc (1164 B)**; [136] text(); [137]
  context(); [140]/[141] the _ZThn36_ thunks (the +36 secondary base
  — the nk2 MI family).
- **The relocations**: the vtables DO carry standard R_MIPS_REL32
  (.rel.dyn — 6040 entries) — the "no relocations" note applies to
  the .got CALL slots only. Slot 34 ([0x643a08]) =
  **QWidget::setFocus()** — the procEnterLab call @0x4de0ac
  ([vptr+136]) — the old "statically unidentifiable" comment resolved;
  **the rebuild now makes the call** (setFocus after
  setMimeSourceFactory — verified in the object: lw v0,0(a0);
  lw t9,136(v0); jalr).
- **The CRichText engine fields** ([this+192], built by init
  @0x4e5efc 1640 B — new engine + QColorGroup ctors/copies + QColor
  assigns + '<p></p>' @0x5cfeb0 + the 'qt_resizetimer' QTimer
  @0x5cfeb8 + the connects '2timeout()'→'1doResize()'/'1doAutoScroll()'):
  +8 factory (mimeSourceFactory @0x4e5920 — defaultFactory fallback
  when 0), +12 text QString (text() @0x4e5628), +20 context QString
  (context() @0x4e55e0), +32 QColorGroup (paper() @0x4e57d4 =
  .brush(role 9); paperColorGroup() @0x4e5304 = +32 itself), +68
  format int (setTextFormat @0x4e5374 stores then tails the virtual
  setText(&+12, &+20)). setText(QString const&) @0x4e52e0 = the
  tail virtual setText(text, null) via [vptr+540]. setMimeSource-
  Factory @0x4e540c = viewport(); [vp+8] = f; tail update(vp) — the
  vp+8-vs-+8 mismatch + the 0x4e5450 local twin ([vp+0] = a1) pending.
- **C1 details**: QScrollView(parent, name, **0x800000**) base +
  vptr + init() + the +36 = _ZTV+568 secondary vptr.
- **THE CLUSTER** (dedicated multi-round project): createRichText
  4608 B, doSelection 1852, updateLayout 828, clearSelection 852,
  selectAll 540, doAutoScroll 252, heightForWidth 380, paletteChange
  136, focusInEvent 108, the two ~CTextEdit (1016/1036), + the
  CRichTextFormatter/CRichTextCharFormat/CRichText engine.

### 38r. NK2SearchFileDialog small-method batch (8aq; opie-vendor a10fc1a5e)
- **The fields** (initUI @0x44ddf0 fragment): +172 = the info QLabel
  (new 228 @0x44e0a8; setAlignment vslot 21; setFixedWidth 185);
  +176 = the QVBoxLayout(this,10,8) holder (new 88 @0x44e130);
  +180/+184 = the QString pair (info / last-shown); +196/+200 =
  timer ids; +204 = the state.
- **showEvent**: QTimer::singleShot(10, this, SLOT(run())) — the
  search kicks off 10 ms after the show; tail QWidget::showEvent
  (probe). run() → public slots (meta-object resolution).
- **closeEvent**: the PURE tail QDialog::closeEvent (probe 0x647794).
- **stop**: **puts("void NK2SearchFileDialog::stop(void)")** — the
  vendor debug print @0x5ccdb8, quirk literal; state 1 → 3 + return;
  state 3/other → return; state 0/2 → tail vtable[102] =
  QDialog::reject.
- **keyPressEvent**: null guard; Key_Escape(4096) → tail stop; else
  tail QDialog::keyPressEvent.
- **updateInfo**: the equal check WITHOUT processEvents on the equal
  path; shown184 = info180; label vtable[113] = **QLabel::setText**
  (QLabel's vtable = 524 B — slot 113 in range; libqte .rel.dyn
  _ZTV6QLabel+8+452 → R_MIPS_REL32); label->update(); the TAIL
  processEvents — **NON-STATIC** (qapplication.h:133) with the junk
  this (the a0 = saveRecentToFile-code-bytes load @0x44dd18 —
  harmless, the member never derefs this); qApp->processEvents()
  the clean equivalent.
- **timerEvent**: null guard; id == +196 → updateInfo; id == +200 →
  state==2 ? killTimers + tail vtable[101] = QDialog::accept : tail
  QObject::timerEvent; other → tail QObject::timerEvent (probe
  0x6455f8).
- **PENDING**: start/run/searchDir/getShortPathInfo/initUI/C1/dtors.

### 38s. NK2SearchFileDialog start/run + the state machine (8ar; opie-vendor d1bdea26f)
- **start @0x44f96c (504 B)**: the QValueList copy-assign paths →
  +188 (the dir queue — the ref++/old-release churn; the delay-slot
  store @0x44faf0 = the priv pointer); the QString operator= ext →
  +192; **startTimer(60) → +196** + **startTimer(100) → +200**. The
  state is NOT set here.
- **run @0x44f6bc (688 B)**: state(+204) = **1 (RUNNING)**; the
  count read ONCE ([priv+8]); per element: **searchDir(&list[i])**
  (the direct call @0x44f860); the QValueList **DETACHING
  operator[]** (qvaluelist.h:383 — `T& operator[](uint i) { detach();
  return sh->at(i)->data; }`) = the vendor's per-iteration detach
  churn + the node walk; the assert:
  `qWarning("ASSERT: \"i <= nodes\" in
  /home/1500/source/np1500_sdk/qt-2.3.10/include/qvaluelist.h (284)")`
  @0x44f8cc — **THE VENDOR BUILD PATH LEAKS: np1500_sdk** — the
  assert warns and continues; after each: state == 3 (stop fired) →
  break; loop end/break → state = **2 (DONE)** @0x44f894.
- **The full machine**: showEvent → singleShot(10) → run; run:
  1 → per-dir searchDir → (3-break) → 2; the 100-ms timer → state 2
  → killTimers + accept; stop() during search → 3 → run breaks → 2
  → the next tick accepts.
- **+188 = QValueList<QString>** — QStringList = `class QStringList :
  public QValueList<QString>` (qstringlist.h:51) — NOT QList<QString>
  (the QGList wrapper — wrong: no refcount/detach semantics). The
  node = {next@0, prev@4, QString data@8} — 12 B (the new(12) churn).
  The field layout closes: +172 label, +176 layout, +180/+184 the
  QString pair, +188 list, +192 ext, +196/+200 timers, +204 state →
  **sizeof 208 = the vendor's new(208)** ✓.
- **moc lesson**: moc's simplified parser chokes on a `class X :`
  pattern inside a header comment — reword.
- **PENDING**: initUI (1400 B), C1 (1548 B), the dtors.
  (searchDir + getShortPathInfo landed in 8as — see §38t.)

### 38t. NK2SearchFileDialog searchDir + getShortPathInfo FULLY DECODED (8as; opie-vendor 7bfafe14e)
- **getShortPathInfo @0x44e368 (1988 B)** — the friendly-name
  converter, **returns QString** (the skeleton's `void` was WRONG —
  the sret slot in a0 IS the return object; `move s3,a0` @0x44e39c
  keeps the SLOT, not v0):
  1. `s = path` (the copy-ctor @0x44e398 — the libqte copy-ctor
     writes `other.d` to `*a0` and returns the **new refcount** in v0,
     libqte 0x13d8ac — NOT QStringData*, NOT the dest);
  2. `s.startsWith("/mnt/UsrDisk")` @0x44e3c0 →
     `s.replace(0, 12, codecForName("GBK")->toUnicode(本地磁盘:))`
     @0x44e460 (the 12 = the prefix length; the GBK bytes
     `\xb1\xbe\xb5\xd8\xb4\xc5\xc5\xcc:` @0x5ccdf4);
  3. else `startsWith("/mnt/mmc")` @0x44e51c →
     `replace(0, 8, toUnicode(存储卡:))` @0x44e5bc (the GBK bytes
     `\xb4\xe6\xb4\xa2\xbf\xa8:` @0x5cce00);
  4. the length check @0x44e4c0 reads **QStringData.len ([d+12])** —
     the layout ref@0/unicode@4/ascii@8/len@12 (qstring.h:337):
     `len < 21` → return s; else `left(10) + "..." + right(10)`
     (the left @0x44e5f8, the fromLatin1("...",-1) @0x44e634, the
     right @0x44e6ac, the final operator= into the slot @0x44e6fc).
     **The vendor "short" form is 23 chars — LONGER than the 21+ it
     replaces** (reproduced literally).
- **searchDir @0x44eb2c (2960 B)** — the per-directory search:
  1. `QDir d(dir, null, 16, 7)` @0x44eb68 — sortSpec 16 =
     **Name|IgnoreCase** (QDir::Name = 0x00, IgnoreCase = 0x10,
     qdir.h:74-83) + filterSpec 7 = **All** (qdir.h:59) — **both are
     the ctor defaults, passed explicitly** (behaviourally
     `QDir d(dir)`); `absPath()` @0x44eb98;
  2. `getShortPathInfo(abs)` → **m_info180** (@0x44ebb8-0x44ebdc);
  3. `cmd = 'find %1 -name "*%1" -print > /tmp/sslfile.lst'`
     @0x5cce08 `.arg(dir,0)` @0x44eca8 `.arg(m_ext192,0)` @0x44ecc8
     (the two %1 — the QString::arg(QString,int) stub @0x6476f8);
  4. the **DOUBLE GBK conversion**: `codecForName("GBK")->
     fromUnicode(cmd)` → `printf("cmd: %s\n", ba.data())`
     @0x44ed64-0x44edac (the QByteArray/QCString data() =
     [array_data+4], qgarray.h:51-55), THEN a **second** fromUnicode
     → `system(bytes)` @0x44edd4-0x44ee18 — the shell-out;
  5. `QFile f("/tmp/sslfile.lst")` @0x5cce44 @0x44ee40;
     `if (f.exists()) f.open(IO_ReadOnly)` @0x44f004 (the mode 1 =
     **IO_ReadOnly**, qiodevice.h:61 — NOT WriteOnly);
  6. the read loop @0x44f124: `atEnd()` OR `state(+204)==3` (stop()
     fired) OR `readLine(line,1024) == -1` → exit; else strip the
     newline (`QRegExp("\n")` @0x44f1bc — caseSensitive=TRUE/
     wildcard=FALSE are the defaults), **latin1()-round-trip** the
     bytes through `codecForLocale()->toUnicode` @0x44f1f0-0x44f218
     (the readLine latin1-decode → the GBK re-decode — latin1()
     returns `const char*`, qstring.h:504), `getShortPathInfo(line)`
     → m_info180, **emit oneFileHaveFound(line)** @0x44f0f4 (the
     signal body @0x5b0584 → VLPkgBrowser::addOnePackage),
     `qApp->processEvents()` @0x44f114;
  7. exit: `f.close()` @0x44f288; the cmd/QDir/QFile temporaries
     destroy (RAII here).
- **The junk-this processEvents**: the vendor's processEvents call
  @0x44f114 carries a **junk a0** (clobbered by the emit's
  activate_signal_strref tail-call) — `QApplication::processEvents()`
  → `processEvents(3000)` **never touches this**
  (qapplication_qws.cpp:2827), so it is behaviourally
  `qApp->processEvents()` (reproduced that way).
- **Documented deviations (NOT reproduced)**: (a) the file-absent
  path's stray `makeSharedNull()` call @0x44efe8 — a no-op quirk;
  (b) the **EH refcount save/restore dance** around exists()
  @0x44eec8-0x44ef44 (the `.gcc_except_table` is active; the
  ref++/ref-- is exception-cleanup machinery — behaviourally just
  the `if`).
- **The QCString sret [a0+4] artifact**: the vendor's fromUnicode
  caller reads the returned QCString at `[a0+4]` (0x44ed98
  `lw v0,84(sp)`), but a standard-gcc build writes it at `[a0]`
  (verified: my sret_test.o `sw v0,0(s0)`) — a vendor-build ABI
  artifact. The libqte wrapper (0x14a514) passes a0 down and returns
  `v0 = a0`. **The gate does NOT exercise searchDir** (no /mnt dirs
  in the test env), so the standard-convention reconstruction is
  correct at behaviour level; the artifact is documented, not
  reproduced.
- **GBK literals** (hex-escape macros, the vlfile.cpp convention):
  本地磁盘: = `\xb1\xbe\xb5\xd8\xb4\xc5\xc5\xcc:`, 存储卡: =
  `\xb4\xe6\xb4\xa2\xbf\xa8:` — both verified byte-exact against
  the vendor rodata.
- **PENDING**: initUI @0x44ddf0 (1400 B), C1 @0x450170 (1548 B),
  the dtors @0x45077c/0x451078/0x451dbc. (All landed in 8at —
  see §38u.)

### 38u. NK2SearchFileDialog initUI + C1 + dtors + the +168 layout fix (8at; opie-vendor d6a76e99d)
- **initUI @0x44ddf0 (1400 B) FULLY DECODED**:
  1. `QPalette pal = palette()` (copy-ctor @0x44de1c) +
     `pal.setColor(Foreground, Qt::white)` (@0x44de40 — the
     **[0x644f10] probe = &Qt::white** (libqte .data 0x5262e8),
     role 0 = Foreground — the white text on the dark popup bg) +
     `setPalette(pal)` (vtable[22] @0x44de58);
  2. `setCaption(tr("Search"))` (vtable[30] @0x44de98 — the tr() =
     `QApplication::translate("NK2SearchFileDialog", ...)`);
  3. `setGeometry(QRect)` (**vtable[50]** @0x44def8 — NOT setCaption;
     the vendor GLOBAL QRect @0x647a74, **runtime-probed
     (57,67,261,145)** = a 204×78 dialog; the .bss init source not
     found statically — the probed values are used, documented);
  4. `setBackgroundPixmap(nk2LoadPixmap("bg_popup_large"))`
     (**vtable[21] = setBackgroundPixmap** — the 8aq "setAlignment
     vslot 21" guess was WRONG; the pixmap @0x5cb784);
  5/6. the two QLabels — **+168 = QLabel(tr("搜索..."), this, 0)**
     (the new(228) @0x44dfb8), **+172 = QLabel(this, 0)** (the
     new(228) @0x44e0a8, NO text) — each `setBackgroundOrigin
     (ParentOrigin=1)` + the same bg pixmap + `setFixedWidth(185)`;
  7. `QVBoxLayout(this, 10, 8)` (+176, the new(88) @0x44e114) +
     `addWidget(+168)` + `addWidget(+172)`;
  8. `QPEApplication::setInputMethodHint(this, AlwaysOff=1)`
     (@0x44e18c — the search dialog is display-only).
- **THE LAYOUT FIX (the round's key find)**: initUI stores **THREE**
  pointers — `sw s0,168` / `sw s0,172` / `sw s0,176` (@0x44dff8/
  0x44e0bc/0x44e14c). The 8aq header declared only +172/+176,
  **MISSING the +168 QLabel*** — with sizeof(QDialog) = 168 that
  shifted EVERY later field by 4 (sizeof would have been 204, not
  the vendor's new(208)). Added `m_label168` → my compiled initUI
  now stores at **+168/+172/+176** (verified by disassembly = the
  vendor's exact offsets). **This retroactively fixes 8ar's start/
  run** (m_list188/m_ext192/m_timer196/m_timer200/m_state204 were
  all 4 bytes off — latent because the gate never exercises them).
- **C1 @0x450170 (1548 B)**: the QDialog(parent,name,TRUE,0x10)
  base (@0x4501ac) + vptr = _ZTV19NK2SearchFileDialog+8 + the
  SECONDARY vptr = +432 (@0x4501e8 — the MI pattern, conforming
  single inheritance here) + the field init: **m_info180 =
  QString::null ALIASED to the shared_null cell** (@0x4501fc),
  m_shown184 = "" (@0x450210), m_list188 = the empty QValueList
  (the two new(12) node churn @0x450220-0x450314), **m_ext192 =
  the shared_null cell aliased** (@0x4502a4 — vendor quirk),
  m_timer196/m_timer200/m_state204 = 0 (@0x450318-0x450320); then
  **initUI() @0x450324**. The QString/QValueList members auto-init
  in C++.
- **Dtor (D1 @0x451078, 1432 B)**: the vptrs reset to the base;
  then the vendor **explicitly deletes** the two labels (+168
  @0x4510ac, +172 @0x4510e4 — the virtual dtor via **vtable[1]**)
  + the layout (+176 @0x451114), **nulling each after**; then
  m_ext192 (+192 @0x451144) + the QValueList (+188 @0x45118c —
  the inlined ~QValueList node walk) + the QString members; then
  the QDialogD2 base. **Reproduced** (safe — ~QWidget self-removes
  from the parent childList, preventing double-free; the vendor
  deletes BEFORE the base dtor, proven against the same libqte this
  links). **The dtor-artifact family**: the vendor binary carries
  TWO ~NK2SearchFileDialog functions (@0x451078 1432 B + @0x45077c
  1452 B) + TWO non-virtual thunks (@0x451bb0/@0x451bd4, 36 B) +
  the C1 secondary-vptr-store (+432 @0x4501e8) — but QDialog is
  single-inheritance (`: public QWidget`, qdialog.h:52) and C1 sets
  only ONE vptr, so these are **vendor-build artifacts** (the
  conforming single-inheritance reading stands); my compiler
  generates the standard D0/D1 trio, the artifacts documented not
  reproduced.
- **vtable slot resolutions** (NSFD vtable @0x63da98, vptr +8):
  [21] @+84 = setBackgroundPixmap, [22] @+88 = setPalette,
  [30] @+120 = setCaption, [49] @+196 = setGeometry(int×4),
  [50] @+200 = setGeometry(const QRect&) — cross-checked against
  the libqte QDialog vtable @0x52d750.
- **Single inheritance CONFIRMED**: initMetaObject @0x5b087c does
  `strcmp(className(), "QDialog")` + `badSuperclassWarning
  ("NK2SearchFileDialog", "QDialog")` — the meta-object declares
  **QDialog as the sole superclass**. So the two dtor fns + the two
  non-virtual thunks + the C1 +432 secondary-vptr store are
  vendor-build artifacts (the conforming single-inheritance reading
  stands; my compiler generates the standard D0/D1 trio).
- **NK2SearchFileDialog is now COMPLETE** (start/run/stop/
  timerEvent/showEvent/closeEvent/keyPressEvent/updateInfo/
  searchDir/getShortPathInfo/initUI/C1/dtor all implemented).
- **PENDING (VLE)**: the CTextEdit/CRichText cluster (the dedicated
  multi-round project), the NK2Config initGroup/load clusters, the
  NK2MessageBox style-4 palette, groupIsEmpty (dead-in-flow).

### 38v. The CTextEdit/CRichText cluster ARCHITECTURE MAPPED (8au; the blueprint for the cluster rounds)
The vendor compiles the **Qt-2-era rich-text-edit prototype** (the
CRichText/CRichTextFormatter lineage that became QTextEdit in Qt 3/4)
into VLE — the VLInstructor +244 rich-text display area. The full
class map (readelf dynsym, all sizes in B):
- **CTextEdit : QScrollView** (C1 @0x4e6564 156 — the QScrollView
  base via the [0x6460C4] stub `QScrollView(QWidget*, char const*,
  uint)` with the flags a3 = 0x800000 (lui a3,0x80) + the vptr stores
  incl. the +36 = _ZTV+568 secondary + **init() @0x4e5efc 1640**).
  sizeof = 196; the ONE field: **+192 = the engine pointer**.
- **The engine wrapper** (the new(124) @0x4e5f34 → [this+192]) — the
  rich-text document/settings object, decoded from init():
  **+4** = the lazy CRichText* (richText() @0x4e978c returns
  [engine+4], calling createRichText when 0); **+12** = the QString
  text (text() @0x4e5628); **+16** = a QString (shared_null in init);
  **+20** = the QString context (context() @0x4e55e0); **+24/+32** =
  two QColorGroups (the +32 = paperColorGroup() @0x4e5304 — paper()
  @0x4e57d4 = its .brush(Base=9)); **+40/44/48/52** = ints (0,
  0x40000000, 0, 0x40000000); **+76/80** = ints (0,0); **+84/+96/
  +108** = three QColorGroups (the +84 = operator= from [this+100]
  @0x4e5fd8; the +88/+92/+100/+104/+112/+116 = -1 sentinel stores);
  the '<p></p>' @0x5cfeb0 + fromLatin1 + the two resize-timer
  connects.
- **CRichText** (the parser, **156 B**, ctor
  `CRichText(QString const&, QFont const&, int, QFont const&,
  QMimeSourceFactory const*, QStyleSheetStyle const*)` — called by
  createRichText @0x4e86bc, stored at [engine+4]): the parse engine —
  eat/lookAhead/hasPrefix/eatSpace/parseHTMLSpecialChar (1952)/
  parsePlainText (1336)/parseWord (1632)/parseCloseTag/eatCloseTag/
  getParBefore/doLayout.
- **CRichTextFormatter** (the layout engine — ctor(CRichText&)
  @0xefd24): makeLineLayout (2912)/left (1556)/gotoNextItem
  (988)/gotoParagraph (1632)/gotoNextLine (972)/updateCharFormat
  (828)/adjustHorizontalMargins (812)/updateLayout/rightOneItem/
  lazyRightOneItem/gotoLineStart/initParagraph/atEnd/pastEnd/
  lineGeometry/position.
- **CRichTextIterator** (ctor(CRichText&) @0x4fb264): format/text/
  position + the QList<CRichTextIterator::Item> machinery.
- **CTextEdit's big methods** (the cluster scale): createRichText
  @0x4e858c (4608 — builds the CRichText from the viewport/font/
  mimeSourceFactory/styleSheet), doSelection @0x4e97f8 (1852),
  selectedText @0x4eb2d8 (2240), drawContentsOffset @0x4ec6f4 (1728),
  setText virtual(QString,QString) @0x4ed5dc (1164), copy @0x4ebb98
  (820), updateLayout @0x4ea420 (828), keyPressEvent @0x4ebecc (564),
  viewportMousePressEvent @0x4ec100 (808), resizeEvent @0x4ec428
  (408), selectAll @0x4ea794 (540), clearSelection @0x4ea030 (852),
  heightForWidth @0x4e5988 (380), doResize @0x4ec5c0 (308),
  doAutoScroll @0x4e9f34 (252), setPaper @0x4e5854 (204),
  viewportMouseReleaseEvent/showEvent/styleSheet + the two
  ~CTextEdit (1016/1036).
- **init()'s timer machinery**: TWO new(44) QTimers — the first
  named 'qt_resizetimer' @0x5cfeb8, connected `timer→'2timeout()'
  →this→'1doResize()'` @0x4e629c + `→'1doAutoScroll()'` @0x4e62fc
  (the old-style signal/slot names — the connects resolve through
  CTextEdit's meta-object).
- **The plan** (the cluster rounds): (1) the CTextEdit widget
  foundation (+192 field, C1, init, the engine-wrapper class, the
  simple accessors text/context/paper/paperColorGroup/
  mimeSourceFactory/setTextFormat); (2) the CRichText parser;
  (3) the CRichTextFormatter engine; (4) the items/paragraphs;
  (5) createRichText/doSelection/drawContentsOffset/setText-virtual/
  the event handlers. The skeleton (ctextedit.{h,cpp}) stands until
  those rounds.

### 38w. The CTextEdit small-method batch DECODED + the refined engine map (8au)
The engine-touching small methods (readelf sizes in B):
- **setText(QString const&) @0x4e52e0 (36)**: the TAIL of the
  virtual setText(text, QString::null) via [vptr+540] = slot 135
  (the a2 = the [0x6451BC] QString::null cell).
- **setTextFormat(Qt::TextFormat) @0x4e5374 (28)**: `[engine+68] =
  fmt` (@0x4e5380 — **engine+68 = the int format**), then the TAIL
  the virtual setText(&engine->text@+12, &engine->context@+20)
  (the a1/a2 = engine+12/engine+20 @0x4e5384-0x4e538c).
- **mimeSourceFactory() const @0x4e5920 (52)**: `v0 = [engine+8]`
  (**engine+8 = the QMimeSourceFactory***); return v0 ? v0 :
  QMimeSourceFactory::defaultFactory() (the beqz @0x4e593c).
- **setMimeSourceFactory @0x4e540c (68)**: `vp = viewport();
  [vp+8] = f` (@0x4e5434 — **THE VENDOR'S +8 MISMATCH**: it writes
  the FACTORY at viewport+8, but mimeSourceFactory() READS
  engine+8 — so the setter never populates the getter's field; the
  8ap-flagged quirk, confirmed) + the tail `vp->update()`.
- **setPaper(QBrush const&) @0x4e5854 (204)**: `engine+24
  .setBrush(role, brush)` (@0x4e588c) AND `engine+32.setBrush(role,
  brush)` (@0x4e58a8 — both color groups take the paper brush), then
  viewport() (@0x4e58c8 — the repaint leg).
- **styleSheet() const @0x4e5954 (52)**: the lazy `[engine+X] ?:
  QStyleSheet::defaultSheet()` (the same fallback shape as
  mimeSourceFactory).
- **paletteChange(QPalette const&) @0x4e5494 (136)**:
  `(engine+24).operator=([this+100]+20)` (@0x4e54f0 — the source is
  a QColorGroup 20 bytes into the CTextEdit+100 object) then
  `(engine+32).operator=(engine+24)` (@0x4e5500-0x4e5510 — the
  paper group mirrors +24).
- **paper() @0x4e57d4 (32)**: `(engine+32).brush(Base=9)` (the tail).
- **paperColorGroup() @0x4e5304 (12)**: `return engine+32`.
- The REFINED ENGINE MAP (the new(124) @0x4e5f34, raw — NO ctor, so
  NO vptr; +0 is a plain field): **+4** the lazy CRichText* (richText
  @0x4e978c), **+8** QMimeSourceFactory*, **+12** QString text,
  **+16** a QString (shared_null in init; the styleSheet leg reads a
  pointer field — the +16 semantic still open), **+20** QString
  context, **+24/+32** the two QColorGroups (setPaper/paletteChange
  write both; +32 = paperColorGroup), **+40/44/48/52** ints (0,
  0x40000000, 0, 0x40000000), **+68** int format, **+76/80** ints
  (0,0), **+84** QColorGroup (init: operator= from [this+100]),
  **+88/92/100/104/112/116** = -1 sentinels, **+96/+108** QColor-
  Groups. The CTextEdit+100 object (the paletteChange source, +20
  its QColorGroup) is the QAbstractScrollArea/QWidget palette leg —
  the +84 init source.
- **The implementation gate**: setText/setTextFormat TAIL the
  virtual setText(QString,QString) @0x4ed5dc (1164) — so the
  engine+widget implementation lands WITH the virtual-setter round
  (the accessors text/context/paper/paperColorGroup/mimeSourceFactory
  are independently implementable once the engine struct exists).
  The cluster continues: the virtual setText + createRichText next.

### 38x. CTextEdit foundation IMPLEMENTED — the engine struct + C1/init + the accessors (8ax; opie-vendor bc7b80e73)
- **CRichTextEngine** (the vendor's raw new(124) @0x4e5f34 →
  [this+192]): the 124-byte engine wrapper. The field offsets are
  **VERIFIED** — a host-side offsetof test (run under qemu) confirms
  `sizeof(CRichTextEngine)=124, rt=4 factory=8 text=12 q16=16
  context=20 cg24=24 paper=32` (all matching the vendor); my init()
  emits `li a0,124` + `sw s0,192(s5)` (matching the vendor's
  new(124) @0x4e5f3c + store @0x4e6000). The +40..+123 tail is
  modeled opaque (the +40-52/+76-80 ints, the +68 format, the
  +84/96/108 color groups + the -1 sentinels — the accessors read
  only +8/+12/+20/+32). **The vendor's raw new leaves +0/+4/+8
  UNINITIALIZED** (a latent bug — richText()'s `[engine+4]==0` lazy
  check @0x4e97b8 would read allocator garbage); the struct
  value-initializes them (the correct behaviour).
- **QColorGroup = 8 bytes** confirmed (`QBrush* br; QColorGroupPrivate*
  d`, qpalette.h:50-51) — so the engine's +24/+32 (8 apart) and the
  +84/+96/+108 (12 apart, the ints at +92/+104 between) fit.
- **CTextEdit foundation**: C1 @0x4e6564 = `QScrollView(parent, name,
  0x800000)` (the flags a3 = 0x800000 — `lui a3,0x80`; the skeleton's
  0 was WRONG) + init(). init() @0x4e5efc PARTIAL = the engine
  new(124) → [this+192]. The accessors: text() (+12), context() (+20),
  paperColorGroup() (+32), paper() (+32.brush(Base=9)),
  mimeSourceFactory() (+8 ?: defaultFactory) — text() verified to emit
  `lw a1,192(a1)` + the QString copy (matching @0x4e5644). The dtor
  deletes the engine.
- **Future rounds** (the cluster core): the virtual setText
  (QString,QString) @0x4ed5dc (1164) — setText/setTextFormat tail it;
  createRichText @0x4e858c (4608, news the 156-B CRichText); the
  '<p></p>' + the two 'qt_resizetimer' QTimer connects (they need the
  doResize/doAutoScroll slots + the Q_OBJECT meta-object); setPaper/
  paletteChange (the +24/+32/+84 color-group plumbing); doSelection/
  drawContentsOffset/selectedText/copy; the CRichText parser +
  CRichTextFormatter engine.

### 38y. CTextEdit setPaper + the empty event overrides + the Makefile header-dependency fix (8ay; opie-vendor d96d1434b)
- **setPaper @0x4e5854 (204 B) IMPLEMENTED**: `engine+24.setBrush
  (Base=9, b)` (@0x4e588c — the role 9 = `li a1,9`) AND
  `engine+32.setBrush(Base=9, b)` (@0x4e58a8) — BOTH color groups
  take the paper brush (+32 = paperColorGroup, mirroring paper()'s
  .brush(Base)). The vendor's viewport leg (@0x4e58b0-0x4e5914:
  viewport(); [vp+8] = [vp+0]; viewport()->update()) is the same
  [vp+8] quirk family as setMimeSourceFactory — NOT reproduced
  (documented deviation; the repaint is the only behavioural effect).
- **The empty event overrides**: focusOutEvent (@0x4e5404),
  viewportMouseMoveEvent (@0x4e5358), viewportResizeEvent (@0x4e533c)
  are EMPTY in the vendor (`jr ra`) — they SUPPRESS the
  QScrollView/QWidget base behavior. Reproduced as inline empty
  overrides (all three confirmed virtual in the bases with matching
  signatures). clipboardChanged (@0x4e5390, empty) is NOT a base
  virtual — it is a CTextEdit-specific no-op method (harmless).
  showEvent (@0x4ea75c, 56 B) → updateLayout() (the [engine+4]
  lazy-createRichText guard) — cluster-dependent, a future round.
- **THE MAKEFILE HEADER-DEPENDENCY FIX (the round's key find)**: the
  VLE Makefile's `%.o: %.cpp` rule had NO header dependencies — a
  header-only edit (e.g. the inline empty overrides in ctextedit.h)
  did NOT recompile the .cpp, producing a STALE ctextedit.o (the
  empty overrides never compiled in; the vtable referenced the base
  classes). FIXED with `-MMD -MP` (DEPFLAGS) + `-include $(DEPS)` +
  the .d files in clean. Verified: ctextedit.d lists ctextedit.h;
  `touch ctextedit.h && make` now recompiles ctextedit.cpp; after a
  clean rebuild the three overrides are generated (W
  CTextEdit::focusOutEvent/viewportMouseMoveEvent/viewportResizeEvent)
  with NO base-class U refs — the vtable now uses them. **This was a
  latent build-correctness risk for the whole project** (any
  header-only change silently stale).
- **PENDING (the cluster core)**: the virtual setText(QString,
  QString) @0x4ed5dc (1164 — setText/setTextFormat tail it);
  createRichText @0x4e858c (4608); the CRichText parser + the
  CRichTextFormatter engine; doSelection/drawContentsOffset/
  selectedText/copy; the Q_OBJECT meta-object (CTextEdit is Q_OBJECT
  in the vendor — needed for the metaObject vtable slots + the
  timer connects).

### 38z. CTextEdit Q_OBJECT + the init() resize-timer machinery (8az; opie-vendor 0c4a54979)
- **Q_OBJECT confirmed + implemented**: the vendor's CTextEdit vtable
  slots [4]/[5]/[9] = metaObject/className/initMetaObject, and the
  dynsym carries `CTextEdit::metaObj` @0x765690 (4 B) +
  `staticMetaObject()` @0x5c1fa4 (596 B) + `initMetaObject()`
  @0x5c22b0 (176 B) + `metaObject() const` @0x5c2360 (28 B) +
  `className() const` @0x5c1f00 (24 B) — EXACTLY the layout this
  Qt tree's Q_OBJECT macro (qobjectdefs.h:81-92) + moc 2.3.10
  generate (verified against nk2searchfiledialog.moc: metaObj /
  staticMetaObject() / initMetaObject() with the badSuperclass
  check). Q_OBJECT + `private slots: doResize()/doAutoScroll()`
  added; the generated moc slot table stores the PLAIN names
  "doResize()"/"doAutoScroll()" — matching the vendor's bare moc
  strings @0x613ea4/0x613ec4 (the '1'/'2' prefixes live only at the
  connect() call sites, from the SLOT()/SIGNAL() macros —
  qobjectdefs.h:102-107). The vendor's doResize @0x4ec5c0 (308 B) /
  doAutoScroll @0x4e9f34 (252 B) are cluster-dependent → stubs
  (APPROXIMATE).
- **init()'s timer machinery IMPLEMENTED** (@0x4e6244-0x4e6300, the
  LAST leg of init — init ends exactly at C1's 0x4e6564): TWO
  new(44) QTimers **PARENTED TO CTextEdit** (the a1 = s2 in both
  `QTimer::QTimer(QObject*, char const*)` calls @0x4e6268/0x4e62cc):
  timer1 NAMED 'qt_resizetimer' (@0x5cfeb8) stored at **engine+60**
  (@0x4e6280 `sw s0,60(s1)`), then `connect(timer1, '2timeout()',
  this, '1doResize()')` (@0x4e628c; the slot string @0x5cfec8);
  timer2 UNNAMED (the a2 = zero @0x4e62d8) stored at **engine+64**
  (@0x4e62e4 `sw s0,64(s1)`), then connect → '1doAutoScroll()'
  (@0x4e62ec; @0x5cfed4). **No start() in init()** — the timers are
  started from the resize path (the resizeEvent @0x4ec428 round).
- **CRichTextEngine split**: m_opaque[84] → m_opaque40[20] +
  `QTimer* m_timer60` + `QTimer* m_timer64` + m_opaque68[56] —
  re-verified with an offsetof test under qemu: **sizeof=124,
  t60=60, t64=64** (matching the vendor's stores). Makefile:
  ctextedit added to MOCGROUPS.
- **moc 2.3 grammar quirk**: elaborated `class X*` member
  declarations (`class QMimeSourceFactory* m_factory;`) are a
  SYNTAX ERROR for moc 2.3.10 (ctextedit.h:108) — forward-declare
  the type and use the bare name (the same family as the
  "class X : in comments" quirk from earlier rounds).
- **The full vendor CTextEdit method map** (dynsym, for the cluster
  rounds): setText(QString,QString) @0x4ed5dc (1164), selectedText
  @0x4eb2d8 (2240), drawContentsOffset @0x4ec6f4 (1728),
  viewportMousePressEvent @0x4ec100 (808), copy @0x4ebb98 (820),
  keyPressEvent @0x4ebecc (564), selectAll @0x4ea794 (540),
  clearSelection @0x4ea030 (852), updateLayout @0x4ea420 (828),
  resizeEvent @0x4ec428 (408), heightForWidth @0x4e5988 (380),
  doResize @0x4ec5c0 (308), doAutoScroll @0x4e9f34 (252),
  richText @0x4e978c (108), paletteChange @0x4e5494 (136),
  focusInEvent @0x4e5398 (108), viewportMouseReleaseEvent
  @0x4ea384 (156), showEvent @0x4ea75c (56), styleSheet @0x4e5954
  (52), the two ~CTextEdit @0x4e5b04 (1016)/@0x4e8180 (1036),
  createRichText @0x4e858c (4608).

### 38aa. The virtual setText FULLY DECODED + implemented; the cluster skeleton; the GOT-slot forensics (8ba; opie-vendor 27ccdfaca)
- **setText(QString,QString) @0x4ed5dc (1164 B) — vtable slot 135**
  (statically linked: 0x643b9c = 0x4ed5dc; 136 = text @0x4e5628;
  137 = context @0x4e55e0; 0x643ba8 = 0xffffffdc = the -36 secondary
  offset-to-top; 0x643bb0 = the ~CTextEdit thunk):
  1. **the old rich-text teardown** (@0x4ed610-0x4ed6a0): rt = [eng+4];
     if (rt) { d = [rt+4] (the **QDict<CTextCharFormat>***);
     ~CRichText(rt) @0x4ed620 + operator delete; if (d) { the vendor's
     vtable-switch to _ZTV5QDictI15CTextCharFormatE + QGDict::clear +
     QGDict::~QGDict (D2) + operator delete (@0x4ed654-0x4ed698) —
     exactly what `delete d` generates (QDict<T>::~QDict() { clear(); },
     qdict.h:52; QDict<CTextCharFormat> instantiated app-side @0x4edc10-
     0x4edddc); engine reload }.
  2. @0x4ed6a8: **[eng+120] &= ~1** (`li v1,-2; and`); [eng+4] = 0;
     m_text = text; m_context = context.
  3. **the SOURCE selection** (@0x4ed6e4): if ([text.d+12] == 0 — the
     QStringData len field, qstring.h:349) → m_q16 = fromLatin1
     ('<p></p>' @0x5cfeb0, -1) (@0x4ed8c0); else fmt = [eng+68]:
     **fmt==2** → mightBeRichText(text) ? text : convertFromPlainText
     (@0x4ed920/0x4ed960); **fmt==0** → convertFromPlainText
     (@0x4ed840); **else (fmt==1)** → text (@0x4ed718). All →
     QString::operator=(&m_q16 @+16). The vendor's inlined local
     QString dtors only store ref-1 when it reaches 0 (the shared case
     skips the decrement — a refcount quirk; the dead ref==1 path would
     read the shared_null slot — never taken since operator= shares).
     The **unreachable tail block @0x4ed9b4-0x4eda64** (self-referential
     only; calls a data-slot fnptr @0x644e18 = 0x5cad50 = non-code —
     would crash if run; suspected EH cleanup) — documented, NOT
     reproduced.
  4. **the common tail** (@0x4ed72c): setContentsPos(0,0) (vtable slot
     117 @0x643b54 = QScrollView::setContentsPos); richText() (lazy);
     CTextParagraph::invalidateLayout; **richText()->flow()->
     initialize(visibleWidth())** — THE DECODE TRAP: the delay-slot
     `move s0,v0` @0x4ed7b8 executes BEFORE visibleWidth, saving
     flow()'s CTextFlow* (verified: flow() = `[lw v0,120(a0); jr ra]`
     @0x4efc44; initialize(int) @0x4efff8 derefs a0: [this+0]=width,
     [this+4]=0, [this+8]=0 + two sub-object ctors at +16/+48 pending);
     updateLayout(); viewport()->update(). The vendor calls richText()
     twice (the 2nd = the cached pointer) — single cache here,
     behaviourally identical.
- **setText(QString) @0x4e52e0 (36 B)**: the TAIL setText(text,
  **QString::null**) via slot 135 — the context GOT slot 0x6451bc
  RUNTIME-VERIFIED (gdb probe: 0x2bcb52d4 = libqte base 0x2b772000 +
  0x5432d4 = QString::null ✓). **setTextFormat @0x4e5374 (28 B)**:
  [eng+68] = fmt + TAIL setText(&eng+12, &eng+20). **styleSheet
  @0x4e5954 (52 B)**: [eng+0] ?: QStyleSheet::defaultSheet() — so
  **engine+0 = QStyleSheet\***. **richText @0x4e978c (108 B)**: the
  lazy createRichText (CONST _ZNK + non-const createRichText → the
  vendor's source must const_cast; reproduced).
- **createRichText @0x4e858c (4608 B) — SKELETON implemented, FULL
  decode recorded**: head (proven): QColorGroup::operator==(&eng+24,
  &eng+32) → if equal { m_paper = m_cg24 (self-assign); m_color48 =
  m_color40 }; the **[this+76]/[this+84] range check** ((v1-v0+1) <
  240 → s6 = 8 else 4 — the margin int; the widget fields PENDING →
  the skeleton passes 8); the local QFont = copy of **[vp+104] =
  QWidget::fnt** (qwidget.h:585 — font() reads it); factory =
  mimeSourceFactory(); ss = styleSheet(); rt = new(156) CRichText;
  the **6-arg ctor @0x5174e8 (1444 B) — signature VERIFIED**:
  (QString const& source, QFont const&, QString const& context, int,
  QMimeSourceFactory const*, QStyleSheet const*) (the earlier "S2_"
  reading was a truncated-annotation slip); ~QFont; [eng+4] = rt.
  **The style-attribute loop** (@0x4e86ec-0x4e9194 — decoded, stubbed
  for the cluster round): for each of 'bgcolor' (@0x5cff28) / 'link'
  (@0x5cff30) / 'text' (@0x5cb5f0) / ...: copy the **QMap<QString,
  QString> at [rt+80]** (the QShared ref++ on the QMapPrivate), the
  inlined QMapNode tree walk (operator<(node.key@+20, name); left@+0/
  right@+4; the header sentinel @QMapPrivate+8; the found test =
  s0 != header @0x4e8804), if found: QMap::operator[] → value.latin1()
  → **QColor(char const*)** → the engine color-group stores (the
  **0x40000000 spec-mask** logic @0x4e88ec — QColor+4 = rgbVal, bit
  30); ~QMap (deref). The tail @0x4e9194/0x4e923c pending.
- **GOT-slot forensics (the round's key mechanism find)**: VLE's .got
  slots (0x6446f0-0x6479fc) have **NO relocations** (the 5933
  R_MIPS_REL32 are all .data.rel.ro vtable entries) — imported DATA
  symbols are resolved by the loader at load time into the slots
  (file value 0 = static content only). RUNTIME-VERIFIED via the gdb
  probe (main bp @0x51af80): **[0x6467D4] = &QString::shared_null**
  (libqte 0x5432d0, .bss), **[0x6451BC] = &QString::null** (0x5432d4),
  **[0x645098] = &Qt::blue** (0x526300, .data.rel.ro). libqte base
  = 0x2b772000 in that run. The ~QString inlined pattern everywhere
  (`v1 = [0x6467D4]; if (d == [v1]) [v1] = 0; deleteSelf(d)`) =
  `if (d->deref()) { if (d == shared_null) shared_null = 0;
  d->deleteSelf(); }` (qstring.h:651-658) ✓ — NK2Window::~NK2Window
  @0x438654 uses the same slot (the ~QString family).
- **Qt's global colors** (qnamespace.h:49-72 + qcolor.cpp:129-145):
  `class Qt { QT_STATIC_CONST QColor& black/white/...; }` — the
  references to **stdcol[19]** (a static QColor array in libqte .bss,
  lazily initialized — initGlobalColors); QColor = 8 B {uint pix@0;
  QRgb rgbVal@4} (qcolor.h:146-147). Qt::blue = stdcol[9] — the
  engine's initial color (init: m_color40 = m_color48 = Qt::blue) and
  the VLEDraw::Draw_* pen color (the 18 sites reading [0x645098]:
  Draw_diandeng/dcjdq/qiege_and_jinshugan/dianyuan/xudianchizu/
  xudianchi/gandianchi/... — the circuit-drawing family).
- **init()'s completed legs** (@0x4e6050-0x4e6118): m_color40 =
  Qt::blue (@0x4e6050-0x4e6064); m_color48 = m_color40 (@0x4e606c);
  [eng+56] = 1 (`sb` @0x4e6090) + [eng+72] = 0 (@0x4e6094);
  **setKeyCompression(true)** (slot 98 @0x643b08, the call @0x4e609c);
  **setVScrollBarMode(Auto=0)** (slot 113 @0x643b44 @0x4e60b4) +
  **setHScrollBarMode(Auto=0)** (slot 114 @0x643b48 @0x4e60cc — the
  ScrollBarMode {Auto, AlwaysOff, AlwaysOn}, qscrollview.h:83);
  **[eng+0/+4/+8] = 0** (@0x4e60e8-f0 — the 8ax "uninitialized latent
  bug" note was WRONG: the stores exist; my ctor value-inits
  equivalently); **m_q16 = fromLatin1('<p></p>',-1)** (@0x4e60e0-
  0x4e6118 — overwriting the shared_null copy @0x4e5f80). The QString
  copies @0x4e5f44-0x4e5f9c: +12/+16/+20 = [0x6467D4] = shared_null
  (with the makeSharedNull() fallback @0x4e6374) = the ctor's default
  QStrings ✓. PENDING: the +84 color group from [this+100] + the -1
  sentinels (@+88/92/100/104/112/116).
- **QMap internals** (qmap.h:47-79, 283-311, 501+): QMap = {QMapPrivate*
  sh} — default ctor ALLOCATES (sh = new QMapPrivate; never 0); copy =
  {sh = m.sh; sh->ref()}; dtor = {if (sh->deref()) delete sh}.
  QMapPrivateBase : **QShared** {uint count@0} + {int node_count@4};
  QMapPrivate adds **header@8** (the sentinel node). QMapNodeBase =
  {left@0, right@4, parent@8, color@12}; QMapNode<K,T> adds {T data@16,
  K key@20} → for <QString,QString>: **key@20** ✓ (the tree walk).
- **crichtext.h/cpp (new)**: the cluster skeleton — CTextCharFormat
  (complete-type for the QDict instantiation — deleteItem deletes
  items), CTextFlow (initialize: the three proven stores; the +16/+48
  sub-object ctors pending), CTextParagraph (**VIRTUAL dtor — the
  vendor's +4/+80/+120 offsets prove vptr@0**; the sizeof padded so
  CRichText = 156), CRichText : CTextParagraph (the 6-arg ctor + dtor
  stubs). **offsetof-verified under qemu: CRichText sizeof=156 == the
  vendor's new(156) @0x4e8694; dict4=4, attr80=80, flow120=120.** The
  full dynsym method map (parse 16040 B @0x5108dc, parseOpenTag 5168,
  parseHTMLSpecialChar 1952, parseWord 1632, parsePlainText 1336,
  init 2204, the 9-arg ctor 772 (QMap const&,QString const&,int&,
  QStyleSheetItem const*,CTextCharFormat const&,QString const&,int,
  QMimeSourceFactory const*,QStyleSheet const*), append 360,
  eatCloseTag 980, eatSpace 344, eat 124, lookAhead 84, hasPrefix
  96/156, doLayout 256, draw 584, space_ .bss@0x647ec0; CTextParagraph
  ctors 1004/640, dtors 944×2, init 1644, listStyle 1852,
  numberOfSubParagraph 756, invalidateLayout 104, flow 12, the margin
  family; CTextFlow ctor 244/dtor 308/initialize 84/adjustFlow 172/
  adjustLM-RMargin 216/228/drawFloatingItems 424/registerFloatingItem
  168; CRichTextFormatter ctor 132/makeLineLayout 2912/gotoNextItem
  988/drawLabel 2332/rightOneItem 336/lazyRightOneItem 220/
  initParagraph 76/update 256/pastEnd 28; CRichTextIterator::goTo 960;
  CTextTable::verticalBreak 404; the QDict<CTextCharFormat> +
  QList<CRichTextIterator::Item> instantiations) recorded in the
  header for the cluster rounds.
- **The engine struct re-split** (offsetof-verified: sizeof=124,
  styleSheet=0 richText=4 factory=8 text=12 q16=16 context=20 cg24=24
  paper=32 color40=40 color48=48 flag56=56 timer60=60 timer64=64
  format=68 opaque72=72 flag120=120).
- moc 2.3 quirk AGAIN: elaborated `class X*` member/method declarations
  = syntax error — forward-declare + bare names (2 occurrences fixed).
- **Future rounds**: the CRichText 6-arg/9-arg ctors + init/parse
  (the parser family), CTextParagraph::init, CTextFlow, the
  CRichTextFormatter engine, the createRichText attribute loop +
  [this+76]/[this+84] fields, the init() +84/sentinel legs,
  resizeEvent/doResize/doAutoScroll (the timer starts),
  drawContentsOffset/selectedText/copy/keyPress/mouse handlers,
  heightForWidth, paletteChange, the ~CTextEdit teardowns, showEvent.

### 38ab. The widget-level events IMPLEMENTED + the QWidget layout cracked (8bb; opie-vendor b5c04e03a)
- **THE QWidget LAYOUT (offsetof-verified under qemu — the round's key
  unlock)**: sizeof(QWidget)=156; widget_state@56, widget_flags@60,
  **crect@76** (QRect = {x1@76, y1@80, x2@84, y2@88} — corner coords,
  qrect.h:128-133 non-MAC branch), **bg_col@92** (QColor 8 B),
  **pal@100** (QPalette = **{QPalData* data} — 4 B handle!**),
  **fnt@104** (QFont = **4 B handle!**). QFont = 4 B explains
  createRichText/heightForWidth's [vp+104] font leg = the viewport's
  fnt member (font() reads it — the `QFont f = viewport()->font()`
  reconstruction is exact). QPalData : QShared {count@0, normal@4,
  disabled@12, **active@20**, ser_no@28, inactive@32} (qpalette.h:
  152-158); QPalette::active() = data->active (public ✓).
- **showEvent @0x4ea75c (56 B) IMPLEMENTED**: `if ([eng+120] & 2)
  updateLayout();` (the tail) — the base SUPPRESSED. The +120 flag
  bits are independent (setText clears bit 0; showEvent gates on
  bit 1; paletteChange gates on bit 3).
- **focusInEvent @0x4e5398 (108 B) IMPLEMENTED**: the base SUPPRESSED;
  the [this+76..+88] ints = **crect** (x1,y1,x2,y2); dx = x2-x1
  (width), dy = y2-y1 (height); the call = vtable **slot 99
  @0x643b0c = QWidget::setMicroFocusHint(int,int,int,int,bool)**
  (qwidget.h:523 — my first slot arithmetic slipped to 0x643b1c =
  setMidLineWidth; 0x643980+396 = 0x643B0C) with x = ((width+1) +
  sign) >> 1 — the vendor's `srl 31/addu/sra 1` rounding (sign = 1
  for negative w; reproduced literally with the unsigned shift),
  y = 0, w = 1, h = height+1, text = FALSE.
- **paletteChange @0x4e5494 (136 B) IMPLEMENTED**: FIRST the base
  QWidget::paletteChange(p) — the direct call @0x4e54b8, GOT slot
  0x646c7c RUNTIME-VERIFIED (gdb probe: 0x2ba59668 = libqte base +
  0x2e7668 = **QWidget::paletteChange, 8 B** — the devirtualized
  qualified base call). Then `if (!(flag120 & 8))`: eng+24 =
  pal.data->active ([this+100]+20; **a0 = eng+24 is set in the BEQZ's
  delay slot @0x4e54d8** — the decode trap) + the TAIL eng+32 =
  eng+24. Bit 3 set → early return (the custom colors — setPaper —
  survive the palette change; the flag semantics). The vendor reads
  its OWN pal member — palette() (the inline `return pal`) is exact.
- **resizeEvent @0x4ec428 (408 B) IMPLEMENTED**: height changed
  ([e+12] vs [e+20] = size.height() vs oldSize.height() — QEvent
  base {vptr,type} + s@8{w,h} + olds@16{w,h}, qevent.h:296-307) →
  setUpdatesEnabled(FALSE) (slot 38 @0x643a18) + QScrollView::
  resizeEvent(e) + setUpdatesEnabled(TRUE) + the relayout block
  (richText()->invalidateLayout(); richText()->flow()->
  initialize(visibleWidth()); updateLayout() tail). Height equal →
  oldW = visibleWidth() (@0x4ec564); base resizeEvent; **oldW saved
  in the delay slot @0x4ec580 BEFORE the base call** (the same trap
  family as setText's flow save — the `move s0,v0` carries the FIRST
  width, not the void result); `if (visibleWidth() != oldW)` → the
  relayout block (@0x4ec5a0 bne → 0x4ec4b8).
- **heightForWidth @0x4e5988 (380 B) STUB, fully decoded in-file**:
  the temp CRichText (the 6-arg ctor; the margin source = **vp+16**
  — pending) + doLayout(NULL, width) + the return from [sp+144]
  (the spill — pending); the cleanup path @0x4e5ac8 calls the
  **[0x644e18] data-slot fnptr (= 0x5cad50 — the SAME slot as the
  setText orphan block — the EH-suspect family now confirmed in TWO
  functions)**.
- **doResize/doAutoScroll stub comments enriched**: doResize uses
  **[eng+72] = a CRichTextFormatter\*** (per the call annotation
  @0x4ec60c — but init() zeroes +72 → the formatter must be created
  in a pending createRichText/ctor leg; the [f+84]+1000+[f_vptr+100]
  width expression has an unresolved vtable-slot addend), the
  QTimer::start re-arm @0x4ec61c (the debounce), the [flow+4]-1 vs
  visibleWidth slt @0x4ec678 (the autoscroll decision?) and slot 116
  @0x643b50 = QScrollView::resizeContents ([vptr+464]).
- **The crect unlock retro-applies**: createRichText's margin check
  ([this+76]/[this+84]) = **(crect.width() + 1) < 240 → margin 8
  else 4** — implementable now (next round; the 8ba skeleton passes
  a fixed 8).
- **Future**: the init() +84 color-group leg (now decodable:
  [this+100] = pal.data — the 8ax "+84 color group from [this+100]"
  = a QPalData group) + the -1 sentinels; the cluster core (the
  CRichText ctors/init/parse, CTextParagraph::init, CTextFlow, the
  formatter, the selection/draw family, the ~CTextEdit teardowns,
  setMimeSourceFactory's [vp+8] quirk); then NK2Config initGroup/
  groupIsEmpty + the NK2MessageBox style-4 palette.

### 38ac. init() COMPLETE — the format default, the flag120 choreography, the viewport config (8bc; opie-vendor 873d5d953)
- **init() @0x4e5efc (1640 B) FULLY DECODED + IMPLEMENTED** — the
  remaining legs of the 8ax/8ba partials:
  - **the color-group init** (@0x4e602c/0x4e6044): QColorGroup::
    operator=(&eng+24, &pal.data->active) — a1 = [this+100]+20 =
    QPalData::active (the same +20 leg as paletteChange — the 8bb
    QPalData layout) + the TAIL operator=(&eng+32, &eng+24). So the
    engine's +24 group starts as the widget palette's ACTIVE group.
  - **the nine -1 sentinels** (@0x4e6004-0x4e6030): [eng+84..116]
    nine words = 0xffffffff — three QColorGroup-shaped slots (br/d +
    a trailing word each, the 12-B period) with the sentinel —
    modeled `int m_sent84[9]` (raw ints until the semantics decode;
    the ctor fills them).
  - **the QColor transient** (@0x4e5fe8-0x4e5ff4): +40 = {pix=0,
    rgbVal=0x40000000}, +48 = {0, 0x40000000} — the invalid-QColor
    marker state, TRANSIENT (overwritten by the Qt::blue assigns
    @0x4e6050) — the QColor() default-constructor state.
  - **the format default** (@0x4e616c): **[eng+68] = 2** — the
    default format is the AUTO/sniff mode (setText's fmt==2 branch:
    mightBeRichText ? text : convertFromPlainText).
  - **the flag120 choreography** (@0x4e6170-0x4e61c0): four literal
    read-modify-writes (each reloading [eng+120]): **|= 2; &= ~1;
    &= ~5; &= ~9** — reproduced literally.
  - **the viewport config** (@0x4e61b4-0x4e6238): three virtual calls
    through the VIEWPORT's vtable (the plain QWidget's — libqte's
    _ZTV7QWidget @0x52e2a8; the slots resolved from ITS relocations —
    the CTextEdit vtable was the wrong table for these):
    **setBackgroundMode(PaletteBase=11)** (slot 19 @0x52e2fc — the
    enum qwidget.h:213-216; the viewport paints the palette's BASE
    color = the paper), **setFocusProxy(this)** (slot 37 @0x52e344 —
    the runtime-verified family), **setFocusPolicy(7 = TabFocus|
    ClickFocus|StrongFocus)** (slot 36 @0x52e340).
  - The dead local-dtor paths (@0x4e6330/0x4e633c/0x4e6358 — the
    makeSharedNull fallbacks + the shared_null check family) = the
    natural C++ local/RAII equivalents (as in setText).
- **createRichText's margin check UNBLOCKED** by the 8bb crect
  layout: the [this+76]/[this+84] leg = **crect.width()+1 < 240 →
  margin 8 else 4** — implemented (the 8ba skeleton's fixed 8
  replaced).
- **Engine struct**: m_opaque72[48] → m_opaque72[12] + m_sent84[9] +
  m_flag120 — offsetof-verified: sizeof=124, op72=72, sent=84,
  flag=120.
- **The slot-arithmetic discipline again**: my first viewport-slot
  computation used the CTextEdit vtable base (0x643980) for the
  VIEWPORT's calls — the viewport is a plain QWidget (libqte's
  _ZTV7QWidget) — the correct table. (Same family as the 8bb
  setMidLineWidth/setMicroFocusHint slip — always verify the vtable
  OBJECT, not just the offset.)
- **Remaining CTextEdit**: the cluster core (the CRichText ctors/
  init/parse family, CTextParagraph::init, CTextFlow, the formatter,
  createRichText's attribute loop + the [eng+72] formatter creation,
  doResize/doAutoScroll bodies, the selection/draw family, the two
  ~CTextEdit teardowns, setMimeSourceFactory's [vp+8] quirk); then
  NK2Config initGroup/groupIsEmpty + the NK2MessageBox style-4
  palette.

### 38ad. NK2Config::initGroup FULLY DECODED + implemented + wired into load() (8bd; opie-vendor 005d02497)
- **initGroup @0x446b20 (1716 B)** — the load's post-read group-cursor
  setup (called @0x4473f8 right after Config::read). The libqpe Config
  source (opie library/config.h:96-99 + config.cpp:358-367) cracked
  it: `groups` = ConfigGroupMap = QMap<QString, ConfigGroup> (Config
  member @+0 — Config is non-polymorphic, groups first), `git` = the
  group cursor (ConfigGroupMap::Iterator @+4).
  - **the entry**: v1 = [this+0] = groups.sh; [sh+4] = node_count —
    `beqz → 0x446dac` = **groups.isEmpty()** (QMap::isEmpty() =
    node_count == 0, qmap.h:543) → **setGroup("DefaultGroup")**
    (@0x446dac — the local L = QString("DefaultGroup") via the
    QString(const char*) ctor @0x446db0 (qstring.h:364), str
    @0x5ccda0; setGroup @0x446dcc).
  - **the count < 2 (unique) normal path** (@0x446cfc — the
    `sltiu v0,a0,2; bnez` on [sh+0] = the QShared count): header =
    [sh+8]; min = [header+0] (**header->left** — QMapPrivate::begin()
    = header->left, qmap.h:383); L = *(QString*)(min+20) (the QString
    copy ctor @0x446d00 — QMapNode<QString,ConfigGroup> {left@0,
    right@4, parent@8, color@12, data@16, key@20} — QMapIterator::
    key() = node->key, qmap.h:114); setGroup(L) @0x446d2c —
    **== setGroup(groups.begin().key())**.
  - **the count ≥ 2 cluster** (@0x446b84-0x446cf8 — the 4×
    new(12)/new(16)/new(24) + the QMapPrivate<QString,QString>::copy
    recursion @0x446c8c + the clear @0x4470b0 + the deleteSelf/del
    cleanup) = **the INLINED QMap::detach()** (qmap.h:575 — `if
    (sh->count > 1) { sh->deref(); sh = new QMapPrivate(sh); }`):
    new(12) = the new QMapPrivate (**12 B = {count@0, node_count@4,
    header@8}** — the tree's QMapPrivate adds nothing beyond the
    header), new(16) = the header node (QMapNodeBase), new(24) = the
    QMapNode<QString,ConfigGroup> tree nodes (16-B base + data@16 +
    key@20), the copy() recursion = the deep copy of the inner
    ConfigGroup maps. The non-const begin() detaches (qmap.h:522) —
    so `groups.begin().key()` reproduces the whole structure. The
    8y "threading cluster PENDING" is resolved: it is detach(), not
    custom housekeeping.
  - **The implementation** (vldeps.cpp): `if (groups.isEmpty())
    setGroup(QString("DefaultGroup")); else { QString first =
    groups.begin().key(); setGroup(first); }` — the local `first` =
    the vendor's local L.
- **load() wired**: the initGroup() call (@0x4473f8 — the [0x644DD0]
  slot) landed now that the body exists. The gate is unchanged (the
  setGroup insert prints nothing; the gated run never reaches a
  config write).
- **groupIsEmpty @0x4499cc (2800 B)** — remains DEAD-IN-FLOW (never
  called in VLE's code; NK2Config non-polymorphic → no vtable entry
  either) — documented, not reproduced (the standing rule).
- **Remaining**: the NK2MessageBox style-4 palette; the CTextEdit
  cluster core (the big one).

### 38ae. NK2MessageBox::standardIcon style-4 palette path FULLY DECODED + implemented (8be; opie-vendor 4cba41537)
- **The path @0x43f4c4-0x43f830** (the round-5a PENDING — the last
  small item): style == 4 → the palette recolour (instead of the
  scale path):
  - `QPalette pal = QApplication::palette(0)` (the static,
    qapplication.h:107 — sret @sp+28); `QColorGroup g = pal.normal()`
    — the copy ctor @0x43f4e4 from [pal.data+4] = **QPalData::normal**
    (the +4 leg — NOT the "+28 group" the 5a comment guessed); the
    copy is **DEEP** (new QBrush[14] + per-brush copy, qpalette.cpp:
    180-186) — the vendor destroys pal early @0x43f4fc (safe).
  - **Per-icon recolour** — `setColor(i, brush(role).color().rgb() |
    0xff000000)`:
      icon 1: (2, Dark) (3, Base) (4, Text)
      icon 2: (1, Base) (2, Text) (3, Dark)
      icon 3: (1, Dark) (2, Text) (3, Base)
  - **The roles**: the offsets [g.br+16/+24/+36] = br[4]/br[6]/br[9]
    = **Dark/Text/Base** (the ColorRole enum qpalette.h:70-73 —
    Base=9 confirms the setPaper round's role 9; Mid=5, BrightText=7
    are NOT used here). The color source = [QBrushData+12] =
    color.rgbVal — the key unlock: **QBrush is the pointer wrapper**
    ({data@0} — 4 B), so [g.br+4*role] = br[role].data directly
    (QBrush::color() = data->color, qbrush.h:61; brush(r) = br[r],
    qpalette.cpp:288-291). QColorGroup.br = the QBrush[14] role array
    (the inline foreground() = br[Foreground].color() etc.).
  - **setColor = the INLINE** (qimage.h:357-364): `if (i >=
    data->ncols) warningIndexRange("setColor", i); if (data->ctbl)
    data->ctbl[i] = c;` — **CHECK_RANGE defined** (qglobal.h:535 —
    the tree default → my build has it too) → the warning qWarning
    ("QImage::%s: Index %d out of range", qimage.cpp:726-734). The
    vendor's EIGHT guard calls (@0x43f668-0x43f820 — 'setColor'
    @0x5cb4a4, the per-icon index args 1/2/3/4) **REJOIN the write**
    (@0x43f830 `b 0x43f568`) = exactly the inline's warn-then-write
    semantics. The image fields: ncols = [image.data+16], ctbl =
    [image.data+28] — the QImageData struct (src/kernel/qimage.h:
    200-222: count@0, w@4, h@8, d@12, ncols@16, nbytes@20, bitordr
    @24, ctbl@28, bits@32, ...).
  - The "other icon" dispatch (@0x43f52c: ~QColorGroup → the scale
    path @0x43f3dc) = **dead** (the entry switch already returned
    empty for icons ≠ 1/2/3).
  - The frame: the QImage handle @sp+32 (4 B — QImage = {QImageData*
    data}), the palette sret @sp+28, g @sp+36; the cleanup chain
    @0x43f838+ (~QColorGroup/~QImage/~QPixmap/~QPalette).
- **The XPM recolour semantics** (for the record): icon2 (warning,
  4 colors: None/yellow/black/gray) → yellow→Base, black→Text,
  gray→Dark; icon3 (information, 5 colors) → idx1→Dark, idx2→Text,
  idx3→Base; icon1 (the broken "Ignore" XPM) → idx2→Dark, idx3→Base,
  idx4→Text (on an unparseable image — the guards fire if the gates
  ever reach it; the vendor behaves identically).
- **Remaining**: ONLY the CTextEdit cluster core (the CRichText
  ctors/init/parse family, CTextParagraph::init, CTextFlow, the
  CRichTextFormatter engine, createRichText's attribute loop + the
  [eng+72] formatter creation, doResize/doAutoScroll bodies, the
  selection/draw family, the two ~CTextEdit teardowns,
  setMimeSourceFactory's [vp+8] quirk, the mouse/key handlers).

### 38af. The CRichText 6-arg ctor FULLY DECODED + implemented; the cluster field layout extended (8bf; opie-vendor d8002be90)
- **The 6-arg ctor @0x5174e8 (1444 B)** — the createRichText entry —
  FULLY DECODED + implemented at call-flow level:
  - coll = new(32) CTextFormatCollection (@0x517524/0x517550 —
    sizeof = 32 verified; the skeleton pads).
  - fmt = CTextCharFormat(font, **QColor()**) — the stack local
    @sp+52 (@0x517568). QColor() = {pix=0, rgbVal=RGB_INVALID=
    0x40000000} (qcolor.h:46/151-152) — matching the vendor's stores
    @0x517578/0x51757c — **this confirms createRichText's 0x40000000
    mask = the RGB_INVALID (invalid-color) test**.
  - item = new(4) QStyleSheetItem((QStyleSheet*)**0**, QString(""))
    (@0x5175ac-0x5175d8 — the sheet = NULL via the delay-slot
    `move a1,zero`; QStyleSheetItem = the **4-B handle** (new(4));
    the class is **PUBLIC** — include/qstylesheet.h:54 — with the
    full setter API + the DisplayMode/Margin enums → the reconstruction
    calls the REAL libqte methods).
  - CTextParagraph(this, 0, coll, fmt, item) — the 4-arg base ctor
    @0x5175e8 (vendor @0x50a918, 1004 B — skeleton stub storing the
    PROVEN item@+76; the 5-arg variant @0x50b370 (640 B) takes the
    extra QMap → the +80 attr map).
  - [this+128] = context (the shared_null ref++ dance @0x517668-
    0x517690 = the natural QString assign); **[this+132] = [this+76]**
    (@0x51766c/0x517680 — the base's item copy; ALL the item setters
    read [this+132]).
  - factory = factory ?: QMimeSourceFactory::defaultFactory()
    (@0x5178f0 — the beqz s4 leg); ss = ss ?: QStyleSheet::
    defaultSheet() (@0x5178c0 — the beqz s5 leg); [this+140] =
    factory; [this+136] = ss (@0x5176a8/ac).
  - item->setDisplayMode(**DisplayBlock=0**) (@0x5176b4 — the
    delay-slot `move a1,zero`; the DisplayMode enum {DisplayBlock,
    DisplayInline, DisplayListItem, DisplayNone} src/kernel/
    qstylesheet.h:68-72); setFontFamily(font.family()) (@0x5176e8 —
    the implicit QString(const char*) conversion, qstring.h:364, the
    temporary dtor @0x517724); setFontItalic(font.italic())
    @0x517754; setFontUnderline(font.underline()) @0x517784;
    setFontWeight(font.weight()) @0x5177b4; setFontSize(font.
    pointSize()) @0x5177e4; **setLogicalFontSize(3)** (@0x5177fc —
    the HARDWIRED 3, the `li a1,3` delay slot @0x517808);
    setMargin(**MarginAll=4**, margin) (@0x517814 — the Margin enum
    {MarginLeft, MarginRight, MarginTop, MarginBottom, MarginAll, ...}
    src/kernel/qstylesheet.h:117-125; a2 = [sp+160] = the margin arg).
  - [this+148] = 1 (the BYTE flag, @0x51782c `sb v0,148`);
    CRichText::init(source, &localInt@sp+40=0) (@0x517834 — the
    parser init, 2204 B — skeleton stub); **[this+136] = 0; [this+140]
    = 0** (@0x517848/4c — the ss/factory ZEROED after init —
    reproduced literally; their lifetime spans only the ctor's
    setter sequence... or init() reads them — pending).
  - **The dead teardown region @0x51790c-0x517a8c** (~CTextParagraph
    D2 + the collection delete + the ~L/~fmt family — UNREACHABLE in
    the ctor: the fallback paths rejoin @0x5176a4/0x5176ac) — NOT
    reproduced (dead vendor code).
  - **The 9-arg ctor @0x515188 (772 B)** — the copy-variant (the
    CTextCharFormat copy ctor + the QStyleSheetItem copy ctor + the
    5-arg base ctor with the QMap + the same setter sequence) —
    **NO CALLERS in the whole binary** (grep-verified) — dead,
    documented not reproduced.
- **The cluster field layout extended** (crichtext.h) — CTextParagraph:
  +76 item, +128 context, +132 item copy, +136 ss, +140 factory,
  +148 flag — **offsetof-verified under qemu: sizeof=156 (== the
  vendor's new(156)), dict4=4 item76=76 attr80=80 flow120=120
  ctx128=128 item132=132 ss136=136 fac140=140 flag148=148**;
  CTextFormatCollection=32. The +128..155 fields are written through
  the CRichText this — the sizes force them into the base's span
  (base-vs-derived attribution pending the base ctor/init decode).
- **The ctor-chain classes**: CTextCharFormat (the (QFont,QColor)
  ctor 732 B / copy 520 / dtor 712 / createKey 892 / makeTextFormat
  4968 — skeleton stubs), CTextFormatCollection (ctor 96 /
  registerFormat 560 / unregisterFormat 320 — stub), CRichText::init
  (2204 — stub), the 4-/5-arg base ctors (stubs), ~CRichText (396 —
  stub), invalidateLayout (104 — stub).
- **Future**: CRichText::init + the parser primitives (eat 124/
  lookAhead 84/hasPrefix 96+156/eatSpace 344 — the small self-
  contained family), then parse (16040), CTextParagraph::init (1644),
  CTextFlow, the formatter, createRichText's attribute loop, the
  selection/draw family, the ~CTextEdit teardowns, setMimeSource
  Factory's [vp+8] quirk.

### 38ag. The parser primitives FULLY DECODED + implemented (8bg; opie-vendor 33cdea7b3)
- **eat(source, pos, c) @0x4ef58c (124 B)** — the STICKY-flag
  consume: `if (![this+124]) → flag = 0, return 0` (the entry
  `lbu v0,124; beqz → 0x4ef5e0` — the previous eat's failure sticks
  across the chain); else compare source[pos] with c **BYTEWISE**
  (the high byte first @0x4ef5cc/0x4ef5d0 `lbu 1(...)`, then the low
  @0x4ef5d4/0x4ef5d8 — QChar = ushort LE; equivalent to QChar ==):
  match → pos++ (@0x4ef5f4 `addiu`/0x4ef5f8 store), flag = 1, return
  1; mismatch → flag = 0, return 0 (@0x4ef5e0 `sb zero,124`). No
  range check (the parse loop guards). The buffer = source.d->unicode
  ([d+4] — the QStringData {ref@0, unicode@4, ascii@8, len@12},
  qstring.h:343-351; 2 B/char — the `sll 1`) or the **[0x64743C] GOT
  slot** when d == 0 (@0x4ef5ac — file 0, loader-resolved — PENDING
  identification; the same slot in lookAhead @0x4ef618 + eatSpace
  @0x4f0c90 + hasPrefix#2).
- **lookAhead(source, pos, c) @0x4ef608 (84 B)** — the non-consuming
  compare: source[pos] == c → 1 else 0 (the byte-wise high/low
  compare @0x4ef638-0x4ef650 — the **xor/sltiu trick**: (low ^ low)
  < 1 unsigned = equal; the high mismatch → the delay-slot
  `move a3,zero` @0x4ef648 → return 0). pos UNTOUCHED. No range
  check, no sticky flag.
- **hasPrefix(source, pos, c) @0x4ef65c (96 B)** — `(pos <
  source.len — the SIGNED slt @0x4ef66c) && [this+124] != 0
  (@0x4ef678 — the sticky flag: 0 → return 0 WITHOUT comparing) &&
  source[pos] == c` (the byte compare @0x4ef69c-0x4ef6b8). The &&
  short-circuit order matches.
- **hasPrefix(source, pos, s) @0x4ef6bc (156 B)** — `(pos + s.len) <
  source.len` — the **UNSIGNED sltu @0x4ef6d8/dc — QUIRK: the STRICT
  <** (a prefix ending exactly at the source's end is REJECTED);
  s.len <= 0 → 1 (@0x4ef6e8 `blez` → @0x4ef750 `li v0,1`); else the
  bytewise loop (@0x4ef700-0x4ef744: the highs first, then the lows
  — all match → 1 at i == s.len (`beq t1,a0`), mismatch → 0). NO
  sticky-flag check (unlike the QChar variant).
- **eatSpace(source, pos, b) @0x4f0c34 (344 B)** — start = pos (the
  s4 save in the BEQZ's delay slot @0x4f0c80); while (pos < len —
  the SIGNED slt @0x4f0c74/0x4f0cd0 — && source[pos].isSpace() —
  QChar::isSpace() via the &source[pos] pointer @0x4f0cec): if (b)
  pos++ (@0x4f0d08-0x4f0d24); else the NBSP path @0x4f0c8c: beq
  source[pos].HIGH, s3 → 0x4f0d50 { bnez low → consume; else stop
  (the undo @0x4f0d58) }; high != s3 → consume (the fall-through
  @0x4f0cc0). **QUIRK: `li s3,160` @0x4f0c88 is DEAD** (the `b
  0x4f0cdc` @0x4f0c84 skips it; no branch targets it — grep-
  verified) — **s3 = the CALLER'S STALE callee-saved register** →
  the compare is against garbage (a vendor bug); the consume path
  dominates in practice. Return = (start < pos) — "ate at least
  one" (the slt @0x4f0d2c/0x4f0d60/0x4f0d6c). The skeleton consumes
  while isSpace (the dominant behavior); the stale-register quirk is
  documented, not reproducible in C++.
- **The +124 sticky flag** = a CTextParagraph field (m_flag124 —
  the vendor's [this+124] through the CRichText this; the +124..127
  opaque split — offsetof re-verified: sizeof=156, all offsets exact).
- **The implementations** (crichtext.cpp): at()-based QChar compares
  (the uint conversion vs the vendor's signed index — the OOB edge
  documented); the hasPrefix#2 range guard as the unsigned compare;
  the eatSpace consume-while loop.
- **Future**: CRichText::init (2204) + parse (16040) + the parse*
  family, CTextParagraph::init (1644), CTextFlow, the formatter,
  createRichText's attribute loop + the [eng+72] formatter creation,
  the selection/draw family, the ~CTextEdit teardowns,
  setMimeSourceFactory's [vp+8] quirk, the mouse/key handlers.

### 38ah. CRichText::init FULLY DECODED + call-flow implementation; the parser family stubs; _Unwind_Resume confirmed (8bh; opie-vendor d9de1e2d0)
- **init(source, state) @0x5148ec (2204 B)** — fully decoded +
  implemented (call-flow level):
  - flow == 0 → flow120 = new CTextFlow — the **new(80)** @0x514e0c-
    0x514e3c → **sizeof(CTextFlow) = 80** (the skeleton pads; the
    store in the `b 0x51493c` delay slot).
  - L = QString(''); item = m_ss136->item(L) — the **CONST**
    QStyleSheet::item overload (the stub index 2464 — verified via
    the -D symbol table); m_rootItem144 = item (@0x514978 — the +144
    field); ~L.
  - **flag124 = 1** (@0x5149c8 — the sticky eat flag INIT — the 8bg
    flag gets its writer); **space_ = 0** (@0x5149cc — the static
    char @0x647ec0 zeroed every init; the CRichText::space_ symbol).
  - if (!flag148): the single-pass path @0x514d9c (fmt = the +8
    copy; parse; ~fmt; **[this+152] = 0 in the delay slot** @0x514e00;
    return) — DEAD in practice (the 6-arg ctor sets +148 = 1 @0x51782c
    before init @0x517834).
  - the LOOP path: fmt = the **+8 charFormat copy** (both paths copy
    a CTextCharFormat from this+8 @0x5149f4/0x514db0 — the +8 member
    = the 4-arg base ctor's fmt copy — opaque in the skeleton,
    reached via the documented reinterpret); parse(this, this,
    m_item76, 0, fmt, source, state, wsm=0) @0x514a1c — **NO sret
    (a0 = this — void return)**; ~fmt (@0x514a2c).
  - **the tag dispatch @0x514ab0-0x514b04 — DEAD via the vendor's
    QChar byte-reversal quirk**: the hasPrefix QChar args are
    stack-built {byte0=0, byte1=60} (@0x514ab4-0x514abc, a3 = sp+43)
    / {0,47} (@0x514adc-0x514ae8, a3 = sp+41) = **QChar 0x3C00/
    0x2F00 — NOT '<' (0x003C) / '/' (0x002F)** → hasPrefix never
    matches → always falls to the state++ exit. **REPRODUCED
    LITERALLY** (QChar(0x3C00)/QChar(0x2F00) + the parseCloseTag/
    parseOpenTag legs — the dead dispatcher stays faithful).
  - the exit: state++ (@0x514d14/514d1c); if (state < len-1 — the
    SIGNED slt @0x514a64-0x514a74) → the loop restart (@0x5149e4);
    else m_exit152 = 0 (@0x514a7c) + return. The (int)(len-1) cast
    in my code matches the signed compare (the len=0 wrap edge).
- **The parser family signatures VERIFIED via the sret analysis**:
  - **parse(par, item, par2, fmt, source, state, wsm)** — NO sret
    (a0 = this — void; the result unused at the call site); the fmt
    stack slot carries the ADDRESS (@0x5149fc — the by-value mangling
    quirk family; the reference declaration matches the data flow) —
    stub (16040 B @0x5108dc).
  - **parseOpenTag(source, pos, attrs, b) RETURNS QString** — the
    hidden sret a0 @0x514bc0 = init's local @sp+48; this = a1; source
    = a2; pos = a3 — **read + written back** (@0x5075e4 `sw s2,0(a3)`
    — *pos = *pos+1); attrs = [sp+136] (the QMap **detach** inlined
    @0x507990 — the count<2 sltiu pattern); b = [sp+140] — ***b = 0
    at entry** (@0x5075e8). Decoded so far: hasPrefix(pos+1, '!')
    (@0x5075bc — QChar 33 on the stack) then hasPrefix#2(pos+2, "--")
    (@0x50762c — "--" @0x5d085c) — the "<!"/"<!--" comment/
    declaration detection — stub (5168 B @0x50757c).
  - **parseCloseTag(source, pos) RETURNS QString** — the sret @sp+52
    (@0x514d24; this = a1 via the delay-slot pre-set @0x514b08) —
    stub (292 B @0x4f8e3c).
- **THE _Unwind_Resume CONFIRMATION**: the [0x644E18] data slot
  (the setText orphan block + the heightForWidth/parseOpenTag cleanup
  paths) = **dynsym 370 = _Unwind_Resume@GCC_3.0 (500 B, UND)** —
  the orphan blocks ARE exception landing pads (the vendor compiled
  with exceptions ON — the Makefile note confirmed; VLE has
  .gcc_except_table). The stubs' cleanup paths documented.
- **The field layout extended**: +8 charFormat (opaque — the base
  ctor's copy), +124 flag124 (init sets 1), +144 rootItem144 (const
  QStyleSheetItem*), +148 flag148 (the init branch), +152 exit152
  (zeroed at every exit). **offsetof re-verified: CTextParagraph/
  CRichText sizeof=156 (item76=76 attr80=80 flow120=120 flag124=124
  ctx128=128 item132=132 ss136=136 fac140=140 root144=144 flag148=
  148 exit152=152), CTextFlow=80.**
- **Future**: the parse family bodies (parse 16040 / parseOpenTag
  5168 / parseCloseTag 292 / parseHTMLSpecialChar 1952 / parseWord
  1632 / parsePlainText 1336), CTextParagraph::init (1644) + the
  base ctors (1004/640), CTextFlow ctor/dtor, the formatter,
  createRichText's attribute loop + the [eng+72] formatter creation,
  the selection/draw family, the ~CTextEdit teardowns,
  setMimeSourceFactory's [vp+8] quirk, the mouse/key handlers.

### 38ai. The [vp+8] "quirk family" DISSOLVED — delay-slot misreads — setPaper + setMimeSourceFactory implemented (8bi; opie-vendor 1faa3cf05)
- **setMimeSourceFactory @0x4e540c (68 B)**: v0 = eng (@0x4e5424);
  the `sw a1,8(v0)` @0x4e5434 is the **viewport() JALR's delay slot**
  — it runs BEFORE the callee with v0 still = ENGINE (the viewport()
  result hasn't overwritten it) → **[engine+8] = f** — the CORRECT
  mimeSourceFactory field. **The 8ax "[vp+8] mismatch" was a
  delay-slot misread** (the same trap family as resizeEvent's oldW
  save @0x4ec580 / setText's flow save @0x4ed7b8). Then the TAIL
  viewport()->update() (@0x4e5438-0x4e544c). IMPLEMENTED.
- **setPaper @0x4e5854 (204 B)** — the 8ay "viewport leg" RE-decoded
  (the 8ay notes' "[vp+8] = [vp+0]" was the same misread family):
  - engine+24/+32.setBrush(Base=9, b) (unchanged — 8ay ✓);
  - **flag120 |= 8** (@0x4e58b8-0x4e58cc — `lw v0,120(v1); ori v0,
    v0,8; ... jalr viewport; sw v0,120(v1)` — the delay-slot store):
    **THE paletteChange bit-3 "custom colors" flag** — the semantics
    now explained: setPaper marks the engine's colors custom so
    paletteChange (@0x4e5494 — the 8bb bit-3 gate) stops syncing
    from the palette;
  - **viewport()->setBackgroundColor(b.color())** (@0x4e58d0-0x4e58e4
    — the viewport vtable slot 20 @0x52e300 = **QWidget::
    setBackgroundColor(QColor const&)** (libqte _ZTV7QWidget reloc);
    a1 = [s1]+8 = &QBrushData::color — the QBrush pointer-wrapper
    ({data@0}, qbrush.h:61 — color() = data->color — the same
    address);
  - the TAIL @0x4e58f0-0x4e5918: viewport()->update().
  IMPLEMENTED — the 8ay "documented deviation" retires (the leg was
  real all along).
- **The twin @0x4e5450**: the same pattern with `[engine+0] = a1`
  (the m_styleSheet field — the delay-slot store) + viewport()->
  update() — **NO dynsym symbol and NO callers** (grep-verified —
  the dynsym jumps 0x4e540c+68 → 0x4e5494) — dead, documented not
  reproduced.
- **The lesson (recorded for the cluster rounds)**: in this binary
  the argument setup frequently lives in the JALR's DELAY SLOT
  (`lw t9,X(gp); nop; jalr t9; move aX,...` / `sw ...,N(v0)` AFTER
  the jalr) — the register values at the delay slot are the PRE-call
  values. Every "[X+off] = Y" that looks like a field corruption
  must be checked against the delay-slot ordering FIRST.

### 38aj. heightForWidth FULLY DECODED + implemented — the STACK-local CRichText + the +100 height field (8bj; opie-vendor e3fb96df3)
- **heightForWidth(width) @0x4e5988 (380 B)**:
  - **CRichText rt — a STACK local @sp+44 (156 B — the vendor ELIDES
    the new**; the 6-arg ctor call @0x4e5a40 with a0 = s1 = sp+44 —
    the frame holds the 156-B object @sp+44..199).
  - source = eng+16 (s4 — the delay-slot save @0x4e59cc: v0 = eng
    BEFORE viewport() overwrites it — **the 8bi trap family again**);
    font = viewport()->font() (the [vp+104] = fnt copy @0x4e59d8);
    context = &eng+20 (s2 @0x4e59f4); **margin = 8 HARWIRED** (the
    `li v1,8` @0x4e5a1c — NOT the crect check — the 8ba createRichText
    crect margin check stays in createRichText); factory =
    mimeSourceFactory(); ss = styleSheet(); ~QFont right after (the
    natural temporary @0x4e5a50).
  - rt.doLayout(NULL, width) (@0x4e5a6c — a1 = 0 via the delay slot
    @0x4e5a78, a2 = s5 = the width) — **CRichText::doLayout(QPainter*,
    int) @0x500598 (256 B)** added as a stub — it writes the HEIGHT to
    **rt+100**.
  - **return rt+100** ([sp+144] = sp+44+100 @0x4e5a80 — the new
    **m_height100** field, split out of the +84..119 opaque:
    m_opaque84[16] + m_height100 + m_opaque104[16] = 36 ✓).
  - ~CRichText (@0x4e5a84 — skeleton). The EH cleanup path @0x4e5ac8:
    ~QFont + [_Unwind_Resume via [0x644E18] — 8bh-confirmed] +
    ~CRichText — the landing pad.
- offsetof re-verified: CTextParagraph/CRichText sizeof=156
  (**h100=100**, all offsets exact), CTextFlow=80.
- **Future**: the parse family bodies (parse 16040 / parseOpenTag
  5168 / parseCloseTag 292 / doLayout 256 / eatCloseTag 980),
  CTextParagraph::init (1644) + the base ctors (1004/640), CTextFlow
  ctor/dtor, the formatter, createRichText's attribute loop + the
  [eng+72] formatter creation, the selection/draw family, the two
  ~CTextEdit teardowns, the mouse/key handlers.

### 38ak. THE QChar CORRECTION — {rw@0, cl@1} — the "byte-reversal quirk" RETRACTED; parseCloseTag implemented (8bk; opie-vendor f89b218de)
- **QChar = TWO chars {rw@0, cl@1} — the HIGH byte FIRST** (qstring.h:
  217-247: `QChar(char c) { rw = 0; cl = (uchar)c; }`, `QChar(ushort rc)
  { rw = (rc>>8)&0xff; cl = rc&0xff; }`) — NOT a bare ushort. The
  QString unicode buffer = {rw, cl} QChar pairs; the callee's byte@1
  = **cl (LOW)**, byte@0 = rw (HIGH).
- **The 8bg/8bh "byte-reversal quirk / dead dispatcher" conclusions
  RETRACTED**: the vendor's stack-built QChar args {byte@0=0,
  byte@1=60} (@0x514ab4-0x514abc) and {0,47} (@0x514adc-0x514ae8)
  ARE **QChar('<') = {rw=0, cl=0x3C}** / **QChar('/') = {0, 0x2F}** —
  CORRECT. **init()'s tag dispatch is ALIVE** — hasPrefix(source,
  state, '<') / hasPrefix(source, state+1, '/') match correctly → the
  parser loop really dispatches parseCloseTag/parseOpenTag. The 8bh
  code FIXED: QChar(0x3C00) → QChar('<'), QChar(0x2F00) → QChar('/').
  The eat/lookAhead/hasPrefix implementations (QChar ==) were already
  equivalent — only the comments were wrong (corrected: byte@1 = cl
  compared FIRST, then byte@0 = rw).
- **eatSpace's b==0 "NBSP path" re-interpreted**: byte@1 (= cl) vs s3
  — **160 = 0xA0 = NBSP's cl** — the intent: "eat spaces but stop at
  a pure NBSP (cl == 0xA0 && rw == 0)"; b = "also eat NBSP".
  `li s3,160` @0x4f0c88 remains **DEAD** (raw-disasm-verified: the
  `b 0x4f0cdc` @0x4f0c84 skips it; no branch targets it — s3 = the
  caller's stale callee-saved register); parseCloseTag calls with
  b=1 — the stale path likely dead in practice.
- **parseCloseTag @0x4f8e3c (292 B) FULLY DECODED + implemented**:
  `*pos += 2` (skip "</" @0x4f8e64-74); `ret = parseWord(source,
  pos, true, true)` — **the sret PASS-THROUGH** (@0x4f8e8c — a0 = own
  sret, a1 = this, a2 = source, a3 = pos, [sp+16]/[sp+20] = the two
  bools — the result lands directly in parseCloseTag's return slot);
  `eatSpace(source, pos, true)` (@0x4f8ea4 — a3 = 1 delay slot);
  `eat(source, pos, QChar('>'))` (@0x4f8ebc — the stack QChar
  {rw=0@32, cl=62@33} = '>' — correct, no quirk); return the
  parseWord result (v0 = s3 = sret @0x4f8edc). The EH pad @0x4f8f00+
  ([0x644E18] = _Unwind_Resume).
- **parseWord declared**: QString return (the sret analysis — the
  prologue saves s3 = a0 (sret), s5 = a1 (this), s1 = a2 (source),
  s4/s6 = the bools @0x4f8828/0x4f882c); signature (QString const&,
  int&, bool, bool) — @0x4f87dc, 1632 B — stub (the cluster round).
- **The QChar lesson (for the parser rounds)**: every QChar compare/
  build in this cluster must be read as {rw@0, cl@1} — the callee
  compares cl (byte@1) FIRST, then rw (byte@0); the QString buffer
  stores {rw, cl} pairs; QChar('<') = {0x00, 0x3C} in memory. The
  8bh "never matches" conclusions were layout misreads, not vendor
  bugs.
- **Future**: parse (16040) + parseOpenTag (5168) + parseWord (1632)
  + parseHTMLSpecialChar (1952) + parsePlainText (1336) + eatCloseTag
  (980) bodies, CTextParagraph::init (1644) + the base ctors
  (1004/640), CTextFlow ctor/dtor, the formatter, createRichText's
  attribute loop + the [eng+72] formatter creation, the selection/
  draw family, the two ~CTextEdit teardowns, the mouse/key handlers.

### 38al. CRichText::doLayout FULLY DECODED + implemented + the CRichTextFormatter skeleton (8bl; opie-vendor fb9faeb5e)
- **doLayout(painter, width) @0x500598 (256 B)**:
  - CRichTextFormatter fmt — the **STACK local @sp+24**, ctor
    (CRichText&) (@0x5005c4-0x5005d8 — a0 = the local, a1 = this);
  - invalidateLayout() (@0x5005e8 — CTextParagraph::invalidateLayout
    (this));
  - flow()->initialize(width) (@0x500600-0x500624 — flow() =
    [this+120]; a1 = the width via the delay slot);
  - fmt.initParagraph(p, this) (@0x500634 — a2 = this via the delay
    slot);
  - fmt.updateLayout(p, **-1**) (@0x500650 — a2 = -1 via the
    `li a2,-1` delay slot @0x50065c — **NOT the width!**);
  - void return (no v0 setup — the epilogue @0x500660-0x500678).
  The +100 height write (heightForWidth's return field) happens
  inside the formatter's updateLayout/initParagraph — PENDING the
  formatter round.
- **CRichTextFormatter skeleton** (ctor(CRichText&) @0x4efd24 132 B /
  initParagraph @0x4fb218 76 B / updateLayout — stubs; the full method
  map in the header: makeLineLayout @0x4ff8f4 2912, gotoNextItem
  @0x4ff518 988, drawLabel @0x50c020 2332, rightOneItem @0x500ad4
  336, lazyRightOneItem @0x4fb13c 220, update @0x5015f0 256, pastEnd
  @0x4efdd4 28).
- **Future**: parse (16040) + parseOpenTag (5168) + parseWord (1632)
  + parseHTMLSpecialChar (1952) + parsePlainText (1336) + eatCloseTag
  (980) bodies, CTextParagraph::init (1644) + the base ctors
  (1004/640), CTextFlow ctor/dtor, the formatter bodies,
  createRichText's attribute loop + the [eng+72] formatter creation,
  the selection/draw family, the two ~CTextEdit teardowns, the
  mouse/key handlers.

### 38am. CTextFlow's +16/+48 = QList<CTextCustomItem> — the QGList::clear() identification (8bm; opie-vendor 474a86001)
- **The runtime GOT probe** (main bp @0x51af80): [0x644D9C] → libqte
  0x1371EC = **QGList::clear()** (268 B); [0x644D48] → libqte
  0x136440 = **QGList::QGList()** (60 B). libqte base = 0x2B772000
  (shared_null-anchored).
- **ctor @0x4f3020 (244 B)**: QGList::QGList() + the vptr stores
  (**_ZTV5QListI15CTextCustomItemE**+8) on the members at +16 and
  +48; [this+0/4/8/12] = 0 → the two members ARE
  **QList<CTextCustomItem>** (sizeof = sizeof(QGList) = 32 verified;
  16+32+32 = 80 == the vendor's new(80)).
- **initialize @0x4efff8 (84 B)**: [this+0] = width, [this+4] = 0,
  [this+8] = 0, then **QGList::clear() on BOTH lists** (+16
  @0x4f0028, +48 @0x4f0038 — the tail) — "re-init = width + clear
  both custom-item lists" — **the 8ba "constructing sub-objects"
  reading was WRONG**.
- **dtor @0x4f2db8 (308 B)**: per list (+48 first, then +16 — the
  tail @0x4f2e5c): the vptr switch + QGList::clear() + ~QGList (D2)
  = **exactly the ~QList() { clear(); } + base dtor shape**
  (qlist.h:46-72 — QList<T> : public QGList with the PUBLIC ctor/
  dtor/clear re-exposing the protected QGList ones; ~QList() {
  clear(); } @51, clear() @72; QGList's own ctor/dtor/clear are
  PROTECTED (qglist.h:79+)).
- **The skeleton upgraded to the faithful QList<CTextCustomItem>
  members** (+ the CTextCustomItem skeleton class — the type
  parameter only; <qlist.h>) — my binary instantiates
  QList<CTextCustomItem> like the vendor. initialize():
  m_items16.clear()/m_items48.clear() (public ✓); the ctor/dtor map
  to the vendor's sequence exactly. offsetof-verified: CTextFlow
  sizeof=80, items16=16, items48=48 — exact.
- **Future**: parse (16040) + parseOpenTag (5168) + parseWord (1632)
  + parseHTMLSpecialChar (1952) + parsePlainText (1336) + eatCloseTag
  (980) bodies, CTextParagraph::init (1644) + the base ctors
  (1004/640), the formatter bodies, createRichText's attribute loop
  + the [eng+72] formatter creation, the selection/draw family, the
  two ~CTextEdit teardowns, the mouse/key handlers.

### 38an. CTextParagraph is NOT polymorphic — the base ctor FULLY DECODED — the skeleton corrected (8bn; opie-vendor 06c28f79e)
- **The 4-arg base ctor @0x50a918 (1004 B)** — fully decoded:
  - **NO vptr — CTextParagraph is NOT polymorphic**: NO
    _ZTV14CTextParagraph/_ZTV9CRichText/_ZTV9CTextFlow in the dynsym
    (the _ZTV list carries QDict<CTextCharFormat>/QList<...>/
    CTextTable/CTextEdit/CTextCustomItem/CTextTableCell/**CTextCharFormat
    (16 B)** — but NOT the paragraph/flow/richstring classes); the
    ctor stores the parent arg at **+0** (@0x50a95c `sw a1,0(a0)` —
    no vptr store in the whole 1004 B); every call site is direct.
    **The 8ba "virtual dtor proves vptr@0" inference was WRONG** —
    the skeleton's virtual dtor REMOVED; +0 = the parent field
    (prevInDocument's [this+0] fallback @0x4efa74 ✓).
  - [this+0] = parent; **[this+4] = coll** — the second arg is the
    CTextFormatCollection* = the QDict<CTextCharFormat>* setText's
    teardown deletes (**CTextFormatCollection derives
    QDict<CTextCharFormat> with NO own vtable** — shares the QDict's;
    the teardown's vtable switch to _ZTV5QDictI15CTextCharFormatE =
    the QDict base chain).
  - CTextCharFormat copy ctor → **this+8** (@0x50a950-0x50a96c —
    the fmt member; the vendor's CTextCharFormat size pending —
    opaque, the copy inert).
  - **CTextRichString(this+60, coll)** (@0x50a978-0x50a984) — the
    rich-string member at +60 (16 B — +60..75): the new skeleton
    class (the vendor ctor @0x4efc64 = the **20-B trivial** coll
    store; dtor @0x4f7fc0 28 B, operator= @0x4f7cd8 744 B, insert
    @0x4fa928 436 B, clear @0x4f7bb0 296 B, setLength @0x4f7674
    896 B — the cluster round).
  - [this+76] = item (@0x50a988-0x50a990 — the 4th arg via the
    stack slot [sp+80]).
  - **the +80 map: the INLINE QMap default-ctor** (@0x50a994-0x50aa28:
    new(12) QMapPrivate{count=1, node_count=0} + new(24) header node
    {leaf, data/key = shared_null refs} + [this+80] = sh @0x50aa18)
    — the m_attr80 member's automatic construction is IDENTICAL
    (QMap() { sh = new QMapPrivate; }).
  - **CTextParagraph::init()** @0x50aa2c (the 1644 B field
    initializer — the +84/+88/+92 list pointers, the +100 height,
    the +120 flow — stub added; called by both base ctors).
  - **The EH cleanup region @0x50aaa4-0x50acd0** (the dtor cluster:
    ~CTextRichString/~CTextCharFormat/deleteSelf/delete/QMapPrivate::
    clear — unreachable in the normal flow: the only entries are the
    makeSharedNull retries @0x50aa6c/0x50aa88 rejoining @0x50aa04/
    0x50a9e8) — NOT reproduced.
- **nextInDocument/prevInDocument** (the list-pointer fields):
  next descends from **[this+92]** via the **[+84]** chain
  (@0x4ef9c8-0x4ef9ec); prev uses **[this+88]** with the **[this+0]
  parent** fallback (@0x4efa28/0x4efa74) — +84/+88/+92 documented
  in the opaque84 region (semantics pending).
- offsetof-verified: CTextParagraph/CRichText sizeof=156 (**parent=0
  dict4=4 rich60=60** item76=76 attr80=80 h100=100 flow120=120
  flag124=124 ctx128=128 item132=132 ss136=136 fac140=140 root144=
  144 flag148=148 exit152=152), CTextFlow=80, **CTextRichString=16**.
- **Future**: CTextParagraph::init (1644) + the 5-arg ctor (640),
  the parse family bodies, the formatter bodies, createRichText's
  attribute loop + the [eng+72] formatter creation, the selection/
  draw family, the two ~CTextEdit teardowns, the mouse/key handlers.

### 38ao. CTextParagraph::init() field-init IMPLEMENTED — the global ID counter, the flow INHERITANCE, the alignment default (8bo; opie-vendor b362d2def)
- **init() @0x50a2ac (1644 B)** — decoded to the field-init + the
  attribute PATTERNS (the full attribute interpretation pending):
  - **the global paragraph counter**: the .bss word **@0x647EAC**
    (accessed via the [0x6446FC] data.rel.ro base slot + 32452 —
    @0x50a2e8-0x50a300): v1 = counter; **[this+108] = v1** (the ID);
    **[this+104] = 1** (byte); counter = v1+1 — the new m_id108/
    m_flag104 fields + the file-scope static.
  - the zeroes: **+84/+88/+92/+96** (the list pointers), **+100**
    (the height), **+105** (byte @0x50a318), **+112** (@0x50a50c —
    before the 'clear' leg).
  - **the flow INHERITANCE**: [this+120] = 0 (the beqz's delay slot
    @0x50a320) then **IF (parent) [this+120] = parent->flow()**
    (@0x50a31c `beqz a2,0x50a33c` skip — the CRichText root passes
    parent = 0; child paragraphs SHARE the parent's flow).
  - **[this+116] = -1** — the ALIGNMENT default (@0x50a344/0x50a350).
  - **the attribute phase** (PENDING — the patterns): **'align'**
    (@0x5d07f0) — the inlined QMap find (the operator< node walk
    @0x50a37c-0x50a3d4) → value.lower() (@0x50a460) → operator==
    (QString, char const*) **"center"** (@0x5d0864 @0x50a48c-0x50a498)
    → **[this+116] = 36** (@0x50a4a8/0x50a4ac — 0x24); the other
    compares (@0x50a790 — left/right/justify → other values) pending;
    **'clear'** (@0x5d06fc) pending. The skeleton does the field init
    only.
- New fields: m_flag104/m_flag105/m_pad106[2]/m_id108/m_x112/
  m_align116 (+104..119 = 16 B — the m_opaque104 split; sizeof stays
  156).
- **Future**: the 5-arg base ctor (640) + init()'s attribute phase,
  the parse family bodies, the formatter bodies, createRichText's
  attribute loop + the [eng+72] formatter creation, the selection/
  draw family, the two ~CTextEdit teardowns, the mouse/key handlers.

### 38ap. ~CRichText DECODED + implemented (the item/flow ownership) + the CTextFormatCollection QDict inheritance PROVEN (8bp; opie-vendor 32fac17c2)
- **~CRichText @0x5031f4 (396 B)** — fully decoded + implemented:
  - if ([this+76] item): **~QStyleSheetItem (D1 @0x503224) + operator
    delete (@0x50323c)** — the item IS owned by CRichText;
  - if ([this+120] flow): **~CTextFlow (D1 @0x503260) + operator
    delete (@0x503278)** — the flow IS owned here (the ROOT's flow —
    parse creates it; the children INHERIT the pointer (init
    @0x50a31c) but are not CRichTexts — no double-free);
  - the +128 context QString member dtor (@0x50328c-0x5032cc — the
    dead-path family; automatic in the skeleton);
  - **TAIL CTextParagraph::~CTextParagraph (D2 @0x5032d8)** — the
    944 B base chain — pending.
  - NOTE: the +4 collection is NOT deleted here — setText's teardown
    deletes it separately (@0x4ed654-0x4ed698) ✓ consistent.
- **CTextFormatCollection ctor @0x4f196c (96 B) DECODED**: QGDict::
  QGDict(**199, StringKey, TRUE, FALSE**) (the base ctor @0x4f1988 —
  a1 = 199 buckets, a2 = 0 StringKey, a3 = 1 case-sensitive, [sp+16]
  = 0 copyk) + [s0+16] = 0 (numItems) + **the vptr = _ZTV5QDictI15
  CTextCharFormatE+8** (@0x4f19ac-0x4f19b8) — **CONFIRMING
  CTextFormatCollection : QDict<CTextCharFormat> with NO own virtuals**
  (no _ZTV9CTextFormatCollection — shares the QDict's vtable; the 8bn
  inference PROVEN). registerFormat @0x4fa6f8 (560 B) / unregisterFormat
  @0x4f182c (320 B) pending. The skeleton keeps the opaque 32 B
  (== new(32) == QGDict's 28 + padding).
- **Future**: the 5-arg base ctor (640) + init()'s attribute phase,
  the parse family bodies, ~CTextParagraph (944) + the ~CRichText
  D2 chain, the formatter bodies, createRichText's attribute loop +
  the [eng+72] formatter creation, the selection/draw family, the two
  ~CTextEdit teardowns, the mouse/key handlers.

### 38aq. CRichText::eatCloseTag FULLY DECODED + implemented — the close-tag state machine + the QStyleSheet::error warnings (8bq; opie-vendor 91ce92204)
- **eatCloseTag @0x4f8f60 (980 B)** — `CRichText::eatCloseTag(QString
  const&, int&, QString const&)` — fully decoded, call-flow-level:
  - **LIVE**: called from **parse()** at 3 sites (@0x5124d0/0x512d58/
    0x512fb4, the GOT slot **-25312(gp) = 0x6463D0**); the caller
    tests the return (`beqz v0` → the mismatch/skip path @0x513d4c).
  - `[sp+32] = parseCloseTag(source, pos)` — consumes `</name>`,
    **ADVANCES pos** (@0x4f8fb0).
  - **if (m_flag124 == 0)** (@0x4f8fc0 `bnez` — the "no close
    expected" state): `m_ss136->error(sprintf("QText Warning: Document
    not valid ( '%s' not closing #%d)", name.ascii(), pos))`
    (@0x4f8ff0-0x4f903c); `m_flag124 = 1` (@0x4f9058 — control flow
    to the compare).
  - **the compare** (@0x4f91bc — `operator==(parsed, name)`) ALWAYS
    runs (both legs converge): `parsed == name` → `m_flag124 = 1`
    (@0x4f920c); else `m_flag124 = 0` (@0x4f91dc) + `m_ss136->error
    (sprintf("QText Warning: Document not valid ( '%s' not closed
    before '%s' #%d)", name.ascii(), parsed.ascii(), pos))`
    (@0x4f90a8-0x4f9128 — **\*pos = the 3rd vararg via the stack slot
    [sp+16]** @0x4f90f0).
  - **return m_flag124** (@0x4f9194 — the reload [this+124] @0x4f9150)
    — 1 = matched, 0 = mismatch. **Net: return == (parsed == name)**;
    warn1 iff the INITIAL m_flag124 == 0; warn2 iff parsed != name
    (both can fire).
- **Key identifications**:
  - the warning virtual = **`QStyleSheet::error(QString const&) const`**
    (vtable **slot 17** — the libqte reloc @0x52d9d4 on
    _ZTV11QStyleSheet @0x52d988; **PUBLIC** qstylesheet.h:190 — the
    class is fully defined there, the skeleton's `class QStyleSheet;`
    fwd-decl is redundant); `[this+136]` = m_ss136 = the QStyleSheet*.
  - the warning format strings **@0x5d0718 / @0x5d0754** (verbatim;
    warn2 has THREE specifiers `%s %s %d`).
  - **QString::sprintf = the MEMBER** (qstring.h:398, `QString&
    sprintf(const char*, ...)`, libqte @0x145774) — `[sp+36]` is the
    `this` object (init'd to shared_null.d @0x4f8fe4), **NOT an sret
    buffer**; the shared_null.data ref++ (@0x4f8fe8) is the vendor
    compiler's lowering of the sprintf temporary — the skeleton's real
    QString manages its own refs (the refcount dance NOT reproduced).
- **LATENT-NULL vendor quirk (reproduced literally, NO guard)**: the
  6-arg ctor **ZEROES m_ss136/m_factory140 after init()** (vendor
  @0x517848-0x51784c `sw zero,136/140(s1)`; the skeleton's 6-arg ctor
  lines 216-217 match) — so m_ss136 is **NULL** once built and this
  error() path **would null-deref IF reached**. It is NOT reached in
  the skeleton (eatCloseTag is only called from parse(), still a
  stub). In the vendor it is the malformed-HTML recovery (likely never
  hit on valid input, or m_ss136 is re-established before parse —
  unresolved). Reproduced literally per the vendor-quirk policy.
- **Future**: the 5-arg base ctor (640) + init()'s attribute phase,
  the parse family bodies (parseOpenTag 5168 / parseWord 1632 /
  parseHTMLSpecialChar 1952 / parsePlainText 1336 / parse 16040),
  ~CTextParagraph (944) + the ~CRichText D2 chain, the formatter
  bodies, createRichText's attribute loop + the [eng+72] formatter
  creation, the selection/draw family, the two ~CTextEdit teardowns,
  the mouse/key handlers.

### 38ar. isBreakable FULLY DECODED + implemented — the word-break helper; the QChar byte layout EMPIRICALLY verified (8br; opie-vendor 84f76f6b1)
- **isBreakable @0x4f0e90 (216 B)** — the FREE function
  `isBreakable(QChar const*, bool)` (GLOBAL `_Z11isBreakablePK5QCharb`):
  - **CALLERS**: `CRichText::parsePlainText` (@0x4f835c) +
    `CRichTextFormatter::makeLineLayout` (**TWO** sites @0x4ffd54/
    0x500078) — the line-wrap logic. (The GOT slot -29064(gp) =
    0x645558.)
  - **QChar layout EMPIRICALLY verified** (compile + qemu run): the
    QWS build (qglobal.h:333 `#ifdef QWS → #define _WS_QWS_` → the
    qstring.h:190 `#if defined(_WS_QWS_)` branch) is
    **{rw@0 = HIGH byte, cl@1 = LOW byte}**, sizeof(QChar) = 2 —
    `QChar(0x1234)` → byte0=0x12 byte1=0x34; `QChar('A')` → byte0=0x00
    byte1=0x41; `unicode() = (rw<<8)|cl`. The 8bk "{rw@0,cl@1}, high
    byte first" conclusion RE-CONFIRMED empirically. The vendor reads
    the RAW bytes (`lbu 0` = rw, `lb 1` = cl).
  - **The logic** (fully decoded):
    - `rw = byte 0 (HIGH)`; if `rw != 0` (non-Latin1, U+0100+):
      `rw < 17` → false (sltiu 17); `D = (rw-46)&0xff`; `D >= 205` →
      false (the @0x4f0f10 `bne v1(rw!=0),v0(0)` ALWAYS branches → 0;
      the @0x4f0f18/20 legs are **DEAD**); else (`rw ∈ [46,250]`) if
      `b` → `!c[1].isPunct()` (@0x4f0f40 — isPunct on `a0+2` bytes =
      **c[1], the NEXT QChar**, inverted xori 1 &0xff — the kinsoku
      "don't break before punctuation"), else true (@0x4f0f04 — the
      @0x4f0ef4 `li v0,17` delay slot is dead).
    - `rw == 0` (Latin1/ASCII): `cl = byte 1 (LOW)`; `cl == 0` → false
      (@0x4f0ec0 fallthrough → @0x4f0ecc move v0,zero — the @0x4f0ec4
      `li v0,32` is dead); else `return cl == 10` (**only '\n'** —
      xori 0xa + sltiu 1; the @0x4f0f28 `beq a0(cl),v0(rw=0)` is dead;
      the `lb` sign-extension is immaterial — sltiu is unsigned).
  - **THE QUIRK** (reproduced literally): for Latin1/ASCII (rw == 0)
    **ONLY '\n'** is "breakable" HERE — the space/hyphen word-break
    opportunities are handled by the CALLERS (the line-wrap logic). For
    non-Latin1 (rw != 0, e.g. CJK) a char whose HIGH byte ∈ [46,250]
    is breakable, with `b` suppressing the break before next-char
    punctuation.
  - **FUZZ-VERIFIED**: the skeleton's C++ vs a direct transcription of
    the MIPS control flow — **0 mismatches / 262144** (all 65536 QChar
    values × both next-char punct states × both b values) under
    qemu-mipsel.
  - Non-static (matches the vendor's external linkage); currently
    unused in the skeleton (parsePlainText/makeLineLayout are stubs) —
    lands with them.
- **Future**: the 5-arg base ctor (640) + init()'s attribute phase,
  the parse family bodies (parsePlainText 1336 — uses isBreakable /
  parseWord 1632 / parseHTMLSpecialChar 1952 / parseOpenTag 5168 /
  parse 16040), makeLineLayout (2912) + the formatter bodies,
  ~CTextParagraph (944) + the ~CRichText D2 chain, createRichText's
  attribute loop + the [eng+72] formatter creation, the selection/draw
  family, the two ~CTextEdit teardowns, the mouse/key handlers.

### 38as. CTextParagraph::init() attribute-phase INVESTIGATION — the strings identified, the 8bo 'justify' guess CORRECTED (8bs; opie-vendor bb2b4d6be)
- The init() attribute phase (the 8bo continuation) — investigated;
  the strings IDENTIFIED, the full dispatch still PENDING (tangled +
  dead):
  - **the string base = 0x5d0000** (= s6 = [gp-32736] = [0x644700];
    the SAME base eatCloseTag's format strings use). The six
    attribute/value strings:
    - `'align'` = base+2032 = 0x5d07f0
    - `'center'` = base+2148 = 0x5d0864
    - `'clear'` = base+1788 = 0x5d06fc
    - `'both'` = base+1796 = 0x5d0704
    - `'left'` = base-12504 = **0x5ccf28** (a DIFFERENT, lower string
      pool — read from the binary to confirm)
    - `'right'` = base-12576 = **0x5ccee0**
  - so the 8bo "left/right/justify?" guess was HALF-right:
    **'left'/'right' DO exist, 'justify' does NOT**.
  - 'align' → the inlined QMap find → value.lower() == "center" →
    **[this+116] = 36** (CONFIRMED, 8bo); the not-center leg →
    @0x50a790.
  - the value compares: 'right' @0x50a7a4 (→ **+116 = 2** — the
    @0x50a7b4 `li v0,2` + @0x50a7bc `sw v0,116`, then b @0x50a4b0);
    'left' @0x50a724 (→ **+112 = 1** — the @0x50a738 `li v0,1` +
    @0x50a73c `sw v0,112` — a DIFFERENT field!); 'both' @0x50a828
    (→ the @0x50a83c/0x50a868 `li v0,3`).
  - **the full dispatch is TANGLED** — the branches interleave
    @0x50a71c/0x50a790/0x50a7d0/0x50a7f8/0x50a828 with the
    `li v0,1` beqz-**delay-slot traps** + the **+112-vs-+116 field
    split** — a fragment reading is UNRELIABLE, so the exact
    value→field mapping (+116 ∈ {-1 default, 36 center, 2, 3}; +112 ←
    'left'?) stays PENDING a dedicated full trace. The attribute phase
    is **DEAD** in the normal flow (the +80 map is empty for a fresh
    paragraph → the find fails → the defaults hold).
- Comment-only refinement (the 8bo init() body unchanged — field init
  + m_align116 = -1). No behavior change; gate green.
- **Future**: the init() attribute-phase full trace (the tangled
  +112/+116 dispatch), the 5-arg base ctor (640), the parse family
  bodies (parsePlainText 1336 — uses isBreakable / parseWord 1632 /
  parseHTMLSpecialChar 1952 / parseOpenTag 5168 / parse 16040),
  makeLineLayout (2912) + the formatter bodies, ~CTextParagraph (944)
  + the ~CRichText D2 chain, createRichText's attribute loop + the
  [eng+72] formatter creation, the selection/draw family, the two
  ~CTextEdit teardowns, the mouse/key handlers.

### 38at. ~CTextParagraph D1/D2 INVESTIGATION — D1==D2, the child-list LOOP teardown, the OWNERSHIP map (8bt; opie-vendor 87c600298)
- The ~CTextParagraph dtors (944 B x2 @0x502a94 **D1** / 0x502e44
  **D2**) — investigated (the teardown IDENTIFIED; the full control
  flow PENDING — ambiguous + the skeleton can't reproduce the opaque
  legs):
  - **D1 == D2 — IDENTICAL** (the same instructions from the entry;
    the compiler emitted both for the non-polymorphic class — a vendor
    build artifact). NON-VIRTUAL (8bn re-confirmed: no
    _ZTV14CTextParagraph, the base ctor stores the parent at +0).
  - **The teardown** (D2 @0x502e44):
    1. the **[this+84] CHILD-PARAGRAPH list — a LOOP** (@0x502e70-
       0x502eb4: `s0 = [this+84]; while (s0) { v0 = [s0+92];
       [this+84] = v0; ~CTextParagraph **D1**(s0) — the RECURSIVE child
       dtor (the -30716(gp) slot); bnez s0 → loop }`) — the paragraph
       TREE teardown.
    2. `QMapPrivate<QString,QString>::clear` (@0x502ee4 — the m_attr80
       +80 map) + the node deletes.
    3. `~CTextRichString D1` (@0x502fd8 — the m_rich60 +60).
    4. `~CTextCharFormat D1` (@0x502ff0 — the +8 fmt — **OPAQUE** in
       the skeleton: m_opaque8[52], NOT a typed member).
    5. `QStringData::deleteSelf` (@0x502f48/0x502f90 — the m_context128
       +128 QString) + the operator deletes.
  - the teardown sequence appears **TWICE** in the 944 B (@0x502ec0-
    0x502ff0 + @0x503018-0x503160 legs) — the exact reason (two paths /
    EH pad / the D1-D2 merge) PENDING.
  - **OWNERSHIP (proven by what the dtor does NOT touch)**:
    ~CTextParagraph destroys fmt(+8)/m_rich60(+60)/m_attr80(+80)/
    m_context128(+128) + the [this+84] children; it does **NOT** touch
    the flow(+120)/item(+76) — those are **~CRichText's** (8bp:
    ~CRichText D1 deletes them then tails D2 here) — nor the dict4(+4)
    collection — **setText's teardown** owns it.
  - the skeleton's empty dtor is the **practical max**: the TYPED
    members (m_rich60/m_attr80/m_context128) auto-destroy (== legs
    2/3/5); the fmt(+8) + [this+84] children are OPAQUE (legs 1/4) —
    and no children exist anyway (parse is a stub). No behavior
    change; gate green.
- **Future**: the init() attribute-phase full trace, the 5-arg base
  ctor (640), the parse family bodies (parsePlainText 1336 / parseWord
  1632 / parseHTMLSpecialChar 1952 / parseOpenTag 5168 / parse 16040),
  makeLineLayout (2912) + the formatter bodies, the ~CTextParagraph
  full control-flow trace (the two teardown copies + the child loop),
  createRichText's attribute loop + the [eng+72] formatter creation,
  the selection/draw family, the two ~CTextEdit teardowns, the
  mouse/key handlers.

### 38au. The CRichText parser interface completed — parseHTMLSpecialChar's return PROVEN to be a QChar (NOT QString) + parsePlainText (8bu; opie-vendor 72285ef1c)
- The two remaining CRichText parser methods — declared (decoded
  signatures) + documented stub bodies, completing the parser
  interface (parse/parseOpenTag/parseCloseTag/eatCloseTag/parseWord/
  parseHTMLSpecialChar/parsePlainText):
  - **`QChar parseHTMLSpecialChar(const QString& source, int& pos)`**
    — vendor @0x4f6334 (1952 B). **RETURNS QChar (NOT QString!)** via
    the hidden sret — **PROVEN**: BOTH callers feed the sret buffer
    straight to `QString::operator+=(QChar)` (parseWord @0x4f8ae8
    a1=s2 = the sret @0x4f8ac4 `addiu s2,sp,26`; parsePlainText
    @0x4f85cc a1=s1 = the sret @0x4f85a8) — so the decoded entity is
    ONE QChar (QChar is non-trivial — the user-defined copy ctor → the
    sret/invisible-ref ABI). The entity parser builds an internal
    `QMap<QCString,QChar>` table (QGArray + QMapPrivate::copy + strcmp
    + QCString::toInt for the numeric &#NNN;) — the container tangle
    decode PENDING. Stub returns QChar().
  - **`QString parsePlainText(const QString& source, int& pos,
    QStyleSheetItem::WhiteSpaceMode wsm, bool b)`** — vendor @0x4f82a4
    (1336 B). **RETURNS QString** via the hidden sret — PROVEN: the
    sret is init'd to a NULL QString (@0x4f8308 `sw v1,0(s3)` =
    shared_null.d) then the chars append. The plain-text parser: loops
    to '<' (@0x4f834c), NBSP (160, @0x4f8390), isSpace, the
    WhiteSpaceMode (s5=[sp+96]) + bool (s4=[sp+100]) cases, dispatches
    '&' (38, @0x4f8510) to parseHTMLSpecialChar, uses isBreakable
    (@0x4f8364 — 8br), appends via operator+=(QChar/char), writes
    m_flag124 (@0x4f8598). The WhiteSpaceMode-branch decode PENDING.
    Stub returns QString::null.
- The SIGNATURES are the value (the QChar return is non-obvious — a
  wrong QString guess was the trap).

### 38av. CRichTextFormatter ctor FULLY DECODED + implemented — the formatter fields modeled (sizeof 112) + initParagraph/pastEnd investigated (8bv; opie-vendor 8af59c4e6)
- **The formatter ctor @0x4efd24 (132 B)** — fully decoded +
  implemented (the formatter cluster's foundation; doLayout's
  stack-local + the future [eng+72] creation use it):
  - **[this+0] = [this+80] = &rt** (the TWO CRichText& stores —
    @0x4efd34/0x4efd3c).
  - **the float consts**: $f0 = **0.0** (@0x5CD3B0), $f1 = **1.875**
    (@0x5CD3B4) — read from the rodata base 0x5d0000 (= the
    [gp-32736] slot = s6) - 11344/-11340. → [this+96] = [this+104] =
    0.0, [this+100] = [this+108] = 1.875.
  - **[this+12] = -1** (@0x4efd44 li v0,-1 + @0x4efd50).
  - zeroes +8, +16..+72, +84, +88 (@0x4efd54-0x4efd98).
  - **the +4/+76/+92 gaps**: the vendor's ctor leaves them
    UNINITIALIZED (a latent bug masked by the allocator) — the skeleton
    ZEROES them via the pad arrays (the documented defensive
    deviation).
  - The fields are modeled by offset (the semantics MOSTLY OPAQUE —
    the layout engine decodes pending): m_rt0(+0)/m_pad4/m_x12/
    m_op16/m_rt80(+80)/m_pad84/m_f96..m_f108. **offsetof-verified:
    sizeof=112** (rt0=0 x12=12 op16=16 rt80=80 f96=96 f100=100 f104=
    104 f108=108) — doLayout's 160-B stack frame (@0x5005a4 `addiu
    sp,sp,-160`) fits it.
- **initParagraph @0x4fb218 (76 B)** (investigated, stub kept):
  propagates [par+96] DOWN the [par+84] child chain (each node's +96 =
  the previous; [par+100]=0) then TAILS `gotoParagraph(p, par)`
  (@0x4fb254 — the -19728(gp) slot) — the +84/+96 fields are opaque +
  gotoParagraph pending.
- **pastEnd @0x4efdd4 (28 B)** (investigated): returns
  ([[this+0]+68]-1 < [this+16]) — the semantics unclear.
- **Future**: the formatter bodies (makeLineLayout 2912 / gotoNextItem
  988 / drawLabel 2332 / rightOneItem 336 / lazyRightOneItem 220 /
  gotoParagraph / update 256 / the +96/+84 field semantics), the
  parse family bodies, the CTextEdit selection/draw cluster, the two
  ~CTextEdit teardowns.

### 38aw. CTextRichString ctor CORRECTED (the collection is at +12, NOT +0 — 8bn was WRONG) + the length field + the three formatter predicates (8bw; opie-vendor d46e7af34)
- **CTextRichString::CTextRichString(CTextFormatCollection*) @0x4efc64
  (20 B) — FULLY DECODED, CORRECTS 8bn**: the 8bn "trivial coll store
  @+0" model was **WRONG**. The real ctor:
  - `sw a1,12(a0)` @0x4efc64 — stores the collection at **+12** (NOT
    +0);
  - `sw zero,4/0/8(a0)` @0x4efc68-74 — zeroes +0/+4/+8.
  - The caller (the CTextParagraph 4-arg ctor @0x50a978) passes
    a1 = [this+4] = the m_dict4 collection. The symbol is confirmed
    `_ZN15CTextRichStringC1EP21CTextFormatCollection`.
  - The skeleton's CTextRichString is now {m_x0@0, m_x4@4, m_len8@8,
    m_coll@12} with the ctor zeroing +0/+4/+8 + storing coll@+12.
    sizeof stays 16 (the CTextParagraph layout is preserved).
- **the LENGTH field @+8**: CTextRichString::setLength @0x4f7674 does
  `sw a1,8(a0)` @0x4f76c4 (the length arg → +8) + reads +4
  (`lw v0,4(a0)` + `slt v0,v0,len` @0x4f76b0-6b8 — the current
  capacity/length? pending).
- **the three formatter predicates** (all const `_ZNK` — FULLY DECODED
  + implemented):
  - **pastEndOfLine @0x4efdf0 (16 B)**: `return [this+12] < [this+16]`
    (m_x12 vs the m_x16 end-of-line threshold).
  - **atEnd @0x4efdb8 (28 B)**: `return [rt+68]-2 < [this+16]` =
    `(m_rt0->m_rich60.m_len8 - 2 < m_x16)` — **[rt+68] = the
    rich-string LENGTH** (rt = m_rt0 = CRichText; m_rich60 spans
    CRichText +60..75, so +68 = m_rich60+8 = m_len8; public).
  - **pastEnd @0x4efdd4 (28 B)**: `return [rt+68]-1 < [this+16]`.
  - The formatter's +16 field is named **m_x16** (gotoLineStart sets it
    from +8; the predicates compare against it).
- **CTextRichString::clear @0x4f7bb0 (296 B)** (investigated): iterates
  the element array — per element `CTextFormatCollection::
  unregisterFormat([s1+12])` + QStringData::deleteSelf + `operator
  delete[]` (_ZdaPv) — then zeroes +0/+4/+8. So CTextRichString holds
  an ARRAY of formatted elements (not a plain string) — the full
  structure (+0 array ptr? +4 count?) pending the setLength/insert
  decode.
- **The key correction**: the 8bn model had the collection at the wrong
  offset (+0 vs +12). Latent in the skeleton (the CTextRichString
  methods are stubs — the gate can't catch it), but it matters for the
  formatter/rich-string rounds.
- **Future**: the CTextRichString element-array structure (clear/
  setLength/insert/operator=), the formatter field model via
  makeLineLayout (2912), the parse family bodies, the CTextEdit
  selection/draw cluster, the two ~CTextEdit teardowns.

### 38ax. The CTextRichString element-array structure CONFIRMED — setLength's grow (+0 array / +4 capacity / +8 length / +12 coll) (8bx; opie-vendor ca2ad2de0)
- **CTextRichString::setLength(int) @0x4f7674 (896 B)** — investigated
  (STUB; the structure confirmed):
  - **the field model CONFIRMED**: **+0 = m_array0** (the element-array
    allocation pointer — zeroed by the ctor @0x4efc6c; setLength's GROW
    stores it @0x4f78c4/0x4f7928); **+4 = m_cap4** (the CAPACITY /
    element count — `lw v0,4(a0)` + `slt v0,v0,len` @0x4f76b0-6b8, grow
    when capacity < length); +8 = m_len8 (length); +12 = m_coll.
  - **the grow logic**: if (m_cap4 >= length) { m_len8 = length; return }.
    Else GROW: newCap = length*2 (`sll s3,v0,0x1` @0x4f7700 + `sw s3,4(s5)`
    @0x4f7718); alloc = `new(newCap*16 + 4)` (@0x4f7714 `sll a0,s3,0x4` =
    **16 B/element** + the 4-B header); **[alloc+0] = the 4-BYTE capacity
    header** (`sw s3,-4(v1)` @0x4f7734) + the 16-BYTE ELEMENTS at +4;
    copy the old elements; the old alloc → operator delete[] (_ZdaPv);
    m_array0 = alloc; m_cap4 = newCap; m_len8 = length.
  - So CTextRichString = a dynamically-resized ARRAY of 16-byte elements.
    The skeleton fields renamed (m_x0 → m_array0, m_x4 → m_cap4); sizeof
    stays 16.

### 38ay. The CTextRichString ELEMENT decoded (16 B = {refcount@+4, format@+8, text@+12}) — an array of formatted text-runs (8by; opie-vendor ed46bee5e)
- **CTextRichString::insert(int position, QString const& text,
  CTextCharFormat const& format) @0x4fa928 (436 B)** — investigated
  (STUB; the structure decoded):
  - **the ELEMENT (16 B each)**: +4 = the REFCOUNT/flags (`|= 0x3fffffff`
    @0x4fa9dc; the shift path uses 0x3fffffff/0xbfffffff/0xc000/0x40000000
    masks — a shared/detached refcount); **+8 = the FORMAT** — a
    CTextCharFormat* = the result of **CTextFormatCollection::
    registerFormat(format)** (`sw s7,8(s0)` @0x4fa9e8); **+12 = the TEXT**
    — a QStringData* (the OLD → deleteSelf @0x4fa9c0 on replace); +0 =
    pending (copied by the shift).
  - **insert(position, text, format)**: coll->registerFormat(format) →
    the handle; if (position >= m_len8) setLength(position+1) else
    setLength(m_len8+1) + SHIFT the elements [position..len) up by one
    (the 16-B copy + refcount mask dance @0x4faa2c+); element[position]:
    deleteSelf(old text), +4 |= 0x3fffffff, +8 = the handle.
  - **clear @0x4f7bb0** (corrects 8bx): per element unregisterFormat
    (coll, format@+8) + QStringData::deleteSelf(text@+12) + delete[] the
    array, then zero +0/+4/+8.
  - registerFormat = CTextFormatCollection::registerFormat(CTextCharFormat
    const&) @0x4fa6f8; setLength = CTextRichString::setLength (8bx).
  - So CTextRichString = an ARRAY of formatted text-runs {text, format},
    NOT a plain string.

### 38az. CTextFormatCollection::registerFormat investigated — the QDict format INTERN + the CTextCharFormat structure hints (8bz; opie-vendor 4da7b6ab9)
- **registerFormat(CTextCharFormat const&) @0x4fa6f8 (560 B, 126 inst)**
  — investigated (STUB): the format INTERN —
  - `[format+40]` = a COLLECTION BACK-POINTER; if == this → the
    already-registered early path (@0x4fa728 beq → 0x4fa854);
  - compares the format's QString KEY @+20 vs an existing entry's key
    (`[collection+28]+20`, operator==(QString,QString) @0x4fa740) +
    QGDict::look_string(key, ...) (@0x4fa7c8/0x4fa8bc);
  - if absent: new + the CTextCharFormat COPY ctor (@0x4fa790/0x4fa8a4) +
    the QDict insert; returns the format handle (the CTextCharFormat* at
    the rich-string element+8 — 8by).
- **CTextCharFormat structure hints**: a QString key @+20 + the
  collection back-pointer @+40 → it is **≥ 44 B** (the +20/+40 reads are
  in-bounds) — consistent with FILLING the CTextParagraph m_opaque8
  [+8..+59, 52 B] fmt member (**the 8bn "16 B" note was off** — the real
  size decode pending the ctor @0x4f9f38 / copy @0x4fa4f0). unregisterFormat
  @0x4f182c (320 B) pending.
- **The cluster scope confirmed**: every rich-text method is substantial
  (CTextParagraph: lastChild 84 / nextInDocument 96 / prevInDocument 128 /
  labelMargin 508 / totalLabelMargin 528 / alignment 636 / numberOfSubParagraph
  756 / totalMargin 940 / bottomMargin 1100 / topMargin 1100 / listStyle 1852;
  CTextRichString: operator= 744 / insert 436 / clear 296 / setLength 896;
  CRichTextFormatter: gotoParagraph 1632 / makeLineLayout 2912 / drawLine
  6548 / drawLabel 2332 / …). gotoParagraph (345 inst) calls ~15 undecoded
  methods (CTextRichString::insert, CTextFlow::adjustFlow, the paragraph
  margin methods, adjustHorizontalMargins, updateCharFormat) — a large
  interdependent web.
- **Future**: the CTextCharFormat structure (ctor @0x4f9f38 / copy
  @0x4fa4f0), the CTextParagraph margin/navigation methods, CTextFlow::
  adjustFlow, the formatter bodies (gotoParagraph/makeLineLayout), the
  parse family bodies, the CTextEdit selection/draw cluster.

### 38ba. The CTextParagraph document-order navigation declared + the CTextCharFormat structure decoded (8ca opie-vendor 131ff327c; 8cb 9cb993b05)
- **8ca — the three navigation methods** (declared, signatures certain
  from the mangling; all const; documented stubs — the control flow
  decoded, the +84/+88/+92 tree-link semantics pending; unused — parse
  is a stub):
  - **lastChild() const @0x4efbf0 (84 B)**: a0 = [this+84]; if (a0==0)
    return this; while ([a0+92]!=0) a0 = [a0+92]; then TAIL-recursion
    lastChild(a0) (@0x4efc2c, the -29036(gp) slot = lastChild itself).
  - **nextInDocument() const @0x4ef9bc (96 B)**: v0 = [this+92]; if
    (v0!=0) { while ([v0+84]!=0) v0 = [v0+84]; return v0; } (the
    @0x4ef9e4 descent); else if ([this+0] parent) TAIL nextInDocument
    (parent) (@0x4efa0c, -28228(gp)); else return 0.
  - **prevInDocument() const @0x4efa1c (128 B)**: v0 = [this+88]; if
    (v0==0) → the parent path; else v1 = [v0+84]; if (v1==0) return v0;
    the @0x4efa48-64 loop descends the +92/+84 chains; the parent path
    (@0x4efa74): if ([this+0]) TAIL prevInDocument(parent) (-23264(gp));
    else return v0.
  - The tree links: **+0 = the parent** (the fallbacks), **+84/+88/+92 =
    the child/sibling links** (the ~CTextParagraph teardown — 8bt — uses
    +84). numberOfSubParagraph @0x50b5f0 (756) turned out to be
    list-NUMBERING logic ('start' attr → toInt, QString::operator<), not
    a clean tree walker — the exact firstChild/prev/next naming pending
    the paragraph-tree round.
- **8cb — the CTextCharFormat structure** (decoded from the copy ctor
  @0x4fa4f0, 520 B; the copy ctor stays a stub): copies a **font**
  (QFont ctor @0x4fa520) + a **color** (QColor ctor @0x4fa554) + **three
  QStrings** (ctor ×3 @0x4fa56c/594/5ac — the key @+20 among them) + the
  plain fields **+24/+28/+44/+48** + **zeroes +40** (`sw zero,40(s0)` —
  the collection back-pointer: a fresh copy is unregistered →
  corroborates registerFormat's [format+40]==this early path, 8bz). So
  CTextCharFormat is **>= 52 B**, filling the m_opaque8 [+8..+59] fmt
  member (the 8bn "16 B" note confirmed off). The font+color ctor
  @0x4f9f38 calls **createKey() @0x4fa050** (builds the key) then
  makeSharedNull ×3 — the three QString members start shared-null.
- **Future**: the +84/+88/+92 tree-link semantics, the createKey
  @0x4fa050 decode, the CTextCharFormat field offsets via @0x4f9f38,
  the CTextParagraph margin methods, CTextRichString bodies (operator=
  744 / clear 296 / setLength 896 / insert 436), CTextFlow::adjustFlow,
  the formatter bodies (gotoParagraph 1632 / makeLineLayout 2912), the
  parse family, the CTextEdit selection/draw cluster.

### 38bb. CTextRichString::clear IMPLEMENTED — the two-phase release + the shared_null access mechanism + the m_array0 = alloc+4 correction (8cc; opie-vendor cdcb2783f)
- **clear() @0x4f7bb0 (296 B) — IMPLEMENTED** (the first cluster method
  with real code beyond the 8bw predicates):
  - **phase 1** (@0x4f7bd0-4f7c10): for i in [0, m_len8):
    m_coll->unregisterFormat(*element[i].m_format8) — the vendor passes
    [elem+8] VERBATIM (**no null check**) + reloads m_len8 each
    iteration (@0x4f7c04); skipped when m_len8 <= 0 (`blez` @0x4f7bd8).
  - **phase 2** (@0x4f7c18-4f7c94): ONLY if m_array0 != 0 (`beqz`
    @0x4f7c20) — the WHOLE CAPACITY (cap = the 4-B header
    **[m_array0-4]**, `lw v0,-4(a1)` @0x4f7c28), **BACKWARDS**: the
    inlined ~QString release (qstring.h:651-658) of each text —
    `d->deref()`; if the data == **QString::shared_null** →
    shared_null = 0 (@0x4f7c68-70 + 0x4f7cd0-7cd4);
    QStringData::deleteSelf. Elements [m_len8, cap) get their texts
    released but their FORMATS are NOT unregistered (the truncated-slot
    invariant — setLength's shrink owns that side).
  - **phase 3** (@0x4f7c9c-4f7cb8): `operator delete[](m_array0 - 4)` —
    the alloc WITH the capacity header; then m_cap4/m_array0/m_len8 = 0
    (m_coll +12 KEPT — not owned).
- **the m_array0 correction**: the grow stores **v1 = alloc+4**
  (`addiu v1,v0,4` @0x4f7724; `sw s3,-4(v1)` = the header @alloc+0
  @0x4f7734; `sw v0,0(s5)` @0x4f7928 stores v1) → **m_array0 =
  alloc+4** (the 8bx "m_array0 = alloc" shorthand corrected: the header
  is at m_array0-4, the elements at m_array0 + i*16).
- **the setLength SHRINK path decoded** (@0x4f78ac-0x4f7930): the same
  inlined-~QString release walk (backwards over the truncated elements'
  texts, the shared_null check @0x4f78c8/0x4f792c-7930, deleteSelf,
  delete[](s0-4)) + `sw v1,8(s5)` (the new length) + the m_array0 store
  — the shrink does NOT unregister formats (the phase-1 invariant).
- **~CTextRichString @0x4f7fc0 (28 B) — FULLY DECODED**: a TAIL CALL to
  clear() (@0x4f7fcc, the -22136(gp) slot = _ZN15CTextRichString5clearEv);
  the skeleton dtor = {clear();}.
- **the shared_null access mechanism** (new skeleton tooling):
  QString::shared_null is PRIVATE (qstring.h:553) but libqte EXPORTS it
  (dynsym **_ZN7QString11shared_nullE @0x5432d0 OBJECT**; the VLE GOT
  slot 0x6467D4 holds &it — §36 runtime probe). The skeleton reaches the
  same storage via **`extern QStringData* nk2_qte_shared_null
  __asm__("_ZN7QString11shared_nullE")`** (the nk2_qdVtable trick;
  crichtext.h has no Q_OBJECT → no moc risk). nm-verified:
  `U _ZN7QString11shared_nullE` + `U _ZN11QStringData10deleteSelfEv`
  resolve against the vendor libqte. QStringData itself is PUBLIC in
  qstring.h:337-353 (: QShared — `uint count@+0`, ref()/deref();
  deleteSelf @346) — no internal-class hack needed for the data itself.
- **the element struct named**: CTextRichStringElement {m_x0@+0,
  m_ref4@+4, m_format8@+8, m_text12@+12} (the 16-B layout, 8by).
- **unregisterFormat(const CTextCharFormat&) DECLARED** on
  CTextFormatCollection (vendor @0x4f182c, 320 B — the body stays a
  STUB; the QDict removal pending — the mirror of registerFormat 8bz).
- **Future**: the CTextRichString bodies (operator= 744 / setLength 896
  grow+shrink / insert 436 — the insert now needs only the registerFormat
  body + the element-shift loop), unregisterFormat @0x4f182c, the
  CTextCharFormat field offsets (ctor @0x4f9f38 / createKey @0x4fa050),
  the tree links, CTextFlow::adjustFlow, the formatter bodies, the parse
  family, the CTextEdit selection/draw cluster.

### 38bc. CTextRichString::setLength IMPLEMENTED — the grow phases + the uninitialized-last-element quirk + the dead-store flags merge + the makeSharedNull fallback via public API (8cd; opie-vendor 6209bc4d3)
- **setLength(int) @0x4f7674 (896 B) — IMPLEMENTED** (the second
  cluster method with real code; after clear 8cc):
  - **EARLY EXIT** (m_cap4 >= length): m_len8 = length; return
    (@0x4f76b0-6f4 — the arg saved at 76(sp) in the blez delay slot
    @0x4f76c0, reloaded @0x4f76f8).
  - **GROW**: newCap = max(length*2, **40**) (`slti v0,s3,40` →
    `li s3,40` @0x4f7704-708/0x4f7934-7938); m_cap4 = newCap @0x4f7718
    — **BEFORE the alloc** (an exception would leave the object
    inconsistent — reproduced); alloc = `operator new[]`(_Znaj @0x4f7710,
    newCap*16+4); header [alloc+0] = newCap @0x4f7734; elements at
    alloc+4 (m_array0 = alloc+4).
  - **INIT loop** — **newCap-1 iterations** (s1 = newCap-2 down to -1,
    terminator -2 via the delay-slot `li s4,-2` @0x4f7764): the **LAST
    element (newCap-1) is left UNINITIALIZED** — benign quirk (the
    vendor never reads/writes it: the copy loop covers i < oldLen <=
    newCap-1; clear/shrink walk the header capacity). Per element:
    flags = (garbage|0x3fffffff)&0xbfffffff (@0x4f7788-798 — the fresh
    alloc is NOT zeroed; the result is 0x3fffffff/0xbfffffff per the
    garbage's bit 31); +8 = 0 (the delay slot @0x4f77a0); +12 =
    shared_null with ref++ (the vendor **reloads shared_null every
    iteration** @0x4f778c).
  - **the makeSharedNull fallback** (shared_null == 0 @0x4f778c →
    @0x4f77a4-7b0): reached via a **default-constructed QString**
    (qstring.h:645 — the ctor: `d(shared_null ? shared_null :
    makeSharedNull())` + `d->ref()`; qstring.cpp:12164 —
    `makeSharedNull() = { shared_null = new QStringData; }` count=1;
    the temp: ctor ref → 2, ~QString deref → 1; then the explicit ref()
    → **2** — EXACTLY the vendor's fallback net). The skeleton's
    `nk2_qte_shared_null` extern (8cc) does the storage.
  - **COPY loop** (i < the OLD m_len8, read @0x4f77dc BEFORE the
    update; the vendor restarts s0 at alloc+4 — 24(sp) @0x4f77f0): +0
    copied (@0x4f7810-818); +4 = the **TWO-STAGE flags merge** — the
    first store (@0x4f7834: (new&0xc0000000)|(old<<2>>2 & 0x3fffffff))
    is **DEAD** (overwritten @0x4f784c; final = (old & 0x40000000) |
    (old & 0x3fffffff)) — reproduced literally (both stores); +8 = the
    old format **VERBATIM** (no registerFormat refcount — the collection
    owns the formats); +12 via **QString::operator=**
    (_ZN7QStringaSERKS_ slot 0x645f44 → stub @0x4f7854 — replaces the
    init's shared_null, releasing it).
  - **OLD-array release** (if m_array0 != 0): the whole OLD capacity
    backwards — the inlined-~QString text release (the clear() phase-2
    idiom @0x4f78ac-4f78fc) + `operator delete[](old m_array0 - 4)`
    (@0x4f7904-7910). The release lives in the GROW path only — the
    early exit just sets m_len8 (the truncation release is insert()'s
    shift side, 8by).
  - **end**: m_len8 = length (@0x4f7920 — the 76(sp) reload); m_array0
    = the new alloc+4 (@0x4f7928).
- **the m_array0 comment correction**: the 8bx note's "0x4f78c4" was the
  shrink walk's **REFCOUNT** store (`sw v0,0(a0)` — the release idiom),
  not the m_array0 store — the real one is @0x4f7928 `sw v0,0(s5)`
  (v0 = alloc+4 via `addiu v1,v0,4` @0x4f7724 + the 24(sp) save
  @0x4f7730).
- **Future**: the CTextRichString bodies (operator= 744 / insert 436 —
  the insert now needs only the registerFormat body + the element-shift
  loop), unregisterFormat @0x4f182c, the CTextCharFormat field offsets
  (ctor @0x4f9f38 / createKey @0x4fa050), the tree links,
  CTextFlow::adjustFlow, the formatter bodies, the parse family, the
  CTextEdit selection/draw cluster.

### 38bd. CTextRichString::operator= IMPLEMENTED — the m_coll copy + the EXACT-capacity alloc + the per-element format refcount++ + the UNREACHABLE src-release walk (the vendor leak) (8ce; opie-vendor 6ae8b25be)
- **operator=(CTextRichString const&) @0x4f7cd8 (744 B,
  _ZN15CTextRichStringaSERKS_) — IMPLEMENTED** (the third cluster method
  with real code; the CTextRichString set is now clear/setLength/
  operator= — only insert remains, pending registerFormat):
  - **clear() FIRST** (@0x4f7d14 — the arg saved at 76(sp) @0x4f7d18) +
    **m_coll = src.m_coll** (@0x4f7d2c-7d34 — the collection ptr is
    **COPIED** — shared, not owned; the old collection is never
    released) + m_len8 = src.m_len8 (@0x4f7d38); m_array0/m_cap4
    re-zeroed (@0x4f7d3c-7d44 — redundant after clear, reproduced).
    src.m_len8 == 0 → return this (@0x4f7d40).
  - **GROW**: alloc = operator new[](src.m_len8*16 + 4)
    (@0x4f7d7c-7d88) — **EXACTLY src.m_len8 elements — NO *2, NO
    min-40** (the setLength grow's max(length*2, 40) does NOT apply);
    header [alloc+0] = src.m_len8 (@0x4f7d98).
  - **INIT loop — IDENTICAL to setLength's** (newCap-1 iterations — the
    LAST element uninitialized; the flags mask; +8 = 0; +12 =
    shared_null ref++; the makeSharedNull fallback @0x4f7e08-4f7e3c —
    the vendor calls makeSharedNull DIRECTLY; the skeleton uses the
    default-QString trick).
  - **COPY loop** (i < m_len8, reloaded @0x4f7efc): +0 copied
    (@0x4f7e80-7e88); +4 = the TWO-STAGE flags merge — the first store
    (@0x4f7ea8) DEAD (the second @0x4f7eb0-7ebc: **final = (new &
    0x80000000) | (old & 0x7fffffff)** — the setLength grow's final =
    old & 0x7fffffff with NO new-bit-31 term: a **PROVEN divergence**);
    +8 = the old format VERBATIM (@0x4f7ec0-7ec8); +12 via
    **QString::operator=** (@0x4f7ec4 — a1 = the SOURCE **SLOT address**,
    a1+12 @0x4f7ecc).
  - **the per-element format [fmt+4] REFCOUNT++** (@0x4f7ee4-7ef8 —
    raw word, ((int*)fmt)[1]++; **the setLength grow copy has NO such
    increment — a PROVEN divergence between the two copy paths**:
    operator= takes a format ref per element; setLength's grow does
    not — while clear() unregisters per element. The format
    ownership model stays pending registerFormat/unregisterFormat).
  - **the SRC-array release walk (@0x4f7f18-0x4f7f94) is UNREACHABLE
    DEAD CODE** — no branch targets it (the copy loop exits via `b`
    @0x4f7f10 → the epilogue @0x4f7d4c; the init exit → 0x4f7e40; the
    target list verified exhaustively — the walk's `subu v0,s3,s2`
    would compute a nonsense bound with the flags-mask registers
    anyway). The src array's texts are NEVER released — a **vendor
    LEAK, reproduced literally** (no release in the skeleton).
  - return this (@0x4f7f0c move v0,s4 → @0x4f7d48).
- **Future**: insert (436 — the last CTextRichString body; needs the
  registerFormat body + the element-shift loop), registerFormat @0x4fa6f8
  (560) / unregisterFormat @0x4f182c (320 — the QDict internals), the
  CTextCharFormat field offsets (ctor @0x4f9f38 / createKey @0x4fa050),
  the tree links, CTextFlow::adjustFlow, the formatter bodies, the
  parse family, the CTextEdit selection/draw cluster.

### 38be. unregisterFormat control flow DECODED + the CTextCharFormat layout NOW MAPPED — POLYMORPHIC (vptr@+0, the virtual deleting dtor) (8cf; opie-vendor b594e15e2)
- **unregisterFormat @0x4f182c (320 B) — investigated** (STUB; the
  control flow in the skeleton's declaration comment):
  - **the GATE** (@0x4f1850-60): v1 = [format+32] (the SECOND QString
    member — 8cf); v0 = [[format+32]+12] (the QStringData field @+12 —
    `len` per qstring.h:337-353); **if (v0 != 0) → PATH A else PATH B**.
    The gate's MEANING pending (why a non-empty +32-string takes the
    dict-free path?).
  - **PATH A** (@0x4f1864-0x4f18ac — format NOT dict-managed): ref =
    [format+4] (the REFCOUNT — 8cf); [format+4] = ref-1; if (ref-1 != 0)
    return; else if (format == [this+28]) **[this+28] = 0**
    (@0x4f195c-60 — the "current format" cache); TAIL
    format->vtable[1]() = **D0 — the DELETING dtor** (@0x4f9708 —
    [format+0] = the vptr; vtable slot 1).
  - **PATH B** (@0x4f18b0-0x4f1938 — the dict path): if ([format+40] ==
    this) entry = format (@0x4f1954-58 — registered in THIS collection);
    else entry = QGDict::look_string(key@+20, 0, 0) (@0x4f18bc-0x4f18cc);
    if (!entry) return; ref = [entry+4]; [entry+4] = ref-1; if (ref-1 !=
    0) return; else if (entry == [this+28]) [this+28] = 0
    (@0x4f1964-68); QGDict::remove_string(key@+20, 0) (@0x4f1900-0x4f1910);
    TAIL entry->vtable[1]() = D0 (@0x4f1914-0x4f1938).
  - **[this+28]** = the collection's "current format" cache (zeroed
    before the D0 in BOTH paths) — the same +28 registerFormat's
    key-compare reads ([collection+28]+20, 8bz) — the QDict/QGDict
    layout at +28 pending.
  - IMPLEMENTATION BLOCKED on: the [format+32] gate meaning, the QDict
    +28 layout, the skeleton's opaque CTextFormatCollection (no QDict
    internals yet).
- **the CTextCharFormat layout NOW MAPPED** (from the ctor @0x4f9f38
  prologue + middle):
  - **vptr@+0** = _ZTV15CTextCharFormat+8 = 0x63cc00 — **POLYMORPHIC**
    (the vtable = {D1 @0x4f99d0 (692 B, complete), D0 @0x4f9708 (712 B,
    deleting)} — the 8cb "~@0x4f9708" note was **D0**, the DELETING
    dtor; vptr store @0x4f9f84 `sw v0,0(a0)`, v0 = vtable+8
    @0x4f9f68-74).
  - **refcount@+4** (init 1 — `sw v1,4(a0)` `li v1,1` @0x4f9f70/0x4f9f80);
    **QFont@+8** (the ctor a0 = obj+8 — `addiu s4,a0,8` @0x4f9f78 +
    @0x4f9f88-90); **QColor@+12** (the ctor a0 = obj+12 — the delay
    slot `addiu a0,s1,12` @0x4f9fac + the call @0x4f9fa0-08).
  - the THREE QStrings (all init to shared_null with ref++): **key@+20**
    (@0x4f9fc0-7e0 — `sw a0,20(s1)`), **+32** (@0x4fa00c-01c — `sw
    v1,32(s1)`), **+36** (@0x4fa028-034 — `sw a0,36(s1)`); the
    makeSharedNull ×3 @0x4fa088/0a4/0c0 = the null-fallback detours
    (jump back to 0x4f9fd0/0x4fa028/0x4fa00c).
  - `[obj+24] = 3` (@0x4f9fe4 — `li v1,3`); **pointSize@+28** (QFont::
    pointSize() @0x4f9fe8-ff4 → `sw v0,28(s1)` @0x4fa008); `[obj+40] =
    0` (@0x4fa03c — the back-ptr, UNREGISTERED); `[obj+48] |= 1`
    (@0x4fa040-044 — a FLAG); `[obj+44] = 0` (@0x4fa048); then
    **createKey()** (@0x4fa050 — a0 = obj, a1 = obj+36 — `addiu
    s0,s1,36` @0x4fa05c).
  - This MAPS the 8cb copy-ctor fields (+24/+28/+44/+48 = the field/
    pointSize/+/flags; the 3 QStrings = +20/+32/+36) and confirms ≥ 52 B.
- **Future**: the [format+32] gate meaning, the QDict/QGDict +28 layout,
  createKey @0x4fa050, insert (436 — needs registerFormat), the tree
  links, CTextFlow::adjustFlow, the formatter bodies, the parse family,
  the CTextEdit selection/draw cluster.

### 38bf. createKey DECODED — the key format "pointSize_weight_underlineitalic[+32]_[+36]_color_family_[+44]" (the +32/+36/+44 fields are PART OF THE KEY) (8cg; opie-vendor d556e6977)
- **CTextCharFormat::createKey() @0x4f938c (892 B, 186 inst) —
  investigated** (STUB — the skeleton's CTextCharFormat is opaque; the
  **key format DECODED**):
  - opens an IN-PLACE **QTextStream over the key member @+20**
    (`addiu a1,s3,20` @0x4f93d4; the QTextStream ctor @0x4f93c4 with
    filemode = **2** — the write direction; the stream object at sp+28
    with the **_ZTV12QTextOStream+8** vptr @0x4f93e4-0x4f93ec;
    setEncoding(RawUnicode) — qtextstream.cpp:500-512).
  - serializes: **font.pointSize()** (QFont @+8) << '_' <<
    **font.weight()** << '_' << **font.underline()** << **font.italic()**
    (NO '_' between underline and italic) << **[this+32]** (the 2nd
    QString @0x4f94e4-4f0) << '_' << **[this+36]** (the 3rd QString
    @0x4f9514-520) << '_' << **color** << **font.family()** << '_' <<
    **[this+44]** (as unsigned long @0x4f95c0-5cc); then ~QTextStream
    (D2 @0x4f9620).
  - **the color part**: if (color.rgbVal@+4 >= 0) << color.pix@+0
    (uint) ELSE **QColor::alloc()** first (@0x4f9664-66c — the colormap
    allocation) then << the pixel (the QColor @+12 — {pix@0, rgbVal@4},
    qcolor.h:146-147).
  - the family() QString temp @sp+24 (released inline @0x4f95d0-4f9618
    — the inlined ~QString idiom).
- **the key format**: `"pointSize_weight_underlineitalic[+32]_[+36]_
  color_family_[+44]"`. **The +32/+36 QStrings + the +44 word are PART
  OF THE KEY** — format-identity fields. This REFRAMES the
  unregisterFormat [[format+32]+12] gate (8cf): +32 is a key component,
  not an incidental member (the gate's exact meaning still pending).
- **Future**: the [format+32] gate meaning, the QDict/QGDict +28 layout,
  insert (436 — needs registerFormat), the tree links,
  CTextFlow::adjustFlow, the formatter bodies, the parse family, the
  CTextEdit selection/draw cluster.

### 38bg. CTextRichString::insert IMPLEMENTED — the CTextRichString method set is COMPLETE (ctor/dtor/clear/setLength/operator=/insert) (8ch; opie-vendor cc68cedfe)
- **insert(int position, QString const& text, CTextCharFormat const&
  format) @0x4fa928 (436 B) — IMPLEMENTED** (the last CTextRichString
  body):
  - **registerFormat FIRST** (@0x4fa968-78 — a0 = m_coll, a1 = the
    format arg a3; the handle → s7) — BEFORE the setLength.
  - **if (position >= m_len8)**: setLength(position+1) (@0x4fa988 `slt`
    + the delay-slot m_len8+1 for the other path; @0x4fa998-0x4fa9a4).
  - **else**: setLength(m_len8+1) (@0x4faa1c-28) + the **SHIFT loop**
    (@0x4faa2c-0x4faad4): elements [position..len-2] move UP to
    [position+1..len-1] — dst starts at m_array0 + (len-1)*16, src =
    dst-16; the +0 copy (@0x4faa68-70); the TWO-STAGE flags merge (the
    first store @0x4faa90 DEAD — final = (dst & 0x80000000) | (src &
    0x7fffffff)); the +8 format **VERBATIM (NO refcount++ — @0x4faaa8-
    7ab0 — unlike operator='s copy @0x4f7ee4!)**; the +12 text via
    QString::operator= (a1 = src+12 = dst-4). The loop guard
    `position < s1` pre-checked @0x4faa38 (skip when position >= len-1)
    + re-checked after s1-- @0x4faac4.
  - **element[position] setup** (@0x4fa9ac-0x4fa9e8 — both paths merge
    here): +12 text = text (operator= — releases the old); **+4 |=
    0x3fffffff (OR ONLY, no mask** — vs setLength's init
    (|0x3fffffff)&0xbfffffff); +8 = handle. +0 (m_x0) UNTOUCHED. void.
- **registerFormat DECLARED + STUBBED** on CTextFormatCollection (the
  stub returns &format — an APPROXIMATION of the "already registered"
  early path ([format+40] == this → return format, 8bz @0x4fa728); the
  QDict intern stays blocked on the opaque collection + the
  CTextCharFormat opacity).
- **MILESTONE**: the CTextRichString method set is COMPLETE — ctor
  (8bw) / dtor (8cc) / clear (8cc) / setLength (8cd) / operator= (8ce)
  / insert (8ch) — all IMPLEMENTED or fully documented. The element
  array {m_x0, m_ref4 flags, m_format8, m_text12} + the capacity-header
  alloc model are now exercised by real code.
- **Future**: the [format+32] gate meaning, the QDict/QGDict +28 layout
  (registerFormat/unregisterFormat bodies), CTextFlow::adjustFlow, the
  formatter bodies (gotoParagraph/makeLineLayout), the parse family,
  the CTextEdit selection/draw cluster.

### 38bh. the tree links RESOLVED — +0 = parent, +84 = firstChild, +88 = prevSibling, +92 = nextSibling (the first-child/next-sibling paragraph tree) (8ci; opie-vendor 6d7764404)
- **the model**: the paragraph tree = a FIRST-CHILD / NEXT-SIBLING
  representation with a parent back-pointer: **+0 = parent, +84 =
  firstChild, +88 = prevSibling, +92 = nextSibling**.
- **the proof (readers)**:
  - **nextInDocument @0x4ef9bc = the inorder SUCCESSOR**: v0 = [this+92]
    (nextSibling); if present → walk [v0+84] (firstChild) to the
    leftmost descendant (@0x4ef9e4); else climb the [this+0] parent
    (the tail recursion @0x4efa0c).
  - **prevInDocument @0x4efa1c = the inorder PREDECESSOR**: v0 =
    [this+88] (prevSibling); if present → its rightmost descendant (the
    +92/+84 descent loop @0x4efa48-64); else the parent path
    (@0x4efa74).
  - **lastChild @0x4efbf0 = the deepest last descendant** (the +92
    chain walk + the tail recursion @0x4efc2c).
  - **~CTextParagraph D1 @0x502ac0-0x502b04**: s0 = [this+84] (the
    FIRST CHILD); loop { v0 = [s0+92] (the NEXT sibling); [this+84] = v0
    (unlink); D1(s0) (the recursive child dtor) + operator delete(s0)
    (@0x502aec — the D0 equivalent inlined); s0 = [this+84] } — walks
    the firstChild's sibling chain = **ALL direct children**.
- **the writer**: **CRichText::parse @0x511110-0x511138** — the
  append-to-sibling-chain idiom: v1 = [a0+84]; while ([v1+92]) v1 =
  [v1+92] (walk to the last); **[s6+88] = v1** (@0x511130 — the new
  paragraph's prevSibling); **[v1+92] = s6** (@0x511138 — the last's
  nextSibling). (The `bnez s0` path @0x511134 → 0x510da4 pending — the
  parse-internal context; the parse writer at 0x511138 is the
  first-child-chain append.)
- **the skeleton**: m_opaque84[16] → the named fields
  **m_firstChild84/m_prevSibling88/m_nextSibling92 + m_opaque96[4]**
  (sizeof 16 preserved; init() zeroes them — the same behavior); the
  navigation-method + dtor comments updated with the resolved
  semantics. The navigation stubs stay (parse is a stub).
- **Future**: the [format+32] gate meaning, the QDict/QGDict +28 layout
  (registerFormat/unregisterFormat bodies), CTextFlow::adjustFlow, the
  formatter bodies (gotoParagraph/makeLineLayout), the parse family,
  the CTextEdit selection/draw cluster.

### 38bi. the CTextParagraph navigation methods IMPLEMENTED (lastChild / nextInDocument / prevInDocument — the 8ca stubs → real code on the 8ci tree model) (8cj; opie-vendor 0f4b500c6)
- **lastChild() const @0x4efbf0 (84 B)** — the deepest last descendant:
  a0 = firstChild; if none → this (@0x4efc08 bnez + the delay-slot
  `b 4efc3c` @0x4efc10 serve the a0 == 0 fall-through); else walk the
  +92 (nextSibling) chain to the LAST sibling (@0x4efc1c-24) and
  TAIL-recurse lastChild(a0) (@0x4efc2c-34, the -29036(gp) slot).
- **nextInDocument() const @0x4ef9bc (96 B)** — the inorder SUCCESSOR:
  v0 = nextSibling (@0x4ef9c8); if present → descend the +84
  (firstChild) chain to the LEFTMOST descendant (@0x4ef9e4) and return;
  else if (parent) TAIL nextInDocument(parent) (@0x4efa0c, the
  -28228(gp) slot); else 0 (@0x4ef9f4).
- **prevInDocument() const @0x4efa1c (128 B)** — the inorder
  PREDECESSOR: v0 = prevSibling (@0x4efa28); if none → the parent path
  (TAIL prevInDocument(parent) @0x4efa84-8c, the -23264(gp) slot; else
  return 0 @0x4efa94); else v1 = [v0+84] (its firstChild); if none →
  return v0 (@0x4efa40 → 0x4efa94); else the RIGHTMOST-descendant loop
  (@0x4efa48-64): v0 = v1; while ([v0+92]) v0 = [v0+92] (walk to the
  last sibling); if ([v0+84]) v0 = [v0+84] (descend) and repeat;
  return v0.
- Unused in the gate (parse is a stub) — but the tree model (8ci) +
  the control flow (8ca) are both fully decoded → direct
  transcriptions. The CTextParagraph set now: ctor/init/dtor/flow()/
  navigation done; the margins (labelMargin 508 / totalLabelMargin
  528 / alignment 636 / numberOfSubParagraph 756 / totalMargin 940 /
  bottomMargin 1100 / topMargin 1100 / listStyle 1852) remain
  stubs/pending.
- **Future**: the [format+32] gate meaning, the QDict/QGDict +28 layout
  (registerFormat/unregisterFormat bodies), the CTextParagraph margins,
  CTextFlow::adjustFlow, the formatter bodies (gotoParagraph/
  makeLineLayout), the parse family, the CTextEdit selection/draw
  cluster.

### 38bj. CTextParagraph::alignment IMPLEMENTED — the effective-alignment resolution (m_align116 → item->alignment() → the parent chain) (8ck; opie-vendor 76be7b41e)
- **alignment() const @0x5184fc (636 B, 123 inst) — IMPLEMENTED** (the
  first margin-cluster method):
  - **m_align116 != -1 → return it** (@0x51851c-24 — the != -1 path
    returns v0 = s1 @0x51852c).
  - **else a = m_item76->alignment()** (@0x518544-4c — [this+76] the
    QStyleSheetItem; **NO null check** — the vendor calls it verbatim;
    reproduced); if (a != -1) return a (@0x518558 beq → the
    fall-through @0x518560-78 tail-calls item->alignment() again — the
    SAME value).
  - **else climb the +0 parent chain** (@0x51857c): per ancestor — if
    (p->m_align116 != -1) return it (@0x51858c-94); a =
    p->m_item76->alignment(); if (a != -1) return a (@0x51859c-7b0 →
    0x518560 tail); else p = p->parent. The vendor **UNROLLS 10 levels**
    (the 10 QStyleSheetItem::alignment() call sites @0x518544-0x518740,
    60 B apart) + **TAIL-self-recurses** alignment(parent)
    (@0x51875c-70 — the -29348(gp) slot = alignment itself) for deeper
    chains; the null-parent exits return -1 (@0x518584/0x518764 →
    0x51852c, v0 = s1 = -1).
  - The skeleton: the while-loop equivalent (the unrolling + the tail
    recursion are codegen, not semantics). QStyleSheetItem::alignment()
    returns int (qstylesheet.h:78).
- The CTextParagraph margin cluster: alignment DONE; labelMargin (508)
  / totalLabelMargin (528) / numberOfSubParagraph (756) / totalMargin
  (940) / bottomMargin (1100) / topMargin (1100) / listStyle (1852)
  remain.
- **Future**: the [format+32] gate meaning, the QDict/QGDict +28 layout
  (registerFormat/unregisterFormat bodies), the remaining
  CTextParagraph margins, CTextFlow::adjustFlow, the formatter bodies
  (gotoParagraph/makeLineLayout), the parse family, the CTextEdit
  selection/draw cluster.

### 38bk. CTextParagraph::labelMargin IMPLEMENTED — the LIST-LABEL margin (the width of "123. " in the format's font, gated by displayMode == DisplayListItem) (8cl; opie-vendor c710302f7)
- **labelMargin() const @0x4f7ff8 (508 B, 111 inst) — IMPLEMENTED**
  (the second margin-cluster method):
  - **if (m_item76->displayMode() != DisplayListItem) return 0**
    (@0x4f801c-0x4f8044 — the QStyleSheetItem::displayMode() call +
    `li v1,2` + `beq v0,v1,4f8060`; the DisplayMode enum qstylesheet.h:
    68-73: DisplayBlock=0, DisplayInline=1, **DisplayListItem=2**,
    DisplayNone=3 — the label margin applies ONLY to list items).
  - **else the placeholder label "123. "** (str@5d070c — the list
    numbering example) measured in the paragraph FORMAT's font:
    tmp = QFont(fmt.font) (@0x4f8060-68 — a1 = this+16 = the fmt member
    @+8's font @+8 — 8cf); fm = QFontMetrics(tmp) (@0x4f8078-84);
    ~tmp font (@0x4f8090-98); return fm.width(QString::fromLatin1
    ("123. ", -1)) (@0x4f80a4-0xd0 — qfontmetrics.h:71).
  - the QString temp release (@0x4f80e0-0x4f811c — the inlined ~QString
    idiom) + ~QFontMetrics (@0x4f8124-0x4f8130). The exception landing
    pad @0x4f815c+ = the EH cleanup machinery (not modeled).
  - **the raw font read**: the skeleton's fmt member (m_opaque8[52]) is
    OPAQUE/unconstructed (the ctor stub ignores the fmt arg) — the font
    read is the RAW this+16, mirroring the vendor's memory model (the
    vendor copy-constructs the CTextCharFormat at +8). #include
    <qfontmetrics.h> added.
- The CTextParagraph margin cluster: alignment + labelMargin DONE;
  totalLabelMargin (528) / numberOfSubParagraph (756) / totalMargin
  (940) / bottomMargin (1100) / topMargin (1100) / listStyle (1852)
  remain.
- **Future**: the [format+32] gate meaning, the QDict/QGDict +28 layout
  (registerFormat/unregisterFormat bodies), the remaining
  CTextParagraph margins, CTextFlow::adjustFlow, the formatter bodies
  (gotoParagraph/makeLineLayout), the parse family, the CTextEdit
  selection/draw cluster.

### 38bl. CTextParagraph::totalLabelMargin IMPLEMENTED — labelMargin(this) + the sum of labelMargin over the whole parent chain (8cm; opie-vendor 2573c0e31)
- **totalLabelMargin() const @0x519688 (528 B, 107 inst) —
  IMPLEMENTED** (the third margin-cluster method):
  - **the semantics**: totalLabelMargin(this) = labelMargin(this) +
    Σ labelMargin(Pi) over ALL ancestors Pi — the list label indent
    accumulated over all nesting levels (labelMargin returns 0 for
    non-list items → this sums the list label margins across the
    nesting).
  - **the vendor's structure**: UNROLLS 8 parent levels
    (@0x5196c8-0x519740: s2 = P1, s3 = P2, s4 = P3, s6 = P4, s7 = P5,
    s5 = P6, s1 = P7, s0 = P8 — the register names are shuffled but
    the chain is P1..P8); each null level → a distinct exit
    (@0x5196d0-0x519740 beqz → 0x519878-0x519894) jumping into the
    accumulation with s0 = 0. The DEEP path (all 8 exist): if
    ([s0+0] = P9 != 0) → TAIL-recursion totalLabelMargin(P9)
    (@0x519758-6c — chains longer than 8; the delay-slot `move s8,zero`
    @0x519754 inits s8 on BOTH paths — no uninitialized read); then
    s0 = s8 + labelMargin(P8) (@0x519770-84). The accumulation
    (@0x519788-0x519838): s0 += labelMargin(P7..P1) + labelMargin(this)
    (@0x519830-34 — a0 = 64(sp) = this); return s0 + labelMargin(this)
    (@0x519840).
  - **the skeleton**: the equivalent while-loop (the unrolling + the
    tail recursion are codegen for the long chains).
- The CTextParagraph margin cluster: alignment + labelMargin +
  totalLabelMargin DONE; numberOfSubParagraph (756) / totalMargin (940)
  / bottomMargin (1100) / topMargin (1100) / listStyle (1852) remain.
- **Future**: the [format+32] gate meaning, the QDict/QGDict +28 layout
  (registerFormat/unregisterFormat bodies), the remaining
  CTextParagraph margins, CTextFlow::adjustFlow, the formatter bodies
  (gotoParagraph/makeLineLayout), the parse family, the CTextEdit
  selection/draw cluster.

### 38bm. bottomMargin/topMargin INVESTIGATED — the margin-COLLAPSING structure decoded; declared as documented STUBS (8cn; opie-vendor 63af6ea29)
- **bottomMargin() const @0x4edfbc (1100 B, 230 inst) — INVESTIGATED**
  (STUB — too tangled to reconstruct safely; the structure decoded):
  - **18 QStyleSheetItem::margin() call sites** (@0x4edff8-0x4ee3c0)
    with a1 = **3 = MarginBottom** (the Margin enum qstylesheet.h:
    117-125 — MarginLeft=0, MarginRight=1, MarginTop=2, MarginBottom=3,
    MarginAll=4, MarginVertical=5, MarginHorizontal=6).
  - the **-1 return = the UNSET sentinel** (`li v1,-1` + `beq v0,v1`
    @0x4ee00c-14 — margin() returns -1 when unset).
  - the **SIBLING-DEPENDENT branching**: [this+92] (nextSibling)
    controls "return own margin" (@0x4ee040 move v0,s1) vs "walk the
    parent" (@0x4ee084) — @0x4ee030-38/0x4ee074-84.
  - the **ACCUMULATING parent walk** (s1 += s2 per level @0x4ee0e0 —
    the last-child margin escape; the walk stops when an ancestor has
    a nextSibling @0x4ee0cc-dc).
  - the **18-level unrolling + the TAIL-self-recursion**
    bottomMargin([s0+0]) @0x4ee3ec (s4 += result) for deeper chains —
    the alignment/totalLabelMargin unroll+recurse pattern.
  - The semantics = the **CSS-style margin collapsing** (a last child's
    bottom margin escapes to the parent; a non-last child's stays) —
    HYPOTHESIS, pending the full 18-block trace.
- **topMargin() const @0x518778 (1100 B)** — the MIRROR of bottomMargin
  (MarginTop=2; the same 1100 B size). Investigated-pending WITH
  bottomMargin.
- Both DECLARED as documented STUBS (return 0 — APPROXIMATE; unused in
  the gate). The CTextParagraph margin cluster: alignment + labelMargin
  + totalLabelMargin IMPLEMENTED; bottomMargin/topMargin investigated;
  numberOfSubParagraph (756) / totalMargin (940) / listStyle (1852)
  remain.
- **Future**: the [format+32] gate meaning, the QDict/QGDict +28 layout
  (registerFormat/unregisterFormat bodies), the remaining
  CTextParagraph margins (bottomMargin/topMargin full trace,
  totalMargin, listStyle, numberOfSubParagraph), CTextFlow::adjustFlow,
  the formatter bodies (gotoParagraph/makeLineLayout), the parse family,
  the CTextEdit selection/draw cluster.

### 38bn. CTextParagraph::totalMargin(Margin) IMPLEMENTED — the sum of item->margin(m) over this + the whole parent chain (the Margin-parameterized totalLabelMargin) (8co; opie-vendor 161b01403)
- **totalMargin(QStyleSheetItem::Margin m) const @0x518bc4 (940 B, 209
  inst) — IMPLEMENTED** (the fourth margin-cluster method):
  - **the semantics**: totalMargin(m) = Σ item->margin(m) (if != -1)
    over **this + all ancestors** — the Margin-parameterized
    totalLabelMargin (labelMargin uses the "123. " width; totalMargin
    uses the style margin(M)).
  - **the vendor's structure**: UNROLLS 8 parent levels
    (@0x518c04-0x518c84: s3 = P1 ... s1 = P8) + TAIL-recurses
    totalMargin([P8+0] = P9, m) for deeper chains (@0x518c94-0x518ca8
    — the result seeds the 24(sp) accumulator). The per-level
    accumulation (@0x518cac-0x518ea8): margin = p->m_item76->margin(m);
    if (margin != -1) accumulator += margin — the **-1 (UNSET) margins
    are SKIPPED** (the `li v1,-1` + `beq v0,v1` skip; NO null check on
    m_item76 — the vendor derefs [p+76] verbatim; reproduced). The
    accumulation order P8→...→P1, then **this LAST** (@0x518eac — the
    72(sp) reload); the null exits @0x518f28-0x518f6c jump into the
    next shallower level with the accumulator = 0 (`sw zero,24(sp)`);
    return the accumulator (@0x518ef4).
  - **the skeleton**: the equivalent while-loop (the sum is
    commutative; the unrolling + the recursion are codegen).
- The CTextParagraph margin cluster: alignment + labelMargin +
  totalLabelMargin + totalMargin IMPLEMENTED; bottomMargin/topMargin
  investigated (stub); numberOfSubParagraph (756) / listStyle (1852)
  remain.
- **Future**: the [format+32] gate meaning, the QDict/QGDict +28 layout
  (registerFormat/unregisterFormat bodies), the remaining
  CTextParagraph margins (bottomMargin/topMargin full trace, listStyle,
  numberOfSubParagraph), CTextFlow::adjustFlow, the formatter bodies
  (gotoParagraph/makeLineLayout), the parse family, the CTextEdit
  selection/draw cluster.

### 38bo. CTextCustomItem INVESTIGATED — an ABSTRACT polymorphic base (the 12-slot vtable + a PURE virtual at slot 2); the CTextTable/CTextImage derived family (8cp; opie-vendor 83453c202)
- **CTextCustomItem — investigated** (comment-only; the skeleton class
  stays opaque):
  - **an ABSTRACT POLYMORPHIC BASE** — the vtable (_ZTV15CTextCustomItem
    @0x63cd78, 56 B = 2 header words + 12 slots; the vptr = 0x63cd80):
    +0 D1 (~complete dtor @0x5181f4), +4 D0 (deleting dtor @0x5181d4),
    +8 **__cxa_pure_virtual** (slot 2 — the PURE virtual), +12
    realize(QPainter*), +16 placement(), +20 breakLine(), +24
    clearBehind(), +28 noErase(), +32 expandsHorizontally(), +36
    ownLine() (DELEGATES to vtable+32 = expandsHorizontally(),
    @0x5180a4 `lw t9,32(v0)`), +40 resize(QPainter*,int) (`jr ra`,
    EMPTY), +44 isTable(). Most accessors are 8-B empties (the derived
    classes override them).
  - **the derived family** (each stores its OWN vtable @+0 — the
    CTextTable ctor @0x4fcf7c `sw v0,0(a0)` = _ZTV10CTextTable):
    CTextTable (_ZTV10CTextTable @0x63cc58, 56 B; ctor @0x4fcf38,
    4848 B), CTextImage (_ZTV10CTextImage @0x63cd00, 56 B). CTextTableCell
    is SEPARATE (_ZTV14CTextTableCell @0x63cc08, 76 B — its own
    QList<CTextTableCell> @0x63cd48).
  - **the DATA fields (PENDING)**: CTextFlow::adjustLMargin @0x4f0448
    reads [item+8]/[item+12]/[item+16]/[item+20] (a geometry quad — it
    walks m_items16, tests `arg1 < [item+12]` and `arg1 < [item+12]+
    [item+20]` (the item spans arg1 horizontally), then accumulates
    `[item+8]+[item+16]+arg3` — the required left margin). But the
    vptr@+0 means +8..+20 are the DERIVED items' geometry. The full
    CTextCustomItem model (the geometry fields + the CTextTable/CTextImage
    layouts) is the prerequisite for adjustLMargin/adjustRMargin/
    registerFloatingItem — PENDING.
- **Future**: the CTextCustomItem geometry fields + the CTextTable/
  CTextImage layouts (the CTextFlow margin family prerequisite), the
  [format+32] gate meaning, the QDict/QGDict +28 layout
  (registerFormat/unregisterFormat bodies), the remaining
  CTextParagraph margins, the formatter bodies (gotoParagraph/
  makeLineLayout), the parse family, the CTextEdit selection/draw
  cluster.

### 38bp. CTextCustomItem's BASE is VPTR-ONLY — D1/D0 just reset the vptr; the geometry lives ENTIRELY in the derived classes; deleteItem = the virtual D0 gated by the autoDelete flag (8cq; opie-vendor 8e4bbc05d)
- Refines 38bo (comment-only):
  - **the BASE CTextCustomItem has NO data members** (only the vptr):
    **D1 @0x5181f4 (32 B)** JUST resets the vptr (`[this+0] =
    _ZTV15CTextCustomItem+8` @0x518200-210) and returns — NO data
    destruction; **D0 @0x5181d4 (32 B)** = the vptr reset + the TAIL
    operator delete (@0x5181e0-1f0). So the geometry (+8/+12/+16/+20
    that adjustLMargin reads) lives ENTIRELY in the DERIVED classes
    (CTextTable/CTextImage) — the base is a vptr-only abstract interface.
  - **QList<CTextCustomItem>::deleteItem @0x51812c (56 B)**: if
    ([list+4] the autoDelete/deep flag != 0) and (item != 0) → TAIL the
    virtual **D0** (item->vtable[1] @0x518144-54 — the deleting
    destructor); else return. So the list OWNS the items (deleting them
    via the virtual D0 when autoDelete) — the skeleton's
    QList<CTextCustomItem> members (m_items16/m_items48) model this.
- **Future**: the CTextCustomItem DERIVED layouts (CTextTable/CTextImage
  geometry — the CTextFlow margin family prerequisite), the
  [format+32] gate meaning, the QDict/QGDict +28 layout
  (registerFormat/unregisterFormat bodies), the remaining
  CTextParagraph margins, the formatter bodies (gotoParagraph/
  makeLineLayout), the parse family, the CTextEdit selection/draw
  cluster.

### 38bq. the CTextCharFormat DEFINITIVE 52-B layout map — sizeof(QFont) = 4 CONFIRMED; the QGDict implementation path UNBLOCKED + the CTextFlow ctor/dtor confirmed already-correct (8cr; opie-vendor ee0e519a4)
- **the definitive CTextCharFormat 52-B layout** (round 8cr — the
  offsets consolidated from the ctor @0x4f9f38 / copy ctor @0x4fa4f0 /
  createKey @0x4f938c decodes; comment-only):
  +0 vptr (4 — _ZTV15CTextCharFormat+8 = 0x63cc00; the vtable = {D1
  @0x4f99d0, D0 @0x4f9708} — a VIRTUAL dtor, NOT abstract; the pure
  virtual is CTextCustomItem's slot 2, a DIFFERENT class), +4 refcount
  (4 — init 1 @0x4f9f80), +8 font (4 — QFont = {QFontData* d};
  **sizeof(QFont) = 4 CONFIRMED**, qfont.h:234 — its only member), +12
  color (8 — QColor = {pix@0, rgbVal@4}, qcolor.h:146-147), +20 key
  (4 — QString; createKey's QTextStream target), +24 field24 (4 — init
  3), +28 pointSize (4 — QFont::pointSize()), +32 str32 (4 — QString;
  a key component), +36 str36 (4 — QString; a key component + the
  createKey a1), +40 backptr (4 — CTextFormatCollection*; init 0; the
  copy ctor ZEROES it), +44 field44 (4 — createKey prints it as
  unsigned long), +48 flags (4 — init |= 1). **TOTAL = 52 B — EXACTLY
  the CTextParagraph m_opaque8[52] span.**
- **sizeof(QFont) = 4** is the key confirmation: it makes the +8 font
  (4) → +12 color (8) → ... → +48 flags (4) chain sum EXACTLY to 52,
  proving the layout is consistent with the CTextParagraph embedding.
- **the implementation path is UNBLOCKED**: make CTextCharFormat a real
  class (this layout + the virtual dtor) + model QGDict in
  CTextFormatCollection → the real registerFormat/unregisterFormat/
  insert bodies. PENDING (a large structural round).
- **the CTextFlow ctor/dtor confirmed ALREADY-correct** (no change): the
  ctor @0x4f3020 (244 B — QGList() ×2 for +16/+48 with the
  _ZTV5QListI15CTextCustomItemE+8 vptrs + zero +0/+4/+8/+12) and the
  dtor @0x4f2db8 (308 B — per list: the vptr reset + a loader-filled
  GOT-slot call (0x644d9c, a QList-internal teardown) + QGList::~QGList
  D2) are matched by the skeleton's `CTextFlow() {zero the 4 ints;}` +
  `~CTextFlow() {}` (the QList members auto-construct/destruct). The
  dtor's EH-cleanup paths (the extra ~QGList calls) are not modeled (the
  dtor does not throw).
- **Future**: the CTextCharFormat real-class implementation + the QGDict
  model (the registerFormat/unregisterFormat/insert path — UNBLOCKED by
  the layout map), the CTextCustomItem DERIVED layouts (CTextTable/
  CTextImage geometry), the [format+32] gate meaning, the remaining
  CTextParagraph margins (bottomMargin/topMargin full trace), the
  formatter bodies, the parse family, the CTextEdit selection/draw
  cluster.

### 38br. CTextCharFormat is now a REAL class — the 52-B layout COMPILE-TIME VERIFIED; the virtual dtor ({D1,D0}) + the member-wise ctor/copy-ctor implemented (8cs; opie-vendor 4a3d3ce2b)
- **the QGDict-path prerequisite landed**: CTextCharFormat goes from an
  empty opaque class to the REAL 52-B layout (the 8cr map made concrete):
  `int m_ref4 (+4); QFont m_font8 (+8); QColor m_color12 (+12); QString
  m_key20 (+20); int m_field24 (+24); int m_pointSize28 (+28); QString
  m_str32 (+32); QString m_str36 (+36); CTextFormatCollection*
  m_backptr40 (+40); int m_field44 (+44); int m_flags48 (+48)` + the
  vptr @+0 (the VIRTUAL dtor).
- **the COMPILE-TIME layout verification** (C++98 — gcc 4.1.2 has no
  static_assert; a negative array size = a compile error): the typedef
  checks sizeof(QFont)==4, sizeof(QColor)==8, sizeof(QString)==4,
  **sizeof(CTextCharFormat)==52**, offsetof(m_key20)==20,
  offsetof(m_backptr40)==40, offsetof(m_flags48)==48 — ALL PASS. The
  mechanism is sanity-verified (a deliberately wrong size fails with
  "size of array is negative"). The skeleton class matches the vendor's
  52-B layout EXACTLY (== the CTextParagraph m_opaque8[52]).
- **the virtual dtor** — `virtual ~CTextCharFormat()` → the compiler
  emits D1+D0 = the {D1 @0x4f99d0, D0 @0x4f9708} vtable (the -fno-rtti
  build → the typeinfo slot = 0, matching the vendor).
- **the ctor IMPLEMENTED** (member-wise): refcount=1, font=f, color=c,
  key/str32/str36 default (shared_null, ref++), field24=3,
  pointSize=f.pointSize(), backptr=0, field44=0, flags=1. createKey()
  stays a STUB (the key remains shared_null).
- **the copy ctor IMPLEMENTED** (member-wise): refcount=**1** (the vendor
  `li v1,1` + `sw v1,4(a0)` @0x4fa524/538 — a FRESH object, NOT the
  source's), font/color/QString/fields copied, **backptr=0** (the vendor
  `sw zero,40(s0)` @0x4fa5c4 — the copy is unregistered).
- The fwd-decl `class CTextFormatCollection;` + `#include <stddef.h>`
  (offsetof) added. The gate blast radius is nil (CTextCharFormat is
  never constructed — CTextParagraph stores fmt as the raw m_opaque8[52];
  QDict<CTextCharFormat> is only a pointer type — m_dict4, never
  instantiated/deleted).
- **Future**: the CTextFormatCollection real-class + the QGDict model
  (→ the real registerFormat/unregisterFormat/insert bodies — UNBLOCKED
  by the real CTextCharFormat), the CTextCustomItem DERIVED layouts
  (CTextTable/CTextImage geometry), the [format+32] gate meaning, the
  remaining CTextParagraph margins, the formatter bodies, the parse
  family, the CTextEdit selection/draw cluster.

### 38bs. CTextFormatCollection is now a REAL QDict<CTextCharFormat> base — the m_opaque[32] replaced by the QGDict fields + vtable; the ctor runs the real QGDict(199, StringKey, TRUE, FALSE) (8ct; opie-vendor fad36c1b3)
- **the QGDict-path structural step**:
  - **CTextFormatCollection : public QDict<CTextCharFormat>** — the
    collection is now a REAL QDict base (was `char m_opaque[32]`). The
    m_opaque[32] span is REPLACED by the QGDict fields + the QDict
    vtable (_ZTV5QDictI15CTextCharFormatE — the vendor shares the QDict's
    vtable, 8bp). The vendor's new(32) == QGDict's 28 + padding.
  - **the ctor IMPLEMENTED**: `CTextFormatCollection() :
    QDict<CTextCharFormat>(199, TRUE) {}` — QDict's ctor `QDict(size=17,
    caseSensitive=TRUE) : QGDict(size, StringKey, caseSensitive, FALSE)`
    (qdict.h:49-50) → QDict<CTextCharFormat>(199, TRUE) = the vendor's
    **QGDict(199, StringKey, TRUE, FALSE)** (@0x4f1988 — 199 buckets,
    STRING keys, case-sensitive, no copy; 8bp/8cr). The CRichText ctor's
    `new CTextFormatCollection` (crichtext.cpp:279) now runs the REAL
    QGDict init (was the empty `{}` stub).
  - **the QDict<CTextCharFormat> template instantiates cleanly** (gcc
    4.1.2 + Qt 2.3.10): deleteItem → `delete (CTextCharFormat*)` works
    (the 8cs virtual dtor); ~QDict() { clear(); } (no items inserted
    yet — registerFormat stays a stub). The vtable is the skeleton's own
    (CTextCharFormat is VLE-specific; no libqte clash).
  - The fwd-decl (8cs) + CTextCharFormat complete-before-use → no
    circularity.
- This UNBLOCKS the real registerFormat/unregisterFormat bodies (the
  inherited QGDict::look_string/remove_string + the real CTextCharFormat
  fields are now available — the [format+32] gate meaning still blocks
  unregisterFormat's path selection).
- **Future**: the real registerFormat body (re-decode @0x4fa6f8 560 B +
  the QDict find/insert), the [format+32] gate meaning (→
  unregisterFormat), the CTextCustomItem DERIVED layouts, the remaining
  CTextParagraph margins (bottomMargin/topMargin), the formatter bodies,
  the parse family, the CTextEdit selection/draw cluster.

### 38bt. the +28 "current format" cache member (m_current28) — COMPLETES the 8ct QDict base; the vendor CTextFormatCollection is 32 B = the QGDict's 28 + this ptr; sizeof==32 + offsetof==28 verified (8cu; opie-vendor 998265a0f)
- **the finding**: QGDict = 28 B (vptr + del_item + vec/vlen/numItems/
  bitfields/iterators — qgdict.h:148-155). The vendor CTextFormatCollection
  is new(32) — the EXTRA 4 B at **+28 is the "current format" cache** (a
  CTextCharFormat*), read/written by registerFormat @0x4fa730/0x4fa7a4/
  0x4fa858 + unregisterFormat @0x4f187c/0x4f18f0. It is BEYOND the QGDict
  → a CTextFormatCollection-SPECIFIC member (the 8cr "QGDict's 28 +
  padding" reading was WRONG — it's a real member). The class has the
  QDict's vtable but its OWN data member.
- **the ctor inits it 0** — `sw zero,28(s0)` @0x4f19a8 (after the QGDict
  (199, StringKey, TRUE, FALSE) @0x4f1988 + the vptr @0x4f19b8). The
  skeleton ctor: `: QDict<CTextCharFormat>(199, TRUE) { m_current28 = 0; }`.
- **the member**: `CTextCharFormat* m_current28;` (+28). sizeof == 32
  (QGDict's 28 + the ptr) == the vendor's new(32). The C++98
  negative-array checks **sizeof==32 + offsetof(m_current28)==28** PASS.
- **registerFormat @0x4fa6f8 (560 B) FULLY DECODED** (round 8cu) — the
  5 paths:
  1. **backptr early** (@0x4fa720-28): if (format.m_backptr40 == this) →
     @0x4fa854: m_current28 = format; format.refcount++; return format.
  2. **cache key match** (@0x4fa730-54): if (m_current28 != 0 AND
     m_current28.key@+20 == format.key@+20, operator== @0x4fa740) →
     @0x4fa81c: m_current28.refcount++; return m_current28.
  3. **+32 NON-EMPTY** (@0x4fa75c-76: [[format+32]+12] = the +32
     QString's len != 0) → @0x4fa770: new(52) CTextCharFormat(format)
     (copy); m_current28 = new; return new. **NOT dict-managed** (no
     look_string/insert).
  4. **+32 EMPTY, dict HIT** (@0x4fa7c8: look_string(format.key, 0, 0)
     mode 0) → if found: m_current28 = entry; entry.refcount++; return
     entry.
  5. **+32 EMPTY, dict MISS** (@0x4fa888) → new(52) CTextCharFormat
     (format); **[new+40] = this** (set the backptr); look_string(new.key,
     new, **1** = insert); m_current28 = new; return new.
- **the [[format+32]+12] GATE is the SAME in registerFormat (@0x4fa75c)
  as in unregisterFormat (@0x4f1850)** — +32 non-empty → NOT dict-managed
  (cached in m_current28, copy-on-register, direct-D0-on-unregister);
  +32 empty → dict-managed (look_string/insert). The gate's MEANING
  (what makes +32 non-empty) still pending.
- **the QDict API** (qdict.h:48-68): `find(k)` → look_string(k,0,0)
  (mode 0); `insert(k,d)` → look_string(k,d,1) (mode 1); `remove(k)` →
  remove_string(k). The skeleton registerFormat can use these.
- **Future**: the real registerFormat body (DECODED — implement with the
  QDict find/insert + m_current28 + the real CTextCharFormat fields), the
  [format+32] gate meaning (→ unregisterFormat), the CTextCustomItem
  DERIVED layouts, the remaining CTextParagraph margins, the formatter
  bodies, the parse family, the CTextEdit selection/draw cluster.

### 38bu. CTextFormatCollection::registerFormat IMPLEMENTED — the format INTERN's 5 paths on the real QDict + m_current28 + the real CTextCharFormat fields (8cv; opie-vendor 09cba6c44)
- **registerFormat(CTextCharFormat const&) @0x4fa6f8 (560 B, 126 inst)
  — IMPLEMENTED** (round 8cv; the 8cu/38bt decode). The format INTERN —
  the 5 paths:
  1. **backptr early** (@0x4fa720-28 → @0x4fa854): if
     (format.m_backptr40 == this) → m_current28 = format;
     format.m_ref4++ (the vendor increments THROUGH the const& — the
     const_cast reproduces it); return format.
  2. **cache key match** (@0x4fa730-54 → @0x4fa81c): if (m_current28 !=
     0 AND m_current28->m_key20 == format.m_key20, operator== @0x4fa740)
     → m_current28->m_ref4++; return m_current28.
  3. **+32 NON-EMPTY** (@0x4fa75c-76: the gate [[format+32]+12] =
     m_str32.length() != 0 — **QString::length() = d->len (qstring.h:
     671) == the vendor's [d+12] read**) → @0x4fa770: new(52)
     CTextCharFormat(format) (the 8cs copy ctor); m_current28 = new;
     return new. **NOT dict-managed** (the copy's backptr stays 0).
  4. **+32 EMPTY, dict HIT** (@0x4fa7c8: find(format.m_key20) =
     look_string mode 0) → if found: m_current28 = entry;
     entry->m_ref4++; return entry.
  5. **+32 EMPTY, dict MISS** (@0x4fa888) → new(52) CTextCharFormat
     (format); **new->m_backptr40 = this** (@0x4fa8c0);
     insert(new->m_key20, new) (look_string mode 1 @0x4fa8bc-cc);
     m_current28 = new; return new.
- **the [[format+32]+12] GATE** (path 3 vs 4/5) is the SAME as
  unregisterFormat's (@0x4f1850) — +32 non-empty → NOT dict-managed;
  +32 empty → dict-managed. The gate's MEANING (what makes +32 non-
  empty) is still pending.
- **the QDict API** (qdict.h:59-68): find(k) → look_string(k,0,0) mode
  0; insert(k,d) → look_string(k,d,1) mode 1. The impl uses them
  directly.
- **MILESTONE**: insert() (8ch) calls this → **insert is now FULLY real**
  on a real registerFormat. The rich-text format registry cluster
  (registerFormat + the QDict base + the real CTextCharFormat + insert)
  is REAL code. unregisterFormat remains a stub (blocked on the
  [format+32] gate meaning — its path selection).
- **Future**: the [format+32] gate meaning (find what writes +32 non-
  empty → unregisterFormat), the CTextCustomItem DERIVED layouts, the
  remaining CTextParagraph margins (bottomMargin/topMargin), the
  formatter bodies, the parse family, the CTextEdit selection/draw
  cluster.

### 38bv. CTextFormatCollection::unregisterFormat IMPLEMENTED — the rich-text format registry cluster COMPLETE (registerFormat + unregisterFormat + insert all real) (8cw; opie-vendor 46090d07f)
- **unregisterFormat(CTextCharFormat const&) @0x4f182c (320 B) —
  IMPLEMENTED** (round 8cw; the 8cf/38bt decode). The mirror of
  registerFormat — the [[format+32]+12] gate (= m_str32.length(),
  qstring.h:671 — the SAME gate as registerFormat's path 3, @0x4fa75c)
  selects:
  - **PATH A** (+32 NON-EMPTY — NOT dict-managed, @0x4f1864): f =
    const_cast(&format) (the vendor decrements + deletes THROUGH the
    const&); if (--f->m_ref4 != 0) return (the vendor stores ref-1 in
    the delay slot @0x4f1878); if (m_current28 == f) m_current28 = 0
    (@0x4f195c-60); delete f (the TAIL vtable[1] = D0 @0x4f188c-ac).
  - **PATH B** (+32 EMPTY — dict-managed, @0x4f18b0): entry =
    (format.m_backptr40 == this) ? const_cast(&format) (@0x4f1954-58) :
    find(format.m_key20) (look_string mode 0); if (entry == 0) return;
    if (--entry->m_ref4 != 0) return; if (m_current28 == entry)
    m_current28 = 0; remove(format.m_key20) (QGDict::remove_string
    @0x4f1900-10); delete entry (the TAIL vtable[1] = D0 @0x4f1914-38).
  - **the path selection is CONSISTENT with registerFormat**: path 3
    (+32 non-empty) returns a heap copy (backptr 0) → unregister path A
    deletes it; path 5 (+32 empty) inserts a heap copy (backptr this) →
    unregister path B finds+removes+deletes it.
  - **the [format+32] MEANING** (what makes +32 non-empty — makeText
    Format for style-derived formats?) is still pending, but the gate
    CHECK (m_str32.length() != 0) is all the impl needed.
- **MILESTONE — the QGDict path (user-greenlit) is COMPLETE**: the
  rich-text format registry cluster is REAL code — CTextCharFormat
  (8cs real class, 52-B layout verified), CTextFormatCollection (8ct
  QDict<CTextCharFormat> base + 8cu m_current28), registerFormat (8cv),
  unregisterFormat (8cw), insert (8ch) — all implemented. The QGDict
  path is DONE.
- **Future**: the [format+32] MEANING (makeTextFormat @0x4fb578 4968 B —
  what makes +32 non-empty), the CTextCustomItem DERIVED layouts
  (CTextTable/CTextImage geometry — the CTextFlow margin family), the
  remaining CTextParagraph margins (bottomMargin/topMargin full trace),
  the formatter bodies (gotoParagraph/makeLineLayout), the parse family,
  the CTextEdit selection/draw cluster.

### 38bw. CTextCustomItem REAL base + the CTextFlow floating-item family — the 8cq "vptr-only" reading CORRECTED (the base DECLARES the +4 flag + the geometry quad); adjustLMargin/adjustRMargin/registerFloatingItem/drawFloatingItems IMPLEMENTED (8cx; opie-vendor 48bc93dbe)
- **the 8cq CORRECTION**: the base's OWN out-of-line methods write
  [this+16] — realize @0x518030 = `jr ra` + the DELAY SLOT `sw zero,
  16(a0)` (m_w16 = 0 — the 8cp "empty default" MISSED the delay slot);
  resize @0x5180c8 = `jr ra` + `sw a2,16(a0)` (m_w16 = arg — the 8cp
  "EMPTY" MISSED it). A vptr-only base could not legally emit those
  stores → **the base DECLARES the members**. The quad (x@+8/y@+12/
  w@+16/h@+20) proven by the consumers: drawFloatingItems passes
  [item+8]/[item+12] as draw()'s x/y (@0x4f0248-4c); adjustLMargin
  computes x+w+extra; adjustRMargin computes width-x-extra; both gate
  on the y..y+h span. D1/D0 destroy NOTHING — POD members (the 8cq
  "no data destruction" observation stands; "no data MEMBERS" WRONG).
- **the +4 field** (NEW — the CTextTable ctor @0x4fcf74-78 writes
  **1** here FIRST, before the vptr store): `m_flag4` — the MEANING
  PENDING (no read/write in any decoded function; the other derived
  ctors are inlined in the parse family). It places the quad at
  +8..+20. NOT QLayoutItem's `align` (the CELL is the QLayoutItem —
  CTextCustomItem is not).
- **the vtable** (_ZTV15CTextCustomItem @0x63cd78 — vptr = _ZTV+8 =
  0x63cd80): +0 D1 @0x5181f4 (vptr reset only), +4 D0 @0x5181d4 (+
  tail _ZdlPv), +8 **draw — the PURE virtual** (the 8cp
  "__cxa_pure_virtual" placeholder; the mangled derived impls give
  draw(QPainter*, 8 ints, QRegion&, QColorGroup const&, CTextOptions
  const&)), +12 realize, +16 placement (0; CTextTable [+96] /
  CTextImage [+44]; **2 = RIGHT** — the makeLineLayout caller
  @0x4fff04-1c: the vtable+16 call + `xori v0,v0,2` + `sltiu a2,v0,1`
  → the registerFloatingItem bool = (placement()==2)), +20 breakLine
  (= ownLine(), the vtable+36 delegate @0x518054-5c), +24 clearBehind
  (0; CTextLineBreak → its +24 field @0x5180e8), +28 noErase (0;
  CTextTable → 1 @0x518108), +32 expandsHorizontally (0; CTextTable
  @0x518110 / CTextHorizontalLine @0x5180d8 → 1), +36 ownLine (=
  expandsHorizontally(), the vtable+32 delegate @0x5180a4), +40
  resize, +44 isTable (0; CTextTable → 1 @0x518124). Declaration
  order == slot order → the compiler vtable matches slot-for-slot.
- **the derived family** (ALL FOUR D1/D0s = the base pattern — vptr →
  base _ZTV+8, D0 tails operator delete → NO derived class destroys
  data; CTextLineBreak/CTextHorizontalLine verified @0x4f23a4-0x4f2440):
  CTextTable (_ZTV @0x63cc58; ctor @0x4fcf38 4848 B — +4=1, quad
  x=0/y=0/**w=-1**/h=0, the QList<CTextTableCell> @+28 (QGList ctor +
  the _ZTV5QListI14CTextTableCellE+8 vptr store), [this+76]=2,
  [this+24]=QGridLayout*; addCell @0x4f0130: QGList::append(+28 list,
  cell) + QGridLayout::addMultiCell(cell, fromRow=[c+36], toRow=[c+36]
  +[c+44]-1, fromCol=[c+40], toCol=[c+40]+[c+48]-1, align=0) — the
  CELL fields row@+36/col@+40/rowSpan@+44/colSpan@+48; the cell IS a
  **QLayoutItem** (qabstractlayout.h:90 — the cell vtable's
  sizeHint/minimumSize/maximumSize/expanding/setGeometry/geometry/
  isEmpty/hasHeightForWidth/heightForWidth shape explained)); CTextImage
  (_ZTV @0x63cd00; the BIG dtors D1 3064 B / D0 3340 B — an owned
  resource pending); CTextLineBreak (_ZTV @0x63cc90; draw EMPTY
  @0x5180f4, breakLine→1, clearBehind→[+24]); CTextHorizontalLine
  (_ZTV @0x63ccc8; realize @0x4f19cc, expandsHorizontally→1).
- **the nested enum Clear** (the mangled adjustHorizontalMargins
  (CTextCustomItem::Clear) proves the type; enumerator NAMES
  unknowable — Clear0..3 placeholders; VALUES proven: ==1/==3 → the
  L-margin fixpoint pre-check, ==2/==3 → the R fixpoint).
- **the CTextFlow family IMPLEMENTED**: adjustLMargin(int y, int
  margin, int extra) @0x4f0448 — walks m_items16, gate = the y-span
  [m_y12, m_y12+m_h20), margin = max(margin, x+w+extra);
  adjustRMargin @0x4f0364 — the mirror over m_items48, margin =
  max(margin, m_width0-x-extra); registerFloatingItem(item, bool
  right) @0x4f0b8c — contains-dedupe + append (right → m_items48);
  drawFloatingItems(painter, 6 ints, QRegion&, QColorGroup const&,
  CTextOptions const&) @0x4f01bc — TWO passes (m_items16 then
  m_items48), per item the vtable+8 draw(p, item.x, item.y, the 6
  args, refs). The vendor walks via the UNTYPED QGList::first()/next()
  stubs; the skeleton uses the typed QList<T> wrappers (identical
  casts — qlist.h:88-91). QGList is NODE-based (QLNode {data,prev,
  next} — qglist.h:46-58) → the polymorphic base is list-safe.
- **the caller-side decode documented** (the formatter round):
  adjustHorizontalMargins(CTextCustomItem::Clear) @0x4f0520 (812 B) —
  the margin fixpoint: L = adjustLMargin([f+84], [f+68],
  (int)((double)[f+96]*4.0)) → [f+60]; Clear==1/3 → the L FIXPOINT
  loop (s1 += ((int)[f+96] if 1.0 < [f+96] else 1); re-adjust while
  [f+68] < result); Clear∈{0,2} → the single R = adjustRMargin(s1+
  [f+84], [f+72], extra) → [f+64]; [f+60] += [f+76]; Clear==2/3 → the
  R FIXPOINT loop; returns s1. The rodata doubles: **4.0 @0x5CFF70,
  1.0 @0x5CD3B0** — and the 8bv ctor's "float 1.875" stores = the
  **DOUBLE 1.0** at formatter+96 (the skeleton's float model of +96
  is WRONG — noted for the formatter round). Callers: gotoParagraph
  @0x4faeac, makeLineLayout @0x4ffe5c/0x5002ac. drawFloatingItems
  callers: CRichText::draw @0x50e4bc + CTextEdit::drawContentsOffset
  @0x4ecafc.
- **the layout checks PASS**: offsetof m_flag4@4/m_x8@8/m_y12@12/
  m_w16@16/m_h20@20 (C++98 negative-array typedefs — the FIRST build
  FAILED without m_flag4 → the +4 discovery was check-driven).
- **Future**: the CTextTable/CTextTableCell LAYOUTS (the 4848-B ctor +
  the 3756-B cell ctor — the QLayoutItem base + the QGridLayout @+24 +
  the cells list @+28), the CTextImage owned resource (the 3064-B D1),
  the [format+32] MEANING (makeTextFormat), the formatter bodies
  (adjustHorizontalMargins/makeLineLayout/gotoParagraph — the +96
  DOUBLE correction included), bottomMargin/topMargin, the parse
  family, the CTextEdit selection/draw cluster.

### 38bt. the table cluster — CTextTableCell (a QLayoutItem, 68 B) + CTextTable (100 B) REAL — the cell virtuals ALL implemented — the 9-arg CRichText ctor "dead" note CORRECTED (8cy; opie-vendor d0503ef1f)
- **CTextTableCell IS a QLayoutItem** — PROVEN three ways: (1) the
  vtable _ZTV14CTextTableCell @0x63cc08 = 76 B = 2 header words +
  **17 slots == QLayoutItem's exact virtual count** (qabstractlayout.h
  :90-116); (2) slots 2-12 match QLayoutItem's order slot-for-slot
  (D1 @0x503504 / D0 @0x503380 / sizeHint @0x4f11d4 / minimumSize
  @0x4f1148 / maximumSize @0x4f1248 / expanding @0x4effa4 / setGeometry
  @0x500a0c / geometry @0x4effb4 / isEmpty @0x4effac / hasHeightForWidth
  @0x4effdc / heightForWidth @0x500954); (3) addCell passes the cell to
  QGridLayout::addMultiCell(QLayoutItem*, ...) — the implicit upcast.
  **The vendor's slots 13-18 (the six NON-overridden methods:
  invalidate/widget/iterator/layout/spacerItem/setAlignment) = ZERO in
  the file with placeholder REL32 relocs against the linker PSEUDO-
  symbols (_gp/_end/_ZTV6QGList/_DYNAMIC_LINKING/__RLD_MAP/_fbss/
  _IO_stdin_used/— the vendor's custom-linker scheme fingerprint —
  .rld_map @0x6446e0) — GARBAGE at runtime, never called** (the tables
  draw via CTextTable::draw + sizeHint/minimumSize — the implemented
  slots). The skeleton inherits the REAL libqte impls (strictly better,
  never called — no behavioral difference).
- **the cell layout — sizeof == 68 == the vendor's new(68) (parseTable
  @0x50ff08 `li a0,68`)**: +0 vptr; +4 QLayoutItem::align = 0;
  **+8..+20 = a QRect MEMBER** — the vendor's Qt 2.3.10 QRect =
  **{x1,y1,x2,y2}** (qrect.h:128-133 — NOT the modern {x,y,w,h}!); the
  ctor inits the DEFAULT QRect (0/0/-1/-1 == `QRect() { x1 = y1 = 0;
  x2 = y2 = -1; }` qrect.h:53); +24 CTextTable* back-ptr; +28 CRichText*
  (OWNED — new(156) + the CRichText 9-arg ctor @0x515508-7c); +32
  QBrush* (OWNED — 'bgcolor' @0x515b40; the dtor ~QBrush+delete
  @0x503540-68 + the re-zero @0x503578); +36 row / +40 col (addCell's
  fromRow/fromCol); +44 rowSpan / +48 colSpan (= 1 @0x515580-84;
  'rowspan'/'colspan' toInt overwrites @0x515910/0x515724); +52
  width-percent (the '%%'-suffix path — the 37 ('%%') last-QChar check
  @0x515fe0-ff — toInt(left) @0x51603c); +56 width (**32767** = 0x7FFF
  "no width" sentinel @0x5154f4; sizeHint's max base); +60 width (the
  numeric 'width' @0x515da4; minimumSize's cap + heightForWidth's base);
  +64 byte flag (1 when the numeric width parsed ok — the toInt-ok
  `lbu` check @0x515d90-98 + `sb v0,64`).
- **the ctor @0x51548c (3756 B)** — c++filt: CTextTableCell(CTextTable*,
  int row, int col, QMap<QString,QString> const& attr, QStyleSheetItem
  const*, CTextCharFormat const& fmt1, QString const& context,
  QMimeSourceFactory const&, QStyleSheet const*, QString const&
  source2, int& state). The attributes: colspan/rowspan/bgcolor/width.
  The ctor **SELF-REGISTERS** via CTextTable::addCell(this) (@0x515df4 +
  0x516ca0). STUB (the init sequence documented; the rich NOT
  constructed).
- **the dtor D1 @0x503504 (368 B) — IMPLEMENTED**: the +32 brush; the
  +28 rich with **the [cr+4] QDict<CTextCharFormat>* loaded into s1
  BEFORE ~CRichText** (@0x503580) — ~CRichText + delete, then the
  dict teardown (vptr — _ZTV5QDict+8 + QGDict::clear + D2 + delete ==
  `delete dict` since ~QGDict clears — qgdict.cpp:260-262); the TAIL
  **QLayoutItem::D2** @0x503600 (automatic — the base is real). The
  dict ownership: **the CELL does** (neither ~CRichText nor
  ~CTextParagraph — the 8bp "explicit delete after ~CRichText" note
  family resolved).
- **the cell virtuals — ALL DECODED + IMPLEMENTED**: expanding() —
  **3 = QSizePolicy::BothDirections** (qsizepolicy.h:58-61); isEmpty() —
  false (NEVER true); hasHeightForWidth() — true; maximumSize() —
  QSize(32767,32767); geometry() — the raw 4-word copy == m_rect8;
  sizeHint() — the vtable+12 **minimumSize()** call (@0x4f11f0 `lw
  t9,12(v0)`) + w = max(m_w56, min.w) + h = max(0, min.h); minimumSize()
  — pct ? min((pct*%**[table+16]**— the TABLE's quad w)/100 — **[table
  +76]** cellspacing, m_w60) : m_w60; h = 0 (the 0x51eb851f magic-div
  sequence @0x4f116c-98); setGeometry(QRect const&) — width = x2×
  — x1 + 1 (the raw [r+8]—[r+0]+1), if (flow-—m_width0 != width)
  cr-—doLayout(painter(), width), THEN the quad store (+8/+12/+16/+20 =
  r.x1/y1/x2/y2); heightForWidth(w) — wMax = max(m_w60, w), doLayout-
  if-changed, return **flow-—m_x8** (the flow's laid-out HEIGHT — the
  8ba/8bm +8 member); painter() (NON-virtual) — **[table+60]** =
  m_table24-—m_painter60. realize() @0x500698 (216 B) + draw @0x50e518
  (1192 B — **NO QPainter* param** — the painter comes via painter())
  = documented stubs.
- **CTextTable : CTextCustomItem — sizeof == 100 == the vendor's
  new(100) (parseTable @0x50f364)**: +24 QGridLayout* (the ctor:
  **new(84)** @0x4fd4cc — sizeof(QGridLayout) == 84 + QGridLayout(1, 1,
  [this+76], 0) — the 4-arg ctor qlayout.h:59; the dtor D1 @0x4f2b10:
  the **virtual D0** @0x4f2b4c-5c == `delete` with the COMPLETE type
  — the skeleton includes qlayout.h — the incomplete-type delete
  would SKIP the dtor (gcc's note)); +28 QList<CTextTableCell> (owns
  the cells — deleteItem @0x518164 exists; the teardown == ~QList()+
  ~QGList, automatic); +60 QPainter* (**NO ctor init** — the vendor
  leaves it uninitialized; written during the draw pass; zeroed
  defensively); the int map: **+72 = 1 = the cells' CRichText margin**
  (the cell ctor passes [table+72]), **+76 = 2 = cellspacing**
  ('cellspacing' toInt @0x4fd174; += 2 on the border path @0x4fd4b4-c0;
  the grid's space arg; minimumSize subtracts it), +92 = 1,
  +64/+68/+80/+88/+96 = 0; **+96 = placement** ('align' — 1
  (@0x4fd87c) or 2 (@0x4fdc64); 2 = RIGHT per 8cx); +84 = [76]+[80] on
  the border path (NO zero-init in the vendor).
- **the ctor @0x4fcf38 (4848 B)**: the field-init map + the attribute
  scans (cellspacing/cellpadding/border x3/width x2/align x2) documented;
  the full attribute mapping PENDING (the control flow REORDERS the
  parses — the sp+40..88 locals feed the second-phase writes); the EH
  cleanup region @0x4fdf80-0x4fe228 (the QString temp releases + the
  list teardown + the base vptr reset + operator delete(this)) —
  unreachable, NOT reproduced.
- **addCell IMPLEMENTED** (@0x4f0130 140 B): the cells-list append +
  QGridLayout::addMultiCell(cell, row, row+rowSpan× — 1, col, col
  +colSpan× — 1, **align = 0**) (qlayout.h:87-88 — the 5-int form).
  The trivial overrides: placement — [96], noErase — 1,
  expandsHorizontally — 1, isTable — 1. draw @0x50e9c0 (2396 B) /
  realize @0x500770 (484 B) / resize @0x4f15cc (608 B) / adjustCells
  @0x4f084c (428 B) / verticalBreak @0x4f09f8 (404 B) = documented
  stubs.
- **the 9-arg CRichText ctor CORRECTION**: the skeleton's "NO callers
  (dead)" note was WRONG — the **CTextTableCell ctor @0x51555c calls
  it** (the live path parseTable — cell ctor — CRichText 9-arg). The
  true signature (c++filt): CRichText(QMap const&, **QString const&
  source, int& state**, QStyleSheetItem const*, CTextCharFormat const&,
  QString const& context, int margin, QMimeSourceFactory const*,
  QStyleSheet const*) — the 2nd/3rd params flow STRAIGHT into
  **CRichText::init(source, state)** (@0x515314-1c `move a1,s7; move
  a2,s8`). The body: new(32) CTextFormatCollection + the base ctor +
  the item setters + init + [this+136]/[this+140] zeroed. Both comment
  sites corrected; the ctor stays undeclared (nothing references it —
  the cell ctor is a stub).
- **the compile-time checks PASS (20 typedefs)**: sizeof QLayoutItem
  == 8; sizeof CTextTableCell == 68 + 12 offsetof; sizeof CTextTable
  == 100 + 6 offsetof — the vendor's new() sizes CONFIRM the layouts.
- **Future**: the CTextImage owned resource (the 3064-B D1), the table
  ctor's full attribute mapping, the [format+32] MEANING (makeTextFormat
  @0x4fb578), the formatter bodies (adjustHorizontalMargins fixpoint
  implementation — makeLineLayout/gotoParagraph — the +96 DOUBLE
  correction), bottomMargin/topMargin, the parse family (parseTable —
  the cell/CRichText construction), the CTextEdit selection/draw
  cluster.

### 38bs. CTextImage REAL class — the embedded 16-B QPixmap @+28, the cache-entry ptr @+24, the placement @+44, the width copy @+48, the src QString @+52; sizeof == 56 INFERRED (the ctor fns are rld-slot locals — no static caller exists) (8cz; opie-vendor 35f725c87)
- **the layout** (PROVEN by the three inlined ctors 0x50467c (main,
  ~6.3 KB) / 0x505dfc (variant) / ~0x5095b0 (style-sheet variant) +
  the D1 @0x5089ac (3064 B) / D0 @0x503970 (3340 B) teardowns +
  realize @0x4f0f68 + placement @0x5180fc):
  - +0..+23 the base (vptr _ZTV10CTextImage+8 @0x5046c0-cc; **m_flag4 =
    1** FIRST @0x5046b8-bc — the SAME pattern as CTextTable; quad
    0/0/**-1**/0 — the "auto width" sentinel; +16/+20 rewritten by the
    a2/a3 args + 'height').
  - **+24 the owned cache-entry pointer** (0 @0x504b04; the global-map
    hit @0x505310 after QRegion::subtract; D1: ~QPixmap(entry+16) +
    delete — the ENTRY carries a QPixmap at +16). The global map =
    the .bss QMap via [0x640000+32496] = [0x647EF0] (the SAME walk in
    D1 @0x5089e8 + the 3rd ctor), keyed by the +52 src ([node+36] vs
    a0+52); D1 REMOVES its entry (QMapPrivateBase::removeAndRebalance).
    The entry type = PENDING (image-cache cluster).
  - **+28 the EMBEDDED QPixmap (16 B)** — the ctor calls QPixmap::
    QPixmap() with a0 = this+28 IN PLACE (@0x5046f8, no new); **sizeof
    (QPixmap) == 16 COMPILE-VERIFIED** (the negative-array probe) — it
    fills +28..+43 with NO gap before +44; D1: ~QPixmap(s5+28) x2 (of
    the 8 ~QPixmap sites: 2x embedded, 3x entry+16, temps).
  - **+44 placement** (0 @0x504c58; 'align': 'left'/'right'
    (str@5ccf28/5ccee0) -> 1 (@0x504d50) or 2 (@0x504fc0 — 2 = RIGHT
    per 8cx); the mapping PENDING); placement() returns it.
  - **+48 the width copy** (the ONLY store = [this+16] @0x504d54-60 on
    both placement paths — **NO head init — the vendor leaves it
    UNINITIALIZED w/o placement**; zeroed defensively; realize(p): if
    (p) w = [this+48] @0x4f0f90-9c).
  - **+52 the src QString** (the head: the shared_null acquire — the
    [gp-24332] = slot 0x6467d4 = &QString::shared_null ref++ @0x504710-
    3c; 'src'/'source' (str@5d0800/804) -> operator=; D1: the inline
    ~QString idiom — deleteSelf x6 + makeSharedNull x4).
- **sizeof == 56 INFERRED** (the +52 QString = the largest proven
  field; no field beyond +52 anywhere; the vendor's new(N) NOT
  statically findable — the ctor fns are LOCAL, called via the rld-
  filled GOT slots: NO jal/branch/data/GOT reference exists, scanned
  exhaustively (the J-scan bug fixed: the target decode double-counted
  0x400000)). The compile check marks the inference; the parse family
  round may find the alloc site.
- **the ctor functions**: 0x50467c (the field init + QPixmap + QString +
  the map walk + 'align'/'height'/'src'/'source' + the QMimeSource
  Factory load — the debug strings 'CTextImage: no mimesource for —'
  @0x5057e0 / 'CTextImage: cannot decode —' @0x505790 + '%1,%2,%3'
  str@5d080c); the skeleton's default ctor applies the PROVEN field
  values (the true signature UNKNOWN — a2/a3 = width/height).
- **the vtable**: overrides = draw @0x4f1ac0 (1216 B STUB — reads NO
  field >= +40) / realize @0x4f0f68 (360 B STUB — PARTIALLY DECODED:
  the w = [this+48] restore + the QPaintDeviceMetrics device-type check
  (([?+8] & 0xf) == 3) + the double scaling math) / placement @0x5180fc;
  everything else = the BASE slots.
- **~CTextImage**: the QPixmap/QString members destroy automatically;
  the +24 entry-delete has no skeleton counterpart (never set —
  documented deviation).
- **the layout checks PASS (7 typedefs)**: sizeof 56 (inferred) +
  QPixmap 16 + offsetof 24/28/44/48/52.
- **Future**: the table ctor's full attribute mapping, the image-cache
  entry type (the +24), the [format+32] MEANING (makeTextFormat
  @0x4fb578), the formatter bodies (adjustHorizontalMargins fixpoint —
  makeLineLayout/gotoParagraph — the +96 DOUBLE correction),
  bottomMargin/topMargin, the parse family (parseTable + the image
  alloc site + the CTextImage ctor signature), the CTextEdit
  selection/draw cluster.

### 38bt. the CTextCustomItem family COMPLETE — CTextLineBreak (m_clear24 + the 'clear' mapping) + CTextHorizontalLine (h = 8, no fields beyond the base); the Clear enum DOUBLE-PROVEN (8da; opie-vendor 3d919a370)
- **CTextLineBreak** — the exported ctor
  _ZN14CTextLineBreakC1ERK4QMapI7QStringS1_E @0x4f6dbc (1116 B):
  +0 vptr (_ZTV14CTextLineBreak+8 @0x63cc90), **+4 = 1 FIRST**
  (@0x4f6df0-f4 — the table/image pattern), quad 0/0/**-1**/0
  (@0x4f6e00-18), **+24 m_clear24 = 0** (@0x4f6e1c). sizeof == 28
  INFERRED. **the 'clear' attribute mapping** (str@5d06fc x2 — the
  TWO map walks = the inlined QMap find + value-node idiom): the
  value's **lower()** (@0x4f6ff8) then QString::operator==(char const*)
  chain: **'left' → +24 = 1** (@0x4f7070-74), **'right' → 2**
  (@0x4f70f4-7118), **'both' → 3** (@0x4f712c-50), **'all' → 3**
  (@0x4f7154-7c); no match → 0.
- **THE CLEAR ENUM DOUBLE-PROVEN**: the mapping CONFIRMS the 8cx
  adjustHorizontalMargins tests (clear == 1/3 → the L fixpoint; ==
  2/3 → the R fixpoint) — the HTML <br clear=...> flow-around
  semantics. The skeleton enum renamed: ClearNone/ClearLeft/ClearRight/
  ClearBoth (the vendor enumerator names remain unknowable).
- **the overrides**: draw @0x5180f4 (EMPTY — `jr ra; nop` — the
  <br> draws NOTHING — it only affects the flow), breakLine
  @0x5180e0 (→ 1 — the base delegates to ownLine() =
  expandsHorizontally() = 0; the override makes <br> a REAL break),
  clearBehind @0x5180e8 (→ [this+24] — the formatter's
  adjustHorizontalMargins input); D1 @0x4f23a4 / D0 @0x4f2444 = the
  base pattern.
- **CTextHorizontalLine** — NO exported ctor; TWO IDENTICAL local
  variants @0x4f10d0/0x4f110c (~60 B — the vendor artifact family):
  **+20 h = 8** (`li v0,8` — the LINE THICKNESS default — the
  ONLY class-specific data), +4 = 1, +16 = -1, vptr
  (_ZTV19CTextHorizontalLine+8 @0x63ccc8), +8/+12 = 0 — **NO fields
  beyond the base quad** — sizeof == 24 INFERRED (== the base).
  D1 @0x4f2404 / D0 @0x4f23e4 = the base pattern. The overrides:
  realize @0x4f19cc (244 B — STUB — the SAME QPaintDeviceMetrics
  family as CTextImage::realize; reads **[this+20] (the h thickness)**
  @0x4f1a3c into the double math with the vtable+24 a1 = 8 call
  @0x4f1a44), draw @0x4f125c (632 B — STUB), expandsHorizontally
  @0x5180d8 (→ 1 — the <hr> spans the full width); the rest =
  the BASE slots.
- **the layout checks PASS (3 typedefs)**: LB 28 (inferred) + clear24@24;
  HL 24 (inferred == the base).
- **MILESTONE — THE CTextCustomItem FAMILY IS COMPLETE**: the base
  (8cx) + CTextTable (8cy) + CTextImage (8cz) + CTextLineBreak/
  CTextHorizontalLine (8da) — all five classes REAL, the vtables
  slot-for-slot vs the vendor _ZTVs, the layouts compile-verified.
- **Future**: the table ctor's full attribute mapping, the image-cache
  entry type (the +24), the [format+32] MEANING (makeTextFormat
  @0x4fb578), the formatter bodies (adjustHorizontalMargins fixpoint
  implementation — makeLineLayout/gotoParagraph — the +96 DOUBLE
  correction), bottomMargin/topMargin, the parse family (parseTable +
  the image alloc site + the CTextImage ctor signature + the LB/HR
  ctor callers), the CTextEdit selection/draw cluster.

### 38bs. CRichTextFormatter::adjustHorizontalMargins IMPLEMENTED — the margin fixpoint on the remodeled typed members; the +96 DOUBLE CORRECTION (the 8bv "float 1.875" = the bit-copy of two DOUBLE 1.0) (8db; opie-vendor e63f6077d)
- **adjustHorizontalMargins(CTextCustomItem::Clear) @0x4f0520 (812 B)
  — IMPLEMENTED** (the full 8cx decode):
  - Phase 1 (@0x4f055c-0x4f05c8): extra = (int)(m_scale96 * 4.0);
    L = flow—adjustLMargin(m_yQuery84, m_leftBase68, extra);
    m_leftMargin60 = L (@0x4f05c4).
  - clear → {1,3} (@0x4f05cc-d4): if (m_leftBase68 >= L) → Phase
    L directly (the s1 = 0 reset @0x4f05dc); else the **L FIXPOINT**
    (LOOP_L2 @0x4f06bc): step = (scale > 1.0) ? (int)scale : 1 (the
    c.lt.d 1.0-vs-scale + the bc1f/li v0,1 delay @0x4f06cc-0x4f0704);
    s1 += step; L = adjustLMargin(m_yQuery84 + s1, ...); m_leftMargin60
    = L; loop while (m_leftBase68 < L). Stable → Phase L WITHOUT the
    s1 reset (the fixpoint s1 carries — the 0x4f0768 → 0x4f05e0
    jump).
  - Phase L (@0x4f05e0): m_leftMargin60 += m_leftIndent76 (BEFORE the
    R call @0x4f063c); m_rightMargin64 = flow—adjustRMargin(s1 +
    m_yQuery84, m_rightBase72, extra).
  - clear → {2,3} ((clear-2) < 2 unsigned @0x4f064c-58): if
    (m_rightBase72 < R) → the **R FIXPOINT** (LOOP_R2 @0x4f0798):
    the same step/accumulate on adjustRMargin while (m_rightBase72 <
    result).
  - return s1 (@0x4f0668) — the callers: gotoParagraph @0x4faeac /
    makeLineLayout @0x4ffe5c/0x5002ac. With m_scale96 = 1.0: extra = 4,
    the step = 1 — the fixpoint walks the y query down in 1-px steps
    while the margin keeps growing.
- **the member remodel** (the header's 8db block): +4 m_flow4 (CTextFlow*
  — the vendor leaves it UNINITIALIZED → zeroed defensively),
  +60 m_leftMargin60 / +64 m_rightMargin64 (the L/R accumulators),
  +68 m_leftBase68 / +72 m_rightBase72 (the margin args + the fixpoint
  conditions), +76 m_leftIndent76 (Phase L adds it; vendor-
  uninitialized), +84 m_yQuery84 (the y query — the item-span gate
  coordinate), +96 m_scale96 / +104 m_x104 (**DOUBLES**). The pads
  split; sizeof == 112 UNCHANGED; the member block went PUBLIC (the
  file-scope offsetof checks; the skeleton convention).
- **the +96 DOUBLE CORRECTION** (resolves the 8cx note): the ctor's
  four FLOAT stores ($f0 = 0.0f @[0x5CD3B0] → +96/+104; $f1 =
  1.875f @[0x5CD3B4] → +100/+108; swc1 @0x4efd48-4c/0x4efd9c-a4) =
  the **BIT-COPY of two DOUBLE 1.0 values** (0x3FF00000_00000000)
  — the compiler moves the 8-B constants through the FPU as two
  32-B float transfers. The 8bv float model was BYTE-identical but
  couldn't express the mul.d math; the ctor now sets m_scale96 =
  m_x104 = 1.0 (double).
- **the 11 layout checks PASS**: sizeof == 112 + offsetof 4/60/64/68/
  72/76/84/96/104.
- **the Clear arg semantics CONFIRMED** by the 8da mapping (ClearLeft
  = 1 → the L fixpoint; ClearRight = 2 → the R fixpoint;
  ClearBoth = 3 → both).
- **Future**: the formatter bodies (gotoNextLine @0x4f2464 972 B →
  the other adjustLM-RMargin caller pair / makeLineLayout @0x4ff8f4
  2912 B / gotoParagraph @0x4faadc 1632 B / the +104 double reader),
  the table ctor's full attribute mapping, the image-cache entry type,
  the [format+32] MEANING (makeTextFormat @0x4fb578),
  bottomMargin/topMargin, the parse family, the CTextEdit
  selection/draw cluster.

### 38bu. gotoNextLine IMPLEMENTED + CTextFlow::adjustFlow IMPLEMENTED (the div-zero-trap SKIP CORRECTED — the break 0x7 is dead) + the formatter member split (8dc; opie-vendor 1d4ce78b5)
- **CTextFlow::adjustFlow(int& y, int limit, int diff, bool b)
  @0x4efef8 (172 B) — IMPLEMENTED**: the earlier "div-zero trap
  SKIP" decision CORRECTED — the `break 0x7` @0x4eff3c is DEAD
  (`blez a2` @0x4eff24 + `bnez a2` @0x4eff34 guard the div+break).
  The decode: t1 = diff (entry delay-slot); if (m_x4 < limit) m_x4 =
  limit; if (b && m_x12 > 0): rem = y % m_x12 (signed div+mfhi == C++
  %); rem < 3 → y = (y %rem) + 2; else if (m_x12 − 2 < t1 + rem)
  → y = (m_x12 − rem) + (y + 2); tail: m_x8 = max(m_x8, t1 + y).
  The y-grid snap (the m_x12 line-grid) + the m_x4/m_x8 accumulators.
- **CRichTextFormatter::gotoNextLine(QPainter*) @0x4f2464 (972 B)
  — IMPLEMENTED** — TWO paths on atEnd():
  - COMMON: pos = m_x12; m_x16 = pos (BEFORE atEnd reads [f+16]!).
  - **atEnd TRUE (@0x4f24b4 — the margin-collapse path, returns 0)**:
    m_x16 = pos+1; the yQuery update ([f+84] = m_x48 + [f+84] + 1);
    s3 = rt->m_item76->margin(MarginBottom=3) (−1 → 0 — the
    vendor calls margin() TWICE — reproduced); if
    (!rt->m_nextSibling92): s3 += rt->m_parent0->bottomMargin()
    (@0x4f2804-2c — the 8cn family); next = nextInDocument(); if
    (next): s2 = next's margin(MarginTop=2) (−1 → 0, twice-call);
    if (!next->m_prevSibling88): s2 += next->m_parent0->topMargin();
    s3 = s3 − s2 (the COLLAPSE); if (s3 > 0):
    adjustFlow(m_yQuery84, m_x44, s3, TRUE) THEN m_yQuery84 += s3;
    the L/R pair → m_leftResult40 = L, m_leftMargin60 = L +
    m_leftIndent76 (the DELAY-slot store before the R callee),
    m_rightMargin64 = R; m_height100 = m_yQuery84 − m_origin96;
    m_flag104 = 0; return 0.
  - **atEnd FALSE (@0x4f269c — the plain advance, returns 1)**: the
    yQuery update; the L/R pair; m_x20 = m_leftMargin60; m_x16 += 1;
    m_x48 = 0; updateCharFormat(painter) (@0x4f1f80 828 B — STUB);
    return 1.
  - The bottomMargin/topMargin STUBS (0-return, 8cn) make the collapse
    approximate (the parent-chain legs contribute 0); the full 1100-B
    traces pending.
- **the member remodel**: the formatter +20/+40/+44/+48 TYPED (the
  m_op20[40] split): m_x20@+20 (= m_leftMargin60 on the plain path),
  **m_leftResult40@+40 (the L-margin result — written on BOTH
  paths)**, m_x44@+44 (adjustFlow's a2 — PENDING), m_x48@+48 (the
  line-height component of the yQuery update; zeroed by the plain
  path), m_op24[16]/m_op52[8] the opaque spans. sizeof == 112
  unchanged. **m_opaque96 → int m_origin96** (the CTextParagraph
  +96 Y-origin — gotoNextLine: m_height100 = yQuery84 −
  m_origin96; initParagraph propagates it (8bv); the 8db "never
  touched" note CORRECTED).
- **the layout checks PASS**: sizeof 112 + offsetof 20/40/44/48 (+ the
  8db nine).
- **Future**: updateCharFormat @0x4f1f80 (828 B), makeLineLayout
  @0x4ff8f4 (2912 B), gotoParagraph @0x4faadc (1632 B), the +104
  double reader, bottomMargin/topMargin full traces (the 8cn
  completion — gotoNextLine now calls them), the table ctor's
  attribute mapping, the image-cache entry type, the [format+32]
  MEANING, the parse family, the CTextEdit selection/draw cluster.

### 38bv. bottomMargin + topMargin IMPLEMENTED — the full 1100-B traces complete the 8cn stubs; the HYPOTHESIS REFINED (the walk STOPS at the first ancestor WITH a nextSibling, adding its margin; last-child ancestors contribute NOTHING) — gotoNextLine's collapse FULLY real (8dd; opie-vendor c3ff7446e)
- **bottomMargin() const @0x4edfbc (1100 B) — IMPLEMENTED**: the
  source-level semantics (the vendor's 18-level UNROLLED parent-chain
  walk + the TAIL-self-recursion bottomMargin([s0+0]) @0x4ee3ec = the
  compiler's unroll of the loop — the register shuffling (s1/s5/s4 +
  cross-adds) verified equivalent level-by-level; the recursion at the
  unroll exhaustion re-enters the SAME semantics at the next ancestor):
    s1 = own margin(MarginBottom=3), −1 (UNSET) %AR@ 0;
    if (own has a nextSibling) return s1;   (@0x4ee030-0x4ee070)
    for each ancestor up the +0 parent chain:
        s2 = the ancestor's margin(MarginBottom=3), −1 %AR@ 0;
        if (the ancestor has a nextSibling):
            s1 += s2; return s1;            (the accumulate-and-stop
                @0x4ee0dc-0x4ee0e0 %EM@ the addu in the return
                branch's delay slot)
        else: skip it, climb (the LAST-child skip @0x4ee0e4-0x4ee0ec)
    return s1.
- **the 8cn HYPOTHESIS REFINED**: "a last child's bottom margin escapes
  to the parent; a non-last child's stays" %AR@ the walk STOPS at the
  first ancestor WITH a nextSibling (adding its margin); last-child
  ancestors contribute NOTHING (skip + climb).
- **the twice-call margin() idiom** per level (the −1 check + the
  value call @0x4ee01c/0x4ee094) = the compiler's lack of CSE on the
  opaque external call; margin() is const/pure %AR@ the single call is
  equivalent.
- **topMargin @0x518778 (1100 B) — the MIRROR CONFIRMED**: the same
  18 margin() call sites, ALL `li a1,2` (MarginTop=2), the same
  branching/accumulate/skip pattern, the TAIL-self-recursion
  topMargin([s0+0]) @0x518ba8.
- **the callers**: gotoNextLine @0x4f2814 (the own-paragraph leg) +
  @0x4f27d8 (the next->parent leg — 8dc) %AR@ gotoNextLine's
  margin-collapse arithmetic is now **FULLY real** (the 8dc comment
  updated).
- **Future**: updateCharFormat @0x4f1f80 (828 B), makeLineLayout
  @0x4ff8f4 (2912 B), gotoParagraph @0x4faadc (1632 B), the +104
  double reader, the table ctor's attribute mapping, the image-cache
  entry type, the [format+32] MEANING (makeTextFormat @0x4fb578), the
  parse family, the CTextEdit selection/draw cluster.

### 38bt. the formatter's small trio IMPLEMENTED (gotoLineStart/lineGeometry/position) + CQtTriple discovered (the VLE 12-B position type) + the CRichTextIterator cluster DOCUMENTED (8de; opie-vendor 8d3e2c2b0)
- **gotoLineStart(QPainter*) @0x4f22bc (52 B)**: m_x20 =
  m_leftMargin60 + m_x56 (@0x4f22c8-0x4f22dc); m_x16 = m_x8
  (@0x4f22d0/0x4f22e0 — **the 8bw "+8" note CONFIRMED**); m_x36 = 0;
  m_x32 = 0 (delay); TAIL updateCharFormat(painter). The callers:
  rightOneItem @0x500b68 / left @0x500e54/0x5010b8 / update @0x501654 /
  goTo @0x502180 / drawLine @0x50c978.
- **lineGeometry() const @0x4efe00 (72 B)**: the QRect sret = {x1 = 0,
  y1 = m_yQuery84, x2 = max(m_leftResult40, m_x44) − 1, y2 =
  m_yQuery84 + m_x48 − 1}. The callers: CTextEdit::drawContentsOffset
  @0x4eca38 / CRichTextIterator::lineGeometry / goTo / CRichText::draw
  @0x50e3a8.
- **position() const @0x4efe48 (36 B)**: returns the **CQtTriple**
  (12-B sret) = {[[this+0]->m_id108 (the paragraph ID), m_x16, m_x32}.
  The callers: CRichTextIterator::position @0x4efea8/0x4efed0 /
  drawLine @0x50d260/0x50d298.
- **CQtTriple** — the VLE's OWN 12-B position triple (NOT Qt —
  absent from the vendor's headers; the CTextOptions family): operator<
  @0x4ef7ec / operator>= @0x4ef838 / operator!= @0x4ef7a4 /
  CTextOptions::inSelection(CQtTriple const&) @0x4ef884 /
  CRichTextIterator::goTo(CQtTriple const&) @0x501e1c. The skeleton:
  the minimal 3-int shape (the names pending the iterator/selection
  cluster).
- **the CRichTextIterator cluster DISCOVERED** (documented, NOT modeled
  — the iterator/selection rounds): ctor(CRichText&) @0x4fb264 (320
  B) / position() const @0x4efe6c (140 B — calls the formatter's
  position TWICE, the second with `addiu a1,v1,8`) / format() const
  @0x4ef910 (68 B) / text() const @0x4f22f0 (180 B) / update()
  @0x5016f0 (168 B) / lineGeometry() const @0x501798 (604 B) /
  right(bool) @0x5019f4 (1064 B) / goTo(QPoint const&) @0x50227c (960
  B) / goTo(CQtTriple const&) @0x501e1c (300 B). The nested
  **CRichTextIterator::Item** + its QList (_ZTV @0x63cb98); deleteItem
  @0x4edcfc (**196 B — the biggest deleteItem in the binary**).
- **the member remodel**: m_pad8[4] → int m_x8 (gotoLineStart's
  m_x16 source); m_op24[16] → m_op24[8] + m_x32 (position's third)
  + m_x36 (gotoLineStart zeroes); m_op52[8] → m_op52[4] + m_x56
  (gotoLineStart's addend). sizeof == 112 unchanged.
- **the layout checks PASS**: sizeof 112 + offsetof 8/32/36/56 +
  sizeof(CQtTriple) == 12.
- **Future**: updateCharFormat @0x4f1f80 (828 B), makeLineLayout
  @0x4ff8f4 (2912 B), gotoParagraph @0x4faadc (1632 B), left/right/
  rightOneItem/lazyRightOneItem, atEndOfLine @0x501f48 (260 B), goTo
  @0x50204c (560 B), update @0x5015f0 (256 B), updateLayout @0x500454
  (324 B), drawLabel @0x50c020 (2332 B), drawLine @0x50c93c (6548 B),
  the CRichTextIterator cluster, the table ctor's attribute mapping,
  the image-cache entry type, the [format+32] MEANING, the parse
  family, the CTextEdit selection/draw cluster.

### 38bs. the formatter mover family IMPLEMENTED (atEndOfLine/update/updateLayout/rightOneItem/lazyRightOneItem); the 8bl "+100 height write" note RESOLVED (yQuery = origin96 + height100 in updateLayout's ORIGIN branch) (8df; opie-vendor c551f370f)
- **atEndOfLine() const @0x501f48 (260 B)**: if (m_x12 < m_x16) true;
  if (m_x16 != m_x12) false; else the ELEMENT check: the vendor copies
  rich.m_array0[m_x16].m_text12 (the QString copy ctor @0x51fc0) then
  releases it (the inlined ~QString @0x51fd0-0x50230) — a NET NO-OP
  (ref++/ref%; the deleteSelf leg unreachable — shared_null's
  self-ref) — the observable effect: return !(m_x32 <S (int)len −
  1) (the SIGNED slt @0x51fe4 — len = 0 − (int)len−1 = −1
  − the comparison false − TRUE returned). The skeleton reads len
  directly (the documented no-op equivalence).
- **update(QPainter*) @0x5015f0 (256 B)**: s2 = m_x16 / s3 = m_x32
  captured FIRST; gotoParagraph(p, m_rt0); makeLineLayout(p);
  gotoLineStart(p); while (m_x16 < s2) { if (!rightOneItem(p)) break; }
  while (m_x32 < s3) right(p). HAZARD documented: the right() STUB
  no-ops − the second loop spins if invoked (update unreachable in
  the skeleton — 8dc's real gotoNextLine proves the layout path is
  statically dead in the gate).
- **updateLayout(QPainter*, int width) @0x500454 (324 B)** — the
  doLayout (p, −1) driver target, STUB REPLACED: gotoParagraph(p,
  m_rt0) first; the paragraph-tree walk: per paragraph — if (width
  >= 0 && width < m_yQuery84) return; if (par->m_flag104) the LAYOUT
  loop { makeLineLayout(p); gotoNextLine(p) while non-zero } else
  **m_yQuery84 = par->m_origin96 + par->m_height100** (@0x5004d0-e0
  — **THE 8bl "+100 height write" note RESOLVED**: yQuery RESET
  from the paragraph's origin+height); next = nextInDocument(); if
  (0) return; par = next; initParagraph(p, par) if flag104 else
  gotoParagraph(p, par) (the cold path @0x50058c, a0 = s1 via the
  0x500594 delay); LOOP. The dead sltiu artifacts NOT reproduced.
- **rightOneItem(QPainter*) @0x500ad4 (336 B)**: atEnd − next =
  nextInDocument(); if (!next) false; if (next->m_flag104)
  updateLayout(p, −1); gotoParagraph(p, next); makeLineLayout(p);
  gotoLineStart(p); true. else: x16 < x12 − gotoNextLine(p), true;
  else gotoNextItem(p) + makeLineLayout + gotoLineStart, true.
- **lazyRightOneItem(QPainter*) @0x4fb13c (220 B)**: atEnd − next;
  if (!next) false; **gotoParagraph(NULL, next)** (@0x4fb1a8 `move
  a1,zero` — the LAZY variant passes a NULL painter; the p arg is
  UNUSED); true. else: pastEnd − true; m_x32 = 0; m_x16 += 1; m_x36
  = 0; true.
- **the callee stubs** (declared + documented): gotoParagraph
  @0x4faadc (1632 B — the callers: update/updateLayout/
  lazyRightOneItem (NULL)/rightOneItem/initParagraph's tail),
  makeLineLayout @0x4ff8f4 (2912 B), gotoNextItem @0x4ff518 (988 B),
  right @0x501238 (952 B — the update() spin hazard).
- **the skeleton's m_flow4 (+4) = 0** (defensive) — the vendor
  leaves it UNINITIALIZED (the latent bug); the layout path never runs
  in the gate.
- **Future**: updateCharFormat @0x4f1f80 (828 B), gotoParagraph
  @0x4faadc (1632 B), makeLineLayout @0x4ff8f4 (2912 B), left
  @0x500c24 (1556 B), right @0x501238 (952 B), goTo @0x50204c (560
  B), drawLabel @0x50c020 (2332 B), drawLine @0x50c93c (6548 B), the
  CRichTextIterator cluster, the table ctor's attribute mapping, the
  image-cache entry type, the [format+32] MEANING, the parse family,
  the CTextEdit selection/draw cluster.

### 38bt. CTextCharFormat field44 CORRECTED — it—s the CTextCustomItem* FLOATING-ITEM PTR (updateCharFormat—s 4 virtual calls = the 8cx vtable slots) + updateCharFormat + initParagraph IMPLEMENTED (8dg; opie-vendor dee47b064)
- **the field44 CORRECTION**: the 8cr/8cs "int/unsigned" reading WRONG
  — updateCharFormat @0x4f1f80 does FOUR virtual calls on
  [format+44]: vtable +12 realize(painter) @0x4f2154/0x4f2210 (when
  [item+16] = m_w16 < 0 — the "auto width" sentinel), +32
  expandsHorizontally() @0x4f214c, +16 placement() @0x4f2170 (== 0
  − the ascent override), +40 resize(painter, ([f+40]−  [f+60]−
  [f+64]) − width(−)) @0x4f21bc — = the 8cx CTextCustomItem
  vtable slots EXACTLY. The member: `int m_field44` −
  `CTextCustomItem* m_item44` (+ fwd decl). The ctor ZEROES it
  (@0x4fa048 — NULL); the copy ctor copies (@0x4fa5c8); createKey
  prints it as unsigned long @0x4f95c0 (the ptr VALUE in the key —
  the "family" component). BORROWED (the flow lists own the items).
  The writer: makeTextFormat @0x4fb578 (pending — the [format+32]
  gate meaning round).
- **updateCharFormat(QPainter*) @0x4f1f80 (828 B) — IMPLEMENTED**:
  pastEnd − return; format = elem[m_x16].m_format8; QFont
  format→>m_font8 copy + QFontMetrics(font); if (p): font2 copy −
  p→>setFont(font2) − metrics = p→>fontMetrics() (the
  painter's metrics OVERWRITE); **m_ascent24 = metrics.ascent()**
  ([f+24]); **m_descent28 = metrics.descent()** ([f+28]); item =
  format→>m_item44: if (item): m_w16 < 0 − realize(p) (rejoins
  the [f+40] check); m_leftResult40 >= 0 && expandsHorizontally() −
  resize(p, ([f+40]−[f+60]−[f+64])−width(−)); placement()
  == 0 − **m_ascent24 = item→>m_h20** (the ascent = the item's
  HEIGHT); **m_format88 = format** ([f+88] @0x4f21a4 — the reader
  pending). The EH region @0x4f2230-0x4f22b8 NOT reproduced. The
  callers: gotoLineStart's tail @0x4f22e8 / gotoNextLine's plain path
  @0x4f2790.
- **initParagraph @0x4fb218 (76 B) — IMPLEMENTED** (the 8bv decode
  completed — the gotoParagraph tail exists): par→>m_origin96 =
  m_yQuery84 (@0x4fb224); if (par→>m_firstChild84):
  par→>m_height100 = 0 + the FIRST-CHILD-chain propagation (each
  node's origin = the previous node's — the firstChild links ONLY,
  not the full tree) (@0x4fb238-0x4f024c); TAIL gotoParagraph(p, par).
- **the member remodel**: m_op24[8] − **m_ascent24@+24 +
  m_descent28@+28**; m_pad88[8] − **m_format88@+88 (CTextCharFormat*)
  + m_pad92[4]**. sizeof 112 unchanged; qpainter.h included (the
  setFont/fontMetrics complete type).
- **the layout checks PASS**: offsetof 24/28/88 + sizeof 112 + the
  CTextCharFormat 52 B (m_item44 ptr = 4 B) + all prior.
- **Future**: gotoParagraph 0x4faadc (1632 B), makeLineLayout
  0x4ff8f4 (2912 B), left 0x500c24 (1556 B), right 0x501238 (952
  B), gotoNextItem 0x4ff518 (988 B), goTo 0x50204c (560 B), drawLabel
  0x50c020 (2332 B), drawLine 0x50c93c (6548 B), the m_format88
  reader, the CRichTextIterator cluster, the table ctor's attribute
  mapping, the image-cache entry type, the [format+32] MEANING +
  m_item44's writer (makeTextFormat 0x4fb578), the parse family, the
  CTextEdit selection/draw cluster.

### 38bu. gotoParagraph IMPLEMENTED — the paragraph positioning hub + the m_flow4 WRITER + the empty-paragraph " " insert + the margin blocks A/B/C/D + the align cascade → adjustHorizontalMargins(par→>m_clear112); the +96/+104 doubles' MEANING RESOLVED (the DPI scales — metric(7)/96.0 H-DPI, metric(8)/96.0 V-DPI) (8dh; opie-vendor bc2e56145)
- **gotoParagraph(QPainter*, CTextParagraph*) 0x4faadc (1632 B)
  — IMPLEMENTED**:
  - **the [f+88]==0 DPI-scale path** (@0x4fafa4, NOT reproduced —
    documented): painter && ([painter+4]+8 & 0xf) == 3 −
    QPaintDeviceMetrics + the vtable+24 calls with a1 = **7/8** (the
    H/V DPI metrics) − the 0x4EF550 helper = **div.d by the rodata
    double 96.0 0x5CFF68** (the 96-DPI normalization) − m_scale96 =
    H-DPI/96.0, m_x104 = V-DPI/96.0. **THE +96/+104 DOUBLES' MEANING
    RESOLVED** (the ctor's 1.0 = the unscaled default; the same helper
    family as CTextImage/CTextHorizontalLine::realize).
  - **the descent**: par == 0 − return; else the DEEPEST FIRST
    CHILD (the firstChild84 loop).
  - **m_rt0 = par; m_flow4 = par→>flow()** — **the +4 WRITER
    RESOLVED** (the vendor's ctor leaves +4 uninitialized).
  - **the EMPTY paragraph** (m_len8 == 0): **insert " " (str@5d0710)
    at the END of the rich string** — insert(m_len8, " ",
    *(CTextCharFormat*)(par+8)) + the ~QString release.
  - **the reset** (+84/+56/+52/+48/+44/+40/+8 = 0, +12 = −1; then
    yQuery = par→>m_origin96; +68/+72 NOT reset — literal).
  - **BLOCK A** (top margin): s0 = item→>margin(MarginTop=2)
    (−1→0); if (!prevSibling88 && parent0) s0 +=
    parent0→>topMargin() (the 8dd family); s4 = (int)(s0 −
    m_x104); adjustFlow(&yQuery84, m_x44, s4, TRUE); if (parent0)
    yQuery84 += s4.
  - **BLOCKS B/C** (L/R bases; parent != 0 ONLY): m_leftBase68 =
    (int)((totalMargin(Left) + item margin(Left)) − m_scale96);
    m_rightBase72 = same for Right (the twice-call idiom).
  - **BLOCK D**: m_leftIndent76 = (int)((totalLabelMargin() +
    labelMargin()) − m_scale96).
  - **the ALIGN CASCADE**: m_align116 − the item's alignment() −
    parent0→>alignment() (the 8ck method!) − **1 (the default)**;
    m_align92 = s1 (+92 NAMED — the 8de pad reading CORRECTED);
    **m_x40 = flow→>m_width0** (gotoParagraph's [f+40] writer —
    the field = the line right-boundary state, TWO writers);
    **res = adjustHorizontalMargins(par→>m_clear112)** — **the
    paragraph's +112 Clear level IS the argument** (the 8da m_clear112
    CONFIRMED — the parse family's <br clear=> writer target); if
    (res): s0b = s4 + res; adjustFlow(&yQuery84, m_x44, s0b, TRUE);
    yQuery84 += s0b.
  - **the tail**: m_x20 = m_leftMargin60; m_x16 = m_x32 = m_x36 = 0;
    updateCharFormat(p).
- **the member remodels**: **m_rt0 RETYPED CRichText* →
  CTextParagraph*** (+0 = the current paragraph — gotoParagraph
  overwrites it with a plain paragraph*); m_leftResult40 → **m_x40**
  (the two-writer reality); m_pad92[4] → **int m_align92**;
  m_x112 → **m_clear112** (CTextParagraph +112 — the Clear level).
  The checks PASS (crFmtX40Chk + crFmtAlign92Chk + all prior).
- **Future**: makeLineLayout 0x4ff8f4 (2912 B), left 0x500c24
  (1556 B), right 0x501238 (952 B), gotoNextItem 0x4ff518 (988 B),
  goTo 0x50204c (560 B), drawLabel 0x50c020 (2332 B), drawLine
  0x50c93c (6548 B), the m_format88 reader, the DPI-scale path
  (QPaintDeviceMetrics metric(7)/8 / 96.0), the CRichTextIterator
  cluster, the table ctor's attribute mapping, the image-cache entry
  type, the [format+32] MEANING + m_item44's writer (makeTextFormat
  0x4fb578), the parse family (the m_clear112 writer!), the CTextEdit
  selection/draw cluster.

### 38bv. getParBefore + goTo IMPLEMENTED — the m_exit152 cache (mutable, pointer-retyped) + the coordinate-jump goTo (getParBefore → LOOP_P → LINE LOOP → the contains/left/right tail) (8di; opie-vendor 022f27f65)
- **CRichText::getParBefore(int y) const @0x4efa9c (340 B)
  — IMPLEMENTED**: the ENTRY: (m_flag104 != 0 || m_exit152 == 0)
  → s0 = this → descend to the DEEPEST FIRST CHILD; else
  s0 = **m_exit152 (the CACHE)** (the cache hit SKIPS the descend).
  THE PREV WALK (@0x4efb10): while (y < origin96): prevInDocument()
  (the twice-call idiom @0x4efb1c/0x4efb34); prev == 0 → the span
  check. THE SPAN CHECK (@0x4efb58): origin96 + height100 < y →
  the NEXT WALK; else return s0 **UNCACHED**. THE NEXT WALK
  (@0x4efba0): nextInDocument(); 0 → **m_exit152 = s0 (the CACHE
  WRITE @0x4efbc4)**; return; else s0 = next; loop while the span
  still ends below y (the cached write on every next-walk exit
  @0x4efb74). **The m_exit152 writes happen INSIDE the CONST method**
  → the skeleton's member is **mutable** + **RE-TYPED int →
  CTextParagraph\*** (the 8cr-era "exit flag int" reading WRONG →
  it's the getParBefore paragraph cache; init's `m_exit152 = 0` =
  NULL).
- **CRichTextFormatter::goTo(QPainter*, int x, int y) @0x50204c
  (560 B) — IMPLEMENTED**: s1 = m_rt80→getParBefore(y); if
  (!s1): left(p); return 0. **LOOP_P** (@0x5020ac): gotoParagraph(p,
  s1); next = m_rt0→nextInDocument(); !next → the LINE LOOP;
  s1 = next; y < yQuery84 + m_rt0→m_height100 → LOOP_P; else
  → the LINE LOOP. **LINE LOOP** (@0x502104): makeLineLayout(p);
  rect = lineGeometry(); !(rect.bottom() < y) → the TAIL;
  gotoNextLine(p) → loop; else: s1 → LOOP_P else left(p); return
  0. **TAIL** (@0x502180): gotoLineStart(p); QPoint pt(x,y); in =
  rect.contains(pt, FALSE) (qrect.h:113); y < rect.top() → return
  in; computed = m_x20 + m_x36 + rect.left(); atEndOfLine() →
  (x < computed → left(p)); return in; else while (computed < x)
  right(p) (re-checking atEndOfLine); then (x < computed → left(p));
  return in. The C++98: the again-flag + the goto tail (the vendor's
  two cross-jumping loops).
- **the left() stub** (@0x500c24, 1556 B — declared; goTo's
  fallback + final logic call it).
- **Future**: makeLineLayout @0x4ff8f4 (2912 B), left @0x500c24,
  right @0x501238, gotoNextItem @0x4ff518, drawLabel @0x50c020,
  drawLine @0x50c93c, the m_format88 reader, the DPI-scale path, the
  CRichTextIterator cluster, the table ctor's attribute mapping, the
  image-cache entry type, the [format+32] MEANING + m_item44's writer
  (makeTextFormat @0x4fb578), the parse family (the m_clear112
  writer!), the CTextEdit selection/draw cluster.

### 38bu. right() + gotoNextItem() IMPLEMENTED — the mover family's last two stubs; the element m_ref4 MECHANISM RESOLVED (top-2-bit FLAGS + bottom-30-bit PIXEL-WIDTH CACHE); the 8df update() spin HAZARD RESOLVED (8dj; opie-vendor 659978036)
- **right(QPainter*) @0x501238 (952 B) — IMPLEMENTED**: !pastEnd()
  − rightOneItem(p); pastEndOfLine − rightOneItem(p); else the
  LAST-ELEMENT case: text = elem[m_x16].m_text12 (the copy); if
  (m_x32 < (int)len − 1): font/metrics from the ELEMENT's format
  (@+8 m_font8) + the painter's fontMetrics() OVERWRITE; **m_x32++;
  m_x36 = metrics.width(text, m_x32)** (the width(QString, int len =
  −1) overload qfontmetrics.h:71 — **the CONSUMED-PREFIX width**:
  m_x32 = the chars consumed in this element this line); else
  rightOneItem(p). **the 8df update() spin HAZARD RESOLVED**.
- **gotoNextItem(QPainter*) @0x4ff518 (988 B) — IMPLEMENTED**:
  pastEnd − return; format = elem[m_x16].m_format8; if (format !=
  m_format88) updateCharFormat(p); the THREE paths on format→>
  m_item44: FLOATING (placement() != 0: m_x16++; m_x36 = m_x32 = 0
  — NO x20 change) / NON-FLOATING (**m_x20 += item→>m_w16**;
  x16++; x36 = x32 = 0) / PLAIN (item == 0: text = elem→>
  m_text12; font = **m_format88**'s font (@+88+8 — the CACHED
  format, NOT the elem's!); metrics + the painter overwrite; flags =
  elem→>m_ref4; if ((flags << 2) < 0): **w =
  metrics.width(text, −1); elem→>m_ref4 = (flags &
  0xc0000000) | (w & 0x3fffffff)**; m_x20 += ((flags << 2) >> 2)
  (the sll+sra sign-extension); x16++; x36 = x32 = 0); **the shared
  formatCheck** (@0x4f00e4: if (m_x16 < rich.m_len8): elem[new]'s
  format vs elem[old]'s − updateCharFormat — the format-change
  detection across the advance).
- **the element m_ref4 MECHANISM RESOLVED**: the CTextRichString
  element +4 field = the **top-2-bit FLAGS + the bottom-30-bit
  PIXEL-WIDTH CACHE** — the 8ch insert `|= 0x3fffffff` + the 8cd
  setLength `(garbage|0x3fffffff) & 0xbfffffff` = the width-cache
  invalidation family; gotoNextItem fills the cache with the full
  text width when invalid and adds the sign-extended value to m_x20.
- **the mover family COMPLETE**: rightOneItem/lazyRightOneItem (8df)
  + gotoNextItem/right (8dj) + gotoLineStart/goTo (8de/8di) +
  gotoNextLine (8dc) — only left() (1556 B) + makeLineLayout
  (2912 B) remain as formatter stubs (+ the draw cluster).
- **Future**: makeLineLayout @0x4ff8f4 (2912 B), left @0x500c24
  (1556 B), drawLabel @0x50c020 (2332 B), drawLine @0x50c93c (6548
  B), the m_x36 reader (makeLineLayout), the DPI-scale path, the
  CRichTextIterator cluster, the table ctor's attribute mapping, the
  image-cache entry type, the [format+32] MEANING + m_item44's writer
  (makeTextFormat @0x4fb578), the parse family (the m_clear112
  writer!), the CTextEdit selection/draw cluster.

### 38bv. left() IMPLEMENTED — the backspace's FOUR paths; the formatter's mover family COMPLETE (only makeLineLayout + the draw cluster remain) (8dk; opie-vendor daaded3f5)
- **left(QPainter*) @0x500c24 (1556 B) — IMPLEMENTED** — FOUR
  paths:
  - **PATH 1** (m_x32 > 0): right()'s font-path EXACT MIRROR:
    text/metrics from the ELEMENT's format + the painter overwrite;
    **m_x32 −= 1; m_x36 = metrics.width(text, m_x32)** (the
    CONSUMED-PREFIX width).
  - **PATH 3** (x32 <= 0 && x16 == 0 @0x500e3c): the paragraph-back:
    prevInDocument() null-check; gotoParagraph(p, prevInDocument())
    (the twice-call idiom); makeLineLayout; gotoLineStart; **while
    (!atEnd()) rightOneItem(p)** (@0x5010ec-0x4f00108 — the drain
    loop).
  - **PATH 4** (x32 <= 0 && x16 == m_x8 @0x500e4c): the REFRESH:
    gotoParagraph(m_rt0) + makeLineLayout ' ' fall into PATH 2.
  - **PATH 2 + shared** (0 < x16 != x8 @0x500e54): gotoLineStart
    (x16 = x8); **while (m_x16 < x16orig − 1)
    rightOneItem(p)** (the re-advance to the PREVIOUS element);
    if (len >= 2 UNSIGNED): m_x32 = len−1 (the element END)
    + m_x36 = width(text, m_x32).
  - The EH region @0x501144-0x501238 NOT reproduced. The callers:
    goTo @0x502164/0x502260.
- **THE FORMATTER'S MOVER FAMILY COMPLETE**: rightOneItem/
  lazyRightOneItem (8df) + gotoNextItem/right (8dj) + gotoLineStart/
  goTo (8de/8di) + gotoNextLine (8dc) + left (8dk) — the only
  formatter stubs left: makeLineLayout @0x4ff8f4 (2912 B) + the draw
  cluster (drawLabel @0x50c020 2332 B / drawLine @0x50c93c 6548 B) +
  the DPI-scale path (gotoParagraph's documented skip).
- **Future**: makeLineLayout @0x4ff8f4 (2912 B), drawLabel
  @0x50c020 (2332 B), drawLine @0x50c93c (6548 B), the m_x36 reader
  (makeLineLayout), the DPI-scale path, the CRichTextIterator cluster,
  the table ctor's attribute mapping, the image-cache entry type, the
  [format+32] MEANING + m_item44's writer (makeTextFormat @0x4fb578),
  the parse family (the m_clear112 writer!), the CTextEdit
  selection/draw cluster.

### 38bu. makeLineLayout @0x4ff8f4 (2912 B, 728 inst) — INVESTIGATION-ONLY round (the 8cn/8co pattern: TOO TANGLED to implement safely — the full decode is the next round's focus); the structural map + the entry decode PROVEN (8dl-investigative)
- **the entry (@0x4ff930-0x4ffa90)**: s1 = m_x16; s2 = this; s7 =
  painter; if (pastEnd()) return (@0x4ff934-0x4f004c); ELSE:
  - **[f+12] = x16** (@0x4ff9ac `sw s1,12(s2)` — **the m_x12 WRITER
    RESOLVED**: x12 = the line's element index at layout time);
  - elem = rich.m_array0[x16]; format = elem→>m_format8; s8 =
    m_x20 (@0x4ff9b0);
  - QFont local copy (format→>m_font8) + QFontMetrics(local)
    (@0x4ff98c-0x4f00d8) + ~QFont; if (p): font2 →>setFont →
    ~font2 → metrics = p→>fontMetrics() (@0x4ff9f4-0x4f0090
    — the painter-overwrite family).
- **the QGList line-item list**: QGList::QGList() @0x4ffab4 (a LOCAL
  list @sp+?); the walk: QGList::first() @0x4ffec0 + next() @0x4fff28;
  QGList::append() @0x500124; **QGList::~QGList D2 @0x500274/0x500334/
  0x500400 (THREE destructor sites — the multi-exit cleanup)**.
- **the call map** (the interlocking blocks): leading() x3
  (@0x4ffa90/0x4ffb9c/0x50013c — the line-height accumulation);
  gotoNextItem @0x4ffc90 (the item advance); adjustHorizontalMargins
  x2 (@0x4ffe5c/0x5002ac — the margin fixpoint — the Clear args
  from the items' clearBehind); adjustFlow x2 (@0x4ffea0/0x4fffb8);
  **registerFloatingItem @0x4fff10 (the SOLE caller — the 8cx
  bool = (item→>placement() == 2) @ xori+sltiu)**; **verticalBreak
  x2 (@0x4fff78/0x500208 — CTextTable::verticalBreak(int,
  CTextFlow*) — the table line-break handling)**.
- **the field writes**: [f+56] x4 (**m_x56 — gotoLineStart's
  x20 = x60+x56 addend — the line-width accumulation**); [f+48] x2
  (m_x48 — gotoNextLine's yQuery component); [f+44] x2 (m_x44
  — adjustFlow's a2); [f+16]/[f+12] x2 each (x16/x12); [f+64]/
  [f+60]/[f+52]/[f+24] singles; [s0+8] x2 (s0 = a base reg — the
  flow or the local list node).
- **the verdict**: 728 inst across ~10 interlocking blocks (the list
  build + the item walk + the table breaks + the floating registration
  + the margin fixpoints + the leading accumulation) — the FULL
  decode + implementation is a dedicated round (the next one). The
  skeleton's makeLineLayout STUB stands (updateLayout/update/goTo's
  LINE LOOP call it — all unreachable in the gate — no behavior
  change).
- **Future**: makeLineLayout @0x4ff8f4 (2912 B — the FULL decode
  round — the structural map above), drawLabel @0x50c020 (2332 B),
  drawLine @0x50c93c (6548 B), the DPI-scale path, the
  CRichTextIterator cluster, the table ctor's attribute mapping, the
  image-cache entry type, the [format+32] MEANING + m_item44's writer
  (makeTextFormat @0x4fb578), the parse family (the m_clear112
  writer!), the CTextEdit selection/draw cluster.

### 38bs. makeLineLayout DEEP TRACE — the main loop + the floating-item walk + the exit region ~95% mapped; the [sp+120] = clearBehind() = Clear discovery; the register-level uncertainties PRECISELY FLAGGED for the implementation round (8dm-investigative)
- **the ENTRY (PROVEN)**: pastEnd ' ' return; **[f+12] = x16** (the
  m_x12 WRITER); elem[x16].m_format8→>m_font8 ' ' local QFont +
  QFontMetrics + ~QFont; if (p): font2 ' ' setFont ' ' ~font2 ' '
  metrics = p→>fontMetrics() (the overwrite family);
  **leading1 = metrics→>leading() ' ' [sp+128]**; **[f+44] = 0**;
  the LOCAL QList<CTextCustomItem> @sp+88..119 (QGList() + the
  _ZTV5QListI15CTextCustomItemE+8 vptr stored manually @0x4ffab4-
  0x4ffafc); s4/s5/s6 = 0 (the ascent/descent/asc+desc accumulators);
  the locals: [sp+120] (the Clear slot), [sp+124] (the table flag),
  [sp+132] (the break-flag), [sp+136/140/144] (the saved s4/s5/s6),
  [sp+148] (the x16'1), [sp+152] (the metrics ptr), [sp+156] (the
  list ptr), [sp+32/33] (the QChar local).
- **THE MAIN LOOP (PROVEN @0x4ffb00)**:
  - if (pastEnd()) ' ' the EXIT region (@0x4ffdb0).
  - fmtCur = elem[x16].m_format8; fmtPrev = elem[s3].m_format8 (s3 =
    the x16 at the PREVIOUS iteration's item-point @0x4ffbc0 ' ' the
    per-iteration format-change detection); if (fmtCur != fmtPrev):
    p ' ' setFont(fmtCur→>font) (@0x4ffb40-0x4f0090) / p == 0 ' '
    the local metrics rebuild from fmtCur's font (@0x500158-0x5001d0).
  - leading2 = metrics→>leading(); if (leading2 > leading1):
    **leading1 = leading2** (@0x50013c ' ' the update).
  - item = elem[x16].m_format8→>m_item44:
    - **item != 0 && item→>placement() != 0**: **list.append(item)**
      (@0x500124 ' ' the FLOATING collection) ' ' the ownLine check.
    - **item != 0 && x16 == x8 && item→>isTable()**:
      **verticalBreak(yQuery, flow)** (@0x500208); **[f+24] =
      item→>m_h20** (the ascent = the table height @0x50021c-
      0x4f002c); **[sp+124] = 1** (the table flag).
    - **item→>ownLine()** (@0x4ffc38/0x50000c): placement() != 0 ' '
      the accumulate; placement() == 0: x8 < x16 ' ' **QChar = '\n' +
      [sp+132] = 1 + the line-full check** (@0x50023c); x8 >= x16 ' '
      a3 = 1 ' ' the accumulate with s0 = x16 ' ' gotoNextItem ' '
      the BREAK path (s0 != 0).
    - **!ownLine()**: s0 = 0; **the accumulate: s6 = max(s6,
      ascent24+descent28); s5 = max(s5, ascent24); s4 = max(s4,
      descent28)** (@0x4ffc58-0x4f008c); gotoNextItem(p) (@0x4ffc90);
      then s0 == 0 ' ' **item→>breakLine()?** (@0x4ffcbc): true ' '
      the BREAK; false ' ' the line-full check.
    - **item == 0 (PLAIN TEXT @0x5000c8)**: text = elem[x16].
      m_text12; len == 0 ' ' the accumulate; len != 0 ' ' s0 = 0 +
      **QChar = the text's LAST char** (@0x5001d8: unicode + (len'1)*2
      ' ' the 2 byte loads; the 0x5000ec sltu-guarded block = DEAD
      defensive code ' ' (len'1 <u len) always true for len >= 1) ' '
      the accumulate ' ' gotoNextItem ' ' the line-full check (no
      breakLine ' ' s1 == 0 @0x4ffcac).
  - **THE BREAK path (@0x4ffcd8)**: **QChar = '\n'** ([sp+33] = 10,
    [sp+32] = 0); **x16++**; **clearBehind(item) ' ' [sp+120]**
    (@0x4ffcf4: the vtable +24 slot = clearBehind — NOT realize
    (the slot-6 confusion resolved: the 8cx map holds) ' ' **the
    adjustHorizontalMargins argument = the item's Clear level**).
- **the line-full check (@0x4ffd0c)**: if (x20 < x40 ' ' x64): the
  line NOT full ' ' [sp+132] flag != 0 ' ' the x16'1 save ([sp+148]) +
  s8 = x20 + isBreakable(QChar, 0) (the save-family: s6/s5/s4 ' '
  [sp+144]/[sp+140]/[sp+136]; the breakable path clears [sp+132]) ' '
  the loop-continue check; flag == 0 ' ' the QChar == '\n' byte check
  ' ' isBreakable ' ' the 0x500114/0x50006c re-entry; else the EXIT.
  The line FULL (x20 >= x40' x64) ' ' @0x500050: the flag ' ' the
  isBreakable ' ' the QChar '\n' check ' ' the loop/exit.
- **THE EXIT REGION (@0x4ffdb8 ' ' PROVEN with 2 flagged points)**:
  - **the line height**: a0 = halved(leading1) = (leading1 +
    (leading1>>31))>>1; a2 = maxAsc([sp+140]) + a0; v1 = a2 + 1;
    a0 = maxDesc([sp+136]) + a0 + v1 = **maxAsc+maxDesc+leading+1**;
    if (maxAscDesc([sp+144]) < a0): **x12 = x16'1 ([sp+148])**;
    x48 = a0 (the line height); else x48 = maxAscDesc.
  - **x48/x52 stores**: [f+48] = x48; [f+52] = maxAsc + lead/2.
  - **the align branches (@0x4ffdf8)**: align92 == 2 ' ' **x56 =
    x40 ' ' x64 ' ' s8** (@0x5002c8); align92 == 36 ' ' **x56 =
    halved(...)** (@0x5002d8 — **FLAGGED: the v1 operand @ 0x5002d8
    = the x48 value per the register trace ' ' the formula's horizontal
    semantics UNCLEAR ' ' the s8-state cross-check pending**); else
    x56 = 0.
  - **the x44/x16 rewind (@0x4ffe1c)**: if (x44 < s8 + x64): **x16 =
    x16'1 ([sp+148])**; x44 = s8 + x64; if (x40 < x44): x56 = 0.
    (**FLAGGED: s8 = x20 — entry (0x4ff9b0) or the 0x500070
    reload ' ' the exact state on each exit path pending**).
  - **the adjustHorizontalMargins block (@0x4ffe4c)**: if
    ([sp+120] = clear != 0): res = adjustHorizontalMargins(clear);
    if (x48 < res): the IDENTITY store group (x48 = x48; x60 = s3;
    x64 = s0 — dead stores ' ' a source quirk); else: **adjust
    HorizontalMargins(clear) AGAIN** (@0x5002a8 ' ' the second call ' '
    the result discarded ' ' the source quirk documented).
  - **the final adjustFlow (@0x4ffe94)**: adjustFlow(&yQuery84, x44,
    x48, **[sp+124] ^ 1** — b = !the table flag!).
- **THE FLOATING-ITEM WALK (@0x4ffec0 ' ' PROVEN)**: s6 = x60 (the
  running LEFT x); s7 = x40 ' ' x64 (the running RIGHT x); for (item =
  list.first(); item; item = list.next()): **item→>m_y12 = yQuery +
  1 + x48** (@0x4fff44-0x4f0058); if (item→>isTable()):
  **verticalBreak(item→>m_y12, flow)** (@0x4fff78); **adjustFlow
  (&item→>m_y12, item→>m_w16, item→>m_h20, !isTable())**
  (@0x4fff8c-0x4fffd0 ' ' the 4-arg form on the ITEM); placement():
  **== 2 (RIGHT): s7 −= item→>m_w16; item→>m_x8 = s7**
  (@0x4ffff8-0x500008); **else (LEFT): item→>m_x8 = s6; s6 +=
  item→>m_w16** (@0x4ffedc-0x4ffee4); **registerFloatingItem(flow,
  item, placement() == 2)** (@0x4ffef8-0x50001c ' ' the 8cx bool).
  The walk exit ' ' the list teardown (the vptr + the gp-slot[644d9c]
  mystery + QGList D2) ' ' ~QFontMetrics ' ' return.
- **the verdict**: ~95% mapped; the implementation round's 3 flagged
  points: (1) the align==36 x56 formula's operand; (2) the s8 (x20)
  state on each exit path; (3) the [sp+132] flag's full lifecycle.
  Everything else PROVEN. The skeleton's makeLineLayout STUB stands
  (the layout path is statically dead in the gate).
- **Future**: makeLineLayout @0x4ff8f4 (2912 B — the implementation
  round ' ' the 3 flagged points above), drawLabel @0x50c020 (2332 B),
  drawLine @0x50c93c (6548 B), the DPI-scale path, the
  CRichTextIterator cluster, the table ctor's attribute mapping, the
  image-cache entry type, the [format+32] MEANING + m_item44's writer
  (makeTextFormat @0x4fb578), the parse family (the m_clear112
  writer!), the CTextEdit selection/draw cluster.


### 38bu. makeLineLayout IMPLEMENTED (8dl) → the 3 flagged points RESOLVED + the full transcription; the m_op52 → m_x52 retype; the formatter's last core stub gone; THE MARGIN ROLLBACK + the CURSOR-REWIND semantics discovered
- **FLAGGED POINT 1 (the align==36 operand) RESOLVED**: the 0x4ffe18
  DELAY-SLOT subu (a1−s0 = m_x40−m_rightMargin64 = avail) feeds
  0x5002d8 → **m_x56 = halved(avail − s8)** (the align-36 line
  width = half the remaining space); align==2 → m_x56 = avail −
  s8 (0x5002c8); else 0 (the 0x4ffe0c delay store → executes
  before the branch, overwritten by the align paths).
- **FLAGGED POINT 2 (the s8 state) RESOLVED**: s8 = **m_x20** →
  loaded at the entry (0x4ff9b0: `lw s8,20(s2)`) + **RELOADED at every
  save** (0x500070 via the 0x4ffd14/0x500118 v1 → the fresh m_x20
  after gotoNextItem's advance → gotoNextItem WRITES m_x20 (the
  item-width/text-width accumulation, 8dj)!); the exit reads the last
  save's s8. **THE CURSOR REWIND**: the exit's `if (m_x44 < s8 +
  m_x64)` block stores **m_x16 = x16p1** (the last save's x16−1) +
  m_x44 = s8 + m_x64 → the layout cursor returns to the last
  snapshot point. (The exit's a1/s0 = m_x40/m_rightMargin64: live
  from the line check OR reloaded @0x4ffdb0 → both INVARIANT during
  the loop: gotoNextItem writes only x16/x20/x32/x36.)
- **FLAGGED POINT 3 ([sp+132] lifecycle) RESOLVED**: init **1**
  (0x4ffaf0); re-set **1** at the ownLine '\n' path (0x500240, a3 = 1
  from the 0x500044 li); cleared at the **save block** on isBreakable
  (0x5000ac) + the **endCheck no-op** (0x4ffd98 → every path there
  has the flag == 0 already); it GATES the unconditional save at the
  line check (flag != 0 → save at every line check; flag == 0 →
  save only on isBreakable/'\n'/endCheck). The semantics: the flag =
  "snapshot even on non-breakable chars" → set at the entry + the
  ownLine breaks, cleared once a breakable char saves.
- **THE TRANSCRIPTION (crichtext.cpp, ~395 lines with the decode
  comment)**: the entry (m_x8 = m_x16 UNCONDITIONAL @0x4ff938 even on
  the pastEnd return; **the elem[0] default-font metrics** @0x4ff984'+mn+
  0x4ff9a0 → [m_rt0+60] = m_rich60.m_array0 → [array0+8] =
  elem[0].m_format8 → +8 = &format→>m_font8 → pastEnd false
  guarantees len >= 2; the vendor derefs WITHOUT a null guard →
  reproduced); the painter path overwrites with p->fontMetrics()
  (@0x4ff9f4-0x4ffa88); leading1 = metrics.leading(); m_x44 = 0; the
  local QList<CTextCustomItem> (sp+88); the accumulators s4/s5/s6 = 0;
  the Clear slot [sp+120] = 0; the table flag [sp+124] = 0; x16p1
  [sp+148] = x16; m_x12 = x16; s3 = prevIdx = x16. The main loop: the
  fixed-reference format-change detection (s3 updated ONLY on a
  change); **the painter path updates the font but NOT the leading
  (the vendor quirk → the 0x4ffb98/0x50013c leading() reads both
  hit the unchanged entry metrics)**; the null-painter path rebuilds
  + max-updates leading1; the per-iteration QChar reset (the raw 0/0 =
  QChar()); the item dispatch (placement != 0 → the floating list
  append; x16 == x8 && isTable → verticalBreak(m_yQuery84, m_flow4)
  + **m_ascent24 = item→>m_h20** + the table flag; ownLine → the
  three-way: placement != 0 → accumulate / **m_x8 < m_x16 →
  QChar = '\n' + flag = 1 → THE LINE CHECK DIRECTLY (the item NOT
  consumed!)** / else the forced break (s0 = 1)); the plain text →
  **QChar = d→>m_text12→>unicode[len−1]** (the LAST char;
  the sltu-guarded 0x5000ec block = dead defensive); **the accumulate
  cascade → the maxDesc update is gated on the maxAsc update TOO
  (the vendor quirk: maxDesc is NOT a true max → it tracks the
  descent of the max-ascent element only)**: `if (maxAscDesc < asc+
  desc) maxAscDesc = asc+desc; if (maxAsc < asc) { maxAsc = asc; if
  (maxDesc < desc) maxDesc = desc; }`; gotoNextItem; the break iff
  forceBreak || breakLine (QChar = '\n'; x16++; **Clear =
  item→>clearBehind()** → the vtable+24, the 8bs slot-6
  confusion stays resolved). The line check: **full → (m_x40 −
  m_x64) < m_x20**; the NOT-FULL/FULL → breakPending/isBreakable/
  '\n'/endCheck save-snapshot logic (the vendor's redundant DOUBLE
  isBreakable → the 0x4ffd54 routing + the 0x500078 block →
  collapses to the single semantic call; isBreakable is pure); the
  endCheck's **x16 == m_len8 → save** (0x500230 → reachability
  NOTE: inside the loop x16 <= len8−2 (pastEnd cuts at len8−1)
  → the equality looks UNREACHABLE via the normal advance →
  reproduced literally anyway). The save block: x16p1 = x16−1; s8
  = m_x20; isBreakable → flag = 0; savedS4/S5/S6 = s4/s5/s6.
  lineEndCheck: c != '\n' → loop; else exit.
- **THE EXIT REGION**: halfLead = (leading1 + (leading1>>31)) >> 1
  (the arithmetic floor-halving); a2 = savedAsc + halfLead; total =
  (savedDesc + halfLead) + (a2+1); if (savedAscDesc < total): m_x12 =
  x16p1, x48 = total else x48 = savedAscDesc; **m_x48 = x48** (the
  line height = max(savedAscDesc, total)); **m_x52 = a2** (THE
  m_op52 → **m_x52** RETYPE → the +52 typed model resolved:
  the line ascent+leading/2 component; the ctor + the gotoParagraph
  reset zero it). The align branches (above). The rewind (above).
  **THE adjustHorizontalMargins block**: if (Clear != 0): lmPre/
  rmPre/x48Pre saved; r = adjustHorizontalMargins(Clear); **if (r >=
  x48Pre): m_x48 = adjustHorizontalMargins(Clear) AGAIN** (0x5002a8
  → the second call, the result STORED → the vendor quirk);
  then **[f+60]/[f+64] RESTORED to lmPre/rmPre → THE MARGIN
  ROLLBACK (both paths: the adjustHorizontalMargins'
  m_leftMargin60/m_rightMargin64 writes are UNDONE; only the m_x48
  update survives)**; the 0x4ffe88 [f+48] store = an IDENTITY (omitted
  in the skeleton). **adjustFlow #2**: m_flow4→>adjustFlow(
  m_yQuery84, m_x44, m_x48, !tableFlag) → the result stored to
  the DEAD [sp+16] (never read; the skeleton's adjustFlow is void).
- **THE FLOATING-ITEM WALK**: leftX = **m_leftMargin60 (POST-
  ROLLBACK)**; rightX = m_x40 − m_x64; per item: **item→>m_y12 =
  m_yQuery84 + 1 + m_x48**; isTable → item→>verticalBreak(item'+
  ar+'>m_y12, m_flow4); **m_flow4→>adjustFlow(item→>m_y12, item'+
  ar+'>m_w16, item→>m_h20, !isTable())** (the twice-call idiom:
  isTable x2); placement() == 2 → rightX −= w16; item'+ar+
  '>m_x8 = rightX; else item→>m_x8 = leftX; leftX += w16;
  **registerFloatingItem(item, placement() == 2)** (placement x2).
  The teardown: the vendor's vptr restore + the gp-slot[644d9c] rld
  call + QGList::D2 + ~QFontMetrics = the skeleton's AUTOMATIC member
  destruction (del_item = FALSE → the QCollection default → the
  borrowed items are NOT deleted). The EH region @0x5002f0-0x500450
  NOT reproduced.
- **the gate**: exit 2, "decode bad" x1, output identical (the layout
  path stays STATICALLY DEAD → 8dc → no output change possible).
  Commit 47ed412b8 (opie-vendor noah-libs-work). **The formatter's
  LAST core stub is gone** → the 23 remaining stubs = the parse
  family (the word/tag/entity/plain parsers, makeTextFormat, the
  table-ctor attribute parse), the CTextTable/CTextImage draw+layout
  clusters (verticalBreak @0x4f09f8, realize @0x500770, the image
  realize @0x4f0f68...), the CTextLineBreak/CTextHorizontalLine draw,
  createKey, the CTextEdit selection/draw cluster.
- **Future**: drawLabel @0x50c020 (2332 B), drawLine @0x50c93c
  (6548 B), verticalBreak @0x4f09f8 (404 B → called by the now'+mn+
  live makeLineLayout), the DPI-scale path, the CRichTextIterator
  cluster, the table ctor's attribute mapping, the image-cache entry
  type, the [format+32] MEANING + m_item44's writer (makeTextFormat
  @0x4fb578), the parse family (the m_clear112 writer!), the
  CTextEdit selection/draw cluster.


### 38bx. CTextTable::verticalBreak IMPLEMENTED (8dm) → the table→s line-break against a flow; CRichText IS-A CTextParagraph resolves the flow() call; the QGListIterator-protected-ctor deviation; THE SECTION-NUMBERING NOTE (the prior session→s letters degenerated — 38bs/38bt/38bu/38bv duplicated — 38bx = the next free)
- **the decode (@0x4f09f8, 404 B, 103 inst)**: the ENTRY gate →
  **flow→m_x12 (the adjustFlow GRID) <= 0 ' ' RETURN** (@0x4f0a38
  blez). The vendor→s return value = GARBAGE on both paths (the
  blez path returns the grid value; the normal path the
  QGListIterator-D2 result) → both makeLineLayout call sites
  (@0x500208 table branch + @0x4fff78 walk) IGNORE it → the
  skeleton returns 0 (the int type UNVERIFIED, the callers discard).
- **THE CELL LOOP**: the vendor→s QGListIterator over m_cells28
  (@0x4f0a40) → **QGListIterator→s ctor is PROTECTED in
  qglist.h:216** (the vendor→s build evidently had it accessible
  — the skeleton uses the QList first()/next() pattern (the
  drawFloatingItems convention) → identical processing order: the
  vendor captures node→>data BEFORE the advance, the
  skeleton→s first()/next() AFTER → equivalent as long as the
  body doesn@AR+t restructure the list (adjustCells = the width
  redistribution). The loop-constant s5 = 1 (hoisted to the 0x4f0a5c
  delay slot) = the adjustFlow 5th arg (on the stack @16(sp) → the
  o32 5th-arg slot).
- **per cell**: **rect = cell→>geometry()** (@0x4f0a80-0x4f0a94
  → the vtable+28 = the QLayoutItem slot 7 (qabstractlayout.h:100
  — the 17-slot map: D1/D0/sizeHint/minimumSize/maximumSize/
  expanding/setGeometry/**geometry**/isEmpty/hasHeightForWidth/
  heightForWidth/invalidate/widget/iterator/layout/spacerItem/
  setAlignment) → the sret {x1,y1,x2,y2}; only **rect.top()**
  (= y1, [sret+4]) is used). **cf = cell→m_rich28→>flow()**
  (@0x4f0a98/0x4f0aa8 → CTextParagraph::flow() @0x4efc44 =
  `lw v0,120(a0); jr ra` → **VALID because CRichText IS-A
  CTextParagraph** (the skeleton→s class @crichtext.h:1788! →
  m_flow120). NOTE: the skeleton→s cell ctor is a STUB (m_rich28
  = 0 → the vendor→s new(156) + the 9-arg ctor NOT constructed)
  ' ' the call would NULL-deref on a skeleton-built cell →
  reproduced literally (the vendor has no guard; the path is
  reachable only via the statically-dead makeLineLayout). **sum = y
  + m_x84 + rect.top()** (@0x4f0aa4-ab4 → the local [sp+32]);
  **flow→>adjustFlow(sum, m_w16, m_cellspacing76*2 + cf→m_x8,
  true)** (@0x4f0ac8-0x4f0ae0 → sum UPDATES IN PLACE (the int&
  y)); **adjustCells(rect.top(), sum_after − sum_pre)** (@0x4f0ae4-
  b08 → the vendor→s a1 = ((y + m_x84 + y1) − m_x84) − y =
  y1 (the redundant double-subtraction → the result reproduced);
  a2 = the adjustFlow delta).
- **the teardown**: the QGListIterator D2 (@0x4f0b20) automatic in
  the skeleton; the EH region @0x4f0b5c-0x4f0b90 NOT reproduced.
- **the 38bu REPAIR (b1fb8ae)**: the a5214e2 append script→s
  string-concatenation bug left literal — '+ar+' —/+— '+mn+'
  —/double-quote artifacts (66+12+6+possessives) in the makeLineLayout
  section; replaced with the intended chars (the hunks verified
  confined to lines 6792-6911; the pre-existing 2811/4220
  `'+path+'`/`QString('')` texts = legitimate parse-family content,
  untouched).
- **the gate**: exit 2, "decode bad" x1, output identical. Commit
  d77c1c2a6 (opie-vendor noah-libs-work). **22 stubs remain**.
- **Future**: adjustCells @0x4f084c (428 B → verticalBreak→s
  callee), CTextTable::realize @0x500770 (484 B), the cell realize
  @0x500698 (216 B), the table draw @0x4fcf38 (4848 B), the image
  cluster (realize @0x4f0f68 / resize @0x4f15cc / draw @0x4f1ac0),
  drawLabel @0x50c020 (2332 B), drawLine @0x50c93c (6548 B), the DPI-
  scale path, the CRichTextIterator cluster, the table ctor→s
  attribute mapping, the image-cache entry type, the [format+32]
  MEANING + m_item44→s writer (makeTextFormat @0x4fb578), the
  parse family (the m_clear112 writer!), the CTextEdit selection/draw
  cluster.


### 38by. CTextTable::adjustCells + CTextTable::realize IMPLEMENTED (8dn) → the table layout cluster; the m_painter60 WRITER discovered (the 8cy "uninitialized" RESOLVED); the DPI-scale block→s FOUR-field round-to-nearest family (NOT reproduced — the SAME dependency as 8dh); the m_w16 = 0 tail CORRECTION
- **adjustCells @0x4f084c (428 B, 106 inst) — the vertical-break
  cell adjust** (the caller: verticalBreak @0x4f0afc →
  adjustCells(rect.top(), the adjustFlow delta)): the cell loop (the
  QGListIterator @0x4f0884 → the protected-ctor caveat, the QList
  first()/next() pattern; the vendor advances BEFORE the processing).
  Per cell: **rect = cell→>geometry()** (the vtable+28 = the
  QLayoutItem slot 7); **rect.top() >= top** (@0x4f08fc slt + the
  0x4f0900 beqz) ' ' **rect.moveBy(0, delta)** (@0x4f0998 → a1 =
  0, a2 = delta → the in-place member fn qrect.h:96) + setGeometry
  (the vtable+24); else **rect.bottom() >= top** (@0x4f0910/@0x4f0914)
  ' ' **rect.y2 = delta + rect.y2** (@0x4f0918-0x4f0920 → the
  direct [sret+12] write → the skeleton→s setBottom(delta +
  bottom()) — the vendor Qt setBottom = `y2 = (QCOORD)pos`
  qrect.h:209) + setGeometry; else SKIP (the cell entirely above the
  line). The changed flag s2 (set via the 0x4f093c bnez **DELAY
  SLOT** → every changed cell sets it, mid-loop included);
  post-loop: **if (s2): m_h20 += delta** (@0x4f094c-0x4f0958 → the
  table height absorbs the grid-snap delta). **NOTE: the two branches
  are behaviorally IDENTICAL** (moveBy(0,delta) = y2 += delta → the
  top unchanged) → the vendor→s different source forms for the
  below- vs straddling-line cells.
- **realize @0x500770 (484 B, 121 inst) — the table realize**:
  p == 0 ' ' the cell loop directly (@0x500794 beqz → 0x5008e8).
  Else: **m_painter60 = p** (@0x500798 → **THE m_painter60 WRITER**
  — the 8cy "vendor-uninitialized" RESOLVED: realize stores the
  painter; the cells→ painter() = [table+60] reads it back). **THE
  DPI-SCALE BLOCK** (@0x50079c-0x5008e4 — **NOT REPRODUCED** —
  the SAME family as CTextImage::realize @0x4f19cc + gotoParagraph
  8dh): device = [p+4]; **if ((lhu[device+8] & 0xf) != 3)**:
  QPaintDeviceMetrics(device); the device→s vtable+24 slot with
  a1 = **7** (the H-DPI metric) ' ' the **0x4EF550 helper** (= the
  div.d by the rodata 96.0 @0x5CFF68 — the SAME helper as 8dh;
  via the gp-slot[644730] = 0x4f0000 then the addiu −0xAB0) ' '
  scale = metric(7)/96.0; then the **FOUR round-to-nearest double
  multiplies** (@0x500804-0x5008cc → the cfc1/ctc1 rounding dance
  + cvt.w.d): **[76] = (int)(scale * [76])** (cellspacing), **[80] =
  (int)(scale * [80])** (border), **[92] = (int)(scale * [92])** (the
  +92 field → the table ctor→s attribute mapping PENDING),
  **[84] = (int)(scale * [84])** (m_x84). **NOTE: only ONE metric
  call (the 7 H-DPI → NO 8/V pair here → unlike gotoParagraph→s
  7+8).** The cell loop (@0x5008e8 → the QGList::first/next —
  NOT an iterator this time): **cell→>realize()** (@0x500908 →
  the NON-virtual direct call — _ZN14CTextTableCell7realizeEv →
  the cell→s realize @0x500698 = the skeleton STUB). **THE TAIL
  (@0x50093c → BOTH paths merge): m_w16 = 0** — the 8cy stub
  comment→s "overrides the base→s m_w16 = 0 with the table→s
  cell-width accumulation" **CORRECTED**: realize ZEROES m_w16; the
  accumulation would be the cells→-realize→s business (PENDING).
- **the gate**: exit 2, "decode bad" x1, output identical. Commit
  76afd6782 (opie-vendor noah-libs-work). **20 stubs remain**.
- **Future**: the cell realize @0x500698 (216 B → realize→s
  callee), the table draw @0x4fcf38 (4848 B), the image cluster
  (realize @0x4f0f68 / resize @0x4f15cc / draw @0x4f1ac0), drawLabel
  @0x50c020 (2332 B), drawLine @0x50c93c (6548 B), the DPI-scale path
  (the family now DECODED in three functions → gotoParagraph/
  CTextTable::realize/CTextImage::realize), the CRichTextIterator
  cluster, the table ctor→s attribute mapping (the +92 field!),
  the image-cache entry type, the [format+32] MEANING + m_item44→s
  writer (makeTextFormat @0x4fb578), the parse family (the m_clear112
  writer!), the CTextEdit selection/draw cluster.


### 38bz. CTextTableCell::realize IMPLEMENTED (8do) → the cell width realization — the TWO doLayout passes (32767 unconstrained ' ' m_w56 = flow→m_x4 + 6; 0 ' ' m_w60 = flow→m_x4) — the m_flag64 gate; the preferred-vs-minimum width pair CONFIRMED
- **the decode (@0x500698, 216 B, 54 inst, NON-virtual → the
  caller: CTextTable::realize @0x500908 — the 8dn chain)**:
  **if (m_flag64 != 0) ' ' RETURN** (@0x5006b8 lbu + bnez → the
  numeric 'width@39@ parsed → the computed widths must NOT
  overwrite it). Else the owned m_rich28 (CRichText) gets the TWO
  doLayout passes: **doLayout(painter(), 32767)** (@0x5006c8-e8 →
  the UNCONSTRAINED pass — 32767 = the "no width" sentinel —
  the m_w56 default); **m_w56 = m_rich28→>flow()→m_x4 + 6**
  (@0x5006f0-0x500714 → the natural width from the flow→s width
  tracker + the 6 constant (the cell margin/padding → the
  source-level meaning PENDING)); **doLayout(painter(), 0)** (@0x500724-
  34 → the SECOND pass — the minimal/natural-width query);
  **m_w60 = m_rich28→>flow()→m_x4** (@0x50073c-0x500758 → the
  flow() RE-called (the twice-call idiom) AFTER the second layout).
  **The semantics: m_w56 = the PREFERRED width (sizeHint→s max
  base), m_w60 = the MINIMUM width (minimumSize→s cap) — the
  8cy member map CONFIRMED.** The painter() re-call @0x500710 (the
  twice-call idiom → the skeleton re-calls per doLayout site).
- **the gate**: exit 2, "decode bad" x1, output identical. Commit
  db2b785af (opie-vendor noah-libs-work). **19 stubs remain**.
- **Future**: the image cluster (realize @0x4f0f68 (360 B —
  PARTIALLY DECODED 8cz) / resize @0x4f15cc (608 B) / draw @0x4f1ac0
  (1216 B)), the table draw @0x4fcf38 (4848 B), drawLabel @0x50c020
  (2332 B), drawLine @0x50c93c (6548 B), the DPI-scale path (the
  family DECODED in three functions), the CRichTextIterator cluster,
  the table ctor→s attribute mapping (the +92 field!), the
  image-cache entry type, the [format+32] MEANING + m_item44→s
  writer (makeTextFormat @0x4fb578), the parse family (the m_clear112
  writer!), the CTextEdit selection/draw cluster.


### 38ca. CTextImage::realize IMPLEMENTED (8dp) → THE DPI-FAMILY DEPENDENCIES RESOLVED → the block REPRODUCED (the 8dh/8dn skip rationale GONE); QPainter NOT polymorphic ' ' pdev@+4 = device(); the Pdm enum 7/8 = H/V DPI; the devFlags byte-cast; the table/image check-direction INCONSISTENCY
- **the dependency resolution (the round's core)**:
  - **Pdm enum = PdmWidth 1, PdmHeight 2, PdmWidthMM 3, PdmHeightMM 4,
    PdmNumColors 5, PdmDepth 6, PdmDpiX 7, PdmDpiY 8**
    (qpaintdevicemetrics.h:52-60) → the vendor's a1 = 7/8 =
    the H/V DPI metrics **CONFIRMED** (the 8dh "H/V DPI" reading holds).
  - **QPainter is NOT polymorphic** (no virtuals → the two
    "virtual" hits in qpainter.h are COMMENTS) ' ' the layout
    {flags@0, **pdev@4**, bg_col@8, ...} ' ' the vendor's **[p+4]
    device read = pdev = the PUBLIC QPainter::device()** (qpainter.h:
    69/383 — `return pdev;`).
  - The vendor's raw **vtable+24 calls = metric()** → the QWS
    vtable D1@0/D0@4/scanLine@8/bytesPerLine@12/graphicsContext@16/
    cmd@20/**metric@24** ✓ → and **QPaintDeviceMetrics::
    logicalDpiX()/logicalDpiY() = pdev->metric(PdmDpiX/Y)** →
    the PUBLIC API (metric() itself is PROTECTED → qpaintdevice.h:
    187/205 → the metrics class is the friend → the skeleton
    uses the public wrappers, never the raw vtable).
  - The 0x4EF550 helper = the plain **/96.0 double division** (the
    rodata 96.0 @0x5CFF68 — 8dh) → reproducible as `(double)metric
    / 96.0`.
- **the function (@0x4f0f68, 360 B, 90 inst)**: **m_w16 = m_w48**
  (@0x4f0f90-9c → the width restore — the **UNCONDITIONAL**
  store: the beqz's DELAY SLOT — it executes even on the p == 0
  return!). **if (p == 0) ' ' RETURN**. **THE DPI BLOCK**: device =
  p->device(); **if ((lhu[dev+8] & 0xf) == 3)** → the [dev+8]
  halfword = **devFlags** in the QWS QPaintDevice layout {vptr@0,
  HANDLE hd@4, **ushort devFlags@8**, ushort painters@10} (the 8cz
  "Depth1??" enum guess **REPLACED** → it is NOT a depth enum; the
  == 3 SEMANTICS PENDING; devFlags is PROTECTED + friend-restricted
  ' ' the **byte-cast read** (the isBreakable raw-byte idiom → the
  two byte loads = the LE lhu)): QPaintDeviceMetrics metrics(dev)
  (@0x4f0fa4/0x4f0fdc → the ctor INSIDE the == 3 branch);
  **scaleH = logicalDpiX()/96.0**; **m_w16 = (int)(scaleH * m_w16)**
  (@0x4f1024 mul.d + the cvt.w.d + the swc1 [img+16] → the
  round-to-nearest idiom — the cfc1/ctc1 flag dance — the SAME
  toolchain emits the same sequence for the (int) cast);
  **scaleV = logicalDpiY()/96.0**; **m_h20 = (int)(scaleV * m_h20)**
  (@0x4f10b0 swc1 [img+20]).
- **the vendor inconsistencies (reproduced literally)**: the image's
  check **== 3 ' ' scale** → the SAME direction as gotoParagraph
  (8dh) but the **OPPOSITE of CTextTable::realize (8dn: != 3 ' '
  scale)**; the image uses **BOTH metric(7)+metric(8)** → unlike
  the table's single-7.
- **the 8dn cross-reference fix**: "CTextImage::realize @0x4f19cc" '
  "@0x4f0f68" (0x4f19cc = CTextHorizontalLine::realize 244 B → the
  family's FOURTH member — gotoParagraph/table/image/hline).
- **the gate**: exit 2, "decode bad" x1, output identical (the image
  items need the parse family → fidelity-only, gate-unreachable).
  Commit 53ad81fe2 (opie-vendor noah-libs-work). **18 stubs remain**.
  The table-realize + gotoParagraph DPI blocks are now REPRODUCIBLE
  with the same technique (the +92 table member retype pending).
- **Future**: makeTextFormat @0x4fb578 (4968 B → the m_item44
  WRITER — the floating-item creation site!), the parse family
  (the m_clear112 writer!), the DPI retrofit (table + gotoParagraph),
  the draw cluster (table draw @0x4fcf38 4848 B, cell draw @0x50e518
  1192 B, image draw @0x4f1ac0 1216 B, image resize @0x4f15cc 608 B,
  hline draw @0x4f125c 632 B, hline realize @0x4f19cc 244 B), drawLabel
  @0x50c020 (2332 B), drawLine @0x50c93c (6548 B), the table ctor's
  attribute mapping (the +92 field!), the image-cache entry type, the
  CRichTextIterator cluster, the CTextEdit selection/draw cluster,
  createKey.


### 38cb. CTextHorizontalLine::realize IMPLEMENTED (8dq) → the DPI family FOURTH member reproduced (the V-DPI-ONLY metric(8) scale of the thickness); the makeTextFormat PRELIMINARY (sret! the m_item44 WRITER PROVEN → the unconditional [sret+44] = item delay-slot store; the lower_bound attrMap walk; NO +32 store here)
- **CTextHorizontalLine::realize @0x4f19cc (244 B, 61 inst) — the
  8dp technique**: p == 0 ' ' return; device = [p+4] = pdev (QPainter
  NOT polymorphic → {flags@0, pdev@4, ...}); **if ((lhu[dev+8] &
  0xf) == 3)** → the devFlags check — the == 3 ' ' scale
  direction = CTextImage::realize / gotoParagraph→s, the **OPPOSITE
  of CTextTable::realize→s (!= 3)**; QPaintDeviceMetrics metrics(dev)
  (the ctor INSIDE the branch); **scaleV = metric(8)/96.0** →
  **the V-DPI metric ONLY** (no 7 call → unlike the image→s
  7+8 pair); **m_h20 = (int)(scaleV * m_h20)** → **the line
  thickness (the 8da→s only class-specific data) scales with the
  V-DPI** (a vertical dimension → makes sense). The DPI family
  now: image → (8dp, 7+8), hline → (8dq, 8-only), table (8dn
  → NOT reproduced, the +92 member retype pending), gotoParagraph
  (8dh → NOT reproduced). The check-direction inconsistency
  reproduced literally.
- **makeTextFormat @0x4fb578 PRELIMINARY (the 8dr investigation
  round→s focus)**: the symbol = _ZNK15CTextCharFormat
  14makeTextFormatEPK15QStyleSheetItemRK4QMapI7QStringS4_EP15CText-
  CustomItem (4968 B, 1242 inst) @EM+ **RETURNS CTextCharFormat BY
  VALUE (SRET!)** @EM+ the entry copy-constructs the return from
  *this (the CTextCharFormat(CTextCharFormat const&) ctor @0x4fb5b4,
  a1 = this @AR+ the [sp+152] = [old_sp+16] = the o32 5th-arg slot =
  the item arg @AR+ the 4-arg model was WRONG @EM+ it→s a 4-arg
  + sret method); **[sret+44] = the item arg @AR+ UNCONDITIONAL (the
  0x4fb5d4 beqz→s DELAY SLOT @0x4fb5d8 @AR+ the ssItem == 0 path
  gets the +44 store too) @EM+ THE m_item44 WRITER PROVEN** (the 8dg
  discovery→s writer identified). The attrMap lookups = a
  **lower_bound walk** (the operator<(QString,QString) over the node
  chain @AR+ the node key @+20, the links @+0/@4 @EM+ the two advance
  paths use DIFFERENT links ([node+0] in the fall-through, [node+4]
  at 0x4fbce4 @AR+ the exact QMap node layout PENDING); the keys:
  "color"/"size"/"face"/"href" (the str@5d07a0-b8 group); the ssItem
  properties: name()/fontWeight/fontSize/fontFamily/color/styleSheet/
  logicalFontSize/logicalFontSizeStep (x2 sites each @AR+ the
  twice-call idiom or the paired branches); **NO +32 store in this
  function** @EM+ the [format+32] writer is ELSEWHERE (the 8dr/8ds
  question split). The value-application legs = the remaining PENDING
  (the scattered 0x4fbce4/0x4fbd5c/0x4fbd64/0x4fc1a4/0x4fbd34/0x4fbd2c/
  0x4fbd8c/0x4fbccc/0x4fbcb4 legs @AR+ the per-attribute value
  handling unmapped @AR+ the implementation round needs the full leg
  map). The hline draw @0x4f125c (632 B, 156 inst) = PARTIALLY SCANNED
  (the CTextOptions::erase rect {x8-i2, y12-i3, +w16-1, +h20-1} +
  the devFlags == 3 QPen path vs the qDrawShadeLine(p, x1-1, y+h/2,
  x2+1, y, cg, 1, (h20<0 ? h20+7 : h20)>>3, 0) path + the drawLine
  fallback @AR+ the QColorGroup vtable+24+8 QPen-color mystery + the
  [p+32] pen-copy source = the draw-cluster round).
- **the gate**: exit 2, "decode bad" x1, output identical. Commit
  f4a92a0fa (opie-vendor noah-libs-work). **17 stubs remain**.
- **Future**: the makeTextFormat investigation (8dr @AR+ the sret/
  +44/mechanism map above @AR+ the value legs), the parse family (the
  m_clear112 writer!), the DPI retrofit (table + gotoParagraph @AR+
  the +92 retype), the draw cluster (hline draw @0x4f125c, table draw
  @0x4fcf38 4848 B, cell draw @0x50e518 1192 B, image draw @0x4f1ac0
  1216 B, image resize @0x4f15cc 608 B @AR+ the CTextOptions::erase +
  the QColorGroup vtable mapping), drawLabel @0x50c020 (2332 B),
  drawLine @0x50c93c (6548 B), the table ctor→s attribute mapping
  (the +92 field!), the image-cache entry type, the CRichTextIterator
  cluster, the CTextEdit selection/draw cluster, createKey.


### 38cc. makeTextFormat INVESTIGATION (8dr — the 8cn/8co pattern — the value legs too tangled for a safe one-round implementation) @AR+ THE m_item44 WRITER PROVEN + the SRET signature + the QMap BST descent RESOLVED (the "two advance links" mystery = a red-black tree, not a list)
- **the signature (@0x4fb578, 4968 B, 1242 inst)**: _ZNK15CTextCharFormat
  14makeTextFormatEPK15QStyleSheetItemRK4QMapI7QStringS4_EP15CText-
  CustomItem @EM+ **RETURNS CTextCharFormat BY VALUE (SRET!)** @EM+
  the entry copy-constructs the return from *this (the
  CTextCharFormat(CTextCharFormat const&) ctor @0x4fb5b4, a1 = this);
  **[sp+152] = [old_sp+16] = the o32 5th-arg slot = the item arg**
  @EM+ the 4-arg model was WRONG @EM+ it→s a 4-arg + sret method
  (the derivation pattern: copy this ' ' apply overrides ' ' return).
- **THE m_item44 WRITER PROVEN**: **[sret+44] = the item arg @AR+
  UNCONDITIONAL** (the 0x4fb5d4 beqz→s DELAY SLOT @0x4fb5d8 @EM+
  the ssItem == 0 path gets the store too). The 8dg discovery→s
  writer identified @AR+ recorded in the m_item44 field comment
  (crichtext.h:295 — commit 65240c928).
- **THE QMap BST DESCENT RESOLVED** (the "two different advance
  links" mystery of the 38cb preliminary): QMap = a red-black TREE
  (qmap.h:47-82): the node {left@0, right@4, parent@8, color@12,
  **data@16, key@20**} for QMap<QString,QString> (the member order
  `T data; K key;` @EM+ data FIRST); [sh+8] = **the header sentinel**
  (the QMapPrivate ctor: header->color = Red marker, header->parent
  = 0, header->left = right = header when empty; else
  header->parent = the ROOT, header->left = minimum, header->right =
  maximum); the descent = the classic **lower_bound**: node-key <
  search-key ' ' **RIGHT** ([node+4] @EM+ the 0x4fbce4 leg); else
  candidate = node + **LEFT** ([node+0]); not-found: candidate ==
  header (the empty / all-greater case) OR search-key < candidate-key
  (the 0x4fbd5c leg); **the VALUE = [node+16] = node->data** (the
  QString attribute value).
- **the branch inventory**: the name() == "font" gate (@0x4fb654
  beqz ' ' the 0x4fb964 else-branch); the attr keys **"color"/
  "size"/"face"/"href"** (the str@5d07a0-b8 group @EM+ the lower_bound
  walk per key); the ssItem properties: name()/fontWeight/fontSize/
  fontFamily/color/styleSheet/logicalFontSize/logicalFontSizeStep
  (x2 sites each @EM+ the twice-call idiom or the paired branches);
  **NO +32 store in this function** @EM+ the [format+32] writer is
  ELSEWHERE (the 8dr/8ds question split).
- **PENDING (the 8ds implementation round)**: the value-application
  legs @EM+ the scattered 0x4fbce4/0x4fbd5c/0x4fbd64/0x4fc1a4/
  0x4fbd34/0x4fbd2c/0x4fbd8c/0x4fbccc/0x4fbcb4 web (incl. the odd
  DOUBLE "color" search at 0x4fc1a4 @EM+ the first search→s
  not-found-candidate-greater leg re-searches "color" @AR+ the
  value-use point unmapped @EM+ no direct [node+16] load found yet
  @EM+ the value read must go through a leg not yet traced) + the
  per-attribute value handling + the font construction
  (setPointSize/setFamily/setColor...) + the QString lifecycle
  (the inline ~QString idiom @EM+ refcount check + deleteSelf +
  the shared_null compare @0x4fc620/0x4fc630).
- **the gate**: exit 2, "decode bad" x1, output identical (the
  comment-only round). Commit 65240c928 (opie-vendor noah-libs-work).
  **17 stubs remain**.
- **Future**: the makeTextFormat implementation (8ds @AR+ the BST
  map above @AR+ the value legs), the parse family (the m_clear112
  writer!), the DPI retrofit (table + gotoParagraph @AR+ the +92
  retype), the draw cluster (hline draw @0x4f125c, table draw
  @0x4fcf38 4848 B, cell draw @0x50e518 1192 B, image draw @0x4f1ac0
  1216 B, image resize @0x4f15cc 608 B @AR+ the CTextOptions::erase +
  the QColorGroup vtable mapping), drawLabel @0x50c020 (2332 B),
  drawLine @0x50c93c (6548 B), the table ctor→s attribute mapping
  (the +92 field!), the image-cache entry type, the CRichTextIterator
  cluster, the CTextEdit selection/draw cluster, createKey.


### 38cd. CTextCharFormat::createKey IMPLEMENTED + WIRED into the ctor (8ds) @AR+ the QColor::pixel() equivalence; the makeTextFormat ADDENDUM @AR+ the value-leg pattern (operator= (s7, node+16) @AR+ found ' ' candidate→>data / not-found ' ' header→>data = the empty QString) + the ssItem property chain + the createKey-on-item linkage
- **createKey @0x4f938c (892 B, 216 inst) — IMPLEMENTED + WIRED
  (commit 877f60a39)**: the in-place QTextStream(&m_key20, **2**)
  (the write-mode literal; the vendor→s manual _ZTV12QTextOStream+8
  vptr stores post-ctor @0x4f93e4 + pre-D2 @0x4f961c = the
  skeleton→s automatic ctor/dtor @EM+ the same library) ' ' the
  13 operator<< calls: **pointSize "_" weight "_" underline italic
  str32 "_" str36 "_" <color pixel> family "_" (unsigned long)m_item44**
  (the missing separators: NO _ between underline|italic and
  color|family @EM+ the 8cg investigation confirmed). **The color
  part**: the rgbVal ([this+16] @AR+ QColor→s SECOND word
  {pix@0, rgbVal@4} @AR+ qcolor.h:146-147) < 0 = the DIRTY bit ' '
  **QColor::alloc()** (PUBLIC @AR+ qcolor.h:117; the return = the new
  pixel via the 0x4f9568 delay move) ELSE << pix ([this+12]) ' '
  **the sequence ' ' QColor::pixel()** (qcolor.h:176
  `(rgbVal & RGB_DIRTY) == 0 ? pix : alloc()` @EM+ the rgbVal < 0
  check ' ' the dirty-bit check @EM+ RGB_DIRTY = 0x80000000 = the
  sign bit) ' ' the skeleton uses the public **pixel()**. The
  family() QString temp (sret local sp+24 + the inline release
  @0x4f95d0-618) = the skeleton→s temp dtor. The RETURN: UNUSED by
  both callers (the epilogue sets no v0) ' ' void; the key LANDS in
  m_key20 via the stream.
- **THE CTOR WIRING**: the vendor calls createKey() @0x4fa050 as the
  ctor→s LAST call (after ALL fields @AR+ flags48 |= 1
  @0x4fa040-044 + item44 = 0 @0x4fa048 ' ' `move a0,s1` + the jalr
  @0x4fa050-058) ' ' the skeleton→s ctor body now calls it (the 8cs
  "the key remains shared_null" note OBSOLETE). Gate-unobservable
  (the key feeds the registerFormat interning @EM+ the gate never
  reaches it with differing formats).
- **THE makeTextFormat createKey-on-item LINKAGE**: @0x4fb91c ' '
  **if (item != 0): sret→>createKey(); return sret;** @EM+ the
  key→s final component IS the item pointer (the 8cs "family"
  component) ' ' the format-identity ' ' item binding CLOSED (when
  the item attaches via [sret+44], the key re-builds to include it).
- **THE makeTextFormat VALUE-LEG PATTERN (the 8dr continuation)**:
  the leg at 0x4fc004-0x4fc048 (+ the identical 0x4fc10c-0x4fc150
  "name" leg): after the descent ' ' **operator=(a0 = s7, a1 = s0+16)**
  @EM+ s7 = the sret FIELD target (s5+36 / s5+32 / ... per leg);
  **found ' ' s0 = candidate ' ' the field = candidate→>data (the
  [node+16] VALUE QString); not-found (head==candidate OR
  search-key < candidate-key) ' ' s0 = header ' ' the field =
  header→>data = the DEFAULT-CONSTRUCTED QString (the QMapPrivate
  ctor→s `header = new Node` ' ' data/key default-constructed ' '
  the EMPTY string)** @EM+ the not-found case assigns EMPTY, never
  garbage. The keys extend: **"color"/"size"/"face"/"href"/"name"**
  (str@5cf684!). The value-read sites: `addiu a1,s0,16` @0x4fbe30/
  0x4fc048/0x4fc150/0x4fc254/0x4fc350 (5 sites).
- **THE ssItem PROPERTY CHAIN (the name != "font" branch, @0x4fb964)**:
  **isAnchor() ' ' true ' ' the 0x4fbf90 anchor path**; else:
  **fontWeight() != -1 ' ' sret→m_font8.setWeight(fontWeight())**
  (@0x4fb984-0x4fb9d0 @EM+ the TWICE-call idiom: the check + the value
  re-call); **fontSize() != -1 ' ' setPointSize(fontSize())** (@0x4fb9d4-
  0x4fba1c @EM+ twice-call); **fontSize() == -1 ' ' the 0x4fc550
  logicalFontSize/logicalFontSizeStep path**; **fontFamily() len != 0
  ' ' setFamily(fontFamily())** (@0x4fbba20-0x4fbaac @EM+ the len =
  [data+12] check + the family release + the TWICE-call). The color()
  sites @0x4fbaf8/0x4fbb24 = the property chain→s color step
  (the handling = the next round→s leg trace).
- **the gate**: exit 2, "decode bad" x1, output identical. **16 stubs
  remain**. The makeTextFormat implementation (8dt) needs: the full
  leg map (the 0x4fbc00-0x4fc8e0 web) + the ssItem color/anchor/
  logicalFontSize handling + the per-attribute sret-field targets.
- **Future**: the makeTextFormat implementation (8dt @AR+ the value-leg
  pattern + the property chain above), the parse family (the m_clear112
  writer!), the DPI retrofit (table + gotoParagraph @AR+ the +92
  retype), the draw cluster (hline draw @0x4f125c, table draw
  @0x4fcf38, cell draw @0x50e518, image draw @0x4f1ac0, image resize
  @0x4f15cc @AR+ the CTextOptions::erase + the QColorGroup vtable
  mapping), drawLabel @0x50c020, drawLine @0x50c93c, the table
  ctor→s attribute mapping (the +92 field!), the image-cache entry
  type, the CRichTextIterator cluster, the CTextEdit selection/draw
  cluster.


### 38ce. CTextCharFormat::makeTextFormat IMPLEMENTED (8dt) @AR+ the vtable+64 = QStyleSheet::scaleFont RESOLVED via the vendor libqte vtable RELOCS; the '+'/'-' decimal-immediate trap (43/45, NOT 'C'/'E'); the m_flags48 &= -2 BIT-0 trap; the vendor qcolor.h operator== VARIANT (weaker DIRECT test)
- **makeTextFormat @0x4fb578 (4968 B, 1242 inst) — IMPLEMENTED
  (commit 6822fc3a8)**: the SRET shape (the entry copy ctor from
  *this @0x4fb5b4; [old_sp+16] = it; **[sret+44] = it UNCONDITIONAL**
  @AR+ the 0x4fb5d4 beqz DELAY SLOT @0x4fb5d8 @EM+ the m_item44
  writer). **The mangled signature matches the vendor BYTE-FOR-BYTE**
  (_ZNK15CTextCharFormat14makeTextFormatEPK15QStyleSheetItem
  RK4QMapI7QStringS4_EP15CTextCustomItem @AR+ nm on the built .o).
- **THE QMap DESCENT = QMapPrivate::find EXACTLY** (qmap.h:388-406:
  the `!(key(x) < k)` descent + the `y == header || k < key(y)` ' '
  the header return) @EM+ the 8dr manual-descent mystery CLOSED: the
  first-search GATE ' contains(k); the found-leg value reads
  ([node+16]) ' the const operator[] (find(k).data() @qmap.h:535-
  536); the not-found ' **header->data = the DEFAULT-CONSTRUCTED
  (EMPTY) QString** @EM+ the href/name legs' UNCONDITIONAL assigns
  (found ' value / not-found ' empty @AR+ the vendor's [header+16]
  legs @0x4fc03c/0x4fc144 ' the skeleton's attr["href"]/attr["name"]
  @EM+ identical). The found-leg RE-SEARCHES (0x4fc1a4/0x4fbd8c/
  0x4fc2b4) = the twice-call idiom on the opaque library calls '
  contains()+[] = the same two descents.
- **THE vtable+64 = QStyleSheet::scaleFont(QFont&, int) RESOLVED
  GROUND-TRUTH**: the vendor libqte-mt.so.2.3.10's _ZTV11QStyleSheet
  @0x532180 ' the .rel.dyn RELOCS give the slot map: D1@0, D0@4,
  event@8, eventFilter@12, metaObject@16, className@20, setName@24,
  insertChild@28, removeChild@32, **initMetaObject@36, timerEvent@
  40, childEvent@44, connectNotify@48, disconnectNotify@52,
  checkConnectArgs@56**, tag@60, **scaleFont@64**, error@68 @AR+ the
  repo qobject.h:151-159 (the initMetaObject/timerEvent/... block @AR+
  the first grep's head -10 had CUT them!) + qstylesheet.h:179-190
  match EXACTLY @EM+ the header layout == the vendor lib layout '
  the skeleton's PUBLIC scaleFont() call lands on the same slot.
  (The earlier "QObject has 9 virtuals" reading was the head -10
  truncation @EM+ repaired.) scaleFont itself (libqte @0x2e6874) =
  the table-driven logical-size scaling of font.pointSize() (the
  0..7 switch factors + the >= 8 formula; blez ' the 0x2e6978 path).
- **THE '+'/'-' DECIMAL-IMMEDIATE TRAP**: the size leg's first-QChar
  check @0x4fbeb8-4fbef0 compares `li v0,43` / `li v0,45` @EM+ objdump
  prints DECIMAL: 43 = '+' (0x2B), 45 = '-' (0x2D) @AR+ **NOT 'C'/'E'
  (67/69)** @EM+ the HTML RELATIVE font sizes ("+2"/"-1"): the raw
  QChar bytes (byte0 = rw, byte1 = cl; cl == 43/45 AND rw == 0 '
  the ADD path: n = toInt(value) + [s5+24] = current logical size;
  else PLAIN). The 8dr/8ds "the 'C'/'E' global-slot check" note is
  OBSOLETE @AR+ corrected here. **The len==0 leg loads the GOT slot
  0x64743C @AR+ statically 0, NO relocation in .rel.dyn (verified by
  parsing the table @AR+ a weak-undefined link artifact; the deref
  would fault @AR+ a LATENT VENDOR BUG, the path unreachable while
  the parser stores non-empty sizes)** @EM+ the skeleton guards with
  isEmpty() ' the PLAIN path = the only sane reading.
- **THE m_flags48 &= -2 BIT-0 TRAP**: the color-found leg's mask
  @0x4fc2a4 = `li v1,-2` = **0xFFFFFFFE ' clears BIT 0** @AR+ NOT
  ~2 = 0xFFFFFFFD (bit 1!) @EM+ the ctor's flags48 = 1 ' the leg
  clears the ctor's bit. Reproduced literally (`&= -2`).
- **THE VENDOR qcolor.h operator== VARIANT**: the tail's inline color
  comparison (0x4fbc1c-4fbca8) = the INLINED QColor::operator== '
  but the SECOND disjunct tests **rgbVal & RGB_DIRECT ONLY** (the
  0x4fbc70 `and v0,v0,a0` = ((ra|rb)&DIRECT)&ra = the ABSORPTION
  ra&DIRECT) @AR+ the repo qcolor.h:182-189 has (rgbVal & c.rgbVal
  & RGB_DIRECT) @AR+ **the vendor's build-time header was WEAKER
  here** (an a-side-DIRECT color with matching mask+pix compares
  EQUAL where the repo header says NOT equal) @EM+ the skeleton
  reproduces the VENDOR literally via the memcpy-overlay helpers
  (mtfColorWord/mtfColorEq @AR+ the raw words have NO public
  accessor: rgb() = rgbVal | ~RGB_MASK destroys the DIRECT bit,
  pixel() ALLOCATES when dirty; sizeof(QColor)==8 pinned by
  mtfColorSizeChk). The first disjunct + the isValid part + the
  mask legs match the repo header.
- **THE FULL ALGORITHM** (the crichtext.cpp comment block IS the
  decode): ssItem==0 ' the tail; name()=="font" (operator==(QString,
  const char*) @0x4fb5fc) ' the color/size/face legs; else isAnchor
  ' the href/name legs + **forceKey** (m_str32/m_str36 ARE createKey
  components ' 0x4fc1a0 li s2,1); then the SHARED property chain
  (fontWeight/fontSize != -1 ' setWeight/setPointSize; logicalFontSize
  != -1 ' m_field24 = it + setPointSize(m_pointSize28) + scaleFont;
  logicalFontSizeStep != 0 ' m_field24 += step + the pair; family
  len != 0 ' setFamily; color isValid ' operator=; definesFontItalic/
  Underline ' setItalic/setUnderline @AR+ the twice-call idiom
  throughout); the tail: **it != 0 ' createKey; else the font!=/
  forceKey/color!= checks ' createKey** (the three independent
  branches ' 0x4fbc0c/0x4fbc14/0x4fbc40-4fbca8 ' one createKey call).
  The setPointSize(m_pointSize28) before each scaleFont = the base
  reset (redundant on the fresh copy @AR+ scaleFont scales
  font.pointSize() @AR+ reproduced literally).
- **the gate**: exit 2, "decode bad" x1, output identical. **15
  stubs remain**.
- **Future**: the parse family (16 KB @AR+ the m_clear112 writer,
  the image alloc site, the cell-ctor 9-arg CRichText construction
  @AR+ the attrMap's ONLY writer @AR+ now decodable against the
  makeTextFormat leg map!), the draw cluster (hline draw @0x4f125c,
  table draw @0x4fcf38, cell draw @0x50e518, image draw @0x4f1ac0,
  image resize @0x4f15cc @AR+ the CTextOptions::erase + the
  QColorGroup vtable mapping), drawLabel @0x50c020, drawLine
  @0x50c93c, the DPI retrofit (table + gotoParagraph @AR+ the +92
  retype), the table ctor→s attribute mapping, the image-cache
  entry type, the CRichTextIterator cluster, the CTextEdit
  selection/draw cluster.


### 38cf. parseWord + parsePlainText IMPLEMENTED (8du) @AR+ **space_ @0x647EC0 = the __cxa_guard of parseWord's function-local static QString("/>")** (the 8bh identification corrected) @AR+ the init() guard-zeroing quirk @AR+ the &QChar::null slot FINAL resolution (the undefined-weak link artifact) @AR+ the b-gate asymmetry
- **parseWord @0x4f87dc (1632 B, 408 inst) — IMPLEMENTED (commit
  9bb9e87ce)**: the mangled name matches the vendor byte-for-byte
  (_ZN9CRichText9parseWordERK7QStringRibb). **The quote path**:
  source[pos]=='"' (the vendor's raw UNGUARDED read @0x4f8854-74 @EM+
  the skeleton's at() ' ' the QChar::null-on-OOB documented
  deviation) ' ' pos++ ' ' scan to the closing '"' appending ' '
  **eat(source, pos, '"')** (the real eat @0x4f8bd4 @AR+ the sticky
  semantics) ' ' **the tail DIRECTLY @0x4f8bfc (the b2 lower is
  SKIPPED on the quote path!)**. **The normal loop**: b1 gates the
  '>' + **hasPrefix(source, pos, "/>")** breaks (the XHTML
  empty-element gate @AR+ the strict-< quirk version @AR+ a "/>"
  ending exactly at the end is REJECTED); then '<'/'='/isSpace
  breaks; ** '&' ' ' ret += parseHTMLSpecialChar(source, pos) with
  NO pos++** (the callee advances @0x4f8b04); else append + pos++.
  **The b2 tail**: ret = ret.lower() (the SRET temp @sp+32 + the
  operator= @0x4f8c30). **The tail @0x4f8a18**: m_flag124 =
  m_flag124 && (pos <= len) @AR+ the **BYTE ops** (the lbu/sb @EM+
  the int only ever holds 0/1 ' ' equivalent).
- **SPACE_ = THE __cxa GUARD (the 8bh correction)**: the 0x4f8884
  `lb v0,32480(0x640000)` reads the byte @0x647EC0 ' ' **the
  skeleton's "space_" IS the guard object** of a FUNCTION-LOCAL
  `static QString = QString::fromLatin1("/>")` **@0x647EC8** (str@
  5d0714). The init path @0x4f8c04-0x4f8d20 = __cxa_guard_acquire +
  fromLatin1 + __cxa_guard_release + **the atexit destructor
  registration** (the 0x4f9354 thunk via the [gp-32684] slot).
  **CRichText::init @0x5149cc ZEROES the guard** (`sb zero,0(v1)` '
  v1 = [gp-30544] = **got[0x644F90] = 0x647EC0** @AR+ statically
  resolved, no reloc) ' ' the static RE-initializes per init() (the
  old QString leaks + another atexit entry @AR+ the vendor quirk '
  UNOBSERVABLE @AR+ the value stays "/>"). The skeleton uses a
  function-local static (its own compiler guard @AR+ the nm shows
  _ZGVZN9CRichText9parseWordE...stopMarker) ' ' the space_ reset
  cannot reach it (documented deviation; the skeleton's init still
  zeroes space_ = the memory-op mirror). The guard check hoists
  BEFORE the loop in the vendor (even an empty word initializes) '
  the skeleton's use-site guard skips that (unobservable).
- **parsePlainText @0x4f82a4 (1336 B, 334 inst) — IMPLEMENTED**
  (the mangled name byte-for-byte too). The '<' stop (the PURE '<'
  @AR+ cl==60&&rw==0 ' ' the sticky update + RETURN @0x4f85e4-0x4f86
  00; the non-pure '<' (rw!=0) falls into the isBreakable path).
  The **isBreakable(&c, pos<len-1)** dispatch (the global @0x4f835c
  @AR+ the brk arg = the signed slt): FALSE ' ' **the '&' path**
  (the pure '&' ' ' parseHTMLSpecialChar ' ' loop; else append +
  pos++ ' ' loop @AR+ **NEITHER checks b**). TRUE:
  - **the pure NBSP** (cl==160&&rw==0 @0x4f8390-3a4 ' ' 0x4f864c
    beqz rw) ' ' **the '&' path** (the NBSP appends as a plain
    char); the rw!=0 leg ' ' the wsm/isSpace path.
  - **WhiteSpacePre (1)** @0x4f865c: **' ' ' ' append QChar(0,0xA0)**
    (the NBSP temp @{sp+34/35} @AR+ **the `li v0,-96` = the cl byte
    0xA0**! @0x4f86c4); else append c.
  - **isSpace** ' ' **the whitespace-run collapse** (@0x4f83e0):
    the NBSP-aware run scan (pos advances through consecutive
    spaces, **STOPPING BEFORE a pure NBSP** @0x4f8444-47c or a
    non-space or the end) ' ' the separator: **NoWrap (2) ' ' NBSP**
    (@0x4f8718 @AR+ the NBSP prevents the line break); **else ' '**
    (@0x4f8490 @AR+ the operator+=(char) a1=32).
  - else ' ' append c (@0x4f8604).
  - **The shared exit @0x4f84a0**: pos++ (the DELAY-SLOT store ' '
    both b legs get it) ' ' **b != 0 ' ' RETURN; b == 0 ' ' loop**
    @AR+ **b gates ONLY the isBreakable-true append paths** (the
    '&' path + the !isBreakable append loop WITHOUT b @AR+ the
    vendor's asymmetry, reproduced literally).
  The tail (@0x4f857c @AR+ pos >= len): the same sticky update.
  **WhiteSpaceMode = {Normal=0, Pre=1, NoWrap=2}** (qstylesheet.h:
  113 @AR+ the vendor's raw s5 compares ' ' the enum names).
- **THE &QChar::null SLOT @0x64743C @AR+ FINAL RESOLUTION**: the VLE
  dynsym has **`U _ZN5QChar4nullE`** @AR+ **undefined WEAK** @AR+
  libqte-mt.so does NOT export it ' ' the linker left the GOT slot
  **0 with NO relocation** (verified: the raw .rel.dyn parse ' '
  zero hits at 0x64743C) ' ' qstring.h:502 `unicode() { return d ?
  d->unicode : &QChar::null; }` ' ' **every d==0 / empty fallback
  leg (eat, parseWord, parsePlainText, makeTextFormat's len==0)
  derefs NULL ' ' a LATENT VENDOR BUG (the link artifact; the paths
  are dead while the inputs are valid)**. The skeleton's guarded
  readings (at() ' ' QChar::null by value; the isEmpty guard ' '
  PLAIN) = **the source-intent semantics** (@QChar::null ' ' no
  match ' ' the default path) @AR+ documented per-site.
- **THE parseHTMLSpecialChar STUB WARNING (recorded in the header +
  the cpp)**: the stub does NOT advance pos ' ' the now-LIVE
  parseWord/parsePlainText '&' paths would **LOOP FOREVER** on a '&'
  input while it's a stub; the chain stays gate-dead only because
  **parse() itself is still a stub** (no live caller reaches these).
  **The 8dv round (parseHTMLSpecialChar) MUST land before parse().**
- **the gate**: exit 2, "decode bad" x1, output identical (the build
  verified fresh @AR+ the nm shows both symbols + the stopMarker
  guard). **13 stubs remain**.
- **Future**: **parseHTMLSpecialChar (8dv @AR+ the entity table
  tangle @AR+ the QMap<QCString,QChar> + the &#NNN; numeric form)**,
  then parseOpenTag @0x50757c (5168 B @AR+ the attrMap WRITER @AR+
  the makeTextFormat leg-map tells us the keys: color/size/face/
  href/name), parseTable @0x50f31c (5568 B), **parse @0x5108dc
  (16040 B @AR+ the m_clear112 writer @AR+ the last)**, the draw
  cluster, drawLabel/drawLine, the DPI retrofit, the CRichText-
  Iterator cluster, the CTextEdit selection/draw cluster.


### 38cg. parseHTMLSpecialChar IMPLEMENTED + the htmlMap 258-entry entity table (8dv) @AR+ **THE SOURCE FOUND: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp** @AR+ the strategy shift for the remaining parse/draw rounds (transcription + machine-verification instead of pure disassembly)
- **THE VENDOR QT SOURCE IS IN THE REPO**: vendor-src/qt-2.3.10/ = the
  COMPLETE vendor Qt tree (src/ included!) @EM+ qrichtext.cpp:1093-
  1124 = QRichText::parseHTMLSpecialChar @AR+ **the VLE binary's
  CRichText::parseHTMLSpecialChar compiles from THIS source** (the
  machine matches the source line for line @EM+ the 8bu "container
  tangle" was the QMap internals @AR+ resolved via the source). The
  skeleton transcribes the source VERBATIM (commit a099f1483):
  pos++ / recoverpos / the 4-condition loop (len @0x4f63a8, ';'
  cl==59 @0x4f63d8, !isSpace @0x4f63f8, **pos < recoverpos + 6 = the
  6-char name window** @0x4f6408-418) / the fail path (pos =
  recoverpos; return '&' @0x4f6884/0x4f688c) / the terminator consume
  @0x4f64f0 / the numeric path (s.length() > 1 && s[0]=='#' ' '
  s.mid(1).toInt(); **the "### hack for designer manual": num==151 ' '
  '-'** @0x4f69f0 @AR+ 151 = the em-dash (0x97 cp1252)!) / the map
  lookup (**THE TWO htmlMap() calls** = the 0x4f653c find + 0x4f671c
  end @0x4f6848 `beq s5, header#2` ' ' the found leg = the node data
  @node+16/17 @AR+ the 8dr node layout).
- **THE htmlMap() TABLE** (qrichtext.cpp:812-1091): html_map @0x647EEC
  + qt_cleanup_html_map + map_insert ("Avoid bloat from excessive
  inlining." @AR+ the outlined @0x4f3208, 453 inst) + **the 258-entry
  entity table (AElig 0x00c6 ' ' zwnj 0x200c) transcribed VERBATIM
  from the source lines 831-1088**. MACHINE-VERIFIED: the insert
  blocks @0x4f3a50+ match the source order (the li v0,IMM = the cl
  byte @AR+ the DECIMAL immediates per the 8dt lesson; the sb rw = 0
  or the hoisted li s2,3 for the Greek entries ' ' QChar(hex) ' '
  Alpha=0x391/Beta=0x392 confirmed); **all 258 names verified present
  in the built binary** (the python byte-scan: 0 missing). The
  symbols match the vendor: _Z7htmlMapv (T @AR+ the ONLY two callers =
  parseHTMLSpecialChar's find+end) + the parseHTMLSpecialChar mangled
  name; the statics local (mirroring the source).
- **THE QUIRK RESOLUTIONS (the headers ' ' the machine)**:
  - `s += doc.unicode()[pos]` = operator+=(char) via **QChar::latin1()
    = `rw ? 0 : cl`** (qstring.h:149) ' ' the machine's NUL-append
    for non-ASCII (rw!=0 ' ' 0 @0x4f643c-45c; rw==0 ' ' cl @0x4f68e8)
    @EM+ automatic via the source form.
  - s.length() = **the INLINE qstrlen(data())** (qcstring.h:280-281)
    ' ' the machine's strlen call @0x4f64f4; the vendor qcstring.h
    also #defines strlen' 'qstrlen (the QT_GENUINE_STR diff @122 ' '
    the repo has #if 0) @AR+ semantically identical for the non-null
    data (the data==0 leg ' ' the map path @0x4f64ec precedes).
  - s[0] = **QArray<char>::operator[](0)** (vendor qarray.h:96 ' ' the
    repo header IDENTICAL @AR+ the diff empty) ' ' QGArray::at(0) ' '
    the CHECK_RANGE len==0 ' ' msg_index(0) leg @0x4f6514-51c ' '
    **DEAD** (strlen >= 2 implies len >= 2) ' ' the skeleton (no
    CHECK_RANGE) = the same reachable behavior.
  - doc.unicode() = `d ? d->unicode : &QChar::null` (qstring.h:502) ' '
    the d==0 legs load the zero &QChar::null GOT slot (the §38ce
    latent-fault family @AR+ **the skeleton gets the identical
    undefined-weak artifact automatically** @AR+ same header, same
    unexported libqte symbol); the exit check @0x4f6488 re-reads
    source[pos] UNGUARDED (the pos==len OOB read is the SOURCE's own ' '
    transcribed literally @AR+ better than at(): the source form
    reproduces the OOB).
  - The non-const Iterator find()/end() ' ' the **DETACH** (the ref>=2
    copy dance @0x4f654c-660/0x4f672c-840 ' ' **DEAD** for the static
    map: its ref stays 1 ' ' the bnez always skips). The find descent
    @0x4f6688-718 = the QMap lower_bound (the strcmp(key,name) < 0 ' '
    RIGHT @0x4f691c ' ' the same !(key(x) < k) descent as
    makeTextFormat's ' ' the 8dt/38ce resolution applies).
- **THE STRATEGY SHIFT**: vendor-src = the full Qt source ' ' the
  remaining parse family (parseOpenTag 5168 B, parseTable 5568 B,
  parse 16040 B) + the draw cluster likely have SOURCES in
  qrichtext.cpp/related @AR+ the rounds become TRANSCRIPTION +
  machine-verification (the 8dv pattern) instead of pure-disassembly
  decode. The QRichText' ' CRichText naming delta + the vendor diffs
  (e.g. qcstring.h's QT_GENUINE_STR) = the verification targets.
- **the gate**: exit 2, "decode bad" x1, output identical. **12 stubs
  remain**.
- **Future**: the parse family remainder (parseOpenTag/parseTable/
  parse @AR+ **now via the vendor source** @AR+ the m_clear112 writer,
  the image alloc site, the cell-ctor 9-arg CRichText construction),
  the draw cluster (hline/table/cell/image draw + resize @AR+ the
  CTextOptions::erase + the QColorGroup vtable), drawLabel/drawLine,
  the DPI retrofit (table + gotoParagraph @AR+ the +92 retype), the
  table ctor→s attribute mapping, the image-cache entry type, the
  CRichTextIterator cluster, the CTextEdit selection/draw cluster.


### 38ch. parseOpenTag IMPLEMENTED (8dw) @AR+ THE SOURCE FOUND (vendor-src qrichtext.cpp:1218-1290) @AR+ **space_ = the STATIC bool member @0x647EC0 = parseWord's term-static guard @AR+ THE ALIASING explains the 8du re-init quirk** @AR+ valid = m_flag124 corroborated by the eatCloseTag source
- **parseOpenTag @0x50757c (5168 B, 1288 inst) — IMPLEMENTED (commit
  40afece2b)**: **THE SOURCE = vendor-src/qt-2.3.10/src/kernel/
  qrichtext.cpp:1218-1290** (QRichText::parseOpenTag) @AR+ transcribed
  VERBATIM (doc' 'source, attr' 'attrs, emptyTag' 'b, valid' '
  m_flag124). The machine matches the source at every spot-checked
  leg: the entry (*b = 0 @0x5075e8 + pos++ @0x5075e4 + the
  hasPrefix(doc,pos+1,'!') @0x5075cc ' ' the QChar temp {0,33} @sp+
  48/49); the "--" check (the QString temp @sp+56 + the hasPrefix#2
  @0x50762c ' ' str@5d085c); the comment scan's "-->" fromLatin1
  @0x508208 (the NON-static `QString pref` @AR+ the source's own);
  the '=' branch (the pos++ @0x5078e4 + **eatSpace(doc,pos) with the
  a3 = ZERO delay slot @0x5078fc ' ' the includeNbsp = FALSE default**
  @AR+ the skeleton's eatSpace declaration gains the vendor's default
  from qrichtext_p.h + value = parseWord(TRUE,FALSE) @0x507914 ' ' the
  stack args [sp+16]=1/[sp+20]=0 @0x507904-0c); **the TWO
  function-local statics: s_true @0x647ED8 = fromLatin1("true") (the
  guard pair @0x508314 + the atexit thunk) + term @0x647EDC =
  fromLatin1("/>") (the pair @0x508390 ' ' str@5d0714)** @AR+ the
  source's mid-function `static QString term/s_true`; the attr.insert
  **INLINED by the machine** (the QMapPrivateBase::rebalance @0x507f60
  + the operator< x3 + the new(12) node blocks @0x5079bc/ec/a60 ' '
  the skeleton's library attr.insert() = the same behavior); the
  error-recovery lookAhead scan (NO valid check @0x5084a8 ' ' the
  source's own); the terminators: the eat('/') @0x507d7c + eat('>')
  @0x507da8 (emptyTag) / the eat('>') @0x5081d0 (normal). The
  assignment-in-condition `!(emptyTag = hasPrefix(term))` transcribed
  verbatim.
- **THE MEMBER MAPPING (the source ' ' the skeleton)**: **valid =
  m_flag124** @AR+ **corroborated by the eatCloseTag source**
  (qrichtext.cpp:1305-1320: the warn1/warn2 "QText Warning: Document
  not valid" messages + `valid = valid && tag == open` + sheet_
  ' ' error() ' ' the 8bq implementation matches leg for leg) +
  sheet_ = m_ss136. The qrichtext_p.h member list: valid, contxt,
  base, sheet_, factory_, **static bool space_** @AR+ the parse-time
  flag (`space_ = !eatSpace(doc, pos)` in parse @526/687 @AR+ "for
  access during parsing only" @AR+ the init comment).
- **SPACE_ = THE GUARD @AR+ THE ALIASING (the 8du quirk EXPLAINED)**:
  the init's `space_ = FALSE` compiles to `sb zero,0(v1)` @0x5149cc '
  v1 = got[0x644F90] = **0x647EC0** @AR+ **the SAME ADDRESS as
  parseWord's term-static __cxa_guard** (the 8du discovery: the guard
  check @0x4f8884 + the guard_acquire @0x4f8c0c + the term QString
  @0x647EC8). **The vendor's space_ and the guard ARE the same
  byte** @EM+ every `space_ = FALSE/0` write (init + parse's
  `space_ = !eatSpace(...)` when the preceding eatSpace ate nothing)
  **re-arms parseWord's term guard** ' ' the next parseWord call
  re-initializes its term static (the old QString leaks + another
  atexit entry @AR+ the 8du "re-init per init" quirk @AR+ now
  EXPLAINED: not init-only @AR+ EVERY space_ = 0 write re-arms).
  The skeleton's separate function-local statics (stopMarker/term/
  s_true) do NOT alias @EM+ the documented deviation (the term VALUE
  stays "/>" either way @AR+ the leak/atexit accumulation
  unobservable). The skeleton's `static char space_` ' ' the vendor's
  `static bool space_` (the byte ops ' ' char ~ 1 B).
- **THE 8du CROSS-VALIDATION**: the parseWord/parsePlainText sources
  (qrichtext.cpp:1124-1216) match the 8du disassembly implementations
  EXACTLY (the 4-condition loop order, the term static, the '&' ' '
  parseHTMLSpecialChar with NO pos++, the justOneWord gate on the
  isBreakable-true paths ONLY, the run-collapse NBSP-aware scan, the
  valid = valid && pos <= len tails, the hasPrefix strict->= quirk,
  the eatSpace includeNbsp default) @AR+ **the disassembly decodes
  and the sources agree @AR+ mutual verification**.
- **THE STRATEGY (8cg) CONFIRMED**: the vendor-src tree = the
  transcription source; the rounds = transcribe + machine spot-check
  (the 8dv/8dw pattern). The remaining parse family: **parseTable
  @0x50f31c (5568 B; source qrichtext.cpp:721+)** + **parse @0x5108dc
  (16040 B; source qrichtext.cpp:522+)** @AR+ the m_clear112 writer +
  the image alloc site + the cell-ctor 9-arg CRichText construction
  live in parse/parseTable.
- **the gate**: exit 2, "decode bad" x1, output identical. **11 stubs
  remain**.
- **Future**: parseTable + parse (the source-driven rounds), the draw
  cluster (the source: QRichText::draw @qrichtext.cpp:1323+ @AR+ the
  CTextOptions::erase + the QColorGroup vtable), drawLabel/drawLine,
  the DPI retrofit (table + gotoParagraph @AR+ the +92 retype), the
  table ctor→s attribute mapping, the image-cache entry type, the
  CRichTextIterator cluster (the source: qrichtext_p.h:541+), the
  CTextEdit selection/draw cluster.


### 38ci. parseTable IMPLEMENTED (8dx) @AR+ the source-driven round #2 (vendor-src qrichtext.cpp:721-793 verbatim) @AR+ the Qt2 type-erased QList resolution @AR+ the cell accessors added @AR+ the item() const-overload binding
- **parseTable @0x50f31c (5568 B, 1392 inst) — IMPLEMENTED (commit
  5962ad0e0)**: **THE SOURCE = vendor-src qrichtext.cpp:721-793** ' '
  transcribed VERBATIM (doc' 'source, valid' 'm_flag124, contxt' '
  m_context128, factory_' 'm_factory140, sheet_' 'm_ss136). The
  mangled signature matches the vendor BYTE-FOR-BYTE
  (_ZN9CRichText10parseTableERK4QMapI7QStringS1_ERK15CTextCharFormat
  RKS1_Ri). The machine matches at every spot-checked leg: the
  attr["bgcolor"] const-operator[] descent + copy; the eatSpace
  **a3 = zero delay slot @0x50f534** (includeNbsp = FALSE @AR+ the
  8dw declaration default); the hasPrefix '<'/'/' checks; the
  parseCloseTag + the "table" compare (str@5d0894) ' ' **pos =
  beforePos + return table** (the rewind); the parseOpenTag
  @0x50f8c0; the "tr"/"td"/"th" compares (str@5d089c/a0/a4); the
  **qt_is_cell_in_use INLINED** (the QGList first/next walk
  @0x50fbe4/50fc58 + the RAW [cell+36] row / [cell+40] column /
  [cell+44] rowspan / [cell+48] colspan reads @0x50fbfc-50fc50); the
  **sheet_->item CONST overload @0x50fc8c** (_ZNK @AR+ the
  skeleton's m_ss136 is NON-const ' ' the call-site cast binds the
  const overload @AR+ the two overloads behaviorally identical ' '
  qstylesheet.cpp:1140-1152: the name.isNull() ' ' 0 guard + the
  styles[name]); the **makeTextFormat call @50fedc** (8dt ' ' the
  sret local + the CTextCharFormat D1 @50ff68 after the cell-ctor);
  the **new(68) + the 11-arg cell-ctor call @50ff04-0x50ff48** (the
  STUB ' ' the chain gate-dead via parse()); the colspan<2 slti +
  the QGList::append @50ff8c; the **col += colspan-1** @50ffa0-ffb8
  ([sp+212] arithmetic); the valid lbu loop guard @50f540.
- **THE Qt2 TYPE-ERASED QList RESOLVED**: the source's
  `QList<QTextTableCell> multicells` + `multicells.append(cell)`
  (a POINTER) + `QTextTableCell* c = cells.first()` ' ' the repo
  qlist.h: `QList<type> : public QGList` with **`type* first()` /
  `type* next()` / `append(const type*)`** @AR+ the Qt2 QList is
  TYPE-ERASED (the template type only casts the void* items) @AR+
  the source's QList<T> holds POINTERS (T = the pointee) @EM+ the
  skeleton compiles the source verbatim (QList<CTextTableCell> ' '
  append(cell) ' ' const CTextTableCell* ✓; first() ' '
  CTextTableCell* ✓).
- **THE CELL ACCESSORS ADDED** (qrichtext_p.h:511-514 ' ' PUBLIC
  inline): row()/column()/rowspan()/colspan() ' ' m_row36/
  m_col40/m_rowSpan44/m_colSpan48 @AR+ the machine's raw-read offsets
  [cell+36/40/44/48] ' ' the skeleton's field map ≡ (the 8cy cell
  layout). qt_is_cell_in_use (qrichtext.cpp:711-719) transcribed as
  the file-static helper.
- **THE DEPENDENCY STUBS (documented in the code)**: the CTextTable
  1-arg ctor (the 8cy field-init stub ' ' the attr parse pending =
  the "table ctor attribute mapping" item) + the **cell-ctor STUB**
  (the m_rich28 = 0 ' ' the vendor's new(156) + **the CRichText
  9-arg ctor @0x515188** pending). The parseTable source's cell-ctor
  call = the 11-arg mangled ctor (the header's 2091 "li a0,68"
  note ' ' **the cell = 68 bytes**).
- **THE eatSpace includeNbsp corner**: the source's condition
  `(includeNbsp || doc.unicode()[pos] != QChar(0x00a0U))` + **QChar::
  isSpace() = TRUE for NBSP** (qstring.cpp:11006: the cell 9-13 fast
  path + the category check ' ' U+00A0 = Zs ' ' Separator_Space) ' '
  the b=FALSE path: the source STOPS at NBSP; the skeleton consumes
  (the 8bg dominant-behavior choice); the machine uses the STALE s3
  (the dead li s3,160 @0x4f0c88 ' ' a THIRD behavior @AR+ the
  non-reproducible one) ' ' the corner stays documented-deviation
  (the '=' branch's eatSpace(FALSE) + an NBSP right after '=' ' '
  pathological input).
- **the gate**: exit 2, "decode bad" x1, output identical. **11 stubs
  remain** (parseTable was never declared ' ' a new implementation,
  not a stub removal).
- **Future**: **the CRichText 9-arg ctor @0x515188** (the source:
  QRichText's 9-arg ctor ' ' the cell-ctor's inner rich text ' '
  the m_clear112 writer?) @ ' ' **the cell-ctor @0x51548c** (the
  source: QTextTableCell ctor @qrichtext.cpp:3005+ @AR+ the
  attribute scan (colspan/rowspan/width%) + the new(156)) @ ' '
  **parse @0x5108dc** (16040 B @AR+ the source qrichtext.cpp:522-
  720 @AR+ the last parse family member), then the draw cluster
  (the source: QRichText::draw @qrichtext.cpp:1323+ @AR+ the
  CTextOptions::erase + the QColorGroup), drawLabel/drawLine, the
  DPI retrofit, the CRichTextIterator cluster (qrichtext_p.h:541+),
  the CTextEdit selection/draw cluster.


### 38cj. CRichText 9-arg ctor IMPLEMENTED (8dy) @AR+ **the new(4) QStyleSheetItem mystery SOLVED: QStyleSheetItem = the PIMPL handle {QStyleSheetItemData* d} — sizeof == 4** @AR+ the source-driven round #3 (vendor-src qrichtext.cpp:395-424) @AR+ keep_going = m_flag148 (the 6-arg TRUE / 9-arg FALSE)
- **CRichText::CRichText(attr, doc, pos, basestyle, fmt, context,
  margin, factory, sheet) @0x515188 (772 B, 193 inst) — IMPLEMENTED
  (commit fda3c3da1)**: **THE SOURCE = vendor-src qrichtext.cpp:395-
  424** @AR+ transcribed VERBATIM (contxt' 'm_context128, base' '
  m_item132, sheet_' 'm_ss136, factory_' 'm_factory140, keep_going' '
  m_flag148). **The mangled signature matches the vendor BYTE-FOR-
  BYTE** (_ZN9CRichTextC1ERK4QMapI7QStringS1_ERKS1_RiPK15QStyleSheet
  ItemRK15CTextCharFormatS6_iPK18QMimeSourceFactoryPK11QStyleSheet).
  The machine matches the source leg for leg: the new(32) collection
  + the CTextCharFormat(fmt) COPY TEMP @sp+32 (the D1 @0x51527c right
  after the base-ctor call ' ' the C++ temp lifetime) + the 5-arg
  base ctor @0x51525c (the skeleton's STUB ' ' the chain gate-dead) +
  the m_context128 null-init (the shared_null ref++ dance @0x51529c ' '
  the skeleton's QString member default = automatic) + **m_item132 =
  m_item76 (base = (QStyleSheetItem*)style @0x5152b4 ' ' the source's
  cast is for the const style member; the skeleton's m_item76 is
  already non-const)** + contxt = context + the factory_/sheet_
  ternaries (the null legs ' ' defaultFactory @0x5153a0 / defaultSheet
  @0x515384 ' ' the const_cast bridges per the 6-arg pattern) +
  setDisplayMode(DisplayBlock=0) + setMargin(MarginAll=4, margin) +
  **m_flag148 = FALSE (keep_going) @0x515310 (the sb zero ' ' the BYTE
  ' ' the char member; the 6-arg ctor sets TRUE @0x51782c ' ' the
  init branches: FALSE ' ' the single parse, TRUE ' ' the recovery
  loop)** + **init(source, pos) with the params flowing STRAIGHT in
  @0x515314 (NOT a local ' ' unlike the 6-arg's local state)** + the
  [this+136/140] zeroing tail. The EH region @0x5153c4+ NOT
  reproduced. THE ONLY CALLER: the cell-ctor @0x51555c (the new(156)).
- **THE new(4) QStyleSheetItem SOLVED**: **QStyleSheetItem = the
  PIMPL handle** @AR+ qstylesheet.h: `class QStyleSheetItem : public
  Qt { ... private: void init(); **QStyleSheetItemData* d**; }` @EM+
  **sizeof == 4** @AR+ the machine's new(4) @0x515220-0x51522c IS
  CORRECT (the accessors all delegate to d; the copy ctor is PUBLIC
  @qstylesheet.h:58; the class is non-polymorphic). The same for the
  6-arg ctor's new(4) (8bf). No layout hazard @AR+ the skeleton's
  new QStyleSheetItem(*basestyle) allocates the same 4 bytes.
- **THE MEMBER MAP CONFIRMED (the source ' ' the machine ' ' the
  skeleton)**: valid@+124 (m_flag124 @AR+ set by init), contxt@+128
  (m_context128), **base@+132 (m_item132 ' ' the skeleton already
  had it: "the +76 copy")**, sheet_@+136 (m_ss136), factory_@+140
  (m_factory140), **keep_going@+148 (m_flag148 ' ' the skeleton's
  "byte flag (= 1 ' ' the 6-arg ctor; init branches on it)" ' '
  IDENTIFIED: keep_going)** @AR+ the 9-arg FALSE / the 6-arg TRUE.
  sizeof(CRichText) == 156 == the vendor's new(156) (the cell-ctor's
  rich-text allocation) ' ' the skeleton's sizeof check ✓.
- **the gate**: exit 2, "decode bad" x1, output identical. **11 stubs
  remain**.
- **Future**: **the cell-ctor @0x51548c (3756 B @AR+ the source:
  QTextTableCell ctor @qrichtext.cpp:3005+ @AR+ the new(156) + the
  9-arg CRichText ctor call @0x51555c + the attribute scan
  (colspan/rowspan/width% @0x515580-94))**, then **parse @0x5108dc
  (16040 B @AR+ the source qrichtext.cpp:522-720 @AR+ the m_clear112
  writer @0x511110-38)**, then the draw cluster (QRichText::draw
  @qrichtext.cpp:1323+), drawLabel/drawLine, the DPI retrofit, the
  CRichTextIterator cluster (qrichtext_p.h:541+), the CTextEdit
  selection/draw cluster.


### 38ck. CTextTableCell 11-arg ctor IMPLEMENTED (8dz) @AR+ the parseTable dependency chain COMPLETED (parseTable ' ' cell ctor ' ' the 9-arg CRichText ctor ' ' init ' ' parse-STUB) @AR+ **+72 = cellpadding** (the skeleton's m_margin72 identified) @AR+ **the **/ COMMENT-TERMINATOR bug** (a new failure mode)
- **CTextTableCell's ctor @0x51548c (3756 B, 941 inst) — IMPLEMENTED
  (commits ad88e1907 + 152be0bd5 the header-comment follow-up)**:
  **THE SOURCE = vendor-src qrichtext.cpp:3005-3053** @AR+ transcribed
  VERBATIM. The member map: parent' 'm_table24, richtext' 'm_rich28,
  background' 'm_brush32, row_' 'm_row36, col_' 'm_col40, rowspan_' '
  m_rowSpan44, colspan_' 'm_colSpan48, stretch_' 'm_pct52, maxw' '
  m_w56, minw' 'm_w60, hasFixedWidth' 'm_flag64, geom' 'm_rect8. The
  machine matches the source leg for leg:
  - maxw = QWIDGETSIZE_MAX = **32767** (qwidget.h:882 @AR+ the li
    v0,32767 @0x5154d8); minw = 0; the init list ' ' the machine's
    @0x5154e0-515504 stores.
  - **richtext = new CRichText(attr, source2, state, ssItem, fmt1,
    context, table->m_margin72, &factory, ss)** @AR+ the new(156)
    @0x515508 + the 9-arg ctor @0x51555c (8dy) @AR+ **the margin arg =
    [table+72] = cellpadding** @0x51553c @AR+ **the QTextTable member
    map (qrichtext.cpp:96-118): layout/cells/painter/cachewidth/
    fixwidth/CELLPADDING@+72/cellspacing/border/outerborder/stretch/
    innerborder/place ' ' the skeleton's m_grid24/m_cells28/
    m_painter60/m_x64/m_x68/m_margin72/m_cellspacing76/m_border80/
    m_x84/m_x88/m_x92/m_placement96 @EM+ the skeleton's m_margin72
    IS cellpadding** (the 8cy naming was misleading; the map is
    right).
  - The colspan/rowspan attr overwrites (the contains gates + the
    operator[] descents + the toInt @AR+ 'colspan' str@5d08a8
    @0x515588-0x51570c, 'rowspan' str@5d08b0 @0x515774-0x5158f8).
  - The bgcolor leg: contains ' ' new QBrush(QColor(attr["bgcolor"]))
    (the QColor(QString) @0x515aec + the QBrush(QColor, SolidPattern
    default) @0x515b04/0x515b24 @AR+ qbrush.h:53).
  - The width leg: contains ' ' s = attr["width"] (the copy @0x515d1c)
    ' ' w = s.toInt(&b) (@0x515d78 @AR+ the bool temp @sp+48) ' ' b:
    maxw = minw = w + hasFixedWidth = 1 (@0x515da0-515dac @AR+ the sb
    byte ' ' the char member); !b: s = s.stripWhiteSpace() (@0x515f44)
    ' ' s.length() > 1 && s[len-1] == '%' (the sltiu <2 @0x515fc4) ' '
    stretch_ = s.left(len-1).toInt() (@0x51600c).
  - **parent->addCell(this)** @0x515df4-0x515e00 (the 8cy
    implementation @AR+ QGList::append + QGridLayout::addMultiCell
    (..., align=0) @AR+ the machine's direct stub call @0x4f0188; the
    skeleton's table class is all-public ' ' **no friend needed** (the
    source's `friend class QTextTableCell` @qrichtext.cpp:99 is for
    the private addCell; the skeleton's addCell is public).
- **THE CELL LAYOUT RESOLVED (the +4 word)**: QLayoutItem **has a
  member: `int align`** (qabstractlayout.h:91-92 `QLayoutItem(int
  alignment = 0) : align(alignment)` + :117 `protected: int align;`)
  ' ' the cell: vptr@0, **align@4 (= 0 @AR+ the machine's `sw zero,
  4(s4)` @0x5154dc ' ' the skeleton's base-ctor default automatic)**,
  **geom@+8..+23 = the QRect() default {0,0,-1,-1}** (qrect.h:53
  `QRect() { x1 = y1 = 0; x2 = y2 = -1; }` ' ' the machine's +8..+20
  stores @0x5154dc-ec ' ' the skeleton's m_rect8() member init '
  automatic), parent@24, richtext@28, background@32, row_@36,
  col_@40, rowspan_@44, colspan_@48, stretch_@52, maxw@56, minw@60,
  hasFixedWidth@64 ' ' **sizeof == 68 == the machine's new(68)**
  (parseTable's @0x515ff04-08) ' ' the skeleton's cell map ✓.
- **THE **/ COMMENT-TERMINATOR BUG (a new failure mode)**: the
  comment's `**cellpadding@+72**/cellspacing` @AR+ the `**/` contains
  `*/` ' ' **the comment CLOSED EARLY** ' ' the gcc stray-byte errors
  (`stray \342` + `missing terminating ' character` + `stray @`)
  @AR+ the same pattern twice (the m_margin72 line too) @AR+ fixed
  with spaces. **THE LESSON: never put `**bold**` immediately before
  a `/` inside a comment** (the `*/` sequence). The ≡' '‡ corruption
  (E2 89 81 ' ' E2 89 A1 in transit @AR+ cosmetic inside comments ' '
  gcc-irrelevant) noted.
- **THE DEPENDENCY CHAIN COMPLETED**: parseTable (8dx) ' ' the cell
  ctor (8dz) ' ' the 9-arg CRichText ctor (8dy) ' ' init (8bh) ' '
  **parse (STUB @AR+ the last parse-family member)**. The chain stays
  gate-dead via parse().
- **the gate**: exit 2, "decode bad" x1, output identical. **11 stubs
  remain**.
- **Future**: **parse @0x5108dc (16040 B @AR+ THE SOURCE: qrichtext.cpp
  :522-720 @AR+ the m_clear112 writer @0x511110-38 @AR+ the last)**;
  then the table ctor's attribute mapping (the +92 field — the
  qrichtext.cpp:130+ source); the draw cluster (QRichText::draw
  @qrichtext.cpp:1323+ @AR+ the cell draw @0x50e518 @AR+ the image
  draw/resize @AR+ the CTextOptions::erase + the QColorGroup);
  drawLabel @0x50c020 / drawLine @0x50c93c; the DPI retrofit (table +
  gotoParagraph @AR+ the +92 retype); the image-cache entry type; the
  CRichTextIterator cluster (qrichtext_p.h:541+ @AR+ the source); the
  CTextEdit selection/draw cluster.


### 38cl. parse IMPLEMENTED (8eA) @AR+ **THE PARSE FAMILY COMPLETE** @AR+ the source-driven round #4 (vendor-src qrichtext.cpp:522-708 @AR+ the 3 macros expanded) @AR+ the machine's parse RETURNS bool (the 8bh "void" note corrected @AR+ s0 = v0 @0x512a5c + beqz @0x512a74) @AR+ **the m_opaque8 → m_fmt8 REAL-member conversion** (the garbage-fmt hazard closed) @AR+ m_dict4 = coll + the 5-arg item/attr stores (the chain fixes)
- **parse @0x5108dc (16040 B, 4010 inst) — IMPLEMENTED (commit
  10d0e5692)**: **THE SOURCE = vendor-src qrichtext.cpp:522-708** @AR+
  transcribed VERBATIM with **the THREE MACROS EXPANDED**
  (qrichtext.cpp:480-505: ENSURE_ENDTOKEN = the DisplayBlock/
  DisplayListItem "\n" append; CLOSE_TAG = the eatSpace + recoverPos +
  the valid = (hasPrefix('<') && hasPrefix('/') && eatCloseTag) + the
  !valid rewind+return; PROVIDE_DUMMY = the child-tail dummy + the
  sibling-chain append). The member mapping: valid' 'm_flag124,
  current' 'par, curstyle' 'item, dummy' 'par2, doc' 'source, pos' '
  state, formats' 'm_dict4, **nullstyle' 'm_rootItem144 (the QRichText
  member @+144 @AR+ qrichtext_p.h:664 @AR+ AFTER factory_@+140, space_
  STATIC @AR+ the member order confirms the whole map)**, style' '
  m_item76, child/next/prev' 'm_firstChild84/m_nextSibling92/
  m_prevSibling88, text' 'm_rich60, attributes_' 'm_attr80, contxt' '
  m_context128, factory_' '*m_factory140, sheet_' 'm_ss136, id' '
  m_id108, **qt_text_paragraph_id' 's_paragraphId** (the 8bn
  file-static @AR+ the vendor's .bss @0x647EAC).
- **THE MACHINE MATCHES (the 4010-inst call inventory)**: space_ ×6,
  hasPrefix ×10, eatSpace ×8, eatCloseTag ×3 (the CLOSE_TAG ×2 + the
  block branch's SLOPPY copy @AR+ recover = TRUE instead of return
  TRUE @AR+ the source's own asymmetry), the CTextParagraph 4-arg ctor
  ×6 (PROVIDE_DUMMY ×3 + the table/block/text dummies) + the 5-arg ×1
  (the subparagraph), **the parse RECURSION ×2 @AR+ THE RETURN IS
  TESTED (s0 = v0 @0x512a5c + the fmt-temp D1 @0x512a60 + the beqz
  s0 @0x512a74) @AR+ parse RETURNS bool on the machine** (the 8bh
  "void return" note applied ONLY to the outer init call sites @AR+
  the declaration FLIPS to bool @AR+ **the mangled symbol carries
  RK15CTextCharFormat (the reference) vs the vendor's 15CTextCharFormat
  (by-value) @AR+ the 8bh reference-declaration choice KEPT (the
  data-flow-equivalent: the non-trivial by-value param ALSO arrives
  as a pointer; the copy-count difference is transparent @AR+ fmt is
  never modified)**), whiteSpaceMode ×4 (the twice-call ternaries),
  isAnchor/selfNesting/allowedInContext ×1, the item CONST overload
  (the call-site cast), ascii ×2 (the sprintf warning), displayMode
  ×14, eq ×4, operator+=(QChar) ×1 (the title branch), CTextLineBreak
  ×1, CTextParagraph D1 ×1 (the DisplayNone delete), the parse family
  ×1 each, makeTextFormat (8dt) + **the sheet_->tag vtable+60 call
  @0x510d5c** (the return cast to CTextCustomItem* @AR+ the vendor's
  app-local rename makes the libqte QTextCustomItem* layout-
  compatible), s_paragraphId (the reserved_id), the +80 attr write
  (attributes_), the +108 id write (dummy->id).
- **THE SUPPORT FIXES (the chain completions @AR+ all REQUIRED for a
  live parse)**:
  - **m_opaque8[52] ' ' CTextCharFormat m_fmt8 (the REAL member)** @
    the "size pending" comment predated 8cs; **the inert-copy
    deviation is OVER** @AR+ **the garbage-fmt hazard CLOSED** (init's
    `CTextCharFormat fmt = *(CTextCharFormat*)(m_opaque8)` was copying
    UNINITIALIZED bytes while parse was a stub @AR+ live parse would
    have fed garbage to makeTextFormat); the automatic construction
    (the 4-arg + 5-arg init lists: m_fmt8(fmt)) = the vendor's
    copy-ctor call @0x50a950; the destruction in ~CTextParagraph
    automatic; the crOffParaFmtChk (offsetof == 8) added; the init
    reads (×2) + the parse recursion arg ' ' m_fmt8.
  - **m_dict4 = coll (the 4-arg + 5-arg base ctors)** @AR+ the
    machine's [this+4] = coll store (@0x50a960 @AR+ 8bn PROVEN) @AR+
    the skeleton's `= 0` would hand parse's children a NULL coll ' '
    the rich-string insert's format registration would null-deref.
  - **the 5-arg ctor: the item + attr stores** (the stub dropped
    BOTH @AR+ parse's block branch reads subparagraph->m_item76->
    displayMode() immediately ' ' the uninitialized +76 would crash).
  - CTextRichString: **length()/isEmpty()/append()** (the vendor
    qrichtext_p.h:713-720 inline @AR+ append = insert(length(), c,
    fmt); isEmpty = len == 0).
  - CTextCustomItem: **placeInline()** (qrichtext_p.h:183-185 @AR+
    placement() == PlaceInline = 0 @AR+ the enum {PlaceInline=0,
    PlaceLeft, PlaceRight}).
  - makeTextFormat: **the 3rd-arg default (= 0)** (qrichtext_p.h:
    105-106 @AR+ the 2-arg form in the table/block/container branches).
- **THE GATE: exit 2, "decode bad" ×1, output identical @AR+ parse
  LIVE** @AR+ the parse path is gate-unreachable (the 8dc dead-layout
  finding) @AR+ the transcription is fidelity-only, machine-verified
  against the source + the call inventory.
- **THE PARSE FAMILY IS COMPLETE**: parse + parseOpenTag +
  parseCloseTag + eatCloseTag + parseWord + parsePlainText +
  parseHTMLSpecialChar + parseTable + the htmlMap 258-entry table +
  the cell ctor + the 9-arg CRichText ctor + the base ctors + the
  support cluster (eat/lookAhead/hasPrefix×2/eatSpace) + the 9
  QLayoutItem overrides. **10 stubs remain** @AR+ all DRAW-cluster or
  beyond.
- **Future**: the draw cluster (the source: QRichText::draw
  @qrichtext.cpp:1323+ @AR+ the table draw @0x4fcf38 4848 B @AR+ the
  cell draw @0x50e518 1192 B @AR+ the image draw @0x4f1ac0 1216 B @AR+
  the image resize @0x4f15cc 608 B @AR+ the hline draw @0x4f125c @AR+
  the CTextOptions::erase + the QColorGroup vtable mapping), drawLabel
  @0x50c020, drawLine @0x50c93c, the table ctor's attribute mapping
  (the +92 field @AR+ the source qrichtext.cpp:130+), the DPI retrofit
  (table + gotoParagraph @AR+ the +92 retype), the image-cache entry
  type, the CRichTextIterator cluster (qrichtext_p.h:541+ @AR+ the
  source), the CTextEdit selection/draw cluster.


### 38cm. CTextTable ctor IMPLEMENTED + the realize DPI retrofit (8dB) @AR+ **THE TABLE CLUSTER COMPLETE** @AR+ the member identifications ALL resolved (cellpadding@+72, innerborder@+92, outerborder@+84, stretch@+88, fixwidth@+68, cachewidth@+64, place@+96) @AR+ **align: 1 = LEFT / 2 = RIGHT RESOLVED** @AR+ the DPI direction inconsistency SOURCE-CONFIRMED (the table != Printer(3), image/hline == 3)
- **CTextTable ctor @0x4fcf38 (4848 B) — IMPLEMENTED (commit
  b7d855ca0)**: **THE SOURCE = vendor-src qrichtext.cpp:2812-2857** @
    transcribed VERBATIM. **The member identifications COMPLETE** (the
    8cy m_xNN placeholders ' ' the source names): m_cellspacing76 =
    **cellspacing** (2 default, 'cellspacing' toInt, **+= 2 on the
    border path**, the grid's space arg), **m_margin72 = cellpadding**
    (1 default, 'cellpadding' toInt @AR+ **the 8dz +72 identification
    CONFIRMED**), m_border80 = **border** ('true' ' ' 1 / toInt),
    **m_x92 = innerborder** (default 1, **NO attr scan**), **m_x84 =
    outerborder** (= the ADJUSTED cellspacing + border @AR+
    **UNCONDITIONAL in the source** @AR+ the machine writes +84 ONLY
    on the border path (8cy) @AR+ the skeleton's defensive zero + the
    source's store cover it), **m_x68 = fixwidth** (the width
    toInt(&b) b-path), **m_x88 = stretch** (the width % path ' '
    stripWhiteSpace + left().toInt()), **m_x64 = cachewidth** (the
    LAST store = 0 @AR+ the 8cy "align==1 path" note SUPERSEDED),
    **m_placement96 = place** (PlaceInline=0 / PlaceLeft=1 ("align" ==
    "left") / PlaceRight=2 ("right") @AR+ **the 8cy "1 = LEFT??"
    RESOLVED**).
  - The grid: **new QGridLayout(1, 1, cellspacing)** @AR+ the 3rd arg =
    the ADJUSTED cellspacing (the machine: [this+76] read @0x4fd4ec
    after the += 2 @0x4fd4b4-c0 ' ' the source order; the qlayout.h:59
    4th param = name = 0 default ' ' the stub's (1,1,2,0) ' ' the
    source's 3-arg form).
  - The machine's parse reordering through the sp+40..88 locals ' '
    the stores land at the same points (behaviorally identical; the
    source order transcribed). The 8cy attribute-scan map corroborated:
    'cellspacing' @0x4fcfe4, 'border' x3 ('true' @0x4fdae4 / toInt
    @0x4fdeb0), 'align' x2 (1 @0x4fd87c / 2 @0x4fdc64), 'width' x2,
    'cellpadding' x2. The base/custom-item inits kept (the 8cy
    machine-proven: m_flag4=1, m_x8=0, m_y12=0, m_w16=-1, m_h20=0).
- **THE REALIZE DPI BLOCK RETROFITTED** (qrichtext.cpp:3266-3274 @AR+
  the 8dn "NOT REPRODUCED" placeholder ' ' IMPLEMENTED): the source
  `if (p && p->device()->devType() != QInternal::Printer)` ' ' the
  QPaintDeviceMetrics + scale_factor(logicalDpiX()) (the **v/96 helper
  @qrichtext.cpp:119-122** ' ' the 0x4EF550 div.d, 8dp) scaling
  **cellspacing/border/innerborder/outerborder** (the four int
  members @AR+ m_cellspacing76/m_border80/m_x92/m_x84). **THE DIRECTION
  SOURCE-CONFIRMED: != Printer(3) ' ' SCALE** @AR+ the table's
  == 3-EXCLUDED check vs the image/hline == 3 check @AR+ **the 8dp/8dq
  "inconsistency" is REAL and the source confirms both directions**
  (the table != Printer; image/hline == 3 ' ' their own source legs
  pending the draw/realize rounds). QInternal::Printer = **0x03**
  (src/kernel/qnamespace.h:626 ' ' class Q_EXPORT QInternal, the
  PaintDeviceFlags enum {UndefinedDevice=0, Widget=1, Pixmap=2,
  Printer=3, Picture=4, System=5, DeviceTypeMask=0xf, ExternalDevice=
  0x10} @AR+ **QInternal is NOT in the public include tree** ' ' the
  8dp/8dq devFlags byte-cast idiom stays ((devBytes[8] |
  devBytes[9]<<8) & 0xf) != 3). logicalDpiX = the metric(7) call (the
  PdmDpiX=7 family, 8dp).
- **THE TABLE CLUSTER IS COMPLETE**: ctor (8dB) + realize (8dn + the
  8dB DPI) + adjustCells (8dn) + verticalBreak (8dm) + the 9 QLayoutItem
  overrides (8cy) + addCell (8cy) + the cell-ctor integration (8dz).
  **The DPI retrofit: table DONE ' ' gotoParagraph (8dh) remains.**
- **the gate**: exit 2, "decode bad" x1, output identical. **10 stubs
  remain**.
- **Future**: the draw cluster @AR+ **the sources exist** (QRichText::
  draw @qrichtext.cpp:1323+, QTextTable::draw, QTextTableCell::draw,
  QTextOptions::erase @qrichtext.cpp:~127 @AR+ the skeleton's
  CTextOptions), drawLabel/drawLine, the gotoParagraph DPI retrofit
  (8dh), the image-cache entry type, the CRichTextIterator cluster
  (qrichtext_p.h:541+ @AR+ the source), the CTextEdit selection/draw
  cluster.


### 38cn. CRichText::draw IMPLEMENTED + CTextOptions/CQtTriple completed (8dC) @AR+ the draw-cluster core @AR+ **QtTriple ' ' CQtTriple (the app-build rename confirmed by the machine symbols)** @AR+ the CQtTriple default ctor {-1,-1,-1} (the selstart/selend init @AR+ NOT garbage) @AR+ drawLine/drawLabel DECLARED+STUBBED (the sources FOUND @AR+ 8dD/8dE)
- **CRichText::draw @0x50e2d0 (584 B, 146 inst) — IMPLEMENTED (commit
  df78602d5)**: **THE SOURCE = vendor-src qrichtext.cpp:1321-1340** @
    transcribed verbatim (non-virtual; the formatter's paragraph ' '
    tc.m_rt0). **The machine matches call-for-call**: the formatter ctor
    @0x50e310 + gotoParagraph @0x50e358 + makeLineLayout @0x50e390 +
    lineGeometry @0x50e3a8 (const) + the geom clip test + drawLine
    @0x50e41c + gotoNextLine @0x50e374 (the do-while) + nextInDocument
    @0x50e440 + flow() @0x50e45c (_ZNK) + drawFloatingItems @0x50e4bc.
- **CQtTriple COMPLETED**: the 8de minimal struct **MOVED UP** (the
  CTextOptions needs it first) + **EXTENDED with the vendor's default
  ctor {-1,-1,-1}** (qrichtext_p.h:80 ' ' selstart/selend default-init
  to {-1,-1,-1} ' ' **NOT garbage** @AR+ the earlier "uninitialized"
  note CORRECTED; position()'s `CQtTriple t;` + member assigns stay
  compatible). **THE RENAME CONFIRMED: QtTriple ' ' CQtTriple** @AR+
  the machine symbols (_ZgeRK9CQtTripleS1_ / _Zlt... / _ZNK12CText-
  Options11inSelectionERK9CQtTriple). The operators != @0x4ef7a4 (72 B)
  / < @0x4ef7ec (76 B) / >= @0x4ef838 (76 B) IMPLEMENTED externally
  (the mangled-name match ' ' **the lexicographic a' 'b' 'c order
  MACHINE-VERIFIED** @AR+ the @0x4ef7ec dump shows the a-then-b chain
  ' ' the source :1384-1408; the ==/> inlined/eliminated @AR+ no
  machine symbols).
- **CTextOptions COMPLETED** (qrichtext_p.h:151-168): paper@+0
  (const QBrush*), linkColor@+4 (QColor 8 B), linkUnderline@+12,
  offsetx@+16, offsety@+20, selstart@+24 (a/b/c), selend@+36 @AR+
  **sizeof 48** (the machine's inSelection reads confirm: [this+24]/
  [this+28] + the `sw zero,32(sp)` delay = the t.c := 0 + &selend =
  this+36). **erase IMPLEMENTED** (:125-137 @AR+ the !paper guard +
  the devType == Printer guard via the 8dp devFlags byte-cast idiom
  ((devBytes[8]|devBytes[9]<<8)&0xf) == 3 (QInternal::Printer = 0x03
  @AR+ NOT in the public include tree) + the paper->pixmap() ' '
  drawTiledPixmap(r, pixmap, QPoint(x+offsetx, y+offsety)) / fillRect
  (r, *paper) legs; QBrush::pixmap() = the public inline qbrush.h:63).
  **inSelection IMPLEMENTED** (@0x4ef884 @AR+ :139-143 @AR+ t =
  selstart; t.m_c = 0; (pos >= t) && (pos < selend) @AR+ the machine's
  stack-build + the operator>= then < short-circuit ' ' the v1 = 0
  delay @0x4ef8e4 ' ' ≡).
- **drawLine + drawLabel DECLARED + STUBBED** @AR+ **THE SOURCES
  FOUND**: drawLine @0x50c93c (6548 B) = qrichtext.cpp:2120-2400+ @AR+
  the line renderer (the gotoLineStart/pastEndOfLine gates, the
  lmargin/rmargin/height clip rect, the format()->customItem()->
  noErase() clip mode, the isPrint devType, to.erase, the first==0
  label-margin walk (drawLabel chain + labelMargin + margin(MarginLeft)),
  the per-char loop (current <= last && (fmt = format())) with the
  anchor/link-color pens (depth() > 1 || Printer), the selection
  highlight (to.inSelection(position()) + the selstart.c/selend.c
  partial widths + the custom placeInline realize/width), the custom
  draws (xpos/ypos = gx+currentx / gy+base-h), the char draws);
  drawLabel @0x50c020 (2332 B) = :2044-2118 @AR+ the list-item label
  renderer (the parent/DisplayListItem gates, to.erase + region
  subtract, the listStyle switch (the decimal/lower-alpha/upper-alpha
  labels @AR+ numberOfSubParagraph(par, TRUE) + setNum/fromLatin1(".
  ") @AR+ the SQUARE/CIRCLE/DISC bullets @AR+ size = lineSpacing()/3
  capped at 12*xscale), the font swap (parent->format.font())). The
  full decodes = **8dD/8dE** @AR+ the dependency inventories in the
  header comments (the formatter cursor members first/current/last/
  currentx/xpos + position() + the RichString items / the **xscale+base
  members** + **listStyle/numberOfSubParagraph** + the ListStyle enum
  + the CTextCharFormat accessors @AR+ all PENDING in the skeleton).
- The draw family symbols all present + mangled-matched: CRichText::
  draw, CRichTextFormatter::drawLine/drawLabel, CTextTable::draw,
  **CTextTableCell::draw (the QPainter-LESS form ' ' the cell's
  painter() member)** @ ' ' CTextImage::draw, **CTextLineBreak::draw
  (W ' ' WEAK ' ' ≡ the vendor's W)**.
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: **8dD: drawLine** (the 6548 B line renderer @AR+ the
  formatter cursor member map + position() integration + the RichString
  item access), **8dE: drawLabel** (+ the xscale/base members +
  listStyle/numberOfSubParagraph + the ListStyle enum), then the cell/
  table/image/hline draws (the sources: QTextTableCell::draw,
  QTextTable::draw, QTextImageControl, the hline @0x4f125c), the
  gotoParagraph DPI retrofit, the image-cache entry type, the
  CRichTextIterator cluster (goTo @0x501e1c ' ' the CQtTriple family
  mapped), the CTextEdit selection/draw cluster.


### 38co. drawLine IMPLEMENTED (8dD) @AR+ **m_flag4 = the QShared count RESOLVED** (the custom-item layout {vptr@0, count@4, xpos@8, ypos@12, width@16, height@20} ' ' the machine's table-ctor +16 = **-1** ' ' width(-1) @AR+ qrichtext_p.h:172-174) @AR+ **format() = formatAt(current) NOT formatinuse** @AR+ **PdmDepth = 6 corroborated** (the metric(6) call) @AR+ the useLinkColor = m_flags48 bit 0 (the 8dt &= -2 CLEARS linkColor)
- **CRichTextFormatter::drawLine @0x50c93c (6548 B, 1637 inst) —
  IMPLEMENTED (commit c35e1effb)**: **THE SOURCE = vendor-src
  qrichtext.cpp:2120-2312** @AR+ transcribed verbatim (the inactive
  #ifdef blocks KEPT @AR+ QT_KEYPAD_MODE's selection-API refs left as
  documented placeholders). The member map: paragraph' 'm_rt0,
  first' 'm_x8, last' 'm_x12, current' 'm_x16, currentx' 'm_x20,
  width' 'm_x40, widthUsed' 'm_x44, height' 'm_x48, base' 'm_x52,
  lmargin' 'm_leftMargin60, rmargin' 'm_rightMargin64, y()' '
  m_yQuery84, format()' 'm_rich60.formatAt(m_x16), items[current].
  width' 'm_rich60.widthAt(m_x16) (the 30-bit signed bitfield ' '
  (word<<2)>>2 ' ' the 8ch shift math), **the custom members xpos' '
  m_x8, ypos' 'm_y12, width' 'm_w16, height' 'm_h20**.
- **THE m_flag4 MEANING RESOLVED (the 8cy "PENDING")**: +4 = **the
  QShared count** @AR+ the source: QTextCustomItem : QShared +
  QShared() {count = 1} (qshared.h:46-52) ' ' the machine's table-ctor
  `li v0,1; sw v0,4(a0)` @0x4fcf74 ' ' **the layout {vptr@0, count@4,
  xpos@8, ypos@12, width@16, height@20}** @AR+ the machine's
  table-ctor stores +8=0/+12=0/**+16=-1**/+20=0 ' ' xpos(0)/ypos(0)/
  **width(-1)**/height(0) ' ' qrichtext_p.h:172-174 (QTextCustomItem's
  ctor init list) @AR+ **the +16 = -1 IS width = -1** (the "no width"
  sentinel ' ' the realize's `width = 0` + the drawLine's `if
  (custom->m_w16 < 0) custom->realize(p)` ' ' the 8cy m_w16 comments
  corroborate).
- **format() = paragraph->text.formatAt(current)** (qrichtext_p.h:
  748-751 @AR+ **NOT formatinuse** @AR+ the 8dD discovery @AR+
  implemented; the +88 m_format88 = formatinuse @AR+ drawLabel's/
  other rounds' business).
- **THE NEW ACCESSORS** (the vendor inlines @AR+ qrichtext_p.h:678-700
  + 325-330 + 743-767): CTextCharFormat **color()/font()/anchorHref()/
  anchorName()/useLinkColor()/customItem()** @AR+ **useLinkColor =
  m_flags48 bit 0** @AR+ **the 8dt color leg's `&= -2` CLEARS
  linkColor** @AR+ the bitfield semantics IDENTIFIED (the ctor's
  flags48 = 1 = linkColor default TRUE ' ' the QColor(linkColor...)
  default-arg family); CTextParagraph **margin(Margin)** (style->
  margin(m) != Undefined ? style->margin(m) : 0 ' ' drawLine's
  label-margin walk); CTextRichString **charAt()** (the +12
  QString-OBJECT reinterpret @AR+ insert's `*(QString*)(e+12) = text`
  pattern ' ' the m_text12 "QStringData*" view reads the same 4 B)/
  **formatAt()/haveSameFormat()** (the format-pointer equality)/
  **widthAt()** (the skeleton helper for items[i].width).
- **THE MACHINE SPOT-CHECKS**: gotoLineStart @0x50c978 +
  pastEndOfLine @0x50c998 + the [f+16] current read @0x50c9ec +
  displayMode ×3 + **margin(Margin) @0x50cb50** (the label walk) +
  the QPaintDeviceMetrics ctor + **metric(6) = depth** (@0x50ccec ' '
  `lw t9,24(v0)` = the device vtable metric slot + `li a1,6` ' '
  **PdmDepth = 6 @AR+ the 8dp DpiX=7/DpiY=8 CORROBORATED** @AR+ the
  slti <2 = depth > 1) + setPen(QColor) + the QColor copy @0x50cdf0
  (a1 = fmt+12 = color_ ' ' the skeleton m_color12@+12 ✓) +
  gotoNextItem @0x50ce70. The isPrint: the 8dp devFlags byte-cast
  idiom (== 3 = QInternal::Printer).
- The includes: qpalette.h (QColorGroup ' ' cg.text()/highlight()/
  highlightedText()) + qregion.h (QRegion ' ' the copy/translate/
  subtract); QPainter/QWMatrix via crichtext.h's qpainter.h (8dg).
- **the gate**: exit 2, "decode bad" x1, output identical. **9 stubs
  remain** (drawLabel, the cell/table/image/hline draws, the image/
  table resize, the 0x4f6dbc clear, + the iterator/CTextEdit clusters
  beyond).
- **Future**: **8dE: drawLabel** (the source qrichtext.cpp:2044-2118 @
    the list-item label renderer ' ' the xscale/base formatter members
    (@+96 m_scale96 = xscale! the 8db double 1.0 ' ' **the vendor's
    `size > 12 * xscale` cap** ' ' base = m_x52) + listStyle/
    numberOfSubParagraph (CTextParagraph ' ' the sources) + the
    ListStyle enum + the parent->format.font() accessor ' '
    m_fmt8.font() ✓ 8dD), then the cell/table/image/hline draws (the
    sources: QTextTableCell::draw, QTextTable::draw, the image
    control), the gotoParagraph DPI retrofit, the image-cache entry
    type, the CRichTextIterator cluster (goTo @0x501e1c ' ' the
    CQtTriple family mapped), the CTextEdit selection/draw cluster.


### 38cp. drawLabel IMPLEMENTED + the listStyle trio (8dE) @AR+ the formatter draw side COMPLETE (draw 8dC + drawLine 8dD + drawLabel 8dE) @AR+ **xscale = m_scale96 (the 8db double) CONFIRMED by the source's `12 * xscale` cap** @AR+ the LowerAlpha→UpperAlpha switch FALLTHROUGH quirk (n >= 27) transcribed literally @AR+ attributes() RETURNS-BY-VALUE (the temporary absorbs the operator[] insert-if-missing)
- **drawLabel @0x50c020 (2332 B) — IMPLEMENTED (commit 18673df3a)**:
  **THE SOURCE = vendor-src qrichtext.cpp:2044-2118** @AR+ transcribed
  verbatim. The member map: parent' 'm_parent0, style' 'm_item76,
  format' 'm_fmt8 (8dD's font()), **xscale' 'm_scale96** (the +96
  double @AR+ **the 8db identification CONFIRMED** @AR+ the source's
  `size > 12 * xscale` cap is DOUBLE math ✓), **base' 'm_x52**,
  listStyle()/numberOfSubParagraph() ' ' the 8dE paragraph methods,
  the ListStyle enum (qstylesheet.h:130-137: ListDisc=0/ListCircle/
  ListSquare/ListDecimal/ListLowerAlpha/ListUpperAlpha). The
  structure: the parent/DisplayListItem gates ' ' to.erase + region
  subtract ' ' the listStyle switch (the decimal/lower-alpha/upper-
  alpha number labels @AR+ numberOfSubParagraph(par, TRUE) + setNum +
  fromLatin1(". ") + drawText at r.right()-fm.width / r.top()+base;
  the SQUARE fillRect / CIRCLE drawEllipse / DISC drawEllipse+brush
  bullets @AR+ size = lineSpacing()/3 capped at 12*xscale) ' ' the
  font restore. **The source's LowerAlpha' 'UpperAlpha switch
  FALLTHROUGH (the n >= 27 leg) transcribed literally** @AR+ the
  vendor's own quirk (the `if (n < 27) {...break;}` with no else).
- **listStyle() @0x50b8e4 (1852 B) — IMPLEMENTED** @AR+ the source
  qrichtext.cpp:1563-1587. THE MACHINE: the 'type' temp (str@5cfaec)
  @0x50b930 + **the QMap::operator[] on the TEMPORARY map** (@0x50b94c
  @AR+ _ZN4QMapI7QStringS0_EixERKS0_ @AR+ a0 = sp+28 @AR+ the
  non-const operator[] = detach + insert-if-missing ON THE TEMPORARY @
    **the attributes() by-value return absorbs it @AR+ the real
    m_attr80 untouched** @AR+ qrichtext_p.h:310-313 `inline QMap
    <QString,QString> attributes() const { return attributes_; }`
    @EM+ RETURNS BY VALUE) + the **QString::operator!** (qstring.h:
    512/668 @AR+ the `if (!s)` gate compiles as-is) + the
    latin1()/QCString chain ("1"/"a"/"A" exact + the lower()'d
    square/disc/circle) + the style->listStyle() fallbacks ×2.
- **numberOfSubParagraph() @0x50b5f0 (756 B) — IMPLEMENTED** @AR+
  the source qrichtext.cpp:1589-1602 (the child walk counting the
  list items OR all up to subparagraph; the attributes_["start"]
  initial value; child/next' 'm_firstChild84/m_nextSibling92).
- **THE FORMATTER DRAW SIDE COMPLETE**: CRichText::draw (8dC) +
  drawLine (8dD) + drawLabel (8dE) @AR+ the drawFloatingItems tail
  (8dk) @AR+ the layout engine (makeLineLayout 8dl / gotoNextLine /
  gotoLineStart / gotoNextItem / right / left / lineGeometry /
  position 8de/8dk-8dm).
- **the gate**: exit 2, "decode bad" x1, output identical. **8 stubs
  remain** (the cell draw @0x50e518 1192 B, the table draw @0x50e9c0
  2396 B, the image draw @0x4f1ac0 1216 B, the table resize @0x4f15cc
  608 B, the hline draw @0x4f125c 632 B, the 0x4f6dbc clear 1116 B,
  + the iterator/CTextEdit clusters beyond).
- **Future**: **the item draws** @AR+ **the sources exist** (QText-
  TableCell::draw, QTextTable::draw, the image control, the hline) @
    then the gotoParagraph DPI retrofit (8dh), the image-cache entry
    type, the CRichTextIterator cluster (goTo @0x501e1c @AR+ the
    CQtTriple family mapped), the CTextEdit selection/draw cluster.


### 38cq. the table DRAW cluster COMPLETE (8dF) @AR+ cell draw + table draw + table resize @AR+ **the CTextOptions COPY + the bgcolor paper override** (the cell draw's o(to) + o.paper = background) @AR+ the qDrawPlainRect/qDrawShadePanel dual-path border rendering (Printer vs screen) @AR+ the "play it again, Sam" double-pass (resize)
- **CTextTableCell::draw @0x50e518 (1192 B, the QPainter-LESS form) —
  IMPLEMENTED (commit d5f83f688)**: **THE SOURCE = qrichtext.cpp:3133-
  3158** @AR+ the flow-width gate (m_rich28->flow()->m_width0 !=
  m_rect8.width() ' ' doLayout(painter(), width)), **the CTextOptions
  COPY (o(to) @AR+ the implicit memberwise copy @AR+ QTextOptions has
  NO explicit copy ctor) + the bgcolor paper override (o.paper =
  m_brush32 @AR+ the 8dB 'bgcolor' brush)**, **the CRichText::draw
  recursion (8dC @AR+ the cell's rich text draws itself)**, the
  erase-under-clip leg (the region copy + worldMatrix translate +
  setClipRegion + o.erase @AR+ the devType != Printer 8dp idiom), the
  region subtract tail. painter() = [table+60] (the 8cy mapping @AR+
  implemented: m_table24->m_painter60).
- **CTextTable::draw @0x50e9c0 (2396 B) — IMPLEMENTED**: qrichtext
  .cpp:2919-2964 @AR+ painter = m_painter60 (the FIRST store) + the
  cell walk (m_cells28 first/next) with the Y-clip gate ' ' cell->draw
  (the 8dF QPainter-less form) + the per-cell border rect (the geometry
  ± innerborder + 2*innerborder): **Printer ' ' qDrawPlainRect(p, r,
  cg.text(), innerborder) / else the 4 fillRect strips (cg.button()) +
  qDrawShadePanel(p, r, cg, TRUE, innerborder)** (the s = QMAX
  (cellspacing-2*innerborder, 0) gap strips); the table-outer border
  block (the dual path + **qDrawShadePanel(..., FALSE, border)** @AR+
  sunken=FALSE vs TRUE per-cell) + the region subtract. The member map:
  outerborder' 'm_x84, cellspacing' 'm_cellspacing76, border' '
  m_border80, innerborder' 'm_x92, width' 'm_w16, height' 'm_h20 (all
  the 8dB identifications). qdrawutil.h included (the signatures:
  qDrawPlainRect(QPainter*, const QRect&, const QColor&, int) +
  qDrawShadePanel(QPainter*, const QRect&, const QColorGroup&, bool,
  int) @AR+ qdrawutil.h:80/105-110).
- **CTextTable::resize @0x4f15cc (608 B) — IMPLEMENTED**: qrichtext
  .cpp:2966-2996 @AR+ the cachewidth gate (m_x64 @AR+ **the 8dB
  identification @AR+ the GATE**), the stretch scaling (m_x88 @AR+ the
  8dB % path), width = nwidth+2*outerborder, the layout
  invalidate/sizeHint/minimumSize pass, the stretch/fixwidth (m_x68)
  width selection, **the "play it again, Sam" double-pass** (the
  vendor's own comment @AR+ the second invalidate/minimumSize fixes
  the stretches), the heightForWidth + setGeometry + the height tail.
- **BONUS (the read's collateral)**: the QTextCharFormat ctor sources
  @qrichtext.cpp:3160-3190 @AR+ **linkColor(TRUE) CONFIRMED** (the 8dD
  bit-0 identification @AR+ logicalFontSize(3)/stdPointSize(12) ' '
  the +24/+28 map) + the copy ctor's **custom->ref()** + the dtor's
  **custom deref-delete** (the skeleton's copy/dtor approximations
  documented @AR+ the custom refcounting pending-fidelity item).
- **THE TABLE CLUSTER DRAW SIDE COMPLETE**: ctor (8dB) + realize
  (8dn/8dB) + adjustCells (8dn) + verticalBreak (8dm) + draw/resize
  (8dF) + the cell integration (8cy-8dz).
- **the gate**: exit 2, "decode bad" x1, output identical. **5 stubs
  remain** (the image draw @0x4f1ac0 1216 B, the hline draw @0x4f125c
  632 B, the **LineBreak ctor @0x4f6dbc 1116 B** @AR+ the sources at
  qrichtext.cpp:263/318/335 @AR+ + the iterator/CTextEdit clusters
  beyond).
- **Future**: **8dG: the image draw + the hline draw + the LineBreak
  ctor** (the sources :263/:318/:335 @AR+ the hline's qDrawShadeLine
  dependency @qdrawutil.h:53 @AR+ the LineBreak ctor's 'clear' attr
  parse), then the gotoParagraph DPI retrofit, the image-cache entry
  type, the CRichTextIterator cluster (goTo @0x501e1c), the CTextEdit
  selection/draw cluster.


### 38cr. the item draws COMPLETE (8dG) → image draw + hline draw + LineBreak ctor → **the +24 image member IDENTIFIED: reg (QRegion* — ALWAYS 0 in the source — the dead leg transcribed literally)** → **the image Y' '2 scale quirk** (both axes scaled by logicalDpiY — the vendor's own bug) → **the "cache entry" = the pixmap_map NODE** (QPixmapInt {pm@0 16 B, ref@16} → the machine's ~QPixmap(entry+16) ' ' the node's data.pm) → the == 3 Printer directions CONFIRMED for the image/hline family
- **CTextImage::draw @0x4f1ac0 (1216 B) — IMPLEMENTED (commit
  fe317b071)**: **THE SOURCE = qrichtext.cpp:263-297** → the
  null-pixmap placeholder (fillRect(x-ox, y-oy, width, height,
  **cg.dark()**)), the **Printer-only (== 3 → confirming the 8dp
  realize direction) world-matrix blit** (saveWorldMatrix + translate +
  **scale(scale_factor(logicalDpiY()), scale_factor(logicalDpiY())) @
    ' ' THE Y' '2 QUIRK** → the source scales BOTH axes by
  logicalDpiY → NOT X for the width → the vendor's own bug ' '
  transcribed literally) + drawPixmap(0,0,pm) + restoreWorldMatrix,
  the screen blit (region subtract + **the reg leg** + drawPixmap
  (x-ox, y-oy, pm)). **THE +24 MEMBER IDENTIFIED: reg** → the
  vendor's `QRegion* reg` (qrichtext_p.h:402 → **ALWAYS 0 in the
  source** → the ctor's `reg = 0` ' ' the only write → the
  `if (reg)` leg DEAD ' ' transcribed literally → the skeleton's
  m_entry24 char* reinterpretation). **The image-class map CONFIRMED**:
  reg@24 / pm@28 (16 B) / place@44 / tmpwidth@48 / imgId@52
  (qrichtext_p.h:401-406 → QPixmap = 16 B ' ' the skeleton's map
  ' ' m_entry24=reg, m_pixmap28=pm, m_placement44=place, m_w48=
  tmpwidth, m_src52=imgId). **THE "CACHE ENTRY" RESOLVED**: the 8cz
  dtor's "entry" = **the pixmap_map NODE** (QPixmapInt = {QPixmap pm
  @0 (16 B), int ref@16} → the machine's ~QPixmap(entry+16) = the
  node's data.pm ' ' the source's pixmap_map->remove(imgId) teardown
  ≡; the cache: pixmap_map = static QMap<QString,QPixmapInt>* @
    qrichtext.cpp:151 → imgId = "name,w,h" (the ctor's QString
  .arg chain) → the hit path: pm = pmi.pm + pmi.ref++ + width/
  height = pm.width()/height(); the miss path: factory.data() ' '
  QImageDrag::decode ' ' (the store leg pending-fidelity)).
- **CTextHorizontalLine::draw @0x4f125c (632 B) — IMPLEMENTED**:
  qrichtext.cpp:318-334 → to.erase (8dC) + the **Printer (== 3)/
  screen dual path**: QPen(cg.text(), height/8) drawLine(left-1, midY,
  right+1, midY) with the pen save/restore vs **qDrawShadeLine(p,
  left-1, midY, right+1, midY, cg, TRUE, height/8)** (qdrawutil.h:53)
  → **the == 3 direction CONFIRMING the 8dq realize** (the hline
  family scales/draws thick ONLY for the printer → the source's
  realize: `devType != Printer ' ' return`).
- **CTextLineBreak ctor @0x4f6dbc (1116 B) — IMPLEMENTED**:
  qrichtext.cpp:335-347 → **the 8da machine mapping CONFIRMED by
  the source** (clr ' ' m_clear24; attr["clear"].lower(): 'left''
  1 / 'right'' 2 / 'both'/'all'' 3 / no match ' ' 0 = ClearNone) +
  the base inits kept (the machine's inlined CTextCustomItem ctor).
  CTextLineBreak::draw stays the EMPTY inline `{ }` (≡ the machine's
  `jr ra; nop` → the <br> draws NOTHING).
- **THE ITEM DRAWS COMPLETE**: CRichText::draw (8dC) + drawLine/
  drawLabel (8dD/8dE) + the cell/table draws (8dF) + the image/hline
  draws + the LineBreak ctor (8dG) + LineBreak::draw (empty).
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: the gotoParagraph DPI retrofit (8dh → the source
  pattern now known: the == 3 / != 3 families), the CRichTextIterator
  cluster (goTo @0x501e1c ' ' the CQtTriple family mapped → the
  source: qrichtext.cpp ~2600+?), the CTextEdit selection/draw
  cluster, the image-cache store leg (the ctor's miss path ' '
  fidelity-only).


### 38cs. gotoParagraph DPI block IMPLEMENTED (8dH) @AR+ **THE DPI RETROFIT COMPLETE** @AR+ the DPI family map FINAL: **== 3 family (gotoParagraph + image realize/draw + hline realize/draw) vs != 3 family (table realize)** @AR+ the comment hygiene (47 stray note-tokens fixed @AR+ 27 corrupted arrows + 20 standalone)
- **gotoParagraph's DPI block** (the 8dh "NOT REPRODUCED" placeholder) —
  IMPLEMENTED (commit f5bebb6e7): **THE SOURCE = qrichtext.cpp:1884-
  1890**: `if (!formatinuse) { // ### a bit hacky` → `if (p &&
  devType == QInternal::Printer)` → the QPaintDeviceMetrics +
  scale_factor(logicalDpiX/logicalDpiY) → xscale/yscale. The member
  map: **formatinuse = m_format88** (the +88 member @AR+ 8dD's map),
  **xscale/yscale = m_scale96/m_x104** (the +96/+104 doubles @AR+ the
  8db "double 1.0" ctor values @AR+ the default), scale_factor = v/96
  (qrichtext.cpp:119-122 → the 0x5CFF68 div.d const, 8dp), the
  devType == Printer (3): the 8dp devFlags byte-cast idiom.
- **THE PRINTER-ONLY DIRECTION** @AR+ on screen the scales stay 1.0
  (every *xscale product a no-op) @AR+ **THE DPI FAMILY MAP FINAL**:
  **== 3 family: gotoParagraph + image realize/draw + hline realize/
  draw; != 3 family: table realize** @AR+ the 8dB/8dF source-confirmed
  asymmetry (the table scales for NON-printer; the others for printer
  only).
- **THE COMMENT HYGIENE**: 47 stray note-append tokens in crichtext.cpp
  fixed @AR+ **27 corrupted arrows** (`par→>flow()` → `par->flow()`
  @AR+ the note-paste corruption) + 20 standalone (→ → → the
  arrow). Zero remain. The two stale "NOT REPRODUCED" comments updated
  (the table realize's @AR+ 8dB did it @AR+ gotoParagraph's @AR+ 8dH).
- **THE DPI RETROFIT COMPLETE** (table 8dB + gotoParagraph 8dH + the
  image/hline 8dp/8dq).
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: **the CRichTextIterator cluster** (UNDECLARED @AR+ only
  comment mentions @AR+ the source: qrichtext.cpp QRichTextIterator @AR+
  goTo @0x501e1c (300 B) / lineGeometry @0x5017e4+0x501840 / position
  @0x4efea8/0x4efed0 / format @AR+ the CQtTriple family mapped 8de),
  **the CTextEdit 3 stubs** (doResize/doAutoScroll/showEvent
  @0x4ea420 828 B @AR+ the app-specific source availability TBD
  @AR+ vendor-src = Qt only), the image-cache store leg (the ctor
  miss path @AR+ fidelity-only).


### 38ct. the ITERATOR cluster COMPLETE (8dI) — CRichTextIterator declared + implemented — **the LAYOUT exactly reproduced + checked** (doc@0 + pad@4 + fc@8 + stack@120 (QList = 32 B) + dirty@152) — **the lazyRightOneItem signature FIX** (the 8df (QPainter*) form was a MISMATCH — the machine Ev) — **m_x32 = currentoffset + m_x36 = currentoffsetx RESOLVED** — the default args (rightOneItem/update)
- **CRichTextIterator declared + implemented (commit 0b227ccdc)**:
  **THE SOURCE = qrichtext.cpp:1409-1560** (QRichTextIterator renamed
  in the app build) — **all nine methods transcribed**: ctor +
  position + right + text + format + lineGeometry + goTo(QPoint) +
  goTo(CQtTriple) + update — **all nine mangled symbols match the
  vendor byte-for-byte** (ctor @0x4fb264 / position @0x4efe6c / right
  @0x5019f4 / text @0x4f22f0 / format @0x4ef910 / lineGeometry
  @0x501798 / goTo(QPoint) @0x50227c / goTo(CQtTriple) @0x501e1c /
  update @0x5016f0; the C2 alias = the uniform gcc emission artifact
  — the vendor dynsym lists C1 only). The structure: the dirty
  management + the top-of-stack f selection + **the inline-table
  descent** (isTable && placeInline → Item push + cell formatter init
  + gotoParagraph) + **the stack-pop loop** (right) + the geometry
  accumulation (lineGeometry: currentx+outerborder+r.x()+cell.x() /
  base-height+outerborder+r.y()+cell.y()) + **the two goTo forms**
  (the QPoint table-descent loop with the coord transforms; the
  CQtTriple walk loop + the currentoffset restore) + the update stack
  walk.
- **THE LAYOUT — EXACTLY REPRODUCED + CHECKED**: doc@0 (sw a1,0(s0)
  @0x4fb2a4) + **4 B padding** (the formatter doubles' 8-alignment) +
  fc@8 (112 B — crFmtSizeChk; the formatter ctor a0 = this+8
  @0x4fb29c) + stack@120 (**QList<Item> = 32 B** — QGList =
  qcollection.h {vptr, del_item} + qglist.h:138-144 {firstNode,
  lastNode, curNode, **curIndex**, numNodes, **iterators**}) +
  **dirty@152** (the BYTE accesses: the ctor sb @0x4fb2fc AFTER
  gotoParagraph + update sb zero @0x501780 + right sb @0x501a38 +
  lineGeometry lbu @0x5017d4). **crIterStackChk/crIterDirtyChk PROVE
  120/152**. The format() getLast() leg reads [this+132] =
  stack.lastNode (120+12). **The ctor's sb@124 = the INLINED
  setAutoDelete (del_item), NOT dirty** (the misread corrected).
- **lazyRightOneItem SIGNATURE FIXED**: the QPainter* param REMOVED
  (the source qrichtext_p.h:461 + the machine **Ev** — the 8df
  (QPainter*) form was a mangled-name MISMATCH; the body never used
  p; the (void)p leftover removed). NOW EXACT.
- **Default args** (qrichtext_p.h:416/460): rightOneItem(QPainter* =
  0) + update(QPainter* = 0) — the iterator's no-arg call sites.
- **THE MEMBER NAMING RESOLVED**: **m_x32 = currentoffset + m_x36 =
  currentoffsetx** (**THE SOURCE FOUND**: position() = QtTriple
  (paragraph->id, current, currentoffset) qrichtext.cpp:2725-2728 ≡
  the 8de m_c map; the gotoLineStart (:2008) + lazyRightOneItem
  (:2352) pair-zero; the 8dt writer m_x36 = metrics.width(text,
  m_x32)). goTo(CQtTriple) tail: f.m_x32 = pos.m_c.
- **The machine format() FULLY INLINED to raw data**: [this+132] →
  getLast leg; [f+0] = paragraph / [f+16] = current / [paragraph+60]
  = text / elem*16+8 = the formatAt element's QStringData*.
- The free operator>(iterator) (qrichtext_p.h:569) — NOT exported
  → dead, NOT reproduced. The members PUBLIC (the house style —
  the cross-object accesses + the offsetof checks; the source private
  — documented). The QListIterator/Item{fc, it}: the QGListIterator
  family (qlist.h:108-138) + QLNode {data, prev, next}.
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: **the CTextEdit 3 stubs** (doResize/doAutoScroll/
  showEvent @0x4ea420 828 B — app-specific — vendor-src = Qt
  only — disassembly-driven) + **the CTextEdit selection/draw
  cluster** (the iterator's companion — the machine CTextEdit
  layout will reveal whether the iterator embeds cleanly) + the
  image-cache store leg (the ctor miss path — fidelity-only).


### 38cu. the CTextEdit driver trio COMPLETE (8dJ) — updateLayout (828 B) + doResize (308 B) + doAutoScroll (252 B) — **the delay-slot mechanics resolve the ±32 autoscroll** — **the doAutoScroll garbage-this anomaly** (mapFromGlobal's this = the pos() SRET buffer — the vendor's latent bug) — the updateLayout BOOL retrofit — **the engine +72 = m_formatter72** — the type-boundary discovery (images/hlines via libqte's tag())
- **CTextEdit::updateLayout @0x4ea420 (828 B) — IMPLEMENTED
  (commit 69c7120bf)**: the [this+56]&4 GATE (the opaque member bit 2
  — the raw word read) ' ' **the flag120 |= 2 DEFERRAL** (the
  showEvent @0x4ea75c consumer — 8bb); contentsWidth() **result
  UNUSED (literal)**; **QSize s = viewportSize(ch, ch) — THE (ch,ch)
  QUIRK** (a2 = a3 = contentsHeight @0x4ea4cc/d4); the formatter
  delete + **new(112) (== sizeof(CRichTextFormatter) — crFmtSizeChk)
  + the [eng+72] store**; initParagraph(0, richText()); **ymax =
  contentsY() + s.h() + 1**; formatter->updateLayout(0, ymax);
  flow = richText()->flow(); **QSize s2 = viewportSize(flow->m_x4,
  flow->m_x8) — the CLEAN call (widthUsed, height)**; flow->
  initialize(s2.w()) (the s3 = flow **delay-slot capture** @0x4ea62c);
  invalidateLayout; gotoParagraph(0, richText()); **updateLayout(0,
  ymax) — the SAME ymax again** (the machine's two identical
  calls); w = flow->m_x4-1 ' ' **resizeContents(QMAX(w, s2.w()),
  flow->m_x8)** (vtable[464] = slot 116); **m_timer60->start(0, TRUE)**
  (the li a2,1 DELAY SLOT); flag120 &= ~2.
- **CTextEdit::doResize @0x4ec5c0 (308 B) — IMPLEMENTED**: the 8??
  "[eng+72] annotation suspect" RESOLVED (**m_formatter72**) + the
  "[f_vptr+100]" = **[f->m_rt0+100] = paragraph->m_height100 (NOT a
  vtable)**; ymax = m_yQuery84 + **1000** + m_height100;
  **if (!f->updateLayout(0, ymax)) m_timer60->start(0, TRUE)** (the
  beqz + the li a2,1 DELAY SLOT @0x4ec620-24 — unconditional —
  the re-arm on "more paragraphs remain"); **the QMAX(visibleWidth(),
  w) ' ' resizeContents — the SECOND visibleWidth() call on the
  else path @0x4ec6e0 — transcribed literally**. NO null guards
  (the machine derefs unconditionally — literal).
- **CTextEdit::doAutoScroll @0x4e9f34 (252 B) — IMPLEMENTED —
  THE ANOMALY DOCUMENTED**: the machine calls viewport() + **DISCARDS
  the result** + mapFromGlobal with **a1 = the pos() SRET buffer =
  the QPoint address as `this`** (libqte's pos returns the buffer in
  v0 @0x1c9f84 `move v0,a1` — the machine passes it as this —
  mapFromGlobal reads [a1+60]/[a1+76]/[a1+80]/[a1+12] — stack
  garbage — **the vendor's own latent bug — nondeterministic —
  NOT reproducible**). Per the QChar::null precedent: the SOURCE
  INTENT (viewport()->mapFromGlobal(p) — the QScrollView::
  doDragAutoScroll pattern — qscrollview.cpp). **THE DELAY-SLOT
  MECHANICS RESOLVE THE ±32**: y < 0 ' ' scrollBy(0, -32) (the bltz
  delay li a2,-32); else visibleHeight() < y ' ' scrollBy(0, +32)
  (the bnez delay li a2,32 **executes on the TAKEN path too** —
  the +32 is NOT dead — cursor-below ' ' scroll-down); else no
  scroll; then **doSelection(mp)** always.
- **THE updateLayout BOOL RETROFIT** (CRichTextFormatter): void ' '
  **bool** (the source qrichtext.cpp:2695-2699 `return b == 0` + the
  machine `sltiu v0,s0,1` @0x50056c; doResize TESTS it). The three
  exits: par==0 ' ' true; the ymax gate ' ' false; next==0 ' ' true.
  The mangled name unchanged ' ' EXACT.
- **THE ENGINE +72 = m_formatter72** (CRichTextFormatter* —
  updateLayout creates/deletes + doResize reads — the m_opaque72
  [12] ' ' the pointer + m_pad76[8] conversion).
- **doSelection @0x4e97f8 (1852 B) — DECLARED + STUBBED** (the
  selection cluster PENDING — declared for the doAutoScroll call).
- **THE CTextFlow NAMING**: m_x4 = **widthUsed**, m_x8 = **height**
  (qrichtext_p.h QTextFlow {width, widthUsed, height, pagesize} —
  the resizeContents/initialize/viewportSize arg pattern).
- **THE TYPE-BOUNDARY DISCOVERY (the image path)**: the machine's
  parse calls **sheet_->tag() VIRTUALLY (vtable+60 @0x510d5c-68 —
  slot 60 = _ZNK11QStyleSheet3tagE @0x5321c4 = vptr+60 — verified
  via the libqte _ZTV11QStyleSheet relocs)** — **libqte's tag()
  creates libqte's QTextImage/QTextHorizontalLine** (libqte exports
  the FULL Q* family — the ctor @0x2c6aa4!) — the app's tree
  holds **Q* items with libqte vtables** (images/hlines) + **C* items
  with app vtables** (linebreaks/tables/cells) — the layouts are
  identical ' ' the casts work — **the app's CTextImage/
  CTextHorizontalLine draws are RUNTIME-DEAD** (never dispatched —
  no C* image ctor exists in the app — the app's parse never
  constructs them) — faithfully transcribed regardless. The
  skeleton's parse @1039 tag() call **already matches the machine
  exactly** (the same virtual dispatch — the same 5 args).
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: **doSelection (1852 B)** + the iterator/CTextEdit
  selection cluster, the image-cache store leg — **MOOT** (the
  app never constructs C* images — libqte's QTextImage ctor
  handles the cache — the skeleton inherits it via the same
  libqte call), the CTextEdit remaining cluster items.


### 38cv. doSelection FULL STRUCTURAL DECODE (8dK — investigation round) — **the three engine anchors IDENTIFIED** (m_sent84[9] ' ' m_anchorA84/B96/C108 CQtTriple) — **the cached selection point** (m_pad76 ' ' m_cacheX76/Y80) — **the 0x644d9c unresolved-slot crash anomaly** — the x=contentsY+point.x formula bug — the s1-clobber quirk — implementation DEFERRED per the doctrine
- **doSelection @0x4e97f8 (1852 B / 463 inst) — INVESTIGATED
  (commit 058f3668f)**: the ONLY caller = doAutoScroll @0x4e9fec (no
  direct calls). **THE ALGORITHM** (the full structural doc in the
  cpp stub comment):
  1. PROLOGUE: contentsX() **DISCARDED** + **x = contentsY()+point.x /
     y = contentsY()+point.y — THE FORMULA BUG** (both use
     contentsY — the contentsX result never used) + the cache check
     (x == [eng+76] && y == [eng+80]).
  2. ITERATOR SETUP: it1 = CRichTextIterator(*richText()) @sp+184 +
     it1.goTo(QPoint(x,y)) + **flag120 |= 1** (bit 0 — the
     selection-active flag).
  3. ANCHOR GATES: pos != B ' ' pos != C ' ' pos < A — the C ' ' A
     copy + the B ' ' A rotation (4e9d84 ' ' b 4e9aac the walk).
  4. WALK SECTION: it2 = CRichTextIterator @sp+344 + **it2.goTo
     (&m_cacheX76) — the cached point as the QPoint** + accum =
     it2.lineGeometry() + the unite chain + **loop 1 (it1 advances
     while pos1 < pos2) + loop 2 (it2 advances while pos2 < pos1) —
     the bidirectional selection-span walk** + the cache store +
     repaintContents(accum, FALSE).
  5. SAME-POINT PATH: point.y < 0 || visibleHeight() < point.y ' '
     **timer64->start(100)**; else **timer64->stop()**.
  6. TEARDOWNS: ~it1/~it2 inlined ([stack] = _ZTV...4ItemEE+8 + the
     call [0x644d9c] + QGListD2 + ~fc).
- **THE ANCHORS IDENTIFIED**: m_sent84[9] ("the nine -1 words") =
  **THREE CQtTriple anchors** — A@84..95 (the < gate @0x4e9a48 +
  the C' 'A copy + the B' 'A rotation), B@96..107 (the != gate
  @0x4e98f8 + the position save @0x4e9a9c), C@108..119 (the != gate
  @0x4e9a10 + the A' 'C copy) — the member conversion done
  (m_anchorA84/B96/C108 — the CQtTriple default {-1,-1,-1} ' ' the
  nine -1 words init).
- **THE CACHED SELECTION POINT**: m_pad76[8] = **m_cacheX76/m_cacheY80**
  (the comparison pair + the store @0x4e9cec-f0 + **the it2.goTo
  (&cache) QPoint** @0x4e9ae4).
- **THE 0x644d9c ANOMALY**: the teardown call slot = **0 in the file
  with NO .rel.dyn entry** (the raw 6040-entry scan — none at
  0x644d9c/0x644da8) ' ' **the jalr jumps to 0 = CRASH — the
  vendor binary's own latent crash — NOT reproducible** — the
  same slot in QList<QObject>::D0 @0x460014 (D0 never runs — the
  dead-code escape). The walk path's tail passes through both
  teardowns ' ' the vendor's completed doSelection would crash ' '
  **the walk path is evidently never reached in the field**.
- **THE s1-CLOBBER QUIRK**: the edge-timer check uses s1 — point.y
  on the early paths, **the it2 POINTER (sp+344) on the walk path** ' '
  (visibleHeight < sp+344) always true ' ' **the walk path always
  re-arms timer64->start(100)** — documented, NOT fixed.
- **WHY THE STUB (the doctrine)**: the crash slot (not reproducible)
  + the formula bug + the s1-clobber + the two walk variants + the
  fuzzy A/B/C rotation semantics + the DEAD-in-gate status (the only
  caller is timer-driven; the gate never fires timers) — the
  implementation DEFERRED per "comment-only investigation rounds
  acceptable when a function is too tangled to implement safely".
  The 8dJ/8dK identifications are the durable value.
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: the doSelection implementation (the deferred round —
  the walk logic + the documented deviations), the CTextEdit remaining
  cluster inventory (the vtable slots beyond the trio), the
  image-cache store leg — **MOOT** (the 38cu type-boundary
  discovery).


### 38cw. setTextFormat SIGNATURE FIXED (8dL) — the CTextEdit GAP INVENTORY (the 10-function diff)
- **setTextFormat SIGNATURE FIXED (commit bb5ea4a3d)**: the skeleton's
  (int) ' ' **Qt::TextFormat** (the vendor mangles
  _ZN9CTextEdit13setTextFormat**EN2Qt10TextFormatE** — qnamespace.
  h:618 {PlainText, RichText, AutoText}) — **NOW EXACT**. The
  caller fixed: vlinstructor.cpp:256 setTextFormat(1) ' '
  **Qt::RichText** (1 == RichText; C++98 no int' 'enum implicit; the
  GBK file handled at the bytes level).
- **THE CTextEdit GAP INVENTORY** (the symbol diff — 10 functions
  in the vendor, missing here): keyPressEvent / setTextFormat (the
  8dL fix) / clearSelection @0x4ea030 (852 B) / clipboardChanged (the
  vendor T — the skeleton inline {} emits none) / **drawContents
  Offset(QPainter*, int' '6) — THE DRAW ENTRY** / viewportMouse
  PressEvent @0x4ec100 / viewportMouseReleaseEvent @0x4ea384 / copy()
  / paper() / selectAll @0x4ea794 (540 B). The weak matches
  (focusOutEvent/viewportResizeEvent/viewportMouseMoveEvent — the
  skeleton W vs the vendor T — behavior-equivalent empties...
  EXCEPT viewportMouseMoveEvent @0x4e5358 which the 8dJ-era read
  showed REAL calls — re-verify in the cluster round).
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: the CTextEdit event/draw cluster (the 9 remaining
  functions — drawContentsOffset first — the draw entry), the
  doSelection implementation (the 38cv deferred round).


### 38cx. the "EMPTY event overrides" VERIFICATION (8dM) — all four ARE empty (the 8?? comment CONFIRMED) — the 8dL "REAL calls" suspicion = a RANGE-DUMP BLEED — **the LOCAL helper @0x4e5344 = the flag120 bit-0 selection-active reader**
- **8dM (commit 9b8eec9da)**: viewportResizeEvent @0x4e533c /
  viewportMouseMoveEvent @0x4e5358 / clipboardChanged @0x4e5390 /
  focusOutEvent @0x4e5404 — each `jr ra; nop` (8 B) — **the 8??
  "EMPTY event overrides" comment CONFIRMED**; the skeleton's inline
  {}s match (the W-vs-T diff cosmetic). The 8dL "REAL calls"
  suspicion = **a RANGE-DUMP BLEED** (the 0x4e5358-0x4e5628 dump spanned
  the LOCAL helpers in the symbol gaps — invisible to nm -D).
- **THE LOCAL HELPER @0x4e5344**: `engine = [a0+192]; return
  [engine+120] & 1` — **the flag120 bit-0 (selection-active)
  reader — the doSelection companion** (doSelection sets flag120
  |= 1 — the 8dK identification). The other local @0x4e5360+ (the
  QColorGroup::= family). The exact boundaries: setTextFormat
  0x4e5374 / focusInEvent 0x4e5398 / setMimeSourceFactory 0x4e540c
  (140 B — real — the skeleton HAS it) / paletteChange
  0x4e5494.
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Session state (8dF-8dM — 8 rounds)**: the table cluster draw
  side (8dF), the item draws (8dG), the DPI retrofit (8dH), the
  ITERATOR cluster (8dI — all nine methods, mangled EXACT, layout
  checked), the CTextEdit driver trio (8dJ — the type-boundary
  discovery), the doSelection structural decode (8dK — the anchors
  + the cache point + the crash-slot anomaly), the setTextFormat
  signature fix (8dL), the empty-overrides verification (8dM).
  **REMAINING**: the CTextEdit event/draw cluster (drawContentsOffset
  THE DRAW ENTRY / clearSelection 852 B / selectAll 540 B /
  keyPressEvent / viewportMousePress 0x4ec100 / viewportMouseRelease
  0x4ea384 / copy / paper / clipboardChanged-impl) + the doSelection
  implementation (the 38cv deferred round).


### 38cy. paper() SIGNATURE FIXED (8dN) — drawContentsOffset PARTIAL DECODE — **the flag120 bits 1/3 gates + the anchors B+C stack save in the draw path**
- **paper() SIGNATURE FIXED (commit 52f7c9c71)**: the skeleton's const
  ' ' **NON-const** (the vendor _ZN9CTextEdit5paperEv — the 8??
  const form was a MISMATCH; paperColorGroup() stays const ✓ matched).
  The body unchanged (the tail (engine+32).brush(**Base=9** —
  ColorRole 9 = Base per qpalette.h:70-72)). NOW EXACT. The 8dL gap
  list shrinks to 8.
- **drawContentsOffset @0x4ec6f4 — THE PARTIAL DECODE** (the 950-inst
  region — the function = 0x4ec6f4..~0x4ecc64 + the 4ecc68 entry-
  sync block; the LOCAL helpers at 0x4eccd0+ — the range-dump bleed
  pattern again):
  - ARG MAPPING: a0 = this (s5), a1 = **the painter** (s3 — the
    fillRect a0 leg @0x4ecd24), a2 = ox ([sp+312]), a3 = oy ([sp+316]),
    the stack args cx/cy/cw/ch.
  - ENTRY GATE: **flag120 & 8** (bit 3 — beqz ' ' 4ecc68): set ' '
    SKIP the sync (the manual-paper protection); clear ' '
    **QColorGroup::operator==(m_cg24@24, m_paper@32)**; EQUAL ' ' the
    prep; else **m_cg24 = colorGroup(); m_paper = m_cg24** (the two
    operator= legs) ' ' the prep. BOTH paths reach the prep @4ec760.
  - PREP: paper() + **the TWO QColor copy ctors of engine->m_color48**
    + **m_flag56 ' ' [sp+108]** + the ox/oy stores + **the flag120 & 1
    gate (the selection-active bit — the doSelection companion!)**:
    if set ' ' **the anchors B+C stack save ([sp+120..140] ←
    engine+96..119 — the 8dK m_anchorB96/C108 pair!)**.
  - THE QRegion setup + richText() + **the CRichTextFormatter ctor
    @sp+144** (the STACK formatter — the 8bl doLayout pattern) +
    **richText()->getParBefore(cy?)** + **gotoParagraph(painter,
    getParBefore-result)** + **QPainter::fontMetrics()** (the sp+68
    SRET) + the draw loop (TBD).
  - THE EARLY EXIT @0x4ecd00: visibleWidth/Height + paper() +
    **fillRect(0, 0, vw, vh, paper)** (the paper-colored background).
  - WHY THE PARTIAL: the 304 B frame + the arg shuffle + the
    multi-path structure + the 6 _ZdlPv/11 deleteSelf teardowns —
    the full decode + implementation = a future round.
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: the drawContentsOffset full decode (the 8dN progress in
  the header), the CTextEdit cluster (clearSelection 852 B / selectAll
  540 B / keyPressEvent / viewportMousePress 0x4ec100 /
  viewportMouseRelease 0x4ea384 / copy / the clipboardChanged-impl),
  the doSelection implementation (the 38cv deferred round).


### 38cz. clearSelection + viewportMouseReleaseEvent IMPLEMENTED (8dO) — **the QMouseEvent layout identified (QEvent::posted@8 shifts b to +28)** — **the flag120 bit-2 press-suppressor protocol complete**
- **clearSelection @0x4ea030 (852 B) — IMPLEMENTED (commit
  e94a67b6a)**: the **flag120&1 GATE** (selection inactive ' ' early
  return) + **flag120 &= ~1** + it = CRichTextIterator(*richText()) +
  **it.goTo(m_anchorC108)** + g1 = lineGeometry + **it.goTo
  (m_anchorB96)** + g2 = lineGeometry + **g1.height() - g2.y() vs
  visibleHeight()**: **the scroll path**: g3 = lineGeometry + **the
  walk loop: while (it.position() < m_anchorC108) { if (!it.right
  (TRUE)) break; g3 = g3.unite(lineGeometry()); }** — **right(TRUE)
  ** — doFormat = 1 (unlike doAutoScroll's right(FALSE)) + **
  updateContents(g3)**; **the else path**: **viewport()->update()**.
  **THE TEARDOWN NOTE**: the vendor's teardown contains the
  [0x644d9c] CRASH-SLOT artifact (the 8dK pattern) — **the
  skeleton's AUTOMATIC destructor = the intended teardown** (the
  artifact omitted — the QChar::null precedent).
- **viewportMouseReleaseEvent @0x4ea384 (156 B) — IMPLEMENTED**:
  **ev->button() != Qt::LeftButton ' ' return** + **m_timer64->stop()**
  + **the flag120 bit-2 gate**: set ' ' **flag120 &= ~4** + return
  (the suppressor CONSUMED); clear ' ' **the clearSelection() TAIL**
  (@0x4ea418 jr t9).
- **THE QMouseEvent LAYOUT IDENTIFIED**: **[ev+28] = b = button** —
  **QEvent::posted@8 shifts the layout** (t@4, posted@8, p@12, g@20,
  **b@28**, s@32 — qevent.h:154-161 + the posted member) —
  **LeftButton = 0x0001** (qnamespace.h:75 — the Qt 2.3.10
  small-value encoding, NOT 0x10000).
- **THE flag120 BIT-2 PROTOCOL COMPLETE**: the setter = **
  viewportMousePress @0x4ec254 (`ori v1,v1,0x4`)** — press' '
  release **PRESERVES** the selection (the release consumes bit 2 +
  skips clearSelection); a release WITHOUT a preceding press ' '
  clearSelection(). The flag120 map now: **bit 0 = selection-active
  (doSelection/clearSelection), bit 1 = show-deferral (showEvent/
  updateLayout), bit 2 = press-suppressor (press/release), bit 3 =
  manual-paper protection (the |= 8 setters @0x4e557c/0x4e58c0 /
  drawContentsOffset gate)**.
- **the gate**: exit 2, "decode bad" x1, output identical. The
  mangled names EXACT (clearSelectionEv / viewportMouseReleaseEvent
  EP11QMouseEvent).
- **Future**: viewportMousePress @0x4ec100 (808 B — the bit-2
  setter — the selection drag start), keyPressEvent @0x4ebecc
  (564 B), copy @0x4ebb98 (820 B), selectedText @0x4eb2d8 (the
  const getter — in the skeleton ✓), selectAll @0x4ea794 (the
  540-vs-2884 B range question), the drawContentsOffset full decode
  (the 8dN progress), the doSelection implementation (the 38cv
  deferred round).


### 38da. viewportMousePressEvent IMPLEMENTED (8dP) — **the cache point → QPoint (m_cachePt76)** — **the flag120 bit-2 protocol COMPLETE (the press = the setter, the anchor reset)** — the doSelection formula bug CONSISTENT in the press too
- **viewportMousePressEvent @0x4ec100 (808 B) — IMPLEMENTED
  (commit 6902c925e)**: the LeftButton gate + **THE CACHE POINT STORE**
  (**contentsX() DISCARDED** @0x4ec168 — **the doSelection formula
  bug CONSISTENT**: x = contentsY()+p.x(), y = contentsY()+p.y() —
  the pos() legs [ev+12]/[ev+16]) ' ' [engine+76]/[engine+80] +
  it.goTo(&cache) — **the QPoint form** (the slot -31544 ' '
  doSelection's it2.goTo) + **THE flag120&1 BRANCH**: ACTIVE ' '
  operator>=(pos, anchorB96) ' ' operator<(pos2, anchorC108) (the
  SECOND position call — literal) ' ' **if (within) ' ' the
  selection PRESERVED** (teardown + return — no clear, no flag
  write); INACTIVE ' ' the clear path: **clearSelection() + pos =
  position() (AFTER) + A ← pos; flag120 |= 4 (THE 8dO bit-2 SUPPRESSOR
  SETTER); C ← A; B ← A** — all three anchors ← the press position.
  The teardown: the [0x644d9c] artifact — **the skeleton's
  AUTOMATIC destructor = the intended teardown** (the precedent).
- **THE CACHE POINT ' ' QPoint**: m_cacheX76/m_cacheY80 (the 8dK int
  pair) ' ' **m_cachePt76 (QPoint +76..83)** — the machine's goTo
  (&cache76) passes +76 as a **QPoint*** (the x@76/y@80 layout ' '
  QPoint) — the clean form, no casts.
- **THE flag120 PROTOCOL COMPLETE** (the 8dO map + the setter): bit 2
  SET by viewportMousePress (the anchor reset path) + consumed by
  viewportMouseReleaseEvent (press' 'release **PRESERVES** the
  selection); a release without a press ' ' clearSelection. The
  anchor protocol: **press (inactive or out-of-[B,C)) resets
  A/B/C ← pos + |= 4; press (active, in-[B,C), within) preserves;
  release consumes bit 2 (preserve) or clears (no press)**.
- **the gate**: exit 2, "decode bad" x1, output identical. The
  mangled name EXACT (viewportMousePressEventEP11QMouseEvent).
- **Future**: keyPressEvent @0x4ebecc (564 B), copy @0x4ebb98
  (820 B), selectAll @0x4ea794 (the range question), the
  drawContentsOffset full decode (the 8dN progress), the doSelection
  implementation (the 38cv deferred round — **the m_cachePt76
  conversion simplifies it** — the goTo(&cache) is now clean).


### 38db. selectedText + copy IMPLEMENTED (8dR) — **the QChar by-reference passing VERIFIED** — **the QStringData layout (unicode@4) + the 2-byte append scan** — the 80-char cap — the B==C same-element substring — **the const-method comm GAP caught (selectedText was never in the 8dL list!)**
- **selectedText @0x4eb2d8 (const, QString SRET) — IMPLEMENTED
  (commit 42c893fea)**: the flag120&1 gate + goTo(anchorB) + **the
  B==C same-element special case (text.mid(B.c, C.c-B.c))** + the
  general walk (mid = text().mid(B.c); while pos<C: **the 80-char
  cap** — wsm = it.m_fc8.m_rt0->m_item76->whiteSpaceMode() —
  **the CURRENT PARAGRAPH's style** ([sp+120] = fc.m_rt0 — the 8dR
  re-read) — WhiteSpaceNormal(0) ' ' result += '\n' + acc=0;
  **the 2-byte append scan**: v0 = mid.d->unicode+1 — [v0] =
  u0.high, [v0+1] = u1.low — u1.low=='\n' && u0.high==0 ' '
  acc=0 (all paths append — the scan only resets the cap counter);
  result += mid; acc += len) + the advance (right(FALSE) + the
  paragraph-change '\n' + acc=0 + mid = text() + **the C-reached
  mid.left(C.c) truncation**). The iterator teardown: the [0x644d9c]
  artifact — the automatic dtor = the intent. The len==1 over-read
  guard + the DEAD QChar::null leg ([64743c] unresolved — never
  taken) — documented.
- **copy @0x4ebb98 — IMPLEMENTED**: selected = selectedText() +
  **pattern = QString(QChar(0x00A0)) — NBSP** + **QRegExp rx
  (pattern, TRUE, FALSE)** + **selected.replace(rx, QString(" ")) —
  the NBSP' 'space conversion** + **QApplication::clipboard()-
  >setText(selected)**.
- **THE QChar BY-REFERENCE PASSING VERIFIED**: the machine's
  QString(QChar) call (li -96 / sb 25 / sb zero 24 / **addiu a1,sp,24**
  — the ADDRESS in a1) + libqte's ctor **dereferences** a1 (lbu
  0(s1)/1(s1)) — **gcc 4.1.2 emits the IDENTICAL pattern** (the
  qctest compile verified) — the 2-byte struct by-ref convention
  is toolchain-consistent ' ' the skeleton's QString(QChar(0x00A0)) =
  the machine's exact bytes.
- **THE QStringData LAYOUT (public qstring.h:337!)**: {ref@0,
  **unicode@4** (QChar*), ascii@8, **len@12**, maxl:30/dirtyascii:1
  @16} — the 2-byte scan reads u0.high ([unicode+1]) + u1.low
  ([unicode+2]).
- **THE CONST-METHOD COMM GAP CAUGHT**: the 8dL comparison used
  " T _ZN9CTextEdit" — **missing all _ZNK (const) methods** —
  selectedText was never in the list! The redone diff (both patterns):
  the vendor-only remainder = clipboardChanged (the symbol-only —
  the vendor 8 B empty vs the skeleton inline {}), drawContentsOffset
  (the 8dN partial), selectAll, **selectedText (now IMPLEMENTED)**.
- **the gate**: exit 2, "decode bad" x1, output identical. The
  mangled names EXACT (_ZNK...12selectedTextEv const + 4copyEv).
- **Future**: selectAll @0x4ea794 (the 540-vs-2884 range question),
  drawContentsOffset (the 8dN partial), the doSelection implementation
  (the 38cv deferred — **the m_cachePt76 conversion simplifies
  it**), the clipboardChanged symbol match.


### 38dc. doSelection IMPLEMENTED (8dS) — the 38cv deferred round closed — **the s1-CLOBBER quirk transcribed literally** — the formula bug literal — the automatic dtors = the intended teardowns — the 4e9d84 C.b-STALE rotation
- **doSelection @0x4e97f8 (1852 B) — IMPLEMENTED (commit
  fc684db19)**: the formula bug LITERAL (contentsX() bare + x =
  contentsY()+point.x() / y = contentsY()+point.y()) + the SAME-POINT
  path (the edge check with point.y: start(100)/stop()) + it1 +
  goTo(QPoint(x,y)) + **flag120 |= 1** + pos = position() (the
  machine's FOUR calls — PURE ' ' ONE ' ' documented) + the
  pos!=B/!=C gates + **the pos<A branch (B←pos, C←A)** vs **the
  4e9d84 ROTATION (B←A, C.a←pos.a, C.c←pos.c — C.b STALE — the
  machine writes only two of C's words — LITERAL)** + THE WALK
  (it2.goTo(&m_cachePt76) — **the OLD cache — the 8dP QPoint
  member** + accum = it2.lineGeometry() + the unite(it1) + loop 1
  (it1 advances) + loop 2 (it2 advances) + the cache store +
  repaintContents(accum, FALSE)).
- **THE s1-CLOBBER QUIRK — LITERAL**: the machine's walk path falls
  into the edge check with s1 = the it2 POINTER ' ' (visibleHeight <
  sp+344) always true ' ' **the walk path ALWAYS timer64->start(100)**
  — transcribed as the unconditional start (deterministic — NOT
  "fixed"); the early paths use point.y per the machine. The dtor-order
  difference (it2 ' ' edge ' ' it1 vs the machine's it2 ' ' it1 ' '
  edge) — order-irrelevant (the dtors touch no timer/flag state) ' '
  documented. The [0x644d9c] teardown artifact ' ' **the automatic
  dtors = the intended teardowns** (the 8dK precedent).
- **the gate**: exit 2, "decode bad" x1, output identical. The mangled
  name EXACT (doSelectionERK6QPoint).
- **Future**: selectAll @0x4ea794 (the 721-inst region — multiple
  iterators + the string teardowns — selectedText-scale),
  drawContentsOffset (the 8dN partial — the draw loop pending),
  the clipboardChanged symbol match (the vendor 8 B empty vs the
  skeleton inline {}).


### 38dd. selectAll IMPLEMENTED (8dT) — the trivial 95-inst decode — **B ← doc start + the right(FALSE) walk + C ← doc end — anchor A UNTOUCHED** — the selection protocol COMPLETE
- **selectAll @0x4ea794 (380 B / 95 inst — the 0x4ea794..0x4ea90c
  extent — the 0x4ea9b0+ locals are a different function) —
  IMPLEMENTED (commit fc29fbcee)**: it = CRichTextIterator
  (*richText()) + **m_anchorB96 ← it.position()** (the doc START —
  the fresh iterator's ctor gotoParagraph(0,&doc) positions at the
  start) + **while (it.right(FALSE)) { }** (the doFormat=FALSE walk
  to the DOCUMENT END) + **m_anchorC108 ← it.position()** (the FINAL
  position — the doc END) + **viewport()->update()** + **flag120
  |= 1** (the selection-active bit — the same bit doSelection
  sets). The teardown: the [0x644d9c] artifact — the automatic dtor
  = the intent (the precedent).
- **ANCHOR A UNTOUCHED** (the stale value survives — literal) —
  after selectAll: B = start, C = end, A = stale ' ' selectedText's
  general walk runs B' 'C = **the whole document** ✓.
- **THE SELECTION PROTOCOL NOW COMPLETE**: selectAll (B ← start,
  C ← end, |= 1) → selectedText (the B' 'C walk + the 80-cap + the
  B==C substring) → copy (the NBSP' 'space + clipboard) → the mouse
  press/release (the anchor reset / the suppressor) → doSelection
  (the walk + the anchors) → clearSelection (the &= ~1 + the B' 'C
  geometry) — the full cycle mapped.
- **the gate**: exit 2, "decode bad" x1, output identical. The
  mangled name EXACT (selectAllEv).
- **Future**: **drawContentsOffset** (the 8dN partial — the draw
  loop pending — THE DRAW ENTRY — the last big function), the
  clipboardChanged symbol match (the vendor 8 B empty vs the skeleton
  inline {}).


### 38de. drawContentsOffset COMPLETE DECODE (8dU) — **the o32 stack-arg convention SOLVED ([entry_sp+16] — empirically verified)** — **[sp+228] = formatter.m_yQuery84 via the frame offset** — clipboardChanged OUT-OF-LINE (the T match) — the implementation blueprint in the header
- **drawContentsOffset @0x4ec6f4 — THE COMPLETE DECODE (commit
  c97cd5bc0 — the blueprint in the ctextedit.h inventory comment; the
  implementation = the future round)**:
  - **THE o32 STACK-ARG CONVENTION SOLVED**: the gcc 4.1.2 test
    (callee(int×6) reads p3 from [sp+16] + the caller writes [sp+16])
    ' ' **the first stack arg is at [entry_sp+16]** NOT [entry_sp+4]
    ' ' cx = s8 = [sp+320], cy = s4 = [sp+324], cw = [sp+328],
    ch = s7 = [sp+332] — the clip rect passes through to
    drawLine/drawFloatingItems VERBATIM (the 8dN arg-shuffle mystery
    closed).
  - **THE [sp+228] MYSTERY SOLVED**: never written in the function ' '
    **[sp+228] = formatter+84 = m_yQuery84 VIA THE FRAME OFFSET** (the
    formatter @sp+144 — 144+84 = 228 — the compiler's
    direct-member shortcut) ' ' the gates are SEMANTIC: exit when
    (cy+ch < formatter.y); draw the paragraph when (cy < y +
    par->m_height100).
  - THE PREP: **paper() — the result DISCARDED** (the 4th discarded
    call artifact!) + the TWO QColor copies of m_color48 + m_flag56 ' '
    [sp+108] + ox/oy ' ' [sp+112]/[sp+116] + the flag120&1 ' '
    **the anchors B+C ' ' CTextOptions.selstart/selend @sp+120..140**.
  - **THE CTextOptions @sp+96**: paper@0 = &QColor copy1, linkColor@4
    = QColor copy2, linkUnderline@12 = m_flag56, offsetx@16 = ox,
    offsety@20 = oy, selstart@24 = anchorB96, selend@36 = anchorC108.
  - **THE QRegion @sp+56** = QRegion(cx-ox, cy-oy, cw, ch, 0).
  - THE PARAGRAPH LOOP: **if (par->m_flag104) updateLayout(p, cy+ch)**
    + gotoParagraph + **THE LINE LOOP**: makeLineLayout + lineGeometry
    + **the gates (cy < geom.h) && (geom.y < cy+ch)** (gate 1 =
    (cy < m_x48) — the anomaly — LITERAL) ' ' **drawLine(p, ox,
    oy, cx, cy, cw, ch, QRegion&, paperColorGroup(), CTextOptions&)**
    ' ' gotoNextLine.
  - **THE EXIT**: selstart ← selend + **flow->drawFloatingItems(...)**
    + setClipRegion + **the background**: [[brush+0]+16] = the pixmap
    (the QBrush layout pending) ' ' **drawTiledPixmap(0,0,vw,vh,
    pixmap,ox,oy)** else **fillRect(0,0,vw,vh,paper())** +
    setClipping(FALSE) + ~QFontMetrics + ~formatter + ~QRegion.
  - WHY STILL A STUB: the CTextOptions field types (paper = QColor* vs
    the 8dC QBrush* model), the QBrush pixmap extraction, the
    fontMetrics in-loop use (TBD) — the blueprint = the map.
- **clipboardChanged MOVED OUT-OF-LINE** (the vendor T @0x4e5390 —
  the 8 B empty — _ZN9CTextEdit16clipboardChangedEv T ✓ EXACT).
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: **the drawContentsOffset implementation** (the blueprint
  — the 3 pending details), then the FULL symbol diff re-run (the
  8dL const-aware version) for the final gap check.


### 38df. drawContentsOffset IMPLEMENTED (8dV) — **THE CTextEdit CLASS SYMBOL COMPLETE** (vendor 42 = skeleton 42 — the vendor-only list EMPTY) — the paper = m_color48.pix copy-ctor-v0 artifact resolved (lazy-0 ' ' 0)
- **drawContentsOffset @0x4ec6f4 — IMPLEMENTED (commit
  2af2c165d — the 8dU blueprint realized — **THE DRAW ENTRY**, vtable
  slot [130])**: the entry/sync (flag120&8 ' ' the m_cg24/m_paper
  operator== sync) + the prep (the CTextOptions: linkColor =
  m_color48, linkUnderline = m_flag56, offsets = ox/oy, selstart/
  selend = the anchors B+C under flag120&1 — **the uninitialized
  selstart/selend when the bit clears ' ' the machine's stack garbage
  ' ' documented**) + **THE PAPER DEVIATION RESOLVED: the machine's
  [sp+96] = the QColor copy-ctor#1's v0 = m_color48.pix** (libqte's
  copy-ctor returns src.pix in v0 — verified: the tail `lw v1,4
  (s0); sw v0,0(s1); sw v1,4(s1); jr ra`) — **the pix field is
  LAZY (0 until pixel() — qcolor.cpp) ' ' 0 in practice ' ' the
  skeleton's paper = 0 ' ' (the erase() null-path identical)** + the
  QRegion(cx-ox, cy-oy, cw, ch) + the prep paper() DISCARDED (the 4th
  artifact). The formatter @sp+144 + getParBefore(cy) + gotoParagraph
  + **the QFontMetrics dead construction kept literal**. THE PARAGRAPH
  LOOP: **the exit gate (cy+ch < fmt.m_yQuery84)** (the [sp+228] =
  the frame-offset m_yQuery84 — the 8dU find) + **the m_flag104 ' '
  updateLayout(p, cy+ch)** + the draw gate (cy < y +
  cur->m_height100) + **THE LINE LOOP**: makeLineLayout + lineGeometry
  + **the (cy < geom.height()) && (geom.y() < cy+ch) — gate 1 the
  ANOMALY — LITERAL** ' ' drawLine 10-arg (paperColorGroup() =
  the CTextEdit method — the 8dV engine' ' mis-call fix) ' '
  gotoNextLine ' ' nextInDocument + the second gate. THE EXIT:
  selstart ' ' selend + drawFloatingItems + setClipRegion + **the
  background: brushVal.pixmap() (the machine's [[brush+0]+16] =
  QBrushData.pixmap@16 — qbrush.h) ' ' drawTiledPixmap(0,0,vw,vh,
  pixmap,ox,oy) else fillRect(0,0,vw,vh,brush)** + setClipping(FALSE).
- **THE CTextEdit CLASS SYMBOL COMPLETE**: the full const-aware diff ' '
  **vendor 42 = skeleton 42 — THE VENDOR-ONLY LIST EMPTY** (the 4
  skeleton-only = the harmless tr/C2/D2 artifacts). The mangled name
  EXACT (drawContentsOffsetEP8QPainteriiiiii).
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: the full-project stub audit (the other app classes —
  the notes' remaining clusters), the image-cache store leg —
  **MOOT** (the 38cu type-boundary).


### 38dg. THE PROJECT-WIDE SYMBOL AUDIT (post-8dV) — **the rich-text cluster + CTextEdit: COMPLETE** — the remaining ~1000 vendor symbols mapped by class
- **THE AUDIT (the full binary diff: the vendor dynsym T/W vs ALL
  skeleton .o T/W)**: vendor **1666** ' ' skeleton **665** ' '
  **~1000 vendor-only symbols remain** — the rich-text cluster +
  CTextEdit are DONE (the CTextEdit class: vendor 42 = skeleton 42 —
  the vendor-only list EMPTY — 38df) — the remaining work maps
  by class (the top counts):
  - **NK2*** (155) — the NK2 dialog/tab cluster (nk2dialog/nk2messagebox
    /nk2searchfiledialog/nk2tabbar — the Thn thunks (140) largely
    follow these + the multi-inheritance classes).
  - **VLECanvasView (88)** — the canvas view class.
  - **VLEDraw (48)** — the draw class (Draw_wenduji etc. — the
    @0x45xxxx region seen in the 8dM slot scans).
  - **VLEVarbCurve (34)**, **VLEMainWindow (30)**, **VLEProgramWnd
    (19)**, **vleDianZu (16)**, **VLEVariantWnd (15)**, **VLEToolBox
    (15)**, **vleYiBiao (13)** + the K-suffixed const methods (109 —
    spread across the classes).
- **THE STALE-COMMENT NOTE**: the cluster files' remaining "STUB"
  mentions are STALE (historical round comments — right()/left()
  implemented @0x6549/6701, copy 8dR, doSelection 8dS, the table/
  cell ctors 8dB/8dz, drawLine 8dD) — no real stub bodies remain
  in crichtext.cpp/ctextedit.cpp (the empty-function check: clean).
- **Session state (8dS-8dV — 4 rounds)**: doSelection (8dS — the
  s1-clobber literal), selectAll (8dT — trivial), selectedText +
  copy (8dR — the QChar by-ref + the QStringData unicode@4),
  keyPressEvent (8dQ), drawContentsOffset (8dU blueprint + 8dV
  implementation — the paper = m_color48.pix artifact resolved).
- **Future**: the remaining ~1000 symbols — the class map above —
  the VLECanvasView/VLEDraw/NK2 clusters are the next frontiers
  (disassembly-driven — no vendor sources for the app classes).


### 38dh. THE RICH-TEXT CLUSTER SYMBOL COMPLETE (8dW) — ~CTextParagraph THE CHILD LOOP (the real leak fix — the 8bt "no children" note obsolete) — the four out-of-line moves — the ~CRichText ownership ambiguity documented
- **8dW (commit 742ece627)**: the post-8dV audit's cluster gaps
  (CTextFlow 2 / CTextParagraph 2 / CTextRichString 2) closed:
  - **THE FOUR OUT-OF-LINE MOVES** (the vendor T symbols — the
    skeleton's inline forms emitted none/weak): CTextRichString
    C1(coll)/D1 (the source qrichtext.cpp:1720/1728 — D1 = clear()),
    CTextFlow C1/D1 (qrichtext.cpp:2730 — the machine's 244/308 B =
    the two QList member ctor/dtor stub calls + the field inits ' '
    the skeleton's implicit member ctors/dtors ' ' documented),
    CTextParagraph::flow() const (qrichtext_p.h:323 declares + the cpp
    defines).
  - **~CTextParagraph — THE CHILD LOOP IMPLEMENTED** (the BEHAVIOR
    fix): the machine's D1 @0x502a94 leg 1 (the 944 B dtor —
    dumped): `while (child) { tmp = child; child = child->next;
    delete tmp; }` — the RECURSIVE tree teardown (the source
    :1656-1662 — machine-verified). **The 8bt "no children exist
    anyway (parse is a stub)" note OBSOLETE — parse IS implemented**
    (the children heap @994/1043/1083/1098 — the empty dtor LEAKED
    the tree). **The double-free check VERIFIED**: the DisplayNone
    deletes @1157 happen BEFORE the linking (the if/else @1155-1168)
    → deleted subparagraphs never enter the chain ' ' the loop only
    sees linked children ' ' safe. Legs 2/3/5 = the automatic member
    dtors ' ' leg 4 (fmt+8 opaque) = the documented gap.
  - **THE ~CRichText LEGS — PENDING (documented)**: the machine's
    ~CRichText D1 @0x5031f4 (396 B) deletes [this+132] (the
    QStyleSheetItem*) + [this+120] (the flow) + the [+128] leg + tails
    D2 — **the ownership ambiguity blocks the safe fix**: the
    skeleton's m_flow120 = 0/borrowed (@625/627: m_parent0->flow())
    vs new (@866) — deleting a borrowed flow would double-free ' '
    the [132]-member identity unresolved.
- **THE RICH-TEXT CLUSTER SYMBOL COMPLETE**: the post-move audit ' '
  CTextFlow/CTextParagraph/CTextRichString vendor-only = **EMPTY**
  (the other 13 classes already ' ' 8dV) — **ALL 16 CLASSES
  symbol-complete**. The six new T symbols EXACT.
- **the gate**: exit 2, "decode bad" x1, output identical.
- **Future**: the ~CRichText flow/+132 legs (the ownership resolution
  — the machine ctor check), then the next frontiers: VLECanvasView
  (96), VLEDraw (53), NK2Widget/Window (71), NK2SkinButton (16 gap),
  VLEMainWindow (32 gap), the NK2 widget family + the vle* family
  (the 38dg map).


### 38dj. Q_OBJECT ADDED — the moc/meta-object gap ROOT-CAUSED (8dY) — **the "Q_OBJECT" grep hits were COMMENTS** — the MOCGROUPS/.moc wiring — VTABLE-SAFE (no virtuals in Qt 2.3.10's Q_OBJECT)
- **8dY (commit 7b0ef2adb)**: the systematic moc find — the
  MyToolBar/NK2SkinButton headers **LACKED the Q_OBJECT macro**
  (every grep hit was a COMMENT — moc: "No relevant classes
  found" — the empty .moc files) ' ' **Q_OBJECT ADDED** (Qt
  convention — right after the class opening) ' ' **VTABLE-SAFE**:
  Qt 2.3.10's Q_OBJECT (qobjectdefs.h:79-92) adds **NO virtual
  functions** (metaObject() INLINE + className/staticMetaObject/
  initMetaObject NON-virtual + the metaObj static + QT_TR_FUNCTION).
- **THE MOC WIRING**: MOCGROUPS += mytoolbar nk2skinbutton + the
  .moc includes at the cpp tails (the house pattern) ' ' moc generates
  REAL content ' ' **the new T symbols**: initMetaObject/
  staticMetaObject/className (+ the W metaObject inlines + tr helpers
  + the QMetaObject data) for BOTH classes.
- **THE VLDEPS REVERT**: vldeps.h has NO Q_OBJECT class (the @516
  comment = NK2MessageBox — moved to nk2messagebox.h with its own
  .moc ' ' MOCGROUPS/include reverted; the tagRubric C1Ev gap = the
  separate ctor-out-of-line kind — a future round).
- **THE STAGE-2 GAPS (future rounds)**: MyToolBar: childEvent/init/
  widgetChildHide/Show/Inserted/Removed (6); NK2SkinButton:
  drawButton/drawButtonLabel/setIconSet/slotPressed/slotReleased/
  enabledChange/repaintTitleBar/hide/show/initVar/setText/setMargin/
  pixmap (13).
- **the gate**: exit 2, "decode bad" x1, output identical.
- **The session total (8dO-8dY — 12 rounds)**: the selection/
  clipboard/keyboard/draw stack (8dO-8dV) + the cluster symbol
  completion (8dW-8dX) + the moc gap (8dY). **The rich-text cluster
  + CTextEdit: 100% (symbols + behavior). The moc machinery: fixed
  for the two Q_OBJECT classes.**


### 38dk. MyToolBar THE FOUR SIGNALS (8dZ) — **the moc signal bodies 500 B each — EXACT size match vs the vendor** — the +36 secondary-vptr mystery documented (the reconstruction blocker)
- **8dZ (commit 951e4607b)**: the four signals ADDED (mytoolbar.h
  signals: — widgetChildHide/Show/Inserted/Removed(QWidget*)) ' '
  **moc generates the signal-emission bodies — all four
  0x1f4 = 500 B — EXACT size match vs the vendor** (@0x5b3530/
  0x5b3724/0x5b3918/0x5b3b0c) — the T symbols ' '
  widgetChildHide/Show/Inserted/RemovedEP7QWidget ' ' the moc pattern
  verified (receivers(str@5d35fc) + the [this+4]&0x10 guard + the
  connection walk). The declaration order vs the machine's address
  order — the meta-object signal-table order UNVERIFIED (the
  connect is string-based — the behavior identical).
- **THE +36 SECONDARY-VPTR MYSTERY (the reconstruction blocker)**:
  the machine's C1 @0x45f3c4 stores **[this+36] = _ZTV9MyToolBar
  +416** (the secondary vtable — _ZTV = 452 B — the header
  @+408: **offset-to-top = -4** (!), typeinfo = 0 (no-RTTI); the
  function group @+416: 9 slots — the Thn36_QWidget thunks
  (scanLine/bytesPerLine/graphicsContext) + QPaintDevice::cmd/
  fontInf + the QObject virtuals) ' ' D1 resets it (@0x45f248-258).
  **offset-to-top = -4 fits NO simple secondary base** — the
  identity of the +36 sub-object UNRESOLVED (a libnm/libqpe
  interface? virtual inheritance?) ' ' **the full MyToolBar class
  reconstruction DEFERRED** (init/childEvent/childButton/
  buttonChildNum/setChildNo/setCanAddCustom + the +153/+156/+160
  members — the member offsets depend on the class layout).
- **THE DECODED-FOR-LATER PIECES**: init() = [this+153] = 0 (byte) +
  [this+156] = 0 + [this+160] = new(32) QObjectList (QGList ctor +
  _ZTV11QObjectList+8) — C1 calls init() (@0x45f400-410);
  setCanAddCustom(i) = [this+156] = i (the delay-slot store @
  0x45f080-084); the machine C1 = QWidgetC2 + vptr + [this+36] +
  init; NMQDialog : QDialog + NMTitleButtonsInterface (library/
  nmqdialog.h:18) — WindowDecorationInterface = the libnm
  interface (nk2dialog.h @59-63 overrides; DefaultWindowDecoration :
  WDI @library/qpedecoration_qws.cpp:606).
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38dl. THE +36 SECONDARY-VPTR MYSTERY SOLVED + NK2SkinButton structure decoded + THE {func,0} PAIR TABLE = the member-fn-ptr constants (8eB)
- **8eB**: the round that unblocks MyToolBar/NK2SkinButton. Three resolutions,
  all vendor-binary-derived + build-verified.

- **THE +36 MYSTERY = Qt 2.3.10's OWN QWidget MI (NOT a vendor contradiction)**.
  `qwidget.h:61`: **`class Q_EXPORT QWidget : public QObject, public QPaintDevice`**.
  QObject = 36 B (the opie notes' verified figure) → the **QPaintDevice
  sub-object's vptr sits at [this+36]**, and its vtable's **offset-to-top =
  -36 = 0xffffffdc**. This is STANDARD Itanium multiple inheritance — every
  QWidget-derived object carries the two vptrs. **The 8dZ/8dk note's
  "offset-to-top = -4 / fits NO simple secondary base / vendor-internal
  contradiction (overlapping subobjects, not producible in standard C++)" was
  a MISREAD of 0xffffffdc (-36) plus a wrong verdict** — there is no
  contradiction; the "secondary base at +36" is the QPaintDevice base Qt itself
  declares. **Build-verified**: our own gcc 4.1.2 + the tree Qt emit the
  IDENTICAL structure — our _ZTV13NK2SkinButton / _ZTV9MyToolBar carry the
  ott=-36 secondary at the same position (the probe objects + the linked VLE).
  → **the MyToolBar class reconstruction is UNBLOCKED** (the +36 dependency
  that 8dk deferred is resolved); the same resolves the opie notes' NMQ*/
  ChargeWidget "2nd vptr at 36" (the QPaintDevice base, not a hack). The
  secondary vtable's slots 2-8 = the QPaintDevice virtuals with QWidget's
  overrides as Thn36 thunks (scanLine/bytesPerLine/graphicsContext/metric) and
  the non-overridden ones imported direct (cmd/fontMet/fontInf) — exactly the
  tree's qpaintdevice.h/qwidget.h layout.

- **NK2SkinButton : QPushButton : QButton : QWidget** (the ctor @0x43d534 calls
  `QPushButton::QPushButton(QWidget*, char const*)` @0x43d57c — the 3a "QWidget
  is a documented approximation" is superseded). **PRIMARY VTABLE = 117 slots**
  (_ZTV @0x63d270): QWidget 0-99 + QButton 100-111 (setText/setPixmap/setAccel/
  setDown/setAutoResize/setAutoRepeat/setToggleType/setState/hitButton/
  drawButton/drawButtonLabel/setGroup — qbutton.h:73-156) + QPushButton 112-116
  (setToggleButton/setAutoDefault/setDefault/setIsMenuButton/setOn —
  qpushbutton.h:78-98). NK2SkinButton OVERRIDES (no new primary virtuals):
  **setText@100, drawButton@109, drawButtonLabel@110**. **MEMBER MAP** (the ctor
  + initVar @0x43c060 + the accessors): +176 m_pmNormal (ctor pm1; initVar/
  slotReleased/enabledChange(false)), +192 m_pmPressed (ctor pm2; slotPressed),
  +208 m_pmState2 (ctor pm3; enabledChange(true); pixmap(ES_State2)), +224
  m_pmFallback (ctor: QPixmap()), +240 m_caption (QString), +244 m_ctorFlag
  (ctor bool), +248 m_margin (setMargin; initVar=2), +252 m_captionButton
  (setCaptionButton; gates hide/show/enabledChange/click), +253/+254 flags.

- **THE METHODS DECODED + IMPLEMENTED (8eB)**: initVar (setPixmap(pmNormal) +
  margin=2 + flag252/253/254=0); setMargin/setCaptionButton (tail-store);
  slotPressed/slotReleased (tail-call vtable[101] QButton::setPixmap with
  this+192/this+176); setText (**m_caption = s — the BASE QButton::setText is
  NOT called**; the skin button draws its own label); text (returns m_caption);
  click(QPoint) (`if (captionButton) { menu = popup(); if (menu)
  menu->exec(p,0); }` then tail QButton::clicked()); drawButtonLabel (**an 8-B
  PURE TAIL-CALL FORWARDER to QPushButton::drawButtonLabel** — the redundant-
  override pattern of the app-side NK2 headers, cf. NK2Dialog's "5 redundant
  primary slots"); hide/show (a **permanently-zero GOT slot** call [0x646230/
  0x647400] — the §9c zero-slot artifact, would trap if reached, dead behind
  the gate — inferred = the base QWidget::hide/show — + the machine-confirmed
  `if (captionButton) repaintTitleBar()`); enabledChange(bool) (setPixmap(e ?
  pmState2 : pmNormal) + a zero-slot X2(this,bool) [0x644f24] — target
  UNRESOLVED, omitted — + the conditional repaintTitleBar); **repaintTitleBar =
  the SIGNAL** (the vendor's 32 B @0x5af0e4 = `QObject::activate_signal(this,
  "repaintTitleBar()")` — moc now generates the identical body). **STUBBED
  (decoded-documented, future rounds)**: drawButton (@0x43dc1c, 1564 B — the
  renderer; the local helper @0x43c2e8 = the QPalette label-colour path),
  setIconSet (@0x43c5a0 — extracts the state pixmaps from a QIconSet via
  QIconSet::pixmap(Size,Mode)), pixmap/pixmap(E_STATE) (@0x43c720/0x43cad0 —
  the vendor returns a **QPixmap*** (the member address); the state selection
  reads [this+56]&2 / [this+164]&4 / hasFocus() / [this+236] — the member
  identities PENDING; kept by-value in the skeleton, behaviour-equivalent).

- **THE {func,0} PAIR TABLE RESOLVED — NOT a vendor artifact (the 8eB prep
  hypothesis CORRECTED)**. The secondary (QPaintDevice) vtable carries, past
  its 9 standard slots, one 8-byte {code, adj} entry per SIGNAL/Slot
  (NK2SkinButton: repaintTitleBar/slotReleased/slotPressed; MyToolBar:
  widgetChild*; NK2LineEdit/NK2MessageBox: their signals). These are the
  **STATIC MEMBER-FUNCTION-POINTER CONSTANTS** the moc-generated
  staticMetaObject() takes (`signal_tbl[i].ptr = (QMember)&Class::signal`). The
  member-fn-ptr TYPE is **8 bytes {code_ptr, this-adjustment} for an MI class**
  (QWidget : QObject, QPaintDevice) — adjustment 0 for most-derived members — so
  gcc emits a {func,0} constant per signal/slot in .data.rel.ro after the
  vtable, and staticMetaObject loads them. **Build-verified end-to-end**: our
  NK2SkinButton::staticMetaObject @0x41f27c loads base 0x4c0000 + {28304/
  28312/28320} = 0x4c6e90/98/a0 = the constants {0x41f1e4=repaintTitleBar,0}/
  {0x41f118=slotReleased,0}/{0x41f100=slotPressed,0}. **STANDARD gcc 4.1.2 +
  Qt 2.3.10 — our build reproduces the vendor's pattern EXACTLY.** The earlier
  probes missed it (no Q_OBJECT → no staticMetaObject → no constants; and the
  region past the vtable was never dumped; the virtual-signal probe put the
  signals in the PRIMARY vtable as virtuals). The 8dZ "signals are NON-virtual
  — no vtable impact" note STANDS (the table is member-fn-ptr data, not vtable
  slots). The pair table is 8-byte aligned (the leading zero = the alignment
  pad when the 9-slot vtable ends mid-quad).

- **the gate**: exit 2, "decode bad" x1, output identical to the vendor; NEEDED
  identical; nk2skinbutton.o references NONE of the 9 pre-existing ours-only
  imports (the base-class change is import-clean).
- **Future**: the MyToolBar class (init/childEvent/childButton/buttonChildNum/
  setChildNo + the +153/+156/+160 members — now UNBLOCKED), NK2SkinButton
  drawButton/setIconSet/pixmap (the state-bit member identity), then the §38dg
  frontiers (VLECanvasView/VLEDraw/NK2Widget-Window/VLEMainWindow/vle*).


### 38dm. MyToolBar RECONSTRUCTED (8eC) — childEvent/childButton/buttonChildNum/init implemented; the +36 unblock realized
- **8eC (opie-vendor)**: the MyToolBar class reconstruction that §38dl
  unblocked. The vendor class = bin/VLE @0x45f080-0x45ff38 + the moc bodies
  @0x5b3xxx. Implemented (mytoolbar.cpp):
  - **ctor @0x45f3c4**: `QWidget(parent, name, 0)` (the machine calls the
    3-arg ctor, wFlags=0) + the two vptrs + `init()`.
  - **init @0x45f088**: `m_flag153=0` (byte) + `m_canAddCustom=0` (int) +
    `m_childList = new QObjectList` (the vendor: new(32) + QGList::QGList() +
    the _ZTV11QObjectList vptr @0x63c890 — QObjectList : QList<QObject>,
    qobjectlist.h:53).
  - **dtor @0x45f134**: `delete m_childList` (+ the [this+160]=0 store) +
    ~QWidget (the machine: the two QObjectList vtable calls + the [160]=0 +
    ~QWidget + operator delete).
  - **setCanAddCustom @0x45f080** (8 B): `m_canAddCustom = i` (tail-store).
  - **childEvent @0x45f4fc** (380 B): the vendor's FIRST action is a call
    through a PERMANENTLY-ZERO GOT slot (the §9c artifact — (this,
    QChildEvent*) signature = the inferred base QObject::childEvent, a
    confirmed NO-OP in Qt 2.3 — reproduced). Then for ChildInserted(70)/
    ChildRemoved(71) (qevent.h:108-109): if `child->isWidgetType() &&
    child->parent()==this && strcmp(child->className(),"NK2SkinButton")==0`
    → emit widgetChildInserted / widgetChildRemoved. The vendor reads the raw
    [child+4]&2 (isWidget — the QObject bitfield, qobject.h:167-173) /
    [child+12] (parentObj) / vtable[5] (className); the skeleton uses the
    public isWidgetType()/parent()/className() — equivalent.
  - **childButton(int) @0x45f92c** (404 B) / **buttonChildNum() @0x45fac0**
    (380 B): walk QObject::childObjects ([this+16] = children(), the PUBLIC
    accessor qobject.h:93) with the iterator; keep the entries that are
    `isWidgetType() && !isHidden() && className=="NK2SkinButton"` ([item+56]&8
    = WState_ForceHide = 0x8 = isHidden(), qnamespace.h:117 / qwidget.h:778).
    childButton returns the nth match (0-based; no<0 → 0), buttonChildNum the
    count. The skeleton uses QObjectListIt (qobject.cpp:414's pattern) + the
    public accessors. The vendor's childButton does NOT null-check children()
    (a latent crash — childObjects=0 when childless, qobject.cpp:324); the
    skeleton guards (the intended behaviour, §9c precedent) — buttonChildNum
    DOES null-check in the vendor (beqz → return 0).
  - **setChildNo @0x45fc3c** (764 B) — **STUB** (the decoded blueprint is in
    the cpp): validate (child==0 → -1; no<0 → no=0) + rebuild a QObjectList
    with `child` inserted at position `no` + a removeChild(vtable[8])/
    insertChild(vtable[7]) round-trip over the children + a qDebug error path
    (@0x45fe80, the [children+4] condition) + return the count (s7). The
    QGList node internals + the double-child-append corner + the error
    condition are PENDING a full QGList-internals pass — implementation
    deferred (dead gate; the identification is the durable value).
  - The **return type FIX**: setChildNo returns **int** (the vendor: s7 = -1
    err / count) — the skeleton had it void; no callers, fixed.
- **THE SYMBOL SURFACE**: MyToolBar now COMPLETE — every vendor T/W symbol
  present (buttonChildNum/childButton/childEvent/className/init/
  initMetaObject/metaObject/ctor/D0/D1/setCanAddCustom/setChildNo/
  staticMetaObject/widgetChild{Hide,Show,Inserted,Removed} + the Thn36 dtor
  thunks + metaObj(B) + _ZTV(V)). The skeleton-only extras = the known
  C1/C2 + D1/D2/D0 + tr() link-drop pattern (the vendor link drops them).
- **the gate**: exit 2, "decode bad" x1, output identical to the vendor.
  Skeleton 672→681 T/W; vendor-only 1095→1086.
- **Future**: setChildNo (the QGList-internals pass), then NK2SkinButton
  drawButton/setIconSet/pixmap, then the new-class front (NK2Widget 27 /
  NK2Window 26 / VLEToolBox 20 / the vle* family / VLECanvasView 94 /
  VLEDraw 53 / the 243 free functions incl. dingyiblii 91 KB).


### 38dn. NK2LineEdit RECONSTRUCTED (8eD) — the five event overrides = base + signal; NK2MultiLineEdit deferred (the paintEvent→QTableView quirk)
- **8eD (opie-vendor)**: the VLE NK2LineEdit (bin/VLE @0x442e60-0x4431ec +
  the moc @0x5af7d0-0x5afe90) — **DISTINCT from libscical's NK2LineEdit**
  (that one: one signalLineEditkeyPressEvent, no mouse/focus overrides; VLE's
  adds clicked/doubleClicked/focusIn/focusOut/keyPressed + the five overrides).
  The two live in separate binaries (VLE does NOT link libscical — no clash).
  NEW skeleton file nk2lineedit.{h,cpp} + the Makefile GROUPS/MOCGROUPS.
- **THE CLASS**: a plain **QLineEdit subclass with NO data members** — the ctors
  @0x4430d8 (QString&,QWidget*,char*) / @0x443190 (QWidget*,char*) are just the
  QLineEdit base ctor + the two vptrs; the dtor @0x442fd4 = ~QLineEdit +
  operator delete. The +36 secondary vptr = the QPaintDevice sub-object
  (§38dl — QLineEdit : QWidget : QObject, QPaintDevice).
- **THE FIVE OVERRIDES** — all the same shape (decode @0x442e60-0x442fd4):
  **the QLineEdit base handler FIRST, then the tail-emitted signal**:
  keyPressEvent→keyPressed(e), mousePressEvent→clicked(),
  mouseDoubleClickEvent→doubleClicked(), focusInEvent→focusIn(),
  focusOutEvent→focusOut(). The five signals (clicked/doubleClicked/focusIn/
  focusOut = the 32 B emitters; keyPressed(QKeyEvent*) = the 500 B signal) are
  moc-generated. IMPLEMENTED; the vendor-only list is **EMPTY** (symbol-
  complete).
- **NK2MultiLineEdit DEFERRED** (the sibling, @0x457770-0x457b48): two quirks
  block a clean same-round reconstruction — (1) its **paintEvent @0x457770
  tail-calls QTableView::paintEvent** (the stub @0x5c9910 → the vendor imports
  QTableView::paintEvent for a QMultiLineEdit subclass — a vendor bug/copy-paste
  artefact, type-confused); (2) **no ctor in the dynsym** (inline or unused).
  The other four handlers + the signals mirror NK2LineEdit (keyPressEvent →
  QMultiLineEdit::keyPressEvent + keyPressed confirmed @0x45778c). Future round.
- **the gate**: exit 2, "decode bad" x1, output identical. Skeleton 681→706
  T/W; vendor-only 1086→1065.
- **Future**: NK2MultiLineEdit (the paintEvent quirk), setChildNo (the QGList
  pass), NK2SkinButton drawButton/setIconSet/pixmap, then the new-class front.


### 38do. VLPainter RECONSTRUCTED (8eE) — the QPainter drawing helper; the 7 clean delegations + the FP arc trio stubbed (needs vlatan)
- **8eE (opie-vendor)**: VLPainter (bin/VLE @0x462ca0-0x463728) — the suite's
  QPainter subclass (the 2D canvas drawing API). NEW skeleton
  vlpainter.{h,cpp} + the Makefile GROUPS (no MOCGROUPS — **no Q_OBJECT, no
  own vtable** (the vendor emits no _ZTV7VLPainter), **no data members**; every
  method NON-virtual). **VLPainter : QPainter**.
- **THE TWO CTORS** (@0x463424 / @0x4633ec) are pure tail-forwards to
  QPainter() / QPainter(const QPaintDevice*) (qpainter.h:61-62).
- **IMPLEMENTED (the clean delegations)**:
  - setPenWidth(w) @0x463124 — `QPen p(pen()@this+32); p.setWidth(w); setPen(p)`
    (copies the painter's pen, sets the width, re-sets — preserves the rest).
  - setFontSize(sz) @0x463650 — `QFont f(font()@this+28); f.setPointSize(sz);
    setFont(f)`.
  - TextWidth(s) @0x463330 — `QFontMetrics(font()).width(s, -1)` (the -1 = the
    whole string; li a2,-1).
  - TextHeight() @0x4631f8 — `QFontMetrics(font()).height()`. (font()/pen()
    return const& — qpainter.h:393/398 — the vendor's this+28/this+32 reads =
    the inlined accessors.)
  - TextOut(x,y,s) @0x4632ac — `drawText(x, y + TextHeight(), s, -1)` — **the
    y+height is the vendor's OWN** (`addu a2, v0=TextHeight, s1=y`) — a quirk
    reproduced faithfully.
  - Rectangle(x1,y1,x2,y2) @0x46345c / Ellipse @0x46351c — normalise the two
    corners (swap so x1<=x2, y1<=y2), build the QRect, then
    drawRect/drawEllipse(r.x(), r.y(), r.width(), r.height()). **Qt 2.3's QRect
    stores the CORNERS {x1,y1,x2,y2}** (qrect.h:130-133 — NOT x,y,w,h; the
    _OS_MAC_ variant reorders to y1,x1,y2,x2), width()=x2-x1+1, height()=
    y2-y1+1 (qrect.h) — so drawRect(x1, y1, x2-x1+1, y2-y1+1). The skeleton
    uses r.x()/r.y()/r.width()/r.height() — equivalent.
- **STUBBED (the FP arc-geometry trio — FUTURE round with vlatan)**: calArc
  @0x462ca0 (→double; `div a2/a1` + cvt.d.w + the **vlatan(double)** @0x4620b0
  atan call + mul.d/div.d vs the .rodata double constants @0x5d0000-9648..-9664
  — the angle<->pixel conversion; the return may be a two-double pair — the
  lwc1 $f0/$f1 paths), Pie @0x462d8c / Arc @0x462f58 (int x8 — calArc twice →
  drawPie/drawArc(int x6) tail). **They need vlatan(double) — one of the 243
  unreconstructed free functions** — so the arc trio + vlatan form a cohesive
  future round. The blueprint is in vlpainter.cpp.
- **the gate**: exit 2, "decode bad" x1, output identical. Skeleton 706→720
  T/W; vendor-only 1065→1053. VLPainter vendor-only list EMPTY (symbol-
  complete).
- **Future**: vlatan + the VLPainter arc trio, NK2MultiLineEdit (the
  paintEvent→QTableView quirk), setChildNo, NK2SkinButton drawButton/
  setIconSet/pixmap, then the new-class front (NK2Widget/Window, the vle*
  family, VLECanvasView/VLEDraw, the free functions).


### INVESTIGATION (deferred — not a completed round): NK2Widget / NK2Window — the NK2 framework titlebar bases (the 8eF candidate)
Surveyed for the next round; DEFERRED as messy (not landed). The durable
findings, so a future round does not re-derive them:
- **HIERARCHY**: **NK2Widget : NMQWidget** (the ctor @0x45690c calls
  `NMQWidget::NMQWidget(QWidget*, char*, uint, bool)` — NMQWidget = libqpe's
  `QWidget + NMTitleButtonsInterface`, library/nmqwidget.h). **NK2Window**
  is the QDialog sibling (accept/reject/done) — but it has **NO ctor symbol**
  (inline or a base; the dtor @0x438740). NK2Dialog (already reconstructed,
  : NMQDialog) is their cousin — all three carry the SAME titlebar machinery.
- **THE SHARED MACHINERY = NK2Dialog's, byte-size-identical**: resetCaption
  (1392 B = NK2Dialog's 1392), repaintTitleBar (360 = 360), buttonNo (152 =
  152), setCaption (72), GetButtonWidth/GetButtonImage/GetButtonTip/
  GetButtonIntervalWidth/ButtonClicked, titleBarChildInserted/Removed,
  initUI (652 vs NK2Dialog's 636 — near-identical: the qApp aboutToQuit→close
  connect + the font setPointSize + `new MyToolBar` + the widgetChild*→
  titleBarChild* connects + setCanAddCustom(0) + singleShot(50,"repaintTitleBar()")).
  → a NK2Widget/NK2Window reconstruction REUSES nk2dialog.cpp's bodies.
- **accept()/reject() = done(1)/done(0)** via the vtable: accept @0x4554dc /
  reject @0x4554f4 both `lw t9,400(v0)` = **vtable[100] = NK2Widget::done(int)**
  with a1=1/0 (the delay-slot li). done/accept/reject are NK2Widget's OWN
  virtuals (slot 100/101/102) — NMQWidget (a QWidget) has no QDialog
  accept/reject/done, so NK2Widget re-implements the dialog protocol on a
  widget base.
- **THE MESS (why deferred)**: done @0x455588 / closeEvent @0x455738 /
  keyPressEvent @0x4557fc / hide @0x45550c / resizeEvent @0x456fd0 are all
  **riddled with the §9c permanently-zero GOT-slot calls** (e.g. done's
  [0x644xxx]=0 chains, closeEvent's [gp-23560]=0, keyPressEvent's
  [gp-22304]=0 ×2, resizeEvent's base-resizeEvent [gp-29652]=0) + vtable-tail
  dispatch + a complex done() (vtable[40] + [this+224]=r + QApplication::quit
  + a [this+60]&0x10000 gate). resizeEvent = `resetCaption(); <zero-slot base
  resizeEvent>`. These are the same vendor-linker zero-slot artifacts as
  MyToolBar::childEvent / NK2SkinButton::hide-show — reproduce-the-intent +
  document (§9c precedent), but there are MANY of them here.
- **NK2Widget ctor @0x45690c** (340 B): NMQWidget(parent,name,flags,hasTaskBar)
  + the two vptrs ([this+0]/[this+36]) + the member stores (+156/+200/+212/
  +220) + initUI(). The ctor's uint params map into NMQWidget's (WFlags, bool
  hasTaskBar) as NK2Dialog's flags did.
- **The member set mirrors NK2Dialog's** (m_flags/m_btnBase/m_customBar/
  m_caption/m_state/...) — NK2Widget is the QWidget-based twin of NK2Dialog.
- **Recommendation for the next round**: land NK2Widget + NK2Window together
  (they share everything but the base) by mirroring nk2dialog.cpp, with the
  zero-slot calls reproduced-as-intent + documented. NK2Window's missing ctor
  needs one more probe (inline? a base? — check the vtable's secondary + any
  caller).
  **(RESOLVED in §38dp/8eF: NK2Widget landed alone; NK2Window probed — it is
  a never-instantiated SIBLING class (: NMQWidget, own method copies +
  taskbarIsVisible), not a NK2Widget subclass; the "missing ctor" = the
  implicit inline ctor, emitted only at use sites — there are none. The
  vtable-encoding question above is also settled: the vendor vtables are
  COMPLETE — locals baked raw, imports R_MIPS_REL32 (loader-filled). See
  §38dp.)**


### 38dp. NK2Widget RECONSTRUCTED (8eF) — the QWidget-based window base; **THE VTABLE-ENCODING MYSTERY SOLVED (locals baked, imports relocated — the vtables are COMPLETE)** — the dialog protocol re-implemented on a widget base — NK2Window resolved as never-instantiated
- **8eF (opie-vendor)**: NK2Widget (bin/VLE @0x4554a4-0x457740 + the moc
  family @0x5b1530-0x5b1c90+0x765410) — NEW skeleton nk2widget.{h,cpp} +
  Makefile GROUPS/MOCGROUPS (Q_OBJECT). **NK2Widget : NMQWidget** (libqpe:
  QWidget + NMTitleButtonsInterface @+156 — the Thn156 thunks; NK2Dialog's
  sat @+168). The QWidget-based twin of NK2Dialog: the titlebar machinery is
  NK2Dialog's (byte-size-identical vendor copies: resetCaption 1392,
  repaintTitleBar 360, buttonNo 152, setCaption 72, titleBarChild* 268/248,
  GetButtonWidth 288, GetButtonTip 240, ButtonClicked 196 — the bodies mirror
  nk2dialog.cpp) PLUS **the dialog protocol (done/accept/reject) re-implemented
  on the widget base** — NMQWidget has no QDialog.
- **THE VTABLE-ENCODING MYSTERY SOLVED (the round's key finding — corrects
  the reading in progress at the time of writing)**: _ZTV9NK2Widget @0x63e460
  (524 B = 131 entries) is **COMPLETE, not holey**. The vendor's vtables mix
  TWO encodings: (1) **local** (statically linked) implementations are baked
  as RAW addresses with NO relocation (D0/D1, metaObject, className,
  initMetaObject, setCaption, hide, keyPressEvent, resizeEvent, closeEvent,
  done, accept, reject, the five GetButton*/ButtonClicked overrides, the
  Thn36/Thn156 thunks...); (2) **imports** (libqte/libqpe: event,
  eventFilter, setName, the QWidget setters, NMQWidget::event,
  GetButtonImageSrc...) carry R_MIPS_REL32 relocations and are ZERO in the
  file — the vendor's loader fills them at load time (the §9c mechanism).
  A relocation-only view shows the import slots as "zero holes" and the local
  slots as absent — BOTH WRONG. The truly-zero §9c artifacts are the GOT DATA
  slots the code references (below), never the vtables. Verified by raw-byte
  dump: [2]=D1 0x4564a0, [3]=D0 0x456300, [42]=hide 0x45550c,
  [102/103/104]=done/accept/reject 0x455588/0x4554dc/0x4554f4, [110]=
  offset-to-top -36 BAKED (0xffffffdc), [121]=-156 BAKED (0xffffff64).
- **THE VTABLE LAYOUT (131 entries)**: primary [0..109] = 2 header + 108
  virtuals = the 100 QWidget-chain slots (event overridden by NMQWidget @slot
  2; setCaption @slot 30 = qwidget.h:269 — a REAL QWidget virtual; hide @40;
  keyPressEvent @67; resizeEvent @75; closeEvent @76; setWFlags @94) +
  **done(100)/accept(101)/reject(102)** + **FIVE REDUNDANT primary slots
  [105-109] duplicating the interface overrides** (the same build artefact
  NK2Dialog's vtable has — nk2dialog.h: the app-side header exposed the
  interface virtuals differently than libqpe's; inert). QPD secondary
  [110..120] (offset -36 baked; ~D1/~D0 thunks + the 7 QPaintDevice fns via
  relocs). Interface secondary [121..130] (offset -156 baked; ~D1/~D0 thunks +
  GetButtonImageSrc via reloc + the five overrides as Thn156 thunks — the
  nmtitlebuttonsinterface.h order verified: ~dtor, GetButtonImageSrc,
  GetButtonImage, ButtonClicked, GetButtonWidth, GetButtonIntervalWidth,
  GetButtonTip). A standard build emits 504 B (126 entries — no redundant
  primary slots); dispatch identical (nk2dialog.h precedent). **vptr
  convention verified from the ctor**: [this+0] = vtable+8, [this+36] =
  QPD-secvt+8, [this+156] = iface-secvt+8 (the +36 solve, §38dl, holds).
- **THE MEMBER MAP (vendor)**: +200 m_flags, +204 m_btnBase, +208 m_customBar,
  +212 m_centralLayout, +216 m_state, +220 m_caption, +224 m_execResult.
  (NK2Dialog's map differs: flags +212, layout +224, state +228, caption
  +232, execResult +156 — the classes are independent copies, not a hierarchy.)
- **THE CTOR @0x45690c**: NMQWidget(parent, name, f, !(flags & 1)) — the 3rd
  param's bit0 inverts into hasTaskBar, the 4th param f → NMQWidget's WFlags
  (the NK2Dialog ctor pattern). Then the three vptr stores + m_flags +
  m_centralLayout=0 + m_caption = the lazily shared-null QString (via zero
  slot [0x6467D4] — §9c; NK2Dialog's code used the RESOLVED slot) + initUI().
  **m_state is NOT initialised by the ctor** — initUI clears bit1 of the
  uninitialised member (NK2Dialog does the &= ~2 in its CTOR instead — the
  two classes differ here; both kept verbatim).
- **initUI @0x456074 (652 B)**: m_execResult=0 first (the hoisted
  `sw zero,224` delay slot — NK2Dialog's initUI lacks this), then the wFlags
  shaping (the bit tests are WType_Popup=0x4 / WType_Desktop=0x8 EXACTLY —
  qnamespace.h:163-164; setWFlags(512)/clearWFlags(&~513), setWFlags(16384)/
  clearWFlags(&~16385) via vtable[94]), m_state &= ~2, the qApp aboutToQuit→
  close connect, m_btnBase=0, the font pointSize 12, new MyToolBar(0,0) +
  hide (vtable[40]) + the widgetChild*→titleBarChild* connects +
  setCanAddCustom(0) + singleShot(50,"repaintTitleBar()"). NK2Dialog's initUI
  shape exactly.
- **THE DIALOG PROTOCOL**: **done(int) @0x455588 (184 B)** = hide() via
  **vtable[40] (VIRTUAL — reaches the hide override)**, m_execResult = r,
  then the unresolvable quit condition (§9c: `if ([[0x645F60]] == this)
  qApp->quit()` — the slot is zero in the file, no relocs, no stores anywhere;
  dead behind the gate — OMITTED, documented), then **`if (wFlags &
  WDestructiveClose) delete this`** — 0x10000 = WDestructiveClose
  (qnamespace.h:182); the vendor's vtable[1] tail-call = **D0, the DELETING
  dtor** (our build's D0 = 416 B — the SAME size as the vendor's, same shape:
  body + NMQWidget dtor + operator delete; gcc 4.12's D0 = deleting, D1 =
  complete, D2 = base-object — verified against our nk2dialog.o: vtable[2]=D1,
  vtable[3]=D0). **accept() @0x4554dc / reject() @0x4554f4 (24 B each)** =
  tail-call vtable[100] = done(1)/done(0). m_execResult is written but never
  read in-class (NK2Widget has NO exec() — NK2Dialog's exec machinery absent).
- **THE §9c ZERO-SLOT CAST (NK2Widget's code references ZERO slots where
  NK2Dialog's code used RESOLVED ones — the vendor's inconsistency)**: the
  base chains hide()→[0x646230], closeEvent()→[0x646AD8],
  keyPressEvent()→[0x646FC0], resizeEvent()→[0x64530C]; the qApp references
  →[0x645720] (NK2Dialog used the resolved [0x645710]); the sharedNull
  global→[0x6467D4] (NK2Dialog used the resolved slot). All zero in the file,
  no relocs, no stores — dead behind the gate. Reproduced-as-intent: the named
  base calls (NMQWidget::hide/closeEvent/keyPressEvent/resizeEvent — qualified,
  resolving to the inherited QWidget implementations) + qApp directly.
- **THE EVENT OVERRIDES**: **closeEvent @0x455738 (196 B)** = **qDebug FIRST
  (the vendor's quirk — "NK2Widget::closeEvent(QCloseEvent *ev)" @0x5CCF8C;
  NK2Dialog's closeEvent has no log)**, then the zero-slot base chain, then
  the disconnect(qApp, aboutToQuit, close) mirror, then the state/exit_loop
  (**m_state &= ~2 executes ONLY inside the bit0 branch** — the vendor quirk,
  same structure as NK2Dialog::hide). **keyPressEvent @0x4557fc (228 B)** =
  the 4096/4100 key checks (the NP1000/QWS hardware codes — same as
  NK2Dialog), close(false) via vtable[51] (= QWidget::close(bool)),
  qApp->quit() if m_flags bit6 (0x40 = quit-on-Esc), then the zero-slot base
  chain. **resizeEvent @0x456fd0 (84 B)** = resetCaption() + the zero-slot
  base chain. **hide @0x45550c (124 B)** = the zero-slot base chain + the
  state/exit_loop (the &= ~2 only inside the bit0 branch).
- **THE TWO GetButton DIFFS vs NK2Dialog**: **GetButtonIntervalWidth
  @0x4554a4 (8 B) = HARDCODED `return 2`** (jr ra; li v0,2) — the same value
  libqpe's base returns (VERIFIED: libqpe.so @0x13e25c = li v0,2; jr ra —
  NK2Dialog's version delegates instead; we delegate — behaviourally
  identical). **GetButtonImage @0x455ba8 (500 B vs NK2Dialog's 436)** = the
  Dialog version PLUS a validity guard: the vendor's NK2SkinButton::pixmap()
  returns QPixmap*, and the assign happens only when pm && pm->data &&
  pm->data->width ([[pm+12]+4] — the width field confirmed via
  NK2Dialog::GetButtonWidth @0x43a2a4's identical read), and the vendor calls
  pixmap() TWICE (check + assign). Approximated: single by-value fetch +
  isNull()/width() guard.
- **THE MOC FAMILY**: staticMetaObject @0x5b1548 (692 B) — super =
  NMQWidget::staticMetaObject ✓; **SIX slots in moc order: repaintTitleBar,
  done(int), accept(), reject(), titleBarChildInserted(QWidget*),
  titleBarChildRemoved(QWidget*)** (the strings @0x5D3238-0x5D329C — done/
  accept/reject ARE slots here; NK2Dialog inherits them from QDialog's moc —
  declared accordingly in the header's public slots:). initMetaObject
  @0x5b18b4 checks the superclass name 'NMQWidget' (0x5D32B0) ✓. **THE
  VENDOR'S className()/staticMetaObject REFERENCE THE STRING 'NK2TabBar'
  (0x5D3524) INSTEAD OF 'NK2Widget'** — a vendor string-table offset bug (the
  packed blob serves NK2MultiLineEdit/NK2SkinLabel/NK2TabBar adjacently;
  0x5D3524 = 'NK2TabBar'). Our build emits 'NK2Widget' (standard moc). No
  observable effect (className() on NK2Widget instances is unused in the app).
- **THE CONNECT STRINGS CARRY A DIGIT PREFIX** ("2aboutToQuit()", "1close()",
  "2widgetChildInserted(QWidget *)", "1titleBarChildInserted...",
  "2widgetChildRemoved...", "1titleBarChildRemoved...", "1repaintTitleBar()")
  — a vendor string-table encoding artefact (the SAME blob serves NK2Dialog/
  NK2Window — NK2Dialog::closeEvent @0x439f8c uses the identical -19624/-19608
  offsets). nk2dialog.cpp's reconstruction used the plain names; we do the
  same (a digit-prefixed name would not match libqte's moc data anyway).
- **THE FOUR UNSYMBOLIZED METHODS** (no dynsym entry — the vendor's linker
  dropped them; referenced ONLY from the .pdr loader descriptors @0x27e0-
  0x2ba0): **setCentralWidget @0x455640 (248 B)** — lazy QHBoxLayout(this, 0,
  -1, 0) into +212 + addWidget(w,0,0) (NK2Dialog's setCentralWidget verbatim;
  NK2Window's unsymbolized copy @0x4378e0 is the same size) — IMPLEMENTED.
  **customBar() @0x4554d0 (8 B)** — return [+208] — IMPLEMENTED. **the flag
  setter @0x4554ac (36 B)** — `if (!(m_flags & 0x40)) m_flags |= 0x40` (the
  quit-on-Esc bit keyPressEvent checks) — SKIPPED (dead: no callers). **the
  setChildNo wrapper @0x4558e0 (28 B)** — m_customBar->setChildNo(o, no)
  tail-call — SKIPPED (dead: no callers). (The earlier "keyPressEvent tail →
  0x45fc3c" reading was a misread — 0x4558e0 is the setChildNo wrapper, a
  SEPARATE function; keyPressEvent tails to the zero slot.)
- **NK2Window RESOLVED (the investigation note's open question)**:
  _ZTV9NK2Window @0x63ce20 — the SAME 131-entry shape with NK2Window's OWN
  done/accept/reject/GetButton*/thunks baked at [102-109]/[112-113]/[123-130]
  (its own copies, not NK2Widget's) + taskbarIsVisible (NK2Widget lacks it) —
  a SIBLING class (both : NMQWidget), NOT a NK2Widget subclass. **NEVER
  INSTANTIATED in the vendor binary**: no ctor symbol (the implicit inline
  ctor is emitted only at use sites — there are none) and its vtable's GOT
  slot 0x647340 (baked 0x63ce20) has NO .text reader (the only file refs are
  the dynsym entry + the slot itself). The vtable/methods exist because the
  key function forces emission. → a future NK2Window round reconstructs the
  symbol surface (26 syms + taskbarIsVisible) as a dead class; no ctor needed.
- **BUILD**: two fixes — (1) the header's big comment contained `GetButton*/`
  and `titleBarChild*/` — the `*/` TERMINATED THE COMMENT EARLY (moc: "syntax
  error" @line 65); rephrased to `GetButton-x/`. (2) `int which` →
  `NK2SkinButton::E_STATE which` (gcc 4.12 rejects the implicit int→enum at
  the pixmap() call). Then green first try.
- **the gate**: exit 2, "decode bad" x1, content identical (sorted-match vs
  the vendor oracle; the umount/losetup child-stderr interleave differs —
  PRE-SEXISTING noise present since the original gate_ours.txt, all rounds
  8eC-8eF identical; content == 8eE exactly, no regression). Skeleton
  720→761 T/W; vendor-only 1053→1018 (-35: the NK2Widget surface).
- **Future**: NK2Window (the dead sibling — symbol surface only), then the
  colour-dialog family (ColorPanelButton/vlColorLabel/vlColorDialog — 40
  syms), vlatan + the VLPainter arcs, setChildNo, NK2SkinButton
  drawButton/setIconSet/pixmap.


### 38dq. NK2Window RECONSTRUCTED (8eG) — NK2Widget's sibling, symbol-complete; **NEVER INSTANTIATED in the vendor (no ctor symbol — the implicit inline ctor)** — the NK2 framework bases COMPLETE
- **8eG (opie-vendor)**: NK2Window (bin/VLE @0x437730-0x439b24 + the moc
  family @0x5ae230-0x5ae990 + metaObj @0x765370) — NEW skeleton
  nk2window.{h,cpp} + Makefile GROUPS/MOCGROUPS (Q_OBJECT). **NK2Window :
  NMQWidget** — NK2Widget's SIBLING (nk2widget.h, §38dp): both derive from
  NMQWidget (libqpe: QWidget + NMTitleButtonsInterface @+156), and NK2Window's
  method set is NK2Widget's **BYTE-SIZE-IDENTICAL copy** (done 184, accept/reject
  24, hide 124, closeEvent 196, keyPressEvent 228, resizeEvent 84, setCaption
  72, resetCaption 1392, repaintTitleBar 360, buttonNo 152, GetButtonWidth 288,
  GetButtonTip 240, GetButtonImage 500, GetButtonIntervalWidth 8, ButtonClicked
  196, titleBarChild* 268/248, initUI 652 — all the same sizes as NK2Widget's),
  **PLUS one extra method: taskbarIsVisible()**. The bodies mirror nk2widget.cpp
  with NK2Window's own vendor addresses; the same §9c zero-slot cast, the same
  quirks (done()'s WDestructiveClose→delete-this via vtable[1]=D0, the
  GetButtonIntervalWidth `return 2`, the GetButtonImage validity guard,
  closeEvent's qDebug-first, the digit-prefixed connect strings).
- **taskbarIsVisible() @0x437730 (20 B)** = `return !(m_flags & 1)` (reads
  +200) — **NK2Widget LACKS this method; NK2Dialog has the identical one**
  (@0x439e50, §3a). The only NK2Window-unique method.
- **NEVER INSTANTIATED in the vendor (the round's key finding — resolves the
  §38d-investigation's "missing ctor" question)**: NK2Window has **NO ctor
  symbol** and its vtable's GOT slot 0x647340 (baked 0x63ce20) has **NO .text
  reader** (the only file refs are the dynsym entry + the slot itself — verified
  by a whole-file 4-byte scan). The vtable/methods exist because the key
  function (the virtual dtor) forces emission. → To match the vendor's symbol
  surface, the **ctor is declared INLINE in the header** (mirroring NK2Widget's
  signature, documenting the intended interface) so NO out-of-line ctor symbol
  is emitted; the **dtor is out-of-line** (the vendor emits D0 @0x4385a0 416 B +
  D1 @0x438740 396 B; our build emits D0 416 / D1 396 / D2 396 — D2 is a
  skeleton-only extra, acceptable). VERIFIED: our binary has no NK2Window ctor
  symbol.
- **THE MEMBER MAP = NK2Widget's exactly** (+200 m_flags, +204 m_btnBase,
  +208 m_customBar, +212 m_centralLayout, +216 m_state, +220 m_caption,
  +224 m_execResult) — verified: taskbarIsVisible reads +200, setCaption writes
  +220, done reads/writes +224/+60. **THE VTABLE = NK2Widget's shape** (524 B =
  131 entries; NK2Window's OWN done/accept/reject/GetButton*/thunks baked at
  [102-109]/[112-113]/[123-130] — nk2widget.h has the full layout + the
  vtable-encoding explanation: locals baked raw, imports R_MIPS_REL32
  loader-filled). The moc slot table lists the SAME six slots as NK2Widget's
  (repaintTitleBar, done(int), accept(), reject(), titleBarChildInserted,
  titleBarChildRemoved; staticMetaObject @0x5ae248, 692 B — the same size).
- **THE NK2 FRAMEWORK BASES ARE NOW COMPLETE**: NK2Dialog (§3a, : NMQDialog) +
  NK2Widget (§38dp, : NMQWidget) + NK2Window (§38dq, : NMQWidget) — the three
  titlebar bases, all reconstructed. The remaining NK2 family (NK2MessageBox/
  NK2InputDialog/NK2SearchFileDialog/NK2SpinBox/NK2WaitDialog/NK2Table/
  NK2MultiLineEdit/NK2SkinLabel/NK2TabBar/NK2TabItem/NK2TabButton) derive from
  these and are separate rounds.
- **BUILD**: the SAME `*/`-in-comment bug as 8eF — nk2window.h's header comment
  contained `GetButton*/` + `titleBarChild*/` (the `*/` TERMINATED THE COMMENT
  EARLY → "stray '\342'" UTF-8 cascade). Rephrased to `GetButton-x/` +
  `titleBarChild-x/`. **A recurring pitfall — the class-name globs
  (GetButton*/titleBarChild*/) must never appear literally inside a block
  comment.** Then green first try.
- **the gate**: exit 2, "decode bad" x1, content identical (sorted-match vs
  the vendor oracle; content == 8eF exactly, no regression). Skeleton
  761→801 T/W; vendor-only 1018→983 (-35: the NK2Window surface — ALL matched,
  0 NK2Window symbols remain vendor-only).
- **Future**: the colour-dialog family (ColorPanelButton/vlColorLabel/
  vlColorDialog — 40 syms), vlatan + the VLPainter arcs, setChildNo,
  NK2SkinButton drawButton/setIconSet/pixmap, then the NK2 derived family /
  the vle* component family / VLECanvasView / VLEDraw / the 243 free functions.


### INVESTIGATION (deferred — not a completed round): the VLPainter FP arc trio + vlatan/vlatan2 (the 8eH candidate)

> **RESOLVED — landed as round 8eH (§38dr) below.** The /π question was
> resolved by the authoritative objdump (the literal form is real — a vendor
> bug; **reachability CORRECTED post-8eH — the trio IS reachable, see
> §38dr's correction**: the original "dead code" claim was a scanner bug);
> Pie/Arc fully decoded (the Pie-vs-Arc center-offset
> copy-paste bug found); the cfc1-dance identified as this toolchain's
> trunc.w.d macro; the sign-flag resolved (dead state of the vendor's trig
> family). Details in §38dr.
Scoped for the next round (2026-12-17); DEFERRED as intricate (Pie/Arc are
460 B each). The durable findings, so the next round does not re-derive them:
- **vlatan(double) @0x4620b0 (216 B)** = an **atan wrapper**: sign handling
  (atan is odd — for x<0 it stores -1 to [0x647AE0], negates x, and negates
  the result at the end) + range reduction (**atan(x) = ±(π/2 − atan(1/x))**
  for |x|>1 — the `div.d $f12,1.0,x` + `sub.d π/2,·` sequence; constants
  1.0 @0x5CD3B0, π/2 @0x5CD1E8) → calls **vlatan2**. The [0x647AE0] store is
  a sign flag / errno-ish side effect (DEAD — calArc never reads it).
- **vlatan2(double) @0x461ab0 (1536 B)** = a **piecewise / binary-search atan
  approximation** (repeated `c.lt.d` threshold comparisons + branches over
  .rodata intervals). → **reproduce at the intent level via libm `atan`**: the
  vendor's is an approximation of atan, libm's atan is the exact value, and
  calArc quantizes the quotient to an INTEGER first (below) — so the difference
  is ~1e-13°, invisible AND gate-dead (the arc code never runs in the gate).
  Both are GLOBAL functions (_Z6vlatand / _Z7vlatan2d) — define them globally
  (the audit symbol surface).
- **calArc(int a1, int a2) @0x462ca0 (236 B)** = a low-precision
  **atan2(a2, a1) in degrees** (a0/this UNUSED — a pure function):
  - a1 == 0: a2>0 → 90.0, a2==0 → 0.0, a2<0 → 270.0 (the cardinal constants
    @0x5CDA38/0x5CDA40/0x5CDA48 = 0.0/90.0/270.0).
  - a1 != 0: **q = a2 / a1 (INTEGER division** — `div $a2,$a1` → lo; rs=a2 is
    the dividend); ang = vlatan((double)q) * 180.0; **a1 >= 0 → return ang**;
    **a1 < 0 → return ang/π + 180.0** (π @0x5CD1F0; the +180 = the quadrant
    fix for x<0, the standard atan2 adjustment).
  - **THE FP QUIRK (reproduce literally + document)**: the a1>=0 path returns
    atan(q)*180 (NO /π — i.e. degrees×π), while the a1<0 path returns
    atan(q)*180/π + 180 (degrees + 180). Dimensionally INCONSISTENT — the
    a1>=0 branch is missing the /π the a1<0 branch has (sanity: calArc(1,1)
    → 141.37 instead of 45; calArc(-1,1) → 135 ✓). Either a vendor bug or a
    misread of the lwc1/double loads (the constants ARE the full doubles
    180.0/π — verified by reading the .rodata). Candidate "correct" form:
    BOTH branches ÷π. Resolve next round (preferably by dynamic check or a
    careful re-read); reproduce the vendor's literal form + document.
- **Pie(int×8) @0x462d8c (460 B) / Arc(int×8) @0x462f58 (460 B)**: rect
  normalisation (the corner-swap via slt/subu + sign handling — the SAME
  pattern as 8eE's Rectangle/Ellipse), the centre + (dx,dy) offsets → **two
  calArc calls** (the start angle + the end angle), double rounding
  (**×16.0** @0x5CDA58 → cvt.w.d → cvt.d.w → sub.d → … the round-to-nearest
  idiom), then **QPainter::drawPie/drawArc(x, y, w, h, startAngle, spanAngle)**
  in 1/16° units (the ×16 confirms calArc returns DEGREES). Need a full
  decode (the 8-arg signature: the rect x/y/w/h + the two angles, or similar).
- **The constants blob** @0x5CDA38-0x5CDA58 = [0.0, 90.0, 270.0, 180.0, 16.0];
  π @0x5CD1F0, 3π/2 @0x5CD1F8, π/2 @0x5CD1E8, 1.0 @0x5CD3B0 (all read as
  full .rodata doubles — the vdis `lwc1` rendering loads only the low word,
  which is why the formula first looked dimensionally odd).
- **Recommendation**: land vlatan/vlatan2 (= libm atan, documented) + calArc
  (the literal form + the quirk documented) + Pie/Arc (full decode) as ONE
  cohesive round (the checkpoint: "the arc trio + vlatan form a cohesive
  round"). Resolve the calArc a1>=0 /π question first (it sets the formula).


### 38dr. The VLPainter FP arc trio + vlatan/vlatan2 RECONSTRUCTED (8eH) — VLPainter COMPLETE; **the cfc1-dance mystery SOLVED** (it is THIS toolchain's trunc.w.d macro — a plain C (int)double cast compiles instruction-identically) — **REACHABILITY CORRECTED post-8eH: the trio IS reachable (the original "dead code" claim was a scanner bug — see the correction at the end of this section)**
- **8eH (opie-vendor)**: vlpainter.{h,cpp} — the arc trio (calArc @0x462ca0
  236 B, Pie @0x462d8c 460 B, Arc @0x462f58 460 B) + the atan pair
  (vlatan @0x4620b0 216 B, vlatan2 @0x461ab0 1536 B — GLOBAL _Z6vlatand/
  _Z7vlatan2d) implemented. **VLPainter is now COMPLETE** (the 8eE loose
  end closed). Build green first try (no `*/`-in-comment trap); gate green
  (exit 2, "decode bad" x1, sorted-match, content == 8eG). Skeleton
  801→803 T/W, vendor-only 983→981 (all five symbols matched; Pie/Arc 456 B
  vs the vendor's 460 B; our calArc's `div zero,a2,a1` = the vendor's exact
  encoding 0x00c5001a).
- **THE REACHABILITY FINDING — CORRECTED POST-8eH (see the correction block
  at the end of this section)**: the ORIGINAL note claimed the trio was dead
  code (a whole-file scan found no .text readers of the calArc/Pie/Arc GOT
  slots 0x645020/0x645904/0x64768c). **That claim was WRONG — the scan had
  a bug: it checked `lw`'s rt field (bits 20-16) instead of its base field
  (bits 25-21) for the gp base**, so no `lw rt,off(gp)` ever matched. The
  corrected scan: **Pie is loaded at 0x463760 (a symbol-less wrapper),
  0x56491c + 0x564b68 (VLEDraw::Draw_ZLFDJ), 0x56787c + 0x567ac4
  (VLEDraw::Draw_ZLDDJ); Arc at 0x463614 (a symbol-less wrapper) + 0x58e694
  (makeFactImageSymbol)** — the trio is LIVE CODE. The two symbol-less
  wrappers (@0x4635dc Arc / @0x463728 Pie, 112 B each, in the gaps after
  Ellipse/setFontSize) take (VLPainter*, QRect*, QPoint*, QPoint*) —
  forwarding a0 unchanged + expanding rect/points to the 8 ints — and have
  no callers themselves (refactoring leftovers; only .eh_frame/.pdr
  reference them). calArc's only callers = Pie/Arc; vlatan's = calArc;
  vlatan2's = vlatan. **The implementation is UNAFFECTED** (the literal
  forms were verified against the authoritative objdump); what changes is
  the rationale: the quirks are live-code vendor bugs (whether they
  MANIFEST depends on the caller args — a VLEDraw-round question). All
  quirks reproduced LITERALLY + documented inline:
  - **calArc**: a1==0 → 90/0/270 (cardinal constants @0x5CDA40/38/48); else
    q = a2/a1 (INTEGER div), ang = vlatan((double)q)*180.0 (@0x5CDA50);
    **a1>=0 → return ang (THE QUIRK: missing the /π the a1<0 branch has —
    degrees×π, not degrees; calArc(1,1)→141.37 not 45)**; a1<0 → ang/π+180
    (@0x5CD1F0 — the correct atan2 quadrant fix in degrees). The /π question
    from the investigation note RESOLVED by the authoritative objdump: the
    literal form is real (mul.d 180 before the bgez; div.d π + add.d 180
    only on the a1<0 fall-through) — a vendor bug, not a misread.
  - **Pie vs Arc — the copy-paste bug**: Arc has the CORRECT geometry
    (cx = minX + w/2 `addu s1,s1,s5`; angle = calArc(px − cx, py − cy)
    `subu a1,a1,s1` — the standard center-to-point vector); **Pie's offset
    is INVERTED** (ox = w/2 − minX `subu s1,s1,s5`; angle = calArc(px + ox)
    `addu a1,s1,a2` — measures from (minX − w/2, minY − h/2) instead of the
    center). Reproduced literally (both).
  - **The span formula (both)**: span = (int)((end_deg − startAngle16) ×
    16.0) — a scale mismatch (1/16° units subtracted from degrees; correct
    only when startAngle == 0). The source shape was
    `(int)((calArc(...) - startAngle) * 16.0)` — int→double promotion
    (cvt.d.w) + sub.d + mul.d + the cast, matching the machine exactly.
- **THE DANCE MYSTERY SOLVED (the round's second keystone)**: the vendor's
  double→int conversions use a cfc1/cfc1/nop/ori at,v0,3/xori at,at,2/ctc1/
  cvt.w.d/ctc1 sequence (420 occurrences vendor-wide). **It is THIS
  toolchain family's `trunc.w.d` MACRO expansion** — gcc emits the 3-op
  macro form (`.set macro / trunc.w.d $f0,$f12,$4 / .set nomacro`) and
  binutils 2.17 expands it to exactly that sequence (redundant double cfc1
  included). VERIFIED: compiling a plain `(int)double` with our
  gcc 4.1.2 + as 2.17 produces an instruction-identical expansion — so the
  C casts in Pie/Arc reproduce the vendor's codegen 1:1 (our Pie: 2 dances
  + the same mul/cvt.w.d/cvt.d.w/sub.d/mul.d/jalr/jr structure; 456 B vs
  460 B). The dance does NOT touch the RM field (FCR31[13:12]) — it forces
  FCSR bits 1:0 = 01 around the conversion (a toolchain-generation artifact;
  on real hardware the bits are ignored). QEMU micro-test: ambient FCSR=0
  (RM=0) with cvt.w.d truncates (2.7→2, 1.5→1, 44.9375→44); the
  dance-modified FCSR made cvt.w.d return garbage under qemu-mipsel 10.0.13
  in a standalone test — never executed at the gate (the gate never
  draws arcs), noted for the record. **Lesson: a plain C (int) cast is the
  faithful reproduction — no inline asm needed.**
- **vlatan/vlatan2 → libm atan at the intent level** (as scoped): vlatan =
  the atan wrapper (odd-function sign handling + the |x|>1 range reduction
  atan(x) = ±(π/2 − atan(1/x)); constants 1.0 @0x5CD3B0, π/2 @0x5CD1E8) →
  vlatan2 = the 1536 B piecewise/binary-search atan core. **The sign-flag
  mystery resolved**: the flag is a shared .bss int (0x647ae0) reached via
  the pointer slot at GOT-0x646704 (baked 0x647ae0, no reloc) — referenced
  by exactly 5 sites, ALL inside the vendor's trig family (vlasin @0x461798,
  vlatan, vltan2 ×2, one more at 0x462bf4 in the symbol-less helper region
  0x462188-0x462ca0) — dead state, an artifact of their hand-written
  odd-function symmetry; no external readers. libm atan needs no equivalent;
  calArc quantizes the quotient to an int first anyway (~1e-13° difference,
  invisible + gate-dead). Both defined as GLOBAL free functions (the symbol
  surface); our builds tail-jump to atan@plt (28 B each).
- **The trig family context for future rounds**: the vendor carries a whole
  hand-written math family — vlsqrt @0x461714, vlasin @0x461798, vlatan2
  @0x461ab0, vlatan @0x4620b0, vltan2 (…0x46261c region) + ~2.8 KB of
  symbol-less helpers (0x462188-0x462ca0) — all part of the 243 free
  functions; the libm-intent approach applies family-wide.
- **Toolchain notes for the record**: this binutils 2.17 rejects symbolic
  register names (`jr ra` fails; numeric `$31` works — gcc has always emitted
  numeric names, so the skeleton never hit it) and needs `.set macro` for
  trunc.w.d/srli pseudo-forms when hand-writing asm (gcc's own output works
  end-to-end). The vendor binary has NO .MIPS.abiflags (old toolchain).
- **Future**: the colour-dialog family (ColorPanelButton/vlColorLabel/
  vlColorDialog — **54 syms, ~10 KB; LIVE (see the correction below); the
  hierarchies decoded: vlColorLabel : QLabel, ColorPanelButton : QFrame,
  vlColorDialog : NK2Dialog** — the vtables decoded in full),
  NK2SkinButton pixmap/drawButton/setIconSet, setChildNo, NK2MultiLineEdit,
  the NK2 derived family, the vle* component family, VLECanvasView (94),
  VLEDraw (53), VLEMainWindow (32), VLEVarbCurve (42), the remaining free
  functions (the trig family included).

#### CORRECTION (post-8eH, same day — the round's "dead code" claim was WRONG)
- **The error**: §38dr's original keystone claimed the arc trio was dead
  code (no caller loads the GOT slots). It was based on a **scanner bug**:
  the GOT-load scan extracted the **rt field (bits 20-16)** of `lw rt,off(gp)`
  instead of the **base field (bits 25-21)** — so it only ever matched loads
  INTO $gp (never real) and reported "NO LOADERS" for everything. The
  corrected scan (base = bits 25-21 == 28) found the real callers (listed in
  the corrected keystone bullet above): **Pie ← VLEDraw::Draw_ZLFDJ (×2) +
  VLEDraw::Draw_ZLDDJ (×2) + the symbol-less wrapper @0x463728; Arc ←
  makeFactImageSymbol + the wrapper @0x4635dc**. The trio is LIVE.
- **What stands**: the implementation (the literal forms — verified against
  the authoritative objdump instruction-by-instruction), the cfc1-dance /
  trunc.w.d-macro finding, the sign-flag resolution, the gate results. The
  8eH commit messages retain the wrong claim (history is not rewritten);
  this block + the corrected bullets + the fixed vlpainter.{h,cpp} comments
  (a follow-up opie-vendor commit) are the record.
- **What the correction also revealed** (the same buggy scan had been used
  for the colour-family scoping): **the colour-dialog family is LIVE too** —
  vlColorLabel's ctor is loaded at 8 sites (incl. **VLNoteEdit::initUI**
  @0x4693bc), vlColorDialog's at 4 (incl. **VLEMainWindow::
  procBackgroundColor** @0x51c5c8), ColorPanelButton's by
  vlColorDialog::addColor @0x467788, vlColorLabel::getColor at 10 sites
  (incl. VLNoteEdit::saveData). Plus: vlColorLabel::paintEvent +
  mouseReleaseEvent contain **§9c zero-slot calls + a zero-slot data load →
  NULL deref** (slots 0x6448A4/0x646F10/0x64651C — zero + no reloc,
  readelf-verified) — the 8eI questions (how does the shipped app survive
  painting a vlColorLabel? — the label may never paint, or the vendor really
  does crash there; the gate never covers it). The hierarchies from the
  vtable decode: **vlColorLabel : QLabel** (116 primary fns + the QPD
  secondary @word 118, vptr +488 ✓ standard MI), **ColorPanelButton :
  QFrame** (108 fns — NOT QPushButton), **vlColorDialog : NK2Dialog** (its
  vtable embeds NK2Dialog's titlebar surface — setCaption/hide/
  keyPressEvent/resizeEvent/closeEvent/GetButton-*/ButtonClicked + 5
  thunks — + the NMTitleButtonsInterface secondary vtable @word 120,
  **ott = -168** (the iface subobject sits at +168 in NMQDialog) + the
  QWidget::setGeometry(QRect)/setWState/setWFlags LOCAL trio @0x45db40/
  0x45db94/0x45dba8 in the label/button vtables — a vendor link artifact;
  behaviourally identical to our libqt imports).
- **Tooling lesson (durable)**: any GOT-load/caller scan MUST extract the
  base field at bits 25-21 for `lw rt,off(base)` — and a "no callers"
  conclusion from such a scan is only as good as the field extraction. The
  corrected scanner is the reference for the colour-family + VLEDraw rounds.


### INVESTIGATION (scoped — the 8eI candidate): vlColorLabel : QLabel — the first of the colour-dialog family (LIVE code)
Scoped post-8eH-correction (2026-12-17); NOT yet implemented. The family
is live (see §38dr's CORRECTION block): vlColorLabel's ctor ← VLNoteEdit::
initUI @0x4693bc (+7 more), getColor ← 10 sites (incl. VLNoteEdit::
saveData). The three hierarchies are vtable-decoded (§38dr correction):
vlColorLabel : QLabel (116 primary fns + the QPD secondary; vptr [this+0]=
vtable+8, [this+36]=vtable+488 ✓ standard MI), ColorPanelButton : QFrame
(NOT QPushButton — 108 fns), vlColorDialog : NK2Dialog (the titlebar
surface embedded + the iface secondary vtable @word 120, ott=-168 — the
iface at +168 in NMQDialog). The local QWidget::setGeometry(QRect)/
setWState/setWFlags trio @0x45db40/0x45db94/0x45dba8 (slots [50]/[93]/[94]
of the label/button vtables) = a vendor link artifact (local copies of
libqt virtuals — behaviourally identical to our imports; the audit will
show them vendor-only).
**Methods decoded so far (vlColorLabel):**
- **ctor @0x46679c (248 B)**: QLabel::QLabel(parent, name, 0) → the vptr
  pair → **[this+228] = 0 (pix); [this+232] = 0x40000000 = RGB_INVALID
  (qcolor.h:46) — SOLVED: the default-invalid QColor() state
  (qcolor.h:152: `QColor() { rgbVal = RGB_INVALID; pix = 0; }`), then
  overwritten** → **QColor::operator=(&(+228), colorArg)** → **TWO §9c
  zero-slot calls**: (a0=this, a1=this+228) and (a0=this, a1=36) — slots
  read 0x0 (the (this,36) one smells like setFocusPolicy-ish or a
  QPaintDevice thing — PENDING). NOTE: **QColor (Qt 2.3.10) = {uint pix;
  QRgb rgbVal;} = 8 B** (qcolor.h:146-147 — NOT a {QColorData*, QString}
  pair; that was a wrong recollection, corrected here).
- **getColor @0x4665ec (108 B)** — **sret** (the o32 rule VERIFIED by test:
  an 8-byte class with a USER-DEFINED copy constructor → hidden dest ptr in
  a0 + returned in v0; QColor has one → sret even at 8 B; our gcc follows
  the same rule → self-consistent): **m_color(+228) =
  *(QColor*)(this+92); return copy(+228)** — THE +92 MYSTERY: a SECOND
  color member that NO vlColorLabel method writes (ctor/drawNewColor write
  +228 only) — is +92 a QLabel-base member type-punned?? (QLabel's members
  = ltext/lpixmap/lmovie/lbuddy + the QFrame/QWidget bases — sizeof(QLabel)
  in Qt 2.3.10 — CHECK with a test compile against the rootfs headers) or
  does a base/vtable path write it? PENDING — the round's key question.
- **drawNewColor @0x466658 (156 B)**: m_color(+228) = arg; **vtable[20] =
  QWidget::setBackgroundColor(&m_color)**; emit **retrnColor(copy of
  m_color)** (the moc signal @0x5b402c 528 B — the VENDOR'S TYPO'D NAME
  "retrnColor" — reproduce the typo; the moc slot order will show it).
- **mouseReleaseEvent @0x466b5c (292 B)**: QColor tmp1(sp+24) = *(this+92)
  (the +92 member again!) → **vlColorDialog dlg(sp+32, tmp1, this, 0)** →
  **connect(&dlg, "2selected (const QColor &)", this, "1drawNewColor(const
  QColor &)")** (the digit-prefix + SPACE artefacts — plain names per the
  nk2dialog precedent; note the vendor string has a space after
  "selected") → **dlg.exec()** (NK2Dialog::exec @0x43a5f4 28 B — modal) →
  **§9c zero-slot call (this, event)** (slot 0x64651C — zero + no reloc,
  readelf-verified; intent PENDING — a base QLabel::mouseReleaseEvent(e)?
  event->ignore()? — §9c precedent: reproduce intent + document) → dlg
  dtor (normal + exception paths).
- **paintEvent @0x4664b8 (308 B)**: **§9c zero-slot call** (slot 0x6448A4,
  args PENDING — the prologue was filtered; s0 = a0 after) → QPainter
  p(sp+32); **p.begin((QPaintDevice*)(s0+36))** → **§9c zero-slot DATA load
  (slot 0x646F10 = 0) → `lw a1,0(v0)` = NULL DEREF → setPen([NULL])** →
  the rect math: v0 = [v1+12]-[v1+0]+1 / a3 = [v1+8]-[v1+76]+1 (v1 = s0+76
  — a rect member at +76?? PENDING) → drawRect(0, 0, w, h) → end + dtor.
  **THE 8eI KEY QUESTION: this paintEvent crashes if it runs (NULL deref)
  — yet VLNoteEdit::initUI constructs the label — does the shipped app
  crash when the label paints, or is the label never painted/shown? The
  gate never covers it. The §9c precedent applies: reproduce intent +
  document — but the intent of the zero-slot setPen arg is UNRESOLVABLE
  from the file (the slot is permanently zero) → document as a §9c stub
  with the blueprint.**
- **dtors**: D1 @0x4666f4 (88 B) + D2 @0x46674c (40 B) + the QPD-secondary
  dtor thunks @0x466f80/0x466fa4 (36 B each). **moc**: className @0x5b3d20,
  staticMetaObject @0x5b3d38 (396 B), initMetaObject @0x5b3f7c, metaObject
  @0x5b4570, signal **retrnColor @0x5b402c (528 B)** — our Q_OBJECT build
  emits the moc family automatically (the typo'd signal name must be in
  the header).
**Remaining for 8eI**: the +92/+228 member-map resolution (sizeof(QLabel)
test compile + a ctor-caller decode — the +232 = RGB_INVALID word and the
sret rule are SOLVED, see above), the two ctor §9c calls' intent,
paintEvent's full prologue (+76 rect member?) + the §9c stubs'
documentation, then implement + build + gate + commit.


### 38ds. vlColorLabel RECONSTRUCTED (8eI) — the colour family's first class (LIVE); the +92 mystery SOLVED (QWidget::bg_col — qwidget.h:582); the family is **crash-if-run §9c** (all five slots zero + no reloc); mouseReleaseEvent stubbed pending vlColorDialog (8eK)
- **8eI (opie-vendor)**: NEW skeleton vlcolorlabel.{h,cpp} + Makefile
  GROUPS/MOCGROUPS (Q_OBJECT). **vlColorLabel : QLabel** — sizeof = **236 =
  QLabel(228) + EXACTLY ONE own member: QColor m_color @+228** (verified by
  the ctor-call site: VLNoteEdit::initUI @0x4693bc does `operator new(236)`
  + the 3-arg ctor call). The vtable @0x63f128 (524 B = 116 primary fns +
  the QPD secondary @word 118; vptrs [this+0]=vtable+8 / [this+36]=vtable+
  488 — standard MI §38dl).
- **THE MEMBER MAP — PROBED (the round's enabler)**: a sizeof/offsetof test
  compiled against the tree's qt-2.3.10 headers + run under qemu (the
  -Dprivate=public probe hack) gave: QObject=36 QPaintDevice=12 QWidget=156
  QFrame=188 **QLabel=228** QColor=8 QString=4 QRect=16; **fpos@68,
  crect@76, bg_col@92, pal@100** (QPalette = 4 B PIMPL), frect@156,
  ltext@188, lpixmap@192, lmovie@196, lbuddy@200. **THE +92 MYSTERY
  SOLVED: +92 = QWidget::bg_col (qwidget.h:582 — the widget's BACKGROUND
  colour, sitting between crect (76..92) and pal (100))** — getColor's raw
  `*(QColor*)(this+92)` read = the private base member (the vendor's source
  reached it via an offset cast / header hack — the machine is a raw read).
- **Methods (all decoded; the §9c calls stubbed + documented)**:
  - **ctor @0x46679c (248 B)**: QLabel(parent, name, 0) → the vptr pair →
    the m_color default (the vendor writes [228]=0 (pix) + [232]=0x40000000
    = **RGB_INVALID (qcolor.h:46)** — the invalid QColor() state,
    qcolor.h:152 — then QColor::operator=(&m_color, color); our member
    default-construction is the same semantics) → **TWO §9c zero-slot
    calls** (this,&m_color) @0x6453EC + (this,36) @0x64631C (both zero +
    no reloc — intent UNRESOLVABLE; candidates documented: a
    setBackgroundColor-ish / emit-ish initialiser; a frame/flags-ish setter
    (36 = 0x24 under QFrame's MShape=0xf)). Our ctor = 188 B (the §9c
    sequences omitted).
  - **getColor @0x4665ec (108 B — OUR SIZE IDENTICAL)**: sret (QColor has a
    user-defined copy ctor → the hidden-pointer return rule); the vendor:
    m_color = bg_col(+92); return copy(m_color). Reproduced with the PUBLIC
    accessor: `m_color = backgroundColor(); return m_color;` (qwidget.h:224
    — `const QColor&` = &bg_col — same value + side effect; the vendor's
    raw private read is not reconstructable without the hack).
  - **paintEvent @0x4664b8 (308 B; ours 284)**: the vendor: §9c call
    (this,event) @0x6448A4 (intent: the base QWidget::paintEvent extend-
    call — not reproduced) → QPainter p; p.begin((QPaintDevice*)(this+36))
    (the implicit conversion ✓) → **§9c: setPen's colour = *[0x646F10] (a
    permanently-zero DATA import → NULL deref if run)** → the rect math
    w = [84]-[76]+1, h = [88]-[80]+1 = **crect's inlined PUBLIC
    width()/height()** (the corners x1/y1/x2/y2 are PRIVATE — qrect.h:130-
    133 — so the vendor's source used rect().width()/height(), inlined to
    the raw corner reads ✓) → drawRect(0,0,w,h) → end + ~QPainter.
    Ours: begin(this) + setPen(m_color) (the §9c colour semantically = the
    label's colour — m_color, kept in sync by ctor/drawNewColor) +
    drawRect(0,0,r.width(),r.height()) + end.
  - **mouseReleaseEvent @0x466b5c (292 B) — STUBBED (ours 8 B) pending
    vlColorDialog (8eK)** — the FULL blueprint is in the cpp: QColor tmp =
    bg_col → stack vlColorDialog dlg(tmp, this, 0) (ctor @0x4681b0 1708 B)
    → connect(&dlg, "selected(const QColor&)", this, "drawNewColor(const
    QColor&)") (the vendor's strings "2selected (const QColor &)" /
    "1drawNewColor(const QColor &)" — the digit+space artefact, nk2dialog
    precedent) → **dlg.exec()** (NK2Dialog::exec @0x43a5f4 28 B — MODAL;
    selected → drawNewColor updates the swatch) → §9c (this,event) @0x64651C
    (intent: the base mouseReleaseEvent pass-down) → dlg dtor (normal +
    exception paths).
  - **drawNewColor @0x466658 (156 B — OUR SIZE IDENTICAL)**: m_color = arg;
    vtable[20] = QWidget::setBackgroundColor(&m_color) (→ bg_col — the
    swatch's background IS the colour); emit **retrnColor** — the vendor's
    TYPO preserved ("retrn", not "return"): the moc signature string
    @0x5d3680 = **'retrnColor(QColor)' — QColor BY VALUE** (the E-rule
    hidden pointer: the emit copies m_color to a stack temp + passes its
    address — matches the machine).
- **THE ABI FINDINGS (verified by test compile)**: the **"E" mangling =
  non-trivial-class-by-value (the o32 hidden-pointer ABI)** — our gcc 4.1.2
  mangles `T(QColor, QWidget*, char*)` as _ZN1TC1E6QColorP7QWidgetPc —
  IDENTICAL to the vendor's _ZN12vlColorLabelC1E6QColorP7QWidgetPc (the
  vendor's own libqt carries the pattern: _ZN7QStringC1E5QChar). The sret
  rule: an 8-byte class with a user-defined copy ctor → hidden dest ptr in
  a0 + returned in v0 (verified; QColor has one → sret at 8 B). **Qt 2.3.10's
  QColor = {uint pix; QRgb rgbVal;} = 8 B** (qcolor.h:146-147 — NOT a
  {QColorData*, QString} pair; the earlier recollection corrected).
- **THE §9c CRASH-IF-RUN FAMILY (the round's key context)**: ALL five slots
  readelf-verified zero + no reloc (0x6453EC/0x64631C ctor, 0x6448A4/
  0x646F10 paintEvent, 0x64651C mouseRelease) → the vendor's ctor/paint/
  mouseRelease **crash if executed** (jump to 0 / NULL deref) → the family
  never ran in a working shipped app (or the app crashes in those flows —
  consistent with the family's quirk-riddled, §38dr-corrected-live-but-
  crash-if-run nature). The gate never covers it (headless). Per the §9c
  precedent: stub + document (intent where resolvable, blueprint where
  not).
- **THE SYMBOL SURFACE**: 14 vendor symbols matched (0 vlColorLabel remain
  vendor-only). Sizes IDENTICAL: getColor 108, drawNewColor 156, D0 88, D1
  40, the thunks 36/36, **retrnColor 528, staticMetaObject 396,
  initMetaObject 176, className 24, metaObject 28** — the moc family
  matches size-for-size. Different: ctor 188 vs 248, paintEvent 284 vs 308,
  mouseRelease 8 vs 292 (the §9c stubs). Skeleton-only extras: D2,
  _GLOBAL__I/D, tr×2 (the precedents).
- **BUILD**: green (one fix: QRect's x1/y1/x2/y2 are PRIVATE — the paintEvent
  uses the public width()/height() — which is what the vendor's inlined
  accessors were anyway). No `*/`-in-comment trap. **Gate**: green (exit 2,
  "decode bad" x1, sorted-match, content == 8eH). Skeleton 803→821 T/W,
  vendor-only 981→967.
- **Future**: ColorPanelButton : QFrame (8eJ — the setActive
  [this+196]=(flags&~2)|b quirk + setFrameStyle(50) vtable[100] tail,
  §38d-scoped), vlColorDialog : NK2Dialog (8eK — the 1708 B ctor + addColor
  + clickOk + showChoiceColor + the iface secondary vtable ott=-168; wires
  vlColorLabel::mouseReleaseEvent), then the queue (NK2SkinButton
  pixmap/drawButton, setChildNo, NK2MultiLineEdit, the NK2 derived family,
  VLECanvasView, VLEDraw, ...).


### 38dt. ColorPanelButton RECONSTRUCTED (8eJ) — the colour-swatch BUTTON (QFrame base, sizeof 200 = 188 + m_color@188 + m_state@196); the setActive store-only-when-active + the uninitialized-m_state + the enter/leave delay-slot gating — all quirks reproduced; the §9c setGeometry intent RECONSTRUCTED (the only resolvable one yet)
- **8eJ (opie-vendor)**: NEW skeleton colorpanelbutton.{h,cpp} + Makefile
  GROUPS/MOCGROUPS (Q_OBJECT). **ColorPanelButton : QFrame** (NOT
  QPushButton — the vtable @0x63f558 (492 B = 108 primary fns + the QPD
  secondary @word 110; vptrs [this+0]=vtable+8 / [this+36]=vtable+456 —
  standard MI §38dl; [52]/[54]/[75]/[83]/[100-109] = the QFrame group;
  vtable[100] = QFrame::setFrameStyle(int)). **sizeof = 200** (verified by
  the ctor-call site: vlColorDialog::addColor @0x467788 does `operator
  new(200)`) = QFrame(188) + **QColor m_color @+188** + **int m_state
  @+196**.
- **The ctor @0x4675cc (300 B — OUR SIZE IDENTICAL)**: QFrame(parent,
  name, **WFlags f = the ctor's bool param (0/1)**, **bool = TRUE**) — the
  qframe.h:61 signature (QFrame(QWidget*, const char*, WFlags f=0, bool =
  TRUE)); the bool param goes to QFrame's WFlags, NOT to setActive →
  m_color's invalid default ([188]=0/[192]=RGB_INVALID — same pattern as
  vlColorLabel) + QColor::operator= → **§9c: setGeometry(x, y, 20, 20)
  via the permanently-zero slot 0x644B50** (zero + no reloc,
  readelf-verified — crash-if-run; the intent RESOLVABLE: the only 5-int
  (this,...) candidate = QWidget::setGeometry — the 20×20 swatch button at
  (x,y) — **RECONSTRUCTED with the direct call** — the first §9c call whose
  intent was unambiguous enough to reconstruct) → **setActive(FALSE)
  UNCONDITIONAL** (the direct local call, a1 = zero in the delay slot —
  the ctor's bool param does NOT reach setActive).
- **THE UNINITIALIZED m_state**: the ctor NEVER writes [196] (operator new
  = malloc garbage; setActive(false) doesn't store — the quirk) → the
  member is garbage-at-birth until the first setActive(true). Reproduced
  (the member stays uninitialized — same garbage semantics).
- **setActive @0x466fd0 (84 B; ours 64)**: v = (m_state & ~2) | (b & 1);
  **if (v & 1) m_state = v;** — THE QUIRK (the §38d-scoped
  store-only-when-active: deactivating leaves the old flags, incl. the old
  active bit, in place) → the tail: **vtable[100] =
  QFrame::setFrameStyle(50) on BOTH paths** (a1 = 50 set before the
  branch).
- **enterEvent @0x467024 / leaveEvent @0x467058 (52 B each — OUR SIZES
  IDENTICAL)**: the **beqz delay-slot pattern**: `v0 = m_state & 1; beqz
  v0 → tail; li a1,50 (DELAY SLOT — executes on BOTH paths); active →
  plain jr ra (the a1 dead)` → **enter: if active return, else
  setFrameStyle(50); leave: if active return, else setFrameStyle(0)** —
  the hover frame applies only when NOT active (the selected button keeps
  its own frame).
- **paintEvent @0x467208 (416 B; ours 400)**: §9c base-paint call
  (this,event) via **0x6448A4 — THE SAME slot as vlColorLabel::paintEvent's
  (the family's shared broken import** — the intent = the base
  QFrame/QWidget::paintEvent extend-call; documented, not reproduced, the
  §38ds precedent) → QPainter p(sp+40); p.begin((QPaintDevice*)(this+36))
  → **QBrush brush(sp+32, &m_color, style=1 = Qt::SolidPattern**
  (qnamespace.h:557-559: NoBrush=0, SolidPattern=1 — the solid swatch
  fill) → **p.fillRect(2, 2, 18, 18, brush)** (the 20×20 button minus the
  2px margin) → ~QBrush → **§9c: p.setPen(*[0x646F10]) — THE SAME broken
  data slot as vlColorLabel's** (NULL deref if run; target unresolvable;
  reconstructed with m_color, consistent) → **p.drawRect(2, 2, 18, 18)**
  (the border) → end + ~QPainter.
- **mousePressEvent @0x4671d0 (28 B; ours 8)** — the ENTIRE body = ONE §9c
  permanently-zero GOT-slot call (**0x647574 — a DIFFERENT slot**) with
  (this, event) — intent unresolvable (the base pass-down is the obvious
  candidate — the (this, QMouseEvent*) shape matches paintEvent's
  base-call §9c — though via a different slot) → **STUBBED + documented**.
- **mouseReleaseEvent @0x4671ec (28 B — OUR SIZE IDENTICAL)**:
  **emit selected(&m_color)** — the direct local call @0x5b4ab4 (the moc
  signal, 500 B) with a1 = this+188 in the jr's delay slot.
- **THE COLOR FLOW (the connect chain, decoded via addColor @0x467788)**:
  vlColorDialog::addColor creates one button per colour
  (new(200), parent = the dialog, name = 0, bool = 0) +
  **QObject::connect(button, "2selected (const QColor &)" @0x5CDCD0,
  dialog, "1showChoiceColor(const QColor &)" @0x5CDD30)** — the digit +
  space artefact (nk2dialog precedent — plain names). So: click →
  selected(m_color) → the dialog's showChoiceColor. (vlColorLabel's mRE
  connects the SAME "2selected" string → "1drawNewColor" @0x5CDECC — the
  two connect sites share the signal string.)
- **THE SYMBOL SURFACE**: 16 vendor symbols matched (0 ColorPanelButton
  remain vendor-only). Sizes IDENTICAL: ctor 300, enter/leave 52,
  mouseRelease 28, D0 88, D1 40, the thunks 36/36, **selected 500,
  staticMetaObject 260, initMetaObject 176, className 24, metaObject 28,
  the vtable 492**. Different: setActive 64 vs 84 (the tail-call
  structure), paintEvent 400 vs 416 (the §9c sequences omitted),
  mousePress 8 vs 28 (the stub). Skeleton-only extras: D2, _GLOBAL__I/D,
  tr×2 (the precedents).
- **BUILD**: green first try (the WFlags(active) cast + Qt::SolidPattern +
  QFrame's unnamed bool param — all fine). No `*/`-in-comment trap.
  **Gate**: green (exit 2, "decode bad" x1, sorted-match, content == 8eI).
  Skeleton 821→841 T/W, vendor-only 967→951.
- **Future**: **8eK = vlColorDialog : NK2Dialog** (the 1708 B ctor +
  addColor — now fully understood + clickOk + showChoiceColor + getColor +
  mouseReleaseEvent + the moc family; the iface secondary vtable ott=-168
  — the iface at +168 in NMQDialog; the NK2Dialog titlebar surface already
  reconstructed (§3a/8eF); **wires vlColorLabel::mouseReleaseEvent** — the
  stub's blueprint), then the queue (NK2SkinButton pixmap/drawButton,
  setChildNo, NK2MultiLineEdit, the NK2 derived family, VLECanvasView,
  VLEDraw, ...).


### 38du. vlColorDialog RECONSTRUCTED (8eK) — the colour family COMPLETE (label + button + dialog + the vlColorLabel::mouseReleaseEvent wiring); the 1708 B ctor fully decoded (30-colour grid + preview + OK/Cancel + QAccel); the iface secondary vtable ott=-168 confirmed by our own _ZThn168_ thunks; the vtable 528 B size-identical
- **8eK (opie-vendor)**: NEW skeleton vlcolordialog.{h,cpp} + Makefile
  GROUPS/MOCGROUPS (Q_OBJECT) + **vlcolorlabel.cpp's mouseReleaseEvent
  WIRED** (the 8eI stub → the full decoded behaviour now that vlColorDialog
  exists). **vlColorDialog : NK2Dialog** — the vtable @0x63f348 (528 B)
  embeds NK2Dialog's titlebar surface (setCaption/hide/keyPressEvent/
  resizeEvent/closeEvent/GetButton-* overrides + ButtonClicked + the 5
  thunks — all §3a/8eF-reconstructed) + the NMTitleButtonsInterface
  secondary vtable @word 120 (**ott = -168** — the iface subobject at +168
  in NMQDialog : QDialog, public NMTitleButtonsInterface) + the
  QWidget::setGeometry(QRect)/setWState/setWFlags LOCAL trio @0x45db40/
  0x45db94/0x45dba8 (the vendor link artifact — behaviourally identical to
  our libqt imports). **sizeof = 248** = NK2Dialog(236 — m_caption@+232,
  QString = 4 B) + QLabel* m_preview@+236 + QPushButton* m_okButton@+240 +
  QPushButton* m_cancelButton@+244. **OUR VTABLE = 528 B — SIZE-IDENTICAL
  to the vendor's**, and our build emits the **_ZThn168_ dtor thunks** —
  the compiler's own iface-adjusted thunks confirm the -168 MI structure ✓.
- **THE CTOR @0x4681b0 (1708 B; ours 1704) — FULLY DECODED**:
  NK2Dialog(parent, name, flags=1, modal=1, f=0) (the base @0x43b1ec — the
  same 5-arg call) → the vptr trio ([+0]=vtable+8, [+36]=vtable+452 — QPD,
  [+168]=vtable+496 — iface) → **setFixedSize(180, 160)** → **widget_flags
  &= ~(WStyle_Minimize|WStyle_ContextHelp)** (the vendor's raw write to
  the PRIVATE widget_flags@+60 — probed: widget_state@56/widget_flags@60;
  the mask -16897 = ~0x4200 = 0x200|0x4000 ✓ qnamespace.h:158/163;
  reproduced with the offset cast + documented) → **setCaption(tr("颜色设
  置"))** (the GBK @0x5CDD54 — "colour settings") → **SetCustomButtons(0)**
  (the NON-virtual iface member — nmtitlebuttonsinterface.h:35 — the direct
  import call with a0 = this+168 ✓ the compiler's MI adjustment) → **THE
  30-COLOUR GRID**: the .data palette @0x644330 (30 × 12 B = RGB triples —
  dumped + verified: the grayscale ramp 255/200/150/100/50/0 + 24 hues at
  two intensity levels) via the nested loops (rows s4=0,6,12,18,24 →
  y=10+20·row; cols s0=10..135 step 25 → x=10+25·col; idx = row·6+col) →
  **addColor(palette[idx], x, y)** ×30 → the preview **QLabel("", this, 0,
  0)** (new(228) = sizeof(QLabel)) @m_preview → setGeometry(20, 120, 30,
  40) (vtable[49]) → **setBackgroundColor(initial colour)** (vtable[20] —
  the preview's bg_col IS the dialog's current-colour state) → the OK
  **QPushButton(tr("确定"))** ("OK") @m_okButton → setGeometry(80, 125, 24,
  40) → connect(released() → clickOk()) → the Cancel **QPushButton(tr("取
  消"))** ("cancel") @m_cancelButton → setGeometry(125, 125, 24, 40) →
  connect(released() → close()) (close() IS a QWidget public slot —
  qwidget.h:345) → **QAccel(this)** (parented — no member) → insertItem
  (**Key_Enter = 0x1005 = 4101** — qnamespace.h:247) → connectItem(id,
  this, "clickOk()"). The GBK strings use the vlmainwnd.cpp hex-escape
  convention.
- **addColor @0x4676f8 (280 B — OUR SIZE IDENTICAL)**: QColor c(rgb[0],
  rgb[1], rgb[2]) — the machine = the library QColor::setRgb call on the
  raw stack slot = the inline 3-int ctor (qcolor.h) ✓ → new ColorPanelButton
  (c, x, y, this, 0, false) (new(200) ✓ §38dt) → connect(button, "selected
  (const QColor&)", this, "showChoiceColor(const QColor&)") (the vendor's
  "2selected (const QColor &)" @0x5CDCD0 / "1showChoiceColor(const QColor
  &)" @0x5CDD30 — the digit+space artefact, plain names per the precedent).
- **showChoiceColor @0x46708c (32 B — IDENTICAL)**: the preview's
  setBackgroundColor(color) (vtable[20] tail, a1 = the colour arg) — the
  grid's selected → here → the preview IS the current-colour state.
- **getColor @0x4670ac (72 B — IDENTICAL)**: the sret copy of the preview's
  bg_col — the vendor's raw +92 read (the private base member — the §38ds
  pattern) → reproduced via the public backgroundColor() accessor
  (qwidget.h:224 — public, const QColor& = &bg_col).
- **clickOk @0x4674d4 (80 B — IDENTICAL)**: emit selected(&preview-bg_col)
  (the direct local call @0x5b4ca8 — the moc signal, 500 B) → the tail:
  vtable[101] = **QDialog::accept()** — the OK button's released + the
  QAccel's Key_Enter → here → the dialog closes with the current colour.
- **mouseReleaseEvent @0x4670f4 (28 B; ours 8)** — the ENTIRE body = ONE
  §9c permanently-zero slot call (**0x64651C — THE SAME slot as
  vlColorLabel::mouseReleaseEvent's** — the family's shared broken import;
  crash-if-run; the intent = the base pass-down) → STUBBED + documented.
- **THE COLOUR FLOW (complete)**: grid click → ColorPanelButton's
  mouseRelease → emit selected(m_color) → showChoiceColor → the preview's
  setBackgroundColor → clickOk (OK/Enter) → emit selected(preview bg_col) +
  accept() → the caller (vlColorLabel::mRE's connect → drawNewColor;
  VLEMainWindow::procBackgroundColor's exec-result check → its own use).
- **vlColorLabel::mouseReleaseEvent WIRED (288 B — vendor 292)**: the 8eI
  blueprint implemented now that vlColorDialog exists: QColor tmp =
  backgroundColor() → stack vlColorDialog dlg(tmp, this, 0) → connect(&dlg,
  "selected(const QColor&)", this, "drawNewColor(const QColor&)") (the moc
  signature strings match the vendor's: 'selected(const QColor&)' @0x5D36E4
  / 'drawNewColor(const QColor&)' @0x5D3664) → dlg.exec() (NK2Dialog::exec
  §3a — modal) — the §9c trailing base-call documented, not reproduced.
- **THE TWO SYMBOL-LESS DEAD ARTIFACTS @0x468860/0x468980** (the NK2Dialog
  base ctor + the vlColorDialog vtable + a QColor copy from a §9c NULL slot
  + a stack-dialog ctor/dtor — frame 312 each): **UNREACHABLE** — no GOT
  slot, no baked reference, no caller (whole-file scan) — crash-if-run
  anyway (§9c). Documented, NOT reconstructed (no symbols → no audit
  impact). (The vlColorLabel/ColorPanelButton symbol-less wrappers @0x4635dc
  /0x463728 — §38dr — likewise caller-less.)
- **THE SYMBOL SURFACE**: 18 vendor symbols matched (0 vlColorDialog
  vendor-only). Sizes IDENTICAL: showChoiceColor 32, staticMetaObject 464,
  initMetaObject 176, clickOk 80, addColor 280, getColor 72, **selected
  500**, D0 96, D1 48, className 24, metaObject 28, the thunks 36×4
  (**including our _ZThn168_ pair** — the iface adjustment), **the vtable
  528**. Near-identical: ctor 1704 vs 1708. Different: mouseRelease 8 vs
  28 (§9c stub). Skeleton-only extras: D2, _GLOBAL__I/D, tr (2-arg variant)
  (the precedents).
- **BUILD**: green after ONE `*/`-in-comment iteration — vlcolordialog.h's
  "GetButton-*/ButtonClicked" terminated the comment early (the 8eF/8eG
  pitfall — rephrased to "the GetButton-* overrides"). **Gate**: green
  (exit 2, "decode bad" x1, sorted-match, content == 8eJ — also re-verified
  after the vlColorLabel wiring). Skeleton 841→862 T/W, vendor-only
  951→933. **THE COLOUR-DIALOG FAMILY IS COMPLETE.**
- **Future**: the queue — NK2SkinButton pixmap/drawButton/setIconSet,
  setChildNo, NK2MultiLineEdit, the NK2 derived family, the vle* component
  family, VLECanvasView (94), VLEDraw (53), VLEMainWindow (32), VLEVarbCurve
  (42), the 243 free functions (the trig family included).


### 38dv. NK2SkinButton's trio IMPLEMENTED (8eL) — setIconSet + pixmap(E_STATE) + pixmap(); the state-bit member identities RESOLVED (widget_state&WState_Disabled ≡ !isEnabled(), QButton::buttonDown ≡ isDown(), the fallback .data/.clut check DEAD); drawButton DECODED-SHAPED + deferred with scoping (a new §9c disabled-setPen instance found)
- **8eL (opie-vendor)**: nk2skinbutton.{h,cpp} — the three deferred stubs
  from 8eB IMPLEMENTED; drawButton stays stubbed (the scoping in the cpp +
  this note — the quality-first deferral). The symbol surface is UNCHANGED
  (the trio were existing stub symbols — skeleton 862, vendor-only 933).
  Gate green (exit 2, "decode bad" x1, sorted-match, content == 8eK).
- **setIconSet @0x43c5a0 (384 B)**: the three QIconSet::pixmap(Size, Mode)
  extractions (each via a stack QPixmap temp + operator= + ~QPixmap — the
  sret materialisation): **m_pmNormal = pixmap(Automatic, Normal);
  m_pmPressed = pixmap(Automatic, Active); m_pmState2 = pixmap(Automatic,
  Disabled)** (QIconSet::Size {Automatic=0, Small=1, Large=2} / Mode {Normal
  =0, Disabled=1, Active=2} — qiconset.h:52-54; Size = 0 = Automatic in all
  three) → then **if (m_captionButton) emit repaintTitleBar()** (the moc
  body @0x5af0e4 — 8eB). The Mode mapping is consistent with pixmap():
  Disabled-mode → m_pmState2 = the WState_Disabled pixmap. The m_pmFallback
  (+224) is NOT touched (stays null).
- **pixmap(E_STATE) @0x43cad0 (136 B) / pixmap() @0x43c720** — kept
  by-value (the 8eB decision — behaviour-equivalent for the NK2Dialog
  caller; the vendor's QPixmap* return is an optimisation). The state
  selection (the beqz/bnez delay-slot preloading — the delay slots set the
  return register v1 on BOTH paths):
  - **pixmap(E_STATE s)**: s==ES_State2 → m_pmState2 (+208); s==ES_State1
    → m_pmPressed (+192); !hasFocus() → m_pmNormal (+176); the fallback
    check → m_pmFallback (+224); else m_pmNormal.
  - **pixmap()** — the LIVE-state selector: **!isEnabled() → m_pmState2**;
    **isDown() → m_pmPressed**; !hasFocus() → m_pmNormal; the fallback
    check; else m_pmNormal.
- **THE STATE-BIT IDENTITIES RESOLVED (the 8eB pending items)**:
  - **[this+56]&2 = widget_state & WState_Disabled** (0x2 — qnamespace.h:
    115; widget_state@56 probed — the 8eK probe) ≡ **!isEnabled()**
    (qwidget.h:673: `inline bool isEnabled() const { return
    !testWState(WState_Disabled); }` — EXACT public equivalent, local state
    only in 2.3.10 — no parent chain).
  - **[this+164]&4 = QButton::buttonDown** — the bitfield word@164
    (toggleTyp:2 / **buttonDown:1 (bit 2)** / stat:2 / mlbDown:1 /
    autoresize:1 / animation:1 / repeat:1 — qbutton.h:144-150; probed:
    QButton=172, QPushButton=176, btext@156, bpixmap@160, d@168 → the
    bitfield@164 ✓) ≡ **isDown()** (qbutton.h:183: `inline bool isDown()
    const { return buttonDown; }` — EXACT).
  - **THE FALLBACK CHECK**: [this+236] = m_pmFallback.**data** (QPixmap::
    data — PROTECTED (qpixmap.h:171/213 — the vendor's source reached it
    via an offset hack); +236 = +224+12 — **data@12 verified: sizeof
    (QPixmap) = 16 = QPaintDevice(12) + data(4), probed**) and [data+4] =
    the QWS data struct's **clut** (QRgb* — the colour table — qpixmap.h:
    204-212: {int id; QRgb* clut; int numcols; int rw; int rh; bool
    hasAlpha; Optimization optim;}). **data && clut → m_pmFallback, else
    m_pmNormal** — and the check is **DEAD**: the m_pmFallback is
    default-constructed (data = 0) and NOTHING in NK2SkinButton ever sets
    it (the ctor + setIconSet don't touch +224) → the vendor's fallback
    path never fires. Reproduced literally via the offset cast (the same
    memory the vendor reads) + documented.
  - **THE 8eB STUB COMMENT'S FALLBACK POLARITY WAS REVERSED** (an early
    guess — "hasFocus && ... → &m_pmNormal else &m_pmFallback"); the
    delay-slot decode is authoritative (bnez clut → the delay v1=224 →
    FALLBACK; fall-through → v1=176 → NORMAL — verified in BOTH pixmap
    functions with the nop delay slots at 0x43cb24/2c/34 + 0x43c7a0/a8).
- **drawButton @0x43dc1c (1564 B) — DECODED-SHAPED, DEFERRED** (the
  quality-first policy — the remainder is intricate). The decoded shape (in
  the cpp comment): if (!p) return → pixmap() (the direct call) → the
  crect dims (w/h = x2-x1+1/y2-y1+1 → [sp+76]/[sp+80]) → if (!m_ctorFlag):
  the clut pixmap → 0x43e04c (the clut size path — NOT decoded) else the
  font size-to-fit (w = fm.width(m_caption, -1) + 2·m_margin; h =
  fm2.height() + 2·m_margin — two QFont+QFontMetrics pairs) → the merge
  0x43dddc: **if the dims differ → setFixedSize(QSize(w,h)) + return** (the
  size-to-fit resize — the repaint re-enters) → the draw: **if
  (parentObj)** (QObject::parentObj@+12 — qobject.h:178) { QPixmap bg
  (QSize(w,h), -1, 0); **bg.fill(parentObj, fpos.x@+68, fpos.y@+72)** (the
  parent-background blend at the button's position — fpos PRIVATE, the
  offset reads); p->drawPixmap(QPoint(0,0), bg) } → if (pm->data->clut) →
  0x43e090 (the clut draw path — NOT decoded) → the text path: the caption
  .data check ([caption.data+12] — NOT decoded) → the QPen copy (the
  painter's pen@+32) → s1 = isDown(); **if (!isEnabled()) { §9c: setPen(*
  [zero slot]) — A NEW §9c INSTANCE — CRASH-IF-DISABLED (the family's
  broken import — the disabled pen colour, unresolvable); s1 *= 2 }** →
  the offset math (s3/s4/s5/s7 — NOT fully tracked) → **drawText(0, s1,
  s4+1, (s3-s1)+1, 36, m_caption, -1, 0, 0)** (the buttonDown y-offset —
  the pressed text shift; align 36) → if (m_flag253) → 0x43e16c (NOT
  decoded); if (m_flag254) drawRect(0, 0, crect dims) (the border) → the
  pen restore + ~QPen. REMAINING: 0x43e04c/0x43e090 (the clut paths),
  0x43e16c (flag253), the s3/s4/s5/s7 geometry, QStringData+12, the §9c
  disabled-setPen documentation.
- **THE `*/` TRAP — AGAIN (the 4th occurrence)**: the drawButton scoping
  comment's nested `/* +NNN */` markers + a `qobject.h:178 */` sequence
  terminated the comment early — fixed to the `(+NNN)` form (no comment
  markers inside comments). **The durable rule: block comments must contain
  NO `*/`-like sequence — offsets go in `(+N)` form.**
- **Future**: the drawButton remainder, setChildNo (MyToolBar),
  NK2MultiLineEdit, the NK2 derived family, the vle* component family,
  VLECanvasView (94), VLEDraw (53), VLEMainWindow (32), VLEVarbCurve (42),
  the 243 free functions (the trig family included).


### 38dw. MyToolBar::setChildNo IMPLEMENTED (8eM) — all the 8eC pending QGList items RESOLVED: [children+4] = QCollection::del_item (the autoDelete guard), the QGListIterator via the local-subclass pattern, the `new QObjectList` machine shape (new(32) + QGList ctor + the _ZTV11QObjectList vptr fixup), the no<0 CLAMP, the return = the child's FINAL INDEX, the corner + final-append, and the vendor's temp-list LEAK reproduced literally
- **8eM (opie-vendor)**: mytoolbar.cpp's setChildNo stub → IMPLEMENTED
  (704 B — the vendor 764 B; the diff = the vendor's manual ctor + vptr-
  fixup sequence vs our compiled form — the semantics identical). The
  symbol surface unchanged (existing symbol). Gate green (exit 2, "decode
  bad" x1, sorted-match, content == 8eL). Audit unchanged (862/933).
- **THE FULL DECODE (the 8eC blueprint's pending items, resolved)**:
  - **The guard**: [children+4] = **QCollection::del_item** (QGList :
    QCollection — qglist.h:68 / qcollection.h:51-67) = the **autoDelete**
    flag: `if (children()->autoDelete()) { qDebug("autoDelete is true,
    cannot setChildNo") (@0x5CD088 — the exact string); return -1; }` —
    the removeChild/insertChild round-trip needs a list that doesn't
    own/delete the items.
  - **The QGListIterator access**: its ctor + get()/operator++/dtor are
    PROTECTED (qglist.h:212-238 — friend QGList only) — the vendor's
    source reached them via a **LOCAL SUBCLASS** (the trivial forwarders
    inline into setChildNo → the machine's direct
    QGListIterator::QGListIterator/operator++/~QGListIterator calls ✓).
    The iterator layout: list@0, curNode@4; QLNode = {data@0, prev@4,
    next@8} (qglist.h:50-60) — the machine's [sp+28] cur read + [curNode
    +0] data load = the inlined get() (`curNode ? curNode->data : 0` —
    qglist.h:251-254 ✓). Our reconstruction: the SetChildNoIt local
    subclass (the ctor/get/operator++ forwarders).
  - **The `new QObjectList` machine shape**: new(32) + QGList::QGList()
    (the inherited protected ctor via QList's public one — qlist.h:46
    `QList<type> : public QGList`) + the **vptr fixup to
    _ZTV11QObjectList+8** (0x63c890 — the standard gcc template behaviour:
    the libqt base ctor sets the base vptr, the caller fixes it up to the
    most-derived — the "manual vptr + protected ctor" mystery RESOLVED).
  - **The flow**: `if (!child) return -1` (BEFORE any allocation —
    0x45fea0); **`if (no < 0) no = 0` — the CLAMP, not an error**
    (0x45fec8); new QObjectList (the leak); the autoDelete guard; the
    loop 1 over children(): **it++ BEFORE processing** (0x45fd10 — the
    node being removeChild'd is already passed → safe); the !isWidget
    items **neither appended nor removed** (they stay in place — [item+4]
    &2 = the QObject bitfield's isWidget ≡ isWidgetType() — qobject.h:82
    inline, EXACT); the widget children: **the corner** (`no == count` →
    rebuilt->append(child) + appended = count @0x45fe64) then
    `if (child != item) rebuilt->append(item)` + removeChild(item)
    (vtable[8]) + count++; after the loop: **if (appended < 0) →
    rebuilt->append(child) + appended = count** (the final-append @0x45fe8
    — 0x45fea8); the loop 2 over rebuilt: insertChild(item) (vtable[7] —
    PUBLIC virtuals, qobject.h:103-104 — append semantics → the final
    children order = the non-widget children (original) + the widget
    children (new order)); rebuilt->clear() (vtable[12] =
    QCollection::clear); **return appended = the child's FINAL INDEX**
    (no via the corner, the total via the final-append, -1 on the error
    paths) — not a plain count.
  - **THE LEAK (reproduced literally)**: the normal + autoDelete paths
    NEVER delete(rebuilt) — 0x45fe34: `move v0,s7` → epilogue → jr ra —
    no operator delete (only the exception path @0x45fed4 deletes). The
    vendor leaks the temp list on every call — documented + reproduced.
- **Future**: the drawButton remainder (NK2SkinButton — §38dv's scoping),
  NK2MultiLineEdit, the NK2 derived family, the vle* component family,
  VLECanvasView (94), VLEDraw (53), VLEMainWindow (32), VLEVarbCurve (42),
  the 243 free functions (the trig family included).


### 38dx. drawButton IMPLEMENTED (8eN) — NK2SkinButton COMPLETE (all methods); the §38dv remainder resolved: the clut SIZE path's vendor NONSENSE (w = (int)clut + 2·margin — an off-by-8 offsets bug, reproduced literally), the clut DRAW path (smoothScale + drawImage — ctorFlag-path-only), flag253 = the bottom-edge line, flag254 = the border rect, yOff = isDown()*2 ALWAYS (the sll is the beqz's delay slot), QStringData+12 = len (isEmpty EXACT), AlignCenter = 36, parentWidget ≡ parentObj EXACT, the fpos offset reads, the §9c disabled-setPen (0x647160) documented + skipped
- **8eN (opie-vendor)**: nk2skinbutton.{h,cpp} — drawButton stub →
  IMPLEMENTED (**1628 B — the vendor 1564 B**; the diff = the §9c setPen
  sequence omitted + codegen — the semantics identical). **NK2SkinButton
  is now COMPLETE** (every method implemented). The symbol surface
  unchanged (existing symbol). Gate green (exit 2, "decode bad" x1,
  sorted-match, content == 8eM). Audit unchanged (862/933).
- **THE §38dv REMAINDER, RESOLVED**:
  - **The geometry (the s3/s4/s5/s7 tracking — the filtered dumps had
    hidden the `lw s7,8(s0)`-form loads @0x43df30-3c)**: s7 = crect.x2,
    s5 = crect.x1, s4 = crect.y2, s3 = crect.y1 → **drawText(x=0,
    y=yOff, w=x2-x1+1, h=(y2-y1)-yOff+1, align=36, &m_caption, -1, 0, 0)**
    — the centered label with the pressed offset. **36 = AlignCenter =
    AlignVCenter(0x20)|AlignHCenter(0x04)** (qnamespace.h:98-102 — my
    §38dv AlignTop guess was WRONG — Qt 2.3.10's AlignTop = 0x08).
  - **yOff = isDown()*2 ALWAYS** — the `sll s1,s1,1` @0x43df58 is the
    beqz's DELAY SLOT → executes on BOTH paths (the source's
    `yOff = isDown()*2` before the disabled-if — gcc scheduled the shift
    into the delay slot). The disabled branch's ONLY other effect = the
    §9c setPen.
  - **The §9c disabled-setPen**: slot **0x647160** (0x64C6E0-21056) —
    permanently zero (zero + no reloc — the family's broken import; the
    disabled pen colour, unresolvable) → CRASH-IF-DISABLED — **documented
    + skipped** (§38ds precedent — the yOff doubling IS reproduced).
  - **The text-path entry check**: [caption.data+12] = **QStringData::len**
    (qstring.h:337-354: {QShared ref@0, unicode@4, ascii@8, len@12,
    maxl:30/dirtyascii:1@16}) — `if (len == 0) return` ≡
    **m_caption.isEmpty()** (qstring.h:674: `length() == 0` — EXACT; the
    vendor's missing d-null check is safe — Qt 2.3's null QString shares
    the static empty data, d never 0).
  - **The parent blend**: **parentWidget() = (QWidget*)QObject::parent() =
    (QWidget*)parentObj** (qobject.h:131 + qwidget.h:792-793 — inline —
    EXACT vs the vendor's raw [this+12] read); **fpos PRIVATE** (qwidget.h:
    565/579 — fpos@68) → the offset reads (+68/+72) — the established
    pattern; QPixmap bg(QSize(w,h), -1, DefaultOptim); **bg.fill(parent,
    fpos.x, fpos.y)** (qpixmap.h:88 — fill(const QWidget*, int, int) ✓);
    p->drawPixmap(QPoint(0,0), bg).
  - **THE CLUT SIZE PATH @0x43e04c (!ctorFlag + clut pixmap) — THE VENDOR'S
    NONSENSE (reproduced literally + documented)**: w = **(int)clut +
    2·margin** (the POINTER as the width!), h = **numcols + 2·margin** —
    the size check (rectW != w) ALWAYS mismatches → setFixedSize(garbage)
    + return. Suspected intent: **rw/rh ([data+12]/[data+16]) + 2·margin**
    — an **off-by-8 offsets bug** (the author read clut/numcols instead of
    rw/rh). The QWS data struct: {id@0, clut@4, numcols@8, rw@12, rh@16,
    hasAlpha@20, optim@24} (qpixmap.h:204-212).
  - **THE CLUT DRAW PATH @0x43e090** — reached ONLY via the ctorFlag path
    (the !ctorFlag+clut case diverted to the size path): `QImage img; img
    = *pm;` (QImage::operator=(QPixmap const&) — qimage.h:90 ✓) `img =
    img.smoothScale(w-2·margin, h-2·margin);` (qimage.h:147 ✓) `p->
    drawImage(m_margin, m_margin, img);` (drawImage(int,int,const QImage&,
    int sx=0,int sy=0,int sw=-1,int sh=-1) — qpainter.h:205-206 — the
    machine's 0,0,-1,-1 = the defaults ✓) + return — the clut pixmap
    replaces the text entirely.
  - **flag253 = the BOTTOM EDGE LINE** @0x43e16c: the hidden `sw s3,16(sp)`
    (the branch target's first instruction — the filtered dump hid it)
    reloads the 4th arg → **drawLine(0, h-1, w-1, h-1)** (h-1 = y2-y1, w-1
    = x2-x1 — the client rect's bottom edge). **flag254 = drawRect(0, 0,
    w, h)** (the border @0x43e000). Then **p->setPen(penTemp)** (the
    restore @0x43e018 + ~QPen — penTemp = p->pen() — the const QPen& —
    qpainter.h:90/398 inline — the QPen copy from the painter's pen@+32).
  - **The font size-to-fit**: w = fm.width(m_caption, -1) + 2·margin; h =
    fm2.height() + 2·margin — two QFont+QFontMetrics pairs (font() — the
    inline `return fnt;` — qwidget.h:732 — EXACT vs the machine's copy
    ctor from fnt@104). The merge @0x43dddc: dims differ →
    setFixedSize(QSize(w,h)) + return (the size-to-fit resize — the
    repaint re-enters).
  - **The pm null checks are DEAD** (the vendor's pixmap() never returns
    null — the member address) — our by-value pixmap() (the 8eB signature —
    the copy shares the data pointer, refcounted) drops them
    (equivalent — the checks never fired).
- **NK2SkinButton IS COMPLETE** — every method implemented (the ctor/dtor,
  setCaptionButton/setMargin/initVar/setText/text/click/drawButtonLabel/
  hide/show/enabledChange — 8eB; setIconSet/pixmap/pixmap(E_STATE) — 8eL;
  drawButton — 8eN). All dead behind the integrity gate.
- **Future**: NK2MultiLineEdit, the NK2 derived family, the vle* component
  family, VLECanvasView (94), VLEDraw (53), VLEMainWindow (32), VLEVarbCurve
  (42), the 243 free functions (the trig family included).


### 38dy. NK2MultiLineEdit RECONSTRUCTED (8eO) — the §38dn "no ctor" question RESOLVED (two UNNAMED identical ctor bodies with NO callers — the class is NEVER instantiated); the five overrides = base + tail signal (NK2LineEdit pattern); paintEvent = the type-confused QTableView::paintEvent tail (stubbed); the vtable 680 B size-identical; no ctor symbol (inline — matches)
- **8eO (opie-vendor)**: NEW skeleton nk2multlineedit.{h,cpp} + Makefile
  GROUPS/MOCGROUPS (Q_OBJECT). **NK2MultiLineEdit : QMultiLineEdit** (the
  VLE flavour — DISTINCT from libscical's SciCal-calculator NK2MultiLineEdit
  with its calculator_equ_process_signal/textChangeEvent filter; VLE does
  not link libscical — no clash). Gate green (exit 2, "decode bad" x1,
  sorted-match, content == 8eN). Skeleton 862→885 T/W, vendor-only
  933→913 (−20: the 19 NK2MultiLineEdit symbols + the QMultiLineEdit::
  setOverwriteMode weak copy — ALL matched).
- **THE DEAD-CLASS FINDING (the §38dn "no ctor in dynsym" question
  RESOLVED)**: the vendor has **TWO UNNAMED identical ctor bodies**
  (@0x4579b4/0x457a5c — QMultiLineEdit(parent, name) → the vptr pair
  ([+0]=vtable+8, [+36]=vtable+644) → **the §9c zero(this,0) call via the
  permanently-zero slot 0x647230** (crash-if-run; intent unresolvable — a
  2-arg init-ish call) → **[this+328] = 1**) — with **NO callers** (no GOT
  slot, no baked reference — whole-file scan; the CORRECTED scanner). The
  class is **NEVER instantiated** — the vtable/dtors/moc/handlers exist via
  the key-function rule (the virtual dtor) only. The vtable GOT slot
  (0x644dc8) is loaded ONLY by the dtor-region functions (the vptr resets —
  0x45791c/0x457964/0x45798c/0x4579e0/0x457a88 — the last two inside the
  unnamed ctor bodies' vptr setup). → The ctor declared **INLINE** in the
  header (never instantiated → no code → no symbol — matching the vendor's
  surface; the §38dq NK2Window precedent). VERIFIED: our binary has no
  NK2MultiLineEdit ctor symbol.
- **THE MEMBER**: [this+328] = 1 (the byte store) — **sizeof(QMultiLineEdit)
  = 328** (probed via the compile-only negative-array binary search — the
  QGList-vtable link artifact worked around) → **+328 = the FIRST OWN
  MEMBER: char m_flag328** (set to 1 in the ctor; the vendor's meaning
  unknowable — the dead class).
- **THE FIVE OVERRIDES — the NK2LineEdit pattern (8eD) confirmed**: the
  QMultiLineEdit base handler FIRST (the qualified protected-virtual call —
  the machine's direct import ✓; qmultilineedit.h:204-211 declares them
  protected), THEN the tail-emitted signal (the direct local call):
  keyPressEvent @0x45778c (84 B — OUR SIZE IDENTICAL) → keyPressed(e)
  (@0x5b2154, 500 B ✓); mousePressEvent @0x4577e0 (72 ✓) → clicked()
  (@0x5b1d54, 32 ✓); mouseDoubleClickEvent @0x457828 (72 ✓) →
  doubleClicked() (@0x5b1d74, 32 ✓); focusOutEvent @0x457870 (72 ✓) →
  focusOut() (@0x5b1d94, 32 ✓); focusInEvent @0x4578b8 (72 ✓) → focusIn()
  (@0x5b1db4, 32 ✓).
- **paintEvent @0x457770 (28 B; ours 8 — STUBBED + documented)**: the
  vendor's TAIL CALL to **QTableView::paintEvent** via the baked slot
  0x646550 → the .MIPS.stubs entry @0x5C9910 (the standard shared-library
  call stub → libqt's QTableView::paintEvent) — a **TYPE-CONFUSED call**
  (this = NK2MultiLineEdit — not a QTableView). **QMultiLineEdit has NO
  paintEvent override** (qmultilineedit.h — the "natural" base call doesn't
  exist) — the vendor's copy-paste bug from a QTableView-based class; and
  QTableView::paintEvent is PROTECTED (qtableview.h:124-128) — so the
  literal form is not compilable without an access hack (the vendor's
  mechanism unknown). The class is never instantiated → unobservable →
  STUBBED (§38ds precedent — the blueprint in the cpp).
- **THE dtors + moc**: D0 @0x457900 (88 ✓ ours 88) + D1 @0x457958 (40 ✓
  ours 40) + the UNNAMED D2-ish @0x457980 (the vptr reset + the
  ~QMultiLineEdit tail) + the QPD thunks @0x457b00/0x457b24 (36 ✓ ours
  36/36); the moc: className @0x5b1cb0 (24 ✓), staticMetaObject @0x5b1dd4
  (536 ✓), initMetaObject @0x5b20a4 (176 ✓), metaObject @0x5b2358 (28 ✓).
  **The vtable _ZTV16NK2MultiLineEdit @0x63e688 = 680 B — OURS 680 B —
  SIZE-IDENTICAL.**
- **THE setOverwriteMode WEAK COPY (the moc-region anomaly resolved)**:
  _ZN14QMultiLineEdit16setOverwriteModeEb @0x5b2350 (8 B, WEAK — adjacent
  to NK2MultiLineEdit::metaObject @0x5b2358) — **QMultiLineEdit::
  setOverwriteMode is a virtual PUBLIC SLOT with an INLINE definition**
  (qmultilineedit.h:174 + 381-384: `overWrite = on;`) — the weak COMDAT
  copy emitted in the vendor's nk2multlineedit object (the inline virtual
  the NK2MultiLineEdit vtable needs). The vendor's copy = {jr ra,
  0xa0850113} (the anomalous second word — an artifact; the vtable slot
  0x63e8cc references it). OURS: the same weak inline copy (8 B — the real
  `overWrite = on` body — sb + jr) — the symbol MATCHES (8 B = 8 B); the
  bodies differ (the vendor's anomalous word — unreachable: the class is
  never instantiated; documented).
- **BUILD**: green first try (no `*/` trap). **Gate**: green. Skeleton
  862→885, vendor-only 933→913.
- **Future**: the NK2 derived family (NK2Table/NK2Config/NK2InputDialog/
  NK2WaitDialog/NK2SpinBox/NK2SkinLabel/NK2TabBar/NK2TabItem/NK2TabButton/
  NK2Mp — the §38dg audit list), the vle* component family, VLECanvasView
  (94), VLEDraw (53), VLEMainWindow (32), VLEVarbCurve (42), the 243 free
  functions (the trig family included).


### 38dz. NK2SkinLabel RECONSTRUCTED (8eP) — THE §9c MYSTERY SOLVED (the GOT→dynsym mapping: sym = got_idx − 88; the vendor's import stubs = {lw t9,[PLTGOT[0]]; move t7,ra; jalr t9; li t8,IDX} — IDX = the .dynsym index; the 571 zero GOT slots = UND dynsym symbols with no stub); all 6 ctor §9c calls resolved + reproduced; 7 of the 8 previously-"unresolvable" §9c slots retro-resolved; QLabel : QFrame discovered (the QFrame setters are inherited — no type confusion); the vtable 524 B size-identical
- **8eP (opie-vendor)**: NEW skeleton nk2skinlabel.{h,cpp} (replacing the
  vldeps.h QWidget-base stub — the stub ctor removed, vlmainwnd.h now
  includes the header) + Makefile GROUPS/MOCGROUPS (Q_OBJECT). Gate green
  (exit 2, "decode bad" x1, sorted-match, content == 8eO). Skeleton
  885→896 T/W, vendor-only 913→**905**, skeleton-only 136.
- **THE CLASS**: NK2SkinLabel : QLabel : **QFrame** : QWidget — NOTE:
  qlabel.h:50 `class Q_EXPORT QLabel : public QFrame` in THIS tree — the
  ctor's setLineWidth/setMidLineWidth/setMargin calls are LEGAL INHERITED
  QFrame methods (qframe.h:98/101), NOT type confusion. The ctor
  @0x4585d8 (600 B — **OURS 600 — SIZE-IDENTICAL**) calls
  QLabel::QLabel(parent, name, WFlags 0) → copy-ctors m_pmN@+228 /
  m_pmC@+244 / m_pmG@+260 → the six §9c calls (below) → the null-pixmap
  gate (data && data->w — **EXACT ≡ !isNull()** — the np1501-patched
  qpixmap.h:234) → setFixedSize(pm.size()) (**EXACT** — the public inline
  QSize(data->w, data->h)) → setBackgroundMode(NoBackground=2). The
  **`text` param (param 5) is DEAD** — the machine never reads
  [entry_sp+20] (the o32 layout: this=a0 hidden, params 1-3 = a1-a3,
  params 4-6 = the stack at entry_sp+16/20/24 — the earlier "+16 shift"
  suspicion was a misread; the QLabel-name reads param 6 @+24, the
  third-pixmap copy reads param 4 @+16 — all standard). sizeof = 280
  (the caller's new(280) @0x4c9274 — vlmainwnd initUI's 3 toolbar
  buttons {创建新实验, 打开实验范例, 学习指引}).
- **THE §9c RESOLUTION (the campaign-level finding)**: the vendor's
  import stubs are **{lw t9,[PLTGOT[0]]; move t7,ra; jalr t9; li t8,IDX}**
  — ALL 696 stubs load the SAME slot (PLTGOT[0] = 0x6446f0 = DT_PLTGOT —
  file value 0, no reloc) and pass a per-symbol index in **t8** (verified:
  IDX 938 = QLabel::setIndent ✓ — the stub at 0x5ca5a0 baked in the
  caller's slot 0x6456f8; IDX 1856 = QTableView::paintEvent ✓ — the stub
  at 0x5c9910) — and the **.dynsym entries' VALUES are the stub
  addresses** (dynsym[938].value = 0x5ca5a0!) — the np1500_sdk custom
  import dispatcher (the patched rootfs ld.so resolves at run time — the
  vendor binary runs under qemu: the mkdir/LANG/recent.cfg/decode-bad/
  copyright output proves the imports work). **THE GOT→dynsym MAPPING:
  sym = got_idx − 88** (got_idx = (slot − 0x6446f0)/4; verified 3×:
  setIndent 1026→938, m_iMargin 2510→2422, qApp 1032→944 — plus the 6
  ctor slots all landing on plausible symbols, the adjacent
  setMargin/setMidLineWidth pair 3009/3010 included). The **.got layout**:
  3267 slots = PLTGOT[0..2] + the local entries (MIPS_LOCAL_GOTNO=101) +
  the global-symbol entries; 2696 baked (696 stub addresses + 1682 local
  TEXT addresses + 318 other) + **571 ZERO** = the §9c slots — UND dynsym
  symbols (value 0) the vendor linker knew but emitted NO stub for (a
  vendor-linker artifact — the calls crash if the slot stays zero... or
  the patched loader fills them — either way OUR reconstruction calls the
  resolved functions normally).
- **THE SIX ctor §9c CALLS — ALL RESOLVED + REPRODUCED** (the "reproduce
  intent when resolvable" policy — all legal C++ here): 0x645c6c →
  QFrame::setLineWidth(0); 0x647758 → QFrame::setMidLineWidth(0);
  0x647754 → QFrame::setMargin(0); 0x64631c → QLabel::setAlignment(17)
  (virtual — 17 = AlignTop|AlignLeft — vestigial: the label draws no
  text); 0x646100 → QLabel::setPixmap(&m_pmN) (virtual slot [116] — the
  vendor's devirtualised direct call ≡ our in-ctor dispatch); 0x647190 →
  QWidget::setBackgroundMode(2 = NoBackground — qwidget.h:213 — on ALL
  exit paths).
- **THE RETROACTIVE §9c MAP (7 of the 8 previously-"unresolvable" slots —
  ALL UND ✓ pattern-consistent — the forward-fix candidates)**:
  0x64651c (vlColorLabel mouseRelease) → **QWidget::mouseReleaseEvent**;
  0x6453ec (vlColorLabel ctor) → **QWidget::setBackgroundColor(QColor
  const&)**; 0x64631c (vlColorLabel ctor 2) → **QLabel::setAlignment**;
  0x644b50 (CPB ctor setGeometry) → **QWidget::setGeometry(int,int,int,
  int)** (the earlier context-guess CONFIRMED); 0x6448a4 (vlColorLabel/
  CPB paintEvent base) → **QFrame::paintEvent** (protected — but a
  qualified QFrame::paintEvent(e) call from the derived class COMPILES
  (protected access via this) — forward-fixable!); 0x646f10 (setPen
  data) → **Qt::black** (an OBJECT data reference — not a call!);
  0x647230 (NK2MultiLineEdit ctor) → **QFrame::setFrameStyle(int)** (the
  dead class's "zero(this,0)" — now named). **THE OUTLIER**: 0x647160
  (NK2SkinButton disabled-setPen) → dynsym[2628] =
  NK2MultiLineEdit::focusOutEvent — but that symbol is DEFINED
  (value 0x457870 — a defined symbol's slot should be BAKED, not zero —
  the mapping is suspect FOR THIS SLOT — re-verify at the call site in
  the fix round; the vendor's copy-paste-bug history makes a bizarre
  resolution possible but not provable).
- **drawContents @0x458340 (664 B — ours 652)** — vtable slot [108]
  (QFrame::drawContents — qframe.h:113 protected virtual — reached via
  QFrame::paintEvent [75] — NOT dead): the null-painter guard →
  geometry().width()/height() (the crect-corner reads ≡ the public
  accessors — EXACT) → the **parent blend** (parentWidget() ≡ parentObj
  EXACT; QPixmap bg(QSize(w,h), -1, DefaultOptim=0); bg.fill(parent,
  fpos@68/72 — the PRIVATE offset reads, the 8eN pattern);
  p->drawPixmap(QPoint(0,0), bg)) → the pixmap path (pixmap() — the
  PUBLIC QLabel accessor ≡ [this+192] EXACT; lp && !lp->isNull() —
  EXACT): QImage img = *lp; img = img.smoothScale(w − 2·m_iMargin,
  h − 2·m_iMargin); **p->setRasterOp(Qt::OrROP)** — the arg 1 RIDES THE
  jalr's DELAY SLOT (li a1,1 @0x458504 — the callee sees it — the
  o32 delay-slot semantics); p->drawImage(m_iMargin, m_iMargin, img)
  (the stack args 0,0,-1,-1 = the defaults ✓).
- **m_iMargin — the vendor's GLOBAL int (.bss @0x647ad0 — dynsym[2422]
  GLOBAL 4 B)**: its ONLY reader is drawContents (@0x458494 — the only
  loader of the pointer slot 0x646e28 in the whole binary); NOTHING ever
  writes it → **ALWAYS 0** → the margins are effectively zero. Reproduced
  as a global (the symbol surface + the structure — the vendor's writer
  never materialised; the NK2SpinBox::initUI "writer" was a mis-scan —
  that site loads QLineEdit::setAlignment's slot, a different one).
- **THE MOUSE HANDLERS — the delay-slot sharing**: mousePressEvent
  @0x457c80 (100 B — **OURS 100 — SIZE-IDENTICAL**): if (m_state == 0)
  setPixmap(m_pmC) [vtable[116]] → update(). mouseReleaseEvent
  @0x457ce4 (188 B — ours 176): the a1 setup (this+260 = &m_pmG) @0x457d0c
  RIDES THE bnez's DELAY SLOT → it executes on BOTH paths → the else
  branch (dead — m_state is never non-zero) receives &m_pmG; the
  fall-through path's jalr delay slot (@0x457d24: a1 = &m_pmN)
  overwrites → setPixmap(m_pmN) → m_state = 0 (the redundant sb —
  literal) → update() → **qApp->processEvents()** (the repaint flush
  BEFORE the click — the qApp import slot 0x645710 → dynsym[944]; the
  machine's double deref = &qApp → the pointer) → the TAIL-emitted
  clicked() (jr @0x457d70 → 0x5b2424). **m_state is VESTIGIAL** — nothing
  ever sets it non-zero (the ctor sets 0; mouseRelease re-sets 0) — the
  guards always pass; the dead else branch reproduced literally.
- **THE SURFACE**: the vtable _ZTV @0x63e958 = **524 B — OURS 524 —
  SIZE-IDENTICAL** (the full dump: D1[2]/D0[3], metaObject[6]/
  className[7], initMetaObject[11], the local base wrappers
  setGeometry(QRect)[52]/setWState[95]/setWFlags[96], mousePress[64]/
  mouseRelease[65], QFrame::paintEvent[75], drawContents[108], the
  QLabel setters [112-119], the QPD block (offset-to-top -36 @120, the
  thunks @122/123, the QPD methods @124-130)); D0 296 ✓ / D1 272 ✓ /
  thunks 36 ✓; the moc: className 24 ✓, clicked 32 ✓, staticMetaObject
  260 ✓, initMetaObject 176 ✓, metaObject 28 ✓, metaObjE 4 ✓ —
  **all size-identical**; C1 600 ✓. The codegen deltas: drawContents
  652 vs 664, mouseRelease 176 vs 188 (the behaviour identical).
- **THE SKELETON-ONLY NOISE (documented, not chased)**: our toolchain's
  moc emits **tr×2 per Q_OBJECT class** (the class-name-embedded
  qApp->translate stubs — 92 B each) but the vendor's binary has tr
  SPARSELY (only NK2WaitDialog/NK2InputDialog carry the 1-arg tr — a
  moc-version difference); plus C2/D2 (the alias dtor/ctor copies —
  gcc 4.1 emits them, the vendor's doesn't) + _GLOBAL__I/D_m_iMargin
  (the TU guard artifacts — the same family as the NK2Widget/
  NK2MultiLineEdit ones). All skeleton-only — no vendor-only impact.
- **Future**: the **§9c forward-fix round** (the 7 retro-resolved calls
  + the 0x647160 re-verification), then the NK2 derived family
  (NK2Table/NK2Config/NK2InputDialog/NK2WaitDialog/NK2SpinBox/NK2TabBar/
  NK2TabItem/NK2Mp3/NK2MessageBox statics — the §38dg audit list), the
  NK2Widget ctor signature fix (the vendor's param 3 = unsigned long —
  `...PKcmj` vs our `...PKcjj`), the vle* component family, VLECanvasView
  (94), VLEDraw (53), VLEMainWindow (32), VLEVarbCurve (42), the 243 free
  functions (the trig family included).


### 38ea. §9c FORWARD-FIX ROUND (8eQ) — the §38dz retro-map APPLIED: 9 sites fixed across 5 classes; FOUR EXACT size matches (the three 28-B tail calls — vlColorDialog::mRE / CPB::mousePress / NK2MultiLineEdit::paintEvent — + vlColorLabel::paintEvent 308=308); NEW resolutions: the drawButton disabled pen = **Qt::gray** (the 8eN slot address 0x647160 was a TRANSCRIPTION ERROR — no .text reference to it exists; the real slot 0x6474a0 → dynsym[2836]) + CPB mousePress = **QWidget::mousePressEvent** (0x647574 → dynsym[2889] — the 8eJ guess confirmed); Qt::black/gray = the REFERENCE-TYPED static members of class Qt (the 4-B OBJECTs — reference storage = the QColor* — the machine's double deref ≡ the qApp pattern — compiles in our toolchain, verified); the **QMultiLineEdit : QTableView : QFrame CORRECTION** (the 8eO "type-confused copy-paste bug" was WRONG — QTableView::paintEvent is the legitimate protected base; the qualified call from the derived class compiles — the standard protected-access-via-derived rule)
- **8eQ (opie-vendor)**: NO new classes — the §38dz retro-map APPLIED to
  the landed classes (the "reproduce intent when resolvable" policy
  completed). Gate green (exit 2, "decode bad" x1, sorted-match, content
  == 8eP). Audit UNCHANGED (905/896/136 — all pre-existing symbols; the
  fixes change bodies, not the surface).
- **THE FIXES (9 sites, 5 classes)**:
  - **vlColorLabel ctor** (+2 calls after `m_color = color`): 0x6453EC →
    dynsym[743] = **QWidget::setBackgroundColor(QColor const&)** — the
    8eI context-guess CONFIRMED — `setBackgroundColor(m_color);` +
    0x64631C → dynsym[1715] = **QLabel::setAlignment(int)** — 36 =
    **AlignCenter** (the 8eI "frame/flags-ish setter" guess WRONG) —
    `setAlignment(Qt::AlignCenter);`. The machine order verified:
    operator= @0x466810 FIRST, then the calls @0x466828/0x466840.
  - **vlColorLabel::paintEvent**: + `QFrame::paintEvent(e);` FIRST
    (0x6448A4 → dynsym[21] — the machine's first action: (this, event)
    pass-through @0x4664d8 — the qualified protected call COMPILES) +
    the setPen target 0x646F10 → dynsym[2480] = **Qt::black** — the
    border is drawn in BLACK (not m_color — the 8eI reconstruction's
    guess superseded) — `p.setPen(Qt::black);`. **OURS 308 = VENDOR 308
    — EXACT.**
  - **vlColorLabel::mouseReleaseEvent**: + `QWidget::mouseReleaseEvent(e);`
    TRAILING (0x64651C → dynsym[1843] — the machine @0x466c04-0x466c14:
    a0=s1=this, a1=s3=event via the delay slot — AFTER exec, BEFORE the
    dlg dtor @0x467170 — the C++ scope-exit dtor runs after ✓). Ours 316
    vs 292 (codegen).
  - **vlColorDialog::mouseReleaseEvent** (@0x4670f4, 28 B — the ENTIRE
    body = the ONE TAIL CALL `jr [0x64651C]`, args pass-through): body =
    `QWidget::mouseReleaseEvent(e);` — the chain vlColorDialog →
    NK2Dialog → NK2Widget → NMQWidget : QWidget — no intermediate
    override (verified) — **OURS 28 = VENDOR 28 — EXACT (the tail call!)**.
  - **ColorPanelButton::paintEvent**: + `QFrame::paintEvent(e);` FIRST +
    the setPen → **Qt::black** (same slot/pattern as vlColorLabel's —
    the swatch's border is black). Ours 412 vs 416 (codegen).
  - **ColorPanelButton::mousePressEvent** (@0x4671d0, 28 B — the ENTIRE
    body = the ONE tail call): 0x647574 → dynsym[2889] =
    **QWidget::mousePressEvent(QMouseEvent*)** (the 8eJ "obvious
    candidate" guess CONFIRMED — the chain CPB → QFrame → QWidget —
    QFrame declares no override) — body = `QWidget::mousePressEvent(e);`
    — **OURS 28 = VENDOR 28 — EXACT**.
  - **ColorPanelButton ctor**: the setGeometry (0x644B50 → dynsym[192] =
    QWidget::setGeometry(int,int,int,int) — the 8eJ guess CONFIRMED —
    the code was already right since 8eJ) — comment-only update.
  - **NK2SkinButton::drawButton disabled path**: the 8eN note's slot
    address (0x647160) was a **TRANSCRIPTION ERROR** — NO .text reference
    to 0x647160 exists (whole-.text scan) — the real slot = **0x6474a0**
    (−21056(gp) @0x43df5c) → dynsym[2836] = **Qt::gray** — the disabled
    caption draws with the GRAY pen (then the pen restore @0x43e018
    undoes it) — `p->setPen(Qt::gray);` inside the !isEnabled() block —
    the "CRASH-IF-DISABLED" theory RETRACTED. Ours 1676 vs 1564 (codegen;
    8eN's 1628 + the Qt::gray sequence).
  - **NK2MultiLineEdit** (the dead class — surface unchanged): the inline
    ctor + `setFrameStyle(0);` (0x647230 → dynsym[2680] =
    **QFrame::setFrameStyle(int)** — PUBLIC (qframe.h:65) — the chain
    NK2MultiLineEdit → QMultiLineEdit → QTableView → **QFrame**
    (qtableview.h:51) makes it a LEGAL INHERITED call) + paintEvent: the
    8eO stub → `QTableView::paintEvent(e);` — **OURS 28 = VENDOR 28 —
    EXACT (the tail call!)**.
- **THE QMultiLineEdit : QTableView CORRECTION (the 8eO mischaracterisation)**:
  8eO called NK2MultiLineEdit::paintEvent "the vendor's TYPE-CONFUSED
  tail call to QTableView::paintEvent — a copy-paste bug — QMultiLineEdit
  has no paintEvent override + QTableView's is protected → not compilable
  without an access hack". **WRONG**: `class Q_EXPORT QMultiLineEdit :
  public QTableView` (qmultilineedit.h:53) — QTableView::paintEvent
  (qtableview.h:128 — protected) IS the legitimate base paint handler
  (QMultiLineEdit declares no override — the base slot stands), and the
  QUALIFIED PROTECTED CALL FROM THE DERIVED CLASS COMPILES (the standard
  protected-access-via-derived rule — the same mechanism the
  vlColorLabel/CPB QFrame::paintEvent + the QWidget::mouse* fixes use).
  The machine's tail call = the base tail call — faithfully reproduced.
  (The 8eO "no paintEvent override in qmultilineedit.h" observation was
  right — the "type-confused/copy-paste bug" conclusion was the error.)
- **Qt::black / Qt::gray — the reference-typed static members**:
  qnamespace.h:50-54 — `class Q_EXPORT Qt { public: QT_STATIC_CONST
  QColor & black; ... QColor & gray; ... }` — the 4-B dynsym OBJECTs
  (reference storage = the QColor* on MIPS). The machine's DOUBLE-DEREF
  pattern (v0 = [slot] → &member; a1 = [v0] → the stored QColor*) ≡ the
  qApp pattern (slot → &qApp; a0 = [v0] → the pointer) — setPen(QColor
  const&) receives the valid pointer ✓. **`p->setPen(Qt::black);` /
  `p->setPen(Qt::gray);` COMPILE in our toolchain + this header tree —
  verified by test-compile** — our linker resolves the imports normally
  (no stub-gap).
- **THE Qt 2.3 AlignmentFlags (qnamespace.h:95-102)**: AlignLeft=0x1,
  AlignRight=0x2, AlignHCenter=0x4, **AlignTop=0x8, AlignBottom=0x10,
  AlignVCenter=0x20**, AlignCenter = AlignVCenter|AlignHCenter = **0x24 =
  36** — so the vlColorLabel ctor's 36 = AlignCenter ✓ (the drawButton
  AlignCenter=36 from 8eN consistent) and NK2SkinLabel's 17 =
  **AlignBottom|AlignLeft** (the 8eP comment's "AlignTop|AlignLeft"
  corrected — the Qt 3+ enum misremembering).
- **THE "CRASH-IF-RUN" THEORY RETRACTED (the §9c story complete)**: the
  zero slots name REAL functions (the dynsym mapping — 15 slots now
  resolved across the campaign: the 6 NK2SkinLabel ctor + setBackgroundColor
  + setAlignment + mouseReleaseEvent×2 + mousePressEvent + QFrame::
  paintEvent + Qt::black + Qt::gray + setFrameStyle + setGeometry +
  setLineWidth/setMidLineWidth/setMargin). The vendor-linker's missing
  stubs (the zero slots) were a LINK-TIME artifact — the runtime
  side: the patched rootfs loader fills the slots (the app SHIPPED and
  ran 2007-2010; the double-deref patterns work via the reference
  storage). The exact loader-side mechanism stays partially untraced
  (the .init's fixed-offset calls into the resolver region hint at
  patched-loader hooks) — documented, not needed for the reconstruction
  (our binary resolves everything through normal linking). NOTE: the
  gate run never reaches these paths (the run ends after the copyright/
  date lines — no GUI under qemu) — the gate can't distinguish; the
  fidelity argument stands on the machine code + the symbol names.
- **THE SIZE LEDGER (vendor vs ours after the fixes)**: vlColorDialog::
  mRE 28=28 ✓ / CPB::mousePress 28=28 ✓ / NK2MultiLineEdit::paintEvent
  28=28 ✓ (the three tail calls) / vlColorLabel::paintEvent 308=308 ✓ /
  CPB::paintEvent 416 vs 412 / vlColorLabel::mRE 292 vs 316 / drawButton
  1564 vs 1676 — the four EXACT matches confirm the tail-call shapes +
  the vlColorLabel paint flow; the deltas are codegen (the gcc 4.1 vs
  the vendor's toolchain — the established pattern).
- **Future**: the NK2 derived family (NK2Table/NK2Config/NK2InputDialog/
  NK2WaitDialog/NK2SpinBox/NK2TabBar/NK2TabItem/NK2Mp3/NK2MessageBox
  statics — the §38dg audit list), the NK2Widget ctor signature fix (the
  vendor's param 3 = unsigned long — `...PKcmj` vs our `...PKcjj`), the
  vle* component family, VLECanvasView (94), VLEDraw (53), VLEMainWindow
  (32), VLEVarbCurve (42), the 243 free functions (the trig family
  included).


### 38eb. NK2 finishing cluster (8eR) — NK2TabItem::paintEvent IMPLEMENTED (684 vs 708 — the active-gated pixmap + the "noah" font + the AlignCenter text from priv+40; the priv+36 = **active** correction — NOT pressed); NK2TabBar::count() const-fix (the mangling `_ZN9NK2TabBar5countEv` — 12=12 EXACT); NK2Widget ctor signature fix (param 3 = **unsigned long** — the `...PKcmj` mangling match); NK2TabBar::isSelected SCOPED (never called — opaque); NK2Config::groupIsEmpty deferred (2800 B — the next round)
- **8eR (opie-vendor)**: nk2tabbar.{h,cpp} (paintEvent + the count const-
  fix + qfont.h) + nk2widget.{h,cpp} (the ctor signature). Gate green
  (exit 2, "decode bad" x1, sorted-match, content == 8eQ). Skeleton
  896→897 T/W, vendor-only 905→**902** (−3), skeleton-only 136→134 (−2:
  the old `_ZNK...5countEv` + the old `...PKcjj` C2).
- **NK2TabItem::paintEvent @0x45ea5c (708 B — OURS 684)** — IMPLEMENTED
  (the last vendor-only NK2TabItem method): QPainter p; p.begin(this)
  (the machine: begin((QPaintDevice*)(this+36)) — the implicit
  conversion ✓) → **drawPixmap(0, 0, m_priv->active ? pxClicked :
  pxNormal)** — the guard = lbu[priv+36] @0x45eab8 = **ACTIVE** (NOT
  pressed — pressed is @+37! the 8k map's active@+36/pressed@+37
  confirmed by the consumer) — the active path a3 = priv+0 (pxClicked),
  the guard==0 path @0x45ec54: a3 += 16 (pxNormal) — and the `li v0,-1`
  @0x45eac4 RIDES THE beqz's DELAY SLOT → BOTH paths get the full-size
  stack args (0,0,-1,-1 = the drawPixmap defaults — qpainter.h:200-201)
  → **QFont("noah", 12, 50, italic=FALSE)** — the family = "noah"
  @0x5cd080 (the VLE's custom font — the copyright line's "NOAH"),
  pointSize=12, weight=50 (Normal=75 — 50 is custom), italic = the
  [sp+16]=0 **STACK arg** (the 5th value — the QFont ctor's 4th param,
  qfont.h:118-119) → setFont → **drawText(0, 0, r.width(), r.height(),
  36 = AlignCenter, *(QString*)(priv+40), -1, 0, 0)** @0x45ebf0 (the
  crect corner reads ≡ geometry() EXACT; qpainter.h:231-233 — the
  defaults materialized) → end(). The inlined QString dtor of the "noah"
  temporary reads a ZERO slot for the shared-null check (the
  vendor-linker artifact — the §9c family — the same shape as initUI's
  @0x4c91d0) — our C++ handles it. The vtable **452 B = the vendor's**
  (already — the slot existed with the base impl; the override changes
  the entry, not the count).
- **NK2TabBar::count() — the const-fix**: the vendor's mangling
  `_ZN9NK2TabBar5countEv` — **NON-const** (no K) — the 8k skeleton's
  `int count() const` mangled `_ZNK...` — a mismatch (vendor-only).
  Fixed (the decl + the def) — **OURS 12 B = VENDOR 12 B — EXACT**.
  The call site (appendItem's `new NK2TabItem(text, count(), ...)`) —
  non-const context ✓.
- **NK2Widget ctor — the signature fix**: the vendor's mangling
  `_ZN9NK2WidgetC2EP7QWidgetPKcmj` — param 3 = **unsigned long** (`m`),
  param 4 = unsigned int (`j`) — the 8eF skeleton's `uint flags` mangled
  `...PKcjj` — a mismatch (vendor-only). Fixed (the decl + the def) —
  the o32 ABI identical (both 4-byte args) — the body unchanged (the
  m_flags truncation + !(flags & 1)). OURS C2 344 vs vendor 340 (codegen;
  the vendor has C2-only — our C1 remains skeleton-only, the established
  MI-class alias noise).
- **NK2TabBar::isSelected SCOPED (the §38dg list item — committed
  scoping, quality-first)**: the 500 B @0x5b2be8 (the NK2TabBar moc
  region — between initMetaObject and metaObject) is **NEVER CALLED**
  (no .text reference to its call slot 0x645a60 — whole-.text scan; no
  direct j/jal) — and its semantics are OPAQUE as written: it calls
  QObject::receivers("isSelected(NK2TabItem*)") on ITSELF (the signature
  string @0x5d3594 — referenced ONLY by the function itself — NOT in the
  metaObject tables → neither a signal nor a slot), gates on
  [this+4]&0x10, then runs a QGListIterator loop **passing the receivers
  COUNT as the QGList& argument** (the a1 = v0 leftover — nonsensical as
  written — the loop would fault on deref); the loop body dispatches
  through [data+4] with a bit0-tagged pointer (a0 = [data+0] +
  ([data+8]>>1)) — a {base, func, tagged, type@16} record shape. It IS
  a member of the {func,0} pair table @0x63ed38 (with selected(i),
  0x4589c0/0x458a34/0x45c004/0x45c194/0x45b3ac — the table itself has
  NO direct references). Verdict: dead-or-broken vendor code — scoped
  + documented (the §38ds precedent); the symbol stays vendor-only.
- **NK2Config::groupIsEmpty DEFERRED (the next round)**: 2800 B
  @0x4499cc — the big one (the NK2Config family's load-time sibling —
  the vldeps.h notes mention the "inlined QMap cluster" — a dedicated
  round).
- **Future**: NK2Config::groupIsEmpty (2800 B), the NK2 derived family
  (NK2InputDialog/NK2WaitDialog/NK2SpinBox/NK2Mp3/NK2MessageBox statics),
  the vle* component family, VLECanvasView (94), VLEDraw (53),
  VLEMainWindow (32), VLEVarbCurve (42), the 243 free functions.


### 38ec. NK2MessageBox COMPLETE (8eS) — the information/warning detail2 prototype fix (the vendor's mangled prototype = 8 params with FIVE Q-refs — the 5a "honest prototype"'s QString* was a mangling mismatch, ABI identical) + the ODR-note correction + setIcon(QPixmap) added (the 28-B pure tail — §9c-resolved slot 0x646844 → dynsym[2045] = QWidget::setIcon)
- **8eS (opie-vendor)**: nk2messagebox.{h,cpp} + the three caller files
  (vlmainwnd/vlinstructor/vlpkgbrowser — &QString::null → QString::null
  at the detail2 args). Gate green. Skeleton 897→898, vendor-only
  902→**899** (−3), skeleton-only 134→132. **NK2MessageBox: 0
  vendor-only — COMPLETE.**
- **THE PROTOTYPE FIX**: the vendor's mangling
  `...EP7QWidgetRK7QStringS4_S4_S4_S4_ii` = (QWidget*, QString const&
  ×5, int, int) = **8 params (4 stack words)** — the 5a skeleton's
  `const QString* detail2` mangled `...PS3_ii` — a mismatch (the ABI
  identical — both 4-byte words — the behaviour never differed). Fixed
  (the decls + defs + the showBox bridge passes &detail2). The header's
  ODR note CORRECTED: the "7 params (3 stack words)" was an S4_
  miscount — the 8-param prototype IS consistent with the call sites
  (4 stack words {&null, &null, 0, -1}); the REAL ODR quirk stands: the
  common impl @0x440df4 reads a 5th stack word (sel2).
- **setIcon(QPixmap const&) @0x43e608 (28 B — OURS 28 — EXACT — the
  pure tail `jr`)**: ADDED (the 5a round had skipped it — "the base
  virtual serves vtable slot 31 identically" — true behaviourally, but
  the vendor's symbol surface + vtable slot 31 = the LOCAL pure tail).
  The §9c-resolved import: the tail slot 0x646844 → dynsym[2045] =
  **QWidget::setIcon(QPixmap const&)** (UND — the vendor-linker's
  missing-stub artifact — the §38dz family). The virtual override
  reproduces the surface; the body = the qualified base call.
- warning/information: OURS 104 vs vendor 108 (codegen — the behaviour
  identical; the showBox common impl unchanged).
- **Future**: NK2Table (12), NK2WaitDialog (14), NK2SpinBox (15),
  NK2Mp3 (12 — play 5464 B!), NK2InputDialog (17 — C1 2944 B),
  NK2Config::groupIsEmpty (2800 B), NK2_HLS_fun/NK2_Write_hls (1168+28).


### 38ed. NK2Table RECONSTRUCTED (8eT) — NK2Table : QTable : QScrollView (the OLD Qt 2.x table class — NOT QTableView!); sizeof(QTable) = 328 probed → m_flag328 = the first own member (vestigial — always 0 — the NK2MultiLineEdit pattern); the ctor 96=96 / signals 32=32 / staticMetaObject 324=324 / vtable 836=836 ALL EXACT; keyPressEvent = the Escape/Enter signal emits + the gated base call
- **8eT (opie-vendor)**: NEW skeleton nk2table.{h,cpp} + Makefile
  GROUPS/MOCGROUPS (Q_OBJECT). Gate green. Skeleton 898→914 T/W,
  vendor-only 899→**887** (−12 — ALL NK2Table symbols), skeleton-only
  136. **NK2Table: 0 vendor-only — COMPLETE.**
- **THE CLASS**: NK2Table : **QTable** : QScrollView (qtable.h:156 — the
  old Qt 2.x table — the QTableView confusion avoided by checking the
  base ctor import: QTable::QTable(int numRows, int numCols, QWidget*,
  char const*) @0x4553f0 — qtable.h:169). The ctor C1(int, int,
  QWidget*, char*) @0x4553d0 (96 B — **OURS 96 — EXACT**): the base
  forward + `sb zero,328` + the vptr pair (+0 = vtable+8, +36 =
  vtable+800). **sizeof(QTable) = 328** (probed via the compile-only
  negative-array trick) → +328 = the FIRST OWN MEMBER: unsigned char
  m_flag328 — NOTHING else in the class writes it → always 0 →
  vestigial (the NK2MultiLineEdit m_flag328@328 pattern — both bases
  happen to be 328).
- **keyPressEvent @0x455270 (168 B — OURS 152)**: the key = lhu[e+16]
  — Key_Escape (4096) → emit pressEsc(); else Key_Enter (4101 = 0x1005)
  → emit pressEnter(); then `if (m_flag328 == 0)
  QTable::keyPressEvent(e);` — the member != 0 path SWALLOWS (dead —
  the member never non-zero). The emits = the moc signal emitters
  @0x5b1154/0x5b1174 (**32 B — EXACT** — the activate_signal tails, the
  signature strings off the 0x5d0000 anchor).
- **THE SURFACE**: the vtable _ZTV @0x63e108 = **836 B — OURS 836 —
  EXACT** (the QTable base's large vtable + the keyPressEvent override);
  staticMetaObject 324 ✓, initMetaObject 176 ✓, className 24 ✓,
  metaObject 28 ✓, metaObjE 4 ✓, thunks 36 ✓. The skeleton-only noise
  (tr×2/C2/D2/_GLOBAL__I/D — the established moc/gcc-4.1 artifacts).
- **Future**: NK2WaitDialog (14 — ctor 816/start 768/procOneStep 340),
  NK2SpinBox (15 — initUI 2748), NK2Mp3 (12 — play 5464!),
  NK2InputDialog (17 — C1 2944), NK2Config::groupIsEmpty (2800),
  NK2_HLS_fun/NK2_Write_hls (1168+28).


### 38ee. NK2WaitDialog RECONSTRUCTED (8eU) — NK2WaitDialog : QLabel (WFlags 0x80002013 = WStyle_Dialog|WStyle_Customize|type-bits|0x80000000); the 50-ms one-shot → procOneStep ("..." accumulation) + the 180000-ms one-shot → stop (the 3-min timeout); the §9c resolutions: setPalette (0x647930 → dynsym[3128]) + Qt::white (0x644f10) + setText + setAlignment(36) + setBackgroundMode(2) + QFrame::paintEvent tail (0x6448a4) + the qApp double-derefs; the DEAD local fn @0x452fb8 (getenv("OPIEDIR") — unreferenced) → the geometry globals stay zero → setGeometry(0,0,1,1); procOneStep 340 / stop 144 / paintEvent 40 / vtable 524 ALL EXACT
- **8eU (opie-vendor)**: NEW skeleton nk2waitdialog.{h,cpp} + Makefile
  GROUPS/MOCGROUPS (Q_OBJECT). Gate green. Skeleton 914→931 T/W,
  vendor-only 887→**873** (−14 — ALL NK2WaitDialog symbols),
  skeleton-only 139. **NK2WaitDialog: 0 vendor-only — COMPLETE.**
- **THE CLASS**: NK2WaitDialog : QLabel — the ctor @0x453bfc (816 B —
  OURS 804) calls QLabel::QLabel(parent, name, **0x80002013**) — the
  WFlags = WStyle_Dialog (0x2000) | WStyle_Customize (0x10) | the type
  bits 0x3 | 0x80000000 (the vendor's literal). The members: +228
  QString m_text (the ctor copy-ctor from param 1 — tr("Waiting
  please") @0x5ccf7c when empty — the len@+12 isEmpty EXACT), +232 int
  m_step232 (procOneStep sets 3), +236 QTimer* m_timer50, +240 QTimer*
  m_timer180s. sizeof = 244 ✓ (the callers' new(244) @0x51e41c —
  VLEMainWindow::procSave()/openFromFile() — the LIVE call sites).
- **start() @0x45345c (768 B — OURS 744)**: the creation paths (the
  new(44) QTimer(this, 0) + the stores @0x453684/0x453618 + the string
  connects "2timeout()" @0x5ccf48 → "1procOneStep()" @0x5ccf54 /
  "1stop()" @0x5ccf64 — procOneStep/stop are SLOTS) → the tail:
  nk2LoadPixmap("bg_popup_small" @0x5ccf6c — the local @0x4545a4) →
  setBackgroundPixmap (vtable[23]) → show (vtable[41]) →
  **qApp->installEventFilter(this)** (the §9c-resolved qApp slot — the
  filter NEVER consumed — no eventFilter override in the vendor — the
  literal no-op install) → m_timer50->start(**50**, TRUE) +
  m_timer180s->start(**180000** = 0x2BF20, TRUE) — both ONE-SHOT
  (QTimer::start(int msec, bool sshot) — qtimer.h:55).
- **procOneStep @0x453308 (340 B — OURS 340 — EXACT)**: m_step232 = 3
  → m_text += QString("**...**" @0x5ce8f4) (the animation-dot
  accumulation) → update() → qApp->processEvents() (the repaint flush —
  the vlColorLabel mouseRelease pattern).
- **stop @0x452f28 (144 B — OURS 144 — EXACT)**: the guarded timer
  stops → qApp->removeEventFilter(this) (the inverse of start's
  install) → hide() via vtable[42].
- **paintEvent @0x452f00 (40 B — OURS 40 — EXACT)**: the null-guarded
  TAIL to QFrame::paintEvent — the §9c-resolved slot 0x6448a4 →
  dynsym[21] (the colour family's slot — 8eQ; QLabel declares no
  paintEvent — QFrame's is the base).
- **THE ctor's §9c CALLS — ALL RESOLVED (the §38dz mapping)**: setPalette
  (slot **0x647930** → dynsym[3128] = QWidget::setPalette — NOTE: the
  earlier "VLEBaseAttr::VLEBaseAttr" reading was MY hex-conversion
  error (19888 = 0x4DB0, not 0x4DA0) — **the mapping sym = got_idx − 88
  is SOUND — no anomalies**; the .got dump proves it: 0x647934/38/3c/40
  = the setWrapPolicy/noErase/setGeneralData/VLEBaseAttr stubs+addresses
  matching dynsym[3129-3132] exactly); the setColor arg (0x644f10 →
  dynsym[432] = **Qt::white** — role 0 = Foreground — qpalette.h:70);
  setText (0x645600 → QLabel::setText); setAlignment(**36 =
  AlignCenter**) (0x64631c — the NK2SkinLabel slot); setBackgroundMode
  (2 = NoBackground) (0x647190).
- **THE DEAD LOCAL FN @0x452fb8** (getenv("**OPIEDIR**") @0x5cb434 +
  the (int,int) dispatch + the geometry-global writes 64/134) —
  **UNREFERENCED** (no symbol, no .got/.data/.data.rel.ro slot, no
  j/jal — whole-file scan) — the documented dead artifact, NOT
  reconstructed → the .bss geometry globals @0x647A94-0x647AA0 stay
  ZERO → the ctor's setGeometry = **(0, 0, 1, 1)** literally (the
  vtable[49] setGeometry reads G0/G4/G12−G4+1/G8−G0+1) — reproduced
  with our own zeroed globals (nk2WaitGeom[4]).
- **THE SURFACE**: the vtable _ZTV @0x63dee8 = **524 B — OURS 524 —
  EXACT**; initMetaObject 176 ✓, className 24 ✓, metaObject 28 ✓,
  metaObjE 4 ✓, thunks 36 ✓; staticMetaObject 388 vs OURS 384 (−4 —
  the moc data-word difference); tr 92 ✓ (×2 — the 2-arg the established
  noise); D1 388 vs OURS 208 / D0 408 vs 228 (the vendor's dtors inline
  more — the NK2Window D2 precedent — behaviour identical).
- **Future**: NK2SpinBox (15 — initUI 2748 — the base QSpinBox (the
  initUI calls editor()->setAlignment(36) @0x452168-88 — the AlignCenter
  editor), NO ctor symbol in the vendor (inline or dead — check the
  callers)), NK2Mp3 (12 — play 5464!), NK2InputDialog (17 — C1 2944),
  NK2Config::groupIsEmpty (2800), NK2_HLS_fun/NK2_Write_hls (1168+28).


### 38ef. NK2SpinBox RECONSTRUCTED (8eV) — NK2SpinBox : QSpinBox : QFrame, QRangeControl (the THREE-vptr layout — the QRangeControl secondary @+188, offset-to-top −188 — all compiler-generated); the INLINE ctor (no vendor symbol — the five inlined clones are dead copies); initUI = editor AlignCenter + hide the built-in arrows + TWO NK2SkinButtons ("left"/"left_clk"/"left_gry" + "right"/"right_clk"/"right_gry") + 4 connects + setWrapping(true); keyPressEvent/resizeEvent/updateDisplay/enableFocus/focusOutEvent/textChanged ALL SIZE-EXACT; vtable 580 + staticMetaObject 384 EXACT (textChanged = the vendor's SECOND slot — the metaobject string table proved it)
- **8eV (opie-vendor)**: NEW skeleton nk2spinbox.{h,cpp} + Makefile
  GROUPS/MOCGROUPS (Q_OBJECT). Gate green. Skeleton 931→949 T/W,
  vendor-only 873→**858** (−15 — ALL NK2SpinBox symbols), skeleton-only
  142. **NK2SpinBox: 0 vendor-only — COMPLETE.**
- **THE CLASS**: NK2SpinBox : QSpinBox : **QFrame, QRangeControl**
  (qspinbox.h:55) — the three-vptr layout: the primary @+0, the QPD
  @+36, the QRangeControl secondary @+188 (vtable slot 140 = offset-to-
  top −188 — the ctor clones store its vptr at [this+188] = vtable+568 —
  ALL compiler-generated from the plain `: QSpinBox(parent, name)`).
  sizeof(QSpinBox) = 256 (probed) → the members: +256 NK2SkinButton*
  m_btnLeft, +260 NK2SkinButton* m_btnRight. **THE ctor IS INLINE** (no
  vendor symbol — the five inlined ctor clones @0x451fb0/0x452c34/
  0x452ce8/0x452d90/0x452e38 — base + vptr trio + initUI — are ALL
  UNREFERENCED dead copies).
- **initUI @0x452134 (2748 B — OURS 2648)**: editor()->setAlignment
  (36 = AlignCenter) → upButton()->hide() + downButton()->hide() (the
  built-in arrows HIDDEN) → m_btnLeft = new(256) NK2SkinButton(this,
  nk2LoadPixmap("left"/"left_clk"/"left_gry" @0x5ccf28-3c), QString("")
  @0x5cf380, 1, 0) + the right twin ("right"/"right_clk"/"right_gry"
  @0x5ccee0-ec) → the four connects (the "2clicked()" @0x5cb764 =
  QButton's inherited signal → SLOT(enableFocus()) @0x5ccf00 +
  SLOT(stepDown()) @0x5ccf10 for the left; SLOT(enableFocus()) +
  SLOT(stepUp()) @0x5ccf1c for the right) → setWrapping(true) (the
  vtable[116] tail).
- **THE METHODS — ALL SIZE-EXACT**: updateDisplay @0x452070 (196 ✓) =
  the QSpinBox VIRTUAL (vtable slot 125 — qspinbox.h): the base FIRST →
  m_btnLeft->setEnabled(downButton()->isEnabled()) →
  m_btnRight->setEnabled(upButton()->isEnabled()) (the (state>>1)&1^1
  bit ops ≡ isEnabled EXACT — 8eN — the skin buttons FOLLOW the hidden
  arrows' state). keyPressEvent @0x451c48 (168 ✓): the null guard →
  Key_Enter → updateDisplay() → the QWidget::keyPressEvent tail
  (§9c-resolved 0x646fc0 → dynsym[2524]). resizeEvent @0x451cf0 (204
  ✓): w = x2-x1 (**NO +1 — the vendor quirk** ≡ r.width()-1 — the
  corners PRIVATE) + h = height → editor->setGeometry(15, 0, w-29, h) +
  m_btnRight->setGeometry(w-14, 1, 15, h) + m_btnLeft->setGeometry
  (0, 1, 15, h) (the 15-px edge arrows). enableFocus @0x451c00 (24 ✓) =
  the setFocus vtable[36] tail + the SLOT. focusOutEvent @0x451c18 (24
  ✓) + textChanged @0x451c30 (24 ✓) = the updateDisplay vtable[125]
  TAILS (no base calls).
- **THE staticMetaObject 316→384 = THE textChanged SLOT**: the vendor's
  metaobject string table (extracted from the staticMetaObject code:
  "NK2SpinBox" @0x5d3434 + "enableFocus()" @0x5d3440 + **"textChanged()"
  @0x5d3450** + the superclass "QSpinBox" @0x5d3460) — textChanged is
  the vendor's SECOND slot (the 68-B delta) — moving it to the slots
  section → **384 = 384 EXACT**. The vtable **580 = 580 EXACT**.
- **Future**: NK2Mp3 (12 — play 5464 B! timerEvent 1696),
  NK2InputDialog (17 — C1 2944, getText 904), NK2Config::groupIsEmpty
  (2800), NK2_HLS_fun/NK2_Write_hls (1168+28).


### 38eg. NK2Config COMPLETE (8eW) — groupIsEmpty implemented (CALL-FLOW-LEVEL: the empty-name → TRUE path + the groups-map lookup + the ConfigGroup emptiness check — the 2800 B = the inlined QString/QMap COW-detach machinery); THE HLS CLUSTER SCOPED (NK2_HLS_fun/NK2_Write_hls/write_hls — pure global-memory ops, NO library calls — the global struct layouts belong to the VLECanvasView data model → the canvas round)
- **8eW (opie-vendor)**: vldeps.{h,cpp} (the groupIsEmpty decl + impl).
  Gate green. Skeleton 949→950 T/W, vendor-only 858→**857** (−1).
  **NK2Config: 0 vendor-only — COMPLETE** (C1/D0/removeGroup/createDir/
  write/initGroup/load/groupIsEmpty all matched).
- **groupIsEmpty @0x4499cc (2800 B — OURS 2368)**: the empty-name path
  (the len@+12 check → 0x449e10 `li v0,1`) → **TRUE**; the main body =
  the `groups` ConfigGroupMap lookup (operator< ×2 = the find ordering)
  + the ConfigGroup (QMap<QString,QString>) emptiness check — the 2800 B
  = the inlined QString/QMap COW-detach cluster (deleteSelf ×9,
  makeSharedNull ×6, the refcount/new(12) detach — the initGroup 8bd
  shape). Implemented find-based (the non-destructive form — the
  find-vs-operator[] ambiguity documented; unobservable through the
  gate). The caller = the local fn @0x44a5cc (QString(str@0x5CCDA0) +
  the result-to-s0).
- **THE HLS CLUSTER SCOPED (the canvas round)**: NK2_Write_hls
  @0x58c024 (28 B — the pure TAIL to **write_hls()** @0x5c4ad4 1664 B) +
  NK2_HLS_fun @0x58c040 (1168 B — the 2064-B stack frame, the
  memset(2004) buffer, the FP globals @0x5cd3b0/4 + the 0x9e7e20
  constant, the s0-counted loop) + write_hls (the global-array clear/
  read — the stride-848 struct array @0x77c628+820 → 0x7e419c, the
  globals @0x7fda50/54 + @0x7e3e68). **NO library calls in either**
  (pure global-memory ops — no file I/O, no QString). The callers =
  VLECanvasView::moveCiTie()/moveWenDuJiYeMian()/moveShuiWeiJiYeMian()/
  moveHuaPian()/doing() @0x526038-0x527e58 (the canvas drag handlers —
  the NK2_Write_hls + NK2_HLS_fun slot loads pair up in each). The
  global struct layouts = the VLECanvasView data model → the cluster
  reconstructs THERE (the §38dg audit list's canvas front).
- **Future**: NK2InputDialog (17 — C1 2944/getText 904), NK2Mp3 (12 —
  play 5464/timerEvent 1696), then the HLS cluster (3 — the canvas
  round).


### 38eh. THE NK2-FAMILY STATUS + THE TWO REMAINING BLUEPRINTS (8eX — the blueprint round: NK2InputDialog + NK2Mp3 decoded-shaped + SCOPED with full blueprints; the family = COMPLETE minus the 33 documented vendor-only symbols (4 scoped clusters))
- **8eX (np1501 only — no source change)**: the NK2-family front is now
  bounded: the landed classes = NK2MessageBox (8eS) / NK2SkinLabel (8eP) /
  NK2TabBar+NK2TabItem (8k-8aj + 8eR paintEvent) / NK2SpinBox (8eV) /
  NK2Table (8eT) / NK2WaitDialog (8eU) / NK2Config (8eW) /
  NK2MultiLineEdit (8eO) / NK2LineEdit (8eD) / NK2Dialog+NK2Widget+
  NK2Window (8eF/8eG) / NK2SkinButton (8eB-8eN) / NK2TabButton (8al) /
  NK2Config-family (8g-8bd). **REMAINING (33 vendor-only)**:
  NK2InputDialog (17), NK2Mp3 (12), the HLS cluster (3 — the canvas
  round, 8eW), NK2TabBar::isSelected (1 — dead, 8eR).
- **NK2InputDialog BLUEPRINT (the 8eY decode target — 17 symbols)**:
  NK2InputDialog : **NK2Dialog** (the ctor @0x44390c 2944 B calls
  NK2Dialog::C2 @0x43b1ec (parent, name, 0, bool, 0) — the +168 NMQDialog
  iface vptr re-store @0x443998 + the +36 QPD — the thunks: 2×+36 +
  2×+168 ✓ the NK2Dialog MI). THE HUB (the ctor @0x443a54-0x443a74:
  **new(32)** → [this+236] — the first own member (NK2Dialog ends at
  +236)): {+0: ?, **+4: QLineEdit\*** (lineEdit()), **+8: spinBox\***
  (spinBox()), **+12: QComboBox\*** (comboBox()), **+16: QComboBox\***
  (editableComboBox()), +20: ?, **+24: QWidgetStack\***, **+28: Type**}.
  THE ACCESSORS (all 20 B — const — decoded COMPLETE): return the hub
  fields ([[this+236]+4/8/12/16]). setType @0x4434c0 (480 B — DECODED
  COMPLETE): the Type switch (0/1/2/3) → QWidgetStack::raiseWidget
  (hub+24, the matching widget) + the widget's setFocus (vtable[36]) →
  **store the type at hub+28** (@0x443514 — ALL paths converge; the
  out-of-range types store-only) — 0=lineEdit, 1=spinBox, 2=comboBox,
  3=editableComboBox. tryAccept @0x4436a0 (188 B — NEARLY COMPLETE):
  lineEdit->text() into a QString temp (destroyed — the read-and-drop
  quirk) → `if (s1) → the vtable[103] tail` (the accept-like virtual —
  the QDialog chain) else return — **s1 = the filtered-region load
  (PENDING — the hub field or a bool)**. textChanged(QString const&)
  @0x44375c (432 B — NEARLY COMPLETE): `validator = lineEdit-
  >validator(); if (validator) { text = lineEdit->text(); pos =
  lineEdit->cursorPosition(); validator->validate(text, &pos) }`
  (QValidator::validate — the vtable[17] call @0x4437fc — the
  Invalid-rejection result handling @0x443890+ PENDING). THE ctor
  SKELETON (0x443a74-0x443cc0): the QFrame container (0x443a9c) + the
  local fn @0x439e94 (0x443ac4 — PENDING) + the QVBoxLayout
  (0x443af8) + the caption QLabel(QString&, parent, name, f) (0x443b38)
  + addWidget (0x443b54) + the **QWidgetStack** (0x443b90) + addWidget
  (0x443bb0) + setBackgroundOrigin (0x443c04) + the 4 widget news
  (0x443adc/0x443b18/0x443b70/0x443c44 — the classes PENDING — the
  accessors say QLineEdit/spinBox/QComboBox/QComboBox). getText @0x444e4c
  (904 B — PENDING — the static QInputDialog::getText-style factory:
  (QString, QString, QLineEdit::EchoMode, QString, bool*, QWidget*,
  char*)). The callers: getText slot 0x64648c, C1 slot 0x646b24 (the
  loader scan PENDING — reachability check first). The moc:
  staticMetaObject 380 / initMetaObject 176 / className 24 / metaObject
  28 / tr 92 + metaObjE + **s_pPixmap** (the static OBJECT — the
  pixmap cache — the setIcon... the pending decode). The vtable 528 B.
- **NK2Mp3 BLUEPRINT (the 8eZ decode target — 12 symbols)**: NK2Mp3 :
  **QObject** (the C1 @0x4bccc8 928 B calls QObject::QObject(this, 0, 0)
  @0x4bccf8 — NOT a widget!) — **the vtable = 68 B** (0x642c90+8 — the
  QObject-only vtable — 17 slots). The C1: s4 = this+40 (the first
  touched member) + the new(12) node ([s1] = 1 — the state node?) +
  the QString machinery (deleteSelf ×24 — the heavy string init). The
  methods: play(char const*, int) @0x4be644 (**5464 B — the giant —
  the playback state machine**), timerEvent @0x4bdfa4 (1696 B — the
  playback polling), stop @0x4bc980 (664 B), playMp3 @0x4bfb9c (180 B),
  PlayFile @0x4bcc18 (176 B), C1 928 / D1 @0x4bdba8 992 / D0 1020,
  the moc (staticMetaObject/initMetaObject/className/metaObject +
  metaObjE). The lib: madplayer/libnm (the NEEDED libs — the play
  profile PENDING). The callers: PENDING (the scan — reachability
  first). The D1/D0 ~1000 B (the big dtors — the player teardown).
- **THE FAMILY LEDGER**: 33 vendor-only remain — NK2InputDialog (17 —
  blueprint above), NK2Mp3 (12 — blueprint above), the HLS cluster (3 —
  the canvas round, 8eW/§38eg), NK2TabBar::isSelected (1 — dead +
  opaque, 8eR/§38eb). Everything else in the NK2 family: **0
  vendor-only**.


### 38ei. NK2InputDialog RECONSTRUCTED (8eY) — NK2Dialog base (the modal param flows through); the HUB (new(32)@+236: frame/lineEdit/spinBox/comboBox/editableComboBox/okButton/QWidgetStack/type); setType 480=480 + tryAccept 188=188 + the 4 accessors 20=20 + vtable 528=528 + s_pPixmap 4=4 + the 2×36/2×168 thunks ALL EXACT; the ctor = QFrame+setCentralWidget+QVBoxLayout+caption QLabel+QWidgetStack(s_pPixmap-guarded backgrounds)+4 input widgets+确定/撤销 buttons (the max-width setFixedSize pair, ok->move(246,32) — vtable[49] = MOVE not setGeometry, cancel->hide() quirk)+4 connects+the sizeHint<401→resize(400,h) pair (§9c: QDialog::sizeHint/resize)+setType+the parent-icon copy (icon() returns const QPixmap* in Qt 2.3); getText STUBBED+blueprinted (the register mapping unreliable)
- **8eY (opie-vendor)**: NEW skeleton nk2inputdialog.{h,cpp} + Makefile
  GROUPS/MOCGROUPS (Q_OBJECT). Gate green. Skeleton 950→973 T/W,
  vendor-only 857→**837** (−20 — ALL NK2InputDialog symbols incl. the
  getText stub — name-matched), skeleton-only 145.
  **NK2InputDialog: 0 vendor-only.**
- **THE CLASS**: NK2InputDialog : NK2Dialog — the ctor @0x44390c calls
  NK2Dialog::C2(parent, name, 0, **modal**, 0) — the ctor's bool param =
  the NK2Dialog modal; sizeof = 240 (the getText new(240) — NK2Dialog
  ends at +236 + the hub pointer). The HUB (new(32) @0x443a54 →
  [this+236]): {+0 QFrame*, +4 QLineEdit*, +8 QSpinBox*, +12 QComboBox*,
  +16 QComboBox*, +20 QPushButton* (确定), +24 QWidgetStack*, +28 int
  type}. The accessors (20 B each — **EXACT**): return the hub fields.
- **setType @0x4434c0 (480 — EXACT)**: the Type switch (0=Line/1=Spin/
  2=Combo/3=EditCombo) → QWidgetStack::raiseWidget + the widget's
  setFocus → store hub+28 (ALL paths; out-of-range stores only).
- **tryAccept @0x4436a0 (188 — EXACT)**: lineEdit->text() into a temp
  (dropped — s1 = len@+12) → if (!empty) accept() (vtable[103] =
  QDialog::accept).
- **textChanged @0x44375c (432 — OURS 464)**: the validator gate —
  WITH: okButton->setEnabled(validate(text, &pos) == Acceptable) (the
  State: Invalid=0/Intermediate=1/Acceptable=2 — qvalidator.h:56 — the
  result^2<1 ≡ Acceptable-only); WITHOUT: setEnabled(!param.isEmpty())
  — the param IS used on this path (the with-validator path drops it).
- **THE ctor (2944 — OURS 2664)**: the widget_flags@60 &= ~0x4001 RMW
  (parent path only — literal) → hub → new(188) QFrame(this,0,0,TRUE) →
  **setCentralWidget(frame)** (NK2Dialog's own @0x439e94) → new(88)
  QVBoxLayout(frame,15,10,0) → new(228) QLabel(caption,frame,0,0) +
  addWidget → new(208) QWidgetStack(frame,0) + addWidget → the
  s_pPixmap-guarded frame/stack setBackgroundPixmap +
  stack->setBackgroundOrigin(1) → new(204) QLineEdit(frame,0) +
  setDefInputMethods(31,8) + QPEApplication::setInputMethodHint(this,0)
  + the 16-pt font (its own fnt@104) + setFrame(FALSE) (vtable[103] —
  QLineEdit's virtuals: setMaxLength@102, setFrame@103) + setGeometry
  (18,32,218,25) → new(256) QSpinBox(stack,0) → new(160) QComboBox
  (FALSE/TRUE,stack,0) ×2 → new(88) QHBoxLayout(6,0) + addLayout(hbox,2)
  → new(176) QPushButton(tr("确定"),frame,0) (hub+20) + tr("撤销") →
  the max-width setFixedSize pair → **ok->move(246,32)** (vtable[49] =
  QWidget::move — NOT setGeometry — the 2-arg move; the a3/[sp+16]
  leftovers irrelevant) → cancel->hide() (vtable[42] — the literal
  quirk — the reject connect stays dead) → hbox->addStretch(1) +
  layout->addStretch(1) → the 4 connects (returnPressed→tryAccept
  @0x5ccd14/28; textChanged(QString&)→textChanged @0x5ccd38/58; ok
  clicked→accept @0x5ccd78; cancel clicked→reject @0x5ccd84) →
  **sizeHint().width() < 401 → resize(400, sizeHint().height())**
  (§9c-resolved: 0x645214 → dynsym[625] = QDialog::sizeHint; 0x644e84
  → dynsym[397] = QDialog::resize — the plain calls resolve to
  QDialog's — qdialog.h:72/83) → setType(type) → the parent-icon copy
  (**icon() returns const QPixmap\* — qwidget.h:260** — setIcon(*icon)
  guarded by !isNull() — the §9c-resolved 0x646844 slot). The GBK
  strings: 确定 = \xc8\xb7\xb6\xa8 @0x5ccd04, 撤销 = \xb3\xb7\xcf\xfa
  @0x5ccd0c (the skeleton's \x-escape style).
- **getText @0x444e4c (904) — STUB + BLUEPRINT**: new(240) + the ctor +
  setCaption (vtable[32]) + lineEdit()->setText (vtable[108]) +
  setEchoMode (vtable[104]) + the len checks → the exec/return tail
  @0x44508c — the register mapping UNRELIABLE (the ctor call passes s0
  = the echoMode param as the caption?! — vendor weirdness or a
  filtered-region reload) — returns QString::null (the symbol
  name-matched; the behaviour pending the decode). The caller = the
  local fn @0x445200.
- **THE FAMILY LEDGER**: NK2Mp3 (12 — play 5464 B), the HLS cluster (3
  — the canvas round), isSelected (1 — dead) = the 16 remaining
  vendor-only NK2 symbols.


### 38ej. NK2Mp3 RECONSTRUCTED (8eZ) — the +40 block DECODED = QValueList<QString> (QValueListPrivate {count, sentinel, nodes} + QValueListNode {next, prev, data} — 12 B nodes); C1 = the default ctor, D1 = the member dtor, stop()'s teardown = QValueListPrivate::clear() INLINED (byte-for-byte), timerEvent's rebuild = the copy-ctor INLINED (WITH the a0=12 vendor codegen bug — dead-path proof); THE DELAY-SLOT/STUB-TRAMPOLINE MECHANISM (the import slots hold stub addresses that preserve a0-a3 → the vendor's JALR-delay-slot arg setups are VALID); playMp3 = STATIC (the caller Draw_baoxiansi sets a0 only); play STUBBED+blueprinted (5464 B)
- **8eZ (opie-vendor)**: NEW skeleton nk2mp3.{h,cpp} + Makefile
  GROUPS/MOCGROUPS (Q_OBJECT). Gate green. Skeleton 973→989 T/W,
  vendor-only 837→**825** (−12 — ALL NK2Mp3 T/W symbols), skeleton-only
  149 (+tr×2 +the static-init guards). **NK2Mp3: 0 vendor-only.**
- **THE LAYOUT**: +0 vptr, +4 d_ptr, +8..+35 = 28 B m_reserved (UNTOUCHED
  by C1/D1/stop/timerEvent — play's use undecoded), +36 int m_state, +40
  QValueList<QString> m_list, +44 QString m_str, +48 int m_timerId.
- **THE +40 BLOCK = QValueList<QString>** (the 8eZ decode): the vendor's
  "12-B header" = QValueListPrivate<QString> {count@0 (QShared),
  node(sentinel)@4, nodes@8}; the "12-B node" = QValueListNode<QString>
  {next@0, prev@4, data@8} (no vtable — Q_TEMPLATEDLL undefined). C1 =
  `sh = new QValueListPrivate` + sentinel self-link + nodes = 0 (the
  vendor's libqt ALSO inits sentinel.data = shared_null data (ref++) —
  our tree's QValueListPrivate() leaves it uninitialized — VENDOR-QT
  PATCH DIFFERENCE, unobservable: nodes == 0 ⇒ data never read except
  first() — needs a non-empty list — needs play() — never run). D1 = the
  member dtor (~QValueList → derefAndDelete → walk+delete nodes + delete
  sentinel + delete sh — matches 4bd4f0-4bd620). **stop()'s count==1
  teardown = QValueListPrivate::clear() INLINED** (nodes = 0; walk
  node->next deleting each node — the ~QString(data) gives EXACTLY the
  vendor's ref--/shared_null-zero/deleteSelf per node — qstring.h:651
  inline == the machine; sentinel self-relink — byte-for-byte the same
  as 4bca60-4bcaf4). stop()'s count>1 rebuild = a FRESH EMPTY private
  (count--, install — NOT a copy; unlike timerEvent's).
- **THE DELAY-SLOT/STUB-TRAMPOLINE MECHANISM** (§9c synergy): the import
  slots hold STUB addresses (the §9c stub {lw t9,[PLTGOT[0]]; move t7,ra;
  jalr t9; li t8,IDX} preserves a0-a3) → the vendor's JALR-delay-slot
  argument setups are VALID (the callee sees the delay-slot-adjusted
  regs): C1's operator=(m_str, "") (the delay move a0,s0 @0x4bcdc4 —
  a0 = &m_str) + InitMp3(&m_str) (the same move persists); PlayFile's
  playmp3(file) (the delay move a0,s1 @0x4bcc68); stop()'s operator=
  (the delay addiu a1,-3200 @0x4bcb6c). Direct local calls (C1/play in
  playMp3) — the delay slot executes before the target ✓ same.
- **THE ANCHOR SLOT**: gp-32736 = **0x644700** (a .got DATA slot — the
  first 88 .got entries are non-imports; §9c's sym = got_idx-88 gives
  -84 → not an import) holds 0x5D0000 (the "de" string — an embedded-
  data anchor); the code recovers the targets by addiu: C1/stop/timerEvent
  → 0x5D0000-3200 = **0x5CF380 = ""**; PlayFile's printf → 0x5D0000-3232
  = **0x5CF360 = "ERROR: PlayMp3File result is %d\n"** (the addiu @0x4bcc80
  = the BEQZ @0x4bcc7c's delay slot — executes on both paths — valid).
  (The hex-math lesson: -32736 = -0x7FE0 → 0x644700 — my mental 0x8010
  gave 0x6446D0 = 0 — vdis's annotation was RIGHT; and a python negative-
  slice bug (0x5CFF0 < .rodata base) once hallucinated an "embedded ELF"
  — the raw od cross-check settled it.)
- **playMp3 @0x4bfb9c (180) = STATIC**: the mangling is
  static/non-static-identical, but the ONLY caller (VLEDraw::
  Draw_baoxiansi @0x584390 — the VLEDraw round) sets a0 = the file and
  NOTHING else; the codegen (s0 = a0; C1(&temp) via the delay slot;
  play(&temp, s0, 0); D1(&temp); return) reads exactly as
  { NK2Mp3 temp; return temp.play(file, 0); } with a0 = file. As a
  non-static member the flow would be nonsensical (play's a1 = this).
- **C1 (928/892)**: members → m_timerId = 0 (@0x4bcdb0) → m_str = ""
  (no-op — d == shared_null) → InitMp3() (the vendor passes &m_str —
  InitMp3(void) ignores) → if (r != 1) m_state = 2 (the machine's
  intermediate m_state = r store @0x4bcdec is overwritten by = 2
  @0x4bcdf4 — dead — literal). **D1 (992/1000)**: vptr re-store →
  stop() → DestroyMp3() → the member dtors (m_str/m_list — automatic,
  order matches) → ~QObject tail. D0 (1020/1012) automatic.
- **stop (664/636)**: { if (count == 1) { clear() (inlined); if (m_state
  != 1) return m_state; } else { count--; install a fresh empty private; }
  if (m_state != 1) return m_state; while (!IsMp3OnIdle()) { StopMp3();
  m_state = usleep(...); } m_str = ""; return m_state; } — the usleep arg
  = the STALE s0 | 0x86A0 (@0x4bcb24 ori) — the lui s0,0x1 @0x4bcb0c that
  would make it 100000 is **DEAD CODE** (unreachable — the beqz @0x4bcb54
  lands at 0x4bcb10 past it; nothing branches to 0x4bcb0c) — a vendor
  codegen bug on the dead-class path; the intent = usleep(100000).
- **PlayFile (176/176 EXACT)**: { if (!IsMp3OnIdle()) stop(); r =
  playmp3(file); if (r) printf("ERROR: PlayMp3File result is %d\n", r);
  qApp->processEvents() (tail jr) }.
- **timerEvent (1696/748)**: { if (e->timerId() != m_timerId) {
  QObject::timerEvent(e) (dynsym[874] — the zero GOT slot gp-28904,
  loader-filled); return; } if (m_list.isEmpty()) { if (!IsMp3OnIdle())
  return; killTimer(m_timerId); m_str = ""; m_timerId = 0 (the JALR
  delay-slot store @0x4be0a0); } else { if (!IsMp3OnIdle()) return;
  m_str = m_list.first() — the vendor's count<2/rebuild dance == first()'s
  detach+read; THEN THE DEAD THICKET — two more COW cycles (4be208/
  4be310 — the inlined copy-ctor WITH the a0 = 12 codegen bug (the stale
  li a0,12 @0x4be178's delay slot feeds the QString copy-ctor @0x4be190 —
  would crash — proof the path never ran) + QTextCodec::codecForName/
  fromUnicode + QGArray + qWarning (4be480-4be534) — OMITTED, blueprint
  here) } }.
- **play @0x4be644 (5464) — STUB + BLUEPRINT**: reads m_state @entry
  (@0x4be680); 5× QTextCodec::codecForName + 5× toUnicode (the char*/
  QString conversion sites); QValueList<QString>::append (the 944-B
  symbol — the list build), detach ×5 (0x4bfc50 — the 472-B symbol — COW
  copies), operator[] (the 600-B symbol — reads); stop ×2;
  QObject::startTimer ×1 (id → m_timerId); PauseMp3Play ×1; IsMp3OnIdle
  ×1; new(12)×27/delete×29 (inlined node ops); QString copy-ctor ×14;
  deleteSelf ×9; makeSharedNull ×7; anchor "" ×5. → **The three
  QValueList<QString> template symbols (append/detach/operator[]) are
  play-ONLY — they stay vendor-only (3 of the 825) until the play decode
  (round 8fA).** The stub returns 0.
- **THE libmadplayer API**: InitMp3/DestroyMp3/StopMp3/PauseMp3Play/
  IsMp3OnIdle = (void)→int; playmp3(const char*)→int — the vendor
  imports them unmangled (dynsym); our reconstruction (noah-libs/
  libmadplayer/mp3wrap.c) defines them; the rootfs libmadplayer.so
  exports all six (-lmadplayer already in LIBS — the gate unaffected).
  The vendor's junk a0/a1 at the call sites = the functions take void
  (libAbstractLayer's IsMp3OnIdle/InitMp3 confirmed: they read globals
  [gp-32740]→[-2656], ignoring a0/a1).
- **THE FAMILY LEDGER**: the NK2 family after 8eZ = **the 3 QValueList
  template symbols (play-only — 8fA) + the HLS cluster (3 — the canvas
  round, scoped §38eg) + isSelected (1 — dead/scoped §38ed)**. NK2Mp3
  itself: 0 vendor-only (play stubbed — name-matched).


### 38ek. NK2Mp3::play ENTRY GATE EXACT + THE UNREACHABILITY PROOF (8fA) — play = { if (m_state == 1) → the body @0x4be6c8; else return m_state } — and m_state == 1 is NEVER legitimately set (C1 leaves it UNINITIALIZED on InitMp3() success — the beq @0x4bcde8 skips both stores; stop's wait loop stores the usleep result but only runs when m_state == 1 — circular; no other writer; no setter) → the 5300-B body requires heap coincidence; the gate's early return is the ONLY observable behavior. The body is mode-dispatched on a2 (= mode — play is a MEMBER: a0 = this, a1 = file, a2 = mode): case 1 → 0x4becb4; case 0 → 0x4bed68; case 2 → 0x4be9d4; case 3 → 0x4bef10; default → codecForName("GBK" @0x5CCDF0 = anchor 0x5D0000-12816) + toUnicode (the GBK char*→QString conversion — the 5 sites) + the list COW rebuild
- **8fA (opie-vendor)**: nk2mp3.{h,cpp} play stub → the EXACT gate +
  the enriched blueprint (the body stubbed). Gate green. Counts
  UNCHANGED (825 — play was name-matched since 8eZ; this round is
  behavioral fidelity: play 8→12 B = the gate + return m_state).
- **THE SIGNATURE READING**: play is a member — a0 = this, a1 = file
  (const char*), **a2 = mode** (the 8eZ blueprint's "play(file, 0)"
  reading stands for the playMp3 call site; the body's switch reads a2 =
  mode — the earlier "switch on a2 = stale register" confusion resolved:
  a2 IS the third argument slot = mode). playMp3's play(&temp, file, 0)
  → mode 0 → 0x4bed68.
- **THE UNREACHABILITY PROOF** (the §38ek finding — NK2Mp3 is DOUBLY
  dead): (1) NK2Mp3 is never even constructed in the vendor binary (the
  callers are the dead VLEDraw::Draw_baoxiansi path + playMp3); (2) even
  constructed, play's body requires m_state == 1 — which no method ever
  sets: C1 stores NOTHING on InitMp3() success (the beq @0x4bcde8 jumps
  past both stores — the machine's m_state = r @0x4bcdec is the FAILURE
  path only) / stores 2 on failure; stop's wait loop (m_state =
  usleep(...) = 0) runs only when m_state == 1 (circular); timerEvent/
  playMp3/PlayFile don't touch +36; m_state is private — no setter. The
  body executes only on heap coincidence at construction.
- **THE BODY MAP** (the blueprint — decode deferred as unreachable):
  the mode switch (1/0/2/3/default → 0x4becb4/0x4bed68/0x4be9d4/
  0x4bef10/0x4be6e8); the default path: codecForName("GBK") + toUnicode
  (the GBK filename conversion) + the list COW rebuild (4be71c- — the
  same QValueListPrivate copy-ctor pattern as timerEvent's) + the
  call-graph inventory (8eZ §38ej: append/detach×5/operator[] — the
  3 body-ONLY QValueList template symbols (vendor-only); stop×2;
  startTimer×1 (id → m_timerId); PauseMp3Play×1; IsMp3OnIdle×1;
  new/delete ×27/29; QString copy-ctor ×14; deleteSelf ×9;
  makeSharedNull ×7).
- **THE FAMILY LEDGER (FINAL for the NK2 round block)**: the NK2 CLASSES
  are COMPLETE — every NK2* symbol name-matched (NK2Mp3: 0
  vendor-only). The remaining vendor-only NK2-adjacent symbols = **3
  QValueList<QString> template symbols (the play-body-only instantiations
  — deferred as unreachable dead code) + the HLS cluster (3 — the canvas
  round, scoped §38eg) + isSelected (1 — dead/scoped §38ed)** = 7 of the
  825. The VLE campaign continues with VLECanvasView (94).


### 38el. VLECanvasView SKELETON + the first EIGHT methods (8fB) — the electrical-lab canvas (96 vendor-only symbols, ~150 KB) : QWidget — and QWidget : QObject, QPaintDevice in this tree → the MI (the QPaintDevice vptr @+36 = _ZTV+416 — the secondary vtable {−36, NULL, D1/D0 thunks} — the SAME +36 pattern as NK2Dialog's QPD thunks); **sizeof = 616** (the VLEMainWindow::initUI caller @0x51d8b4: new(616) → [mainWindow+288]); **sizeof(QObject) = 36 in this toolchain** (the Qt base — THE 8fB DISCOVERY, see below)
- **8fB (opie-vendor)**: NEW skeleton vlecanvasview.{h,cpp} + vledraw.{h,cpp}
  (placeholder) + Makefile GROUPS/MOCGROUPS. Gate green. Skeleton
  989→1028 T/W, vendor-only 825→**793** (−32: VLECanvasView 96→68,
  VLEDraw 53→50 — the placeholder matched C1/D1/D0), skeleton-only 156.
- **THE QObject = 36 DISCOVERY (the 8fB correction)**: the skeleton's
  VLECanvasView C1 placed m_timer at +548 (not the vendor's +520) →
  sizeof(VLEDraw) = 332 → **sizeof(QObject) = 36** (QObject : Qt —
  qobject.h:58 — the Qt base carries the +8..+35 state; the SAME fact
  that puts QPaintDevice at +36 in the QWidget MI). CONSEQUENCE: 8eZ's
  NK2Mp3 "m_reserved[28] @+8..+35" was a FABRICATION from the wrong
  QObject = 8 assumption — the vendor's NK2Mp3 members (+36 m_state/
  +40 m_list/+44 m_str/+48 m_timerId) are the FIRST members after the
  36-B QObject. FIXED: m_reserved[28] removed — our NK2Mp3 C1 now stores
  at +36/+40/+44/+48 EXACT (machine-verified). (Unobservable — NK2Mp3
  never constructed; the VLECanvasView C1 member placement exposed it.)
  The VLEDraw placeholder reserve = 268 (36+268 = 304 → m_timer@520 ✓).
- **THE LAYOUT (machine-verified in our C1)**: +0..+35 QObject; +36
  QPaintDevice vptr; +40..+155 the QWidget members (the vendor's QWidget
  = 156 B total — EXACT like ours); +156 QPixmap m_screen (the screen
  image); +172 QPixmap m_back (the pending buffer); +188 QPixmap
  m_original; +204/+208 void* (the D1 vtable-D0 delete targets — types
  TBD: initUI allocates; +204 NOT zeroed by C1 — literal); +212 int
  m_bgFlag; +216 VLEDraw m_draw (304 B — the placeholder locks it);
  +520 QTimer* m_timer; +524 NK2Mp3 m_mp3 (52 B); +576..+607 reserved;
  +608 QRgb m_bgColor; +612..+615 reserved. sizeof = 616 ✓.
- **C1 (508/448)**: QWidget(parent,name,wflags) → the vptr pair (auto —
  _ZTV = **452 = 452 EXACT** incl. the secondary) → QPixmap×3 → +208/
  +212 = 0 → VLEDraw ctor @+216 (@0x567d9c) → NK2Mp3 ctor @+524
  (@0x4bccc8) → initUI() (@0x559208 1136 B — STUB: setFixedSize(320,
  214) + the QString building + the 12-pt font + setFont + the widget
  creations + anchor+6928 — the initUI round). DEVIATION: the skeleton
  C1 also zeroes +204/+520 (the vendor leaves them for initUI — the stub
  would crash D1 otherwise).
- **D1 (608/488)**: stop() → delete [+520] (the timer) → delete [+204]/
  [+208] (SKIPPED — the types TBD — documented deviation) →
  free_all_data() (@0x58d420 284 B — the empty stub name-matches) →
  ~NK2Mp3 → ~VLEDraw → ~QPixmap×3 → ~QWidget (the member dtors
  automatic, reverse order — matching). D0 automatic.
- **run (32/32 EXACT)**: m_timer->start(50, FALSE) — the 50-ms canvas
  tick (the NK2WaitDialog pattern). **stop (32/32 EXACT)**:
  m_timer->stop() (tail — no null check — the vendor relies on initUI).
- **paintEvent (196/208)**: bitBlt(this, 0, 0, &m_screen, 0, 0, -1, -1,
  Qt::CopyROP, FALSE) — the a0 = this+36 = the QPaintDevice upcast (the
  MI — automatic); if (!m_back.isNull()) m_screen = m_back — the machine
  check ([pixmap+12] = data; [data+4] = w) == the patched isNull()
  (qpixmap.h:234) EXACTLY; m_back.resize(0, 0) (tail — the double-
  buffer cleared after the blit).
- **setBackgroundColor (56/40)**: m_bgFlag = 1; m_bgColor = (c.rgb() |
  0xff000000) & 0x00FFFFFF (the machine reads [c+4] = QColor::rgbVal —
  qcolor.h private {pix@0, rgbVal@4}; the OR/AND pair cancels = rgbVal &
  0xFFFFFF — literal kept); the TAIL redraw().
- **stepRepaint (32/32 EXACT) / adjustObject (36/36 EXACT)** — the
  SIGNALS THEMSELVES: the vendor's bodies ARE the moc-generated Qt2
  activate calls (the names @0x5D3F5C "stepRepaint()" / @0x5D3F48
  "adjustObject(int)"); our .moc include generates the identical bodies
  (NO cpp definitions — they would collide).
- **THE moc BLOCK (@0x5D3F38 "VLECanvasView")**: the signals
  adjustObject(int)/stepRepaint(); the slots newProject(),
  procLongPress(), procObjectAttribute(), redraw(), doing(),
  setKey(E_CREATE_KEY), loadOriginalImage(), toCreateObject() — all
  declared (the 8 slots STUBBED); NO Q_ENUMS (the vendor's moc block
  carries no enum strings — consistent). staticMetaObject 1036/1104,
  initMetaObject 176/176 EXACT, tr 92/92, metaObjE 4/4, className
  24/24, metaObject 28/28, the +36 thunks 36/36.
- **initGlobalVar (128 — DECODED, STUBBED)**: four memsets zeroing the
  canvas data model .bss: 0x9E95A0/4008, 0x9E8DC8/2004, **0x9E7E20/4008
  (the §38eg NK2_HLS_fun FP global!)**, 0x7FDA58/**2000008** — the region
  0x7FDA58..0x9EA5D8 (~2.1 MB) = the data model (the HLS rounds).
- **setKey (252 — PARTIAL, STUBBED)**: qDebug("...ick: %d" @0x5D0FE8 —
  the MID-STRING pointer into "cAick: %d" @0x5D0FE6 — vendor oddity);
  the key global @0x7656E8 (.bss); if (key == current) return; the
  current == -1 path = the global stride computation (sll/sll/subu/addu
  @0x526b2c-3c — the data model arrays); the QPixmap::resize(pixmap188,
  0, 0) setup = a DEAD LOAD on the main path (vendor codegen artifact).
  The E_CREATE_KEY values = the create-family rounds.
- **redraw (208 — PARTIAL, STUBBED)**: local 0x5255d0 + QPixmap::fill
  (color) + local 0x588fe8 + QWidget::repaint(0,0,...) — the
  initUI/update rounds.
- **VLEDraw PLACEHOLDER (vledraw.{h,cpp})**: : QObject (the vendor's C1
  @0x567d9c 152 B calls QObject::QObject + constructs @+40; D1 @0x567ecc
  144 B) — sizeof 304 LOCKED by the canvas layout (QObject 36 + 268
  reserve); the stubs name-match C1/D1/D0 (the VLEDraw round — 50
  vendor-only — fills them; it is also the NK2Mp3::playMp3 caller
  (Draw_baoxiansi @0x584390 — 8eZ)).
- **THE REMAINING 68**: the create* family (~30 — createDianZhu/
  createDianYuan/createDianChi9V/createXuDianChi/createGanDianChi/
  createWeiAnBiao/createWenDuJi/createShuiWeiJi/createDianLiuJi/
  createDengPao/createXinHaoDeng/createDianLing/createBianZhuQi/
  createBianZhuXiang/createBaoXianShi/createErJiGuan/createJiDianQi/
  createWanYongBiao/createHeiHeZi/createTuPian/createZhuShi/createQuXian/
  createDaoXian/createChiLiXian/createDanDanKaiGuan/createDanShuangKaiGuan/
  createShuZiFuTeBiao/createShuZiOuMuBiao/createPuTongFuTeBiao/
  createShuZiAnPeiBiao/createPuTongAnPeiBiao/createXianQuanChiTie/
  createZhiLiuFaDianJi/createZhiLiuDianDongJi/createGanDianChiZhu/
  createXuDianChiZhu), find/move (find_dianxian_xy 3216, find_obj_to_move
  3836, do_found_lian1/2, findObject 1944, findHeiHeZi 156, moveCiTie/
  moveOther/moveHuaPian/moveWenDuJiYeMian/moveShuiWeiJiYeMian — the §38eg
  HLS callers), deleteObject 9264, repairObject, turnObject, createObject
  1108, do_creat_dianxian 5936, the save/load monsters (saveDataList
  **48964**, readDataList **19644**, saveToFile 1668, openFromFile 1572,
  loadOriginalImage 15512), doing 932, procTiming 3008, update_t 508,
  update_v **12604**, haveAdjustedObject 908, changePictureOrSymbol,
  toCreateHeiHeZi, initPopupMenu 2824, openHeiHeZi 304, the mouse×3
  virtuals (624/696/1764 — stubbed), newProject (stubbed), + free_all_data.


### 38em. VLECanvasView ROUND 2 (8fC) — createObject THE DISPATCHER + THE E_CREATE_KEY MAP (the mini-emulator trace) + THE DATA MODEL GLOBALS NAMED (now_file/show_sign/creat_key/adjust_key/jie_dot_no/just_obj_no/heihezi[2800]/answer/over/b/a/dianxian/fact_*/I/J — the vendor's symtab names) + initGlobalVar REAL (128=128 EXACT) + backgroundColor REAL (72=72 EXACT — the by-value hider) + the setKey MANGLED-NAME FIX (the enum is GLOBAL — E12E_CREATE_KEY, not NS_)
- **8fC (opie-vendor)**: vlecanvasview.{h,cpp} + the 26 create* stubs +
  the globals. Gate green. Skeleton 1028→1058 T/W, vendor-only
  793→**762** (−31: VLECanvasView 68→**38** + new_all_data), skeleton-only 155.
- **THE MINI-EMULATOR (the 8fC tool)**: createObject (@0x553f2c 1108 B) =
  GCC's binary-search switch over creat_key (@0x7656E8) — hand-tracing the
  register reuse (the slti-result beq's at the subtree entries + the dead
  li pairs) FAILED, so a ~60-line MIPS emulator (li/slti/beq/bne/jr/lw-
  slot) traced every key 0..5000 → the 26-case map EXACTLY. (The emulator
  bugs fixed en route: li = addiu-zero (op 9) not ori; slti/sltiu are
  I-TYPE ops 0xA/0xB; BEQ=4/BNE=5 — the opcode table matters!)
- **THE 26-CASE MAP (machine-verified)**: 1→createDianZhuShi,
  4→createShuZiFuTeBiao, 6→createDengPao, 7→createDanDanKaiGuan,
  8→createBaoXianShi, 12→createBianZhuQi, 14→createBianZhuXiang,
  23→createGanDianChiZhu, 24→createXuDianChiZhu, 25→createDianChi9V,
  41→createPuTongFuTeBiao, 52→createDianLiuJi, 53→createShuZiOuMuBiao,
  54→createWanYongBiao, 55→createWeiAnBiao, 61→createXinHaoDeng,
  62→createDianLing, 81→createJiDianQi, 84→createShuiWeiJi,
  85→createWenDuJi, 91→createXianQuanChiTie, 94→createZhiLiuDianDongJi,
  95→createZhiLiuFaDianJi, 1000→createZhuShi, 2000→createHeiHeZi,
  4000→createTuPian. The DEAD li artifacts (2,3,5,13,21,22,51,82,83,86,
  96,2001,3000) trace to the default (return) — NOT cases. The 12
  non-dispatched create* (createDianZhu/createDianYuan/createQuXian/
  createDaoXian/createChiLiXian/createErJiGuan/createGanDianChi/
  createXuDianChi/createDanShuangKaiGuan/createShuZiAnPeiBiao/
  createPuTongAnPeiBiao/createJiuLiuFaDianJi) = the other creation paths
  (do_creat_dianxian/toCreateObject/the wire family — the rounds).
- **THE DATA MODEL GLOBALS NAMED** (the vendor's symtab GLOBAL OBJECTs —
  the skeleton declarations name-match): the control block @0x7656E0..:
  **now_file, show_sign, creat_key (the vendor's typo — KEPT), adjust_key,
  jie_dot_no, just_obj_no, heihezi[2800]** (= 100 × 28 B {flag@0, x@4,
  y@8, w@12, h@16, ?@20..27} — findHeiHeZi's array). The model arrays:
  **dianxian** @0x77C628 (424064 B — the stride-848 wire array — the §38eg
  HLS blueprint's + the do_found_lian2/setKey target), **a** @0x7FDA58
  (2000008 B — the big array + **I**/@0x7FDA50 + **J**/@0x7FDA54 — the
  §38eg HLS globals!), **b** @0x9E7E20 (4008 — the HLS "FP global"),
  **answer** @0x9E95A0 (4008), **over** @0x9E8DC8 (2004), dianzu @0x7E3E68
  (40000), bianliang_no @0x7FCAA8 (4008), fun_graph @0x7FBBA8 (3840),
  zhu_shi_s @0x7661E8 (5600), fact_two_obj @0x7677C8 (**62400**),
  fact_hdbzq @0x779A68 (11200), fact_dcjdq @0x777FD8 (6800),
  fact_ddszkg @0x776B88 (5200), fact_3_15vbiao @0x7EDAA8 (28800),
  fact_06_3abiao @0x7F4B28 (28800). + the metaObjE cluster @0x765600..D0
  (ALL classes' moc object pointers — VLEVarbCurve/VLEMainWindow/
  VLLineEdit/VLMainWnd/VLKeyboardPanel/VLECurveWnd/VLInstructor/VLEToolBox/
  VLECanvasView/VLPkgBrowser/VLEDraw/VLFileBrowser/NK2Mp3).
- **initGlobalVar REAL (128/128 EXACT)**: memset(answer, 4008);
  memset(over, 2004); memset(b, 4008); memset(a, 2000008) — the §38el
  blueprint's four memsets, now named.
- **findHeiHeZi REAL (156/152)**: the heihezi[] hit test — 100 × 28 B,
  point-in-rect (obj.x < x < obj.x+w && obj.y < y < obj.y+h) → the index
  or -1.
- **newProject REAL-partial (436/188)**: stop() → m_screen.resize (the
  rect at +76..+88 {left, top, right, bottom} — w/h = +1 — the offset cast
  — the member is inside the QWidget base region) → m_bgColor =
  0xff7d7d7d (the light-gray default) → m_back/m_original resize(0,0) →
  the +576/+580/+612 zeros → free_all_data() → the +601 BYTE = 0 →
  new_all_data() (@0x5912d4 2976 B — the model allocator — stub) → THE
  TAIL SKIPPED (documented): the dianxian[just_obj_no*848+816] = 0 +
  [[0x648378]] = 0 + the 0x5C5998 call + the resize tail (the model
  round).
- **backgroundColor REAL (72/72 EXACT)**: the BY-VALUE hider of QWidget's
  const QColor& backgroundColor() (qwidget.h:224 — non-virtual — the
  Q_PROPERTY READ pair, qwidget.h:92): the sret convention (a0 = &ret,
  a1 = this) → QColor(m_bgColor, (uint)-1) — the QColor(QRgb, uint
  pixel=0xffffffff) ctor (qcolor.h:84) with the default passed
  EXPLICITLY (@0x5255fc li a2,-1) — literal kept.
- **THE setKey MANGLED-NAME FIX**: the vendor's _ZN6setKeyE12E_CREATE_KEY
  = the length-prefixed UNQUALIFIED enum — the enum is GLOBAL scope, not
  nested (the skeleton's nested version mangled NS_ — a near-miss caught
  by the symbol diff). The enum moved to global; setKey matches now.
- **createObject = 8 B in OURS**: GCC collapses the all-empty-case switch
  (the 26 stubs are empty — the dispatch is source-level-correct; it
  materializes as the create* bodies land). The vendor's 1108 B = the
  binary-search tree.
- **THE REMAINING 38**: find/move (findObject 1944, find_dianxian_xy
  3216, find_obj_to_move 3836, do_found_lian1 780, do_found_lian2 124,
  moveCiTie 516, moveOther, moveHuaPian 456, moveWenDuJiYeMian 448,
  moveShuiWeiJiYeMian — the §38eg HLS callers, turnObject 492), the 12
  non-dispatched create*, deleteObject 9264, repairObject 164, openHeiHeZi
  304, toCreateHeiHeZi 1120, the save/load monsters (saveDataList 48964,
  readDataList 19644, saveToFile 1668, openFromFile 1572), procTiming
  3008, update_t 508, update_v 12604, haveAdjustedObject 908,
  changePictureOrSymbol, initPopupMenu 2824, do_creat_dianxian 5936.
  (+ the free functions: new_all_data/free_all_data/deal_heihezi_data/
  the 0x5C5998 helper.)


### 38en. VLECanvasView ROUND 3 (8fD) — the object-ops cluster: toCreateObject REAL (the createObject INT-return discovery — bnez v0 @0x5543f4 branches on it; the doing-path: doing+update_v+flag+auto_make_dotxy+redraw+run | the else: adjust_key = 0+run), repairObject REAL (adjust_key 6/8 — semantically identical paths, the dead a1/a2 artifact), do_found_lian2 REAL (the dianxian stride-848 marker 0xff9696fa @+4/+820 + jie_dot_no++ @+824 + dianxian_lian1 = 0 + m_original.resize(0,0) tail), turnObject/openHeiHeZi/toCreateHeiHeZi/update_v STUBBED+blueprinted + THE FREE FUNCTIONS NAMED (auto_make_dotxy/makeFactImageTurn_90/makeFactImageTurn_180/deal_heihezi_data/dianxian_lian1)
- **8fD (opie-vendor)**: vlecanvasview.{h,cpp}. Gate green. Skeleton
  1058→1065 T/W, vendor-only 762→**755** (−7: VLECanvasView 38→**32** +
  auto_make_dotxy), skeleton-only 155.
- **THE createObject INT RETURN (the 8fD finding)**: toCreateObject's
  bnez v0 @0x5543f4 branches on createObject's return — the default path
  sets v0 = 0 (move v0,zero @0x5540ec) INTENTIONALLY → createObject =
  **int** (the case paths tail-jr the create* — the chain carries the
  value → the create* = int too (the documented assumption)). The
  skeleton: createObject int (cases return createXxx(); default 0), the
  26 create* stubs → int (0). (The 8fC void declarations were wrong —
  the mangling doesn't encode it; the symbol surface was unaffected.)
- **toCreateObject (@0x554380 264/164 — REAL)**: { stop(); just_obj_no =
  -1; adjust_key = creat_key; if (createObject()) { doing(); update_v();
  m_bgFlag(+212) = 1 (the delay-slot store @0x55444c); auto_make_dotxy();
  redraw(); } else { adjust_key = 0; } run() (tail — BOTH paths) }.
- **repairObject (@0x528c88 164/108 — REAL)**: { if (adjust_key == 6 ||
  == 8) { m_bgFlag = 1; fact_two_obj[jon*312+16] = 0; doing(); } } — the
  two machine paths are SEMANTICALLY IDENTICAL (path A's a1 = &fact_
  two_obj[jon*312] + a2 = jon setups are DEAD — doing() is the no-arg
  _ZN...5doingEv — the setKey dead-resize pattern again). The stride:
  jon*39*8 = jon*312 (the fact_two_obj entry size — 62400/312 = 200
  entries).
- **do_found_lian2 (@0x524468 124/120 — REAL)**: { &dianxian[jon*848]:
  [+4] = 0xff9696fa (the marker — the vendor's lui 0xff96/ori 0x96fa
  literal); jie_dot_no++; [+824] = the new counter; [+820] = the marker;
  dianxian_lian1 = 0; m_original.resize(0, 0) (tail) }. The stride =
  jon*848 (the machine: 121→968→847→+1 = 848 ✓ the §38eg dianxian).
- **turnObject (@0x526610 492 — STUB + BLUEPRINT)**: the jump-table switch
  over adjust_key < 84 (the table @0x5D1BF0 — the gp-relative entries:
  MOST → 0x526724 (the plain return — also the >= 84 path); {22, 24} →
  0x526670 (path A); the rest → 0x526738 (path B)). Both:
  auto_make_dotxy() + &fact_two_obj[jon*312] + the state [entry+8] ∈
  {1, 3, (5)} → the sub-blocks (0x5267d4/dc/e4/ec/f4+ — past the method's
  end — the shared tail); path A's default: makeFactImageTurn_90(jon)
  (@0x5905B8 632 B) + makeFactImageTurn_180(jon) (@0x59031C 668 B) +
  makeFactImageTurn_90 + redraw + flag. **turnObject = the object-image
  ROTATION (90/180°)** — the fact_two_obj model round.
- **openHeiHeZi (@0x5253e0 304 — DECODED, STUB — the vleInputPassword
  dep)**: { if (heihezi[jon].name(@+24) != "") { heihezi[jon].flag = 0
  (the delay-slot store); deal_heihezi_data() (@0x5C5CBC 232 B); } else {
  vleInputPassword dlg(this, 0) (@0x49C960 1992 B — the vendor-only class
  — 13 symbols — **clieckOk typo #2** (vleHeiHeZi @0x49b550 has one too!);
  : NK2Dialog lineage — exec() via NK2Dialog::exec @0x43A5F4); dlg.exec();
  ~dlg (@0x49C1F0 48 B); } } — the password-dialog path lands with the
  vleInputPassword round.
- **THE heihezi ENTRY COMPLETED**: {flag@0, x@4, y@8, w@12, h@16,
  QString name@24} (28 B — the openHeiHeZi name check proves +24 = the
  QString; the ?@20 = the pad).
- **THE FREE FUNCTIONS NAMED (the 243 family)**: auto_make_dotxy
  (@0x5C5998 348 B — the stub name-matches; toCreateObject/turnObject/
  newProject call it), makeFactImageTurn_90 (@0x5905B8 632 B),
  makeFactImageTurn_180 (@0x59031C 668 B), deal_heihezi_data
  (@0x5C5CBC 232 B), + the globals **dianxian_lian1** (@0x648378 4 B —
  do_found_lian2/newProject's zero target), **fact_two_obj[15600]**
  (@0x7677C8 62400 B), **dianxian[106016]** (@0x77C628 424064 B — the
  stride-848 array — sizes EXACT).
- **THE REMAINING 32**: find/move (findObject 1944, find_dianxian_xy
  3216, find_obj_to_move 3836, do_found_lian1 780, moveCiTie 516,
  moveOther, moveHuaPian 456, moveWenDuJiYeMian 448,
  moveShuiWeiJiYeMian — the §38eg HLS callers), the 12 non-dispatched
  create*, deleteObject 9264, the save/load monsters (saveDataList
  48964, readDataList 19644, saveToFile 1668, openFromFile 1572),
  procTiming 3008, update_t 508, haveAdjustedObject 908,
  changePictureOrSymbol, initPopupMenu 2824, do_creat_dianxian 5936.


### 38eo. VLECanvasView ROUND 4 (8fE — compact) — changePictureOrSymbol REAL (the show_sign TOGGLE + the pici loop + the redraw tail — the normalized for-loop; make_fact_two_obj_pici = VOID(void) — the a0 = i setup DEAD) + the FLOAT-coordinate discovery (the +576..+607 reserved = the FLOAT set — moveHuaPian's lwc1 $f6,584; update_t's +612 clock base) + update_t/haveAdjustedObject STUBS (the clock/elapsed FP blueprint) + the move-family feasibility probe (FP-heavy — the model round)
- **8fE (opie-vendor)**: vlecanvasview.{h,cpp}. Gate green. Skeleton
  1065→1069 T/W, vendor-only 755→**752** (−3: changePictureOrSymbol/
  update_t/haveAdjustedObject; + make_fact_two_obj_pici), skeleton-only
  156. **VLECanvasView: 29 remain.**
- **changePictureOrSymbol (@0x5267fc 180/B — REAL)**: { if (show_sign)
  show_sign = 0 (the path-B delay-slot store @0x5268ac — the b @0x5268a8
  merges into the loop); else show_sign = 1; for (i = 0; i < 200; i++) {
  if (fact_two_obj[i].field8(@+8 = int 2 — the stride-312 entries) == 0)
  break; make_fact_two_obj_pici(); } redraw() (tail) }. The machine's
  rotated loop (the s1 +312 advance = the bnez delay — always; the a0 = i
  setup DEAD — **pici = VOID(void)** — the mangling _Z21make_fact_two_obj_pici
  carries no param suffix — the dead-setup pattern again) normalized to
  the for-loop above (the traces equivalent).
- **THE FLOAT-COORDINATE DISCOVERY**: the +576..+607 "reserved" region =
  **float[8]** (moveHuaPian's lwc1 $f6,584(a0) @0x526470 — the picture
  coordinate; +612 = the FLOAT clock base — update_t's lwc1 $f20,612) —
  re-declared m_coords576[8] + m_reserved612 float (the newProject int/
  byte stores land via casts). The animation coordinate set — the move/
  proc rounds will name the fields.
- **update_t (@0x52f464 508 — PARTIAL, STUB — blueprint)**: clock() →
  int→float → sub.s with [this+612] (the elapsed) → div.s by the float
  constant @0x5D1BD4 (anchor+7132 — the normalize factor) → the
  [0x6498F0] global → +64 QString → toDouble(bool*) — the FP-heavy
  timing math — the proc/timing round.
- **THE MOVE-FAMILY PROBE (the §38eg HLS callers — deferred)**:
  moveHuaPian (@0x526448 456) = the FP coordinate transform (the
  fact_hdbzq[11200] @0x779A68 arrays — the stride jon*224; the .rodata
  float constants @0x5D1AF8..0x5D1B1C (anchor+3832..3868); the double
  intermediate math; the [0x648390] global → the index). The family:
  moveCiTie 516, moveWenDuJiYeMian 448, moveShuiWeiJiYeMian 416,
  moveOther **2140** + the HLS cluster (NK2_Write_hls 28 / NK2_HLS_fun
  1168 — the memset(2004) = **over** / write_hls 1664) — FP+model-heavy
  → the model round (the fact_* arrays' typing first).
- **THE REMAINING 29**: find/move (findObject 1944, find_dianxian_xy
  3216, find_obj_to_move 3836, do_found_lian1 780, moveCiTie/moveOther/
  moveHuaPian/moveWenDuJiYeMian/moveShuiWeiJiYeMian — the §38eg HLS
  cluster), the 12 non-dispatched create*, deleteObject 9264, the
  save/load monsters (saveDataList 48964, readDataList 19644, saveToFile
  1668, openFromFile 1572), procTiming 3008, update_t 508,
  haveAdjustedObject 908, initPopupMenu 2824, do_creat_dianxian 5936.


### 38ep. VLECanvasView ROUND 5 (8fF) — the save/load FILE pair REAL: saveToFile (the TWO-output save — blobFile = the pic[] image blobs (per entry: the QImage-like A save → "/tmp/tmpimg.png" → size+bytes), listFile = the data list via saveDataList+saveDataToFile; the pic[] = 200×16 {A(12 QImage-like), B(4 ptr)} decoded) + openFromFile (free_all_data+new_all_data+dianxian cleanup+readDataFromFile/readDataList+the blob's QImage::loadFromData+doing+first_do = 1+redraw) + readDataList/saveDataList STUBS + THE VLStorage PAIR ALREADY RECONSTRUCTED (vlfile.cpp — saveDataToFile 1108/1096, readDataFromFile 2416/2060 — the externs link) + the globals pic[800]/first_do named
- **8fF (opie-vendor)**: vlecanvasview.{h,cpp}. Gate green. Skeleton
  1069→1073 T/W, vendor-only 752→**748** (−4), skeleton-only 156.
  **VLECanvasView: 25 remain.**
- **saveToFile (@0x541a90 1668/1768 — REAL)**: { if (blobFile) { f1 =
  fopen(blobFile, **"wb"** @0x5CDA60); if (f1) for (e = pic+12; e !=
  pic+3212; e += 16) { if (!*e) → cleanup; temp = QString
  ("/tmp/tmpimg.png" — the **literal pool** @0x5CDB18: the 4 words
  0x706d742f/0x706d742f/0x2e676d69/0x676e70 = "/tmp"+"img."+"png");
  ((QImage*)(e-12))->save(temp, **""** @0x5CD9F4 — the extension-detected
  format); f2 = fopen(the literal, **"rb"** @0x5D3A68); if (!f2) →
  cleanup; fseek END/ftell/fseek SET → size; buf = malloc(size); if
  (!buf) → cleanup; fread(buf, size, 1, f2); fclose(f2); fwrite
  (&size, 4, 1, f1); fwrite(buf, size, 1, f1); free(buf); } cleanup:
  fclose(f1); remove(the literal); } THE TAIL (@0x541d08 — even on the
  !blobFile path — the beqz @0x541acc): list = the empty QStringList
  (the vendor's QValueListPrivate construction with the sentinel-data
  init — the vendor-QT patch pattern); **saveDataList(this, &list)**
  (@0x535b4c); **saveDataToFile(listFile, &list)** (@0x464860 — the
  vlfile pair); m_bgFlag(+212) = 0; ~list (automatic). THE pic[] DECODED:
  **200 × 16-B entries {A@0 (12 B — the QImage-like image), B@12 (4 B —
  the ptr — NULL-checked)}** @0x648934 (3200 B — the entries pic+12..
  pic+3196, the end pic+3212 — in-bounds ✓).
- **openFromFile (@0x535528 1572/1364 — REAL)**: { free_all_data();
  new_all_data(); dianxian_lian1 = 0; dianxian[jon*848+816] = 0 (the
  delay-slot store); auto_make_dotxy(); m_original.resize(0,0); list;
  readDataFromFile(listFile, &list) (@0x46583C); readDataList(this,
  &list) (@0x529834); f = fopen(blobFile, "rb"); fread(&size, 4, 1, f);
  buf = malloc(size); fread(buf, size, 1, f); **QImage::loadFromData
  (buf, size, "")** (@0x535788 — THE GAP: the machine's a0 = [s1-12] —
  the register flow incomplete; the QImage heap-allocated (new(12) +
  placement QImage() @0x5356e8-535700) — the skeleton: the local QImage
  (documented approximation)); free; fclose; auto_make_dotxy() again;
  doing(this); m_bgFlag = 0; **first_do = 1** (@0x648354 — the named
  global; the neighbors ddszkg_station @0x64835C, dot_x @0x648360);
  redraw(this); ~list. }
- **readDataList (19644) / saveDataList (48964 — THE LARGEST METHOD IN
  THE BINARY) — STUBS** (the save/load monster round).
- **THE VLStorage PAIR**: saveDataToFile (@0x464860 1108) +
  readDataFromFile (@0x46583C 2416) — **ALREADY RECONSTRUCTED in
  vlfile.cpp** (the VLStorage round — 1096/2060 ours — the externs link;
  the QStringList = the CLASS (qstringlist.h:51 : QValueList<QString>) —
  the mangling ER11QStringList ✓).
- **THE REMAINING 25**: find/move (findObject 1944, find_dianxian_xy
  3216, find_obj_to_move 3836, do_found_lian1 780, moveCiTie 516,
  moveOther 2140, moveHuaPian 456, moveWenDuJiYeMian 448,
  moveShuiWeiJiYeMian 416 — the §38eg HLS cluster), the 12
  non-dispatched create*, deleteObject 9264, initPopupMenu 2824,
  do_creat_dianxian 5936.


### 38eq. VLECanvasView ROUND 6 (8fG) — do_found_lian1 REAL (the wire-connection dot placer): first call = the point store + the conditional screen adoption; second call (dianxian_lian1 == 1) = the WIRE SEGMENT (VLPainter(&m_screen) + QPen(setRgb(150,150,250), 2, SolidLine) + drawLine(dot_x, dot_y, word584, word588) — THE TYPE CONFUSION: +584/+588 read as FLOAT by moveHuaPian but as RAW WORDS by drawLine — kept literally via the int* casts) + THE WIRE GLOBALS NAMED (dot_x/dot_y/old_x/old_y/d_x/d_y/moving) + the CFG merge @0x526c04 (both paths → the data/w check → the adopt → the store)
- **8fG (opie-vendor)**: vlecanvasview.{h,cpp}. Gate green. Skeleton
  1073→1074 T/W, vendor-only 748→**747** (−1), skeleton-only 156.
  **VLECanvasView: 24 remain.**
- **do_found_lian1 (@0x526b98 780/804 — REAL)**: { if (dianxian_lian1
  == 1) { the second call — the wire segment: m_back = m_screen;
  VLPainter painter(&m_screen) (@0x4633EC — VLPainter : QPainter —
  vlpainter.h ✓); QColor::setRgb(150, 150, 250) (the light-blue);
  QPen(color, 2, Qt::SolidLine); setPen; ~pen; drawLine(dot_x, dot_y,
  *(int*)&m_coords576[2], *(int*)&m_coords576[3]) — the type confusion
  kept literally; old_x/old_y = the words; painter.end(); m_original =
  m_screen; } THE MERGE (@0x526c04): data = [m_original+12] (the
  QPixmap data — the offset cast — the paintEvent back-buffer check's
  offset); if (data) { dianxian_lian1 = 1; if ([data+4] (w)) { the
  adopt: m_screen = m_original; m_back = m_screen; m_original.resize
  (0,0); repaint(0, 0, r[2]-r[0]+1, r[3]-r[1]+1, FALSE) — the +76
  rect } }. THE STORE (@0x526c24): old_x = x; old_y = y; dot_x = x;
  dot_y = y. }
- **THE WIRE GLOBALS NAMED**: dot_x @0x648360, dot_y @0x648364,
  old_x @0x648368, old_y @0x64836C (the four declared — do_found_lian1
  uses them) + ddszkg_station @0x64835C, d_x @0x648370, d_y @0x648374,
  moving @0x64837C (the move family declares the rest). The first
  call's flow: data NULL → store only (no flag); data + w → flag +
  adopt + repaint + store; data + !w → flag + store (the s0 = &m_screen
  delay-slot leftover — dead).
- **THE REMAINING 24**: find/move (findObject 1944, find_dianxian_xy
  3216, find_obj_to_move 3836, moveCiTie 516, moveOther 2140,
  moveHuaPian 456, moveWenDuJiYeMian 448, moveShuiWeiJiYeMian 416 —
  the FP-heavy §38eg cluster + the HLS functions), the 12
  non-dispatched create*, deleteObject 9264, initPopupMenu 2824,
  do_creat_dianxian 5936.


### 38er. VLECanvasView ROUND 7 (8fH) — createQuXian REAL (the fun_graph slot claim: 10×384 scan, flag@+68, i<8 → claim {+24 = -60.0f, +28 = +60.0f, +72/+76 = the raw584/588 words, new QImage → fun_graph_map[i], just_obj_no = i, make_fun_graph_bitmap(i), creat_key = 0, return 1}; else the NK2MessageBox::warning "你已经用完了实验中的函数对象。" GBK @0x5D11BC — the skeleton warning signature MATCHES the call (sel1 = 0, sel2 = -1 defaults)) + THE MORE GLOBALS NAMED (fun_graph/fun_graph_map/make_fun_graph_bitmap + adjust_huapian/moving_huapian/adjust_yemian/moving_yemian/adjust_citie/moving_citie/make_heihezi/heihezi_x1/heihezi_y1/ddszkg_station) + THE moveHuaPian FP PROBE (div-by-0.0 constants — the FP quagmire — deferred+blueprinted)
- **8fH (opie-vendor)**: vlecanvasview.{h,cpp}. Gate green. Skeleton
  1074→1076 T/W, vendor-only 747→**745** (−2: createQuXian +
  make_fun_graph_bitmap), skeleton-only 156. **VLECanvasView: 23
  remain.**
- **createQuXian (@0x532004 804/1552 — REAL)**: the fun_graph slot
  claim. { for (i = 0; i < 10; i++) if (fun_graph[i*384+68] == 0) →
  { if (i < 8) → THE CLAIM: [entry+68] = 1; [entry+72] = word584 (the
  raw m_coords576[2] — the type-confusion pattern); [entry+76] =
  word588; [entry+28] = 60.0f (@0x5D1BE4); [entry+24] = -60.0f
  (@0x5D1BE0); fun_graph_map[i] = new QImage (new(4) + placement
  QImage() — QImage = 4 B in this tree); just_obj_no = i;
  make_fun_graph_bitmap(i) (@0x58C01C 8 B — the stub name-matches);
  creat_key = 0 (@0x532210 — the li v1,1 @0x532204 feeds the RETURN,
  not the store); return 1; else → the warning } }; the loop exhausted
  → the warning. THE WARNING (@0x532058): temp = QString("")
  (@0x5CF380 — overwritten by the tr sret into the SAME slot sp+44 —
  the vendor's slot reuse); NK2MessageBox::warning(this,
  tr("你已经用完了实验中的函数对象。" GBK @0x5D11BC), <the uninit sp+40
  — the vendor bug — approximated with QString()>, null-ref×3 (the
  machine's 0s — approximated with empty QStrings), 0, -1). The
  skeleton's NK2MessageBox::warning signature (nk2messagebox.h:329 —
  caption/text/button/detail1/detail2/sel1 = 0/sel2 = -1) MATCHES the
  call exactly. The warning path's RETURN untraced (the skeleton
  returns 0 — documented).
- **THE GLOBALS NAMED (the 0x6483xx-0x6489xx sweep)**: fun_graph
  @0x7FBBA8 (3840 B — 10 × 384: {+24 float, +28 float, +68 flag, +72
  int, +76 int}), fun_graph_map @0x6488E0 (40 B — 10 QImage* ptrs),
  make_heihezi @0x648380, heihezi_x1 @0x648384, heihezi_y1 @0x648388,
  moving_huapian @0x64838C, adjust_huapian @0x648390, moving_yemian
  @0x648394, adjust_yemian @0x648398, moving_citie @0x64839C,
  adjust_citie @0x6483A0, ddszkg_station @0x64835C, d_x @0x648370,
  d_y @0x648374, moving @0x64837C (the move family declares the rest).
- **THE moveHuaPian FP PROBE (deferred + blueprint)**: moveHuaPian
  (@0x526448 456) = the FP coordinate transform — fact_hdbzq (11200 B
  @0x779A68 — the stride jon*224 entries, the float @+4) + adjust_
  huapian (the index @0x648390) + the .rodata float constants
  (anchor+3832..3868 = 0x5D0EF8..0x5D0F1C: {0.0, 3.109375, 0.0,
  -3.1015625, 0.0, 3.015625, 0.0, -2.796875, 0.0, 2.859375}) + the
  mixed float/double/int conversions (cvt.s.w on lwc1-loaded bits —
  the type confusion) + **div.d by 0.0** (the [anchor+3832] = 0.0
  divisor — inf/nan propagation) — the FP quagmire → the move family
  round (the constants + the layout recorded here).
- **THE REMAINING 23**: find/move (findObject 1944, find_dianxian_xy
  3216, find_obj_to_move 3836, moveCiTie 516, moveOther 2140,
  moveHuaPian 456, moveWenDuJiYeMian 448, moveShuiWeiJiYeMian 416 —
  the FP-heavy §38eg cluster + the HLS functions), the 11
  non-dispatched create* (createQuXian DONE), deleteObject 9264,
  initPopupMenu 2824, do_creat_dianxian 5936.


### 38es. VLECanvasView ROUND 8 (8fI — fidelity) — createHeiHeZi REAL (the heihezi[] slot probe: first free flag@+0 → make_heihezi = 1 + old_x/old_y/heihezi_x1/heihezi_y1 = the raw584/588 words + return 1; the full array → the NK2MessageBox::warning "实验中的黑盒子已经使用完了。" GBK @0x5D11E0) + THE WARNING-SLOT-PAIR CORRECTION (the caption = "" + the text = tr(msg) — the TWO destructor runs @0x532428/0x532470 prove both QString slots constructed — createQuXian's warning call fixed to match) + the globals make_heihezi/heihezi_x1/heihezi_y1
- **8fI (opie-vendor)**: vlecanvasview.cpp. Gate green. Counts
  UNCHANGED (745 — createHeiHeZi was name-matched since 8fD; this
  round is behavioral fidelity — the 8fA pattern). Skeleton 1076 T/W.
- **createHeiHeZi (@0x532328 628/1372 — REAL)**: { for (i = 0; i <
  100; i++) if (heihezi[i].flag(@+0) == 0) { make_heihezi = 1; old_x
  = word584; old_y = word588; heihezi_x1 = old_x; heihezi_y1 = old_y;
  return 1; } — the raw m_coords576 words (the type-confusion pattern
  again); the full array → NK2MessageBox::warning(this, "",
  tr("实验中的黑盒子已经使用完了。"), null×3, 0, -1); return 0
  (untraced — approximation) }. The machine's loop: v1 = heihezi;
  the end check (beq v1, heihezi+2800) rides the bnez delay path —
  the normalized for-loop ≡.
- **THE WARNING-SLOT-PAIR CORRECTION (§38es)**: createQuXian's warning
  call had caption = msg + text = "" — WRONG: the machine's TWO
  destructor runs (@0x532428 [sp+40] + @0x532470 [sp+44]) prove BOTH
  QString slots constructed — "" → sp+44 (the ctor) + tr(msg) → sp+40
  (the sret) — so caption (a1 = sp+44) = **""** and text (a2 = sp+40)
  = **msg**. createQuXian fixed to warning(this, QString(), msg,
  QString(), QString(), QString(), 0, -1). (The earlier "tr sret
  overwrites the ctor slot" theory — retracted: the destructors
  settle it.)
- **THE GLOBALS**: make_heihezi @0x648380, heihezi_x1 @0x648384,
  heihezi_y1 @0x648388 (declared). The GBK string @0x5D11E0 =
  实验中的黑盒子已经使用完了。 (\x-escapes — the skeleton style).
- **THE REMAINING 23** (unchanged): find/move + HLS (the FP cluster —
  §38er's moveHuaPian blueprint), the 10 non-dispatched create*
  (createHeiHeZi done), deleteObject 9264, initPopupMenu 2824,
  do_creat_dianxian 5936.


### 38et. PROGRESS BLUEPRINT (8fJ-start — recorded at the session boundary) — moveCiTie PROBED (the FP animation quagmire: fact_two_obj[adjust_citie*312]+256/260 float coords, the word588-[g@0x6483A4] delta, cvt.d.w/sub.d, the constants anchor+3800..3812 @0x5D0ED8.., the c.lt.d/bc1f clamp-to-constants, the globals @0x6483A0 = adjust_citie + @0x6483A4 = ?) — DEFERRED with moveHuaPian (§38er); createErJiGuan PARTIALLY DECODED (~40% — the claim pattern + the attribute block):
- **createErJiGuan (@0x533328 1096 B — the 8fJ-start partial decode)**: { scan the 200 fact_two_obj entries (the stride-312; the field8 == 0 = free — the v1 = fact_two_obj+8 walk, +312/iter); the first free at i: if (i < 198 — slti @0x53338c — the createQuXian i<8 pattern scaled) → THE CLAIM: [entry+4] = **82** (the type — 82 = the createObject key space's neighbor (81/84) — the erjiguan's own key, non-dispatched); [entry+20] = word584; [entry+24] = word588 (the raw coords — the type-confusion pattern); the attribute block: [entry+228/188/196/212/220] = 17; [entry+208/168/176/200] = 16; [entry+224/172/180/184/192/204/216] = 4; [entry+48/40] = -13; [entry+112/104] = 14; [entry+44/108/52/116] = 0; then tr(GBK @0x5D1228) → the QString::operator=(entry[0], tr-result) — **the fact_two_obj entry layout: {QString name@0, type@4, scanFlag@8, ?@12/16, x@20, y@24, ...attributes@40..228} (312 B)**; the i >= 198 / full path → 0x533514 (the warning — the createQuXian/HeiHeZi pattern) }. PENDING (the 8fJ batches): 0x533464-0x533514 (the operator= continuation + the return), 0x533514-0x53359C (the warning path), the GBK string @0x5D1228. **[DONE 8fJ/§38eu — the tail decoded (the jd+1/+2/+3 @28/32/36 + jie_dot_no += 3 + just_obj_no = i + creat_key = 0 + pici + return 1); the warning path = the standard pattern; the GBK = 实验室中的二极管已经用完了。 @0x5D121C — the 0x5D1228 read was the mid-string error (the name string = 二极管 @0x5D1268)]**.
- **THE moveCiTie PROBE (deferred — the FP cluster)**: { a1 = adjust_citie; s0 = &fact_two_obj[a1*312]; a2 = word588; v1 = [g@0x6483A4]; delta = a2 - v1 (mtc1 → cvt.d.w); f2 = [s0+256] - double(delta); [s0+256] = f2; c.lt.d [anchor+3800], f2 → if !(const < f2) → 0x5260B4; else [s0+260] = f3 (?? — the f3 provenance untraced); the clamp path: [s0+256/260] = the constants anchor+3808/3812; the globals: 0x6483A0 = adjust_citie, 0x6483A4 = ? (the delta base — named?) }. The FP constants (anchor+3800..3812 = 0x5D0ED8..0x5D0EE4) + the f3 mystery + the 0x5260B4 branch — the move-family round (with moveHuaPian §38er + moveWenDuJiYeMian/moveShuiWeiJiYeMian/moveOther + the HLS functions).
- **THE 8fJ-start QUEUE** (the next session — PROGRESS: createErJiGuan DONE 8fJ/§38eu; createJiuLiuFaDianJi DONE 8fK/§38ev; the rest pending): createErJiGuan completion (3 batches) → the create* siblings (the claim pattern known — createDaoXian/createChiLiXian (the wire family — dianxian stride-848), createJiuLiuFaDianJi, createDanShuangKaiGuan, createShuZiAnPeiBiao, createPuTongAnPeiBiao, createGanDianChi, createXuDianChi, createDianZhu, createDianYuan) → findObject (1944) → the move/FP cluster → deleteObject/do_creat_dianxian/initPopupMenu.


### 38eu. VLECanvasView ROUND 9 (8fJ) — createErJiGuan REAL (the diode 二极管 creation — the §38et blueprint completed): the fact_two_obj slot claim (200 scan, field8==0, i<198) + the full attribute block (type@4 = 82, the raw584/588 coords @20/24, 17×5, 16×4, 4×7, -13×2, 14×2, 0×4 @40..228) + tr("二极管" @0x5D1268) → the name @+0 + the tail (jie_dot_no += 3, the jd+1/+2/+3 @28/32/36, the flag@8 = 1, just_obj_no = i, creat_key = 0, pici) + return 1; the full/i≥198 → the warning "实验室中的二极管已经用完了。" @0x5D121C + THE pici DEAD-ARG CONFIRMATION (createErJiGuan passes a0 = i — pici = VOID(void) — the dead-setup pattern's THIRD instance)
- **8fJ (opie-vendor)**: vlecanvasview.{h,cpp}. Gate green. Skeleton
  1076→1077 T/W, vendor-only 745→**744** (−1), skeleton-only 156.
  **VLECanvasView: 22 remain.**
- **createErJiGuan (@0x533328 1096/1812 — REAL)**: the §38et blueprint
  completed: { scan the 200 fact_two_obj entries (the field8@+8 == 0 =
  free); the first free at i: if (i < 198) → THE CLAIM: [4] = 82 (the
  type — the diode's key-space neighbor); [20]/[24] = the raw584/588;
  the attribute block (17×5 @228/188/196/212/220; 16×4 @208/168/
  176/200; 4×7 @224/172/180/184/192/204/216; -13×2 @48/40; 14×2 @
  112/104; 0×4 @44/108/52/116); name = tr("二极管" @0x5D1268) → the
  QString @+0 (the vendor's op on the zero-init .bss — faithful); jd =
  jie_dot_no; [28] = jd+1; [32] = jd+2; jie_dot_no = jd+3; [8] = 1;
  [36] = jd+3; [232/236] = 0; just_obj_no = i; creat_key = 0; [16] =
  0; make_fact_two_obj_pici() (the a0 = i DEAD — VOID(void)); return
  1 } else the warning: NK2MessageBox::warning(this, "",
  tr("实验室中的二极管已经用完了。" @0x5D121C), null×3, 0, -1); return 0
  (untraced). THE ENTRY LAYOUT confirmed: {QString name@0, type@4,
  scanFlag@8, ?@12, ?@16, x@20, y@24, jd1@28, jd2@32, jd3@36, attrs@
  40..52/104..116/168..236} (312 B).
- **THE pici DEAD-ARG (the third instance)**: createErJiGuan @0x5334e4
  sets a0 = i before the pici call — pici = VOID(void) (the mangling
  _Z21make_fact_two_obj_pici — no suffix — 8fE's proof) — the a0 setup
  DEAD (the dead-setup pattern: changePictureOrSymbol's pici calls
  (§38em) + repairObject's a1/a2 into doing (§38en) + THIS). The
  skeleton calls it arg-less (the mangled name stays suffix-free).
- **THE GBK STRINGS**: 二极管 @0x5D1268 (the name — tr); 实验室中的二
  极管已经用完了。 @0x5D121C (the warning). (The 0x5D1228 "极管已经用
  完了。" fragment — the mid-string read error, corrected: the warning
  tr = anchor+4636 = 0x5D121C.)
- **THE REMAINING 22**: find/move + HLS (the FP cluster — §38er/§38et),
  the 9 non-dispatched create* (createErJiGuan done — the claim pattern
  now DOUBLY known: createQuXian's fun_graph + createHeiHeZi's
  heihezi-probe + createErJiGuan's fact_two_obj), deleteObject 9264,
  initPopupMenu 2824, do_creat_dianxian 5936.


### 38ev. VLECanvasView ROUND 10 (8fK) — createJiuLiuFaDianJi REAL (the AC-generator 交流发电机 creation — the fact_two_obj claim, type@4 = 93): the attribute block (3×2, the 41/28 alternating block @168..220 ×7 pairs, 33/−6/47 pairs) + THE FLOAT CONSTANTS (f0/f2 = 0.0 — [0x5CD3B0]/[anchor+3960] — the §38eg "FP global" pair = RODATA constants; f1 = 1.875; f3 = 2.3125 → entry[232/236/264/268/272/276]) + **bmp_fact_two_obj[200]** @0x6485C0 (800 B — the QImage* map — 79 referencing sites — the §9c slot resolved: 0x646AFC → dynsym[2219]) + the +580 RAW-WORD counter increment + the GENERIC warning "实验室中的器件已经用完了。" @0x5D1290 (not component-specific!)
- **8fK (opie-vendor)**: vlecanvasview.{h,cpp}. Gate green. Skeleton
  1077→1078 T/W, vendor-only 744→**743** (−1), skeleton-only 156.
  **VLECanvasView: 21 remain.**
- **createJiuLiuFaDianJi (@0x533c30 1260/1948 — REAL)**: the
  createErJiGuan pattern (the fact_two_obj 200-scan, field8@+8 == 0,
  i < 198): { [4] = 93 (the type); [20]/[24] = raw584/588; [48]/[40] =
  3; name = tr("交流发电机" @0x5CE8F8) → @+0; [224] = 41, [228] = 28,
  [52] = 33, [112] = -6, [116] = 47; the 41/28 alternating [168..220];
  [44] = 33, [104] = -6, [108] = 47; jd: [28] = jd+1, [32] = jd+2,
  jie_dot_no = jd+3, [8] = 1, [36] = jd+3; [272] = 0.0f, [276] =
  2.3125f; creat_key = 0; just_obj_no = i; [232] = 0.0f, [236] =
  1.875f; [16] = 0, [240/244] = 0, [256/260] = 0; [264] = 0.0f, [268]
  = 2.3125f; bmp_fact_two_obj[i] = new QImage (new(4) + placement
  QImage()); **+580 WORD += 1 (m_coords576[1] — the raw-int increment
  — the counter in the float-coord field!)**; return 1 }. The i >= 198
  / full → the warning: **"实验室中的器件已经用完了。"** @0x5D1290 —
  the GENERIC device message (the createQuXian/HeiHeZi/ErJiGuan
  warnings are component-specific; THIS one is generic — a variation
  worth noting). The warning RETURN untraced (0 — approximation).
- **bmp_fact_two_obj RESOLVED**: the slot 0x646AFC (static value
  0x6485C0 — the DATA-relocation slot — NOT a zero slot) → **the named
  global bmp_fact_two_obj** @0x6485C0 (800 B = 200 QImage* ptrs) —
  declared; 79 lw sites reference the slot (the create*/delete family).
  (The §9c dynsym formula gave setMinimumSize for the WRONG slot
  (0x646AF4 — my hex slip — 0x5BE4 vs 0x5BEC) — the corrected slot
  0x646AFC → dynsym[2219] = bmp_fact_two_obj ✓.)
- **THE FLOAT CONSTANTS**: f0 = [0x5CD3B0] = 0.0 and f1 = [0x5CD3B4] =
  1.875 — the §38eg "NK2_HLS_fun FP globals" are **RODATA constants**
  (0x5CD3B0 ∈ .rodata — the HLS blueprint's "globals" = the read-only
  FP pairs); f2 = [anchor+3960] = 0.0, f3 = [anchor+3964] = 2.3125.
  The skeleton stores the literals (documented — the source addresses).
- **THE REMAINING 21**: find/move + HLS (the FP cluster), the 8
  non-dispatched create* (createDianZhu/createDianYuan/createDaoXian/
  createChiLiXian/createGanDianChi/createXuDianChi/createDanShuangKaiGuan/
  createShuZiAnPeiBiao/createPuTongAnPeiBiao — hmm 9 listed, 21 = 8+…
  the audit's count), deleteObject 9264, initPopupMenu 2824,
  do_creat_dianxian 5936.

### 38ew. VLECanvasView ROUND 11 (8fL) - createJiDianQi REAL (the relay 电磁继电器 creation - the fact_dcjdq claim; the 0.1 double as two LWC1 halves; the i<49 off-by-one; the warning return TRACED = 0)
- **8fL (opie-vendor e11c293bd)**: vlecanvasview.cpp only. Gate green
  (exit 2, "decode bad" x1, output identical). fact_dcjdq[1700] added
  (BSS 0x1a90 = 6800 B = the vendor's exact size). Function 1720 B vs
  vendor 996 B (unoptimized skeleton - expected).
- **THE MACHINE (@0x532f44, 996 B)**: a 50-slot array of 136-B entries
  (fact_dcjdq @0x777FD8 — the 6800-B global). Scan i = 0..49 on the
  flag @+12 (== 0 = free). The claim test is slti(i, 49): index 49 is
  REJECTED (the off-by-one — the loop bound 50 and the claim bound 49
  disagree; transcribed literally).
- **THE CLAIM**: [4] = raw584, [8] = raw588 (the type-confusion pattern
  again), name = tr("电磁继电器" @0x5CE9FC) -> QString @+0, [12] = 1,
  [20] = 0, [24] = 0.0f, [28] = 1.875f, the jd tail [40]/[52]/[64]/[68]/
  [80]/[92] = jd+1..jd+6, jie_dot_no = jd+6, creat_key = 0,
  just_obj_no = i, return 1. NO bmp_fact_two_obj QImage (the 200-slot
  family only).
- **THE 0.1 QUIRK (literal)**: [32]/[36] are stored from TWO lwc1 loads
  at 0x5CD208/0x5CD20C = the words 0x9999999A / 0x3FB99999 = the double
  0.1 (0x3FB999999999999A) split into halves. The machine stores the RAW
  WORDS; their float views (-1.588e-23 / 1.45) are not the intent. The
  skeleton stores the bit patterns as unsigned ints (not floats) - the
  same discipline as the rest of the literal transcriptions.
- **THE FLOAT PAIR 1**: [24]/[28] = [0x5CD3B0] = 0.0f and [0x5CD3B4] =
  1.875f (rodata, verified by read) - the 'de'-base (0x5D0000) relative
  loads at -11344/-11340.
- **THE FULL PATH (TRACED, not approximated)**: caption = QString("")
  (the literal empty string at 0x5CF380 - not the null QString()),
  text = tr("实验室中的电磁继电器已经用完了。" @0x5D1244, 32 B), NK2MessageBox::
  warning(this, "", text, null x3, 0, -1), and the epilogue's
  `move v0,zero` (@0x5331c8) makes the return 0. This corrects the
  "warning RETURN untraced" approximation of the 8fJ/8fK siblings: the
  same epilogue shape applies there (to be re-verified before relying
  on it).
- **THE JIDIANQI TAIL CHECK**: jd is read AFTER the tr() call (the
  machine's order: tr @0x532fd0, jd @0x533034..) - the skeleton keeps
  that order.
- **REMAINING (VLECanvasView)**: ~20 create* stubs (the 1-2.5 KB
  family: createZhuShi 1196, createTuPian 1572, createDianLing 2160,
  createWenDuJi 2324, ...), find/move + HLS (the FP cluster - the 8fJ
  moveCiTie probe), deleteObject 9264, initPopupMenu 2824,
  do_creat_dianxian 5936.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38ex. VLECanvasView ROUND 12 (8fM) - createZhiLiuFaDianJi + createZhiLiuDianDongJi REAL (the DC generator / DC motor — the JiuLiu template) + the createZhuShi BLUEPRINT (the note-list family — deferred)
- **8fM (opie-vendor c4b5d834d)**: vlecanvasview.cpp only. Gate green.
  Both symbols now T (vendor 1260 B each; skeleton 1872 B unoptimized).
- **THE TEMPLATE CONFIRMED**: both are the createJiuLiuFaDianJi claim
  (fact_two_obj @+8 flag, i < 198, the 41/28 block [168..220],
  [224]/[228] = 41/28, [112]/[116] = -6/47, [104]/[108] = -6/47, the
  jd tail [28]/[32]/[36] + jie_dot_no = jd+3, [8] = 1, the 'de'+3960
  pair [264]/[268]/[272]/[276] = (0.0, 2.3125) VERIFIED by read at
  0x5D0F78/0x5D0F7C, the -11344 pair [232]/[236] = (0.0, 1.875), QImage
  per slot, +580 += 1).
- **THE DIFFERENCES (read from the machine)**: type 95 (DC generator,
  名 直流发电机 @0x5CE904) / 94 (DC motor, 直流电动机 @0x5D12AC);
  [40]/[48] = 1 (the JiuLiu template: 3); [44]/[52] = 36 (JiuLiu: 33).
- **THE FAIL PATH (TRACED — both)**: caption = QString("") (the literal
  empty string @0x5CF380, not the null QString()); text = the GENERIC
  device-full message @0x5D1290 (= GBK_JIULIUFADIJI_FULL's bytes); the
  return = 0 (the move v0,zero before the epilogue — the same traced
  shape as createJiDianQi 8fL).
- **OPEN CHECK (the JiuLiu/ErJiGuan siblings)**: createJiuLiuFaDianJi
  and createErJiGuan (8fJ/8fK) use QString() as the caption and an
  UNTRACED return 0. The 8fL/8fM traces show QString("") + return 0 for
  the same family — the JiuLiu/ErJiGuan caption/return need the same
  re-verification (dump their fail paths; not done this round).
- **createJiDianQi (8fL) cross-check**: fact_dcjdq is the 50-slot
  (136-B) relay array — NOT the fact_two_obj 200-slot family; the claim
  is flag @+12 with the i<49 bound.
- **createZhuShi BLUEPRINT (@0x53259c, 1196 B — DEFERRED, a new class)**:
  - the global zhu_shi_s (stride 56; the flag @+0 (entry+0 == 0 = free),
    i < 98 claim bound — the scan is 100). The slot pointer
    s4 = zhu_shi_s + i*56 + 48 (a pointer to a 12-B LIST HEAD); if the
    head count == 1 (@0x53275c) → the teardown path (walks and frees the
    12-B nodes, the QString @+8 deleteSelf), else the head is ALLOCATED
    (new(12) x2 — the head + the sentinel node — with the sentinel
    self-linked @+0/+4, the count @0). The list is a hand-rolled
    doubly-linked list (node: next@0, prev@4, payload@8).
  - the entry claim: [4] = raw584 (x) → +4? — the subu/addu/sw @0x5326b8-0x5326c0
    stores x at entry+4; y = raw588 → +8 (@0x5326dc).
  - THE DIALOG: a STACK vleNoteEdit (C1(this=sp+48, parent = [this+12],
    name = "" @0x5cf380) @0x5326e8 → NK2Dialog::exec() @0x5326f8 (the
    virtual-free direct call) → vleNoteEdit::~vleNoteEdit (D1 @0x532714).
    just_obj_no = i (@0x5326ec via the v0 return slot — the NOTE: the
    store is through v0 = the C1 return?? — VERIFY before implementing);
    creat_key = 0; return 1.
  - THE FAIL PATH: the 100-note limit warning "您已经使用完了100个注释"
    (@0x5d1200) via NK2MessageBox::warning(this, "", msg, null x3, 0, -1).
  - THE BLOCKER: vleNoteEdit has NO skeleton class (grep: zero hits) —
    its header/ctor/exec must be decoded first (a new class — own round).
- **REMAINING (VLECanvasView)**: ~18 create* stubs (createZhuShi (above),
  createTuPian 1572, createDianLing 2160, createWenDuJi 2324,
  createShuiWeiJi 2328, createDianZhuShi 2164, createDengPao 2632, ...),
  find/move + HLS (the FP cluster), deleteObject 9264, initPopupMenu 2824,
  do_creat_dianxian 5936.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38ey. VLECanvasView 8fN - the fail-path CHECK (createErJiGuan + createJiuLiuFaDianJi) VERIFIED — caption QString("") + the return 0 TRACED (opie-vendor b2ae01a6e)
- **THE OPEN CHECK (38ex) RESOLVED**: both functions' fail paths use the
  literal empty caption QString("") (from 'de'-3200 = 0x5CF380, the same
  string as the 8fM DC pair) and return 0 via `move v0,zero`
  (createErJiGuan @0x533610, createJiuLiuFaDianJi @0x533f90). The
  skeleton had QString() — changed to QString("") + the TRACED comments.
- **Scope discipline**: the "untraced (approximation)" comment sat on
  three functions (createHeiHeZi, createQuXian, createErJiGuan); only
  createErJiGuan and createJiuLiuFaDianJi were traced — the other two
  keep the old comment (a global replace had touched them; reverted).
- **JiuLiu claim re-read (verified)**: [40]/[48] = 3, [44]/[52] = 33 —
  the skeleton's JiuLiu values are CORRECT (the 8fM DC pair differs:
  1/1 and 36/36 — documented there).
- **GATE BASELINE REGENERATED**: the original r.out and the
  /tmp/opencode scratch tools (dumpfn.py, the vle-safe dir) were LOST
  when the server restarted. The gate baseline is now HEAD (c4b5d834d)
  built in a private copy-and-swap (the working-tree file swapped out,
  rebuilt, run, restored). Worktree output == HEAD output (exit 2,
  "decode bad" x1). Note: the VENDOR binary's output ORDERS the
  "decode bad" block earlier than the skeleton does (vendor line 4,
  skeleton line 14) — same lines, different position — so the gate
  baseline is the skeleton's own output, not the vendor's.
- **Disassembly tooling (restart-safe)**: the toolchain's
  `mipsel-linux-objdump -d --start-address=VA --stop-address=VA` works
  on the stripped VLE (VA = the readelf symbol address; the plain host
  objdump does NOT know MIPS). Scratch output goes under the scratchpad
  dir, not /tmp.
- **the gate**: exit 2, "decode bad" x1, output identical to HEAD.

### 38ez. createZhuShi -> vleNoteEdit BASE LAYOUT DECODED (the +36 and +168 secondaries RESOLVED; the MyToolBar "+36 mystery" RESOLVED too)
- **THE CLASS EXISTS IN THE BINARY**: vleNoteEdit (and a duplicate
  VLNoteEdit — the same layout, a leftover) — vtable _ZTV11vleNoteEdit
  @0x641738 (528 B); ctor @0x49f85c (2548 B); saveData @0x49e72c (3492
  B); createData @0x49da40 (760 B); procVariantSelected(int) @0x49f4d0
  (908 B); tr @0x5bb234; meta machinery @0x5bb058/0x5bb290/0x5bb670.
  No vleNoteEdit class in the skeleton yet (grep: zero hits).
- **THE +36 SECONDARY = QPaintDevice OF QWidget (verified)**: the
  vtable's Thn36 thunks are QWidget/QPaintDevice methods (scanLine,
  bytesPerLine, graphicsContext, cmd). `sizeof(QObject) == 36` is
  compile-checked (a C++98 negative-array probe against the Qt 2.3.10
  headers, -fno-rtti, the VLE Makefile flags). `QWidget : QObject,
  QPaintDevice` puts the QPaintDevice subobject at +36 — exactly.
  **This is the SAME secondary that stalled MyToolBar in 8dZ** — the
  "offset-to-top = -4 fits NO base" reading was a mis-read; the MyToolBar
  +36 vptr is QWidget's QPaintDevice vptr. The MyToolBar class
  reconstruction is therefore UNBLOCKED (its layout = QWidget + vptr
  + the +36 QPaintDevice + the +153/+156/+160 members).
- **THE +168 SECONDARY = NMTitleButtonsInterface (verified)**:
  `sizeof(QDialog) == 168` (probe). NMQDialog : QDialog,
  NMTitleButtonsInterface (opie-vendor library/nmqdialog.h:18) — so the
  Thn168 thunks (D0/D1) are the NMTitleButtonsInterface base of the
  NMQDialog chain. vleNoteEdit therefore inherits NMQDialog (via
  NK2Dialog — the vendor NK2Dialog : NMQDialog, nk2dialog.h:47) with the
  same two secondaries.
- **OPEN (the next step)**: the ctor's first base-ctor call — resolve the
  jalr targets (the lw t9,-NNN(gp) GOT slots → the .rel.dyn / dynsym
  names) to confirm the primary base is NK2Dialog (not NMQDialog
  directly). The skeleton's NK2Dialog(QWidget*, const char*) ctor is the
  expected call.
- **createZhuShi (@0x53259c) — still DEFERRED behind vleNoteEdit** (the
  38ex blueprint stands: the zhu_shi_s 56-B entries, the 12-B list-head
  + sentinel nodes, the stack vleNoteEdit C1(parent=[this+12], "") +
  NK2Dialog::exec + D1, the 100-note warning "您已经使用完了100个注释").
- **the gate**: (no code change this round — notes only).

### 38fa. VLECanvasView ROUND 13 (8fO) - createBaoXianShi REAL (the fuse 保险丝 — the JiuLiu template, type 8, the 18/17/3 block, the raw-word float pair)
- **8fO (opie-vendor 2ebaea81d)**: vlecanvasview.cpp only. Gate green.
  T symbol present (skeleton 1844 B vs vendor 1216 B — unoptimized).
- **THE MACHINE (@0x533770, 1216 B)**: the createJiuLiuFaDianJi template
  (fact_two_obj 200-scan, flag @+8 == 0, i < 198). Type 8.
- **THE CLAIM**: [20]/[24] = raw584/588; name tr(保险丝 @0x5CE9B8) →
  @+0; [228/188/196/212/220] = 18; [208/168/176/200] = 17; [224/172/
  180/184/192/204/216] = 3; [48]/[40] = -14; [112]/[104] = 14;
  [44/108/52/116] = 0.
- **THE TAIL (JiuLiu-identical)**: jd tail [28]/[32]/[36] + jie_dot_no =
  jd+3; [8] = 1; [248]/[252] = 0.0f/1.875f (the 'de'-11344 pair); [232]/
  [236] = the RAW WORDS 0x174d6123/0x2f52f8ac (the 'de'+3944 pair — the
  machine's lwc1/swc1, stored literally as words; the float views
  6.6e-25/1.9e-10 are not the intent); [16] = 0; creat_key = 0;
  just_obj_no = i; bmp_fact_two_obj[i] = new QImage; +580 WORD += 1;
  return 1.
- **THE FAIL PATH (TRACED)**: caption QString("") (@0x5CF380), text
  tr(实验室中的保险丝已经用完了。 @0x5D1270), NK2MessageBox::warning(...,
  0, -1), return 0 (the move v0,zero @0x533aa4 before the epilogue).
- **REMAINING (VLECanvasView)**: ~17 create* stubs (createDianZhuShi
  2164, createDengPao 2632, createBianZhuQi 2300, createBianZhuXiang
  2140, createDianLiuJi 2492, createWeiAnBiao 2584, ...), find/move +
  HLS (the FP cluster), deleteObject 9264, initPopupMenu 2824,
  do_creat_dianxian 5936.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fb. VLECanvasView ROUND 13b (8fP) - createWanYongBiao REAL (the multimeter 万用表) + THE _FULL STRING FAITHFULNESS FIX (the stray 使)
- **8fP (opie-vendor edeb39018)**: vlecanvasview.cpp only. Gate green.
  createWanYongBiao T symbol (skeleton 1816 B vs vendor 1300 B).
- **createWanYongBiao (@0x52ef50, 1300 B)**: the JiuLiu template. Type
  54; [40/48/104/112]=74; [224]=78/[228]=80; [52]=33/[116]=60;
  [44]=33/[108]=60; the 78/80 alternating block [168..220]; name 万用表
  @0x5D1114. THE TAIL differs from the JiuLiu tail: [256]/[260] =
  0.0f/2.375f (the 'de'-3536 pair); [16] = 1 (NOT 0); [232]/[236] =
  plain zeros; bmp_fact_two_obj[i] = new QImage — the MACHINE additionally
  assigns it a COPY of the bmp_wanyongbiao global (the multimeter
  bitmap: new(4) + QImage() then QImage::operator=(bmp_wanyongbiao
  .copy()) + ~QImage, @0x52f148-52f198). NO +580 increment. The bitmap
  copy + bmp_wanyongbiao's runtime loading are DEFERRED with the resource
  round (the function is dead behind the gate; the integer data model is
  the faithful part). Fail path: caption "", text 万用表 message
  @0x5D10F4, return 0 (traced — move v0,zero @0x52f2c4).
- **THE STRING FAITHFULNESS FIX (the systematic find)**: the six
  component "already used up" _FULL macros carried a stray \xca\xb9 (使)
  — "已经使用完了" instead of the vendor's "已经用完了". VERIFIED against
  the binary: the component messages (器件/保险丝/万用表/电磁继电器/
  二极管/交流发电机) use 用完了 (NO 使); ONLY 黑盒子 (@0x5D11E0) and the
  100-note message (@0x5D1200) use 使用完了. The six macros corrected
  (GBK_HEIHEZI_FULL untouched); all SEVEN now match the vendor strings
  byte-for-byte (verified by macro-extraction vs the .rodata bytes).
- **THE TWO VARIANTS (the reference)**: "实验室中的X已经用完了。" (the
  component family, no 使) vs "实验室中的黑盒子已经使用完了。" + "您已经
  使用完了100个注释筐。" (the 使 variants). The 37 "用完了" strings in
  .rodata are the component family.
- **bmp_wanyongbiao RESOLVED**: a vendor global @0x64852C (the 4-B symbol
  size is a misreport — the machine calls QImage::copy() on it, so it is
  a QImage object). The skeleton does NOT declare it yet (the copy is
  deferred with the resource round).
- **REMAINING (VLECanvasView)**: ~16 create* stubs (createDianZhuShi
  2164, createDengPao 2632, createBianZhuQi 2300, createBianZhuXiang
  2140, createDianLiuJi 2492, createWeiAnBiao 2584, createTuPian 1572,
  createXianQuanChiTie 1336, ...), find/move + HLS (the FP cluster),
  deleteObject 9264, initPopupMenu 2824, do_creat_dianxian 5936.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fc. VLECanvasView ROUND 14 (8fQ) - createXianQuanChiTie REAL (the coil-and-magnet 线圈与磁铁 — the rich float layout, the bmp_xianquan0 copy deferred)
- **8fQ (opie-vendor 2cb57432e)**: vlecanvasview.cpp only. Gate green.
  T symbol (skeleton 1848 B vs vendor 1336 B). Both GBK macros verified
  to match the vendor strings byte-for-byte.
- **createXianQuanChiTie (@0x534ff0, 1336 B)**: the JiuLiu template.
  Type 91; [52]/[44] = -15; [228]=22; [112]=20/[116]=11; the 22 block
  [168..224] (15 slots); [40]/[104]/[48]=20, [108]=11; name 线圈与磁铁
  @0x5CE6C0.
- **THE TAIL**: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1;
  [232]/[236] = 0.0f/1.875f ('de'-11344); [256]/[260] = 0.0f/3.3828125f
  ('de'+3976/3980); [264]/[268] and [272]/[276] = 0.0f/2.375f (the
  'de'-3536/3532 pair stored TWICE); [16]/[240]/[244]=0;
  bmp_fact_two_obj[i] = new QImage — the machine additionally assigns it
  a COPY of the bmp_xianquan0 global (the same copy shape as
  createWanYongBiao's bmp_wanyongbiao). NO +580 increment. The bitmap
  copy is deferred with the resource round (the skeleton uses the sibling
  (int)new QImage pattern).
- **THE FAIL MESSAGE WORDING**: "实验室中线圈和磁铁已经用完了。" @0x5D12CC
  — the vendor's literal wording: 实验室中 (NO 的) and 和 (not 与). A
  wording variant worth noting (the other component messages use
  实验室中的X).
- **bmp_xianquan0**: a vendor global (the QImage the machine copies into
  the slot) — NOT declared in the skeleton yet (deferred with the resource
  round, like bmp_wanyongbiao).
- **REMAINING (VLECanvasView)**: ~15 create* stubs (createTuPian 1572,
  createDianZhuShi 2164, createDengPao 2632, createBianZhuQi 2300,
  createBianZhuXiang 2140, createDianLiuJi 2492, createWeiAnBiao 2584,
  ...), find/move + HLS (the FP cluster), deleteObject 9264,
  initPopupMenu 2824, do_creat_dianxian 5936.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fd. createDianLing SCOUTED (电铃 electric bell — the NAME-UNIQUENESS loop + the judge_name dependency) — a dedicated round next (no code; tree clean at 8fQ)
- **SCOUTED ONLY** (this round — no code change; both trees clean at
  opie-vendor 2cb57432e / np1501 6ac7efb). The 8fR-start queue.
- **createDianLing (@0x552404, 2160 B)**: the fact_two_obj template (the
  200-scan, stride 312, flag @+8 == 0, i < 198 — the slti @0x552474),
  **type 62** ([4]=62 @0x552498), name 电铃 @0x5D1630.
- **THE NAME-UNIQUENESS LOOP (the key finding — NOT the one-name
  template)**: the claim path builds
  `name = tr("电铃") + QString::number(s1, 10)` (s1 starts at 1 — the
  `li s1,1` @0x55252c), calls **judge_name(name)** (@0x55259c). If
  judge_name returns non-zero (the name is TAKEN), `s1++` (the
  `addiu s1,s1,1` delay slot @0x552690) and the loop REBUILDS from the
  tr() @0x552538; it repeats until judge_name ACCEPTS (returns 0 — the
  `beqz s0` @0x552684 jumps to the accept path @0x5526ac). The first
  accepted s1 gives the name "电铃<s1>", stored into the entry via
  QString::operator= @0x552724. The loop-back is the
  `beqz s0 / b 552538 / addiu s1,s1,1` triple @0x552684-552690.
- **THE DEPENDENCY — judge_name DECODED (@0x5900d0, 588 B)**: a vendor
  function NOT in the skeleton (grep: zero hits). It is the
  name-availability check the loop polls: it scans SIX object arrays via
  QString::operator== (_ZeqRK7QStringS1_) comparing the entry name with
  the given name — **fact_two_obj** (200 × 312), **fact_ddszkg** (50 ×
  104), **fact_dcjdq** (50 × 136), **fact_hdbzq** (50 × 224),
  **fact_3_15vbiao** (200 × 144), **fact_06_3abiao** (200 × 144). Returns
  **1 if the name is FOUND (taken)** — the `li v0,1` @0x5902f8 — or **0
  if NOT found (available)** — the `move v0,zero` @0x5902f4. So
  createDianLing's loop (`beqz s0 → accept`) accepts when judge_name
  returns 0. FOUR of the six arrays (fact_ddszkg, fact_hdbzq,
  fact_3_15vbiao, fact_06_3abiao) are NOT yet declared in the skeleton —
  judge_name needs them declared (or the check stubbed) before it can be
  transcribed.
- **THE FAIL MESSAGE**: "实验室中的电铃已经用完了。" @0x5D1614 (the 用完了
  variant — no 使; the 8fP string-faithfulness rule applies).
- **THE ATTRIBUTE CONSTANTS (so far — the block is ~70 stores, NOT fully
  traced)**: [40] = -14, [104] = 15, [224] = 22, [228] = 21; the register
  constants 21/15/-14/22/-19/-9/8 load around @0x5524a0-5524cc. The
  alternating block [168..220] uses them.
- **PENDING (the 8fR-start dedicated round)**: (1) resolve judge_name
  (decode @0x5900d0 or stub); (2) trace the rest — the full attribute
  block, the name storage @0x552724, the tail (the floats [232]/[236],
  [256]/[260] swc1 @0x552818-55284c; the QImage/+580 status; the fail
  path return).
- **the gate**: (no code change — notes only).

### 38fe. VLECanvasView 8fR — judge_name IMPLEMENTED (the createDianLing prerequisite — the six-array name-availability scan + the entry[0]-flag gate) (opie-vendor 22612ca49)
- **8fR (opie-vendor 22612ca49)**: vlecanvasview.cpp only. Gate green.
  The symbol _Z10judge_nameRK7QString matches the vendor EXACTLY.
- **judge_name (@0x5900d0, 588 B vendor)** — a free function (not a
  VLECanvasView member). THE MACHINE: it scans SIX object arrays; for
  each it GATES on the FIRST entry's scan-flag, then compares `name`
  against every entry's @+0 name via QString::operator==
  (_ZeqRK7QStringS1_). Returns 1 if any entry matches (the name is
  taken — the `li v0,1` @0x5902f8), 0 if not (the `move v0,zero` @
  0x5902f4).
- **THE GATE QUIRK (the s0-stuck)**: the scan's s0 pointer (the flag
  cursor) is advanced ONLY on the flag==0 path — which EXITS the array.
  So on the flag!=0 path s0 stays put at entry[0]'s flag, and the gate
  re-checks entry[0]'s flag every iteration. Since entry[0]'s flag is
  constant during a scan, this ≡ checking entry[0]'s flag ONCE per array
  (the skeleton's table-driven form does exactly that — behaviourally
  identical). entry[0]'s flag is set iff the array holds any object (the
  create* family fills slots contiguously from 0), so the gate is
  "does this array have any object at all".
- **THE SIX ARRAYS (count, stride, flag-offset)** — verified from the six
  unrolled loops: fact_two_obj (200, 312, +8), fact_ddszkg (50, 104,
  +12), fact_dcjdq (50, 136, +12), fact_hdbzq (50, 224, +12),
  fact_3_15vbiao (200, 144, +32), fact_06_3abiao (200, 144, +32). The
  name is at @+0 for all six.
- **THE FOUR NEW ARRAYS declared**: fact_ddszkg[1300] (5200 B = 50 × 104),
  fact_hdbzq[2800] (11200 B = 50 × 224), fact_3_15vbiao[7200] (28800 B =
  200 × 144), fact_06_3abiao[7200] (28800 B = 200 × 144). fact_two_obj +
  fact_dcjdq already existed. Sizes verified against the vendor .bss.
- **createDianLing STILL A STUB** — the next round (8fS): the
  name-uniqueness loop (§38fd) + the ~70-store attribute block + the
  tail. judge_name was the blocker; it is now unblocked.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38ff. createDianLing FULLY DECODED (8fS-start) — but BLOCKED by dingyib (@0x5927ec, **91592 B**) — the name-uniqueness loop + the attribute block + the tail are all mapped; the implementation waits on the 91 KB dingyib
- **SCOUTED (no code — the tree is clean at 8fR)**: createDianLing
  (@0x552404, 2160 B) is FULLY DECODED. The structure:
  1. **the scan**: fact_two_obj 200 entries, flag @+8, i < 198.
  2. **the attribute block** (~28 stores): [4]=62 (the type); [20]/[24] =
     raw584/588; [40]=-14, [48]=-9; [44]=-19, [52]=0; [104]=15, [108]=-19,
     [112]=8, [116]=0; [224]=22, [228]=21; the [168..220] block
     21,22,21,22,22,21,22,21,21,22,21,22,22,21.
  3. **the name-uniqueness loop** (§38fd): s1 from 1, name =
     tr("电铃" @0x5D1630) + QString::number(s1,10), judge_name(name); on a
     "taken" result s1++ and rebuild; on "available" (0) the accept path.
  4. **the accept path**: rebuild the final name and store it into the
     entry via QString::operator= (@+0).
  5. **the tail**: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1;
     [256]/[260] = 0.0f/1.75f (the 'de'-11696 pair); [232]/[236] =
     0.0f/2.8125f (the 'de'-3520 pair); [16]=0; just_obj_no=i;
     make_fact_two_obj_pici(); **dingyib(i, [creat_key])**; creat_key=0;
     return 1. **NO QImage, NO +580** (unlike the JiuLiu family).
  6. **the fail path**: NK2MessageBox::warning(this, "",
     tr("实验室中的电铃已经用完了。" @0x5D1614), ...).
- **THE BLOCKER — dingyib (@0x5927ec, 91592 B)**: createDianLing calls
  **dingyib(int, int)** (`_Z8dingyiblii`) — a GLOBAL function that is
  **91,592 bytes** (a monster — likely the main "定议"/object-finalize
  logic). It is NOT in the skeleton. Decoding + implementing a 91 KB
  function is not feasible in one round. **createDianLing is DEFERRED
  until dingyib is addressed** (decode it, or stub it — a decision for
  the user / a future round).
- **make_fact_two_obj_pici** (@0x590af4, 360 B) IS in the skeleton
  (void(void), line ~58) — not a blocker.
- **judge_name** (8fR) IS implemented — not a blocker.
- **THE FLOATS (verified by read)**: 'de'-11696 = 0.0, 'de'-11692 = 1.75;
  'de'-3520 = 0.0, 'de'-3516 = 2.8125. The name 电铃 @0x5D1630 (bytes
  b5 e7 c1 e5); the fail message @0x5D1614.
- **the gate**: (no code change — notes only).

### 38fg. createDianLing IMPLEMENTED (8fS — the electric bell 电铃 — the name-uniqueness loop + the dingyibl STUB) (opie-vendor 6eb6128ff)
- **8fS (opie-vendor 6eb6128ff)**: vlecanvasview.cpp only. Gate green.
  Both symbols present: _Z8dingyiblii (dingyibl) + _ZN13VLECanvasView14
  createDianLingEv.
- **createDianLing (@0x552404, 2160 B)**: the fact_two_obj claim (flag
  @+8, i < 198), type 62, the attribute block ([40]=-14, [48]=-9,
  [44]=-19, [52]=0, [104]=15, [108]=-19, [112]=8, [116]=0, [224]=22,
  [228]=21, the 21/22 block [168..220]), name 电铃 @0x5D1630.
- **THE NAME-UNIQUENESS LOOP**: name = tr("电铃") + QString::number(s1,10),
  judge_name(name) polls; s1++ until judge_name returns 0 (available).
  (The skeleton's arrays are empty so judge_name returns 0 on the first
  try — s1 stays 1.) The name is stored via QString::operator= @+0.
- **THE TAIL**: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1;
  [256]/[260]=0.0f/1.75f; [232]/[236]=0.0f/2.8125f; [16]=0;
  just_obj_no=i; make_fact_two_obj_pici(); dingyibl(i, creat_key)
  [STUBBED]; creat_key=0; return 1. NO QImage, NO +580 (unlike the
  JiuLiu family).
- **THE dingyibl STUB + THE NAME CORRECTION**: the vendor's
  dingyibl(int,int) @0x5927ec is **91592 B** (a monster — the
  object-finalize logic). It is NOT reproduced (a no-op stub); the call's
  return is IGNORED (the machine overwrites v0 with the return-1 right
  after), so the stub is behaviorally inert for the gate. **THE NAME IS
  dingyibl, NOT dingyib** — c++filt-verified: _Z8dingyiblii =
  dingyibl(int,int) (the "dingyib" in §38fd/§38ff was a misread of the
  mangled name). The mangled symbol _Z8dingyiblii matches the vendor
  EXACTLY.
- **Fail path**: caption "", text 电铃 message @0x5D1614, warning(...),
  return 0.
- **REMAINING (VLECanvasView)**: ~17 create* stubs, find/move + HLS (the
  FP cluster), deleteObject 9264, initPopupMenu 2824, do_creat_dianxian
  5936. Plus the dingyibl decode (91 KB) if faithful behavior is ever
  required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fh. createGanDianChiZhu IMPLEMENTED (8fT — the dry-battery pack 干电池组 — the DianLing template with the {23,9,24} palette) (opie-vendor 6dbf56ee3)
- **8fT (opie-vendor 6dbf56ee3)**: vlecanvasview.cpp only. Gate green.
  _ZN13VLECanvasView19createGanDianChiZhuEv present.
- **createGanDianChiZhu (@0x54b52c, 2160 B)**: the same fact_two_obj
  claim + name-uniqueness loop as createDianLing (8fS), with a
  DIFFERENT attribute palette. Type 23 (E_KEY_23); the attribute block
  ([40]=-24, [48]=-24, [44]=0, [52]=0, [104]=24, [108]=0, [112]=24,
  [116]=0, [208]=23, [224]=9, [228]=24, the 23/9/24 block [168..220]);
  name 干电池组 @0x5CDEB4.
- **THE NAME-UNIQUENESS LOOP** (same as 8fS): name = tr("干电池组") +
  number(s1), judge_name polls; s1++ until 0. NOTE: the vendor REBUILDS
  the name in the STORE phase (tr + number again, then
  QString::operator= @+0) — the loop's temps are destroyed; DianLing's
  disassembly shows the same two-phase build (5526ac). The skeleton's
  reuse of the loop's final `name` is equivalent.
- **THE TAIL — THE PER-COMPONENT FLOAT PAIRS**: [240]/[244] =
  0.0f/2.375f (the vendor loads from [de-3536]/[de-3532] @0x5CF230/234);
  [256]/[260] = 0.0f/2.25f (from [de-144]/[de-140] @0x5CFF70/74 —
  DianLing's +256/+260 pair was 0.0f/1.75f from 0x5CD250/254, and
  DianLing's +232/+236 pair was 0.0f/2.8125f from 0x5CF240/244).
  GDCZ writes [232]/[236] as INTEGER zeros (sw zero) instead, and has
  the EXTRA zero fields [264]=0, [268]=0 (DianLing has neither). jd
  tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1; [16]=0; just_obj_no=i;
  make_fact_two_obj_pici(); dingyibl(i, creat_key) [STUB]; creat_key=0;
  return 1. NO QImage, NO +580.
- **THE FAIL PATH + THE NULL-QUIRK**: caption "", text 实验室中的干电池组
  已经用完了。 @0x5D148C (已经用完了), warning(...), return 0. QUIRK:
  the vendor passes the global [gp-29988] (@0x6451BC — value 0, NO
  relocation) as the three QString params 4-6 of warning (a3 + sp+16 +
  sp+20) — i.e. NULL QString refs on an unreachable path. The skeleton's
  QString() temps are gate-inert (the fail path needs 198 full slots).
- **THE FLOAT-TABLE MAP** (the RE segment maps file = va-0x400000; the
  RW globals file = va-0x440000 — the two bases decode.py's word()/cstr()
  use): the per-component float pairs live around 0x5CF230-0x5CF244 and
  0x5CD250/0x5CFF70 — each create* variant has its OWN pair (or zeros).
- **THE createGanDianChi (SINGLE) NOTE**: the vendor's neighbouring
  createGanDianChi (@0x54bd9c, _ZN13VLECanvasView16createGanDianChiEv)
  is NOT a createObject dispatch target (the switch has no case calling
  it) — out of scope; the skeleton does not declare it.
- **HOUSEKEEPING**: judge_name's fwd decl HOISTED above the stub block
  (the 8fR fwd decl at the old site was below the create-family
  implementations) so the stubs-turned-real can call it.
- **REMAINING (VLECanvasView)**: ~15 create* stubs (createDianZhuShi
  2164, createDengPao 2632, createBianZhuQi 2300, createBianZhuXiang
  2140, createDianLiuJi 2492, createWeiAnBiao 2584, createXuDianChiZhu
  2172, createDianChi9V 2132, createShuZiOuMuBiao 2272, createXinHaoDeng
  2160, createShuiWeiJi 2328, createWenDuJi 2324, createDanDanKaiGuan,
  createShuZiFuTeBiao, createPuTongFuTeBiao), find/move + HLS (the FP
  cluster), deleteObject 9264, initPopupMenu 2824, do_creat_dianxian
  5936. Plus the dingyibl decode (91 KB) if ever required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fi. createXuDianChiZhu IMPLEMENTED (8fU — the storage-battery pack 蓄电池组 — the {25,24} strictly-alternating palette) (opie-vendor b7baa052b)
- **8fU (opie-vendor b7baa052b)**: vlecanvasview.cpp only. Gate green.
  _ZN13VLECanvasView18createXuDianChiZhuEv present.
- **createXuDianChiZhu (@0x54a474, 2172 B)**: the 8fS/8fT template.
  Type 24 (E_KEY_24); the attribute block ([40]=-17, [44]=-13,
  [48]=-17, [52]=0, [104]=15, [108]=-21, [112]=17, [116]=0, [224]=25,
  [228]=24, the {25,24} STRICTLY-ALTERNATING block [168..220] — no
  DianLing-style mid-block swap); name 蓄电池组 @0x5CDEC0; the
  name-uniqueness loop + the store-phase rebuild as §38fh.
- **THE TAIL**: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1;
  [240]/[244] = 0.0f/2.375f — THE SAME floats as GDCZ (the shared
  sources [de-3536]/[de-3532] @0x5CF230/234); [256]/[260] = 0.0f/2.125f
  (from [de-7736]/[de-7732] @0x5CE1C8/CC); [232]/[236] = INTEGER zeros;
  the EXTRA zero fields [264]=0, [268]=0 (the GDCZ shape); [16]=0;
  just_obj_no=i; make_fact_two_obj_pici(); dingyibl(i, creat_key)
  [STUB]; creat_key=0; return 1. NO QImage, NO +580.
- **THE FAIL PATH**: caption "", text 实验室中的蓄电池组已经用完了。
  @0x5D144C, warning(...) with the same NULL-global [gp-29988] quirk
  (params 4-6; unreachable, gate-inert), return 0.
- **THE PALETTE MAP SO FAR** (each create* variant has its own palette
  + its own +256/+260 float pair; the +240/+244 pair is shared by the
  battery family):
  - DianLing (8fS): {21,22} block with the mid-block swap; attrs
    -14/-19/-9/0, 15/-19/8/0; +256/+260 = 0.0f/1.75f @0x5CD250/254;
    +232/+236 = 0.0f/2.8125f @0x5CF240/244; NO [240]/[244], NO
    [264]/[268].
  - GDCZ (8fT): {23,9,24} block; attrs -24/0/-24/0, 24/0/24/0;
    +240/+244 = 0.0f/2.375f @0x5CF230/234; +256/+260 = 0.0f/2.25f
    @0x5CFF70/74; [232]/[236] = int zeros; [264]/[268] = 0.
  - XDCZ (8fU): {25,24} strict block; attrs -17/-13/-17/0, 15/-21/17/0;
    +240/+244 = 0.0f/2.375f (SHARED with GDCZ); +256/+260 = 0.0f/2.125f
    @0x5CE1C8/CC; [232]/[236] = int zeros; [264]/[268] = 0.
- **REMAINING (VLECanvasView)**: ~14 create* stubs (createDianZhuShi
  2164, createDengPao 2632, createBianZhuQi 2300, createBianZhuXiang
  2140, createDianLiuJi 2492, createWeiAnBiao 2584, createDianChi9V
  2132, createShuZiOuMuBiao 2272, createXinHaoDeng 2160, createShuiWeiJi
  2328, createWenDuJi 2324, createDanDanKaiGuan, createShuZiFuTeBiao,
  createPuTongFuTeBiao), find/move + HLS (the FP cluster), deleteObject
  9264, initPopupMenu 2824, do_creat_dianxian 5936. Plus the dingyibl
  decode (91 KB) if ever required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fj. createDianChi9V IMPLEMENTED (8fV — the 9-volt battery 九伏电池 — the {10,20} swap palette + the SHORTEST tail of the family) (opie-vendor 888b8c893)
- **8fV (opie-vendor 888b8c893)**: vlecanvasview.cpp only. Gate green.
  _ZN13VLECanvasView15createDianChi9VEv present.
- **createDianChi9V (@0x549c20, 2132 B)**: the battery-family template.
  Type 25 (E_KEY_25); the attribute block ([40]=-4, [44]=-17, [48]=-4,
  [52]=0, [104]=4, [108]=-17, [112]=4, [116]=0, [224]=20, [228]=10, the
  {10,20} block [168..220] with the DianLing-style MID-BLOCK SWAP:
  10,20,10,20,20,10,20,10,10,20,10,20,20,10); name 九伏电池 @0x5D1440;
  the name-uniqueness loop + the store-phase rebuild as §38fh.
- **THE TAIL — THE SHORTEST OF THE FAMILY**: jd tail [28]/[32]/[36] +
  jie_dot_no=jd+3; [8]=1; [240]/[244] = 0.0f/2.53125f (the vendor loads
  from [de+4000]/[de+4004] @0x5D0FA0/A4 — a DIFFERENT region from the
  packs' shared 0x5CF230/234); [16]=0; just_obj_no=i;
  make_fact_two_obj_pici(); dingyibl(i, creat_key) [STUB]; creat_key=0;
  return 1. **NO [232]/[236], NO [256]/[260], NO [264]/[268]** (the
  GDCZ/XDCZ extras), NO QImage, NO +580. The tail LENGTH varies per
  component — transcribe each literally, never assume the family shape.
- **THE FAIL PATH**: caption "", text 实验室中的九伏电池已经用完了。
  @0x5D1420, warning(...) with the same NULL-global [gp-29988] quirk
  (params 4-6; unreachable, gate-inert), return 0.
- **THE PALETTE MAP (4 of ~16)**:
  - DianLing (8fS): {21,22} mid-swap; -14/-19/-9/0, 15/-19/8/0;
    +256/+260 = 0.0f/1.75f; +232/+236 = 0.0f/2.8125f; no +240/244,
    no +264/268.
  - GDCZ (8fT): {23,9,24}; -24/0/-24/0, 24/0/24/0; +240/+244 =
    0.0f/2.375f; +256/+260 = 0.0f/2.25f; +232/236 = int 0; +264/268 = 0.
  - XDCZ (8fU): {25,24} strict; -17/-13/-17/0, 15/-21/17/0;
    +240/+244 = 0.0f/2.375f (shared w/ GDCZ); +256/+260 = 0.0f/2.125f;
    +232/236 = int 0; +264/268 = 0.
  - DianChi9V (8fV): {10,20} mid-swap; -4/-17/-4/0, 4/-17/4/0;
    +240/+244 = 0.0f/2.53125f; NOTHING else (no 232-268 fields).
- **REMAINING (VLECanvasView)**: ~13 create* stubs (createDianZhuShi
  2164, createDengPao 2632, createBianZhuQi 2300, createBianZhuXiang
  2140, createDianLiuJi 2492, createWeiAnBiao 2584, createShuZiOuMuBiao
  2272, createXinHaoDeng 2160, createShuiWeiJi 2328, createWenDuJi
  2324, createDanDanKaiGuan, createShuZiFuTeBiao, createPuTongFuTeBiao),
  find/move + HLS (the FP cluster), deleteObject 9264, initPopupMenu
  2824, do_creat_dianxian 5936. Plus the dingyibl decode (91 KB) if
  ever required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fk. createXinHaoDeng IMPLEMENTED (8fW — the signal lamp 信号灯) + THE TYPE-CONFUSED DOUBLE TABLE FINDING (opie-vendor b4f36defb)
- **8fW (opie-vendor b4f36defb)**: vlecanvasview.cpp only. Gate green.
  _ZN13VLECanvasView16createXinHaoDengEv present.
- **createXinHaoDeng (@0x552c74, 2160 B)**: the family template. Type
  61 (E_KEY_61); the attribute block ([40]=-20, [44]=0, [48]=-12,
  [52]=0, [104]=20, [108]=0, [112]=10, [116]=0, [224]=9, [228]=20, the
  {20,9} mid-block-swap block [168..220] — the DianLing SHAPE:
  20,9,20,9,9,20,9,20,20,9,20,9,9,20); name 信号灯 @0x5D1658. Tail:
  jd tail + jie_dot_no=jd+3; [8]=1; [16]=0; just_obj_no=i; pici;
  dingyibl [STUB]; creat_key=0; return 1. NO +240/+244. Fail path:
  实验室中的信号灯已经用完了。 @0x5D1638, the NULL-global quirk, return 0.
- **THE FINDING — THE FLOAT SOURCES ARE DOUBLE TABLE WORDS**: the
  per-component "float pairs" are NOT floats — they are the two 32-bit
  WORDS of DOUBLE constants in the vendor's .rodata constant pool
  (the pool at 0x5CD1F0+ starts π, 3π/2, 1e-6, 0.1, … — a compiler-
  generated double-constant pool), and the machine lwc1's the words and
  swc1's them into the entry. The complete map (verified by reading the
  doubles):
  - XinHaoDeng +256/+260 = the words of double **0.1** @0x5CD208 →
    0x9999999a (-1.588187e-23f) / 0x3fb99999 (1.4499999f — NOT 1.45f!
    the FIRST DIRTY pair — needs a union bit-cast, not a literal).
  - XinHaoDeng +232/+236 = +264/+268 = the words of double **1.0**
    @0x5CD3B0 → 0.0f / 1.875f (bit-clean).
  - DianLing +256/+260 = the words of double **0.5** @0x5CD250 →
    0.0f / 1.75f; DianLing +232/+236 = the words of double **20.0**
    @0x5CF240 → 0.0f / 2.8125f. (8fS's literals were BIT-EXACT as
    stored — the finding changes the WHY, not the WHAT.)
  - GDCZ/XDCZ +240/+244 = the words of double **6.0** @0x5CF230 →
    0.0f / 2.375f (shared). GDCZ +256/+260 = double **4.0** @0x5CFF70
    → 0.0f / 2.25f. XDCZ +256/+260 = double **3.0** @0x5CE1C8 →
    0.0f / 2.125f. DianChi9V +240/+244 = double **9.0** @0x5D0FA0 →
    0.0f / 2.53125f (the 9-volt battery — the constant matches the
    component!).
  - THE PATTERN: for the small whole-number doubles (0.5..20.0) the low
    word is 0x0 (= 0.0f) and the high word is an exact binary fraction
    (deceptively clean); only 0.1 (non-terminating mantissa) yields the
    dirty words. RECONSTRUCTION RULE: transcribe the STORED WORDS
    bit-exactly (union cast when not a clean literal); the double is
    the vendor's source-level truth but the words are the behaviour.
- **THE PALETTE MAP (5 of ~16)**: DianLing {21,22} mid-swap; GDCZ
  {23,9,24}; XDCZ {25,24} strict; DianChi9V {10,20} mid-swap;
  XinHaoDeng {20,9} mid-swap. The tail field SET varies per component
  (232-268 present/absent, int-zero vs float) — transcribe each
  literally, never assume the family shape (§38fj).
- **REMAINING (VLECanvasView)**: ~12 create* stubs (createDianZhuShi
  2164, createDengPao 2632, createBianZhuQi 2300, createBianZhuXiang
  2140, createDianLiuJi 2492, createWeiAnBiao 2584, createShuZiOuMuBiao
  2272, createShuiWeiJi 2328, createWenDuJi 2324, createDanDanKaiGuan,
  createShuZiFuTeBiao, createPuTongFuTeBiao), find/move + HLS (the FP
  cluster), deleteObject 9264, initPopupMenu 2824, do_creat_dianxian
  5936. Plus the dingyibl decode (91 KB) if ever required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fl. createDianZhuShi IMPLEMENTED (8fX — the resistance wire 电阻丝 — type 13 NOT key 1 + the NEW +272/+276 fields) (opie-vendor ec8cb42bb)
- **8fX (opie-vendor ec8cb42bb)**: vlecanvasview.cpp only. Gate green.
  _ZN13VLECanvasView16createDianZhuShiEv present.
- **createDianZhuShi (@0x5479f4, 2164 B)**: the family template. TYPE
  13 — **NOT the dispatcher's key 1** (the type ≠ key mapping is NOT
  universal: DianLing 62/key 62, GDCZ 23/23, XDCZ 24/24, 9V 25/25,
  XHD 61/61 all matched; DianZhuShi 13/1 does NOT). The attribute block
  ([40]=-14, [48]=-14, [44]=1, [52]=1, [104]=13, [108]=1, [112]=13,
  [116]=1 — **THE ONES that use 1 where every other component used
  0**; [224]=5, [228]=17, the {17,5} mid-block-swap block [168..220] —
  the DianLing SHAPE: 17,5,17,5,5,17,5,17,17,5,17,5,5,17); name 电阻丝
  @0x5CEB28.
- **THE TAIL**: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1;
  [16]=0; just_obj_no=i; pici; dingyibl [STUB]; creat_key=0; return 1.
  NO +240/+244. THE FLOAT FIELDS (§38fk): **+256/+260 = +272/+276
  (THE NEW FIELDS — no other component writes them)** = the words of
  double 1e-6 @0x5CD200 (0xa0b5ed8d = -3.081979e-19f, 0x3eb0c6f7 =
  0.34526798f — DIRTY, union bit-casts); +232/+236 = +264/+268 = the
  words of double 1.0 @0x5CD3B0 (0.0f / 1.875f — clean). SIX float
  fields total (the most of any component so far).
- **THE FAIL PATH**: caption "", text 实验室中的电阻丝已经用完了。
  @0x5D1398, warning(...) with the same NULL-global [gp-29988] quirk,
  return 0.
- **THE DOUBLE-WORD TABLE (updated, §38fk)**: 0.1 @0x5CD208 (XHD
  256/260), 1e-6 @0x5CD200 (DZS 256/260=272/276), 1.0 @0x5CD3B0 (XHD +
  DZS 232/236=264/268), 0.5 @0x5CD250 (DL 256/260), 20.0 @0x5CF240 (DL
  232/236), 6.0 @0x5CF230 (GDCZ/XDCZ 240/244), 4.0 @0x5CFF70 (GDCZ
  256/260), 3.0 @0x5CE1C8 (XDCZ 256/260), 9.0 @0x5D0FA0 (9V 240/244).
- **THE PALETTE MAP (6 of ~16)**: DianLing {21,22} mid-swap; GDCZ
  {23,9,24}; XDCZ {25,24} strict; DianChi9V {10,20} mid-swap;
  XinHaoDeng {20,9} mid-swap; DianZhuShi {17,5} mid-swap.
- **REMAINING (VLECanvasView)**: ~11 create* stubs (createDengPao
  2632, createBianZhuQi 2300, createBianZhuXiang 2140, createDianLiuJi
  2492, createWeiAnBiao 2584, createShuZiOuMuBiao 2272, createShuiWeiJi
  2328, createWenDuJi 2324, createDanDanKaiGuan, createShuZiFuTeBiao,
  createPuTongFuTeBiao), find/move + HLS (the FP cluster), deleteObject
  9264, initPopupMenu 2824, do_creat_dianxian 5936. Plus the dingyibl
  decode (91 KB) if ever required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fm. createBianZhuXiang IMPLEMENTED (8fY — the resistance box 变阻箱 — the shuffled DianLing-ish attrs + the single float pair) (opie-vendor 85c1cb983)
- **8fY (opie-vendor 85c1cb983)**: vlecanvasview.cpp only. Gate green.
  _ZN13VLECanvasView18createBianZhuXiangEv present.
- **createBianZhuXiang (@0x55097c, 2140 B)**: the family template.
  Type 14 (E_KEY_14); the attribute block ([40]=-19, [44]=-7, [48]=0,
  [52]=-15, [104]=-19, [108]=8, [112]=0, [116]=15 — the DianLing-ish
  -19/8/15 values **SHUFFLED among the slots** (DianLing: 40=-14,
  44=-19, 48=-9, 52=0, 104=15, 108=-19, 112=8, 116=0; BZX reuses the
  -19/8/15 trio at different slots — the attrs are per-component
  constants, never derived); [224]=16, [228]=21, the {21,16}
  mid-block-swap block [168..220] — the DianLing SHAPE:
  21,16,21,16,16,21,16,21,21,16,21,16,16,21; name 变阻箱 @0x5CEB30.
- **THE TAIL**: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1;
  [232]/[236] = 0.0f/2.890625f — the words of double **25.0**
  @0x5D0FC8 (§38fk; bit-clean literals); [16]=0; just_obj_no=i; pici;
  dingyibl [STUB]; creat_key=0; return 1. **THE ONLY float pair of the
  whole function (swc1 ×2)** — NO +240/+244, NO +256/+260, NO
  +264/+268, NO +272/+276, NO QImage, NO +580.
- **THE FAIL PATH**: caption "", text 实验室中的变阻箱已经用完了。
  @0x5D15A4, warning(...) with the same NULL-global [gp-29988] quirk,
  return 0.
- **THE DOUBLE-WORD TABLE (updated — 11 doubles)**: 0.1 @0x5CD208,
  1e-6 @0x5CD200, 1.0 @0x5CD3B0, 0.5 @0x5CD250, 20.0 @0x5CF240, 6.0
  @0x5CF230, 4.0 @0x5CFF70, 3.0 @0x5CE1C8, 9.0 @0x5D0FA0, 25.0
  @0x5D0FC8 (+ the pool's π/3π/2 @0x5CD1F0/F8).
- **THE PALETTE MAP (7 of ~16)**: DianLing {21,22}; GDCZ {23,9,24};
  XDCZ {25,24}; DianChi9V {10,20}; XinHaoDeng {20,9}; DianZhuShi
  {17,5}; BianZhuXiang {21,16} — all mid-swap except XDCZ (strict)
  and GDCZ (the {23,9,24} trio).
- **REMAINING (VLECanvasView)**: ~10 create* stubs (createDengPao
  2632, createBianZhuQi 2300, createDianLiuJi 2492, createWeiAnBiao
  2584, createShuZiOuMuBiao 2272, createShuiWeiJi 2328, createWenDuJi
  2324, createDanDanKaiGuan, createShuZiFuTeBiao, createPuTongFuTeBiao),
  find/move + HLS (the FP cluster), deleteObject 9264, initPopupMenu
  2824, do_creat_dianxian 5936. Plus the dingyibl decode (91 KB) if
  ever required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fn. createShuZiOuMuBiao IMPLEMENTED (8fZ — the digital ohmmeter 数字欧姆表 — the tiny block, NO pici, the QImage leg + the source-slot mystery) (opie-vendor d5231f771)
- **8fZ (opie-vendor d5231f771)**: vlecanvasview.cpp only. Gate green.
  _ZN13VLECanvasView19createShuZiOuMuBiaoEv present.
- **createShuZiOuMuBiao (@0x54c5ec, 2272 B)**: the family template with
  **THREE DEVIATIONS**:
  1. **THE TINY ATTRIBUTE BLOCK** — only [168]=18/[172]=17 (NO
     +224/+228, NO full [168..220] block; the rest: [40]=-8, [44]=15,
     [48]=-8, [52]=15, [104]=9, [108]=15, [112]=9, [116]=15; type 53 =
     E_KEY_53; name 数字欧姆表 @0x5CE12C).
  2. **NO make_fact_two_obj_pici()** — every other family member calls
     it (DianLing/GDCZ/XDCZ/9V/XHD/DZS/BZX); SZOMB does NOT. The pici
     call is per-component, not family-universal.
  3. **THE QImage LEG** (the WYB/XQCT 8fP/8fQ shape): bmp_fact_two_obj[i]
     = new QImage — the machine additionally assigns a COPY of the
     [gp-27388] source (new(4) + QImage() + operator=(SRC.copy()) +
     ~QImage @0x54c9fc-54ca70, 120-B frame). The skeleton's
     (int)new QImage is the established deferred pattern.
- **THE TAIL**: jd tail [28]/[32]/[36] + jie_dot_no=jd+3; [8]=1;
  [232]/[236] = 0.0f/2.5625f — the words of double **10.0** @0x5CDDC8
  (§38fk; bit-clean); [240]/[244] = 0.0f/1.875f — the words of double
  1.0 @0x5CD3B0; [16]=0; just_obj_no=i; dingyibl [STUB]; creat_key=0;
  return 1. NO +580, NO +256..+276. Fail path: 实验室中的数字欧姆表
  已经用完了。 @0x5D14D4, the NULL-global quirk, return 0.
- **THE SOURCE-SLOT MYSTERY (the .got forensics)**: the copy sources are
  .got-region slots (.got = 0x6446F0..0x6479FC, size 0x330C; the
  relocations live in .data.rel.ro — vtables — NONE in the .got):
  - SZOMB's source slot [gp-27388] @0x645C1C holds the static value
    **0x455E48 = &NK2Widget::repaintTitleBar** (an internal FUNC — NOT a
    valid QImage this; copy() on it would read d = 0x3c1c001f = the
    first instruction word → garbage). Neighbouring slots hold
    consecutive dynsym function addresses (0x645C20 = __libc_csu_init,
    0x645C24 = VLEProgramWnd::procTitleButtonClicked) — the region is a
    link-time function-pointer table.
  - WYB's source slot [gp-32032] @0x6449B0 = **0x7653F0** (.bss — a
    plausible static QImage object, null until the resource load;
    copy() on a null QImage is harmless).
  - **CORRECTION to §38fb**: bmp_wanyongbiao is the .bss object
    @0x7653F0 (the slot value the machine uses), NOT @0x64852C (the
    earlier resolution was a misread).
  - THEORY: a runtime resource loader re-points the slots (the 8fP
    "runtime loading" deferral); the static file values are link-time
    placeholders. UNRESOLVED — the resource round must find the writer
    (scan the .ctors + the init functions for stores to 0x645C1C /
    0x6449B0). GATE-INERT either way (create* never runs behind the
    gate).
- **THE DOUBLE-WORD TABLE (updated — 12 doubles)**: π @0x5CD1F0, 3π/2
  @0x5CD1F8, 1e-6 @0x5CD200, 0.1 @0x5CD208, 0.5 @0x5CD250, 20.0
  @0x5CF240, 6.0 @0x5CF230, 4.0 @0x5CFF70, 3.0 @0x5CE1C8, 9.0
  @0x5D0FA0, 25.0 @0x5D0FC8, 10.0 @0x5CDDC8, 1.0 @0x5CD3B0.
- **THE PALETTE MAP (8 of ~16)**: + DianZhuShi {17,5}, BianZhuXiang
  {21,16}, ShuZiOuMuBiao (the 2-int "block" 18/17 — no palette proper).
- **REMAINING (VLECanvasView)**: ~9 create* stubs (createDengPao 2632,
  createBianZhuQi 2300, createDianLiuJi 2492, createWeiAnBiao 2584,
  createShuiWeiJi 2328, createWenDuJi 2324, createDanDanKaiGuan,
  createShuZiFuTeBiao, createPuTongFuTeBiao), find/move + HLS (the FP
  cluster), deleteObject 9264, initPopupMenu 2824, do_creat_dianxian
  5936. Plus the dingyibl decode (91 KB) + the resource-round slot
  writers, if ever required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fo. THE §38fn RETRACTION (the slot-address arithmetic slip) + the verified slot table + createBianZhuQi IMPLEMENTED (8fa — the slide rheostat 滑动变阻器/可变电阻 — the fact_hdbzq array + the dianxian triple-claim) (opie-vendor b746e92ef)
- **THE RETRACTION — §38fn's "SOURCE-SLOT MYSTERY" AND "§38fb CORRECTION"
  ARE WRONG**: they came from MY mental hex-conversion errors on the gp
  offsets (-27388 ≠ 0x6AC4 but 0x6AF4; -31480 ≠ 0x7B38 but 0x7AF8;
  -32032 ≠ 0x7D30 but 0x7D20; -23524 ≠ 0x5BEC but 0x5BE4; etc.). With
  the CORRECT slot addresses (script-computed), there is NO anomaly:
  every .got slot holds the correct static address of its named global
  (the binary is -rdynamic-linked, so all globals have dynsym entries
  and their .got slots are link-time-resolved; NO relocations needed).
  LESSON: never convert a decimal gp offset to hex mentally — script it.
- **THE VERIFIED SLOT TABLE** (offset → slot → value → symbol):
  - -21532 → 0x6472C4 → 0x77C628 → dianxian (the skeleton's decl matches!)
  - -23524 → 0x646AFC → 0x6485C0 → bmp_fact_two_obj (§38ev was right)
  - -26912 → 0x645DC0 → 0x7656F4 → just_obj_no
  - -27388 → 0x645BE4 → 0x648528 → **bmp_oumubiao** (SZOMB's copy source —
    the ohmmeter bitmap, a 4-B-reported OBJECT; null until the resource
    load; copy() on it is harmless)
  - -28396 → 0x6457F4 → 0x7656E8 → creat_key
  - -29872 → 0x645230 → 0x7677C8 → fact_two_obj
  - -29988 → 0x6451BC → 0x0 → (the warning quirk slot — NULL, no reloc;
    the vendor passes it as the three QString params — stands)
  - -31480 → 0x644BE8 → 0x779A68 → **fact_hdbzq** (BZQ's array, 11200 B)
  - -31772 → 0x644AC4 → 0x7656F0 → jie_dot_no
  - -32032 → 0x6449C0 → 0x64852C → **bmp_wanyongbiao** (§38fb was RIGHT;
    the 8fZ/§38fn "correction" RETRACTED)
- **createBianZhuQi IMPLEMENTED (8fa, opie-vendor b746e92ef)**: vlecanvasview.cpp
  only. Gate green. _ZN13VLECanvasView15createBianZhuQiEv present.
- **createBianZhuQi (@0x548268, 2300 B)**: NOT the fact_two_obj family —
  the **fact_hdbzq** array (50 × 224 B entries, flag @+12, i < 49; the
  vendor's named global @0x779A68, 11200 B; deleteObject/saveDataList
  read the same layout: 224*just_obj_no indexing, +96/+124/+128/+156,
  the +12 flag clear). The claim: +4/+8 = raw584/588 (NO type field —
  the different object model); name = the name-uniqueness loop (可变电阻
  @0x5D13DC).
- **THE ENTRY FIELDS**: twelve jd refs (+80=jd+3, +84=jd+6, +88=jd+9,
  +92=jd+12, +96=jd+1, +108=jd+2, +112=jd+4, +124=jd+5, +128=jd+7,
  +140=jd+8, +144=jd+10, +156=jd+11); floats +24/+28 = 0.0f/3.140625f
  (the words of double **50.0** @0x5D0F98 — §38fk; the count itself!)
  and +40/+44 = 0.0f/1.75f (the double-0.5 words — DianLing's pair).
- **THE TAIL**: jie_dot_no = jd+12 (the machine's delay-slot store),
  the **DIANXIAN SCAN** (first free wire — flag @+820 == 0, limit 500;
  EXHAUSTED → k=500 → the writes run past dianxian[502] — the vendor
  bug, reproduced literally), then THREE wire slots claimed:
  w0=dianxian[k]: +824=jd+13, +8=jd+2, +820=2, +12=jd+10;
  w1=dianxian[k+1]: +824=jd+14, +8=jd+4, +820=2, +12=jd+10;
  w2=dianxian[k+2]: +824=jd+15, +8=jd+8, +820=2, +12=jd+10 (the +8/+12
  values READ BACK from the entry's own fields); the entry flag +12=1;
  jie_dot_no = jd+15 (final); just_obj_no=i; NO pici, NO QImage, NO
  +580; dingyibl [STUB]; creat_key=0; return 1.
- **THE FAIL PATH**: caption "", text 实验室中的滑动变阻器已经用完了。
  @0x5D13B8 — the WORDING SPLIT: the display name is 可变电阻 but the
  message says 滑动变阻器 (the array's name) — transcribed literally.
  The NULL-global quirk, return 0.
- **THE dianxian FIELD MAP (from the BZQ tail + deleteObject + 8fD)**:
  +8 = the wire's endpoint-1 ref; +12 = the endpoint-2 ref; +820 (e[205])
  = the wire flag (2 = claimed; 0 = free); +824 (e[206]) = the jie_dot
  counter (do_found_lian2's, §8fD). The stride = 848 B = 212 ints; the
  skeleton's dianxian[106016] = 424064 B = 500 × 848 + 64.
- **HOUSEKEEPING**: fact_hdbzq's decl MOVED from the judge_name block
  (8fR) up to the globals area (the create-family needs it above); the
  judge_name block's comment adjusted ("these three complete the set").
- **REMAINING (VLECanvasView)**: ~8 create* stubs (createDengPao 2632,
  createDianLiuJi 2492, createWeiAnBiao 2584, createShuiWeiJi 2328,
  createWenDuJi 2324, createDanDanKaiGuan, createShuZiFuTeBiao,
  createPuTongFuTeBiao) + the 2 blocked (TuPian/ZhuShi), find/move +
  HLS (the FP cluster), deleteObject 9264, initPopupMenu 2824,
  do_creat_dianxian 5936. Plus the dingyibl decode (91 KB) if required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fp. createWenDuJi IMPLEMENTED (8fb — the thermometer 温度计 — i<199, the tail-written type 85, NO dingyibl/pici, the bmp_wenduji leg) (opie-vendor e4dafdf6d)
- **8fb (opie-vendor e4dafdf6d)**: vlecanvasview.cpp only. Gate green.
  _ZN13VLECanvasView13createWenDuJiEv present.
- **createWenDuJi (@0x5511d8, 2324 B)**: the fact_two_obj template with
  **FOUR DEVIATIONS**:
  1. the claim limit is **i < 199** (slti 199 — NOT the family's 198!);
  2. the claim writes **NO type** — the type 85 (E_KEY_85) is written
     in THE TAIL (+4 @0x55154c);
  3. **NO dingyibl, NO make_fact_two_obj_pici** (neither is called —
     the call set is per-component);
  4. **THE QImage LEG** — bmp_wenduji's copy ([gp-25524] = slot
     0x64632C → 0x648598 = **bmp_wenduji**, the dynsym OBJECT — the
     8fa slot mechanism; deferred, 8fP/8fQ pattern) — and creat_key = 0
     happens BEFORE the leg (the order differs from the family).
- **THE TAIL**: [4]=85; jd tail [28]/[32]/[36] + jie_dot_no=jd+3;
  [8]=1 (the flag — a tail write); [16]=1 (NOT 0); the attribute block
  ([40]=26, [44]=-55, [48]=26, [52]=-55, [104]=26, [108]=57, [112]=26,
  [116]=57, [224]=69, [228]=26, the {26,69} block [168..220] — the
  DianLing SHAPE but with the UNIQUE e[52..55] = 26,26,69,26); name
  温度计 @0x5D15E4.
- **THE FLOATS (§38fk)**: +232/+236 = the words of double **1e-80**
  @0x5D0F68 (0x174d6123 = 6.636e-25f / 0x2f52f8ac = 1.919e-10f — DIRTY,
  union casts); +256/+260 = 0.0f/**-2.71875f** — the words of double
  **-15.0** @0x5D0FC0 (THE FIRST NEGATIVE pair; bit-clean); +264/+268 =
  0.0f/2.890625f — the words of double 25.0 @0x5D0FC8 (BZX's pair).
  NO +240/+244. The double-pool keeps expanding: 1e-80 @0x5D0F68,
  -15.0 @0x5D0FC0, 25.0 @0x5D0FC8, 50.0 @0x5D0F98, 9.0 @0x5D0FA0…
- **THE FAIL PATH**: caption "", text 实验室中的温度计已经用完了。
  @0x5D15C4, the NULL-global quirk, return 0.
- **THE bmp_ GLOBAL FAMILY (the dynsym OBJECTs @0x6484E0-0x648934)**:
  bmp_dianzusi @0x6484E0, bmp_wenduji @0x648598, bmp_xianquan0
  @0x64859C, bmp_wanyongbiao @0x64852C, bmp_djctn @0x6485B8,
  bmp_qiege1 @0x6485B0, bmp_diandeng @0x64854C, bmp_dianyabiao2
  @0x64851C, bmp_haoanbiao2 @0x648534, bmp_shdkg2 @0x648548, bmp_hk
  @0x6484DC, bmp_deng @0x648908 (44 B — the array?), pic @0x648934…
  — the resource round's target list (the 4-B "sizes" are the
  misreport pattern: they are QImage objects).
- **REMAINING (VLECanvasView)**: ~7 create* stubs (createDengPao 2632,
  createDianLiuJi 2492, createWeiAnBiao 2584, createShuiWeiJi 2328,
  createDanDanKaiGuan, createShuZiFuTeBiao, createPuTongFuTeBiao) +
  the 2 blocked (TuPian/ZhuShi), find/move + HLS (the FP cluster),
  deleteObject 9264, initPopupMenu 2824, do_creat_dianxian 5936.
  Plus the dingyibl decode (91 KB) if required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fq. createShuiWeiJi IMPLEMENTED (8fc — the water-level gauge 水位计 — the WenDuJi deviation set) (opie-vendor 7513cebc4)
- **8fc (opie-vendor 7513cebc4)**: vlecanvasview.cpp only. Gate green.
  _ZN13VLECanvasView15createShuiWeiJiEv present.
- **createShuiWeiJi (@0x551aec, 2328 B)**: the fact_two_obj template
  with the **WENDUJI (8fb) DEVIATION SET**: (1) i < **199** (slti 199);
  (2) the claim writes NO type — the type 84 (E_KEY_84) is written in
  THE TAIL (+4 @0x551e58); (3) NO dingyibl, NO pici; (4) THE QImage
  LEG — **bmp_shuiweiji**'s copy ([gp-27736] = slot 0x645A88 →
  0x648590 = bmp_shuiweiji, the dynsym OBJECT; deferred, 8fP/8fQ
  pattern) with creat_key = 0 BEFORE it.
- **THE TAIL**: [4]=84; jd tail [28]/[32]/[36] + jie_dot_no=jd+3;
  [8]=1 (the flag — a tail write); [16]=1 (NOT 0); the attribute block
  ([40]=-11, [44]=-34, [48]=-11, [52]=-34, [104]=11, [108]=-34,
  [112]=11, [116]=-34, [224]=36, [228]=26, the {26,36} block
  [168..220] — the WENDUJI SHAPE, e[52..55] = 26,26,36,26); name 水位计
  @0x5D160C.
- **THE FLOATS (§38fk)**: +232/+236 = the words of double 1e-80
  @0x5D0F68 (WenDuJi's DIRTY pair — 0x174d6123/0x2f52f8ac, union
  casts); +256/+260 = 0.0f/2.0f — the words of double **2.0**
  @0x5CE1C0 (bit-clean); +264/+268 = 0.0f/2.53125f — the words of
  double 9.0 @0x5D0FA0 (9V's pair). NO +240/+244.
- **THE FAIL PATH**: caption "", text 实验室中的水位计已经用完了。
  @0x5D15EC, the NULL-global quirk, return 0.
- **THE WENduJI/SHUIWEIJI SUBFAMILY (the meters)**: the two meters
  (温度计/水位计) share the deviation set (i<199, tail-written type,
  no dingyibl/pici, the bmp_ copy leg with creat_key=0 first, [16]=1,
  the {26,X} DianLing-shaped block with the unique e[52..55]). The
  next candidates (createDianLiuJi 2492, createWeiAnBiao 2584,
  createDengPao 2632) are BIGGER — they may extend the set or branch
  further; decode each literally.
- **THE DOUBLE-POOL (updated — 16 entries)**: π, 3π/2, 1e-6, 0.1,
  0.5, 20.0, 6.0, 4.0, 3.0, 9.0, 25.0, 10.0, 1.0, 50.0, 1e-80, -15.0,
  2.0 — the pool at 0x5CD1F0-0x5D0FC8+ is a compiler-generated
  constant pile; each create* picks its own doubles and the machine
  stores their WORDS (§38fk).
- **REMAINING (VLECanvasView)**: ~6 create* stubs (createDengPao
  2632, createDianLiuJi 2492, createWeiAnBiao 2584, createDanDanKaiGuan,
  createShuZiFuTeBiao, createPuTongFuTeBiao) + the 2 blocked
  (TuPian/ZhuShi), find/move + HLS (the FP cluster), deleteObject
  9264, initPopupMenu 2824, do_creat_dianxian 5936. Plus the dingyibl
  decode (91 KB) if required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fr. createDianLiuJi DECODED — COMMENT-ONLY (8fd — the dialog-gated galvanometer 灵敏电流计 — the full machine documented, stubbed behind the MISSING vleYiBiaoPan class) (opie-vendor 52d2b57be)
- **8fd (opie-vendor 52d2b57be)**: vlecanvasview.cpp, COMMENT-ONLY
  (the stub body unchanged — `return 0`). Gate green.
- **createDianLiuJi (@0x54ed84, 2492 B)** — THE MACHINE (fully
  documented in the stub comment; the implement round after the 仪表盘
  round is a pure transcription):
  - the prologue SAVES this at [sp+672] (the 672-B frame — the dialog
    object at sp+72); the claim reads raw584/588 via [sp+672], NOT a0.
  - THE CLAIM (i < 198): [4]=52 (E_KEY_52, a CLAIM write); [20]/[24] =
    raw584/588; the TINY block +168=30, +172=27, +176=30, +180=27.
  - THE NAME LOOP: tr(灵敏电流计 @0x5CE100) + number(s1), judge_name
    (the DISPLAY name is 灵敏电流计 "sensitive galvanometer").
  - THE TAIL (pre-dialog): +28/+32/+36 + jie_dot_no=jd+3; +232/+236 =
    0.0f/3.37109375f — the words of double **95.0** @0x5D0FB0
    (bit-clean); +256/+260 = 0.0f/1.875f — the words of double 1.0;
    +16=0.
  - THE DIALOG LEG: vleYiBiaoPan dlg(sp+72, YIBIAO_TYPE 2,
    (QWidget*)[this+12], 0) — ctor @0x48005c (1484 B); r = exec()
    (NK2Dialog::exec — MODAL).
  - IF r == 1: t = getType() (@0x47c2d0); **entry+8 = t** (the +8
    "flag" slot receives the METER TYPE — NOT a boolean!); t==1 →
    palette A (+40=-18, +44=25, +48=-18, +52=25, +104=17, +108=25,
    +112=17, +116=25); t==2 → palette B (+40=17, +44=2, +48=17, +52=2,
    +56=17, +60=2, +104=-18, +108=2, +112=-18, +116=2, +120=-18,
    +124=2); else → NO palette writes. Then dingyibl(i, creat_key)
    [STUB]; bmp_fact_two_obj[i] = new QImage — **PLAIN** (new(4) +
    QImage() — NO copy leg, NO ~QImage: the ONLY QImage leg in the
    family without a copy; the store `sw s0,0(v0)` is the `b`'s DELAY
    SLOT @0x54f3e4).
  - ELSE (cancel): entry+8 = 0 (redundant); **adjust_key = 0**
    ([gp-29680] = slot 0x6452F0 → 0x7656EC — the 8fD global);
    adjustObject(0) (the member signal — the skeleton has it).
  - THE COMMON EPILOGUE: creat_key = 0; ~vleYiBiaoPan(dlg); return 1
    (**BOTH paths return 1**).
  - THE FAIL PATH: caption "", text 实验室中的灵敏电流计已经用完了。
    @0x5D1540, the NULL-global quirk, return 0.
- **WHY COMMENT-ONLY**: vleYiBiaoPan (the 仪表盘 meter-dial dialog —
  a FULL Qt class in the vendor: ctor 1484 B, getType 12 B, clieckOk,
  choiceRadio, choiceType **10120 B**, setCaptionIni, keyPressEvent,
  vtable @0x640200 528 B, metaObj @0x7654E0) is ABSENT from the
  skeleton — the createZhuShi/vleNoteEdit and createTuPian/NMFileBrowser
  situation. The exec() return drives the paths — a fabricated stub
  would invent semantics. DEFERRED to the 仪表盘 round (the class is a
  component in its own right).
- **THE +8-FIELD SEMANTICS SPLINTER**: for the family +8 = the scan
  flag (0 free / 1 claimed); DianLiuJi writes the METER TYPE (1/2/…)
  into it — the scan then treats type≠0 as claimed (and a hypothetical
  getType()==0 would re-free the slot — vendor edge). Transcribe
  literally in the implement round.
- **REMAINING (VLECanvasView)**: ~5 create* stubs left to decode
  (createDengPao 2632, createWeiAnBiao 2584, createDanDanKaiGuan,
  createShuZiFuTeBiao, createPuTongFuTeBiao) + the 2 blocked
  (TuPian/ZhuShi) + DianLiuJi (dialog-gated), find/move + HLS (the FP
  cluster), deleteObject 9264, initPopupMenu 2824, do_creat_dianxian
  5936. Plus the dingyibl decode (91 KB) + the vleYiBiaoPan class if
  required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fs. createWeiAnBiao DECODED — COMMENT-ONLY (8fe — the dialog-gated microammeter 微安表) + initWeiAnBiaoJieXianZhu REAL (opie-vendor faced80c8)
- **8fe (opie-vendor faced80c8)**: vlecanvasview.cpp. Gate green.
  _Z23initWeiAnBiaoJieXianZhui + _ZN13VLECanvasView15createWeiAnBiaoEv
  present.
- **createWeiAnBiao (@0x54e36c, 2584 B) COMMENT-ONLY** — the
  dialog-gated SIBLING of createDianLiuJi (8fd); the full machine is
  documented in the stub:
  - THE CLAIM (i<198): [4]=55 (E_KEY_55); [20]/[24] = raw584/588 (via
    s8 = this — no [sp+672] trick); the tiny block +168=30, +172=27,
    +176=30, +180=27 (DianLiuJi's, IDENTICAL).
  - THE NAME LOOP: 微安表 @0x5CE10C.
  - THE TAIL: jd refs; +232/+236 = 0.0f/3.390625f — the words of
    double **100.0** @0x5CDDC0; +256/+260 = the double-1.0 words
    (0.0f/1.875f); **+240/+244 = INTEGER zeros** (the only
    int-zero 240/244); +16=0.
  - THE DIALOG LEG: vleYiBiaoPan dlg(sp+80, YIBIAO_TYPE **3**,
    [this+12], 0) — DianLiuJi used type 2; exec() (the 680-B frame).
  - IF r==1: t = getType(); entry+8 = t; **initWeiAnBiaoJieXianZhu(i)**
    (the 8fe-REAL free function); bmp[i] = new QImage (the b's DELAY
    SLOT — ALL t); t==1 → bmp[i] = bmp[i].copy(**bmp_haoanbiao** —
    [gp-26868] = slot 0x645DEC → 0x648530, the milliammeter dial);
    t==2 → copy(**bmp_haoanbiao2** — [gp-31416] = slot 0x644C28 →
    0x648534); else no copy; dingyibl [STUB]; creat_key=0; ~dlg;
    return 1.
  - ELSE (cancel): entry+8=0; adjust_key=0; adjustObject(0);
    creat_key=0; ~dlg; return 1 (BOTH paths return 1).
  - THE FAIL PATH: **SHARED WITH DianLiuJi** — tr(0x5D1540) = 实验室中
    的灵敏电流计已经用完了。(the 微安表's fail message says 灵敏电流计
    — the vendor's MESSAGE REUSE), the NULL-global quirk, return 0.
- **initWeiAnBiaoJieXianZhu REAL (@0x58BF88, 148 B)**: e =
  &fact_two_obj[i]; t = e[2] (+8 — the type getType() wrote); t==2 →
  +40=17,+44=25,+48=17,+52=25,+104=-18,+108=25,+112=-18,+116=25; else
  → +40=-18,+44=25,+48=-18,+52=25,+104=17,+108=25,+112=17,+116=25.
  (The DianLiuJi palette-A/B shape — DianLiuJi INLINES, WeiAnBiao
  FACTORS OUT; the function READS the +8 type.)
- **THE MANGLED-NAME PARSE FIX**: the vendor's _Z23initWeiAnBiaoJieXianZhui
  = the 23-char name "initWeiAnBiaoJieXianZhu" (接线柱 — connection
  POST, not 锥) + the int param "i" (c++filt-verified). The first
  attempt mis-parsed the trailing i into the name (_Z24...Zhuii);
  renamed — the symbol now matches the vendor EXACTLY. THE RULE: for
  _ZNN<name><params>, count NN chars for the name — the params follow;
  a trailing "i" before the end is often the int PARAM, not name.
- **THE METERS SUBFAMILY (DianLiuJi + WeiAnBiao)**: both dialog-gated
  (vleYiBiaoPan — the 仪表盘 class, absent), both write the TYPE into
  +8, both return 1 on both paths, both have the {30,27} tiny block,
  both cancel via adjust_key=0 + adjustObject(0); WeiAnBiao adds the
  init free function + the TWO bmp_ copy legs (haoanbiao/haoanbiao2)
  + the int-zero +240/244 + the shared fail message.
- **REMAINING (VLECanvasView)**: ~4 create* stubs left to decode
  (createDengPao 2632, createDanDanKaiGuan, createShuZiFuTeBiao,
  createPuTongFuTeBiao) + the 2 blocked (TuPian/ZhuShi) + the 2
  dialog-gated (DianLiuJi/WeiAnBiao), find/move + HLS (the FP
  cluster), deleteObject 9264, initPopupMenu 2824, do_creat_dianxian
  5936. Plus the dingyibl decode (91 KB) + the vleYiBiaoPan class if
  required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38ft. createDengPao DECODED — COMMENT-ONLY (8ff — the dialog-gated light 电灯 — the uniform 10-block, the PRE-dialog QImage leg with the bmp_deng copy, the free-on-cancel path) (opie-vendor d126286e5)
- **8ff (opie-vendor d126286e5)**: vlecanvasview.cpp, COMMENT-ONLY
  (the stub body unchanged). Gate green.
- **createDengPao (@0x5534e4, 2632 B)** — THE MACHINE (documented in
  the stub; the implement round after the 灯泡选择 dialog is a pure
  transcription):
  - the prologue saves this at [sp+552] (the **552-B frame — the
    biggest**; the dialog at sp+76, the QImage temp at sp+40); the
    claim reads raw584/588 via [sp+552] (the DianLiuJi pattern).
  - THE CLAIM (i<198): [4]=6 (E_KEY_6); the attribute block
    ([40]=-7, [44]=4, [48]=-12, [52]=0, [104]=9, [108]=4, [112]=12,
    [116]=0, [224]=10, [228]=10, the **UNIFORM 10 BLOCK** [168..220]
    — all 14 slots = 10, the only uniform block in the family);
    name 电灯 @0x5D167C.
  - THE TAIL (pre-dialog): jd refs + jie_dot_no=jd+3; [8]=1; [16]=0;
    the floats (§38fk): +232/+236 = +256/+260 = +272/+276 = the words
    of double 10.0 @0x5CDDC8 (0.0f/2.5625f — SZOMB's pair, stored
    **THREE TIMES**); +248/+252 = the words of double **1.5**
    @0x5CE040 (0.0f/1.9375f — **NEW fields +248/+252**); +264/+268 =
    the words of double **8.0** @0x5D0FD0 (0.0f/2.5f). All bit-clean.
  - THE QImage LEG (**BEFORE the dialog — unique!**): bmp[i] = new
    QImage (the bmp store is the copy jalr's **DELAY SLOT**) then
    bmp[i] = bmp[i].copy(**bmp_deng** — [gp-31052] = slot 0x644D94 →
    0x648908 = bmp_deng, the dynsym OBJECT, the 44-B "size" misreport;
    null-until-resource-loaded → harmless).
  - THE DIALOG LEG: vleBulbChoice dlg(sp+76, [this+12], 0) — TWO
    params (NO YIBIAO_TYPE — the bulb choice is INSIDE the dialog);
    exec() (MODAL).
  - IF r==1: **make_fact_two_obj_pici(i)** (THE pici — success path
    only); dingyibl [STUB]; creat_key=0; ~dlg; return 1. The
    pre-dialog QImage SURVIVES.
  - ELSE (cancel): **THE QImage IS FREED** — ~QImage(bmp[i]) +
    operator delete(bmp[i]) + bmp[i]=0 (THE ONLY free-the-bitmap
    cancel path in the family); entry+8=0; adjust_key=0;
    adjustObject(0); creat_key=0; ~dlg; return 1 (BOTH paths return 1).
  - THE FAIL PATH: caption "", text 实验室中的电灯已经用完了。
    @0x5D1660, the NULL-global quirk, return 0.
- **WHY COMMENT-ONLY**: vleBulbChoice absent (the 8fd/8fe situation —
  ctor @0x488338 2812 B, drawPic 1312 B, choiceBulb 168 B,
  keyPressEvent, vtable @0x640640 528 B; the exec() return drives
  the paths — a fabricated stub would invent semantics).
- **THE DIALOG-GATED TRIO (the 8fd/8fe/8ff pattern)**: DianLiuJi
  (vleYiBiaoPan type 2, inline palettes, PLAIN QImage), WeiAnBiao
  (vleYiBiaoPan type 3, the init free function + the TWO bmp_ copy
  legs, int-zero 240/244), DengPao (vleBulbChoice, the PRE-dialog
  QImage + free-on-cancel, the uniform 10-block, pici-on-success).
  Common: the +8 = TYPE splinter, adjust_key=0 + adjustObject(0) on
  cancel, creat_key=0 + ~dlg + return 1 on both paths, the [this+12]
  parent member.
- **THE DOUBLE-POOL (updated — 20 entries)**: + 1.5 @0x5CE040, 8.0
  @0x5D0FD0, 100.0 @0x5CDDC0, 95.0 @0x5D0FB0, 50.0 @0x5D0F98, 2.0
  @0x5CE1C0, 1e-80 @0x5D0F68, -15.0 @0x5D0FC0 (…the pool is a
  compiler-generated constant pile — each create* picks its doubles
  and the machine stores their WORDS).
- **REMAINING (VLECanvasView)**: ~3 create* stubs left to decode
  (createDanDanKaiGuan @0x52eaa4, createShuZiFuTeBiao @0x54cecc,
  createPuTongFuTeBiao @0x54f740) + the 2 blocked (TuPian/ZhuShi) +
  the 3 dialog-gated (DianLiuJi/WeiAnBiao/DengPao), find/move + HLS
  (the FP cluster), deleteObject 9264, initPopupMenu 2824,
  do_creat_dianxian 5936. Plus the dingyibl decode (91 KB) + the
  two dialog classes if required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fu. createPuTongFuTeBiao DECODED — COMMENT-ONLY (8fg — the dialog-gated voltmeter 伏特表 — the fact_3_15vbiao 144-B array, the ONE-wire claim) + initPuTongFuTeBiaoJieXianZhu REAL (opie-vendor ff52218e9)
- **8fg (opie-vendor ff52218e9)**: vlecanvasview.cpp. Gate green.
  _Z28initPuTongFuTeBiaoJieXianZhui (EXACT vendor match — the 8fe
  c++filt rule applied up front) + _ZN13VLECanvasView20
  createPuTongFuTeBiaoEv present.
- **createPuTongFuTeBiao (@0x54f740, 2336 B) COMMENT-ONLY** — the
  dialog-gated FOURTH meter-family member (vleYiBiaoPan absent); the
  full machine is documented in the stub:
  - the prologue saves this at [sp+680]; the claim reads raw584/588
    via it (the DianLiuJi pattern).
  - **THE ARRAY — NOT fact_two_obj: fact_3_15vbiao** (200 × 144 B
    entries — [gp-28992] = slot 0x6455A0 → 0x7EDAA8; a judge_name
    scan array; i < 198): the flag @ **+32**; +4/+8 = raw584/588; NO
    type, NO attribute block, NO floats in the claim.
  - THE NAME LOOP: 伏特表 @0x5D21C0; the store operator= @+0.
  - THE TAIL: jd refs +40=jd+1, +52=jd+2, +120=jd+3, +64=jd+4,
    +76=jd+5, +124=jd+6; jie_dot_no=jd+6 (delay slot); THE DIANXIAN
    SCAN (the BZQ shape: first free +820==0, limit 500, exhausted →
    k=500 overrun — the vendor bug) then **ONE wire** claimed:
    +820=2, +824=jd+7, +8=entry+52, +12=entry+64 (endpoints = the
    entry's OWN jd refs — BZQ claimed THREE wires).
  - THE DIALOG LEG: vleYiBiaoPan dlg(sp+80, YIBIAO_TYPE **1**,
    [this+12], 0); exec().
  - IF r==1: **entry+32 = getType()** (the TYPE-in-flag splinter —
    the +32 slot for THIS array); **initPuTongFuTeBiaoJieXianZhu(i)**
    (the 8fg-REAL free function); **entry+36 = 4** (the constant — no
    other component writes it); dingyibl [STUB]; creat_key=0; ~dlg;
    return 1.
  - ELSE (cancel): **entry+32 = 0 (THE CLAIM UNDO — unique: no other
    dialog-gated member resets its flag)**; adjust_key=0;
    adjustObject(0); creat_key=0; ~dlg; return 1. **THE QUIRK: the
    claimed wire is NOT unclaimed on cancel** (+820 stays 2 — the
    wire leak; reproduced literally).
  - THE FAIL PATH: caption "", text 实验室中的伏特表已经用完了。
    @0x5D1564, the NULL-global quirk, return 0.
- **initPuTongFuTeBiaoJieXianZhu REAL (@0x58BE80, 132 B)**: e =
  &fact_3_15vbiao[i]; t = e[8] (+32); t==1 → +44=-18, +48=25, +68=3,
  +72=25, +80=16, +84=25; else → +44=18, +48=25, +68=-3, +72=25,
  +80=-18, +84=25. (The initWeiAnBiaoJieXianZhu shape for the 144-B
  array.)
- **THE 144-B ARRAY LAYOUT (fact_3_15vbiao, from the tail + init)**:
  name@+0, raw584@+4, raw588@+8, flag@+32 (0 free / the TYPE claimed /
  0 on cancel-undo), +36 = 4 (success), +40..124 = the six jd refs
  (+40,+52,+64,+76,+120,+124), the init palette @+44..84. NO floats.
- **THE DIALOG-GATED QUARTET**: DianLiuJi (YIBIAO_TYPE 2, fact_two_obj,
  inline palettes, PLAIN QImage), WeiAnBiao (type 3, fact_two_obj, the
  init fn + TWO bmp_ copies), DengPao (vleBulbChoice, fact_two_obj,
  PRE-dialog QImage + free-on-cancel), PuTongFuTeBiao (type 1,
  **fact_3_15vbiao**, ONE-wire claim, the claim-undo + wire-leak).
  Common: the TYPE-in-flag splinter (the flag slot varies: +8 for the
  312-B arrays, +32 for the 144-B), adjust_key=0 + adjustObject(0) on
  cancel, creat_key=0 + ~dlg + return 1 on both paths, [this+12]
  parent.
- **THE createPuTongAnPeiBiao NOTE**: the vendor's neighbouring
  createPuTongAnPeiBiao (@0x550060, the fact_06_3abiao sibling —
  presumably the same machine on the other 144-B array) is NOT a
  createObject dispatch target and NOT a skeleton method — out of
  scope (the createGanDianChi situation).
- **HOUSEKEEPING**: fact_3_15vbiao + fact_06_3abiao decls MOVED from
  the judge_name block up to the globals area (8fa's fact_hdbzq
  precedent); the judge_name block's comment adjusted.
- **REMAINING (VLECanvasView)**: **2 create* stubs left to decode**
  (createShuZiFuTeBiao @0x54cecc E_KEY_4, createDanDanKaiGuan
  @0x52eaa4 E_KEY_7) + the 2 blocked (TuPian/ZhuShi) + the 4
  dialog-gated, find/move + HLS (the FP cluster), deleteObject 9264,
  initPopupMenu 2824, do_creat_dianxian 5936. Plus the dingyibl
  decode (91 KB) + the two dialog classes if required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fv. createShuZiFuTeBiao DECODED — COMMENT-ONLY (8fh — the dialog-gated digital voltmeter 数字伏特表 — the FIFTH meter member, the flag-stays-0-through-dialog quirk) (opie-vendor 8e38fcb23)
- **8fh (opie-vendor 8e38fcb23)**: vlecanvasview.cpp, COMMENT-ONLY
  (the stub body unchanged). Gate green.
- **createShuZiFuTeBiao (@0x54cecc, 3152 B — THE BIGGEST create* so
  far)** — THE MACHINE (documented in the stub):
  - the prologue saves this at [sp+680]; the claim reads raw584/588
    via it (the DianLiuJi pattern).
  - THE CLAIM (i<198, fact_two_obj): [4]=4 (E_KEY_4, a CLAIM write);
    the TINY block +168=18, +172=17, +176=18, +180=17 (the {18,17}
    pair — the {30,27} shape); name 数字伏特表 @0x5CE120.
  - THE TAIL (pre-dialog): +28/+32/+36 + jie_dot_no=jd+3; +232/+236 =
    the words of double **1e8** @0x5CE1D0 (0.0f/18.98023223876953f —
    0x4197d784 — DIRTY, union cast); +240/+244 = INTEGER zeros (the
    WeiAnBiao shape); +16=0. **NO +8 WRITE — the flag stays 0 THROUGH
    the dialog** (the entry is "free" to the scanners until success —
    the dialog-gated family's shared quirk, made explicit here).
  - THE DIALOG LEG: vleYiBiaoPan dlg(sp+80, YIBIAO_TYPE **5**,
    [this+12], 0); exec() (MODAL).
  - IF r==1: t = getType(); entry+8 = t (the TYPE-in-flag splinter);
    bmp[i] = new QImage (the t==1 beq's DELAY SLOT — all t); t==1 →
    palette A (8 fields: +40=-8,+44=15,+48=-8,+52=15,+104=9,+108=15,
    +112=9,+116=15) + copy(**bmp_dianyabiao** — slot 0x645388 →
    0x648518); t==2 → palette B (12 fields: +40=9,+44=2,+48=9,
    +52=2,+56=9,+60=2,+104=-8,+108=2,+112=-8,+116=2,+120=-8,+124=2) +
    copy(**bmp_dianyabiao2** — slot 0x644C00 → 0x64851C); else none.
    (The palettes = the DianLiuJi A/B SHAPES with the {−8,15,9}/
    {9,2,−8} values — the palette VALUES are per-component, the
    SHAPES shared.) dingyibl [STUB]; creat_key=0; ~dlg; return 1.
    NO pici.
  - ELSE (cancel): entry+8=0 (redundant); adjust_key=0;
    adjustObject(0); creat_key=0; ~dlg; return 1. NO QImage free (the
    leg is success-only — unlike DengPao's pre-dialog leg).
  - THE FAIL PATH: caption "", text 实验室中的数字伏特表已经用完了。
    @0x5D14F8, the NULL-global quirk, return 0.
- **WHY COMMENT-ONLY**: vleYiBiaoPan absent (the 8fd/8fe/8fg
  situation). The vendor's neighbouring createShuZiAnPeiBiao
  (@0x54d91c) is NOT a dispatch target and NOT a skeleton method —
  out of scope (the createPuTongAnPeiBiao situation).
- **THE DIALOG-GATED QUINTET**: DianLiuJi (type 2, fact_two_obj,
  inline palettes, PLAIN QImage, pici-none), WeiAnBiao (type 3,
  fact_two_obj, init fn + TWO copies), DengPao (vleBulbChoice,
  PRE-dialog QImage + free-on-cancel, pici-on-success), PuTongFuTeBiao
  (type 1, fact_3_15vbiao 144-B, ONE-wire claim, claim-undo +
  wire-leak), ShuZiFuTeBiao (type 5, fact_two_obj, the {18,17} block,
  the A/B palettes + TWO copies, int-zero 240/244, the flag-stays-0
  quirk explicit). The YIBIAO_TYPE values so far: 1, 2, 3, 5 (4
  unused? or the DengPao bulb-choice class covers it).
- **THE DOUBLE-POOL (updated — 21 entries)**: + 1e8 @0x5CE1D0.
- **REMAINING (VLECanvasView)**: **1 create* stub left to decode**
  (createDanDanKaiGuan @0x52eaa4 E_KEY_7) + the 2 blocked (TuPian/
  ZhuShi) + the 5 dialog-gated, find/move + HLS (the FP cluster),
  deleteObject 9264, initPopupMenu 2824, do_creat_dianxian 5936.
  Plus the dingyibl decode (91 KB) + the two dialog classes if
  required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fw. createDanDanKaiGuan IMPLEMENTED (8fi — the SPST switch 单刀单掷开关 — THE SIMPLEST create*: no dialog, no dingyibl, no pici, NO NAME LOOP) — **THE MILESTONE: every createObject dispatch target is now decoded** (opie-vendor ba221c7f1)
- **8fi (opie-vendor ba221c7f1)**: vlecanvasview.cpp. Gate green.
  _ZN13VLECanvasView19createDanDanKaiGuanEv present.
- **createDanDanKaiGuan (@0x52eaa4, 1196 B — REAL)**:
  - THE CLAIM (i<198): [4]=7 (E_KEY_7); [20]/[24] = raw584/588 (via
    this directly — no sp-save).
  - **NO NAME-UNIQUENESS LOOP**: name = tr(单刀单掷开关 @0x5D10E4)
    ALONE — NO number(s1), NO judge_name poll (**the ONLY create*
    without them** — the switch's name is fixed). operator= @+0.
  - THE ATTRIBUTE BLOCK ([40]=-18, [44]=8, [48]=-18, [52]=8,
    [104]=16, [108]=8, [112]=16, [116]=8, [224]=14, [228]=23, the
    {23,14} mid-block-swap block [168..220] — the DianLing SHAPE:
    23,14,23,14,14,23,14,23,23,14,23,14,14,23).
  - THE TAIL: +28/+32/+36 + jie_dot_no=jd+3; [8]=1; [16]=1 (NOT 0);
    +232/+236 = the words of double 1e-80 @0x5D0F68 (0x174d6123 /
    0x2f52f8ac — DIRTY, union casts — the WenDuJi/ShuiWeiJi pair; NO
    other float fields); creat_key=0; just_obj_no=i;
    bmp_fact_two_obj[i] = new QImage — PLAIN (no copy leg); return 1.
    NO dingyibl, NO pici, NO +240..+276, NO +580, NO dialog.
  - THE FAIL PATH: caption "", text 实验室中的单刀单掷开关已经用完了。
    @0x5D10C0, the NULL-global quirk, return 0.
- **THE MILESTONE — THE createObject DISPATCH-TARGET STATUS**:
  - **REAL (18)**: createDianZhuShi, createBaoXianShi, createBianZhuQi,
    createBianZhuXiang, createGanDianChiZhu, createXuDianChiZhu,
    createDianChi9V, createShuZiOuMuBiao, createXinHaoDeng,
    createDianLing, createWanYongBiao, createJiDianQi,
    createXianQuanChiTie, createZhiLiuDianDongJi, createZhiLiuFaDianJi,
    createJiuLiuFaDianJi, createQuXian, createErJiGuan,
    createHeiHeZi, createWenDuJi, createShuiWeiJi, createDanDanKaiGuan
    (the count above lists every REAL dispatch target).
  - **COMMENT-ONLY, dialog-gated (5)**: createDianLiuJi (8fd),
    createWeiAnBiao (8fe), createDengPao (8ff), createPuTongFuTeBiao
    (8fg), createShuZiFuTeBiao (8fh) — awaiting the vleYiBiaoPan /
    vleBulbChoice classes (the 仪表盘/灯泡 dialog rounds). The full
    machines are documented in the stubs.
  - **COMMENT-ONLY, cross-app-blocked (2)**: createTuPian (NMFileBrowser
    — in rmanager, not in VLE's include path), createZhuShi
    (vleNoteEdit — absent; the base layout decoded §38ez).
  - **initWeiAnBiaoJieXianZhu (8fe) + initPuTongFuTeBiaoJieXianZhu
    (8fg) REAL** — the two connection-post palette free functions.
- **THE create* ROUND ARC (8fK..8fi)**: from createJiuLiuFaDianJi (the
  first fact_two_obj REAL) through the battery family, the meters, the
  dialog-gated quintet, to the SPST switch — every round gate-green,
  every deviation transcribed literally (the palettes, the float pairs
  as double WORDS, the per-component call sets, the tail field sets).
- **REMAINING (VLECanvasView)**: the big functions — deleteObject 9264,
  initPopupMenu 2824, do_creat_dianxian 5936, find/move + HLS (the FP
  cluster: find_dianxian_xy 3216, find_obj_to_move 3836, findObject
  1944, moveCiTie/moveOther/moveHuaPian/moveWenDuJiYeMian/
  moveShuiWeiJiYeMian), the save/load monsters (saveDataList 48964,
  readDataList 19644, saveToFile 1668, openFromFile 1572,
  loadOriginalImage 15512), repairObject/turnObject/newProject/
  createObject, the run-family. Plus the dingyibl decode (91 KB) +
  the two dialog classes if required.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fx. turnObject IMPLEMENTED (8fj — the object-image rotation — the jump-table paths A/B + the state swap/cycle) (opie-vendor 0fc4058df)
- **8fj (opie-vendor 0fc4058df)**: vlecanvasview.cpp/.h. Gate green.
  _ZN13VLECanvasView10turnObjectEv + the two turn stubs present.
- **turnObject (@0x526610, 492 B — REAL)**: the gp-relative JUMP TABLE
  at de+7152 @0x5D1BF0 (84 entries; word + gp — read programmatically,
  the histogram verified): adjust_key >= 84 → the plain return; keys
  {22, 24} → PATH A; the 14 keys {1, 2, 6, 7, 8, 13, 14, 21, 23, 25,
  61, 62, 82, 83} → PATH B; the other 68 keys → the plain return.
- **BOTH paths**: &just_obj_no first, then auto_make_dotxy() [STUB],
  then jon = just_obj_no **RE-READ** (after the call — the machine's
  order), entry = &fact_two_obj[jon*312], state = entry[2] (+8).
- **PATH A**: state 1 → 3, state 3 → 1 (THE SWAP); then the TURN
  TRIPLE turn_90 + turn_180 + turn_90 [STUBS].
- **PATH B**: state 1 → 3, 3 → 5, 5 → 7, 7 → 1 (THE CYCLE); then the
  TURN PAIR turn_90 + turn_180 [STUBS].
- The default states: NO state write, the turn sequence still runs.
  The state writes happen BEFORE the turns (the machine's b +
  branch-delay-slot sw pairs @0x5267cc-0x5267f8). BOTH paths converge:
  redraw() [STUB] + m_bgFlag (this+212) = 1; the plain-return paths
  skip both.
- **makeFactImageTurn_90 (@0x5905B8, 632 B) + makeFactImageTurn_180
  (@0x59031C, 668 B)**: NEW name-matched STUBS added (the
  image-rotation round will fill them) — _Z20makeFactImageTurn_90i /
  _Z21makeFactImageTurn_180i present.
- **THE STATE FIELD (+8) SEMANTICS**: for fact_two_obj the +8 field is
  the claim flag (0 free / 1 claimed) AND the rotation state (1/3/5/7
  cycle) — the same word plays both roles (the vendor's overloaded
  field; the create* family claims with 1, turnObject cycles 1→3→5→7).
- **REMAINING (VLECanvasView)**: the small stubs (update_t 508 §38eo,
  newProject 436, setKey 252, redraw 208, procLongPress 884,
  openHeiHeZi 304 (vleInputPassword dep), toCreateHeiHeZi 1120,
  haveAdjustedObject 908, turnObject DONE), then the big ones (
  initPopupMenu 2824, do_creat_dianxian 5936, deleteObject 9264,
  update_v 12604, loadOriginalImage 15512, readDataList 19644,
  saveDataList 48964), the find/move + HLS cluster, the mouse
  virtuals, initUI, the run-family. Plus the free functions
  (free_all_data 284, new_all_data 2976, auto_make_dotxy 348,
  make_fact_two_obj_pici 360, the turn pair, dingyibl 91592) + the
  two dialog classes + the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fy. newProject COMPLETED (8fk — the tail filled + THE 8fC MISS FIXED: +612 = 0) (opie-vendor 150711c45)
- **8fk (opie-vendor 150711c45)**: vlecanvasview.cpp/.h. Gate green.
- **THE TAIL (after new_all_data, @0x526994-0x526a60)**: jon =
  just_obj_no read **BEFORE** auto_make_dotxy (@0x52699c — the
  turnObject OPPOSITE order); w = dianxian + jon*848 (212 ints);
  **dianxian_lian1 = 0** ([gp-32036] = slot 0x6449BC → 0x648378);
  **auto_make_dotxy()** [STUB]; **dianxian[jon]+816 = 0** (w[204] —
  the +816 field, NOT the +820/+824 pair); **m_original.resize(0,0)
  AGAIN** (the SECOND resize — a0 = s1 = this+188 in the jalr's DELAY
  SLOT); **first_do = 1** ([gp-30136] = slot 0x645128 → 0x648354);
  redraw(); **m_bgFlag = 0** (+212 — THE CLEAR, vs setBackgroundColor's
  1); initGlobalVar(); run(); **stepRepaint()** (THE TAIL CALL —
  jr t9; the signal emit).
- **THE 8fC MISS FIXED**: the machine stores **+612 = 0** (sw
  zero,612(s0) @0x526960, between m_original.resize and
  free_all_data) — the 8fC comment MENTIONED it but the implementation
  lacked the store. Added (*(int*)&m_reserved612 = 0). THE LESSON:
  the comment-vs-code audit pays — re-read the disasm when completing
  a stub.
- **THE ORDER FAITHFULNESS**: the +576/+580 stores moved BEFORE the
  resizes (the machine's order: +608 bg, +576, +580, m_back.resize,
  m_original.resize, +612, free_all_data, +601 byte, new_all_data).
- **THE RECT MATH (verified)**: m_screen.resize([+84]-[+76]+1,
  [+88]-[+80]+1) — the +76..+88 {left, top, right, bottom} in the
  QWidget base region (the offset cast).
- **THE m_bgFlag DUAL ROLE**: setBackgroundColor sets 1 (@0x526a90);
  turnObject sets 1 (8fj); newProject CLEARS it (8fk) — the flag
  tracks "a background color was set since the last project reset".
- **THE SLOT MAP (new entries)**: [gp-32036] = slot 0x6449BC →
  0x648378 = dianxian_lian1; [gp-30136] = slot 0x645128 → 0x648354 =
  first_do. (The .got-region data slots — the 8fo mechanism.)
- **REMAINING (VLECanvasView)**: the small stubs (setKey 252, redraw
  208, update_t 508 §38eo, openHeiHeZi 304 (vleInputPassword dep),
  procLongPress 884, haveAdjustedObject 908, toCreateHeiHeZi 1120),
  then the big ones (initPopupMenu 2824, do_creat_dianxian 5936,
  deleteObject 9264, update_v 12604, loadOriginalImage 15512,
  readDataList 19644, saveDataList 48964), the find/move + HLS
  cluster, the mouse virtuals, initUI, the run-family. Plus the free
  functions (free_all_data 284, new_all_data 2976, auto_make_dotxy
  348, make_fact_two_obj_pici 360, the turn pair, dingyibl 91592) +
  the two dialog classes + the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38fz. redraw IMPLEMENTED (8fl — the 208 B fill+draw+repaint trio) + the VLEDraw::redraw STUB (opie-vendor 6091a891d)
- **8fl (opie-vendor 6091a891d)**: vlecanvasview.cpp/.h + vledraw.cpp/.h.
  Gate green. _ZN13VLECanvasView6redrawEv + _ZN7VLEDraw6redrawER7QPixmap
  present.
- **redraw (@0x525e14, 208 B — REAL)**: QColor c = backgroundColor()
  (the BY-VALUE hider @0x5255d0 — the sret buffer, a1 = this) →
  m_screen.fill(c) (QPixmap::fill @0x525e5c) → m_draw.redraw(m_screen)
  (VLEDraw::redraw @0x588FE8 688 B — a0 = this+216 in the jalr's DELAY
  SLOT) → repaint(0, 0, w, h, false) (QWidget::repaint(int,int,int,
  int,bool) @0x525ea8 — the rect = the +76..+88 {left, top, right,
  bottom}: w = [+84]-[+76]+1, h = [+88]-[+80]+1 — the SAME rect math as
  newProject's).
- **VLEDraw::redraw(QPixmap&)**: NEW name-matched STUB in the
  placeholder class (the drawing family's hub; the VLEDraw round will
  fill it). The layout undisturbed (methods add no members; the 304-B
  lock holds).
- **THE RECT MATH RECURS**: the +76..+88 rect appears in newProject's
  m_screen.resize AND redraw's repaint — the canvas's working rect
  (the QWidget base region's offset cast).
- **REMAINING (VLECanvasView)**: the small stubs (setKey 252, update_t
  508 §38eo, openHeiHeZi 304 (vleInputPassword dep), procLongPress
  884, haveAdjustedObject 908, toCreateHeiHeZi 1120), then the big
  ones (initPopupMenu 2824, do_creat_dianxian 5936, deleteObject 9264,
  update_v 12604, loadOriginalImage 15512, readDataList 19644,
  saveDataList 48964), the find/move + HLS cluster, the mouse
  virtuals, initUI, the run-family. Plus the free functions (free_all_
  data 284, new_all_data 2976, auto_make_dotxy 348,
  make_fact_two_obj_pici 360, the turn pair 632/668, VLEDraw::redraw
  688, dingyibl 91592) + the two dialog classes + the 2 blocked
  create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38ga. haveAdjustedObject IMPLEMENTED (8fm — the adjust dispatcher — moving=0 + the rect clamps + the seven case paths + the dead-block documentation) (opie-vendor f345e8fef)
- **8fm (opie-vendor f345e8fef)**: vlecanvasview.cpp/.h. Gate green.
- **haveAdjustedObject (@0x5233a8, 908 B — REAL)**:
  - **moving = 0** (the entry store — [gp-25124] = slot 0x6464BC →
    0x64837C). THE NEW GLOBAL DECLS: **d_x @0x648370, d_y @0x648374,
    moving @0x64837C** — the move-family trio (the header's blueprint
    comment already named them; now declared).
  - x = raw584 ([+584]), y = raw588 ([+588]); each <= 0 → 10 (the
    store + the register).
  - THE RECT CLAMPS: w = [+84]-[+76]+1, h = [+88]-[+80]+1 (the +76..+88
    rect — the same math as newProject/redraw); x >= w → raw584 = w-9;
    y >= h → raw588 = h-9. **The registers keep the OLD values — the
    case paths RE-READ the memory** (so the cases store the CLAMPED
    values).
  - THE DISPATCH (adjust_key; the delay-slot slti tricks decoded — the
    >= 56 path's bnez carries v0 = (ak < 82) in its DELAY SLOT):
    - ak ∈ {1, 2} → FACT (the < 9 chain's (ak-1) <u 2 test);
    - ak ∈ {3..8, 9..11, 13..51} → RETURN (no-op);
    - ak == 12 → **fact_hdbzq[jon]**: +4 = raw584-d_x, +8 = raw588-d_y
      (the 224-stride = jon<<8 - jon<<5);
    - ak ∈ {52..55} → FACT; ak >= 82 → FACT;
    - ak == 71 → **fact_ddszkg[jon]**: +4/+8 (the 104-stride =
      ((16j-4j)+j)<<3);
    - ak ∈ {56..70} → FACT (the constant sltiu v0,1,2 quirk — always
      taken; 71 checked first);
    - ak == 81 → **fact_dcjdq[jon]**: +4/+8 (the 136-stride =
      jon<<7+jon<<3);
    - ak ∈ {72..80} → RETURN.
    FACT (52344c): **fact_two_obj[jon]**: +20 = raw584-d_x, +24 =
    raw588-d_y (G1 = d_x, G2 = d_y — the slots resolved).
  - **THE DEAD BLOCKS** (documented, NOT reproduced — unreachable
    through the live edges): ak == 1000 → zhu_shi_s+56j (the ak>=82 →
    FACT edge preempts); ak >= 1001 → pic+16j; ak ∈ [91,96) → FACT;
    ak == 41 → fact_3_15vbiao+144j; ak == 51 → fact_06_3abiao+144j;
    the 523524 chain internals (<13, <42). **The dead cases CORROBORATE
    the array sizes** (zhu_shi_s 5600 = 100×56, pic 3200 = 200×16 —
    zhu_shi_s is a NEW global name, not yet declared).
  - THE SLOT RESOLUTIONS: [gp-25124] → moving; [gp-24960] → d_x;
    [gp-29204] → d_y; [gp-27356] → fact_dcjdq; [gp-27692] →
    fact_ddszkg; [gp-31480] → fact_hdbzq; [gp-32236] → zhu_shi_s;
    [gp-21540] → pic; [gp-22064] → fact_06_3abiao; [gp-28992] →
    fact_3_15vbiao.
- **THE ADJUST_KEY SEMANTICS (so far)**: the keys 1/2/12/52..55/56..70/
  71/81/82+ move the OBJECT arrays' positions by (raw584-d_x, raw588-
  d_y) — the drag-adjust path (d_x/d_y = the drag delta). The no-op
  keys (3..11, 13..51, 72..80) = the other adjust functions' keys
  (repairObject's 6/8, the meters' ...). The setKey→adjust_key wiring
  (setKey's partial decode) connects them.
- **REMAINING (VLECanvasView)**: the small stubs (setKey 252, update_t
  508 §38eo, openHeiHeZi 304 (vleInputPassword dep), procLongPress
  884, toCreateHeiHeZi 1120), then the big ones (initPopupMenu 2824,
  do_creat_dianxian 5936, deleteObject 9264, update_v 12604,
  loadOriginalImage 15512, readDataList 19644, saveDataList 48964),
  the find/move + HLS cluster, the mouse virtuals, initUI, the
  run-family. Plus the free functions + the two dialog classes + the
  2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gb. update_t DECODED — COMMENT-ONLY (8fn — the clock/elapsed FP — the myallbl DEP) + the §38eo blueprint correction (opie-vendor 060149bf8)
- **8fn (opie-vendor 060149bf8)**: vlecanvasview.cpp, COMMENT-ONLY.
  Gate green.
- **update_t (@0x52f464, 508 B)** — THE MACHINE (documented in the
  stub; the timing-family round is a pure transcription):
  - f22 = (float)clock(); f20 = f22 - [this+612] (THE ELAPSED —
    m_reserved612 = the FLOAT clock base); normalizer = [de+7132]
    @0x5D1BD8 = **2.0f** — **THE §38eo BLUEPRINT'S 0x5D1BD4 WAS OFF
    BY 4** (the value read is the clean 2.0f; the 8fC-era notes'
    address was wrong, the value right).
  - THE QString PATH: **myallbl**+64 (the QString member of the
    myallbl global @0x6498F0 — the dynsym OBJECT, size 0xa6044
    misreported; THE CLASS UNKNOWN — the blocker) → toDouble(0) →
    double; += (double)normalized; QString::number(..., 'g', 6) →
    operator= back.
  - THE ACCUMULATOR: fun_graph+68 (entry 0's FLAG — [gp-25260] = slot
    0x646434 → 0x7FBBA8 = fun_graph); if != 0: the DOUBLE at
    fun_graph+376 += (double)normalized (f20 STILL live — the
    accumulator uses it AFTER the QString path); +380 stored unchanged.
  - THE DEAD SETUP: a0 = fun_graph+3908 (@0x52f57c — never used; the
    vendor's dead-setup pattern, the setKey sibling).
  - THE TAIL: [this+612] = f22 (THE BASE UPDATE — after the
    accumulator); stepRepaint() (the signal).
- **THE myallbl QUESTION (the timing round's first task)**: the
  680-KB global with a QString@+64 — the move-family/program-wnd
  rounds may name it (the skeleton does not declare it; the vendor's
  dynsym gives only the name+misreported size).
- **THE SLOT RESOLUTIONS (new)**: [gp-27840] → myallbl @0x6498F0;
  [gp-25260] → fun_graph @0x7FBBA8; [gp-22256] → clock@GLIBC stub;
  [gp-22260] → QString::number stub.
- **REMAINING (VLECanvasView)**: the small stubs (setKey 252,
  openHeiHeZi 304 (vleInputPassword dep), procLongPress 884,
  toCreateHeiHeZi 1120), then the big ones (initPopupMenu 2824,
  do_creat_dianxian 5936, deleteObject 9264, update_v 12604,
  loadOriginalImage 15512, readDataList 19644, saveDataList 48964),
  the find/move + HLS cluster, the mouse virtuals, initUI, the
  run-family. Plus the free functions + the two dialog classes +
  update_t (myallbl) + the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gc. toCreateHeiHeZi DECODED — COMMENT-ONLY (8fo — the black-box create — the heihezi min-claim + the abs w/h + the h<5 warning + the vleHeiHeZi dialog) (opie-vendor 90bbba594)
- **8fo (opie-vendor 90bbba594)**: vlecanvasview.cpp/.h, COMMENT-ONLY.
  Gate green.
- **toCreateHeiHeZi (@0x531580, 1120 B)** — THE MACHINE (documented in
  the stub):
  - THE EARLY RETURNS: raw584 == heihezi_x1 → return; raw588 ==
    heihezi_y1 → return (the plain epilogue).
  - THE heihezi SCAN: first free slot (flag@+0 == 0) among **100 ×
    28 B** (heihezi @0x7656F8 ✓); exhausted → make_heihezi = 0;
    creat_key = 0; return.
  - THE CLAIM: flag = 1; **x = min(heihezi_x1, raw584)** (+4); y =
    min(heihezi_y1, raw588) (+8); **w = (int)abs(raw584 -
    heihezi_x1)** (+12 — the mtc1/cvt.d.w/abs.d/cvt.w.d INT-ABS-VIA-
    DOUBLES chain); h = (int)abs(raw588 - heihezi_y1) (+16). The
    +20/+24 (name) untouched.
  - THE h < 5 CHECK: warning("", tr(**您创建的黑盒子太小,创建无效**
    @0x5D1158 — "the black box too small, creation invalid"), the
    NULL-global quirk, 0, -1); THE UNDO: just_obj_no = -1; flag = 0;
    make_heihezi = 0; creat_key = 0; return.
  - THE DIALOG LEG (h >= 5): just_obj_no = i; vleHeiHeZi dlg(sp+48,
    [this+12], 0); r = exec(). **r == 0 (cancel) → just_obj_no = -1;
    flag = 0. r != 0 (OK) → the claim SURVIVES** (the dialog's
    clieckOk commits into the pre-claimed slot). BOTH: make_heihezi
    = 0; creat_key = 0; ~dlg; return (VOID).
  - THE SLOT RESOLUTIONS: [gp-28772] → heihezi_x1 @0x648384;
    [gp-31192] → heihezi_y1 @0x648388; [gp-24232] → heihezi
    @0x7656F8; [gp-25912] → make_heihezi @0x648380 (all skeleton
    decls ✓).
  - WHY STUBBED: vleHeiHeZi absent (the 13-symbol vendor dialog — the
    openHeiHeZi sibling; the exec() return drives the undo-vs-keep
    choice — a fabricated stub would invent semantics).
- **THE heihezi ENTRY (28 B, confirmed)**: flag@+0, x@+4, y@+8,
  w@+12, h@+16, (?)+20, QString name@+24 — the skeleton's layout
  comment ✓ (the x/y/w/h filled by toCreateHeiHeZi, the name by the
  dialog/openHeiHeZi path).
- **THE BLACK-BOX FLOW (the 2000 family)**: setKey(2000) →
  createHeiHeZi (the claim, 8fC-era) → ... → toCreateHeiHeZi (the
  min-claim + the dialog) → openHeiHeZi (the password gate +
  deal_heihezi_data). The three stubs (toCreateHeiHeZi/openHeiHeZi +
  deal_heihezi_data) land with the vleHeiHeZi/vleInputPassword
  rounds.
- **REMAINING (VLECanvasView)**: the small stubs (setKey 252,
  procLongPress 884), then the big ones (initPopupMenu 2824,
  do_creat_dianxian 5936, deleteObject 9264, update_v 12604,
  loadOriginalImage 15512, readDataList 19644, saveDataList 48964),
  the find/move + HLS cluster, the mouse virtuals, initUI, the
  run-family. Plus the free functions + the three dialog classes
  (vleYiBiaoPan/vleBulbChoice/vleHeiHeZi/vleInputPassword) + update_t
  (myallbl) + the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gd. procLongPress IMPLEMENTED (8fp — the long-press menu handler — the 9-case jump table) + the initPopupMenu/deleteObject STUBS + the need_redo global (opie-vendor 60f96e577)
- **8fp (opie-vendor 60f96e577)**: vlecanvasview.cpp/.h. Gate green.
  procLongPress + initPopupMenu + deleteObject present.
- **procLongPress (@0x547680, 884 B — REAL)**: adjustObject(adjust_key)
  (the direct member call — the signal emit with the current key) →
  initPopupMenu() [STUB — the menu at this+208] → **the +600 BYTE = 0**
  (((char*)m_coords576)[24]) → QPoint pt(raw584+10, raw588+20) (the
  touch point + the offsets) → id = ((QPopupMenu*)m_ptr208)->exec(pt,
  0) → if (id >= 9) return → the gp-relative JUMP TABLE at de+8460
  @0x5D210C (the 9 entries read programmatically):
  - ID 0 → stop(); deleteObject() [STUB]; run()
  - ID 1 → repairObject() (8fD REAL)
  - ID 2 → procObjectAttribute() [STUB]
  - ID 3 → **THE newProject-TAIL CLONE** (8fk's tail inline: jon read
    BEFORE auto_make_dotxy; dianxian_lian1=0; creat_key=0;
    auto_make_dotxy(); dianxian[jon]+816=0; m_original.resize(0,0);
    redraw()) — the tail is SHARED between newProject and the menu's
    ID 3.
  - ID 4 → fact_two_obj[jon]+16 = 0; need_redo=1; redraw(); m_bgFlag=1
  - ID 5 → fact_ddszkg[jon]+20 = 1; need_redo=1; redraw(); m_bgFlag=1
  - ID 6 → fact_ddszkg[jon]+20 = 2; need_redo=1; redraw(); m_bgFlag=1
  - ID 7 → the adjust_key sub-switch: ==7 → fact_two_obj[jon]+16=1;
    ==71 → fact_ddszkg[jon]+20=0; then need_redo=1; redraw(); m_bgFlag=1
  - ID 8 → turnObject() (8fj REAL)
- **THE NEW GLOBAL: need_redo @0x6484CC** ([gp-31264]) — the
  redraw-request flag (the case tails set 1; the store is redraw's
  DELAY SLOT in the ID 4/5/6 paths, before the call in ID 7's).
- **THE STUBS ADDED**: initPopupMenu (@0x528D2C, 2824 B — the menu
  builder; the menu object lands at this+208 = m_ptr208 — the
  QPopupMenu* type confirmed by the exec call) + deleteObject
  (@0x545250, 9264 B) — name-matched (the VLEDraw::redraw 8fl
  precedent).
- **THE NEGATIVE-ID QUIRK (documented, NOT reproduced)**: the table's
  indices -1/-2 (0x5D2108/0x5D2104) hold gp-relative offsets to
  **0x543240** and index -3 to **0x5423E0** — BOTH INSIDE update_v
  (@0x542114, 12604 B): the vendor's switch REACHES INTO update_v's
  code for negative ids (the exec() cancel path — the linker emitted
  those entries for a reason). Unreproducible without the update_v
  decode (a mid-function jump); the C++ default falls through to the
  return. **THE update_v ROUND MUST REVISIT** (the switch's shared
  code paths).
- **THE ADJUST_KEY × MENU-ID INTERACTION (ID 7)**: the menu item 7's
  action depends on adjust_key (7 → the fact_two_obj +16 = 1; 71 → the
  fact_ddszkg +20 = 0) — the +16/+20 fields are the per-array STATE
  fields (the create* family's +16 = 0/1; fact_ddszkg's +20 = the
  haveAdjustedObject == 71 case's field).
- **HOUSEKEEPING**: fact_ddszkg's decl MOVED UP to the globals area
  (8fa's precedent — procLongPress needs it above); the judge_name
  block's comment adjusted — **ALL SIX scan arrays now in the globals
  area**.
- **REMAINING (VLECanvasView)**: setKey 252 (the partial — the -1-path
  stride math), then the big ones (do_creat_dianxian 5936,
  deleteObject 9264 [stub added], update_v 12604 [THE negative-ID
  target], loadOriginalImage 15512, readDataList 19644, saveDataList
  48964, initPopupMenu 2824 [stub added]), the find/move + HLS
  cluster, the mouse virtuals, initUI, doing, the run-family. Plus
  the free functions + the dialog classes (vleYiBiaoPan/vleBulbChoice/
  vleHeiHeZi/vleInputPassword) + update_t (myallbl) + the 2 blocked
  create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38ge. setKey IMPLEMENTED (8fq — the 252 B key setter — the qDebug mid-string quirk + the -1-path wire cleanup) + THE "DEAD LOAD" CORRECTION (opie-vendor baaeb322c)
- **8fq (opie-vendor baaeb322c)**: vlecanvasview.cpp/.h. Gate green.
- **setKey (@0x526a9c, 252 B — REAL)**:
  - qDebug(**"ick: %d"**, key) — THE MID-STRING QUIRK: the format
    pointer = de+4072 @0x5D0FE8 — a pointer INTO the "cAick: %d"
    string @0x5D0FE6 (transcribed literally — the vendor prints
    "ick: N").
  - if (key == creat_key) return.
  - **THE "DEAD LOAD" CORRECTION**: the QPixmap::resize(this+188, 0,
    0) setup @0x526aec-afc is **NOT dead — it is the -1 PATH's
    resize call** (the earlier partial-decode note was wrong: the
    main path skips it, the -1 path CALLS it via the t9 loaded at
    0x526aec, jalr @0x526b54). THE LESSON: a setup block with no
    visible call nearby may serve a LATER branch — check the whole
    function before declaring dead.
  - **THE -1 PATH** (creat_key == -1 — the "no object claimed"
    sentinel, from toCreateObject/repairObject's -1 stores): jon =
    just_obj_no; dianxian_lian1 = 0; dianxian[jon*848+816] = 0 (the
    +816 field — **THE SAME wire cleanup as newProject's tail and
    procLongPress's ID 3 — the trio confirmed**: the cleanup appears
    in 3 places now); m_original.resize(0,0); creat_key = 0 (the
    machine's INTERMEDIATE store — the resize jalr's delay slot);
    auto_make_dotxy() [STUB]; redraw(); creat_key = key (the FINAL
    store — the b's delay slot); return.
  - THE MAIN PATH: creat_key = key; return.
  - qDebug's declaration: **qglobal.h:589** (Q_EXPORT void
    qDebug(const char*, ...)) — no extra include needed (every Qt TU
    has qglobal.h).
- **THE WIRE-CLEANUP TRIO (the +816 field)**: setKey(-1) /
  newProject-tail (8fk) / procLongPress-ID-3 (8fp) all do:
  dianxian_lian1 = 0; auto_make_dotxy(); dianxian[jon*848+816] = 0
  (+ m_original.resize(0,0) in two of three). The +816 (e[204]) is
  the wire's THIRD marker field (+4/+820/+824 are do_found_lian2's;
  +8/+12 are the endpoints).
- **REMAINING (VLECanvasView)**: doing 932 (§38eg HLS caller),
  initUI 1136 (partial), the mouse virtuals (624/696/1764),
  initPopupMenu 2824 [stub], do_creat_dianxian 5936, deleteObject
  9264 [stub], update_v 12604 [THE negative-ID target],
  loadOriginalImage 15512, readDataList 19644, saveDataList 48964,
  the find/move + HLS cluster. Plus the free functions (auto_make_
  dotxy 348, make_fact_two_obj_pici 360, free_all_data 284,
  new_all_data 2976, the turn pair, deal_heihezi_data 232,
  VLEDraw::redraw 688, dingyibl 91592) + the dialog classes +
  update_t (myallbl) + the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gf. make_fact_two_obj_pic REAL (8fr — THE MANGLED-NAME CORRECTION — the 8fe rule applies AGAIN) + makeFactImageTurn REAL + 3 new stubs + the 9 call-site fixes (opie-vendor cd6ba5e59)
- **8fr (opie-vendor cd6ba5e59)**: vlecanvasview.cpp. Gate green.
  _Z21make_fact_two_obj_pici (= make_fact_two_obj_pic(int)) + the 4
  image functions present — ALL exact vendor matches (c++filt-verified).
- **THE MANGLED-NAME CORRECTION**: **_Z21make_fact_two_obj_pici = the
  21-char name "make_fact_two_obj_pic" + the int param "i"** — the
  8fE/8fS-era "VOID(void) / dead-setup" reading was the SAME misparse
  as 8fe's first attempt (the trailing "i" is the PARAMETER, not the
  name). The create*-family's delay-slot `move a0,s4` and
  changePictureOrSymbol's `move a0,s0` are **LIVE** — the function
  uses the index (bmp[i], fact_two_obj[i], the table dispatch on
  fact_two_obj[i]+4). THE RULE (now twice-confirmed): **for _ZNN<name>
  <params>, count NN for the name — a trailing i/b/s is usually a
  PARAM**; c++filt the vendor's mangled name BEFORE naming the C++
  function.
- **make_fact_two_obj_pic(int) REAL (@0x590AF4, 360 B)**: if (!bmp[i])
  bmp[i] = new QImage; loadFactImage(i) [STUB]; type =
  fact_two_obj[i]+4; if (type < 83) → the gp-relative JUMP TABLE at
  de+12004 @0x5D2EF4 (read programmatically): the 11 types {2,9,10,
  17,18,19,20,21,57,58,78} → if (show_sign == 1)
  makeFactImageSymbol(i) [STUB]; the other 68 → the tail
  makeFactImageTurn(i); **types 79/80/81/82 → 0x5932D8/0x592848/
  0x59E5D0 — ALL INSIDE dingyibl** (its default path @+0xAEC, its
  case-0 block @+0x5C, an internal block @+0xBDE4 — the vendor's table
  REUSES dingyibl's dispatch blocks for these types; NOT reproduced —
  dingyibl stubbed + no current create* writes 79-82 + gate-inert);
  type >= 83 → the tail makeFactImageTurn(i).
- **makeFactImageTurn(int) REAL (@0x590A2C, 200 B)**: e =
  &fact_two_obj[i]; type = e[1]; **state = e[2] (+8 — THE ROTATION
  STATE, the turnObject 1→3→5→7 cycle field)**; type 22/24 → if
  (state == 3): turn_90 + turn_180 + turn_90 (THE TRIPLE — the
  turnObject PATH A default's shape); else return. Other types → the
  TAIL makeFactImageTurn2(i, false).
- **3 NEW STUBS**: loadFactImage(int) @0x58DC40 (2044 B — the image
  loader), makeFactImageSymbol(int) @0x58E43C (6880 B), makeFactImageTurn2(int,bool)
  @0x590830 (508 B) — name-matched (the 8fl precedent). The IMAGE
  FAMILY now stubbed: loadFactImage, makeFactImageSymbol,
  makeFactImageTurn, makeFactImageTurn2, makeFactImageTurn_90/180
  (the 8fj stubs), makeFunGraphBitmap, VLEDraw::redraw — the image/
  resource round's target list.
- **THE 9 CALL-SITE FIXES**: the 7 create*-family sites +
  changePictureOrSymbol + the 1 multi-line-comment site — all now
  `make_fact_two_obj_pic(i)` with the CORRECTION comments.
- **THE SLOT**: [gp-21516] = slot 0x6472D4 → 0x7656E4 = show_sign ✓.
- **THE DINGYIBL STRUCTURE (for the dingyibl round)**: dingyibl itself
  is a **63-entry gp-relative jump-table dispatcher** (the table @
  de+12336 = 0x5D3030; a1 < 63 → the table, else the default path @
  0x5932D8; a3 = a0 saved) — and pici's types 79-82 tail-call INTO
  its blocks. The 91 KB "monster" is a switch-machine + a huge
  per-case body; the dingyibl round should decode the table first.
- **REMAINING (VLECanvasView)**: doing 932 (§38eg HLS caller),
  initUI 1136 (partial), the mouse virtuals (624/696/1764),
  initPopupMenu 2824 [stub], do_creat_dianxian 5936, deleteObject
  9264 [stub], update_v 12604 [THE negative-ID + pici-79-82 target],
  loadOriginalImage 15512, readDataList 19644, saveDataList 48964,
  the find/move + HLS cluster. Plus the free functions (auto_make_
  dotxy 348, free_all_data 284, new_all_data 2976, deal_heihezi_data
  232, VLEDraw::redraw 688, dingyibl 91592) + the image family +
  the dialog classes + update_t (myallbl) + the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gg. auto_make_dotxy IMPLEMENTED (8fg — the dot symmetry generator — the flag-ends-scan walk + the type 22/24 copy block + the 3-iteration negu cascade) (opie-vendor 0a3adf29f)
- **8fg (opie-vendor 0a3adf29f)**: vlecanvasview.cpp. Gate green.
  _Z15auto_make_dotxyv present (the 15-char name + void ✓).
- **auto_make_dotxy (@0x5C5998, 348 B — REAL)**:
  - THE WALK: fact_two_obj from entry 0; **the flag (+8) == 0 ENDS THE
    SCAN** (the contiguous-claim assumption — the first FREE entry =
    the end of the used region → epilogue). Per entry: type = +4.
  - type 22/24 (the GDCZ/XDCZ battery packs) → **THE SPECIAL BLOCK**
    (the PURE copies — no negation; the 8 sources read BEFORE the
    writes): +56=+104, +60=+44, +120=+40, +124=+108, +64=+112,
    +68=+52, +128=+48, +132=+116.
  - type 4/5/52 → SKIP (the (type-4) <u 2 test + the == 52 test).
  - else → **THE NEGU CASCADE**: 3 iterations of 16-byte chunks (base =
    entry+44+16c; the machine's t4 = 2→8 loop); per iteration the 8
    fields load FIRST, then: base+12 = base; base+16 = -(base-4);
    base+76 = base+64; base+80 = -(base+60); base+20 = base+8;
    base+24 = -(base+4); base+84 = base+72; base+88 = -(base+68).
    **THE ITERATIONS CHAIN** (iteration 2's reads include iteration
    1's writes — the cascade feeds +72..+100/+136..+164 from
    +56..+132). The generator builds the symmetric dot positions for
    the wire geometry.
  - THE CALLERS (all REAL/documented now): turnObject (both paths),
    newProject's tail (8fk), procLongPress's ID 3 (8fp), setKey's -1
    path (8fq), toCreateObject's doing-path (8fD).
- **THE HOUSEKEEPING**: the stub's old location (pre-globals) couldn't
  reference fact_two_obj — the REAL implementation lives in the
  post-globals block; the old site carries a pointer comment (the
  make_fact_two_obj_pic 8fr pattern).
- **REMAINING (VLECanvasView)**: doing 932 (§38eg HLS caller),
  initUI 1136 (partial), the mouse virtuals (624/696/1764),
  initPopupMenu 2824 [stub], do_creat_dianxian 5936, deleteObject
  9264 [stub], update_v 12604, loadOriginalImage 15512, readDataList
  19644, saveDataList 48964, the find/move + HLS cluster. Plus the
  free functions (free_all_data 284, deal_heihezi_data 232, new_all_
  data 2976, VLEDraw::redraw 688, dingyibl 91592) + the image family
  (loadFactImage 2044, makeFactImageSymbol 6880, the turn pair,
  makeFactImageTurn2 508) + the dialog classes + update_t (myallbl)
  + the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gh. free_all_data IMPLEMENTED (8fs — the image cleanup — the fun_graph_map 10-slot loop + the fused bmp/pic 200-loop) (opie-vendor 123fda90c)
- **8fs (opie-vendor 123fda90c)**: vlecanvasview.cpp. Gate green.
  _Z13free_all_datav present.
- **free_all_data (@0x58D420, 284 B — REAL)**: TWO free loops.
  - LOOP 1: the 10 **fun_graph_map** slots ([gp-31260] = slot 0x644CC4
    → 0x6488E0 — 40 B = 10 ptrs ✓): for i in 0..9: if (fun_graph_map[i])
    → ~QImage + operator delete + slot = 0.
  - LOOP 2 (**FUSED**): **bmp_fact_two_obj[200]** ([gp-23524] →
    0x6485C0, the 800-B end) AND **pic[200]** (the 16-B stride —
    [gp-21540] → 0x648934, s2 += 16/iter): for i in 0..199: if (bmp[i])
    → ~QImage + delete + bmp[i] = 0; THEN if (pic[i]+0) → ~QImage +
    delete + pic[i]+0 = 0 (the pic entry's +0 field — the QImage* —
    freed; the +12 field untouched here — saveToFile's domain).
  - The delete = ~QImage(s0) then operator delete(s0) — the C++ delete
    does both. D1 + newProject call this (newProject's REAL 8fC/8fk
    head now calls a REAL cleanup).
- **THE SLOT**: [gp-31260] → fun_graph_map @0x6488E0 (40 B); the
  [gp-21540] → pic resolution re-confirms §38ga's.
- **REMAINING (VLECanvasView)**: doing 932 (§38eg HLS caller),
  initUI 1136 (partial), the mouse virtuals (624/696/1764),
  initPopupMenu 2824 [stub], do_creat_dianxian 5936, deleteObject
  9264 [stub], update_v 12604, loadOriginalImage 15512, readDataList
  19644, saveDataList 48964, the find/move + HLS cluster. Plus the
  free functions (deal_heihezi_data 232, new_all_data 2976,
  VLEDraw::redraw 688, dingyibl 91592) + the image family + the
  dialog classes + update_t (myallbl) + the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gi. deal_heihezi_data IMPLEMENTED (8ft — the black-box data compaction — the first-hole scan + the shift-down cascade) (opie-vendor 33083fa8f)
- **8ft (opie-vendor 33083fa8f)**: vlecanvasview.cpp. Gate green.
  _Z17deal_heihezi_datav present (the 17-char name + void ✓).
- **deal_heihezi_data (@0x5C5CBC, 232 B — REAL; NEW in the skeleton —
  it was only mentioned in the openHeiHeZi comment)**: called by
  openHeiHeZi after it clears a deleted heihezi's flag.
  - (1) THE SCAN — walk the 100 heihezi entries (28-B stride) for the
    FIRST FREE slot (flag @+0 == 0); i == 100 (all full) → return (no
    compaction); the free slot at i >= 99 → return (the slti 99 gate —
    a hole too late to compact).
  - (2) THE COMPACTION — shift every entry from the hole up to slot 98
    DOWN by one (dst = e_k, src = e_k+1, k = i..98): the six ints
    +0/+4/+8/+12/+16/+20 field-by-field + the +24 QString via
    QString::operator=(dst+24, src+24). The hole closes; the last
    entry's old content survives at 99 (the machine's bound).
  - THE heihezi LAYOUT (28 B): flag@+0, x@+4, y@+8, w@+12, h@+16,
    ?@+20, QString name@+24 (the +20 field's writer still unknown —
    the dialog rounds may name it).
- **THE FREE-FUNCTION SCOREBOARD**: REAL now — make_fact_two_obj_pic
  (8fr), auto_make_dotxy (8fg), free_all_data (8fs), deal_heihezi_data
  (8ft), initWeiAnBiaoJieXianZhu (8fe), initPuTongFuTeBiaoJieXianZhu
  (8fg). STUBBED — new_all_data (2976), VLEDraw::redraw (688),
  makeFactImageTurn_90/180 (8fj), makeFactImageTurn2 (508),
  loadFactImage (2044), makeFactImageSymbol (6880),
  makeFunGraphBitmap (8), dingyibl (91592).
- **REMAINING (VLECanvasView)**: doing 932 (§38eg HLS caller),
  initUI 1136 (partial), the mouse virtuals (624/696/1764),
  initPopupMenu 2824 [stub], do_creat_dianxian 5936, deleteObject
  9264 [stub], update_v 12604, loadOriginalImage 15512, readDataList
  19644, saveDataList 48964, the find/move + HLS cluster. Plus
  new_all_data 2976 + the image family + the dialog classes +
  update_t (myallbl) + the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gj. VLEDraw::redraw DECODED — COMMENT-ONLY (8fu — the drawing-family hub — the 13 Draw_* members + the +40 VLPainter) (opie-vendor daaa38dea)
- **8fu (opie-vendor daaa38dea)**: vledraw.cpp, COMMENT-ONLY. Gate green.
- **VLEDraw::redraw (@0x588FE8, 688 B)** — THE FULL MACHINE (documented
  in the stub; the VLEDraw round is a pure transcription):
  1. THE GUARD: X = [pm+12] (the QPixmapData* — the data member at
     pixmap+12, the QPaintDevice base 12 B); if (!X) return; if
     (X[4] == 0) return — X[4] = data->w (QPixmapData : QShared {
     ref@0, w@4, h@8 } — qpixmap.h:184-213) — **the isNull() guard**
     (qpixmap.h:234: !data || data->w == 0 — the paintEvent's pattern,
     §38em).
  2. painter (this+40 — the VLPainter member, C1's construction target
     @0x567dd4): begin(&pm); setFontSize(12); setPenWidth(1) (the 8eE
     REAL VLPainter methods).
  3. Draw_pic()
  4. LOOP 1 (fact_two_obj, flag@+8 walker from entry 0, i < 200,
     flag==0 breaks): type 91 → Draw_xianquan_and_citie(i); type 92 →
     Draw_qiege_and_jinshugan(i); else skip.
  5. Draw_two_obj()
  6. Draw_ddszkg(); Draw_dcjdq(); Draw_hdbzq(); Draw_3_15vbiao();
     Draw_06_3abiao() (five, in order).
  7. LOOP 2 (fact_two_obj AGAIN — s3 reused as the 200 limit): type 93
     → Draw_JLFDJ(i); 94 → Draw_ZLDDJ(i); 95 → Draw_ZLFDJ(i); else
     skip. (**The t9-SHARING trick**: the type-93 fallthrough reaches
     the shared jalr with t9 = Draw_JLFDJ loaded; the 94/95 branches
     reload t9.)
  8. Draw_zhu_shi_s(); drawDianXian(); Draw_heihezi()
  9. painter.end()
- **WHY COMMENT-ONLY**: the THIRTEEN Draw_* members + the +40 VLPainter
  — the VLEDraw round (53 symbols) reconstructs the class; redraw
  lands with it (the +40 member surgery needs the C1 construction
  decode).
- **THE TYPE↔DRAW MAP (the redraw loops + the Draw_* family)**: 91 =
  xianquan_and_citie (线圈与磁铁), 92 = qiege_and_jinshugan (切割+金属杆),
  93 = JLFDJ (交流发电机), 94 = ZLDDJ (直流电动机), 95 = ZLFDJ (直流发电
  机) — the create* types 91-95 (the 8fK-era JiuLiu family + XianQuanChiTie
  + ZhiLiuDianDongJi + ZhiLiuFaDianJi) get their image drawers HERE;
  the array families (ddszkg/dcjdq/hdbzq/3_15vbiao/06_3abiao/zhu_shi_s)
  + pic/two_obj/heihezi/dianxian get whole-array drawers.
- **THE QPixmap LAYOUT (QWS, the -DQWS build)**: QPixmap = QPaintDevice
  base (12 B) + data@12; QPixmapData : QShared { ref@0, w@4, h@8, d,
  bitfields, [QWS: id, clut, numcols, rw, rh, hasAlpha], optim };
  isNull() = !data || data->w == 0 (the header carries the np1501
  vendor patch comment).
- **REMAINING (VLECanvasView)**: doing 932 (§38eg HLS caller),
  initUI 1136 (partial), the mouse virtuals (624/696/1764),
  initPopupMenu 2824 [stub], do_creat_dianxian 5936, deleteObject
  9264 [stub], update_v 12604, loadOriginalImage 15512, readDataList
  19644, saveDataList 48964, the find/move + HLS cluster. Plus
  new_all_data 2976, makeFunGraphBitmap 8 (trivial), the image family
  (loadFactImage 2044, makeFactImageSymbol 6880, the turn pair),
  dingyibl 91592, the VLEDraw class (53 symbols), the dialog classes,
  update_t (myallbl), the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gk. doing DECODED — COMMENT-ONLY (8fw — the timer-tick save/run hub — the full machine documented; the HLS cluster + VLEProgramWnd deps) + make_fun_graph_bitmap VERIFIED NO-OP (8fv) (opie-vendor c0b5bf86d / 762c1e2af)
- **8fw (opie-vendor c0b5bf86d)**: vlecanvasview.cpp, COMMENT-ONLY.
  Gate green. **8fv (opie-vendor 762c1e2af)**: make_fun_graph_bitmap
  VERIFIED — the vendor's function IS A NO-OP (`jr ra` + nop, the param
  unused; the skeleton's empty body already matches exactly).
- **doing (@0x527DE4, 932 B)** — THE MACHINE (documented in the stub;
  the HLS round is a pure transcription). NOTE: the old "@0x526038?"
  ADDRESS GUESS WAS WRONG — the real address is 0x527DE4.
  - PRELUDE: need_redo = 0; fact_to_obj() (@0x5C5DA4, void — the a0 =
    this setup DEAD); make_dlk_link() (@0x5C80B0, 504 B);
    NK2_Write_hls() (@0x58C024, 28 B); **v1 = I (@0x7FDA50 — read
    BEFORE the call)**; NK2_HLS_fun() (@0x58C040, 1168 B); **J = v1
    (@0x7FDA54 — written AFTER)**; write_answer() (@0x5C515C, 2108 B);
    make_dlk_apart() (@0x5C7228, 176 B); redraw() (8fl REAL).
  - **THE I/J PAIR @0x7FDA50/54 sits immediately before the big a[]
    model array @0x7FDA58 — the §38eg HLS region.**
  - THE POLL LOOP: r = runcx(0) (@0x5ACE28, 3672 B — _Z5runcxi = the
    5-char name "runcx" + int; a0 = 0 via the delay slot EVERY call);
    if (r != 0) return; qDebug("runcx error" @0x5D0FF0 — COMPLETE
    string, no mid-string quirk); if (**errortype** (@0x725BA0) == 100):
    warning(this, "", tr('请先保存,当前的实验。' @0x5D0FFC — "please
    save the current experiment first"), the NULL-global quirk, 0, -1);
    return. ELSE: m_timer->stop(); e = **VLEProgramWnd::error(errorbh
    (@0x725BA4), errorhs (@0x725BA8), this)** (@0x4B1610, 200 B — the
    STATIC member of the MISSING VLEProgramWnd class); m_timer->start
    (50, false); **if (e == 0) return; else LOOP (the 0x527f48 nop
    fallthrough re-enters runcx)**.
  - **THE ERROR TRIPLE**: errortype/errorbh/errorhs — consecutive .bss
    globals @0x725BA0/A4/A8.
  - **THE GATE SAFETY**: main.cpp's gate path exits BEFORE app.exec()
    — the timer never fires behind the gate (doing is gate-inert even
    when REAL).
  - WHY STUBBED: the SEVEN free functions (the HLS cluster — §38eg) +
    VLEProgramWnd::error (the missing window class — initMetaObject/
    loadData/procAddClicked/procCancelClicked et al.) + the FIVE
    globals (I/J/errortype/errorbh/errorhs). The HLS round
    reconstructs them together.
- **THE FREE-FUNCTION SCOREBOARD (updated)**: REAL now —
  make_fact_two_obj_pic, auto_make_dotxy, free_all_data,
  deal_heihezi_data, initWeiAnBiaoJieXianZhu,
  initPuTongFuTeBiaoJieXianZhu, make_fun_graph_bitmap (NO-OP — trivially
  exact). STUBBED — new_all_data (2976), VLEDraw::redraw (688,
  documented 8fu), makeFactImageTurn_90/180, makeFactImageTurn2 (508),
  loadFactImage (2044), makeFactImageSymbol (6880), dingyibl (91592).
  NOT YET DECLARED — fact_to_obj (176? @0x5C5DA4), make_dlk_link (504),
  NK2_Write_hls (28), NK2_HLS_fun (1168), write_answer (2108),
  make_dlk_apart (176), runcx (3672) — the HLS cluster (doing's deps).
- **REMAINING (VLECanvasView)**: initUI 1136 (partial), the mouse
  virtuals (624/696/1764), initPopupMenu 2824 [stub], do_creat_dianxian
  5936, deleteObject 9264 [stub], update_v 12604, loadOriginalImage
  15512, readDataList 19644, saveDataList 48964, the find/move + HLS
  cluster. Plus new_all_data + the image family + the VLEDraw class +
  the dialog classes + update_t (myallbl) + the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gl. initPopupMenu REAL (8fx — the long-press menu builder — m_ptr208 NAMED = the QPopupMenu* — the QWidget::fnt(+104) discovery — the 84-entry table resolved to TWO targets) (opie-vendor ac175940b)
- **8fx (opie-vendor ac175940b)**: vlecanvasview.cpp/.h, **REAL**. Gate green.
- **initPopupMenu (@0x528D2C, 2824 B)** — THE LONG-PRESS MENU BUILDER
  (procLongPress's ID-dispatch target):
  1. **m_ptr208 (+208) NAMED: the QPopupMenu*** — 244 B (operator
     new(244) → QPopupMenu::QPopupMenu(X, this, 0) — parent = the
     canvas, name = 0). Creation also **setFont(font())** — the
     double-call @0x529324-529350: **the first "jalr s1" was a MISREAD
     — 0x0320F809 = jalr t9 = the QFont copy-ctor from this+104 =
     QWidget::fnt** (the base's OWN font field — qwidget.h private
     `QFont fnt;`; the inline font() @qwidget.h:732); the second jalr
     t9 (t9 = s1 = [vptr+92]) = the **virtual QPopupMenu::setFont**
     (QWidget::setFont IS virtual @qwidget.h:240; the vendor lib's
     OLD-ABI vtable has D1 @ _ZTV+8 — NO typeinfo slot — so slot
     23-from-D1 = setFont @0x52F84C in libqte's .data.rel.ro
     relocations). **THE RULE: the vptr+92 slot = the virtual setFont
     — and the 0x0320F809 jalr-t9-vs-jalr-s1 misread is banned:
     ALWAYS decode the rs field (bits 25-21) before naming the
     register.**
  2. **QPopupMenu : public QFrame, public QMenuData**
     (qpopupmenu.h:49) — the **QMenuData SECONDARY BASE at +188**
     (the vendor lib's _ZThn188_N10QPopupMenuD1Ev thunks confirm);
     qpopupmenu.h REDECLARES NO insertItem → menu->insertItem
     resolves straight to **QMenuData::insertItem(QString const&,
     int id, int index)** (qmenudata.h:173) — the vendor's direct
     _ZN9QMenuData calls with a0 = X+188 match the C++ exactly.
     clear() likewise (QMenuData::clear @X+188).
  3. **THE DISPATCH** (hand-written chain @0x528D78, in order):
     a. **dianxian_lian1 == 1 → [取消(3)] → return** (the wire-mode).
     b. **adjust_key == 2000 → [打开盒子(0)] → return** (HeiHeZi).
     c. **== 7**: e = &fact_two_obj[just_obj_no] (312 stride);
        **e[4] (+16) == 1 → 闭合(4) else 打开(7)**; then table[7] →
        翻转(8). Items: [打开|闭合, 翻转, 删除].
     d. **== 71**: e = &fact_ddszkg[just_obj_no] (104 stride);
        **v = e[5] (+20)**: 0 → 向左闭合(5)+向右闭合(6); 1 → 打开(7)+
        向右闭合(6); else → 打开(7)+向左闭合(5); then table[71] →
        删除(0).
     e. **(unsigned) < 84 → THE 84-ENTRY TABLE @0x5D1D40** (gp-relative
        offsets — the procLongPress pattern): **ONLY TWO TARGETS** —
        翻转(8) ×16 for {1,2,6,7,8,13,14,21,22,23,24,25,61,62,82,83},
        删除(0) ×68. (table[7] = 翻转 — reached ONLY via the
        post-item re-dispatch; the hand-written ==7 wins at entry.)
     f. else (≥84) → 删除(0).
  4. **THE RE-DISPATCH** (@0x528DBC — the TABLE-only path, no
     hand-written chain): after c/d the flow re-enters it → 7 gets
     翻转, 71 gets 删除.
  5. **THE SHARED TAIL** (post-删除, @0x528E28/0x528F64/0x528FF8):
     ==6||==8 → 修复(1); then **<86 (SIGNED)**: ==7 → return (no
     属性); <8: **!= -1 → 属性(2)**, -1 → return ([删除] only — the
     dead "li v0,54" @0x528F24 quirk); (8..85) → 属性. **≥86**:
     ==2000 (DEFENSIVE DEAD — entry catches it) / **4000 / 94 →
     return ([删除] only)**; else 属性(2). Dead branches documented:
     "beq v1,v0" @0x52946C (k==0 while k≥8 — never taken), "slti 82"
     @0x528E50 (result unused).
  6. **THE QString DANCE**: every insertItem(tr(...)) — tr's temp
     (ref 1) → insertItem refs (→2) → ~QString (→1 ≠ 0 → the bnez
     keep-branch); the refcount-0 branches = the compiler's full
     inlined ~QString (QStringData::deleteSelf + the null-data
     compare — @[gp-24332] → **0x0** = the shared-null guard). The
     C++ statement form reproduces it exactly.
- **THE TEN GBK LABELS**: 取消 @0x5CDD28 / 删除 @0x5CEC94 / 属性
  @0x5CDF2C / 打开 @0x5D0E24 / 修复 @0x5D0E54 / 翻转 @0x5D0ECC /
  打开盒子 @0x5D1028 / 向左闭合 @0x5D1034 / 向右闭合 @0x5D1040 /
  **闭合 @0x5D1044 = THE TAIL of 向右闭合** (the string-sharing
  quirk — transcribed as its own literal).
- **THE PER-TYPE MENU CONTRACT** (in the stub comment): 取消-mode
  [取消]; 2000 [打开盒子]; 7 [打开|闭合,翻转,删除]; 71 [two-state
  items,删除]; flip-table [翻转,删除](+修复+属性 for 6/8); other<84
  [删除,属性]; -1 [删除]; 84/85 [删除,属性]; 94/4000 [删除]; other
  ≥86 [删除,属性].
- **GATE SAFETY**: called only from procLongPress (event-driven) —
  the gate exits before app.exec(); inert.
- **THE SLOT MAP (this round)**: [gp-32036] → 0x648378 dianxian_lian1;
  [gp-29680] → 0x7656EC adjust_key; [gp-26912] → 0x7656F4 just_obj_no;
  [gp-29872] → 0x7677C8 fact_two_obj; [gp-27692] → 0x776B88
  fact_ddszkg; [gp-24332] → 0x0 (the null-QStringData compare base).
- **REMAINING (VLECanvasView)**: initUI 1136 (partial — NOW: +208 =
  the QPopupMenu* confirmed; +204/+520 TBD), the mouse virtuals
  (624/696/1764), do_creat_dianxian 5936, deleteObject 9264, update_v
  12604, loadOriginalImage 15512, readDataList 19644, saveDataList
  48964, the find/move + HLS cluster, procObjectAttribute. Plus
  new_all_data 2976, the image family, dingyibl 91592, the VLEDraw
  class (53 symbols), the dialog classes, update_t (myallbl), the 2
  blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gm. new_all_data DECODED — COMMENT-ONLY (8fy — the full 13-step reset machine) + initPuTongAnPeiBiaoJieXianZhu REAL + **MYALLBL'S IDENTITY RESOLVED = allbl** + the DEAD OPIEDIR cluster (opie-vendor d9610f2c2)
- **8fy (opie-vendor d9610f2c2)**: vlecanvasview.cpp. Gate green.
- **new_all_data (@0x5912D4, 2976 B)** — THE FULL RESET (the stub
  comment is the transcription blueprint). The 13 steps:
  0. creat_key = 0; jie_dot_no = 0.
  1. heihezi (@0x7656F8, 100×28): flag = 0; QString@+24 = ""
     (@0x5CF380 = de−3200).
  2. **THE NOTE ARRAY (@0x7661E8, 100×56)** — vleNoteEdit's
     createData (@0x49DA40)/saveData (@0x49E72C)/C1 (@0x49F85C) are
     the other users: rec[0] = 0; rec[52] = 0; **the rec[48] list =
     a 12-B header {count@0, list@4, QString@8} over an intrusive
     CIRCULAR node list {next@0, prev@4, QString@8}** — count != 1 →
     SPECIAL rebuild (node0' = {self,self,shared-null-QData ref++}
     via the [gp−24332] holder — **0 IN THE FILE, runtime-initialized
     — or QString::makeSharedNull**); count == 1 → FREE (the header's
     QString nulled WITHOUT a dance — quirk; per node: the inlined
     ~QString release + operator delete; node0 = {self,self} reset).
     rec[48] == 0 → the vendor DEREFERENCES NULL (the vleNoteEdit
     side must initialize first — transcribe as-is).
  3. fact_two_obj: name = ""; zero +4..+16, +28..+36, +232..+308 —
     **the gaps +20/+24 and +40..+228 SURVIVE** (partial reset).
  4. dianxian (500×848): name = ""; **+4 = the float word 0xFF323296
     (−2.3686524e38 — the dirty-word sentinel)**; +8..+12 = 0; the
     100 (x,y) pairs +16..+815 = 0; +816/+820/+824 = 0 (the 847+1
     strength-reduced 848 stride).
  5. fact_ddszkg: zeros + the defaults (+28=−24, +32=4, +44=13,
     +60=23, +64=4).
  6. fact_dcjdq: zeros + defaults (+44=−17, +48=12, +56=−5, +60=12,
     +72=19, +76=−2, +84=19, +88=6).
  7. fact_hdbzq — **SHOW_SIGN-CONDITIONAL** (g = show_sign @0x7656E4
     via the double-deref [gp−21516]): g==0 → rec[156] NOT zeroed +
     constants (−15,7,14,7 @ +132/+136/+148/+152); g==1 → rec[156]=0
     + (−31,3,31,3); else → rec[156]=0, NO constants.
  8. fact_3_15vbiao: the zeros (**+44/+48/+80 NOT zeroed —
     JieXianZhu's fields**) + the quad (0x00000000, 0x408EF000 =
     4.466796875, 0x00000000, 0x40AF4000 = 5.4765625) @0x5D29C8..D4
     + initPuTongFuTeBiaoJieXianZhu(i).
  9. fact_06_3abiao: same zeros + the quad (0x9999999A, 0x3F999999 —
     **the double-0.1-pattern dirty words (the high ≠ 0.1's true
     0x3FB99999!)**, 0xB68C2CD6, 0xBF28CF71) +
     initPuTongAnPeiBiaoJieXianZhu(i) (**the else path always wins —
     +32 just zeroed**).
 10. anon40000 (@0x7E3E68, 500×80 — **found_first_jiei's array**, 31
     refs): zeros +0, +8..+76 — **+4 SKIPPED** (the quirk).
 11. **allbl::clear(&myallbl)** — **MYALLBL'S IDENTITY RESOLVED: the
     allbl CLASS** (@0x6498F0 = 680036 B; ctor @0x58A0A4 2452 / dtor
     @0x58B3CC 1812 / clear @0x589724 620 / deletebl(int) @0x5894C8
     396 / nametoindex(QString const&) @0x589654 208 — **the
     update_t blocker's object, now NAMED**). + **allcx::
     clearmyallcx(&myallcx) DECODED** (@0x5893A0, 48 B: [0] = 0;
     110 strided zeros @+4 step 2016; [8] = 3 — myallcx @0x6EF934 =
     221764 B = 110×2016+4). (Also: **myallcaltree @0x725BB0
     260008 B** — untouched here.)
 12. fun_graph (10×384): **the flag==1 branch is POINTLESS** (the
     beq@0x591D74 → b@0x591924 lands on the same path; the
     sw zero,0(s8) @0x591D78 DEAD — s8 = the [gp−31260]→0x6488E0
     40-B object, += 4/iter, never read). Floats: f4 = 0x054FD1AC
     (9.7716e-36), f5 = 0x3F818B81 (1.0120698) — dirty; f6 = 30.0,
     f0 = −60.0, f2 = 60.0 — clean. The layout: +0..+28 floats,
     +32 = −1, +36 = 0, +40 = 0xFF000000, the bytes +44/45/52/60 =
     1, +64 = 2, +68 = 0, +84 = 2; **rec[48] = tr('网格'), rec[56] =
     tr('标尺')** (QObject::tr — the FREE-function tr!); ×5:
     rec[88+4k] = red, rec[108+4k] = 1, **rec[128+4k] = tr('无变量')**,
     rec[168+4k] = 0, rec[192/196/232/236+8k] = 0, rec[272+4k] = 0,
     rec[296/300/336/340+8k] = 0; +376/+380 (the double accumulator)
     = 0.
 13. bmp_fact_two_obj (200×4) + pic (200×16): all zeroed.
- **THE DEAD CLUSTER** (inside the objdump range [0x5912D4,0x592168)
  but SEPARATE functions — no symbols): **@0x591E74** (static):
  f(a0,a1) — runs ONLY for (0,0xffff) (the (1,1) combo returns):
  QString@+23448 of the object at [gp−32656]→0x6447B0 = **0 IN THE
  FILE** (never initialized → NULL-deref if called) ←
  **getenv("OPIEDIR" @0x5CB434) + fromLatin1('/pics/np1000/nk2pub/'
  @0x5CB43C)** via operator+= — DEAD. **@0x592128/@0x592148**: the
  trampolines jr [[gp−32660]→0x590000]+0x1E74 presetting
  (0,0xffff)/(1,0xffff) — never referenced. (The next real symbol:
  str_bl_to_str @0x592168.)
- **initPuTongAnPeiBiaoJieXianZhu REAL** (@0x58BF04, 132 B): the FuTe
  mirror (verified instruction-for-instruction) with the ammeter's
  OWN constants — (+68,+80) = (16,3)/(−18,−4) vs FuTe's (3,16)/(−3,
  −18) — **the per-component-literal rule AGAIN** (the sibling
  functions are NOT copy-paste).
- **WHY COMMENT-ONLY (new_all_data)**: the allbl/allcx classes
  (missing placeholders await the round), the L2 manual-refcount
  dance (the QStringData internals + the runtime-initialized
  [gp−24332] holder + makeSharedNull), the vleNoteEdit node types.
  Gate safety: both call sites event-driven (the skeleton's lines
  @645/@3531).
- **THE SLOT MAP (this round)**: [gp−24232]→0x7656F8 heihezi;
  [gp−32236]→0x7661E8 note array; [gp−28396]→creat_key; [gp−31772]→
  jie_dot_no; [gp−21532]→dianxian; [gp−27356]→fact_dcjdq; [gp−21516]
  →show_sign; [gp−31480]→fact_hdbzq; [gp−28992]→fact_3_15vbiao;
  [gp−22064]→fact_06_3abiao; [gp−20036]→anon40000; [gp−27840]→
  myallbl; [gp−29448]→myallcx; [gp−25260]→fun_graph; [gp−23524]→
  bmp_fact_two_obj; [gp−21540]→pic; [gp−31260]→0x6488E0 (40 B —
  dead); [gp−24332]→0x0 (the runtime-initialized null-data holder).
- **REMAINING (VLECanvasView)**: initUI 1136 (the +208 = QPopupMenu*
  known; +204/+520 TBD), the mouse virtuals, do_creat_dianxian 5936,
  deleteObject 9264, update_v 12604, loadOriginalImage 15512,
  readDataList 19644, saveDataList 48964, the find/move + HLS
  cluster, procObjectAttribute. Plus the new_all_data REAL (needs
  allbl/allcx placeholders + the L2 dance), the image family,
  dingyibl, the VLEDraw class, the dialog classes, update_t
  (**myallbl = allbl — NAMED now; the class itself still missing**),
  the 2 blocked create*, vleNoteEdit (the createZhuShi blocker —
  its data format now KNOWN via the L2 analysis).
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gn. initUI REAL (8fz — the construction tail COMPLETE — m_ptr204 NAMED = QTimer* — **THE '1'/'2' CONNECT-STRING CONVENTION DISCOVERED** — the constructor runs new_all_data TWICE) (opie-vendor d1387f19e)
- **8fz (opie-vendor d1387f19e)**: vlecanvasview.cpp/.h, vledraw.h/.cpp.
  Gate green. **C1's chain is now COMPLETE** (C1 REAL → initUI REAL).
- **initUI (@0x559208, 1136 B)** — THE MACHINE:
  1. setFixedSize(320, 214).
  2. new_all_data() (the 8fy full reset).
  3. **objdir = objdir_base + "obj/"** — the two .bss QString globals:
     **objdir_base @0x648498** (EMPTY at startup — NO writer found;
     read by vleXiangLabel::vlDrawBianZuXiang + vleYiBiao::C1 +
     vleYiBiaoPan::choiceType — the dialog classes) and **objdir
     @0x6483B0** (loadOriginalImage's object-dir prefix — the
     0x5549EC+ region reads it). 'obj/' @0x5CE1A8.
  4. **show_sign = 0** — the 0x559368 DELAY-SLOT HOIST (the compiler
     put the [gp-21516]→0x7656E4 store in the QFont copy-ctor's delay
     slot; the source had it here — AFTER new_all_data: **the reset
     reads the OLD show_sign** for the hdbzq three-way (8fy step 7),
     THEN it's zeroed).
  5. QFont f = font() (the fnt@+104 copy — the initPopupMenu pattern);
     setPointSize(12); setFont(f) (the virtual [vptr+92]).
  6. **m_ptr204 = new QTimer(this, 0)** — the operator new(44) —
     **m_ptr204 NAMED: the QTimer*** (the procTiming source);
     connect(m_ptr204, '2timeout()' @0x5CCF48, this,
     '1procLongPress()' @0x5D1AEC).
  7. **m_timer = new QTimer(this, 0)**; connect(m_timer, '2timeout()',
     this, **'1procTiming()' @0x5D1B00**) — **procTiming @0x558648
     (3008 B) — NEW STUB** (the moc table entry the connect needs;
     VLEVarbCurve has its OWN 28-B procTiming @0x4B8F98 — different
     class).
  8. connect(&m_draw (+216), **'2doing()' @0x5D1B10**, this,
     '1doing()' @0x5D1B1C) — **VLEDraw's doing() signal** (the
     vendor's VLEDraw::doing @0x5C3C88, 32 B — the moc emitter
     trampoline tail-calling the activate with '2doing()').
  9. **setBackgroundMode(NoBackground)** — the [vptr+76] slot-19
     virtual call (a1 = 2 — the qwidget.h:213 enum: FixedColor=0,
     FixedPixmap=1, **NoBackground=2**).
  10. newProject() (the 8fC/8fk REAL — **which itself calls
      new_all_data → THE RESET RUNS TWICE AT CONSTRUCTION**).
  11. QTimer::singleShot(50, this, '1loadOriginalImage()' @0x5D1B28)
      (a0 = 50 via the delay slot).
- **THE CONNECT-STRING CONVENTION (THE DISCOVERY)**: the vendor's
  libqte uses **'1slot()'/'2signal()' PREFIXED strings in EVERY
  connect** — VLE ('1procLongPress()', '2timeout()', '1procTiming()',
  '2doing()', '1doing()', '1loadOriginalImage()', '1doResize()'
  @0x5CFEC9, '1doAutoScroll()' @0x5CFED5, '2aboutToQuit()' @0x5CB359,
  '1close()' @0x5CB369), cas (45 prefixed), alarmsetting (14) all
  confirm. The vendor's **moc table is PLAIN** ('procLongPress()'
  @0x5D3F7C — same format as the skeleton's moc) — so the RUNTIME
  lookup handles the prefix. **QObject::normalizeSignalSlot @0x29D9D4
  in libqte is a NO-OP WRAPPER** (verified: `move v0,s0` overwrites
  the internal call's result — returns its input) — the prefix
  handling lives in the connect/lookup internals. The skeleton's
  **older plain-string connects** (nk2dialog "aboutToQuit()"/
  "close()"/"repaintTitleBar()", ctextedit SIGNAL(timeout())/SLOT(…)/
  nk2spinbox/nk2tabbar/nk2messagebox…) predate this discovery —
  **documented, NOT churned** (they match the table format; the
  prefix is likely a table-selector — plain = unmarked). OPEN
  QUESTION for a later round: do the plain strings connect? (A
  runtime probe would settle it.) initUI + all NEW code uses the
  vendor-exact strings.
- **VLEDraw gained Q_OBJECT + the doing() signal** + the .moc include
  (Qt2's Q_OBJECT adds NO instance data — the 304-B lock holds; the
  moc emitter body shape matches the vendor's 32-B trampoline).
- **THE MANGLED-NAME/REGISTER RULES (this round's adds)**: the
  0x0320F809 = **jalr t9** (rs = bits 25-21 = 25) — the 8fx misread
  corrected (the initPopupMenu "jalr s1" was wrong); ALWAYS decode
  the rs field before naming the register.
- **THE SLOT MAP (this round)**: [gp-19796]→setFixedSize; [gp-31716]→
  new_all_data; [gp-26772]→0x648498 objdir_base; [gp-25956]→0x6483B0
  objdir; [gp-21516]→show_sign; [gp-25208]→QTimer::QTimer; [gp-22132]→
  QObject::connect; [gp-25780]→QTimer::singleShot; [gp-20232]→
  VLECanvasView::newProject. The de-anchors: '2timeout()' = de−12472;
  'obj/' = de−7768; the slots = de+6892/6912/6928/6940/6952.
- **REMAINING (VLECanvasView)**: the mouse virtuals (624/696/1764),
  do_creat_dianxian 5936, deleteObject 9264, update_v 12604,
  loadOriginalImage 15512 (the objdir reader), readDataList 19644,
  saveDataList 48964, procTiming 3008, procObjectAttribute,
  initPopupMenu's caller-side ID handling (done), the find/move +
  HLS cluster. Plus the new_all_data REAL (allbl/allcx placeholders +
  the L2 dance), the image family, dingyibl, the VLEDraw class (53
  symbols — the +40 VLPainter + the 13 Draw_*), the dialog classes,
  update_t (myallbl = allbl NAMED), the 2 blocked create*,
  vleNoteEdit (the data format now KNOWN).
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38go. mousePressEvent REAL (8gA — the press hub) + **THE TOOLCHAIN QUIRK: gcc 4.1.2 -MMD/-MP SILENTLY SKIPS MISSING INCLUDES** (the phantom qmouseevent.h/qpaintevent.h) (opie-vendor 1044d19fe)
- **8gA (opie-vendor 1044d19fe)**: vlecanvasview.cpp/.h. Gate green.
  The header's "@0x525?" address guess for mousePressEvent was WRONG —
  the real address is **0x554740** (624 B, right before loadOriginalImage).
- **THE MACHINE (@0x554740)**: QWidget::mousePressEvent(e) FIRST (even
  when e == 0 — then return); x = e->x() ([e+12] — **QMouseEvent p.x()
  — the class lives in qevent.h:154**), y = e->y() ([e+16]); raw584/
  raw588 = x/y (+584/+588 = m_coords576[2]/[3] int view); **THE
  ZERO-SET**: moving (0x64837C), move_prep_4c8 (0x6484C8), move_prep_4c4
  (0x6484C4), move_flag_38c (0x64838C), move_flag_39c (0x64839C),
  move_flag_394 (0x648394) = 0; **the +600 BYTE = 1**
  (m_coords576[24]); adjust_key = 0 (the 0x5547e0 **DELAY SLOT** —
  pre-call); hh = findHeiHeZi(x, y).
- **hh >= 0** (on a heihezi): creat_key == 0 → **adjust_key = 2000**
  (the li v0,2000 @0x554804 **IS THE BEQZ'S DELAY SLOT** — executes on
  BOTH paths, feeding the 0x554840 store — the delay-slot-value
  pattern again); just_obj_no = hh (the bltz delay slot's move a3,v0);
  raw592/raw596 = x/y (+592/+596); **tail → ((QTimer*)m_ptr204)->
  start(300, true)** (the procTiming timer). creat_key != 0 → plain
  return (the li dead there).
- **hh < 0**: creat_key == 2000 → **TAIL toCreateObject()** (@0x5548c4);
  creat_key == 0 → the findObject path; else return.
- **THE findObject PATH**: miss (== 0) → return. HIT: dianxian_lian1
  != 1 → (adjust_key == -1 → auto_make_dotxy() + redraw(); else
  redraw()); then the TIMER GATE: move_flag_38c || move_flag_394 ||
  move_flag_39c → return; adjust_key == 0 && dianxian_lian1 != 1 →
  return; else raw592/raw596 = x/y + m_ptr204->start(300, true).
- **THE TOOLCHAIN QUIRK (THE DISCOVERY)**: vlecanvasview.cpp's `#include
  <qmouseevent.h>` / `<qpaintevent.h>` (lines 14-15) reference headers
  that **DO NOT EXIST ANYWHERE** — and gcc 4.1.2's **-MMD/-MP
  dependency mode (the Makefile's DEPFLAGS) SILENTLY SKIPS missing
  includes**: verified — `-E -MMD` shows NO trace of them (the
  preprocessor output just continues), `-MD` alone FAILS, the minimal
  `#include <qmouseevent.h>` test compiles ONLY with -MMD -MP (and the
  .d lists ONLY the .cpp — no headers at all). The types resolve via
  **qevent.h** (through the qwidget.h chain — the -H run confirms).
  **Do NOT "fix" those includes — the build depends on the quirk.**
  (A round that compiles without DEPFLAGS would fail — keep the
  Makefile as-is.)
- **findObject(int,int) stub** (@0x530D90, 1944 B — the find/move round;
  the move-flag SETTERS live in it + mouseMoveEvent + find_obj_to_move
  @0x5244E4 per the slot-ref analysis — the stub returns 0 = "miss",
  the safe default). **The 5 move-flag globals declared**:
  move_flag_38c (@0x64838C — mouseMove/findObject/mouseRelease users +
  the mousePress timer gate), move_flag_394 (@0x648394 — same trio +
  mouseRelease), move_flag_39c (@0x64839C — same), move_prep_4c4
  (@0x6484C4 — mousePress + find_obj_to_move), move_prep_4c8
  (@0x6484C8 — same pair; the need_redo neighborhood).
- **THE SLOT MAP (this round)**: [gp-25124]→moving; [gp-21924]→
  0x6484C8; [gp-27628]→0x6484C4; [gp-24820]→0x64838C; [gp-25772]→
  0x64839C; [gp-28580]→0x648394; [gp-29680]→adjust_key; [gp-26912]→
  just_obj_no; [gp-28396]→creat_key; [gp-32036]→dianxian_lian1;
  [gp-20844]→QWidget::mousePressEvent; [gp-21268]→findHeiHeZi;
  [gp-24016]→findObject; [gp-28364]→toCreateObject; [gp-27176]→
  auto_make_dotxy; [gp-30240]→redraw; [gp-24288]→QTimer::start.
- **REMAINING (VLECanvasView)**: mouseReleaseEvent 696 + mouseMoveEvent
  1764 (the next pair — the move_flag setters + the drag), findObject
  1944 + find_obj_to_move (the find/move round), do_creat_dianxian
  5936, deleteObject 9264, update_v 12604, loadOriginalImage 15512,
  readDataList 19644, saveDataList 48964, procTiming 3008,
  procObjectAttribute, the HLS cluster. Plus the new_all_data REAL,
  the image family, dingyibl, the VLEDraw class, the dialog classes,
  update_t, the 2 blocked create*, vleNoteEdit.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gp. mouseReleaseEvent REAL (8gB — the release hub) + **THE DOUBLE CONVENTION SETTLED EMPIRICALLY** (the toolchain stores .rodata.cst8 LSW-FIRST — K/K2/CLAMP are CLEAN: 0.008566864 / −0.5 / 7.0) (opie-vendor 772e05a6a)
- **8gB (opie-vendor 772e05a6a)**: vlecanvasview.cpp/.h. Gate green.
- **mouseReleaseEvent (@0x554488, 696 B)** — THE MACHINE:
  1. QWidget::mouseReleaseEvent(e) FIRST (e == 0 → return BEFORE the
     stop); **((QTimer*)m_ptr204)->stop()** (every release — the
     procTiming timer).
  2. raw584/raw588 = e->x()/e->y(); ck = creat_key; move_flag_38c/39c/
     394 = 0 (the 0x554514 store = **the beqz's DELAY SLOT** — both
     paths; the move_prep_4c4/4c8 NOT touched — press zeroes them).
  3. THE ck DISPATCH: **ck == 2000 && make_heihezi (@0x648380) == 1 →
     toCreateHeiHeZi() + the +600 BYTE = 0 (delay slot) +
     adjustObject(adjust_key)**; ck == 2000 && flag != 1 → the A path;
     ck == 0 → the A path (via 0x554664 — the **li v0,2000 + bne
     recheck is VESTIGIAL** — never taken); else → toCreateObject() +
     the C path.
  4. THE A PATH (@0x554688): (adjust_key != 0 && +600 == 1 && moving
     == 1) → **haveAdjustedObject()** (8fm) + adjustObject — **WITHOUT
     the +600 clear**; else C: +600 = 0; adjustObject(adjust_key) (the
     SIGNAL emit — the moc activate @0x5c2b48, 36 B).
  5. REST: dianxian_lian1 == 0 → redraw() (the 0x5546e4 → 0x55456c
     merge); then **adjust_key == 54** (万用表): e5 =
     &fact_two_obj[just_obj_no] (**NO bounds check** — the quirk);
     xf = e5[5] (+20), yf = e5[6] (+24); **the hit test: xf−26 <
     raw584 < xf+14 && yf+18 < raw588 < yf+58** (strict); on hit:
     **the +256 DOUBLE op** (below) + **moving = 0** (before the
     bc1t) + **TAIL doing()**.
- **THE DOUBLE CONVENTION SETTLED EMPIRICALLY (THE RULE)**: the
  vendor's lwc1 pattern (f2 = [obj+256] lower-word→EVEN register) —
  the test compile of `if (v < -0.5) v = 7.0;` with the SAME toolchain
  generates the IDENTICAL pattern (lwc1 f0,0 / lwc1 f1,4 / c.lt.d) —
  and the toolchain's **.rodata.cst8 stores doubles LSW-FIRST**
  ({0x00000000, 0xBFE00000} = −0.5, {0, 0x401C0000} = 7.0). So:
  the +256 field is a **NORMAL C-LE double** (LSW@256, MSW@260) and
  the constants are CLEAN: **K2 = −0.5** ({0, 0xBFE00000} @0x5CD5E0/
  E4), **CLAMP = 7.0** ({0, 0x401C0000} @0x5D0FD8/DC), **K =
  {0x054FD1AC@0x5CD2B0 (LSW), 0x3F818B81@0x5CD2B4 (MSW)} ≈
  0.008566864** — **the SAME words as new_all_data's fun_graph f4/f5**
  (the §38fk double-pair reuse — the vendor's .rodata words serve
  BOTH readings). The MSW-first reading (denormal garbage 4e-283 /
  1.6e-314) was the **TRAP** — the §38fk "transcribe the words" rule
  stands, but the WORD ORDER for doubles = C-LE (LSW at the lower
  address), verified by the test compile.
  Semantics: pd -= 0.008566864; if (pd < −0.5) pd = 7.0 (the 0x554618
  intermediate store is overwritten on both paths — harmless).
- **THE +256 FIELD**: a double in the 312-B record @+256..263 — inside
  new_all_data's +232..+308 zero-run ✓ (0.0 at reset). The type-54
  (万用表) drag-adjust value.
- **make_heihezi (@0x648380)** — already declared (createHeiHeZi's
  claim flag) — the B-path gate; its other users: mouseMoveEvent,
  toCreateHeiHeZi (@0x531580), createHeiHeZi (@0x532328).
- **FIX-NOTE (next round)**: the 8gB code comment says "(+256 =
  MSW-result)" for the 0x554618 store — under the settled convention
  it's the LSW slot; wording fix only (semantics documented correctly
  in §38gp).
- **REMAINING (VLECanvasView)**: mouseMoveEvent 1764 (@0x527700 — the
  next), findObject 1944 + find_obj_to_move, do_creat_dianxian 5936,
  deleteObject 9264, update_v 12604, loadOriginalImage 15512,
  readDataList 19644, saveDataList 48964, procTiming 3008,
  procObjectAttribute, the HLS cluster. Plus the new_all_data REAL,
  the image family, dingyibl, the VLEDraw class, the dialog classes,
  update_t, the 2 blocked create*, vleNoteEdit.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gq. mouseMoveEvent REAL (8gC — the drag hub — the 22.523 threshold + the fun_graph float-drag + the wire/hhz previews + the move* dispatch) + **g_color_ptr — THE DEAD NULL COLOR SLOT** + the mouse TRIO COMPLETE (opie-vendor 8ada3e7a6)
- **8gC (opie-vendor 8ada3e7a6)**: vlecanvasview.cpp/.h, vledraw.h/.cpp.
  Gate green. **THE MOUSE TRIO IS NOW COMPLETE** (press 8gA + release
  8gB + move 8gC — all REAL).
- **mouseMoveEvent (@0x527700, 1764 B)** — THE MACHINE:
  1. base(e) first; raw584/raw588 = e->x()/e->y().
  2. **THE THRESHOLD**: if (**[timer+36] >= 0** — the **QTimer::id
     PRIVATE member** (qtimer.h:68 `int id; bool single;`) — the raw +36
     read) && |(double)(+592 − x)| <= K && |(double)(+596 − y)| <= K →
     **RETURN** (within threshold — the procTiming timer keeps running);
     K = {0x53F7CED9@0x5CE1B8 (LSW), 0x403685E3@0x5CE1BC (MSW)} =
     **22.523** (C-LE — the 8gB convention). Else **m_ptr204->stop()**.
  3. **THE fun_graph LOOP**: t1 = 0, walker kk (the machine's v1 =
     base+68+384·kk): { flag = fun_graph[kk].flag@+68 == 0 → EXIT;
     t1 != ***(int*)(m_coords576+28) = +604** (the dragged-graph
     index) → {t1++; ==10 → EXIT; kk++}; t1 == +604: **byte601 =
     ((char*)m_coords576)[25]** == 0 → {kk++ — **t1 does NOT advance**
     (the divergence quirk)}; else **t1++; t1-- (NET ZERO — the
     compiler artifact)** → DRAG.
  4. **THE DRAG**: dx/dy = raw584/588 − old_x/old_y; **fun_graph[t1]
     +24 += (float)dx, +28 += (float)dy** (cvt.s.w + add.s — the FLOAT
     fields); make_fun_graph_bitmap(t1) (NO-OP); **m_draw.
     redrawFunGraph(m_screen)** (STUB @0x56EBC0, 200 B); repaint(0, 0,
     **rect().width(), rect().height()**, FALSE) — **THE MACHINE'S RAW
     crect READ (+76..91: w = [84]−[76]+1, h = [88]−[80]+1) ==
     QWidget::rect() @qwidget.h:697** (QRect(0,0,crect.width(),
     crect.height())); old_x/old_y = raw584/raw588.
  5. **THE EXIT DISPATCH**: (a) make_heihezi == 1 && byte600 == 1 →
     **THE HHZ RECTANGLE PREVIEW**: m_back = m_screen; VLPainter(&
     m_screen); QPen(**\*g_color_ptr**, 1, **Qt::DashLine** = 2);
     setPen; ~pen; setBrush(**Qt::NoBrush** = 0); old update;
     Rectangle(**heihezi_x1, heihezi_y1**, raw584, raw588); end;
     repaint. (b) move_flag_38c == 1 → m_bgFlag(+212) = 1 +
     **moveHuaPian()** (STUB 456). (c) move_flag_394 == 1 → type =
     fact_two_obj[**move_obj_idx** (@0x648398 — findObject's output)].
     type@+4: 84 → **moveShuiWeiJiYeMian()** (416), 85 → **
     moveWenDuJiYeMian()** (448), else fall through. (d) move_flag_39c
     == 1 → m_bgFlag = 1 + **moveCiTie()** (516). (e) dianxian_lian1
     == 1 → **THE WIRE PREVIEW**: m_back = m_screen; VLPainter;
     QColor c; c.setRgb(150, 150, 250); QPen(c, 2, **Qt::SolidLine** =
     1); setPen; ~pen; **drawLine(dot_x, dot_y, raw584, raw588)** (the
     wire from its first point — do_found_lian1's wire); old update;
     end; **m_original(+188) = m_screen**; repaint; m_bgFlag = 1.
     (f) byte600 == 1 && moving == byte600 → m_bgFlag = moving +
     **moveOther()** (2140). (g) else epilogue.
- **g_color_ptr — THE DEAD NULL COLOR SLOT (the discovery)**:
  [gp-22480]→0x646F10 = **0 IN THE FILE** — **34 refs, ALL loads, NO
  writer**; no reloc (.rel.dyn covers ONLY .data.rel.ro 0x63DDBC+);
  **no .init_array section** — and EVERY user DEREFERENCES it
  unconditionally: **Draw_wenduji @0x55DAA0** (`lw s4,0(v0)` — called
  by VLEDraw::redraw per thermometer!), vlColorLabel/ColorPanelButton
  ::paintEvent, VLNoteEdit::D0/D1, VLEVarbCurve::C1 (the +528/+536
  member inits), this preview → **all DEAD-IN-PRACTICE** (the vendor
  would crash if any ever ran — Draw_wenduji included). The skeleton
  mirrors: `QColor* g_color_ptr = 0;` + the documented NULL deref in
  the hhz preview. **The neighbors of 0x646F10 hold real function
  addresses (0x5C9020/0x4F196C/0x588A64/0x5B2380/—/0x5C9010/0x4C0340/
  0x4CC6E0) — the slot was simply NEVER FILLED by the vendor's link.**
- **move_obj_idx (@0x648398)** declared — findObject's selected-object
  index (the find/move round sets it; users: mouseMove + findObject
  + moveWenDuJiYeMian/moveShuiWeiJiYeMian + the 0x526104/0x5262c4
  sites).
- **THE MANGLED/REGISTER RULES (this round's adds)**: the fun_graph
  loop's t1++/t1-- NET-ZERO pair + the byte601==0 kk-advance divergence
  — transcribed literally; the +36 QTimer::id raw read (private member
  — the vendor reads the offset directly).
- **THE SLOT MAP (this round)**: [gp-21736]→QTimer::stop; [gp-25260]→
  fun_graph; [gp-21472]→make_fun_graph_bitmap; [gp-25708]→
  VLEDraw::redrawFunGraph; [gp-30944]→QWidget::repaint; [gp-25968]→
  old_x; [gp-28448]→old_y; [gp-25912]→make_heihezi; [gp-24820]→
  move_flag_38c; [gp-28580]→move_flag_394; [gp-25772]→move_flag_39c;
  [gp-32036]→dianxian_lian1; [gp-25124]→moving; [gp-31004]→QPixmap::
  operator=; [gp-30832]→VLPainter::C1; [gp-31700]→QPen::C1; [gp-24892]→
  QPainter::setPen; [gp-27132]→QPainter::setBrush; [gp-27772]→
  QPainter::drawLine; [gp-23288]→VLPainter::Rectangle; [gp-32136]→
  QPainter::end; [gp-21152]→QPainter::~QPainter; [gp-22480]→
  **0x646F10 = 0 (DEAD)**; [gp-30384]→move_obj_idx; [gp-28772]→
  heihezi_x1; [gp-31192]→heihezi_y1; [gp-21200]→dot_x; [gp-23328]→
  dot_y; [gp-26328]→QColor::setRgb; [gp-20844/-31288]→the base
  mouse virtuals.
- **REMAINING (VLECanvasView)**: findObject 1944 + find_obj_to_move
  (the next — the move-flag setters), do_creat_dianxian 5936,
  deleteObject 9264, update_v 12604, loadOriginalImage 15512,
  readDataList 19644, saveDataList 48964, procTiming 3008,
  procObjectAttribute, the HLS cluster (the move* family + doing).
  Plus the new_all_data REAL, the image family, dingyibl, the VLEDraw
  class, the dialog classes, update_t, the 2 blocked create*,
  vleNoteEdit.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gr. findObject REAL (8gD — the hit-test hub — the hdbzq show_sign branch + the type 84/85/91 scans + the creat_key==−1 wire tail with the RETURN-50 quirk) (opie-vendor 644fe0b2f)
- **8gD (opie-vendor 644fe0b2f)**: vlecanvasview.cpp/.h. Gate green.
- **findObject (@0x530D90, 1944 B)** — FOUR SCAN SECTIONS + THE TAIL:
  1. **THE HDBZQ SCAN** (fact_hdbzq, 50×224, walker = &rec+12 the
     flag): flag == 0 → section 2. **THE SHOW_SIGN BRANCH** (ss =
     show_sign @0x7656E4 via the [gp-21516] double-deref): ss == 0 →
     TEST A: a0 = (int)(float)(*(double*)(rec+40) * **93.0**) ({0,
     0x40574000} @0x5D0F70); hit when rx+(a0−53)/2 < x < rx+(a0−39)/2
     && ry−17 < y < ry−2 (rx = rec+4, ry = rec+8). ss == 1 → TEST B:
     a0 = (int)(float)(d * **60.0**) ({0, 0x404E0000} @0x5D0EE8); hit
     when rx+(a0−37)/2 < x < rx+(a0−25)/2 && ry−11 < y < ry+2.
     ss ∉ {0,1} → NO test (the entries pass). Hit → move_flag_38c = 1;
     **adjust_key = 12** (the 变阻器 key — E_KEY_12 consistency!);
     just_obj_no = hdbzq_idx = cnt; return 1. **THE DIV-2 = the
     srl-31/addu/sra TRUNCATING idiom** (toward zero — plain C / 2 —
     the first "rounding (v+(v>>31))>>1" reading was WRONG: srl 31
     yields 0/1, NOT −1).
  2. **THE TYPE-84 SCAN** (fact_two_obj walker @+8): type@+4 == 84 &&
     xf−25 < x < xf+25 (xf = rec+20) && (val − 22.523) < y < (val +
     22.523) — **val = (double)(float)rec+16 + *(double*)(rec+256)**;
     K = {0x53F7CED9, 0x403685E3} = **22.523 — the SAME constant as
     mouseMove's threshold!** Hit → move_flag_394 = 1; adjust_key = 84;
     just_obj_no = move_obj_idx = cnt; return 1. **THE COUNTER QUIRK:
     the second-comparison miss (0x53106C → 0x530FE0) SKIPS the cnt
     increment — cnt can LAG the walker index** (the hit uses cnt
     as-is; the net-zero cnt++/cnt-- @0x531070 is a no-op).
  3. **THE TYPE-85 SCAN**: K = **4.0** ({0, 0x40100000} @0x5CFF70);
     **the ASYMMETRIC x-box: xf−11 < x < xf−2** (84's is ±25 — the
     quirk); (val−4) < y < (val+4). Hit → the same outputs, adjust_key
     = 85. (The clean loop — all misses increment.)
  4. **THE TYPE-91 SCAN** (线圈与磁铁): x-box **xf−16 < x < xf+4**;
     **val91 = (double)(rec+16 int) − *(double*)(rec+248)** (the
     SUBTRACTION; +248 inside new_all_data's +232..+308 zero-run);
     hit when val91 < y && y < (rec+16)−22. Hit → move_flag_39c = 1;
     **citie_y = y**; adjust_key = 91; just_obj_no = citie_idx = cnt;
     return 1. (**The second-comparison miss skips the increment AGAIN
     — 0x531200 → 0x531180.**)
  5. **THE TAIL (@0x531240)**: creat_key != −1 → **return
     find_obj_to_move(x, y)**. creat_key == −1 → **do_creat_dianxian
     (x, y)**: **ret == 1 → RETURN 50** (**THE PROLOGUE t1 QUIRK** —
     the li t1,50 hdbzq limit @0x530DFC, never overwritten on this
     path!); ret == 2 → **need_redo = 1; return 50**; ret == −1 →
     **THE WIRE-CLEANUP**: creat_key = 0; dianxian_lian1 = 0;
     **dianxian[just_obj_no].+816 = 0** (the delay-slot store — BEFORE
     auto_make_dotxy, whose a0 = just_obj_no setup is DEAD);
     m_original.resize(0, 0); redraw(); NK2MessageBox::message("",
     tr('已超过最大节点数，电线创建无效' @0x5D1138 —
     GBK_D2D1.. extracted), the **[gp-29988]→0 NULL-button quirk**
     (the skeleton's QString() precedent), 0, 0); → find_obj_to_move.
     ret other → find_obj_to_move (the li t1,1 @0x5312C0 DEAD —
     overwritten).
- **find_obj_to_move (@0x5244E4, 3836 B) + do_creat_dianxian (@0x52F660,
  5936 B) STUBS** (return 0 = miss/other — documented; the find/move +
  wire rounds will fill).
- **THE 3 SCAN-OUTPUT GLOBALS**: hdbzq_idx (@0x648390), citie_idx
  (@0x6483A0), citie_y (@0x6483A4) — declared.
- **THE ADJUST_KEY ↔ TYPE MAP (growing)**: 12 = 变阻器 (hdbzq), 54 =
  万用表 (mouseRelease's double op), 84 = 水位计 (moveShuiWeiJiYeMian),
  85 = 温度计 (moveWenDuJiYeMian), 91 = 线圈与磁铁 (moveCiTie),
  −1 = the wire-create mode (creat_key).
- **THE SLOT MAP (this round)**: [gp-21516]→show_sign; [gp-31480]→
  fact_hdbzq; [gp-29872]→fact_two_obj; [gp-24820]→move_flag_38c;
  [gp-28580]→move_flag_394; [gp-25772]→move_flag_39c; [gp-29680]→
  adjust_key; [gp-26912]→just_obj_no; [gp-30384]→move_obj_idx;
  [gp-28152]→hdbzq_idx; [gp-21724]→citie_idx; [gp-26884]→citie_y;
  [gp-28396]→creat_key; [gp-32036]→dianxian_lian1; [gp-31264]→
  need_redo; [gp-29988]→0 (the NULL-button quirk slot); [gp-21532]→
  dianxian; [gp-31692]→do_creat_dianxian; [gp-30080]→
  find_obj_to_move; [gp-26456]→QPixmap::resize; [gp-27176]→
  auto_make_dotxy; [gp-30240]→redraw; [gp-26888]→NK2MessageBox::
  message; [gp-24688]→tr; [gp-29820]→QString::C1; [gp-25424]→
  QStringData::deleteSelf.
- **REMAINING (VLECanvasView)**: procTiming 3008, do_creat_dianxian
  5936, find_obj_to_move 3836, deleteObject 9264, update_v 12604,
  loadOriginalImage 15512, readDataList 19644, saveDataList 48964,
  procObjectAttribute 2816, the HLS cluster. Plus the new_all_data
  REAL, the image family, dingyibl, the VLEDraw class, the dialog
  classes, update_t, the 2 blocked create*, vleNoteEdit.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gs. procTiming DECODED — COMMENT-ONLY (8gE — the runtime behavior engine — the short-circuit warning table + the 电铃 bell.mp3 GBK path + the 线圈 citie auto-clear) + THE TYPE↔NAME MAP CONFIRMED (opie-vendor 41b6dec12)
- **8gE (opie-vendor 41b6dec12)**: vlecanvasview.cpp/.h, comment-only.
  Gate green.
- **procTiming (@0x558648, 3008 B)** — THE m_timer 50-ms TICK (initUI's
  connect '2timeout()' → '1procTiming()'). THE PHASE MAP:
  0. update_t() (@0x52F464 — the allbl/myallbl blocker).
  1. **THE GATE**: dianxian_lian1 == 1 || byte600 == 1 → ONLY the
     move-flag check (38c/39c/394: any != 0 → the redraw gate; all 0 →
     epilogue) — the wire-drawing/pressed states skip everything else.
  2. [this+576] > 0 → redraw().
  3. [this+580] > 0 → need_redo = 1; both → update_v() (the 12604-B
     stub).
  4. **THE NOTE-ARRAY SCAN** (100×56 @0x7661E8 — WHILE flag@0 != 0:
     byte@52 != 0 → need_redo = 1 → the doing path; **only the
     CONTIGUOUS ACTIVE PREFIX is scanned** — the quirk).
  5. need_redo == 1 → doing(); ELSE **THE SHORT-CIRCUIT SCAN**:
     flag && |double@rec+304| > **1e7** (the CLEAN double @0x5D0FE0/E4
     — the overload threshold) && type@+4 ∈ {2,21,23,24,25} → **THE
     26-ENTRY JUMP TABLE @0x5D2130** (gp-relative, type < 26): 2 →
     '您使电源短路了！' @0x5D1A60; 21 → '您使干电池短路了！' @0x5D1A74;
     23 → '您使干电池组短路了！' @0x5D1A9C; 24 → '您使蓄电池组短路了！'
     @0x5D1AB4; 25 → '您使9V电池短路了！' @0x5D1ACC; **entry 22 = DEAD**
     (the li v0,22 @0x5587E4 never taken — type 22 never triggers —
     matching the findObject-style dead-compare quirk); entries 0-20 →
     the common empty-message path (operator!=(msg, "") fails →
     0x558BF4 = the skip → the scan CONTINUES). Message set →
     **need_redo = −1** (unless already −1) → NK2MessageBox::warning
     (this, "", msg, the [gp-29988]→0 NULL quirk, NULL, 0, −1).
  6. **THE TYPE-62 SCAN (电铃 — createDianLing's type!)**: flag &&
     type == 62 && **double@rec+256 != 0** && **(dbl256 − 0.001) <=
     |double@rec+304|** (0.001 = the CLEAN double @0x5CE1B0) → the
     __cxa_guard FUNCTION-LOCAL STATIC (guard byte @0x6483D0 via the
     [gp-32676]→0x650000 base — acquire/release/abort): **bellpath =
     QString(QString@0x64849C — the anonymous .bss base, writer
     unknown) + fromLatin1('bell.mp3' @0x5D1AE0, −1)** stored
     @0x6483D8; **atexit(0x531528)** — the cleanup function RIGHT
     AFTER findObject (the [gp-32672]→0x530000 + 5416 — it releases
     the static QString). Then: if **m_mp3's current-file field
     (this+568 = +524+44) != bellpath** → QTextCodec::codecForName
     ('GBK' @0x5CCDF0) → fromUnicode(bellpath) → **NK2Mp3::play
     (&m_mp3 (+524), bytes@+4, 0)** → the QGArray release → need_redo
     = 1 → phase 7; else need_redo = 1 (no replay). No bell →
     **NK2Mp3::stop(&m_mp3)** → phase 7.
  7. **THE TYPE-91 SCAN (线圈与磁铁 — findObject's citie type!)**:
     flag && type == 91 && **|double@rec+240| > 4.43424607608362e-05**
     (the **DIRTY words {0x59AF98AC, 0x3F073F8B} @0x5CD7E8** —
     §38fk as-is) → **zero rec+240/244** (the auto-clear). Scan end →
     need_redo = 1; the flag==0 early exit → unchanged.
  8. Epilogue.
- **WHY COMMENT-ONLY**: update_t (allbl blocked), update_v (12604
  undecoded), the guarded static + atexit, the QTextCodec GBK path.
  NK2Mp3 EXISTS in the skeleton (nk2mp3.h — the layout documented).
- **THE TYPE↔NAME MAP (CONFIRMED — the growing key)**: 2 = 电源, 21 =
  干电池, 23 = 干电池组 (createGanDianChiZhu ✓), 24 = 蓄电池组
  (createXuDianChiZhu ✓), 25 = 9V电池 (createDianChi9V ✓), 62 = 电铃
  (createDianLing), 91 = 线圈与磁铁 (createXianQuanChiTie), 84 = 水位
  计, 85 = 温度计, 12 = 变阻器 (hdbzq), 54 = 万用表, −1 = the
  wire-create mode.
- **THE SLOTS (this round)**: [gp-21820]→update_t; [gp-25688]→
  update_v; [gp-31264]→need_redo; [gp-32236]→note array; [gp-32676]→
  0x650000 (the guard base); [gp-30636]→0x64849C (the bellpath base);
  [gp-32672]→0x530000 (atexit fn base +5416 = 0x531528); [gp-24916]→
  fromLatin1; [gp-21076]→operator!=(QString,QString); [gp-21756]→
  operator!=(QString,char*); [gp-27160]→codecForName; [gp-26108]→
  fromUnicode; [gp-29276]→NK2Mp3::play; [gp-30128]→NK2Mp3::stop;
  [gp-28776]→atexit; [gp-20856]→__cxa_guard_abort.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gt. procObjectAttribute DECODED — COMMENT-ONLY (8gF — the attribute dialog factory — the TWELVE missing dialog classes) + toCreateObject VERIFIED + THE SESSION TOTAL (8fu→8gF — 14 rounds) (opie-vendor 4c487883b)
- **8gF (opie-vendor 4c487883b)**: vlecanvasview.cpp/.h, comment-only.
  Gate green.
- **procObjectAttribute (@0x528188, 2816 B)** — THE ATTRIBUTE DIALOG
  FACTORY:
  - **THE TWELVE MISSING DIALOG CLASSES**: vleYiBiao(YIBIAO_TYPE) ×7,
    vleCellSet(CELLTYPE) ×6, vleDianZu(DIANZU_TYPE, uint) ×4,
    vleOutWin(OUT_TYPE) ×3, vleFaDianJi(FADIANJI_TYPE) ×2,
    vleBaoXianSi, vleXianQuanCiTie, vleQieGeCiLiXian, vleJiDianQi,
    vleNoteEdit (NK2Dialog::exec ×11).
  - Entry: qDebug('pp' @0x5CE528, 1303, **'ute' @0x5D21A8 — THE TAIL
    of "procObjectAttribute"** (0x5D21A0 = the full literal — the
    tail-sharing quirk), 'vlecanvasview.cpp' @0x5D1014); stop().
  - **THE LEVEL-1 DISPATCH** (adjust_key — the DEAD delay-slot li
    12/52/81 quirk): ==25 → 0x528328; <26 → 0x5282B8 (LEVEL 2: ==1 →
    0x5285CC vleDianZu region; <13 → 0x5284F0; ...); ==62 (电铃) →
    vleOutWin; <63 → 0x528488; ==92 (qiege) → vleQieGeCiLiXian; <93 →
    0x5286A8 (vleCellSet/vleXianQuanCiTie); ==95 → vleFaDianJi;
    ==1000 → **vleNoteEdit**; ==93 → vleFaDianJi(TYPE 0, **[this+12]**
    (the QWidget-base parent field — identity TBD), 0); else → run()
    → epilogue.
  - **THE DIALOG-PATH PATTERN**: stack object (sret sp+840) →
    ctor(type, parent, 0) → exec() → dtor → **if (result == 1) →
    0x52856C (the apply path — undecoded)**; else run() → epilogue.
- **toCreateObject (@0x554380, 264 B) VERIFIED** against the 8fD REAL
  — the body matches the independent 8gF decode exactly (the m_bgFlag
  store = the auto_make_dotxy delay slot ✓; the shared tail run() ✓).
- **THE SESSION TOTAL (8fu→8gF — 14 rounds, all committed, all
  gate-green)**:
  - **REAL**: make_fun_graph_bitmap (no-op), initPopupMenu,
    initPuTongAnPeiBiaoJieXianZhu, initUI, mousePressEvent,
    mouseReleaseEvent, mouseMoveEvent, findObject.
  - **COMMENT-ONLY (documented)**: VLEDraw::redraw, doing, new_all_data,
    procTiming, procObjectAttribute.
  - **KEY DISCOVERIES**: the jalr-t9 register-decode rule (8fx);
    m_ptr208 = QPopupMenu*, m_ptr204 = QTimer* (8fx/8fz); QPopupMenu :
    QFrame, QMenuData (+188 secondary base); the '1'/'2' connect-string
    convention + normalizeSignalSlot = NO-OP (8fz); **the gcc 4.1.2
    -MMD silent-skip of missing includes** (the phantom qmouseevent.h/
    qpaintevent.h — 8gA); the double convention (C-LE, .rodata LSW-
    first — verified by test compile — 8gB); **g_color_ptr — the dead
    null color slot** (0x646F10 = 0 — Draw_wenduji included — all
    dead-in-practice — 8gC); myallbl = allbl, myallcx, myallcaltree
    (8fy); the type↔name map (8gE); the tail-sharing qDebug quirk (8gF).
  - **REMAINING (the big ones)**: saveDataList 48964, dingyibl 91592,
    readDataList 19644, loadOriginalImage 15512, update_v 12604,
    deleteObject 9264, do_creat_dianxian 5936, find_obj_to_move 3836,
    the HLS cluster (fact_to_obj/make_dlk_*/NK2_*/write_answer/runcx),
    the VLEDraw class (53 symbols), allbl/allcx/vleNoteEdit/vleYiBiao/
    vleCellSet/vleDianZu/vleOutWin/vleFaDianJi/vleBaoXianSi/
    vleXianQuanCiTie/vleQieGeCiLiXian/vleJiDianQi/vleInputPassword/
    vleYiBiaoPan/vleBulbChoice classes, new_all_data REAL, update_t,
    the image family, the 2 blocked create*.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gu. find_obj_to_move DECODED — COMMENT-ONLY (8gG — the big multi-array hit-test dispatcher — the 5-phase map; phase 1 FULLY decoded) + find_dianxian_xy stub (opie-vendor 005374b10)
- **8gG (opie-vendor 005374b10)**: vlecanvasview.cpp/.h, comment-only.
  Gate green.
- **find_obj_to_move (@0x5244E4, 3836 B)** — findObject's tail target.
  ≥5 phases of geometry (sqrt ×12 + find_dianxian_xy ×4):
  - **PHASE 1 (FULLY DECODED) — THE DIANXIAN POINT SCAN**: walker =
    dianxian+820, 500 records, stride 848 (the 847+1 split): [+820] ∈
    {1,4} → the point count [+816]; each point (walker @+16, +8
    stride): **the ±9 box: point.x−9 < x < point.x+9 && point.y−9 < y
    < point.y+9** → HIT: move_prep_4c8 = n; moving = 1; **adjust_key =
    −1** (the wire mode); just_obj_no = the point index (the net-zero
    a2++/a2-- artifact — the findObject family pattern); move_prep_4c4
    = 1; return 1.
  - **PHASE 2 — THE WIRE GEOMETRY** (the [+820]==1 && [+816]!=0
    records; the 847n/n/105n counter triple at [24/28/32(sp)]):
    find_dianxian_xy(this, n, 1) + the THREE sqrt distances ((x,y)↔
    geoA/geoB — **the anonymous wire anchors @0x6483A8/AC**, (x,y)↔
    point 1 = (rec+16, rec+20), geoA↔point 1) — **the test: |(int)
    dist((x,y),geoA) − (the sum of the other two)| <= 0.008566864**
    (the SAME dirty double pair as mouseRelease's K — {0x054FD1AC,
    0x3F818B81} @0x5CD2B0/B4 — **the collinearity check**); then
    find_dianxian_xy(this, n, 2) + the same triple on the (106n +
    count − 1)-indexed point → the hits: move_prep_4c4 = the [+820]
    value, move_prep_4c8 = n, adjust_key = −1, return 1. PLUS the
    segment loop (i → i+1 while i < count−1 — the same tolerance).
  - **PHASE 3 — THE NOTE-ARRAY BOX SCAN** (0x7661E8, 100×56): flag@0
    gate; **the box: rec+4 (x1), rec+8 (y1), rec+12 (w), rec+16 (h)**
    — **consistent with new_all_data's partial reset (+4..+16 NOT
    zeroed!)** — the note records DO carry x/y/w/h.
  - **PHASE 4 — fact_two_obj** (200×312, walker @+8): **type ∈ {93,
    94, 95}** (the v0−93 < 3 test — JLFDJ/ZLDDJ/ZLFDJ) + the per-type
    boxes → the results writing **adjust_key = 41/51/1000/71/4000/81/
    12/1** + just_obj_no + ddszkg_station (@0x64835C — the [gp-20668]
    slot ×3) + the drag start.
  - **PHASE 5 — fact_06_3abiao** (walker @+32, 200 records, [a1−28] =
    rec+4) + further phases — DEFERRED to the impl round.
  - **THE RESULT BLOCKS**: 0x525204 = **THE DRAG START**: d_x = a1,
    d_y = a2 (the declared drag deltas @0x648370/74), moving = 1,
    old_x = x, old_y = y → return; 0x525380: adjust_key = 81 +
    just_obj_no = a3 + a1 = x−?, a2 = y−? → falls into 0x525204.
- **find_dianxian_xy (@0x5237D8, 3216 B) STUB** added (the find/move
  round will fill; the signature (int a, int b) — called (this, n,
  1|2)).
- **THE ADJUST_KEY RESULT SET (this round's adds)**: 41 (PuTongFuTe
  Biao), 51 (?), 71 (ddszkg), 12 (BianZhuQi), 1000 (note), −1 (wire),
  4000/81 (?), 1 (?) — the multi-array dispatcher writes the FOUND
  object's type.
- **REMAINING**: the move* family (mouseMove's targets — 456/516/
  2140/416/448), do_creat_dianxian 5936, deleteObject 9264, update_v
  12604, find_dianxian_xy 3216, loadOriginalImage 15512, readDataList
  19644, saveDataList 48964, the HLS cluster, the VLEDraw class, the
  dialog classes, allbl/allcx, new_all_data REAL, update_t, the image
  family, dingyibl, the 2 blocked create*, vleNoteEdit.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gv. moveCiTie/moveWenDuJiYeMian/moveShuiWeiJiYeMian/moveHuaPian REAL (8gH — the drag family — the clamps + the hdbzq slider driver) + the HLS cluster declarations + hls_I/hls_J (opie-vendor b0de97359)
- **8gH (opie-vendor b0de97359)**: vlecanvasview.cpp/.h. Gate green.
  4 of the 5 move* REAL (moveOther 2140 B — stub, the next).
- **moveCiTie (@0x525EE4, 516 B — 磁贴/type-91)**: rec =
  &fact_two_obj[citie_idx]; dy = raw588 − citie_y; **d2 = dbl@256 −
  (double)dy**; THE CLAMP (**THE HALF-STORE QUIRK**): w256[0] = d2's
  LSW UNCONDITIONALLY; if (97.5 < d2) → dbl256 = **97.0** ({0,
  0x40584000} @0x5D0EE0); else if (d2 < 60.0) → 60.0; ELSE (60 <= d2
  <= 97.5) → **the half-store state** (d2 LSW @256 + OLD MSW @260 —
  the compiler's split FP-pair stores around the branches —
  transcribed via the word-level union). Then frac = newdbl256 −
  (double)(int)olddbl256; **dbl@240 = ((−frac) × dbl@264 × dbl@272)
  / 200.0**; citie_y = raw588; HLS prelude. (**dbl@240 — procTiming
  phase 7's auto-clear field** — the drag feeds it.)
- **moveWenDuJiYeMian (@0x5260E8, 448 B — 温度计/type-85)**: d =
  (double)(raw588 − rec[6] @+24); **dbl@264 = clamp(d, −45.0, 46.0)**
  (@0x5D0F00/EF8); **rec+16 (INT) = (dbl@256 < dbl@264) ? 1 : 0**;
  HLS prelude.
- **moveShuiWeiJiYeMian (@0x5262A8, 416 B — 水位计/type-84)**: the
  same clamp with **−19.0/34.0** (@0x5D0F10/F08); **rec+16 = ((dbl@
  256 + 0.008566864) < dbl@264) ? 1 : 0** — **the K pair
  ({0x054FD1AC, 0x3F818B81} @0x5CD2B0/B4 — the mouseRelease/
  find_obj_to_move pair — the add.d BEFORE the compare)**; HLS
  prelude.
- **moveHuaPian (@0x526448, 456 B — hdbzq slider/type-12)**: rec =
  &fact_hdbzq[hdbzq_idx] (224); **t = ((double)(float)raw584 −
  ((double)(float)rec[1] − 23.0)) / 46.0 × 100.0**; i = (int)t;
  **f = (float)i / 100.0f** (@0x5D1BD4); the TRIPLE FLOAT CLAMP on
  **dbl@rec+40 — findObject's hdbzq HITBOX DRIVER** (the a0 = (int)
  (float)(d × 93.0/60.0) slider scale — **the drag moves the hitbox**):
  f < 0 → **0.0**; f > **1.0f** (@0x5CD9F8) → **0.008566864 (the K
  pair — the ODD upper clamp)**; else (double)f; HLS prelude.
- **THE HLS PRELUDE (all four)**: fact_to_obj() → make_dlk_link() →
  NK2_Write_hls() → **hls_J = hls_I (the 0x526064 DELAY-SLOT store —
  BEFORE NK2_HLS_fun)** → NK2_HLS_fun() → write_answer() →
  make_dlk_apart() → redraw() (tail).
- **THE HLS CLUSTER DECLARED + STUBBED (6)**: fact_to_obj (@0x5C5DA4 —
  **2260 B — the 8fw "176?" was a GUESS, CORRECTED**), make_dlk_link
  (504), NK2_Write_hls (28), NK2_HLS_fun (1168), write_answer (2108),
  make_dlk_apart (176). runcx (3672) NOT declared (doing-only).
  **hls_I (@0x7FDA50) / hls_J (@0x7FDA54)** declared.
- **THE CONSTANT TABLE (this round — ALL CLEAN)**: 97.5/97.0/60.0/
  200.0 (ciTie), 46.0/−45.0 (wenDuJi), 34.0/−19.0 (shuiWeiJi), 23.0/
  46.0/100.0-double/100.0-float/1.0f (huaPian), K = 0.008566864 (the
  dirty pair — the 3rd reuse!).
- **REMAINING**: moveOther 2140, do_creat_dianxian 5936, deleteObject
  9264, update_v 12604, find_dianxian_xy 3216, loadOriginalImage
  15512, readDataList 19644, saveDataList 48964, the HLS cluster REAL,
  the VLEDraw class, the dialog classes, allbl/allcx, new_all_data
  REAL, update_t, the image family, dingyibl, the 2 blocked create*,
  vleNoteEdit.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gw. moveOther DECODED — COMMENT-ONLY (8gI — the generic drag renderer — the 14-Rectangle dispatch tree + the PIC ghost path fully decoded) — THE MOVE FAMILY COMPLETE (4 REAL + 1 documented) (opie-vendor 123ef13e9)
- **8gI (opie-vendor 123ef13e9)**: vlecanvasview.cpp/.h, comment-only.
  Gate green. **THE MOVE FAMILY: moveCiTie/moveWenDuJiYeMian/
  moveShuiWeiJiYeMian/moveHuaPian REAL (8gH) + moveOther documented —
  mouseMove's dispatch set COMPLETE.**
- **moveOther (@0x526EA4, 2140 B)** — THE GENERIC DRAG RENDERER:
  - WHY COMMENT-ONLY: the 504-line branch tree with **14 VLPainter::
    Rectangle call sites** (527024/527094/527128/52719c/5273f4/527430/
    527490/5274cc/52753c/527590/5275e8/527624/52767c/5276b8) — purely
    the math volume; NOTHING blocks it (VLPainter 8eE REAL, QColor,
    QPixmap, repaint, pic/old_x/old_y/d_x/d_y all declared).
  - adjust_key == −1 → THE WIRE-POINT PATH (0x527260): move_prep_4c4
    == 1 → 0x527338; else the wire-point draw (dianxian base +
    move_prep_4c8 + just_obj_no).
  - THE SETUP: **m_back = m_screen** (the ghost base); VLPainter(&
    m_screen); **c.setRgb(0, 255, 255) — CYAN**; setPen(**the QColor
    overload — not QPen**); setBrush(NoBrush).
  - THE DISPATCH (the slti-52 DEAD quirk): ==−1 → wire; <56 → 0x5270AC
    (bnez → 0x5272FC ALWAYS); <86 → 0x5272CC; ==1000 → 0x5274E4 (note);
    <1001 → 0x5273A0; ==4000 → THE PIC PATH; else → 0x5271C4.
  - **THE PIC PATH (4000 — FULLY DECODED)**: j = just_obj_no; pic[j]
    (16-B → image struct +4 = w, +8 = h); the rounding centering
    halves; **THE AXES TRANSPOSED (the quirk): x-span ± h/2, y-span ±
    w/2**; **TWO RECTANGLES — the drag GHOST**: the OLD position
    ((old_x−d_x)±h/2, (old_y−d_y)±w/2) + the CURRENT ((raw584−d_x)±
    h/2, (raw588−d_y)±w/2).
  - THE TAILS: repaint(0, 0, crect.w, crect.h, FALSE); redraw(); the
    QPainter dtor ×2.
- **REMAINING (the big ones)**: update_v 12604, saveDataList 48964,
  dingyibl 91592, readDataList 19644, loadOriginalImage 15512,
  deleteObject 9264, do_creat_dianxian 5936, find_dianxian_xy 3216,
  procTiming REAL (needs update_t/update_v), the HLS cluster REAL
  (7 functions + runcx), the VLEDraw class (53 symbols), the dialog
  classes (12+), allbl/allcx, new_all_data REAL, update_t, the image
  family, the 2 blocked create*, vleNoteEdit.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gx. do_creat_dianxian REAL (8gJ — the 5936-B wire creation — the dianxian_lian1 two-phase machine + the six terminated-list terminal scans + the slti-498/slti-99 quirks) (opie-vendor 58c0b19b3)
- **8gJ (opie-vendor 58c0b19b3)**: vlecanvasview.cpp/.h. Gate green.
  The biggest function decoded so far (1297 disasm lines) — REAL.
- **THE TWO PHASES** (the dianxian_lian1 gate @0x52F68C — the
  [gp-32036] slot → 0x648378 = **dianxian_lian1**):
- **PHASE B (lian1 == 0 — FIRST ENDPOINT)**: the 500-wire mode-field
  scan (+820: do_found_lian2's 0xff9696fa marker vs 0 = free);
  **THE slti-498 QUIRK**: the 0x52F6BC beqz's DELAY SLOT
  (0x52F6C0 slti v0,t7,498) OVERWRITES the zero v0 before the branch —
  the merge @0x5300E8 accepts the found slot only if **index < 498**
  (slots 498/499 → the message path!); exhaustion → the message path:
  caption **""** (@0x5CF380 — the de−3200 QString ctor) +
  tr('实验室中的导线已经用完了!' @0x5D111C — 25 B — **the ASCII '!'
  \x21 tail, NOT the fullwidth ！**) + warning(this, caption, msg,
  QString(), QString(), QString(), 0, −1) — the machine's **THREE
  identical [slot 0x6451BC] loads** = the CSE'd empty-QString + the
  INLINED defaults (sel1 = 0, sel2 = −1; the 28(sp) −1 = the 8th arg,
  not a spill) → **return 0**. Else **just_obj_no = idx** (the
  [gp-26912] slot → 0x7656F4 — **the wire-index global**; the store @
  0x53010C in the b's delay slot); the scan chain; terminal hit →
  **[wire+8] = id** + do_found_lian1(x,y) (the adoption — lian1 = 1)
  → **return 1**; miss → **return 0** (the click ignored).
- **PHASE A (lian1 != 0 — SECOND ENDPOINT/BENDS)**: the scan chain;
  hit → THE COMMON TAIL (@0x5308B4): **[wire+12] = id ALWAYS** (the
  0x5308E0 delay-slot store — both paths); [wire+8] != id →
  do_found_lian2() (the connection COMPLETE — lian1 = 0 + the +820
  marker + the +824 jie_dot_no counter) → **return 2**; else →
  **return 1** (the self-click). Miss → THE BEND PATH (@0x52FFB4):
  cnt = [wire+816]; **cnt >= 99 → THE RESET** (the slti-99 @0x52FFEC
  — the 100-point cap: +820 = 0, dianxian_lian1 = 0, +816 = 0,
  **m_original.resize(0,0)** — the this+188 QPixmap @0x530914) →
  **return −1** (findObject's tail → the 已超过最大节点数 message);
  else **the count store FIRST** (+816 = cnt+1 @0x53001C), the point
  (x,y) @ +16+8cnt, do_found_lian1(x,y) → return 1.
- **THE SCAN CHAIN** (dcd_find_terminal + dcd_scan_terminals — the
  vendor's six INLINED terminated lists; **the break-on-zero-guard
  ends the WHOLE array loop** (the beqz → the NEXT scan stage), not
  just the record — the create* family fills contiguously from 0):
  1. **fact_two_obj** (200×312 — SPECIAL): the count@+8 = the
    terminator; **k = count−1+(show_sign != 0)** (the t6 = sltu shift
    @0x52F6A0 — the [gp-21516] slot → 0x7656E4 = show_sign); **the
    A/B DUAL point sets share k**: A @+40+8k (id @+28), B @+104+8k
    (id @+32); the origins +12/+16; the A-hit y-upper recheck
    @0x530054 + the B-hit's @0x530070 = the compiler's split of the
    same 4-way box. 2. **fact_ddszkg** (50×104, guard +12; triples
    (id,dx,dy) = (24,28,32),(36,40,44),(56,60,64)). 3.
    **fact_dcjdq** (50×136, guard +12; (40,44,48),(52,56,60),
    (68,72,76),(80,84,88)). 4. **fact_hdbzq** (50×224, guard +12;
    (96,100,104),(124,116,120),(128,132,136),(156,148,152) — **the
    id2/id4 AFTER the pair** — the packed-struct quirk). 5/6. **the
    meters** (200×144, guard +32; (40,44,48),(64,68,72),(76,80,84) —
    the SAME handler targets, the cursor offsets differ).
  - **THE STRICT ±6 BOX** (the slt −6/+6 pairs: x > p−6 && x < p+6 —
    NOT ≤).
  - **THE TABLE MATCHES judge_name's 8fR six-array table** (the same
    arrays, the same guard offsets — independent confirmation).
- **THE HANDLER CLUSTER** @0x530888-0x530CA4: the per-array
  **a1 = [cursor−off]** id loads (the cursors: two_obj P+32+312i,
  ddszkg +56+104i, dcjdq +80+136i, hdbzq +156+224i, meters +76+144i
  — each handler's −off recovers its id); the Phase B **sw ...,8(v1)**
  delay-slot stores; the **848·idx shift chains** ((a<<7 − a<<3 +
  a)<<3 − ... + a = ×848 — the dianxian stride).
- **THE SLOT RESOLUTIONS (this round)**: [gp-32036] → &dianxian_lian1
  (0x648378); [gp-21516] → &show_sign (0x7656E4); [gp-21532] →
  dianxian (0x77C628); [gp-29872] → fact_two_obj (0x7677C8);
  [gp-26912] → **&just_obj_no (0x7656F4)**; [gp-27692] → fact_ddszkg;
  [gp-27356] → fact_dcjdq; [gp-31480] → fact_hdbzq; [gp-28992] →
  fact_3_15vbiao; [gp-22064] → fact_06_3abiao; [gp-29988]/[gp-24332]
  → the runtime-init empty-QString slots (0).
- **REMAINING (the big ones)**: update_v 12604, saveDataList 48964,
  dingyibl 91592, readDataList 19644, loadOriginalImage 15512,
  deleteObject 9264, **find_dianxian_xy 3216** (the next — the
  find_obj_to_move wire phase), the HLS cluster REAL, the VLEDraw
  class, the dialog classes, allbl/allcx, new_all_data REAL, update_t,
  the image family, the 2 blocked create*, vleNoteEdit.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gy. 8gJ-fix (the fact_two_obj origin = +20/+24, NOT +12/+16) + find_dianxian_xy REAL (8gK — the 3216-B wire-endpoint geometry resolver → geoA/geoB) (opie-vendor f1bf0d4ec + 7e643f5d4)
- **8gJ-fix (opie-vendor f1bf0d4ec)**: the 8gK decode exposed an
  off-by-8 in 8gJ's fact_two_obj scan: the machine's record cursor is
  **t2 = rec+8** (the +8 count field), so its [t2+12]/[t2+16] origin
  loads = **+20/+24** — the **xf/yf pair** (the layout's known
  "xf@+20/yf@+24"), NOT +12/+16. Fixed rec[3]/rec[4] → rec[5]/rec[6].
  **Cross-confirmed**: find_dianxian_xy's two_obj handlers
  (@0x523F28/2C — [v0+24]/[v0+20]) read the SAME origin pair — the
  hitbox scan and the coordinate resolution share xf/yf. (The pA/pB
  element pointers were already correct — rec+40+8k / rec+104+8k.)
  **geoA/geoB DECLARED** (@0x6483A8/AC — the wire-anchor outputs).
- **8gK (opie-vendor 7e643f5d4)**: vlecanvasview.cpp/.h. Gate green.
  find_dianxian_xy (this, n, end) REAL — find_obj_to_move's phase-1
  wire test calls it ×4 ((n,1)+(n,2) ×2 pairs).
- **THE DISPATCH**: end == 1 → the b==1 chain (@0x523B3C — compares
  **wire[+8]** = end1); end == 2 → the b==2 chain (@0x523800 —
  **wire[+12]** = end2); else → **return 2** (the dead path — v0 = 2
  from the 0x5237EC delay-slot li). **THE TWO CHAINS ARE THE SAME
  CODE** with a different id source (handler-by-handler verified —
  0x523F00 ≡ 0x523E7C; the tails: @0x523E64 / @0x523B24 — the two
  copies).
- **THE SIX STAGES** (the SAME terminated lists + id offsets as
  do_creat_dianxian's chain — **the DCDTrip tables now SHARED** —
  promoted to file scope, both scanners use them):
  - **fact_two_obj** (the SPECIAL handler @0x523E7C/0x523F00): the
    element = the **LAST** one (k = count−1 — **NO show_sign shift
    here**, unlike the hitbox scan's k = count−1+t6); the A-id match
    ([rec+28]) → the A-set delta (+40/+44); the B-id match ([rec+32])
    → (+104/+108); the origin = **+20/+24** (xf/yf).
  - ddszkg/dcjdq/hdbzq (guard +12, origins +4/+8) + the meters (guard
    +32) — the (id,dx,dy) tables: the ids +24/36/56, +40/52/68/80,
    +96/124/128/156, +40/64/76 — **the handler cluster's per-terminal
    coordinate math = origin + the matched terminal's delta pair**
    (24 handlers @0x523E7C-0x524454).
- **THE OUTPUT**: the shared tail stores **geoA = x; geoB = y** (the
  [gp-32344] slot → 0x6483A8 = geoA; [gp-24432] → 0x6483AC = geoB —
  **the wire anchors**). find_obj_to_move's phase-1 test reads them
  via the slots (0x52475C/0x524768).
- **THE NO-MATCH leftover** (all six exhausted): geoA =
  **&dianxian[n]** (the record POINTER as the anchor — the caller's
  |(int)dist((x,y), geoA) − sum| ≤ 0.008566864 test fails on the
  pointer garbage → **inert**), geoB = stage 6's loop counter (the
  first zero-guard index, or 200). **Transcribed literally** (a
  zero-fill would NOT be inert — dist((x,y),(0,0)) could pass).
- **THE RETURN** (v0 = &geoA — the store-sequence leftover) is
  **DEAD at ALL FOUR call sites** (0x524740/0x524860/0x524B10/
  0x524B2C) — transcribed as (int)&geoA anyway.
- **THE SLOT RESOLUTIONS**: [gp-32344] → &geoA; [gp-24432] → &geoB;
  [gp-29872] → fact_two_obj; [gp-21532] → dianxian; the array slots
  as 8gJ.
- **REMAINING (the big ones)**: **deleteObject 9264** (the next —
  @0x545250), update_v 12604, saveDataList 48964, dingyibl 91592,
  readDataList 19644, loadOriginalImage 15512, the HLS cluster REAL,
  the VLEDraw class, the dialog classes, allbl/allcx, new_all_data
  REAL, update_t, the image family, the 2 blocked create*,
  vleNoteEdit.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38gz. deleteObject DECODED — COMMENT-ONLY (8gL — the 9264-B delete dispatcher — the adjust_key tree + the WIRE path fully decoded) + **THE query-int CORRECTION** + deal_dianxian_data stub (opie-vendor 5374fb9bd)
- **8gL (opie-vendor 5374fb9bd)**: vlecanvasview.cpp/.h +
  nk2messagebox.cpp/.h. Gate green. Comment-only (the 1995-line body,
  7 deal_dianxian_data + 2 query + the name-list allbl blocker).
- **THE PREAMBLE (0x54528C)**: the QString null-attach (the
  [gp-24332] shared-null slot — the beqz → **makeSharedNull()
  @0x546E1C** lazy-init + ref++ into [sp+96] — the function-lifetime
  local); **move_prep_4c4 == 1 → 0x545C80** (the ALTERNATE path — its
  own query @0x545D28 + deal_dianxian_data @0x545E74 + doing
  @0x545EB8); else **m_bgFlag (this+212) = 1** (THE QUIRK — the
  delete sets the bg flag like setBackgroundColor).
- **THE QUERY (0x545390)**: query("", **the object's name** (the
  [gp-32676]−31804 QString → latin1 → tr), **是, 否**, this, 0).
  **THE query-int CORRECTION**: the vendor's query @0x4412DC (388 B)
  **RETURNS int** — the 0x4413B8 `sltiu v0,s0,1` tail =
  **information(...) == 0** (the 8gE-era "void" reading came from a
  call site that ignored it; nk2messagebox.h/.cpp FIXED —
  `return information(...) == 0`). **query == 0 → CANCEL** (the
  [sp+96] null-detach + the epilogue @0x545B38); != 0 → the four
  query-arg cleanups → the dispatch.
- **THE DISPATCH on adjust_key** (the [gp-29680] slot → 0x7656EC;
  the slti-86/82 DEAD artifacts @0x54551C/0x545BA4):
  - < 52 (0x545C28): {1,2} → generic; **[4,9) → WIRE**; **[9,13) →
    0x546F64** (the hdbzq family — 12 = 变阻器); **[13,52) → WIRE**;
    {0,3} → generic.
  - **52..55 → WIRE** (the fact_two_obj family).
  - ≥ 56 (0x545BA0): **== 1000 → 0x5474BC** (the NOTE); **≥ 1001 →
    0x5460BC** (the pic/heihezi range); **[91,95] → WIRE** (the motor
    family — ALSO fact_two_obj); else → **0x545A9C** (generic).
- **THE WIRE PATH (0x54552C — FULLY DECODED)**: the terminated
  wire-list scan (the +820 mode == 0 ends it — the contiguous
  allocation); per wire: **end1 ([wire+8]) ∈ {fact_two_obj[just_obj_
  no]+28 (A), +32 (B)}** (the 39j shift chain) → **deal_dianxian_
  data() + [wire+820] = 0** (the 0x5455E4 DELAY-SLOT store — the
  wire freed); the net-zero s0++/s0−− + the s1/s2 ±847 artifact pair.
  **THE QUIRK: only end1 checked — end2 ([wire+12]) NOT — asymmetric
  with do_creat_dianxian's two-ended connection** (end2-wired objects
  keep their wires).
- **THE RECORD CLEAR (0x54560C)**: j = just_obj_no; **if
  *myallbl-word0 > 0** (the [gp-27840] slot → 0x6498F0 = myallbl —
  the first word = the count/gate) → **[fact_two_obj[j]+8] = 0** (the
  count/terminator clear — the record freed); else skip. Then THE
  NAME-LIST MACHINERY (0x54564C: fromLatin1(" ", −1) @de+1808 +
  QString::find + left — the space-split name-list surgery — **THE
  allbl BLOCKER** — the list lives in myallbl's 680036 B).
- **THE PATHS (mapped, not decoded)**: 0x545A9C (generic); 0x546F64
  (9-12); 0x5474BC (note — deal_dianxian_data @0x5474F4); 0x5460BC
  (≥1001 — deal_dianxian_data @0x54765C + adjustObject @0x5476A4);
  the doing() signals @0x545AC0/0x545EB8.
- **deal_dianxian_data DECLARED + STUBBED** (@0x5C6678, 536 B — the
  ×7 call sites mapped: 0x5455D8/0x545E74/0x545FD0/0x546D1C/
  0x546D88/0x5474F4/0x54765C).
- **REMAINING (the big ones)**: update_v 12604, saveDataList 48964,
  dingyibl 91592, readDataList 19644, loadOriginalImage 15512, the
  HLS cluster REAL (fact_to_obj 2260 / write_answer 2108 / NK2_HLS_fun
  1168 / make_dlk_link 504 / make_dlk_apart 176 / **NK2_Write_hls 28
  — the small one**), the VLEDraw class, the dialog classes,
  allbl/allcx, new_all_data REAL, update_t, the image family, the 2
  blocked create*, vleNoteEdit, deleteObject REAL, find_obj_to_move
  REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38ha. make_dlk_apart + make_dlk_link REAL (8gM — the mode-3 wire pair) + **found_first_jie(int) NAME CORRECTION** + anon40000 + the NK2_Write_hls tail-call doc (opie-vendor ac17b162f)
- **8gM (opie-vendor ac17b162f)**: vlecanvasview.cpp. Gate green.
  The HLS cluster's small pair REAL.
- **make_dlk_apart (@0x5C7228, 176 B — REAL)**: the s0 = i / s1 =
  847·i split (v0 = s3+s1+s0 = &dianxian[i] — the 848i across two
  registers); scan from wire 0; **mode ([w+820]) == 0 → RETURN** (the
  terminated-list end — NOT a skip); mode != 3 → i++; **mode == 3 →
  [w+820] = 0 + deal_dianxian_data() + i UNCHANGED** (the net-zero
  s0−1/+1 @0x5C7294/0x5C72A0 + s1∓847 @0x5C72A4/0x5C72B4 pairs —
  the RE-VISIT of the same wire finds mode == 0 → EXIT). **AT MOST
  ONE mode-3 wire — the FIRST — then return** (the vendor's asymmetry
  vs link's multi-create — transcribed literally).
- **make_dlk_link (@0x5C80B0, 504 B — REAL)**: THE MODE-3 WIRE
  CREATOR (the doing()-prelude's second step). s3 = anon40000 (the
  [gp-20036] slot → 0x7E3E68); s5 = &jie_dot_no (the [gp-31772] slot
  → 0x7656F0); the QString null-attach preamble (inert). **GATE:
  anon40000[entry0].+0 == 0 → return.** OUTER k = 1..499 (s1 =
  &anon40000[k], the 80-stride): entry[k].+0 == 0 → **RETURN** (the
  terminator — not a break); **THE INNER CLEAR (every iteration)**:
  all 500 entries, +0 != 0 → **+4 = 0** (the VISITED reset —
  found_first_jie's gate field); found_first_jie(k) != 0 → skip;
  ELSE CREATE: the first free slot (**NO slti-498 quirk** — the OOB-
  literal i = 500 transcribed); jie_dot_no+1 → w.+824; **w.+8 =
  entry0.+24** (end1 — ALWAYS entry0's); **w.+12 = entry[k].+24**
  (end2); **w.+820 = 3** (THE MODE-3 DLK WIRE — apart's target).
  (The a1 double-duty: the free-index counter, then OVERWRITTEN by
  [s1+24] @0x5C81E8 — the &dianxian[i] already computed.)
- **found_first_jie NAME CORRECTION**: **_Z15found_first_jiei =
  "found_first_jie" (15 chars) + the trailing i = the INT param**
  (the mangled-name rule — the 16-char "found_first_jiei" was the
  miscount; the skeleton's comment updated). DECLARED + STUBBED
  (@0x5C4774, 864 B — the 8gN: the entry[n].+4 == 1 gate + the
  +4 = 1 delay-set @0x5C47E8 + the s0 = dianxian+820 mode cursor +
  the s2 = dianxian+0x67B74 = 0x7E419C global; the stub returns 0 =
  "not found" → link CREATES — the gate-inert direction).
- **anon40000 DECLARED** (@0x7E3E68, 40000 B = 500×80 — +0 the
  active flag/terminator, +4 the VISITED flag, +24 the endpoint
  value — the wire's end1/end2 source).
- **NK2_Write_hls**: the tail-call doc — the 0x58C038 `jr t9` →
  **write_hls (@0x5C4AD4, 1664 B — NOT yet declared; the HLS round)**.
  The stub's empty body = the inert direction.
- **THE PAIR'S SEMANTICS**: link CREATES mode-3 wires (one per k
  where found_first_jie says "not found"), apart removes the FIRST
  mode-3 wire — the doing()-prelude's net effect on the wire array:
  (re)create-then-remove-one. (The full picture lands with the HLS
  cluster round.)
- **REMAINING (the big ones)**: update_v 12604, saveDataList 48964,
  dingyibl 91592, readDataList 19644, loadOriginalImage 15512,
  **the HLS cluster REAL** (write_hls 1664 / fact_to_obj 2260 /
  write_answer 2108 / NK2_HLS_fun 1168 / found_first_jie 864 — the
  link+apart pair DONE), the VLEDraw class, the dialog classes,
  allbl/allcx, new_all_data REAL, update_t, the image family, the 2
  blocked create*, vleNoteEdit, deleteObject REAL, find_obj_to_move
  REAL, procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38hb. found_first_jie REAL (8gN — the 864-B recursive endpoint-reachability DFS — the four-block wire chain + the visited-marked recursion) (opie-vendor d5ac588bc)
- **8gN (opie-vendor d5ac588bc)**: vlecanvasview.cpp. Gate green.
  found_first_jie(int n) REAL — make_dlk_link's gate.
- **THE GATES**: anon[entry0].+0 == 0 → 0; **anon[n].+4 == 1 → 0**
  (the VISITED guard); then **anon[n].+4 = 1** (the 0x5C47E8
  delay-slot mark — the recursion guard: each entry visited ≤ once
  per tree; make_dlk_link's inner clear resets between k's).
- **X = anon[n].+24, Y = anon[n].+28** (the entry's TWO endpoint
  fields — **the +24/+28 pair the 8gM wire creation reads**);
  A24/A28 = anon[entry0].+24/+28 (the target pair).
- **THE WIRE SCAN** (all 500; the **mode == 0 → return 0**
  terminated-list style; the s2 bound = dianxian+0x67B74 =
  &dianxian[500].+820 — the lui-0x6 + 31604 = 0x67B74 split): per
  wire (e1 = +8, e2 = +12) **THE FOUR BLOCKS** in the machine's
  fall-through DAG:
  - **A (e1 == X, @0x5C4850)**: e2 ∈ {A24,A28} → 1; else ffj_scan(e2);
    then e2 == X → B; else the C-chain.
  - **B (e2 == X, @0x5C48EC)**: e1 ∈ {A24,A28} → 1; else ffj_scan(e1);
    then e1 == Y → C'; else the D-check.
  - **C' (e1 == Y, @0x5C4984)**: e2 ∈ {A24,A28} → 1; else ffj_scan(e2);
    then e2 == Y → D; else the next wire.
  - **D (e2 == Y, @0x5C4A18)**: e1 ∈ {A24,A28} → 1; else ffj_scan(e1);
    then the next wire (the s0+=848 delay @0x5C4A98).
- **ffj_scan** (the 4 copies — 0x5C487C/0x5C4914/0x5C49AC/0x5C4A44):
  j = 0..499 (the anon[j].+0 == 0 terminator / the 500 bound); the
  FIRST j with anon[j].+28 or +24 == otherEnd → **found_first_jie(j)**
  — **the RECURSION; its 0 → the scan STOPS (the block's exit — NOT
  j+1)**; its 1 → return 1. (The a0 = j at the 4 jalrs.)
- **THE RETURNS**: 1 = "found/connects" (the 0x5C4AAC li v0,1); 0 =
  the 0x5C4AB8 epilogue. **THE SEMANTICS: "does entry n reach
  entry0's endpoints via the wires + the anon endpoint graph?"** —
  make_dlk_link creates a mode-3 wire ONLY where this says NO (the
  link = the missing connection).
- **THE goto STRUCTURE** mirrors the machine's block DAG exactly (the
  A-exit/B-exit/C'-exit merges @0x5C48D4/0x5C496C/0x5C4A10 — the
  B-exit's e1==Y → C' direct, the C'-exit's e2==Y → D direct).
- **REMAINING (the big ones)**: update_v 12604, saveDataList 48964,
  dingyibl 91592, readDataList 19644, loadOriginalImage 15512,
  **the HLS cluster REAL** (write_hls 1664 — **the next** / fact_to_obj
  2260 / write_answer 2108 / NK2_HLS_fun 1168 — link+apart+ffj DONE),
  the VLEDraw class, the dialog classes, allbl/allcx, new_all_data
  REAL, update_t, the image family, the 2 blocked create*,
  vleNoteEdit, deleteObject REAL, find_obj_to_move REAL, procTiming
  REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38hc. write_hls DECODED — COMMENT-ONLY (8gO — the 1664-B model-array painter — the nine-phase map + the three constant doubles + the b/answer/a slot resolutions) (opie-vendor 13d687ac9)
- **8gO (opie-vendor 13d687ac9)**: vlecanvasview.cpp. Gate green.
  write_hls comment-only (the phase 6-9 constant-paint register flow
  needs one more pass). (The write_answer stub accidentally consumed
  by the first edit — RESTORED same round.)
- **SLOTS**: T4 = 0x7FCAA8 (the 24-B-entry builder); **U0 = b
  (0x9E7E20 — the [gp-20368] slot); U1 = answer (0x9E95A0 — the
  [gp-28412] slot); U2 = a (0x7FDA58 — the [gp-30516] slot — the
  2000008-B model array)**; I/J = hls_I/hls_J (0x7FDA50/54).
- **PHASE 1**: hls_J = 0; hls_I = 0 (the 0x5C4B0C delay); the
  terminated-wire scan: per active wire clear **+832/+836/+840/+844**.
- **PHASE 2**: the anon scan (all 500 — the [+0] != 0 gate): per
  active entry clear **+36/+40/+48..+76** (**SKIP +44** — the quirk).
- **PHASE 3 — THE T4 BUILDER**: the terminated anon scan: per active
  entry the 24-B T4 entry = **{id, anon+24, id+1, anon+28, id+2,
  anon+32}** (id = a3 = 1, 4, 7... += 3 — the 1501 cap = 500×3+1);
  **the ids written BACK to anon +36/+40/+44** (found_first_jie's
  +24/+28 read — the same fields).
- **PHASE 4**: the terminated-wire scan: **wire.+8 = a3 (END1
  REWRITTEN!)**; the T4 wire region (the 8-B entries after the anon
  region — the cursor = T4 + 8·a3): **{counter, wire.+4}** (the
  sentinel); a3++.
- **PHASE 5 (a3 > 0) — THE RESET**: for a0 = 0..a3−1: zero **8·a3
  bytes at a + 4008·a0** (the row stride = 4008 = the answer size!);
  zero b[a0] (8 B); zero answer[a0] (8 B).
- **PHASES 6-9 — THE CONSTANT PAINT** into `a` at **((row + id) << 3)
  + a** (the row = 501 words = 4008 B stride; the id = the T4
  counter — the anon +36/+40/+44 or the wire +8):
  - **THE THREE CONSTANT DOUBLES** (the §38fk double-word pairs —
    the lwc1/swc1 WORD-wise copies preserve the patterns):
    **0.1585732123388423** (de−11344 = 0x5CD350 —
    {0x84822CC6, 0x3FC44C20}), **−1.0** (de+16416 = 0x5D4020 —
    {0, 0xBFF00000}), **−1e-08** (de+9520 = 0x5D2530 —
    {0xE2308C3A, 0xBE45798E} — the epsilon).
  - Phase 6: the anon scan — the 0.15857/−1.0/−1e-08 pairs +
    neg.d(anon+8)/anon+12 + anon+16/+20; **hls_I = the entry counter**.
  - Phase 7: the wire scan — the T4+12/+8 region SEARCH by wire.+8/
    +12 (the 501-bound walks → t7/t6); the `a` stores; **hls_I = the
    wire counter**.
  - Phase 8: the anon×wire matrix — per active anon (the row a0 +=
    501): the terminated-wire scan: **wire.+8 == anon+24 OR wire.+12
    == anon+24 → a[(a0 + wire[828])·2] = the −1.0 pair** (the
    0x5C5104); the entry's own row: a[(a0 + anon[44])·2] = the pair;
    **hls_I = the counter**.
  - Phase 9: the MIRROR (the anon.+28 key — the 0x5C5124) + THE TAIL
    (0x5C5090): the final 0.15857 store at ((hls_I·501) << 3) + a +
    8/+12; **if (hls_I < 2)**: zero 2×8 bytes at a+16; return 0.
- **THE wire[+828] FIELD** — the index between the +824 counter and
  the +832..844 cleared zone (the phase 8/9 row index).
- **REMAINING (the big ones)**: update_v 12604, saveDataList 48964,
  dingyibl 91592, readDataList 19644, loadOriginalImage 15512,
  **the HLS cluster REAL** (fact_to_obj 2260 / write_answer 2108 /
  NK2_HLS_fun 1168 / **write_hls REAL — the phase 6-9 pass**), the
  VLEDraw class, the dialog classes, allbl/allcx, new_all_data REAL,
  update_t, the image family, the 2 blocked create*, vleNoteEdit,
  deleteObject REAL, find_obj_to_move REAL, procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38hd. NK2_HLS_fun DECODED — COMMENT-ONLY (8gP — the 1168-B iterative solver — **S1 = over** + the 0.15857 pivot + the 4008/4016 row elimination) (opie-vendor 6a7d25506)
- **8gP (opie-vendor 6a7d25506)**: vlecanvasview.cpp. Gate green.
  NK2_HLS_fun comment-only (the dense FP flow needs a full trace).
- **SLOTS**: **S1 = over (0x9E8DC8 — the [gp-27700] slot — the 2004-B
  initGlobalVar array!)**; t4 = b (0x9E7E20); t3 = a (0x7FDA58);
  [gp-28412] = answer; s2 = sp+24 (the 2004-B local = 501 doubles).
- **PREAMBLE**: memset(over, 0, **hls_I×4 + 4**); memset(local, 0,
  2004); **hls_I <= 0 → RETURN** (the gate).
- **THE CONSTANTS**: f18 = lwc1 de−11344, f19 = lwc1 de−11340 —
  **the 0.1585732123388423 double-word pair** (write_hls's
  constant!); **f19 = THE DEAD LOAD** (the upper word — never
  consumed); f18 → f10/f20/f4 (mov.d). **THE OPEN QUESTION: the
  lwc1 32-bit load's upper-32-bits semantics — the zero-extended
  denormal (≈4.24e-318) vs the pair reading — the REAL round's full
  trace settles it.** (f19's deadness hints the compiler loaded the
  pair but consumed only f18 — the denormal reading may be the
  vendor's actual behavior.)
- **THE PHASES**: (2) THE over SEARCH (the k = 1..hls_I loop: over[k]
  == 0 → 0x5C248; == 1 → k++; the over[2..] scan; **over[k] = s3**
  the found-slot store @0x5C1AC); (3) **THE b SCALING** (f2 = f10/f0
  div; per element: b[i] == 0 → skip; else **b[i] = f2 × b[i]**);
  (4) **THE RUNNING-MIN** (abs.d |a[i]| + c.le.d f6,f2 — the min
  tracker f6/s3/s4; the 0x5C2D4 pair store); (5) THE LOCAL COPY (per
  i < hls_I: local[i] = the v1 pair — the 2004-B buffer → the
  epilogue); (6) **THE SOLVER LOOP** (the t1 = 1..hls_I+1 outer
  iterations looping back to 0x5C118 — f0/f1/f6 reset: the b scaling
  + **THE ROW ELIMINATION**: [a2] = [a2] − f4×f0 + [a0] = [a0] −
  f4×f2 — the t5 = 4016+a / v1 += 4008 / a0 = b+8 strides — **the
  4008/4016 = the answer-size row structure**; the 0.15857 const as
  the pivot comparison (c.eq.d f0,f6 with f6 = f20); the 0x5C4B0
  path).
- **THE SEMANTICS (shape)**: **an hls_I-iteration Gaussian-style
  solver over the b/answer/a arrays (the 4008-B rows) with the
  0.15857 pivot constant, over as the free-slot/index tracker, the
  2004-B local as the pair buffer.**
- **REMAINING (the big ones)**: update_v 12604, saveDataList 48964,
  dingyibl 91592, readDataList 19644, loadOriginalImage 15512,
  **the HLS cluster REAL** (fact_to_obj 2260 / write_answer 2108 /
  write_hls + NK2_HLS_fun REAL passes), the VLEDraw class, the dialog
  classes, allbl/allcx, new_all_data REAL, update_t, the image
  family, the 2 blocked create*, vleNoteEdit, deleteObject REAL,
  find_obj_to_move REAL, procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38he. fact_to_obj DECODED — COMMENT-ONLY (8gQ — the 2260-B fact→anon converter + the citie sin() force — the **1e+30 sentinel** + the lwc1 upper-bits question) (opie-vendor 9d4d0f023)
- **8gQ (opie-vendor 9d4d0f023)**: vlecanvasview.cpp. Gate green.
  fact_to_obj comment-only (the phase-3 sin() physics has the lwc1
  ambiguity — the full FP trace needed).
- **PHASE 1**: **anon40000 FULLY ZEROED** (all 500 × 80-B entries —
  the 20-word unrolled clear @0x5C5DDC).
- **PHASE 2 — fact_ddszkg → anon** (the terminated [rec+12]-guard
  scan @0x5C5E48): per record **TWO anon entries** (s3, t4 = s3+1);
  **t3 = [rec+20] selects which of the pair gets the 1e+30 pair vs
  ZERO at +8/+12**: **de+16424/16428 = {0x39A08CEA, 0x46293E59} =
  1e+30 — THE "INFINITE" sentinel** (§38fk double-word pair); t3 == 1
  → anon[s3].+8/+12 = 0 + anon[t4] = 1e+30; t3 == 2 → the mirror
  (the 0x5C5F64); else both 1e+30. The copies: **[rec+24/+36/+48] →
  anon[s3].+24/+28/+32**; **[rec+40/+44/+56] → anon[t4].+24/+28/
  +32**; the +16/+20 = 0. (The anon[s3].+0 on the t3 != 1 paths = the
  PREVIOUS iteration's [v0] = t1 store — the entry chain.)
- **PHASE 3 — fact_two_obj → anon + THE CITIE FORCE** (the terminated
  [rec+8]-count scan @0x5C5F70): **THE sin() PHYSICS**: the
  +264/+268/+272/+276/+280/+284 double group (neg.d/mul.d → **the
  +240/+244 store — THE dbl@240 FIELD procTiming auto-clears**
  (|val| > 4.434e-05)!); then **sin([s0+256] −
  0.00045083818272095844 (de−11800/−11796 = {0x4025A800,
  0x3F3D8BCF}))** × the multipliers → the +240/+244 (the TWO sin
  sites @0x5C6094/0x5C60F8 = the two record shapes). **THE lwc1
  AMBIGUITY: `lwc1 $f0,256(s0)` loads the LOW word only (the MIPS
  spec — the upper 32 bits UNCHANGED) — the sin argument's upper
  word = the PREVIOUS f0 content — reproducible ONLY by the exact
  instruction sequence (a C union-load would differ) — THE REAL
  ROUND'S trace settles the intent.** (The same question as 8gP's
  f18.)
- **PHASES 4-7**: **fact_dcjdq/fact_hdbzq/fact_3_15vbiao/
  fact_06_3abiao → anon** (the 0x5C621C/0x5C6308/0x5C6440/0x5C64F8
  heads — the SAME phase-2 conversion shape; the anon index s3
  continues across the phases).
- **THE SEMANTICS**: **"rebuild anon40000 from the six fact arrays
  (the jiei endpoint graph — make_dlk_link/found_first_jie's input) +
  recompute the citie (type-91) force dbl@240 via sin()"** — the
  prelude's state-refresh step. (The single return @0x5C65C4.)
- **REMAINING (the big ones)**: update_v 12604, saveDataList 48964,
  dingyibl 91592, readDataList 19644, loadOriginalImage 15512,
  **write_answer 2108 (the last HLS cluster function)** + the
  write_hls/NK2_HLS_fun/fact_to_obj REAL passes (the lwc1 trace),
  the VLEDraw class, the dialog classes, allbl/allcx, new_all_data
  REAL, update_t, the image family, the 2 blocked create*,
  vleNoteEdit, deleteObject REAL, find_obj_to_move REAL, procTiming
  REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38hf. write_answer DECODED — COMMENT-ONLY (8gR — the 2108-B answer writer — THE INVERSE of fact_to_obj) + **THE lwc1 CONVENTION EMPIRICALLY RESOLVED** (opie-vendor ff6320a3f)
- **8gR (opie-vendor ff6320a3f)**: vlecanvasview.cpp. Gate green.
  write_answer comment-only (the 8-phase anon→facts rebuild).
- **THE lwc1 CONVENTION — RESOLVED (the 8gP/8gQ open question)**:
  the toolchain test (gcc 4.1.2 mipsel + qemu, the 8gR probes):
  the double 0.1585732123388423 ({0x84822CC6, 0x3FC44C20})
  **ROUND-TRIPS EXACTLY** through the lwc1-pair load + sub.d/mul.d/
  add.d (x−0.0 and x×1.0 preserve the bits; x+x doubles the
  exponent correctly: {0x3FD44C20, 0x84822CC6}). **The vendor's asm
  pattern (lwc1 lo + lwc1 hi + .d ops) = my toolchain's C-double
  codegen = behaviorally identical** — the "upper-bits ambiguity"
  is the toolchain's standard self-consistent convention (gcc's own
  `double x = *a - *b` emits the SAME lwc1-pair + sub.d). **The
  NK2_HLS_fun/fact_to_obj/write_answer REAL rounds proceed with
  plain C doubles** — the pair registers are the convention, not a
  bug. (The f19 "dead load" = the pair's high word — consumed
  implicitly by the .d ops.)
- **write_answer (@0x5C515C, 2108 B) — THE INVERSE OF fact_to_obj**:
  it REBUILDS the six fact arrays FROM anon40000 (+ the answer-
  derived values). Single return @0x5C5990; **NO QString** (the
  operator= sites @0x5C5B6C/0x5C5D48 belong to deal_fact_dcjdq_data
  @0x5C5AF4 — the next symbol).
- **PHASE 1**: the terminated-wire scan: **wire.+832/+836 =
  answer[wire.+8]** (end1 = the write_hls phase-4 counter — **the
  +832/+836 pair write_hls phase 1 CLEARED** — the pair!).
- **PHASE 2**: the anon scan (the [+0] != 0 gate, all 500):
  **anon.+48..+63 = the THREE pairs at answer[anon.+36/+40/+44]**
  (the write_hls phase-3 ids); **anon.+64..+71 = pair3;
  anon.+72/+76 = sub.d(pair1, pair3)** (the convention-resolved
  double subtraction).
- **PHASE 3 — fact_two_obj ← anon** (the cursor a1 = rec+8): the id
  matches **[rec+28]/[rec+32]/[rec+36] vs anon.+24/+28/+32** →
  **rec.+288/+292 = anon.+48/+52; rec.+296/+300 = anon.+56/+60;
  rec.+304/+308 = anon.+64/+68** — **THE +304/+308 = THE
  SHORT-CIRCUIT DOUBLE GROUP** (the findObject threshold pair's
  home — the summary's "+304/308 dbl" field!). The match-chain bne
  fall-throughs (multiple stores can fire).
- **PHASE 4 — fact_ddszkg ← anon** (the cursor rec+12): rec.+72..
  +100 = the anon.+48..+60 pairs (the 3 terminals' answer values).
- **PHASE 5 — fact_dcjdq ← anon** (the cursor rec+12): rec.+96..
  +132 = the anon.+48..+68 pairs (the 4-5 terminals).
- **PHASES 6-8**: fact_hdbzq/fact_3_15vbiao/fact_06_3abiao ← anon
  (the same shape; phase 8's cursor a0 = **rec+32** — the meter
  guard offset; the rec.+112/+116 stores @0x5C5978/0x5C5980).
- **THE SEMANTICS**: **"rebuild the six fact arrays' terminal-point
  answer-values from anon40000's +48..+76 zone (the answer[3-id]
  triple + the sub.d) + the wires' +832/+836 = answer[end1]"** —
  the prelude's state-writeback step (fact_to_obj: facts→anon;
  write_answer: anon→facts). **THE HLS CLUSTER IS NOW FULLY MAPPED**
  (6 functions + found_first_jie; 3 REAL — make_dlk_apart/make_dlk_
  link/found_first_jie; 4 comment-only — write_hls/NK2_HLS_fun/
  fact_to_obj/write_answer; NK2_Write_hls = the write_hls tail-call
  doc).
- **REMAINING (the big ones)**: update_v 12604, saveDataList 48964,
  dingyibl 91592, readDataList 19644, loadOriginalImage 15512, the
  HLS REAL passes (the convention resolved — plain C doubles), the
  VLEDraw class, the dialog classes, allbl/allcx, new_all_data REAL,
  update_t, the image family, the 2 blocked create*, vleNoteEdit,
  deleteObject REAL, find_obj_to_move REAL, procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38hg. find_obj_to_move phase 1-2 re-decode (8gS — **THE COLLINEARITY CONSTANT CORRECTED**: 0.1585732123388423, NOT mouseRelease's K) + the slot resolutions confirmed (opie-vendor 1a8945c41)
- **8gS (opie-vendor 1a8945c41)**: vlecanvasview.cpp, comment-only
  (the 8gG re-decode of phases 1-2; phases 3-5 remain deferred).
- **THE COLLINEARITY CONSTANT CORRECTED**: the 8gG map claimed
  "<= 0.008566864 (mouseRelease's K — {0x054FD1AC, 0x3F818B81} @
  0x5CD2B0/B4)". **WRONG** — the 8gS re-decode (@0x5246B8/0x5246C8:
  lwc1 de−11344/−11340 → f28/f29 → mov.d f26) shows the test
  (@0x524850 c.le.d f0,f26) uses **0.1585732123388423** (the
  de−11344/−11340 pair = {0x84822CC6, 0x3FC44C20} @0x5CD350/54 —
  the 0.15857 constant **SHARED with write_hls/NK2_HLS_fun/
  fact_to_obj** — the simulation's universal tolerance). The K pair
  (0x5CD2B0) is a DIFFERENT constant (mouseRelease's).
- **PHASE 2 GEOMETRY (confirmed)**: the THREE sqrt distances —
  dist(geoA, point1), dist((x,y), geoA), dist((x,y), point1); the
  test **|(int)dist(geoA, point1) − (dist((x,y), geoA) +
  dist((x,y), point1))| <= 0.15857** (the **point-on-segment /
  collinearity** check — (x,y) lies on the geoA—point1 segment);
  endpoint 1 = point1 (rec+16/rec+20, index 0); endpoint 2 = the
  LAST point ((106n + count − 1)<<3 + dianxian — [sp+32] = 105n,
  [sp+24] = n, the +847n/848n counter triple); the hit → 0x5252A4.
- **PHASE 1 (confirmed — the ±9 strict box; the slots)**:
  [gp-21924]→&move_prep_4c8 (0x6484C8); [gp-25124]→&moving
  (0x64837C); [gp-27628]→&move_prep_4c4 (0x6484C4); [gp-29680]→&
  adjust_key; [gp-26912]→&just_obj_no; [gp-20668]→&ddszkg_station
  (0x64835C); [gp-32344]→&geoA; [gp-24432]→&geoB. The hit:
  move_prep_4c8 = n; moving = 1; adjust_key = −1; just_obj_no = the
  point index (the 0x524618/0x52461C a2++/a2-- net-zero quirk);
  move_prep_4c4 = 1; return 1.
- **THE 0.15857 CONSTANT'S ROLE (the emerging picture)**: it's the
  simulation's universal tolerance — write_hls paints it into `a`,
  NK2_HLS_fun pivots on it, fact_to_obj's sin() offset references
  its neighborhood, and find_obj_to_move's collinearity test uses
  it. (The 4.434e-05 procTiming auto-clear + the 0.008566864 K are
  the OTHER tolerances — distinct constants.)
- **REMAINING**: find_obj_to_move phases 3-5 (the note box /
  fact_two_obj type dispatch / the meter scans) + REAL; update_v
  12604, saveDataList 48964, dingyibl 91592, readDataList 19644,
  loadOriginalImage 15512, the HLS REAL passes (the lwc1 convention
  resolved — plain C doubles), the VLEDraw class, the dialog
  classes, allbl/allcx, new_all_data REAL, update_t, the image
  family, the 2 blocked create*, vleNoteEdit, deleteObject REAL,
  procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38hh. find_obj_to_move phases 3-9 re-decode (8gT — the per-array ASYMMETRIC origin box table + the fact_two_obj MOTOR dispatch oddity) (opie-vendor ebc8b9939)
- **8gT (opie-vendor ebc8b9939)**: vlecanvasview.cpp/.h, comment-only
  (the 8gG phases 3-5 re-decode + enrichment). Gate green.
- **PHASE 3 (note array, 0x7661E8, 100×56, @0x524C88)**: the flag@0
  gate; the **x1 < x < x1+w && y1 < y < y1+h STRICT box** (rec+4/+8/
  +12/+16); the a1 = x−x1 drag delta (the d_x/d_y source) → the
  0x525284 hit.
- **PHASE 4 (fact_two_obj MOTOR scan, 200×312, walker @+8, @0x524D0C)**:
  **the [+8] field is POLYMORPHIC — for the MOTOR records it's the
  TYPE ∈ {93,94,95}** (the v0−93 < 3 sltiu @0x524DA0 — JLFDJ/ZLDDJ/
  ZLFDJ); records with [+8] == 0 or ∉ {93,94,95} SKIP straight to the
  next array (the 0x524D24 beqz). **THE ODDITY (documented, deferred)**:
  the element index 8×(39i + count−1) with count = the TYPE (93/94/95)
  → a2 = rec_i + 736..752 = **rec_{i+2} + 112..120 — OUT OF RECORD**
  (the box reads [a2+168]/[a2+172] = rec_{i+2}+280/+284 — the
  write_answer phase-3 SHORT-CIRCUIT fields!) — the vendor's
  polymorphic-layout arithmetic; **needs runtime data to resolve** (the
  connection records — count ≤ 39 — stay in-record: 8×38 = 304 < 312).
- **THE 8gT BOX TABLE (phases 5-9 — the ASYMMETRIC per-array origin
  boxes, all STRICT slt)**:
  | array | size | walker | x box | y box | hit |
  | fact_06_3abiao | 200×144 | @+32 | rec+4−30..+27 | rec+8−30..+27 | 0x525264 |
  | fact_3_15vbiao | 200×144 | @+32 | rec+4−30..+27 | rec+8−30..+27 | 0x5251E8 |
  | fact_hdbzq | 50×224 | @+12 | rec+4−48..+48 | rec+8−19..+19 | 0x5253A0 |
  | fact_dcjdq | 50×136 | @+12 | rec+4−21..+21 | rec+8−14..+14 | 0x525380 |
  | fact_ddszkg | 50×104 | @+12 | rec+4−26..+26 | (y follows) | — |
  (The origins = [a1−28]/[a1−24] (meters) or [a1−8]/[a1−4] (the
  @+12 walkers) = rec+4/rec+8.)
- **THE adjust_key VALUES** the handlers write (the 8gG list): 41
  (PuTongFuTeBiao) / 51 / 1000 (note) / 71 (ddszkg) / 4000 / 81 / 12
  (BianZhuQi) / 1 / −1 (wire) — the type-tag dispatch.
- **THE SCAN ORDER**: note → fact_two_obj motors → 06_3abiao →
  3_15vbiao → hdbzq → dcjdq → ddszkg (phases 3-9); phases 1-2 (the
  8gS): the ±9 dianxian point scan + the 0.15857 collinearity wire
  geometry. **The REAL implementation deferred** (the phase-4 motor
  oddity needs runtime data; the hit-handler result blocks need the
  full decode).
- **REMAINING**: find_obj_to_move REAL (the phase-4 oddity + the hit
  handlers); update_v 12604, saveDataList 48964, dingyibl 91592,
  readDataList 19644, loadOriginalImage 15512, the HLS REAL passes
  (the lwc1 convention resolved), the VLEDraw class, the dialog
  classes, allbl/allcx, new_all_data REAL, update_t, the image
  family, the 2 blocked create*, vleNoteEdit, deleteObject REAL,
  procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38hi. find_obj_to_move COMPLETE (~12 scans — 8gU/8gU-fix) + **THE PHASE-4/10 BLOCKER** (the create*-family +4=type/+8=flag vs the scan's [rec+8]∈{91-95} test) (opie-vendor 727b582a9 + 0a23aca17)
- **8gU (opie-vendor 727b582a9) + 8gU-fix (0a23aca17)**: the find_obj_to_move
  map completion. **THE 8gU PROCESS SLIP**: the comment enrichment added
  a premature `*/` (the stray-'@' compile error); the commit's gate passed
  on the STALE 8gT binary (the make failure wasn't caught). FIXED in
  8gU-fix (the `*/` removed; BUILD OK verified + gate re-run green).
  **LESSON: always verify BUILD OK before the commit.**
- **THE ~12-SCAN TABLE (complete)**: (1) ±9 dianxian points; (2) 0.15857
  collinearity wire; (3) note x1/w/y1/h; (4) two_obj **[rec+8]∈{93,94,95}**;
  (5) 06_3abiao −30/+27; (6) 3_15vbiao −30/+27; (7) hdbzq −48/+48 &
  −19/+19; (8) dcjdq −21/+21 & −14/+14; (9) ddszkg −26/+26 & **−17/+17**
  (the 8gU y-box); (10) two_obj **[rec+8]∈{91,92}** (citie); (11) two_obj
  connections (ALL [rec+8] != 0); (12) **pic center±half** (0x648934,
  200×16, the [gp-21540] slot — the (v1>>31+v1)>>1 rounding center).
- **THE COMMON HIT HANDLER (the drag-start @0x525204)**: (1) adjust_key =
  <type>; (2) just_obj_no = <idx>; (3) d_x = x−origin_x, d_y = y−origin_y
  (the [gp-24960]→d_x 0x648370, [gp-29204]→d_y 0x648374); (4) moving = 1;
  (5) old_x = x, old_y = y (the [gp-25968]/[gp-28448] slots); (6) return 1.
- **THE PHASE-4/10 BLOCKER (the 8gU investigation)**: the create* family
  (createXianQuanChiTie/ZhiLiuDianDongJi/JiuLiuFaDianJi/ZhiLiuFaDianJi/
  DianChi9V — all VERIFIED) sets **e[1] (+4) = the TYPE** (91/94/93/95/25)
  and **e[2] (+8) = the scan-FLAG** (0 = empty → 1 = used). **BUT
  find_obj_to_move's phase-4/10 scans test [rec+8] (the FLAG, ∈ {0,1})
  against the TYPE values {93,94,95} / {91,92}** — **which NEVER matches
  a 0/1 flag**. So either: (a) the phase-4/10 scans are **DEAD vendor
  code** (the test never fires — motors/citie hit-tested elsewhere or not
  at all via this path), or (b) [rec+8] is polymorphic for some record
  family I can't resolve statically. **THE element arithmetic confirms
  the confusion**: for flag=1, the element index 8×(39i + flag−1) = 312i
  → a2 = rec_i (the record itself) — but the type test (flag−93 < 3)
  skips it anyway. **find_obj_to_move REAL is BLOCKED on this** (needs
  runtime data — the actual fact_two_obj contents — or the dead-code
  confirmation).
- **REMAINING**: find_obj_to_move REAL (BLOCKED — the phase-4/10 flag/type
  contradiction); update_v 12604, saveDataList 48964, dingyibl 91592,
  readDataList 19644, loadOriginalImage 15512, the HLS REAL passes (the
  lwc1 convention resolved), the VLEDraw class, the dialog classes,
  allbl/allcx, new_all_data REAL, update_t, the image family, the 2
  blocked create*, vleNoteEdit, deleteObject REAL, procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38hj. find_obj_to_move map COMPLETE (8gV — the phase-2 two-pass/sub-path structure + the unified hit + the ddszkg station selector + the two_obj computed adjust_key; the REAL deferred with reasons) (opie-vendor f6b6c293c)
- **8gV (opie-vendor f6b6c293c)**: vlecanvasview.cpp, comment-only
  (the map completion). BUILD OK verified + gate green.
- **THE PHASE-2 TWO-PASS STRUCTURE**: phase 1 (0x524548) + phase 2
  (0x5246B0) = TWO PASSES over the SAME terminated wire list (the
  mode == 0 → next phase): phase 1 = the ±9 POINT scan (mode 1/4);
  phase 2 = the collinearity GEOMETRY (the walker RESTARTS at
  dianxian+820).
- **THE PHASE-2 SUB-PATHS**: mode==1 && count!=0 → 0x524740
  (endpoint1 → endpoint2 → segment loop); count==0 (mode 1 or 4) →
  0x524B10 (endpoint1 + endpoint2 ONLY — no segment loop); mode==4 &&
  count!=0 → SKIP (the 0x524738 bne s4,1).
- **THE UNIFIED PHASE-2 HIT (all three sub-paths): move_prep_4c4 = 1
  (the mode/s6 — always 1), move_prep_4c8 = n, adjust_key = −1,
  return 1** (the s4/s6 register tangle resolves to 1 consistently —
  the 8gV finding). (Phase 1's hit differs: + just_obj_no = the point
  index + moving = 1.)
- **THE ddszkg STATION SELECTOR (the 0x5252E4 handler — the only scan
  whose hit does more)**: adjust_key = 71 + the common drag-start,
  THEN **ddszkg_station = y < (a3−10) → 0; else x < t0 → 1; else → 2**
  (the 3-way station position from the click).
- **THE two_obj COMPUTED adjust_key (0x525234/0x5252C8): adjust_key =
  [fact_two_obj + 8·elem + 4]** (for a count=1 connection = rec+4 =
  the record's TYPE) + just_obj_no = t1.
- **THE EXACT adjust_key MAP**: 41 = 3_15vbiao; 51 = 06_3abiao; 1000 =
  note; 71 = ddszkg (+ station); 4000 = pic; 81 = dcjdq; 12 = hdbzq;
  two_obj = the computed [rec+8·elem+4]; −1 = the wire.
- **THE REAL DEFERRAL (the 8gV decision)**: the phase-4/10 [rec+8]∈
  {91-95}-vs-flag contradiction (dead-code oddity — the create* family
  puts type at [rec+4], flag at [rec+8]) + the phase-2 two-pass/sub-
  path tangle + the gate-inert (mouse-driven) unverifiability. **THE
  MAP IS COMPLETE** — a future REAL is a pure transcription; the
  runtime data would settle the phase-4/10 semantics.
- **REMAINING**: find_obj_to_move REAL (map complete — the pure
  transcription pending the runtime data); update_v 12604, saveDataList
  48964, dingyibl 91592, readDataList 19644, loadOriginalImage 15512,
  the HLS REAL passes (the lwc1 convention resolved), the VLEDraw
  class, the dialog classes, allbl/allcx, new_all_data REAL, update_t,
  runcx 3672 + VLEProgramWnd (unblocks doing()), the image family,
  the 2 blocked create*, vleNoteEdit, deleteObject REAL, procTiming
  REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38hk. **find_obj_to_move REAL (8gW — the ~12-phase hit-test dispatcher — THE MOUSE-INTERACTION PATH COMPLETE)** (opie-vendor c2d30e3e6)
- **8gW (opie-vendor c2d30e3e6)**: vlecanvasview.cpp/.h. BUILD OK
  (verified — the full rebuild) + gate green. **THE ~350-line
  transcription of the 8gS/T/U/V map — the mouse-interaction hub.**
- **THE HELPERS**: fotm_collinear (the |(int)dist(a,b) −
  (dist(p,a)+dist(p,b))| <= **0.1585732123388423** point-on-segment
  test — the 8gS corrected constant); fotm_hit (the common drag-start
  @0x525204: adjust_key/just_obj_no/d_x/d_y/moving/old_x/old_y).
- **THE ~12 PHASES (all transcribed)**:
  - P1: the ±9 dianxian POINT scan (mode 1/4) → move_prep_4c8 = i;
    moving = 1; adjust_key = −1; just_obj_no = the point index;
    move_prep_4c4 = 1.
  - P2: the collinearity wire GEOMETRY — the sub-paths (mode1&&cnt!=0
    → endpoint1+endpoint2+segment; cnt==0 → anchor1—anchor2;
    mode4&&cnt!=0 → skip) + the unified hit (move_prep_4c4 = 1;
    move_prep_4c8 = i; adjust_key = −1).
  - P3: the note box (x1<w/y1<h) → adjust_key 1000.
  - **P4/P10: the fact_two_obj MOTOR (93-95) / CITIE (91-92) scans —
    DEAD (transcribed faithfully)**: the [rec+8] flag (0/1) never
    matches the type values → the first record falls through (the
    8gV/8gHI finding).
  - P5/P6: the meters (06_3abiao/3_15vbiao, −30/+27) → 51/41.
  - P7/P8: hdbzq (−48/+48 & −19/+19) → 12; dcjdq (−21/+21 & −14/+14)
    → 81.
  - P9: ddszkg (−26/+26 & −17/+17) → 71 + **THE STATION SELECTOR**
    (y < oy−10 → 0; x < ox → 1; else → 2).
  - **P11: the fact_two_obj CONNECTION scan (NO type filter — all
    [rec+8] != 0; the variable-radius box xf±[rec+168]/yf±[rec+172])
    → adjust_key = [rec+4] = the record's TYPE** (the 8gV finding —
    the "computed" adjust_key is just the type).
  - **P12: the pic scan (the [entry+12] B-ptr guard; THE LITERAL
    pointer chase [entry+0]→[·]→{+4 width, +8 height} — the center±
    half box) → 4000** (the 8gW finding: the chase is transcribed
    literally — the semantics need saveToFile/loadOriginalImage).
- **THE NEW GLOBALS**: note_array[1400] (@0x7661E8, 100×56 — flag@0,
  x1@4, y1@8, w@12, h@16); ddszkg_station (@0x64835C); the fact_dcjdq
  extern fwd; <math.h> (sqrt).
- **THE MOUSE-INTERACTION PATH IS NOW COMPLETE**: mousePress →
  findObject → **find_obj_to_move (REAL)** → the move* family (REAL)
  + do_creat_dianxian (REAL) + find_dianxian_xy (REAL). **The object
  selection + dragging + wire creation are all executable now** (the
  gate-inert caveat: the gate is startup+exit — the interaction needs
  a QWS display, but the code path is complete).
- **REMAINING**: update_v 12604, saveDataList 48964, dingyibl 91592,
  readDataList 19644, loadOriginalImage 15512, the HLS REAL passes
  (fact_to_obj/write_answer/NK2_HLS_fun/write_hls — the lwc1
  convention resolved), the VLEDraw class, the dialog classes,
  allbl/allcx, new_all_data REAL, update_t, runcx 3672 +
  VLEProgramWnd (unblocks doing()), the image family, the 2 blocked
  create*, vleNoteEdit, deleteObject REAL, procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38hl. fact_to_obj decode-completion (8gX — **THE SIN CONSTANT CORRECTED (π/2)** + **THE lwc1 CONVENTION RESOLVED (plain C doubles)** + the type-dispatch decoded) — the HLS groundwork (opie-vendor 064dffea4)
- **8gX (opie-vendor 064dffea4)**: vlecanvasview.cpp, comment-only
  (the decode-completion — the HLS groundwork). BUILD OK + gate green.
- **THE lwc1 CONVENTION RESOLVED (the 8gP/8gQ open question)**: the
  toolchain's lwc1-pair + .d convention is **gcc's STANDARD double
  codegen** — the 8gX empirical test (the lwtest probes under qemu):
  **sin/sub/mul/div round-trip EXACTLY**; **gcc compiles `sin(x − C)`
  to the vendor's EXACT pattern** (the lwc1-pair loads + the sub.d in
  sin's delay slot — verified by compiling `sin(x-1.5)*p[1]/p[2]` and
  matching the vendor's instruction sequence). **Plain C doubles
  reproduce the vendor** — the HLS REALs are pure C transcriptions.
  (The f19 "dead load" = the pair's high word — consumed implicitly
  by the .d ops. The sinconv test: sin(0.7−C)×3/1.5 = 1.287746 = the
  independent ref, match=1.)
- **THE SIN CONSTANT CORRECTED**: the fact_to_obj phase-3 sin const
  (de−11800/−11796) = **π/2 (1.5707963267948966 — {0x54442D18,
  0x3FF921FB})**, NOT the 8gQ map's "0.00045083818272095844"
  ({0x4025A800, 0x3F3D8BCF} — WRONG). sin(x − π/2) = −cos(x). (**The
  8gS collinearity constant was ALSO wrong (0.15857 not K) — the maps
  need the decode-completion before the REALs. The pattern: the
  checkpoint maps have errors; the REAL rounds re-derive.**)
- **THE OTHER CONSTANTS**: de−8760/−8756 = **10.0** (the type-93/95
  divisor); de−11696/−11692 = **0.5** (the type-54 const).
- **THE TYPE DISPATCH DECODED (phase 3 — the citie force)**: s1 =
  [rec+4] = the TYPE; the fall-through chain (0x5C6040/0x5F94/0x5F9C/
  0x5FA8):
  - **type 92**: force = −dbl@264 × dbl@272 × dbl@280.
  - **type 93**: force = sin(dbl@256 − π/2) × dbl@264 × dbl@272 ÷ 10.0.
  - **type 95**: the abs.d/neg.d variant of 93.
  - **type 54** (the multimeter): (dbl@256 + 0.5) → cvt.w.d → int →
    sltiu <8 (the integer-range shape).
  - **default**: dbl@240/244 unchanged.
  THE DEFAULT CONTINUATION (0x5FB4 — every type falls through):
  anon+8 = dbl@232, anon+12 = dbl@236, **anon+16 = −dbl@240,
  anon+20 = dbl@244** (the force), anon+24/28/32 = [rec+28/32/36];
  anon+0 = 1; **[rec+304] = [rec+308] = 0** (the short-circuit clear).
- **THE FIELD LAYOUT**: the doubles at +232/+240/+256/+264/+272/+280
  (rec_dbl[29/30/32/33/34/35]).
- **THE fact_to_obj REAL is now unblocked** (the convention + constants
  + the type dispatch + the conversions all decoded — a pure C
  transcription). The fact_to_obj + NK2_HLS_fun map comments UPDATED.
- **REMAINING**: fact_to_obj REAL (unblocked — the pure C
  transcription); the HLS cluster (write_hls/NK2_HLS_fun/write_answer
  REALs — the convention resolved); update_v 12604, saveDataList
  48964, dingyibl 91592, readDataList 19644, loadOriginalImage 15512,
  the VLEDraw class, the dialog classes, allbl/allcx, new_all_data
  REAL, update_t, runcx + VLEProgramWnd, the image family, the 2
  blocked create*, vleNoteEdit, deleteObject REAL, procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38im. fact_to_obj SCOPE FINDING (8gY — the REAL is a MULTI-ROUND decode: the type-54 8-case jump table + the phase-5 hdbzq record write-back + the ~10 constants) (opie-vendor 16f4694d2)
- **8gY (opie-vendor 16f4694d2)**: vlecanvasview.cpp, comment-only
  (the full-disasm scope finding). BUILD OK + gate green.
- **THE FULL DECODE (0x5C5DA4-0x5C65C4, 528 lines) reveals fact_to_obj
  is FAR denser than the 8gQ checkpoint map**:
- **TYPE 54 (the multimeter) HAS AN 8-CASE JUMP TABLE** (@0x5D4040 =
  de+16448 — the (int)(dbl@256 + 0.5) < 8 index → jr a0): the 8
  sub-cases (0x5C61D0/0x5C65CC/0x5C65F0/0x5C662C/0x5C665C/0x5C664C/…)
  each set +232/+236/+240/+244 from DIFFERENT constant pairs
  (de+16432/16436, de+9312/9316, de+9304/9308, de+9328/9332, de−11344
  = 0.15857, de+16424 = 1e+30) — the multimeter's range/mode consts.
- **PHASE 4 (dcjdq → anon, 0x5C621C)**: the field copies +
  **[rec+232] = de−7728, [rec+236] = de−7724, [rec+240/244] = 0** (the
  0x5C62D4 block).
- **PHASE 5 (hdbzq → anon, 0x5C6308)**: **THE FP OPS + THE RECORD
  WRITE-BACK** — f0 = dbl@24 × dbl@40 (mul.d); f2 = dbl@24 − f0
  (sub.d); AND **the hdbzq RECORD is MUTATED**: [rec+64..76] = f0..f3,
  [rec+48..60] = 0 (the 0x5C638C-0x5C63A8 block) — the conversion
  writes back to the source.
- **PHASES 6-7 (the meters → anon, 0x5C6440/0x5C64F8)**: the field
  copies (rec+16/20/24/28 → anon+8/12/+88/+92; rec+40/52/120 →
  anon+24/28/32; rec+64/76/124 → anon+104/108/112; the zeros;
  anon+0/+80 = 1).
- **THE ~10 CONSTANTS** (de+16432, de+9312, de+9304, de+9328, de−7728,
  …) — all need resolving for the REAL.
- **THE REAL IS A MULTI-ROUND DECODE + TRANSCRIPTION** (~270 lines of
  C; the type-54 jump table + the phase-5 write-back + the constants
  are the dense parts). **The 8gX decode-completion resolved the
  CONVENTION (plain C doubles) + the phase-3 dispatch + the π/2
  constant — the groundwork.** The rushed 270-line gate-inert FP
  transcription would risk subtle invisible errors — **the disciplined
  path is the decode first** (the type-54 jump table + the phases 4-7
  + the constants), then the transcription.
- **THE SESSION PATTERN (the lessons)**: the checkpoint maps (8gO/P/Q/R)
  carry errors/incompleteness (the 8gS collinearity constant, the 8gX
  sin constant, the 8gY scope) — **the REAL rounds must re-derive from
  the disasm, not trust the maps.** The decode-completion-before-REAL
  discipline is now established.
- **REMAINING**: fact_to_obj decode (type-54 jump table + phases 4-7 +
  the constants) → REAL; the HLS cluster (write_hls/NK2_HLS_fun/
  write_answer — similarly dense); update_v 12604, saveDataList 48964,
  dingyibl 91592, readDataList 19644, loadOriginalImage 15512, the
  VLEDraw class, the dialog classes, allbl/allcx, new_all_data REAL,
  update_t, runcx + VLEProgramWnd, the image family, the 2 blocked
  create*, vleNoteEdit, deleteObject REAL, procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38in. fact_to_obj decode-COMPLETION (8gZ — the type-54 multimeter jump table DECODED + ALL the constants RESOLVED — the REAL is now a pure transcription) (opie-vendor 48f1be922)
- **8gZ (opie-vendor 48f1be922)**: vlecanvasview.cpp, comment-only
  (the decode-completion). BUILD OK + gate green.
- **THE TYPE-54 (MULTIMETER) 8-CASE JUMP TABLE DECODED** (@0x5D4040,
  the (int)(dbl@256 + 0.5) < 8 index → jr a0):
  - case 0 → 0x5C662C: +232/236 = **148.0**, +240/244 = **0.15857**
  - case 1 → 0x5C65F0: +232/236 = **14.8**, +240/244 = 0.15857
  - case 2 → 0x5C65CC: +232/236 = **1e-12**, +240/244 = 0
  - cases 3/4/5 → 0x5C62D4: +232/236 = **1e8**, +240/244 = 0
  - case 6 → 0x5C6648: anon+16 = 1, +240/244 = 0
  - case 7 → 0x5C665C: +232/236 = **1480.0**, +240/244 = 0.15857
  - index ≥ 8 → 0x5C5FB4 (the default continuation).
  **The ranges 148.0/14.8/1e-12/1e8/1480.0 = THE MULTIMETER'S DECADES**
  — the reading dbl@256 selects the range.
- **THE CONSTANTS RESOLVED**: de+16432 = 1e-12; de+9312 = 14.8;
  de+9304 = 148.0; de+9328 = 1480.0; de−7728 = 1e8 (the dcjdq +232/
  236 double); de−11344 = 0.15857; de+16424 = 1e+30 (the ddszkg
  sentinel).
- **PHASE 4 (dcjdq)**: [rec+232/236] = the 1e8 double, [rec+240/244]
  = 0.
- **THE DECODE IS COMPLETE** (the type-54 table + the constants + the
  phase-3 dispatch + the convention). **The fact_to_obj REAL is now a
  pure mechanical transcription** (~270 lines: the 6 conversions' field
  maps + the type dispatch — the field offsets re-derived from the
  disasm per the decode-first discipline).
- **THE HLS CLUSTER = THE SIMULATION CORE — A MULTI-ROUND ARC**: fact_to_obj
  is step 1 of 4 (write_hls/NK2_HLS_fun/write_answer also stubbed).
  **The fact_to_obj REAL alone does NOT complete the simulation** — the
  cluster needs all 4. The decode-first discipline (8gX/8gY/8gZ) has
  completed the fact_to_obj decode; the REAL + the other 3 are the arc.
- **THE SESSION STATE (21 rounds)**: gate GREEN; mouse interaction
  COMPLETE (8gW); the wire family + move* + found_first_jie REAL; the
  fact_to_obj decode complete. **The remaining work (the HLS cluster
  simulation, the file-I/O monsters, the blocked classes) is all
  multi-round arcs** — no quick executable wins remain.
- **REMAINING**: fact_to_obj REAL (pure transcription — unblocked);
  the HLS cluster (write_hls/NK2_HLS_fun/write_answer decode + REAL);
  update_v 12604, saveDataList 48964, dingyibl 91592, readDataList
  19644, loadOriginalImage 15512, the VLEDraw class, the dialog
  classes, allbl/allcx, new_all_data REAL, update_t, runcx +
  VLEProgramWnd, the image family, the 2 blocked create*, vleNoteEdit,
  deleteObject REAL, procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.

### 38io. fact_to_obj REAL (8gAA — the full ~295-line transcription; the THREE map errors corrected; the verification beyond the gate: the cvtconv probe + the compiled-disasm FP-sequence match + the 10 constants bit-exact) (opie-vendor 9b4ebb601)
- **8gAA (opie-vendor 9b4ebb601)**: vlecanvasview.cpp — the fact_to_obj
  **REAL** (the 119-line comment-only stub → the 295-line transcription).
  BUILD OK (fresh compile) + gate green.
- **THE THREE MAP ERRORS CORRECTED** (the re-derivation from fto.txt,
  528 lines — the decode-first discipline proving its worth AGAIN):
  **(a)** the ddszkg "entry chain" + "s3 += 1" — WRONG: **s3 += 2**,
  TWO anon entries per record, NO chain; the 0x5C5F1C delay-slot store
  makes e1.+0 = 1 UNCONDITIONAL. **(b)** the 0x5C62D4 block attributed
  to phase 4 (dcjdq) — WRONG: it is the **type-54 cases 3/4/5** jump
  target. **(c)** the type-54 case-6 target "anon+16 = 1" — WRONG:
  **rec[16] = 1**, which ARMS the default continuation's QUIRK
  ([rec+16]==1 → the anon's +8/+12 = 1e+30 overwrite).
- **THE TRANSCRIPTION**: the 7 phases (anon40000 clear → ddszkg →
  two_obj+force → dcjdq → hdbzq+write-back → 3_15vbiao → 06_3abiao),
  the s3 anon index CARRYING across all of them; the terminated scans
  ([rec+12]/[rec+8]/[rec+32] flags); the type dispatch (92/93/95/54);
  the default continuation + the quirk; **the hdbzq RECORD
  WRITE-BACK** (rec[48..60]=0; rec's dbl@64 = d24×d40; rec's dbl@72 =
  d24−d24×d40 — the conversion MUTATES the source).
- **THE VENDOR QUIRKS TRANSCRIBED LITERALLY**: the two delay-slot
  unconditional stores; the dcjdq e2.+0 NEVER WRITTEN when the
  sub-flag == 0; **phase 7's missing s3 += 2 in the binary** (gcc DCE —
  s3 dead after phase 7; the t0/t2 pointers carry the position — kept
  in the source for symmetry); **the theoretical anon overflow** at
  full population (1400 > 500 entries; the arrays are CONTIGUOUS —
  anon40000 ends @0x7EDAA8 = fact_3_15vbiao's base — the vendor's SAME
  flaw; NO bounds check, faithful).
- **THE VERIFICATION (beyond the gate — the gate is loop-inert)**:
  **(1)** the cvtconv.c static probe: **(int)(x+0.5) → the vendor's
  EXACT cfc1×2/ori/xori/ctc1 FCR dance + cvt.w.d** (incl. the double
  cfc1 — the dance = gcc's round-toward-zero fixup for the C cast —
  the RM=01 analysis confirmed); −a×b×c → neg.d/mul.d/mul.d;
  sin(x−π/2)×a×b/10 → jalr + delay-slot sub.d; −fabs → abs.d/neg.d
  FIRST; a−a×b → mul.d/sub.d — **ALL EXACT**. **(2)** the compiled
  binary's fact_to_obj disasm (0x49b8c0, 2080 B): neg.d×3/abs.d×1/
  cvt.w.d×1/mul.d×7/sub.d×3/add.d×1/FCR-dance-exact/memset-phase-0;
  **div.d×1 = gcc's tail-merge** of 93/95's shared /10.0+store block
  (the per-branch sequence IDENTICAL). **(3)** **ALL 10 constants
  bit-exact vs the vendor's de-pool words** (1e+30/π/2/10.0/0.5/
  0.15857/148.0/14.8/1e-12/1e8/1480.0).
- **THE POINTER GLOBALS RESOLVED**: [gp−20036] = anon40000,
  [gp−27692] = fact_ddszkg, [gp−29872] = fact_two_obj, [gp−27356] =
  fact_dcjdq, [gp−31480] = fact_hdbzq, [gp−28992] = fact_3_15vbiao,
  [gp−22064] = fact_06_3abiao — all = the known array bases (the
  vendor's pointer-indirection = my array names).
- **THE DISCIPLINE'S PAYOFF (the session pattern, confirmed 3× now)**:
  the checkpoint maps carried errors in EVERY REAL round (8gS
  collinearity, 8gX sin const, 8gY scope, 8gAA ×3 field maps) — the
  re-derivation from the disasm CAUGHT all of them. The decode-first
  + re-derive + verify-beyond-the-gate pipeline is the established
  method.
- **REMAINING**: the HLS cluster (write_hls/NK2_HLS_fun/write_answer —
  decode + REAL; fact_to_obj was step 1); update_v 12604, saveDataList
  48964, dingyibl 91592, readDataList 19644, loadOriginalImage 15512,
  the VLEDraw class, the dialog classes, allbl/allcx, new_all_data
  REAL, update_t, runcx + VLEProgramWnd, the image family, the 2
  blocked create*, vleNoteEdit, deleteObject REAL, procTiming REAL.
- **the gate**: exit 2, "decode bad" x1, output identical.
