# 16 — VLE (电学实验室, "Electricity Lab") — baseline + reconstruction plan

Status 2026-12-16: **baseline only** — no source reconstruction started, no audit yet.
Everything below is from the vendor binary, the firmware resources and the help HTML
(verification level: read-only inspection; nothing built or run).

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
