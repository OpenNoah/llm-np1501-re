# 16 — VLE (电学实验室, "Electricity Lab") — baseline + reconstruction plan

Status 2026-12-16: **round 1 done** — baseline + main-TU reconstruction skeleton
(noah-apps/VLE: Makefile + main.cpp, build green, integrity gate verified
instruction-identical + behaviourally identical under qemu). See §9. Everything
in §1-§8 is from the vendor binary, the firmware resources and the help HTML
(verification level: read-only inspection unless marked otherwise).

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
