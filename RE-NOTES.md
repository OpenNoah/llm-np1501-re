# np1501 vendor binary reproduction — notes

**This file is now an index.** Notes were reorganized by topic on 2026-12-11
(was: 561-line session log; full history preserved in git @5dc9566).

→ Start at **[notes/README.md](notes/README.md)** — topic index, current
status dashboards (opie round 27z; noah-libs reconstruction 2026-12-15;
**VLE reconstruction in progress — note 16, round 8gBN 2026-12-18**: the +36
secondary-vptr mystery SOLVED (Qt 2.3.10 `QWidget : QObject, QPaintDevice` —
standard MI, MyToolBar unblocked) + NK2SkinButton decoded + MyToolBar /
NK2LineEdit / VLPainter (COMPLETE 8eH — the FP arc trio + vlatan) / NK2Widget /
NK2Window reconstructed + the {func,0}
pair table = the member-fn-ptr constants, reproduced + **the vendor
vtable-encoding mystery SOLVED (vtables COMPLETE: locals baked raw, imports
R_MIPS_REL32 loader-filled)** + **the NK2 framework bases COMPLETE**
(NK2Dialog/Widget/Window) + **the cfc1-dance = this toolchain's trunc.w.d
macro (plain C casts compile instruction-identically)** + **the arc-trio
reachability CORRECTED post-8eH (the trio IS reachable — VLEDraw/makeFactImageSymbol;
the original "dead code" claim was a scanner bug)** + **vlColorLabel : QLabel + ColorPanelButton : QFrame + vlColorDialog :
NK2Dialog reconstructed (8eI/8eJ/8eK — THE COLOUR-DIALOG FAMILY COMPLETE,
LIVE; the +92 mystery = QWidget::bg_col; the family is crash-if-run §9c —
stubbed + documented; the 1708 B dialog ctor fully decoded — the 30-colour
grid + preview + OK/Cancel + QAccel; our vtable 528 B = the vendor's; the
label's mouseReleaseEvent wired)** + **NK2SkinButton's deferred trio
implemented (8eL — setIconSet + pixmap×2; the state-bit identities resolved:
widget_state&WState_Disabled ≡ !isEnabled(), buttonDown ≡ isDown(); the
fallback check DEAD; drawButton decoded-shaped + deferred with scoping)** +
**MyToolBar::setChildNo implemented (8eM — all the 8eC pending QGList items
resolved: the autoDelete guard, the QGListIterator local-subclass pattern,
the no<0 clamp, the return = the child's final index, the vendor's temp-list
leak reproduced literally)** + **NK2SkinButton COMPLETE (8eN — drawButton:
the clut paths, flag253/254, the AlignCenter text with the isDown()*2
offset, the §9c disabled-setPen documented + skipped)** + **NK2MultiLineEdit
(8eO — the dead-class finding: the two UNNAMED ctor bodies with NO callers —
never instantiated; the ctor inline — no symbol; the five overrides = base +
tail signal, all size-identical; paintEvent = the type-confused
QTableView::paintEvent tail — stubbed; the vtable 680 B size-identical)** +
**NK2SkinLabel (8eP — THE §9c MYSTERY SOLVED: the PLTGOT[0]/t8-dynsym-index
import stubs + the GOT→dynsym mapping sym = got_idx − 88; the zero slots =
UND symbols without stubs; all 6 NK2SkinLabel ctor calls + 7 of the 8
previously-unresolvable §9c slots RESOLVED — the forward-fix round pending;
QLabel : QFrame discovered; the vtable 524 B size-identical)** +
**the §9c forward-fix round applied (8eQ — 9 sites across 5 classes —
four EXACT size matches; the drawButton disabled pen = Qt::gray (the 8eN
slot address was a transcription error); the QMultiLineEdit : QTableView
CORRECTION — the 8eO type-confusion claim was WRONG; the crash-if-run
theory retracted — 15 slots resolved campaign-wide)** +
**NK2 finishing cluster (8eR — NK2TabItem::paintEvent implemented (the
active-gated pixmap + the noah font + the AlignCenter text); count()/
NK2Widget-ctor mangling fixes; isSelected scoped (never called)) +
**NK2MessageBox COMPLETE (8eS — the detail2 prototype fix +
setIcon(QPixmap))** + **NK2Table COMPLETE (8eT — QTable : QScrollView;
the vtable 836 + ctor 96 EXACT)** + **NK2WaitDialog COMPLETE (8eU —
the 50-ms/180-s timers; procOneStep/stop/paintEvent/vtable 524 EXACT)** +
**NK2SpinBox COMPLETE (8eV — QSpinBox : QFrame, QRangeControl; the
INLINE ctor; initUI = the hidden arrows + TWO NK2SkinButtons; six
methods ALL SIZE-EXACT; vtable 580 + staticMetaObject 384 EXACT)** +
**NK2Config COMPLETE (8eW — groupIsEmpty; the HLS cluster scoped to
the canvas round)** + **NK2InputDialog COMPLETE (8eY — the hub;
setType/tryAccept/accessors/vtable 528 EXACT; getText stubbed)** +
**NK2Mp3 COMPLETE (8eZ — the +40 block = QValueList<QString>; stop's
teardown = clear() inlined; playMp3 STATIC) + play gate EXACT + the
unreachability proof (8fA) + VLECanvasView SKELETON + 8 methods (8fB —
the MI; sizeof 616; the QObject = 36 discovery) + VLECanvasView round 2
(8fC — createObject the 26-case dispatcher, the data model globals
named, initGlobalVar 128=128 + backgroundColor 72=72 EXACT) +
VLECanvasView round 3 (8fD — toCreateObject/repairObject/do_found_lian2
REAL) + round 4 (8fE — changePictureOrSymbol REAL; the FLOAT-coordinate
discovery) + round 5 (8fF — the save/load FILE pair REAL; the pic[]
200×16 decoded) + round 6 (8fG — do_found_lian1 REAL; the wire segment) + round 7
(8fH — createQuXian REAL) + round 8 (8fI — createHeiHeZi REAL) + round 9 (8fJ —
createErJiGuan REAL) + round 10 (8fK — createJiuLiuFaDianJi REAL;
bmp_fact_two_obj resolved)** + **THE CAMPAIGN 8fL→8gBN (§38ew-§38ll;
note 16's header carries the full state)**: ~18 more create* REAL
(JiDianQi…DanDanKaiGuan) + the dialog-gated five decoded
comment-only + **THE MOUSE-INTERACTION PATH COMPLETE** (the mouse trio
8gA-8gC + findObject 8gD + find_obj_to_move REAL 8gW + the move* family
+ do_creat_dianxian + find_dianxian_xy + make_dlk_* + found_first_jie +
deleteObject decoded) + **THE SIMULATION CORE COMPLETE** (fact_to_obj/
write_answer/write_hls/NK2_HLS_fun — the HLS cluster 8gAA-8gAD + the
deal_* family 8gAE-8gAG) + turnObject/newProject/redraw/
haveAdjustedObject/procLongPress/setKey/auto_make_dotxy/initPopupMenu/
initUI REAL + **THE FILE-I/O ARC** (readDataList 19644 FULLY MAPPED +
REAL-transcribed — §47: all but the allbl/allcx-blocked sections; saveDataList 48964 — 10/13 sections REAL, the GBK
marker-table breakthrough) + **THE GOT-SLOT RESOLUTION KEY** (8gBC —
.got→.MIPS.stubs→li t8,sel→.dynsym) + the image rotation REAL
(makeFactImageTurn_90/180 — the transpose/vertical-flip quirks;
loadFactImage BLOCKED on the runtime-loaded source QImages §38ld) +
**THE VLEDraw CLASS**: the structure COMPLETE (the VLPainter member @+40
+ the sizeof-304 BUILD-VERIFIED lock) + redraw() IMPLEMENTED (the
13-member hub) + redrawFunGraph/Draw_heihezi/Draw_pic/
Draw_xianquan_and_citie REAL (4 of the 15) + **[AUDIT 2026-12-18:
CORRECTED — the two "dead colour slots" are the loader-bound imports
Qt::black/Qt::red; see audit/README.md] THE TWO DEAD COLOUR
SLOTS** discovered (0x646F10 + 0x647520 — never filled by the vendor's
link; the redraw family dead-in-practice, mirrored as null globals)**;
the NK2 CLASSES COMPLETE; vendor-only **670** T/W remain (re-measured
2026-12-18: VLECanvasView 9 + VLEDraw 27 + the other classes 217
(VLEProgramWnd 24/VLEToolBox 20/VLEVariantWnd 20/VLKeyboardPanel 16/…)
+ the vle* family 202 + VLEVarbCurve 42 + VLEMainWindow 34 + the free
functions 35 (the file-crypt family + runcx + the hand-written trig
family) + NK2 1) — a complex multi-session front),
constraints, plan.

Topic files:
- [notes/01-environment.md](notes/01-environment.md) — host, trees, CPU
- [notes/02-vendor-firmware.md](notes/02-vendor-firmware.md) — fingerprints,
  build dates/trees, libqte facts, string harvest, runtime env
- [notes/03-toolchain.md](notes/03-toolchain.md) — Ingenic provenance,
  native rebuild (complete), link inputs
- [notes/04-qt-build-config.md](notes/04-qt-build-config.md) — configure
  evidence, qconfig defines, round results table
- [notes/05-qt-customizations.md](notes/05-qt-customizations.md) — vendor
  source-edit inventory + status (exact vs remaining)
- [notes/06-opie.md](notes/06-opie.md) — opie dating (2005 window), vendor
  headers, runOpie lineage
- [notes/07-vendor-archives.md](notes/07-vendor-archives.md) — NAS xLab /
  NP1300-sys / Ingenic FTP contents
- [notes/08-ime-architecture.md](notes/08-ime-architecture.md) — IME
  subsystem end-to-end + reconstruction plan
- [notes/09-re-tooling.md](notes/09-re-tooling.md) — Ghidra, scripts, ELF
  address facts, diff methodology, C.n artifact
- [notes/10-noah-libs.md](notes/10-noah-libs.md) — vendor-only-library
  reconstruction program (librecorder, libnmdesktopbase) + status table
- [notes/11-libnmturnon.md](notes/11-libnmturnon.md) — libnmturnon
  reconstruction + approximation audit
- [notes/12-libnm.md](notes/12-libnm.md) — libnm (NM* widget classes)
  reconstruction + approximation audit
- [notes/13-libmadplayer.md](notes/13-libmadplayer.md) — libmadplayer
  (libmad/libid3tag/madplay + vendor mp3wrap wrapper)
- [notes/14-scical-libs.md](notes/14-scical-libs.md) — libsciparser +
  libscical + scical app: RE log, difftest harness, audit rounds 2-8
- [notes/15-rmanager.md](notes/15-rmanager.md) — rmanager reconstruction
  + approximation audit

Audit log (independent audits of the work and notes; separate from the topic notes):
[audit/README.md](audit/README.md). The latest audit is 2026-12-15, with per-component reports
in [audit/2026-12-15/](audit/2026-12-15/).

Campaign ledger (per-round evidence): [re/libqte-trim-map.md](re/libqte-trim-map.md)
Ghidra dumps + symbol reports: [re/](re/) · Scripts: [scripts/](scripts/)
