# Opie: repo, vendor snapshot, vendor headers, runOpie lineage

## Repos & working trees
- ../opie/ = github.com/opieproject/opie.git. Was depth-1 shallow
  (b6b9a8e 2014-02-16 "Update link to wiki in qws rewrite TODO").
  `git fetch --unshallow origin` → **11955 commits**. The 2014 base is the
  WRONG era for the vendor.
- Working tree: 25 uncommitted changes (user's 2020 work) on b6b9a8e =
  tree-trimming only (bin/, noncore deletions, small edits: +57/−324).
  PRESERVE. For the vendor rebuild: worktree/branch at the window commit
  (below), re-apply the useful trims.
- No nm*/recorder/madplayer libs in the tree (vendor-only additions).

## Vendor opie snapshot window = [10e016065 2005-02-01, 5c5fb4f4c 2005-04-05)
Evidence chain (vendor libs: libopiecore2.so.1.9.3, libopiemm2.so.1.9.0,
libopiepim2.so.1.8.6 in rootfs QtPalmtop/lib):
- .so suffixes = qmake VERSION in libopie2/{opiecore,opiemm,opiepim}/*.pro:
  opiemm 1.9.0 ✓ & opiepim 1.8.6 ✓ stable across eras (no pinning power);
  opiecore2: 1.9.2 → **1.9.3 @10e016065 (2005-02-01)** → 1.9.4 @acd70fee2
  (2005-05-19), stayed 1.9.4 through 2010 ⇒ vendor ∈ [Feb 1, May 19 2005].
- OInputSystem dynsym PRESENT in vendor libopiecore2 (added 10e016065) ⇒ ≥ Feb 1.
- OResource ABSENT (added 5c5fb4f4c 2005-04-05, oresource.cpp in
  libopie2/opiecore) ⇒ < Apr 5. OPcmciaSystem absent (acd70fee2) ✓.
  ⇒ window = 401 commits.
- version.h in window = "1.2.0-snapshot" ⇒ QPE_VERSION=1.2.0 (bare "1.2.0"
  string in vendor qpe ✓) ⇒ vendor build dir "opie-1.2.0" ✓ all consistent.
- libs have NO SONAME (version in filename only); libopiecore2 NEEDED:
  libqpe.so.1, libqte.so.2, libstdc++, libm, libgcc_s, libc.
- Exact fork commit: RESOLVED → window pinned [589bf9e74, 73ee07a3d)
  (see "Opie phase BEGUN" below; worktree @589bf9e74+fixes).
- Build date 2010-11-02 (rootfs mtimes) — vendor carried a 2005-era fork
  for 5 years (typical embedded practice).

## Vendor opie headers (from xLab device — EARLIER generation, see 07)
vendor-arch/xlab/usr/lib/opie-1.2.0/include/ (352 entries):
- **inputmethods.h** — Trolltech Qtopia (C)2000-2002 InputMethod struct +
  vendor mod ("// add by guisong": caption() accessor). Fields: QLibrary*
  library, QWidget* widget, QString libName, bool newIM, union
  {InputMethodInterface*, ExtInputMethodInterface*}; id() ushort; operator<>.
  → Qtopia-style input-method plugins loaded via QLibrary.
- **EngKeyBDimpl.h** — EngKeyBDImpl : QObject, InputMethodInterface —
  English keyboard IME plugin (inputMethod/resetState/icon/name/caption/id/
  onKeyPress; wraps EngKeyBD*; caption() "add by guisong").
  ⇒ "PinYinKeyBD" (np1501 libqte string) = Pinyin sibling implementation.
- **NP1000OpiePublic.h** (2007-03-02, Jimmy, GBK comments) —
  `enum InputClass {ENGLISHKEY, SYMBOLKEY, PINYINMETHOD, NUMKEY, HANDWRITING}`
  + class SetInputMethods {SelectInputMethod(int); int mInputMethodNo;}
  ⇒ matches np1501 libqte strings "handwrite"/"PinYinKeyBD".
- **noahmobile/** — 11 headers: nmfilebrowser(-icons), nmfilerename,
  nmqdialog, nmqwidget, nmqiconviewitem, nmqmainwindow, nmqmessagebox,
  nmcustomtitlebar, nmtitlebuttonsinterface (+ a "%s" dir entry = vendor
  packaging bug) = API of np1501's vendor libs libnm/libnmdesktopbase/
  libnmturnon (qpe NEEDED) — NM* = NoMobile/NoahMobile extensions.
- pickboardcfg.h, pickboardpicks.h, ftplib.h; opie/, opie2/, qpe/ subtrees
  (Qtopia-era opie headers).
- usr/include/.np1000_chk.h (zhengwei 2007-06-17, GBK) — NP1000_CHK() macro
  header, common for NP1000+ systems, syscall-based check.
CAVEAT (user): earlier device — headers inform architecture/naming, NOT
authoritative for np1500/1501 exact source.

## runOpie lineage (NP1000/xLab → np1501)
- xLab (NP1000-era): QWS_KEYBOARD='TTY:/dev/input/event0 USB:/dev/input/
  event1' HARDCODED; VNC via /Settings/{IPAdressWire,WIFI}.conf
  RemoteServer=1 → QWS_DISPLAY="VNC:0,LinuxFb:0"; /sbin/setnetwork.sh;
  LD_LIBRARY_PAT typo; no LD_PRELOAD.
- np1501: busybox-based USB detection (/proc/bus/input/devices Handlers=kbd
  → /dev/input/$DEV); VNC via `/sbin/noah_net_service_manager.sh
  get_service_autorun_conf remotedesktop`; LD_PRELOAD=preloadable_libiconv.so;
  LD_LIBRARY_PATH typo fixed.
- Same structure → np1501 libqte strings "Np1x00 Remote Desktop/Server
  Start/Client Close" + "discardClient()" = the remotedesktop (VNC) feature.

## Vendor devs (from GBK header comments)
- Jimmy — NP1000OpiePublic.h (2007-03)
- guisong — inputmethods.h/EngKeyBDimpl.h caption() additions
- zhengwei — .np1000_chk.h (2007-06)
- zhaoyf — toolchain/glibc builds (DWARF comp_dir, np1300 era)
- jlwei — Ingenic prebuilt toolchain packaging (DWARF comp_dir)
- log/np1500 — np1500 Qt+opie build trees (/home/log/gui/np1500/source/,
  /home/np1500/source/ for qpe)

## Opie phase plan (later)
1. worktree at window commit (pick candidate near 2005-03), preserve user's
   25 uncommitted changes separately
2. build opie libs with the vendor-matched Qt (libqte) + toolchain; diff vs
   rootfs libopie*.so.1.9.x → narrow the exact fork commit
3. vendor mods (noahmobile etc.) have NO source → vendor .so files in rootfs
   are link inputs for qpe reproduction (nm*/recorder/madplayer unreproducible
   themselves — document)
4. qpe binary: link against vendor .so inputs; diff/iterate
5. NP1300 ui ipk (2008) = app-level comparison data (same app family)

---

## Opie phase BEGUN — window PINNED + all 6 libs built (2026-12-12)

### Fork commit pin (evidence chain, newest first)
Vendor libs = opie source state in **[589bf9e74 2005-03-25 15:15, 73ee07a3d
2005-03-31 19:02)** — 12 commits, ZERO touch libopie2//library/core/launcher
⇒ any commit in the range yields identical lib sources (bin/qpe too).
- LOWER: library/version.h QPE_VERSION "1.1.9-snapshot"→"1.2.0" @589bf9e74;
  vendor bin/qpe has bare "1.2.0", NO "1.1.9"/"snapshot" strings anywhere.
- UPPER: 73ee07a3d flips QPE_VERSION → "1.2.0-snapshot" (vendor lacks it).
- Earlier narrowing (all verified against vendor dynsym/strings):
  * opiecore2 VERSION 1.9.3: ≥10e016065 (02-01), <acd70fee2 (05-19)
  * opieui2 VERSION 1.9.1: ≥362b33ded (02-07), <112148471 (05-17)
  * OResource ABSENT in vendor libopiecore2 ⇒ <5c5fb4f4c (04-05)
  * OAbstractMobileDevice symbols PRESENT ⇒ ≥8e76aa592 (02-17)
  * Zaurus::filter(int,int,int,bool,bool) PRESENT ⇒ ≥2734180a8 (03-13)
  * readHingeSensor() CONST (_ZNK...Ev) ⇒ ≥12c72f676 (03-12)
  * OImageScrollView::setIntensity/Intensity/apply_gamma PRESENT ⇒ ≥37485bff6
    (03-22 22:15, opiemm2 interface add)
  * "/dev/mmcblk" string PRESENT ⇒ ≥805367d9d (03-01)
  * OLD "Using the Embedix HAL" string (not "2.4 Embedix") ⇒ <b9fde98da (03-31)
  * e6a37839f "application name is not equal" string: NOT a valid bound —
    oapplicationfactory.h template only instantiated in standard opie apps
    (absent from this education-device firmware).
- libqpe VERSION: library/library.pro TARGET=qpe VERSION=1.5.0.1 hardcoded
  since 091d77479 (2002); qmake 3-component parse → libqpe.so.1.5.0 = vendor ✓
  (no vendor mod needed).
- Vendor rpaths: opie libs RPATH /home/log/gui/np1500/source/{qt-2.3.10,
  opie-1.2.0}/lib; libqpe+bin/qpe RPATH /home/np1500/source/... (DIFFERENT
  tree — matches note 02: qpe built in /home/np1500/source). Build dir
  "opie-1.2.0" ✓ consistent with QPE_VERSION 1.2.0.

### Build mechanics (opie-vendor worktree @589bf9e74+fixes)
- Worktree: ../opie-vendor (main opie tree's 25 user trims untouched).
  gitignored artifacts covered by new .gitignore.
- Host tools needed: kconfig conf (patched: valid_stdin=1 for non-tty),
  opie's own qmake (builds clean with g++ -std=gnu++98 -fpermissive),
  QTDIR/bin/uic — MISSING from our trimmed qt tree; built host uic from
  pristine qt-embedded-2.3.10-free (download.qt.io/archive/qt/2/) —
  scripts/build-host-uic.sh + re/opie/uic-stub-list.txt. Pristine-tree
  host-compat patch: src/tools/qvaluestack.h pop() (modern gcc overload
  resolution). uic needs: -no-pie (ignore-all PLT), real qAddPostRoutine
  (pristine has it only in qapplication_qws.cpp), 236 asm abort-stubs for
  dangling GUI/X11 symbols (NEVER stub _Znwm/_ZdlPv/libstdc++ or _ZTV/_ZTI).
- Qt side: qt-2.3.10/include/freetype/ = device-rootfs freetype2 headers +
  ft2build.h + direct-include shim (freetype.h → defines FT_FREETYPE_H →
  freetype-real.h). Needed by opie oimagescrollview/opieexif via
  qfontfactoryttf_qws.h. FT_Bitmap_Size 16B = true 2.x layout (ime44 ✓).
- Config: def-configs/opie (x86) edited: TARGET_X86=y KEPT (generic target;
  no MIPS choice exists — vendor-style), SPECFILE="qws/linux-mips-g++"
  (mipsel-linux-g++ -DQWS -fno-exceptions -fno-rtti -O2 — matches vendor Qt
  flags). GOTCHA: 'conf -s' prompt cascade RESETS SPECFILE to default — set
  it after sync; also feed 'yes ""' (non-tty abort otherwise).
- Build: make gen.pro/.depends → per-dir qmake Makefile → make -C <dir>
  PLATFORM=x86-linux (PLATFORM must be passed or .obj// paths break).
  Interpackage deps: build library/ (libqpe) FIRST.
- Host uic + freetype shim + oversatileview.h fwd-decl (see opie-vendor
  ac54820aa) were the only build blockers.

### First vendor-mod found during build
- library/qpedecoration_qws.cpp: QWhatsThis::enterWhatsThisMode() 0-arg →
  (1, 0) — our/vendor Qt has the 2-arg vendor signature (moveStep +
  conditional event filter, "// np1501 vendor:" markers in qwhatsthis.cpp).
  Vendor libqpe call site whatsThisTimeout @0x7d214: a0=1 (li delay slot),
  a1=0. Committed opie-vendor 37fefcd96. Site 2 (QPEDecoration::help
  WStyle_ContextHelp, block @0x818f8) assumed (1,0); build-diff to confirm.

### Baseline comparison (scripts/opie-compare.py, dynsym-based — vendor stripped)
| lib | v-only | l-only | sz-diff | same | file Δ (ours-vendor) |
|---|---|---|---|---|---|
| libqpe.so.1.5.0 | 153 | 66 | 113 | 1831 | +143,907 |
| libopiecore2.so.1.9.3 | 9 | 0 | 36 | 794 | +77,709 |
| libopiemm2.so.1.9.0 | 0 | 0 | 1 | 199 | +30,032 |
| libopiepim2.so.1.8.6 | 22 | 22 | 16 | 1202 | +109,892 |
| libopieui2.so.1.9.1 | 2 | 2 | 8 | 1188 | +135,997 |
| libopiesecurity2.so.0.0.2 | 0 | 0 | 0 | 65 | +16,722 |
TOTAL 186/90/174/5279. File Δ mostly un-stripped symtab/debug (vendor stripped).
- opiesecurity2 = symbol-exact already. opiemm2 = 1 diff
  (rotate_into_data −28). opieui2 v/l-only = GLOBAL__N uid artifact
  (fileselector lastUsedDir/saveLastDir — C.n-class noise, converges in
  byte-exact phase); real diffs: OFileSelector ctor +448, OFileViewFileListView
  ctor +172 (vendor mods — d650ae5a1 icon-scaling is PRE-window, in-tree).
- libqpe v-only 153: NMQMainWindow/NMQMessageBox/... (noahmobile!),
  Np1000_getDiskSize, getNp1000BattryPower, StorageInfo::fileSystemOf_disk
  = vendor device additions. l-only 66: FindDialog/FindWidget REMOVED by
  vendor entirely (no symbols, no "FindDialog" string in vendor libqpe).
- Details: re/opie/cmp-<lib>.txt, vend-<lib>.nm/.und.

### Next
1. bin/qpe (core/launcher/server.pro) — link inputs: vendor libnm*/etc from
   rootfs; diff vs vendor bin/qpe.
2. Per-lib RE of the sz-diffs (Ghidra + build-diff loop, libqte methodology).
3. Byte-exact phase: strip, rpath fakes (/home/log/gui/...), DWARF surgery.

---

## Opie RE round 1 — opiecore2 vendor mods (2026-12-12)

### Tooling added
- scripts/opdis.py — annotated disasm for stripped vendor opie libs
  (GOT load → stub dynsym name / REL32 symbol / value+.rodata string;
  gp = lui/addiu base + func-addr t9 convention).
- scripts/opie-compare.py — dynsym-based vendor-vs-ours compare (vendor
  libs are stripped; compare-symbols.py's symtab approach doesn't work).
  Reports → re/opie/cmp-<lib>.txt.
- scripts/diff-fn.py — patched: nm -S fallback to nm -D -S (stripped).
- Replica-compile technique (libqte-era) used to pin return types and
  QString temp shapes (int-vs-bool, '= ""' vs default+assign).

### Vendor source mods recovered (opie-vendor @fd47dfe1a)
1. OQCopMessage::~OQCopMessage() { delete d; } — upstream ab195b99a
   (2009 leak fix) present in the 2005 fork. Resolved the uniform −48
   group (initButtons ×7, remapHeld/Pressed, reloadButtonMapping =
   2 dtor-call sites × 24 B) + ODeviceButton dtors + D1/D2 exact.
   The dtor's vptr-reset stores (QByteArray vtable base) = gcc 4.1.2
   polymorphic-member-destruction idiom.
2. ODevice::inst() — /proc/cpuinfo detection GUTTED (2200→336 B):
   unconditional new Internal::GenuineIntel() + init(""). QString temp =
   default-ctor + `cpu_info = ""` two-step (replica-verified vs `= ""`).
   EXACT.
3. ODevice base virtuals ×5 — "please override me" qDebug stripped.
4. GenuineIntel = NP1000 device class (upstream e735b776d 2005-01-04
   "pure INTEL based CPU" class repurposed):
   - virtual buzzer(int) EMPTY (vtable slot 38, vtable +4 B)
   - playAlarm/Key/TouchSound = buzzer(7/6/5) vtable wrappers
     (playAlarmSound 392→24 B)
   - setDisplayBrightness: clamp 0-100 → open /dev/fb →
     b ? ioctl(0x4689,b)+ioctl(0x4688,b) : ioctl(0x468A,0) → ret==0
   - setNp1000Brightness/setNp1000Contrast NEW int-return (replica:
     tail-close shape, NOT bool): clamp 0-255 → /dev/fb → 0x468C/0x468B.
     CALLED from vendor qpe (ServerApplication::reloadNp1000_light +
     np1000_init_mount_usb_mmc — qpe-phase targets).
   - genuineintel_buttons: 2 NP1000 keys (0x1033 "Mail Button" →
     qcop QPE/Application/dc raise(); 0x1055 "FastPlay Button" →
     QPE/Application/qpe raise()); upstream iPAQ F1-F6 gone.
   - fb ioctls 0x4688-0x468C = vendor-kernel-private (only libopiecore2
     uses them in the whole firmware; no header defines them; scan of all
     vendor binaries for the immediates = 5 hits, all in these fns).
5. odNp1000Debug(int)/(bool,int) NEW (odebug) — by-value
   odbgstream("NP1000DebugInfo: ", area, 1, true) / (0,0,false). The
   "a0 as this + return a0" codegen = sret hidden pointer (return by
   value). Declared+macro'd per xLab odebug.h ("Add by Jimmy / modify by
   xiangxing @070308" — NP1000-era vendor work; upstream never had it).

### opiecore2 status: v-only 0 / l-only 0 / sz-diff 11 / same 828
All 11 = codegen park: ODeviceC1/C2 +28 (regalloc s5/s6), debugMode +20,
OProcess D0/D2 +8 (block layout), XMLElement +8, QMap[] −8, QMap clear
+8, DebugBackend +4, clearKeyConfig +4, OPluginManager D1 +4 (slot noise).
GenuineIntel cluster + inst() + odNp1000Debug + dtor group ALL size-EXACT.

### Next targets
- libqpe (153 v-only: NMQ* noahmobile classes + Np1000_getDiskSize +
  getNp1000BattryPower + StorageInfo::fileSystemOf_disk; 66 l-only:
  FindDialog/FindWidget REMOVED by vendor; 113 sz-diffs) + FindDialog
  removal + OFileSelector/OPEManager/qwsEventFilter big diffs.
- opieui2: OFileSelector ctor +448, OFileViewFileListView ctor +172,
  uid-artifact v/l-only. opiemm2: rotate_into_data −28 (park? RE?).
- opiepim2: 22/22/16. bin/qpe: NMQ* + RunningAppBar divergence
  (taskChanged — not in any upstream branch) + reloadNp1000_light +
  np1000_init_mount_usb_mmc + LIBS (no opieui2/opiesecurity/qrsync;
  + nm/nmdesktopbase/nmturnon/recorder/madplayer/freetype/pthread).

---

## Opie RE round 2 — libqpe Find* removal + lib triage verdicts (2026-12-12)

### Triage verdicts (all four non-core libs = VANILLA upstream)
- libopiesecurity2: 0/0/0/65 SYMBOL-EXACT.
- libopiemm2: 0/0/1/199 — rotate_into_data −28 = loop-peeling + regalloc
  (V574-583 = 3 peeled loop preheaders; +1 QImage::create call site).
- libopieui2: 2/2/8 — v/l-only = GLOBAL__N uid artifact (fileselector
  lastUsedDir/saveLastDir); all 8 sz-diffs codegen: OFileSelector ctor
  +448 = inlining coin-flips (ours 15× makeSharedNull call sites vs vendor
  13, same semantics; vendor placed 6 blocks out-of-line at func end),
  OFileViewFileListView ctor +172 same family; widget/id/FontListItem/
  oilPaint/OKeyConfigWidget D2/QMap copy = slot noise or regalloc.
- libopiepim2: 22/22/16 — v/l-only = 100% GLOBAL__N uid artifacts (4
  files: otodoaccessxml, opimrecurrencewidget, odatebookaccessbackend{,_xml}
  — same functions, different anon-ns hashes); 16 sz-diffs codegen
  (VCard::replace +128 = QList/QMap node-inlining; TodoAccessXML::load
  −36 = scheduling + vendor strstrlen call-site shape).
⇒ **Vendor mods concentrate in libqpe + opiecore only.**

### libqpe: FindDialog/FindWidget/FindWidgetBase REMOVED (opie-vendor fa10f2028)
Vendor libqpe: zero Find* symbols AND zero Find* strings (moc/slot refs);
no vendor lib/qpe imports them; family self-contained in library/.
Removed from .pro (HEADERS/SOURCES/INTERFACES) + files deleted.
l-only 66 → 5: 3 resource.cpp GLOBAL__N uid + AppLnkPrivate::~D1 +
QMap<QString,QString>::QMap C1 (AppLnk-related, RE pending).
Build gotcha: stale .pro timestamp → Makefile self-regen ran SYSTEM Qt6
qmake (PATH) → Qt6 include paths + Qt6-style .moc. Fix: rm Makefile/.moc/
.obj, regen via top-level make library/Makefile, mkdir .moc/x86-linux.

### libqpe vendor-only inventory (153 — the big RE target)
- NMQ* noahmobile classes (vtables + MI thunks _ZThn36_/+156/160/168/184):
  NMQMainWindow(QWidget*,char*,uint,bool), NMQMessageBox (2 ctors incl.
  (QString&,QString&,QMessageBox::Icon,int,int,int,QWidget*,char*,bool,uint,bool)),
  NMQDialog(QWidget*,char*,bool,bool,bool)+exec(bool), NMQWidget(QWidget*,char*,bool,bool),
  NMCustomTiltebar [sic](QWidget*,char*,uint)+Set/GetCustomButtons+drawButton,
  NMTitleButtonsInterface (GetButtonTip/Width/IntervalWidth/Image/ImageSrc,
  Is/SetTitleVisible, ButtonClicked, SetCustomButtons, drawButton).
  xLab headers: nmqmainwindow.h nmqdialog.h nmqmessagebox.h nmqwidget.h
  nmcustomtitlebar.h nmtitlebuttonsinterface.h (+nmfilebrowser, nmfilerename,
  nmqiconviewitem, nmfilebrowser-icons) = API skeleton.
- Global:: NP1000 extensions (~20): CloseLEDLight, OpenLEDLight_One/Cycle,
  getDesktopMode, get/setDesktopBackgroupMode [sic], get/setDesktopBackgroupPixmap
  [sic], setInputMethods(ushort), showInputMethodNew, Np1000_getSdSize ×2
  (QString&,QString& / double&,double&), Np1000_getUsrDiskSize ×2,
  Np1000_getDeviceInfo(QString&×4), Np1000_mmc_fat_check, Np1000_version_check,
  Np1000_restartScreenSaver, setDefaultBlueStormStyle, setFileTypeToApp,
  xxExecute; + free fns Np1000_getDiskSize(QString&×4), getNp1000BattryPower(int&).
- StorageInfo::fileSystemOf_disk(QString const&).
- QPEDecoration::buttonRect/paintWindowIcon/np1000PaintButton (NP1000
  decoration buttons) + region −9496/qwsEventFilter −8804 (vendor MUCH
  larger — NP1000 key/decoration handling).
- QPEApplication::inputMethods(QWidget*)/setInputMethods(QWidget*,ushort)/exappDir().
- AppLnk::orgType/setOrgType/originalPixmap + AppLnkSet::typeOriginalPixmap
  + MimeType::apps2FolderName (apps2 folder = vendor's apps/ dir?).
- QCache<QImage> instantiation (vtable+dtor+clear+count+deleteItem) —
  vendor uses QCache<QImage> somewhere (image cache).
- ConfigPrivate::ConfigPrivate() v-only (we have it non-exported? check).
- Big sz-diffs: Categories D1 +5156 (ours!), StorageInfo::update +3064,
  Resource::findPixmap −2280, StorageInfo::hasSd −1788, QPEDecoration::paint
  −1620, AppLnkPrivate C1 −1596, QPEManager::eventFilter −1444, AppLnk C1
  +1396/+1336, AppLnk operator= −1308, drawArea −936, help −800,
  PowerStatusManager::getStatus −796, updateCatListFromArray +776...

### Status
- opiecore2 0/0/11/828 ✓ (all vendor mods reproduced, codegen parked)
- libqpe 153/5/113/1831 — Find* done; NMQ*/Global::NP1000/decoration = RE pending
- opieui2/opiemm2/opiepim2/opiesecurity2 ✓ vanilla (codegen/uid parked)
- bin/qpe not yet built (needs NMQ* + vendor nm*/recorder/madplayer .so link inputs)

---

## Opie RE round 3 — noahmobile NMQ* classes reconstructed (2026-12-12)

### Evidence chain
- xLab headers (np1501/vendor-arch/xlab/usr/lib/opie-1.2.0/include/noahmobile/)
  gave the API skeleton (2007 NP1500 generation); vendor np1501 binaries are
  ground truth where they differ.
- Vtable RE via .data.rel.ro + R_MIPS_REL32 (vtables statically pre-filled,
  no RTTI typeinfo; typeinfo slots zero):
  * NMTitleButtonsInterface vtable 0x28 = [off2top][ti][D1][D0][GetButtonImageSrc]
    [GetButtonImage][ButtonClicked][GetButtonWidth][GetButtonIntervalWidth][GetButtonTip]
    — declaration order matches xLab exactly; drawButton NOT virtual.
  * NMCustomTiltebar (QWidget-only!) vtable adds [drawButton][pure][pure]
    (2x __cxa_pure_virtual = GetButtonImageSrc/ButtonClicked pure per xLab).
  * NMQ* MI thunks _ZThn36_/_ZThn156_/_ZThn168_/_ZThn184_ = second base at
    sizeof(QWidget/QMainWindow/QDialog/QMessageBox) = 156/160/168/184 —
    confirmed via offsetof tests (mipsel-g++ -S + li v0,const trick):
    sizeof QWidget=156 QDialog=168 QMainWindow=160 QMessageBox=184,
    QObject=36, QPaintDevice=12 (QWidget : QObject, QPaintDevice).
  * QCache<QImage> vtable = [count][clear][D1][D0][newItem][deleteItem] —
    QCollection virtual order confirmed (qcollection.h); QCache::deleteItem
    (Item=void*) mangles exactly as vendor's — UNMODIFIED Qt 2.3.10 qcache.h.
- Layout: NMTBI = {vptr@0, QCache<QImage> imagCache@4 (32B: QGCache->QCollection
  {vptr,del_item}), dwCustomButtons@36, bHasTitle@40, isTaskBarVisible@41}.
  isTaskBarVisible IN NMTBI (not NMQ*-private as xLab): NMQ* ctors write
  base2+41 (197/201/209/225) — xLab's placement would be base2+44 (NP1500
  layout delta; np1501 vendor moved the member).
- QPalData = {QShared(4), normal(8), disabled(8), active@20, ser_no, inactive}
  — QColorGroup = {QBrush* br, QColorGroupPrivate* d} (8B); palette.active()
  inlines to data+20. QColorGroup::ColorRole: HighlightedText=13, Foreground=0.
- QColor = {pix@0, rgbVal@4}; RGB_INVALID=0x40000000; QColor() inline init
  {0, 0x40000000}; rgb() inline.
- QImageData (QImage::data, PRIVATE in qimage.h — vendor used access hack):
  ref@0 w@4 h@8 d@12 ncols@16 nbytes@20 bitordr@24 ctbl@28 bits@32.
  QImage = 4 bytes (single data ptr) — new QImage(img) = new(4)+copy ctor.
- QString() inline = d(shared_null ? shared_null : makeSharedNull()).
  **[CORRECTED 2026-12-18]** The old reading ("zeroed shared_null GOT slots = the
  vendor linker failed cross-lib data refs; GetButtonImageSrc's QString::null
  copy is dead code") is WRONG. Those zero words are GLOBAL GOT entries
  (index ≥ DT_MIPS_LOCAL_GOTNO) for imported data; ld.so fills them at load time
  without relocation records (see 09-re-tooling.md, "Traps found by the
  2026-12-18 VLE audit"). The code works normally, and libqpe's
  GetButtonImageSrc returning QString::null is live and correct as written.

### Toolchain findings (vendor Ingenic gcc)
- Stack args at caller sp+16 (first 16 bytes reserved) — explains every
  "+16 frame" mystery (NMTBI::drawButton args at 152(sp) not 136(sp)).
- gp = lui+addiu+func_addr per-function anchor, gp_final CONSTANT per region
  (libqpe 0x1d4730, libqte 0x540660-ish); each function's lui/addiu compensates.
- Far .rodata/.bss refs via pre-filled anchor GOT slots (0x50000/0x60000/
  0x70000/0x160000/0x180000/0x1d0000) + addiu signed offset.
- Cross-lib calls = .MIPS.stubs (lw t9,[PLTGOT0]; move t7,ra; jalr t9; li t8,idx).
- Vtables in .data.rel.ro with R_MIPS_REL32 (internal addrs + load bias).
- OUR toolchain: direct lw-t9-got-slot calls (slot+reloc), same anchor scheme
  for far data, same stub sections. Sizes match well.

### Function REs (all committed @2022e95c2 + config follow-up)
- NMTBI::drawButton (vendor 0x778, ours 0x750, −40 parked): col =
  palette.active().color(Active?HighlightedText:Foreground); th = wdi->metric
  (TitleHeight,wd); img = GetButtonImage(b,state); if img.data->bits: draw
  centered (dx = x+(w−QMIN(iw,w))/2 — QMIN proven by (w−w)/2 fallthrough +
  single-load); else key="%1-%2-%3-%4-%5".arg((long)b).arg((long)th).arg(col.name())
  .arg(state&1?"1":"0").arg(GetButtonImageSrc); imagCache.find/insert(new
  QImage(src),cost1,prio0); draw if bits.
- NMCT::drawButton (0x76c SIZE-EXACT after restructure): pressed=(state&1)&&
  (state&2); key="%1-%2-%3-%4" +pressed digit; miss: src=GetButtonImageSrc
  (vtable [vptr+404]), img=QImage(src), alpha loop: hasAlpha=(ctbl[i]&0xff000000)
  xor pressed → ctbl[i]=col.rgb()|0xff000000 or 0; ci=new QImage(img); draw:
  smoothScale(QMIN(w,cw),QMIN(h,ch)) + centered. FIRST ATTEMPT +744 (two-arm
  source with double assignment); single-chain restructure = EXACT.
- NMQ* ctors: base(parent,name,f|WStyle_ContextHelp=0x4000) + isTaskBarVisible
  = hasTaskBar. NMQMessageBox simple ctor: NO ContextHelp (QMessageBox(parent,
  name) plain). event() = tail-call QWidget::event (vendor slot zeroed — dead
  code family). NMQDialog::exec(bool) [vendor addition]: b?showMaximized():show() (vptr+176; was misread as sysShow, fixed 2026-12-18 `72a4d92ef`);
  !in_loop->{in_loop=TRUE;qApp->enter_loop()}; return result() — mirrors
  libqte QDialog::exec() (CHECK_STATE qWarning "modeless dialog makes no
  sense" confirmed in vendor libqte @ non-modal path — our Qt phase already
  reproduces it).
- Access hacks: #define private public TUs (nmqdialog.cpp: in_loop;
  nmtitlebuttonsinterface.cpp/nmcustomtitlebar.cpp: QImage::data) — layout
  unchanged.
- Const-correctness: GetButtonTip NON-const (mangled); drawButton const +
  QCache::insert non-const → const_cast in vendor code.
- ConfigPrivate() ctor: vendor W 0x6c; our inline was discarded by gcc →
  out-of-line = size-EXACT 0x6c (C2 alias extra — byte-phase cleanup).
- LED trio OpenLEDLight_Cycle(int)/OpenLEDLight_One(int)/CloseLEDLight() =
  EMPTY 8-byte void stubs (jr ra; nop).

### Status
libqpe: v-only 36 / l-only 7 / sz-diff 109 / same 1952.
Remaining v-only: Global:: NP1000 ×20 (incl. empty LED trio),
Np1000_getDiskSize, getNp1000BattryPower (/dev/jz-pw DECODED: open→ioctl 2/3→
5-strike debounce on ioctl3==1, *power, return ioctl2 out; fd<0: power=1,
return 4200), StorageInfo::fileSystemOf_disk, QPEDecoration::buttonRect/
paintWindowIcon(0x8=empty!)/np1000PaintButton(106-case switch btn-11 +
QObject::inherits ×3), QPEApplication::inputMethods/setInputMethods/exappDir,
AppLnk orgType/originalPixmap/setOrgType, AppLnkSet::typeOriginalPixmap,
MimeType::apps2FolderName.

## Round 4 — xx/exappExecute + AppLnk cluster + GOT-slot runtime mystery

### Global::xxExecute / exappExecute (COMMITTED opie-vendor@eb9f7c296)
- Both 0x220, 136 insns, instruction-identical to Global::execute (verified
  by normalized diff: only the two string addiu offsets + gp anchor differ).
- qcop messages: xxExecute: "xxExecute(QString)" / **"xxEexecute(QString,QString)"**
  (vendor typo — extra E in the 2-arg message, preserved verbatim);
  exappExecute: "exappExecute(QString)"/"exappExecute(QString,QString)".
- Channel "QPE/System" unchanged. Both size-EXACT after build.

### Vendor AppLnk layout (decoded from setter tail-call offsets)
Setters are 0x1c tail-calls `operator=` to member: setName@4, setExec@40,
setType@44, **setOrgType@48**, setComment@56, setFile@60, setLinkFile@64.
=> vendor inserted `QString mOrgType` between mType and mRotation:
   mName@4, mPixmap@8(16B), mBigPixmap@24(16B), mExec@40, mType@44,
   mOrgType@48, mRotation@52, mComment@56, mFile@60, mLinkFile@64,
   mIconFile@68, mMimeTypes@72, mMimeTypeIcons@76, mId@80, d@84, sizeof=88.
- Confirmed independently: originalPixmap loads via Resource::loadImage(this+68)
  = mIconFile; AppLnk() default ctor stores vtable@0, mName.d@4, QPixmap ctors
  @8/@24 (16B each — QPixmap = QPaintDevice(12B: vptr+2) + data@12).
- sizeof(QPixmap)=16 in vendor Qt (NOT 4) — QPaintDevice base carries the extra
  12 bytes; `lw v,12(pix)` = pix.data.

### AppLnkPrivate / AppLnkImagePrivate
- AppLnkPrivate layout identical ours/vendor: {QStringList mCatList@0 (4B:
  QStringList = QValueList<QString> = {QValueListPrivate*}), QArray<int> mCat@4
  (8B: vptr+shd), QMap<int,QPixmap> mPixmaps@12} = 16B. (Earlier "mPixmaps@8"
  guess was wrong; QList is NOT the QGList-based one.)
- QStringList = QValueList<QString>: QValueListPrivate = {QShared count@0,
  Node* node@4, int nodes@8} (12B); Node = {next@0, prev@4, data@8} (12B),
  self-linked, data = QString() -> shared_null attach + ref++ (inline QString()
  ctor: `d(shared_null ? shared_null : makeSharedNull()); d->ref();`).
- AppLnkImagePrivate vendor adds `QPixmap *Original` @12 (sizeof 12->16):
  inlined ctor in findChildren @0xbca98: new(16), IconName = arg, Small=0,
  Big=0, **Original=0** (third zero-store).
  **Vendor leak**: QDict<AppLnkImagePrivate>::deleteItem @0xc2fa8 deletes only
  Small/Big (D0 vtable[1] calls) + ~QString(IconName) + operator delete(item)
  — Original NOT deleted. Reproduced (dtor unchanged).
  vtable[1] = D0 deleting destructor (no separate operator delete after).

### New functions decoded (all size-exact targets)
- AppLnk::orgType() const @0xb37e0 (0x74): **vendor qDebug trace left in**:
  `qDebug("#%s#\n", "QString AppLnk::orgType() const");` then `return mOrgType;`
  (copy-ctor from this+48 into sret).
- AppLnk::setOrgType @0xb30e0 (0x1c): tail-call `mOrgType = t`.
- AppLnk::originalPixmap @0xb52a4 (0x108):
  `if (d->mPixmaps[2].isNull()) { QImage img = Resource::loadImage(mIconFile);
   d->mPixmaps[2].convertFromImage(img); } return d->mPixmaps[2];`
  3 operator[] calls (check/convert/return); isNull() inlines to data@12 + w@4
  checks; convertFromImage(img, Auto=0); ~QImage at scope end.
- AppLnkSet::typeOriginalPixmap @0xb3a40 (0x190): find via inlined
  QDict<AppLnkImagePrivate>::find(t) = QGDict::look_string(d, &t, 0, 0)
  (QDict : QGDict! a0 = d = &typPix@0; AppLnkSet::d @ this+40 because
  QList<AppLnk> mApps = 32B QGList). Body:
  `if (!alip) return QPixmap();
   if (!alip->Original) { QImage img = Resource::loadImage(alip->IconName);
     if (img.isNull()) img = Resource::loadImage(alip->IconName);   // vendor
     alip->Original = new QPixmap; alip->Original->convertFromImage(img); }
   return *alip->Original;`
  The double-load on isNull() (data->bits==0, read unguarded — matches inline
  `QImage::isNull() { return data->bits == 0; }`) is a vendor quirk, preserved.
- MimeType::apps2FolderName @0x4c794 (0x128): exact copy of appsFolderName
  (which is size-exact "same") with `qpeDir() + "apps2"`.

### No internal callers
orgType/setOrgType/originalPixmap/apps2FolderName have NO callers inside
libqpe (no prefilled GOT slots, no direct jal) and bin/qpe imports only
typeOriginalPixmap among the new set — dead-ish exports; still must match.

### GOT-slot runtime mystery (IMPORTANT toolchain finding)
- Cross-DSO DATA references (QString::shared_null etc.) end up as **zero .got
  slots with NO dynamic reloc** in BOTH vendor and our builds (vendor .got
  0x1cc740-0x1cf674: 650 zero slots, ZERO relocs into .got; ours: 652/0).
  ld 2.17 + gcc 4.1.2 simply drop them; applnk.o shows R_MIPS_GOT16
  _ZN7QString11shared_nullE but the linked .so has slot=0, no reloc.
- Qt's own qstring.h: "No safe way to pre-init shared_null on ALL
  compilers/linkers." — known issue family.
- Consequence (static reading): inline QString() ctor derefs slot -> v0=0 ->
  `lw v1,0(v0)` reads absolute 0; QString dtor's `d != shared_null` compare
  reads *0. Straight-line in AppLnkPrivate ctor + apps2FolderName dtor paths.
- Function refs are FINE: local funcs + imported funcs via prefilled .got slots
  -> .MIPS.stubs -> common dispatcher [0x1cc770]=0x159f10 (absolute, no
  relocs — same scheme in our build; works because... see below).
- **qemu-mipsel EMPIRICAL TEST**: vendor bin/qpe runs under
  `qemu-mipsel -L fullrootfs` with vendor glibc 2.3.6 — prints its banner,
  executes libqpe config code ("could not open for writing `/Settings/...'"
  = libqpe config.cpp:692 qWarning), reaches device probing (touch/keyboard).
  So the vendor stack genuinely executes at runtime; our build (same
  toolchain+source patterns) has identical slot semantics. Static shape
  matching is the correct bar; do NOT "fix" zero slots.
- cmp-report convention: diff = ours - vendor (negative = vendor bigger).
  Report lists only top-80 sz-diffs (findChildren -4 hidden below cutoff;
  vendor 0xae0 vs ours 0xadc pre-mOrgType).

### Status after AppLnk cluster commit
libqpe: v-only 12 / l-only 7 / sz-diff 114 (pre-cluster rebuild) / same 1971.
Remaining v-only 12: Np1000_getDiskSize(QString&x4) 0x5a0,
QPEDecoration::buttonRect/paintWindowIcon(0x8 empty)/np1000PaintButton(0x53c),
Np1000_restartScreenSaver 0x37c, Global::setFileTypeToApp 0x6d4,
setDefaultBlueStormStyle 0x580, + AppLnk-cluster leftovers being written now.

## Round 5 — WDI enum extensions + np1000PaintButton decode

### WDI header (opie-vendor/library/windowdecorationinterface.h)
Extended to xLab np1501-confirmed enums — evidence from vendor binary:
- WDI::metric jumps on **sltiu-26** (@0x7dda8) → Metric = 26 values:
  xLab layout inserts **MinimizeWidth=9 BEFORE CornerGrabSize (9→10)** +
  ExtraAWidth..ExtraOWidth (11..25).
- WDI::drawButton jumps on **sltiu-20** (@0x7f9e8) → Button = 20 values:
  {OK=0, Close=1, Help=2, Minimize=3, ExtraA=4..ExtraO=18, Maximize=19}
  (Maximize moved 3→19, Minimize inserted at 3).
- Current metric sizes: ours 0x1d0 = vendor 0x1d0 (coincidence; vendor has
  26-entry table), drawButton ours 0x214 vs vendor 0x240 (−44, backlog),
  drawArea −936 (backlog), mask same 0x238.
- QObject : public Qt in this tree → unqualified WState_* enumerators only
  resolve inside QWidget descendants (DecorHackWidget ok); QPEDecoration
  members need Qt:: qualification.

### qt_vendor_reserved IDENTIFIED (was TODO from Qt phase)
QWidget@48 low byte read by decoration code: np1000PaintButton/paintButton
Close-case reads ((char*)w)[48] — vestigial (both branch arms converge on
the same drawButton call).

### QPEDecoration vtable deltas (vendor 0x5c=23 slots vs ours-pre 0x54=21)
1. buttonRect — vendor QPEDecoration override (base slot 3, was
   QWSDecoration::buttonRect) — DONE size-exact 0xb8:
   `return region(w, w->rect(), r).boundingRect();` (w->rect() == inline
   QRect(0,0,crect.width(),crect.height()); crect@76; region = vtable[3]).
2. np1000PaintButton — NEW virtual, vtable slot 19 (BEFORE help!) →
   declaration must precede help in class body.
3. paintWindowIcon — NEW virtual, LAST slot (after help) — DONE 0x8 empty
   stub; xLab header line 76 declares it virtual protected.
QPERegion enum extended per xLab: Help=LastRegion+1(16), ExtraA..ExtraO =
UserDefined+1..+15 (101..115), ExtraMin/ExtraMax/ExtraOK aliases (116).

### np1000PaintButton (@0x84118, 0x53c) full decode
Signature: void (QPainter*, const QWidget*, Region, int state).
Entry: s1=this, s8=painter, s2=w, s6=Region; nm = helper(w) → [sp+124].
Switch on Region−11, 106-entry table @0x180810 (gp-relative entries):
- 11 Close→b=1, 12 Minimize→b=3, 13 Maximize→b=19, 16 (QPERegion::Help)→b=2
- 101..115 ExtraA..O → b=4..18 (each: li s3,N; b common)
- 14..100 (gaps) → epilogue (return)
- 116 ExtraOK: nm? { !helpExists()→return; b=2 } : {
    widget_state & v1(stale reg!) → bnez→common with b UNINITIALIZED
    (vendor artifact); else b=0; inherits("QDialog"?)&&... chain:
    !QDialog||QMessageBox||QWizard → helpExists path (b=2 or return);
    else b=0 (second li s3,0) }
Common (841e8): WindowData wd (rect=QRect() {0,0,-1,-1}, palette=QPalette(),
caption=QString() via shared_null slot) → windowData(w,wd) →
titleHeight = wdiface->metric(TitleHeight,&wd) [vtable[5]; QUnknownInterface
= 3 slots: queryInterface/addRef/release] → brect = region(w,w->rect(),type)
.boundingRect() → cg = w->palette().active() → setPen(HighlightedText=13 /
Text=6 per wd.flags&Active=4) → oldClip = painter->clipRegion() (copy from
painter+40; NO setClipRegion at all — vendor dropped flicker logic, keeps
oldClip dead) → wdiface->drawArea(Title,painter,&wd) [vtable[6]] →
branch: nm && 4<=b<19 → NMTBI path @84558:
    nm->drawButton(wdiface, b, painter, &wd, brect.x1, titleHeight+brect.y1,
    **nm+1** (uninitialized-int artifact!), brect.height()+1, state)
    [DEAD in vendor: helper strings corrupted → nm always 0]
  else b==1(Close): lbu w+48; beqz→A; b→A (vestigial)
  else path A @843b0: wdiface->drawButton(b, painter, &wd, brect.x1,
    titleHeight+brect.y1, brect.width()+1, brect.height()+1, state)
    [vtable[7]]
Cleanup: ~QRegion(oldClip) @84404; ~wd.caption (deref+shared_null compare+
deleteSelf) @84414; ~QPalette(wd.palette) @84460; epilogue @84474.
NOTE y = titleHeight + brect.y() (NOT vanilla brect.y()); w/h have +1.

### Helper @0x7c6a0 (static, vendor position: right after paintWindowIcon)
Class-sniff via QObject::inherits → NMTBI second-base offsets:
  "NMQWidget"→w+156, "NMQDialog"→w+168, "NMQMessageBox"→w+184,
  "NMQMainWindow"→w+160, else 0.
**Vendor .rodata corruption**: all 4 inherits strings (+ all 3 tail-chain
strings @0x1810C0/C8/D4) point mid-string into the qcop name table
("eOrQuit()" etc.) → always false → helper always 0 → NMTBI path dead.
Real class names recovered from NMTBI base offsets (prior session:
NMTBI second base @156/160/168/184 in NMQ*). Our build uses real names
(path C becomes LIVE here — with the nm+1 garbage arg, matching vendor
statics).
paintButton (vendor 0x5d0, +380 vs ours) = SAME rewrite (same helper,
same 106-case table @0x180668, same artifacts incl. lui v1,0x1 dead) —
backlog sz-diff; source pattern shared.

---

## Round 5 completion (opie-vendor @aa464652b)

### np1000PaintButton ACCEPTED at 0x534 (−2)
gcc 4.1.2 live-range bug: CSEs the path-C `height()` subu BELOW its branch.
Dead export (no callers in libqpe/qpe/libnm*); path C dead in vendor anyway.
asm barriers don't defeat the CSE. Documented in code.

### Np1000_restartScreenSaver ACCEPTED at 0x380 (+4)
Scheduler artifact: vendor filled the i1-clamp delay slot with the ms[0]
store; ours emits nop. Two source reorderings tried, no effect. In code.

### setDefaultBlueStormStyle SIZE-EXACT 0x580 FIRST TRY
Config("qpe",User)/setGroup("Appearance")/9 writeEntries: Decoration=
libbluestorm.so, LeftHand=false, Style=libtheme.so, rotatedir=0,
TimeForeColor=FFFFFF, DesktopTabRed/Green/BlueValue=255. Vendor .rodata
has the 8th key corrupted ("alue" — mid-string inherit from the qcop table);
used the intended "DesktopTabBlueValue", corruption documented.

### setFileTypeToApp (0x6cc vs 0x6d4, −8 PARKED)
Uninitialized-tp UB reproduced: `QString* tp;` assigned only in the b-branch;
else-branch passes the STALE s6+8 as readEntryDirect key AND the second
lower() source (call-verified identical arg values both sides).
QStringList copy+detach CONFIRMED in vendor: copy = unconditional d->ref++
(421cc), then begin() detach (`sltiu ref,2; bnez skip` → ref−−, new(12)×2).
Our gcc merges the ref++ into the detach check (same R+1<2 condition,
same net stores) — allocation noise only. −8 parked.

### WDI enums CONFIRMED for np1501 by vendor binary
windowdecorationinterface.h extended to xLab enums (Button 20 / Metric 26).
Evidence: WDI::metric sltiu-26 @0x7dda8, WDI::drawButton sltiu-20 @0x7f9e8.
Metric inserts MinimizeWidth=9 before CornerGrabSize (9→10); Button:
OK=0,Close=1,Help=2,Minimize=3,ExtraA..ExtraO=4..18,Maximize=19.

### qt_vendor_reserved
QWidget@48; np1000PaintButton/paintButton read its low byte (lbu) —
the "np1000 special" flag. WState_Reserved1=0x10000 in qnamespace.h.

### Delay-slot lessons (this round)
Vendor `li s3,20`, `sw a0,44(sp)`, `move s3,zero`, `andi s8,a2,0xff` etc.
sit in delay slots — ALWAYS recheck before declaring code dead. The
"discard" results (Suspend read, H's bool return) are real: stored/dropped.

## Round 6: Np1000_getDiskSize + the double-passing ABI

### ABI FINDING (toolchain-wide, vendor+ours identical)
This o32 variant has 32-BIT FP REGISTERS: a double spans an EVEN-ALIGNED
FP register PAIR (cvt.d.w $f20,$f0 writes f20/f21; cvt.d.w $f2 writes
f2/f3). Doubles are passed to callees as TWO GPR WORDS: `mfc1 a2,$f20`
(low) + `mfc1 a3,$f21` (high). Stack arguments start at **16(sp_call)**
(not 0!): arg(double,int,char,int) with sret → a0=sret, a1=this,
a2/a3=double words, [16]=int, [20]=char, [24]=int. libqte's arg() reads
72/76/80(sp) with its 56-byte frame = 16/20/24(sp_call) ✓. Our gcc 4.1.2
emits the same convention (f0/f1 pair + mfc1 a2/a3 + 16/20/24 stores) —
consistent everywhere, no action needed.

### Np1000_getDiskSize (free fn, vendor 0x41c20 0x5a0; ours 0x40664 0x578, −40 PARKED)
- xLab global.h declares a Global MEMBER (bool, under QTOPIA_INTERNAL_
  LANGLIST) — but the vendor np1501 symbol is _Z18Np1000_getDiskSize...
  (FREE, no N6Global). xLab not authoritative; np1501 = free function.
  Return type indistinguishable (li v0,1); used int. NO vendor binary
  imports it — dead export, reproduced for completeness.
- Param 1 (a0) NEVER written: dies unsave'd in the prologue (41c74
  move a0,s2 overwrites it). Params 2/3/4 = the three output QStrings.
- Helper np1000_diskSizeOf (static, vendor 0x41a50 0x1d0; ours 0x40494
  **SIZE-EXACT 0x1d0**):
    const FileSystem* fs = si.fileSystemOf_disk(disk);  // temp QString(disk)
    if (!fs) { total=avail=used=0; return false; }      // 41be8 zeroes all 3
    k = blk/1024        (truncating idiom bltz→+1023→sra; NEGATIVE blkSize
                         takes blkSize+1023 first)
    d = 1024/blk        (checked div, break trap on 0)
    if (k==0) { if (d!=0) k=1; else d=1; }   // (0,0) arm: k STAYS 0
    else if (d==0) d=1;
    total = k*totalBlks/d   (mult+mflo, checked div)
    avail = k*availBlks/d
    used  = total - avail   (total RELOADED from memory — 41b94)
    return true
  FileSystem has NO vtable: fsdisk@0 fspath@4 humanname@8 blkSize@12
  totalBlks@16 availBlks@20 — direct member loads. For power-of-two
  blkSize the clamped formula == totalBlks*blkSize/1024 (KB).
  (k==0 && d==0) is UNREACHABLE (k==0 needs |blk|<1024, d==0 needs
  |blk|>1024) but emitted verbatim.
- Caller: StorageInfo si (sp+136); si.update(); SIX helper calls
  mtdblock0..4 + ssfdc1 (device strings @0x15d610-0x15d65c via the
  0x160000-base GOT idiom); bool results discarded (stored to 16(sp)
  then dropped). Aggregates (each x/1024 = truncating idiom, then
  int→double→"%1".arg(x,0,'f',2)):
    q2 = (total(mtd0)+total(mtd1)+total(mtd2)+total(mtd3))/1024
    q3 = (total(mtd4)+total(ssfdc1))/1024
    q4 = (avail(mtd4)+avail(ssfdc1))/1024
  return 1 always. avail/used of mtd0..3 computed but never aggregated.
- ~StorageInfo inlined tail (vendor 420dc / ours 40b0c) — IDENTICAL shape
  in both builds: si.vptr=StorageInfoVtable+8, QList.vptr=QListVtable+8,
  **jalr t9 with t9 = ZERO GOT SLOT** (the known vendor-broken-slot
  pattern — OUR build reproduces it: 652 vs 650 zero slots), QGListD2Ev
  (&si+36), QObjectD2Ev(si). 6 deleteSelf sites each side. 3 clamp cold
  blocks (+1023) + 6/5 null-check cold blocks (vendor 6, ours 5 — one
  merged; placement noise).
- −40 = allocation noise: vendor keeps the double in callee-saved f20/f21
  (swc1/lwc1 ×4, 256-byte frame) and spills params 3/4 to 264/268(sp);
  ours uses caller-saved f0/f2 (240-byte frame) and keeps params in
  s4/s5/s6. Call-verified semantic-equal. PARKED per codegen-residuals
  policy.

### MILESTONE: v-only = 0
cmp report after round 5+6: v-only 0 / l-only 6 / sz-diff 112 / same 1985.
File 1720596 vs 1895719 (+175123 — .rodata layout/alignment, convergence
phase). l-only 6 = pre-existing visibility artifacts (resource.cpp
qembed_findImage anon-namespace trio + guard + dummy, ConfigPrivate C2,
QMap<QString,QString> ctor + QMapPrivate D1) — vendor has them local/
inlined; ours exports. Convergence-phase items.

## Round 7: paintButton vendor rewrite — SIZE-EXACT 0x5d0 FIRST TRY (@4da1c5ece)

### Structure (decoded from vendor 0x83b48 0x5d0; ours was 0x468 vanilla)
paintButton = np1000PaintButton structure + VANILLA tail:
- same 106-case switch on Region-11, own gp-relative jump table @0x180668;
- same NMTBI dispatch (nm && ExtraA<=b<Maximize) — NMTBI::drawButton is a
  DIRECT call (GOT-prefilled, const member: _ZNK23NMTitleButtonsInterface
  10drawButtonEP25WindowDecorationInterfaceNS0_6ButtonEP8QPainterPKNS0_
  10WindowDataEiiiiN9QWSButton5StateE), NOT a vtable call;
- same np1000-special Close (lbu w[48] -> b=20, li in the delay slot);
- same ExtraOK stale-mask artifact + QDialog/QMessageBox/QWizard checks +
  second helper call;
- BUT both drawButton paths use VANILLA coords: (brect.x(), brect.y(),
  brect.width(), brect.height(), state) — NO titleHeight+brect.y() (NP),
  NO +1s, NO nm+1 garbage width;
- the vanilla flicker-clip logic is KEPT (NP dropped it): oldClip =
  clipRegion(); setClipRegion(QRect(brect.x(), tbr.y(), brect.width(),
  tbr.height())); ... setClipRegion(oldClip). The clip QRegion is built
  via QRegion(const QRect&, RegionType=0=Replace).
- QWidget::rect() = QRect(0,0,crect.width(),crect.height()) — 0-BASED —
  so tbr.y() folds to -titleHeight (a bare negu s2,s6) and tbr.height()
  = titleHeight; tbr.left()/width() dead, eliminated.
- gcc computes the clip-rect width in the QRegion-ctor jalr delay slot
  (s2 = a3+1 AFTER the rect is stored) and reuses it as the drawButton
  width arg on both paths.
- PB frame 200 vs NP 176 (+24 = oldClip QRegion + clip QRect).

### Jump-table verification (method note!)
Switch dispatch: `sll v0,idx,2; lw v1,slot(gp)=0x180000; addiu v1,v1,off;
addu v0,v0,v1; lw a0,0(v0); addu a0,a0,gp; jr a0` — **table entries are
gp-RELATIVE** (target = gp + entry). Verify with gp = lui<<16 + addiu +
funcaddr (t9 = own address at entry). CAUTION: recompute that hex
carefully — a 0x200 slip in gp_o (0x1CD520 vs correct 0x1CD720) made
every entry look 0x200 off. Cross-check gp via the dispatch lw slot:
gp - 32724 must land inside .got. With gp_o=0x1CD720: vendor table
@0x180668 vs ours @0x1797d4 — **all 106 entries MATCH** normalized
(rel targets: 0x4a0 Close-block, 0xcc inline Help li s8,2, 0x3f8 default,
...).

### Result
0x5d0 size-exact first try; 369=369 insns; 40 balanced 1:1 replace hunks
(GOT slots / .rodata immediates / reg renames s3<->s4 only); zero call
diffs; table identical. cmp: sz-diff 112->111, same 1985->1986, v-only 0.

## Round 8: WDI trio — drawButton + metric SIZE-EXACT, drawArea TitleText (@5d975253f)

### drawButton (vendor 0x7f9e8 0x240; was −44) — SIZE-EXACT FIRST TRY
20-case switch (sltiu-20 + gp-relative table @0x1805f8): OK AND
ExtraA..ExtraO (16 table entries) share the okImage body; Close/Help/
Minimize/Maximize each get their own. Fifth IMAGE_METHOD added:
`IMAGE_METHOD(minimizeImage,MinimizeButton)` (vendor @0x7f85c, between
drawArea and drawButton; 0x18c size-exact like the others).
Result 0x240 exact, 141=141 insns, 14 noise hunks, TABLE MATCHES
(all 20 gp-relative entries; body order Close/Max/OK+Extras/Min/Help).
Tail = vanilla unchanged: 3-arg drawImage compiles to the 7-param
overload `drawImage(x,y,img,sx=0,sy=0,sw=-1,sh=-1)` (qt2 has NO 3-arg
symbol — defaults materialize at the call site); the `li v0,-1` in the
bnez delay slot feeds BOTH arms (the 0x7fc04 "pressed" path receives
v0=-1, NOT the state&2 value — delay-slot lesson AGAIN).

### metric (vendor 0x7dda8; dynsym size 0x1d0 NOT 0x2f8!) — SIZE-EXACT
CAUTION: vendor libqpe is STRIPPED (no .symtab); the dynsym SIZE field
is authoritative (0x1d0). The static-QString helper cluster @0x7df78
(f(0,-1)=destruct / f(1,-1)=construct shared_null static, + two tail
thunks @0x7e060/0x7e080 calling f(0/1,-1)) is a LOCAL function between
metric and windowData — NOT part of metric's size. (My earlier 0x2f8
was a range-estimate error — the cmp report never listed metric because
both sides were already 0x1d0.)
26-case switch (sltiu-26 + table @0x180590): Extra*Width (11-25) share
the okImage body; **MinimizeWidth (9) shares the CLOSE image body**
(vendor quirk — minimizeImage width never wired in). Bodies otherwise
vanilla (TitleHeight 19/15 on desktop>320, borders 4, CornerGrab 16,
widths via xxxImage(metric(TitleHeight,wd))->width()). Result 113=113,
size-exact, 11 noise hunks, same body order.

### drawArea (vendor 0x7f034 0x828; was −936) — now +12 PARKED
Border + Title verified as PURE VANILLA compilations (same 6 metric
calls, role 10=Background / 12=Highlight, dark() default 200, QPen
(QColor,0,SolidLine) = the vanilla `titleLines = titleBrush.color()`
converting-constructor path, fillRect/setPen/drawLine-loop identical).
**TitleText is the vendor rewrite — greedy ellipsis truncation:**
    availW = r.width() - metric(OKWidth) - metric(CloseWidth) - 3;
    QFontMetrics fm(p->font());            // painter+28 = cfont
    QString text = wd->caption;            // copy-ctor
    int len = wd->caption.length();        // = d->len direct, NO null check
    for (i = 0; i < len; i++) {
        int w = fm.width(wd->caption.left(i) + "...");   // len=-1 default
        if (availW < w) { text = wd->caption.left(i-1) + "..."; break; }
    }                                      // i=0 overflow -> left((uint)-1)
    p->drawText(r.x()+3, r.y()-th, availW, th, AlignVCenter=32, text);
    // 9-param drawText, (len=-1,br=0,internal=0) defaults materialized
Note x = r.x()+3 (NO HelpWidth) and the -3 moved from vanilla's x into
the width. operator+(QString,const char*) = copy+fromLatin1+operator+=
temp pattern verified. Result 0x834 (+12): our gcc spills five temp
addresses ([132]/[136]/[140]/[144]/[148]) where vendor keeps them in
s-regs; declaration-order tweak (text before fm) made it +20 — reverted;
PARKED per residuals policy.

### Misc
- QString::length() (not len()!) = `return d->len;` no null check.
- QColorGroup roles in this build: Background=10, Highlight=12, Text=6,
  HighlightedText=13.
- AlignVCenter = 0x20 = 32.
- cmp: v-only 0 / l-only 6 / sz-diff 110 / same 1987.

## Round 9: region() decode — the DELAY-SLOT CAPTURE insight

### s0 mystery SOLVED
Vendor region() prologue: `jalr helper(w)` @846a8, then updateActive setup,
`jalr updateActive` @846c8 with **`move s0,v0` in its DELAY SLOT** @846cc —
the delay slot executes BEFORE the callee → s0 = the HELPER's result (nm),
captured before updateActive clobbers v0. NOT a residual! Same trick in
every body (Close: `jalr helper` @85c18 with `subu s1,v0,a1` in the delay
slot → s1 = rect.right() - closeWidth computed with the PRE-call v0 =
rect.x2 — the "dead load" @85c08 was rect.right(), and s1 = nm-closeWidth
was WRONG: it is rect.right()-closeWidth ✓ vanilla).

**Lesson (again, louder): ALWAYS check whether the suspicious instruction
after a jalr is its delay slot. The vendor gcc LOVES delay-slot captures.**

### Helper strings INTACT (corrects round-5 note wording)
The 0x7C6A0 sniff helper references 0x1801E0/1EC/1F8/208 = "NMQWidget"/
"NMQDialog"/"NMQMessageBox"/"NMQMainWindow" — INTACT → the helper WORKS
in the vendor (returns w+156/168/184/160 for NMQ* widgets, else 0). The
round-5 "corruption" claim applies to OTHER string copies (the QDialog/
QMessageBox/QWizard trio referenced at 0x1810C0/C8/D4 = "ool)"/
"setDateFormat(DateFormat)"/"t(DateFormat)" — corrupted). The INTACT trio
lives at 0x1800C0/C8/D4. np1000PaintButton/paintButton remain verified
against the vendor binary regardless.

### region() structure (vendor 0x84654, 0x3518; ours vanilla 0x1000)
- sret ABI: QRegion returned via hidden a0 (this toolchain returns
  non-POD classes in memory — same family of quirks as double-in-GPRs).
  Params: a0=sret, a1=this, a2=w, a3=r, [16]=type.
- Prologue: nm=helper(w) [delay-slot-captured to s0 across updateActive];
  updateActive([this+24]=qpeManager); WindowData wd (QPalette default-ctor
  @364, caption shared-null init, rect fields from r); windowData(w,&wd);
  wdiface->metric(0,5,6,7,10,...,24,25) → [504],[500],[496],[492],...
  (th, okWidth, closeWidth, helpWidth, ..., ExtraNWidth@388, ExtraOWidth@384);
  QRegion() default-ctor to sret; **switch(type-11? NO — switch(type):
  sltiu-117 + 117-entry gp-relative table @0x1809B8**).
- Default path (86 of 117 types: 0,14,17..100): cleanup (caption
  deleteSelf + ~QPalette) + QWSDefaultDecoration::region(sret=sp+32, this,
  w, r, type) + QRegion::operator=.
- Custom bodies: types 1..13,16 + (12,15 SHARED = cleanup+EMPTY return —
  vendor DROPPED the vanilla Minimize needsOk logic!) + 101..116 (ExtraA..O,
  ExtraOK). Type 16 = QPERegion::Help (=LastRegion+1).
- s0(=nm) gate at 84a00: if nm==0 → zero [444..484]+s7/s8/s2/s1 → dispatch;
  else nm->vtable-slot5(4,5,6,7..., &wd) with `blez` guards → [440],[436],
  [432],... (DOUBLE-CALL pattern: call→blez skip→call again→store — the
  source apparently guards with a second call; slot5 of NMTBI's vtable).
- Body 101 (0x85de0): if(!nm)→empty; nm->GetCustomButtons()@0x13e248;
  if(<=0)→empty; helper(w) again (delay-slot capture s0=nm-[440]);
  if(!nm)→87130 needsOk/inherits chain; else: helpExists?(this) &&
  (w[60]&0x4000) → s0 -= helpWidth; rect build with [484],[496],[504]...
- Close body (type 11): left = rect.right()-closeWidth [delay-slot];
  nm=helper; if(!nm){ if(wstate&0x10000) left-=okWidth; else
  inherits-chain(0x1801C0/C8/D4 = CORRUPTED "en area."//"/"1accept()" —
  intended trio presumably QDialog/QMessageBox/QWizard; intact copy at
  0x1800C0/C8/D4) → keep left unless (A && !B && !C); } region=QRect(left,
  rect.top()-th, closeWidth, th) via QRegion(QRect,0).
- Region enum: None=0,All=1,Title=2,Top=3,Bottom=4,Left=5,Right=6,TopLeft=7,
  TopRight=8,BottomLeft=9,BottomRight=10,Close=11,Minimize=12,Maximize=13,
  Normalize=14,Menu=15,UserDefined=100; QPERegion: Help=16,ExtraA..O=101..
  115,ExtraOK=116. Table custom: 1,2,3,4,5,6,7,8,9,10,11,(12,15),13,16,
  101..116.

### Status
region() decode IN PROGRESS — 30 bodies, delay-slot capture pattern now
understood. NOT yet written. Deferred in favor of smaller targets if
time runs out (help −800, helpPath −328, windowData +112 next).

## Round 10: region() rewrite — semantically complete, −9496 → −1320 (@803870d2c)

### The delay-slot CAPTURE pattern (THE key to this whole function)
`jalr updateActive` @846c8 followed by `move s0,v0` @846cc — the move IS
the delay slot → s0 = nm (helper result) captured BEFORE the callee.
Same everywhere: Close `lw rect.x2; ...; jalr helper; subu s1,v0,a1`
(subu = delay slot → left = rect.right()-closeWidth, NOT nm-closeWidth).
**Check delay slots before concluding a value is garbage.**

### NMTBI vtable map (NMTitleButtonsInterface does NOT inherit WDI)
D1@0 D0@4 GetButtonImageSrc@8 GetButtonImage@12 ButtonClicked@16
**GetButtonWidth@20** **GetButtonIntervalWidth@24** GetButtonTip@28.
The prologue's "metric 4..18" calls = GetButtonWidth(ExtraA..ExtraO
BUTTON ids) — not WDI metrics. GetCustomButtons/SetCustomButtons/
SetTitleVisible/IsTitleVisible/drawButton = non-virtual (direct calls).

### Prologue (vendor)
nm=helper(w) [delay-capture across updateActive]; WindowData+windowData;
wdiface metrics: th[504] ok[500] close[496] help[492] + DEAD
metric(MinimizeWidth) call + grab[488] + extraW[0..14]=[440..384]
(ExtraAWidth..ExtraOWidth); if nm: pass1 extraW[i] = GetButtonWidth(
ExtraA+i) if >0 (DOUBLE CALL — guard+store, gcc can't CSE), pass2
rawW[0..10]=[484..444] = GetButtonWidth(ExtraA..ExtraK) unguarded;
DEAD GetButtonIntervalWidth(ExtraK..N) clamp cascade → s7/s8/s2/s1
(NEVER read — vendor RE remnant); else: rawW+iv zeroed [444..484]+sregs.
[CORRECTED 2026-12-18/19: pass 2 is GetButtonIntervalWidth for all 15
(A..O), and s7/s8/s2/s1 = interval L..O ARE read by ExtraL..ExtraO; see
27z-add125.]
QRegion() default-ctor to sret; switch(type) sltiu-117 + table @0x1809B8.

### Bodies
- Borders (Top/Left/Right/Bottom/TopLeft/TopRight/BottomLeft/BottomRight)
  + All: PURE VANILLA (mask/boundingRect/grab math; All = isMaximized ?
  QWSDefaultDecoration::region : mask-rect).
- Minimize: needsOk logic DROPPED → empty; shares cleanup+return body
  with Menu.
- Title/Close/Maximize: vanilla math + `if (!nm2 && needsOk()) adjust`
  (nm2 = per-body helper re-call, delay-captured). needsOk() =
  wstate&WState_Reserved1 || QDialog&&!QMessageBox&&!QWizard — the
  chain IS inlined needsOk. Maximize keeps QDialog + desktop>350 gates.
  Vendor's inherits string copies @0x1801C0/C8/D4 CORRUPTED ("en area."//
  "/1accept()") — intended trio intact @0x1800C0/C8/D4 (used in ours).
- Help: `&&` gate (vendor changed ||→&&): helpExists() &&
  testWFlags(WStyle_ContextHelp=0x4000); x = rect.right()-helpWidth
  [-okWidth chain]; rect(x-closeWidth, rect.top()-th, helpWidth, th).
- ExtraA..O (101..115, k=0..14): iff nm && GetCustomButtons() > k:
  x = rect.right()-extraW[k] (delay-capture); needsOk-chain -okWidth;
  helpExists&&ContextHelp -helpWidth; x1 = x - close - Σ(i<k)extraW[i] -
  Σ(i≤min(k,10))rawW[i] (rawW SATURATES at 11: ExtraO = 14 extraW + 11
  rawW subs, verified); rect(x1, rect.top()-th, extraW[k], th);
  QRegion(QRect, Rectangle=0).
- ExtraOK (116): INVERTED: only when helper==0 (non-NMQ) && needsOk() &&
  rect.left()+th < rect.right()-close; rect(right-close, rect.top()-th,
  closeWidth, th).

### Residuals (−1320, parked)
- Our gcc DCEs the dead GIW clamps (keeps 4 calls, drops clamp branches
  + s-reg stores + else-zeroing of them) — vendor kept them. ~−90.
- Our gcc loop-ifies the else rawW zeroing (vendor: explicit stores).
- Body/chain placement noise (vendor chains cold-scattered @0x871xx;
  ours clustered; per-chain lui v1,0x1 vs delay-slot capture).
- All LIVE paths call-verified (ExtraB 1:1 incl. capture; ExtraC formula
  via accumulation; ExtraO saturation; ExtraOK inversion).
- NOTE: our libqpe gp changed after relink (region gp_o=0x1CFCC0; table
  slot @0x1C7CF0=0x180000, helper slot @0x1C7D00=0x80000) — ALWAYS
  re-derive gp/slots after each rebuild; opdis annotations from a stale
  build mislead.

cmp after round 10: v-only 0 / l-only 6 / sz-diff 110 / same 1987.
Next: help (−800), helpPath (−328), windowData (+112).

## Round 11: windowData SIZE-EXACT (@ea9522160) + helpPath investigation (parked)

### windowData (+112 → 0x198 SIZE-EXACT)
The vendor REMOVED the whatsThis caption branch: `wd.caption = w->caption()`
unconditionally (QString sret + operator= + temp cleanup) — no
whatsThisWidget() compare, no tr("What's this..."). Rest vanilla:
QApplication::palette() is STATIC with default arg 0 (`static QPalette
palette( const QWidget* = 0 )` — a0=sret, a1=NULL, both builds identical);
isMaximized() a real call; testWFlags(WStyle_Dialog=0x2000) +
activeWidget() (qm->active.d->o via [qm+40]->[+40]) inlined into flags
(Maximized=0x01, Dialog=0x02, Active=0x04); reserved=1. 99=99 insns,
7 noise hunks. cmp: sz-diff 110→109, same 1987→1988.
NOTE: mangled name is 10windowData (not 11) — 'windowData' is 10 chars.

### helpPath (−328) — PARKED, decode incomplete
Vendor (@0x474d8, 0x19a8) vs ours (@0x47418, 0x1860):
- Vendor calls QPEApplication::exappDir() early (temp @sp+68 → [96]);
  qpeDir temp → [92]; [100] = a loop temp (@sp+76).
- ONE exappDir use: @0x47c08: temp@40 = operator+(exappDir[96], "/help/"
  @0x15d7f8); [88] = copy; [88] += [100]; then operator+([88],
  str@0x15d7ec) → appended to path (QValueList append inline). So ONE
  extra entry: exappDir + "/help/" + [100] + str(0x15d7ec).
- str@0x15d7ec = "ion " — ANOTHER mid-string corruption (neighbors
  0x15d7d8 = "t start the application ", 0x15d7f8 = "/help/") — the
  intended suffix is probably "/html" but NOT recoverable with certainty
  → parked (needs the vendor's original string table or more context).
- operator+(QString,const char*) = _ZN7QStringpLE... weak symbol W in
  libqpe @0x49780 (vendor) — called 8× in vendor helpPath.

### ~~LINK ANOMALY~~ → RESOLVED IN ROUND 12: NOT AN ANOMALY (arithmetic error)
Round 11 claimed our libqpe used per-function gp values and that
helpPath's qpeDir slot was zero (jalr→0). WRONG on both counts:
- Arithmetic: helpPath prologue 0x190000-30680+0x47418 = **0x1CFC40**
  (round 11 wrote 0x1CFC20 — subtraction slip). With the correct gp,
  the qpeDir slot gp-23516 = 0x1CA064 = 0x8bd68 FILLED ✓, and the
  second call slot gp-23488 = 0x1CA080 = 0xbf184 filled ✓. The "zero
  slot" at 0x1CA044 is just an unrelated unused slot.
- Library-wide rescan (script: parse every function's first
  lui/addiu/addu gp triple, gp = lui+addiu+funcaddr):
  OURS = **constant 0x1CFC40 for all 1937 functions**; VENDOR =
  **constant 0x1D4730 for 1721/1725** (the 4 outliers are parser
  artifacts: e.g. paintWindowIcon@0x7c698 is a 2-insn `jr ra` thunk —
  the parser paired the NEXT function's triple with the thunk's label;
  nextVObject has no gp prologue at all). Same scheme both sides.
- The zero .got slots (ours 642/3083, vendor 650) are normal: import
  slots for symbols resolved by DYNAMIC relocs at load time (plus
  padding) — static file content 0 is expected in a PIC .so. The
  earlier "jalr→0 latent crash" claim was based on the wrong gp.
- Root cause of the bogus per-function gp readings: the old opdis.py
  `gp += lo` bug (fixed in fdc7ae7) + the hand-arithmetic slip.
CONVERGENCE NOTE: nothing to fix in the link; gp-relative immediates
will still differ vendor-vs-ours (different .got layout) but that is
normal layout divergence, resolved in the byte-exact phase like all
other section-layout diffs.

### Session state
opie-vendor: getDiskSize+helper (803870d2c parent chain), paintButton
(4da1c5ece), WDI trio (5d975253f), region (803870d2c), windowData
(ea9522160). np1501 notes: 9097704, 7559fcb, 4ce0549, e76bf18 + this.
cmp: v-only 0 / l-only 6 / sz-diff 109 / same 1988.
Remaining big vendor rewrites (backlog): qwsEventFilter −8804,
StorageInfo::update +3064, Resource::findPixmap −2280, hasSd −1788,
QPEDecoration::paint −1620, AppLnkPrivate ctor −1596, eventFilter
−1444, Config::setGroup +1120, help −800, getStatus −796, parse −792,
AppLnk ctor +660, QMapPrivate::clear −616, ... + helpPath −328 (parked
above), region residual −1320 (parked: GIW DCE + zeroing loop + layout).

## Round 12: gp anomaly RETRACTED + helpPath SIZE-EXACT (@2b5845925)

### gp "link anomaly" — arithmetic error, retracted
Library-wide rescan of every function's first gp triple (gp = lui+addiu+funcaddr):
OURS = constant **0x1CFC40** for all 1937 functions; VENDOR = constant
**0x1D4730** for 1721/1725 (4 outliers = parser artifacts: 2-insn `jr ra`
thunks pairing the NEXT function's triple, e.g. paintWindowIcon@0x7c698 →
np1000_titleButtons@0x7c6a0's triple; nextVObject has no gp prologue).
helpPath gp = 0x190000−30680+0x47418 = **0x1CFC40** (round 11 wrote
0x1CFC20 — subtraction slip). At the correct gp both call slots are FILLED
(0x1CA064=0x8bd68=qpeDir, 0x1CA080=0xbf184). The zero .got slots (ours
642/vendor 650) are import/lazy slots — normal. Root cause of bogus
readings: old opdis.py `+= lo` bug (fixed fdc7ae7) + hand-arithmetic slip.
NOTHING to fix in the link. Round-11 section above struck through.

### helpPath decode complete → SIZE-EXACT 1639=1639 insns (first try)
Both round-11 "blockers" were misreads:
- "corrupted string ion @0x15d7ec": it's the TAIL of the intact
  "Could not start the application "@0x15d7d0 (0x15d7ec = +28). String
  pool 0x15d780-0x15d830 fully intact; "/html"@0x15d81c = TAIL-SHARED
  from "/help/en/html"@0x15d814 (linker string-tail merging — legitimate).
- "zero slot jalr→0": −25212(gp)=0x1CE4B4 is the QString **shared-null
  holder** — beqz-guarded lazy init: 0 → makeSharedNull() trampoline
  (@48d60+, several: each beqz target calls makeSharedNull and jumps
  back into the flow). languageList()@0x44860 loads the same slot.
Vendor helpPath structure (gp 0x1D4730):
- prologue: qpeDir() sret→temp@sp+64=[92]; **exappDir() sret→sp+68=[96]**
  (0x8f22c = exappDir, already in our tree since the NP1000 round);
  new(12)×2 sentinel + shared-null refcount++ ; languageList() sret→sp+72.
- loop head 476f8; langs count<2 → small-list append path; iterator s7
  (node+4 advance); lang = *it copy → temp@sp+76=[100] (47800 ctor from s7+8).
- isEmpty gate = lang.d[12] (len) != 0 (47818 lw v0,12(a0); bnez→build).
- NON-EMPTY body builds TWO entries (both vanilla-shaped):
  t1=qpeDir+"/help/" (operator+ sret sp+52=[80]); t2=QString(t1) sp+56=[84]
  (inlined operator+(QString,QString)=copy); t2+=lang (operator+=);
  t3=operator+(t2,"/html"@0x15d81c tail) sp+60=[104]; path+=t3 (QValueList
  append, ~t3 ~t2 ~t1). THEN vendor pair: t4=**exappDir**+"/help/" sp+40;
  t5=copy sp+44=[88]; t5+=lang; t6=operator+(t5,"/html") sp+48=[108];
  path+=t6; ~t6 ~t5 ~t4.
- loop tail: ~lang (converges with empty-case at 47828), s7=s7->next... 
  (47f78 lw a0,76(sp); b 47828), advance 47868, b 476f8.
- post-loop (47f90+): "/pics", "/help/html", "/help/en/html", "/docs"
  — all qpeDir-based, vanilla. String sites: 4788c/47c00 "/help/",
  478d8/47c5c "/html"(tail), 47fa8 "/pics", 48250 "/help/html",
  484f8 "/help/en/html", 487a0 "/docs".
Source change (global.cpp): `QString exappDir = QPEApplication::exappDir();`
up-front + `path += exappDir + "/help/" + lang + "/html";` after the
qpeDir entry inside the !isEmpty() gate. → 1639=1639 insns EXACT, first
try; residual 154 hunks ALL layout: gp slot addrs (vendor .got vs ours)
and string-pool immediates (vendor base 0x160000, ours different pool
addr — same regs/insns). cmp: sz-diff 109→106, same 1988→1991.

### Notes on tooling
- opdis.py slot annotations `; =0x...` + my const-tracking scan resolved
  every string ref: parse `lw vX,off(gp) ; =CONST` then `addiu aY,vX,-N`.
- diff-fn.py normalizes gp operands but shows raw gp[0x...] slot addrs —
  expect V>/L> gp[] pairs as layout noise in vendor-vs-ours diffs.

### Session state
opie-vendor: ...→ea9522160 (windowData)→**2b5845925** (helpPath exact).
cmp: v-only 0 / l-only 6 / sz-diff **106** / same **1991**.
Backlog next: help −800 (2 QFile::exists sites @0x81444/0x815a8 vendor;
enterWhatsThisMode(1,0)/leaveWhatsThisMode @0x818f8/0x81944; helpPath via
slot @0x8113c), then qwsEventFilter −8804, StorageInfo::update +3064,
findPixmap −2280, hasSd −1788, paint −1620, AppLnkPrivate −1596,
eventFilter −1444, setGroup +1120, ... + parked residuals (region −1320,
drawArea +12, getDiskSize −40, setFileTypeToApp −8).

## Round 13: help() SIZE-EXACT (@9c35b200c) + QValueList/name() ABI findings

### help (+800 → 886=886 insns EXACT, first try)
Vendor QPEDecoration::help(@0x80c90, 0xde4) = vanilla + TWO additions:
1. Second candidate built right after localHelpFile (before helpPath()):
   `QString localHelpFile2 = QString(w->name()) + ".html"` — the BARE
   widget name, no argv0 prefix, no '-'. Codegen: name() → QString(const
   char*) ctor sret temp → copy-ctor (operator+ idiom) → += fromLatin1
   (".html") → both temps freed.
2. Inside the helpPath loop, after the vanilla exists check:
   `if (QFile::exists(*it + "/" + localHelpFile2)) { hf = localHelpFile2; break; }`
   — second path construction (copy *it, += "/", copy, += [128]) + exists
   + own hit path (operator= hf←variant2, fall into execute).
Both hit paths → Global::execute("helpbrowser", hf) (execute takes
const QString& → "helpbrowser" built via QString(const char*) ctor).
Residual 104 hunks ALL layout: gp slot addrs + string immediates (our
pool: '-'@0x17bc44, '.html'@0x17bc1c, '/'@0x17c5fc, 'helpbrowser'@
0x17bc48 — same strings, tail-anchored at 0x180000 base like vendor).

### name() ABI: const char* return + DELAY-SLOT CAPTURE across ctor
QObject::name() = `const char *name() const` (qobject.h:78) — returns
the C-string in v0 ([this+8], or shared "" static if null). The caller
pattern: `jalr copy-ctor; move s1,v0` — the copy-ctor CLOBBERS v0 (=
new refcount) but the DELAY SLOT captures v0 BEFORE the call → s1 =
name()'s char*, fed to fromLatin1(s1,-1). Same master-key trick as
region/helpPath. (Both builds identical here.)

### QValueList internals (Qt 2.3.10, qvaluelist.h — template instantiated in libqpe)
- Node = {next@0, prev@4, data@8} = 12 bytes (new(12)).
- QValueListPrivate : QShared = {ref@0, node@4 (sentinel, self-linked,
  data=shared_null w/ ref++), nodes@8 (count)}.
- QValueList copy-ctor is SHALLOW (sh = l.sh; sh->ref()).
- **begin()/end() NON-const call detach()**: ref!=1 → deep copy via
  QValueListPrivate copy-ctor (new private+sentinel, walk-copy elements).
  That's the "mechanism" blocks after `QStringList x = f();` (begin's
  detach) and at EVERY loop-condition check (end's detach on the back
  edge — `for (ConstIterator it=l.begin(); it!=l.end(); ++it)` over a
  non-const l). Common case ref==1 → mechanism is a no-op branch.
- ++it = node = node->next ([node+0]).

### leaveWhatsThisMode default arg
`static void leaveWhatsThisMode(const QString& = QString::null,
const QPoint& pos = QCursor::pos())` — vanilla 1-arg source compiles
with a QCursor::pos() call (both builds) — NOT a vendor mod.

### gp shifts EVERY relink (constant per build, library-wide)
0x1CFC40 (pre-helpPath) → 0x1CFD90 (post-helpPath) → 0x1D00B0
(post-help). ALWAYS re-derive from the prologue after a rebuild:
gp = lui+addiu+funcaddr; help() = 0x150000−5028+0x81454. Wrong gp →
garbage slot annotations (chased phantom hideEvent relocs for ~20 min).

### Ingenic stub mechanism (decoded)
stub = {lw t9,[gp−32752]; move t7,ra; jalr t9; li t8,idx}: ALL stubs
read the SAME slot = DT_PLTGOT (= .got start; 0 in-file, filled at
load); t8 = dynsym index for the resolver; t7 = return addr. Vendor
.got: ZERO relocs (5728 REL32 all in .data/.data.rel.ro) — same in
ours. String-base anchors live in .got slots (vendor) holding 0x180000.

### Session state
opie-vendor: →2b5845925 (helpPath)→**9c35b200c** (help).
cmp: v-only 0 / l-only 6 / sz-diff **105** / same **1992**.
Backlog next: qwsEventFilter −8804, StorageInfo::update +3064,
Resource::findPixmap −2280, hasSd −1788, paint −1620, AppLnkPrivate
−1596, eventFilter −1444, setGroup +1120, ConfigCache::find −888,
getStatus −796, parse −792... + parked residuals (region −1320,
drawArea +12, getDiskSize −40, setFileTypeToApp −8).

## Round 14: five more size-exact + two semantic fixes + parks

### SIZE-EXACT closures (this batch)
- **QPEApplication::eventFilter 360=360** (@2c5fa35d1): vendor REMOVED
  the debug `printf("Send ButtonRelease\n")` (→puts in ours; gcc converts
  printf(const\+\n) to puts) from the rightpressed postEvent block.
  Vendor .rodata lacks the string entirely.
- **StorageInfo::hasMmc 13=13** (@9a183a12c): vendor replaced the vanilla
  two-check body with ONE tail call `return deviceTab("/dev/mmcblk0")`
  (mmcblk0 world; the string is tail-shared with hasSd's fallback).
- **QPEDecoration::getTitleHeight 109=109** (@164470ead): vendor adds
  `nm = np1000_titleButtons(w)` FIRST, then
  `if (th > 0 && nm && !nm->IsTitleVisible()) th = 0;` — IsTitleVisible =
  NMTitleButtonsInterface::IsTitleVisible() (lbu bHasTitle@40, 12B fn
  @0x13e26c). Calls via slot-0x80000-anchor+addiu (linker trick for far
  local calls — BOTH builds use it). WindowData default-inits visible:
  rect=(0,0,-1,-1), QPalette ctor, caption=shared-null; flags/reserved
  uninitialized (windowData fills them).
- **PowerStatusManager::PowerStatusManager 24=24 (C1+C2)** (@dff0c9b8e):
  vendor REMOVED the fopen("/proc/apm") probe; stores haveProcApm=FALSE
  explicitly (sb zero into .bss @0x1CFAEC — the byte BEFORE hasSd's glob).
- **getNp1000BattryPower SEMANTIC FIX** (@24309c31a, 68v73 — −5 parked):
  round-3/5 reconstruction was WRONG: the vendor discards the ioctl
  RETURN and branches on the POINTER ARG: `ioctl(fd,3,&charging)` →
  charging drives the strikes logic (charging==0 → strikes=0,power=0;
  charging!=1 → power=0; charging==1 → strikes++ then
  power=(strikes==5)?charging:0 via if/else). volts/charging zeroed
  BEFORE open (decls up front). Vendor codegen detail: `li v0,5` sits in
  the beqz DELAY SLOT of the strikes<5 test → the >=5 path ALSO compares
  vs 5 at the merged block (cross-jump merge of both if/else arms).
  Residual −5: reg-role swap (vendor charging=v1/strikes=a0; ours
  a0/v1) + unmerged >=5 block. Ternary source shape → 75 (gcc flag-
  simplifies ?charging:0 when charging==1 proven); if/else → 73. PARKED.

### hasSd DECODED but PARKED (−1788)
Vendor hasSd(@0xe93d4, 460 insns) = C-style /proc/partitions parser:
memset(buf[250],0)+memset(name[100],0); fopen("/proc/partitions","r");
fgets loop: count++; skip count-1<8; stop count>=15; sscanf(buf,
" %d %d %d %[^\n ]", &maj,&min,&blocks,name); strcmp(name,"mmcblk0") →
glob[0]=blocks + EXTRA fgets (next line feeds the following sscanf
without count++ — the p1 line); else strncmp(name,"mmcblk0",7) →
strcmp chain p1..p5 → glob[1..5]=blocks. fclose. CHECK PHASE (glob =
.bss struct @0x1CFAF0, 6 words, written ONLY by hasSd):
glob[1]>=2 → sd="/dev/mmcblk0p1"; glob[1]==1&&glob[5] → p5;
glob[2]!=0: [fclose-ret != 0] → (==1&&glob[5] ? p5 : FALSE) else sd=p2;
glob[3]!=0: [stale slti=1 → ALWAYS taken] → (==1&&glob[5] ? p5 : FALSE),
p3 ctor block PROBABLY DEAD; glob[4]==0 → sd="/dev/mmcblk0" (bare);
==1&&glob[5] → p5; >=2 → p4. Return = !sd.isNull() && !sd.isEmpty()
(d->unicode!=0 && d->len>0 — QString(const char*) = internalAsciiTo-
Unicode → unicode!=0 ✓ so assigned paths return TRUE, null sd FALSE).
PARK REASONS: (1) the e9720 gate branches on the STALE v0 = fopen/
fclose RETURN VALUE (no sane source produces that; likely vendor quirk/
uninit), (2) the glob[3] gate uses stale slti=1 → p3 block dead. Both
are unrecoverable-with-confidence source shapes. Parse loop + strings
+ glob semantics fully documented here for a later pass.

### PARKED (triaged, not started)
- **Config cluster** (setGroup +1120, parse −792, removeGroup +384,
  write +260, read +192, removeGroup(QString) +152, ctors −108):
  setGroup diff = vendor CALLS weak QMapPrivate<QString,QMap<QString,
  QString> >::insert (520B, exists in BOTH libs at vendor 0xaf7b4 /
  ours 0xab7e0) while ours INLINES it (+rebalance/clear/QString()×14).
  Same qmap.h (clean tree), same toolchain → inlining-context difference;
  whole cluster differs → config.cpp source-level vendor changes likely.
  Needs a full vendor config.cpp decode session.
- **QPEDecoration::paint −1620** (v 713 vs l 308): vendor REWRITE —
  late block V[143:713] (+570 insns): QPainter ctor ×2, QImage ctor
  (QString,char*) + QImage dtors ×2, QPixmap ctor, QString build
  (ctor+fromLatin1+operator+), qpeDir call, NMTBI method @0x13e248,
  windowData called TWICE, QRegion dtors ×4 — draws a background/logo
  image + NMTBI strip in paint(). Full decode session needed.
- **qwsEventFilter −8804** (v 2815 vs l 614), **StorageInfo::update
  +3064** (v 2187 vs l 2953; entangled with hasSd glob?),
  **QPEManager::eventFilter −1444**, **AppLnkPrivate −1596**,
  **findPixmap −2280** — not yet triaged.

### Tooling/insight notes
- diff-fn "idxNNN" branch targets = ABSOLUTE instruction indices (not
  the displayed context V-numbers) — decode against the raw objdump.
- DELAY-SLOT CAPTURE struck again (getNp1000BattryPower: li v0,5 in
  beqz's delay slot feeds the merged >=5 comparison).
- gcc converts printf("...\n") → puts (eventFilter).
- Slot-0x80000-anchor+addiu call form for far local calls (both builds).

### Session state
opie-vendor: →ea9522160→2b5845925 (helpPath)→9c35b200c (help)→
2c5fa35d1 (eventFilter)→9a183a12c (hasMmc)→164470ead (getTitleHeight)→
dff0c9b8e (PSM ctor)→24309c31a (getNp1000BattryPower semantic fix).
cmp: v-only 0 / l-only 6 / sz-diff see latest / same 1995+.

## Round 15: minimize() vendor rewrite reproduced (−2 parked) + acceptIt discovery

### QPEDecoration::minimize (@0x83864, 0x2e4; ours 180 vs vendor 182 — PARKED −2)
Vendor minimize (full decode):
```cpp
if ( widget->inherits("QDialog") ) {
    if ( widget->isA("QMessageBox") )
        qApp->postEvent( widget, new QKeyEvent( QEvent::KeyPress,
                          Qt::Key_Enter, '\n', 0, "\n" ) );   // synthetic Enter
    else ((HackDialog*)widget)->acceptIt();                   // → accept() vtable
} else {
    nm = np1000_titleButtons( widget );
    if ( nm ) help( widget );                                 // NMTBI → help
    else if ( needsOk() ) { QSignal s; s.connect(widget, SLOT(accept())); s.activate(); }
    else help( widget );                                      // (one shared help block)
}
```
- QMessageBox path: **synthetic QEvent::KeyPress(6) / Qt::Key_Enter(0x1005=4101)
  / ascii='\n' / state=0 / text="\n" / autorep=0 / count=1** posted to the
  widget → QMessageBox default button (OK) accepts. QKeyEvent ctor fully
  inlined: vtable via _ZTV symbol+8, [4]=type, [12]=txt copy, [16]=k,
  [18]=s, [20]=a+accpt/autor bits, [22]=c.
- else branch: **QDialog::accept() VIRTUAL call via [widget vtable+404]**
  (slot 101 = accept, verified via libqte QDialog vtable + relocs).
- Non-dialog: np1000_titleButtons FIRST (via 0x80000-anchor+addiu); nm≠0 →
  help (virtual, [this vtable+76] = slot 19); else inlined needsOk (wstate
  &0x10000 first, then FULL inherits chain re-checked — dead on this path
  since !QDialog known, but gcc re-emits the calls); needsOk true → QSignal
  path; false → same shared help block.
- QSignal path: QSignal(0,0) ctor, connect(widget, <member string>),
  activate, ~QSignal. Vendor's member string @0x1801D4 = CORRUPTED pool
  fragment "1accept()" (round-9 corruption class) — we use intended
  SLOT(accept()); string content differs (vendor bug), codegen shape same.

### HackDialog::acceptIt — the vanilla-already-had-it discovery
Vanilla 2005 opie (git show 589bf9e74) ALREADY had acceptIt with the
isA("QMessageBox")+postEvent+accept trick. The VENDOR restructured:
minimize carries the explicit isA gate + postEvent; acceptIt reduced to
trivial `accept()` wrapper (inlined → the vtable call). PROOF: the vendor
lib contains EXACTLY ONE `li v1,4101` (Key_Enter) — inside minimize's
postEvent block (grep 24031005 → single hit @0x839dc). If the vendor
minimize had called the vanilla acceptIt (inlined), a SECOND QKeyEvent
copy would appear (ours did: 236 insns). QDialog::accept() is PROTECTED
→ must route through the class (acceptIt wrapper).

### Codegen coin-flips parked
- minimize −2: gcc block-order — vendor emits chain LAST with chain-true
  backward `b →QSignal` (+nop); ours places chain right before QSignal
  (fallthrough). Robust across source forms (`if(nm) help else if…`
  and `!nm && needsOk()` → identical codegen). Wstate branch polarity
  also flips (beqz→chain vs bnez→QSignal) — equivalent.
- Key_Enter scoping quirk: bare `Key_Enter` compiles inside HackDialog
  (QDialog-derived class scope) but NOT inside QPEDecoration members —
  Qt-namespace-as-class lookup; use Qt::Key_Enter (identical codegen).

### Session state
opie-vendor: →24309c31a→**44940c9e3** (minimize).
cmp: v-only 0 / l-only 6 / sz-diff **100** / same **1997**.
Newly parked this round: minimize −2 (block order), getNp1000BattryPower
−5 (reg roles), hasSd −1788 (unrecoverable source quirks).
Backlog next: qwsEventFilter −8804, StorageInfo::update +3064,
findPixmap −2280, paint −1620 (vendor rewrite: +570-insn late block with
QPainter/QImage-file/logo draw + NMTBI), AppLnkPrivate −1596,
QPEManager::eventFilter −1444, Config cluster (setGroup +1120 inlining
+ parse −792 + removeGroup/write/read...), then bin/qpe round.

## Round 16: qwsEventFilter −8804 deep decode (~80% mapped) + GOT/stub mechanism SOLVED

### TOOLCHAIN MECHANISM SOLVED (applies to all libs, both vendor+ours)
- **Ingenic stubs**: vendor libqpe has ZERO .got relocations. Imported
  FUNCTION calls go through .MIPS.stubs: each stub =
  `lw t9,[gp-32752]; move t7,ra; jalr t9; li t8,<dynsym-idx>` where
  gp-32752 = .got[0] = resolver pointer slot (ZERO in file, filled at
  runtime by vendor's ld.so/runtime — qpe ran 11h under qemu proving it).
  Stubs appear in dynsym as UND FUNC entries whose VALUE = stub address.
- **Imported DATA** (qApp, QApplication::active_window, focus_widget,
  QString::null/shared_null, ...): zero .got slots, NO relocs, same
  runtime fill. GOT16 access pattern = `lw v0,slot; lw s1,0(v0)`
  (slot value = variable ADDRESS at runtime, then read the variable).
- Our toolchain produces BYTE-IDENTICAL stubs (same −32752(gp), same
  form) → our libs are structurally equivalent; nothing to do.
- The 5728 type-3 relocs in vendor .rel.dyn = R_MIPS_REL32 (vtable /
  .data.rel.ro/.data fixups) ONLY. qApp GLOB_DAT-type reloc @0x1C48E8
  (.data.rel.ro) is ORPHANED (no code reads it) — toolchain quirk, both libs.
- Vendor .got: 650 zero slots = imported data symbols (normal!).
- **qemu run**: vendor qpe RUNS under qemu-mipsel: banner "Program
  Builded Time: Jan 24 2009 22:39:18" + np1501 splash; dlopens
  ../plugins/nmdesktop/libnmdesktop.so; forks 4 binfmt children.
  GOTCHA: `timeout N` fails on it (forked qemu children + guest-handled
  SIGTERM survive; pipeline `| head` never sees EOF) — use `timeout -k`.

### qwsEventFilter vendor block map (@0x8f354, 2818 insns, gp 0x1D4730)
- Prologue: 0x80000-anchor gp form (lui 0x14+addiu 21468+addu t9 → gp).
- notBusy @8f794: VANILLA (QPE/System / notBusy(QString), notbusysent
  bit2 @d+20 — OPIE_WITHROHFEEDBACK shifts bitfield to 20, RoH@16).
- GuiServer/Mouse @8f440: vanilla clientMoused.
- **Key block @8f888** — vendor changes:
  1. type()==GuiServer && is_press → **sequence detector**: table
     @0x181300 (.rodata) = {Up,Up,Down,Down,Left,Left,Right,Right,
     Key_Menu(0x1055)}; counter = .bss @0x1CF7B8 (clamp >=9 → reset 0);
     keycode==table[idx] → counter++ (sw in delay slot) → re-enter F-range;
     mismatch → counter=0 → F-range; **counter==9 → QCop
     ("QPE/Application/test", "raise()")** @8fdd0 (QCStrings @0x180F54/
     0x15D7A8).
  2. Device-key gate: Key_Menu(0x1055) OR F1..F20 range
     ((kc-0x1030)&0xffff < 20) EXCLUDING F5(0x1034)/F9(0x1038)/
     F10(0x1039) → gate: s8 = *(&active_window GOT slot);
     !s8 → return TRUE; [s8+52] (winId) != ke.window([e+32]) → return
     TRUE; match → F-block (vanilla kbgrabbed path @8f990).
     (Vanilla F1-F29 has the SAME winId check @ours 8b444 — vendor
     narrowed range + exclusions + added Menu.)
  3. **kbgrabbed path**: vanilla QKeyEvent build + which-chain
     (keyboardGrabber → focus_widget → active_window → qApp, all via
     GOT slots) BUT **`qApp->notify(which,&qke)` instead of
     `QApplication::sendEvent`** (vtable entry 17 = notify; a0=qApp,
     a1=which, a2=&qke@sp+292; QKeyEvent vptr = _ZTV9QKeyEvent+8 =
     0x1c5de8 @sp+292). Return USED: notify==true → cleanup+return;
     ==false → F11 check: F11 press → 90960 (helpbrowser copy #2),
     else → deviceButton.
  4. **!kbgrabbed deviceButton path @8fed4**: QCop channel changed
     **"QPE/Launcher" → "QPE/Desktop"** (strings @0x180F8C/0x180F98);
     payload vanilla (keycode, is_press&1, (is_press>>1)&1). F11:
     press → 8ffec (helpbrowser copy #1, non-GuiServer only —
     GuiServer → deviceButton); release → deviceButton.
  5. **helpbrowser logic** (two identical copies: #1 @9000c-90938 via
     8ffec; #2 @90980-... via 90960 after notify-false F11; both
     non-GuiServer):
     topic = QString(qApp->argv()[0]) + "-" + active_window->name()
             + ".html"    ([qApp+40] = app_argv — QObject=36B,
             app_argc@36, app_argv@40; "-" @0x1802E8, ".html" @0x1802E0)
     QStringList hp = Global::helpPath();   (sret call @90310/90c84)
     for each item: path = item + "/" (0x180C0C) + topic;
       if QFile::exists(path) → Global::execute("helpbrowser" @0x1802EC,
       topic) → cleanup → return TRUE;
     list-end fallback @91318: rebuild QString(argv[0]) + ... (decode
     incomplete).
- **Focus block @8f4a0**:
  - get_focus==0 → **VANILLA popup-close loop**: w = activeWindow()
    (GOT slot deref); while (w && [w+60]&4 /*WType_Popup, wFlags@+60*/)
    w->close() — `lw t9,204(vptr); jalr; a1=0` = **virtual close(bool)
    = QWidget vtable entry 51** (close() no-arg is inline → close(FALSE);
    OUR build identical @8b4dc ✓); reload active_window each iteration.
  - get_focus==1 → @8f744 vanilla modal-raise (activeModalWidget,
    [topm+52]==window check, raise) → merge @8f550.
  - Merge: get_focus re-check → tail if 0; if 1 → **VENDOR IM block**
    (replaces vanilla inputMethodDict/hide/showInputMethod):
    type()==GuiServer → tail; gate = .bss global @0x1CF7B4 (inputMethodDict
    or vendor flag):
      gate!=0: w=QWidget::find(e.window()); m=inputMethodHint(w)
        (QPEApplication:: @0x8a140); if inputMethods(w) (@0x8a574) →
        @8fc74 re-find + Global::setInputMethods (@0x3e0b4);
        else if m==2 → Global::showInputMethodNew (@0x3e23c);
        else → QCopChannel::send("QPE/TaskBar" @0x15D334,
        "hideInputMethod(unsigned short)" @0x180F6C,
        QDataStream(QGArray,2) << int 0xffaa);
      gate==0 (@8fcc4): same serialization << **0xffab**.
- Key codes: 0x1055=Key_Menu, 0x103a=F11, F5=0x1034, F9=0x1038,
  F10=0x1039, Up/Down/Left/Right=0x1013/0x1015/0x1012/0x1014.
- QWidget facts: wFlags@+60, winId cmp field@+52, close(bool)=vtbl51.
- QApplication: QObject 36B {vptr,bits,objname,parentObj,childObjects,
  connections,senderObjects,eventFilters,sigSender}, app_argc@36,
  app_argv@40.
- QValueList<QString> node = 12B {next,prev,data}; QStringList iteration
  = detach (ref<2) + circular node walk.

### Still unmapped (~300 insns, PARKED for later pass)
- helpbrowser copy #2 loop details (90c84-91088) — likely identical to #1.
- 91318 fallback tail (rebuild argv[0] → ?), 91df4, setInputMethods args
  @8fc74, epilogue-merge regions 91eec-91f54.
- Sequence counter increment site beyond 8fdcc; what follows the
  QCop test/raise action (falls to F-range @8f8ac?).

### Session state
- NO source changes this round (decode-only). opie-vendor @44940c9e3,
  np1501 notes round.
- updateActive: vendor == ours insn-identical except GOT slot addrs
  (active_window) — confirms vendor source == vanilla there.
- Backlog next: finish qwsEventFilter tail decode → write source;
  or paint −1620 (triaged), AppLnkPrivate −1596, eventFilter −1444,
  findPixmap −2280, StorageInfo::update +3064, Config cluster.

### Round 16b: qwsEventFilter tail gaps closed (decode ~95%)
- **Sequence action detail**: match → `counter = idx+1` (sw in bne delay
  slot); if idx+1==9 (Key_Menu completed seq) → QCopEnvelope
  ("QPE/Application/test","raise()") NO payload (ctor→dtor direct),
  then counter=0 (sw zero in `b 8f8ac` delay slot) and the key FALLS
  INTO the device-key/F-range check. Mismatch → counter=0 → F-range.
- **setInputMethods path** (8fc74): if inputMethods(w) != 0 →
  re-find + `Global::setInputMethods((ushort)inputMethods(w))`
  (QPEApplication::inputMethods = ushort id from s_inputMethods QPtrDict;
  Global::setInputMethods(ushort) exists in our global.h ✓) → then
  `b 8f5fc` falls into the m==AlwaysOn check (showInputMethodNew or
  0xffaa QCop). So setInputMethods is an EXTRA action, not exclusive.
- **showInputMethodNew path** (8feb8): call → `b 8f3fc` TAIL
  (QApplication::qwsEventFilter) — skips everything after.
- **helpbrowser loop topology** (4 exists loops, 2 execute sites):
  - copy #1 (F11 press via !kbgrabbed @8ffec): loop1 exists(item+"/"+
    topic1) @90600 → hit: @160=topic1 → execute#1 @90714 ("helpbrowser",
    topic1) → cleanup → return TRUE @90938. List-end @906d4: @160 =
    stale null-sentinel → unicode null → **fallback @91318**.
  - fallback: topic2 = QString(argv[0]) + ".html" (NO "-name"!) →
    @440=topic2 → re-detach helpPath list @91478 → loop3 exists @91758
    → hit @917f8: operator=(@160, topic2) → **jump back to 906f4**
    (shared execute#1 site) → return TRUE.
  - copy #2 (F11 press via kbgrabbed+notify-false @90960): topic1 same
    build @90980; helpPath#2 @90c84; loop2 exists @90f74 → hit →
    execute#2 @91088 = execute("helpbrowser", @164=topic); its
    fallback → loop4 exists @91cc0 (item+"/"+topic2, @448=item buf);
    fallback list-end @91d8c → @164 null/unicode-null → 91068/910e0 →
    STILL reaches execute#2 region (91068: "helpbrowser" QString ctor →
    91088 execute with a1=sp+164) — i.e. copy #2 appears to execute
    UNCONDITIONALLY at fallback end (verify in build-diff).
  - 91318-fallback topic2 build: QString(argv[0]) @91318 (qApp slot
    0x1CD108 → [qApp+40]=app_argv → argv[0]) + fromLatin1(".html"
    @0x1802E0) + plE → operator=(@440).
  - makeSharedNull retries (91db4/91dd0/91df4/91e18...) = QString
    null-sentinel codegen when shared-null slot == 0 — noise, ignore.
- **Vendor .bss globals** (accessed via link-time pointer slot
  @0x1CC73C = 0x1D0000 anchor): gate int @0x1CF7B4, seq counter int
  @0x1CF7B8. Gate semantics: !=0 → full IM logic (find/hint/
  methods/setInputMethods/showNew/0xffaa); ==0 → plain QCop hide
  0xffab. Possibly inputMethodDict (vanilla gate) — unresolved;
  vanilla skips block when dict==0, vendor sends 0xffab instead.
- IM block position: runs on focus ACQUIRE (get_focus==1 after
  8f550 merge; modal-raise path merges via 8f78c b 8f550). Focus
  LOSS = vanilla popup-close loop only (close(bool)=vtbl51 verified
  in BOTH libs; WType_Popup=0x4 @w+60; winId cmp @w+52).
- Source plan (next session): write vendor qwsEventFilter into
  opie-vendor/library/qpeapplication.cpp as: (A) seq detector statics
  + GuiServer branch; (B) narrowed device-key range + Menu; (C)
  notify-instead-of-sendEvent + retcode use; (D) QPE/Desktop channel;
  (E) helpbrowser block duplicated ×2 (source copy-paste or macro —
  match gcc duplication); (F) IM block replacing vanilla
  inputMethodDict/hide/show block. Then build-diff loop.

## Round 17: qwsEventFilter vendor source WRITTEN + first build-diff (−8804 → −12 B)

### Source written (opie-vendor @ working tree, this round)
Full vendor qwsEventFilter reconstructed from round-16/16b decode + this
session's verifications; compiled clean, first build: **2815 insns vs
vendor 2818 (−12 B; was −8804)**. gp re-derived: **0x1D2720** (frame −456
vs vendor −496).

### New decode facts established this session
- **F33/F30/Escape blocks REMOVED by vendor** (constants 0x1050/0x104d/
  0x1000 absent from vendor qwsEventFilter; our vanilla build has them).
- Key block = seq detector (GuiServer+press only) + device-key gate;
  device gate: Key_Menu OR (F1..F20 minus F5/F9/F10); !active → TRUE;
  winId mismatch → TRUE; F-block always ends TRUE (both kbgrabbed and
  !kbgrabbed, all sub-paths).
- **Popup-close loop is NOT vanilla** — fixed-point guard. Vendor shape:
  close(s1); LOOP: s0=reload; if(!s0||!isPopup) exit; close(s0);
  if(s0==s1) exit; s1=s0 (bne delay slot); LOOP. Only source form that
  produces check→close→cmp order =
  `if(active&&isPopup){active->close(); prev=active; while((active=
  activeWindow())&&isPopup()){active->close(); if(active==prev)break;
  prev=active;}}`. Written + rebuilt this round.
- **IM block**: gate = `inputMethodDict` (TU static, .bss, adjacent to
  seq counter: counter @anchor−1848, dict @anchor−1844). Structure:
  `if(get_focus && type()!=GuiServer){ if(dict){ m=inputMethodHint(find(
  e->window())); if(inputMethods(find(e->window()))) Global::
  setInputMethods(inputMethods(find(e->window()))); if(m==AlwaysOn)
  showInputMethodNew(); else {QByteArray+QDataStream(IO_WriteOnly)<<0xffaa;
  QCopChannel::send("QPE/TaskBar","hideInputMethod(unsigned short)",data);}
  } else { same with 0xffab } }`. THREE QWidget::find calls (hint +
  condition + arg) — source calls find inline each time (no CSE possible
  across calls; vendor re-finds ✓ matches).
- `isNull()` = `unicode()==0` where `unicode() { return d ? d->unicode :
  &QChar::null; }` → the d==0 guard in helpbrowser checks = inline
  isNull() ternary. QStringData: ref@0, unicode@4.
- **execTopic init = default QString ctor** `d(shared_null ?
  shared_null : makeSharedNull()); d->ref();` — matches the imported
  shared_null slot + ref++ + makeSharedNull-noise pattern exactly.
- QObject::name() returns **const char*** (topic build = fromLatin1 call);
  QApplication::argv() inline → [qApp+40]=app_argv; operator+(QString,
  const char*) = tmp+=fromLatin1 ✓ topic1 = argv0+"-"+name+".html"
  (3 operator+ inlines: copy ctor + fromLatin1 + operator+= each).
- QValueList::begin()/end() NON-const **detach()** (count>1 → deep copy)
  → source must use QStringList::Iterator (not ConstIterator) to get the
  two detach blocks (90330/91478 vendor).
- QChar::latin1() = `rw ? 0 : cl` ✓ (srl 8 / beqz / store-0-or-cl pattern
  identical in our build).
- QKeyEvent build = 100% vanilla (inline ctor: vptr@292, type@296, txt
  copy-ctor@304, ascii char@312...; KeyPress=6/KeyRelease=7 via
  slti+6). which-chain vanilla; **notify = qApp->notify(which,&qke)**
  (vtable[17], a0=qApp/a1=which/a2=&qke) replacing static sendEvent;
  return used: true→cleanup+TRUE; false→F11&press→(non-GuiServer?
  helpbrowser#2:deviceButton) else deviceButton.
- deviceButton payload = vanilla bitfield reads (`int(is_press)` →
  andi 1; `int(is_auto_repeat)` → srl 1+andi 1); channel **"QPE/Desktop"**.
- helpbrowser block (×2 literal copies in source):
  `QString execTopic; QStringList paths=Global::helpPath(); QString name=
  QString(qApp->argv()[0])+"-"+active->name()+".html";
  for(Iterator it=paths.begin();it!=paths.end();++it)
  if(QFile::exists(*it+"/"+name)){execTopic=name;break;}
  if(execTopic.isNull()){name=QString(qApp->argv()[0])+".html";
  for(...){if(exists){execTopic=name;break;}}}
  if(!execTopic.isNull())Global::execute("helpbrowser",execTopic);
  return TRUE;`
  (L1-hit & L3-exit share execute site in vendor copy#1 via gcc block
  placement; copy#2 separate — same source, different placement.)
- Seq detector: clamp `if(pos>=9)pos=0`; match → pos++ (store in bne
  delay); pos==9 → QCopEnvelope("QPE/Application/test","raise()") ctor+
  dtor (no payload) → pos=0 (sw in b-gate delay) → falls into device gate
  (Menu completes seq AND triggers deviceButton). Mismatch → pos=0 → gate.
- Strings verified in vendor .rodata: 0x1802E0=".html" 0x1802E8="-"
  0x1802EC="helpbrowser" 0x180C0C="/" 0x180F54="QPE/Application/test"
  0x180F6C="hideInputMethod(unsigned short)" 0x180F8C="QPE/Desktop"
  0x180F98="deviceButton(int,int,int)" 0x15D334="QPE/TaskBar"
  0x15D7A8="raise()"; seq table @0x181300 = {Up,Up,Down,Down,Left,Left,
  Right,Right,Menu} (0x1013×2,0x1015×2,0x1012×2,0x1014×2,0x1055).
- IO_WriteOnly=0x0002 ✓ (QDataStream(QByteArray byval, mode));
  InputMethodHint {Normal=0,AlwaysOff=1,AlwaysOn=2}; ds<<0xffaa/0xffab
  = operator<<(int) (lsEi) — literal int, NOT short.
- Global::helpPath/execute/setInputMethods/showInputMethodNew/inputMethods
  all exist in our tree at right signatures; vendor calls inputMethodHint
  @0x8a140 / inputMethods @0x8a574 via abs-address slots (local statics).

### Tooling
- NEW: np1501/scripts/diff-fn-sem.py — semantic function diff (opdis.py
  streams; gp-slot operands folded into resolved stub-symbol names; branch
  targets → idxN; <sym+off> stripped) — cuts the layout noise that made
  diff-fn.py useless across libs.

### Remaining diffs after first build (pre-popup-fix) — to re-check post-rebuild
- Frame 456 vs 496 (−40 B stack) — likely resolves with popup-loop fix /
  helpbrowser slot layout.
- Block placement: seq-action inline-vs-far (vendor 8fdc4 after IM; ours
  8e6a0) — gcc block-order, may shift.
- helpbrowser region alignment scrambled in difflib (V[1604-2645] hunks) —
  re-diff after rebuild.

### Round 17 continued: source committed +4B; report corruption explained
- opie-vendor @**a73a556e3**: qwsEventFilter vendor source committed.
  Build: **2819 insns vs vendor 2818 (+4 B)**; frame 456 vs 496 (−40).
  Popup-loop fixed-point form CONFIRMED by rebuild (8dc2c-8dcd4 == vendor
  8f4a0-8f550 shape: close-first, reload/check/close/bne-prev delay-slot).
- Remaining diffs = block placement + slot offsets (440↔404 etc.) + reg
  assignment (v1↔a0) + 1 insn + frame — convergence-phase items. All
  landmark structures verified present (4×exists, 2×helpPath, 2×execute,
  seq detector/action, IM 0xffaa/0xffab, device gate, popup loop).
- **cmp report corruption FOUND**: opie-compare.py writes re/opie/cmp-*.txt
  itself AND prints summary to stdout — redirecting stdout to the same file
  (`> re/opie/...txt`) collides with the tool's own open() → corrupted
  interleaved report (old committed report had joined lines; "100 sz-diff"
  header unreliable). Correct usage: run WITHOUT redirect; tool writes the
  file. Clean current report: **sz-diff 101 / same 1996 / v-only 0 / l-only
  6**; qwsEventFilter +4 (below top-80 display window). The 100→101
  "regression" was the corrupted old report, not a real flip — verified
  qpeapplication.o has exactly the 8 known size-diffs.
- qpeapplication.o residual size-diffs (known, pre-existing): applyStyle
  +72, systemMessage −32, raiseAppropriateWindow +188, tryQuit +28,
  exappDir +8, ctor ×2 −16, qwsEventFilter +4.

## Round 18: StorageInfo::update (+3064) — FULLY DECODED, source written

### Vendor decode (libqpe @0xe9dc8, 2190 insns vs ours 2956)
Vendor = vanilla structure with a rewritten device model:
1. **setmntent("/proc/mounts", "r")** — NOT /etc/mtab (string @0x1821C0).
2. **Filter** (4 checks vs vanilla 8): `fs.left(7)=="/dev/hd" ||
   fs.left(8)=="/dev/mtd" || fs.left(10)=="/dev/ssfdc" ||
   fs.startsWith("/dev/mmc")`. Dropped: /dev/sd, /dev/mmcd, /dev/mmc/
   part1, tmpfs, /dev/mmcblk, /dev/root. startsWith("/dev/mmc")
   subsumes mmcd/mmcblk/mmc-part1. **left(10)=="/dev/ssfdc" is the
   vendor's own off-by-one — 10 chars can never equal an 11-char string
   → DEAD check** (reproduced as-is; appears twice: filter + chain).
3. **Chain** (7 branches vs vanilla 12): hda1→tr("Hard Disk"); hd(7)→
   tr("Hard Disk")+" "+disk; mtdblock1||humanname==mtdblock/1→tr("Internal
   Storage") [vanilla humanname-quirk KEPT]; mtdblock/(14)→tr("Internal
   Storage")+" "+disk; mtdblock(13)→same; **left(10)=="ssfdc"→tr("UsrDisk")
   [dead]**; **startsWith("/dev/mmc")→tr("SD Card")+removable=TRUE**.
   Dropped: isCF (NO fopen anywhere in vendor fn), mmcd→SD, mmc/part1→
   MMC, sd→SCSI, mtdblock6, root, tmpfs. Vanilla survivors keep relative
   order; ssfdc/mmc appended last.
4. Everything else VANILLA: mntfp==0 skip-loop (e9f3c→eaefc), n++/append/
   found-check(QGListIterator over mFileSystems, (*i)->disk() inlined =
   [fs+0] since FileSystem has NO vptr, fsdisk@0)/rebuild flag, rebuild||
   n!=count decision (eaf14: count=[this+60], eaf20: bne→rebuild),
   mFileSystems.clear()+3-parallel-iterator rebuild loop, disksChanged()
   emission after loop (eac38→eb6cc: StorageInfo::disksChanged @0x1531b4),
   else-branch FileSystem::update loop (@0xe8f90 = statfs-based).
5. **removable init**: `bool removable = FALSE` COMPILED INTO THE LAST
   CHECK'S BRANCH DELAY SLOT (ebe0c: beqz s0,ead24 / ebe10: move s1,zero
   delay) — covers no-match path; identical trick in our build (e9ca0/
   e9ca4). NOT a vendor bug. (Vendor strings cluster: 0x1821D0 "/dev/hd",
   0x1821D8 "/dev/mtd", 0x1821E4 "/dev/ssfdc", 0x1821F0 "/dev/mmc",
   0x1821FC "/dev/hda1", 0x182208 "Hard Disk", 0x182214 "/dev/mtdblock/1",
   0x182224 "Internal Storage", 0x182238 "/dev/mtdblock", 0x182248
   "UsrDisk", 0x182250 "SD Card", 0x182258 "/dev/mtdblock/", 0x182E48 " ".)
6. tr() = local fn @0x153400 (ours: 0x151100); FileSystem ctor local
   (vendor 0xe9024, new(32); ours 0xe68d4); FileSystem::update vendor
   0xe8f90 (statfs).

### Source written (storage.cpp, this round)
update(): /proc/mounts + 4-check filter + 7-branch chain exactly as above.
isCF() left defined (now unused — unused statics not emitted; vendor fn
has no fopen). Build+diff in progress.

## Round 19: Resource::findPixmap (−2280) — DECODED, source written

### Vendor decode (libqpe @0x79ae0, 0x16b4 = 1453 insns vs ours 883)
Vendor findPixmap = vanilla + two additions:
1. **".bmp" check inserted between .png and .xpm** (dir1 = qpeDir/pics):
   fromLatin1 order 79c98 ".png", 79e50 ".bmp", 7a0e8 ".xpm"; QFile
   checks 79db0/79f6c/7a204.
2. **exappDir fallback block** after the dir1 no-extension check:
   `picsPath = QPEApplication::exappDir() + "pics/";` then .png/.bmp/.xpm
   checks ONLY (no extension loop, no no-extension check). exappDir =
   local fn @0x8f22c (= qpeDir@0x8d068 + "/extendapps/program/" @0x180EF8
   — matches our exappDir()). opie_imageExtensions = 0x78e40; qpeDir =
   0x8d068 (getenv).
- Dir1 no-ext return path @7b044: return picsPath+pix ([544]+[604=pix]) ✓
  vanilla. Dir2 xpm hit @7b0ac: return f ([548]). Dir2 miss → fallthrough
  → return QString().
- Call-site guards: 7a24c bnez s1 (xpm exists → shared return-f block);
  7a7f8 bnez s1 (dir1 no-ext exists → 7b044; else → 7a800 exappDir/dir2).
- 8 QFile ctor/exists/dtor pairs total (ours 4).

### Source written (resource.cpp, this round)
findPixmap: .bmp inserted + exappDir fallback block (png/bmp/xpm only).
Build+diff in progress.

## Round 20: QPEDecoration::paint (−1620) — PARKED (complex multi-session rewrite)

### Vendor decode so far (libqpe @0x81a74, 716 insns vs ours 313)
Member fn: a0=this(s3), a1=painter(s6), a2=widget(s4). Vendor paint():
1. QPalette() default ctor @81ab8 ([440]=sp+140 pal).
2. np1000_titleButtons(widget) @0x7c6a0 (call via 0x80000-14688 @81b88)
   → nm; if nm!=0: s1 = NMTBI method @0x13e248(nm) (81b9c) else s1=0.
3. [424] = height: global@[0x1D0000-1900]->vtable[5]() (81b4c-81b78).
4. path = qpeDir()@0x8d068 + "pics/np1000/system/title/title_bar_bg.png"
   (@0x180400); QImage img(path, 0) @81c64 (format=NULL).
5. QPixmap pm() @81d0c; pm.convertFromImage(img.smoothScale(320,[424]), 0)
   @81d28/81d48; QImage dtor.
6. QPainter painter2(&pm) @81d78 (s2=sp+160) — draw INTO pixmap.
7. switch(s1): 81dac-81e48 chain (slti s1,2..15) — this->vtable[18]
   (painter2, widget, code) with codes 101/102/16/11 (NMTBI strip buttons
   pre-rendered into pixmap).
8. painter2.end() @81e98; painter.drawPixmap(0, -[424], pm, -1,-1,0,0,0,0)
   @81eb0 (blit pre-rendered pixmap as title-bar bg).
9. "noah" string @0x18042C used later (820d4 fromLatin1).
10. =0x7e0a0 local fn called TWICE (81b0c + later).
NOT yet mapped: exact vanilla-tail interleave, vtable[18] identity,
=0x7e0a0, the s1 switch case bodies (823b4-8253c), "noah" usage, the
windowData-twice structure. Full decode session needed — PARKED.

## Round 21: QPEManager/title-bar rework cluster — SURVEY (not started)

### QPEManager class layout CHANGED by vendor (ctor/dtor member maps)
Current members: decoration@36, active(QGuardedPtr)@40, helpState@44,
pressTime(QTime)@48, wtTimer(QTimer*), inWhatsThis(bit), whatsThis
(QGuardedPtr).

Vendor ctor @0x7d618 (0x160) inits: QObject(parent,0); decoration@36;
active QGuardedPtr@40; helpState@44=0; +48/+52/+56 = 0 (3 ints —
pressTime QTime?); QGuardedPtr@64; QGuardedPtr@68; QString-ish@72
(makeSharedNull); **QTimer(QObject*,char*) NAMED ctor** (vanilla:
unnamed `new QTimer(this)`).

Vendor dtor @0x15152c (0x110) destroys: **QString@72** (deleteSelf+
deref), QGuardedPtr@68 (deref vtable[1]), active QGuardedPtr@40, then
QObject::~QObject. NO QTimer delete → vendor wtTimer likely inline
member or differently managed.

=> vendor QPEManager grew (QString member @72, restructured timer/
QGuardedPtrs). Class-layout change → affects ctor/dtor (compiler-gen)
+ ALL member-using fns (eventFilter −1444, drawTitle −48,
pointInQpeRegion −332, whatsThisTimeout +392, updateActive). This is
the title-bar/NMTBI rework cluster (same feature as paint −1620:
title_bar_bg.png pre-render + NMTBI strip). Member PURPOSES not yet
identified (need usage analysis across eventFilter/drawTitle/paint).
RISKY: sizeof(QPEManager) change affects allocation sites. PARKED
pending full-cluster decode session.

### eventFilter survey (−1444, vendor 745 vs ours 384 insns)
WHATSTHIS_MODE IS defined (qpedecoration_qws.cpp:49) in BOTH builds —
not the delta. Vendor calls: tr@0x1513fc ×6, local helpers 0x7c9f4 ×7
(QRegion::contains-based), 0x7c848 ×5 + 0x7cfac ×1 (QPainter+topData+
QRegion draw helpers), findRev/mid (substring extract), fromLatin1+
operator++latin1, QCopEnvelope ctor@0x87fe0/dtor@0x89560 + QCString×2 +
QGArray dtor×2 (QCop send), QSignal ctor/connect/activate/dtor (the
needsOk/accept hack), inherits ×3, QTime::currentTime, QRect::contains,
QTimer stop×3/start, isMaximized. Vendor does NOT call QWhatsThis::
inWhatsThisMode/leaveWhatsThisMode (replaced by local helpers?). Full
decode session needed; entangled with QPEManager class rework.

### State after round 21
libqpe sz-diff 99 / same 1998. Closures this session: qwsEventFilter
−8804→+4 (functional), StorageInfo::update +3064→0 EXACT, findPixmap
−2280→0 EXACT. paint decode-partial. Remaining big items all complex
clusters: title-bar rework (paint/eventFilter/QPEManager ctor/dtor/
drawTitle/pointInQpeRegion/whatsThisTimeout), AppLnkPrivate −1596
cluster, Config cluster, hasSd/region parked.

## Round 22: pointInQpeRegion CLOSED size-exact; whatsThisTimeout decoded; QPEManager class layout pinned

### pointInQpeRegion (−332 → 0 SIZE-EXACT, 178/178 insns, 1 gp-anchor hunk)
@0x7c9f4 (vendor) — the "=0x7c9f4 ×7" helper in eventFilter. Vendor adds
Minimize + NMTBI hardware-strip region checks before the generic loop:
  Help(16=LastRegion+1) → Minimize(12) → ExtraOK(116) → ExtraA..ExtraO
  (101..115 asc, i!=ExtraOK) → LastRegion..Title(15..2 desc) → None(0).
Region enum (qwsdecoration_qws.h.rej + qpedecoration_qws.h QPERegion):
  None=0,All=1,Title=2,...,Close=11,Minimize=12,Maximize=13,Normalize=14,
  Menu=15,LastRegion=15,UserDefined=100; Help=16; ExtraA=101..ExtraO=115;
  ExtraOK=116. Source written, build-diff: 178/178, size-exact.

### QGuardedPtr layout RESOLVED (qguardedptr.h)
QGuardedPtrPrivate : QObject(36B) + QShared(count@36) + **obj@40** = 44B
(new(44) in ctor ✓). `object()` is INLINE (qguardedptr.h:153) → returns
[priev+40]. QGuardedPtr<T>{ QGuardedPtrPrivate* priv }. operator T*() =
(T*)priv->object() = **[[this+40]+40]** for active@40. This is the
drawTitle(active) deref in whatsThisTimeout.

### QPEManager class layout PINNED (ctor @0x7d618 / dtor @0x15152c)
decoration@36, active(QGuardedPtr)@40, helpState@44, pressTime(QTime=12B)
@48-59, wtTimer@60, inWhatsThis(bit)@64, whatsThis(QGuardedPtr)@68,
**NEW QString whatsThisText@72** (vendor addition). QTime=12B confirmed
(whatsThis@68 ⇒ 48+12+4+4). Vendor ctor: QObject(parent,0); two
new(44)+QGuardedPtrPrivate(0) for active@40/whatsThis@68; helpState@44=0;
pressTime +48/52/56=0 (QTime default); **[this+64] &= ~2** (clears bit 1
= inWhatsThis FALSE ⇒ vendor has an EXTRA bitfield at +64 bit 0 — not yet
identified); QString@72 makeSharedNull; QTimer(this,0) (name=0 = vanilla
default); connect. Vendor dtor: destroys QString@72 + QGuardedPtr@68 +
active@40, then QObject::~QObject.

### whatsThisTimeout (+392 → decoded, source written)
@0x7d1f4 (vendor, 0x94=37 insns) — ENTIRE inWhatsThis/wtTimer/pressTime
toggle state machine REPLACED by unconditional:
  QWhatsThis::enterWhatsThisMode(1, 0);          // (bool,int)=(1,0)
  QWhatsThis::leaveWhatsThisMode( whatsThisText ); // pos default = QCursor::pos()
  drawTitle( active );                            // [[this+40]+40]
Binary order: enter(7d214) → QCursor::pos(7d230, leave's default arg) →
leave(7d248, a0=this+72, a1=pos) → drawTitle(7d25c). Added QString
whatsThisText@72 member to QPEManager (qpedecoration_qws.h) so the dtor
destroys it + ctor default-constructs it (moves ctor/dtor toward vendor).
Build+diff in progress. OPEN: ctor &= ~2 extra bitfield; eventFilter
(−1444) + drawTitle (−48) + ctor/dtor exact match still pending.

## Round 23: QPEManager::eventFilter (−1444) DECODE MAP + ctor member-layout finding

### Vendor eventFilter dispatch (@0x82cc0, 745 insns vs ours 384)
switch(e->type()@[e+4]) < 8 via jump table @0x180648 (gp-rel): types
0/1/4/6/7→82dbc(default), 2=Press(82dfc), 3=Release(82ecc), 5=Move
(82d38). QEvent::Type: MouseButtonPress=2, Release=3, MouseMove=5.

### Vendor Press case (82dfc) — DELAY-SLOT CAPTURE key
- QTime::currentTime() called (82dfc) but result DISCARDED (overwritten
  at 82e18 without store) → **pressTime removed / dead call**.
- pointInQpeRegion(this,w,p) → v0 → **[this+56] = inRegion** (82e3c).
- QRect::contains (w->geometry().contains(p), a0=s2+76) → v0; s4 =
  **pointInQpeRegion result captured in the contains-jalr DELAY SLOT**
  (82e58 move s4,v0 executes pre-call) → s4 = region (NOT the bool).
- beqz v0(!contains)→83388 (whats-this path). contains-true:
  - s4==16(Help)→834e4; s4∈[101,115](ExtraA..ExtraO): **[this+52]=3**
    (82e88), **[this+48]=s4** (82e90), drawButton@0x7c848(this,w,s4,3),
    return 1.
- Vendor Release (82ecc): QTimer::stop ×N...; Move (82d38): helpState&2
  (Clicked) gate, +48/+52 redraw-state machine (compare current region
  vs +48, set +52, draw on change).

### ctor/dtor/whatsThisTimeout are SIZE-EXACT but OFFSET-SHIFTED −8
- Vendor ctor zeroes +44(helpState)/+48/+52/+56; ours +44/+48(pressTime).
  Vendor has **12 bytes (48-59) of zero-init state** where we have
  pressTime(QTime,4B). → wtTimer: vendor@60 vs ours@52 (+8 shift).
- Consequence: our whatsThisTimeout/dtor are size-exact (37/37, 68/68)
  but read QString@64 vs vendor@72, active@40 (same) — the −8 offset is
  operand-noise in the diffs, NOT true convergence.
- **pressTime is WRITE-ONLY in vanilla** (only `pressTime=currentTime()`
  at qpedecoration_qws.cpp:208, never read) → vendor dropped it; the
  currentTime() call is dead code retained.
- FIX (pending): replace `QTime pressTime` with the eventFilter's
  zero-init state members so +48/+52/+56 exist and wtTimer/whatsThis/
  whatsThisText shift +8 to vendor offsets. Member TYPE/identity needs
  the full eventFilter decode (QSignal@82fcc, findRev/mid@83064,
  inherits×3@83800, QCop blocks not yet mapped).

### NOT yet mapped (eventFilter remainder)
whats-this block (83388), Help(834e4), QSignal ctor/connect/activate/
dtor (82fcc-8301c), findRev(83064)/mid(83090) substring, inherits×3
(83800/83820/83840), QCopEnvelope send, drawTitle@0x7cfac call, the
834e4/83388/82dbc tails. Full decode session required.

### State after round 23
libqpe sz-diff 96 / same 2001. This session closed: qwsEventFilter
(−8804→+4 functional), StorageInfo::update (+3064→0), findPixmap
(−2280→0), pointInQpeRegion (−332→0), whatsThisTimeout (+392→0),
QPEManager dtor (−80→0), ctor (−64→−8). Remaining cluster: eventFilter
−1444 (map done, source pending), ctor −8 (member-layout blocked),
drawTitle −48, paint −1620, AppLnkPrivate −1596, Config cluster.

## Round 25: eventFilter (−1452) FULL BLOCK MAP (source pending)

Vendor eventFilter @0x82cc0 (745 insns) = vanilla Press/Release/Move +
np1501 NMTBI hardware-strip feature. Complete block map:

**Dispatch**: switch(e->type()@[e+4])<8 jump table @0x180648: 2=Press
(82dfc), 3=Release(82ecc), 5=Move(82d38), else default(82dbc).

**Press (82dfc)**: QTime::currentTime() DEAD (v0 discarded — pressTime
removed); p=globalPos; pointInQpeRegion→**[this+56]=inRegion**;
w->geometry().contains(p) (a0=s2+76); s4=pointInQpeRegion result
(DelaySlotCapture at the contains-jalr). !contains→83388. contains:
s4==16(Help)→834e4; s4∈[101,115](ExtraA..ExtraO): **[this+52]=3,
[this+48]=s4**, drawButton@0x7c848(this,w,s4,3), return 1.

**Move (82d38)**: helpState&2(Clicked) gate →83328; else +48/+52
redraw-state machine (compare current region vs +48, set +52, draw
0x7c848 on change).

**Release (82ecc)**: wtTimer->stop; helpState!=0→8328c; else +48&&+52
→ drawTitle@0x7cfac(this) + 0x80000-fn(w) + vtable[4](result,+48);
then pointInQpeRegion region checks (12=Minimize→83038, 116=ExtraOK
→...). NMTBI button-release dispatch.

**whats-this-like block (83388, Press !contains target)**: QString
("SEP"@0x183104)→s6; switch(s4=inRegion): 11(Close)→8360c,
12(Minimize)→8350c, 13(Maximize)→8359c(isMaximized gate) — the
vanilla whats-this text switch (tr×6 live in 8350c/8359c/8360c).

**inherits gate (83800)**: if(!w->inherits("QDialog"@0x1800C0) ||
w->inherits("QMessageBox"@0x1800C8) || w->inherits("QWizard"@0x1800D4))
→8362c. (dialog-like-but-not-msgbox/wizard guard.)

**QSignal needsOk hack (82fcc-8301c)**: QSignal s; s.connect(obj,
"..."@+468); s.activate(); ~QSignal — the accept()/needsOk pattern
(cf. QPEDecoration::minimize F33). **findRev/mid (83064-83090)**:
QString::findRev(QChar,int=-1,bool=1) + mid(uint,int=-1) substring
extract (desktop-file/comment parse?). **QCop send (831c0-83200)**:
QCString(0x1801CC) + QCopEnvelope ctor@0x87fe0/dtor@0x89560.

**NOT yet decoded**: Help block (834e4), default (82dbc), case bodies
(8350c/8359c/8360c tr texts), tails (8362c/8328c/83328/83038), the
0x80000-anchor local fns, exact source structure. FULL DECODE + SOURCE
= next session (big — NMTBI feature is substantial).

### Session tally (rounds 17-25)
libqpe sz-diff 100→94, same 1997→2003. CLOSED: qwsEventFilter
(−8804→+4 functional), StorageInfo::update (+3064→0), findPixmap
(−2280→0), pointInQpeRegion (−332→0), whatsThisTimeout (+392→0),
QPEManager dtor (−80→0), QPEManager ctor C1/C2 (−64→0). Remaining
QPEManager: eventFilter −1452 (mapped), drawTitle −48 (null-check +
epilogue, complex). Then paint −1620, AppLnkPrivate −1596, Config.

### Round 25 addendum — eventFilter map COMPLETE
- **default (82dbc)** = `return QObject::eventFilter(o,e)` (imported
  f(this,o,e) via GOT slot =0x0; jr ra) — matches vanilla tail
  (`default: break;` → `return QObject::eventFilter(o,e)`).
- **Help block (834e4)** (Press inRegion==16): helpState@[44]=3
  (Clicked|MouseOver — v0=3 via the 82e6c beq DELAY SLOT li v0,3),
  drawButton@0x7c848(this,w,16,3), return 1. **NO wtTimer->start** —
  vendor dropped the vanilla WHATSTHIS_MODE `wtTimer->start(400,TRUE)`.
- Vanilla eventFilter confirmed: switch{Press/Release/Move/default},
  tail `return QObject::eventFilter(o,e)`. drawButton/drawTitle use
  `((TLWidget*)w)->topExtra()->decor_allocated_region` + internalGfx
  + setClipRegion(region(All)) [+ drawTitle adds paint + paintButton×4].
- eventFilter = vanilla structure + np1501 NMTBI feature (region
  tracking +48/+52/+56, Extra-region press/move/release dispatch,
  inherits QDialog/QMessageBox/QWizard gate, QSignal needsOk hack,
  findRev/mid substring, QCop send). SOURCE = next session (fill tails
  8362c/8328c/83328/83038 + case bodies 8350c/8359c/8360c tr texts +
  0x80000-anchor fns, then write).

### Round 25 addendum 2 — eventFilter tails resolved (logic map COMPLETE)
- **8328c** (Release helpState!=0) = VANILLA Release: wtTimer->stop,
  drawButton@0x7c848(this,w,16=Help,0), helpState@[44]=0, then
  pointInQpeRegion (Help→decoration->help). [vendor gate: helpState!=0
  vs vanilla helpState&Clicked]
- **83328** (Move helpState&2) = VANILLA Move: pointInQpeRegion,
  ==16(Help)→8358c else helpState@[44]=0, drawButton on change.
- **83038** (Release region==12/Minimize) = NMTBI: QString ctor +
  findRev(QChar='/'@47, int=-1, bool=1) + mid → last path-component
  extract (desktop-file/app-name parse for the QCop send).
- **8362c** (inherits-gate target) = tr@0x1513fc + operator= (s6) —
  whats-this text assignment.
- Net: vendor eventFilter = VANILLA helpState Press/Release/Move/
  whats-this (intact at 8328c/83328/83388) + np1501 NMTBI feature
  layered on the helpState==0 / region-tracking paths (+48/+52/+56,
  Extra-region press/move/release dispatch, findRev/mid path extract,
  QCop send, inherits QDialog/QMessageBox/QWizard gate).
- SOURCE PLAN (next session): keep vanilla switch structure; layer the
  NMTBI region-tracking into Press (contains-true non-Help), Move and
  Release (helpState==0 paths); fill case bodies 8350c/8359c/8360c tr
  texts + 0x80000-anchor fns + tails 8371c/8358c as needed.

## Round 26: eventFilter FULLY DECODED + SOURCE WRITTEN (vendor-bool-bug found)

### GOT/stub scheme RESOLVED (runtime-verified via qemu -d in_asm)
- Every .MIPS.stubs entry is IDENTICAL: `lw t9,-32752(gp); move t7,ra;
  jalr t9; li t8,N` — all 786 stubs jump via [PLTGOT[0]] with t8 =
  dynsym INDEX of the import.
- .got slots hold the STUB address = the UNDEF symbol's st_value
  (e.g. contains idx 1159 → stub 0x15c670). ZERO relocs in .got (both
  libs). DT_PLTGOT=0x1cc740. At runtime PLTGOT[0] = a trampoline
  (ld.so-side) that shuffles regs (a0=t8 index!, a1=t7 ra, a2=gp,
  a3=ra), recomputes its own gp from t9, and tail-jumps the index-based
  resolver. So slot annotations (symbol names / =0x…) are RELIABLE.
- objdump "=0x…" vs symbol-name annotations both fine; qApp->argv()[0]
  = `*[*[slot]+40]` (slot=&qApp cross-DSO broken→0; app_argv@40 —
  probe-verified: app_argc=36 app_argv=40 quit_now=44 quit_code=48).

### THE VENDOR BUG (s4 = contains-bool, not region!)
- Press @82e38: pointInQpeRegion → stored to np1501_evState2@56 in the
  CALL DELAY SLOT. @82e54: QRect::contains(&crect@w+76, &p, false) →
  v0 → `move s4,v0` DELAY SLOT. ALL later region logic (switch 11/12/13
  @833fc, ==16 @82e6c, [101,115] @82e74, !=11 @834b4, s4-97 @83444)
  uses s4 = the CONTAINS BOOL. Our own build shows the same shape
  (@0x8379c: s3=contains compared vs 16) — gcc keeps the out-of-line
  call's result in a callee-saved reg; case bodies survive (not folded).
- => At runtime: Press!contains → whatsThisText=""; default arm
  GetButtonTip(-97); wtTimer->start(1200,1); clear states; region
  checks dead; Press contains → straight to QObject::eventFilter.
  state0/1 never set → Move/Release NMTBI state machine dead; live
  NMTBI: Release Minimize (argv0-basename → QCop "QPE/Application/<prog>"
  "hide()") + Release ExtraOK (QSignal accept hack) + DblClick/KeyPress/
  KeyRelease → wtTimer->stop.

### eventFilter structure (vendor, all blocks decoded)
- Dispatch: jump table @0x180648: 0,1→default; 2→Press@82dfc; 3→
  Release@82ecc; 4,6,7→stop+default@82eb0; 5→Move@82d38.
- Press: dead currentTime; state2=pointInQpeRegion (ds store); inRegion=
  contains (bool bug); !inRegion → whatsThisText=""; switch(inRegion){
  Minimize:tr("Click to minimize this window."@0x18014C); Maximize:
  isMaximized?tr("...movable."@0x18016C):tr("...all available screen
  area."@0x180190); Close: np1000_titleButtons(w)||!needsOk(w) ?
  (w->qt_vendor_reserved ? tr("Click to back to the prev window."
  @0x18010C) : tr("Click to close this window."@0x180130)) :
  tr("...discarding changes."@0x1800DC); default: nm&&
  whatsThisText=nm->GetButtonTip((Button)(inRegion-97))}; if(inRegion!=
  Close) wtTimer->start(1200,TRUE); helpState=state0=state1=0; FALL
  THROUGH. ==Help→helpState=3+drawButton+ret1 (NO wtTimer->start —
  vendor dropped vanilla 400ms start). [101,115]→state1=3,state0=
  inRegion,drawButton,ret1.
- Release: wtTimer->stop UNCONDITIONAL @82ecc (+dup inside vanilla
  block); helpState&Clicked→vanilla block @8328c; state0&&(state1&2)→
  drawTitle(w); state1=0; nm->ButtonClicked(state0-97); state0=0;
  ret1; pointInQpeRegion==Minimize→argv0-basename QCop hide; ==
  ExtraOK(116)→QSignal s;s.connect(w,SLOT(accept()));s.activate();ret1.
- Move: vanilla helpState block AND THEN separate `if(state0)` NMTBI
  block (NOT else!): oldState=state1; inRegion==state0→state1=3 else
  0; changed→drawButton(w,state0,state1).
- whats-this strings: 0x183144="" (whatsThisText init), tr helper =
  QPEManager::tr@0x1513fc (ours byte-identical, 23/23 insns).
- needsOk inlined: widget_state@56 & 0x10000 (WState_Reserved1) ||
  inherits QDialog/QMessageBox/QWizard @0x1800C0/C8/D4 (CLEAN strings
  here — unlike region()'s corrupted copies).

### qt_vendor_reserved IDENTIFIED (qwidget.h fix)
- w[48] BYTE: vendor libqte ctor `sb zero,48(s2)` @C1+0xb0 (delay slot);
  libqpe eventFilter Close case `lbu v0,48(s2)`. OURS was `int` →
  `sw zero,48` @C1+0x1a4 — CHANGED to public bool (layout unchanged;
  ctor sb now matches; PLACEMENT diff C1+0xb0 vs 0x1a4 still open —
  libqte ctor is 312 insns both, only the 48-store position differs).
- QWidget layout probe: crect@76 ✓ (both builds), app_argv@40.

### Source written (opie-vendor qpedecoration_qws.cpp + qwidget.h)
- Full eventFilter replacement per above; fwd-decl np1000_titleButtons;
  Qt side: qwidget.h qt_vendor_reserved → public bool. BUILD+VERIFY PENDING.

## Round 26b: CORRECTION — the "bool bug" was a ds-CAPTURE misread; s4 = pointInQpeRegion (A)

### The delay-slot capture semantics (KEY)
`jalr t9; <ds>` — the ds executes BEFORE the callee. So in the vendor
Press @82e38-82e58:
```
82e38: jalr pointInQpeRegion   ; after: v0 = A (region)
82e3c: sw v0,56(s1) [ds of A]  ; stores PRE-A v0 = currentTime result
                               ;   (the 82e18 `lw v0,176(sp)` dead load!)
                               ;   → state2 = QTime.ds (artifact, never read)
82e54: jalr contains           ; after: v0 = B
82e58: move s4,v0 [ds of B]    ; stores PRE-B v0 = A  → s4 = A (REGION!)
82e60: beqz v0                 ; branch on v0 = B (contains)
```
=> **s4 = A = pointInQpeRegion result**. The switch(833fc)/Help(82e6c)/
Extra(82e74)/state0(82e90)/GetButtonTip(83444)/timer(834b4) ALL use A —
the REAL region. NO bool bug — the vendor logic is CORRECT. (Round-26's
"s4=contains-bool" was a ds-semantics misread.) contains (B) is used
ONLY for the !contains branch.

### Consequence for the source
Press must be:
```
QTime t = QTime::currentTime();          // (dead-load artifact source — TBD)
QPoint p = globalPos;
int inRegion = pointInQpeRegion( w, p );  // A
np1501_evState2 = inRegion;               // state2 store (ds artifact)
if ( !w->geometry().contains( p ) ) {     // B — branch
    whatsThisText = QString("");
    switch ( inRegion ) { Minimize/Maximize/Close/default(NMTBI GetButtonTip(A-97)) }
    if ( inRegion != Close ) wtTimer->start(1200,TRUE);
    helpState=0; state0=0; state1=0;
}
if ( inRegion == Help ) { helpState=3; drawButton(w,Help,3); return true; }
if ( inRegion>=ExtraA && inRegion<=ExtraO ) { state1=3; state0=inRegion;
    drawButton(w,inRegion,3); return true; }
```
Release/Move NMTBI unaffected (direct state0/state1 loads, no ds-capture
ambiguity): Release `state0 && (state1&Clicked)` → drawTitle +
nm->ButtonClicked(state0-97) + clear; Move separate `if(state0)` block
(state1 = (inRegion==state0)?3:0, drawButton on change). Both verified
against vendor — correct as written.

### The dead load `lw v0,176(sp)` @82e18 (UNRESOLVED)
Vendor loads the currentTime sret buffer into v0 right before A; that
value is what A's ds-store deposits into state2. Our build (named
`QTime t =` or bare) does NOT emit this load. Source form TBD — it may
be `QTime t = QTime::currentTime();` in a context gcc keeps the load,
or an unrelated construct. One-instruction noise for now.

### Switch-folding experiments (gcc 4.1.2, verified)
- `int x = contains(p); if(!x) switch(x)` (SAME var branch+switch) →
  gcc FOLDS the switch (x==0 known) — WRONG vs vendor.
- TWO contains calls (`int x=contains; if(!contains) switch(x)`) →
  gcc keeps the switch (branch value ≠ switch value in IR) — but 2 calls.
- Vendor = ONE contains call + switch kept ⇒ vendor's switch variable
  (A) ≠ branch value (B) — consistent with switch-on-pointInQpeRegion
  (the corrected source above). Building to verify.

## Round 26c: eventFilter SOURCE WRITTEN — semantic convergence (−1452 → −12)

### Source (opie-vendor qpedecoration_qws.cpp + qt-2.3.10 qwidget.h)
- Full eventFilter rewrite: Press (inRegion = pointInQpeRegion = A; the
  switch/Help/Extra/state0/GetButtonTip all on A; contains only for the
  !contains branch), DblClick/KeyPress/KeyRelease (wtTimer->stop+default),
  Release (unconditional stop; vanilla helpState block; NMTBI
  state0&&(state1&Clicked)→drawTitle+ButtonClicked(state0-97); Minimize→
  argv0-basename QCop hide(); ExtraOK→QSignal accept), Move (vanilla +
  separate NMTBI if(state0) block).
- qwidget.h: qt_vendor_reserved int → **public bool** (vendor ctor does
  `sb zero,48`; eventFilter Close case does `lbu v0,48` — NOW REPRODUCED,
  1 lbu in our eventFilter). Layout unchanged (crect@76 etc. verified).
- "" assignment: `whatsThisText = QString( "" );` (vendor uses C1EPKc +
  operator=(QString), NOT operator=(const char*) — vendor libqpe DOES
  reference aSEPKc elsewhere (slot 0x1ccd1c) so its headers have it; the
  "" statement is an explicit QString ctor).

### Result (build-diff, gp 0x1D2720)
- eventFilter: 0x5f8 → **0xb98 (742 insns)** vs vendor 0xba4 (745) —
  **−3 insns**, semantically converged. ONE pointInQpeRegion + ONE
  contains call (matches vendor). state2 = A, s4 = A, switch/Help/Extra/
  state0 all on A (correct — no bool bug).
- cmp: sz-diff 94 (eventFilter −1452→−12), same 2003, NO regressions.

### RESIDUAL (parked — convergence phase)
- **Dead load** vendor `lw v0,176(sp)` @82e18 (currentTime sret buffer →
  v0) — feeds the vendor's state2 ds-store artifact (state2 = QTime.ds).
  Our build emits NO such load (named `QTime t =` or bare both omit it).
  Source form for the load UNRESOLVED.
- Consequently vendor state2 store sits in A's DELAY SLOT (captures
  QTime.ds); ours is a standalone store after A (captures A). Both
  harmless (state2 never read).
- p.x store: vendor pre-call; ours in A's delay slot.
- **Block ORDER differs** (gcc laid out case-body blocks at different
  positions) — big sequential-diff hunks but content present. Byte-exact
  needs identical block order (downstream of the above scheduling).
- libqte QWidget ctor: vendor `sb zero,48` @C1+0xb0; our ctor store
  placement still to verify after the bool change (rebuild libqte).

## Round 26d: pressTime RESOLVED — the "+56 state int" is the write-only QTime

### The insight
The +56 store (82e3c `sw v0,56(s1)`, delay slot of the pointInQpeRegion
call A) captures the PRE-A v0. The pre-A v0 = the `lw v0,176(sp)` dead
load = the currentTime sret-buffer value. So +56 = **pressTime (QTime)**,
written by `pressTime = QTime::currentTime()` — NOT a 3rd state int, and
the currentTime call is NOT dead. gcc scheduled the pressTime store into
A's delay slot (the value, QTime, was already in v0 from the reload).

### Source fixes (opie-vendor @ae308f8b6)
- qpedecoration_qws.h: `int np1501_evState2;` → `QTime pressTime;`
  (layout identical — QTime = 4B). ctor: dropped np1501_evState2(0)
  (pressTime default-constructs → ds=0 → still `sw zero,56`, ctor stays
  0x160 size-exact).
- eventFilter Press: `QTime t = QTime::currentTime();` →
  `pressTime = QTime::currentTime();`; removed `np1501_evState2 = inRegion;`
  (inRegion is register-only → s4).
- Result: the `lw v0,184(sp)` sret reload NOW APPEARS (matches vendor
  `lw v0,176(sp)`), and the pressTime store lands in A's delay slot
  (matches vendor `sw v0,56` @82e3c). eventFilter −12 → **−8 bytes**
  (743 vs 745 insns). Press case preamble BYTE-matches the vendor now.

### Remaining eventFilter residual (−8, convergence)
Multiset diff (branch targets/offsets normalized): only
- frame size vendor 216 vs ours 224 (+8) → all sp offsets shift;
- ONE extra `sw zero,44(s1)` (helpState=0: ours 5 sites vs vendor 4 —
  gcc ds-duplication in the Close-case path);
- regalloc `move a0,s0` (V) vs `move a0,s3` (L) ×2;
- anchor/string/GOT offsets (library-layout, expected);
- block ORDER differs (case-body blocks placed differently).
No semantic diffs left. Press case + Release/Move NMTBI logic all match.

### libqte QWidget ctor (qt-2.3.10 @6aea536)
qt_vendor_reserved int→public bool: our ctor NOW emits `sb zero,48`
(matches vendor op). Ctor 312/312 insns, size-exact 0x4e0. RESIDUAL:
store POSITION — vendor idx 44 (in the ds of the f(this+100) call),
ours idx 105 (in the member-init group 60/48/52/56). Scheduling only.

## Round 26e: TRUE byte-level convergence measurement (libqpe)

The cmp script's "same 2003" is SIZE-only. A byte-level measurement of all
common T/W/R/V symbols (2012) against the vendor lib:

- **byte-identical: 294**
- same-size: 1908 → of these, **SEMANTIC-identical 1791** (structure matches
  after normalizing layout-dependent operands: gp anchor lui/addiu, GOT slot
  offsets, sp offsets, branch targets, addiu string/rodata immediates),
  **still-different 117** (same size, instruction-level diffs).
- **size-diff: 94** (the cmp's sz-diff bucket).

So ~89.5% (1791/2002) are semantically converged. Remaining work for
byte-exact: the 117 same-size-different + 94 size-diff, THEN global layout
convergence (function addresses + .got layout) so the normalized operands
(gp anchors, GOT slots, string offsets, branch targets) also align. .got
size currently differs by ONE slot (vendor 0x2f34=3021 vs ours 0x2f30=3020)
— a convergence item.

Byte-identity is CUMULATIVE: a function's gp anchor + GOT/string/branch
operands depend on its address + the .got layout, which depend on all
preceding functions' sizes. So fixing every size-diff is prerequisite; the
294 byte-identical are those in already-aligned regions.

Normalization gotcha: objdump prints `lui gp,0xNN` (0x-prefixed) and
`addiu gp,gp,-NNNN` — both must be stripped for the gp-anchor (they differ
per function address). Stripping them moved 56 functions from
still-different→identical (closePixmap et al. were false positives).

eventFilter itself: −8 bytes, semantically converged; residual = frame size
(216 vs 224 — Move-case `p` gets its own sp+96 slot instead of sharing
sp+88), ONE extra helpState=0 (Close-case dtor-tail duplication), block
order — all gcc artifacts, parked.

still-different (117) smallest: registerMimeErrorHandler, AppLnk::set*IconSize,
LightStyle::unPolish, mime_error_, Network::networkOnline, QPEApplication::
stylusOperation/inputMethod*, NMTitleButtonsInterface ctor, PowerStatusManager,
NMQDialog::exec, AppLnk::pixmap/bigPixmap, MimeType::*, lookupProp*, ...
(full list /tmp/opencode/semdiff.txt)

## Round 26f: normalization refinement + PSM/getStatus decode + 28-residual triage

### Convergence measurement refinements (libqpe)
Normalization must strip (layout-dependent operands):
- `lui gp,0xNN` + `addiu gp,gp,N` anchors (0x-prefixed immediates!)
- GOT-slot offsets `N(gp)`, sp offsets, branch targets
- addiu string/rodata immediates
- LARGE register-relative offsets (|N|>=1024: global-base accesses)
Result: same-size 1908 → **SEMANTIC-identical 1880, still-different 28**
(+94 size-diff). Of the 28, TWO are pure data-layout noise
(registerMimeErrorHandler/mime_error_: `sw a0,-388(v0)` vs `sw a0,-8740(v0)`
— both v0 = global base 0x1D0000; vendor mimeErrorHandler @0x1CFE8C vs ours
@0x1CDDDC; converges when data layout converges). → 26 real code diffs.

### fileoff threshold BUG (affects measurement scripts!)
Second LOAD starts at vaddr **0x1C5000** (fileoff 0x185000), NOT 0x183000.
vaddr 0x183000..0x1C4FF3 (.rodata tail, .eh_frame) have fileoff==vaddr.
Only .ctors/.dtors/.jcr/.data.rel.ro/.data/.got/.bss are fileoff=vaddr-0x40000.
(Code syms all < 0x160000, so the 294/1880 measurements were unaffected.)
Sections: .text 0x3c230..0x159fb0; .MIPS.stubs 0x159fb0..0x15d0e0; .rodata
0x15d140..0x184fd4; .data 0x1ca9b0..0x1cc740; .got 0x1cc740..0x1cf674;
.bss 0x1cf680..0x1d04d0.

### NMTitleButtonsInterface ctor (132B, scheduling noise — parked)
Vendor vs ours: same 6 insns (sb@8=1 del_item, lw vtable2, sw@36=0
dwCustomButtons, addiu, sw@4=vtable2+8, sb@40=1 bHasTitle) in DIFFERENT
order + GOT slot positions. QCache facts learned:
- QCache<T> : public QGCache (qt-2.3.10 src/tools/qcache.h); QGCache : QCollection
- QCollection: vptr@0, del_item@4 (bool); setAutoDelete sets del_item
- QGCache ctor = 5-arg `_ZN7QGCacheC2EijNS_7KeyTypeEbb` (maxCost,size,KeyType,
  caseSensitive,copyKeys) — BOTH libs call (16,17,StringKey=0,TRUE,FALSE)
  with stack args [16(sp)]=1,[20(sp)]=0 ✓ (source `: imagCache(16)`)
- NMTitleButtonsInterface layout: vptr@0, QCache member@4..35 (vptr@4,
  del_item@8, keytype@12, lru@16, dict@20, mCost@24, tCost@28, copyk@32),
  dwCustomButtons@36, bHasTitle@40, isTaskBarVisible@44 (NOT ctor-init)
- _ZTV6QCacheI6QImageE + _ZTV23NMTitleButtonsInterface vtables confirmed.

### PowerStatusManager: sizeof=8 (REAL residual)
readStatus `(void)new PowerStatusManager` → `li a0,8` vendor vs `li a0,1`
ours (operator new confirmed via stub idx 1499=_Znwj). Vendor PSM class has
an **8-byte member, never read/written anywhere in libqpe** (ctor doesn't
init it; getStatus never saves `this`; no vendor-only fns touch it).
PowerStatus = VANILLA 24-byte layout CONFIRMED (vendor PSM ctor stores
{@0:0 ac=Offline, @4:32 bs=NotPresent, @8:32 bbs, @12:-1, @16:-1},
sb haveProcApm=FALSE; our ctor byte-matches). getProcApmStatus 0x288 both,
semantic match (dead code in vendor: nothing sets haveProcApm).
ACTION: power.h needs an 8-byte placeholder member (type/name
unrecoverable) to fix sizeof → readStatus diff.

### Vendor getStatus RE (−796; @0xe8a74, 0x3b4) — DECODED OUTLINE
Callees (GOT slots resolved): memset, getNp1000BattryPower×5, qsort×2,
fopen/fclose/fscanf/strstr. Strings: "/proc/jz/udc"@0x1821A8, "r"@0x1830A4,
"%s"@0x18161C, "INSERT"@0x1821B8. cmp fn @0xE86C0 (4 insns before
getProcApmStatus): `return *(int*)a0 - *(int*)a1` (ascending).
Globals: counter int@0x1CB8C0 (.data, INIT=-1), history int[16]@0x1CF9B8
(.bss). Algorithm:
1. memset(local16@sp+80, 0, 64); power@sp+24; volts[5]@sp+28..44
2. 5× volts[i]=getNp1000BattryPower(power) (power clobbered each call)
3. qsort(volts,5,4,cmp_asc); sum3=v[1]+v[2]+v[3] (middle 3)
4. f=fopen("/proc/jz/udc","r"); if(f){fscanf(f,"%s",sp+48);fclose(f);
   ps->ac = strstr(sp+48,"INSERT")?Online:Offline}
5. f&&power==1 (jz-pw open failed) OR (f==0 && stale ac==Online && power==1):
   counter=-1; ps={bs=64(!),pct=100,secs=-1,accurate=FALSE}; return.
   (f==0 && ac!=Online → skips power check, straight to 6.)
6. avg3=sum3/3 (0x55555556 magic); if counter==-1: fill history[0..15]=avg3,
   then history[11..15]={3500,4000,3500,4000,3500}, history[-1]=avg3,
   counter=1 (!); else if counter>=16: counter=0,history[0]=avg3,counter=1;
   else history[counter]=avg3, counter++.
7. copy history[1..15]→sp+84..144 (sp+80=0 sentinel); qsort(sp+80,16,4,cmp);
   avg10 = (sum sp[96..132] (idx 4..13, trimmed))/10 (0x66666667 >>34 magic
   with s2-sign correction — NOT the current-reading avg!)
8. avg10 → (bs,pct): >=4001→(1,90); [3900,4001)→(1,80); [3750,3900)→(2,50);
   [3600,3750)→(4,20); [3520,3600)→(8,10); <3520→(32,3)?? (e8cdc li a1,3 —
   odd; e8e1c (32,0) appears unreachable — VERIFY)
9. ps->bs@4, pct@12, secs@16=-1, accurate@20=FALSE (sb).
OPEN: bs=64 enum value (vanilla max=NotPresent 0x20 — vendor enum extended?);
history[-1] write semantics; [11..15] prefill purpose; e8cdc/e8e1c polarity.
NOTE: getNp1000BattryPower +20 residual & getStatus −796 both await this RE.

## Round 26g: power cluster IMPLEMENTED — getStatus −796→−20, getNp1000 +20→0

### readStatus (144=144 now byte-structure): sizeof(PowerStatusManager)=8
power.h: added `int np1501_reserved[2];` (8-byte unused vendor member;
type/name unrecoverable — no friends, never touched in libqpe) →
`li a0,8` for operator new matches. PowerStatus = vanilla 24B CONFIRMED
(vendor PSM ctor byte-matches ours). getProcApmStatus 0x288 semantic match
(dead code in vendor).

### power.h: Np1000Ac = 0x40 enum added
BatteryMeter (qpe binary, vendor class) maps bs==64 → setBatteryIcon(5)
(battery5.png exists in pics/np1000.bak/systemsettings/). bs chain:
1→icon4, 2→icon3, 4→icon2, 8→icon1, 32→icon0, 64→icon5.

### getStatus (−796 → −20; 232 vs 237 insns, semantically converged)
Source written per round-26f decode. Codegen-matching discoveries:
- **ac store must be in-branch** (`ps->ac = Online; checkPower = TRUE;`
  per strstr branch): a `special = (power==1)` right after the store let
  gcc 4.1.2 SINK the ac=1 store into the special branch (wrong for
  INSERT+power!=1). Vendor shape: branch on strstr → store const → 
  converge → `if (checkPower && power == 1)`.
- **map chain needs EXPLICIT ranges**: `avg10 >= 3900 && avg10 < 4001`
  → gcc emits addiu+sltiu range checks (matches vendor); plain
  `>= 3900` → slti+beqz (2 insns, vendor has 3). gcc does NOT fold the
  redundant upper bound in the else-chain. Last branch `else if
  (avg10 < 3520) {3} else {0}` → slti+beqz both ✓; the final else is
  dead-but-emitted in both.
- **idx wrap check needs unsigned**: `(unsigned)np1501_battIdx >= 16` →
  sltiu (vendor); signed `>= 16` → slti.
- Residual −20 (parked): sum3 sunk to 3 regs (s4/s2/s3) across calls vs
  vendor's single s2 (RA noise; moving the computation later made it
  +28 worse); vendor tail-duplicates the avg3 block for the f==NULL+
  ac!=Online path (+15 insns there) — gcc heuristic, not source-reachable
  so far. Frame: ours saves s0-s6 (7) vs vendor s0-s5 (6) — follows from
  the sum3 sinking.

### getNp1000BattryPower (+20 → 0, SIZE-EXACT 0x11c, semantic match)
**The strikes>=5 branch compares strikes against 0, not 5!** Vendor
codegen: path B (strikes>=5) jumps INTO the strikes==5 check block with
v0=0 (the slti result) → `bne strikes,0` → always power=0. So power=1 is
reported ONLY on the transition INTO the 5th strike; while strikes stays
at 5, power=0 forever (until charging==0 reset). Reproduced with
`else { if (strikes == 0) power = charging; else power = 0; }` — our gcc
folds the dead condition (VRP: strikes>=5) to direct power=0, but size
comes out exact (71/71) and behavior identical. The vendor's merged
bne (tail-merge of the two identical `if(X) power=charging; else
power=0` shapes) vs our folded form = scheduler noise. Also: vendor
else-branch comparison against 0 was NOT folded by vendor gcc — source
structure difference, unresolved (both 4.1.2 per .comment).
Residuals in this fn: branch polarity (beq vs bne on charging==1),
vendor's dead `li v0,5` — noise.

### .bss layout note
Vendor: strikes @ base-1560 = directly AFTER hist[16] (base-1624..1564).
Ours: strikes @ base-9224 = BEFORE hist (base-9220...). Declaration/link
order controls .bss placement — layout-convergence item.

### cmp regenerated: sz-diff 93 (was 94), same 2004 (was 2003), v-only 0,
l-only 6. getNp1000BattryPower dropped off sz-diff; getStatus still on
(−20).

## Round 26h: gp mystery RESOLVED + vendor build-root discovery

### gp is NOT a blocker (earlier +0x8020 scare was my error)
- The V5 rebuild MOVED .got +0x30 (0x1CA970 → 0x1CA9A0; .data.rel.ro/.data
  shifted too). I kept computing against the stale .got address.
- Size-aware gp histogram (scan only within each function's size — earlier
  "35 minority-gp functions" were false positives from short functions like
  np1501_cmpInt whose 4-insn body has NO gp prologue):
  vendor libqpe: 1718/1718 funcs gp = 0x1D4730 = .got(0x1CC740)+0x7FF0.
  ours:           1931/1931 funcs gp = 0x1D2990 = .got(0x1CA9A0)+0x7FF0.
  SAME FORMULA (.got+0x7FF0), single gp per lib. Stubs read .got slot 0
  (`lw t9,-32752(gp)` → gp-0x7FF0 = slot 0) in BOTH libs — identical
  scheme. Slot 0 static value 0 (runtime-filled by ld.so; no reloc —
  same in both).
- .got first 8 slots IDENTICAL both libs: [0]=0(tramp), [1]=0x80000000,
  [2]=0x40000, [3]=0x1D0000(global base), [4]=.data base (layout-dep),
  [5]=0x1C0000, [6]=0x160000, [7]=0x180000(rodata base).
- Byte-exact prologues require got_o+funcaddr_o == got_v+funcaddr_v —
  follows automatically once .text sizes AND data layout converge.

### Vendor build root discovered (RPATH in .dynamic)
Vendor libqpe RPATH = `/home/np1500/source/qt-2.3.10/lib:/home/np1500/source/opie-1.2.0/lib`
(69 chars). OURS = /home/zhiyb/noah-re/... (70 chars, different content).
→ vendor built from **opie-1.2.0** tree at /home/np1500/source/.
→ LAYOUT ITEM: .dynstr RPATH string length/content shifts .dynstr and
  everything after it. For byte-exact: build via symlinks
  /home/np1500/source/{opie-1.2.0,qt-2.3.10} → our trees, and bake those
  paths into mkspec/Makefile LFLAGS (rpath + rpath-link strings).
Our DT_PLTGOT/.got/.data structure otherwise matches vendor scheme.

### −8 batch triage
- minimize (−8): same 3 inherits() checks, vendor places them in a separate
  block (V160) reached via beqz; ours inlines them (L130-152). Block-layout
  noise + polarity. PARKED.
- removeLru (−8): structural divergence mid-function (loop shape); needs
  full RE. Not started.

### Config::setGroup (+1120) investigation started
Source is tiny (find/insert/end on QMap<QString,ConfigGroup>) — the size is
all inlined QMap template code. Vendor call profile: operator new ×6,
operator delete ×3, **operator<(QString,QString) ×5** + internal helpers
(0xaf3dc/0xb0218/0x75480 etc — vendor stripped, unnamable). Ours needs the
same profile extraction (gp 0x1D2990 now). The +1120 suggests our inlined
QMap<QString,...> instantiation differs structurally (extra branches /
different helper inlining). NEXT: extract our call profile, compare hunk by
hunk.

### getStatus current state
−20 (232 vs 237 insns), semantically converged. Residual: sum3 sunk to
3 regs vs vendor's 1 (RA noise); vendor tail-duplicates avg3 block for
f==NULL+ac!=Online path. Moving sum3 computation later made it +28 worse
(tried, reverted).

## Round 26i: hasSd DECODED+IMPLEMENTED (−1788 → −28)

### Vendor StorageInfo::hasSd (@0xe93d4, 0x73c) full decode
Replaces deviceTab("/dev/mmcd"):
1. `QString x;` (shared_null ref dance at entry; makeSharedNull lazy path).
2. memset line[250]@sp+184, name[100]@sp+84; major/minor/blocks@sp+72/76/80=0.
3. fopen("/proc/jz/udc"…no — "/proc/partitions","r") [base 0x160000 string pool!].
4. Parse loop: `count++; if ((unsigned)(count-1) < 8) continue; if (count >= 15) break;`
   — lines 1-8 SKIPPED, 9-14 parsed, 15 ends. sscanf(line,
   " %d %d %d %[^\n ]", &major,&minor,&blocks,name) must return 4.
   strcmp(name,"mmcblk0")→sd[0]; strncmp(name,"mmcblk0",7) gate; then
   strcmp p1..p5 → sd[1..5] (#blocks). sd = static int[6] in .bss
   (vendor @base-1552, adjacent to power.o's strikes @base-1560).
   After mmcblk0 match gcc pulls the next fgets forward (equivalent to continue).
5. Cascade: first pN(N=1..4) with #blocks>=2 → x=QString("/dev/mmcblk0pN");
   pN==1 → if(sd[5]) x=QString("/dev/mmcblk0p5") else return 0;
   all p1..p4==0 → x=QString("/dev/mmcblk0") (raw device!).
   **p5 is never selected via >=2 — only via the pN==1 deferral.**
6. Return: `x.unicode() && x.length() > 0` — NOT !x.isEmpty()! The
   unicode-gate explains the vendor's d==0 → len-read-from-[12] garbage
   path (unicode() = d ? d->unicode : &QChar::null short-circuit).
   QString(const char*) stores UNICODE (internalAsciiToUnicode) →
   unicode!=0 → returns (len>0)=1. hasSd is TRUE for every case except
   "1-block partition and no p5".
7. Per-branch QString temporaries at sp+32..64 (9 slots), x@sp+68,
   frame 480. Qt2: QStringData{ref@0,unicode@4,ascii@8,len@12,...};
   isNull()=unicode()==0; length()=d->len; Q2HELPER is a no-op.

### Codegen-matching details
- `count` checks: vendor = addiu+sltiu (unsigned (count-1)<8) + slti
  (signed count>=15) — MIXED signedness! Source: `if ((unsigned)(count-1)
  < 8) continue; if (count >= 15) break;` with int count. Plain
  `count-1<8` FOLDS to slti 9 (wrong); `unsigned count` makes the
  second check sltiu (wrong). The explicit cast reproduces both.
- Residual −28 (parked): cascade block layout (vendor inlines the
  p2/p3/p4 check chain into fall-through; ours groups blocks), vendor
  keeps `blocks` in s4 across the strcmp chain (we reload [sp+80] ×2),
  one delay-slot slti. Scheduler noise.
- .got slot 0 = trampoline (stubs `lw t9,-32752(gp)` → slot 0 in BOTH
  libs); slot -25212(gp) vendor = &QString::shared_null (libqte global,
  `Q_EXPORT QStringData *QString::shared_null = 0;` lazily created).

### Status
cmp: sz-diff 93, same 2004 (hasSd still sz-diff −28). NEXT candidates:
AppLnkPrivate ctor −1596 (our pimpl may be missing vendor members!),
Config setGroup +1120 (call-profile: ours new×17/QString()×14 vs vendor
new×6/QString()×5 — investigate), AppLnk cluster, paint −1620, region −1320.

## Round 26j: AppLnkPrivate ctor FIXED (−1596 → 0, size+semantic exact)

### The fix
Vendor AppLnkPrivate::AppLnkPrivate() (@0xc45d8, 0x11fc) pre-creates
THREE pixmap cache slots, not two: keys 0, 1, AND 2 stored at node+32
(key 0 via `sw zero,32` @c539c, key 1 @c5298, key 2 @c5488). Added
`mPixmaps.insert(2, pix);` to the ctor (slot 2 = originalPixmap()
cache — matches the existing applnk.h comment). Result: 0x11fc =
size-exact, 3-hunk semantic match (gp anchor + 2 .got slot offsets only).

### Key structure facts decoded
- QMapNode<int,QPixmap> = 36 bytes: QMapNodeBase{left@0,right@4,parent@8,
  color@12} + data@16 (QPixmap=16 bytes! QPixmap : QPaintDevice, Qt →
  vptr+ref+data) + key@32. new(36)=node, new(12)=array_data-ish.
- QGArray has virtual dtor/detach → vtable for QArray<int> exists;
  AppLnkPrivate mCat@4 stores vptr (vtable QArray<int>+8).
- AppLnkPrivate layout: mCatList@0 (12-byte array_data{ref,data,len}),
  mCat@4 (QGArray{vptr,d@8}), mPixmaps@12 (QMapPrivate-ish 36-byte obj).

### gp RE-DERIVATION (builds shift everything!)
After hasSd growth + ctor growth: gp = **0x1D3260** now (was 0x1D2990
pre-hasSd, 0x1D2720 pre-power). .got follows (.got = gp−0x7FF0).
ALWAYS re-derive gp from a function prologue after every relink:
gp = lui_imm + addiu_imm + funcaddr.

### AppLnk cluster residuals (parked for dedicated RE)
- C2(QString) +616: OURS bigger — vendor-only blocks V[272:336] (64
  insns!), V[367:399] (32), V[225:242] (17); we have extra inserts
  L[612:618], L[682:688] etc. Real source-level differences.
- C1(QString) −364, op= +332, execute −176, D0/D2 −172, setPreloaded
  −160 (both ~2.2KB huge inlined fns), AppLnkSetD1 −168, pixmap −36,
  C1/C2(copy) −32.
- PATTERN: vendor INLINES QString/QValueList destruction sequences
  (ref--/deleteSelf inline) where WE call QString::~QString (weak local
  W@0x75480V/0x753c0L — both libs have it) or
  QValueListPrivate<QString>::derefAndDelete. Same gcc+headers → the
  inlining divergence likely cascades from the C2/ctor source diffs.
- execute() const: vendor inlines QStringList temp destruction loop
  (+44 insns); source is the same one-liner
  (execute(QStringList::split(' ', property("Arguments")))).

### Status
cmp: sz-diff 93, same 2004 (AppLnkPrivate ctor left the sz-diff list?
— recheck; getNp1000 already out). NEXT: AppLnk C2(QString) RE
(64-insn vendor block @V272), or Config cluster (setGroup +1120 call
profile: ours new×17/QString()×14 vs vendor new×6/QString()×5).

## Round 26k: AppLnk(QString) ctor — mOrgType vendor read DECODED+ADDED

### The vendor customization (call-profile + string forensics)
Vendor AppLnk::AppLnk(const QString&) C2 (@0xbe9b0, 0x1824) reads "Type"
TWICE: mType@44 = readEntry("Type",null) AND **mOrgType@48 =
readEntry("Type",null)** — added to our source after the mType line.
Evidence: two `sw rX,32(node)` key stores (node+32 = key; QMapNode<int,
QPixmap>=36B: base16+QPixmap16+key@32); second read's operator= target
= [272(sp)] = s8+48 = mOrgType (setOrgType: addiu a0,a0,48 confirms).
Readoverload resolution decoded: 1-arg readEntry calls bind the CONST
overload (only it has `= QString::null` default — config.h:69 vs :78);
2-arg calls bind non-const. Both libs: const×1 ("Exec") ✓.
QString::operator=(const QString&) is sret-convention: (sret, this, key,
deflt) — a0=return-buffer!

### Results
C2 +616→+764 (nm: ours 0x1b20 vs vendor 0x1824), C1 −364→−404. Call
profiles NOW MATCH: readEntry 7+const1, QString(char*) 15, operator= 12,
makeSharedNull 22, new 32, QString-copy 7. Remaining diff = gcc
INLINING VARIANCE: our gcc inlines QValueListPrivate<QString>::
derefAndDelete (out-of-line W copy 0x180 both libs, semantic 96/96
match) at the readListEntry cleanup sites + the unused `QStringList sl`
dead-local destruction (skip path), vendor gcc calls it. C2/C1 asymmetry
(vendor C1=C2+952: C1 inlines list cleanup w/ 15 operator delete; ours
C1<C2) = same variance, opposite direction. Alignment-noise heavy
function — auto-diff unreliable; call-profile matching is the tool.

### Vendor C2 structure fully mapped (for the record)
sl dead-local: constructed early (new(12) rep + new(16) sentinel node),
destroyed ONLY on the file.isNull() skip path (vendor: derefAndDelete
call @bed3c; ours: inlined node-destroy loop). isNull()=unicode()==0 —
ascii-only strings count as null! The check: data==0→body (dead path),
unicode!=0→body, else skip. Member init order: this@76 (mMimeTypeIcons)
etc. via shared_null ref-dance; this@84=d stored under data!=0.

### NEXT: Config::setGroup (+1120) — largest single + item. Call
profile: ours new×17/QString()×14 vs vendor new×6/QString()×5 —
investigate whether vendor setGroup differs structurally.

## Round 26l: Config::setGroup FULLY DECODED + Config cluster source diffs found

### Qt2 QMap internals (ground truth for this whole cluster)
- QShared = {uint count}@0 (qshared.h). QMapNodeBase = {left,right,parent,color}
  = 16B. **QMapNode<K,T> = {base16, T data@16, K key@20}** — VALUE BEFORE KEY
  (matches AppLnk note: QMapNode<int,QPixmap> key@32). sizeof outer node
  (K=QString,T=ConfigGroup=QMap<QString,QString>) = 24B.
- QMapPrivate = {count@0, node_count@4, header@8} = **12B**. Header node = 24B.
- **QMap::find/end/begin/insert ALL detach()** (qmap.h:522-552). detach =
  `if (sh->count>1) {sh->deref(); sh = new QMapPrivate(sh);}` — the copy ctor
  inlines tree copy via out-of-line QMapPrivate::copy + minimum/maximum
  fixup loops. `it == groups.end()` therefore has a SIDE EFFECT (detach) and
  the comparison result depends on whether detach copied (stale-header
  semantics: found-iterator can be != new end() after a copy!).
- QMapPrivate copy ctor detail: outer header node's data = fresh ConfigGroup()
  (new 12B QMapPrivate + new 24B inner header + QString()×2 for inner header
  key/data), key = QString() — that's the new(12)/new(24)/new(12)/new(24) +
  QString×3 pattern in every inlined-detach block.
- Delay-slot idiom everywhere: `jalr new; li a0,N` — the li executes BEFORE
  the callee → call is new(N) although a0 at jalr time is stale. `move sX,v0`
  delay slots capture PRE-call v0 (e.g. node_count copy = old value).
- QString::QString() returns v0 = ref+1 (NOT this) — callers never rely on it;
  object address comes from pre-call v0 in the delay slot.

### setGroup (+1120) — semantics 100% matched; delta = inlining variance
Vendor: find's detach INLINED (block1) + end()'s detach ×2 + insert()'s
detach ×3 as OUT-OF-LINE QMap<QString,QMap<QString,QString>>::detach calls
(0xb0218, 0x1e0 — identical size to ours @0xaf3e4) + sh->insert out-of-line
(0xaf7b4) + inner-map cleanup via clear/~QMapPrivate/~QString×2/delete calls.
Ours: ALL 3 detaches inlined (3× inlined copy-ctor blocks, copy() call ×3),
insert machinery inlined (rebalance + inline cleanup). Delta ≈ 3×0x160-ish
inlined blocks − vendor's call sequences ≈ +1120. Library-wide detach-call
census: V30/L25 — diffs exactly in setGroup(3), removeGroup(QString)(1),
write(1) — ALL config.cpp functions ⇒ TU-level inlining variance.
Insert path decode (vendor ae3ec+): ConfigGroup() temp = new(12){1,0} +
new(24) header w/ self-links+color0+parent0+QString×2; insert()'s detach;
search loop; key<→out-of-line sh->insert (sret Iterator) / key==→replace:
old-data deref+teardown, node->data = temp sh, temp deref (count 2→1 skip
destroy); git = node; changed = TRUE via `sb v0,20(s6)` (changed@Config+20:
groups@0 git@4 filename@8 lang@12 glang@16 changed@20 d@24 — QString = 4B).

### parse (−792): REAL VENDOR SOURCE DIFF FOUND — ConfigPrivate ctor inline
Vendor parse call profile: QGArray::QGArray ×3, QString() ×11, new ×11,
ConfigPrivate::ConfigPrivate ×0. Ours: ctor call ×3, QString() ×2, new ×5.
The three `if (!d) d = new ConfigPrivate;` sites (config.cpp:828/832/845)
compile in vendor to: **new(16) + QString()@d+0 + QGArray()@d+4 +
sb zero,12(d) + d->[4] = slot(-25476)+8** — the ctor INLINED (in-class
definition → implicitly inline → eager inline). Weak out-of-line copy still
emitted (@0xaf748, 0x6c, same body) and called ×4 from ConfigCache sites
(ConfigCache()×2, insert×1, one more) — per-site inlining variance, normal.
ACTION TAKEN: moved ConfigPrivate() definition into the class in config.cpp.
ConfigPrivate = 16B {QString trfile@0, QCString trcontext@4 (QGArray 8B),
bool multilang@12}.
Remaining parse deltas after that: vendor inlines sh->insert at the
groups.insert site (2 construction blocks + search + replace/new tails +
rebalance) vs our out-of-line call — likely flips with the TU change (test);
qWarning×1 both libs = QValueList operator[] Q_ASSERT(i<=nodes) @
/home/np1500/source/qt-2.3.10/include/qvaluelist.h:284 (vendor path string
reconfirms build root!). Group branch + kv branch + Translation branch +
multilang branch all decode EXACTLY to our source (remove(0,1)/']'-strip/
insert; find('='=61)/left/strip/mid/strip; "File"/"Context"/"Comment"
operator==(QString,char*)×3; languageList→l[0]/l[1]→lang@+12/glang@+16→
multilang=TRUE→l teardown).
### NEXT: rebuild with in-class ctor → re-diff parse/setGroup/write/
removeGroup; then ConfigCache::find (−888) which likely holds more vendor
customization; then the parked items.

## Round 26m: ConfigPrivate ctor IN-CLASS = parse CONVERGED; Config cluster inlining variance mapped

### The fix (opie-vendor@486aa2d1b)
Moved `ConfigPrivate() { multilang = FALSE; }` INTO the class (config.cpp).
Result: **Config::parse 867/867 insns, semantically EXACT** (45 residual
hunks = pure gp-offset/string-base link constants). Vendor proof: parse's
three `if (!d) d = new ConfigPrivate;` sites compile to new(16) + QString()
+ QGArray()@+4 + sb zero,12 + d->[4]=slot(-25476)+8 INLINED, ctor symbol
called ×0 from parse; weak out-of-line copy @0xaf748 (0x6c) still emitted
for the other TUs... (same TU: called ×4 from member-init/temporary sites).
ConfigPrivate = 16B {QString trfile@0, QCString trcontext@4 (QGArray 8B:
v@0=slot+8 shared-empty, ...), bool multilang@12}.

### ConfigCache::find (−536) DECODED — inlining variance, semantics exact
Vendor find = our source exactly: m_cached.find (key@**node+52** —
QMapNode<QString,ConfigData> = base16 + ConfigData@16 (36B: cfg@16
ConfigGroupMap, priv@20 ConfigPrivate, mtime@36, size@40, used@44) +
key@52 → node = **56B**) + end()-comparison detach + encodeName/__xstat(3)
+ mtime/size cmp + cfg copy + ConfigPrivate copy-ctor + gettimeofday.
The −536 = vendor INLINES the end() detach copy-ctor (98-insn block:
new12 SH'{1,oldcount,header} + new56 header node w/ fresh ConfigData
(cfg=new12+new24 inner ConfigGroupMap, priv default inline, key QString)
+ copy() + min/max fixup loops) while we CALL
QMap<QString,ConfigData>::detach. Our find grew 0x310→0x470 after the ctor
fix (we inlined find's detach #1) — still calls #2.

### The 4 vendor out-of-line ConfigPrivate() call sites (slot -23120(gp))
1+2. ConfigCache::ConfigCache() ×2 (C1/C2 @0xa7a50/0xa7bd8, 0xfc each;
ours 0x124 = **+40**): m_cached member-init → QMap ctor → header node →
ConfigData → priv — CALL (vendor) vs INLINE (us).
3. ConfigCache::insert @0xace08: the `ConfigPrivate priv = _priv ? *_priv
: ConfigPrivate();` TERNARY temporary — CALL vs INLINE.
4. QMapPrivate<QString,ConfigData>::copy @0xb1140 (0x280!): per-node
`new Node` member-init — CALL (also: -29376(gp) = cfg-member ctor call).
Pattern hypothesis: vendor's gcc inlines the inline-ctor at direct
statement-level `new` sites (parse) but CALLS at member-init/temporary
construction contexts. Our gcc 4.1.2 inlines EVERYWHERE (no out-of-line
copy emitted at all → v-only symbol _ZN13ConfigPrivateC1Ev persists).

### Config cluster state after ctor fix (cmp: sz-diff 99, same 1997,
v-only 1 [ConfigPrivate ctor], l-only 4 [qembed×3, QMap<QString,QString>::
QMap()]):
parse 0 ✓ | setGroup −388 (vendor inlines find-detach, we call) |
find −536 | ConfigCache() +40×2 | insert +476 | remove +300 | removeLru
+876 (was −8 pre-fix!) | readListEntry const −468 | groupList −232 |
read +192 | writeEntryCrypt +152 | copy +148 | writeEntry −136 | write
−112 (was +260!) | removeGroup() +384 | removeGroup(QString) +152 |
ConfigC1/C2 −108×3 (stable — `git = groups.end()` detach variance?)
ALL config.cpp-TU inlining variance both directions ⇒ likely ONE root
cause (TU state or a flag). Plan: compile config.cpp standalone with
flag variants, find the combo reproducing the vendor's inlining pattern
across parse+setGroup+find+ConfigCache simultaneously; if none → hunt
remaining source diffs (vendor may have local/static extra functions —
invisible to dynsym cmp).
### qWarning assert string reconfirms: /home/np1500/source/qt-2.3.10/
include/qvaluelist.h:284 `ASSERT: "%s" in %s (%d)` / `i <= nodes` —
QValueList::operator[] Q_ASSERT inlined in parse AND our find (both have
qWarning×1).

## Round 26n: Config cluster ORDERING fingerprint — flags exonerated, source still differs

### Flags experiment (config.cpp compiled standalone, /tmp/opencode/config-*.o)
Baseline (-O2, current flags) sizes: parse 0xd8c ✓vendor, setGroup 0x48c,
find 0x470, insert 0x9a4, removeLru 0x63c, ConfigCache() 0x124×2.
-O3 / -O2 -finline-functions: IDENTICAL sizes. -Os / -fno-inline: way off
(parse 0x674/0x754 vs vendor 0xd8c). ⇒ vendor flags = our -O2 baseline.
⇒ remaining deltas = TU STATE (source), not flags.

### Emission-order fingerprint (.o/.text function order)
gcc 4.1 emits config.o functions in a scrambled-but-deterministic order
(≈ template-instantiation/completion order, NOT source order). Compared
side-by-side (vendor .text 0xa75c0+ vs our lib):
- PRE-fix (out-of-line ctor) order is CLOSE to vendor: CC{ctor,instance}
  early after hasGroup ✓, removeLru/timerEvent/find/remove adjacent ✓,
  middle section readEntryDirect→readEntry→readListEntry→readBool→
  readNum→readEntryCrypt IDENTICAL sequence ✓.
- POST-fix (in-class ctor) order moved FURTHER (CC group to tail,
  writeEntry cluster to front) — yet parse codegen became EXACT.
- Vendor-specific order features: hasGroup+isValid FIRST; removeGroup()
  after allGroups; writeEntryCrypt+removeGroupQ after clearGroup;
  removeEntry+writeEntry×6+hasKeyC late-middle; setGroup between
  Config×4 and write; ConfigPrivate ctor WEAK in late template group
  (0xaf748) — confirms in-class/inline ctor (weak!) but ALSO called
  (not inlined) at 4 sites: ConfigCache()×2 (member-init context),
  insert ternary, QMapPrivate<QString,ConfigData>::copy node-init.
- Our post-fix build emits NO out-of-line ctor (inlined everywhere).
⇒ Vendor's gcc inlined the inline-ctor only at direct `new`-expression
sites (parse×3) and called at member-init/temporary contexts. Our gcc
inlines everywhere. Same rule should apply if surrounding code matched
⇒ remaining source diffs exist in/near: ConfigCache ctor+instance+insert,
copy-related, write, removeGroup, hasKey, setGroup bodies.
NEXT: semantic-diff write/removeGroup()/hasKey for real content deltas;
the ordering fingerprint (30s standalone compile) is now a fast iteration
tool for candidate source fixes.

## Round 26o: Config::write VENDOR CUSTOMIZATION DECODED + ENTIRE config.cpp TU CONVERGED

### The vendor write() customizations (config.cpp source diffs)
1. **!changed guard** (new, vendor @0xae778):
   `if (!changed) { qWarning("not modify of the file :%s",
   filename.local8Bit().data()); return; }` — np1500 skip-rewrite-when-
   unchanged customization. Evidence: lbu changed@20; bnez main; local8Bit
   (sret &tmp@sp+108, &filename); qWarning(fmt@0x181534, tmp.shd[4]);
   ~QCString(tmp); return.
2. **rename line**: vendor `rename(strNewFile.local8Bit().data(),
   filename.local8Bit().data())` — NOT operator const char* (=latin1())
   as ours. Proof: the two QCString sret temporaries (sp+92/sp+84) are
   destroyed AFTER the rename call (aef64 ~q1, aef7c ~q2 — reverse creation
   order) — an inlined operator-const-char* would destroy each temp
   immediately. Also library-wide latin1 census: ours 128 vs vendor 126
   (delta exactly the 2 rename sites) ⇒ operator const char* UNCHANGED in
   the vendor's qstring.h; only the write() source lines differ.
### KEY Qt2 ABI facts decoded en route
- **QString::local8Bit() returns QCString** (qstring.h:510) — 8-byte class
  {QGArray vptr@0, array_data* shd@4} (QGArray has VIRTUAL newData/
  deleteData ⇒ vptr!) ⇒ sret convention (a0=buffer, a1=this, returns a0).
  libqte local8Bit @0x13df94 confirmed: uses a0+a1, returns a0.
- QCString = QByteArray = QArray<char> = QGArray = {vptr, shd} 8B.
  array_data = QShared{count@0} + {data@4, len@8}.
- QCString::length() = qstrlen(data()) — explains the strlen-based
  writeBlock length in BOTH libs (not a diff).
- QString::data() = latin1() (qstring.h:534); operator const char* =
  latin1() (qstring.h:514) — that's how `rename(strNewFile, filename)`
  compiles in OUR build (latin1×2 + rename).
- Zero-got-slot calls (no relocs!): UNDEF imports (QFile::open/writeBlock/
  close, ...) — resolved at runtime; static analysis must treat slot==0
  as "runtime import", NOT as jump-to-0. (The old dynaddr[0] lookup gave
  junk names like QScrollView::moveChil.)
### Result
write: 586/586 insns SEMANTIC EXACT (51 hunks = gp constants only).
**cmp: sz-diff 99→76, same 1997→2021, v-only 0, l-only 3** — the in-class
ctor + write fixes flipped the ENTIRE config.cpp TU: setGroup, find,
ConfigCache::{ctor,insert,remove,removeLru}, removeGroup×2, readListEntry
const, groupList, read, writeEntryCrypt, writeEntry, ConfigC1/C2 — ALL now
byte-identical except removeLru −8 = scheduling noise (±2 insns, same
calls, register-allocation variance — parked).
### NEXT: fresh sz-diff top list; candidates: paint −1620, region −1320,
AppLnk op +332/execute −176/D0D2 −172/setPreloaded −160/AppLnkSetD1 −168,
l-only qembed ×3 (resource.cpp).

## Round 26p: AppLnk copy-ctor/operator= mOrgType MISSING — fixed; C1/C2 asymmetry mapped

### The source diff (applnk.cpp)
Vendor copy-ctor AND operator= copy mOrgType@48 (C2ERKS_ @0xb5ac8:
operator=(&mOrgType,&copy.mOrgType) between mType@44 and mRotation@52;
operator= @0xb8e08 same). OURS lacked the line in both. Added
`mOrgType = copy.mOrgType;` after mType in both (opie-vendor commit
following).

### KEY C++ insight (explains the "phantom" 48-store)
Copy-ctor has NO mem-init list → **all class-type members get
default-constructed FIRST** (QString→shared_null.d store, QPixmap→
QPixmap() call, QStringList→new(12) QValueListPrivate+sentinel cluster)
BEFORE the body's operator= calls from &copy. The head's this[48] store
(shared_null.d) = mOrgType default-init — NOT a copy. Real copies =
the operator= calls (second half); their a1 sources SKIP copy+48 in
ours (source lacked the line) — vendor's includes it.

### Results after fix
cmp: sz-diff 76→75, same 2021→2022. AppLnk cluster now:
C2(QString) +764 | C1(QString) −404 | C1ERKS_ +540 | C2ERKS_ −92
(was −116) | operator= +360 (was +332) | updateCatListFromArray −284 |
execute −176 | D0/D2 −172, D1 −168 | isPreloaded −172 | pixmap −36 |
AppLnkSetD2 +8 | setPreloaded +8 (was −160 — flipped by TU state!).
C2ERKS_ residual −92 = **QString::makeSharedNull inlining variance**
(560 vs 537 insns: vendor inlines makeSharedNull per member-null-path
(+5×~4-5 sites), ours branches to one shared block) — exact insn-count
match. C1ERKS_ (ours 0xadc vs vendor 0x8c0): our C1 inlines
makeSharedNull blocks where C2 shares them; vendor C1≠C2 in CODE but
equal in SIZE — gcc per-function layout variance, irreducible without
matching exact TU state.
### Destructors/isPreloaded/execute −172/−176 = QValueList<QString>
destruction inlining (vendor inlines ~QValueListPrivate node loop +
delete; ours calls QValueListPrivate<QString>::derefAndDelete
@0x50b04/0x50cb4 0x180 both libs) — same variance family as AppLnk C2
derefAndDelete (round 26k). ~AppLnk detail: vendor inlines member-76
(mMimeTypeIcons) destruction, calls derefAndDelete for member-72; ours
calls for both.
### NEXT: languageList −476 (vendor bigger — check for real vendor
customization), then Global::invoke −124, timerEvent −144, paint −1620,
region −1320 clusters.

## Round 26q: Global::languageList −476 FULLY DECODED — QPELANG vendor customization
### The qApp slot mystery — SOLVED
- Slot −29320(gp) (vendor) / −29324(gp) (ours) = GOT16 **qApp**. tr()
  proved it: standalone global.o reloc R_MIPS_GOT16 qApp. Pattern in
  every tr(): `lw v0,slot; lw v1,0(v0); move a1,v1` — GOT slot holds
  &qApp (address of the pointer VARIABLE), `0(v0)` = qApp value = this.
- X in languageList = `QString(qApp[40][0])` = **QString(qApp->argv()[0])**.
  Proof: our qpedecoration_qws.cpp:643 `QString(qApp->argv()[0]) + ".html"`
  (helpExists) compiles to the IDENTICAL `lw v0,40(v1); lw a1,0(v0)`
  sequence in BOTH libs; vendor helpExists adds ".html"@0x1802E0.
- Qt 2.3.10 layout: QObject = vptr@0 + bitfield@4 + objname@8 + parentObj
  @12 + childObjects@16 + connections@20 + senderObjects@24 + eventFilters
  @28 + sigSender@32 → size 36; QApplication: app_argc@36, **app_argv@40**,
  quit_now@44, quit_code@48, translators@52, session_manager@56,
  session_id@60, is_session_restored@64 → size 68. (Vendor QPEApplication
  ctor stores PROVE it: QCopChannel("QPE/System")→68(s7), pidChannel 0
  →72(s7), d=new(96) QPEApplicationData→76(s7) @0x94f2c ctor. grab/
  ungrabKeyboard read qApp[76]=d ✓.)
- String bases: TWO slots — −32728(gp)→0x160000 ("bin/qpe"@−10384,
  "QPELANG"@−10376, "LANG"@−10368, "_"@−10360) AND −32724(gp)→0x180000
  (".html"@+736, "."@+14392). Both slots carry static values (the
  zero-slot quirk affects OTHER got regions).
### Vendor languageList flow (@0x44860, 0xa64)
1. Prologue = inline `QString::QString()`: shared_null/makeSharedNull +
   d->ref() → stored sp+56 (lang). NOTE: default ctor refs (qstring.h
   `d(shared_null?shared_null:makeSharedNull()); d->ref();`).
2. `QPEApplication::qpeDir()` sret sp+48 → copy ctor sp+52 (tmp of
   operator+(QString,const char*) — qstring.h:773 `tmp(s1); tmp +=
   fromLatin1(s2)` — fromLatin1("bin/qpe",−1) sp+32, operator+= call).
3. QString(qApp->argv()[0]) sret sp+44 (ctor stub −30316 =
   QString(char const*)).
4. `QString::compare(sp+52, sp+44)` → s0; destroy temps (sp+32 right
   after +=, sp+52/sp+48 after compare — early temp death, legit).
5. `bnez s0 → 45140`: cmp≠0 → getenv("LANG"); cmp==0 fallthrough →
   getenv("QPELANG"); BOTH merge → `lang = getenv(...)` via
   operator=(char const*) stub −31252, lang sp+56 saved to sp+68.
6. Remainder = our exact source (append lang; find "." @0x183838;
   left; find "_"; append left) — all stubs resolved via stub idx:
   −25844 QString(const QString&), −25768 fromLatin1, −22116 operator+=,
   −30316 QString(char const*), −27652 compare, −31252 operator=(char const*),
   −23116 getenv, −25848 makeSharedNull, −26228 QStringData::deleteS,
   −25364 QString::find(QString const&,int,bool).
### Source fix (opie-vendor global.cpp)
```cpp
QString lang;
if ((QPEApplication::qpeDir() + "bin/qpe").compare(qApp->argv()[0]) == 0)
    lang = getenv("QPELANG");
else
    lang = getenv("LANG");
```
Semantics: launched as <qpeDir>/bin/qpe → QPELANG overrides LANG.

### languageList result
Size 0x888 → **0xa64 = vendor-exact**. diff-fn-sem: 17 hunks, ALL
link-layout constants (gp rounding −25212/−25216, −29320/−29324;
string-table offsets −10384/−14864=bin/qpe, −10376/−14856=QPELANG,
−10368/−14848=LANG, −10360/−14840=_, 14392/10024=. — our slots still
resolve to the identical strings). **SEMANTICALLY EXACT.**
cmp: sz-diff 75→74, same 2022→2023, v-only 0. Commit opie-vendor@9f036b1a3.
NOTE: Qt layout app_argv@40 also explains the vendor QPEApplication
ctor stores (sysChannel@68/pidChannel@72/d@76) — NOT a Qt modification;
upstream 2.3.10 layout already puts app_argv@40 (QObject is 36 bytes:
bitfield@4 + 7 pointers). Both libs agree; no libqte diff needed.
### NEXT: Global::invoke −124, timerEvent −144, raiseAppropriateWindow +188,
then paint −1620 / region −1320; AppLnk +764/−404 source diffs.

## Round 26r: Global::invoke −124 DECODED — busy(QString) vendor customization
### Vendor flow (libqpe.so.1.5.0 @0x460f0, 0x13e8)
- Our unnamed temporary `QCopEnvelope("QPE/System","busy()")` (dtor
  immediately after ctor) becomes a NAMED `env` at sp+220 with the
  message **"busy(QString)"**@0x15D7B0 (vendor string table) instead of
  "busy()".
- Then `env << QString(args[0])`: codegen = QString::QString(char const*)
  stub (−30316, C1) on [s3]=args[0] → temp sp+84 →
  operator<<(QDataStream&,QString const&) (stub −31620, qstring.cpp:14969
  free function) → temp destroyed right after (deleteSelf path).
  NOT QDataStream::operator<<(const char*) (libqte@0x125630, out-of-line,
  writes Q_UINT32 len + rawbytes — different wire format; a single call).
- env is FUNCTION-SCOPE: its dtor (QCopEnvelope::~QCopEnvelope
  @0x89560, slot −32168(gp)) sits at 0x46c98 = the if(success)/else
  merge point (if-branch falls through after the inlined
  StartingAppList::add(list[0]) QValueList machinery; else-branch
  QMessageBox::warning@0x46f40 cleanup jumps back via 0x4709c/0x470d0).
  Reverse-destruction: env dtor BEFORE QStrList ~QGList@0x46ce8
  (slist constructed earlier). Child path (_exit) never reaches it.
- Early-return paths (isRegistered raise() / isStarting) are BEFORE env's
  declaration — no dtor there (only 2 dtor sites in vendor invoke:
  0x464d8 raise-env, 0x46c98 busy-env; ours had 0x4450c + 0x449cc).
### Fix (opie-vendor global.cpp)
```cpp
QCopEnvelope env( "QPE/System", "busy(QString)" );
env << QString( args[0] );
```
### Result
invoke size 0x136c → **0x13e8 = vendor-exact**; frame 344→352 matches;
diff-fn-sem 52 hunks ALL constant noise (gp/string/stack offsets),
**0 real hunks**. cmp: sz-diff 74→73, same 2023→2024.
Commit opie-vendor@7a15bb20c.
### NEXT: TimerReceiverObject::timerEvent −144 (vendor 0x274 @0xdcb70,
ours 0x1e4; alarmserver.cpp:272), raiseAppropriateWindow +188, paint
−1620 / region −1320.

## Round 26s: TimerReceiverObject::timerEvent −144 DECODED — exitCharge() vendor addition
### Vendor flow (@0xdcb70, 0x274; ours was 0x1e4)
- alarmserver.cpp timerEvent. Vendor adds an EXTRA empty
  `QCopEnvelope("QPE/System","exitCharge()")` fired when the alarm goes
  off. "exitCharge()"@0x181D84 (2nd string base 0x180000 +7556) is
  referenced EXACTLY ONCE in the whole library.
- Codegen proves construction/destruction ORDER:
  * E1 = ("QPE/System","exitCharge()") @sp+64 (s7) constructed FIRST
    (two QCString(char const*) temps, then 0x87fe0 ctor).
  * E2 = (nearestTimerEvent->channel, ->message) @sp+104 (s5) constructed
    SECOND (item+4=&channel, item+12=&message).
  * E2 << fromUTC(item->UTCtime) << item->data (@20).
  * ~E2 (dcd58, a0=s5) THEN ~E1 (dcd70, a0=s7) — reverse construction.
  * THEN timerEventList.remove(item) (dcd88, a0=timerEventList@0x1cf934).
- Both dtors BEFORE remove ⇒ the two envelopes share an INNER SCOPE that
  closes before the remove (named vars in the due-block without braces
  would destroy AFTER remove; a lone exitCharge temporary would destroy
  adjacent to its ctor). Only the nested-block form matches.
- Branch structure == our source (slt inverted: beqz→due path; not-due
  path calls setNearestTimerEvent+return; NULL path resetTimer). saveState
  (0xdc58c) on needSave. Frame 184 (vendor) vs 112 (ours) = more live
  temps (E1,E2,2 QCString temps,QDateTime).
### Fix (opie-vendor alarmserver.cpp:279)
```cpp
{
    QCopEnvelope exitCharge( "QPE/System", "exitCharge()" );
    QCopEnvelope e( nearestTimerEvent->channel, nearestTimerEvent->message );
    e << TimeConversion::fromUTC( nearestTimerEvent->UTCtime )
    << nearestTimerEvent->data;
}
```
### Result
timerEvent 0x1e4 → **0x274 = vendor-exact**; diff-fn-sem 157=157 insns,
14 hunks ALL constant noise, **0 real**. cmp sz-diff 73→72, same
2024→2025. Commit opie-vendor@883bba6db.
### NEXT: raiseAppropriateWindow +188 (ours BIGGER: vendor 0x4ac @0x97478,
ours 0x568), paint −1620, region −1320, AppLnk +764/−404.

## Round 26t: raiseAppropriateWindow +188 DECODED — 3 vendor customizations
### Vendor flow (@0x97478, 0x4ac; ours was 0x568)
Three changes vs vanilla opie source, all confirmed by codegen:
1. **top->raise() REMOVED** from the top block. Vendor top block
   (visible path @0x976f8): isVisible→r=1, show_mx(top,nomax,appName)
   @0x9beac, then b activeModalWidget. NO raise. show_mx raises the
   widget; an explicit top->raise() would be redundant. Vendor has 2
   QWidget::raise stub-LOADS (loop-shared + step3-topm) vs our 3.
2. **loop gains `w != top`**: vendor loop checks FIVE skips
   (parent@0x97564, s2@0x9756c, s4=top@0x97574, visible@0x9757c,
   desktop@0x97590) vs vanilla four. s4=top (0x974cc move s4,a0).
3. **two loops MERGED into one**: vanilla = pass1 (foundlast, raises
   from lastraised onward) + pass2 (raises before lastraised, break,
   lastraised=topsub-before). Vendor = ONE loop raising widgets up to
   and INCLUDING lastraised then break (topsub=lastraised):
   `if (w==lastraised){w->raise();topsub=w;break;} w->raise();topsub=w;`
   — two raise sites (else@0x975c4, lastraised@0x97910), check-first.
### topm/list/s2 register quirk (NOT a diff — both libs identical)
gcc 4.1.2 -O2 DCEs the activeModalWidget() result (topm never saved to
a register — v0 from the activeModalWidget jalr is overwritten by the
topLevelWidgets jalr with no intervening move). The loop's pointer
check and step-3 both use s2 = the topLevelWidgets (list) result;
first()/next() use s1 = list. step3 does virtual[s2]@156 (topm->show
slot) + raise(s2). Identical in vendor and ours — so topm/list/s2
aliasing is a compiler artifact, not a source diff. (Raised the question
whether s2=topm or list; irrelevant since both libs match.)
### Fix (opie-vendor qpeapplication.cpp)
- removed `top->raise();`
- loop cond: `w != topm` → `w != topm && w != top`
- (loop merge from round-26t predecessor already in place)
### Result
raiseAppropriateWindow 0x568 → **0x4ac = vendor-exact**; diff-fn-sem
299=299 insns, 14 hunks, only **2 real = beq operand order** (s0,s4 vs
s4,s0; s0,a1 vs a1,s0 — identical). cmp sz-diff 72→70, same
2025→2027. Commit opie-vendor@1f81f4c1e.
### Remaining sz-diff 70: paint −1620, region −1320 (QPEDecoration),
AppLnk cluster (+764/−404/+540/−92/+360/−284/−176/−172×3/−168),
applyStyle +72, exappDir +8, setDocument/etc. NEXT: AppLnk cluster
source diffs, then paint/region.

## Round 26u: QPEApplication::applyStyle +72 DECODED — FontSize default = 16
### Vendor (@0x8dd74, 0x129c; ours was 0x12e4)
Vanilla opie (Michael Lauer 2004-06-25, commit 77911f0c5):
```cpp
QString ff = config.readEntry( "FontFamily", font().family() );
int fs = config.readNumEntry( "FontSize", font().pointSize() );
```
calls font() TWICE (family() + pointSize()). The VENDOR's codegen calls
font() ONCE (for family()) and has NO QFont::pointSize() call — the
FontSize default is the CONSTANT 16:
```
8ec20: QString("FontSize")@0x180E28 -> s0
8ec3c: a0=s4(config); 8ec40: t9=0xaaca4(=Config::readNumEntry)
8ec44: a1=s0(key); 8ec48: jalr; 8ec4c(delay): li a2,16 (0x24060010)
```
readNumEntry(const QString&key, int deflt): a0=this, a1=key, a2=deflt=16.
(QFont::pointSize is NON-inline, qfont.h:128 — so vanilla's
font().pointSize() = font() call + pointSize() call + QFontD1, the extra
~72 bytes. FontFamily still uses font().family() in both.)
NOTE: QPEApplicationData ctor separately reads FontSize with deflt 10
(commit 77911f0c5) — different function, not affected.
### Fix (opie-vendor qpeapplication.cpp:1494)
`config.readNumEntry( "FontSize", font().pointSize() )` →
`config.readNumEntry( "FontSize", 16 )`
### Result
applyStyle 0x12e4 → **0x129c = vendor-exact**; diff-fn-sem 1191=1191
insns, 69 hunks ALL constant noise (deleteSelf misalignment/string
offsets/gp), **0 real**. cmp sz-diff 70→69, same 2027→2028.
Commit opie-vendor@d9b4f8613.
### SESSION TALLY (rounds 26q-26u): languageList, invoke, timerEvent,
raiseAppropriateWindow, applyStyle ALL converged size+semantic exact.
cmp sz-diff 76→69, same 2021→2028.
### NEXT: Np1000_getSdSize(double&) +64 / Np1000_mmc_fat_check +60
(ours BIGGER — check), TrieList::equal +64, systemMessage −32,
tryQuit +28, AppLnk cluster (inlining variance), paint/region.

## Round 26v (PARKED analysis): Np1000_getSdSize +64 / Np1000_mmc_fat_check +60
### Difference found (NOT yet fixed — needs restructure decision)
- OUR mmc_fat_check (global.cpp:605, `void np1000_mmc_fat_check(QString&
  disk)` + asm-label): 6× `disk = "/dev/..."` → QString::operator=(char
  const*) [_ZN7QStringaSEPKc, qstring.h:370 "deep copy"]. disk IS
  pre-constructed in getSdSize (`QString disk;` → shared_null + ref +
  makeSharedNull branch @0x40090).
- VENDOR mmc_fat_check (@0x3d290): 6× QString::QString(char const*)
  [C1 ctor] constructed AT s5 = a0 (disk) — 3d2d8 `move s5,a0` saves the
  caller's a0, each site C1-constructs at s5 and `move v0,s5` returns it.
  Vendor getSdSize does NOT pre-construct disk (no shared_null init) —
  consistent with mmc_fat_check CONSTRUCTING disk via the sret.
- INTERPRETATION: vendor's Np1000_mmc_fat_checkEv is likely
  `QString np1000_mmc_fat_check()` (return-by-value, sret=a0=caller's
  disk), caller `disk = np1000_mmc_fat_check()` with gcc's direct-
  construction-into-disk optimization (makes `QString disk;` dead →
  eliminated). Our QString&+operator= reproduction differs.
- COMPLICATION: the source's if/else-if/else fall-through (p1!=0 &&
  p1<2 && p5==0 leaves disk unassigned→shared_null) is awkward for a
  pure return-by-value rewrite (needs a fall-through return). Uncertain
  whether the vendor source is return-by-value or QString& with in-place
  construction. PARKED — needs more investigation / a build experiment.
### NOT a diff for other np1000 funcs: getUsrDiskSize (QString overload)
−12, getDiskSize −40 are separate (will revisit).

## Round 26w (CONVERGED): QPEApplication::systemMessage −32
### Decode
- Vendor has 12 type() calls vs source's 11. Semantic diff V[714:722]
  (8 insns) was a vendor-only block. Its dispatch entry: strcmp chain
  @0x940b8 → 0x94628; msg string slot 0x180000+4324 = 0x1810E4 =
  "setVolume(int,int)". So the EXTRA type() belongs to the
  setVolume(int,int) handler.
- Vendor block @0x94628: type() call, `li v1,2; bne v0,v1,93ba8`
  (≠GuiServer → cleanup), then stream>>t(sp+48), stream>>v(sp+44),
  direct call 0x8C4A0 = static setVolume(int,int) (two-step addr:
  lw t9,[slot]=0x90000; addiu t9,-15200 — far-from-gp static), then
  emit volumeChanged(muted): lw a1,[0x1CF8C0]; sltu a1,zero,a1
  (int→bool for volumeChanged(bool) signal) via stub 0x1518a8.
### Fix (qpeapplication.cpp:1624)
    else if ( msg == "setVolume(int,int)" ) {
        if ( type() == GuiServer ) {
            int t, v;
            stream >> t >> v;
            setVolume( t, v );
            emit volumeChanged( muted );
        }
    }
### Result
- systemMessage 0x140c→0x142c = vendor-exact; semantic diff 1291=1291
  insns, 0 real hunks (80 raw hunks all gp-offset/string-base/idx noise;
  −1852/−5980 & −1856/−5984 pairs = equivalent addiu-via-different-s0,
  both → 0x1CF8BC/0x1CF8C0 — known noise).
- cmp sz-diff 69→68, same 2028→2029.
### NEXT: Np1000 return-by-value experiment (getSdSize +64 / mmc_fat_check
+60, parked 26v), then paint −1620 / region −1320, AppLnk cluster,
tryQuit +28, Np1000_getDiskSize −40, editEvent −40, drawTitle −48,
drawButton −40, hasSd −28, getStatus −20, ~50 small.

## Round 26x (PARTIAL): Np1000_mmc_fat_check decode + Np1000_getSdSize(d&) CONVERGED
### The big decode: mmc_fat_check is a QString-RETURNING static member
- _ZN6Global20Np1000_mmc_fat_checkEv mangles naturally for
  `QString Global::Np1000_mmc_fat_check()` (Itanium ABI does not mangle
  the return type) — the old "toolchain/header mismatch" note was wrong.
  Declared in global.h; asm-label hack removed. bin/qpe imports it (UND)
  and calls it directly.
- Vendor callee C1-constructs the result QString AT the caller's sret
  (a0, saved to s5 @3d2d8) at 6 sites and returns v0=s5. The vendor
  source OMITS the final return (falls off the end of the non-void
  function): on the pX<0 and pX==1&&p5==0 paths the sret object is
  returned UNCONSTRUCTED; the caller reads stack garbage. gcc warns
  "control reaches end of non-void function" (global.cpp:687).
- Selection tail (vendor 3d40c-3d670): if/else-if chain on p1..p4 (!=0):
  pX>=2 → C1 "/dev/mmcblk0pX"; pX==1 && p5!=0 → C1 "/dev/mmcblk0p5";
  else fall-off-end. All-zero → C1 "/dev/mmcblk0". The pX==1 gate is
  REAL: vendor onecheck @3d4f8 does `bne v1(pX),v0(1)` → unconstructed
  return (shared block for all pX; p2/p3/p4 via 3d4f4 `li v0,1`).
  String literals verified: 0x15D224 p1, 0x15D234 p5, 0x15D244 p2,
  0x15D254 p3, 0x15D264 p4, 0x15D274 mmcblk0.
- getSdSize(d&) fix (CONVERGED, 0x1d8 exact, 0 real hunks):
  `QString disk = Np1000_mmc_fat_check();` — NRV direct-constructs into
  disk (sret), NO default construction/shared_null init (vendor has
  none). The isNull()/isEmpty() inline is identical in both.
### Parse loop decode (vendor 3d340-3d3f4)
- major/minor/blocks ALL initialized 0 (3 stores @3d304/3d314/3d318).
- mmcblk0 second-fgets path does n++ (NOT n--): DS @3d3f0 s0++ then
  jump to shared check @3d364; check computes (s0-1) = n0+1. Our old
  n-- checked n0-1 — WRONG by 2. Loop = while (fgets(...)) { n++;
  check_line: ... }.
### REMAINING GAP (PARKED): 0x440 vs 0x3e0 (+24 insns) — gcc artifacts
Source is now semantically exact; the delta is allocation/scheduling:
1. tree-ch ("loop header copying", -O2 on, -Os off) DUPLICATES the
   check block for the goto edge (ours: 2× slti-8; vendor: 1 shared).
   -fno-tree-ch → shared check, 0x420, but layout still off (check
   placed away from n++, `b 144` with li s5,4 in DS).
2. Our gcc hoists {4, 15, strbase, &blocks, &major, &minor} into
   callee-saved/slots BEFORE the loop → all 9 cs-regs consumed →
   sret SPILLED (sw a0,440(sp) + 6 lw reloads at C1 sites) + s8 used.
   Vendor: constants point-of-use (li v1,4 @3d3a0; slti v0,s0,15
   @3d370; addiu a2,sp,32 @3d394), sret in s5, anchor in s6, &parts
   in s7 (hoisted pre-loop @3d334/3d33c, used by mmcblk0 store,
   cold-path p1..p5 stores, selection).
3. Vendor DS-fill artifact not reproduced: `bnez v0,3d364 [ds: s0++];
   s0--` (break path compensates). Ours: n++ before the call.
4. Our cold path reloads the anchor per store (+2×5 insns); vendor
   uses hoisted s7. beq s0,s7 (hoisted 15) vs vendor slti+beqz.
### Variants tried (harness /tmp/opencode/mmc-test.cpp, 30s loop)
- for(;;) vs while form: while smaller (0x440 vs 0x450) — KEPT while.
- inverted fgets#2 (`if (!fgets#2) break; n++; goto`): identical 0x440.
- explicit `n--` before break: DCE'd, identical.
- -fno-tree-ch: 0x420 (shared check) — not committed (flag change
  would be library-wide; other functions match with ch ON).
- -Os: 0x3a8, shared check, no hoists, NO s8/spill — but layout
  wrong (selection before loop, loop at end via `b ac8`).
- -O1 0x5a4 / -O3 0x440 dup / -fno-reorder-blocks 0x44c /
  -fno-crossjumping 0x4e8 / -fno-gcse 0x448 / -fno-gcse-after-reload
  0x440 / -fno-sched2-use-superblocks 0x440 / -fno-peephole2 0x440 /
  -fno-schedule-insns2 0x478 / -fno-tree-loop-im 0x440 /
  -fno-if-conversion 0x440 / -fno-tree-pre 0x440 — none produce the
  vendor's combination (shared check + point-of-use constants + sret
  in cs-reg + hoisted anchor).
- n-- vs n++ verified at TREE level via -fdump-tree-all: duplication
  happens at t45.ch (loop header copying) — check_line block has a
  2-predecessor PHI (outer n++ / mmc n++); ch copies it per-pred.
  Vendor's gcc somehow did not copy — unexplained residual.
### Result
- cmp sz-diff 68→66, same 2029→2031 (getSdSize(d&) EXACT; the
  QString&-overload pair moved with it). mmc_fat_check +96 parked.
- Semantic diff mmc (248 v / 272 l): 39/54 real hunks, all in the
  artifact classes above.
### NEXT: paint −1620 / region −1320 (QPEDecoration np1000 rendering),
AppLnk cluster re-verify, Np1000_getDiskSize −40, getUsrDiskSize(QString)
−12, getSdSize(QString) −12, TrieList::equal +64, tryQuit +28,
editEvent −40, drawTitle −48, drawButton −40, hasSd −28, getStatus −20.

## Round 26y: tryQuit CONVERGED; hasSd selection CONVERGED (+8 parked)
### QPEApplication::tryQuit — CONVERGED (0x47c exact, 287=287 insns, 0 real)
- Vendor REMOVED the vanilla `if (activeModalWidget()) return;` early-out
  (vendor codegen has NO activeModalWidget call; exactly −28 bytes).
  Everything else identical: QCopEnvelope("QPE/System","closing(QString)")
  (QCString temporaries + 3-arg ctor), e << d->appName (appName@d+44),
  keep_running bit6@d+20 → qpe_main_widget@d+48 check, desktop(),
  351-size check, processEvents(), quit().
- Fix: delete the activeModalWidget check (qpeapplication.cpp:2262).
### StorageInfo::hasSd — selection CONVERGED to vendor shape (+8 parked)
- Vendor selection (e9578+) = SAME !=0-chain as mmc_fat_check:
  if (pX != 0) { pX>=2 → x=pXstr; else if (pX==1 && p5) → x=p5str; }
  chain p1..p4; all-zero → x="/dev/mmcblk0". The pX==1 gate produces
  `li v0,1; bne v1,v0,RETURN` onecheck (e9784) — IDENTICAL codegen to
  our new onechecks after restructuring (was: flat >=2/==1 chain, and
  p1<0 fell through to p2 checks instead of returning).
- Init: `major = 0; minor = 0; blocks = 0;` as SEPARATE statements
  (vendor stores 72,76,80 in order; chained `a=b=c=0` stores blocks
  first — 80,76,72 — mismatch). Fixed.
- Return: `x.unicode() && x.length() > 0` — Qt2 QStringData =
  {count@0, unicode@4, ascii@8, len@12}; unicode() = d?d->unicode:
  &QChar::null. Vendor return block: `d==0||unicode → s0=(0<len)
  else s0=0` with the len computation as a SEPARATE block (e9714)
  shared by 3 edges + deleteSelf tail reloads x.d/bnez/falls through
  to it. OUR gcc inlines len and branches with opposite polarity
  (beqz unicode → dtor) leaving STALE s0 (=count) when x is null —
  returns true where vendor returns false (rare: pX==1&&p5==0 /
  pX<0). Tried: `!= 0` form and `if(unicode()==0) return 0;` form —
  both normalize to the same codegen. PARKED at +8 bytes.
- Cold path (p1..p5 strcmp chain): vendor preloads blocks into s4
  BEFORE each strcmp and stores via `b [ds: sw s4,N(s7)]`; ours loads
  v0 AFTER — same count, scheduling coin-flip ×5 sites. PARKED.
- Parse loop: IDENTICAL to vendor except branch targets ✓ (the
  while+count++ structure was already right; no second-fgets here,
  unlike mmc_fat_check).
### Result
- cmp sz-diff 66→65, same 2031→2032 (tryQuit exact).
- hasSd −28→+8, 16 residual hunks all layout-level.
### NEXT: paint −1620 / region −1320 (QPEDecoration), AppLnk cluster,
labels +28, drawTitle −48, editEvent −40, drawButton −40,
getDiskSize −40, TrieList::equal +64, getStatus −20, ctor −16×2,
the −12 group (getUsrDiskSize(QString), getSdSize(QString),
Process::exec, MimeType::extension, drawArea, DayItemMonth ×2, Task),
~40 small.

## Round 26z: Np1000_getSdSize(QString&) + getUsrDiskSize(QString&) CONVERGED
### Decode (both were −12)
- Vendor computes the MB conversion BEFORE the QString("%1") temporary:
  prologue saves f20/f21 (swc1 @417c0/417c4), then after the
  getSdSize/getUsrDiskSize(d&) call: lwc1 const-hi→f0, lwc1 t.lo→f20,
  lwc1 const-lo→f1, lwc1 t.hi→f21, mul.d f20 (BEFORE the C1("%1")
  call — result must survive it in callee-saved f20/f21), then C1,
  then arg(double, 0, 'f', 2) with mfc1 a2/a3 from f20/f21.
- Ours (inline division in the arg expression): C1 first, then mul
  into caller-saved f0/f1 → no f20/f21 saves → 12 bytes smaller.
- Fix (global.cpp, both overloads): bind the division to locals:
    double td = t / (1024.0 * 1024.0);
    total = QString("%1").arg(td, 0, 'f', 2);
    double fd = f / (1024.0 * 1024.0);
    freeSize = QString("%1").arg(fd, 0, 'f', 2);
  → gcc keeps td in f20/f21 across C1 exactly like the vendor.
  Block 2 reloads f from sp+64/68 and re-multiplies into f20/f21 —
  matches vendor 418f8-4190c instruction-for-instruction.
### Result
- Both 0x2c0 EXACT, 176=176 insns, 0 real hunks each.
- cmp sz-diff 65→63, same 2032→2034.
### NEXT: labels +28, drawTitle −48, editEvent −40, drawButton −40,
getDiskSize −40, TrieList::equal +64, getStatus −20, QPEApplication
ctor −16×2, remaining −12 group (Process::exec, MimeType::extension,
drawArea +12, DayItemMonth +12×2, Task +12), paint/region, AppLnk.

## Round 27a: CategoryGroup::labels +28 PARKED (coin-flip) + sret ABI proven
### labels() investigation (Categories::labels in library/backend/categories.cpp)
- Vendor 0xf4118 (0x1b8) vs ours 0xf30e8 (0x1d4) — +28 = 7 insns.
- Everything matches through the loop body; the ONLY real difference is
  the tail: the vendor merges the final QMapIterator::inc() check into
  ONE block via a1 (set early: DS `move a1,s0` @f41ec), our gcc
  duplicates the check block (f3254 path B + f3288 path A) and uses
  `move v1,s0` late (DS @f3234). Pure register-allocation/scheduling
  coin-flip inside the inlined inc().
- Source variants tried (all IDENTICAL codegen, 0x1d4): `labels.append(*it)`,
  `it++` instead of `++it`, iterator declaration hoisted out of the for,
  while-loop with explicit ++it. Reverted to vanilla.
- The sibling labels(catids) overload MATCHES the vendor (0x218) — the
  duplication is specific to labels()'s allocation state.
### ABI finding (proven with /tmp/opencode/abitest.cpp)
- Member function with CLASS-TYPE return (sret): **a0 = hidden sret
  pointer, a1 = this, a2+ = declared args** (NOT a0=this!). Verified:
  `S T::foo(int,int) const` (S=12B) — [a0] written (result), [a1] read
  (m_id), a2/a3 = args.
- This decodes the labels() append call: append returns Iterator
  (class type → sret): a0 = sp+24 (caller temp for the discarded
  Iterator), a1 = s3 = &labels (== sret object, NRV), a2 = s0+16 =
  &mapnode->data (the QString x). append's codegen: [a1] = sh (detach
  ref check), copy source = a2 ✓. a0 unused inside append.
- Qt2 layout facts confirmed: QValueListPrivate<T> = QShared{ref@0} +
  node@4 + nodes@8 = 12 B (the two new(12) calls: sh + dummy Node);
  QValueListNode<QString> = {next@0, prev@4, data@8}; QMapNodeBase =
  {left@0, right@4, parent@8, color@12}, QMapNode data@16 key@20 →
  a2 = s0+16 = &node->data ✓; iterator inc() = right/left walk +
  parent walk (the tail code).
- QStringData (Qt 2.3.10) = QShared{count@0} + unicode@4 + ascii@8 +
  len@12 + maxl/dirtyascii@16 — unicode() = d?d->unicode:&QChar::null;
  length() inline = d->len. (Used in hasSd round 26y decode.)
### Status
- cmp unchanged: sz-diff 63, same 2034. labels stays +28 PARKED.
### NEXT: MimeType::extension −12 (vendor 0x503e4/0x2e0, ours
0x504d8/0x2d4 — source: extensions().first(); vendor likely inlines
extensions()), then Process::exec −12, drawArea +12, DayItemMonth
+12×2, Task +12, then paint/region/AppLnk.

## Round 27b: MimeType::extension CONVERGED (−12 → 0, sz-diff 60)
### Decode
- Vendor 0x503e4 (0x2e0) vs ours 0x504d8 (0x2d4). Source was
  `return extensions().first();` (library/mimetype.cpp).
- Entry matched exactly (call extensions() with sret temp at sp+24,
  detach check, new(12)+new(12) allocation, loop over the list copying
  each QString). The −3 was the **empty-list exit path**: the vendor
  routes it through an extra s1-register block (vendor 0x50690:
  `bnez s1,...; nop; b 0x50648`) that our one-liner didn't generate.
### Fix
- Named-local form: `QStringList exts = extensions(); return
  exts.first();` — the named temp changes the cleanup DAG (dtor
  ordering of exts vs the returned copy) so gcc emits the vendor's
  exit-path block. Result: **0x2e0 exact, 184=184 insns, 0 real hunks**
  (remaining diff-fn-sem hunks are all branch-target noise from the
  mini-.so link addresses; func-relative offsets verified identical).
### Status
- cmp: **sz-diff 60, same 2037** (was 63/2034).
- Same-shape note for future: when a Qt container-returning one-liner
  is −3/+3, the named-local form (`T x = f(); return x.g();`) often
  fixes cleanup-DAG codegen without changing semantics.
### NEXT: Process::exec −12 (QArray<char> const&, QArray<char>&,
QStringList*) — library/process.cpp; then drawArea +12, DayItemMonth
setEvents/D1 +12, Task(QMap) +12, drawTitle −48, editEvent −40,
drawButton −40, Np1000_getDiskSize −40, pixmap −36, getStatus −20,
QPEApplication ctor −16×2, then paint/region/AppLnk.

## Round 27c: STALE-.o TRAP FOUND + full rebuild (sz-diff 60 -> 57)
### The trap
- library/.obj/x86-linux/datebookmonth.o (mtime Dec 12 01:06) was built
  from a DIFFERENT input state than the current source: fresh compile of
  the same datebookmonth.cpp (same flags/includes) gives setEvents 0x130
  (vendor-exact), but the stale .o had 0x13c. Forensics inconclusive
  (.o deleted; headers all mtime Dec 12 00:33 bulk-touch, git clean;
  Qt headers unchanged since; config.h content unchanged).
- Consequence: the old cmp (sz-diff 60) mixed stale + fresh .o. The
  DayItemMonth family (setEvents +12, D1 +12, clearEffEvents +8, D0 +8,
  DateBookMonthTableD2 +8) were ALREADY vendor-exact — the "diffs" were
  stale-artifacts. Conversely some real diffs were MASKED by stale .o:
  DateBookDB::loadFile −200, Contact::Contact(QMap) −212,
  QMap<int,QString>::insert −12, DateBookMonthTableD0 −4 are NEW in the
  true baseline (old .o matched vendor by coincidence/staleness).
  getEffectiveEvents −4 converged in the rebuild.
### Process rule (MANDATORY from now on)
- Before every cmp: full rebuild — `rm -f library/.obj/x86-linux/*.o &&
  make -C library PLATFORM=x86-linux`. Never trust incremental builds
  for cmp measurement (revert-after-experiment leaves .o newer than
  source; make skips it).
### State after full rebuild
- **cmp: v-only 0 / l-only 3 / sz-diff 57 / same 2040** (true baseline).
- Parked list unchanged (mmc_fat +96, hasSd +8, labels +28, eventFilter
  −8, removeLru −8, drawArea +12, Process::exec −12 parked this round:
  vendor out-of-lined the ~QStringList delete-loop for the grep result
  (bne->body; b cont + move s0,s1) vs our beq->cont + 4-insn trampoline;
  s3/s4 written/readden init swap; source variants named-temp/named-bool
  both made it SMALLER (0x1a5c/0x1a4c) — parked), Task(QMap) +12
  (scattered regalloc: vendor keeps `this` in s8, we stack-spill it;
  all semantically identical — 775-insn function).
- NEW WORK LIST (true diffs): loadFile −200 (datebookdb.cpp),
  Contact(QMap) −212 (backend/contact.cpp), QMap::insert −12 (qmap.h
  template), DateBookMonthTableD0 −4.
### NEXT
- loadFile −200 + Contact(QMap) −212 (same backend family as Task(QMap);
  QMap<int,QString>-iterating constructors/loaders — likely one root
  cause), then the mediums (drawTitle −48, editEvent −40, drawButton
  −40, getDiskSize −40, pixmap −36, getStatus −20, QPEApp ctor −16x2),
  then paint −1620 / region −1320 / AppLnk cluster.

## Round 27d: QMap-inline-chain family DECODED + PARKED (loadFile −200, Contact(QMap) −212, QMap::insert −12)
### loadFile −200 decode (addr2line-driven)
- The "mystery" QMap code inside loadFile (no QMap in source!): **datebookdb.cpp:815
  `e.setUid( value.toInt() )`** (case FUid) -> Record::setUid is HEADER-INLINE
  (palmtoprecord.h:76 `virtual void setUid(int i) { mUid = i; uidGen().store(mUid); }`)
  -> UidGen::store HEADER-INLINE (palmtopuidgen.h:71 `void store(int id) { ids.insert(id, TRUE); }`)
  -> **QMap<int,bool>::insert fully inlined** (node = 24B: base16+key@20+data@16).
  Chain inlines: QMap::insert(:545) -> detach(:575, copy-ctor :332/:338/:349 +
  recursive copy()) -> insertSingle(:459, traversal + TWO `return insert(x,y,k)`
  call sites :452/:460) -> 3-arg insert(:465 new Node, :482 rebalance).
- Vendor expands the 3-arg insert at BOTH :452/:460 sites (2 alloc + 2 rebalance
  @d815c/d81b4); our gcc tail-merges them into ONE shared expansion (1 rebalance
  @d70e0, entries d6bac/d7024). Net +200 vendor. Source identical (git: line
  stable since 2002 import); qmap.h verified identical (weak copy/clear same size).
### Contact(QMap) −212: same family — vendor 5 rebalance vs ours 4 (one more
  insert-copy expansion). Contact::find = `return mMap[key]` = QMap::operator[]
  which CALLS insert (not-found path) — the operator[]->insert call graph explains
  the expansion sites.
### THE PER-TU INSTANTIATION VARIANCE (major finding)
- Our OWN .o files instantiate QMap<int,QString>::insert DIFFERENTLY:
  event.o = 0x4d4, task.o = 0x4d4, **contact.o = 0x740** (5 copy() call sites,
  6 new(24), 6 makeSharedNull, 5 operator= vs event's 2/3/3/2). Preprocessed
  qmap.h source IDENTICAL in both TUs; same compiler/flags; deterministic
  (reproduced with -g builds). => gcc's inliner state for a template body
  depends on the TU (which callers exist, what else got inlined), NOT just the
  function's own source. The emitted weak body's internal inlining (how many
  detach/copy-ctor expansions) varies per TU.
- Emission rule observed: -O2 emits the weak insert only when some caller did
  NOT inline it (minimal TUs t1-t7 with 1-2 insert callers emit NOTHING;
  -O0 emits 0xd4). The vendor .so's kept insert = **0x4e0 — a FOURTH variant**
  (neither 0x4d4 nor 0x740): vendor's TU state differed slightly (~3 insns).
- Linker keeps the first weak def in link order; ours = event.o/task.o (0x4d4).
### Status: PARKED (family)
- loadFile −200, Contact(QMap) −212, QMap<int,QString>::insert −12,
  QMap<int,QPixmap>::operator[] −4 (0xbb4 vs 0xbbc, same chain),
  Record::dump −8, Task(QMap) +12 — all "QMap-inline-chain codegen state".
  Source structurally exact; no clean source lever (headers verified, git-stable,
  flags uniform). Cosmetic source edits to flip inliner state rejected (would
  diverge from vendor source truth).
### NEXT: mediums — drawTitle −48, editEvent −40 (DateBookDB, same TU as loadFile),
drawButton −40, Np1000_getDiskSize −40, pixmap −36, getStatus −20, QPEApp ctor
−16x2, TrieList::equal +64.

## Round 27e: QPEApplication ctor CONVERGED (−16 → 0) + mediums parked
### QPEApplication::QPEApplication (C1/C2) — vendor font customization
- Vendor ctor @0x94f2c (0xfc0) vs ours 0xfb0 (−16). Decode: the ctor's
  `setFont( QFont( d->fontFamily, d->fontSize ) )` (config-driven
  "Vera"/10 via QCString→QByteArray→QString + 4-arg QFont(QString,int))
  is REPLACED by a HARDCODED font:
      QFont font( "unifont", 16, QFont::Normal, FALSE, QFont::Unicode );
      setFont( font );
  Codegen evidence: QString(const char*) ctor on rodata "unifont"
  (pool+4512) + the 5-arg QFont(const QString&,int,int,bool,CharSet)
  overload (CharSet=Unicode=22, weight=Normal=50, pointSize=16, italic
  =FALSE) — distinct from vanilla's 4-arg overload. Our libqpe had NO
  "unifont" string at all.
- The NAMED QFont local (not a call temp) is essential: it reproduces
  the vendor's stack-slot QFont temp (`lw a0,N(sp)` for setFont) +
  out-of-line ~QFont at the function tail. Single-expression form gave
  0xfb8 (−8, QFont temp in s1 + inline dtor); named local gives 0xfc0.
- Result: C1+C2 **0xfc0 exact, 1008=1008 insns, semantic-exact** (all
  residual hunks = gp/symbol-annotation/branch-target noise).
  cmp: **sz-diff 55, same 2042** (was 57/2040).
### Mediums PARKED (codegen-state, source structurally exact)
- editEvent −40 (DateBookDB): the eventList.find() scan loop (per-node
  Event::operator== call + bnez) duplicated by vendor (tree-ch) vs
  shared by us; reg swaps (s0/s1). Source exact.
- drawTitle −48 (QPEManager): epilogue-sharing coin-flip — vendor
  inlines QPainter::~QPainter + epilogue at the last exit (13 insns),
  we jump to a shared block (2 insns); reg swaps (s1/s2/s3). Source
  (8 straight calls) exact.
- drawButton −40 (NMTitleButtonsInterface): block-placement variance in
  the clamp/centering math (vendor merges two drawImage clamp blocks,
  we split; srl/sra /2 magic-divide sequences reordered). Source exact.
- Np1000_getDiskSize −40 (re-verified): vendor q2 computes sum/1024 +
  mtc1 BEFORE the QString temp with cvt.d.w in the ctor DELAY SLOT
  (double in callee-saved f20/f21 → swc1/lwc1 prologue), while q3/q4
  use normal flow + f2/f3 — pressure-driven heterogeneity. Tried
  local-int/local-double (both 0x598, −8) and q2-only-local (0x590,
  −16); none reproduces the vendor's q2 delay-slot+f20/f21 shape.
  Reverted to original inline form (−40, parked round 6).
### Status
- cmp: **sz-diff 55, same 2042**. Parked-this-round: editEvent, drawTitle,
  drawButton, getDiskSize. Converged this session: MimeType::extension
  (27b), QPEApplication ctor (27e); DayItemMonth family resolved by the
  27c full rebuild (were stale-.o artifacts).
### NEXT: remaining mediums — AppLnk::pixmap −36, getStatus −20 (parked
26g), TrieList::equal +64; then the big-ticket vendor rewrites: paint
−1620, region −1320, AppLnk cluster (C2(QString) +764, C1(QString)
−404, C1(AppLnk const&) +540, operator= +360, updateCatListFromArray
−284, dtors −168..−172, isPreloaded −172, execute −176, C2 copy −92).

## Round 27f: pixmap + TrieList::equal PARKED (codegen-state)
- AppLnk::pixmap(int,int) −36 (vendor 0x524 vs ours 0x500): the inlined
  QPixmap/QImage cleanup variance — mPixmaps[pos] assignment triggers
  QPixmap::operator= + detach/cleanup, QImage dtors, smoothScale +
  convertFromImage + QString("UnknownDocument") chains; vendor vs we
  arrange the cleanup blocks differently (reg swaps s3/s4, s7/s8 +
  block placement). Source (applnk.cpp:474) structurally exact. Part of
  the AppLnk cluster backlog (re-verify before deep RE).
- TrieList::equal +64 (vendor 0x104c vs ours 0x108c, ours LARGER): the
  inlined sort()/compare machinery — dominant diff is one large
  block-placement variance (V[980-1032] 52-insn inlined swap/compare
  sequence) + pervasive reg swaps (s3/s4, s7/s8, a0/a1). Source
  (qdawg.cpp:193, simple count/sort/compare loop) structurally exact.
- cmp unchanged: sz-diff 55, same 2042.
### Remaining NON-parked work
- AppLnk cluster (~13 fn: C2(QString) +764, C1(QString) −404,
  C1(AppLnk const&) +540, operator= +360, updateCatListFromArray −284,
  dtors −168..−172 ×3, isPreloaded −172, execute −176, C2 copy −92,
  pixmap −36, setIcon +4, setPreloaded +8) — vendor rewrites, mostly
  inlining variance per earlier rounds; RE-VERIFY each first.
- QPEDecoration::paint −1620, region −1320 (two biggest single fns).
- Everything else currently PARKED as codegen-state (see 27a-27f).

## Round 27g: AppLnk cluster SURVEY — template-cleanup-inlining variance
### Data model: confirmed complete
- applnk.h members (decoded 26k/26p): mName, mPixmap, mBigPixmap, mExec,
  mType, mOrgType@48, mRotation@52, mComment@56, mFile@60, mLinkFile@64,
  mIconFile@68, mMimeTypes, mMimeTypeIcons, mId, d@84, sizeof=88.
  AppLnkPrivate: mPixmaps (QMap<int,QPixmap>, slots 0/1/2 pre-created),
  mCatList (QStringList), mCat (QArray<int>).
### Destructors D1 −168 / D0 −172 / D2 −172
- D2 decode: vendor inlines `delete d` (~AppLnkPrivate) with a QGArray
  dtor (mCat) + an INLINED QValueList destroy loop (V[224-267], 44
  insns: node->next walk, ~T per node, operator delete, loop) +
  QMapPrivate<int,QPixmap>::clear (mPixmaps) + QValueListPrivate<
  QString>::derefAndDelete ×1. Ours: QString dt ×11 (vs vendor 13),
  operator delete ×7 (vs 10), derefAndDelete ×2, QMapPrivate::clear ×1,
  NO QGArray dtor. => vendor inlines more cleanup; we call out-of-line.
### isPreloaded −172
- Same pattern: vendor inlines the `apps` (QStringList) destroy loop
  (6× ~QString + 3× operator delete inline, NO derefAndDelete call);
  ours calls QValueListPrivate<QString>::derefAndDelete (=0x50de4)
  out-of-line (4× ~QString). Source (applnk.cpp:972, Config+readListEntry
  +contains) structurally exact.
### C1/C2 asymmetry (key cluster insight)
- C1(QString) −404 (ours LARGER) vs C2(QString) +764 (vendor LARGER);
  C1(AppLnk const&) +540 (vendor) vs C2(AppLnk const&) −80 (ours).
  OPPOSITE directions for C1 vs C2 of the SAME ctor => gcc generates
  C1/C2 with different inlining (codegen state), NOT a source diff (a
  source diff would shift both the same way).
### Conclusion
- The cluster (dtors, isPreloaded, execute, ctors, operator=) is
  dominated by **template-cleanup-inlining variance** (QStringList/
  QValueList/QMap destroy loops: vendor inlines, we call out-of-line,
  or vice versa) + C1/C2 inlining asymmetry — the SAME compiler-state
  family as the QMap-inline chain (27d). Source structurally exact;
  no clean source lever (cleanup inlining is not source-writable).
- NOT parked-yet: the ctors parse .desktop/link files (large bodies);
  the +764/−404 may hide a real source diff beneath the inlining noise
  — needs per-function source comparison against the vendor (and a
  check that the applnk.cpp/h snapshot matches the vendor's tree).
### Status
- cmp unchanged: sz-diff 55, same 2042.
### NEXT: AppLnk cluster per-function source comparison (start with
C2(QString) +764 — largest), or pivot to paint −1620 / region −1320.

## Round 27h: small-residual survey — confirmed codegen-state
- QPEApp ctor (−16, 27e) was the ONE real small residual found so far
  (vendor hardcoded unifont font). Surveyed the ±4..−12 smalls for more:
- exappDir −8 (vendor 0x128 vs ours 0x130): regalloc coin-flip — our
  gcc saves/restores an EXTRA callee-saved s2 for the
  `qpeDir() + QString::fromLatin1(...)` concat (sw s2 + lw s2 = the
  +2 insns); vendor uses s0/s1 only. Source (qpeapplication.cpp:1343,
  one-line concat) trivially exact. PARKED.
- Pattern confirmed: the small residuals (±4..−16) are gcc
  block-placement / regalloc / template-cleanup-inlining coin-flips
  (same family as 27a-27g), NOT source diffs — EXCEPT where a vendor
  region hides a real customization (the ctor font; cf. systemMessage
  GuiServer guard 26w, applyStyle FontSize 26u found earlier by decode).
- Remaining real-candidate smalls in vendor regions (worth a decode if
  the cluster/paint work doesn't surface them): helpExists −4,
  Np1000_restartScreenSaver +4, setFileTypeToApp −8, loadTextCodecs
  −4, AlarmServer::initialize +4. (exappDir now parked.)
### Session total (27b-27h)
- CONVERGED: MimeType::extension (27b), QPEApplication ctor C1/C2 (27e).
- BASELINE FIXED: stale-.o trap (27c) — full rebuild, 60→57; DayItemMonth
  family were stale artifacts; loadFile/Contact/insert unmasked.
- DECODED+PARKED (families): QMap-inline chain (27d), AppLnk cluster
  template-cleanup-inlining (27g), mediums editEvent/drawTitle/drawButton/
  getDiskSize/Process::exec/Task/pixmap/TrieList::equal (27e/27f),
  exappDir (27h).
- cmp: **sz-diff 55, same 2042** (v-only 0, l-only 3).
### NEXT (major efforts remaining)
- AppLnk cluster per-function source comparison (C2(QString) +764 first
  — may hide a real diff beneath the inlining noise).
- QPEDecoration::paint −1620 (570-insn vendor rewrite: np1000
  title_bar_bg/logo image + NMTBI strip in paint — full decode session).
- QPEDecoration::region −1320 (parked codegen).

## Round 27i: l-only 3 identified — inlinepics emission artifact
- The 3 local-only symbols: qembed_findImage(const char*) + its
  function-local `dummy` QImage static + the static's guard variable,
  all mangled `_GLOBAL__N_resource.cpp_00000000_3C4FB5D516...` (gcc's
  internal-linkage/CU-scoped mangling for the inline fn emitted to house
  its local static).
- Source: resource.cpp:211 `static QImage load_image()` calls
  `qembed_findImage(name.latin1())` under `#ifndef LIBQPE_NO_INLINE_IMAGES`
  (inlinepics_p.h:3034, an inline fn with a function-local static).
- Our build emits qembed_findImage as a standalone exported symbol
  (the local static forces emission); the vendor libqpe does NOT export
  these 3. Likely: vendor inlines it into load_image (single caller) OR
  vendor defines LIBQPE_NO_INLINE_IMAGES OR a visibility/emission diff.
  load_image is static (not in cmp) so no matched function is affected.
- MINOR/cosmetic (dynsym-table-only). Not pursued further now; revisit
  in the byte-exact convergence phase (symbol-table surgery).
### Session checkpoint (27b-27i)
- cmp: **v-only 0 / l-only 3 / sz-diff 55 / same 2042**. All committed
  (np1501@b19a462+, opie-vendor@672f82aad). Nothing pushed.
- Remaining MAJOR efforts (each a focused multi-hour session): AppLnk
  cluster per-fn source comparison; QPEDecoration::paint −1620 (570-insn
  np1000 vendor rewrite); region −1320 (parked codegen).

## Round 27j: AppLnk cluster DECISIVELY classified — compiler inlining state
### Method: call-multiset comparison + unnamed-target resolution
- For each cluster fn, extracted the full call multiset from both
  binaries via opdis.py (per-fn explicit gp = module constant: vendor
  0x1D4730, ours 0x1D3730 — confirmed identical across all fns). opdis's
  AUTO-gp path is BUGGY (no sign-extension on negative addiu imm) — must
  pass explicit gp. Then resolved unnamed `=0x...` .text/GOT targets via
  nm (vendor stripped -> dynsym; ours full symtab) to recover the
  Categories/categoryFileName/label/load/~Categories/~QString/detach calls
  that go through zero-filled GOT slots (the runtime-fill blocker).
- Compared multisets EXCLUDING operator new/delete (those are the cleanup-
  inlining variable); a real source diff would change the NON-new/delete
  op multiset.
### Results (local−vendor size; + = ours larger)
- C1(QString) −404, C2(QString) +764, C1(AppLnk const&) +540,
  C2(AppLnk const&) −80, operator= +360, AppLnkPrivate ctor 0 (same 0x11fc):
  **call-multiset IDENTICAL** (ex new/delete). Only operator-delete counts
  + block placement differ -> pure inlining variance. (C2(QString): vendor
  inlines away ALL 12 temp-delete cleanups; ours emits them. C1(QString):
  vendor 15 deletes vs ours 9 — opposite direction => C1/C2 asymmetry.)
- **updateCatListFromArray −284**: semantically IDENTICAL op set
  (categoryFileName×1, Categories vtable×1, label×1, load×1, ~Categories×1,
  QObject-ctor×1, msg_index×1, QString(const char*)×1, delete×1 all match).
  Diff is purely cleanup-inlining placement:
    ~QString out-of-line:  vendor 1  vs ours 3
    QValueList<QString>::detach(): vendor 0 vs ours 1
    operator new:  vendor 19 vs ours 16;  QString copy-ctor 3 vs 2;
    makeSharedNull 8 vs 7.
  => vendor INLINES ~QString×2 + detach + the `mCatList << cat.label(...)`
  append (a 51-insn node-alloc/copy/insert block); we call them
  out-of-line (18-insn block). Categories::label/load are OUT-OF-LINE
  (categories.cpp:446/706) in BOTH — not the diff source. Source is the
  standard upstream loop; no source lever.
- C2(AppLnk const&) −80: only non-new/delete diff = QPixmap::~QPixmap
  V10 vs L1 (QMap<int,QPixmap> copy cleanup inlining). Small, cleanup.
- Vendor copy-ctor C1/C2 are BYTE-IDENTICAL size (both 0x8c0); ours differ
  (0xadc/0x870) — vendor compiler emitted C1/C2 uniformly, gcc412 did not.
### Conclusion
- The ENTIRE AppLnk cluster (~13 fn) is **compiler inlining state** — the
  SAME family as the QMap-inline chain (27d) and template-cleanup-inlining
  (27g). Source is structurally exact (incl. the decoded mOrgType double-
  read + slot-2 pixmap customizations). NO clean source lever (cleanup
  inlining is not source-writable; cosmetic edits are banned). PARKED.
- This RETIRES the "ctors may hide real diffs" concern: the per-fn
  call-multiset proof shows no non-cleanup op differs anywhere in the
  cluster. The only vendor customizations (mOrgType@48, pixmap slot 2)
  are ALREADY in our source.
### Status
- cmp unchanged: sz-diff 55, same 2042 (v-only 0, l-only 3).
### NEXT
- Quick pass: vendor-region smalls that could hide real customs
  (setFileTypeToApp −8, Np1000_restartScreenSaver +4, helpExists −4,
  loadTextCodecs −4, AlarmServer::initialize +4).
- Then QPEDecoration::paint −1620 (570-insn np1000 vendor rewrite — the
  largest remaining genuine vendor customization; full decode session).

## Round 27k: setFileTypeToApp readEntryDirect overload — REAL vendor source diff
### Method insight (key)
- The semantic-diff noise filter normalizes GOT-slot offsets (`lw t9,N(gp)`),
  so it CANNOT see a const-vs-non-const overload binding (same instruction
  shape, different slot). The CALL-MULTITSET comparison with EXACT unnamed-
  target resolution (opdis `=0x...` -> nm dynsym/symtab) catches it. Applied
  this to the vendor-region smalls.
### setFileTypeToApp −8 (global.cpp:908)
- Vendor calls `=0xa9d20` = Config::readEntryDirect **CONST** overload; ours
  called `=0xa8ed0` = **non-const**. Exact addresses (not nearest-sym).
- config.h: const overload has `deflt = QString::null` default (line 71);
  non-const has NO default (line 80, "For compatibility"). On a non-const
  `cfg` (setGroup/writeEntry force non-const): a 2-arg call ALWAYS binds
  non-const; a 1-arg call binds CONST (only viable overload). Both overloads
  are original opie (Chris Larson 2002, in the pinned window) and BOTH are
  exported by the vendor lib — so the vendor's 1-arg-form source is the only
  explanation for its const binding.
- const readEntryDirect (config.cpp:1027) is a thin wrapper:
  `return ((Config*)this)->readEntryDirect(key,deflt);` -> delegates to
  non-const. Behavior identical; vendor call chain setFileTypeToApp->const->
  non-const (2 calls), reproduced by the 1-arg form.
- FIX: `cfg.readEntryDirect(*tp, QString::null)` -> `cfg.readEntryDirect(*tp)`.
- VERIFIED (full rebuild): setFileTypeToApp now calls `=0xa9070` = CONST
  readEntryDirect, out-of-line (not inlined) — matches the vendor's call
  target + structure. Size unchanged (0x6cc); the −8 is a codegen block-
  placement coin-flip (semantic diff shows v37l6 / v1l32 reorder hunks that
  cancel). cmp unchanged: 55/2042.
- readEntryDirect is called ONLY here in the library (grep). The broader
  `readEntry(...,QString::null)` 2-arg sites (applnk ctors, qpeapplication
  read_widget_rect [static, not in cmp], tzselect:115) are in already-classified
  or non-cmp functions; tzselect:119 already uses the 1-arg form. Not chased.
### AlarmServer::initialize −4 — PARKED (runtime-fill artifact)
- Named-call set IDENTICAL (QFile/QDataStream/QGList::append/etc). Vendor's
  applicationFileName call goes through a ZERO-filled GOT slot (`=0x0`, the
  known runtime-fill blocker) so it's unnamed; `=0xe0000` is a mis-resolved
  data ref (0xe0000 is mid-epilogue, not a symbol). local calls appFileName
  (0x41b70) + setNearestTimerEvent (0xdaf6c), both exact. Not a source diff.
### Other smalls re-confirmed codegen (call-multiset identical ex new/del)
- Np1000_restartScreenSaver +4, helpExists +4, loadTextCodecs −4: only
  data-addr resolution noise; named calls identical. PARKED.
### Status
- cmp: 55/2042 (unchanged). Source fix applied + rebuilt + verified.
### NEXT
- QPEDecoration::paint −1620 (vendor 0x81a74/0xb30=2864 vs ours 0x7f90c/
  0x4dc=1244 — the largest genuine vendor rewrite; np1000 title_bar_bg/
  logo + NMTBI strip). Full decode session.

## Round 27l: QPEDecoration::paint −1620 FULL DECODE (np1000 title render) + region triage
### region −1320 — CONFIRMED PARKED (codegen)
- Call-multiset (vendor 0x84654/0x3518 vs ours 0x84344/0x2ff0) IDENTICAL
  except resolution noise (nearest-sym '?' mislabels + data addrs). The
  −1320 is block-placement/inlining variance accumulated in a 13.5 KB fn.
  No genuine rewrite. PARKED (confirms the earlier note).
### paint −1620 — GENUINE vendor rewrite (the LAST big libqpe one)
- vendor 0x81a74/0xb30=2864 (713 insns) vs ours 0x7f90c/0x4dc=1244 (308).
  Ours is still VANILLA paint(). Vendor ADDED the np1000 title-bar render.
- Ordered call sequence (73 calls) decoded; structure:
  1. QPalette palette; (local uses widget->palette().active(); vendor builds
     a local QPalette — QPaletteC1Ev/D1Ev present in BOTH).
  2. nm = np1000_titleButtons(widget)  [@0x7c6a0, the 0x80000-anchor+addiu
     far-call form]; if (nm) s1 = NMTitleButtonsInterface-helper(nm) [@0x13e248].
  3. **title-bar background image**: path = QPEApplication::qpeDir() [@0x8d068]
     + QString::fromLatin1("pics/np1000/system/title/title_bar_bg.png", -1)
     [string @0x180400, READABLE]. QImage img(path, 0) [QImage(QString,char*)].
  4. QPixmap pm; pm.convertFromImage( img.smoothScale(320, ?), 0 )  [a2=320
     =li a2,320; target width]. ~QImage temp.
  5. **2nd QPainter on the pixmap**: QPainter p2(&pm) [QPainter(QPaintDevice*)].
     NMTBI button strip: a 15-case switch on s1 (slti s1,2..s1,15) dispatching
     vtable-slot-18 (`lw t9,72(v0)`) virtual calls with a1=p2, a2=widget,
     a3 = button IDs 101,102,16,11,... (NMTitleButtonsInterface::drawButton
     family). p2.end().  [DEAD at runtime: nm==0 because np1000_titleButtons'
     inherits strings are corrupted in vendor .rodata -> the blez s1 skips it,
     but the code is compiled in.]
  6. painter->drawPixmap(0, y, pm, ...) [drawPixmap(int,int,QPixmap const&,
     int,int,int,int,int); composites the bg+p2-drawn strip].
  7. flicker-clip (VANILLA, kept): oldClip=clipRegion(); setClipRegion(oldClip
     - QRegion(tbr)); ... setClipRegion(oldClip). QRegion ctor×2/op-/dtor×3.
  8. title brush/pen: QBrush(); QPen(); cg.brush(Highlight/Background);
     QPen(QColor,uint,PenStyle); setPen. (vendor does NOT call QColorGroup::
     color() — local does ×2 for the pen; vendor's pen color source differs.)
  9. **title font**: vendor replaces `QFont f(QApplication::font()); f.setWeight
     (Bold)` with QFont("noah", 16, 50, FALSE) [QFont(QString,int,int,bool);
     family string @0x18042C = "noah", READABLE; a2=16 pointSize, a3=50=
     QFont::Normal] + setWeight(...). Vendor does NOT call QApplication::font()
     (local does). setFont(f).
  10. drawArea(TitleText) [vanilla tail, virtual via wdiface].
  11. Cleanups: ~QPainter(p2), ~QPixmap, ~QImage, QStringData::deleteSelf ×5,
      ~QPalette.
- NMTitleButtonsInterface IS in-tree (library/nmtitlebuttonsinterface.h):
  drawButton(WDI*,Button,QPainter*,WD*,x,y,w,h,state), GetCustomButtons(),
  SetCustomButtons(uint), GetButtonImage/Src/Width/IntervalWidth/Tip,
  ButtonClicked; members dwCustomButtons/bHasTitle/isTaskBarVisible. Already
  used in qpedecoration_qws.cpp (np1000_titleButtons @203, qwsEventFilter).
### Strings: BOTH READABLE (no corruption for these)
- "pics/np1000/system/title/title_bar_bg.png" @0x180400.
- "noah" @0x18042C (font family).
### Reconstruction assessment
- FEASIBLE (NMTBI iface in-tree, strings readable, flow decoded) but LARGE:
  ~570 insns = image pipeline + 2nd QPainter + the 15-case NMTBI virtual-
  dispatch switch (dead-at-runtime but compiled) + drawPixmap + noah font +
  the pen-color source change. Byte-exact also needs the NMTBI switch's exact
  button-ID/dispatch order + smoothScale height arg + drawPixmap params.
- DEFERRED as a focused session (rushed 570-insn render reconstruction is
  high-risk). This decode is the spec for it.
### Status
- cmp unchanged 55/2042. region confirmed parked. paint = last big genuine
  libqpe rewrite; everything else ≥12 is parked inlining/codegen.
### NEXT (priority)
- paint() source reconstruction from this decode (image pipeline + NMTBI strip
  + noah font), then rebuild+diff. OR pivot to bin/qpe round (640532 B,
  1591 dynsym, unprocessed) if paint is judged too large for the value.

## Round 27m: paint decode refinement (params + blockers pinned)
- Register map (vendor paint): s3=this(a0), s6=painter(a1), s4=widget(a2).
  (member fn: a0=this, a1=painter, a2=widget — s4 is the WIDGET, used for
  np1000_titleButtons(widget) @7c6a0 and the NMTBI dispatch a2.)
- Prologue: builds a LOCAL QPalette @sp+140 (vendor does NOT use
  widget->palette().active() directly like vanilla — QPaletteC1Ev/D1Ev);
  a global deref + null-check (slot 0x1ce4b4) then two virtual calls
  (this->vtable[11] @81b3c with a1=widget; a vtable[5] call @81b6c a1=0
  whose int result is stored @424(sp) = the smoothScale HEIGHT metric).
- smoothScale args: a0=sret(sp+60 scaled QImage), a1=this=QImage(sp+72),
  a2=320 (li a2,320 = WIDTH), a3=424(sp) = the vtable[5] metric (HEIGHT).
  So img.smoothScale(320, titleHeightMetric).
- NMTBI helper @0x13e248 = a tiny NMTitleButtonsInterface method (immediately
  precedes GetButtonWidth@0x13e254; `jr ra` stub-class accessor) returning the
  int `s1` the 15-case switch keys on (slti s1,2..s1,15; per-case virtual
  this->vtable[18] (`lw t9,72(v0)`) with a1=&p2, a2=widget, a3=button ID
  101,102,16,11,...). NMTitleButtonsInterface::GetCustomButtons() const
  returns dwCustomButtons (the mask) — the helper is likely GetCustomButtons
  or a width/interval accessor feeding the per-button drawButton dispatch.
- drawPixmap (call 24): a0=s6=painter, a1=0 (x), a2=s0=negu(424-sp metric)
  (y = -titleHeight), a3=432(sp)=pixmap, + stack args (-1,-1,0,0) = the
  drawPixmap(int x,int y,const QPixmap&,int,int,int,int,int) 7-arg form
  (x2/y2/w/h on stack). Composites bg+strip at (0, -titleHeight).
- ZERO-SLOT analysis: the `=0x0` slots (−25212(gp)=0x1ce4b4) are the IMPORTED
  QString::shared_null (UNDEF dynsym, filled at runtime by the Ingenic
  mechanism — the known unresolved blocker). Used ONLY in the QString deref
  cleanup (`lw v1,slot; lw v0,0(v1); beq a0,v0` = the `d==shared_null` check
  before deleteSelf). Does NOT block the core render logic — cleanup is
  automatic from source temps. Prologue global deref also via this slot class.
- Reconstruction feasibility: core render (image pipeline + noah font +
  drawPixmap) is fully decoded + strings readable. The 15-case NMTBI switch
  + prologue QPalette/metric are the intricate parts (dead-at-runtime NMTBI,
  zero-slot cleanup). Byte-exact ALSO gated by codegen-state variance (the
  parked family). Best done as a focused build-and-diff session.
### Status
- cmp unchanged 55/2042. paint spec now complete (27l+27m). No source change.
### NEXT
- paint() source reconstruction (focused build-and-diff session), OR pivot to
  bin/qpe round. libqpe otherwise converged (everything ≥12 parked).

## Round 27n: parked-family call-multiset sweep — NO hidden real diffs
- Method: batch call-multiset comparison (ex operator new/delete, ignoring
  data-addr `?`-suffixed resolution noise) across EVERY parked size-diff fn
  in cmp-libqpe.txt, EXCLUDING the already-decoded families (AppLnk cluster
  27j, paint/region 27l, QMap-chain Contact/loadFile/insert 27d).
- Result: **0 flagged** — all ~40 remaining parked fns have IDENTICAL call
  multisets. They are confirmed codegen/inlining variance, NOT hidden source
  diffs. The exact-name resolution (not nearest-sym) catches const/non-const
  overload bindings like setFileTypeToApp's; none remain.
- Conclusion: setFileTypeToApp (27k) was the LAST hidden real diff detectable
  by call-multiset. libqpe is converged EXCEPT paint −1620 (the last genuine
  vendor rewrite, fully decoded 27l/27m, reconstruction deferred). Everything
  else ≥8 is parked codegen-state (source structurally exact).
- This strengthens the parked classification with systematic evidence and
  bounds the remaining libqpe work to the paint reconstruction alone.
### Status
- cmp 55/2042. No source change (verification only).
### NEXT
- paint() source reconstruction (focused build-and-diff session) — the ONLY
  remaining libqpe convergence work. OR pivot to bin/qpe round.

## Round 27o: paint() RECONSTRUCTION STARTED — −1620 → −672 (first draft)
- Reconstructed QPEDecoration::paint() np1000 title-bar render from the
  27l/27m decode. FIRST DRAFT captures:
  * title-bar background image: qpeDir() + "pics/np1000/system/title/
    title_bar_bg.png" -> QImage(path,0) -> smoothScale(320, titleHeight)
    -> QPixmap::convertFromImage(scaled, 0).
  * 2nd QPainter on the pixmap + NMTBI strip: np1000PaintButton(&p2,
    widget, (Region)(100+k), 0) for k=1..min(npbuttons,15) (ExtraA..ExtraO
    = regions 101..115), npbuttons = np1000_titleButtons(widget)->
    GetCustomButtons().
  * painter->drawPixmap(0, rect.top()-titleHeight, bgpm)  [7-arg form;
    3-arg call compiles identically — sx/sy/sw/sh defaults 0,0,-1,-1].
  * title font: QFont("noah", 16, QFont::Normal, FALSE) + setWeight(Bold)
    (replaces vanilla QApplication::font()); string @0x18042C = "noah".
- RESULT: paint −1620 -> −672 (948 bytes, 59% of the gap). cmp 55/2042.
- VTABLE INDEXING FIX (key): the code loads `lw t9,OFF(v0)` with
  v0 = *this = vptr = _ZTV+8 (points at the FIRST method; offset-to-top
  and typeinfo are at vptr[-2]/[-1]). So strip `lw t9,72(v0)` -> _ZTV+80
  = np1000PaintButton (confirmed via reloc: _ZN13QPEDecoration
  17np1000PaintButtonEP8QPainterPK7QWidgetN13QWSDecoration6RegionEi).
  Tail `lw t9,80(v0)` -> _ZTV+88 = paintWindowIcon(painter,widget,
  titleHeight); `lw t9,36(v0)` -> _ZTV+44 = paintButton(painter,widget,
  region,state). (Earlier 27l/27m "vtable[18]/[9]" labels were off by the
  +8 vptr base — corrected here.)
- Region enum (qwsdecoration_qws.h): None=0..BottomRight=10, Close=11,
  Minimize=12, Maximize=13, Normalize=14, Menu=15, UserDefined=100.
  So ExtraA..ExtraO = 101..115, ExtraOK = 116. Region 16 (also in the
  strip) is np1000-custom (not in the base enum).
- REMAINING −672 (next refinement):
  * vendor strip is a SCATTERED 15-case cascade (V[571:700]=129 insns,
    case bodies at 0x82344-0x82558 branch-back) vs my compact loop
    (~24 insns) — need the source shape that compiles to the cascade
    (15 explicit `if (npbuttons>=k)` ifs? a switch?), plus strip regions
    11 (Close) + 16.
  * tail calls NOT yet added: paintWindowIcon(painter,widget,titleHeight),
    paintButton(painter,widget,Minimize=12,0), paintButton(...,ExtraOK=
    116,0) — vendor tail replaces the vanilla paintButton(Help) with these.
  * image-pipeline detail V[140:159] (19 insns) — smoothScale/convertFrom
    Image arg setup differs.
  * pen color: vendor uses QPen(QColor-from-global,0,SolidLine) not
    cg.color() (zero-slot global); + a local QPalette in the prologue.
- Build clean (no new warnings; npbuttons now used). Full rebuild + cmp.
### Status
- cmp 55/2042. paint −672 (was −1620). Source committed.
### NEXT
- Refine paint(): match the strip cascade structure + add tail calls
  (paintWindowIcon/paintButton 12/116) + pen-color/QPalette + image detail.

## Round 27p: paint reconstruction continued — −672 → −552
- Added the vendor TAIL (replaces vanilla paintButton(Help)):
    paintWindowIcon( painter, widget, titleHeight );   // _ZTV+88
    paintButton( painter, widget, Minimize, 0 );        // _ZTV+44, region 12
    paintButton( painter, widget, (QWSDecoration::Region)ExtraOK, 0 ); // 116
- Added Help + Close to the NMTBI strip (after the ExtraA..ExtraO loop):
    np1000PaintButton(&p2, widget, (Region)Help, 0);   // region 16
    np1000PaintButton(&p2, widget, Close, 0);          // region 11
  These are UNCONDITIONAL — the vendor's npbuttons-gated cascade falls
  through to them for any npbuttons (blez s1 only skips the Extra* loop).
- KEY: Help = QPEDecoration::QPERegion 16 (= LastRegion+1, LastRegion=
  Menu=15). So the vanilla paintButton(Help) is REPLACED: Help(16) is now
  painted in the STRIP via np1000PaintButton (on the bg pixmap p2), and
  the tail paints Minimize(12)+ExtraOK(116) on the main painter.
- vtable slots RESOLVED (code indexes from *this=vptr=_ZTV+8):
    lw t9,36(v0) -> _ZTV+44 = paintButton
    lw t9,72(v0) -> _ZTV+80 = np1000PaintButton  (the strip)
    lw t9,80(v0) -> _ZTV+88 = paintWindowIcon
- QPEDecoration::QPERegion (qpedecoration_qws.h:67): Help=LastRegion+1=16,
  ExtraA=UserDefined+1=101 .. ExtraO=UserDefined+15=115, ExtraOK=116.
- RESULT: paint −1620 -> −552 (1068 bytes, 66% of the gap). cmp 55/2042.
  Full rebuild, clean (no new warnings).
- REMAINING −552:
  * strip cascade: vendor gcc peeled/unrolled the Extra* loop into a
    SCATTERED 15-case cascade (case bodies 0x82344-0x82558 branch-back,
    V[571:700]=129 insns) vs our compact loop (~24) — likely codegen-state
    variance (loop source, different unrolling), the parked family; not
    obviously source-matchable.
  * title block: vendor gates brush/pen on wd.flags&Active (bit 2) + uses
    a local QPalette + drawArea values (0 / 2) + pen color from a
    zero-slot global QColor (NOT cg.color()) — needs the Area enum + the
    zero-slot global resolved.
  * image-pipeline detail V[140:159] (smoothScale/convertFromImage setup).
### Status
- cmp 55/2042. paint −552 (was −1620 at 27l). Source committed.
### NEXT
- paint title-block restructure (QPalette + pen-color global + drawArea
  values + gating) — needs Area enum + zero-slot global ID. Strip cascade
  likely parked (codegen variance).

## Round 27q: paint title-block restructure ATTEMPTED — empirically WORSE, reverted
- Decoded the vendor title block: exactly **2 drawArea calls** (Border=0
  @0x81fc0, TitleText=2 @0x82198 — **skips drawArea(Title=1)**), and
  vtable[11] = QWSDefaultDecoration::getTitleWidth with a **DEAD result**
  (overwritten @0x81b5c before use) → the vanilla `if (titleWidth > 0)`
  gate is GONE. Area enum {Border=0,Title=1,TitleText=2}.
- EXPERIMENTS (both REVERTED — empirical, not matching the decode):
  * remove gate + drawArea(Title): −552 → −612 (WORSE).
  * remove drawArea(Title) only (keep gate): −552 → −596 (WORSE).
- WHY partial removals lose: the vendor's title block ALSO changes the pen
  to a fixed global QColor via QPen(color,0,SolidLine) (a ZERO-SLOT global —
  the runtime-fill blocker) + builds a local QPalette. Removing only
  gate/Title (while keeping cg.color() pen) shrinks our block PAST the
  vendor's (whose pen/QPalette add code back) — net moves away. Can't
  complete the vendor title block without the zero-slot pen-color global.
- CONCLUSION: −552 (vanilla-ish title block: gate + Border/Title/TitleText +
  cg.color pen) is empirically closest. The title block is BLOCKED on the
  zero-slot pen-color global; left at −552.
- Strip cascade (~420 B, the biggest remaining chunk): vendor gcc peeled /
  unrolled the Extra* loop into a scattered 15-case cascade (case bodies
  0x82344-0x82558) vs our compact loop — codegen-state variance (the parked
  family); not source-matchable without the exact unroll trigger.
### paint status
> **[SUPERSEDED by 27v/27w]** The "zero-slot BLOCKED" pen-color was
> **Qt::white** (statically resolvable by source identity — 27v); the
> "strip cascade codegen variance" was **15 explicit gated calls**
> (source-matchable — 27w). paint converged −552 → +48, structurally exact.
> The 27q experiments above removed drawArea(Title) WITHOUT the white-pen
> fix (hence WORSE −596/−612); 27v did BOTH together → convergence.
- −1620 (27l) → −552 (27p): 66% of the gap closed. Committed. Remaining
  −552 = strip cascade (codegen variance) + title-block pen-color (zero-slot
  BLOCKED) + image-pipeline detail. libqpe otherwise converged.
### NEXT
- libqpe is effectively done except paint's blocked/variance residuals.
  Pivot to bin/qpe round (640532 B, 1591 dynsym) OR attempt the zero-slot
  pen-color global resolution (dynamic/qemu) to finish the title block.

## Round 27r: zero-slot runtime-fill mechanism — INVESTIGATED, stays blocked

> **⚠ SUPERSEDED — see round 27v; this round's KEY conclusion is WRONG.**
> The pen-color slot is **0x1CCDBC**, NOT 0x1CCEBC (27r's gp was off by
> 0x100; the "0x15c930 = QPalette::setColor stub dereferenced as a QColor"
> anomaly was an artifact and dissolves). The global is **Qt::white**
> (`_ZN2Qt5whiteE` — a `QColor&` static member of class Qt, accessed via
> the toolchain's imported-reference GOT double-indirection `lw v0,GOT[ref];
> lw a1,0(v0)`). It IS statically resolvable — by SOURCE IDENTITY (vendor
> ImageEdit::setPixmap `buffer.fill(white)` loads the SAME slot; our build
> already reproduces the pattern, 0x78958 v vendor 0x78818) — **NOT blocked,
> NO qemu/dynamic analysis needed.** The "runtime-fill by the device's
> loader" is a toolchain imported-data detail irrelevant to codegen/byte-
> identity. paint title block CONVERGED in 27v; strip cascade resolved 27w.
> (The .got-zero-relocs + imported-data-placeholder facts below remain
> correct; only "NOT statically resolvable / stays blocked / needs qemu"
> is superseded.)

### The mechanism (decoded)
- .got has ZERO relocations in BOTH vendor and our rebuild. The 5728
  R_MIPS_REL32 relocs span .data.rel.ro + .data only (vendor 0x1c5004-
  0x1cc72c; ours ends 0x1cb93c, just before .got 0x1cb950). PLTGOT=0x1cc740.
- Ingenic STUB mechanism (.MIPS.stubs 0x159fb0+0x3130): each stub is
    lw t9,-32752(gp)   ; t9 = PLTGOT[0] resolver (_dl_runtime_resolve)
    move t7,ra
    jalr t9            ; call resolver
    li t8,<dynsym_idx> ; symbol index in the delay slot
  -> lazy function resolution. The resolver fills the GOT slot + jumps.
- Imported DATA symbols (e.g. QString::shared_null, UNDEF in both libs)
  have GOT slots that are statically 0 (e.g. 0x1CE4B4=0) with NO reloc —
  filled at RUNTIME by the device's loader (the unresolved mechanism).
### paint pen-color specifically
- The title-block pen is QPen([GOT[0x1CCEBC]], 0, SolidLine). GOT[0x1CCEBC]
  statically = 0x15c930 = the lazy stub for QPalette::setColor (symidx 1006)
  — a FUNCTION stub in a slot the code dereferences as a QColor. So the
  pen-color global is runtime-filled by the loader (static value is a
  placeholder); NOT statically resolvable. (ANOMALY: opdis.py reports this
  slot `=0x0` while a raw read gives 0x15c930 — opdis slot-read bug to
  revisit; the raw hexdump is authoritative.)
- Conclusion: the title block's pen-color (and the local QPalette) need the
  runtime-filled global — only resolvable via dynamic analysis (qemu run of
  the vendor lib + read the filled slot) or by guessing the np1000 title
  color. Title block stays BLOCKED; paint stays −552.
### Strategic decision
- libqpe is effectively converged: 55 sz-diff / 2042 same; the only genuine
  rewrite left (paint) is −552 with its remainder BLOCKED (zero-slot pen
  color) or codegen-variance (strip cascade ~420B). Everything else ≥8 is
  parked inlining/codegen (27n sweep: 0 hidden real diffs).
- PIVOT to the bin/qpe round (main executable, 640532 B, 1591 dynsym,
  unprocessed) — the natural next phase ("bin/qpe after libqpe converges"),
  with clearer convergence potential than the blocked paint tail.
### Status
- cmp 55/2042. paint −552 (committed 27p). No source change this round.
### NEXT
- bin/qpe round: symbol/dynsym survey, vendor-customization triage (it
  imports Global::Np1000_mmc_fat_check — np1000 lineage confirmed).

## Round 27s: bin/qpe round — FEASIBILITY ASSESSMENT (scoping)
### Vendor qpe profile (QtPalmtop/bin/qpe, 640532 B, stripped, 1591 dynsym)
- NEEDED: libqpe.so.1, libopiecore2.so.1, libnmturnon.so.1, libpthread,
  libnmdesktopbase.so.1, libnm.so.1, librecorder.so.1, libfreetype.so.6,
  libmadplayer.so, libqte.so.2, + libstdc++/libm/libgcc_s/libc/libdl.
- 465 T / 212 W / 51 V / 35 B defined. main @0x457390.
- Built from core/launcher (server.pro, TARGET=qpe, LIBS
  -lqpe -lopiecore2 -lopieui2 -lopiesecurity2 -lqrsync + calibrate.cpp +
  mediummount/mediumwidget.cc).
### In-tree vs vendor-only
- IN-TREE (core/launcher, upstream + a few): main.cpp has main/
  initApplication/initEnvironment/create_pidfile/remove_pidfile/
  handle_sigterm; appicons.cpp has the FlatButton class (QLabel subclass).
- VENDOR-ONLY np1000 qpe mods — ABSENT from the entire tree (grep 0 hits
  in core/launcher): displayLogo(int), np1000_init_mount_usb_mmc(),
  ServerApplication::reloadNp1000_light(). The vendor's qpe carries these
  as T symbols; the pinned core/launcher is UPSTREAM (no np1000 launcher
  mods). (Note: Global::Np1000_mmc_fat_check / setDefaultBlueStormStyle /
  OpenLEDLight* ARE in-tree libqpe/global.cpp; GenuineIntel::
  setNp1000Brightness/Contrast ARE in-tree libopiecore2 — those are the
  lib-side np1000 mods already reconstructed. The qpe-side launcher np1000
  mods are NOT.)
- VENDOR-ONLY nm* deps: qpe imports NMMessageDialog::* +
  NMTurnonDisplay::* (from libnmturnon/libnmdesktopbase/libnm — vendor
  binaries in rootfs, NO source, NO headers anywhere in-tree or sibling
  rootfs). server.pro does NOT link them — the vendor added the nm* link
  + nm* calls (vendor server.pro/launcher mods).
### Feasibility verdict
- bin/qpe is a MAJOR new front, materially harder than libqpe:
  1. Must RE the vendor's core/launcher np1000 mods (displayLogo,
     np1000_init_mount_usb_mmc, reloadNp1000_light, nm* integration) from
     the stripped qpe binary — none of the source is in-tree.
  2. Must reconstruct the vendor-only nm* HEADERS (NMMessageDialog/
     NMTurnonDisplay declarations) from qpe's import signatures to compile
     the nm* integration.
  3. nm* LIBS are vendor binaries (linkable, but not rebuildable).
  4. qpe reproduction is downstream of libqpe/libopiecore2 fidelity anyway.
- Not a quick win. Scoped as a dedicated multi-session effort IF pursued;
  the libqpe goal itself is effectively converged (27r).
### Status
- No source change. cmp 55/2042. Documented for planning.
### NEXT (decision point)
- Either: (a) dedicated bin/qpe RE session (build upstream qpe baseline,
  RE the np1000 launcher mods + nm* headers), or (b) libqpe is done —
  revisit paint's blocked title-block only if the zero-slot mechanism is
  resolved dynamically (qemu). Awaiting direction / will proceed on (a)
  as the larger-value frontier.

## Round 27t: bin/qpe baseline build BLOCKED — core/launcher snapshot inconsistent
- Attempted the upstream-qpe baseline build (make -C core/launcher
  PLATFORM=x86-linux; the qmake Makefile targets ../../bin/qpe, links
  -lqpe -lopiecore2 -lopieui2 -lopiesecurity2 -lqrsync -lqte — all built).
- BUILD ERROR: server.cpp:334 `transferServer->authorizeConnections()` —
  'class TransferServer' has no member 'authorizeConnections'.
- ROOT CAUSE: the pinned core/launcher snapshot is INTERNALLY
  INCONSISTENT. transferserver.h:28-37 declares TransferServer with only
  {ctor, ~dtor, newConnection(int)} — NO authorizeConnections. Yet
  transferserver.cpp:64 DEFINES `void TransferServer::authorizeConnections()`
  and server.cpp:334 CALLS it (and qcopbridge has its own authorize-
  Connections, fine). A member defined+called but never declared cannot
  compile — so transferserver.cpp would fail too. The pinned window
  [589bf9e74,73ee07a3d) caught an inconsistent state (or the .h decl is a
  vendor mod absent from our snapshot).
- IMPLICATION: the qpe baseline can't build until the snapshot is made
  consistent (add the missing `void authorizeConnections();` decl to
  transferserver.h, or source a consistent core/launcher). Whether that
  decl is upstream-lost or a vendor mod is unresolved — and there may be
  further inconsistencies behind it.
### bin/qpe status (scoped, 27s + 27t)
- MAJOR new front: (1) fix/resolve the core/launcher snapshot inconsistency,
  (2) build the baseline qpe, (3) RE the vendor-only np1000 launcher mods
  (displayLogo, np1000_init_mount_usb_mmc, reloadNp1000_light — absent
  from-tree), (4) reconstruct vendor-only nm* headers (NMMessageDialog/
  NMTurnonDisplay) from qpe import signatures, (5) link vendor nm* binaries.
- Not started beyond scoping. libqpe (the stated goal) remains effectively
  converged (27r): paint −552 is the only genuine residual, its tail
  blocked on the zero-slot runtime-fill mechanism.
### Decision point for next session
- bin/qpe is a large, multi-session RE effort beginning with resolving the
  core/launcher snapshot consistency. libqpe is done barring dynamic
  (qemu) resolution of the zero-slot pen-color global.

## Round 27u: bin/qpe snapshot inconsistency CONFIRMED DEEP — feasibility verdict
- transferserver.h is a substantially OLDER version than transferserver.cpp:
  * TransferServer class (h:28-37) declares only {ctor, ~dtor, newConnection(int)}.
    The .cpp/.server.cpp need: `connections` (QList<ServerPI> member),
    `authorizeConnections()`, `connectionClosed(ServerPI*)` SIGNAL,
    `closed(ServerPI*)` SLOT — ALL absent from the .h.
  * ServerPI class (h:127-179) has read/send/process/connectionClosed()/
    dtp*/checkRead-WriteFile/etc. but NOT `verifyAuthorised()` (called at
    transferserver.cpp:68). Absent.
- So the pinned core/launcher is internally inconsistent (h older than cpp) —
  it cannot compile as-is. Making the baseline build requires SPECULATIVELY
  reconstructing transferserver.h (multiple members + signals + slots) from
  the .cpp usage, and there may be further inconsistent files behind it.
- VERDICT: bin/qpe is a MAJOR, BLOCKED front. Path to any reproduction:
  (1) reconstruct/repair the broken core/launcher snapshot (speculative,
  extensive, uncertain), (2) build the upstream baseline, (3) RE the
  vendor-only np1000 launcher mods (displayLogo, np1000_init_mount_usb_mmc,
  reloadNp1000_light — absent from-tree), (4) reconstruct vendor-only nm*
  headers (NMMessageDialog/NMTurnonDisplay) from qpe import signatures,
  (5) link the vendor nm* binaries. Each is substantial; (1) is a risky
  guess at the vendor's exact transferserver.h.
- libqpe (the stated goal) remains effectively CONVERGED (27r): paint −552
  is the only genuine residual, its tail blocked on the zero-slot runtime-
  fill mechanism (dynamic/qemu-only) + strip-cascade codegen variance.
### Checkpoint
- libqpe: done barring dynamic zero-slot resolution. bin/qpe: scoped,
  blocked on a broken snapshot + vendor-only deps; a dedicated multi-session
  effort starting with speculative snapshot repair. No source change 27s-27u.

## Round 27v: paint title-block pen-color RESOLVED — the "zero-slot" was Qt::white
### 27r correction: the slot-address "anomaly" was a gp arithmetic error
- 27r claimed the pen slot = 0x1CCEBC (=0x15c930, "QPalette::setColor stub
  dereferenced as a QColor — ANOMALY, needs qemu"). WRONG: 27r's gp was off
  by 0x100. Authoritative: raw word @0x82058 = 0x8f82868c → lw v0,
  −31092(gp), gp=0x1D4730 (verified: all ~60 t9 call-slots in paint resolve
  cleanly into .MIPS.stubs) → slot = **0x1CCDBC = a clean ZERO slot**. The
  "function-stub-as-QColor" anomaly was an artifact and dissolves.
### Mechanism decoded statically (no qemu needed — 27r's blocker retired)
- Slot 0x1ccdbc: read from 9 functions (paint 0x82058, ImageEdit::setPixmap
  0x78818, DayItemMonth::setType 0x65678, QPEStyle::drawPopupMenuItem
  0x9f550/0x9fc94, LightStyle::drawPopupMenuItem 0xa4660/0xa4dd0, +2 style
  fns 0x145378/0x146edc), WRITTEN by none (no sw w/ imm 0x868c in .text).
- .got has ZERO relocs (relocs span 0x0..0x1cc72c; .data ends exactly at
  .got 0x1cc740). The static-0 is the toolchain's IMPORTED-DATA placeholder
  — the "device loader fills it" story (27r) was never needed for
  codegen/byte-identity.
- IDENTITY PROOF (process of elimination): vendor ImageEdit::setPixmap's
  only color reference is `buffer.fill(white)` (imageedit.cpp:81) and it
  loads THE SAME slot (imm 0x868c @ same gp). Both libs import
  _ZN2Qt5whiteE / _ZN2Qt5blackE (nm -D; no unmangled global white exists).
  Qt::white = `QT_STATIC_CONST QColor & white` — a QColor& STATIC MEMBER of
  class Qt (qnamespace.h:48-55, Qt is a CLASS in 2.3.10) → reference
  member → the toolchain's GOT DOUBLE-INDIRECTION (lw v0,GOT[ref];
  lw a1,0(v0)). OUR build reproduces the identical pattern for the same
  source: vendor setPixmap 0x78818 vs ours 0x78958 (byte-shape identical,
  imm −31092 vs −31096 = 4B got-index shift).
- Vendor setPixmap prologue = our exact PIC model (lui/addiu/addu gp,gp,t9;
  per-fn base chosen so base+funcaddr = the lib gp: vendor 0x1D4730,
  ours 0x1D38F0 new build).
### paint title block — full vendor decode (0x8201c-0x821a0)
- Stub→symbol via `li t8,<idx>` + dynsym: QColorGroup::brush called with
  a1=**12** (active, 0x8202c) / **10** (else, 0x82340). qpalette.h:70
  ColorRole { Foreground,Button,Light,Midlight,Dark,Mid,Text,BrightText,
  ButtonText,Base,Background,Shadow,**Highlight=12**,**Background=10**,
  HighlightedText } → the vendor's immediates ARE Highlight/Background —
  UNCHANGED from vanilla. QBrush is 4B (1 data ptr) → returned in v0, no
  hidden ptr; a0=cg, a1=role confirmed.
- QPen(white,0,SolidLine) = `titlePen = Qt::white` via the implicit
  converting ctor (qpen.h:53: width=0, style=SolidLine defaults) — temp
  QPen@sp+48 + operator= + ~QPen (0x82058-0x820a0). Same for BOTH branches
  (gcc merged the identical assignments into one post-if/else block).
- Then: QPainter::setPen(titlePen) 0x820b4; QString "noah" (rodata+1068 =
  0x18042C, verified bytes) @sp+44; QFont::QFont(QString,int,int,bool)
  ("noah",16,**50=QFont::Normal**, FALSE via `sw zero,16(sp)` — 5th arg on
  stack per o32) @sp+88; QFont::setWeight(**75=Bold**) 0x82150;
  QPainter::setFont 0x82168; drawArea(TitleText=2) 0x82198.
- **drawArea calls in vendor paint: EXACTLY TWO** (vtable slot 24 =
  `lw t9,24(v0)`): Border (0x81fc0, a1=0) + TitleText (0x82198, a1=2).
  **NO drawArea(Title)** — the image pipeline replaces the title area.
  Our source had the vanilla drawArea(Title) → removed.
- Tail re-confirmed: paintWindowIcon (vtable+80) + paintButton(12=Minimize)
  + paintButton(116=ExtraOK), state=0 via sw zero,16(sp).
### Source change (qpedecoration_qws.cpp, paint title block)
- `titlePen = cg.color(HighlightedText/Text)` → `titlePen = Qt::white`
  (both branches; gcc merges → single QPen(white) block, matching vendor).
- REMOVED `wdiface->drawArea( Title, painter, &wd )`.
### Result
- paint 2312 → 2224 B (vendor 2864). Title block STRUCTURALLY CONVERGED:
  semantic diff (correct gp 0x1D38F0) shows matching symbol annotations
  (brush/QPen ctor/setPen/QBrush ctor) in the title region; residual hunks
  there = frame-offset (sp+148v152, sp+44v40), regalloc (s5/s6/s7 vs
  s0/s2/s5), 4B got-index imms (−31092v−31096), scheduler nops — all
  codegen-state artifacts. cmp unchanged 55/2042 (paint already in sz-diff).
- Remaining paint residual ≈ strip cascade (vendor's scattered 15-case
  unrolled np1000PaintButton cascade w/ per-iter slti gates vs our compact
  loop) + the frame-size delta (488v480) cascade + regalloc/scheduling.
  NEXT hypothesis for the cascade: vendor loop had a CONSTANT trip count
  (for k=1..15 with inner `if (k<=npbuttons)`) → gcc fully unrolled; ours
  (`k<=npbuttons && k<=15`, data-dependent trip) didn't. Testable.
### Tooling notes
- readelf in mipseltools-gcc412-lnx26 is OLD: no --dyn-syms (use nm -D).
- gp derivation CONFIRMED: gp = lui_imm+addiu_imm+funcaddr (t9 = callee
  addr at entry); per-fn bases differ so that base+funcaddr = lib gp
  (ours: paint 0x153FE4+0x7F90C = setPixmap 0x15B00C+0x788E4 = 0x1D38F0).

## Round 27w: paint strip cascade RESOLVED — explicit gated calls, NOT codegen variance
### The 27r/27o "codegen-state variance" verdict is FALSIFIED
- The vendor's scattered 15-case np1000PaintButton cascade was blamed on
  "vendor gcc unrolled the loop." WRONG — it's a SOURCE-FORM difference.
- Vendor cascade decode (0x81d88-0x81e48 + cold blocks 0x82344-0x8253c):
  k=1 `blez s1` gate + inline call (region 101); k=2 `slti v0,s1,2`/`bnez`
  + inline call (102); k=3-15 `slti v0,s1,K`/`beqz` → scattered cold call
  blocks (regions 103-115); gate CHAIN in the main flow with `move a0,s3`
  between gates. 17 np1000PaintButton call sites total (15 strip + Help16
  + Close11), 2 paintButton sites (Minimize12 + ExtraOK116).
### gcc 4.1.2 -O2 does NOT unroll the loop (tested BOTH forms)
- Standalone test (mipsel-linux-gcc -O2 -fPIC): a constant-trip loop
  `for(k=1;k<=15;k++) if(k<=n) w->f(k,100+k)` compiles to a ROTATED loop
  (runtime region `addiu a3,k,100`, slt bound, call in a cold block) —
  NOT unrolled. Same in the real library (+12B only, 1 call site).
- The 15 EXPLICIT `if (n>=K) w->f(K,100+K)` calls compile to EXACTLY the
  vendor structure: `blez`(k=1) / `slti+bnez`(k=2) / `slti K`+`beqz`→block
  (k=3-15) chain + scattered blocks. The .s `slt $r,$r,imm` assembles to
  `slti` (0x2a......) = the vendor's exact gate encoding.
### Source change (qpedecoration_qws.cpp paint strip)
- Replaced the loop with 15 explicit `if (npbuttons >= K)
  np1000PaintButton(&npp, widget, (QWSDecoration::Region)ExtraA..O, 0);`
  (ExtraA=101..ExtraO=115; gate npbuttons>=K).
### Result
- paint 2236 → 2912 B (vendor 2864; now +48, was −552). Instruction count
  728 vs vendor 716 (was 556 vs 716). **17 np1000PaintButton + 2
  paintButton call sites = EXACT vendor match.** Gate chains/call blocks/
  region immediates match structurally.
- cmp unchanged 55/2042 (paint still in sz-diff, now +48).
### Remaining paint residual (codegen-state + allocator, harder)
- 8B FRAME delta: vendor `addiu sp,-488` vs ours `-480` → cascades through
  EVERY sp-relative offset (~60-80 hunks: wd.flags sp+148v152, QPalette
  temp sp+140v144, spills sp+440v432, saved-regs sp+448-487 v sp+440-479).
- Register allocation: vendor s1(npbuttons)/s2(&npp)/s3(this)/s4(widget)/
  s6(painter) vs ours s2/s0/s3/s5 (+painter reloaded from stack for setPen).
- Image-pipeline region (~6 large hunks): QString/QImage temporary stack
  offsets + the shared_null(0x1CE4B4) dead-path scheduling + gp immediates
  (rodata +1024 v −2276 etc.) — allocator/state, possibly a subtle source
  detail in the npbgFile/QImage construction.
- These are the same class as the parked families (±4..−40 codegen state),
  but the 8B frame delta amplifies the hunk count. Next: investigate the
  frame delta + image-pipeline construction for a source-level cause.

### 27w addendum: frame-delta + residual-hunk investigation → CONVERGED
- Investigated the 8B frame delta + the two large local-only hunks. Both
  are **difflib alignment artifacts + gcc allocator/scheduler state**, NOT
  source diffs:
  * local-only "gate chain" hunk (L208-231) = our contiguous slti/beqz
    chain vs the vendor's chain (which intersperses `move a0,s3` — the
    scheduler's this-ptr-setup placement). Source identical (15 explicit
    calls); only a0-setup scheduling differs.
  * local-only "cleanup" hunk (L276-304) = our ~QPixmap/~QImage/
    QString-deleteSelf block vs the vendor's (matched elsewhere; difflib
    misaligned it against the vendor's 3-insn computation).
  * frame delta: vendor wd@sp+124 (frame 488) vs ours wd@sp+128 (frame
    480); widget reg s4 v s5; &npp s2 v s0; spills 440/436 v 432/428. The
    early region is the SAME structure (both default-construct `WindowData
    wd`: rect={0,0,-1,-1}, QPalette ctor @wd+16, shared_null-based caption
    @wd+20 w/ refcount++, then the windowData call) — only the allocator's
    slot/register choices differ.
- **VERDICT: no source lever. paint is structurally CONVERGED** (every
  vendor customization reproduced; residual = allocator/codegen state, the
  same parked class). **libqpe effectively DONE** (55 sz-diff all codegen-
  state; 27n-verified no real diffs). NEXT frontier = **bin/qpe** (major,
  blocked: core/launcher snapshot repair + vendor-only nm* deps — 27s-27u).

## Round 27x: bin/qpe baseline BUILDS — but the pin is the WRONG base (feasibility verdict)
### The 27t/27u "snapshot inconsistent" blocker RESOLVED — baseline builds
- The pin's core/launcher is internally INCONSISTENT (bit-rot): several .h
  files are OLDER than their .cpp (different code versions), so the tree
  cannot compile/link as-is. Repairs (all to make the IN-TREE launcher
  buildable — a baseline, NOT vendor-faithful):
  * **transferserver.h** (pin blob = e41c71180, 2002-12) is stale vs
    transferserver.cpp (pin blob a25963f86 = bcdfc79b44, 2004-04). The .h
    lacks authorizeConnections/closed(ServerPI*) slot/connections member/
    verifyAuthorised/storFileSize/recvFileSize/writeTargzBlock() 0-arg/
    retrieveFile 2-arg+4-arg overloads/connectionClosed(ServerPI*) signal,
    AND declares 3 never-defined slots (gzipTarBlock/tarExtractBlock/
    gunzipDone → moc link errors). FIX: adopted **8a4e2a265** (2007
    "sane indenting") transferserver.h — the upstream fix that adds EXACTLY
    those decls; 8a4e2a265's .cpp is whitespace-only-identical to the pin's
    (diff -w), so its .h is the historically-correct counterpart. (The
    worktree .h/.cpp are byte-identical to the PIN's — the inconsistency is
    upstream's, at the pin.)
  * **runningappbar.h** (pin = e41c71180, 2002-12, m_AppList/
    m_SelectedAppIndex/m_AppLnkSet + newQcopChannel/removedQcopChannel slots
    + AppMonitor class) is a DIFFERENT code lineage than runningappbar.cpp
    (pin a25963f86, 2004-04: uses appList/selectedAppIndex/spacing — no
    m_ prefix, NO appLnkSet member (uses ServerInterface::appLnks()),
    defines applicationLaunched/Terminated, does NOT define
    newQcopChannel/removedQcopChannel/AppMonitor). The .cpp matches the
    1.1.1.x branch lineage (cf. ca1306207 1.1.1.1 .h: appList/appLnkSet).
    No single upstream .h matches the pin .cpp (even bcdfc79b44's own .h is
    m_-prefix). FIX: reconstructed runningappbar.h mechanically to match
    the .cpp (the .cpp fully determines the interface): members
    appList/selectedAppIndex/spacing; applicationLaunched/Terminated added;
    DROPPED AppMonitor + newQcopChannel/removedQcopChannel (undefined in
    .cpp → would be moc link errors; AppMonitor referenced nowhere else).
  * **inputmethods.cpp:83** `IMToolButton::IMToolButton(...)` extra
    qualification — rejected by gcc 4.1.x. FIX: applied upstream
    **8f3ab70b6** ("g++ 4.1.1 fix", 2006-05, post-pin): dropped the
    `IMToolButton::` qualifier (semantically identical ctor).
- **Link (freetype)**: libqte.so leaves FT_* undefined (NEITHER our nor the
  vendor's libqte has freetype in NEEDED); the vendor's qpe links
  libfreetype.so.6 DIRECTLY (it's in qpe's NEEDED). FIX: copied the vendor's
  libfreetype.so.6.3.8 + symlinks (.so/.so.6/.so.6.3) into qt-2.3.10/lib
  (mirroring the vendor's Qt-lib layout) + added `-lfreetype` to server.pro
  LIBS. (qt-2.3.10/lib freetype is gitignored — no repo pollution.)
- **qmake regen GOTCHAs** (the system `qmake` is Qt 6.12.1 — it CORRUPTS the
  Makefile with Qt6 INCPATH/moc): the correct qmake is **opie-vendor/qmake/
  qmake** (1.07a), invoked as the build system does (Vars.make):
  `QMAKESPEC=$OPIEDIR/mkspecs/qws/linux-mips-g++` (ABSOLUTE path),
  `QMAKESPECSDIR=$OPIEDIR/mkspecs`, **`PLATFORM=x86-linux`** (qmake BAKES it
  into the .moc/.obj rule output paths — without it the .moc rules emit
  `.moc/x.moc` while deps want `.moc/x86-linux/x.moc` → "No rule to make
  target"). `.obj/x86-linux` + `.moc/x86-linux` must PRE-EXIST (the Makefile
  only mkdirs bin/ + dist; compile rules assume the dirs). After cleaning
  stale Qt6 .moc artifacts + regenerating with the right env → **bin/qpe
  BUILDS** (1113761 B unstripped; 962564 B stripped; MIPS exe).
### BUT the baseline is the WRONG base — the vendor qpe is a different launcher
- **NEEDED differs**: ours = libqpe/opiecore2/**opieui2/opiesecurity2**/
  freetype/qte/stdc++/m/gcc_s/c/**libcrypt**; vendor = libqpe/opiecore2/
  **libnmturnon/libpthread/libnmdesktopbase/libnm/librecorder**/freetype/
  **libmadplayer**/qte/stdc++/m/gcc_s/c/**libdl**. The vendor DROPS
  opieui2/opiesecurity2/libcrypt and ADDS the nm* libs + pthread + dl.
- **Symbol gap (nm -D T)**: ours 846 vs vendor 465. **vendor-only 97**:
  Launcher(20), **ChargeWidget(8), BatteryStatus(7), BatteryMeter(6)**
  (np1000 battery/charge UI), ServerApplication(5), **NMQShutDown(5),
  NMQPowerOff(5)** (+D/C destructors — nm* power integration), AppLauncher
  (3) — ALL absent from-tree. **ours-only 478**: FTP server
  (TransferServer/ServerPI/ServerDTP/SyncAuthentication), opieui2/
  opieSecurity2 code, calibrate/mediummount, etc.
- **Size**: ours stripped 962564 vs vendor 640532 (**+322 KB**).
- **Vendor RunningAppBar** diverges: `taskChanged(const AppLnk&,int)` slot
  (**in NO upstream commit** — vendor-only) + `procTaskChanged`, **QObject*
  ctor** (tree/pin: QWidget*), no newQcopChannel/removedQcopChannel;
  applicationLaunched/Terminated are PLAIN methods (no `applicationLaunched
  (QString)` moc-sig string in the vendor binary — only Server's
  `(int,const QString&)` signals).
- **Vendor qcopbridge** diverges: **0 SyncAuthentication symbols** (tree
  defines them in transferserver.cpp), NO `challenge=`/`serverid`/
  `auth_peer`/`Passwords` strings (the `220 Qtopia ` intro banner survives)
  → the vendor's qcopbridge auth flow is different (SyncAuthentication is
  gone entirely with the FTP server).
- **Vendor EXCLUDES the FTP server entirely**: 0 hits for "FTP Server"/
  "USER and PASS"/"Passive Mode"/"IntelliSync"/"Sync Connection"/"targzip"/
  "targunzip"; no TransferServer/ServerPI/ServerDTP/SyncAuthentication
  symbols. (So the stale transferserver.h was never a problem for the
  vendor — they didn't compile that TU.)
### Feasibility verdict (bin/qpe)
- The pin's core/launcher is NOT the vendor's base — it's a different (and
  internally inconsistent) upstream snapshot. The vendor's launcher = a
  DIFFERENT base + extensive mods: FTP server removed, opieui2/opiesecurity2
  dropped, nm* libs added, np1000 battery/charge UI (ChargeWidget/
  BatteryMeter/BatteryStatus) + nm* power integration (NMQShutDown/
  NMQPowerOff) added, Launcher mods, qcopbridge auth reworked, RunningAppBar
  taskChanged/ctor changed.
- Reproducing bin/qpe byte-exact = RE the ENTIRE vendor core/launcher from
  the stripped binary: remove ~478-symbols-worth of code + RE ~97
  vendor-only symbols (all absent from-tree) + reconstruct nm* headers from
  import signatures + link the vendor nm* binaries. A MAJOR multi-session
  project (≥ libqpe's ~27 rounds), with NO source baseline (the in-tree
  launcher is the wrong base) — materially harder than libqpe.
- The nm* libs (libnmturnon/libnmdesktopbase/libnm/librecorder/libmadplayer)
  are vendor-only binaries (no source/headers anywhere) — linkable (present
  in rootfs) but not rebuildable; qpe's nm* integration calls must be RE'd
  from the binary.
- **libqpe (the stated goal) remains COMPLETE** (converged 27w). bin/qpe is
  a separate, much larger front. A WORKING BASELINE now exists (bin/qpe
  builds) IF bin/qpe RE is ever pursued — but matching the vendor requires
  reconstructing the vendor's launcher from scratch.
### Committed
- opie-vendor: core/launcher baseline repairs (transferserver.h ← 8a4e265,
  runningappbar.h reconstructed, inputmethods.cpp ← 8f3ab70b6, server.pro
  -lfreetype). These are BASELINE REPAIRS (buildable in-tree launcher), NOT
  vendor-faithful source. bin/qpe itself is an untracked build artifact.

## Round 27y: bin/qpe RE STARTED — vendor catalog + resolver tool + createGUI decode
### RE tooling (committed np1501@2719c3f)
- **scripts/qpe-resolve.py** — call/data-ref resolver for the STRIPPED qpe.
  Resolves `lw rt,off(gp)` GOT slots: imports via the **.MIPS.stubs**
  mechanism (stub = `lw t9,PLTGOT(gp); move t7,ra; jalr t9; li
  t8,<dynsym_idx>` → idx mapped by parsing **.dynsym** (16B Elf32_Sym) +
  .dynstr directly — objdump -T alignment unreliable), direct exported-fn
  calls (nearest-preceding dynsym), data refs. gp from the fn prologue
  (lui/addiu/addu gp,gp,t9; t9=own addr) — same PIC model as libqpe.
  Vendor qpe gp for createGUI = 0x4D9F30 (0x90000+0x1EB8+0x448078).
### Vendor qpe target spec (nm -D; regenerate: `nm -D <qpe> | grep ' T '`)
- **465 T / 813 U syms.** Class profile (T counts): Launcher 52,
  ServerApplication 44, Server 31, AppLauncher 27, FirstUse 20, DocumentList
  19, Calibrate 19, KeyFilter 15, QCopBridgePI 14, MediumMountSetting 14,
  QCopBridge 13, BatteryStatus 13, RunningAppBar 12, ChargeWidget 12,
  SyncDialog 11, OpieScreenSaver 11, DocumentListPrivate 11, ShutdownImpl 10,
  QueuedRequestRunner 10, BatteryMeter 10, AppIcons 10, Opie 9, NMQShutDown 9,
  NMQPowerOff 9, Mediadlg 9, LayoutManager 8, IrServer 6, ServerInterface 5,
  FlatButton 4, DesktopPowerAlerter 4, CenteringDialog 4, QCopKeyRegister 3,
  SysFileMonitor 2. Plus rsync (vendor does NOT link rsync — see excluded).
- **Vendor-only classes** (absent from-tree, must be RE'd + written):
  - **NMQPowerOff** (QWidget subclass): ctor(QWidget*,const char*,bool,uint),
    timeout(), hide(), eventFilter(QObject*,QEvent*), ~×2, staticMetaObject/
    initMetaObject, metaObj; + `(anonymous)::execAutoStart(QDateTime const&)`.
  - **NMQShutDown** (QWidget subclass): ctor(QWidget*,const char*,uint),
    timeout(), hide(), eventFilter, ~×2, staticMetaObject/initMetaObject,
    metaObj.
  - **ChargeWidget** (12 methods) — vendor-only charge UI.
  - **BatteryStatus(13)/BatteryMeter(10)** — in-tree ONLY in
    core/applets/batteryapplet (a SEPARATE applet); the vendor merged the
    battery UI INTO qpe. (baseline has 0/0 in qpe.)
- **nm* import surface** (from libnmturnon/libnmdesktopbase — vendor bins,
  NO source/headers; headers must be reconstructed to link):
  - NMMessageDialog: ctor(QWidget*,bool,const char*,uint), exec(), close(),
    setIcon(Icon), setText(const QString&), setButton(Button,const
    QString&,const QObject*,const char*), static information(QWidget*,
    const QString&,int,int,int) + information(QWidget*,const QString&,
    const QString&,const QString&,const QString&). Enums Icon/Button
    (values UNKNOWN — need the nm* lib or the NMQ* call sites).
  - NMTurnonDisplay: static instance(bool), exec().
### np1000 vendor mods to the in-tree classes
- **Launcher**: vendor 52 = tree Launcher (33, all shared incl.
  showTab/viewSelected/select/properties) + **19 np1000 methods**:
  alarmClockMessage, cardMessage, checkAlarmClock, clockMessage,
  checkSdStatus(int), createIMEGUI/destroyIMEGUI, desktopLibFile/imeLibFile,
  flashCurrentIcon, initStatusIcon, newDesktop(QWidget*),
  procBatteryValue(int), procFirstStartUsb(), procStatusIconClicked(int,int),
  procTaskChanged(const AppLnk&,int), procWifiTimeout(), resetWifiStatus(),
  wifiWillStop(), typeAdded(5-arg variant).
- **ServerApplication**: vendor 44 = tree (39 shared) + **5**: np1100_Shutdown,
  powerChange, reloadNp1000_light, setListenModel, usbChange.
- **RunningAppBar**: vendor has taskChanged(const AppLnk&,int) slot (+
  procTaskChanged on Launcher) — taskChanged in NO upstream commit (vendor).
  ctor QObject* (baseline QWidget*). applicationLaunched/Terminated are
  PLAIN methods (no moc-sig string).
### Excluded from the vendor build (ours-only; must be removed)
- FTP server (transferserver.cpp: TransferServer/ServerPI/ServerDTP/
  SyncAuthentication), rsync (QRsync + rs_* — vendor statically links
  NOTHING; our baseline links rsync static), InputMethods/InputMethod
  (inputmethods.cpp), QProcess/QProcessManager/QProcessPrivate (qprocess*.cpp),
  PackageHandler (packageslave.cpp), and the ENTIRE tab UI: LauncherView(39)/
  LauncherTabWidget(29)/LauncherIconView(38)/LauncherItem(10)/LauncherTabBar
  (13)/LauncherThumbReceiver(10) (launcherview.cpp/launchertab.cpp).
### createGUI RE (vendor 0x448078-0x448618, 1440B, 42 calls resolved)
- The vendor Launcher::createGUI builds: **new RunningAppBar** + **new
  BatteryMeter** + **Launcher::newDesktop ×2** + **4 QCopChannels** + **7
  QObject::connect** + initStatusIcon + checkAlarmClock + desktopLibFile +
  installEventFilter + QTimer::singleShot + tr(). **NO LauncherTabWidget /
  LauncherView** (confirms the tab-less launcher). The vendor launcher UI =
  RunningAppBar + BatteryMeter + desktop + status icon + QCop channels.
### RE plan + scale (multi-session)
- Critical path = the vendor **launcher.cpp** (different UI: tab-less,
  newDesktop/status-icon/RunningAppBar/BatteryMeter based) + the 5
  vendor-only classes + the np1000 methods (Launcher 19, ServerApplication
  5) + nm* headers + server.pro/server.cpp mods (exclude subsystems, link
  nm*). The ~360 shared symbols (Server/AppLauncher/FirstUse/DocumentList/
  Calibrate/QCopBridge/... ) are presumably the in-tree versions (verify).
- SCALE: reconstructing a fundamentally different launcher from a stripped
  binary (internal calls nameless) — a MAJOR multi-session effort (≥ libqpe).
  Byte-exact payoff uncertain (codegen-state residual, cf. libqpe paint).
- NEXT: RE Launcher class structure (members; what replaces `tabs`), then
  launcher.cpp reconstruction; vendor classes (NMQ*/Battery*/ChargeWidget);
  nm* headers (enum values from the NMQ* call sites); server.pro/server.cpp.

### 27y addendum: RE findings — the vendor launcher is a DIFFERENT codebase, nm*-wired
- **Shared-method SIZE comparison (vendor vs baseline build) — DECISIVE:**
  the "shared" Launcher methods are NOT the tree's bodies:
  makeVisible 284B v 24B (tree = `showMaximized()`), typeRemoved 8B v 704B,
  applicationAdded 32B v 720B, storageChanged 8B v 8B (match). So the vendor
  launcher.cpp is a DISTINCT implementation, not "tree + 19 np1000 methods."
  The reconstruction is RE-from-scratch of the vendor launcher, NOT a tree
  modification. (Class method-COUNT also differs: Server 31v52, AppLauncher
  27v24, Launcher 52v33 — the vendor's classes are not the tree's.)
- **Launcher::makeVisible (vendor 0x4437e8, 284B) decoded**: tree's is the
  trivial `showMaximized()`. Vendor's = raise() + QApplication::processEvents()
  ×N + **NMTurnonDisplay::instance(bool) + NMTurnonDisplay::exec()** +
  QTimer::singleShot — the vendor's makeVisible runs the **nm* turn-on
  display** (power-on sequence). The launcher is wired into the nm* power
  subsystem at the GUI level.
- **Launcher::systemMessage (vendor 0x448618) decoded**: the QCop event hub
  — strcmp ×5 (≈5 message types), AppLnkSet::findExec ×4 +
  ServerInterface::appLnks ×4 (app lookups), QDataStream>>QString ×3,
  QString::makeSharedNull ×3, **Launcher::procTaskChanged ×2** (np1000),
  QDataStream ctor/dtor. (Message-name strings still to extract.)
- **IMPLICATION (feasibility, material):** the vendor core/launcher is a
  fundamentally different, nm*-integrated codebase with NO source baseline
  (the tree is not it). Byte-exact bin/qpe = RE the entire vendor launcher
  (52 Launcher + 44 ServerApplication + 5 vendor classes + np1000 mods +
  nm* integration) from the stripped binary — a MULTI-WEEK effort, and
  byte-exact payoff is uncertain (codegen-state residual, cf. libqpe paint
  +48B; the vendor binary is stripped so internal calls are nameless). This
  is categorically harder than libqpe (which HAD source to converge). The
  nm* libs are vendor binaries (linkable from rootfs; headers/enums to
  reconstruct). Foundation laid (baseline build, catalog, qpe-resolve.py,
  createGUI/makeVisible/systemMessage decoded); full reconstruction is a
  sustained multi-session front.
- **createGUI connect-wiring DECODED** (base-ptr 0x490000 + addiu string
  refs): the vendor REPLACED the tree's tab connects (tb tabSelected→
  showTab; tabs selected→viewSelected/clicked→select/rightPressed→
  properties) with 7 np1000 connects:
    QCop "QPE/System"        → systemMessage(QCString,QByteArray)
    QCop "QPE/UpdateClock"   → clockMessage(QCString,QByteArray)
    QCop "QPE/AlarmClockApplet"→ alarmClockMessage(QCString,QByteArray)
    QCop "QPE/Card"          → cardMessage(QCString,QByteArray)
    clickStatusIcon(int,int) → procStatusIconClicked(int,int)
    setBatteryIcon(int)      → procBatteryValue(int)        [np1000 battery]
    taskChanged(AppLnk&,int) → procTaskChanged(AppLnk&,int) [np1000 task]
  + setCaption("Launcher") + QTimer::singleShot(0,makeVisible). The 4
  QCopChannels match the 4 new'd in createGUI. showTab/viewSelected/select/
  properties REMAIN as methods but are UNWIRED (vestigial — the tab UI is
  gone). So the vendor launcher = status-bar (battery/clock/alarm/card
  indicators) + RunningAppBar + desktop, driven by 4 QCop channels.
- **newDesktop (0x447eec, 396B) DECODED — the desktop is an EXTERNAL
  dlopen'd library**: dlopen(Launcher::desktopLibFile()) + **dlsym
  ("createNMDesktop")** + call it (QString::local8Bit, dlerror, fprintf).
  The np1000 desktop UI is a SEPARATE shared library loaded at runtime,
  NOT compiled into qpe. (qpe reproduction needs the launcher.cpp that
  dlopens it; the desktop .so is a separate vendor binary.)
- **initStatusIcon = 1980 B** (0x445f34, the biggest Launcher fn) — builds
  the np1000 status bar, reads Config (setGroup + readNumEntry ×2+).
- **TaskBar VESTIGIAL**: vendor qpe has 1 TaskBar symbol (tree: full class,
  taskbar.cpp, Launcher creates `tb`). The vendor Launcher creates
  RunningAppBar DIRECTLY (createGUI), not via TaskBar.
- ARCHITECTURE SUMMARY (vendor launcher): np1000-specific — dlopen'd NP
  desktop (createNMDesktop) + RunningAppBar + BatteryMeter + a 1980B status
  bar (battery/clock/alarm/card icons) + 4 QCop channels + nm* power
  (NMTurnonDisplay in makeVisible; NMQShutDown/NMQPowerOff) — NO tabs, NO
  TaskBar. A fundamentally different codebase from the tree's tabbed
  Launcher; RE-from-scratch confirmed.

### 27y reconstruction STARTED (multi-session)
- **Step 1 DONE — nm* headers** (opie-vendor@c0c3ec6fe): core/launcher/nm/
  nmmessagedialog.h (NMMessageDialog : QDialog — full libnm surface; Icon/
  Button enums best-effort) + nmturnondisplay.h (NMTurnonDisplay : QObject
  singleton — instance/exec/showCarton/playMp3/...). Reconstructed from the
  vendor libnm.so/libNMCommonWidget.so/libnmturnon.so export tables + qpe
  imports. Syntax-checked clean. (include/ is gitignored → placed in
  core/launcher/nm/, on the -I. include path.)
- **nm* interface survey**: NMMessageDialog also has addButtons/addOKKey/
  addCancelKey/confirm/warning/information×3/setTimer/setAutoDelete/
  setIconImage/setImage/proc* slots (libnm.so). NMTurnonDisplay: instance/
  exec/showCarton/gotoPlayCarton/playMp3/stopMp3/stopAll/showFile/showImage/
  showMovie/showText/checkStatus/isDefaultStop/init + static `td`.
  libnmturnon also has NMTurnonLabel (QLabel subclass). qpe's only observed
  NMMessageDialog call = static information(QWidget*,QString,int,int,int)
  ×3 in NMQPowerOff; NMTurnonDisplay::instance(bool)+exec in
  Launcher::makeVisible.
- **NMQShutDown RE'd** (np1000 auto-shutdown widget, QWidget+Q_OBJECT):
  ctor(QWidget*,const char*,uint) — loads Resource image
  "np1000/systemsettings/auto_turnoff.png" → QImage::smoothScale(320,240) →
  QPixmap::convertFromImage(mode 0); installEventFilter(this). timeout() —
  builds an HTML countdown: '<qt><table ><tr>' + '<td align=center>&nbsp;
  %1</td>' + '<td bgcolor="%1" align="center"><font color="%2">&nbsp;%3
  </font></td>' (QColor::name → bgcolor/font, QString::arg). hide() — emits
  QCopEnvelope("QPE/System","NP1000_shutdown(int)") + QTimer::stop().
  eventFilter — intercepts QEvent types 2-7 (MouseButtonPress..KeyRelease),
  calls a virtual (vtable+160) + returns 1 (eaten); else returns 0.
- **NEXT** (continuing): finish NMQShutDown (member layout + timer +
  countdown logic) → write source; NMQPowerOff (uses NMMessageDialog::
  information ×3 + execAutoStart(QDateTime)); ChargeWidget/BatteryStatus/
  BatteryMeter; Launcher.cpp (createGUI/np1000 methods); server.pro/server.
  cpp mods (exclude FTP/rsync/inputmethods/QProcess/PackageHandler/tab UI,
  link nm*). Build+compare each against the vendor qpe.

### 27y reconstruction PROGRESS (build+compare loop working)
- **Build+compare loop ESTABLISHED**: NMQShutDown wired into the qpe build
  (server.pro HEADERS+SOURCES); reconstruct → rebuild → compare my compiled
  fn vs vendor via qpe-resolve.py. Proven: NMQShutDown ctor call order
  matched the vendor after an installEventFilter-order fix.
- **NMQShutDown reconstructed** (opie-vendor 6cd3424b/25d492c8/23cdab27/
  ca1492608): ctor (installEventFilter→image load→QLabel m_label@168→
  QTimer+connect→countdown=10, done=0), timeout (10-step countdown scale:
  loop cells 1..9, highlight cell==m_countdown w/ colourGroup colours,
  m_label->setText, ODevice notify, m_countdown--), hide (QCop
  NP1000_shutdown(int)+timer stop), eventFilter (eats QEvent types 2-7).
  RE-FINE left: timer interval, exact colourGroup roles, eventFilter
  vtable+160 virtual, ODevice method, initial-HTML, member offsets.
- **nm* libs linked** (opie-vendor 98f29733): copied vendor libnm.so.1 +
  libnmturnon.so.1 (binary-only, from rootfs) into the Qt lib dir + added
  -lnm -lnmturnon to server.pro. Toolchain is --as-needed (they enter NEEDED
  once a reconstructed class uses them). Vendor qpe NEEDs libnmturnon/
  libnmdesktopbase/libnm/librecorder/libmadplayer — the rest as classes land.
- **NMQPowerOff RE started**: eventFilter = `return false` (trivial, 8B);
  hide = tail-call via GOT (28B); timeout = QTimer::stop + a local fn (184B);
  ctor 688B; execAutoStart(QDateTime) 1356B (anonymous-ns static).
- **NMQPowerOff ctor DECODED** (0x466c78): a **QDialog** (QDialogC2EP7QWidget
  PKcbj) full-screen power-off display — installEventFilter(this); path =
  QPEApplication::qpeDir() + QString::fromLatin1 + "pics/np1000/system-
  settings/poweroff.png"; QPixmap load; QWidget::showFullScreen(); new QLabel
  (operator new); QTimer ctor + start + connect(timeout→NMQPowerOff::timeout).
  Sibling of NMQShutDown (QLabel + QTimer + image dialog) but a full-screen
  QDialog. execAutoStart(QDateTime) (1356B static) + timeout's local fn still
  to RE before source.
- **KEY CORRECTION**: the NMMessageDialog::information ×3 calls are in
  **ServerApplication::apmTimeout()** (0x466690), NOT NMQPowerOff — the nm*
  power-warning dialog lives in ServerApplication (APM = power management
  timeout → warning dialog). So nm* integration ties to ServerApplication
  reconstruction, not (only) NMQPowerOff.
- STILL AHEAD: NMQPowerOff ctor/execAutoStart + source; ServerApplication
  (+5 np1000 methods incl. apmTimeout's NMMessageDialog use); ChargeWidget/
  BatteryStatus/BatteryMeter; Launcher.cpp (52 methods); server.pro/server.cpp
  restructure (exclude FTP/rsync/inputmethods/QProcess/PackageHandler/tab UI,
  drop opieui2/opiesecurity2/libcrypt, add nm*/pthread/dl to match vendor
  NEEDED). MULTI-SESSION marathon.

### 27z NMQPowerOff reconstructed + build GREEN + secondary-base finding
- **NMQPowerOff FULLY DECODED + RECONSTRUCTED** (opie-vendor nmqpoweroff.h/
  .cpp, wired into server.pro, COMPILES + LINKS into bin/qpe):
  - ctor (0x466c78): QDialog(parent,name,modal,flags); installEventFilter
    (this) FIRST; path = QPEApplication::qpeDir() + "pics/np1000/system-
    settings/poweroff.png"; QPixmap(path); [display call @0x466db4 via GOT
    0x4d36b4=0 unresolved — reconstructed as setBackgroundPixmap(pm), the
    natural QWidget fit, qwidget.h:229 — RE-FINE]; showFullScreen();
    m_timer = new QTimer(this); m_timer->start(3000, FALSE) [@0x466ec4
    li a1,3000]; connect(m_timer, SIGNAL(timeout()), this, SLOT(timeout())).
    Member [168] = QTimer* (ctor sw s0,168(s1) @0x466ec0).
  - timeout (0x46258c): `if (m_timer->id >= 0) m_timer->stop();` ([168]+36 =
    QTimer::id; QObject=36B so id@36; guard effectively always-true after
    start) then 5x helper(cmd). Helper @0x46253c = `printf("#%s#\n", cmd);
    system(cmd);` (tail). Commands (exact spacing): "/sbin/noah_net_power_
    manager.sh suspend", "echo  0 > /proc/jz/rtc ", " /opt/QtPalmtop/bin/
    opiealarm  ", " /bin/sync ", " echo 1 > /proc/sys/pm/poweroff ". This is
    the np1000 deferred power-off: show 3s, then suspend net, clear RTC wake,
    opiealarm, sync, echo 1 > /proc/sys/pm/poweroff.
  - eventFilter (0x462a70): `jr ra; move v0,zero` = return FALSE (eats
    nothing — unlike NMQShutDown::eventFilter which eats types 2-7).
  - hide (0x462a54): PURE tail-call via GOT 0x4d2c44 (file value 0, NO
    JUMP_SLOT reloc — unresolved vendor stub; reconstructed QWidget::hide(),
    RE-FINE). execAutoStart(QDateTime) 1356B static @0x465a9c still NOT
    decoded/reconstructed (no caller yet — RE-FINE).
- **BUILD LINK FIX** (the nm* link 98f297338 was BROKEN — bin/qpe had not
  actually linked since): root cause = the spec has NO --as-needed (the
  98f297338 premise "toolchain is --as-needed so nm* idle until used" was
  WRONG), so -lnm -lnmturnon were force-linked and libnmturnon's own
  undefined symbols had to resolve. libnmturnon needs the 6 Mp3 fns
  (StopMp3/InitMp3/IsMp3OnIdle/playmp3/repeatPlaymp3/DestroyMp3) →
  **libmadplayer** (vendor rootfs lib; SELF-CONTAINED: NEEDED only libm+libc,
  undefined all libc) → copied to qt-2.3.10/lib + `-lmadplayer`. Then
  libmadplayer needs pthread_create + sem_* → these live in **libpthread**
  for this toolchain (glibc: librt has NO sem_*; libpthread.so.0 does) →
  `-lpthread`. Both match vendor NEEDED (libmadplayer.so has NO SONAME →
  NEEDED entry is literally "libmadplayer.so" = vendor-exact; libpthread.
  so.0 = vendor-exact). libnmturnon's OTHER undefined refs (Global::
  Np1000_restartScreenSaver(), Global::terminate(AppLnk const*), objectDict,
  AppLnk::~AppLnk, Config::~Config) were NOT reported by ld → already
  resolved (tree libopiecore2 / qpe objects) — NOTE for reconstruction:
  Global::Np1000_restartScreenSaver is a vendor np1000 addition; verify
  where it's defined when doing Launcher/ServerApplication.
- **bin/qpe BUILDS** (1129197 B, unstripped; NMQPowerOff + NMQShutDown
  symbols present). NEEDED now: libqpe, libopiecore2, libopieui2,
  libopiesecurity2, libfreetype, libnm.so.1, libnmturnon.so.1,
  libmadplayer.so, libpthread.so.0, libqte, libstdc++, libm, libgcc_s,
  libc, libcrypt. vs vendor: still carry opieui2/opiesecurity2/libcrypt
  (to DROP) and lack nmdesktopbase/recorder/dl (to ADD) + order differs —
  the server.pro restructure (next major front).
- **SECONDARY-BASE FINDING (major layout mystery, RE-FINE)**: EVERY vendor
  power-widget class carries a SECOND vptr at object offset 36 (ctor stores
  _ZTV+432 etc. at [36]) with a secondary vtable whose offset-to-top = -36
  (== sizeof(QObject)). Confirmed in NMQPowerOff (sec vtable 12 fns:
  {~dtor-thunk x2, 8 nulls, timeout, null}), NMQShutDown (12 fns, timeout),
  ChargeWidget (14 fns: updateStatus@showBattery), BatteryStatus (10),
  NMQUSBMsgBox (10). CONTRADICTION: offset-to-top -36 ⇒ secondary base at
  +36, but the primary bases are QDialog/QWidget (sizeof > 36) — impossible
  under standard C++ layout. NOT QWSScreenSaver: that (4 virtuals: ~dtor x2,
  restore, save — qwindowsystem_qws.h:72) is the secondary ONLY for
  QObject-primary classes; OpieScreenSaver : QObject, QWSScreenSaver
  (screensaver.h:9) confirmed — its vendor ctor stores the QWSScreenSaver
  vptr (vtable+84) at offset 36 exactly like the NMQ classes, but Opie-
  ScreenSaver's primary is QObject (=36B) so 36 is correct THERE. The NMQ/
  Charge/Battery widgets are QDialog/QWidget-primary, so a secondary at 36
  is impossible; and the differing secondary-vtable sizes (10/12/14) rule
  out one shared base. ⇒ a vendor-internal, per-class secondary base at the
  QObject boundary, UNRESOLVED (needs vendor source or deeper RE). Reconstructed
  the NMQ/Charge/Battery classes as single-inheritance (QDialog/QWidget);
  the secondary vptr/layout is a byte-exactness RE-FINE.
- QObject size = 36 CONFIRMED (vptr 0-3, bitfields 4-7, objname 8, parentObj
  12, childObjects 16, connections 20, senderObjects 24, eventFilters 28,
  sigSender 32 → 36). QTimer adds id@36, single@40.
- STILL AHEAD: NMQPowerOff execAutoStart (1356B) + the secondary bases;
  ServerApplication (+5 np1000 incl. apmTimeout's NMMessageDialog::information
  x3 @0x466918/d4/bd0); ChargeWidget/BatteryStatus/BatteryMeter; Launcher.cpp
  (52 methods); server.pro/server.cpp restructure (drop opieui2/opiesecurity2/
  qrsync/libcrypt + excluded TUs; add libnmdesktopbase/librecorder/libdl +
  reorder to match vendor NEEDED).

### 27z-add: battery-class scoping (tree batteryapplet = reference)
- The vendor's ChargeWidget/BatteryStatus/BatteryMeter were "merged from the
  batteryapplet into qpe" — and the batteryapplet SOURCE IS IN-TREE at
  core/applets/batteryapplet/ (battery.h/.cpp = BatteryMeter, batterystatus.
  h/.cpp = BatteryStatus). Use as the structural reference (not identical —
  vendor modified):
  - tree BatteryStatus : QFrame (batterystatus.h:27): ctor(PowerStatus*,
    parent, WFlags), UpdateBatteryStatus, updatePercent(int), sizeHint(),
    drawSegment(...), paintEvent, getProcApmStatusIpaq, statusText(Ipaq) +
    members ps/percent/ipaqPercent/jackPercent/jackMinutes/perc1..2/sec1..2/
    ipaqStatus/jackStatus/ipaqChem/jackChem/bat2/bat2inserted/screenW/H.
    Vendor BatteryStatus vtable (124 slots): dtor/metaObject/className/
    initMetaObject/setGeometry/sizeHint/paintEvent/setWState/setWFlags +
    secondary@112 — matches tree (QFrame-primary: sizeHint+paintEvent).
  - tree BatteryMeter : QWidget (battery.h:30): ctor(parent), sizeHint,
    position(), timerEvent, paintEvent, mousePress/ReleaseEvent,
    chargeTimeout() slot + members batteryView(QGuardedPtr<BatteryStatus>)/
    ps/chargeTimer/percent/charging/style. VENDOR BatteryMeter vtable (22
    slots): dtor/metaObject/className/initMetaObject/timerEvent/
    setBatteryIcon(int)/onlineTimeout() — MODIFIED (vendor: setBatteryIcon +
    onlineTimeout; tree: chargeTimeout + paintEvent + mouse). RE the vendor
    deltas.
  - ChargeWidget: NO tree counterpart — pure vendor addition (vtable 122
    slots: dtor/event/metaObject/className/initMetaObject/paintEvent/
    setWState/setWFlags + secondary@106{updateStatus,showBattery}). Full RE.
- All three carry the SAME offset-36 secondary-vptr mystery (see 27z) —
  reconstruct single-inheritance, secondary = RE-FINE.
- NEXT FRONT: these 3 battery classes (BatteryStatus adapt-tree, BatteryMeter
  adapt-tree+vendor-deltas, ChargeWidget full-RE), then ServerApplication +5
  np1000 (apmTimeout NMMessageDialog), then Launcher core, then server.pro
  restructure.

### 27z-add2 BatteryStatus adapted from tree batteryapplet — BUILD GREEN
- Copied core/applets/batteryapplet/batterystatus.{h,cpp} → core/launcher/
  (the vendor MERGED the applet into qpe; the tree source IS the vendor base —
  the vendor BatteryStatus method set matches the tree's EXACTLY). Wired into
  server.pro (HEADERS+SOURCES). Fixed 2 "extra qualification" errors the tree
  header had (`void BatteryStatus::UpdateBatteryStatus();` /
  `bool BatteryStatus::getProcApmStatusIpaq();` inside the class — gcc 4.1.2
  rejects; the vendor's merged copy must have de-qualified them). **bin/qpe
  BUILDS** (1155021 B; BatteryStatus fully linked: paintEvent/drawSegment/
  UpdateBatteryStatus/getProcApmStatusIpaq/statusText(Ipaq)/sizeHint/ctor/dtor
  + moc).
- BUILD+COMPARE verified faithful: vendor BatteryStatus::UpdateBatteryStatus
  (0x47ab24) calls ODevice::inst / ODevice::model / getProcApmStatusIpaq (3
  calls); the tree source uses `ODevice::inst()->series()`, and series() is an
  INLINE wrapper (odevice.h:245 `inline OModel series() const { return
  (OModel)(model() & Model_Series_Mask); }`) → compiles to model()+mask. So
  the vendor's direct model() call == the tree's series() inlined — a MATCH,
  not a delta. My compiled UpdateBatteryStatus has the same 3-call structure.
- RE-FINE (vendor deltas, not yet applied): the vendor build INLINED or DROPPED
  the BatteryStatus ctor + updatePercent symbols (mine has both — harmless);
  the vendor carries the offset-36 secondary vptr (mystery, see nmqpoweroff.h)
  — mine is single-inheritance QFrame. BatteryStatus is not yet WIRED to a
  user (ChargeWidget/Launcher) — dead code in the binary until then.
- NEXT battery classes: BatteryMeter (vendor HEAVILY modified vs tree: vendor
  has onlineTimeout/setBatteryIcon(int)/updateBatteryIcon/timerEvent +
  ctor(QObject*); tree has chargeTimeout/paintEvent/mousePress/Release/
  sizeHint/position + ctor(QWidget*) — needs full RE, NOT a tree adapt) and
  ChargeWidget (pure vendor singleton: instance()/self/resetQpeLaunchTime/
  updateStatus/showBattery/paintEvent/event + ctor(QWidget*,char const*,uint)
  — full RE).

### 27z-add3 ChargeWidget scoped + sizeof(QDialog)=172 (layout mystery deepens)
- ChargeWidget = vendor SINGLETON (static self @0x4d3950; instance() @0x46e9e0
  lazily `new ChargeWidget(0,0,0)`). ctor (0x46e90c, mangled
  C1EP7QWidgetPKcj): QDialog base (slot 0x4d2268 = _ZN7QDialogC2EP7QWidgetPKcbj,
  SAME slot ChargeWidget + NMQPowerOff use) + setFixedSize(w,h) +
  resetQpeLaunchTime(). Methods: instance/ctor/~dtor x2/event/paintEvent/
  showBattery/updateStatus/resetQpeLaunchTime.
- **sizeof(QDialog) = 172 CONFIRMED**: ChargeWidget's ctor stores its
  secondary vptr(s) at offset 172 (`sw v0,172(s0)` = vtable+8) AND 184/196
  (v1=[0x4d2a58]+8, a *ABS*/0 secondary-vtable base) — i.e. 172 == right
  after the QDialog subobject == STANDARD `QDialog(primary,0) + SecondaryBase
  (172)` MI layout. So ChargeWidget : QDialog + vendor secondary base(s)
  (possibly two: at 172 and 184/196).
- **NMQPowerOff anomaly SHARPENED**: NMQPowerOff (also QDialog-primary, same
  ctor slot 0x4d2268) stores its secondary vptr at offset **36**, NOT 172.
  Since sizeof(QDialog)=172, a QDialog-primary class's secondary MUST be at
  172 (as ChargeWidget shows) — so NMQPowerOff's secondary-at-36 is NOT a
  QDialog-secondary. Combined with NMQPowerOff's ctor calling the QDialog
  ctor at a0=this+0, the only consistent reading left: NMQPowerOff's
  primary base is **QObject (36B)** with the QWidget/QDialog-ness coming
  from a SECONDARY base — but the QDialog ctor is called at this+0, not
  this+36, which contradicts that too. => the NMQ* power-dialog layout
  remains UNRESOLVED (vendor-internal; needs vendor source). ChargeWidget /
  BatteryStatus (QFrame/QDialog-primary + secondary at sizeof(base)) are the
  STANDARD pattern; the NMQ* dialogs are the odd ones.
- RE-FINE stands: reconstruct ChargeWidget/NMQ* single-inheritance; secondary
  layout = byte-exactness gap. ChargeWidget full RE (8 methods) + BatteryMeter
  (vendor-modified) + the NMQ* secondary remain.

### 27z-add4 BatteryMeter = QObject controller (NOT a widget) — tree is NOT a reference
- Vendor BatteryMeter is **QObject-based**, NOT QWidget. Confirmed twice:
  (1) vtable @0x4d18b0 is only 22 slots {~dtor x2, metaObject, className,
    initMetaObject, timerEvent@12, setBatteryIcon(int)@18, onlineTimeout()@20}
    — NO QWidget virtuals (no paintEvent/mouse/sizeHint), NO secondary vptr
    (clean single QObject layout); (2) ctor (0x4769b8) calls
    **QObject::QObject(QObject*, char const*)** (_ZN7QObjectC2EPS_PKc).
  => the IN-TREE batteryapplet BatteryMeter : QWidget (battery.h — chargeTimeout/
    paintEvent/mousePress/Release/sizeHint/position) is NOT a valid reference;
    the vendor REWROTE BatteryMeter as a non-visual QObject controller. Full
    RE required (no tree adapt).
- ctor (QObject* parent) decoded: QObject(parent, name=0); allocate a 24-byte
  member object at this[36] (operator new(24); fields init [0]=0, [4]=[8]=v1,
  [12]=[16]=-1); this[60]=0; **QObject::startTimer(interval)** (polling ->
  timerEvent); m_timer = **new QTimer(this)** at this[40] (operator new(44) =
  sizeof(QTimer)); **m_timer->start(1000, FALSE)** (1000 ms); connect(m_timer,
  SIGNAL(timeout()), this, SLOT(onlineTimeout())). So TWO timers: startTimer/
  timerEvent = battery poll; QTimer(1s)/onlineTimeout = net/online watch.
- Methods still to RE (bodies): timerEvent(QTimerEvent*) @0x476814 (battery
  poll -> ?), setBatteryIcon(int) @0x4863b4 (WHERE does the icon go — a QObject
  can't paint; emits a signal? updates a shared icon store / status widget?),
  updateBatteryIcon() @0x476530, onlineTimeout() @0x4766dc (net-timeout logic).
  The 24-byte member @this[36] (fields -1/-1/...) is likely a small state struct
  (battery/net status cache).
- ChargeWidget (singleton, QDialog+secondary@172, 8 methods) ALSO still full
  RE. Both battery classes are tied to the np1000 battery/net status system
  (and to Launcher/RunningAppBar which display the icons).
- NEXT: RE BatteryMeter bodies (timerEvent/setBatteryIcon/updateBatteryIcon/
  onlineTimeout) + ChargeWidget, OR pivot to Launcher/ServerApplication (the
  widgets' users) — the battery icons surface via the Launcher/RunningAppBar.

### 27z-add5 BatteryMeter mechanism: emits setBatteryIcon(int) signal
- setBatteryIcon(int) @0x4863b4 IS A SIGNAL: its body is the Qt2 signal-emit
  pattern `move a2,a1 (level); a1=<sig str>; tail-call QObject::activate_signal
  (this, "setBatteryIcon(int)", level)`. The signal string "setBatteryIcon(int)"
  is in the binary. So BatteryMeter does NOT paint — it EMITS setBatteryIcon(int)
  for the UI (Launcher/RunningAppBar) to connect + render.
- updateBatteryIcon() @0x476530 calls setBatteryIcon ~11x (a battery%→icon-level
  mapping, likely a switch over percent bands) + fflush (0x4765e0 — it also
  writes a proc/file? the fflush suggests a QFile/QTextStream read of battery
  state). So updateBatteryIcon: read battery status → map to level → emit
  setBatteryIcon(level).
- Architecture (RECONSTRUCT SHAPE):
    class BatteryMeter : public QObject {
      Q_OBJECT
     public: BatteryMeter(QObject* parent=0); ~BatteryMeter();
     signals: void setBatteryIcon(int);
     public slots: void onlineTimeout();          // QTimer(1000ms) -> here
     protected: void timerEvent(QTimerEvent*);     // startTimer -> battery poll
                void updateBatteryIcon();          // read + map + emit setBatteryIcon
     private: <24-byte state struct*@36>, QTimer* m_timer@40, member@60=0,
              startTimer interval (?), PowerStatus/net source (?).
    };
- STILL TO RE (bodies): timerEvent (what it polls + when it calls
  updateBatteryIcon), updateBatteryIcon's exact battery source (PowerStatus?
  /proc/apm? the 24-byte struct @36 fields -1/-1/?), onlineTimeout (net/online
  logic + what it emits/does), the startTimer interval, the 24-byte struct.
- This is a non-visual np1000 battery/net monitor; the visible battery icon
  lives in the UI that connects to setBatteryIcon(int) (Launcher/RunningAppBar
  — ties BatteryMeter RE to the Launcher front).

### 27z-add6 BatteryMeter ctor — exact values
- ctor (0x4769b8) clean read: QObject(parent, name=0); **operator new(24)** →
  a 24-byte heap state object stored at **this[36]** with fields init
  {[0]=0, [4]=32, [8]=32, [12]=-1, [16]=-1} (a small state/cache struct —
  type unknown, RE-FINE); **this[48]=0 (byte)**; **this[60]=0**;
  **QObject::startTimer(10000)** (10 s battery poll → timerEvent);
  **m_timer = new QTimer(this)** (operator new(44)=sizeof(QTimer)) at
  **this[40]**; **m_timer->start(1000, FALSE)** (1 s); connect(m_timer,
  SIGNAL(timeout()), this, SLOT(onlineTimeout())).
- QObject subobject = [0..35]; members: state-ptr@36, QTimer*@40, byte@48,
  zero@60 ([44]/[52]/[56] unset in ctor). Two independent timers: 10 s
  (startTimer/timerEvent = battery) + 1 s (QTimer/onlineTimeout = net).
- connect sig/slot strings read as "2timeout()"/"1timeout()" at base-21728/
  base-21716 (Qt2 moc encoding oddity — same offsets as NMQPowerOff's
  connect; semantically QTimer.timeout() → BatteryMeter slot onlineTimeout()).
- Reconstruction shape is now concrete EXCEPT the method bodies (timerEvent
  battery-poll logic, updateBatteryIcon battery source + %-→level map,
  onlineTimeout net logic) + the 24-byte state-struct type — all deep np1000
  battery/net RE, tied to the Launcher/RunningAppBar that consume the
  setBatteryIcon(int) signal.

### 27z-add7 BatteryMeter RECONSTRUCTED + build GREEN (opie-vendor c5c74fd59)
- Wrote core/launcher/batterymeter.{h,cpp} (QObject-based, NOT the tree's
  QWidget BatteryMeter) + wired into server.pro. **bin/qpe BUILDS**
  (1161093 B; BatteryMeter fully linked; PowerStatusManager::readStatus
  resolves from libqpe — confirming power.cpp is in libqpe).
- Full RE captured:
  - ctor(QObject*): m_status=new PowerStatus() @36 (cached; default state
    {0,32,32,-1,-1} == PowerStatus() defaults ac=Offline/bs=bbs=NotPresent/
    remain=-1 — the 24-byte operator-new object IS a PowerStatus); 
    startTimer(10000) [10s]; m_timer=new QTimer(this) @40 (operator new(44)=
    sizeof(QTimer)); m_timer->start(1000,FALSE) [1s]; connect(timeout->
    onlineTimeout).
  - timerEvent @0x476814: *m_status = PowerStatusManager::readStatus() (the
    np1000 battery source; readStatus/getStatus/getNp1000BattryPower already
    decoded in libqpe rounds 26-27 + power.h Np1000Ac note).
  - onlineTimeout @0x4766dc: fopen("/proc/jz/udc","r") + fscanf("%s") +
    fclose + strstr(buf,"INSERT") -> on USB INSERT call updateBatteryIcon()
    (the np1000 USB OTG/host detect node; icon refresh is driven by the 1s
    USB check, not the 10s poll).
  - updateBatteryIcon @0x476530: map m_status->batteryStatus() -> icon, emit
    setBatteryIcon(int). bs->icon chain (prior RE): High(1)->4, Low(2)->3,
    VeryLow(4)->2, Critical(8)->1, NotPresent(32)->0, Np1000Ac(64)->5.
  - setBatteryIcon(int) = SIGNAL (body = activate_signal "setBatteryIcon(int)");
    the UI (Launcher/RunningAppBar) connects + renders battery<N>.png.
- RE-FINE: the vendor's @44 (timerEvent stores) / @48 (byte) / @60 members
  (purpose unknown); updateBatteryIcon's ~11 setBatteryIcon call sites (vs
  the 6 bs states — likely charging/percent-band cases); onlineTimeout's
  non-INSERT branch. BatteryMeter not yet wired to a user (dead code until
  Launcher/RunningAppBar connect to setBatteryIcon).
- Battery subsystem status: BatteryStatus (tree-adapted) + BatteryMeter
  (QObject, full RE) DONE; ChargeWidget (singleton, QDialog+secondary@172)
  still full RE. The np1000 battery/net system (PowerStatusManager,
  getNp1000BattryPower, /dev/jz-pw, /proc/jz/udc) is now well understood
  across libqpe + qpe.

### 27z-add8 ChargeWidget RE (structure + the multi-vptr layout mystery)
- ChargeWidget = vendor SINGLETON: static `self` (@0x4d3950); instance()
  (@0x46e9e0) lazily `new ChargeWidget(0,0,0)`. ctor (0x46e90c,
  C1EP7QWidgetPKcj): **QDialog base** (slot 0x4d2268, same QDialog ctor as
  NMQPowerOff/ChargeWidget) + setFixedSize(w,h) + resetQpeLaunchTime().
- Methods: instance/ctor/~dtor x2/event(QEvent*)@0x46ef70/
  paintEvent@0x46eb48/showBattery@0x46ed5c/updateStatus@0x46e4c8/
  resetQpeLaunchTime@0x46e450. vtable 0x4d1320 (122 slots): primary =
  QDialog-virtuals (event@4, paintEvent@75, setWState/setWFlags@95/96) +
  NMQ-style overrides; **secondary@106 (offset-to-top −36)** = {~dtor-thunk
  x2, updateStatus@118, showBattery@120} → the secondary base declares
  virtual updateStatus()/showBattery() (ChargeWidget overrides them).
- **CTOR vptr stores (0x46e90c) — the layout mystery deepens**: stores
  FOUR vptrs: `[0]=_ZTV12ChargeWidget+8` (primary), `[172]=_ZTV+8` (same
  primary vtable!), `[184]=v1+8`, `[196]=v1+8` where v1=[GOT 0x4d2a58]
  (*ABS*/0, a second vtable base). So vptrs at 0/172/184/196 — NOT a clean
  single `QDialog(0,172)+secondary(172)`. The vtable's secondary@106 has
  offset-to-top −36 (→ secondary@36), but the ctor stores nothing at 36.
  => ChargeWidget's multi-vptr layout is INCONSISTENT with the vtable's
  offset-to-top and with standard C++ MI — same class of vendor-internal
  anomaly as NMQPowerOff/NMQShutDown (secondary@36 inside a QDialog-primary
  object). UNRESOLVED; needs vendor source.
- RECONSTRUCTION STANCE: ChargeWidget = `: QDialog` singleton (instance()/
  self) + the 8 methods; the multi-vptr/secondary layout (0/172/184/196 +
  vtable secondary@106) is a byte-exactness RE-FINE (like the NMQ*
  secondary@36). Method bodies (paintEvent/showBattery/updateStatus/event/
  resetQpeLaunchTime) still to RE for a functional version.
- PATTERN NOTE: the vendor's np1000 widget classes (NMQ*, ChargeWidget)
  ALL carry non-standard multi-vptr layouts (secondary bases at 36/172/
  184/196 that don't match standard C++ MI for their primary bases). This
  is a systematic vendor-internal trait (possibly a custom ABI, a patched
  Qt, or hand-tuned object code) — a recurring RE-FINE barrier for the
  widget classes. BatteryStatus (QFrame) + BatteryMeter (QObject) are the
  CLEAN ones (standard single inheritance).

### 27z-add9 ChargeWidget method bodies (semantics decoded; reconstruction blocked on layout)
- resetQpeLaunchTime @0x46e450 (small): QDateTime::currentDateTime() (x2 —
  stores the qpe launch time).
- updateStatus @0x46e4c8: fopen("/proc/jz/udc","r")+fscanf("%s")+fclose +
  strstr("INSERT") (USB state) + PowerStatusManager::readStatus() +
  QDateTime::currentDateTime()/daysTo/secsTo (elapsed since the launch time
  set by resetQpeLaunchTime) + puts(str) + system("reboot"). So updateStatus
  checks USB INSERT + battery + time-since-launch, and can `system("reboot")`
  (np1000 auto-reboot? RE-FINE the exact condition + the puts/system strings).
- showBattery @0x46ed5c: QCopEnvelope("QPE/System","setScreenSaverInterval
  (int)") << int (broadcasts the screensaver interval) + calls updateStatus()
  + operator new + QTimer::start + printf(str) + QWidget::repaint(...) +
  ~QCopEnvelope + new QTimer + connect (a "2timeout()"→? timer). So
  showBattery broadcasts the screensaver interval via QCop, refreshes status,
  repaints, and arms a timer.
- Strings: updateStatus uses "/proc/jz/udc"/"r"/"%s"/"INSERT"/"reboot";
  showBattery uses "QPE/System"/"setScreenSaverInterval(int)"/"void
  ChargeWidget::showBattery()"/"1showBattery()"/"2timeout()".
- STILL TO RE: paintEvent @0x46eb48 (the charge-overlay rendering), event
  @0x46ef70, instance/ctor details, the updateStatus reboot condition, the
  QCop int value + the showBattery timer interval.
- RECONSTRUCTION BLOCKED: ChargeWidget's multi-vptr layout (ctor stores
  vptrs at 0/172/184/196; vtable secondary@106 offset-to-top −36) is
  unresolved (see 27z-add8) → the member layout is unknown → a faithful
  reconstruction (which methods access members at specific offsets) is
  blocked on the layout mystery, same as the NMQ* widgets. The method
  SEMANTICS are decoded (above) but the object layout is not.
- This confirms the systematic vendor-widget barrier: NMQ*, ChargeWidget
  all have unresolvable multi-vptr layouts; only the clean single-inheritance
  classes (BatteryStatus:QFrame, BatteryMeter:QObject) reconstruct + build.

### 27z-add10 ServerApplication is TREE-BASED (adaptable, not full-RE) + apmTimeout delta
- PIVOT FINDING: unlike BatteryMeter (vendor-rewritten QObject), **ServerApplication
  is tree-based** — the in-tree core/launcher/serverapp.{h,cpp} ALREADY has
  apmTimeout() (serverapp.cpp:390), shutdown()/shutdown(ShutdownImpl::Type)
  (:700/:710), systemMessage() (:433, which already handles the QCop
  "setScreenSaverInterval(int)" that ChargeWidget::showBattery broadcasts). So
  ServerApplication is ADAPTABLE from tree source (like BatteryStatus), not a
  full RE — the vendor's is the tree's + np1000 deltas.
- Vendor apmTimeout (0x466690, **1512B** — much larger than the tree's ~40-line
  version) uses **NMMessageDialog::information(QWidget*,QString,int,int,int)**
  ×3 (call sites 0x466918 / 0x4669d4 / 0x466bd0, all via GOT slot 0x4d2084→
  libnm). The tree's apmTimeout uses **QMessageBox** for the same battery
  warnings (critical-battery "<p>The battery level is critical!..." +
  backup-battery "<p>The Back-up battery is very low..." + pa->alert for
  very-low). So the vendor delta = QMessageBox → NMMessageDialog swap PLUS
  extra np1000 power logic (the 1512B size ≫ a pure swap → RE the vendor
  apmTimeout body fully before adapting).
- NMMessageDialog surface (U syms in qpe, confirms recon nm/nmmessagedialog.h):
  information(QWidget*,QString,int,int,int) + information(QWidget*,QString,
  QString,QString,QString) + exec/close/setIcon(Icon)/setText/setButton(Button,
  QString,QObject*,char*) + ctor(QWidget*,bool,char*,uint). The int-variant
  (3 plain ints) is what apmTimeout + NMQPowerOff use.
- Vendor ServerApplication ALSO has +5 np1000 methods (np1100_Shutdown,
  powerChange, reloadNp1000_light, setListenModel, usbChange) — vendor-only,
  full RE.
- ADAPTATION PATH (next): copy/extend the tree serverapp into the launcher
  reconstruction; RE the vendor apmTimeout (1512B) body for the exact
  NMMessageDialog::information int args + the np1000 power logic; add the 5
  np1000 methods. NOTE: the tree serverapp.cpp is ALREADY compiled into
  bin/qpe (serverapp.o) — adapting it in-place must keep the build green.
- This reframes the two big fronts: ServerApplication = tree-adaptable +
  np1000 deltas (tractable); Launcher = still full RE (different codebase).

### 27z-add11 apmTimeout information-call structure (adaptation detail)
- The 3 NMMessageDialog::information calls in vendor apmTimeout are preceded
  by a **QString-object constructor** (0x4668ec-0x466908: v0=[GOT 0x4d1f4c]
  = a QString/QByteArray vtable or ctor, a1=base-15356 = the warning text
  data, s0=sp+52 = the QString object, t9=ctor+18940, then `sw zero,14668(v0)`)
  — so the text is built as a QString object first, then passed to information.
- 1st information call (0x466918): t9=GOT 0x4d2084 (NMMessageDialog::
  information), then `li v0,124` (0x7c) → `sw v0,16(sp)` = the FIRST int arg
  on the stack. information(QWidget* a0, QString a1, int,int,int) — the 3 ints
  (a2/a3/a4) span a2/a3 (regs) + the stack (16(sp)=124). 124=0x7c is likely an
  icon|button|flags bitmask (RE-FINE: decode vs the Icon/Button enums + the
  other 2 call sites' int args).
- ADAPTATION BLOCKER: the vendor apmTimeout is 1512B (vs the tree's ~40-line
  QMessageBox version) — the size gap + the QString-object construction + the
  int-arg bitmasks mean it's NOT a simple QMessageBox→information swap; the
  vendor added np1000 power logic. To adapt: RE the full vendor apmTimeout
  body (0x466690-0x466c78) for the exact flow + the 3 information int-arg
  sets, then rewrite the tree apmTimeout (serverapp.cpp:390) — keeping the
  build green (serverapp.o is already in bin/qpe).
- STATUS: ServerApplication confirmed tree-based + adaptable; the apmTimeout
  np1000 delta + the +5 np1000 methods are the remaining RE+adapt work.

### 27z-add12 the np1000 POWER SYSTEM is in libqpe (already reconstructed) + apmTimeout flow
- library/global.cpp IMPLEMENTS the np1000 Global methods: OpenLEDLight_Cycle
  (:438), OpenLEDLight_One (:442), Np1000_restartScreenSaver (:837). The
  tree's **libqpe.so.1.5.0 EXPORTS them** (T Global::OpenLEDLight_One@0x3ce88,
  OpenLEDLight_Cycle, Np1000_getSdSize x2, Np1000_getDeviceInfo,
  Np1000_mmc_fat_check, Np1000_version_check, Np1000_getUsrDiskSize x2,
  terminateBuiltin). library/power.cpp → PowerStatusManager (readStatus/
  getStatus) + getNp1000BattryPower also in libqpe (confirmed: readStatus
  resolved from libqpe when BatteryMeter linked).
- => **the np1000 power system (Global::OpenLEDLight_*, Np1000_*,
  PowerStatusManager, getNp1000BattryPower) is ALREADY RECONSTRUCTED +
  converged in libqpe (rounds 26-27)**. The vendor qpe binary just IMPORTS
  these (U syms). The tree's library/ (global.h/cpp, power.h/cpp) IS the
  np1000 power system (built into libqpe); the tree's core/launcher
  (launcher.cpp, serverapp.cpp) is UPSTREAM (no np1000). So the vendor qpe
  = tree's libqpe (np1000 power) + vendor's core/launcher (np1000 launcher
  wiring). The qpe-side np1000 work is the LAUNCHER/SERVERAPP integration
  that CALLS this power system — not the power system itself.
- Vendor apmTimeout (0x466690, 1512B) flow (calls resolved):
  PowerStatusManager::readStatus (0x4666f0) → OpieScreenSaver::
  powerStatusChanged (0x466774) → [battery-threshold logic] →
  **NMMessageDialog::information #1 (0x466918) + Global::OpenLEDLight_One
  (0x466980)** → [logic] → **information #2 (0x4669d4) + OpenLEDLight_One
  (0x466a3c)** → puts (0x466a58) + QTimer::singleShot (0x466a74) →
  OProcess::processPID (0x466aec) → **information #3 (0x466bd0) +
  OpenLEDLight_One (0x466c38)**. So 3 battery warnings, each followed by
  OpenLEDLight_One (np1000 LED feedback), interleaved with singleShot/
  processPID (np1000 power actions). Much richer than the tree's QMessageBox
  version (serverapp.cpp:390).
- ADAPTATION: feasible (Global::OpenLEDLight_One + NMMessageDialog +
  OProcess::processPID + QTimer::singleShot all linkable) but needs the full
  1512B vendor apmTimeout RE'd (battery thresholds, the 3 warning texts, the
  OpenLEDLight_One int args, the singleShot/processPID logic) then rewrite
  tree serverapp.cpp:390 apmTimeout (keep build green — serverapp.o is in
  bin/qpe). The 5 vendor-only ServerApplication np1000 methods
  (np1100_Shutdown/powerChange/reloadNp1000_light/setListenModel/usbChange)
  are the same story (tree-based class + vendor np1000 methods to RE+add).

### 27z-add13 apmTimeout np1000 additions (RE in progress)
- Between the 2nd and 3rd NMMessageDialog::information, vendor apmTimeout does:
  puts(base-15332) (0x466a58) → **QTimer::singleShot(3000, <recv>,
  base-15296)** (0x466a74, li a0,3000 = 3 s delay; the slot string at
  base-15296) → **OProcess::processPID(s0, base-15276)** (0x466aec; s0 = a
  PID/object, the string at base-15276). So after a battery warning it schedules
  a 3 s-delayed action + kills/processes a PID (np1000 auto-power-action —
  likely auto-shutdown/reboot or killing a runaway process on critical battery).
- The 3 NMMessageDialog::information calls each take a QString built from a
  base-offset string (base-15356 for #1) + int args (1st: li v0,124=0x7c →
  stack). The warning texts are at base-15356/-15264/etc. (NOT plain ASCII at
  those offsets — likely QString-internal or the texts differ from the tree's
  QMessageBox strings; RE-FINE: decode the exact texts).
- Tree apmTimeout (serverapp.cpp:390) for comparison: checkMemory + readStatus
  + powerStatusChanged + (Online→return) + bat<last → {bat<=m_powerCritical →
  QMessageBox "battery level critical"; else bat<=m_powerVeryLow → pa->alert
  "running very low"} + backupBatteryStatus==VeryLow → QMessageBox "Back-up
  battery very low". The vendor KEEPS this skeleton (readStatus/powerStatus-
  Changed/battery-thresholds) but swaps QMessageBox/pa->alert →
  NMMessageDialog::information + adds OpenLEDLight_One after each + the
  singleShot/processPID np1000 auto-action.
- ADAPTATION PLAN (next): RE the full vendor apmTimeout (0x466690-0x466c78)
  for the exact thresholds/texts/int-args + the singleShot slot + processPID
  target, then rewrite tree serverapp.cpp:390 apmTimeout (QMessageBox→
  NMMessageDialog::information + Global::OpenLEDLight_One + singleShot/
  processPID), keeping the build green (serverapp.o is in bin/qpe; NMMessageDialog
  via nm/nmmessagedialog.h + libnm; Global::OpenLEDLight_One via libqpe;
  OProcess::processPID via libopiecore2). Then the 5 vendor-only np1000
  ServerApplication methods.

### 27z-add14 apmTimeout adaptation finding: vendor texts ≠ tree texts
- The tree apmTimeout's QMessageBox texts ("The battery level is critical!",
  "The Back-up battery is very low", "The battery is running very low",
  "Keep power off until AC is restored") are **NOT present** in the vendor
  qpe strings. So the vendor apmTimeout does NOT reuse the tree's QMessageBox
  texts — its NMMessageDialog::information QStrings are built from the
  base-offset strings (base-15356 / base-15264 / etc., which are not plain
  ASCII at those offsets → likely runtime-constructed / HTML / or from an
  nm* lib). The QMessageBox→NMMessageDialog adaptation is therefore NOT a
  mechanical text swap; the vendor's exact warning texts + the int-arg
  bitmasks (1st call li v0,124=0x7c) + the OpenLEDLight_One args + the
  singleShot slot / processPID target all need RE from the vendor binary.
- CONFIRMED (27z-add12/13): the vendor apmTimeout KEEPS the tree skeleton
  (PowerStatusManager::readStatus + OpieScreenSaver::powerStatusChanged +
  battery-threshold branching) but the warning UI + np1000 actions
  (OpenLEDLight_One, singleShot(3000), processPID) are vendor-specific.
- ADAPTATION is a full RE of the vendor apmTimeout body (0x466690-0x466c78,
  1512B): decode the 3 information QString texts + int args, the 3
  OpenLEDLight_One ints, the singleShot slot string + receiver, the
  processPID target string + PID source, and the battery thresholds
  (m_powerCritical/m_powerVeryLow — likely same as tree). Then rewrite tree
  serverapp.cpp:390. This is the single biggest remaining qpe-side np1000
  method; the Launcher (52 methods) is the other big front.

### 27z-add15 apmTimeout np1000 AUTO-SHUTDOWN flow DECODED (texts Chinese + np1100_Shutdown + neplayer)
- The 3 NMMessageDialog::information warning texts are **CHINESE** (GBK):
  base-15356 (0x48c404) = 电池电量低… (≈"battery level low, please charge"),
  base-15264 (0x48c460) = 充电完成! -ish (≈"charge complete"). The np1000 is a
  CHINESE-market device; the vendor qpe ships zh translations (the tree's
  apmTimeout tr() strings are English). So the QMessageBox→NMMessageDialog
  adaptation must use the i18n/zh texts, not the tree's English.
- **The np1000 critical-battery AUTO-SHUTDOWN** (between information #2 and
  #3): puts(" =========== shutdown ============ ") (debug separator,
  base-15332) → **QTimer::singleShot(3000, <recv>, "np1100_Shutdown()")**
  (base-15296 = "1np1100_Shutdown()"; the "1" prefix = Qt2 slot-string
  encoding; recv = a0 from [GOT 0x4d1f4c]) → **OProcess::processPID(s0,
  "neplayer")** (base-15276 = "neplayer"). So on the trigger: kill the
  "neplayer" media process + schedule **np1100_Shutdown()** (one of the 5
  vendor-only ServerApplication np1000 methods) after 3 s = graceful
  auto-shutdown.
- This CONNECTS apmTimeout → np1100_Shutdown (the auto-shutdown slot) +
  neplayer (killed first). The 5 np1000 ServerApplication methods are now
  partially linked: np1100_Shutdown is called here (singleShot slot).
- ADAPTATION is now well-scoped but deeply np1000-specific: RE the full
  vendor apmTimeout (thresholds that trigger auto-shutdown, the 3 Chinese
  texts via i18n, the int-arg bitmasks, the OpenLEDLight_One args, the
  singleShot receiver + np1100_Shutdown, processPID "neplayer"), then rewrite
  tree serverapp.cpp:390 + implement np1100_Shutdown (+ the other 4 np1000
  methods). The Chinese texts + neplayer + np1100_Shutdown are vendor
  np1000 specifics (no tree equivalent).

### 27z-add16 np1000 ServerApplication power-event methods (first RE pass)
- Located the 5 vendor-only np1000 ServerApplication methods:
  np1100_Shutdown @0x46460c, powerChange(QString const&) @0x469270,
  setListenModel(bool) @0x464ae4, reloadNp1000_light @0x467d20,
  usbChange(QString const&) @0x46a494. (Plus the tree's shutdown()/
  shutdown(ShutdownImpl::Type) @0x4623c0/0x4622a8 — those ARE in the tree.)
- np1100_Shutdown (0x46460c): builds QCStrings (base-offsets) →
  **QCopEnvelope(channel, member)** + QDataStream<<int + ~QCopEnvelope →
  broadcasts a shutdown event via QCop (the np1100 auto-shutdown signal that
  apmTimeout's singleShot(3000) fires). The QCop channel/member strings at
  base-offsets (RE-FINE: decode). Also references QPEApplication::eventFilter
  region (0x464758) — may be adjacent.
- powerChange(QString const&) (0x469270): a **QPE power-event handler** —
  QString::ascii() + printf(str) (debug) + QString::lower() + operator==(
  QString, char*) comparisons (×2) → branches on the power-change event
  string (lowercased). This is the np1000 handler for QPE/System power-change
  events (AC online/offline, etc.) — RE-FINE: the compared strings + the
  branch actions.
- These are np1000 power-event integration (QCop broadcasts + QPE event
  handlers), deeply tied to the np1000 power system (libqpe) + the QPE
  event flow. Implementing them = the ServerApplication np1000 reconstruction
  (modify tree serverapp.{h,cpp} + add the methods; the vendor's ServerApp
  is tree-based per 27z-add10).
- STATUS: the np1000 ServerApplication methods are located + first-pass RE'd
  (np1100_Shutdown=QCop shutdown broadcast, powerChange=QPE power-event
  handler). Full RE (exact QCop channels/members, compared strings, branch
  actions) + the apmTimeout adaptation + implementation remain — the big
  qpe-side np1000 integration front.

### 27z-add17 np1000 power-event method strings DECODED (+ NP1000_shutdown tie-in)
- np1100_Shutdown (0x46460c): QCopEnvelope(**"QPE/System"**, **"NP1000_shutdown
  (int)"**) << int + ~QCopEnvelope. **KEY TIE-IN**: "NP1000_shutdown(int)" is
  the EXACT QCop channel+member that NMQShutDown::hide() emits (27y recon:
  NMQShutDown::hide sends QCopEnvelope("QPE/System","NP1000_shutdown(int)") +
  stops its timer). So the np1000 shutdown flow is: np1100_Shutdown (or
  apmTimeout's singleShot→np1100_Shutdown) broadcasts NP1000_shutdown(int) →
  NMQShutDown (the auto-shutdown dialog) receives it → shows the countdown →
  its hide() re-broadcasts NP1000_shutdown(int) + stops. The two reconstructed
  classes (NMQShutDown) + the np1100_Shutdown method are ONE shutdown system.
- powerChange(QString const&) (0x469270): QPE power-event handler — compares
  the lowercased event string against **"poweroff"** (operator== ×2; the ' '
  + printf are debug). Handles a QPE/System power-change event == "poweroff".
- usbChange(QString const&) (0x46a494): QPE USB-event handler — compares
  against **"CABLE-ADD"** (USB cable insertion event).
- So the np1000 ServerApplication power-event methods are QPE/QCop event
  handlers: np1100_Shutdown broadcasts NP1000_shutdown(int); powerChange/
  usbChange react to QPE power/USB events ("poweroff"/"CABLE-ADD"). These
  connect to the QPE event flow (systemMessage handles QCop QPE/System).
- RE-FINE: the int arg np1100_Shutdown broadcasts, powerChange/usbChange's
  full branch actions (what they call on match), setListenModel/reloadNp1000_
  light bodies. But the core strings + the NP1000_shutdown tie-in are decoded.

### 27z-add18 np1000 ServerApplication RE COMPLETE (setListenModel + reloadNp1000_light)
- setListenModel(bool) (0x464ae4): builds QCStrings → QCopEnvelope(channel,
  member) + QDataStream<<int (broadcasts a listen-model setting via QCop) +
  Config(QString, Config::Domain) (reads/uses a Config domain). So it broadcasts
  the np1000 "listen model" (hearing-aid? listen-mode?) setting via QCop +
  touches Config. RE-FINE: the QCop channel/member + the int + the Config keys.
- reloadNp1000_light (0x467d20): Config(QString, Config::Domain) +
  Config::setGroup(QString) + Config::readNumEntry(QString, int) — reloads the
  np1000 light/backlight setting from Config (a config-group + num-entry). So
  it reads an np1000 light config value (RE-FINE: the group/entry names + what
  it applies the value to — likely the backlight/LED via Global::OpenLEDLight_*
  or the screensaver).
- COMPLETE np1000 ServerApplication method set (all 5 RE'd):
  - np1100_Shutdown: QCop QPE/System NP1000_shutdown(int) broadcast (→ NMQShutDown).
  - powerChange(QString): QPE power-event, matches "poweroff".
  - usbChange(QString): QPE USB-event, matches "CABLE-ADD".
  - setListenModel(bool): QCop listen-model broadcast + Config.
  - reloadNp1000_light: Config reload of the np1000 light setting.
  Plus apmTimeout (27z-add13/15: Chinese battery warnings + OpenLEDLight +
  processPID("neplayer") + singleShot→np1100_Shutdown auto-shutdown).
- The np1000 ServerApplication is now FULLY RE'd (methods + apmTimeout). The
  remaining work is IMPLEMENTATION: adapt the tree serverapp.{h,cpp} (add the
  5 np1000 methods + rewrite apmTimeout with the np1000 logic) + wire the event
  connections — the first tree-source modification of the reconstruction
  (serverapp.o is already in bin/qpe; must keep the build green). The exact
  QCop channels/members, Config keys, int args, + branch actions are RE-FINE
  (decode from the vendor binary during implementation).

### 27z-add19 np1000 ServerApplication implementation scoped (tree serverapp ready)
- The tree core/launcher/serverapp.cpp ALREADY includes everything the np1000
  methods need: <qtopia/config.h> (Config — setListenModel/reloadNp1000_light),
  <qtopia/qcopenvelope_qws.h> (QCopEnvelope — np1100_Shutdown/setListenModel),
  <qtopia/power.h> (PowerStatus), <qtopia/global.h> (Global), <qmessagebox.h>,
  <qtimer.h>. ServerApplication (serverapp.h:88, :Opie::Core::OApplication) has
  apmTimeout/shutdown(Type)/shutdown/systemMessage/launcherMessage + the power
  members (m_ps/m_ps_last/m_screensaver/m_apm_timer/m_powerVeryLow/
  m_powerCritical/m_currentPowerLevel) + DesktopPowerAlerter *pa.
- So the np1000 ServerApplication implementation = ADD to serverapp.h (5 method
  decls: np1100_Shutdown/powerChange(QString)/usbChange(QString)/
  setListenModel(bool)/reloadNp1000_light) + serverapp.cpp (5 impls) + adapt
  apmTimeout (QMessageBox→NMMessageDialog + OpenLEDLight + processPID("neplayer")
  + singleShot→np1100_Shutdown) + wire the QPE event connections. This is the
  FIRST tree-source modification of the reconstruction (serverapp.o is in
  bin/qpe; keep the build green).
- RE-FINE before faithful impl: the np1100_Shutdown int arg, setListenModel's
  QCop channel/member + Config keys, reloadNp1000_light's Config group/entry,
  powerChange/usbChange branch actions, apmTimeout's Chinese texts + thresholds.
- MILESTONE: the ENTIRE np1000 power/shutdown/battery/USB system is now RE'd
  end-to-end (libqpe power system + ServerApplication np1000 methods + apmTimeout
  auto-shutdown + NMQShutDown dialog + BatteryStatus/BatteryMeter). The remaining
  work is implementation (ServerApplication np1000 + Launcher 52 methods +
  server.pro restructure) — a large phase, much of it full RE (Launcher) +
  tree-source adaptation (ServerApplication).

### 27z-add20 CORRECTION + FULL DECODE: the 5 np1000 ServerApplication methods are LARGE (dynsym sizes) + string/skeleton decode
- **CORRECTION to 27z-add18's "RE COMPLETE"**: the notes only had the FIRST-PASS
  structure (string-build + QCop + Config). The dynsym sizes show these are
  LARGE functions; the bulk (control flow, every config key, every compare
  string) was undecoded. Authoritative sizes (readelf -sW on vendor qpe):
    np1100_Shutdown()        0x46460c   252B   ✓ FULLY DECODED (below)
    eventFilter(QObject*,QEvent*) 0x464708 504B  (vendor override; key-handling)
    setListenModel(bool)     0x464ae4  3196B   skeleton+strings decoded
    reloadNp1000_light()     0x467d20  2240B   skeleton+strings decoded
    apmTimeout()             0x466690  1512B   structure+strings+statics decoded
    powerChange(QString&)   0x469270  4048B   strings decoded
    usbChange(QString&)     0x46a494  5880B   strings decoded
  (~17KB dense np1000 code; full byte-exact RE = the big remaining front.)
- **np1100_Shutdown() (252B) FULLY DECODED**:
    QCopEnvelope e("QPE/System", "NP1000_shutdown(int)");  e << 1;  (int=const 1)
  channel "QPE/System"@0x48987c, member "NP1000_shutdown(int)"@0x48c2f4. This is
  the EXACT channel+member NMQShutDown::hide() emits (27y) → ONE shutdown system.
  It is a SLOT (apmTimeout's singleShot(3000,this,"np1100_Shutdown()") fires it).
- **apmTimeout (1512B) DECODED** (state machine; strings + statics + thresholds):
  - Skeleton: *m_ps_last=*m_ps; *m_ps=readStatus(); if acStatus changed →
    OpieScreenSaver::powerStatusChanged(*m_ps) [m_screensaver=this[124]].
  - if acStatus==1 (Online): reset statics, return (tree parity).
  - else (Offline) np1000 battery state machine over 4 file-scope STATICS +
    2 thresholds this[144]/this[148] (m_powerVeryLow/m_powerCritical) +
    bat=m_ps[12] (batteryPercentRemaining):
      statics (unnamed .bss, base [0x4d1f4c]=0x4d0000; offsets):
        F  = byte @0x4d3940 (g+14656)  — a "warned/active" flag
        C0 = int  @0x4d3944 (g+14660)
        C1 = int  @0x4d3948 (g+14664)  — counter vs 13 / 11
        C2 = int  @0x4d394c (g+14668)  — counter vs 13
    (these sit between DesktopPowerAlerter::metaObj@0x4d392c and
     ChargeWidget::self@0x4d3950 → file-scope statics in vendor serverapp.cpp)
  - 3 NMMessageDialog::information(QWidget*=0, QString, 3000, 220, 124) calls
    (the 3 ints = 3000/220/124 literals) + Global::OpenLEDLight_One(-1) after
    each. Texts (GBK):
        #1 @0x48c404 "电池电量低,请及时充电!" (battery low, charge in time)
        #2 @0x48c404 (same text, 2nd call site @0x4669b0)
        #3 @0x48c460 "充电完成!" (charge complete)
  - AUTO-SHUTDOWN (between #2 and #3, @0x466a54): puts(" =========== shutdown
    ============ ")@0x48c41c → QTimer::singleShot(3000, this, "np1100_Shutdown()")
    [slot str @0x48c440 "1np1100_Shutdown()"] → OProcess::processPID("neplayer")
    @0x48c454 (kill the media process) → (then the charge-complete dialog #3).
  - backup-battery branch (@0x466b54) checks a global object's field[56]&0x4
    (GOT[0x4d269c], runtime-filled) ×2 (fields [104]/[100]) — RE-FINE (exact obj).
- **setListenModel(bool) (3196B) skeleton+strings**: Config groups "apm"@0x48c030
  /"Battery"@0x48c034/"AC"@0x48c048; 8× Config::writeEntry(QString,int),
  4× Config::setGroup, 4× QCopEnvelope + QDataStream<<int, 2× Config::write,
  2× readNumEntry. QCop members "setBacklight(int)"@0x48be58 +
  "setScreenSaverInterval(int)"@0x48abd8. Debug printfs:
  "-------iTmpLightOff=%d---------------\n", "-------iTmpDim=%d---\n",
  "-------SaveBatteryConfig=%d-----%d-----------\n". → persists the battery/AC
  power "listen model" (light-off timeout, dim, battery config) + broadcasts
  backlight/screensaver. Uses the same statics ([0x4d1f4c]) ×6. RE-FINE: flow.
- **reloadNp1000_light() (2240B) skeleton+strings**: Config group "Light"@0x48c648
  keys "Brightness"@0x48c03c/"Contrast"@0x48c650 (+ "Battery"/"AC"); 6×
  readNumEntry, 4× writeEntry, 3× setGroup. Applies to LCD HW:
  GenuineIntel::setNp1000Brightness(int) + setNp1000Contrast(int) + ODevice::inst().
  → reads np1000 LCD brightness/contrast from Config and writes the panel. RE-FINE: flow.
- **powerChange(QString const&) (4048B) strings DECODED** (QPE power-event handler;
  lowercases event, operator== ×3): compares "poweroff"@0x48c778 / "suspend"@0x48c284
  / "resume"@0x48c964. Debug: "#####%s####%s#######\n" + func-name@0x48d150.
  Drives JZ4740 HW via system()/shell scripts:
    poweroff: "/sbin/noah_net_power_manager.sh stop_service "@0x48ac18, "np1kill ap"
      @0x48c7a0, "rmmod g_file_storage;rmmod jz4740_udc"@0x48c7ac, "blackwidget"
      @0x48c828, "echo  0 > /proc/jz/rtc "@0x48c8b4(ENABLE), "echo 0 > /proc/jz/amp".
    suspend:  " echo 1 > /proc/sys/pm/suspend  "@0x48c844,
      "/sbin/noah_net_power_manager.sh suspend"@0x48c264, "echo 0 > /proc/jz/amp".
    resume:   "hotplug -> resume" dbg@0x48c96c, "qpf"@0x48c784,
      "/sbin/noah_net_power_manager.sh resume "@0x48c8c8, "resetWifiStatus()"@0x48b34c,
      "/sbin/noah_net_service_manager.sh  start_net_service telnetd"@0x48c8f0,
      "resume end!!!"@0x48c930.
  Also: ChargeWidget::instance ×4, NMTurnonDisplay::instance(bool) ×3 + exec,
  NMQPowerOff ctor, showFullScreen ×2, OpieScreenSaver::setInterval ×2,
  Global::OpenLEDLight_Cycle, QColor::setRgb, **calls setListenModel(bool) ×1**,
  QApplication::processEvents. RE-FINE: exact flow/order.
- **usbChange(QString const&) (5880B) strings DECODED** (QPE USB-event handler;
  upper()/operator+ heavy): compares "CABLE-ADD"@0x48c9a8 / "POWER-ADD"@0x48cee8 /
  "POWER-REMOVE"@0x48cef4 / "flash"@0x48c9b4; reads /proc/jz/mmc@0x48a9d0 +
  /proc/jz/mmcwp@0x48bd8c ("INSERT"/"RW"/"RO"). The np1000 **U盘模式 (USB pen-drive
  mode)** feature: NMMessageDialog "serverapp.cpp"@0x48ca8c + "您想进入U盘模式?"
  (enter USB disk mode?)@0x48ca9c, buttons "是"@0x48cab0 / "否"@0x48cab4. On yes:
  kills emulators (" killall -23/-25/-9 nflash flash dc dv sfcplayer gbcplayer
  nesplayer driller bomberclone mame"), umount -f /mnt/UsrDisk + /mnt/mmc,
  "rmmod g_file_storage; rmmod jz4740_udc", "modprobe jz4740_udc udc_debug=0;
  modprobe g_file_storage file=/dev/ssfdc1,/dev/mmcblk0" (expose storage to a PC).
  Mounts: " mount -t vfat -o codepage=936,iocharset=cp936 /dev/ssfdc1 /mnt/UsrDisk"
  (GBK cp936), "mount -o remount /mnt/UsrDisk|/mnt/mmc", " ro=0,0 "/" ro=0,1 ".
  Also: OpieScreenSaver::setIntervals ×5 + setBacklight, ChargeWidget::instance ×4,
  NMQUSBMsgBox ctor (Opie::Ui), Global::Np1000_mmc_fat_check, AppLauncher::
  isRunning + me, qt_check_pointer. RE-FINE: exact flow.
- **NEW SCRIPT np1501/scripts/qpe-strings.py**: extracts every .rodata string a
  vendor-qpe function references (tracks the string-base GOT slot [0x4d1f54]=
  0x490000 + subsequent addiu REG,REG,-N; decodes GBK). Used for all of the above.
- **STATUS**: all 6 vendor-only ServerApplication functions are now mapped at the
  string/skeleton level. np1100_Shutdown is fully decodable+implementable. The
  other 5 need full control-flow RE (≈15KB) for byte-exact impl. powerChange/
  usbChange depend on vendor classes (NMQUSBMsgBox — not yet reconstructed;
  ChargeWidget — multi-vptr blocked). Implementation = modify tree serverapp.{h,cpp}
  (first tree-source mod; keep build green). NEXT: implement np1100_Shutdown, then
  RE+impl apmTimeout, then the 4 large methods (decode flow), wiring as we go.

### 27z-add21 np1100_Shutdown IMPLEMENTED (first tree-source modification; build GREEN)
- Added to opie-vendor core/launcher (the FIRST modification of tree source in
  the reconstruction): serverapp.h `protected slots: void np1100_Shutdown();`
  (after apmTimeout) + serverapp.cpp impl:
      void ServerApplication::np1100_Shutdown() {
          QCopEnvelope e( "QPE/System", "NP1000_shutdown(int)" );
          e << 1;
      }
  QCopEnvelope already included (<qtopia/qcopenvelope_qws.h>, used throughout).
- Build GREEN: MOC regenerated (moc_serverapp.cpp: slot_tbl[5].name =
  "np1100_Shutdown()", m1_t5 = &ServerApplication::np1100_Shutdown → the
  singleShot(3000,this,"np1100_Shutdown()") call resolves). bin/qpe relinks
  1161093→1161274 B (+181 B: method + meta slot). nm -C confirms
  `T ServerApplication::np1100_Shutdown()`; string "NP1000_shutdown(int)" present.
- NOTE: slot landed at slot_tbl[5] (my placement); the vendor's exact slot ORDER
  in staticMetaObject is a byte-exactness RE-FINE (decode vendor meta-object),
  but functionally correct now.
- NEXT: RE the full apmTimeout control flow (the battery state machine: the 4
  statics F/C0/C1/C2 + thresholds this[144]/this[148] + the exact branch order
  + the backup-battery global check) → rewrite tree apmTimeout (QMessageBox→
  NMMessageDialog + the np1000 auto-shutdown) → then the 4 large methods.

### 27z-add22 GHIDRA DECOMP + apmTimeout FULLY RECONSTRUCTED (faithful C from decomp)
- **Ghidra 12.2 available** (/opt/ghidra_12.2_PUBLIC) + project np1501/ghidra-work.
  Imported the vendor qpe (analyzeHeadless -import; analysis SUCCEEDED, program
  "/qpe"). The Python postScript path fails ("not started with PyGhidra") BUT
  **scripts/ghidra-query.py decomp <rx> <out> qpe** (pyghidra, JVM) works —
  decompiled all 6 np1000 ServerApplication functions (56KB) → saved
  **re/qpe-np1000-decomp.txt** (untracked reference; reproducible). This is the
  faithful-RE unlock for the whole front (vs raw-MIPS delay-slot tracking).
- **apmTimeout (0x466690) FAITHFUL reconstruction** (from Ghidra decomp; offsets
  in `this`: m_ps=0x74, m_ps_last=0x78, m_screensaver=0x7c, m_powerVeryLow=0x90,
  m_powerCritical=0x94; PowerStatus: ac@0,bs@4,bbs@8,percentRemain@12,secsRemain@16,
  percentAccurate@20). File-scope STATICS (g=[0x4d1f4c]=0x4d0000; .bss):
    s_flag=byte@0x4d3940(g+0x3940), s_c0=int@+0x3944, s_c1=int@+0x3948, s_c2=int@+0x394c.
  GBK-text helper (static fn @0x4649fc, after toggleLight):
    QString np1000_gbk(const char* gbk){ return QTextCodec::codecForName("GBK")->toUnicode(gbk); }
    (codec name "GBK"@0x48ac70; "neplayer" uses DIRECT QString(char*) @0x4d2424, not the helper.)
  Control flow (bat = m_ps->batteryPercentRemaining()):
    *m_ps_last=*m_ps; *m_ps=readStatus();
    if (m_ps->acStatus()!=m_ps_last->acStatus()) m_screensaver->powerStatusChanged(*m_ps);
    if (ac==Online) { s_c2=0; s_c1=0; }
    if (bat <= m_powerVeryLow) {                     // 0x90
        int c2=s_c2; s_c2=c2+1; s_c0=0;
        if (c2+1>12 || s_c1>10) {                    // WARNING1 (C2>=13 || C1>=11)
            NMMessageDialog::information(0, np1000_gbk("电池电量低,请及时充电!"), 3000,220,124);
            s_c2=0; Global::OpenLEDLight_One(-1);
        }
        if (bat <= m_powerCritical) {                // 0x94
            s_c0=0; int c1=s_c1; s_c1=c1+1;
            if (c1+1>12) {                           // WARNING2 (C1>=13) + AUTO-SHUTDOWN
                NMMessageDialog::information(0, np1000_gbk("电池电量低,请及时充电!"), 3000,220,124);
                Global::OpenLEDLight_One(-1);
                puts(" =========== shutdown ============ ");
                s_c1=0; QTimer::singleShot(3000, this, "np1100_Shutdown()");
            }
        }
        s_flag=0; return;
    }
    if (m_powerCritical < bat && bat < 100) { s_c1=0; s_c2=0; s_flag=0; s_c0=0; return; }
    if (bat == 100) {                                // CHARGE-COMPLETE path
        int c0=s_c0; s_c1=0; s_c2=0; s_c0=c0+1;
        if (c0+1>1) {                                // 2-strike
            s_c0=0;
            if (s_flag==0) {
                int pid = OProcess::processPID(QString("neplayer"));
                if (pid < 1) {
                    // RE-FINE: qApp member check — A=*(int*)(qApp+0x68), B=*(int*)(qApp+0x64);
                    //   if ((A==0||(A[0x38]&4)==0) && (B==0||(B[0x38]&4)==0)) → WARNING3
                    NMMessageDialog::information(0, np1000_gbk("充电完成!"), 3000,220,124);
                    Global::OpenLEDLight_One(-1); s_flag=1; return;
                }
                s_flag=1;
            }
        }
    } else { s_c2=0; s_c1=0; s_c0=0; }
  NMMessageDialog::information(QWidget*=0, QString&, 3000, 220, 124) — matches the
  recon nm/nmmessagedialog.h surface (static int information(QWidget*,const QString&,int,int,int)).
- **DEPS for apmTimeout impl**: NMMessageDialog (nm/nmmessagedialog.h ✓), Global::
  OpenLEDLight_One (libqpe ✓), OProcess::processPID (libopiecore2 ✓), QTextCodec
  (libqte ✓), QTimer::singleShot ✓. ALL available → apmTimeout IS implementable.
  The ONE RE-FINE: the qApp+0x68/0x64 [0x38]&4 check in the charge-complete path
  (Ghidra labeled the global "qApp"; the two members + their [0x38] bit-2 flag are
  unresolved — likely a QApplication/widget state gate on showing 充电完成!).
- **DEPS for the other methods**: reloadNp1000_light needs GenuineIntel::
  setNp1000Contrast/Brightness — **present in the recon libopiecore2.so** (T syms
  @0x59bc8/0x59c74) → linkable. usbChange needs Opie::Ui::NMQUSBMsgBox — **NOT
  reconstructed** (only a comment mention in nmqpoweroff.h) → a real gap.
- **STATUS**: apmTimeout is now FULLY reconstructed (faithful C) except the one
  charge-complete qApp gate. np1100_Shutdown implemented+committed (add21). The
  decomp gives faithful reconstructions of setListenModel/reloadNp1000_light/
  powerChange/usbChange too (in re/qpe-np1000-decomp.txt) — next: decode each to
  C++, resolve the qApp gate, implement apmTimeout (build-green), then the rest.

### 27z-add23 reloadNp1000_light IMPLEMENTED (2nd tree-source mod; build GREEN) + all-5-are-slots
- **ALL 5 np1000 methods are SLOTS** (vendor meta-object signature strings):
  np1100_Shutdown(), reloadNp1000_light(), setListenModel(bool) [+ a
  setListenModel(int) string too — likely a QCop member/signal], powerChange
  (const QString&), usbChange(const QString&), apmTimeout(). So each is invoked
  via a QCop/singleShot slot string → declare as slots.
- **reloadNp1000_light() IMPLEMENTED** (opie-vendor 6708418e4; serverapp.h slot +
  serverapp.cpp). Faithful from the Ghidra decomp @0x467d20:
    Config cfgLight("apm", Config::User);  // Domain{File=0,User=1}; "apm"@0x48c030
    cfgLight.setGroup("Light");            // "Light"@0x48c648
    int brightness = cfgLight.readNumEntry("Brightness", 64);  // 0x40
    int contrast   = cfgLight.readNumEntry("Contrast", 53);    // 0x35
    GenuineIntel* gi = static_cast<GenuineIntel*>(ODevice::inst());
    gi->setNp1000Contrast(contrast);       // FIRST
    gi->setNp1000Brightness(brightness);   // SECOND
    Config cfg("apm", Config::User);
    cfg.setGroup("Battery");               // "Battery"@0x48c034
    int dim=cfg.readNumEntry("Dim",-1), lightOff=cfg.readNumEntry("LightOff",-1);
    if(dim<0)cfg.writeEntry("Dim",600); if(lightOff<0)cfg.writeEntry("LightOff",150);
    cfg.write();
    cfg.setGroup("AC");                    // "AC"@0x48c048; same Dim/LightOff ensure
    ... cfg.write();
  Two Config stack objects (cfgLight destroyed LAST = vendor auStack_5c@681;
  cfg FIRST = auStack_40@680 → reverse-ctor order). "Dim"@0x48c318/"LightOff"
  @0x48c30c (the setListenModel iTmpDim/iTmpLightOff keys).
- **GenuineIntel access**: odevice_genuineintel.h IS installed in include/opie2/
  (identical to libopie2/opiecore/device/), `GenuineIntel : public ODevice,
  public QWSServer::KeyboardFilter`, setNp1000Brightness/Contrast public
  NON-virtual (header already notes "Called from vendor qpe reloadNp1000_light").
  ODevice::inst()→ODevice* ; GenuineIntel primary base @0 → static_cast valid.
  serverapp.cpp has `using namespace Opie::Core` (line 36). #include added.
- Build GREEN: MOC slot_tbl[6]="reloadNp1000_light()"; bin/qpe 1161274→1162728 B.
- **apmTimeout** still needs the charge-complete qApp gate (qApp+0x68/0x64
  [0x38]&4 — QApplication:QObject in Qt2, no QCoreApplication; members unresolved).
  The MAIN apmTimeout logic (battery warnings + auto-shutdown) is faithful; only
  that one edge gate is RE-FINE. setListenModel/powerChange/usbChange remain
  (decomps in re/qpe-np1000-decomp.txt); powerChange/usbChange need vendor classes
  (NMQUSBMsgBox NOT reconstructed; ChargeWidget multi-vptr blocked).

### 27z-add24 setListenModel(bool) IMPLEMENTED (3rd tree mod; build GREEN)
- **setListenModel(bool)** (slot, vendor @0x464ae4, 3196B; opie-vendor 0e820f593).
  Faithful from the Ghidra decomp. Manages the np1000 "listen model" (battery
  power-save) via TWO file-scope statics (vendor .data @0x4d1f24/0x4d1f28, init -1):
    iTmpDim (g+0x1f24), iTmpLightOff (g+0x1f28).
  ON (param_1 true):
    QCopEnvelope("QPE/System","setBacklight(int)") << 0;   // backlight off
    Config cfg("apm", User); cfg.setGroup("Battery");
    iTmpLightOff = cfg.readNumEntry("LightOff",150);  iTmpDim = cfg.readNumEntry("Dim",600);
    printf("-------iTmpLightOff=%d---------------\n",iTmpLightOff);
    printf("-------iTmpDim=%d---------------\n",iTmpDim);
    if (iTmpLightOff>=1 || iTmpDim>=1) {   // (vendor: skip when both <1)
        cfg.writeEntry("LightOff",0); cfg.writeEntry("Dim",0);
        cfg.setGroup("AC"); cfg.writeEntry("LightOff",0); cfg.writeEntry("Dim",0);
        cfg.write();
        QCopEnvelope("QPE/System","setScreenSaverInterval(int)") << -1;
    }
  OFF (else):
    QCopEnvelope("QPE/System","setBacklight(int)") << -3;
    Config cfg("apm", User); cfg.setGroup("Battery");
    if (iTmpLightOff>0 || iTmpDim>0) {
        cfg.writeEntry("LightOff",iTmpLightOff); cfg.writeEntry("Dim",iTmpDim);
        cfg.setGroup("AC"); cfg.writeEntry("LightOff",iTmpLightOff); cfg.writeEntry("Dim",iTmpDim);
        cfg.write();
        printf("-------SaveBatteryConfig=%d-----%d-----------\n",iTmpLightOff,iTmpDim);
        QCopEnvelope("QPE/System","setScreenSaverInterval(int)") << -1;
    }
    iTmpDim=-1; iTmpLightOff=-1;
  Config keys/defaults: "apm"@0x48c030, "Battery"@0x48c034, "AC"@0x48c048,
  "LightOff"@0x48c30c (def 150), "Dim"@0x48c318 (def 600). QCop members
  "setBacklight(int)"@0x48be58, "setScreenSaverInterval(int)"@0x48abd8. Backlight
  values: ON→0, OFF→-3; setScreenSaverInterval→-1 (both inner branches).
- Build GREEN: #include <stdio.h> added; MOC slot_tbl[7]="setListenModel(bool)";
  statics iTmpDim/iTmpLightOff ('d' .data, init -1); bin/qpe 1162728→1166449 B.
- **RE-FINE (byte-exact)**: (1) my statics landed at 0x524eb4/0x524eb8 (linker
  placement; order SWAPPED vs vendor iTmpDim@0x4d1f24 < iTmpLightOff@0x4d1f28, and
  not adjacent to ServerApplication::allowRestart@0x4d1f20/ms_is_starting@0x4d1f21).
  (2) a **"setListenModel(int)"** string ALSO exists in the vendor meta-object
  (alongside setListenModel(bool)) — likely a signal or a QCop member emitted
  elsewhere; unresolved (the decoded METHOD is setListenModel(bool)).
- **3 of 6 np1000 methods now implemented** (np1100_Shutdown, reloadNp1000_light,
  setListenModel). Remaining: apmTimeout (needs the charge-complete qApp+0x64/0x68
  [0x38]&4 gate — QApplication non-static members are only app_argv/translators/
  session_manager; the widget cache is STATIC → gate identity unresolved), powerChange
  (calls setListenModel ✓ now; needs ChargeWidget/NMTurnonDisplay/NMQPowerOff),
  usbChange (needs Opie::Ui::NMQUSBMsgBox — NOT reconstructed).

### 27z-add25 ctor wiring (reloadNp1000_light) + systemMessage np1000 QCop dispatch DECODED
- **Constructor WIRES reloadNp1000_light**: vendor ServerApplication::
  ServerApplication (0x4685e0) calls reloadPowerWarnSettings() then
  **reloadNp1000_light(this)** (decomp line 417), then the QCopChannels,
  OpieScreenSaver, connect(qApp, volumeChanged(bool), rereadVolumes()), KeyFilter
  (many connects), rereadVolumes(), **serverApp=this** (g+0x393c=0x4d393c — right
  before the np1000 apmTimeout statics @0x4d3940), apmTimeout(this), grabKeyboard,
  ODevice::inst()->buttonForKeycode(0x7fff). Wired reloadNp1000_light() into the
  tree ctor (serverapp.cpp, after reloadPowerWarnSettings()) — build GREEN
  (bin/qpe 1166449→1166497 B). The tree ctor ALREADY has the qApp
  volumeChanged→rereadVolumes connect + QPE/Launcher channel (no change needed).
- **systemMessage np1000 QCop dispatch DECODED** (vendor systemMessage 0x46bb8c,
  a big strcmp chain; the tree's lacks these np1000 cases):
    "reloadNp1000_light()"@0x48cf48      → reloadNp1000_light()
    "NP1000_shutdown(int)"@0x48c2f4      → puts("**********************  suspend
                                            !!!!! ")@0x48d040 + powerChange("suspend")
    "setListenModel(int)"@0x48d078       → setListenModel(1 / 0)  (data-dependent)
    "net(QString,QString)"@0x48d010      → powerChange(QString)
    "setKeyboardMount(QString)"@0x48afe0 / "usb(QString)"@0x48af08 → usbChange(QString)
    "suspend()"@0x48cf78                 → power()  (the signal, NOT powerChange)
- **KEY SHUTDOWN-CHAIN TIE**: np1100_Shutdown() broadcasts QCop
  QPE/System "NP1000_shutdown(int)" → the vendor systemMessage catches it →
  puts("suspend!!!!!") + **powerChange("suspend")**. So the np1100 auto-shutdown
  flows through systemMessage into powerChange (the suspend path). NMQShutDown::
  hide() ALSO re-emits NP1000_shutdown(int) (27y) → same systemMessage→powerChange.
  ⇒ the shutdown chain DEPENDS on powerChange (BLOCKED: ChargeWidget/NMTurnon-
  Display not in the build). np1100_Shutdown is implemented but its downstream
  (powerChange) is not — the chain is incomplete until powerChange lands.
- **RE-FINE (ctor members)**: vendor ctor also inits this[0x64]=0, this[0x68]=0,
  this[0x88]=0, this[0x8c]=0, this[0x9c]|=8 — ServerApplication members the tree
  ctor may lack (np1000 additions?); not used by the 3 implemented methods; the
  vendor member ORDER also differs from the tree header (pa@0x84 vs m_ps@0x74 —
  vendor m_ps<m_ps_last<m_screensaver<m_apm_timer<pa). Byte-exact member layout
  = RE-FINE (decode vendor serverapp.h member order).
- **systemMessage RECONSTRUCTION** (add the np1000 cases to the tree systemMessage)
  is a substantial next step; the powerChange/usbChange cases are BLOCKED (deps).
  reloadNp1000_light + setListenModel cases ARE addable now.

### 27z-add26 systemMessage np1000 cases WIRED (reloadNp1000_light + setListenModel)
- Added the two ADDABLE np1000 QCop cases to the tree ServerApplication::
  systemMessage (opie-vendor 35c0bb33b): "reloadNp1000_light()"→reloadNp1000_light()
  (placed right after reloadPowerWarnSettings(), matching the vendor case order) +
  "setListenModel(int)"→`stream>>m; setListenModel(m==1)` (vendor decomp @0x46bb8c
  rel-823: `if(m==1)setListenModel(1)else setListenModel(0)`). Build GREEN
  (bin/qpe 1166497→1166657 B).
- The vendor's OTHER np1000 systemMessage cases stay BLOCKED (methods not impl):
  "NP1000_shutdown(int)"→puts("**********************  suspend !!!!! ")+
  powerChange("suspend"); "net(QString,QString)"→powerChange(QString);
  "setKeyboardMount(QString)"/"usb(QString)"→usbChange(QString). (powerChange/
  usbChange need ChargeWidget/NMTurnonDisplay/NMQUSBMsgBox — not in the build.)
- STATE: 3/6 np1000 methods implemented (np1100_Shutdown, reloadNp1000_light,
  setListenModel) + reloadNp1000_light ctor-wired + 2/6 systemMessage cases wired.
  apmTimeout = faithful main logic, RE-FINE the charge-complete qApp gate. The
  shutdown CHAIN (np1100_Shutdown→NP1000_shutdown(int)→systemMessage→powerChange
  ("suspend")) is incomplete until powerChange lands (blocked).

### 27z-add27 np1000 ServerApplication STATIC CEILING — apmTimeout/powerChange/usbChange blocked
- **apmTimeout qApp gate UNRESOLVABLE statically** (charge-complete bat==100 edge
  case): the gate reads A=*(qApp+0x68), B=*(qApp+0x64), tests A[0x38]&4 / B[0x38]&4.
  QApplication (Qt2, : QObject — NO QCoreApplication) non-static members are only
  app_argc/app_argv/quit_now/quit_code/translators(QList<QTranslator>*)/
  session_manager(QSessionManager*)/session_id(QString)/is_session_restored; the
  widget cache (main_widget/focus_widget/active_window/popupWidgets) is STATIC.
  No QObject-base size makes qApp[0x64]/[0x68] two pointers whose [0x38] is a
  meaningful flag (translators is a ~12B QList → [0x38] OOB; session_manager/
  app_argv don't fit). _WS_QWS_ adds only METHODS (no member widgets). The vendor
  libqte (fullrootfs .../qt-2.3.10/lib/libqte.so.2.3.10) is the SAME SIZE as the
  tree's (md5 differs only by build artifacts) → QApplication NOT structurally
  patched. ⇒ the gate needs RUNTIME analysis (or vendor source); DEFER apmTimeout
  (its MAIN logic — battery state machine + WARNING1/2 + auto-shutdown via
  np1100_Shutdown — is fully reconstructed in add22; only this rare gate blocks).
- **powerChange/usbChange BLOCKED (widget wall + size + not byte-exact)**: they
  need ChargeWidget / NMTurnonDisplay / Opie::Ui::NMQUSBMsgBox. NONE are in the
  build (0 syms). ChargeWidget + NMQUSBMsgBox have NO tree headers (only comment
  mentions in nmqpoweroff.h/batterystatus.h); NMTurnonDisplay has nm/nmturnondisplay.h.
  These np1000 widgets carry the vendor non-standard multi-vptr layouts (the
  documented byte-exactness wall — NMQShutDown was reconstructed FUNCTIONAL
  single-inheritance, layout RE-FINE). powerChange 4048B / usbChange 5880B. Even a
  functional reconstruction is large + NOT byte-exact → DEFER.
- **np1000 ServerApplication = 3/6 methods implemented + wired** (np1100_Shutdown,
  reloadNp1000_light [+ctor], setListenModel [+systemMessage]) — the cleanly
  implementable set is DONE. apmTimeout/powerChange/usbChange are blocked (gate /
  widget wall). This front is at its STATIC CEILING; further progress needs runtime
  RE (qemu VM — "not ours, left alone") or accepting functional (non-byte-exact)
  widget reconstruction.
- **systemMessage np1000 cases** (add25): reloadNp1000_light + setListenModel WIRED;
  NP1000_shutdown(int)/net/setKeyboardMount/usb cases BLOCKED (powerChange/usbChange).
- NEXT FRONT (pick): (a) Launcher core (52 methods, full RE — the big untouched
  qpe front); (b) server.pro restructure; (c) functional widget reconstruction
  (ChargeWidget/NMTurnonDisplay/NMQUSBMsgBox → powerChange/usbChange, non-byte-exact).

### 27z-add28 Launcher core RE STARTED — structure + status-icon mechanism decoded
- **Scoped**: vendor Launcher = 54 dynsym methods; tree Launcher (launcher.h) =
  34; ~6 "vendor-only" are moc boilerplate (className/metaObject/staticMetaObject/
  initMetaObject/tr/metaObj — any Q_OBJECT has them). Real vendor-only ≈ 19 np1000:
  procBatteryValue, procFirstStartUsb, procStatusIconClicked, procTaskChanged,
  procWifiTimeout, initStatusIcon, checkSdStatus, resetWifiStatus, wifiWillStop,
  checkAlarmClock, alarmClockMessage, cardMessage, clockMessage, newDesktop,
  flashCurrentIcon, imeLibFile, desktopLibFile, destroyIMEGUI, createIMEGUI.
  (Notes 27y already established: the vendor launcher is a DIFFERENT codebase —
  shared methods have different bodies, makeVisible 284B vs tree 24B.)
- **Decompiled 7** (Ghidra; saved re/qpe-launcher-decomp.txt): Launcher::Launcher
  (ctor 0x445cc8), initStatusIcon (0x445f34, 1980B), procTaskChanged (0x444a38,
  1648B), newDesktop (0x447eec), procBatteryValue (0x443598), resetWifiStatus
  (0x444650), checkSdStatus (0x4468e8).
- **Launcher ctor (0x445cc8) structure**: QMainWindow base ctor (name@0x48ac6c,
  flags 0x2000010). Stores THREE vptrs: this[0]=vtable+8 (primary QMainWindow),
  this[0x24]=vtable+0x214, this[0xa0]=vtable+0x240 → complex MI / vendor-internal
  layout (does NOT match the tree's `Launcher : QMainWindow, ServerInterface`
  = 2 vptrs). Members: this[0xa4]=0 (→ status-icon object ptr, set by
  initStatusIcon), this[0xb0]=Config readBoolEntry(group@0x48a2a0, key@0x48a2a8,
  def 1) (config file "apm"-ish @0x48c670), this[0xb4]=QGDict(0x11,...).
- **STATUS-ICON mechanism (the np1000 Launcher core)**: this[0xa4] = a status-icon
  object; a virtual at vtable[0x198] is `update(int type, int value)`:
    procBatteryValue(int v)   → SI->vtable[0x198](SI, 7, v)     // type 7 = battery
    resetWifiStatus()         → popen(wifi cmd @0x48acc8,"r"); fgets loop;
                                QString::toInt(base10); SI->...(...,6, val) // 6 = wifi
                                (also a second popen probe @0x...433c → type 6 val 1/2)
    procTaskChanged / procWifiTimeout / checkSdStatus / procFirstStartUsb /
    procStatusIconClicked → same status-icon update path (types per feature).
  So the vendor Launcher = tab-less (no LauncherView/LauncherTabWidget) + a np1000
  STATUS-ICON object (battery/wifi/sd/task/first-start-usb) + RunningAppBar +
  BatteryMeter + newDesktop×2 + QCop channels (createGUI, decoded 27y).
- **STRATEGIC**: the Launcher core is a MAJOR multi-week full-RE front (different
  codebase, no source baseline; complex/vendor-internal MI layout = the same
  "widget wall" territory; np1000 status-icon object class unknown → RE its vtable
  + class). Byte-exact payoff uncertain (codegen residual + stripped internal calls).
  Foundation now laid: catalog, 7 methods decompiled, ctor + status-icon mechanism
  decoded. NEXT (sustained): identify the status-icon object class (initStatusIcon
  ctor → vtable[0x198] owner), then RE initStatusIcon/procTaskChanged/newDesktop,
  then the ~19 np1000 methods, then decide integration (rewrite launcher.cpp).

### 27z-add29 Launcher RE cont. — newDesktop = dlopen plugin loader; STRATEGIC picture
- **Launcher::newDesktop(QWidget*) (0x447eec, 396B) DECODED**: a DESKTOP PLUGIN
  LOADER. Caches a dlopen handle in the global g+0x38d8 (0x4d38d8); if null →
  desktopLibFile(this)→QString→QString::local8Bit→**dlopen(path, RTLD_LAZY=1)**→
  cache handle; **dlsym(handle, sym@0x48b0a4)**→entry fn; on failure fprintf
  (stderr, dlerror). Then calls `entryFn(QWidget*)`. So the vendor Launcher
  loads its desktop via a plugin .so (ties to the vendor NEEDED **libnmdesktopbase
  .so.1**) — the desktop UI is a dynamically-loaded np1000 plugin, not in-tree.
- **initStatusIcon (0x445f34) DECODED**: reads Config(apm-ish@0x48be70, User)
  group@0x48ae50; for each (typeKey def 0, valKey def 1) readNumEntry pair with
  both != -1 → status-icon **update(type, value)** via this[0xa4]->vtable[0x198].
  Does NOT create the object (this[0xa4] set by createGUI). So initStatusIcon =
  load initial status-icon states from Config.
- **Launcher dependencies (all vendor-internal / not in-tree)**: (1) the status-icon
  object class (this[0xa4], virtual update(type,value)@vtable[0x198] — a LARGE class,
  102 vtable entries deep; type 6=wifi,7=battery; created by createGUI); (2) the
  desktop plugin .so (newDesktop dlopen → libnmdesktopbase); (3) complex/vendor-
  internal MI layout (vptrs @0/0x24/0xa0); (4) RunningAppBar + BatteryMeter
  (reconstructed, in build). createGUI (decoded 27y) wires these + QCop channels.
- **STRATEGIC PICTURE (bin/qpe byte-exact)**: the tractable high-value fronts are
  DONE — libqpe converged; bin/qpe builds green; np1000 ServerApplication 3/6
  methods + wiring (rest blocked: widget multi-vptr wall + apmTimeout qApp gate).
  The REMAINING bin/qpe = the vendor Launcher core, which is a DIFFERENT codebase
  (54 methods, full RE from stripped binary) depending on MULTIPLE vendor-internal
  pieces (status-icon class, desktop plugin lib, non-standard MI layout) — a
  MAJOR multi-week/multi-session front, byte-exact payoff uncertain (codegen
  residual + nameless internal calls + the vendor-layout walls that already block
  the widgets). The ~360 "shared" symbols (Server/AppLauncher/FirstUse/
  DocumentList/Calibrate/QCopBridge) are presumably in-tree (verify) — the more
  tractable sub-front IF the Launcher proves infeasible.
- **FOUNDATION LAID for the Launcher front**: catalog, qpe-resolve.py + qpe-strings
  .py + Ghidra decomp workflow, 7 Launcher methods decompiled (re/qpe-launcher-
  decomp.txt), ctor + status-icon mechanism + newDesktop plugin-loader decoded.
  NEXT (sustained, if pursued): identify the status-icon class (createGUI's
  `this[0xa4] = new <Class>` → vtable[0x198] owner) + whether libnmdesktopbase /
  the status-icon widget are reconstructable or hit the vendor-layout wall.

### 27z-add30 shared-class verification (AppLauncher) — the Launcher CLASS is the lone full-RE front
- **AppLauncher vendor vs tree (clean demangled compare)**: vendor 26 methods,
  tree 18 decls (+moc ≈ 26). **17 method NAMES shared** (connected,
  createQuickLauncher, event, execute, executeBuiltin, isRunning, kill, launched,
  newQcopChannel, pidForName, processExited, received, removedQcopChannel,
  signalHandler, sigStopped, terminated, timerEvent). Vendor-only = moc boilerplate
  (initMetaObject/metaObj/staticMetaObject/tr/me/C1/D0/D1) + **exappExecute,
  xxExecute** (2 real adds). Tree-only = **runningApplications** (vendor dropped).
  ⇒ AppLauncher is LARGELY IN-TREE with a SMALL vendor delta (add exappExecute/
  xxExecute, drop runningApplications). (CAVEAT: names match; bodies unverified —
  the Launcher CLASS taught that same-name methods can have different bodies, so
  verify bodies when touching these.)
- **STRATEGIC CONCLUSION**: the remaining bin/qpe work concentrates on the
  **Launcher CLASS** (the one genuinely-different codebase — 54 methods, full RE
  from stripped binary, vendor-internal MI layout @0/0x24/0xa0, status-icon class
  + desktop-plugin (libnmdesktopbase) deps — MAJOR multi-week front, uncertain
  byte-exact payoff). The OTHER shared classes (AppLauncher/FirstUse/DocumentList/
  Server/Calibrate/QCopBridge/PackageSlave/...) are largely in-tree with small
  vendor deltas (the more tractable sub-front). np1000 ServerApplication 3/6 done
  (rest blocked: widget wall + qApp gate). Widgets blocked (multi-vptr wall).
- **PATH FORWARD (options)**: (a) the Launcher-class full RE (multi-week, the big
  payoff); (b) the small shared-class deltas (exappExecute/xxExecute etc. — verify
  bodies, tractable); (c) server.pro restructure (align NEEDED: drop
  opieui2/opiesecurity2/qrsync, add nmdesktopbase/recorder/dl — needs the tab UI
  excluded + widgets done); (d) runtime RE (qemu VM) for the blocked apmTimeout
  qApp gate / widget layouts. The tractable high-value static work (libqpe, np1000
  ServerApplication) is COMPLETE.

### 27z-add31 CORRECTION to add30 — the shared-class deltas are NOT small (AppLauncher carries ~15KB vendor-only)
- **add30's "AppLauncher largely in-tree" was too optimistic** (it compared method
  NAMES; bodies/adds are large). Ghidra + dynsym sizes:
    AppLauncher::execute(QString,QString,bool)   vendor 7492B  |  TREE build 8276B
    AppLauncher::exappExecute(...)               vendor 7592B  |  TREE: ABSENT
    AppLauncher::xxExecute(...)                  vendor 7552B  |  TREE: ABSENT
  - execute sizes DIFFER (tree 8276 vs vendor 7492, −784B) — ambiguous: vendor
    source change OR codegen/inlining variance (the vendor toolchain ≠ the tree
    mipseltools-gcc412 build; libqpe had codegen-state size residuals). NOT
    conclusive either way without a body diff.
  - exappExecute + xxExecute are VENDOR-ONLY and HUGE (~7.5KB EACH, ~1900 MIPS
    insns) — they are NOT small additions; reconstructing them is major RE.
- ⇒ the "tractable small shared-class delta" option (add30) is DEAD. AppLauncher
  alone carries ~15KB of vendor-only execute variants + a possibly-changed execute.
  Combined with add28-30: the ENTIRE vendor core/launcher (Launcher 54 methods +
  AppLauncher execute-variants + ServerApplication + widgets) is a large RE front;
  the shared classes are NOT drop-in in-tree equivalents.
- **REVISED STRATEGIC PICTURE**: the tractable high-value STATIC work is COMPLETE
  (libqpe converged; np1000 ServerApplication 3/6 + wiring). Everything remaining
  is MAJOR (Launcher class 54-method full RE; AppLauncher ~15KB execute variants)
  or BLOCKED (widgets multi-vptr wall; apmTimeout qApp gate needs runtime RE).
  Byte-exact bin/qpe is a sustained multi-week/multi-session front with several
  vendor-internal walls; it is NOT closable by small deltas.
- **WHAT THE COMPLETED WORK DELIVERS**: a build-green bin/qpe with the np1000 power
  subsystem integrated (np1100_Shutdown auto-shutdown broadcast, reloadNp1000_light
  LCD brightness/contrast + ctor-wired, setListenModel battery power-save, the
  systemMessage QCop cases) — functional np1000 power management, though the binary
  is not yet byte-exact (the vendor Launcher/AppLauncher/widgets remain).
- **PATH (honest)**: (a) commit to the multi-week Launcher-class + AppLauncher-
  variants RE (the big payoff, uncertain, may hit vendor walls); (b) runtime RE
  (qemu VM) to crack the blocked widget layouts + apmTimeout gate; (c) treat the
  current build-green np1000-integrated bin/qpe as the deliverable and document the
  residual vendor-only front. No small/tractable delta remains.

### 27z-add32 createGUI DECODED — Launcher members + the status-icon lives in the desktop PLUGIN (libnmdesktopbase)
- **Launcher::createGUI (0x448078, 1440B) fully decoded** (refines 27y). The vendor
  Launcher (tab-less) builds + wires:
    this[0xa4] = **newDesktop(this,this)** result — the DESKTOP object from the
                 dlopen'd plugin (newDesktop → dlopen libnmdesktopbase → dlsym →
                 entryFn(QWidget)); retried in a `while(this[0xa4]==0)` loop with
                 sleep(2) on failure. **The status-icon update(type,value)@vtable
                 [0x198] (procBatteryValue type7 / resetWifiStatus type6 / etc.) is
                 a method of THIS desktop-plugin widget** → the np1000 status-icon
                 bar lives inside libnmdesktopbase (a vendor binary), NOT in qpe.
    this[0xa8] = **new BatteryMeter** (0x40B) + connect(setBatteryIcon→...)
    this[0xac] = **new RunningAppBar** (0x3cB) + connect(...)
    this[0xd0] = 0; clear(this[0xb4] QGDict); initStatusIcon(this);
    Launcher vtable[0x190](this, this[0xa4]) (a virtual using the desktop);
    installEventFilter(qApp, this);
    4× QCopChannel(new 0x28): "QPE/System"@0x48987c→systemMessage + 3 more
      (@0x48b14c/@0x48b190/@0x48aa00 → clock/alarm/net messages per 27y) +
      singleShot(100, this, @0x48b13c); checkAlarmClock(this).
  Launcher members: 0xa4 desktop, 0xa8 BatteryMeter, 0xac RunningAppBar, 0xb0 bool
  (ctor readBoolEntry), 0xb4 QGDict, 0xd0 int.
- **IMPLICATION (Launcher feasibility)**: the vendor Launcher = desktop-plugin
  widget (libnmdesktopbase, vendor binary) + BatteryMeter + RunningAppBar (both
  reconstructed, in build) + the np1000 status-icon (INSIDE the plugin widget) +
  complex/vendor-internal MI (vptrs 0/0x24/0xa0) + 54 methods. Reconstructing it
  needs the libnmdesktopbase widget class (headers/enums from the vendor binary —
  the nm* libs are "linkable from rootfs; headers to reconstruct" per 27y) AND the
  MI layout resolved. So the Launcher front is gated on RE'ing the vendor desktop
  plugin widget class — a major sub-front on top of the 54 methods.
- **STATUS**: Launcher RE foundation is now deep (catalog, 8 methods decompiled:
  ctor/initStatusIcon/procTaskChanged/newDesktop/procBatteryValue/resetWifiStatus/
  checkSdStatus/createGUI; structure + status-icon-in-plugin + MI layout + members
  all decoded). The front is fully MAPPED but MAJOR (54 methods + desktop-plugin
  widget class + MI layout), byte-exact payoff uncertain. No implementation step is
  unblocked without first RE'ing the desktop-plugin widget (libnmdesktopbase).

### 27z-add33 server.pro NEEDED delta + libnmdesktopbase/librecorder availability
- **Vendor qpe NEEDED vs current tree build** (readelf -d):
    vendor:   libqpe libopiecore2 libnmturnon libpthread libNMEDESKTOPBASE libnm
              libRECORDER libfreetype libmadplayer libqte libstdc++ libm libgcc_s
              libc libDL
    current:  libqpe libopiecore2 libOPIEUI2 libOPIESECURITY2 libfreetype libnm
              libnmturnon libmadplayer libpthread libqte libstdc++ libm libgcc_s
              libc libCRYPT
  ⇒ server.pro restructure: ADD libnmdesktopbase + librecorder + libdl; DROP
    libopieui2 + libopiesecurity2 + libqrsync + libcrypt. Dropping opieui2/
    opiecurity2/qrsync REQUIRES excluding the code that uses them — the vendor
    launcher is TAB-LESS (no LauncherView/LauncherTabWidget; 27y), so the tab UI
    (launcherview.cpp/launchertab.cpp, which pull opieui2) must be excluded first.
    The restructure is therefore TIED to the tab-less Launcher reconstruction.
- **Availability**: libnmdesktopbase.so.1.0.0 + librecorder.so.1.0 ARE in the
  rootfs (fullrootfs/mnt/ProgFS/QtPalmtop/lib/) — analyzable vendor binaries (the
  desktop-plugin widget class lives in libnmdesktopbase; headers/enums to
  reconstruct from it). libnm/libnmturnon already copied to qt-2.3.10/lib.
- **LAUNCHER FEASIBILITY PICTURE (consolidated add28-33)**: the vendor Launcher is
  fully MAPPED (54 methods; ctor/initStatusIcon/procTaskChanged/newDesktop/
  procBatteryValue/resetWifiStatus/checkSdStatus/createGUI decompiled; members
  0xa4 desktop-plugin/0xa8 BatteryMeter/0xac RunningAppBar/0xb0 bool/0xb4 QGDict;
  status-icon update(type,val)@vtable[0x198] lives in the libnmdesktopbase plugin
  widget; complex/vendor-internal MI vptrs 0/0x24/0xa0). Reconstructing it = RE the
  54 methods + the libnmdesktopbase desktop-plugin widget class + resolve the MI
  layout — a MAJOR multi-week sub-front, byte-exact payoff uncertain (MI layout may
  be a vendor wall like the widgets). server.pro restructure follows (tab-less).
- **BOTTOM LINE**: tractable high-value static work is COMPLETE (libqpe converged;
  np1000 ServerApplication 3/6 + wiring = functional np1000 power subsystem in a
  build-green bin/qpe). The remaining bin/qpe (Launcher class + desktop plugin +
  AppLauncher variants + widgets + apmTimeout gate) is a sustained multi-week front
  gated on the libnmdesktopbase widget RE + the vendor MI-layout walls. No small
  delta or unblocked impl step remains.

### 27z-add34 status-icon class IDENTIFIED = NMDesktopBase (libnmdesktopbase, small/tractable)
- **libnmdesktopbase.so.1.0.0** (rootfs, 17780 B — SMALL) = one class **NMDesktopBase**
  (17 methods). It IS the desktop-plugin widget (newDesktop dlopen→dlsym→entry
  returns an NMDesktopBase). Methods:
    NMDesktopBase(QWidget*, char const*, uint)  (ctor; Q_OBJECT)
    **setStatusIcon(int, int)**   ← the vtable[0x198] target (procBatteryValue
    **clickStatusIcon(int, int)**    type7 / resetWifiStatus type6 / etc. call it)
    applicationAdded(QString, AppLnk), newView(QString, QPixmap, QString),
    setTask(AppLnk, int), setAllTask(int), resetDesktopBg(), className, tr×2,
    staticMetaObject, initMetaObject, ~NMDesktopBase×3.
  So the np1000 STATUS-ICON BAR (battery/wifi/sd/task icons) = NMDesktopBase::
  setStatusIcon/clickStatusIcon, inside libnmdesktopbase (vendor binary).
- **TRACTABILITY**: libnmdesktopbase is SMALL (17KB, 17 methods, one class) — its
  header is reconstructable (unlike the big widget-wall classes). It is vendor-only
  (no tree source) but LINKABLE from the rootfs. So the Launcher's status-icon
  dependency is a tractable sub-front (reconstruct NMDesktopBase header + link the
  vendor .so), NOT a hard wall.
- **LAUNCHER FRONT — consolidated feasibility**:
    tractable: NMDesktopBase header (17 methods, small) + link libnmdesktopbase.
    major:      the 54 Launcher methods (full RE, different codebase).
    RISK/WALL:  the Launcher MI layout (vptrs 0/0x24/0xa0 — QMainWindow primary @0
                is large, so a 2nd vptr @0x24 inside it is non-standard MI; needs
                detailed vtable/typeinfo analysis to confirm it's producible — may
                be a vendor wall like the np1000 widgets).
  ⇒ the Launcher is reconstructable IN PRINCIPLE (NMDesktopBase tractable, methods
  RE-able) but gated on resolving the MI layout (potential wall) + the 54-method RE.
- **STATUS**: status-icon class identified (NMDesktopBase). The Launcher front is
  fully mapped end-to-end (structure, createGUI, status-icon, newDesktop plugin,
  MI layout, members, AppLauncher variants, server.pro delta, lib availability).
  It is a MAJOR multi-week front; the only hard unknown is the MI layout (wall?).

### 27z-add35 CORRECTION — the Launcher MI layout is STANDARD (producible), NOT a wall
- **add34 flagged the Launcher MI layout (vptrs @0/0x24/0xa0) as a potential
  vendor wall** ("a 2nd vptr @0x24 inside the large QMainWindow primary is
  non-standard MI"). **WRONG — corrected by comparing the TREE's Launcher ctor**:
    tree Launcher::Launcher (0x465fcc, compiled from launcher.cpp = standard C++):
      QMainWindow base ctor(this@0) → stores s3[0]=vtable+8, s3[160]=vtable+0x238,
      s3[36]=vtable+0x20c  → vptrs at object offsets **0 / 36 / 160**.
    vendor Launcher::Launcher (0x445cc8):
      QMainWindow base ctor(this@0) → s1[0]=vtable+8, s1[36]=vtable+0x214,
      s1[160]=vtable+0x240  → vptrs at object offsets **0 / 36 / 160**.
  **IDENTICAL object layout (0/36/160).** The tree's is standard C++ (gcc-compiled
  from `class Launcher : public QMainWindow, public ServerInterface`), so the
  vendor's 3-vptr layout is PRODUCIBLE — NOT a vendor wall. (The vtable-internal
  offsets differ — tree +8/+0x20c/+0x238 vs vendor +8/+0x214/+0x240 — because the
  vtable CONTENT differs (different virtual-method sets/sizes), but the OBJECT
  layout (vptr offsets) is the same.)
- **IMPLICATION (Launcher feasibility — de-risked)**: the vendor Launcher has the
  SAME class hierarchy / object layout as the tree's Launcher (same bases → same
  0/36/160 vptr layout). So the vendor launcher.cpp is NOT "a fundamentally
  different codebase with an unproducible layout" — it's the SAME Launcher class
  hierarchy (QMainWindow + ServerInterface + the 3rd vptr source) with DIFFERENT
  method BODIES (np1000 mods: makeVisible 284B runs NMTurnonDisplay, etc.) + the
  ~19 np1000 methods. Reconstruction = adapt the tree launcher.cpp's Launcher to
  the vendor's method bodies + add the np1000 methods + drop the tab UI — NOT a
  from-scratch different-codebase RE. The MI-layout wall concern is RESOLVED.
- **REVISED Launcher front**: tractable-in-principle (layout matches the tree's;
  NMDesktopBase small/tractable). The work = RE the ~54 vendor Launcher method
  BODIES (they differ from the tree's) + the np1000 methods + NMDesktopBase header
  + tab-less restructuring of launcher.cpp + server.pro. Still MAJOR (54 method
  bodies) but NOT blocked by a layout wall. The status-icon (NMDesktopBase) +
  newDesktop (dlopen libnmdesktopbase) + createGUI wiring are decoded (add32/34).
- **NET**: the two "walls" I'd flagged (widget multi-vptr, Launcher MI) — the
  Launcher MI is RESOLVED (standard). The widget multi-vptr wall (NMQ*/ChargeWidget
  secondary @36 INSIDE a QDialog primary) remains distinct/unresolved (those are
  the np1000 widget classes, a different case from the Launcher's standard layout).

### 27z-add36 Launcher RE cont. — 18/54 methods decompiled; np1000 status handlers decoded
- **Decompiled 10 more** (Ghidra; saved re/qpe-launcher2-decomp.txt): procWifiTimeout,
  procStatusIconClicked, procFirstStartUsb, checkAlarmClock, clockMessage,
  alarmClockMessage, cardMessage(2720B), imeLibFile(984B), desktopLibFile(984B),
  flashCurrentIcon. **18/54 Launcher methods now decompiled** (ctor, createGUI,
  initStatusIcon, procTaskChanged, newDesktop, procBatteryValue, resetWifiStatus,
  checkSdStatus + these 10).
- **np1000 status handlers DECODED**:
    procStatusIconClicked(int type, int val) (600B): printf debug; if type<9 →
      **9-handler jump table** @0x48b3b0 (table[type]()) — the status-icon CLICK
      dispatcher (type = which icon: battery/wifi/sd/task/...).
    procWifiTimeout() : if this[0xc4]==0 → system(<cmd@0x48ac18>) + singleShot
      (1000, this, <retry@0x48ac48>) — a wifi shell-command retry loop.
    procFirstStartUsb() : fopen(<file@0x48aee8>,"r") + fscanf + strstr(<@0x48aef8>);
      if found → QCopEnvelope("QPE/System","usb(QString)") << QString(<@0x48af18>)
      — broadcasts the USB event (→ systemMessage "usb(QString)" → usbChange, add25).
    procBatteryValue(int v) → SI->setStatusIcon(7, v) (battery icon, add32/34);
    resetWifiStatus() → popen(wifi cmd)+fgets+toInt → SI->setStatusIcon(6, val).
- **Launcher members (refined)**: 0xa4 desktop-plugin(SI), 0xa8 BatteryMeter,
  0xac RunningAppBar, 0xb0 bool, 0xb4 QGDict, 0xc4 (wifi-timeout flag, int), 0xd0 int.
- **STATUS**: the Launcher RE knowledge base is substantial (18/54 methods, all the
  np1000 status/message handlers + createGUI + ctor decoded). The reconstruction
  (tab-less launcher.cpp adaptation + NMDesktopBase + 54 method bodies) remains a
  MAJOR multi-week front, but it is now well-mapped (layout standard/add35, status
  icon=NMDesktopBase, mechanism decoded). No unblocked impl step; the Launcher is
  the sustained next front.

### 27z-add37 Launcher tab-less stub pattern + wifi timer; ~23/54 methods decompiled
- **Decompiled 7 more** (re/qpe-launcher3-decomp.txt): typeRemoved, applicationAdded,
  destroyIMEGUI, wifiWillStop, showTab, createIMEGUI(396B), executing(440B).
  **~23/54 Launcher methods decompiled.**
- **TAB-LESS STUB PATTERN CONFIRMED** (vendor Launcher drops the tree's tab/document
  logic):
    typeRemoved(QString)      → **empty stub** (`return;`)  [tree: 704B]
    destroyIMEGUI()           → **empty stub**               [tree has IME GUI]
    applicationAdded(QString,AppLnk) (32B) → forwards to the DESKTOP PLUGIN:
        (**(this[0xa4])[0x194])()  — SI->vtable[0x194]() (NMDesktopBase handles it)
    showTab(QString) (28B)    → **raise()** only (no tabs to switch; tree: tab select)
  So the vendor Launcher's "shared" methods are stubs/forwards (the real work moved
  into the desktop plugin + the np1000 methods).
- **wifiWillStop() (216B)**: if this[0xd0]==0 → new QTimer(0x2c) + connect
  (@0x48ab20 → this @0x48ab7c) + this[0xd0]=timer + **timer->start(180000, singleShot
  =1)**; else timer->start(180000,1). So a **180 s (3 min) wifi-stop timeout timer**
  (member this[0xd0] = QTimer*, NOT int) → on fire → procWifiTimeout (system cmd
  + singleShot(1000) retry, add36). Wifi suspend/resume power management.
- **Launcher members (refined)**: 0xa4 desktop-plugin SI, 0xa8 BatteryMeter,
  0xac RunningAppBar, 0xb0 bool, 0xb4 QGDict, 0xc4 wifi-timeout flag (int),
  **0xd0 wifi-stop QTimer***, + the 3-vptr MI layout (0/36/160, standard/add35).
- **createIMEGUI(396B) + executing(440B)** decompiled (saved; not yet read in detail).
- **STATUS**: the vendor Launcher is now well-characterized: tab-less (stubs/forwards
  to the desktop plugin), np1000 status-icon/WiFi/USB/task handlers (NMDesktopBase
  status bar), standard MI layout. Reconstruction = adapt the tree launcher.cpp:
  stub the tab methods, add the np1000 methods + NMDesktopBase desktop, wire the
  wifi/battery/usb/status-icon machinery. MAJOR but well-mapped. ~23/54 methods
  decompiled; remaining are mostly moc boilerplate + stubs + a few shared.

### 27z-add38 Launcher FULLY characterized — ~41/54 methods; shared methods mostly 8B stubs
- **Decompiled/size-classified the remaining 18 shared methods** (re/qpe-
  launcher4-decomp.txt). **~41/54 Launcher methods now characterized** (rest = moc
  boilerplate: className/metaObject/staticMetaObject/tr/initMetaObject/metaObj).
- **STUB PATTERN (tab-less)** — these vendor shared methods are **8B empty stubs**
  (tree's are large): aboutToAddBegin, aboutToAddEnd, allApplicationsRemoved,
  allDocumentsRemoved, applicationScanningProgress, documentAdded, documentChanged,
  documentRemoved, documentScanningProgress, storageChanged. (typeRemoved/
  destroyIMEGUI also stubs, add37.) → the vendor Launcher DROPS the tree's
  app/document/tab scanning + change machinery entirely.
- **REAL-LOGIC shared methods** (need RE during reconstruction): **select (1460B)**,
  **eventFilter (500B)**, viewSelected (320B), properties (248B),
  applicationStateChanged (56B), typeAdded (32B). (Plus the decoded createGUI
  (1440B), makeVisible (284B), systemMessage (3864B), and the np1000 methods.)
- **LAUNCHER COMPLETE PICTURE**: vendor Launcher = tab-less QMainWindow+ServerInterface
  (standard MI 0/36/160, add35) + desktop-plugin (NMDesktopBase @this[0xa4], the
  status-icon bar + applicationAdded forward) + BatteryMeter (0xa8) + RunningAppBar
  (0xac) + np1000 status/wifi/usb/task/alarm-card handlers (all decompiled) +
  select/eventFilter/viewSelected/properties (real logic) + wifi-stop timer (0xd0).
  The tree's tab/document machinery is stubbed out.
- **RECONSTRUCTION (well-mapped, MAJOR)**: adapt the tree launcher.cpp → stub the
  ~12 tab/document methods, add the np1000 methods + NMDesktopBase desktop + wifi
  timer, RE select/eventFilter/viewSelected/properties bodies, drop LauncherView/
  LauncherTabWidget (tab UI) from the build, link libnmdesktopbase. The knowledge
  base is COMPLETE (~41 methods characterized); the build is the sustained effort.
- **STATUS**: the entire vendor Launcher is now characterized (structure, members,
  MI layout standard, stub pattern, np1000 handlers, desktop-plugin integration,
  real-logic methods identified). bin/qpe stays build-green (tree-based + np1000
  ServerApplication). The Launcher reconstruction is the major remaining front,
  fully mapped and ready.

### 27z-add39 Launcher-recon prerequisite: NMDesktopBase interface + nm* header pattern
- **No NMDesktopBase header in the tree** (grep: 0 refs; nm/ has only nmmessagedialog.h
  + nmturnondisplay.h). The Launcher reconstruction must CREATE nm/nmdesktopbase.h,
  following the **nm* header pattern** (nmturnondisplay.h: "RECONSTRUCTED from the
  vendor libnmturnon.so export table + qpe import signatures … declares the surface
  qpe links against so the reconstructed sources compile + link; base class +
  semantics inferred").
- **libnmdesktopbase.so.1.0.0** (rootfs, 17780 B): NMDesktopBase is **MI with a
  secondary base at offset 36** — the export `_ZThn36_N13NMDesktopBaseD0Ev` (V
  thunk, deleting-dtor at this-36) proves a base subobject @36. Same "secondary@36"
  shape as the Launcher's STANDARD MI layout (add35) → likely producible, but the
  exact bases need the vtable/typeinfo (.data.rel.ro @0x43800, 536 B) to confirm.
- **qpe calls NMDesktopBase via VTABLE offsets, not linked symbols**: newDesktop
  dlopens libnmdesktopbase → dlsym entry → returns the desktop object (this[0xa4]);
  the Launcher calls its virtuals by raw offset — setStatusIcon at vtable[0x198]
  (index 102), applicationAdded-forward at vtable[0x194] (index 101). So the recon
  header's class hierarchy + virtual ORDER must place setStatusIcon at index 102 to
  be byte-exact (a functional call works with any correct decl; byte-exact needs the
  matching vtable layout). NMDesktopBase methods (17): setStatusIcon(int,int),
  clickStatusIcon(int,int), applicationAdded(QString,AppLnk), newView(QString,
  QPixmap,QString), setTask(AppLnk,int), setAllTask(int), resetDesktopBg(), +
  moc (className/metaObject/staticMetaObject/tr/initMetaObject) + ctor(QWidget*,
  char*,uint)/dtors.
- **RECON PREREQ mapped**: to reconstruct the vendor Launcher I must (1) create
  nm/nmdesktopbase.h (NMDesktopBase decl, vtable layout matching → index 102),
  (2) adapt launcher.cpp (stub the ~12 tab methods, add the np1000 methods, wire
  NMDesktopBase + wifi timer), (3) RE select(1460B)/eventFilter(500B)/viewSelected
  (320B)/properties(248B), (4) server.pro link libnmdesktopbase + exclude the tab
  UI. All prerequisites are now characterized; the build is the sustained effort.

### 27z-add40 NMDesktopBase structure (libnmdesktopbase) — QWidget-derived, MI, createNMDesktop entry
- **NMDesktopBase : QWidget** — libnmdesktopbase imports ONLY `QWidget::QWidget
  (QWidget*, char*, uint)` + `~QWidget` as base ctors (NEEDED: libqte/libstdc++/
  libm/libgcc_s/libc only). The ctor (0x2ec8) calls QWidget::QWidget(this@0,
  parent, name, flags), then stores TWO vptrs: this[0]=vtable+8 (primary) +
  this[36]=vtable+0x1b8 (secondary @36) → **MI with a secondary base @36** — the
  SAME "secondary@36" shape as the Launcher's standard MI (add35). (The exact
  second base is unclear — only QWidget's ctor is imported, so the 2nd base is
  inline/empty-ctor or a pure interface; the vtable is relocated (.data.rel.ro
  statically zero) so the layout needs runtime/reloc analysis to fully pin.)
- **Entry point = `createNMDesktop`** (the dlsym symbol newDesktop resolves;
  createNMDesktop() constructs + returns the NMDesktopBase). qpe stores it at
  Launcher this[0xa4] and calls its virtuals by vtable offset: setStatusIcon@
  vtable[0x198] (index 102), applicationAdded-forward@vtable[0x194] (index 101).
- **RECON implication (nm/nmdesktopbase.h)**: the header must declare NMDesktopBase
  with a hierarchy + virtual ORDER that places setStatusIcon at vtable index 102
  (for byte-exact vtable calls). Since NMDesktopBase : QWidget (+ MI secondary@36),
  the index-102 position depends on QWidget's virtual count + NMDesktopBase's
  virtual order — pinning it exactly needs the relocated vtable (runtime/reloc
  analysis) OR matching the vendor's decl empirically. A FUNCTIONAL header (NM
  DesktopBase : QWidget + the 17 methods) compiles + links + calls correctly, but
  the vtable index (hence byte-exactness) needs the layout pinned. This is the
  main open sub-prereq for the Launcher reconstruction.
- **STATUS**: NMDesktopBase characterized (QWidget-derived, MI, createNMDesktop,
  vtable-call mechanism, 17 methods). The Launcher reconstruction prereqs are all
  mapped; the one open item is the exact NMDesktopBase vtable layout (index 102)
  for byte-exact status-icon calls. Reconstruction remains the major build phase.

### 27z-add41 NMDesktopBase vtable RESOLVED — setStatusIcon at index 102 (primary vptr = D1)
- **The add40 vtable-index discrepancy is RESOLVED** by sorting libnmdesktopbase's
  .data.rel.ro relocations (0x43800–0x43a18) by address. The NMDesktopBase ctor
  stores this[0]=vtable+8; resolving qpe's call: procBatteryValue does
  SI->vtable[0x198](SI,7,val) → setStatusIcon is at primary_vptr + 0x198. Working
  back: primary_vptr = 0x439d0(setStatusIcon) − 0x198 = **0x43838 = NMDesktopBase::
  D1** (the complete-object destructor) — exactly the Itanium-ABI convention (the
  vptr points at the first virtual function = D1). ✓ CONFIRMED: **setStatusIcon is
  at primary-vtable index 0x198/4 = 102**; applicationAdded-forward (qpe
  vtable[0x194]) = index 101.
- **vtable order (from vptr=D1@0x43838)**: D1(0), D0(1), QWidget::event(2),
  QObject::eventFilter(3), NMDesktopBase::metaObject(4), className(5), QWidget::
  setName(6), QObject::insertChild/removeChild, NMDesktopBase::initMetaObject,
  QObject timer/child/connect/disconnectNotify, then the QWidget virtual block
  (setEnabled…setGeometry…event handlers…), …, NMDesktopBase::setStatusIcon(102),
  setAllTask, resetDesktopBg, clickStatusIcon, … So NMDesktopBase : QWidget with
  the Q_OBJECT virtuals (metaObject/className/initMetaObject) early + its own
  virtuals (setStatusIcon et al.) after QWidget's ~97 virtuals → index 102.
- **The QGList virtuals at 0x43808–0x43828** (QGList::count/clear/D1/D0,
  QCollection::newItem/deleteItem/compareItems, QGList::read/write) are a SEPARATE
  vtable (index −12..−4 from D1) — libnmdesktopbase emits a QGList vtable (NM
  DesktopBase likely holds/uses a QGList), NOT NMDesktopBase's primary base.
- **OPEN (MI second base @36)**: the ctor also stores this[36]=vtable+0x1b8
  (=0x439e8) → a SECONDARY vptr, so NMDesktopBase has a 2nd base subobject @36
  (the _ZThn36_QWidget::scanLine/bytesPerLine thunks + QPaintDevice::cmd relocs
  near 0x439e0 support a paint/collection-ish 2nd base). The 2nd base's identity
  is unresolved (only QWidget's ctor is imported → the 2nd base has an inline/
  empty ctor). For the recon header (nm/nmdesktopbase.h): NMDesktopBase : QWidget
  + the virtual methods in vtable order places setStatusIcon at index 102 IF the
  2nd base @36 is reproduced; a QWidget-only decl would shift the index. The 2nd
  base needs resolving (or empirical vtable matching during the build) for
  byte-exact status-icon calls.
- **STATUS**: the status-icon call mechanism is now fully understood (setStatusIcon
  @vtable[102], primary vptr=D1). The NMDesktopBase header recon is unblocked for
  the PRIMARY vtable (QWidget + virtuals → index 102) but the MI 2nd-base@36 is an
  open sub-item. The Launcher reconstruction remains the major phase.

### 27z-add42 Launcher recon step 1 DONE — nm/nmdesktopbase.h created (vtable-resolved)
- **nm/nmdesktopbase.h CREATED** (opie-vendor 865ea011d) — the NMDesktopBase
  desktop-plugin interface header, the first Launcher-reconstruction artifact.
  Reconstructed from libnmdesktopbase exports + vtable relocs (add39/41). Syntax-
  checks clean (mipsel-linux-g++ -fsyntax-only). Standalone prerequisite (like
  nmturnondisplay.h/nmmessagedialog.h — NOT in server.pro until the Launcher wires
  it + links libnmdesktopbase); bin/qpe unchanged (1166657 B, green).
- **vtable resolved into the header**: NMDesktopBase : QWidget + Q_OBJECT; own
  virtuals in vtable order — newView(100), applicationAdded(101), setStatusIcon
  (102), setTask(103), setAllTask(104), resetDesktopBg(105), clickStatusIcon(118).
  QWidget-only decl reproduces the PRIMARY vtable → setStatusIcon@102 (qpe's call
  target) is correct.
- **AppLnk CONFIRMED** = the GLOBAL class in <qtopia/applnk.h> (matches libnmdes-
  ktopbase's RK6AppLnk mangling) — NOT Opie::Core::AppLnk. Header uses `AppLnk`.
- **RE-FINE (in-header)**: MI 2nd base @36 (secondary vptr; QPaintDevice-ish
  virtuals + dtor thunks; identity unresolved — only QWidget ctor imported) shifts
  clickStatusIcon (106 vs vendor 118) but NOT setStatusIcon/applicationAdded (both
  before the MI thunks). Members opaque (qpe calls virtuals only).
- **NEXT (Launcher recon)**: step 2 = adapt launcher.cpp (tab-less: stub the ~12
  tab/document methods, add the ~19 np1000 methods + NMDesktopBase desktop + wifi
  timer, RE select/eventFilter/viewSelected/properties bodies, wire createGUI/
  makeVisible/systemMessage). MAJOR + must stay build-green. The nm* headers are
  the declared interfaces; the .cpp reconstruction is the sustained effort.

### 27z-add43 LAUNCHER RECONSTRUCTED — tab-less Launcher build-green, vtable vendor-exact (increments A/B/C)
- **THE TAB-LESS LAUNCHER IS BUILT** (opie-vendor increments A/B/C, build GREEN
  bin/qpe 1156100 B). The vendor np1000 Launcher is reconstructed from the
  decomp references (re/qpe-launcher*-decomp.txt + the createGUI/makeVisible/
  systemMessage/destroyGUI Ghidra pulls):
    A (7eaeac0fb) ServerInterface vendor alignment: +createIMEGUI/destroyIMEGUI
      virtuals, typeAdded 4->5 arg (+icon pixmap), +app2Lnks() static, virtual
      ORDER set to the vendor vtable order.
    B (c35a30aa6) RunningAppBar: +taskChanged(const AppLnk&,int) signal;
      addTask/removeTask emit it (1/0); applicationLaunched/Terminated get the
      app2Lnks findExec fallback.
    C (bb37c6d47) the tab-less Launcher itself (launcher.h/.cpp rewritten,
      615 insert / 761 delete): NMDesktopBase desktop plugin (dlopen'd) as the
      central widget + BatteryMeter + RunningAppBar + the np1000 status/wifi/usb/
      alarm/clock QCop machinery; the tab UI removed; ~30 methods reconstructed.
- **VERIFIED vendor-exact**:
    * Launcher primary vtable 108-128 matches the vendor EXACTLY (createGUI,
      destroyGUI, createIMEGUI@110, destroyIMEGUI@111, typeAdded-5arg@112, ...
      requiresDocuments@128). createIMEGUI/destroyIMEGUI land in the PRIMARY
      vtable now that Launcher overrides them (resolves the increment-A note:
      a secondary-base virtual sits in the primary vtable ONLY when the derived
      class overrides it; otherwise it lives in the secondary vtable).
    * NMDesktopBase layout confirmed: procBatteryValue -> setStatusIcon compiles
      to vtable offset 408 (index 102) == the vendor's call target. The
      QWidget-only NMDesktopBase decl reproduces the plugin's vtable indices.
- **KEY INSIGHT — the "secondary vptr@36" mystery is SOLVED (standard MI):**
  Qt 2.3.10 `class QWidget : public QObject, public QPaintDevice` (qwidget.h:61)
  — QWidget is MI. So EVERY QWidget/QDialog-derived class has: QObject subobject
  @0 (vptr@0) + QPaintDevice subobject @36 (vptr@36, offset-to-top -36). This
  explains:
    * the Launcher's 3rd vptr@36 (add35's 0/36/160) = QPaintDevice (from
      QWidget's MI), NOT a vendor-internal wall. The 0/36/160 layout is exactly
      what `Launcher : QMainWindow, ServerInterface` produces (QMainWindow@0 via
      QWidget:QObject,QPaintDevice; ServerInterface@160).
    * NMDesktopBase's "unresolved MI 2nd base@36" (nmdesktopbase.h RE-FINE) =
      QPaintDevice (auto from : QWidget). The libnmdesktopbase secondary vtable
      (scanLine/bytesPerLine/cmd/fontMet/fontInf/metric thunks) IS QPaintDevice's
      virtual set. RESOLVED.
    * the NMQ*/ChargeWidget/BatteryStatus "secondary@36" (add-27z "wall") =
      QPaintDevice — PARTIALLY resolved: a QDialog/QWidget-derived reconstruction
      reproduces vptr@36 automatically. (ChargeWidget's EXTRA secondary vptrs
      @172/184/196 are a separate multi-base question, still open.)
- **Qt 2.3.10 connect mechanism** (qobjectdefs.h:102-107): SLOT(a)="1"a,
  SIGNAL(a)="2"a (the "1"/"2" prefixes are added at the connect call site); the
  moc meta-object signatures are UNPREFIXED ("taskChanged(const AppLnk&,int)");
  connect() strips the prefix + normalizes. So the vendor's "2taskChanged(const
  AppLnk& ,int)" connect-site string spacing is a .rodata byte-exact detail; the
  reconstructed SIGNAL/SLOT connects match functionally (verified: the tree's
  existing selected/tabSelected connects work the same way).
- **QGDict** (qgdict.h): ctor/clear()/remove_string()/dtor are PROTECTED; the
  vendor Launcher calls them directly. Reconstructed via a thin public subclass
  (LauncherTaskDict : QGDict, ctor QGDict(17,StringKey,false,true)) — avoids
  modifying the Qt headers. look_string is public.
- **helpers reconstructed**: gbkMessage = QTextCodec::codecForName("GBK")->
  toUnicode (vendor 0x444254); runWifiCmd = popen+gbk+stripWhiteSpace+toInt
  (vendor 0x44433c "get_status" / resetWifiStatus "noah_net_valid"); gate3698 =
  /proc/modules "g_file_storage" check (gates the SD/card popups). GBK dialog
  literals are the vendor's exact bytes (hex-escaped): TF卡插入!/拔出!, 鼠标/
  键盘/网卡已接入/拔出/移除!, 确定, 无法载入桌面库：%s.
- **RE-FINE (documented in-source)**: the desktop plugin RUNTIME path
  (desktopLibFile -> qpeDir()+plugins/nmdesktop/+Config Desktop default
  "libnmdesktop.so" — vs the linked libnmdesktopbase.so.1.0.0; needs runtime
  confirmation of the plugin location/symlink), the QGDict look_string value
  semantics, systemMessage nmExecuteAppByFileName's exact "%1######%2" message +
  val-validity check, NMTurnonDisplay::instance(FALSE) null-safety, the
  checkSdStatus vestigial QString temporaries, the 5th typeAdded arg source
  (documentlist passes the type pixmap), and app2Lnks()'s real second set.
- **server.pro restructure STILL PENDING** (tied to excluding the tab UI TUs +
  FTP/rsync/inputmethods/QProcess/PackageHandler): vendor NEEDED adds
  libnmdesktopbase/librecorder/libdl, drops libopieui2/libopiesecurity2/
  libqrsync/libcrypt. Current build still links opieui2/opiesecurity2/libcrypt
  (the tab UI TUs launcherview/launchertab + others still compile — now dead).
  dlopen resolves via implicit libdl (in NEEDED); an explicit -ldl belongs in the
  restructure. NOTE: the Makefile is pre-generated (system qmake corrupts it) —
  server.pro edits need a careful Makefile regen.
- **STATUS**: the bin/qpe core (Launcher) is reconstructed + build-green +
  vtable-vendor-exact. Remaining: the server.pro restructure (exclude the dead
  tab UI / FTP / rsync TUs, fix NEEDED), AppLauncher execute-variants (~15KB
  vendor-only), the widget classes' extra secondaries (ChargeWidget @172+), and
  the runtime-RE-blocked pieces (apmTimeout qApp gate, widget layouts). The
  Launcher front — the biggest remaining piece — is DONE (structurally verified).

### 27z-add44 desktop plugin CONFIRMED in rootfs (runtime path resolved) + server.pro restructure survey
- **The dlopen'd desktop plugin EXISTS in the rootfs** at exactly the path
  desktopLibFile() computes: `QtPalmtop/plugins/nmdesktop/libnmdesktop.so`
  (+ .so.1/.so.1.0/.so.1.0.0; 229427 B). It EXPORTS `createNMDesktop` (T
  @0x224e4 — newDesktop's dlsym target) and IMPORTS the NMDesktopBase ctor/
  dtor/setAllTask/staticMetaObject/className from `libnmdesktopbase.so.1`
  (NEEDED) + `librecorder.so.1`. So the two-layer structure is:
    libnmdesktop.so (plugin, 229KB, exports createNMDesktop, builds NMDesktopBase)
      -> NEEDED libnmdesktopbase.so.1 (17KB, the NMDesktopBase class) + librecorder.
  qpe dlopens libnmdesktop.so → createNMDesktop → returns the NMDesktopBase*.
  **The reconstructed Launcher's runtime desktop path is therefore VALID** (the
  add43 RE-FINE on the plugin location is RESOLVED).
- **vendor qpe NEEDEDs libnmdesktopbase + librecorder directly** (add33) even
  though it reaches NMDesktopBase only via the dlopen'd plugin + vtable calls —
  the vendor server.pro links them anyway. My reconstructed qpe does NOT link
  them (pure dlopen + virtual calls) — functionally equivalent (NMDesktopBase
  loads via the plugin's NEEDED); the direct NEEDED entries are a server.pro-
  restructure byte-exact detail.
- **server.pro restructure survey (next front)**: the tab-UI TUs are now DEAD
  code (the tab-less Launcher no longer references LauncherView/LauncherTab/
  LauncherTabWidget — the only launcher.cpp/h mentions are comments). BUT:
    * TaskBar is still referenced by server.cpp / serverapp.h / server.h (NOT
      just the dead launcher) — taskbar.cpp can't be blindly dropped; the
      vendor's TaskBar is vestigial (1 symbol), so the vendor Server/
      ServerApplication dropped most TaskBar usage. Needs a server.cpp/
      serverapp.cpp pass before excluding taskbar.cpp.
    * startmenu.cpp references LauncherTab (verify code vs comment).
    * Excluding launcherview.cpp/launchertab.cpp drops the libopieui2 dep (they
      pull opieui2); transferserver.cpp (FTP) + qrsync + inputmethods.cpp +
      qprocess*.cpp + packageslave.cpp are the other vendor-excluded TUs.
  The restructure is REAL but needs a careful server.cpp/serverapp.cpp TaskBar
  pass + a safe Makefile regen (the pre-generated Makefile; system qmake
  corrupts it). DEFERRED to a focused increment.
- **STATUS**: the Launcher front (the biggest remaining piece) is COMPLETE +
  build-green + vtable-vendor-exact + runtime-plugin-path-confirmed. Next fronts
  (each substantial): server.pro restructure (exclude dead TUs, fix NEEDED —
  gated on a TaskBar usage pass), AppLauncher execute-variants (~15KB vendor-
  only exappExecute/xxExecute; AppLauncher is QObject-based, independent of the
  Launcher), the widget classes' extra secondaries (ChargeWidget @172+), and the
  runtime-RE-blocked pieces (apmTimeout qApp gate).

### 27z-add45 server.pro RESTRUCTURE DONE — DT_NEEDED vendor-exact 15/15 (increment D, opie-vendor 5029a7c03)
- **THE TU-SET + NEEDED RESTRUCTURE IS DONE** (build GREEN, bin/qpe 1156100 ->
  **688406 B**; vendor 640532). The vendor qpe's dynsym class inventory proved
  which TUs it compiled (NO TaskBar/TransferServer/SyncAuthentication/
  LauncherView/Tab/SysTray/StartMenu/PackageHandler/QProcess/Wait/OWait
  symbols) -> server.pro drops launchertab/taskbar/systray/launcherview/
  startmenu/transferserver/packageslave/qprocess(+unix)/wait. LIBS reordered
  to the vendor DT_NEEDED order EXACTLY (-lqpe -lopiecore2 -lnmturnon
  -lpthread -lnmdesktopbase -lnm -lrecorder -lfreetype -lmadplayer; the
  nmdesktopbase/recorder .so's copied rootfs->lib/ like the other vendor
  link libs — the vendor links them with ZERO symbol references: old-ld puts
  every -l shared lib on the line in DT_NEEDED). **DT_NEEDED now matches the
  vendor 15/15 entries IN ORDER** (verified); excluded-class symbols = 0.
- **MECHANISM — where libdl/libcrypt come from**: libqpe.so.1.5.0 itself has
  DT_NEEDED libdl+libcrypt. ld resolves dlopen (my launcher) from libdl VIA
  libqpe's DT_NEEDED chain and RECORDS the resolving library in the output's
  DT_NEEDED (that's my libdl — the vendor's launcher dlopens too: same
  mechanism, vendor NEEDED has libdl last). libcrypt came from transferserver.o
  (the only crypt() reference — TransferServer::authorizeConnections) — it
  left with the TU, so libcrypt drops out exactly like the vendor's.
  libqrsync is STATIC (libqrsync.a — QRsync class) — never in DT_NEEDED.
- **Qt2 QDate IS POLYMORPHIC** (qdatetime.h: virtual monthName/dayName;
  vptr+jd = 8 bytes) — this SOLVED the Server member-layout question: the
  vendor Server ctor stores the QDate VTABLE at 0xa0 ([0x4d2a58]+8, the
  QDate-vtable GOT slot) + QDate::currentDate().jd at 0xa4, and the
  assignment only copies jd. Vendor Server layout: qcopBridge@0x9c,
  last_today_show@0xa0 (QDate), tid_xfer@0xa8, storage@0xac, syncDialog@0xb0,
  appLauncher@0xb4, docList@0xb8, serverGui@0xbc (= Launcher+0xa0, the
  ServerInterface subobject — Server news a Launcher DIRECTLY and takes the
  +0xa0 secondary-base pointer). The vendor REMOVED the transferServer/
  packageHandler pointer members (kept the QDate) — verified: my timerEvent
  now reads 0xa8 + startTransferServer 0x9c == vendor, ctor stores QDate
  vptr@0xa0.
- **ServerInterface IS A PLAIN CLASS** (not QObject!) — vtable [0]=D1,
  [1]=D0, [2]=createGUI, [3]=destroyGUI, [4]=createIMEGUI. The vendor
  Server ctor calls createGUI ([2]) THEN **createIMEGUI ([4])** (the IME
  plugin loads at startup — added to the tree ctor). ~Server vcall [3] =
  destroyGUI (my binary compiles destroyGUI to vptr[3] — byte-match).
- **Vendor Server ctor deltas added**: QPE/Desktop channel UNCONDITIONAL
  (tree had it under #ifdef QPE_HAVE_DIRECT_ACCESS; connect strings
  byte-verified '2received( const QCString &, const QByteArray & )' ->
  '1desktopMessage(...)' — note the SPACED signature vs the unspaced
  QPE/System one). All other ctor connects byte-verified identical
  (launched/terminated/connected/disksChanged/activate/prepareForRestart/
  timeChanged). DocumentList(serverGui,1,0,0) = the tree's defaults.
- **Vendor startTransferServer = qcop-bridge-only** (early return if running;
  no TransferServer 4242 block, NO tid_xfer retry timer — timerEvent's
  tid_xfer branch is dead vendor code, kept as-is). terminateServers/~Server
  drop the transferServer delete. systemMsg drops the 3 QRsync rdiff cases
  (vendor .rodata: "rdiffCleanup()"+"​/tmp/rdiff" YES, "rdiffGenSig..."/
  "patchApplied..." NO) + the prepareDirectAccess()/postDirectAccess() cases;
  cardInfoString/postDirectAccess/prepareDirectAccess methods REMOVED (the
  vendor runDirectAccess = `{ return; }` — decompiled; my #ifdef'd body
  already compiled to that).
- **serverapp.cpp Security removal**: login = loggedin check +
  terminateBuiltin("calibrate") + loggedin=1 + QPE/Desktop unlocked()
  (decompiled @ 0x465fe8 — at_poweron UNUSED in the vendor); togglePower's
  needToAuthenticate blackout block gone; multiauthpassword.h include gone.
  The vendor KEEPS the allowRestart/ms_is_starting STATICS (D @0x4d1f20/21)
  but not the methods (doRestart/checkMemory/recoverMemory/isStarting —
  later front).
- **QCopBridge de-authenticated** (the vendor removed SyncAuthentication
  entirely — 0 symbols): PI ctor intro = "220 Qtopia "+QPE_VERSION("1.2.0")+
  ";" only (no challenge/loginname/displayname), state Connected(0)->send->
  Wait_USER(1); **verifyAuthorised = { return 1; }** (byte-verified);
  process() drops the USER/PASS checks + "530 Please login..." — ANY message
  advances USER->PASS->Ready (the vendor has no "USER"/"PASS"/"530" strings;
  QUIT/NOOP/CALL + 211/200/331/230/500/599 + the &0x20;/&amp; XML-escape
  strings all survive byte-exact). authorizeConnections KEPT (Config
  Security/SyncMode/Mode default Sharp=2, m_mode@0x54 — decompiled).
  closeOpenConnections REMOVED (no vendor symbol; only caller commented out).
  QCopBridgePI size = 0x50 (vendor ctor new-size), peerport@0x3c,
  peeraddress@0x40, state@0x38, QCopBridge sendSync@0x50/m_mode@0x54/
  openConnections@0x30.
- **VENDOR BUILD PATH EXPOSED**: the qvaluelist.h assert string in the
  vendor process() = "/home/log/gui/np1500/source/qt-2.3.10/include/
  qvaluelist.h" — the vendor built from an np1500 source tree with their
  own qt-2.3.10 (QGDict members accessible there: the vendor has 13 UNDEFINED
  QGDict syms = direct QGDict usage; my LauncherTaskDict subclass is a
  documented artifact — refine later against a patched qgdict.h).
- **REMAINING class-inventory deltas** (mine-vs-vendor, post-D):
    MINE-only: InputMethod*/IMToolButton/QToolButton (firstuse RE deferred),
      LauncherTaskDict/QGDict (above).
    VENDOR-only: ChargeWidget, NMQUSBMsgBox (Opie::Ui namespace!),
      DirectMovie, SplashScreen (the latter two are WEAK/inline classes from
      headers — NOT in the tree at all; vendor TUs reference them — widget/
      screensaver front), QLabel::metaObject weak thunk.
  ServerApplication vendor-only METHODS (powerChange/usbChange/activate/
  backlight/home/launch/power/symbol/capsLock+numLock/prepareForRestart/
  shutdown(ShutdownImpl::Type)) + tree-only methods (doRestart/checkMemory/
  recoverMemory) = the ServerApplication front (blocked on ChargeWidget/
  NMQUSBMsgBox RE).
- **STATUS**: bin/qpe now matches the vendor TU set + DT_NEEDED EXACTLY.
  Size residual 688406 vs 640532 = InputMethod (~55 syms) + the Server-
  Application/AppLauncher vendor-only method deltas + codegen residuals.
  Next fronts: (1) the Qt-header QGDict refinement (small), (2) firstuse
  InputMethods removal (vendor FirstUse ctor/calcMaxWindowRect RE),
  (3) the ServerApplication/AppLauncher execute-variants front, (4) the
  widget classes (ChargeWidget/NMQUSBMsgBox/DirectMovie/SplashScreen).

### 27z-add45b Launcher task dict = QDict<QString> — vendor-exact symbol set (opie-vendor 16d10d1f4)
- **THE VENDOR LAUNCHER'S TASK DICT (@0xb4) IS A `QDict<QString>`** (Qt2
  template, qdict.h — derived from QGDict), NOT a bare QGDict and NOT the
  interim LauncherTaskDict subclass. PROOF CHAIN:
    * the vendor Launcher ctor calls the QGDict **BASE ctor C2** with exactly
      (17, StringKey=0, 1, 0) = `QDict(17)` -> `QGDict(17, StringKey,
      caseSensitive=TRUE, copyKeys=FALSE)` (qdict.h's ctor defaults), then
      stores the QDict<QString> VTABLE at 0xb4 (the GOT slot 0x4d283c ->
      0x4cf7e0 = the **V "vtable for QDict<QString>"** weak symbol);
    * the vendor binary carries the weak QDict<QString> inline family
      (count/clear/~QDict x2/deleteItem) and **ONLY C2/D2** QGDict refs —
      the direct-QGDict-member build emitted C1+D1 too (complete-object
      ctor/dtor); the base-ctor path (C2) is the derived-class signature.
    * the QGDictIterator x3 + look_string/remove_*/read/write U-syms are
      shared with appicons/documentlist (QAsciiDict/QDict<void> users) —
      present identically in both binaries.
- **THE VENDOR VTABLE ORDER MYSTERY — SOLVED (QCollection!)**: the vendor
  QDict<QString> vtable blob = [count, clear, D1, D0, 0, deleteItem] —
  count/clear BEFORE the destructors because **QCollection (qcollection.h:
  57-70) declares `virtual uint count() const = 0` + `virtual void clear() = 0`
  BEFORE the virtual dtor** (+ newItem/deleteItem after). My binary's
  QDict<QString> vtable (built from the SAME headers) is **entry-for-entry
  identical**: [count, clear, ~QDict, ~QDict, 0, deleteItem]. Slot [4]=0 in
  both = libqte's newItem (external — filled by the .data.rel.ro dynamic
  relocs at load; that's also why the .got had no relocs but .data.rel.ro
  does). The vendor Qt's qdict.h/qgdict.h ≈ the tree's qt-2.3.10 for the
  vtable structure.
- **look_string RE-FINE RESOLVED**: the vendor procTaskChanged tracking call
  is `look_string(key, value, 2)` with **value = operator_new(4) + the
  VIRTUAL AppLnk::exec() (vtable[2], hidden QString return) writing into
  it** = `QDict<QString>::replace(app.exec(), new QString(app.exec()))`
  (replace -> look_string(k,v,2); AppLnk::exec is `virtual QString exec()
  const` — applnk.h:56). Untracking = `QDict::remove(k)` (=
  QGDict::remove_string(k)). The dict value is a HEAP QString copy (ck=FALSE
  -> del_item false -> never deleted: the vendor leaks it — reproduced).
- **REFACTOR**: launcher.h member -> `QDict<QString> m_taskDict` (ctor init
  `m_taskDict( 17 )`); LauncherTaskDict subclass REMOVED; the interim
  qgdict.h vendor-patch **REVERTED** (Qt stays pristine — QDict's derived
  context reaches QGDict's protected ctor/dtor/clear/remove_string legally;
  the vendor's Qt needs no qgdict.h patch either).
- **VERIFIED**: QGDict refs = C2+D2 ONLY (== vendor); W QDict<QString>
  count/clear/~x2/deleteItem + V vtable == vendor's 6-symbol set; build
  GREEN (bin/qpe 688576 B).
- **STATUS**: the Launcher front is now symbol-set-exact against the vendor
  (modulo codegen residuals). Remaining fronts: firstuse InputMethods
  removal (vendor FirstUse ctor/calcMaxWindowRect RE), the ServerApplication
  vendor-only methods (powerChange/usbChange/activate/backlight/home/launch/
  power/symbol/capsLock+numLock/prepareForRestart/shutdown(Type) — gated on
  ChargeWidget/NMQUSBMsgBox RE) + tree-only method removal (doRestart/
  checkMemory/recoverMemory; the allowRestart/ms_is_starting STATICS stay —
  vendor D @0x4d1f20/21), AppLauncher execute-variants, DirectMovie/
  SplashScreen (vendor weak/header classes — not in the tree at all).

### 27z-add45c ServerApplication/ServerInterface/DocumentList cleanup + the FULL remaining-delta map (opie-vendor f0cad1b10 + ebd1309d5)
- **Increment E (f0cad1b10)**: checkMemory/recoverMemory/isStarting REMOVED
  (no vendor symbols; checkMemory's body was all #if QPE_HAVE_MEMALERTER —
  never compiled — + the MemState enum/memstate file-static died with it).
  Call sites patched: apmTimeout's `serverApp->checkMemory()` +
  qwsEventFilter's `checkMemory()`. **VERIFIED: the vendor qwsEventFilter
  == the tree's minus that line** (decomp @ 0x4644ec: Mouse -> screenClick
  with the static up flag @g+0x1f2c, Key -> kf->checkButtonAction(false,
  keycode, is_press, is_auto_repeat), tail-call base). The doRestart (BSS)
  / allowRestart (D=1) / ms_is_starting (D=1) statics all match the vendor
  unchanged. The moc-generated signal bodies (power/home/backlight/symbol/
  launch/capsLock/numLock/activate/prepareForRestart) were a FALSE ALARM —
  they're signals in serverapp.h's signals: section and my binary HAS them
  (the earlier "vendor-only methods" diff missed moc_serverapp.o).
- **Increment F (ebd1309d5)**: Server::storageChanged = JUST the
  serverGui->storageChanged(storage->fileSystems()) vcall (ServerInterface
  vtable[18]=0x48; decomp @ 0x41a008 — no system("opie-update-symlinks"),
  no docList->storageChanged()). DocumentList::storageChanged() + start()
  REMOVED (dead; no vendor symbols). ServerInterface::dockWidget() REMOVED
  (vendor keeps DockArea + LayoutManager::addDocked — verified in dynsym —
  only the static wrapper is gone). createIMEGUI/destroyIMEGUI made PURE
  (= 0; the vendor emits no weak default bodies; Launcher overrides both —
  vtable 110/111 unchanged).
- **THE VENDOR'S apmTimeout IS A REWRITE** (decomp @ 0x466690): a
  battery-warning state machine — `*m_ps_last = *m_ps` (6-word PowerStatus
  copy) -> `*m_ps = PowerStatusManager::readStatus()` -> if the first word
  changed emit powerStatusChanged(this->0x7c, w0..w5) -> if state==1 reset
  g+0x394c/0x3948 -> low-charge counter (m_ps->w3 <= member0x90 threshold;
  g+0x3944/0x3948/0x394c counters) -> NMMessageDialog::information(0,
  GBK-str@0x48C404, 3000, 0xdc, 0x7c) warning when over-threshold.
  Deferred to the ServerApplication front with powerChange/usbChange (the
  ONLY remaining ServerApplication method deltas, full symbol diff).
- **THE FULL REMAINING-DELTA MAP** (T/W/V symbol diff, mine vs vendor —
  713 vs 656 defined syms):
    MINE-only: InputMethods::32 + InputMethod::3 (the firstuse rewrite
      front); **RunningAppBar::7 — THE BIG ONE (below)**; DocumentList
      tr/start/storageChanged (start/storageChanged FIXED in F; tr()s are
      usage artifacts); ServerInterface createIMEGUI/destroyIMEGUI/dockWidget
      (FIXED in F); QueuedRequestRunner::desktopMessage + ctor(QFile*,
      QWidget*); KeyFilter::unregisterKey; DesktopPowerAlerter::alert
      (QString,int); BatteryStatus ctor(PowerStatus const*,QWidget*,uint) +
      updatePercent(int); AppIcons ctor(QWidget*); QCopKeyRegister
      channel()/message(); NMQShutDown/others tr()x2 (artifacts).
    VENDOR-only: ChargeWidget::12 + Opie::Ui::NMQUSBMsgBox::9 (widget
      front); **DirectMovie::9 + SplashScreen::4 — vendor weak/header
      classes NOT IN THE TREE AT ALL** (vtables @0x4cfa48/0x4cf838 — the
      vendor's TUs instantiate them; headers missing -> RE-from-binary or
      skip); **AppLauncher::3 = exappExecute(QString,QString,bool) +
      xxExecute(QString,QString,bool) + me()**; ServerApplication::2 =
      powerChange/usbChange; RunningAppBar ctor(QObject*); QLabel::metaObject
      weak thunk; Calibrate::1.
- **RUNNINGBARBAR IS QObject-BASED IN THE VENDOR** — the tree's QFrame
  visual bar is a fundamentally different class. Vendor RunningAppBar (16
  syms): ctor(**QObject***), received(QCString,QByteArray) [QCop channel
  handler], applicationLaunched(**QString const&**) /
  applicationTerminated(**QString const&**) [QString args — NOT the tree's
  (int,QString)?], addTask(AppLnk const&), removeTask(AppLnk const&),
  taskChanged(AppLnk const&,int) [signal — increment B ✓], moc boilerplate.
  **NO paintEvent/mousePressEvent/mouseReleaseEvent/sizeHint/tr** — a pure
  task-TRACKER object (QCop-driven), not a visual bar. The vendor np1000 UI
  has no running-app bar widget (the desktop plugin renders everything).
  RE-FRONT: runningappbar.h/cpp rewrite (: QObject) + launcher.cpp createGUI
  rewiring + the applicationLaunched/Terminated signature check.
- **STATUS**: bin/qpe 687648 B, build GREEN, DT_NEEDED vendor-exact, the
  Server/ServerInterface/DocumentList/ServerApplication(q)-front symbol sets
  converging. Next fronts (tractability order): RunningAppBar QObject
  rewrite (well-scoped, vendor symbols known), FirstUse rewrite (vendor
  ctor/dtor/calcMaxWindowRect decompiled — full-screen, no button bar,
  global settings array @g+0x3900, members QPixmap@0xa8/0xb8, docList@0xe8,
  appLauncher@0xec, int@0xd4, QFont@0x100), AppLauncher execute-variants
  (+me(), runningApplications drop), ServerApplication powerChange/usbChange
  + apmTimeout rewrite (widget-gated), DirectMovie/SplashScreen.

### 27z-add46 RunningAppBar = QObject tracker + B_IS_SXC plugin export + the gc-sections rejection (opie-vendor 64f7aee19 + 87e75e300)
- **RUNNINGBARBAR RECONSTRUCTED — QObject task tracker** (64f7aee19). The
  vendor RunningAppBar is NOT the tree's QFrame visual bar: ctor(**QObject***),
  its OWN QCopChannel("QPE/System") -> received(), addTask/removeTask =
  PURE taskChanged(app, 1/0) emits, applicationLaunched(QString) with the
  app2Lnks() fallback + **isPreloaded() gate**, applicationTerminated(QString)
  with the fallback, received() handles **fastAppShowing(QString)** /
  **fastAppHiding(QString)** (strings @0x48AA20/0x48AA38) — now WITH the
  app2Lnks fallback (the tree's received lacked it). NO paint/mouse/
  sizeHint. Layout verified: selectedAppIndex@0x24 (=-1), **spacing@0x28
  (UNINITIALIZED — a vestigial 4-byte slot; the name is a guess, the slot
  matters)**, QPixmap pm@0x2c (my ctor: addiu a0,s1,44 == vendor). The
  dynsym method set == vendor exactly. The np1000 UI has NO running-app bar
  widget (the desktop plugin renders everything).
- **B_IS_SXC_DESKTOP_SOUND_OPENG — THE DESKTOP PLUGIN'S ONLY qpe-SIDE
  REQUIREMENT (runtime-critical, 87e75e300)**. Cross-referencing the
  dlopen'd plugins' undefined syms (libnmdesktop 313 + libnmdesktopbase 128
  + librecorder 21) against every NEEDED library: objectDict /
  InitPlayWAV / DestroyPlayWAVfast / IsPlayWAVOnIdle ALL resolve from
  libqpe/libopiecore2 — the ONE symbol the plugins need from qpe itself is
  **B_IS_SXC_DESKTOP_SOUND_OPENG** (vendor: B @0x4d3960, size 1, BSS, value
  stays 0). Its ONLY in-qpe references: **GOT address-loads inside
  ServerApplication::powerChange** (the .got slot @0x4d2640 -> xref lands
  in powerChange's disasm @0x4697d4/0x469890/0x46a150...) — the vendor's
  power handler touches the desktop-sound flag. **powerChange is therefore
  tied to the sound machinery** (ServerApplication front). Until powerChange
  is reconstructed, launcher.cpp carries a gDesktopSoundFlag address-taken
  STOPGAP so the linker exports the symbol (a plain definition stays
  symtab-only — VERIFIED — and the plugin's data relocations fail at dlopen:
  RTLD_LAZY resolves DATA symbols eagerly). Verified: B_IS_SXC in .dynsym,
  size 1, NEEDED still vendor-exact.
- **THE gc-SECTIONS EXPERIMENT — REJECTED (fidelity lesson)**. Testing
  -ffunction-sections + --gc-sections (544227 B!) revealed: (a) it strips
  dead-but-vendor-present code (AppIcons/LayoutManager/NMQShutDown/
  FlatButton/BatteryStatus/QueuedRequestRunner/CenteringDialog — the vendor
  KEEPS these dead symbols: their dynsym has AppIcons 16, NMQShutDown 13,
  tr 12, D2 18 — my normal dynsym matches: AppIcons 16, tr 12, D2 19);
  (b) the earlier "vendor lacks tr/D2" was a **symtab-vs-dynsym comparison
  artifact** (my binary isn't stripped; the vendor's symtab is GONE — its
  dynsym DOES have tr(12)+D2(18)). The vendor binary CONTAINS dead code —
  gc-sections diverges -> REVERTED (normal build restored, 679443 B).
  Export criterion learned: my linker exports REFERENCED global data
  (stab0/metaObj — via .data arrays/code refs) but NOT unreferenced globals
  (B_IS_SXC plain-def stayed symtab-only; -Wl,-u does NOT force it; the
  address-taken reference does).
- **Remaining per-class deltas (post-add46, dynsym level)**: InputMethod*
  (firstuse front), Server::tr(1-arg) vendor-only + DesktopPowerAlerter::
  tr(1-arg) mine-only (usage artifacts), NMQShutDown C1+C2 mine vs C1
  vendor (codegen), **splash B global vendor-only** (the vendor's
  screensaver has a `splash` global — SplashScreen class front),
  **DirectMovie/SplashScreen/NMQUSBMsgBox/ChargeWidget** (widget fronts),
  **AppLauncher exappExecute/xxExecute/me**, **ServerApplication
  powerChange/usbChange + apmTimeout rewrite**, FirstUse rewrite.
- **STATUS**: bin/qpe 679443 B, build GREEN, NEEDED vendor-exact 15/15,
  the desktop plugin's qpe-side requirement NOW SATISFIED (dlopen can
  resolve B_IS_SXC). Commits this round: 5029a7c03 (D) / 16d10d1f4 (QDict)
  / f0cad1b10 (E) / ebd1309d5 (F) / 64f7aee19 (RunningAppBar) / 87e75e300
  (B_IS_SXC). Next fronts: FirstUse rewrite (vendor ctor/dtor/
  calcMaxWindowRect decompiled — full-screen, no button bar, settings
  array @g+0x3900), ServerApplication powerChange (sound-flag tied!) /
  usbChange / apmTimeout rewrite, AppLauncher execute-variants, widget
  classes.

### 27z-add47 FirstUse RE CONCLUCED (dead-end deferral) + AppLauncher::me + the GOT-indirect-call lesson
- **THE VENDOR'S FirstUse IS ALIVE** — an earlier "never constructed" conclusion
  was WRONG: the ctor call goes through the GOT (`lw t9,-27840(gp); jalr t9`
  @0x4571b4 — inside initApplication with **firstUse() INLINED** — the vendor
  has no separate firstUse symbol; MY binary likewise inlines it and calls
  `operator_new(260)` + ctor @0x458d48). **LESSON: address-greps for call
  sites MISS GOT-indirect calls — scan the .got for the target value, then
  grep the disasm for the gp-relative slot load.**
- **sizeof(FirstUse): vendor 260 (operator_new @0x4571a8: li a0,260) == MINE
  260** — a coincidental member-size parity: the tree's members (splash/buttons
  16+16, inputMethods/back/next/controlHeight 4×4, lang/transApp/transLib/
  needCalibrate/docList/appLauncher/taskBar 6×4, currApp/waitForExit 2×4,
  bools 4, defaultFont 4 = 92 bytes after the 168-byte QDialog base) fill the
  SAME 92 bytes as the vendor's (splash@0xa8/buttons@0xb8, 0xc8-0xd7 gap,
  lang@0xd8, 0xdc/0xe0/0xe4 ints, docList@0xe8, appLauncher@0xec, 0xf0,
  currApp@0xf4, waitForExit@0xf8, flags@0xfc, defaultFont@0x100, end@0x104).
- **Method sets ALREADY MATCH** (FirstUse:: dynsym diff = only the metaObj
  address). So the FirstUse front = INTERNALS ONLY.
- **THE VENDOR'S FirstUse CTOR IS A REWRITE** (699-line decomp, fu-ctor data):
  beyond the tree's flow (allowRestart=FALSE, fullscreen setGeometry,
  qwsServer newChannel connect, docList(0,FALSE), appLauncher+terminated
  connect, setScreenSaverIntervals(0), loadPixmaps, settings-existence loop,
  setFocusPolicy(NoFocus), QCopChannel+message connect, calcMaxWindowRect) it
  adds: **mouseHandler()->inherits("QCalibratedMouseHandler")** check (the
  tree's main.cpp firstUse() has this check — the vendor ALSO does it in the
  ctor: match -> 0xfc |= 0x10000 (clear bit 17); no-match -> 0xe4 = 1) +
  **system("/sbin/hwclock --systohc --utc")** + a Config/locale section:
  **Config("locale").Language readEntry -> lang (@0xd8)**,
  Config("qpe").Volume.VolumePercent = 60, Time.AMPM = 0, Time.MONDAY = 1,
  Date...., then defaultFont (@0x100) = QFont from this+0x68 (a QWidget-base
  font field — RE-FINE). The ctor's Config strings: locale/Language/
  Volume/VolumePercent/Time/AMPM/MONDAY/Date (all decoded).
- **THE VENDOR'S FirstUse HAS A LATENT DEFECT**: ctor NEVER initializes
  0xcc/0xd0/0xf0 (raw-disasm store scan over the whole ctor range: ZERO
  stores to 204/208/240) — yet updateButtons derefs them
  (0xcc->vtable[100](tr("<< Back")) = back setText; ->vtable[15](bool) =
  setEnabled; 0xd0 likewise with tr("Finish")/tr("Next >>"); 0xf0->vtable[39]()
  = taskBar->show() when currApp>=0) and newQcopChannel/terminated deref them
  too. The strings "<< Back"/"Finish"/"Next >>" + the settingsTable scan
  (g+0x3900, 0x14 stride, .app at +4 — SAME layout as the tree's static
  settingsTable_t {bool enabled:1; app; start; stop; desc}) prove 0xcc=back,
  0xd0=next, 0xf0=taskBar — the vendor DELETED their creation (with
  inputMethods) but LEFT the using methods → garbage-pointer derefs if the
  wizard actually runs. Either np1000 gates the wizard off (Config
  Startup/FirstUse=false on-device) or it crashes in the field.
- **calcMaxWindowRect (vendor)**: no inputRect check — zeroes 0xd4 then
  setCoords(0, 0, deskW, deskH - 0xd4) = full-screen (0xd4 = the zeroed
  controlHeight slot) + mapToDevice + setMaxWindowRect.
- **DEFERRAL DECISION**: the FirstUse internals rewrite (14 methods, ~1900
  decomp lines, intricate Config logic, latent-defect reproduction) is HIGH
  COST / MEDIUM VALUE (first-boot wizard; sizes+method sets already match).
  All RE data recorded here for a future session. **inputmethods.cpp/h stay
  compiled** (the tree's FirstUse still uses InputMethods) — the TU removal
  rides with the FirstUse rewrite.
- **AppLauncher::me() (vendor @0x432b68) = `return *(g+0x38b0);`** — a
  singleton instance global @0x4d38b0 (set somewhere — likely the AppLauncher
  ctor) + the static accessor. Part of the AppLauncher front (with
  exappExecute/xxExecute/execute-size/runningApplications).
- **STATUS**: bin/qpe 679443 B GREEN, NEEDED vendor-exact, FirstUse
  sizes/methods match (internals deferred). Fronts: ServerApplication
  powerChange (B_IS_SXC-tied)/usbChange/apmTimeout rewrite, AppLauncher
  execute-variants + me(), FirstUse internals (deferred, data above),
  DirectMovie/SplashScreen + splash global.

### 27z-add48 (short) DesktopPowerAlerter vendor shape — the powerChange connection
- **The vendor DesktopPowerAlerter = a BARE QMessageBox subclass**: symbols =
  initMetaObject/staticMetaObject/metaObj/hideEvent/~x2/metaObject/className/
  thunks ONLY — **NO alert(), NO tr(), NO ctor symbol** (the tree's has
  alert(QString,int) + tr x2 (its inline ctor calls tr("Battery Status")/
  tr("Low Battery"))). So the vendor's ctor uses NON-tr base-args (fully
  inlined at the single `new DesktopPowerAlerter(0)` site — no W ctor symbol)
  and the alert()/priority-state logic is GONE from the class — **the vendor's
  ServerApplication::powerChange drives the alerter directly** (powerChange is
  ALSO the B_IS_SXC_DESKTOP_SOUND_OPENG user — the desktop-sound flag + the
  alerter = the np1000 low-battery flow: powerChange -> alerter setText/show +
  sound). This ties the remaining ServerApplication deltas (powerChange
  4048B / usbChange 5880B / apmTimeout rewrite) + DesktopPowerAlerter + the
  B_IS_SXC export into ONE coherent front: the np1000 power/battery UI flow.
- The tree's apmTimeout (3-line checkMemory/readStatus) vs the vendor's
  (battery-warning state machine: readStatus -> powerStatusChanged emit ->
  counters -> NMMessageDialog GBK warning — add45c) — the vendor MOVED the
  alerting from apmTimeout/checkMemory into powerChange + the state machine.
- **STATUS/FINAL**: bin/qpe 679443 B GREEN, NEEDED vendor-exact 15/15, the
  remaining fronts are: (1) the power/battery UI flow (powerChange +
  usbChange + apmTimeout rewrite + DesktopPowerAlerter slim + ChargeWidget/
  NMQUSBMsgBox widgets), (2) AppLauncher (exappExecute/xxExecute/execute +
  me() g+0x38b0 singleton + runningApplications), (3) FirstUse internals
  (deferred — data in add47), (4) DirectMovie/SplashScreen + splash global.

### 27z-add49 powerChange FULLY DECODED + apmTimeout decoded + the ServerApplication +8 layout shift
- **powerChange (vendor @0x469270, 355-line decomp) DECODED — the np1000
  suspend/resume/charge orchestrator** (QCop "powerChange(QString)" handler):
    * printf("#####%s####%s#######\n", cmd.latin1(), "void
      ServerApplication::powerChange(const QString&)") — debug banner.
    * **GATE (the old "blocked" one, SOLVED)**: `if (qApp->0x68 && (w->widget_state@0x38 & 4)) return;`
      + same for qApp->0x64 — qApp+0x64/0x68 = QPEApplication widget
      pointers; +0x38 = **widget_state** (the qwidget.h vendor patch field!);
      bit 2 = the "charge/busy" gate — skip the power flow while charging.
    * this->0x9c |= 8 (a flag bit — bit 3 of the 0x9c int; read back at the
      end: `if (this->0x9c & 8) NMTurnonDisplay::instance(FALSE)->exec();`).
    * cmd.lower()=="poweroff": if ChargeWidget::instance()==0 -> new
      NMQPowerOff(0, "qpf", 1, 0) + OpenLEDLight_Cycle(1) + exec(); ELSE
      **recursive powerChange("suspend")** (the 0x4d2518 GOT slot =
      powerChange itself).
    * cmd.lower()=="suspend"/"resume" cases + puts("=== hotplug -> resume ===").
    * **the resume sequence** (else branch): ChargeWidget state-check ->
      NMTurnonDisplay::instance(FALSE) (the 0x4d29ac slot = .MIPS.stubs stub!)
      -> setListenModel(cmd, 0) -> g+0x3935=1 ->
      system("/sbin/noah_net_power_manager.sh stop_service ") ->
      LOOP { if (B_IS_SXC_DESKTOP_SOUND_OPENG) { DestroyPlayWAVfast();
      system("echo 0 > /proc/jz/amp"); B_IS_SXC=0; }  <-- **THE B_IS_SXC
      USER** ; QCopEnvelope("QPE/System","allNotBusy()");
      system(" np1kill  ap  "); usleep(300000);
      system(" rm -rf /tmp/subtitle~ /tmp/playlist~ /tmp/*.wav /tmp/*.png ");
      system(" /opt/QtPalmtop/bin/opiealarm "); fflush(stdout);
      Config("TurnonSetting").Setting.TYPE != 0 -> blackout: delete
      g+0x3938; new QWidget(0,"blackwidget",0); g+0x3938=it; resize-ish
      (0x140,0xf0); setBackgroundColor(black); showFullScreen();
      system("echo  0 > /proc/jz/rtc "); NMTurnonDisplay::instance(TRUE);
      m_screensaver->setInterval(-1); system(" /bin/sync ");
      system("umount /mnt/mmc"); [local_44 -> system("...suspend")];
      qApp->processEvents(); if (ChargeWidget::instance()==0)
      system(" echo 1 > /proc/sys/pm/suspend ");
      puts("=== resume start!!! ==="); m_screensaver->setInterval(-1);
      FILE* f=fopen("/proc/jz/rtc","rw"); fscanf("%s"); strstr("ENABLE") ->
      system("echo 0 > /proc/jz/rtc"), local_48=1; fd=open("/dev/rtc",2),
      ioctl(fd, 0x20007002), close;
      if (ChargeWidget::instance()) { g+0x3938->hide-ish;
      system("np1kill ap"); system("rmmod g_file_storage;rmmod jz4740_udc");
      if (ChargeWidget::instance()->exec() == 1) break; }  <-- CHARGE LOOP
      } ; then: if (local_48==0) skip; if (this->0x9c & 8)
      NMTurnonDisplay::instance(FALSE)->exec();
      QCopEnvelope("QPE/System","resetWifiStatus()");
      system("/sbin/noah_net_service_manager.sh  start_net_service telnetd");
      puts("=== resume end!!! ==="); delete g+0x3938; g+0x3935=0;
      (else path) system("/sbin/noah_net_power_manager.sh resume ").
    * ALL ~34 strings decoded (net_power_manager/noah scripts, /proc/jz/amp,
      /proc/jz/rtc, /dev/rtc, np1kill ap, rmmod g_file_storage/jz4740_udc,
      opiealarm, /tmp cleanup, TurnonSetting/Setting/TYPE, blackwidget,
      allNotBusy(), resetWifiStatus(), "qpf", ENABLE...).
    * Globals: g+0x3935 (powerChange-active flag), g+0x3938 (blackwidget*).
- **apmTimeout (vendor @0x466690) FULLY DECODED — the tree's is ~80% there**:
    * SAME skeleton as the tree: *m_ps_last=*m_ps; *m_ps=readStatus();
      if (acStatus changed) m_screensaver->powerStatusChanged(*m_ps);
      [tree lines 408-412 == vendor ✓ — my earlier "3-line apmTimeout" claim
      was a TRUNCATED READ; the tree's apmTimeout IS a state machine].
    * Online(1): vendor resets g+0x394c/g+0x3948 (tree: plain return).
    * **bat = m_ps->w3 = batteryPercentRemaining** (tree ✓ same field).
    * **T1 = this->0x90 = m_powerVeryLow, T2 = this->0x94 = m_powerCritical**
      (the vendor's +8 layout — see below): bat <= verylow -> C(0x394c)++,
      0x3944=0, if (C+1>12 || V(0x3948)>10) { C=0;
      NMMessageDialog::information(0, **"电池电量低,请及时充电!"**, 3000, 0xdc,
      0x7c); OpenLEDLight_One(-1); } then bat <= critical -> V++, 0x3944=0,
      if (V+1>12) { information(same GBK); OpenLEDLight_One(-1);
      puts(" =========== shutdown ============ "); V=0;
      **QTimer::singleShot(3000, this, SLOT(np1100_Shutdown()))**  <- the
      tree's np1100_Shutdown comment ALREADY documented this! }; 0x3940=0;
      return.
    * critical < bat < 100 -> reset ALL 4 counters, return.
    * bat == 100: V=0, C=0, x=0x3944; **OProcess::processPID(QString)** (U —
      libopiecore2 ✓ in-tree) < 1 + the widget_state gate ->
      NMMessageDialog::information(0, **"充电完成!"**, 3000, 0xdc, 0x7c);
      OpenLEDLight_One(-1); g+0x3940=1; return; (else g+0x3940=1; return).
    * else: C=0, V=0, 0x3944=0.
    * **4 statics to add**: g+0x3940/0x3944/0x3948/0x394c (names mine:
      s_np1100Charged / s_np1100X / s_np1100CriticalTicks /
      s_np1100VeryLowTicks). NMMessageDialog::information(QWidget*,
      QString,int,int,int) 5-arg — **the tree's nmmessagedialog.h HAS it** ✓.
      OpenLEDLight_One — tree's global.h ✓.
- **THE ServerApplication +8 LAYOUT SHIFT (prerequisite discovery)**: the
  vendor's m_ps@0x74/m_ps_last@0x78/m_screensaver@0x7c/kf@0x70 vs MINE
  0x6c/0x70/0x74/0x64 — **the vendor's ServerApplication has 8 EXTRA BYTES
  before kf** (an unknown vendor-only member or members). powerChange's
  flag@0x9c = bit 3 of the vendor's bitfield int (the tree has 3 bitfields
  m_keyclick/m_screentap/m_alarm_sound — bits 0-2; bit 3 = a vendor-added
  flag). **Resolving the full vendor ServerApplication layout (decompile all
  its methods, map every member) is the PREREQUISITE for the apmTimeout
  rewrite + powerChange + usbChange** — they all index members by vendor
  offsets.
- **Front structure (updated)**: (1) ServerApplication LAYOUT RE (member map
  — prerequisite), (2) apmTimeout rewrite (data complete above — mechanical
  once layout is known), (3) powerChange (data complete — mechanical + the
  ChargeWidget/NMTurnonDisplay/NMQPowerOff deps), (4) usbChange +
  NMQUSBMsgBox, (5) ChargeWidget class (singleton: instance/self +
  paintEvent/showBattery/updateStatus/event/resetQpeLaunchTime; the
  widget_state@0x38 bit-2 gate ties it to the power flow), (6)
  DesktopPowerAlerter slim (no alert/tr; ctor args need the vendor new-site
  RE). B_IS_SXC stopgap stays until powerChange lands (natural reference).

### 27z-add50 ServerApplication LAYOUT RESOLVED + apmTimeout REWRITTEN (increment G, opie-vendor 80d8e0d34)
- **THE +8 LAYOUT SHIFT — FULLY RESOLVED**: the vendor ServerApplication
  members before kf are **TWO Opie::Ui::NMQUSBMsgBox* dialogs** (0x64
  m_usbDlg1 / 0x68 m_usbMsgBox — usbChange creates/deletes BOTH:
  operator_new(0xcc) + NMQUSBMsgBox(0, name, 1, 0x1003) + exec; the ctor
  nulls both — raw-disasm `sw zero,100/104` verified, Ghidra had folded one
  store) + a dead 4-byte slot (0x6c — no method touches it). The tree's `pa`
  member is REMOVED (vendor has no pa between kf and m_ps; the alerter is
  dead). Full vendor map: 0x64/0x68 NMQUSBMsgBox*, 0x6c dead, kf@0x70,
  m_ps@0x74, m_ps_last@0x78, m_screensaver@0x7c, m_apm_timer@0x80,
  m_suspendTime@0x84 (QDateTime = 12B: **QDate vptr+jd** + QTime),
  m_powerVeryLow@0x90, m_powerCritical@0x94, m_currentPowerLevel@0x98,
  bitfield int@0x9c (bits 0-2 sound flags + **vendor bit 3** — the ctor does
  `0x9c |= 8` and powerChange execs NMTurnonDisplay::instance(FALSE) while
  it is set).
- **THE powerChange/apmTimeout GATE — SOLVED**: `qApp->0x64/0x68` (this IS
  qApp — ServerApplication is the app) = the two NMQUSBMsgBox dialogs; the
  gate = `widget_state@0x38 & 4` = **testWState(4)** on either dialog -> skip
  the power flow (the old "blocked on runtime RE" gate was a MEMBER-ACCESS
  misread, not a runtime mystery).
- **apmTimeout REWRITTEN to the vendor's state machine** (decomp @ 0x466690,
  add49 data): Online resets the two low-battery counters (no return —
  falls through to bat==100); bat <= m_powerVeryLow: rate-limited GBK
  NMMessageDialog::information(0, 电池电量低请及时充电 (exact vendor bytes
  \xb5\xe7\xb3\xd8...\x21), 3000, 0xdc, 0x7c) + OpenLEDLight_One(-1); nested
  bat <= m_powerCritical: + puts(" =========== shutdown ============ ") +
  **singleShot(3000, this, SLOT(np1100_Shutdown()))**; normal range resets
  all 4 counters; bat==100: charged-tick, 2nd+ tick -> processPID
  ("neplayer") < 1 + the NMQUSBMsgBox testWState(4) gate -> GBK 充电完成!
  dialog; else resets. 4 new file-scope statics (vendor g+0x3940/0x3944/
  0x3948/0x394c) + gbkMessage helper (QTextCodec GBK->toUnicode).
- **DesktopPowerAlerter DEAD**: alert() removed (decl + def); the class is
  never instantiated (ctor nulls the dialog members instead) -> the inline
  ctor's tr() calls drop out of the dynsym -> **DesktopPowerAlerter dynsym ==
  vendor 10/10 EXACTLY**.
- **VERIFIED**: apmTimeout reads 0x74/0x78/0x7c/0x90/0x94 == vendor offsets;
  qwsEventFilter reads kf@0x70 == vendor; NEEDED still vendor-exact; build
  GREEN (bin/qpe 678106 B). NMQUSBMsgBox forward-declared only (the
  usbChange front reconstructs it: 0xcc=204B, ctor(QWidget*, const char*,
  bool, uint), hide/show/eventFilter — the apmTimeout gate uses
  void*-casts until then).
- **REMAINING FRONTS**: (1) **powerChange** (fully decoded in add49 —
  suspend/resume/charge orchestrator; the B_IS_SXC stopgap retires when it
  lands — natural reference), (2) **usbChange + NMQUSBMsgBox** (the two
  dialog members + gates now in place — usbChange @ 0x?? 509-line decomp in
  /tmp/opencode/usb.txt: creates both dialogs, setIcon, exec, delete),
  (3) AppLauncher execute-variants + me() (g+0x38b0 singleton), (4)
  FirstUse internals (deferred — add47 data), (5) DirectMovie/SplashScreen.

### 27z-add51 NMQUSBMsgBox class reconstructed + the 0x68 member correction (increment H, opie-vendor d37ca7420)
- **Opie::Ui::NMQUSBMsgBox RECONSTRUCTED** (nmqusbmsgbox.h/.cpp — the
  usbChange dialog #1, ServerApplication member @0x64): a full-screen
  QDialog with the np1000 USB background image (**qpeDir() +
  "pics/np1000/systemsettings/usb.png"** — exact string, setBackgroundPixmap),
  StrongFocus (setFocusPolicy(3)), setFocus, showFullScreen, and a SELF
  event filter that **CONSUMES ESC** (Qt::Key_Escape = 0x1000 — QKeyEvent's
  ushort k field; the vendor compares *(short*)(e+0x10) == 0x1000 on
  KeyPress(6)/KeyRelease(7)). show() = center-on-desktop (the vendor reads
  the raw crect fields — (desk.w-desk.x+1)/2 - (this.w-this.x+1)/2 per axis;
  move() IS virtual (qwidget.h:350) == the vendor's vtable[47] call) +
  QWidget::show(). hide() = pure QWidget::hide(). Size 0xcc = 204:
  QDialog(168) + **QPixmap@0xa8** (ctor disasm verified: addiu a0,s3,168) +
  **20 dead bytes (0xb8-0xcb — never touched by ANY method; padded to match
  the vendor's operator_new(0xcc))**.
- **VERIFIED**: NMQUSBMsgBox dynsym == **vendor 13/13** (metaObj/className/
  eventFilter/hide/initMetaObject/~x2/show/staticMetaObject/vtable/thunks x2/
  metaObject) — the only delta is the CTOR's dynsym entry, which appears when
  usbChange references it (unused until then — the same export rule as
  B_IS_SXC). RE-FINE: the .rodata strings adjacent to the vendor's className
  carry 'hide()' + 'eventFilter(...)' — possibly slot metadata; the tree's
  NMQShutDown family pattern (hide() non-slot, eventFilter virtual) followed.
- **THE 0x68 MEMBER CORRECTION (increment G fix)**: 0x68 is a libnm
  **NMMessageDialog***, NOT NMQUSBMsgBox — usbChange creates it
  NMMessageDialog(activeWindow, 1, "", 0x1003) + **setIcon(1)** + exec
  (operator_new(**0xb8**) = 184). serverapp.h: m_usbMsgBox = NMMessageDialog*
  (forward-declared; full decl in nm/nmmessagedialog.h — which already has
  the matching ctor (parent, modal, name, ...) + setIcon/setButton/
  information surface); m_usbDlg1 = Opie::Ui::NMQUSBMsgBox*. The apmTimeout
  gate casts are now clean static_cast<QWidget*>.
- **usbChange RECON STILL AHEAD** (509-line decomp, /tmp/opencode/usb.txt):
  the np1000 USB-notification handler — printf banner, param_1.upper()
  compared against strings (-0x3658/-0x325c), ChargeWidget::instance()->
  vtable[0x198] call, fopen/fscanf file reads (-0x5630, -0x4274 paths +
  strstr checks -0x4264/-0x4260), **Np1000_mmc_fat_check** helper, more
  system() calls (-0x3148/-0x31b8/-0x316c/-0x3244...), the 0x64
  NMQUSBMsgBox create+exec+delete and 0x68 NMMessageDialog create+setIcon+
  exec+delete paths. ~15 strings still to decode — the next increment.
- **powerChange STILL AHEAD** (add49 data complete; needs ChargeWidget —
  the unresolved-multi-secondary widget class — or a forward-declared
  instance() call).
- **STATUS**: bin/qpe 685067 B, build GREEN, NEEDED vendor-exact, repos
  clean after commit. Fronts: usbChange (~15 strings + transcription),
  powerChange (needs ChargeWidget), AppLauncher execute-variants + me(),
  FirstUse internals (deferred), DirectMovie/SplashScreen.

### 27z-add52 ChargeWidget reconstructed + the vendor qpe is a CORRUPTED variant (increment I, opie-vendor 31f0bc526/7f54cd3cb/20388ffe3)
- **ChargeWidget RECONSTRUCTED** (chargewidget.h/.cpp — the np1000
  charge-icon overlay + 3-day reboot watchdog; sizeof 0xd0 = 208
  verified via instance()'s operator_new(208)): QDialog(168) + 4
  reserved bytes @0xa8 (vendor NEVER touches) + m_state@0xac +
  QTimer* m_timer@0xb0 + m_udc@0xb4 (**vendor never initializes it —
  reproduced**) + QDateTime@0xb8 (launch stamp) + QDateTime@0xc4
  (last-activate stamp). Methods: instance (lazy singleton, self@BSS),
  ctor (QDialog(parent,name,**TRUE**,flags|**0x80001011**) +
  setFixedSize(320,240) + setBackgroundColor(Qt::black) +
  resetQpeLaunchTime), dtor (m_timer->stop() + delete via vptr[1]),
  updateStatus (throttled /proc/jz/udc probe every 11th tick + strstr
  INSERT -> m_udc; readStatus().batteryStatus() state machine;
  watchdog: docked && bs==0x40 && daysTo(launch)>=3 && secsTo(activate)
  >=897 -> puts(GBK 52-byte string, exact bytes verified in .rodata) +
  system("reboot")), showBattery (QCopEnvelope("QPE/System",
  "setScreenSaverInterval(int)") << -1; lazy 500ms QTimer with the
  vendor's VERBATIM connect strings "2timeout()"/"1showBattery()";
  raw-id start guard; debug printf; repaint), event (WindowActivate ->
  stamp + showBattery; WindowDeactivate -> stop; **ESC swallowed with
  return FALSE without the base call** — raw disasm verified v0=zero;
  else QWidget::event — vendor references QWidget::event, NOT
  QDialog::event), paintEvent ("np1000/charge/charge%1.png".arg(
  m_state,0,10) + Resource::loadPixmap + centered drawPixmap + p.end()).
  3 dtor + 2 ctor copies = the vendor's toolchain duplication pattern.
- **VERIFIED**: ChargeWidget dynsym == **vendor 18/18** (instance()
  exports once referenced — now via the Launcher ctor); ctor codegen
  INSTRUCTION-IDENTICAL to the vendor (lui/ori 0x80001011, or a3, spill
  16(sp), li a3,1, jalr); setBackgroundColor double-deref shape matches
  (lw v0,[black]; lw a1,0(v0); jalr); updateStatus constants 11/5/3/897
  in disasm; NEEDED vendor-exact; build GREEN (bin/qpe 695402 B).
- **0x80001011** = WType_TopLevel(0x01)|WStyle_Customize(0x10)|
  WStyle_StaysOnTop(0x1000)|**0x80000000 (vendor-only bit, not in the
  Qt enum)**.
- **NMQUSBMsgBox CTOR FIX** (increment I): the vendor base call FORCES
  modal=TRUE (li a3,1 @0x476008) + f|0x10 (ori v0,v0,0x10 @0x476004) —
  o32: this=a0 leaves 3 explicit registers, **the 4th arg (WFlags f)
  goes on the stack** (sw v0,16(sp)). The tree had passed
  (parent,name,modal,f) through — fixed to (parent,name,TRUE,
  f|WStyle_Customize); codegen ori verified.
- **Launcher ctor** (launcher.cpp — commit 20388ffe3): the vendor ctor
  (0x445cc8-0x445f34) = QMainWindow(0,"PDA User Interface",
  Customize|GroupLeader) + QGDict(17,0,1,0)@0xb4 (m_taskDict) + vptr
  stores + Config("Launcher")/setGroup("DocTab")/readBoolEntry("Enable",
  true)->m_docTabEnabled **byte@0xb0** + **ChargeWidget::instance()**
  (@0x445ed8 — after the readBoolEntry sequence, before the ~Config
  tail call @0x4d2480; unconditional) + ~Config. Tree matched except
  instance() — ADDED (completes the 18/18 export).
- **createGUI fprintf FIX (real runtime bug)**: the tree passed the
  QCString OBJECT through varargs (non-POD -> aborts; compiler now
  warns). Vendor @0x448574 passes [shd+4] = QCString::data() chain
  (QGArray::data() = shd->data, qgarray.h:67; array_data = {QShared
  ref@0, char* data@4, uint len@8}) — added .data().
- **THE VENDOR qpe (ProgFS copy) IS A CORRUPTED VARIANT** — systematic
  .got damage on ALL external references: [0x4d2504]=0 (should be
  QWidget::setBackgroundColor stub), [0x4d32b4]=0 (Qt::black),
  [0x4d2a58]=0 (QDate/QDateTime vtable), [0x4d2f24]=0 (shared_null),
  [0x4d2848]=**&Launcher::metaObj (BSS!)** (should be
  Config::readBoolEntry), [0x4d3398]=0x4d3990 (BSS!) (should be
  fprintf), [0x4d2d68]=0 (stderr) — and the ENTIRE 004d2/004d3 .got
  range has ZERO relocations (2108 relocs all REL32, covering only
  004cf/004d0/004d1; .rel.dyn stripped of external entries). The boot
  path initApplication -> new Server (@0x457000) -> Launcher ctor ->
  readBoolEntry **jumps into BSS** -> those bytes CANNOT run. libqpe.so
  is normal (5729 relocs). The code/strings/semantics are intact and
  remain the RE authority; Ghidra's decompilations/labels stay valid.
- **Ghidra label mechanism SOLVED (partially)**: PTR_<name> labels on
  statically-filled slots = **value->dynsym matching** (PTR_powerChange
  =0x469270, PTR_ChargeWidget=0x46e90c, PTR_self=0x4d3950,
  PTR_metaObj=0x4d39f0 all verified against nm). The zero/corrupted
  slots' labels (setBackgroundColor/black/vtable/setPen/tr) remain
  mechanistically unexplained but every one is SEMANTICALLY verified by
  call context. Dumped all 943 .got labels -> re/ghidra-got-labels.txt
  (untracked artifact) — the authoritative slot identity map.
- **Stub scheme**: EVERY stub (vendor AND my build — same toolchain) =
  `lw t9,[PLTGOT0]; move t7,ra; jalr t9; li t8,N` — t8 = per-stub index
  (NOT the reloc index; reloc[411]=setBackgr... vs t8=411=loadPixmap).
  [PLTGOT0]=0 in-file in both binaries (runtime fill = toolchain/loader
  internal — unresolvable here, identical in my verified build). gp
  model confirmed per-function: lui/addiu constants compensate so
  gp=0x4D9F30 always (ChargeWidget ctor 0x6B624+0x46E90C, NMQUSBMsgBox
  ctor 0x63F58+0x475FD8, Server ctor 0xBDE74+0x41C0BC, _init).
- **Qt facts nailed down**: Qt::black = **4-byte materialized reference**
  (_ZN2Qt5blackE size 4 in libqte D — QColor& stored as a pointer; the
  double-deref `lw a1,0(v0)` loads the QColor* = stdcol[2] ✓ — my build
  emits the same shape). **QWidget : QObject, QPaintDevice (MI)** —
  QPaintDevice vptr @0x24 (QObject part = 36B) — QPainter(this+0x24) =
  natural MI adjustment; ctors store both vptrs (ChargeWidget:
  [vtable]+8 @0, [vtable]+0x1b0 @0x24). **QRect stores CORNERS**
  (x1,y1,x2,y2 — qrect.h:123) — width()=x2-x1+1 INLINE (qrect.h:233) —
  the "quirky" (f54-f4c)+1 formulas are natural width()/height().
  **QTimer has ONLY {int id; bool single;}** — id@+0x24, INV_TIMER=-1
  (qtimer.cpp:98); **isActive() is DECLARED but NOT IMPLEMENTED in this
  Qt (absent from BOTH libqte builds — a call would not link!)** — the
  vendor inlines the id test (lw v0,36(a0); bltz); the tree reproduces
  it via a documented offset-read helper (chargeTimerRunning).
- **readStatus** = PowerStatusManager::readStatus() (tree power.h; tree
  libqpe @0xe8480, vendor libqpe @0xe8e94 — matching the power.h note);
  PowerStatus layout ac@0/bs@4 ✓ — updateStatus's [ret+4] = bs.
- **STATUS**: bin/qpe 695402 B, build GREEN, NEEDED vendor-exact, repos
  committed (opie-vendor 20388ffe3). Fronts left: **usbChange** (509-line
  decomp — strings now ALL decoded: /proc/jz/mmc + INSERT, /proc/jz/mmcwp
  + RW/RO, CABLE-ADD/REMOVE, killall/fuser/umount/modprobe jz4740_udc +
  g_file_storage scripts, Np1000_mmc_fat_check, the GBK 您想进入U盘模式?
  dialog, the 0x64 NMQUSBMsgBox + 0x68 NMMessageDialog flows),
  **powerChange** (add49 data complete; ChargeWidget now available —
  vtable[101]=QDialog::accept(), vtable[102]=QDialog::reject()),
  AppLauncher execute-variants + me(), FirstUse internals (deferred),
  DirectMovie/SplashScreen + the splash global.

### 27z-add53 usbChange reconstructed + the np1000 script helpers (increment J, opie-vendor ea6dff969)
- **ServerApplication::usbChange(const QString&) RECONSTRUCTED** (the
  np1000 USB cable/mode handler — vendor @0x46a494, 509-line decomp
  FULLY decoded; dynsym T, vendor-exact mangling _ZN17ServerApplication
  9usbChangeERK7QString). Flow:
  - banner printf("#####%s####%s#######\n", msg.ascii(), own signature);
  - **CABLE-ADD**: ChargeWidget testWState(4) gate → AppLauncher::me()->
    isRunning("flash") kill → deviceMounted(/dev/ssfdc1 + /dev/mmcblk0)
    + /proc/jz/mmc INSERT probe → kill -23 script → GBK
    **您想进入U盘模式?** NMMessageDialog(qApp->activeWindow(), TRUE, "",
    0x1003) + Button0=是(\xca\xc7)/Button1=否(\xb7\xf1) + IconInformation
    + **CHECK_PTR (vendor serverapp.cpp:1503 = 0x5df!)** +
    m_screensaver->setBacklight(-1) → exec()==0: flag=1 + kill -25
    script; exec()!=0: flag=0 + mmcwp RW/RO → " ro=0,0/1 " + kill -9/
    umount/modprobe g_file_storage scripts + NMQUSBMsgBox(0,"",TRUE,
    0x1003) + exec + np1300_mount_check();
  - **CABLE-REMOVE (flag==0)**: reject + udc/mmcwp probes + the DEAD
    ro-option (vendor computes "  "/" -r ", never uses — reproduced) +
    Global::Np1000_mmc_fat_check() disk → " mount -t vfat -o
    codepage=936,iocharset=cp936 <disk> /mnt/mmc " + rmmod
    g_file_storage/jz4740_udc + mount/remount scripts; delete m_usbDlg1;
  - **POWER-ADD**: EMPTY vendor branch; **POWER-REMOVE**: reject +
    delete m_usbDlg1;
  - **tail (every msg)**: CABLE-REMOVE → reject + close lingering
    m_usbMsgBox (testWState(4)) + flag=0.
  Every script string = vendor EXACT bytes (verified in .rodata — the
  kill/umount/modprobe/mount scripts incl. tabs, backticks, the 203B
  and 243B monsters).
- **THREE vendor static helpers** (local functions, no dynsym):
  - **sysScript @0x46253C** (right after ServerApplication::shutdown):
    printf("#%s#\n", cmd) + system(cmd) — every script goes through it;
  - **deviceMounted @0x469010**: setmntent("/proc/mounts","r") +
    getmntent loop; matches **QFile::decodeName(QCString(
    ent->mnt_fsname)).left(11).contains(dev, TRUE)** — the left(11)
    truncates "/dev/mmcblk0" (12 chars) so that probe NEVER matches
    (vendor bug — reproduced); the vendor LEAKS the mount table on a
    hit (no endmntent before return 1 — we close);
  - **np1300_mount_check @0x4671D8**: printf self-banner + /proc/mounts
    parser (sscanf " %s %s %s %s %d %d" — 6 conversions required, the
    3rd %s targets a zeroed 12-byte region); for every /dev/loop0..8
    mount: sysScript("umount <mnt>;losetup -d /dev/loopN") — loop
    mounts block the USB mass-storage export (runs after entering
    U-disk mode).
- **AppLauncher::me()** — vendor @0x432b68 = `return *(AppLauncher**)(
  0x4d38b0)` — the tree ALREADY had the global (file-static
  appLauncherPtr: ctor sets @0x433d88/0x4341ec, dtor clears @0x435e5c/
  0x436114/0x4363e4) — only the accessor was missing. Added.
- **THE 0x6c MYSTERY SOLVED** (add50's "dead slot"): m_np1000Slot6c is
  a **BYTE** member (sb/lbu accesses) — 1 = the NMMessageDialog exec()==0
  (U-disk confirmed) path, 0 = exec()!=0 or after the CABLE-REMOVE
  close; the CABLE-REMOVE scripts run only while it is 0; the vendor ctor
  NEVER initializes it (reproduced). serverapp.h: void* → char.
- **reject() access**: QDialog::reject() is PROTECTED — the vendor calls
  it via vtable[102] from usbChange/powerChange; chargewidget.h gains
  `friend class ServerApplication` (codegen-neutral, no extra symbols —
  ChargeWidget dynsym stays 18/18).
- **TOOLCHAIN FACTS nailed**:
  - **Compact local calls**: `lw v0,[0x4d1f64]; addiu t9,v0,off; jalr
    t9` — base slots 0x4d1f64=0x460000 / 0x4d1f68=0x470000 (+16-bit
    offsets reach local .text functions). This is what the "PTR_LAB_
    004d1f64+0x253c" decompile notation means (0x46253C = sysScript etc).
  - **QString::latin1() returns const char\*** in Qt 2.3.10 (qstring.h:
    504) — the vendor's `move a0,v0` call shape reproduced (tree test
    compile verified identical codegen); ascii() likewise (qstring.h:
    503).
  - **qApp->activeWindow()** = inline wrapper over the **static member
    QApplication::active_window** (qapplication.h:287/380; libqte B
    @0x543f8c) — the vendor's [0x4d35f8] slot = that symbol's GOT entry
    (zeroed in the corrupted ProgFS binary — add52).
  - Np1000_mmc_fat_check = **Global::Np1000_mmc_fat_check()** (tree
    libqpe @0xe8... + library/global.h:102 — already reconstructed by an
    earlier increment; the vendor qpe imports it).
- **VERIFIED**: build GREEN (no new warnings), NEEDED vendor-exact,
  bin/qpe 709389 B, ChargeWidget 18/18, usbChange+me() T in dynsym.
- **STATUS**: fronts left — **powerChange** (add49 data complete;
  ChargeWidget NOW available: vtable[101]=accept/[102]=reject; needs
  NMQPowerOff/NMTurnonDisplay/blackwidget/telnetd flows), **systemMessage
  dispatch** (usbChange @0x46c4bc + powerChange @0x46c820/0x46c980 call
  sites located; gating strings pending), AppLauncher execute-variants +
  runningApplications drop, FirstUse internals (deferred),
  DirectMovie/SplashScreen + the splash global.

### 27z-add54 powerChange reconstructed — the np1000 suspend/resume orchestrator (increment K, opie-vendor 5e408b15a)
- **ServerApplication::powerChange(const QString&) RECONSTRUCTED** (vendor
  T @0x469270, 355-line decomp — add49 + full decode; dynsym T,
  vendor-exact mangling; NEEDED vendor-exact; bin/qpe 717533 B).
  Every script string vendor-EXACT (20+ verified in .rodata). Flow:
  - banner + **the two usb-dialog gates** (testWState(4) — the vendor
    reads qApp+0x68/0x64 — this==qApp — the add50 "member-access
    misread" confirmed: they ARE m_usbMsgBox/m_usbDlg1) + the DEAD cmd
    accumulator (" ", never appended, freed at exit) +
    **m_np1000Flag3 = TRUE** (this+0x9c |= 8 — the suspend tail checks it).
  - **"poweroff"**: !udcInserted -> new NMQPowerOff(0,"qpf",TRUE,0)
    (**operator_new(172) — tree sizeof(NMQPowerOff) == vendor li a0,172**
    @0x469664) + Global::OpenLEDLight_Cycle(1) + exec; else
    **RECURSE powerChange("suspend")**.
  - **"resume"**: puts("======= hotplug -> resume ===== ") only.
  - **"suspend"**: ChargeWidget visible -> **accept()** (vtable[101];
    chargewidget.h friend covers the protected QDialog::accept);
    NMTurnonDisplay::instance(FALSE) — **m_np1000Busy @0x24 NEW member**
    (nmturnondisplay.h; the vendor derefs WITHOUT a null check —
    reproduced) or the re-entry flag -> return; setListenModel(false);
    flag=1; sysScript(stop_service); then udcInserted picks:
    - **the BIG loop**: WAV stop (B_IS_SXC flag + DestroyPlayWAVfast +
      "echo 0 > /proc/jz/amp" + clear — **the add46 comment's "vendor
      NEVER writes it" is WRONG — powerChange reads AND clears; comment
      RE-FINED**); QCop "allNotBusy()" envelope (**loop-scoped — the
      vendor's env+Config live to the iteration end (~Config @296, ~env
      @298; break paths destroy at 300/301) — reproduced by loop-body
      scope + reverse destruction**); " np1kill  ap  "; usleep(300000);
      /tmp cleanup; opiealarm; fflush(stdout); Config("TurnonSetting",
      User)/setGroup("Setting")/readNumEntry("TYPE",0) — **TYPE!=0:
      qt_screen->screenGfx() -> fillRect(0,0,w,h) -> DELETE the gfx
      (vendor quirk — QGfx vtable[27]=fillRect counted from qgfx_qws.h;
      w/h = [qt_screen+0x41c]/[qt_screen+0x424] = width()/height())** +
      blackwidget recreate (**new QWidget(0,"blackwidget",0) —
      operator_new(156) = vendor li a0,156 @0x469bd0; resize(320,240) =
      vtable[48]; setBackgroundColor(QColor(0,0,0)) = vtable[20] — the
      vendor builds the QColor via the (int,int,int) ctor, NOT Qt::black**;
      showFullScreen); "echo  0 > /proc/jz/rtc "; NMTurnonDisplay::
      instance(TRUE); m_screensaver->setInterval(-1); /bin/sync; umount
      /mnt/mmc; first-pass-only noah_net_power_manager.sh suspend;
      blackwidget showFullScreen again; qApp->processEvents();
      !udcInserted -> " echo 1 > /proc/sys/pm/suspend  "; puts
      ("resume start!!!"); setInterval(-1) again; /proc/jz/rtc "rw"
      fscanf %s + strstr ENABLE -> re-echo + rtcEnabled; open
      ("/dev/rtc",2)+ioctl(0x20007002)+close; !udcInserted -> break;
      blackwidget->hide() (**QWidget vtable[40]=hide — resolved via the
      tree libqte _ZTV7QWidget relocs: [20]=setBackgroundColor,
      [27]=unsetCursor, [40]=hide, [48]=resize**); "np1kill ap"; rmmod
      g_file_storage/jz4740_udc; ChargeWidget exec()==1 -> break;
      firstPass=false.
    - **the simple path** (cable present): same WAV stop + "np1kill ap"
      + rmmod; exec==1 -> done; else **RE-ENTER the big loop**.
  - **tailCheck**: m_np1000Flag3 -> NMTurnonDisplay::instance(FALSE)->
    exec() (**its own exec @0x4d357c** — vs QDialog::exec @0x4d2c50);
    !done -> noah_net_power_manager.sh resume — **the rtcEnabled
    big-loop path jumps past the tailCheck** (goto commonTail) after its
    own resume script.
  - **commonTail**: QCopEnvelope("QPE/System","resetWifiStatus()")
    (temporary — dtor sends); noah_net_service_manager.sh start_net_
    service telnetd; puts("resume end!!!"); delete blackwidget; flag=0.
- **New statics**: s_blackWidget (vendor BSS 0x4d3938, QWidget*) +
  s_np1000SuspendFlag (vendor BSS 0x4d3935 — **char**, sb/lbu verified)
  + **udcInserted()** (vendor @0x462488: fopen /proc/jz/udc "r" +
  fscanf %s + fclose + strstr "INSERT" -> sltu bool; **the vendor
  strstr's the buffer even when fopen FAILED — uninitialized stack —
  reproduced**) + extern char B_IS_SXC_DESKTOP_SOUND_OPENG +
  **extern "C" DestroyPlayWAVfast** (librecorder.so.1.0.0 T — the tree
  lib has it; the qpe dynsym shows U DestroyPlayWAVfast + U qt_screen —
  vendor-identical imports).
- **qt_screen** = `extern QScreen* qt_screen` (qgfx_qws.h:278; libqte B
  @0x543c78) — the tree already uses it (firstuse.cpp/server.cpp
  mapToDevice); QScreen layout verified: screenclut[256]@4..0x404,
  **w@0x41c, h@0x424** (the vendor's direct reads == width()/height()).
- **VERIFIED**: build GREEN, NEEDED vendor-exact, powerChange T +
  DestroyPlayWAVfast U + qt_screen U, operator_new 172/156 = vendor,
  all strings in .rodata.
- **REMAINING vendor-only dynsym** (after I/J/K): systemMessage dispatch
  wiring (usbChange @0x46c4bc + powerChange @0x46c820/0x46c980 call
  sites — gating strings pending), AppLauncher exappExecute/xxExecute/
  execute variants + me() consumers + runningApplications drop,
  DirectMovie 9 + SplashScreen 4 + the splash B global, FirstUse
  internals (deferred), QLabel::metaObject thunk + Server::tr artifact.

### 27z-add55 systemMessage dispatch tail + Calibrate qcopReceive (increment L, opie-vendor 99217d372)
- **ServerApplication::systemMessage DECODED FULLY** (vendor T @0x46bb8c,
  544-line decomp): a 21-branch strcmp chain. Branches 1-9 = the tree's
  upstream set (setScreenSaverInterval/Intervals, setBacklight,
  setScreenSaverMode, reloadPowerWarnSettings, reloadNp1000_light,
  setDisplayState, suspend, sendBusinessCard) — the tree ALREADY matched
  (the add54-era "missing reloadNp1000_light" worry was a misread; it's
  there). **The vendor MOVED setListenModel(int)** from its upstream
  slot (after reloadNp1000_light) into the np1000 block (@-0x2f88).
- **The 12 vendor-only branches** (chain order = strcmp order):
  - setMouseMount(QString) @-0x5050 / setKeyboardMount(QString) @-0x5020:
    QString s; stream >> s; s.lower().compare("on")==0 -> QCopEnvelope
    ("QPE/Card" @-0x5600, <method>) << QString("on"); else
    s.lower().compare("off")==0 -> same with "off". **lower() is called
    TWICE (once per sub-branch)** — vendor quirk reproduced. Identities:
    [0x4d26d4]=QString::lower() const (sret: a0=dest,a1=this),
    [0x4d2a24]=QString::compare(QString const&), [0x4d2190]=free
    operator<<(QDataStream&,QString const&), envelope ctor [0x4d2cac].
  - **usb(QString) @-0x50f8 -> usbChange(s)** — THE usbChange dispatch
    (call @0x46c4bc; makes increment J's handler reachable).
  - net(QString,QString) @-0x2ff0: 2× stream >> ; QCopEnvelope
    ("QPE/Card","setNetMount(QString,QString)" @-0x4fec) << s1 << s2.
  - setJoystick(QString) @-0x2fd8: reads the payload and DROPS it
    (vendor no-op branch).
  - NP1000_shutdown(int) @-0x3d0c: stream >> int (discarded); puts the
    38-byte banner '**********************  suspend !!!!! ' (24 stars,
    2 spaces, suspend, space, 5 !, trailing space — exact); powerChange
    ("suspend" @-0x3d7c).
  - **power(QString) @-0x2f98 -> powerChange(s)** (the @0x46c820/0x46c980
    call sites — powerChange reachable).
  - setListenModel(int) @-0x2f88 (moved; tree's `setListenModel( m == 1 )`
    kept).
  - test() @-0x2f74: **heap QMessageBox — operator_new(0xb8=184)=
    sizeof(QMessageBox) — NEVER deleted (vendor leak reproduced)**.
    Fork's 10-arg ctor (qmessagebox.h:64): (caption, text, icon,
    button0, button1, button2, parent, name, modal, f): caption = GBK
    bytes b2 e2 ca d4 (测试), text = 17×'A', NoIcon, button0 =
    Yes|Default = 0x103, button1 = No|Escape = 0x204, button2 = 0,
    parent = qApp->activeWindow() ([0x4d35f8] = QApplication::
    active_window), name = "pmb", modal = TRUE, f = 0x1003 =
    WStyle_StaysOnTop|WType_Modal|WType_TopLevel. Then setButtonText
    (Yes=3,"Yes")/(No=4,"No") + exec() ([0x4d2c50]=QDialog::exec).
  - exitCharge() @-0x2f44: m_np1000Flag3 = FALSE (this+0x9c &= ~8 —
    the bit-3 flag powerChange sets!) + ChargeWidget::instance()
    ([0x4d3104]=0x46e9e0 DIRECT) ->accept() (vtable[101]) +
    m_screensaver->setInterval(-1).
  - test2() @-0x2f34 / test3() @-0x2f2c: ChargeWidget::instance()
    ->accept()/->reject() (vtable[102]).
- **Qt 2.3.10-fork internals NAILED this round** (all verified against
  the tree's own codegen — the tree's systemMessage prologue is
  structurally IDENTICAL to the vendor's):
  - QDataStream( QByteArray, int mode ) is PASS-BY-VALUE (qdatastream.h:
    52; vendor dynsym U QDataStream::QDataStream(QArray<char>, int)):
    `QDataStream stream( data, IO_ReadOnly )` compiles to [QByteArray
    temp copy-ctor + vptr store + ctor(stream,temp,1) + vptr re-store +
    ~QGArray]. IO_ReadOnly = 0x0001 (qiodevice.h:61 — the vendor's
    li a2,1).
  - **QArray<char> is POLYMORPHIC in this fork** ("vtable for
    QArray<char>" @0x4cf118; [0x4d2170]+8 = the vptr value stored in
    QArray objects — Itanium vptr = vtable symbol+8).
  - QString() default ctor = the shared-null dance (qstring.h:644:
    `d(shared_null ? shared_null : makeSharedNull()); d->ref();`);
    ~QString = the release pattern (`if (d->deref()) { if (d ==
    shared_null) shared_null = 0; d->deleteSelf(); }`). So the recurring
    decompile trio = QString locals: [0x4d2f24]=QString::shared_null,
    [0x4d2df4]=makeSharedNull(), [0x4d2d00]=deleteSelf().
  - `msg == "lit"` (QCString) compiles to: data = *( *(msg+4)+4 ) (the
    QCString double-deref — msg+4 → QGArray-ish part, +4 → char*), NULL
    check, strcmp(data, lit)==0 — and the compiler MERGES: data==0 at
    the first comparison exits the whole function (all later comparisons
    would be false too). The vendor's redundant mid-chain null checks
    are the same operator== guard, emitted per-branch by the vendor's
    compiler — semantically identical, not a source difference.
  - **operator== overload selection is observable**: the vendor's
    qcopReceive calls operator==(const char*, const QString&)
    (qstring.h:761; U in the vendor dynsym) → the source spells
    `"on" == s` (literal FIRST). `s == "on"` would select qstring.h:755
    instead. All three overloads are U in the vendor.
  - The vendor's QDataStream QString reads: [0x4d2234] = free
    operator>>(QDataStream&, QString&) (U in vendor dynsym);
    [0x4d2550] = QDataStream::operator>>(Q_INT32&) member.
- **Calibrate — three vendor deltas** (increment L):
  - **qcopReceive(const QCString&, const QByteArray&) slot** (vendor
    @0x44ae7c; moc string "1qcopReceive(const QCString&,const
    QByteArray&)"; the tree's regenerated moc emits it verbatim):
    msg == "setMouseMount(QString)" -> QString s; stream >> s;
    if ( "on" == s ) hide(). The GOT slot [0x4d2730] is NEVER loaded by
    qpe code — nothing connects the slot inside qpe (reachable by name
    via the meta-object only; the connection lived outside the
    reconstructed surface or was stripped).
  - **show()/hide() are VIRTUAL in the vendor**: Calibrate vtable
    @0x4d0a00 slots 39/40 = 0x44ad08 (Calibrate::show) / 0x44b600
    (Calibrate::hide) — **statically filled, NO relocs** (local symbols
    = defined in qpe = overrides; imported entries like slot 20
    setBackgroundColor HAVE R_MIPS_REL32 relocs). METHOD: readelf -r
    .rel.dyn — a vtable slot WITHOUT a reloc is a locally-defined
    override. Tree-verified after the change: vtable @0x4cc9b8 slots
    39/40 = 0x4502d4/0x450da4. QWidget vtable slot map (both binaries):
    20=setBackgroundColor, 39=show, 40=hide, 41=sysHide, 42=sysShow,
    47=move(QDialog), 48=resize(QDialog), 100=QDialog::done,
    101=accept, 102=reject, 103=setDefault.
  - **ctor tail** (C1 @0x44b7e8, ~6KB; C2 inlines the same): (1) i18n
    load — `QTranslator* trans = new QTranslator( qApp ); QString tfn =
    QPEApplication::qpeDir() + "i18n/" + QTextCodec::locale() +
    "/calibrate.qm"; load -> qApp->installTranslator or delete` — the
    SAME idiom as the tree's IrServer::IrServer (irserver.cpp:52-59) and
    FirstUse::reloadLanguages; the operator+ chain compiles to the
    vendor's [copy-ctor + fromLatin1(lit,-1) + 2-arg operator+=]
    sequence (tree IrServer codegen @0x4519a0 verified identical shape —
    literal→QString in chains goes through fromLatin1, NOT the
    QString(const char*) ctor). QTextCodec::locale() = qtextcodec.h:78
    (U in vendor). QTranslator::load has the 4-arg form (filename +
    3 QString::null defaults — the vendor's 3 null args = materialized
    defaults). (2) **write-only BSS byte @0x4d38e0**:
    `global = (usbHidDetected() && access("/Settings/pointercal",
    F_OK) == 0)` — the access result is captured in the f()-call delay
    slot (s0), then sltiu v0,s0,1 picks (access==0) when f()!=0; a
    leading sb zero is the ternary's init. **Only the two ctors touch
    it — never read inside qpe** (write-only quirk; reproduced as a
    file-static char). The scanner (vendor FUN @0x44a808, called via
    [0x4d1f40]-0x57F8): memset 2048 stack buffer; fopen
    "/proc/bus/usb/devices" "r"; fgets(buf,250) loop; strstr
    "Cls=03(HID  ) Sub=01 Prot=02 Driver=usbhid" -> 1. The needle sits
    directly BEFORE this class's moc strings in .rodata (same TU —
    confirms Calibrate as the defining TU).
- **RE toolchain notes**: stub-slot identification = Ghidra PTR_ labels
  + vendor dynsym demangled names (grep DEMANGLED output — mangled
  `_eq...` vs demangled "operator==" mismatched a grep once); lw opcode
  = 0x23 (w>>26), NOT 0x8f; sw/lw/sb/lb immediates scan for global
  refs; nm prints MANGLED names (demangle after); range-scan scripts
  must offset from the section's file base, not from the range start.
- **VERIFIED**: build GREEN (bin/qpe 726164 B), NEEDED identical, 22 new
  strings + GBK bytes in .rodata, moc slot table exact, Calibrate::
  qcopReceive T, 8 new U imports all vendor-matching, **tree-only
  UNDEFINED = 0** (no over-import), vendor-only defined 34 -> **33**.
- **REMAINING 33**: AppLauncher exappExecute/xxExecute (2), DirectMovie
  cluster (12 incl. vtable+killed B), SplashScreen cluster (8 incl.
  splash B + non-virtual thunk + vtable), DocumentList DiffAppLnks +
  app2LnkSet B (2), LayoutManager ctor+addDocked (2 — in tree's
  serverinterface.cpp but NOT dynsym-exported — likely anon-namespace/
  local; needs export), NMQShutDown ctor (via OpieScreenSaver::save —
  "auto-powerdown", operator_new(172), stored at member@0x68; tree's
  save() lacks it), QLabel::metaObject thunk, Server::tr,
  Launcher::flashCurrentIcon (tree has the decl+stub comment — check
  export), displayLogo (build-date banner "Jan 24 2009 22:39:18" + ANSI
  red NOAH ASCII art, qDebug×3, called from main(31) BEFORE the signal
  block), np1000_init_mount_usb_mmc (C), operator+/QDateTime-ctor
  demangle artifacts, vtable for QImageConsumer.

### 27z-add56 displayLogo + the vendor main prologue + the IRIX signal-numbering discovery (increment M, opie-vendor eb808b80a)
- **Vendor main DECODED** (T @0x457390): `Global::OpenLEDLight_Cycle(1);
  displayLogo(31); signal(SIGCHLD, SIG_IGN); signal(SIGSEGV,
  handle_sigterm); signal(SIGBUS, handle_sigterm); signal(SIGILL,
  handle_sigterm); signal(SIGTERM, handle_sigterm); setsid();
  setpgid(0,0); atexit(remove_pidfile); retVal = initApplication(argc,
  argv); if (doRestart) {...}` — i.e. upstream main + the LED/logo
  prologue, MINUS the SIGINT handler registration (5 signal calls,
  then a **dead `li a0,2`** before setsid — a leftover no source
  produces; documented, skipped).
- **TOOLCHAIN FACT — IRIX signal numbering** (corrects a misread):
  mipseltools-gcc412's asm-mips/signal.h defines SIGCHLD=18, SIGBUS=10,
  SIGUSR1=16, SIGCONT=25 (NOT the Linux-MIPS 17/7/10/18). So the
  vendor's li a0,18 / li a0,10 in main AND handle_sigterm ARE
  SIGCHLD / SIGBUS — **the signal set is upstream's, unchanged**. A
  Linux-numbering reading suggested SIGCONT/SIGUSR1 vendor edits; that
  was applied, caught by the tree's own codegen (SIGCONT compiled to
  25!), and reverted. handle_sigterm verified identical to upstream
  (tree codegen 18,11,10,4,15,2 -> SIG_IGN + qApp->quit == vendor
  decomp @0x4542ac).
- **displayLogo RECONSTRUCTED** (vendor _Z11displayLogoi T @0x454230 —
  the FIRST function of main.o; C++ linkage, NOT extern "C" — the
  c++filt display "displayLogo(int)" had suggested a raw C name; the
  raw dynsym entry is mangled): three qDebug calls —
  "Program Builded Time: %s %s\n" + "Jan 24 2009" + "22:39:18" (the
  vendor's build timestamp!); the 552-byte ANSI art literal
  (\x1b[%d;1m + NOAH logo + \x1b[0m\n) with the color param (main
  passes 31 = ANSI red); and a separate "\x1b[0m". Tree .rodata now
  carries the byte-exact art. main prologue: OpenLEDLight_Cycle(1) +
  displayLogo(31) (needs <qtopia/global.h>).
- **Vendor main.o cluster** (all one TU): displayLogo @0x454230,
  handle_sigterm @0x4542ac, remove_pidfile @0x4543a8, create_pidfile
  @0x454484, initEnvironment, **np1000_init_mount_usb_mmc @0x455c4c**,
  initApplication @0x45632c, main @0x457390 — so the remaining
  np1000_init_mount_usb_mmc (1760 B, C symbol) belongs in main.cpp.
- **execAutoStart mangled-key finding**: the vendor's
  `(anonymous namespace)::execAutoStart(QDateTime const&)` (T @0x465a9c,
  dynsym-exported) has key _GLOBAL__N__ZN11NMQPowerOffC2EP7QWidgetPKcbj
  — GCC keys anon namespaces by the file's FIRST function → the
  vendor's serverapp.cpp starts with NMQPowerOff's ctor definition
  (its ctor @0x466c78 sits in the serverapp.o cluster while the other
  NMQPowerOff methods sit in nmqpoweroff.o @0x461ccc-0x462a70). The
  tree's key = _ZN15QCopKeyRegisterC2Ev (QCopKeyRegister's ctor is the
  tree serverapp.cpp's first function). Both binaries EXPORT it — the
  delta is purely the mangled key (TU structure artifact). The body +
  togglePower: **vendor togglePower == tree source exactly** (excllock
  @0x4d3934, loggedin @0x4d3930, m_suspendTime=currentDateTime,
  ODevice vtable[19]=suspend, switchLCD(1), screenSaverActivate(0),
  mtabChanged envelope, login(1) if wasloggedin, execAutoStart(&
  m_suspendTime), excllock=0).
- **Export-mechanism findings** (tree bin/qpe: symtab T=603 vs dynsym
  T=484; vendor dynsym T=465): the tree's build exports CALLED/referenced
  functions; never-referenced ones stay symtab-only. Hence the
  export-only deltas: **flashCurrentIcon** (tree defines the empty stub;
  vendor never calls it either — dead GOT slot [0x4d3208], exported
  anyway — mechanism unknown), **LayoutManager ctor/addDocked** (defined
  in tree serverinterface.cpp; vendor references only from its own code
  region), **NMQShutDown ctor** (defined in tree nmqshutdown.cpp with
  the EXACT vendor signature (QWidget*, char const*, uint); never
  constructed in tree — the vendor constructs it in OpieScreenSaver::
  save, which the tree lacks). NO rootfs .so (146 scanned) references
  any of them — not the B_IS_SXC plugin mechanism.
- **OpieScreenSaver::save PREVIEW** (vendor @0x470410, 1963-line
  decomp — a WHOLESALE np1000 rewrite; next increment): m_level@0x64 =
  level; level==1: member@0x2c gate, delete old NMQShutDown@0x68
  (vtable[1]), AppLauncher::me()->isRunning(...) chain over ~25 app
  names ("cinema" @-0x2d68, "recorder" @-0x2d60, ... the -0x2ac4..
  cluster), then the usb-dialog gates ([qApp+0x68]/[qApp+0x64] =
  m_usbMsgBox/m_usbDlg1, widget_state@0x38 & 4 → return 1), local
  f()@0x46f26c == 0 → setBacklightInternal(-1) +
  **new NMQShutDown(0,"auto-powerdown"@-0x2ad4,0) (operator_new 0xac)
  -> @0x68 + showFullScreen** + return 1; level==2 tail: same gates +
  f() + setBacklightInternal(0). **NO networkOnline/sendKeyEvent/
  setDisplayStatus — the upstream case-2 logic is GONE.** Also a
  non-virtual thunk to save (OpieScreenSaver = QObject + QWSScreenSaver
  MI, -0x24 adjust).
- **VERIFIED**: build GREEN (bin/qpe 726237 B), main codegen
  1/31/18/11/10/4/15+setsid == vendor, handle_sigterm 18/11/10/4/15/2
  == vendor, art/banner/dates byte-exact, _Z11displayLogoi T, vendor-
  only defined 36 -> **35** (mangled-count basis; demangle-line basis
  had 33 pre-M).
- **REMAINING 35**: np1000_init_mount_usb_mmc (main.cpp TU),
  exappExecute/xxExecute (2), DirectMovie cluster (12), SplashScreen
  cluster (8 incl. splash B), NMQShutDown ctor (via save rewrite),
  DocumentList DiffAppLnks+app2LnkSet B (2), LayoutManager×2 +
  flashCurrentIcon (export-only), execAutoStart (mangled-key artifact),
  Server::tr, QLabel::metaObject thunk, operator+(QString,char*) (weak
  inline artifact), vtable for QImageConsumer, save() rewrite (big).

### 27z-add57 np1000_init_mount_usb_mmc — the mount-command builder (increment N, opie-vendor 695159611)
- **np1000_init_mount_usb_mmc RECONSTRUCTED** (vendor T @0x455c4c, 158-
  line decomp): raw dynsym = **_Z25np1000_init_mount_usb_mmcv — MANGLED
  C++** (checked before writing — the displayLogo extern-"C" misadventure
  earlier this session: c++filt output demangles BOTH forms; always grep
  the RAW nm). Second-visible main.o function (after initEnvironment,
  before initApplication). **Caller: initApplication, UNCONDITIONAL,
  right before create_pidfile()** (vendor @0x457080, slot [0x4d32cc]).
- **Semantics** (16 strings byte-exact): signal(SIGCHLD=IRIX 18, SIG_IGN)
  saved/restored around the whole body; fopen('/proc/jz/udc','r')+
  fscanf('%s',buf[36])+fclose — **read & DISCARD** (vendor quirk; the
  36-byte buffer + unbounded %s is the vendor's overflow risk);
  cmd = '  rmmod   g_file_storage;   rmmod   jz4740_udc; ';
  '/proc/jz/mmc' strstr 'INSERT' -> mmcInserted; '/proc/jz/mmcwp'
  'RW'/'RO' -> a ' ro=0 '/' ro=1 ' string computed then **DISCARDED**
  (vendor dead code); disk = '/dev/mmcblk0p1' ctor then
  **disk = Global::Np1000_mmc_fat_check() assigned over it** (the dead
  ctor is vendor codegen shape: sret temp + operator=(QString const&));
  if (disk != '' && mmcInserted): cmd += fromLatin1(' umount -f /mnt/mmc
  ; mount -t vfat -o codepage=936,iocharset=cp936  ') + disk +
  fromLatin1('  /mnt/mmc; ') [the operator+ chain compiles to the
  vendor's fromLatin1 + in-place += + copy shape — GCC temp-lifetime
  transform] + cmd += the ONE-trailing-space UsrDisk tail; else cmd +=
  the TWO-trailing-space UsrDisk tail (**the two UsrDisk strings differ
  ONLY in the trailing space count** — byte traps); then
  system(cmd.latin1()) + fflush(stdout).
- **Slot identities this round**: [0x4d2244] = QString::operator=(char
  const*) — **qstring.h:370 has it AND the tree's libqte exports it**
  (T @0x143b90) — the vendor's dynsym U list confirms; [0x4d2ae8] =
  QString::operator=(QString const&); [0x4d2018] = operator==(QString
  const&, char const*) (qstring.h:755); [0x4d2d5c] =
  Global::Np1000_mmc_fat_check; [0x4d31a8] = QString::latin1();
  [0x4d3034] = system; [0x4d3380] = fflush; [0x4d2e18] =
  QString::fromLatin1(const char*, int=-1); [0x4d2df8] = QString copy
  ctor; [0x4d2424] = QString(const char*) "deep copy".
- **Np1000_mmc_fat_check cross-ref**: the tree's library/global.cpp:613
  reconstruction (from an earlier increment) — parses /proc/partitions
  for mmcblk0 p1..p5, returns the SD disk (or '/dev/mmcblk0' with no
  partition; UNCONSTRUCTED QString on the pX<0 / 1-block-no-p5 paths —
  the vendor's uninitialized-read bug the tree already documents). The
  mount builder consumes its return with != '' — so the vendor lives
  with the garbage-compare on failure paths.
- **MIPS delay-slot argument setup**: the vendor's initApplication sets
  operator_new sizes in CALL delay slots (li a0,208/li a0,36 after the
  jalr — they feed THAT call, not the next). Server = operator_new(208)
  + ctor; SysFileMonitor = operator_new(36) + ctor(s).
- **DEFERRED**: the vendor's initApplication has an unverified
  update/store block between Network::createServer and the np1000_init
  call (lw v0,0(s5); call [0x4d25fc] update; sw s0,228(v0) — member
  @0xE4 gets a pointer) that the tree lacks; full initApplication
  comparison (vendor @0x45632c, ~4.1KB) = future increment. The tree's
  s->show() placement vs the vendor's is unverified.
- **VERIFIED**: build GREEN (bin/qpe 726492 B), mangled symbol matches,
  all 16 strings in .rodata, vendor-only defined 35 -> **34**.

### 27z-add58 OpieScreenSaver::save() rewrite + the NMQShutDown lifecycle (increment O, opie-vendor 5b49fdbe1)
- **Vendor save() DECODED** (@0x470410, 1963-line decomp — a WHOLESALE
  np1000 rewrite): upstream's case-0/case-1 dim/lightoff logic is GONE;
  only case 2 keeps the upstream shape (verified identical — suspend
  gate, LcdOffOnly path, F34=0x1051 key event; the vendor's
  m_disable_suspend<3 early return == upstream's >2&&... truth table).
  Structure: level==1 first, else { level==2, else-if level==0 }.
- **Member layout CONFIRMED** via the vendor's setIntervals (which
  writes 0x2c=(dim>0), 0x2d=(lightoff>0), 0x2e=(suspend>0),
  0x2f=LcdOffOnly): the tree's screensaver.h order == the vendor's —
  0x28 m_disable_suspend, 0x2c m_enable_dim, 0x2d m_enable_lightoff,
  0x2e/0x2f suspend/onlylcdoff, 0x32/0x33 AC variants, 0x54
  m_lcd_status, 0x61 m_on_ac, 0x64 m_level, **0x68 = NEW
  NMQShutDown* member** (tree header order puts it exactly @0x68).
  **The vendor gates case 1 on m_enable_dim and case 0 on
  m_enable_lightoff** — reversed vs upstream semantics; reproduced.
- **The two isRunning chains** (50 levels each, nested
  `if (!al->isRunning(app)) {next} else flag=true`, innermost assigns
  isRunning directly — the compiler's boolean-identity fold; flag
  uninitialized in the vendor — every path assigns): CASE1: cinema,
  recorder, nflash, flash, NEClassical, Studysync_{Word,Assist,Text,
  Integ,Other}, Examaid_{Eng,Chi,Math,Phy,Chy,Pol,Bio,His,Geo,Other},
  Videoteach_{...×10}, Testroom_{...×10}, tshow, seehear, conversation,
  vainteract, neplayer, ebook, dc, dv, **rmanager**, engspirit. CASE0:
  cinema, NEClassical, Studysync×5, Examaid×10, Videoteach×10,
  Testroom×10, vainteract, nflash, flash, neplayer, tshow, seehear,
  conversation, recorder, ebook, **photo**, dc, dv, engspirit. (case1
  has rmanager/no photo; case0 vice versa; orders differ.) Any hit ->
  return true.
- **Tails** (both cases): the usb-dialog gates — `*(qApp+0x68)`/
  `*(qApp+0x64)` = m_usbMsgBox/m_usbDlg1 (this==qApp), widget_state@
  0x38 & 4 = testWState(4) (the powerChange idiom) -> return true; then
  **np1000_dspBlocked()** = vendor FUN @0x46f26c: open("/dev/dsp",
  O_WRONLY) — on failure return !B_IS_SXC_DESKTOP_SOUND_OPENG, else
  close + false. case1: !blocked -> setBacklightInternal(-1) (normal —
  the tree impl maps -1 to sensor/normal) + **m_np1000ShutDown = new
  NMQShutDown(0,"auto-powerdown",0)** (operator_new 0xac=172) +
  showFullScreen. case0: !blocked -> setBacklightInternal(0). case1
  head deletes a previous m_np1000ShutDown. Both cases ALWAYS return
  true; case2 falls through to false.
- **restore()**: the vendor appends the teardown (@0x46f4a4): when the
  dialog shows (testWState(4)) -> **virtual hide()** (vtable[40]) ->
  delete -> clear. ctor: m_np1000ShutDown = 0 (sw zero,104 after the
  m_level store). The vendor dtor does NOT touch @0x68 (verified).
- **NMQShutDown — three fixes** (surfaced by the ctor finally being
  called): (1) **PUBLIC inheritance** — the tree had `: QWidget`
  (class-default PRIVATE) since 27y; never surfaced because nothing
  constructed it. showFullScreen/testWState are PUBLIC in the fork's
  qwidget.h (sections 279/357) — the "inaccessible" errors were the
  private base ("QWidget is not an accessible base of NMQShutDown" —
  minimal-repro diagnosed: `class Foo : QWidget` = private!). (2)
  **hide() VIRTUAL** — vendor vtable @0x4d1508 slot 40 =
  NMQShutDown::hide (0x474bb0) statically filled (no reloc = local =
  override; slot 39 = QWidget::show via reloc). Tree verified: vtable
  @0x4d16a0 slot 40 = hide static, slot 39 = R_MIPS_REL32 ->
  QWidget::show (zero-in-file + REL32 = normal). (3) **layout**:
  sizeof = 172 = QWidget(156) + m_timer@156 (the expiry "p[36]" test =
  QTimer::id@+36) + m_countdown@160 + m_done@164 + m_label@168 — NO
  pixmap member (ctor image = dead temporary; no setBackgroundPixmap
  in the vendor ctor — verified scan 0x475300-0x475d00).
- **serverapp.h**: friend class OpieScreenSaver (the gates read the
  protected members through qApp).
- **DEFERRED (found this round)**: the vendor's **setIntervals also
  differs** — flat writes to 0x2c-0x2f, NO AC-variant writes at all,
  defaults 600/150/0 (upstream: AC-dependent 60:30/120:20/0:60), and
  the setScreenSaverInterval(0) condition drops the suspend term
  (dim==0&&lightoff==0 only). Plus: the initApplication update/store
  block (lw v0,0(s5); call update; sw s0,228(v0) — member @0xE4) and
  the full initApplication comparison.
- **VERIFIED**: build GREEN (bin/qpe 742779 B), operator_new(172)
  exactly once in save, NMQShutDown ctor in dynsym (now called),
  vtable slots 39/40 as above, all app-name/auto-powerdown//dev/dsp
  strings in .rodata, tree-only UNDEFINED = 0, NEEDED identical,
  vendor-only defined 34 -> **33**.
- **REMAINING 33**: exappExecute/xxExecute (2 — the big AppLauncher
  pair), DirectMovie cluster (13 incl. vtable + killed B),
  SplashScreen cluster (9 incl. vtable + thunks + splash B),
  DocumentList DiffAppLnks + app2LnkSet B (2), LayoutManager×2 +
  flashCurrentIcon (export-only — defined in tree, never referenced),
  execAutoStart (mangled-key artifact), Server::tr, QLabel::metaObject
  thunk, operator+(QString,char*) (weak-inline artifact), + the
  deferred setIntervals/initApplication bodies (existing symbols).

### 27z-add59 setIntervals rewrite (increment P, opie-vendor 277c521e6)
- **OpieScreenSaver::setIntervals RECONSTRUCTED** (vendor @0x46ff14 —
  the delta deferred from add58): flat member writes (m_enable_dim/
  lightoff/suspend + m_onlylcdoff @0x2c-0x2f — sb stores verified; the
  upstream AC-branch is GONE, the _ac members stay false from the ctor);
  config defaults flat 600/150/0 (upstream AC-dependent 60:30/120:20/
  0:60); **the intervals array is {lightoff, dim} SWAPPED**, 0-
  terminated at v[2] — the suspend term is GONE — and the call is the
  **2-ARG** QWSServer::setScreenSaverIntervals(v, **0**) (upstream:
  1-arg overload = eventBlockLevel -1). The setScreenSaverInterval(0)
  condition drops the suspend term.
- **QWSServer::setScreenSaverIntervals impl** (qwindowsystem_qws.cpp:
  3283): scans the **0-terminated** list (`while (*t++) n++; n++` =
  the 0; memcpy n elements) + stores eventBlockLevel — so the vendor's
  {lightoff, dim, 0} always carries BOTH intervals (QMAX floor 100ms
  means 0 never appears mid-list) while upstream's {dim, lightoff,
  suspend, 0} truncates at the first zero.
- The fork's qwindowsystem_qws.h declares BOTH overloads unconditionally
  (2-arg + 1-arg "backwards compatibility") — the 2-arg call compiles
  as-is. After the change the tree imports BOTH overloads (the 1-arg
  survives from elsewhere) — vendor-identical U list.
- VERIFIED: build GREEN (bin/qpe 742838 B), vendor-only defined 33,
  tree-only UNDEFINED 0.
- **STILL DEFERRED**: the initApplication update/store block (lw
  v0,0(s5); call [0x4d25fc] update; sw s0,228(v0) — member @0xE4) +
  the full initApplication comparison (vendor @0x45632c, ~4.1KB).

### 27z-add60 DirectMovie + SplashScreen boot-movie cluster (increment Q, opie-vendor 0ad55f3cd)
- **add59's deferred block CORRECTED**: the `lw v0,0(s5); call; sw s0,228(v0)`
  sequence @0x45705c-0x45706c is NOT a "[0x4d25fc] update" call — raw
  disasm shows `lw t9,-30964(gp)` = **[0x4d263c] = Global::CloseLEDLight()**
  (no-arg), with the store `splash->0xE4 = s` in its DELAY SLOT. The
  earlier "update" label was a Ghidra misread of a zeroed GOT slot.
- **QWidget hierarchy** (qwidget.h:61): `class QWidget : public QObject,
  public QPaintDevice` — the QPaintDevice subobject vptr lives at +0x24
  (the SplashScreen ctor's second vptr store, vtable+0x1e8), and every
  `QPainter(this)`/`new QPainter(this)` converts to this+0x24 (raw
  paintEvent @0x457730: `addiu a1,s1,36` — NO null check; splash()
  @0x458114 HAS one (`beqz s0` → cold `move a1,zero`) — same conversion,
  different codegen context; behavior identical, this is never null).
- **crect @0x4C**: width()/height() are INLINE in qwidget.h (692/695:
  `return crect.width()`) — the child's `*(0x54)-*(0x4C)+1` reads are
  plain `int w = width(); int h = height();`. (qt_vendor_reserved@0x30
  from add58 anchors the layout.)
- **DirectMovie** (: QImageConsumer, sizeof 0x44): vptr@0, m_rect@4
  (union-accumulated via QRect::operator|= — changed() tail-calls it),
  decoder@0x14, pixmap@0x18, m_w@0x1C, m_h@0x20, m_dx@0x24, m_dy@0x28
  (=**214 constant**), m_looping@0x2C, m_framePeriod@0x30, pixmapFlag@
  0x34 (BYTE), scaleExitFlag@0x35 (BYTE), painter@0x38, deadline
  timeval@0x3C/0x40. **Ctor quirk: decoder/pixmap/flags/painter/
  deadline UNINITIALIZED** (vendor inlined ctor @0x4580dc-0x458104
  stores only vptr/m_rect/w/h/m_dx=0/m_dy=0/m_looping=0/m_framePeriod=
  0; splash() then assigns painter/pixmap/decoder and overrides
  m_dx=-1, m_looping=-1). **Dtor quirk: deletes painter+pixmap ONLY —
  decoder leaks on every path**. setSize (raw @0x457ca0): byte sb
  stores; pixmapFlag=(w!=m_w||h!=m_h), scaleExitFlag=(w>m_w||h>m_h),
  m_dx=(m_w-w)/2 sign-correcting div, m_dy=214. frameDone(): virtual
  setSize(decoder->image().width/height) when m_dx==-1; scaleExitFlag
  path = `painter->drawImage(0,0,decoder->image().smoothScale(m_w,m_h),
  0,0,-1,-1); exit(0)` (drawImage takes **const QImage&** → the
  smoothScale temporary binds directly; ~QImage before exit matches the
  temporary's lifetime); bounds gate = **!m_rect.isEmpty()** (isEmpty =
  x1>x2||y1>y2 — the raw slt(x2,x1)/slt(y2,y1) skip pair); drawImage at
  (m_dx+m_rect.left(), m_dy+m_rect.top()) with left()/top() inline
  member reads (QRect x1/y1 are PRIVATE in Qt2). Pacing (raw
  @0x457dc0-0x457e3c): remain = period*1000 - elapsed-vs-OLD-deadline,
  deadline fields stored BEFORE the blez branch + usleep(remain) —
  source order: compute remain, advance deadline, if(remain>0)
  usleep(remain). frameDone(pos,rect): same sizing, draws when
  !scaleExitFlag at (m_dx+pos.x(), m_dy+pos.y()), then tail-calls
  frameDone() via vtable[2]. Both frameDone variants call setSize via
  vtable[6] (plain member call on this — vendor gcc emits the virtual
  dispatch). splashsig(int): `killed=1` (static member; SIGTERM
  handler). static int killed — vendor B @0x4d38f4.
- **QImageDecoder** (qasyncimageio.h): {actual_decoder@0, consumer@4,
  img@8, d@0xC} = operator_new(16); public inline `const QImage&
  image()` — the vendor's `*(decoder+8)` reads ARE image()/img member
  accesses. QImageConsumer vtable (V @0x4cfa78) = 7 __cxa_pure_virtual
  slots (relocs; zeros in file) — emitted in qpe by the subclass
  machinery; the tree now grows it too.
- **SplashScreen** (: QLabel, NO Q_OBJECT, sizeof 240): QLabel base
  0xE4 + m_widget@0xE4 (the Server) + m_image@0xE8 (QImage — **never
  written; paintEvent always draws null** — vendor quirk) + m_pid@0xEC
  (**ctor does NOT initialize it**; dtor kills/waits regardless). Ctor
  = operator_new(240) + QLabel(0,0,0) + vptr stores + QImage ctor +
  m_widget=0 — QLabel(0) binds the **(QWidget\*, const char\*, WFlags)**
  overload (qlabel.h:61; the (QString&,...) overload would deref the
  null a1). Dtor (D1 @0x457ab8): kill(m_pid, **15**=SIGTERM), waitpid
  (m_pid,0,0), then ~m_image + ~QLabel; D0 @0x4579ec adds operator
  delete. vtable @0x4cf838 **identical slot-for-slot in the tree**:
  D1/D0@0/1, metaObject stub@4, timerEvent@10, setGeometry@50,
  paintEvent@73, setWState@93, setWFlags@94 (+ the neighboring data
  word@118 matches). paintEvent @0x457704: QPainter(this);
  drawImage(0,0,m_image) with default source rect. timerEvent @0x4578f0:
  killTimers(); if(!m_widget) startTimer(200); else m_widget->show()
  (vtable[39]), hide() (vtable[40]), m_widget->lower() (**NON-virtual**
  — qwidget.h:348, GOT call), delete this (vtable[1]=D0).
- **splash(const QString&)** @0x457fc4: **the argument is DEAD** (a1
  never read; Ghidra mis-typed the signature as QString* param). Parent
  side: setBackgroundMode(**NoBackground**=2) via vtable[19] (reloc
  _ZN7QWidget17setBackgroundModeENS_14BackgroundModeE @0x4cf88c),
  startTimer(3000), showFullScreen() (**non-virtual in 2.3** — qwidget
  .h:341 "// virtual 3.0"), qApp->processEvents(), m_pid=fork(). Child:
  w/h = width()/height(); stack DirectMovie(w,h); painter = new
  QPainter(this); pixmap = new QPixmap(qpeDir() +
  **"/pics/np1000/system/boot.png"**) — pure temporary (released right
  after the statement); **dir/gifPath are NAMED locals** (QString dir =
  qpeDir(); gifPath = dir + "/pics/np1000/system/progress.gif" — their
  releases happen at scope end AFTER ~QFile, proving the names: cleanup
  @0x4583ac order = ~QFile, ~gifPath, ~dir, inlined ~DirectMovie
  (painter/pixmap), exit(0)); signal(SIGTERM, splashsig) **BEFORE** the
  m_dx=-1/m_looping=-1 stores (raw @0x458354-0x45837c — stores sit
  below the call); QFile(gifPath); open(**IO_ReadOnly**=1, qiodevice.h
  macro; open(int) — QFile::open takes int in Qt2) fail → scope-exit
  cleanup + exit(0). decoder = new QImageDecoder(&dm); gettimeofday
  (&dm.deadline, 0) — **once only; restarts do NOT re-run it**. Loop
  @0x458518: n = readBlock(buf, **2048**); n>0 → inner drain @0x45853c
  (decode(p,n); used<=0 → next readBlock; n-=used; n<=0 → next
  readBlock; p+=used). n<=0 (EOF) @0x45856c: killed → cleanup; looping
  <0 → cleanup; **looping==0 → restart WITHOUT decrementing** (the
  beqz @0x45858c skips the decrement — GIF "loop forever" convention);
  else --looping (stored even on the cleanup path — delay slot), ==0 →
  cleanup; restart = signal(SIGTERM, **SIG_DFL**=0), **file.at(0) via
  vtable[7]** (QIODevice::at(int) IS virtual — qiodevice.h:121;
  readBlock devirtualized to a direct GOT call by the vendor's gcc),
  delete decoder (null-checked), decoder = new QImageDecoder(&dm).
  **decoder is never deleted on ANY exit path — leaked** (vendor
  quirk; the cleanup's inlined ~DirectMovie frees only painter+pixmap).
- **The QString path shape** (everywhere): `qpeDir() + "literal"` =
  the INLINE operator+(const QString&, const char*) body (qstring.h:
  774: copy-ctor tmp + `tmp += QString::fromLatin1(s2)` + return) —
  the vendor's copy-ctor [0x4d2df8] + fromLatin1 [0x4d2e18] +
  **2-arg** operator+= [0x4d35b0] triples are that body inlined (a
  3-arg operator+ is impossible — only two args are ever set up).
- **initApplication** (full comparison DONE): after the inlined
  firstUse() block — Global::**Np1000_restartScreenSaver()** (no-arg
  import @0x488c60, slot 0x4d2614; already declared in the tree's
  library/global.h:105), then `splash = new SplashScreen` (inlined
  ctor), then `splash->splash(qpeDir() + "/pics/np1000/system/boot.png")`
  (dead arg). Later: **the upstream `s->show()` is GONE** — replaced by
  `splash->m_widget = s` (delay-slot store @0x45706c) +
  Global.**CloseLEDLight()** (@0x457068) — the Server is shown later by
  the splash timerEvent (show+lower after the 3s timer / 200ms retries).
  The rest (QCopEnvelope setBacklight(-3), AlarmServer::initialize,
  new Server 0xd0, SysFileMonitor, Network::createServer, exec,
  remove_pidfile, delete s, ~ServerApplication) matches the tree as
  already reconstructed.
- **QLabel::metaObject stub mechanism SOLVED**: vendor `W
  _ZNK6QLabel10metaObjectEv` @0x4579ac is a 28-byte GOT trampoline
  (lui/addiu/addu gp; lw t9,slot(gp); jr t9) — old-ld emits such a
  local stub when an EXECUTABLE vtable references a WEAK symbol defined
  in a DSO (libqte's moc metaObject is weak); vtable slot 4 then holds
  a static fill (no reloc). The tree's SplashScreen vtable grows the
  identical stub @0x45ca20 — closing the 33rd vendor-only name and
  confirming the vendor's vtable slot 4 was never an import.
- **Header-only decision**: the vendor defines BOTH classes inline in
  a header (all methods W, vtables V, killed/splash COMMON-B adjacent
  @0x4d38f0/4, NO ctor symbols) — the tree reproduces this with
  directmovie.h + splashscreen.h (all inline; `int DirectMovie::killed;`
  + `SplashScreen* splash;` as header-scope COMMON definitions; single
  includer main.cpp). This matches the vendor's symbol TYPES one-for-
  one (W/V/B) — superseding add58-era's .cpp (T) plan for this cluster.
- **VERIFIED**: build GREEN (bin/qpe 751366 B); DT_NEEDED identical;
  tree-only UNDEFINED = 0; **vendor-only defined 33 → 10**; DM vtable
  slot order end/changed/frameDone()/frameDone(QPoint,QRect)/setLooping/
  setFramePeriod/setSize/D1/D0 + 4-byte pad before the QIC vtable —
  tree-identical; SS vtable slot-identical (above); strings
  /pics/np1000/system/boot.png + progress.gif byte-exact vs .rodata
  @0x48bdbc/0x48bddc; killed+splash adjacent in BSS.
- **REMAINING 10**: exappExecute + xxExecute (2 — the 7.5KB AppLauncher
  pair, biggest remaining), DocumentList DiffAppLnks + app2LnkSet (2),
  Server::tr (1) — the five real functions — plus the five documented
  export-only/artifact entries (LayoutManager×2, flashCurrentIcon,
  execAutoStart _GLOBAL__N key-mangling, operator+(QString,char*)
  weak-inline artifact).

### 27z-add61 Server::tr + the orphaned prepareDirectAccess (increment R, opie-vendor 2e117cdbe)
- **Server::tr SOLVED — it is MOC-GENERATED**: the noahmobile Qt's
  qobjectdefs.h:51 QT_TR_FUNCTION (`static QString tr(const char*); static
  QString tr(const char*, const char*);`) is injected by Q_OBJECT into every
  QObject class, and moc_server.cpp:54/59 defines them as
  `qApp->translate("Server", s[, c])` — byte-identical semantics to the
  vendor T @0x47f0a0 (sret buffer passed straight through: a0=sret returned
  verbatim, a1=qApp=translate's this, a2="Server" context, a3=source,
  stack=0 disambiguation). The tree ALREADY defined it via moc — the first
  attempt (hand-rolled tr in server.h/server.cpp) collided with
  QT_TR_FUNCTION at compile and would duplicate the moc definitions at
  link; removed, RE notes left behind.
- **dynsym export rule CONFIRMED (the mechanism behind every "export-only"
  vendor-only entry)**: old-ld exports only REFERENCED globals;
  defined-but-unreferenced ones stay symtab-only → invisible in the stripped
  vendor's dynsym. Evidence: SyncDialog::tr 1-arg exported (called at
  syncdialog.cpp:51/77) but its 2-arg twin NOT; IrServer::tr NOT (zero tr
  calls in irserver.cpp); QCopBridge C1/C2/D0/D1 NOT; Server::initMetaObject
  exported (called from moc_server.cpp:322); FlatButton::tr NOT. The
  vendor exports Server::tr ONLY because its orphaned caller references it.
- **The vendor's only Server::tr caller = ORPHANED prepareDirectAccess
  @0x41ad9c** — dead text: zero xrefs (full j/jal scan + GOT-slot scan +
  objdump grep). Decoded (Ghidra FUN_0041ad9c, 884B up to Server::activate
  @0x41b110) and matched LINE-FOR-LINE against the historical source
  (git 68066f0a6): qDebug("Server::prepareDirectAccess()"); tr("USB Lock")
  → new SyncDialog(this,title) (operator_new 196) → syncDialog@0xb0 →
  show() via vtable[39]; terminateServers(); EMPTY QCopEnvelope
  ("QPE/Stabmon","suspendMonitor()"); pendingFlushes@0xc0=1;
  directAccessRun@0xc4=FALSE; **QMap red-black-tree in-order iterator count
  over appLauncher@0xb4 → runningApplications() → runningApps@0x24** into
  pendingFlushes; EMPTY QCopEnvelope("QPE/System","flush()");
  QTimer::singleShot(10000, this, SLOT(runDirectAccess())) — the "1"
  prefix of "1runDirectAccess()" = SLOT_CODE (qobjectdefs.h: METHOD_CODE
  0/SLOT_CODE 1/SIGNAL_CODE 2); #warning TempScreenSaverMode + #if 0
  setTempScreenSaverMode tail.
- **QObject instance = 0x24 bytes of DIRECT members** (Qt 2.3 — no d-pointer:
  vptr@0, 7 bitfields@4, objname@8, parentObj@0xC, childObjects@0x10,
  connections@0x14, senderObjects@0x18, eventFilters@0x1C, sigSender@0x20).
  Explains (a) AppLauncher's runningApps@0x24 (first member) and (b) the
  add60 QWidget MI layout (QPaintDevice subobject vptr@0x24 = right after
  the 36-byte QObject subobject).
- **Restored**: server.h private decl at the historical slot (preloadApps /
  installLocationsString) + body between preloadApps and desktopMessage
  (historical order) — verbatim from history + RE comments. postDirectAccess
  / cardInfoString stay REMOVED (add45): the vendor compiled
  postDirectAccess EMPTY — 'Server::postDirectAccess()', 'restartMonitor()',
  'categoriesChanged()', 'cardInfoString', 'directAccessQueue' are ALL
  absent from vendor .rodata — and both are symbol-invisible dead members.
- **VERIFIED**: build GREEN (bin/qpe 752448 B); Server::tr now T @0x480c30
  in dynsym; prepareDirectAccess T @0x41d254 in SYMTAB ONLY (dynsym grep =
  0) — mirroring the vendor's invisible state; NEEDED identical; tree-only
  UNDEFINED 0; tree-only DEFINED unchanged (47); **vendor-only 10 → 9**.
- **REMAINING 9**: exappExecute @0x436ef0 + xxExecute @0x43a9dc (callers:
  AppLauncher::received @0x43c99c/0x43ca58 + Launcher::systemMessage
  @0x449328 via a second slot 0x4d37f0), DocumentList DiffAppLnks @0x429948
  (self-slot ref @0x42b300 — inside DiffAppLnks itself) + app2LnkSet B
  @0x4d3864 (referenced by ServerInterface::app2Lnks @0x4244ec,
  DocumentList::reloadAppLnks @0x42d540, AppLauncher::sigStopped @0x4353ec),
  + the five documented artifacts (LayoutManager×2, flashCurrentIcon,
  execAutoStart _GLOBAL__N key, operator+(QString,char*)).

### 27z-add62 DocumentList::app2LnkSet — the second app set (increment S, opie-vendor 66a75a2e9)
- **DocumentList::app2LnkSet** (vendor B @0x4d3864): the SECOND AppLnkSet,
  built from **MimeType::apps2FolderName()** (libqpe T @0x4c794 — the tree
  libqpe ALREADY implements it @0x4c8c4; mimetype.h:56 "apps2 suffix"
  comment from an earlier round). Tree: PUBLIC static member (3 TUs
  reference it), tentative definition (vendor B = zero .bss, NO initializer
  — unlike appLnkSet's tree-side `= 0`).
- **reloadAppLnks** (vendor @0x42ca68, 4840B vs tree 4572B — the gap is
  exactly the deltas): OPENING `qDebug("##%s#\n", __PRETTY_FUNCTION__)`
  — the odd DOUBLE-HASH marker (.rodata @0x48a3a8, adjacent to
  '#end#%s#\n' @0x8a3b0) — plus the closing `qDebug("#end#%s#\n", ...)` +
  `app2LnkSet = new AppLnkSet(MimeType::apps2FolderName())`. gcc 4.1.2
  __PRETTY_FUNCTION__ = "void Class::method()" (TESTED — __FUNCTION__ is
  just the bare name) → byte-exact vs the vendor's
  'void DocumentList::reloadAppLnks()'. **VENDOR QUIRK: the old
  app2LnkSet is never deleted — leaks per reload** (only appLnkSet gets
  delete+recreate). prevTypeList static: the vendor guard block builds an
  EMPTY list = the tree's `static QStringList prevTypeList;` ✓.
- **ServerInterface::app2Lnks** @0x4244e0 (32B: two loads — GOT slot
  0x4d1fe8 → &app2LnkSet → value): the placeholder
  (`return *DocumentList::appLnkSet`) replaced with
  `return *DocumentList::app2LnkSet`.
- **AppLauncher::sigStopped** fallback @0x4353ec: `findExec(appLnkSet)` →
  if null `findExec(app2LnkSet)` — **no null check on app2LnkSet itself**
  (vendor quirk). Both-fail skips the whole block to the plain return
  (= the tree's `if (!app) return;`). NOTE: the vendor sigStopped (6928B)
  has further body deltas vs the tree (the exitStatus==255 branch sends
  QCop "QPE/System"/"notApp(QString)" + app->exec() instead of the tree's
  QMessageBox "Application not found"; the qcop-msg QFileInfo branch +
  emit terminated + the QTOPIA_PROGRAM_MONITOR crash switch/jump table
  @0x435380 (16-way, local_38 < 0x10) otherwise match) — DEFERRED body
  delta, symbol matches either way.
- **DiffAppLnks = EXPORT-ONLY ARTIFACT** (stays vendor-only): the tree
  source is structurally IDENTICAL to the vendor (function-local statics
  appLnkSet2 @0x4D3884 + prevTypeList @0x4D3880 + guard @0x4D3878 with
  __cxa_guard/atexit, "UnknownDocument", trailing `delete appLnkSet;
  appLnkSet = appLnkSet2;`, odebug compiled to nothing both sides — the
  tree .rodata has none of the odebug strings either). Its vendor EXPORT
  traces to a **dead garbage function @0x42b2c0-0x42b36c** (zero runtime
  xrefs — full j/jal + GOT-slot + data scans; only .pdr debug records):
  it calls ~ServerApplication(sp+24 stack buffer!) → DiffAppLnks →
  Server::setKeyboardLayout → startsWith → setKeyboardLayout — an
  UNSOURCEABLE call sequence (destructor on uninitialized stack; the
  function would crash instantly if ever entered). The tree defines
  DiffAppLnks (T @0x42882c symtab) but cannot reproduce the garbage
  reference → unexported → documented artifact like flashCurrentIcon/
  LayoutManager×2.
- **.pdr section** = toolchain byproduct (tree has one too — section [30],
  non-alloc, function-address records) — not runtime data.
- **Intel for increment T**: vendor .rodata carries **'exappExecute:
  ##%s#\n' @0x8a7fa** and **'xxExecute: ##%s#\n' @0x8a89f** — the entry
  qDebug markers of the two big AppLauncher methods (callers:
  AppLauncher::received @0x43c99c/0x43ca58; xxExecute also
  Launcher::systemMessage @0x449328 via a second slot 0x4d37f0).
- **VERIFIED**: build GREEN (bin/qpe 753025 B); app2LnkSet B in dynsym;
  apps2FolderName U (vendor also U); marker strings byte-exact; NEEDED
  identical; tree-only UNDEFINED 0; tree-only DEFINED 47 (unchanged);
  **vendor-only 9 → 8** (exappExecute, xxExecute, DiffAppLnks,
  LayoutManager×2, execAutoStart key, flashCurrentIcon, operator+).

### 27z-add63 AppLauncher::xxExecute + exappExecute — the GBK exec variants (increment T, opie-vendor c02ddce7c)
- **The full flow decoded**: Launcher::systemMessage "nmExecuteAppByFileName"
  (tree launcher.cpp:715, earlier round) builds `tr("%1######%2").arg(val).arg(app)`,
  GBK-roundtrips it (`codecForName("gbk")->toUnicode(m.local8Bit())` — the
  local8Bit→toUnicode chain explains the vendor codegen) and fires
  **Global::xxExecute(ub, null)** (libqpe 2-arg QCop sender — already
  reconstructed; the "xxEexecute" typo lives in the TWO-ARG message only,
  the one-arg "xxExecute(QString)" is clean ✓ consistent with the
  receiver). Global::xxExecute QCops "QPE/System"/"xxExecute(QString)" →
  **AppLauncher::received** case → **AppLauncher::xxExecute** member.
  [The vendor's systemMessage call site: codecForName('gbk') → local8Bit
  → toUnicode → Global::xxExecute(y, QString::null) — the 2-arg GLOBAL
  static, NOT the AppLauncher member: slot [0x4d37f0] = 0x4873c0 = stub →
  import. My initial read (a1 = &NMQPowerOff::metaObj) was bad hex
  arithmetic: -31580 = -0x7B5C → slot 0x4d23d4 = PTR_null ✓.]
- **xxExecute** (vendor @0x43a9dc, 7360B; tree 7256B) = byte-copy of
  execute() with THREE deltas (call/string set-diffs): (1) entry marker
  `printf("xxExecute: ##%s#\n", codecForName("gbk")->fromUnicode(c).data())`
  (.rodata @0x8a89f; replaces the owarn line that compiles to nothing —
  debug off, so its presence in the vendor source is undeterminable; NO
  null check on the codec — quirk); (2) `QStringList::split(QRegExp("######"), c)`
  — the command splits on '######' not "  *" (docParam split unchanged);
  (3) argv conversion `slist.append(codecForName("gbk")->fromUnicode(list[j]))`
  INSTEAD OF `list[j].utf8()` — args reach execv as **GBK bytes, not
  UTF-8** (codecForName re-runs per iteration in the vendor loop).
  QStrList = QList<char> (qstrlist.h:53 typedef) → append(const char*)
  with QCString's `operator const char*()` (qcstring.h:250) — that's the
  `*(temp+4)` data-load shape in both execute and xxExecute.
- **exappExecute** (vendor @0x436ef0, 7592B; tree 7448B) = execute() with
  TWO deltas: (1) the same marker printf ("exappExecute: ##%s#\n" @0x8a7fa);
  (2) the child execv path uses **"extendapps/program/bin/" INSTEAD OF
  "bin/"** (exapp = extended-apps folder — the vendor's Chinese-market
  app dir). Everything else identical (utf8() argv kept, quicklaunch,
  vfork child).
- **received()**: the two cases sit immediately after "execute(QString)"
  (vendor strcmp chain: execute(QString) → xxExecute(QString) →
  exappExecute(QString) → execute(QString,QString) → processQCop(QString)
  → raise(QString)); each = executeBuiltin(t,null) || variant(t,null).
  The vendor TAIL-MERGED the three execute-family call sites into one
  (pcVar23 function-pointer tail @LAB_0043c9a0) — source = three separate
  calls.
- **BONUS: _ZplRK7QStringPKc CLOSED** — the vendor's W operator+ @0x43fad0
  exists because vendor gcc did NOT inline operator+(const QString&,
  const char*) on the huge functions' child execv paths (inline budget
  exhausted); the tree gcc shows the IDENTICAL behavior on the new
  call sites → W @0x4407c0. (Contrast: splash/initApplication's small
  functions inline it — the inlined copy-ctor+fromLatin1+operator+= body.)
- **tree-only +1**: QValueListPrivate<QString>::derefAndDelete W @0x44088c
  — fresh weak instantiation triggered by the new functions (absent from
  the pre-T applauncher.o — verified by recompiling HEAD's version); the
  vendor build never exported it. Codegen artifact, documented.
- **VERIFIED**: build GREEN (bin/qpe 771655 B); strings 'exappExecute:
  ##%s#', 'xxExecute: ##%s#', 'extendapps/program/bin/', '######' (count
  2 = vendor), case messages, 'gbk' all present; NEEDED identical;
  tree-only UNDEFINED 0; **vendor-only 8 → 5**; tree-only DEFINED 48.
- **REMAINING 5 = ALL DOCUMENTED ARTIFACTS** (no real functions left):
  DiffAppLnks (dead-garbage reference @0x42b2c0 — add62), LayoutManager
  ctor + addDocked, flashCurrentIcon, execAutoStart _GLOBAL__N key
  (NMQPowerOff vs QCopKeyRegister guard naming — the tree's mirror-image
  _GLOBAL__N__ZN15QCopKeyRegisterC2Ev variant is tree-only).
- **NEXT CANDIDATES (body-level, symbols already matched)**: the deferred
  sigStopped body deltas (vendor's exitStatus==255 branch sends
  "QPE/System"/"notApp(QString)" + app->exec() vs the tree's QMessageBox
  "Application not found"; the vendor's 16-way crash switch region) — see
  add62. Also candidate: any remaining deferred bodies from earlier rounds.

### 27z-add64 sigStopped body alignment (increment U, opie-vendor c59d2e5eb)
- **AppLauncher::sigStopped** (vendor @0x434294, 6928B; tree now 6404B —
  branch-layout codegen delta) — the add62-deferred body delta DECODED +
  APPLIED. Full mapping vs the tree source (everything else matched:
  WIFSIGNALED/WEXITSTATUS head, runningApps.find/remove inlined,
  qlPid@0x2c/qlReady@0x30 branch, waitingHeartbeat@0x28 remove+killTimer,
  appKillerName@0x38 operator== cleanup, findExec(appLnkSet)→
  app2LnkSet fallback (increment S), preload-disable block (Config
  Launcher/Preload/Apps, apps.remove via operator== scan, writeEntry with
  ','=0x2c, qWarning guard line 0xe2), qcop-msg branch, terminated):
  1. **notBusy cleanup REMOVED** — the vendor sigStopped has ZERO refs to
     "notBusy(QString)" (other qpe users intact: newQcopChannel
     @0x4332f4, executeBuiltin @0x433578 — both match the tree).
  2. **crashed branch: dead sig computation** — the vendor STILL builds
     sig (16-way jump table @0x435380: `sltiu v1,a1,16` + rodata table
     @-0x5680 — exitStatus<0x10 = the IRIX-numbered SIGxxx cases, all
     < 16; "Unkown %1".arg(exitStatus) default; preloadDisabled suffix
     tr @-0x58ac) then ~QString-discards it. The str-build +
     QMessageBox::information("Application terminated") lines are GONE
     ('Application terminated' + 'was terminated due to signal code %2'
     absent from vendor .rodata). Tree: commented out, dead computation
     kept (matches vendor codegen; SIGABRT/Unkown/Fast-loading strings
     remain in tree .rodata ✓).
  3. **255 branch: QMessageBox → notApp envelope** — vendor:
     QCopEnvelope("QPE/System","notApp(QString)") << app->exec()
     (AppLnk::exec() VIRTUAL vtable[2] — applnk.h:56 `virtual QString
     exec() const { return mExec; }`). Tree codegen now mirrors it
     @0x43a794 (QCString ctors for channel+member → envelope ctor →
     vtable[2] → operator<< → cleanups). The "Application not found"
     title string is GONE from the vendor; the "Could not locate..."
     message survives (see next).
- **'Could not locate' NOT orphaned** — my add62-era suspicion was bad
  hex: the string starts 4 bytes BEFORE the 'Could not locate' SUBSTRING
  (full string @vma 0x48B294 = -0x4d6c, immediate 0xB294 — I had scanned
  0xB298 = the substring position). The vendor's systemMessage
  **notApp(QString) case** references it: VERIFIED identical to the
  tree's (appLnks→app2Lnks findExec fallback, procTaskChanged(*a,4),
  NMMessageDialog::information(this, tr("Could not locate...").arg(app),
  gbkMessage('\xc8\xb7\xb6\xa8' = 确定), null, null)).
- **Structure note**: vendor = if(!crashed){255: notApp; else: qcop-msg
  → terminated+goto end} else {isPreloaded→preload-disable; dead sig};
  tree = preload block (crashed && isPreloaded) + if(crashed){dead sig}
  else{255: notApp; else: qcop-msg → terminated; return} — semantically
  identical, different branch layout. QTOPIA_PROGRAM_MONITOR defined in
  BOTH builds (tree .rodata has the SIGxxx strings ✓).
- **VERIFIED**: build GREEN (bin/qpe 769895 B); notApp immediate 0xEBc +
  vtable[2] exec call inside tree sigStopped; ZERO notBusy refs inside
  it; QMessageBox::information imports 1 = vendor 1; NEEDED identical;
  vendor-only DEFINED 5 / **UNDEFINED 0**; tree-only DEFINED 48 /
  UNDEFINED 0.
- **REMAINING**: the 5 export-only artifacts (DiffAppLnks dead-garbage
  ref, LayoutManager×2, flashCurrentIcon, execAutoStart key) — nothing
  real left. Body-level candidates for future rounds: compare the
  remaining large reconstructed bodies (systemMsg/received/desktopMessage
  chains) against vendor decomp where notes flag RE-FINE items; FirstUse
  internals (add53-era "deferred").

### 27z-add65 initEnvironment — zh_CN + QPELANG + DesktopTheme (increment V, opie-vendor bef52f8d2)
- **initEnvironment was NEVER decoded** — it sat in the add56-era main.o
  cluster listing (displayLogo/handle_sigterm/remove_pidfile/create_pidfile/
  initEnvironment/np1000_init_mount_usb_mmc/initApplication/main) with NO
  address/size — the tree kept the upstream body (2484B) while the vendor
  is 6088B (@0x454484). The size-sweep (nm -D -S on both, common-name
  size diffs) surfaced it as the largest undocumented delta. Full decode
  (526 decomp lines): three vendor deltas over the upstream body:
  1. **Language default "en_US" → "zh_CN"** — vendor .rodata: 0× 'en_US',
     1× 'zh_CN' (ONE string, shared by both defaults).
  2. **QPELanguage/QPELANG block** — same readEntry/stripWhiteSpace/
     isNull||isEmpty/default/setenv/writeEntry pattern, SAME "Language"
     group (no setGroup between), same zh_CN default.
  3. **Appearance/DesktopTheme block** (the /Settings/np1000 picture
     symlink chooser): Config("qpe") (Domain=User=1 — the vendor's
     Config(str,1) is the tree's 1-arg default materialized) +
     setGroup("Appearance") + readNumEntry("DesktopTheme", -100):
     - **1100**: writeEntry DesktopTheme=1100 (INT overload slot
       0x4d2868) + Theme="blackstorm" (const char* overload slot
       0x4d2054 — raw .rodata literal as a2) + write + system("sync") +
       **readNumEntry("DesktopSubTheme", 0) READ-AND-DISCARDED** (vendor
       quirk) + cmd = np1100.bak script.
     - **1200**: DesktopTheme=1200 + DesktopSubTheme=0 (int) +
       Theme="blackstorm" + write + sync + cmd = np1100.bak script.
     - **everything else** (the -100 default AND unexpected values — the
       vendor's `!= 1200` check jumps INTO this one block): DesktopTheme=
       1000 + Theme="bluestorm" + write + sync + cmd = np1000.bak script.
     - cmd = 'rm -f /Settings/np1000;ln -s %0/pics/npXXXX.bak
       /Settings/np1000;sync;'.arg(QPEApplication::qpeDir()); EVERY path
       ends system(cmd.ascii()) (QString::ascii() const — qstring.h:503).
     Strings: Theme/bluestorm(-0x4304)/blackstorm(-0x4368)/sync(-0x4bf0)/
     DesktopSubTheme(-0x435c)/Appearance(-0x4f78)/DesktopTheme(-0x4380).
  - Unchanged parts (tree == vendor): locale/Location/Timezone→TZ with
    America/New_York default, rotation() call discarded (odebug→nothing),
    QWS_DISPLAY empty→Transformed:Rot%1:0.arg(rotation*90)→setenv,
    defaultRotation() at the tail (before the two ~Configs — scope
    destruction order matches the vendor's release list).
- **VERIFIED**: build GREEN (bin/qpe 773463 B); initEnvironment 5824B vs
  vendor 6088B (within 4.3% — was 59% short); strings zh_CN/QPELanguage/
  QPELANG/Appearance/DesktopTheme/bluestorm/blackstorm/DesktopSubTheme
  all 1=1; en_US 0=0; both rm -f variants (2); NEEDED identical;
  vendor-only DEFINED 5 / UNDEFINED 0; tree-only 48 / 0.
- **SIZE-SWEEP REMAINDER (body-level candidates, largest first)**:
  FirstUse ctor (7972 vs 3680 — DEFERRED by decision, add47 data recorded);
  usbChange (tree 9508 vs vendor 5880 — tree FATTER: upstream remnants?);
  OpieScreenSaver::save (17120 vs 14104 — add58 partial); isRunning (2196
  vs 872); received (8956 vs 8000 — vendor decomp in hand from add63);
  cardMessage (2720 vs 1904); resetWifiStatus (1000 vs 220); Calibrate ctor
  (3032 vs 2260) + paintEvent (1384 vs 868); pidForName (1304 vs 1992 —
  tree fatter); NMQShutDown ctor (1276 vs 604); timerEvent/AppLauncher
  (2804 vs 3420 — tree fatter); LayoutManager::layout (172 vs 692 — TREE
  MUCH FATTER: vendor's layout is a stub?); BatteryMeter::updateBatteryIcon
  (428 vs 156); SysFileMonitor::timerEvent (1524 vs 1236); Server::
  desktopMessage (1820 vs 2092 — tree fatter). NOTE: size deltas are
  noisy (codegen/inlining variance) — the tree-fatter entries (usbChange,
  pidForName, timerEvent, LayoutManager::layout, desktopMessage) suggest
  upstream remnants; the vendor-fatter entries suggest vendor additions
  like initEnvironment's.

### 27z-add66 isRunning — live __getpgid + emit terminated (increment W, opie-vendor 32a8c58c0)
- **isRunning decoded** (vendor @0x43665c, 2196B; tree was 872B upstream).
  Three deltas over upstream:
  1. **`#ifdef Q_OS_UNIX` guard GONE**: Qt 2.3.10's qglobal.h defines NO
     Q_OS_UNIX anywhere (grep: 0 hits in include/) — upstream's guard
     compiled the whole pid-liveness check OUT on this platform. Proof:
     pre-add66 tree binary had ZERO __getpgid references; vendor imports
     __getpgid (U in dynsym). Tree's 872B body = [inlined begin-detach
     + 2 end() detach calls + operator== + return] — no getpgid, no
     remove, no odebug line. Vendor = full upstream body + additions.
  2. **odebug line uses app.latin1() not app.data()** — KEY MECHANISM:
     `odebug` = Opie::Core::odDebug() (odebug.h:66); with OPIE_NO_DEBUG
     (gen.pro:5; -DOPIE_NO_DEBUG in launcher CXXFLAGS) it #defines to
     ondDebug = INLINE no-op ondbgstream. So `odebug << "str" << X << oendl`
     compiles the stream machinery + string literals AWAY, but any argument
     that is an EXTERNAL call (app.latin1() — libqte) SURVIVES (gcc can't
     prove no side effects); inline args (app.data()) leave no trace.
     **General RE rule (revises the old "odebug compiles to nothing"
     note): a lone external call in an otherwise-dead region = an
     odebug/owarn line's argument evaluation; absence of the message
     string does NOT mean absence of the odebug line.**
  3. **emit terminated( it.key(), app ) added** after runningApps.remove
     in the dead-pid branch — notifies Server::applicationTerminated via
     the moc signal (cross-TU GOT call to AppLauncher::terminated
     @0x480cec, dynsym T — moc_applauncher.o defines it; the tree already
     emits it at :454/:464/:1051).
- **Qt2 QMap detach mechanics** (all confirmed in qmap.h): detach() guard
  is `sh->count > 1` (qmap.h:575 — the decompiled `1 < count` check;
  word0 of QMapPrivate = refcount, word4 = node_count, word8 = node...
  actually {ref@0, node_count@4, node@8} per the copy code). Non-const
  begin()/end() BOTH detach (:522-523) — even from a ConstIterator-typed
  loop var, because runningApps is non-const. remove(const Key&) (:552-557)
  detaches TWICE (own detach + the non-const end() in `it != end()`) —
  that's why the vendor body has THREE inlined detach-copy blocks
  (operator_new(0xc)+operator_new(0x18)+operator_new(0x18)+QString
  operator=+copy x2 each) and 33 total calls. Node = {left@0,parent@4,
  right@8,key@0xc,data@0x10} (0x18 bytes for <int,QString>); tree search
  compares node+0x14... (key at +0x14 per piVar8[5] — node header is
  0x14?? — actually {left@0,parent@4,right@8,?,key@0x14,data@0x18} with
  0xc-byte alloc = QMapPrivate{ref,node_count,node} and 0x18 = node.
  Don't re-derive; the copy code shows data-copy at node+0x10 and
  key at node+0x14 — node layout {left,parent,right,pad?,key,data}.)
- **Iterator vs ConstIterator**: tree loop switched to non-const Iterator
  (matches the vendor's other runningApps loop at :1041 style): 2184B vs
  vendor 2196B; ConstIterator variant = 2172B. Remaining 12B + call-order
  differences = gcc scheduling (tree rotates the loop: ONE inlined
  end()-detach site serves loop-entry + per-iteration; vendor kept two
  detach calls + inlined begin/remove-detaches).
- **TU CASCADE (gcc 4.1.2 whole-TU recompile of applauncher.o)**: the
  isRunning edit shifted 8 sibling functions' codegen — received
  8000->8344 (vendor 8956, |d| 956->612 CLOSER), exappExecute 7216->7440
  (|d| 376->152 CLOSER), timerEvent 3420->2748 (|d| 616->56 ~MATCH),
  **QMap<int,QString>::operator[] 3252->1924 = EXACT vendor match** (the
  size-sweep's "template noise" delta — RESOLVED), pidForName 1992->852
  (|d| 688->452 CLOSER); execute 7544->8724 (|d| 52->1232 FARTHER),
  sigStopped 6404->7560 (|d| 524->632 FARTHER), xxExecute 7400->7256
  (|d| 152->296 FARTHER). Net 9-function |delta| 6016->3444 (43% better).
  Lesson: size-match of one function does NOT survive unrelated edits in
  the same TU — re-sweep after every TU-touching increment.
- **derefAndDelete side effect**: weak COMDAT emissions
  QValueListPrivate<QString>::derefAndDelete + QValueList<QString>::detach
  vanished from applauncher.o (old TU odr-used them out-of-line; new TU
  inlines) — vendor exports NEITHER, so tree-only DEFINED 48->47 (a real
  parity gain, not a loss).
- **VERIFIED**: build GREEN (bin/qpe 774041 B); isRunning 2184 vs 2196;
  __getpgid U in both; NEEDED identical; vendor-only DEFINED 5, tree-only
  47; UNDEF see below.
- **!!! UNDEF CHECK RETRACTED !!!**: every prior "tree-only UNDEFINED 0 /
  vendor-only UNDEFINED 0" verification used a parser bug — `nm -D` UNDEF
  lines have TWO fields (`U name`, no address) but the script checked
  `len(split(None,2))==3`, so both UNDEF sets were silently EMPTY and the
  0/0 result was vacuous in every increment. Corrected parser (len==2 &&
  p[0]=='U'): **tree-only UNDEF = 71, vendor-only UNDEF = 16**.
  - Tree-only 71 = overwhelmingly the documented tree-only noise family
    (InputMethods + IMToolButton/QToolButton/QButton/QPopupMenu virtuals +
    vtables: ~60 of them), plus FontManager::unicodeFont,
    Global::languageList, Config::readEntryDirect (NON-const overload),
    __xstat, QString operator>/<=, QLibrary::unload, QObject::
    removeEventFilter/activate_signal_bool, QWSInputMethod... — mostly
    referenced BY the tree-only InputMethods code itself.
  - **Vendor-only 16 = REAL missing vendor calls** (vendor imports, tree
    never references): Global::setDefaultBlueStormStyle(),
    AppLnkSet::typeOriginalPixmap(QString const&),
    TimeConversion::toUTC(QDateTime const&), QDate::QDate(int,int,int),
    QDate::isValid() const, QTime::QTime(int,int,int,int),
    QTime::start(), QTime::elapsed(), QTime::isValid() const,
    QDateTime::QDateTime(QDate,QTime), QMessageBox::setText(QString),
    QCString::replace(QRegExp,char), QPixmap::load(QString,char*,
    ColorMode), settimeofday, strcpy, Config::readEntryDirect(QString,
    QString) const. NEXT TARGET: locate each vendor call site (dynsym
    sizes give the importers' addresses via xref scan of the GOT slot),
    determine which vendor functions house them, reconstruct.
    setDefaultBlueStormStyle is thematically tied to the add65
    DesktopTheme bluestorm work; the QDate/QTime/toUTC family smells like
    a vendor time-sync/NTP path (settimeofday supports that); strcpy +
    QCString::replace(QRegExp) + QMessageBox::setText + QPixmap::load
    3-arg + AppLnkSet::typeOriginalPixmap are scattered.

### 27z-add67 the UNDEF-xref channel + desktopMessage deviceButton rewrite (increment X, opie-vendor 46ef7af4a)
- **THE STUB SCHEME IS FULLY DECODED** (script: np1501/scripts/map-got-
  stubs.py — works on both binaries, no Ghidra): each .MIPS.stubs entry is
  16B = [lw t9,-32752(gp) (resolver, GOT[0]-filled at runtime)]
  [move t7,ra] [jalr t9] [**li t8,N — N = .dynsym index**]. Verified:
  vendor strcpy→idx18, operator new→522, setDefaultBlueStormStyle→905,
  settimeofday→1385. Map results: vendor 567/568 stubs, tree 589/590.
  GOT slot → stub VMA → dynsym[N]. This makes **vendor-only UNDEF a
  call-site xref channel**: find the symbol's slot, scan .text for
  `lw t9,off(gp)`+`jalr t9` → caller addresses → owning functions via
  symtab/dynsym. (Caveat: a few slots are .rel.dyn R_MIPS_REL32 direct
  fills — zero in file — not stub-scheme; and TWO hex-conversion bugs
  cost an hour: 27320=0x6AB8 not 0x6AAC, 32732=0x7FDC not 0x7FE4 —
  ALWAYS python.)
- **add66's 16 vendor-only UNDEFs → 3 resolved this round, 13 remain**:
  1. **Server::desktopMessage = the "deviceButton(int,int,int)" handler**
     (decompiled @0x41b2f4, 1820B) — the vendor REPLACED the whole
     upstream body (flushDone/install*/remove* qDebug chain + the
     qrr->desktopMessage delegation; np1000 has no PC sync). Rebuilt
     (server.cpp): gate1 = qApp's ServerApplication USB dialogs
     (m_usbMsgBox@0x68 / m_usbDlg1@0x64 — **qApp IS the ServerApplication
     stack instance `a` from initApplication**; QPEApplication itself ends
     @0x54 — libqpe C2 ctor stores @0x44/0x48/0x4C = sysChannel/pidChannel/
     d — so +0x64/+0x68 are ServerApplication's first members; needed
     `friend class Server;` in serverapp.h, access-spec choice invisible
     in codegen) visible? → return. gate2 = "calibrate" builtin scan
     (Command.file **pointer-compared** `==` "calibrate" — vendor quirk;
     12B stride; found-index → builtinRunning()[i] → QGuardedPtr
     conversion → visibility) visible? → return. Then stream >> keycode
     >> press >> autoRepeat (names from serverapp.cpp:1331 launcherMessage
     + sender qpeapplication.cpp:1187 streams is_press/is_auto_repeat):
     * keycode==0x1037 && press: QCopEnvelope("QPE/System",
       "showSubWindow(QString)") << "acsync/"; system("np1kill keep
       /opt/QtPalmtop/bin/.np1kill.conf");
     * else: button = ODevice::inst()->buttonForKeycode(keycode) (lhu —
       ushort param); the 8 codes {0x1039-0x103b,0x1044-0x1048} SKIP the
       watchdog block; else if button: OQCopMessage msg = button->
       pressedAction(); QCString ch = msg.channel(); ch.replace(QRegExp
       (".*/"), ""); QString app(ch); if (!appLauncher->isRunning(app))
       { system(np1kill keep); usleep(200000); } — the np1KILL WATCHDOG:
       channel is "QPE/Application/<app>", regex strips through the last
       '/', dead app → resurrect. (Ties into add66's isRunning!)
     * if button && autoRepeat==0 && press: QCopEnvelope("QPE/TaskBar",
       "showTaskBar()") **constructed+destructed with NO payload — sends
       nothing, vendor dead-statement quirk**; QCopEnvelope("QPE/System",
       "allNotBusy()"); activate(button, false) — Server::activate = its
       OWN slot (server.h:83, connected to qApp's activate(ODeviceButton*,
       bool) signal at server.cpp:178; the vendor call target 0x41b110 =
       Server::activate T-exported).
     VERIFIED: 1812B vs 1820B; **48/48 call multiset IDENTICAL** (2 of
     them direct-.text: isRunning + activate — slot-scan alone undercounts
     by 2!); QCString::replace import now shared. Side effect:
     QueuedRequestRunner::desktopMessage (NOT a qrr slot — plain method)
     unreferenced → unexported → tree-only DEFINED 47→46 ✓ vendor parity.
  2. **Launcher::systemMessage nmExecuteAppByFileName**: Config(cfgFile,
     **Config::File**) — vendor passes Domain File (a2=0; the tree had
     default User) — and **readEntryDirect(s.lower()) ONE-ARG**: only the
     CONST overload has the deflt default (config.h:71 vs :80) so the
     vendor binds _ZNK6Config15readEntryDirect; the tree's two-arg call
     bound the non-const "for compatibility" wrapper (config.cpp:597).
     Both fixed; systemMessage 3848B vs vendor 3864B.
  3. **reloadAppLnks + DiffAppLnks**: vendor also calls
     appLnkSet[2]->**typeOriginalPixmap**(*ittypes) (the vendor-added
     cached-unscaled-icon method, library/applnk.cpp:1304, caches into
     AppLnkImagePrivate::Original with the double-load null quirk) right
     after typeBigPixmap, and passes ITS RESULT as typeAdded's 5th arg
     (upstream passed pm). VERIFIED: reloadAppLnks 4840B = **EXACT vendor
     size**; both call sites at byte-exact vendor-relative offsets
     (+0xBEC reloadAppLnks / +0x12DC DiffAppLnks — map-got-stubs.py
     --xref confirmed attribution).
- **Layout facts nailed this round**: QShared is NON-polymorphic ({uint
  count}) → QGuardedPtrPrivate = {QObject@0x00-0x23, count@0x24,
  obj@0x28} — QGuardedPtr<T>::operator T* = *(priv+0x28). QWidget:
  qt_vendor_reserved@0x30, winid@0x34, **widget_state@0x38**; isVisible()
  = inline testWState(WState_Visible=**0x4**) (qwidget.h:774,
  qnamespace.h:116). OGlobal::Command = {const char* file@0; QWidget*
  (*func)(bool)@4; bool maximized@8; bool documentary@9} = 12B stride
  (qpe/global.h:52; OGlobal : public Global, oglobal.h:72). QByteArray =
  **typedef QArray<char>** (qcstring.h:156) — hence QString(QArray<char>
  const&) mangles as the "QString(QCString)" ctor (qstring.h:361).
  QDataStream(QByteArray, int) takes QByteArray **BY VALUE** (qdatastream.
  h:52) → the QGArray copy-ctor + ~QGArray prologue pair in every
  desktopMessage-style function. QCString : public QByteArray
  (qcstring.h:175).
- **Remaining 13 vendor-only UNDEFs (next targets, all xref-located)**:
  * FirstUse ctor @0x45dbc0 INTERNALS (deferred add47 — cluster CONFIRMED
    inside: setDefaultBlueStormStyle @0x45dcc4, QDate::QDate @0x45e2ac,
    QDateTime ctor @0x45e2ec, QTime ctor @0x45e2d0, QDate::isValid
    @0x45e304, QTime::isValid @0x45f380, toUTC @0x45f3d0, settimeofday
    @0x45f3f4) — a date/time+timezone-sync+bluestorm block;
  * static helpers @0x458f1c-0x45ae40 (firstuse.cpp statics between
    loadPixmaps and newQcopChannel in source order): SAME cluster at
    0x459020 (bluestorm) / 0x459608-60 (date/time ctors+isValid) /
    0x45a6dc-750 (isValid/toUTC/settimeofday) — ~7.7KB of unexported
    firstuse.cpp code the tree lacks;
  * Calibrate ctor @0x44b7e8: QPixmap::load(QString,char*,ColorMode)
    @0x44ba70 (3-arg overload — sweep delta 3032 vs 2260) + static
    helper @0x44c648 (calibrate.cpp statics, gap 0x44c3c0-0x44cfc0);
  * static helper @0x46292c-0x4629ac (serverapp region, between
    KeyFilter::timerEvent and NMQPowerOff dtors): QMessageBox::setText
    @0x462984;
  * serverapp statics @0x466f28-0x467d20 (between NMQPowerOff ctor and
    reloadNp1000_light): **strcpy ×9** @0x467348+ — string-munging
    helpers the tree lacks;
  * dead-garbage @0x42b2c0 (the DiffAppLnks export artifact, add6x):
    QTime::start @0x42b2f0 + elapsed ×2 @0x42b320/50 — the "unsourceable"
    function TIMES something (QTime wall-clock measurement).
- **VERIFIED (increment X)**: build GREEN (bin/qpe 773650 B); NEEDED
  identical; vendor-only DEFINED 5 / tree-only 46; tree-only UNDEF 70 /
  vendor-only UNDEF 13.

### 27z-add68 dead-code via UNDEF imports: DesktopPowerAlerter::alert + np1300_mount_check vendor shape (increments Y+Z, opie-vendor 273a06bf9 + bf8625dbd)
- **THE DEAD-STRONG-DEF RULE** (increment Y, 273a06bf9): a defined-but-
  UNREFERENCED strong global is kept in .text by old-ld (no --gc-sections)
  but NOT exported to dynsym (the add-R-era export rule) — in the stripped
  vendor it is invisible EXCEPT through its imports. add50 removed
  DesktopPowerAlerter::alert() from the tree because "the vendor has no
  alert symbol" — WRONG. The UNDEF-xref channel found the vendor-only
  QMessageBox::setText import at dead function @0x46292c = alert()'s
  machine code VERBATIM: alertCount@0xBC / currentPriority@0xB8 members
  (guard shape + offsets match the class), alertCount++ via the bnez
  delay slot, both priority guards, setText, tail call vtable slot 39 =
  the VIRTUAL show() (qwidget.h:332 — show/hide ARE virtual in Qt 2.3.10;
  add55's Calibrate slots 39/40 = same mechanism). Restored verbatim from
  the Qtopia 1.7 import (c2a5fee94). VERIFIED: tree alert() @0x46aba8 =
  **0x80 = EXACT vendor dead-static size**; codegen instruction-identical
  (only gp constants differ); NOT exported by the tree either (dynsym
  absent) — counts unchanged (5/46), vendor-only UNDEF 13→12.
- **np1300_mount_check vendor shape** (increment Z, bf8625dbd): the 9
  vendor-only strcpy calls = the add53-reconstructed /proc/mounts loop
  cleanup (inlined into initApplication @0x45632c; NOT @0x4671D8 — that address is np1300_mount_check; the caller note below is unverified; called from usbChange @0x46bab0 — the ONLY caller,
  confirmed by the generalized scan). The add53 normalization had:
  * dropped the per-branch `char mp[30]; strcpy(mp, mnt);` (9 distinct
    buffers at 0x1E stride: auStack_130/112/f4/d6/b8/9a/7c/5e/40) in
    favor of implicit arg(mnt,0) — RESTORED;
  * used latin1() where the vendor uses **QString::ascii()** (slot
    0x4d35c4; ascii() = raw data pointer, latin1() = conversion) —
    RESTORED;
  * no-match path re-verified: the final strcmp's bnez targets the fgets
    loop head directly (no ascii/sysScript) — `else continue` correct.
  sysScript @0x46253C identity confirmed (printf("#%s#\n",cmd)+system).
- **THE PIC STATIC-CALL IDIOM** (scan-technique win): vendor static calls
  use `lw t9,[0x4d1f64](=0x460000 base); addiu t9,t9,K; jalr t9` — NOT
  jal, NOT a GOT slot. Slot/jal-only caller scans MISS them (that's why
  np1300_mount_check and the 0x46253c helper first looked dead). Base
  slots: 0x4d1f48=0x420000, 0x4d1f50=0x480000, 0x4d1f64=0x460000,
  0x4d1f4c=0x4d0000(data), 0x4d1f54=0x490000(strings).
- **FUN_00466f28 = NMQPowerOff::NMQPowerOff C2** (base-object ctor):
  Ghidra leaves it unnamed (regex-decomp finds nothing; it's merged
  with the ctor blob). Body: QDialog 4-arg ctor, vptrs (this[0]=vt+8,
  this[0x24]=vt+0x1B0), installEventFilter(this) SELF-filter,
  setBackgroundPixmap(QPixmap(qpeDir()+"pics/np1000/system/poweroff.png",
  0,0) — 3-ARG QPixmap ctor!), showFullScreen, m_timer@0xA8 = new QTimer
  (44B), start(3000,false), connect(timer,"2timeout()",this,"1timeout()").
  The tree ALREADY emits both C1+C2 (0x480894/0x480ad0) — no action.
- **CODEGEN VARIANCE accepted (Z)**: the tree's gcc still INLINES
  np1300_mount_check into usbChange (no standalone symbol; usbChange
  9692B vs vendor 5880B + separate 2888B). The inlined copy verified
  semantically complete (9×strcpy + 9×strcmp + 9×arg(QString,int) +
  fgets/sscanf + both printf markers inside tree usbChange). Both
  binaries .comment = GCC 4.1.2 → the inline-decision delta traces to a
  residual invisible source-shape difference; not chaseable.
- **VERIFIED (Y+Z)**: builds GREEN (bin/qpe 774267 B); NEEDED identical;
  strcpy + QString::ascii now imported by both; vendor-only DEFINED 5 /
  tree-only 46; tree-only UNDEF 70; **vendor-only UNDEF 16→11**.
- **Remaining 11 vendor-only UNDEF = two clusters**:
  * FirstUse date/time+bluestorm (10): toUTC, QDate::QDate(iii),
    QTime::QTime(iiii), QTime::start/elapsed/isValid, QDate::isValid,
    QDateTime::QDateTime(QDate,QTime), settimeofday,
    Global::setDefaultBlueStormStyle — FirstUse ctor internals
    (@0x45dcc4-0x45f3f4) + the 7.7KB firstuse.cpp statics
    (@0x458f1c-0x45ae40, same cluster at 0x459020/0x459608-60/
    0x45a6dc-750) — DEFERRED internals per add47 decision.
  * QPixmap::load(QString,char*,ColorMode) (1): Calibrate ctor
    @0x44ba70 (+ static helper @0x44c648) — NEXT TARGET (sweep delta
    3032 vs 2260; the vendor ctor also replaces the tree's
    crosshair/splash Resource::loadImage path with
    load(qpeDir()+"/pics/np1000/system/target.png",0,0) member@0xb8 +
    QPixmap-ctor calibrate.png temp → setBackgroundPixmap, and adds an
    FP block: 0x20c=(int)(W*71.4/61.2), 0x210=(int)(H*53.9/46.0),
    dVar14=(0x20c*5.2)/61.2 → 0x1cc-ish; vendor member layout:
    splash@0xA8, crosshair@0xB8, goodcd@0xC8, cd@0x120 (screenPoints
    @0x148 — SAME offsets as tree), location@0x178, TWO vendor 5-QPoint
    arrays @0x17C/@0x1A4 + 6 ints @0x1CC (scaled calibration sets?),
    saveUnder@0x1E4, timer@0x1F4, dx@0x1F8, dy@0x1FC, showCross@0x200,
    then VENDOR-ADDED ints 0x204/0x208/0x20C/0x210 — the vendor's
    calibrate.h grew members the tree's header lacks; the full np1000
    Calibrate rework needs paintEvent/reset/timeout too).

### 27z-add69 wifi-status cluster — getWifiStatus + resetWifiStatus vendor shape (increment AA, opie-vendor 550076ba9)
- **Sweep's biggest small-function delta RESOLVED**: resetWifiStatus
  vendor 1000B vs tree 220B. Root cause: the add5x-era tree had
  normalized the vendor's code into a GENERIC looping runWifiCmd(cmd)
  helper — **the vendor has no generic helper**. Pieces:
  1. **Specialized popen helper @0x44433C** (788B; name unrecoverable,
     tree: getWifiStatus): FIXED "/sbin/noah_net_power_manager.sh
     get_status" script; **ONE fgets (first line only — no loop)**;
     gbk toUnicode → stripWhiteSpace → **toInt on the STRIPPED copy**
     (the tree's runWifiCmd discarded the strip result — semantic bug
     vs vendor: unstripped "5\r\n" toInt → 0); **UNCONDITIONAL pclose**
     — popen-failure path calls **pclose(NULL)** (latent vendor bug —
     reproduced with comment). Two function-scope null QStrings (s,t)
     = the entry shared-null refcount pairs + exit cleanup (makeSharedNull
     dance) in the vendor codegen — the tell for function-scope
     `QString s, t;` + in-loop ASSIGNMENTS (not block-scoped ctors).
  2. **resetWifiStatus @0x444650 rewritten**: INLINED noah_net_valid
     popen loop (EVERY line read, "#result:%s#\n" printf per line, last
     stripped toInt wins); failure path qDebug("Could not execute :%s\n")
     + pclose(NULL) then STILL falls through to icon(6,0); result!=0 →
     getWifiStatus()==0 ? setStatusIcon(6,1) : (6,2); else icon(6,0);
     **NO m_desktop guard** (tree's `if (!m_desktop) return;` was a
     normalization — vendor derefs m_desktop@0xa4 unconditionally;
     setStatusIcon = virtual slot 98/0x198).
  3. **procTaskChanged**: runWifiCmd(get_status) → getWifiStatus() —
     the rest was already the faithful add45 reconstruction (verified
     vs decomp: QPE/IME imeEnableShow() on state==1 via QCopChannel::
     send; AppLnk::property("WifiCheck").toInt()==1 gate; printf
     "##wifi:%s,%d###\n" (app.exec() = vtable[2]); m_wifiTimer stop
     gate ([0xd0] QTimer, id@+0x24 > -1 → isActive()); m_wifiFlag@0xc4
     gate; start_service %1 script + printf/system; singleShot(1000,
     resetWifiStatus()); QGDict::look_string(m_taskDict@0xb4, exec,
     new QString(exec), 2) / remove_string; tail m_desktop vtable[103]
     = setTask). runWifiCmd DELETED (no callers left).
- **Helper callers via the PIC static idiom**: scan found EXACTLY
  resetWifiStatus + procTaskChanged call 0x44433C (base slot
  [0x4d1f5c]=0x440000, addiu 0x433c) — no other users.
- **VERIFIED**: build GREEN (bin/qpe 775452 B); resetWifiStatus 1080B
  vs 1000 (was 220); getWifiStatus 860B vs 788; procTaskChanged 1668B
  vs 1648; NEEDED identical; counts unchanged (5/46/70/11).
- **NEXT TARGETS (sweep, vendor-bigger = missing logic)**: cardMessage
  2720 vs 1904 (816 — decomp in hand, /tmp/opencode/cardmsg.txt, NO
  wifi refs); NMQShutDown ctor 1276 vs 604 (672); checkSdStatus 1244
  vs 820 (424); Calibrate ctor 3032 vs 2260 (772 — the QPixmap::load
  UNDEF cluster: target.png member load + calibrate.png temp bg + the
  FP scaling block (0x20c=(int)(W*71.4/61.2), 0x210=(int)(H*53.9/46.0))
  + vendor member additions (two 5-QPoint arrays @0x17C/0x1A4, 6 ints
  @0x1CC, 4 ints @0x204-0x210 after showCross@0x200) — needs the whole
  Calibrate class rework incl. paintEvent 1384 vs 868); OpieScreenSaver::
  save 17120 vs 14104 (3016 — add58 partial).

### 27z-add70 cardMessage structure + checkSdStatus dead-QString pair (increments BB+CC, opie-vendor 21b72d6ca + 3db30912d)
- **Launcher::cardMessage** (BB, vendor 2720B vs tree 1904B): content
  already matched (4 message types, GBK strings byte-exact,
  information(0,text,3000,220,124)) — STRUCTURE differed:
  1. Vendor comparisons: `s.lower().compare("on") == 0` — lower() is an
     EXTERNAL call made SEPARATELY per comparison (2 per branch; the
     tree lowered once into a var) + QString::compare(QString const&)
     (slot 0x4d2a24) with implicit char*→QString literal — not
     operator== on a pre-lowered string.
  2. LED call SHARED after the chain (vendor joined block: conditional
     gbkMessage-temp cleanup → OpenLEDLight_One(-1) → s cleanup →
     ~stream), not per-branch.
  3. **QUIRK**: the setMouseMount branch has NO `else return` — a mouse
     message that is neither on nor off FALLS THROUGH to the LED, while
     setKeyboardMount/setNetMount mismatches return (LAB_00447080 skips
     the LED). sd_device_changed returns right after checkSdStatus(0)
     (LAB_00446e64); unknown msgs never reach the LED.
  Message names: sd_device_changed() / setMouseMount(QString) /
  setKeyboardMount(QString) / setNetMount(QString,QString) (the last
  compares "add"/"remove"). Result: 2832B vs 2720 (was 45% under).
- **Launcher::checkSdStatus** (CC, vendor 1244B vs tree 820B) — three
  deltas, result **1244B = EXACT vendor size**:
  1. NO m_desktop guard (vendor derefs m_desktop@0xa4 unconditionally;
     setStatusIcon = virtual slot 98) — tree's guard was a
     normalization, removed.
  2. **Dead QString pair**: the state-changed block builds
     `statusText = QString::null; statusText += tr("Ejected: SD/MMC" /
     "New card: SD/MMC");` + `buttonText = QString::null; buttonText =
     "off"/"on";` (QString::operator=(const char*) slot 0x4d2244) and
     NEVER reads either — vestigial (likely an older NMMessageDialog
     overload with title/button args). Reproduced verbatim.
  3. **The gFileStorageLoaded() gate is INSIDE each branch and skips
     the LED too** (vendor goto LAB_00446a40 = QString cleanups +
     return): g_file_storage loaded → NO popup AND NO LED (tree had
     LED outside the gate). Plus the removed branch's DEAD
     `if (inserted) skip` check (inserted ⇒ g_sdPresent — unreachable;
     vendor quirk, reproduced as goto).
  Strings: /proc/jz/mmc, "%s", INSERT, mmc_test.sh remove/add,
  "TF卡拔出!"/"TF卡插入!" gbk; g_sdPresent static bool @bss+0x38d4.
- **VERIFIED (BB+CC)**: builds GREEN (bin/qpe 777124 B); NEEDED
  identical; counts unchanged (5/46/70/11).
- **NEXT TARGETS**: NMQShutDown ctor 1276 vs 604 (672); Calibrate ctor
  3032 vs 2260 + paintEvent 1384 vs 868 (the QPixmap::load UNDEF
  cluster + vendor member additions — two 5-QPoint arrays @0x17C/0x1A4,
  6 ints @0x1CC, 4 ints @0x204-0x210; FP block 0x20c=(int)(W*71.4/61.2),
  0x210=(int)(H*53.9/46.0)); OpieScreenSaver::save 17120 vs 14104.

### 27z-add71 NMQShutDown ctor fully decoded (increment DD, opie-vendor ce92adfc0)
- **Ctor @0x475300 (1276B vs tree 604B)** — every add5x RE-FINE item
  resolved; result **1284B vs 1276B**:
  * image NOT discarded — setBackgroundPixmap(pixmap) follows
    convertFromImage (the old "verified scan 0x475300-0x475d00" MISSED
    the call — lesson: scan claims need decomp verification);
  * `m_label->setBackgroundColor( m_label->colorGroup().background() )`
    (vtable[20] @0x475478+): arg chain *(br+0x28)+8 decoded via the
    REAL QColorGroup layout (qpalette.h:52 — **defined in the tree's
    include/qpalette.h after all**; {QBrush* br@0, QColorGroupPrivate*
    d@4}, non-polymorphic) → br[Background=10] @+0x28 → QBrushData
    {count@0 (QShared non-poly), style@4, **color@8**} via inline
    QBrush::color() — a self-referential background set (vendor quirk);
  * setGeometry(20, 180, 280, 20) — vtable[49]; the add5x "li 20/180/280"
    note missed the STACK 4th arg (sw v0,16(sp) with v0=20 = h);
  * setAlignment(36) — vtable[110] = QLabel::setAlignment (virtual,
    qlabel.h:78); 36 = 0x24 = Qt::AlignTop|Qt::AlignHCenter;
  * initial countdown HTML = "<qt><table ><tr>" + 9×
    "<td align=center>&nbsp;%1</td>".arg(i,0,10) + "</tr></table></qt>",
    setText via vtable[113];
  * **m_countdown = 9** (NOT 10 — add5x "li s0,10" misread the loop
    counter; cells are 1..9);
  * m_timer->start(1000, 0) — the unknown interval = 1000ms;
  * no member zero-init list (vendor stores members directly);
  * installEventFilter(this) self-filter first ✓ (already had).
- **VTABLE-SLOT RESOLUTION TECHNIQUE** (reusable): libqte .rel.dyn
  fills the vtables at load — read `readelf -r -W libqte.so` for
  _ZTV6QLabel @0x52bc40; slot i = entry at +8+4i. Tree AND vendor
  libqte have identical vtable layouts. GOTCHAS: slot math — 0x1b8/4 =
  110 (not 70!), 0x1c4/4 = 113; the decompiled `+0x1b8` offsets are
  BYTE offsets. Resolved: 20=QWidget::setBackgroundColor(QColor const&),
  49=QWidget::setGeometry(iiii), 110=QLabel::setAlignment(i),
  113=QLabel::setText(QString const&). Also: QWidget MI — vptr@0 +
  QPaintDevice vptr@0x24 (ctor stores vtable+8 / vtable+0x1a0).
- QColorGroup ColorRole enum (qpalette.h:70): Foreground=0, Button=1,
  Light=2, Midlight=3, Dark=4, Mid=5, Text=6, BrightText=7,
  ButtonText=8, Base=9, **Background=10**, Shadow=11, Highlight=12,
  HighlightedText=13. QBrushData = {QShared count@0, style@4,
  QColor color@8, QPixmap* pixmap@12}; sizeof(QBrush)=4 (data ptr).
- **VERIFIED**: build GREEN; ctor 1284B vs 1276B; counts unchanged
  (5/46/70/11); NEEDED identical.
- **NEXT: Calibrate ctor** (3032 vs 2260 — the last non-FirstUse UNDEF
  cluster): vendor member additions mapped (two 5-QPoint arrays
  @0x17C/0x1A4 — the 0x1A4 one = SCALED screenPoints built from the FP
  block; 6 ints @0x1CC; 4 ints @0x204-0x210 after showCross@0x200);
  FP block: 0x20C=(int)(W*71.4/61.2)=W*7/6, 0x210=(int)(H*53.9/46.0),
  0x204=(int)(0x20C*5.2/61.2), 0x1CC=0x204, 0x1D0=0x208; the 0x1A4
  array = (0x204+30,30),(0x204+30,H+0x208-30),(W+0x204-30,H+0x208-30),
  (W+0x204-30,30),(0x20C/2,0x210/2-0x208). Needs calibrate.h member
  rework + paintEvent (1384 vs 868) too.

### 27z-add72 Calibrate np1000 rework — the last non-FirstUse UNDEF cluster (increment EE, opie-vendor 0229cb347)
- **Method**: decompiled ALL Calibrate methods at once (`decomp
  'Calibrate::'` — 21 functions, call.txt) + member-offset derivation
  from the vendor ctor's zero-init loops and every method's access
  patterns. Result: **6 methods EXACT vendor size** (sanityCheck 0x46c,
  store 0x7c, mouseReleaseEvent 0x1e0, mousePressEvent 0xd4, show 0x174,
  hide 0x1e8), paintEvent -4B (0x564/0x568), ctor -48B (0xba8/0xbd8).
- **Member layout decoded**: the vendor inserts a THIRD
  QWSPointerCalibrationData **np1000cd @0x17C** between location@0x178
  and crossPos@0x1D4 (penPos@0x1DC, saveUnder@0x1E4, timer@0x1F4, dx@
  0x1F8, dy@0x1FC, showCross@0x200) + **4 ints @0x204-0x210** (np1000X/
  Y/W/H). np1000cd = THE stored calibration: goodcd = np1000cd (ctor +
  mouseRelease completion), devPoints receive penPos, screenPoints are
  FP-scaled, xoff/yoff = corrections. cd keeps only RAW screenPoints
  (fromDevice targets); cd.devPoints NEVER used by the vendor.
- **THE ZERO-INIT MYSTERY SOLVED**: both ctors' zero loops = the **inline
  QPoint() default ctor** (qpoint.h:108 `{xp=0;yp=0;}`) on the member
  arrays — C++ default-initializes member arrays element-wise; int/enum
  members (location, xoff/yoff pre-source-writes) NOT zeroed ✓ observed.
  np1000cd zero-inits automatically once declared.
- **CTOR**: upstream crosshair/splash Resource::loadImage pair REPLACED —
  crosshair.load(qpeDir()+"/pics/np1000/system/**target.png**) (3-arg
  QPixmap::load = the UNDEF import) + background = **temp QPixmap**(…
  /calibrate.png) 3-arg ctor → setBackgroundPixmap; splash member stays
  null. **FP block**: np1000W=(int)(W*71.4/61.2), np1000H=(int)(H*
  53.9/46.0), np1000X=(int)(np1000W*5.2/61.2), np1000Y=0 — .rodata
  doubles 71.4/61.2/53.9/46.0/5.2; np1000cd.screenPoints mirror cd's
  pattern with np1000X/Y offsets — **BottomRight/TopRight use the RAW
  width** (vendor quirk). Good old FPCR ROUND/FLOOR dance on the casts.
- **paintEvent**: QFont block (16pt/italic=0/weight=50/setFont) — vendor
  codegen copies an **UNINITIALIZED stack QFont** (QFont::QFont(QFont
  const&) from a never-written 236B buffer — their patched Qt must have
  an inline font() accessor; vendor libqte DIFFERS from tree's (cmp);
  tree uses default QFont() — same call shape, safe d; NOTE
  setPointSize has NO null-d check in libqte → vendor's copy is UB that
  happens to work). drawText **y gets +30** (both branches; raw-verified
  `addiu v0,s4,30`). **HID-uncalibrated branch**: s_np1000HidUncalibrated
  (add55's "write-only" flag) is READ — "You are using USB Mouse\ntouch
  any postion to exit." (vendor typo "postion") + NO crosshair; normal
  path ENABLES the upstream #if 0'd crosshair block (isNull check +
  drawPixmap(x-12,y-12) else-branch — target.png replaces the vector
  crosshair).
- **show()**: creates **s_qcopChannel = new QCopChannel("QPE/System",
  this)** (bss @0x4d38e4, right after the flag) + connect(SIGNAL
  received(const QCString&,const QByteArray&) → SLOT qcopReceive) —
  **RETRACTS add55's "nothing connects qcopReceive"**. hide(): delete +
  null the channel. store(): + releaseMouse() + **system("sync")**.
- **mouseRelease**: HID gate first (tap → hide() via vtable[40] + return);
  np1000cd.devPoints[location] = penPos; goodcd = np1000cd; accept() =
  vtable[101] = QDialog::accept — **virtual in Qt 2.3** (qdialog.h:91)
  so emit accept() codegens identically ✓. **sanityCheck**: np1000cd.
  base (same 0x46c size, different offsets). **mousePress**: mapToDevice
  QSize(np1000W, np1000H).
- **VTABLE SLOT technique** (reused from add71): libqte .rel.dyn vtable
  fills — QDialog vtable @0x52d750: slot 101 = accept, 100 = done,
  102 = reject; slot math = (off - vtable - 8)/4.
- **VERIFIED**: build GREEN (bin/qpe 781231 B); NEEDED identical;
  counts 5/46; tree-only UNDEF 70 UNCHANGED (zero new tree-only imports
  — everything the new code imports the vendor already imports);
  **vendor-only UNDEF 11→10** = purely the FirstUse date/time+bluestorm
  cluster (deferred per add47).
- **UNDEF status**: 16 (add67) → 13 (X: replace+readEntryDirect) → 12
  (Y: alert/setText) → 11 (Z: strcpy) → 10 (EE: QPixmap::load). The
  remaining 10 all live in FirstUse ctor @0x45dbc0 + the firstuse.cpp
  statics @0x458f1c-0x45ae40.

### 27z-add73 LayoutManager docking removal + the .got PREFILL discovery (increment FF, opie-vendor 3c3e1fdaa)
- **Method**: decompiled LayoutManager::layout (@0x424908) + swept the
  whole class's symbol sizes; the two deltas (layout 692/172, addDocked
  160/28) both resolved to ONE vendor patch: **docking removed**. The
  class is now **19/19 symbols EXACT vendor size**.
- **layout()**: the docked-item loop is GONE from source — only the
  desktop-rect copy + mapToDevice + setMaxWindowRect tail (the tree's
  existing QT_VERSION<0x030000 branch) remains. After the removal the
  codegen is **instruction-identical** to the vendor modulo per-function
  gp constants + .got slot offsets. Key inline facts: `qApp->desktop()`
  is **STATIC** (qapplication.h:122 — no a0 load, explains the bare
  `jalr t9`), `QWidget::geometry()` is **INLINE** (qwidget.h:676,
  `const QRect&`) returning the **cached QRect member @QWidget+0x4C** —
  hence the four raw field reads (+0x4C/+0x50/+0x54/+0x58) with NO
  vtable call. `qt_screen->width()/height()` = inline **w@0x41C/
  h@0x424** members (QScreen layout: screenclut[256]@4..0x404,
  screencols@0x404, initted@0x408, data@0x40c, entries@0x410, entryp@
  0x414, lowest@0x418, w@0x41c, lstep@0x420, h@0x424 — matches
  piVar2[0x107]/[0x109]). mapToDevice = **QScreen vtable slot 27**
  (0x6c/4 vptr-relative = the `QRect(const QRect&, const QSize&)`
  overload per qgfx_qws.h; slot math per add71: D1=slot0, user virtuals
  from slot2 — pixmapDepth=20, cache=21, uncache=22, the 8
  mapTo/FromDevice overloads = 23-30). QRect = plain 16B struct
  {x1,y1,x2,y2} (qrect.h:53) → returned via sret, passed straight to
  QWSServer::setMaxWindowRect (buffer reuse).
- **addDocked()**: 28B = gp setup + `[lw t9,[0x4d3700]; nop; jr t9;
  nop]` — a pure **tail call with (this, w, placement) unchanged** →
  source = `{ layout(); }`. The Item alloc + installEventFilter +
  docked.append are gone. Tree-verified: the tree's addDocked ALREADY
  ended in the same tail (the source's final `layout();`) — same
  mechanism, now the only statement.
- **THE .got PREFILL DISCOVERY** (resolves the "how do GOT slots fill"
  question for good): the vendor `.got` is **PROGBITS, prefilled at
  link time** — external-function slots hold **.MIPS.stubs addresses**
  (desktop slot @0x4d24c8 → 0x488e30 stub; setMaxWindowRect @0x4d3198
  → 0x487c00 stub), internal-function slots hold **direct addresses**
  (0x4d3700 → 0x424908 = layout itself). **No JUMP_SLOT relocations
  exist at all**; all 2106 R_MIPS_REL32 are in .data.rel.ro (vtable/
  typeinfo fills); **zero relocations in the .got range** (0x4d2000-
  0x4d4000). The stubs themselves resolve externals at load time (the
  li t8,N dynsym-index scheme, add66). gp is **uniform per binary**
  (vendor 0x4D9F30, tree 0x4E27E0): every prologue computes
  gp = C_func + own-address (C_func chosen by the linker so the sum is
  the constant _gp) — so ALL gp-relative slots in the binary share one
  base, and a slot's gp-offset is a stable fingerprint (e.g. vendor
  layout-slot = -26672, tree = -26276).
- **Same-TU calls go through .got too**: the tree's eventFilter/addDocked
  call layout() (same TU!) via `lw t9,[slot]; jalr/jr t9` with the slot
  prefilled with layout's DIRECT address (tree slot 0x4dc13c =
  0x425638 ✓) — the toolchain routes calls to globally-visible
  functions through .got regardless of TU. Verified against the vendor:
  eventFilter's two layout() call sites (0x424b0c/0x424b5c) + the tree's
  two (-29628 slot = findWidget @2 sites, matching source's Destroy +
  Hide/Show paths) — structurally identical, 0x134 = 0x134.
- **Behavioral consequence** (reproduced, RE-commented): docked stays
  empty forever → findWidget → 0 → eventFilter's Destroy/Hide/Show
  paths inert; layout() no longer arranges docked panels (none exist on
  np1000). The `Item` struct + `docked` member + removeRef path all
  remain in codegen (sizes match).
- **VERIFIED**: build GREEN (bin/qpe 780575 B); ALL 19
  LayoutManager/QList<LayoutManager::Item>/vtable symbols EXACT vendor
  size (layout 0xac, addDocked 0x1c new; eventFilter 0x134, findWidget
  0xec, initMetaObject/staticMetaObject 0xb0, ctor 0x8c, dtors
  0x84/0x9c, metaObject/className 0x1c/0x18, metaObj 4, QList methods,
  both vtables 0x44/0x2c); counts UNCHANGED (vendor-only DEFINED 5 /
  tree-only 46 / tree-only UNDEF 70 / vendor-only UNDEF 10 —
  installEventFilter still imported by other callers, so no UNDEF
  delta); NEEDED identical. Warnings: unused parameters w/placement in
  addDocked (expected — vendor source shape).

### 27z-add74 ServerApplication::eventFilter — F-key deviceButton broadcast (increment GG, opie-vendor 4d53210df)
- **Method**: size-sweep delta (tree 216B vs vendor 504B) → decompile
  @0x464708 + raw disasm + GOT-slot identity resolution via the
  add73 prefill map. Result: **504B EXACT, instruction-multiset
  identical** (only block order/polarity + link constants differ).
- **THE VENDOR FEATURE**: the upstream `kf->checkButtonAction()` direct
  call is REPLACED by function-key routing through the deviceButton
  QCop pipeline. Logic: KeyPress/KeyRelease only (else
  QPEApplication::eventFilter — slot 0x4d270c); keys **Key_F1..Key_F20
  (0x1030-0x1043) + Key_F32 (0x104f)** are SWALLOWED (return true for
  BOTH press and release — **no release broadcast**; the (1, 0) =
  is_press/is_auto_repeat pair is hardcoded for presses); on KeyPress
  the vendor re-broadcasts `QCopEnvelope("QPE/Desktop",
  "deviceButton(int,int,int)") << ke->key() << 1 << 0` — the same
  message the libqpe QWS key path sends (qpeapplication.cpp:1187/1219,
  the increment-X RE comments already identified the sender + the
  launcherMessage receiver that feeds checkButtonAction via the QCop
  loopback). So the button-action machinery still sees F-keys — just
  round-tripped through QCop (and other QPE/Desktop watchers see them
  too).
- **Qt::Key SPACE decoded**: Qt 2.3 keys start at **0x1000**
  (qnamespace.h:242 — Key_Escape=0x1000, NOT 0x01000000 as in Qt4/5!):
  F1=0x1030 … F20=0x1043, F21=0x1044, F32=0x104f. Cross-confirmed:
  the deviceButton handler's own Key_F21 check (li v0,4164
  @0x41b5a8 — inside the 0x41b2f4 handler, increment X's 1820B
  function). The branch structure (beq 0x104f → slti 0x1030 → slti
  0x1044) reads as `k != F32 && (k < F1 || k > F20)` → base.
- **CODEGEN FINDING 1 — the << argument reload**: the vendor RE-READS
  [e+0x10] (`lhu a1,16(s4)`) right before the first operator<< — the
  source re-evaluates **ke->key() at the call** (the upstream
  `QKeyEvent *ke` line kept), NOT a local int k. First attempt with
  `int k = ke->key()` gave **496B (-8B)**: gcc 4.1.2 (a) kept k live in
  s4 across the QCString/QCopEnvelope ctor calls (no reload) and
  (b) **folded `k<F1 || k>F20` into the sub+sliu range-test idiom**
  (`addiu v0,s4,-4144; sltiu v0,v0,20` — the unsigned-subtraction
  range trick). The repeated ke->key() calls defeat BOTH optimizations:
  two separate slti comparisons (the vendor's idiom) + the argument
  reload → 504B EXACT. LESSON: repeated inline-accessor calls in the
  source are load-bearing for codegen when the vendor's gcc didn't CSE
  them into a range pattern.
- **CODEGEN FINDING 2 — slot identities** (add73 prefill map):
  0x4d270c=QPEApplication::eventFilter, 0x4d24e8=QCString(char
  const*), 0x4d2cac=QCopEnvelope(QCString const&,QCString const&),
  0x4d2c30=**QDataStream::operator<<(int)** (the int overload — matches
  the receiver's `stream >> int` triples; a ushort write would desync
  the stream), 0x4d2090=~QCopEnvelope (the SENDING dtor),
  0x4d24a0=~QGArray (QCString temporary cleanup — the
  `local[0]=vtable+8; call ~QGArray` pattern = inline dtor prologue).
  Strings: "QPE/Desktop"@0x489814, "deviceButton(int,int,int)"@0x4898B0
  (the va=0x490000-off scheme; tree refs use +offset — link-level, not
  source).
- **QEvent/QKeyEvent layout re-confirmed**: QEvent type @+4 (something
  @+0 — QEvent : public Qt); QKeyEvent{txt@+0xC, **k@+0x10 (ushort)**,
  s@+0x12}; key() inline `return k` → lhu @+0x10 ✓.
- **VERIFIED**: build GREEN (bin/qpe 780831 B); eventFilter 0x1f8
  EXACT; counts UNCHANGED (5/46/70/10 — checkButtonAction still
  imported via launcherMessage:1380; QCopEnvelope/operator<<
  /~QGArray already used at serverapp.cpp:124/307/576/1079); NEEDED
  identical.
- **SIBLING SWEEP (45 ServerApplication text symbols)**: 39 EXACT;
  6 pre-existing deltas triaged — apmTimeout 0x5e8/0x5cc (add10:
  "vendor much larger than the tree's ~40-line" — known gap), usbChange
  0x16f8/0x25dc (documented inlining artifact), systemMessage
  0x1760/0x173c (ServerApplication-scoped — DISTINCT from the
  26w-converged QPEApplication::systemMessage @0x142c), powerChange
  0xfd0/0xf8c, staticMetaObject 0x73c/0x78c (+80B tree-fatter,
  moc-generated), C1 0x518/0x514 (-4B). None caused by this edit
  (single-function source change; sibling sizes don't shift from
  neighbors' codegen). Triage pending for the next round.

### 27z-add75 powerStatusChanged emptied + the field-split struct ABI (increment HH, opie-vendor 3e5816460)
- **Method**: fresh full-binary sweep (new tool: **scripts/size-sweep.py**
  — vendor dynsym vs tree symtab, |delta|-sorted, --min/--class filters;
  committed with this note). Top tractable deltas picked off the list;
  OpieScreenSaver::powerStatusChanged (vendor 0x10=16B vs tree 0x94)
  looked like an addDocked-style stub → decompiled.
- **THE 16B IS NOT AN EMPTY-FUNCTION ARTIFACT — IT'S THE BY-VALUE
  STRUCT ABI RESIDUE.** Vendor @0x46f100: `[sw a1,4(sp); sw a2,8(sp);
  jr ra; sw a3,12(sp)]`. PowerStatus (qtopia/power.h:26 — 24B, 6 int
  fields: ac/bs/bbs/percentRemain/secsRemain/percentAccurate) is
  passed BY VALUE, and **this toolchain's O32 splits integer structs
  across the argument registers + stack**: fields 0-2 → a1/a2/a3,
  fields 3-5 → 16/20/24(sp) at the call site. The callee REASSEMBLES
  the register-passed fields into the contiguous struct area at
  4(sp)..28(sp) (fields 3-5 already in place as the incoming stack
  args — area starts at 4(sp) = 16(sp) - 3 register words). The
  stores alias the CALLER's frame → gcc keeps them even though the
  emptied body never reads ps. Tree now **instruction-for-instruction
  EXACT** (identical encodings afa50004/afa60008/03e00008/afa7000c).
- **CALLER VERIFIED**: apmTimeout's `m_screensaver->powerStatusChanged
  (*m_ps)` call site is codegen-identical tree-vs-vendor
  (tree 0x46ec90-0x46ecbc ≡ vendor 0x466758-0x466780 — same field
  loads, same stack writes, same slot-call idiom). The call routes
  through .got slot 0x4d3114 (vendor) / 0x4dbb54 (tree), both prefilled
  with the function's direct address (add73: internal → direct prefill).
- **CORROBORATION from the old tree prologue**: the 148B version's
  prologue carried the SAME three reassembly stores at entry-sp+4/8/12
  (`sw a1,36(sp)` etc. with sp=entry-32) — gcc emits them whenever the
  by-value struct param exists; the old body's acStatus() read used a1
  directly (`xori v0,a1,0x1; sltiu` = the ==Online test — field0 is in
  a register, no struct copy needed for that read).
- **THE VENDOR CHANGE**: the upstream body (ps.acStatus()==Online
  compare + m_on_ac latch + setInterval(-1)/setBacklight(-1)/restore())
  is GONE — np1000 handles power-state changes in apmTimeout's own
  flows (add10: NMMessageDialog GBK warnings + np1100_Shutdown +
  charge-complete). Method + call site remain (vtable-less direct call;
  the ABI prologue is the only residue).
- **VERIFIED**: build GREEN; powerStatusChanged 0x10 EXACT; counts
  UNCHANGED (5/46/70/10; setInterval/setBacklight/restore still used
  elsewhere; zero new tree-only imports). Remaining OpieScreenSaver
  deltas (pre-existing — no codegen dependency on this edit): save
  -3016 (add58 partial), setBacklight +40, setBacklightInternal +28.
- **SWEEP STATE (fresh, --min 32)**: top deltas — FirstUse ctor -4292
  (deferred cluster), usbChange +3812 (documented inlining artifact),
  OpieScreenSaver::save -3016, AppLauncher cluster (execute +1232,
  sigStopped +632, received -612, pidForName -452, xxExecute -296,
  exappExecute -152, executeBuiltin -80, timerEvent -56), KeyFilter
  (registerKey -596, keyRegistered +560, checkButtonAction +224),
  SysFileMonitor::timerEvent -288, DocumentListPrivate::nextFile +280,
  BatteryMeter::updateBatteryIcon -272, initEnvironment -264 (V-era
  function now showing a delta — check for cascade), reloadLanguages
  +236, staticMetaObject deltas (NMQUSBMsgBox -212, ChargeWidget
  -204, RunningAppBar -148, Launcher -128, ServerApplication +80 —
  moc-metadata structure differences = vendor class-shape clues),
  NMQShutDown ~/~eventFilter/timeout (-124/-100/-124), Calibrate::
  qcopReceive -72 (add72: codegen-only).

### 27z-add76 BatteryMeter charge-animation + the unsigned-char lbu rule (increment II af42d74a4 + fixup 4256d1642)
- **Method**: fresh sweep (add75) → BatteryMeter::updateBatteryIcon
  (-272) picked as the next tractable vendor-fatter delta. The full
  class reworked: updateBatteryIcon 0x1ac EXACT, onlineTimeout 0x138
  EXACT, timerEvent 0x90 EXACT, ctor 0x134×2 EXACT — the first three
  + ctor now **instruction-for-instruction identical** modulo gp
  constants/slot offsets/string bases.
- **THE CHARGE ANIMATION** (updateBatteryIcon @0x476530, 428B): a gate
  branch on member @60 (==1, set by onlineTimeout on USB INSERT):
  Np1000Ac→icon 5 (call site @0x476668 SHARED with the bs-map case);
  else **fflush(stdout)** (@0x4765e0 — the vendor flushes every
  animation step!) + the counter chain on ++@56: 1→icon1, 2→icon2,
  3→icon3, 4→icon4 + reset @56=0 (NOT a tail call — the reset store
  follows; the counter store sits in the FIRST beq's delay slot —
  always taken). The 1-2-3-4 cycle = one icon step per 1 s poll while
  USB-inserted. 11 separate setBatteryIcon call sites — each case
  emits its own `lw t9,[slot]` + `li a1,N`; several converge on the
  shared tail-jr @0x47663c, which is why **Ghidra's decompile shows a
  phi'd "uVar2"** (4 call expressions) while the raw code has 11 slot
  loads — trust the raw, not the decompile's call-count.
- **SOURCE SHAPE — if-else chain vs switch**: the counter is an
  IF-ELSE CHAIN in the vendor (linear `li v0,N; beq` sequence, 1
  checked first against the entry-setup s1=1 register). A C++ switch
  makes gcc 4.1.2 build a BINARY tree (case 2 first + `slti <3` split)
  = +12B. The bs-map below IS a switch — its comparison tree matches
  the vendor's exactly (bs==4 first, slti bs<5 band with 1→4/2→3/
  else→0, then 0x20/0x40/8/default) — so the two constructs coexist
  in one function with different shapes. LESSON: for small dense
  case sets, match the vendor's chain-vs-tree by trying both.
- **USB REMOVAL** (onlineTimeout @0x4766dc, 312B): the tree's
  strstr-gated updateBatteryIcon call was WRONG — the vendor calls it
  **unconditionally** (whenever fopen succeeded). fscanf's return NOT
  checked (the tree's `==1` gate was a RE-FINE artifact); fclose
  precedes the strstr. INSERT → s_np1000UsbInserted (BSS byte
  @0x4d3970) = 1 + gate = 1. Removal → if the flag was set: the
  **25× timerEvent(0)** loop (rotated for-loop: body-first, increment
  in the jalr delay slot, bottom `bne s0,s1` test; the calls are the
  VIRTUAL slot-10 dispatch — `lw t9,40(vptr)` = timerEvent, and
  timerEvent IGNORES its arg so NULL is safe — the 25 synchronous
  readStatus() re-reads look like a settle-delay hack after disconnect)
  then flag clear. Gate=0 runs on BOTH removal paths — it sits in the
  merge jump's delay slot @0x476810.
- **CTOR**: the vendor calls **timerEvent(0) right after the connect**
  — the INITIAL battery refresh (the UI gets a status without waiting
  for the first 10 s poll). GOT slot @0x4d2c84 prefills timerEvent's
  direct address 0x476814 (add73: internal → direct prefill); C2 clone
  carries the same call (@0x476bf0). Init-list analysis: [48]=0b/
  [60]=0 sit right after the base init = init-list residue; an
  m_status(0)/m_timer(0) pair leaves dead zero stores at [36]/[40]
  that **gcc 4.1.2 KEEPS across the operator new** (+8B — measured,
  hence removed from the tree's init list). Tail body stores [56]=0
  then [52]=0 (order reproduced).
- **MEMBERS @44-@60 decoded**: @44 int m_percent — timerEvent caches
  percentRemain ([m_status+0xC]→[this+44], 0x47688c) — **WRITE-ONLY**
  (no reader in qpe) and **never ctor-initialized** (the vendor's
  uninitialized-read quirk — reproduced); @48 char dead (ctor-zeroed
  byte); @52 int dead (ctor-zeroed at body tail); @56 int m_iconCycle
  (counter); @60 int m_cycleGate (gate). Layout: char@48 + int@52
  needs no padding (49→52 aligns naturally).
- **THE UNSIGNED-CHAR LBU RULE** (generalizes add55/add72): the
  vendor's bss-byte flag reads are **lbu** (zero-extend) — onlineTimeout's
  flag @0x4d3970 (`lbu v0,14704(s3)` 0x4767d0) AND calibrate's
  s_np1000HidUncalibrated @0x4d38e0 (`lbu v1,14560(v0)` 0x44a928/
  0x44b19c). A signed `char` static emits **lb** — same size (EE's
  sizes matched anyway) but wrong encoding. Fixup commit 4256d1642:
  calibrate flag → unsigned char (tree now lbu ✓); the BatteryMeter
  flag declared unsigned char from the start. RULE: vendor bss byte
  flags tested by branches → declare unsigned char.
- **ONE ACCEPTED ALLOCATION DIFF**: onlineTimeout's INSERT branch —
  the tree's gcc materializes 1 twice (`li v0,1; li a0,1` — sb v0 +
  sw a0) where the vendor reuses v1 (`li v1,1; sb v1; sw v1`);
  +1 instruction absorbed by nop padding (78=78 total, size EXACT).
  Pure allocator choice — documented, not chased.
- **VERIFIED**: build GREEN (bin/qpe 781203 B); counts UNCHANGED
  (5/46/70/10 — fflush already imported by both binaries; the
  timerEvent virtual call + member stores add no imports); NEEDED
  identical; BatteryMeter class sweep: only staticMetaObject -4
  remains (pre-existing moc sliver).

### 27z-add77 SysFileMonitor udc-detect — the stab loop replaced + dead-data export parity (increment JJ, opie-vendor f1c087300)
- **Method**: sweep delta (timerEvent 1524/1236, vendor fatter) →
  decompile @0x4412e0 → full rewrite. Result: **0x5f4 EXACT,
  instruction-for-instruction identical** modulo gp constants + 14
  string-base immediates. **TWO PARITY GAINS**: tree-only DEFINED
  46→43, tree-only UNDEF 70→69. Counts now **5/43/69/10**.
- **THE VENDOR REPLACEMENT**: the upstream stab[] stat loop (the three
  /var/.../stab paths + "stabChanged()" envelope) is REPLACED by
  /proc/jz/mmc USB-disk detection: fopen("/proc/jz/mmc","r") —
  **NOT /proc/jz/udc** (that is BatteryMeter's node — increment II —
  different file, same INSERT/strstr idiom); char buf[30] zero-init'd
  (7 sw + 1 sh — the sh sits in the **fscanf delay slot**); fscanf
  ("%s") return UNCHECKED; fclose; strstr "INSERT". INSERT →
  remove-counter=0, then if insert-counter<2 { insert-counter++; if
  (system("/sbin/detect_udisk.sh")==0) insert-counter++;
  QCopEnvelope("QPE/Card","sd_device_changed()") — **EMPTY payload**,
  the dtor sends }, state=1. Removal mirrors it (counters swapped,
  state=0). The /proc/mounts part = the tree's upstream #else branch
  **verbatim** (mtabSize static = vendor BSS @0x4d38c0; "mtabChanged()"
  @0x48aa30 on "QPE/Card").
- **RATE-LIMITER COUNTERS** (BSS @0x4d38c8 removal / @0x4d38cc
  insertion): each branch resets the OPPOSITE counter; a branch fires
  only while its own < 2; **system() success DOUBLE-increments** — so
  at most ~2 broadcasts per state, re-armed by the next transition.
  The state byte @0x4d38c4 is **WRITE-ONLY** (two sb stores @0x4413d0/
  0x4417b8, no reader anywhere in qpe — quirk reproduced; sb = byte →
  unsigned char in source).
- **DEAD-DATA EXPORT PARITY (the add68 rule extends to .data)**: the
  vendor keeps stab0/stab1/stab2 in .data @0x4d1f10-0x4d1f18
  (direct string pointers, **NO relocs** — verified via readelf -r)
  but the tab[] local static is GONE and NOTHING references the three
  globals — dead data the linker kept (old-ld has no gc-sections). The
  strings survive (/var/run/stab @0x48aa40, /var/state/pcmcia/stab
  @0x48aa50, /var/lib/pcmcia/stab @0x48aa68); **"stabChanged" does NOT
  exist in the vendor**. Tree now matches: globals kept, tab[]+loop
  removed — and the now-UNREFERENCED stab0/1/2 are no longer EXPORTED
  by old-ld (drop out of the tree dynsym = tree-only DEFINED -3),
  exactly as the vendor's local symbols are invisible. The stat()
  import died with the loop → tree-only UNDEF -1 (stat was never a
  vendor import).
- **SOURCE NOTES**: the tree's QFile renamed f2 (the udc block took
  `f`); the new envelopes wrapped in #ifndef QT_NO_COP (tree
  convention — only the envelope, NOT the counter/system code);
  stdio.h/string.h added; sys/stat.h kept (harmless, zero codegen).
- **VERIFIED**: build GREEN (bin/qpe 781217 B); timerEvent 0x5f4 EXACT
  + instruction-identical; NEEDED identical; SysFileMonitor ctor/dtor
  already matched (0x58×2 / 0x50/0x20).

### 27z-add78 NMQShutDown timeout/eventFilter/dtors — the beeping countdown + the gcc shape odyssey (increment KK, opie-vendor 83adf15f5)
- **Method**: sweep deltas (timeout -124, eventFilter -100, ~D1 -124,
  ~D0 -96) → decompile all + symbol/slot resolution → full rewrite.
  Results: timeout 0x5fc EXACT + **instruction-identical** (modulo link
  constants + one 1-line scheduling swap — the close() slot load vs the
  m_done store; uncontrollable). D0 0xb8 + D1 0xa4 EXACT +
  instruction-identical. eventFilter 0x84 vs 0x78 (+12B — documented
  gcc-heuristic residue, below).
- **EXPIRY branch** (m_countdown <= 0, blez @0x474d48 → 0x475268):
  `if (m_timer->isActive()) m_timer->stop(); m_done = 1; close();` —
  isActive() is the **INLINE id>=0** test (bgez on [m_timer+0x24];
  QTimer::id = first member after QObject @0x24, inline at qtimer.h —
  the old RE-FINE "p[36] test" note); close() = the **NON-VIRTUAL
  inline** (qwidget.h:771 `return close( FALSE );`) expanding to the
  VIRTUAL close(bool alsoDelete) (qwidget.h:358) = **vtable slot 51**
  (0xcc) with a1=0 — resolved via libqte .rel.dyn @0x52e37c =
  _ZN7QWidget5closeEb. The two closes (non-virtual close() :345 vs
  virtual close(bool) :358) are easy to conflate — the vtable call
  proves the bool one.
- **COUNTDOWN**: the loop variable is **LONG** — both .arg() cells bind
  QString::arg(long,int,int) (argElii), NOT arg(int,...) (argEiii);
  the tree's int-i placeholder bound the wrong overload. The
  highlighted cell **INVERTS**: %1 = colorGroup().foreground().name(),
  %2 = colorGroup().background().name() — br[0]/br[10] of the QColorGroup
  {QBrush* br@0, d@4} — ColorRole enum (qpalette.h:72): Foreground=0,
  Button=1, Light=2, Midlight=3, Dark=4, Mid=5, Text=6, BrightText=7,
  ButtonText=8, Base=9, **Background=10**, Shadow=11, Highlight=12 —
  the highlight is a fg/bg INVERSION (the tree's background/highlight
  placeholder was wrong). Each name() sits behind its OWN colorGroup()
  call (two calls in the codegen — the inline accessors compute
  [[cg]+0]/[cg+0x28]+8 = QBrushData{count@0,style@4,color@8}+8
  addresses, no calls). setText (QLabel vtable 113 = 0x1c4 ✓) has **NO
  null guard** (the ctor always news the label with parent `this`).
- **THE BEEP**: `ODevice::inst()->playAlarmSound()` — vtable **slot 25**
  (100/4), resolved via **libopiecore2's .rel.dyn @0xa3114** (the
  vendor rootfs lib's ODevice vtable @0xa30a8; the file words are ZERO —
  filled at load; the relocs name the entries: slot 20=setDisplayStatus
  … 25=playAlarmSound, 26=playKeySound, 27=playTouchSound, 28=ledList —
  the hand-count from odevice.h's virtual list was OFF BY 5 (moc/QObject
  slot placement), so **resolve vtable slots from lib .rel.dyn, never
  count by hand**). The vendor BEEPS on EVERY countdown tick. ODevice is
  namespaced: opie2/odevice.h + `using namespace Opie::Core;`
  (serverapp.cpp:62 convention).
- **eventFilter — THE GCC SHAPE ODYSSEY** (+12B residue): mouse (2-5) +
  key (6-7) → hide() (virtual slot 40 = NMQShutDown's OWN override —
  the NP1000_shutdown QCop + timer stop) + swallow; else FALSE. Shape
  experiments: the **|| CHAIN**, the **SWITCH**, the **IF-ELSE CHAIN**
  (identical bodies collapse!) and the **!=7 form** (canonicalized back)
  ALL fold into the sub+sltiu range idiom (addiu -2; sltiu 6 — 84B
  measured); **SIX SEPARATE ifs** survive as the li v0,N; beq chain with
  the six identical bodies TAIL-MERGED into one hide block (132B). The
  vendor's extra tricks: the LAST compare **inverted** (bne type,7 over
  the hide block, a1=0 in the delay slot) + ONE shared epilogue
  returning via a1 (li a1,1 / move v0,a1) — epilogue-merge +
  branch-polarity are scheduling heuristics with **no source-level
  control found**. RULE (extends add76): contiguous-constant tests in
  one expression → gcc range-folds; separate ifs → chain; identical
  bodies in an else-if chain → also range-folds.
- **DTORS**: the vendor deletes BOTH pointer members — m_label (@0xa8)
  first via its **virtual D0 call** (vtable slot 1), then null, then
  m_timer (@0x9c) + null. The nulls are explicit source stores (dead in
  a destructor — gcc wouldn't invent them; reproduced). Both members
  are new'd with parent `this` in the ctor → the deletes unlink them
  from the children list before ~QWidget runs (no double-free). The
  ctor's vptr resets in the dtor ([this+0]=vtable+8, [this+0x24]=
  vtable+0x1a0) = the QWidget QPaintDevice second-vptr layout fact.
- **VERIFIED**: build GREEN (bin/qpe 781809 B); timeout 0x5fc EXACT +
  identical; D0/D1 EXACT + identical; eventFilter 0x84 (+12B
  documented); counts UNCHANGED (5/43/69/10 — argElii/ODevice::inst
  already imported by both); NEEDED identical.

### 27z-add79 NMQUSBMsgBox two slots — the moc class-shape channel (increment LL, opie-vendor 23a0cda46)
- **Method**: staticMetaObject size deltas as CLASS-SHAPE clues (the
  sweep's moc entries): NMQUSBMsgBox 0x184/0xb0 (+212 vendor) →
  decode the vendor's lazy-init codegen @0x486004 → **two header
  declarations** → 0x184 EXACT + instruction-identical. The channel
  works because **the tree's moc+gcc reproduce the vendor's moc
  codegen exactly** — proven first: BatteryMeter::staticMetaObject
  0x18c = 0x18c already matched (1 slot onlineTimeout + 1 signal
  setBatteryIcon(int)).
- **THE VENDOR'S META-OBJECT**: 2 SLOTS, 0 signals — hide() (access
  **Public=2**) + eventFilter(QObject*,QEvent*) (access **Protected=1**;
  QMetaData::Access {Private,Protected,Public}). Codegen sequence:
  QDialog::staticMetaObject() base init; new_metadata(2) → slot_tbl;
  new_metaaccess(2) → slot_tbl_access; fill {const char* name; QMember
  ptr} entries (QMember = **8B {func,adj}** — the member-ptr constants
  live in .data.rel.ro, e.g. the tree's [data-21624]/[data-21620] for
  onlineTimeout); access[0]=2, access[1]=1; new_metaobject("Opie::Ui::
  NMQUSBMsgBox", "QDialog", slot_tbl, 2, NULL, 0, ...) — **8 args under
  QT_NO_PROPERTIES** (the 12-arg form's prop/enum params are #ifdef'd
  out — qmetaobject.h:190); metaObj->set_slot_access(access). moc emits
  entries in DECLARATION order → hide() before eventFilter().
- **THE DELAY-SLOT LESSON** (cost me a wrong turn): `move s0,v0` sits
  in the new_metaaccess CALL's DELAY SLOT — it captures new_metadata's
  result BEFORE the call clobbers v0 (s0 = slot_tbl); the post-call
  `move s1,v0` gets the access array. Without MIPS delay-slot semantics
  the fills look like they collide ([s0+0]=name vs [s1+0]=Public on the
  same pointer) — they do not. (Same pattern in the tree's
  BatteryMeter codegen @0x48ff6c.)
- **THE FIX** (nmqusbmsgbox.h): move `void hide();` to **public slots:**
  and `virtual bool eventFilter(QObject*,QEvent*)` to **protected
  slots:** — nothing else. No vtable/method-body change (both were
  already overrides; hide 0x1c / eventFilter 0x40 unchanged). The
  vendor simply listed them under slots — semantic effect: moc
  metacall dispatch + QCop-callable entries.
- **VERIFIED**: build GREEN (bin/qpe 782221 B); staticMetaObject 0x184
  EXACT + instruction-identical (modulo gp + 6 link-level data refs);
  counts UNCHANGED (5/43/69/10 — new_metadata/new_metaaccess/
  new_metaobject/set_slot_access already imported via BatteryMeter);
  NEEDED identical.
- **NEXT MICRO-TARGETS** (NMQUSBMsgBox, pre-existing, NOT moc):
  show() vendor 0x100 vs tree 0xe0 (+32); ctor vendor 0x284 vs tree
  0x28c (-8). Also pending from the sweep: ChargeWidget::staticMeta-
  Object 0x17c/0xb0 (+204 — same channel, likely more slots/signals),
  RunningAppBar 0x21c/0x188 (+148), Launcher 0x608/0x588 (+128),
  ServerApplication 0x73c/0x78c (-80 — tree FATTER, moc entries the
  vendor LACKS?), BatteryMeter -4.

### 27z-add80 ChargeWidget two private slots — moc channel #2 (increment MM, opie-vendor 9ed87d542)
- ChargeWidget::staticMetaObject 0xb0 -> **0x17c EXACT +
  instruction-identical** from moving showBattery()/updateStatus() to
  `private slots:` — declaration order showBattery FIRST (moc emits in
  declaration order; the tree's public section had them reversed) +
  resetQpeLaunchTime() staying public.
- VENDOR META (@0x4858e4): 2 slots showBattery()/updateStatus() — BOTH
  **Private** access (new_metaaccess(2) writes 0/0); 0 signals; class
  "ChargeWidget" (0x48E410), super "QDialog" (0x48ABF4). Same lazy-init
  shape as NMQUSBMsgBox (add79) incl. the delay-slot capture.
- Access public->private SAFE: every caller internal (showBattery calls
  updateStatus) or string-based ("1showBattery()" connect routes through
  the moc metacall regardless of access; grepped — no external direct
  callers).
- VERIFIED: build GREEN (bin/qpe 782601 B); counts unchanged 5/43/69/10;
  NEEDED identical.

### 27z-add81 RunningAppBar + Launcher moc slots — the flashCurrentIcon parity gain (increment NN, opie-vendor e0aea1745)
- **RunningAppBar::staticMetaObject 0x188 -> 0x21c EXACT +
  instruction-identical**: applicationLaunched(const QString&) +
  applicationTerminated(const QString&) moved from plain public methods
  to **PUBLIC SLOTS** (vendor access 2/2/0: appLaunched Public, appTerm
  Public, received Private — unchanged). Launcher's direct calls
  (launcher.cpp:277/279) still work (public slots are public). Vendor
  strings: 0x48DCC0/0x48DCE4/0x48DD0C; class "RunningAppBar" (0x48DCB0),
  super "QObject" (0x48A1E8); 1 signal taskChanged — **moc
  normalizes away the space**: "taskChanged(const AppLnk&,int)"
  (0x48DD38) vs the tree's declaration `taskChanged(const AppLnk&, int)`
  — moc strips it, no source change needed.
- **Launcher::staticMetaObject 0x588 -> 0x608 EXACT +
  instruction-identical**: SEVENTEEN slots in the vendor's declaration
  order — the 5 tab-UI slots (PUBLIC — unchanged: viewSelected, showTab,
  select, properties, makeVisible) + TWELVE PRIVATE: systemMessage,
  alarmClockMessage, cardMessage, clockMessage, procBatteryValue,
  procTaskChanged, **flashCurrentIcon**, procFirstStartUsb,
  procStatusIconClicked, procWifiTimeout, resetWifiStatus,
  **wifiWillStop** (access 2,2,2,2,2,0×12). The tree had 14 under
  PUBLIC slots + systemMessage private + flashCurrentIcon/wifiWillStop
  as plain private methods → restructured to public slots (5) + private
  slots (12) in the vendor order. Access public->private safe: every
  use is a SLOT() string (moc metacall) or internal (grepped — zero
  external direct callers). 1 signal executing(const AppLnk*) unchanged;
  class "Launcher" (0x48C670), super "QMainWindow" (0x48E098).
- **PARITY GAIN — vendor-only DEFINED 5->4**: Launcher::flashCurrentIcon
  (the empty stub, tree @0x44ee50 / vendor 0x443590) was a DEAD private
  method — no callers → add68's rule kept old-ld from exporting it
  (invisible in the tree dynsym = vendor-only DEFINED). As a moc slot
  it is now REFERENCED (qt_metacall dispatch) -> exported -> parity.
  (wifiWillStop was already exported — internal callers at 499/830.)
  The add68 rule cuts BOTH ways: unreferenced -> unexported; moc slot
  promotion -> referenced -> exported.
- ARITHMETIC NOTE (cost me a wrong turn): the vendor string refs are
  0x490000 - off — 0x490000-0x2340 = **0x48DCC0**, not 0x48DCB0 (the
  first "slot name" read as "RunningAppBar" was a mis-subtraction; the
  real first slot = "applicationLaunched(const QString&)"). Double-
  check every hex subtraction.
- VERIFIED: build GREEN (bin/qpe 783345 B); both staticMetaObjects EXACT
  + instruction-identical; counts: vendor-only DEFINED **4** (was 5),
  tree-only 43, tree-only UNDEF 69, vendor-only UNDEF 10; NEEDED
  identical. Remaining Launcher-class delta: cardMessage +112 (body,
  pre-existing). AppLauncher cluster (execute +1232, sigStopped +632,
  received -612, pidForName -452, ...) untouched — separate class.

### 27z-add82 ServerApplication slot reorder + BatteryMeter protected slot — the staticMetaObject sweep CLOSED (increment OO, opie-vendor e1a8cadb6)
- **ServerApplication::staticMetaObject 0x78c -> 0x73c EXACT +
  instruction-identical.** The vendor's meta-object: THIRTEEN slots
  (new_metadata(13)/new_metaaccess(13), access **2,2,2,1×10**):
  systemMessage/launcherMessage/rereadVolumes (PUBLIC) + TEN protected
  in THIS order (moc = declaration order): setListenModel,
  shutdown(ShutdownImpl::Type), apmTimeout, showSafeMode, clearSafeMode,
  togglePower, toggleLight, usbChange, powerChange, np1100_Shutdown.
  Class "ServerApplication" (0x48E24C), super "Opie::Core::OApplication"
  (0x48E3D8); 10 signals (menu/home/launch/power/backlight/symbol/
  numLock/capsLock/prepareForRestart/activate — the tree's order
  already matched; vendor signal_tbl[0] = "menu()" @0x48E2D8 ✓).
  TWO tree fixes: (1) **reloadNp1000_light() was a SLOT — the vendor's
  is a plain METHOD** (demoted to private; the method exists in both,
  0x8c0 EXACT — vendor 0x467d20 / tree 0x46f750; NO SLOT() connections
  reference it — the systemMessage "reloadNp1000_light()" dispatch
  (serverapp.cpp:1244) is a direct string call, not moc); (2) the
  protected order differed (tree: shutdown first, np1100_Shutdown 3rd,
  reloadNp1000_light 4th) — reordered to the vendor's.
- **BatteryMeter::staticMetaObject 0x18c -> 0x190 EXACT +
  instruction-identical** — onlineTimeout's slot access = **1 =
  PROTECTED** in the vendor (new_metaaccess(1) writes 1) — the tree had
  it under public slots (access 2). Moved to protected slots; the
  string-based connect (SLOT(onlineTimeout())) routes through the moc
  metacall regardless. The slot name "onlineTimeout()" @0x48E4C4 +
  signal "setBatteryIcon(int)" @0x48E4B0 unchanged.
- **THE staticMetaObject SWEEP IS NOW CLOSED** — every moc meta-object
  in qpe is EXACT + instruction-identical: NMQUSBMsgBox 0x184 (add79),
  ChargeWidget 0x17c (add80), RunningAppBar 0x21c + Launcher 0x608
  (add81), ServerApplication 0x73c + BatteryMeter 0x190 (add82),
  AppLauncher 0x380 (already matched). The channel recipe: decode the
  vendor's lazy-init (new_metadata(n)/new_metaaccess(n) counts, access
  values, name strings via 0x490000-off, class/super), map to
  signals/slots declarations + ORDER, remember moc normalizes argument
  spaces ("taskChanged(const AppLnk&,int)").
- **ARITHMETIC/EXTRACTION NOTES**: the decompiler's variable reuse
  (puVar8 = base re-assigned per entry) obscures the name writes —
  extract from the RAW disasm (all `addiu r,r,-off` -> 0x490000-off ->
  .rodata string) instead; the slot_tbl entry stride is 12 (name@0,
  func@4, adj@8); access[] is a separate int array (set_slot_access).
- **VERIFIED**: build GREEN (bin/qpe 783182 B); both staticMetaObjects
  EXACT + instruction-identical; counts UNCHANGED (4/43/69/10); NEEDED
  identical.

### 27z-add83 NMQUSBMsgBox::show — the wrong-formula fix + delay-slot capture #2 (increment PP, opie-vendor cfe2bcafe)
- **show() 0xe0 -> 0x100 EXACT + instruction-identical.** The earlier RE
  transcription was WRONG: it had move((desk.w - desk.x + 1)/2 - (this.w
  - this.x + 1)/2, ...) — a **misread of x2-x1 as width-x**. The vendor
  computes the plain centering: move( desktop.width()/2 - this->width()/2,
  desktop.height()/2 - this->height()/2 ) — the raw fields are
  (x2-x1+1)/2 = width()/2 per axis (inline width() = x2-x1+1 —
  qwidget.h:691 crect.width(), qrect.h:233 x2-x1+1). The old source was
  semantically wrong too (off-by-x for non-origin geometries) — fixed,
  not just resized.
- **SOURCE SHAPE**: the vendor calls qApp->desktop() **TWICE** (once per
  axis — NO QRect local): x-axis reads [dg+0x4C]/[dg+0x54] = x1/x2 from
  the first call's return; y-axis [dg+0x50]/[dg+0x58] from the second.
  **DELAY-SLOT CAPTURE #2**: the this-side base pointer s1 = this+0x4C is
  captured in the FIRST desktop() call's DELAY SLOT — a0 was still
  `this` at the jalr (static desktop() needs no a0 — it falls out of the
  o32 call unmodified). (Same mechanism as add79's move-s0-v0 capture —
  delay slots are load-bearing in this binary's codegen; read them
  carefully.)
- width()/2 = SIGNED division — gcc's srl-31+addu+sra dance (both axes).
  move() = vtable slot 47 (0xbc, preloaded at +0x34 into s4);
  QWidget::show() = tail call (jr t9 @0x475fd0).
- **REMAINING NMQUSBMsgBox DELTA (ACCEPTED)**: ctor 0x284/0x28c (-8B) —
  pure register-allocation noise: same ops, the tree's gcc uses s3 +
  save/restore where the vendor's uses s1, frame 88 vs 80, sp-slot/
  register shuffle in the QString temporaries (sp+32/36/40 same slots,
  different names). No source-level lever found (same gcc, same
  structure) — documented, not chased.
- **VERIFIED**: build GREEN; show 0x100 EXACT + instruction-identical;
  counts UNCHANGED (4/43/69/10); NEEDED identical.

### 27z-add84 checkButtonAction F32/F31 removal + the KeyFilter trio converges + the pidForName dead end (increment QQ, opie-vendor 5c9c3e5a4)
- **KeyFilter::checkButtonAction @0x4640c0: 0x50c -> 0x42c EXACT +
  INSTRUCTION-IDENTICAL.** The vendor DROPPED the Key_F32 startSync +
  Key_F31 symbol blocks — the !db path: HardKey_Suspend(0x1051/F34) ->
  power(), HardKey_Backlight(0x1052/F35) -> backlight(), NumLock(0x1025)
  -> numLockStateToggle(), CapsLock(0x1024) -> capsLockStateToggle(),
  then the shared keyClick tail (serverApp->keyClick @global 0x4d393c +
  return FALSE — already matched; loggedin = static int @0x4d3930 =
  serverapp.cpp:90 ✓). F32 (0x104f) now arrives via the add74 eventFilter
  broadcast (deviceButton -> launcherMessage -> db path); F31 falls
  through to keyClick. HardKey_Suspend = Qt::Key_F34
  (libopie2/opiecore/device/odevice.h:174) ✓; the db branch's
  `keycode & 0xffff` = the implicit ushort conversion of
  buttonForKeycode(ushort) — the tree's andi 0xffff already matched.
- **THE KEYFILTER TRIO CONVERGED — TU CASCADE ON STEROIDS**: registerKey
  0x478->**0x6cc EXACT** and keyRegistered 0xbf8->**0x9c8 EXACT** with
  NO source change to either — the sizes shifted to the vendor's DURING
  the session, after the serverapp.cpp/h edits (GG eventFilter, QQ
  checkButtonAction, OO slots). registerKey = identical modulo a 3-store
  register swap (a2 vs s0); keyRegistered = **instruction-identical**.
  add66's "sibling sizes shift with unrelated edits" in its most extreme
  form: both landed EXACT on the vendor. (Mechanism not fully explained —
  plausible: weak out-of-line QMapPrivate::copy/detach availability +
  gcc inline-cache/layout interactions within the TU; the earlier
  add75-era sizes were the anomaly.) The trio now: registerKey 0x6cc ✓,
  keyRegistered 0x9c8 ✓, checkButtonAction 0x42c ✓.
- **THE pidForName DEAD END (accepted)**: AppLauncher::pidForName
  0x354/0x518 (-452): the vendor inlines the QMap detach/copy machinery
  at BOTH iteration call sites (begin() + the per-iteration end()); the
  tree's gcc inlines the begin() detach but CALLS the weak out-of-line
  QMap<int,QString>::detach() (0x441670) at the loop-site end() — and
  the SAME weak out-of-line detach() exists in the VENDOR too (0x44027c,
  W)! Same gcc, same headers, canonical source; the inline decision at
  the loop site differs. EXPERIMENT: the direct-return source form
  (return it.key() / return -1 instead of pid=+break) — SAME 0x354
  (no effect; reverted). No source lever found — accepted + documented.
  Same category: KeyFilter::registerKey (now converged anyway).
- **VERIFIED**: build GREEN (bin/qpe 783022 B); checkButtonAction EXACT
  + identical; counts UNCHANGED (4/43/69/10); NEEDED identical.
- **REMAINING (fresh sweep, --min 100)**: FirstUse ctor -4292 (deferred),
  usbChange +3812 (documented artifact), OpieScreenSaver::save -3016
  (add58 partial), AppLauncher execute +1232/sigStopped +632/received
  -612/xxExecute -296/exappExecute -152, DocumentListPrivate::nextFile
  +280/initialize +168, initEnvironment -264 (V-era), reloadLanguages
  +236, calcMaxWindowRect +128, NMQPowerOff ctor -116, cardMessage
  +112, np1000_init_mount_usb_mmc +100.

### 27z-add85 NMQPowerOff ctor operator+ form (increment RR, opie-vendor 6f909aff5)
- **NMQPowerOff::NMQPowerOff @0x466c78: 0x23c -> 0x2b8 (vendor 0x2b0,
  +8 residual ACCEPTED).** The vendor builds the path with the
  SINGLE-EXPRESSION `qpeDir() + fromLatin1(literal, -1)` — operator+'s
  copy++= pattern (copy ctor local_28 = local_2c, then operator+=) —
  the tree's two-statement `path = qpeDir(); path += "literal";` bound
  operator+=(const QString&) directly (-116B). QString has NO
  operator+=(const char*) (qstring.h:481-483) — the explicit
  fromLatin1(..., -1) is forced anyway (vendor calls the fromLatin1
  slot @0x4d2e18 with -1 directly).
- **The +8 is robust**: implicit-literal form and inlining the temp
  into QPixmap(...) BOTH = 0x2b8 — the residual (sw s3 spill + sp -88
  vs -80; the tree keeps the path address in s3 across calls) is a gcc
  allocation heuristic (same category as NMQUSBMsgBox ctor -8B, LL).
- The setBackgroundPixmap RE-FINE is RESOLVED: GOT 0x4d36b4 = the SAME
  slot NMQUSBMsgBox's ctor uses → QWidget::setBackgroundPixmap(const
  QPixmap&) ✓ (qwidget.h:229).
- **VERIFIED**: build GREEN; counts UNCHANGED (4/43/69/10); NEEDED
  identical.

### 27z-add86 calcMaxWindowRect EXACT + the InputMethods export mystery SOLVED (increment SS, opie-vendor cb289665b)
- **FirstUse::calcMaxWindowRect @0x4586ac: 0x180 -> 0x100 EXACT +
  INSTRUCTION-IDENTICAL** (only the gp constant differs). Vendor deltas:
  (1) the inputMethods->inputRect()/isValid() branch REMOVED — the
  else-form unconditional; (2) controlHeight (member @0xD4,
  firstuse.h:67) RESET TO 0 first — sw zero,212(s1) @0x4586fc, then
  RELOADED @0x458718 after the second desktop() call (gcc can't forward
  the member store across the opaque call — vendor bug/quirk,
  reproduced with `controlHeight = 0;`). Side effect: the only caller
  of InputMethods::inputRect() is gone -> that symbol left the tree's
  dynsym (tree-only DEFINED 43 -> **42** — add68's rule again).
- **THE INPUTMETHODS EXPORT MYSTERY — SOLVED**: the whole InputMethods
  class (37 symbols: ctor/dtor/vtable/staticMetaObject/initMetaObject/
  metaObject/className + all slots incl. inputToggled) is tree-only
  DEFINED. Root cause: **the vendor's FirstUse does NOT use InputMethods
  AT ALL** — the vendor binary contains NO "inputToggled" string, NO
  "InputMethods" string, NO InputMethods dynsym symbols. The tree's
  FirstUse (canonical Opie) does `new InputMethods(taskBar)` +
  connect(inputToggled) (firstuse.cpp:131-132) -> referenced ->
  exported (add68). The vendor's FirstUse is a MODIFIED class:
  InputMethods REMOVED, date/time + bluestorm ADDED.
- **FirstUse ctor RE-MEASURED**: vendor 0x1f24 vs tree 0xe60 = -4292
  CONFIRMED (0x10c4) — the deferred monster. NOTE: the tree has TWO
  ctor copies (C1 @0x465810 + C2 @0x466d68, both 0xe60) — an earlier
  same-session "vendor vs tree ctor diff" accidentally compared
  tree-C1 vs tree-C2 (1018 lines) and is VOID. The dtor diffs
  (vendor 0x14c/0x134 vs tree 0x17c/0x164, +48 each) and nextDialog
  (vendor 0x8dc vs tree 0x8c0, -28) are CONSISTENT with the vendor
  dropping InputMethods (the tree dtor deletes inputMethods) + vendor
  date/time additions.
- **FirstUse methods that ALREADY MATCH EXACT** (vendor == tree):
  keyPressEvent 0x3c, calcMaxWindowRect 0x100 (SS), updateButtons
  0x32c, previousDialog 0x2e4, loadPixmaps 0x160, newQcopChannel
  0x268, message 0x200, mouseReleaseEvent 0x108, drawText 0x354,
  paintEvent 0x3a4. The FirstUse rebuild (ctor 0x1f24 + dtors +
  nextDialog + the 37 InputMethods export symbols) stays DEFERRED as
  one unit — it needs the date/time + bluestorm cluster (the vendor-
  only UNDEF 10).
- **VERIFIED**: build GREEN; counts 4/42/69/10 (the 43->42 =
  inputRect); NEEDED identical.

### 27z-add87 DocumentListPrivate::initialize — fileSystems scan removed (increment TT, opie-vendor 5ca940ab2)
- **DocumentListPrivate::initialize @0x426780: 0x830 -> 0x788 EXACT +
  INSTRUCTION-IDENTICAL.** The vendor REMOVED the
  `storage->fileSystems()` scan loop — initialize only seeds docPaths
  with documentDir(). Evidence: the vendor's initialize NEVER touches
  `storage` (member @0xF8 — the tree loads it @0x42cae4
  `lw a1,248(s7)`), never calls isRemovable()/appendDocpath(); the
  vendor's call sequence in the QDir region = documentDir/QDir-ctor/
  exists/QDir-dtor only, the tree had 4 extra calls (QListIterator-ctor,
  appendDocpath @GOT, operator++). The dead `int i = 1; ++i`
  (write-only) goes with the block.
- Layout CONFIRMED identical tree<->vendor from the disasm: the
  MAX_SEARCH_DEPTH reset uses the SAME offsets in both (listDirs
  @0x80+4k, lists @0xA8+4k, listPositions @0xD0+4k — tree
  `sw zero,128/168/208(s0)` @0x42cbac-b4; vendor the same 0x80/0xa8/
  0xd0 with +4 stride), tail stores @0x7C(-1)/0x6C/0x70/0x78 in both.
  dls.clear() = inlined AppLnkSet::clear (applnk.h:179 — QGListIterator
  loop `a->mId=0`(AppLnk+0x14) + deleting-dtor vslot, mApps.clear,
  typs.clear); reference.clear() = QGDict::clear @this+0x50.
- **Side effect (add68 rule)**: appendDocpath (0x16f8,
  documentlist.cpp:561) loses its ONLY caller -> unexported; tree-only
  DEFINED 42 -> **41**. Code stays in .text (unreferenced) = vendor's
  stripped/unexported state.
- **VERIFIED**: build GREEN; initialize EXACT + identical; counts
  4/41/69/10; NEEDED identical.

### 27z-add88 execute+sigStopped owarn removals, the timerEvent direct-kill finding, nextFile/np1000 accepts (increments UU+VV, opie-vendor 27626bdb7 + 2b9c46089)
- **UU — AppLauncher::execute @0x438c98: 0x2214 -> 0x2148 (-204).** The
  entry `owarn << "AppLauncher::execute '" << c << "' '" << docParam
  << "'" << oendl;` is REMOVED — the vendor's execute goes straight into
  the two QStringList::split(QRegExp("  *"),...) calls. owarn =
  Opie::Core::odWarning() is UNGATED (odebug.h:64, no OPIE_NO_DEBUG
  #ifdef) and the vendor still IMPORTS odWarning/odbgstream (other TUs
  use them), so it's a source-level removal, not a flag strip. The
  deeper odebug lines ("Quick launching" etc.) are NOT a delta:
  `#ifdef OPIE_NO_DEBUG #define odDebug ondDebug` (odebug.h:490-491) +
  the build's -DOPIE_NO_DEBUG -> odebug = no-op ondDebug in BOTH
  (neither imports odDebug). RESIDUAL +1028 = QMap<int,QString>/
  QString codegen (runningApps/waitingHeartbeat inline machinery), no
  clean source lever (pidForName category).
- **VV — AppLauncher::sigStopped @0x434294: 0x1d88 -> 0x1b1c (+632 ->
  +12!).** The ONE line `owarn << "Re executing obmitted for " <<
  appName << "" << oendl;` (QTOPIA_PROGRAM_MONITOR else-branch,
  exitStatus!=255 + qcop-msg exists&&size path) was 620 of the 632-byte
  delta. The vendor DROPPED it: sigStopped goes emit-terminated() ->
  ~QFileInfo -> goto return with NO odWarning between, and the string
  "Re executing obmitted for" is ABSENT from the vendor .rodata.
  QTOPIA_PROGRAM_MONITOR is self-defined (applauncher.cpp:27-28). The
  surrounding structure already matched (add62/add64). Residual +12 =
  register-allocation noise.
- **THE timerEvent DIRECT-KILL FINDING (open item).** AppLauncher::
  timerEvent: the vendor KILLS DIRECTLY on heartbeat timeout — NO
  QMessageBox "Application Problem" dialog, NO exec() confirmation.
  Vendor decomp: `if (*it==id) { if (appKillerBox==0) { appKillerName=
  it.key(); killTimer(id); waitingHeartbeat.remove(it) [INLINED detach
  + removeAndRebalance + node free]; pid=pidForName(appKillerName);
  if (pid>0) kill(pid); appKillerName=null; delete appKillerBox;
  appKillerBox=0; } } else QObject::timerEvent(e)`. The strings
  "Application Problem" / "<p>%1 is not responding.</p>" /
  "<p>Would you like to force the application to exit?</p>" are
  ABSENT from the vendor .rodata (tree-only). The vendor's source =
  the tree's minus `appKillerBox = new QMessageBox(...)` and the
  `if (appKillerBox->exec()==Yes)` wrapper (pidForName+kill made
  unconditional), KEEPING the now-dead appKillerBox mgmt (always 0 ->
  `if (appKillerBox) return;` never fires, `delete appKillerBox` =
  delete(0)) — a vendor dead-code quirk. **BUT removing the QMessageBox
  TRIGGERS A GCC INLINING CASCADE**: pre-UU/VV the tree timerEvent was
  0xabc (-56); removing the QMessageBox -> 0xd88 (+660 vs vendor 0xaf4)
  because the freed inlining budget inlines the waitingHeartbeat detach
  + more (the tree inlines 4 detach new/operator= pairs vs the vendor's
  1). REVERTED (size discipline). Current state: timerEvent 0xc90
  (+412) — the +412 is mostly the **TU CASCADE from UU/VV** (the
  execute/sigStopped owarn removals shifted timerEvent's codegen +468,
  the add66 sibling effect; timerEvent source unchanged) + the tree-
  only QMessageBox. Net UU/VV was POSITIVE (sum|delta| over the
  applauncher.cpp functions 3512 -> 3120). timerEvent + the QMessageBox
  removal stay OPEN until the whole applauncher.cpp TU converges (the
  vendor's timerEvent was compiled in the vendor's full TU context).
- **ACCEPTED (no source lever, codegen/inline heuristics):**
  - DocumentListPrivate::nextFile +280 (0x820/0x708): the tree inlines
    QValueList<QString>::detach() (3x operator_new(12) + QString-copy
    node machinery @0x4264f0, from `docPaths[docPathsSearched]`'s
    non-const operator[]) where the vendor calls the out-of-line detach
    @0x4D1FD8 (decomp line 42). Same source, gcc inline choice
    (pidForName category). Structure/logic identical.
  - np1000_init_mount_usb_mmc +100 (0x744/0x6e0, main.cpp:202): the
    tree structure matches the vendor decomp EXACTLY (every statement
    maps: signal/fopen/fscanf/fclose x3, strstr INSERT/RW/RO, the dead
    wp compute+discard, disk="/dev/mmcblk0p1" dead-init then =
    Np1000_mmc_fat_check(), the disk!=""&&mmcInserted branch, system/
    fflush/signal-restore). +100 = QString refcount/codegen noise.
  - cardMessage +112, resetWifiStatus +80, initStatusIcon +52: already
    add70/add69-reworked; residuals = QString/codegen.
- **VERIFIED**: builds GREEN throughout; counts 4/41/69/10; NEEDED
  identical. (Note: the tree bin/qpe carries .debug sections — 5 vs the
  vendor's 1 — so a raw `strings` diff is dominated by debug artifacts;
  the REAL tree-only message strings were found by filtering.)

### 27z-add89 startInitialScan reloadDocLnks removed (WW) + setBacklight/received accepts + the vendor-fatter survey (increment WW, opie-vendor 3b746b5e8)
- **WW — DocumentList::startInitialScan @0x42e184: 0x48 -> 0x1c EXACT +
  INSTRUCTION-IDENTICAL.** The vendor's startInitialScan is a SINGLE
  TAIL CALL (jr t9, no frame) to DocumentList::reloadAppLnks() — the
  tree's SECOND call reloadDocLnks() is REMOVED. Verified via the GOT
  targets: the vendor's startInitialScan tail-call slot -> reloadAppLnks
  (0x42ca68); the tree had call#1 -> reloadAppLnks (0x428fb4) + call#2
  (tail) -> reloadDocLnks (0x42c034). With ONE call the tail call needs
  no frame (the tree's full ra/s0/gp frame saved `this` across the first
  of TWO calls). reloadDocLnks STAYS exported (3 other callers:
  documentlist.cpp:312/:367/+1) — no add68 change. Counts 4/41/69/10.
- **ACCEPTED — OpieScreenSaver::setBacklight +40** (0x7dc/0x7b4): the
  call sequences are IDENTICAL (31 == 31 compressed, no opcode diffs) —
  the +40 is pure register-allocation/scheduling codegen, no source
  lever.
- **ACCEPTED — AppLauncher::received -608** (0x209c/0x22fc, vendor
  +191 vs tree +179 calls): the call-sequence diff is the SAME QMap/
  QString/QFile inline machinery (operator-new+makeSharedNull+operator=
  blocks, operator<(QString,QString), QMapPrivateBase::rebalance,
  QFile::~QFile) at SWAPPED positions — the vendor inlines more of it
  (+12 calls net). pidForName/execute-residual codegen-wall category.
- **THE VENDOR-FATTER SURVEY (qcopReceive -72, powerChange -68,
  executeBuiltin -80, clockMessage -40, main -48, Calibrate ctor -48):**
  ALL have MORE vendor calls than tree (vendor ADDED code or inlining
  differs the other way). The compressed call-sequence diffs are
  UNRELIABLE for these (they diverge/misalign — e.g. Launcher::
  clockMessage's tree column showed a popen/fgets/toInt loop, but the
  tree SOURCE (launcher.cpp:617 QCopEnvelope "setScreenSaverInterval" +
  setStatusIcon(8,1)) MATCHES the vendor's QCopEnvelope calls — the
  popen extraction bled into the ADJACENT getWifiStatus). So these need
  per-function vendor-decomp + source comparison, not call-diffs. They
  are small vendor-fatter deltas; DEFERRED (each needs its own deep
  look; the pattern is "vendor added a few calls," not a clean single
  block like startInitialScan).
- **STATUS after WW**: the clean "vendor-removed-code" wins are
  EXHAUSTED for the tree-fatter functions — every remaining tree-fatter
  delta is either a codegen wall (execute +1028 residual, nextFile
  +280, cardMessage +112, np1000_init_mount_usb_mmc +100,
  resetWifiStatus +80, initStatusIcon +52, setBacklight +40 — all
  identical-or-equivalent call sequences), the DEFERRED FirstUse/
  InputMethods cluster (ctor -4292, reloadLanguages +236, dtors +48x2,
  the 37 InputMethods export symbols), timerEvent +412 (UU/VV TU
  cascade + the tree-only QMessageBox direct-kill finding, add88), or
  usbChange +3812 (documented inlining artifact). The vendor-fatter
  functions need per-function deep work.
- **VERIFIED**: build GREEN; counts 4/41/69/10; NEEDED identical.

### 27z-add90 main — CloseLEDLight + the SIXTH signal SIGINT (add56 CORRECTED), 0x304 -> 0x334 EXACT (increment XX, opie-vendor b7f485187)
- **main @0x457390: 0x304 -> 0x334 EXACT + INSTRUCTION-IDENTICAL.** TWO
  vendor deltas that add56 had merged into one "signal leftover" note:
  1. **CloseLEDLight()** — the vendor's main calls
     Global::CloseLEDLight() right before `return retVal;` (jalr
     @0x457684; move v0,s2; epilogue). main opens the LED with
     OpenLEDLight_Cycle(1) at the top but the tree NEVER closed it (the
     LED would stay lit after qpe exits). Reached on the non-restart
     path (the execl does not return on success). Global::CloseLEDLight()
     is static void (global.h:83). +24 B.
  2. **SIGINT — add56 CORRECTED.** add56 claimed "the vendor's main
     registers NO SIGINT handler (5 calls, then a dead li a0,2 before
     setsid() — a leftover the source cannot reproduce)." WRONG — the
     vendor registers a SIXTH handler. signal #6 @0x457468 is
     `jalr signal` with a1=handle_sigterm (lw @0x457464) and **a0=2 in
     the DELAY SLOT** (@0x45746c); the Ghidra decomp shows it explicitly
     as `signal(2, handle_sigterm)`. asm-mips/signal.h: SIGINT=2 (and
     SIGILL=4/SIGBUS=10/SIGSEGV=11/SIGTERM=15/SIGCHLD=18 match the
     vendor's li a0 immediates 4/10/11/15/18). add56 misread the
     delay-slot ARGUMENT as a dead leftover. The vendor order is
     SIGCHLD(IGN), SIGSEGV, SIGBUS, SIGILL, SIGTERM, SIGINT — added
     `::signal(SIGINT, handle_sigterm);` after SIGTERM. +24 B. The
     add56 comment in main.cpp is corrected to point at add90.
- **LESSON (important for re-auditing):** a MIPS `li aN,imm` in a jalr's
  DELAY SLOT is the CALL'S ARGUMENT, not dead code — add56's "dead li
  a0,2" was exactly this misread. Other "dead leftover / cannot
  reproduce" conclusions from earlier increments may deserve the same
  re-look (delay-slot argument scheduling is used throughout this
  toolchain's codegen).
- **VERIFIED**: build GREEN; main 0x334 EXACT + instruction-identical;
  counts UNCHANGED (4/41/69/10); NEEDED identical.

### 27z-add91 clockMessage — drop the m_desktop guard + add ChargeWidget reset (increment YY, opie-vendor 8233eb7ed)
- **Launcher::clockMessage @0x443b20: 0x174 -> 0x194 (vendor 0x19c,
  residual -8 = register-alloc noise).** TWO vendor deltas in the
  "updateClock()" branch:
  1. **`if (m_desktop)` guard REMOVED** — the vendor dereferences
     m_desktop UNCONDITIONALLY (lw a0,164(s3); lw v0,0(a0); lw t9,408(v0)
     = setStatusIcon vtable slot 98; jalr — NO beqz null-check, unlike
     the tree's `beqz v0` @0x44f450).
  2. **ChargeWidget::instance()->resetQpeLaunchTime() ADDED** (vendor
     jalr instance() @0x443c68 + resetQpeLaunchTime @0x443c80, after
     setStatusIcon). The tree's OLD note said ChargeWidget was "not yet
     reconstructed; the reset is omitted" — STALE: ChargeWidget IS
     reconstructed now (chargewidget.h, increment MM; instance() +
     resetQpeLaunchTime() both PUBLIC, chargewidget.h:63/68/70).
- **LESSON (the stale-comment pattern):** the clockMessage omission was
  a note written when ChargeWidget didn't exist yet; after MM
  reconstructed it, the note became stale and the call was simply never
  re-added. Found by examining the vendor-fatter delta (clockMessage was
  -40, vendor-fatter) against the decomp. Worth re-auditing other
  "omitted / not yet reconstructed / RE-FINE" notes — a grep found only
  2 (batterymeter.cpp return-gate RE-FINE, serverinterface.cpp
  placeholder), neither a stale omission like this one.
- Residual -8 = the tree saves/restores s4 (sw s4 + lw s4) where the
  vendor doesn't + a branch inversion (beqz vs bnez) in the msg-compare
  — gcc register-allocation/scheduling (NMQPowerOff/NMQUSBMsgBox ctor
  +/-8B category).
- **VERIFIED**: build GREEN; clockMessage 0x194 (-8); counts UNCHANGED
  (4/41/69/10); NEEDED identical.

### 27z-add92 executeBuiltin terminateBuiltin("calibrate") added (increment ZZ, opie-vendor 772ee8f85) + the vendor-fatter "added call" pattern
- **ZZ — AppLauncher::executeBuiltin @0x433384: 0x5f8 -> 0x644 (vendor
  0x648, residual -4 = one vendor-only `move v0,s0`, accepted).** The
  vendor calls `Global::terminateBuiltin("calibrate")` UNCONDITIONALLY
  at the top (after the builtinCommands/builtinRunning accessors,
  before the builtin loop — decomp: QString("calibrate") +
  terminateBuiltin + ~QString). That was the +3 calls / +80 bytes the
  tree lacked. The string is the vendor's -0x675c rodata literal =
  "calibrate" (read at 0x4898A4). Global::terminateBuiltin
  (global.h:67, imported U in qpe; OGlobal has NO terminateBuiltin —
  OGlobal = Opie::Core::OGlobal (oglobal.h) is a DIFFERENT class from
  Global (global.h); the vendor's GOT slot 0x4d3734 resolves to
  Global::terminateBuiltin(QString const&)). The same call
  server.cpp:248 + serverapp.cpp:1408 make.
- **THE VENDOR-FATTER "ADDED CALL" PATTERN (productive):** when a
  function is VENDOR-fATTER, check the decomp for calls the tree's
  source lacks. This session found THREE:
  - main (XX): CloseLEDLight() + the 6th signal SIGINT (add56
    misread).
  - clockMessage (YY): ChargeWidget::instance()->resetQpeLaunchTime()
    (stale "omitted" note) + no m_desktop guard.
  - executeBuiltin (ZZ): terminateBuiltin("calibrate").
  All three were the tree MISSING a vendor call, found by reading the
  vendor decomp against the tree source.
- **qcopReceive -72 INVESTIGATED (not yet a lever):** Calibrate::
  qcopReceive @0x44ae7c — the tree source (msg=="setMouseMount(QString)"
  -> QDataStream -> stream>>s -> if "on"==s hide()) MATCHES the vendor
  decomp structure (strcmp -0x5050, QString s shared-null, QGArray+
  QDataStream, operator>>, operator== -0x51a8, vtable[40]=hide on
  match). The earlier call-diff (QPainter/drawText vs QPixmap/desktop)
  was MISALIGNED extraction. The -72 needs a proper region comparison
  (vendor inlines the QString/QDataStream machinery differently, or a
  subtle delta) — OPEN.
- **VERIFIED**: build GREEN; executeBuiltin 0x644 (-4); counts UNCHANGED
  (4/41/69/10); NEEDED identical.

### 27z-add93 the last vendor-fatter survey (save/powerChange/Calibrate-ctor/initEnvironment) + session checkpoint
- **OpieScreenSaver::save -3016 CHARACTERIZED (codegen wall, not a gap):**
  the vendor save @0x470410 (0x42e0) vs the tree @0x4783f4 (0x3718) —
  the add58 "two ~50-deep isRunning chains are the bulk" were re-counted
  IN THE DISASM: the vendor's save has EXACTLY 100 AppLauncher::isRunning
  GOT calls (slot -28468(gp)) and the tree's save has EXACTLY 100
  (slot -28228(gp)). The chains are the SAME LENGTH — the -3016 is NOT
  missing app names; it is codegen/structure distribution inside the
  17KB add58-reworked function (accepted wall).
- **ServerApplication::powerChange -68 INVESTIGATED (no clean lever):**
  the call-sequence diff is a DISTRIBUTED reordering (the vendor's
  QString::lower+operator== comparison block, a puts, the
  OpenLEDLight_Cycle/exec pair at swapped positions, DestroyPlayWAVfast/
  fclose ordering) — 133-vs-131-ish calls, no single missing call. The
  tree source is already addXX-thoroughly-reworked (printf gate,
  m_np1000Flag3, poweroff/suspend paths, ChargeWidget/NMTurnonDisplay,
  sysScript). Accepted wall.
- **Calibrate::Calibrate ctor -48**: add72-thoroughly-reworked (the
  np1000 PNG loads + FP scaling block + np1000cd init are all in the
  tree source with detailed comments); the -48 residual is codegen —
  not re-chased.
- **initEnvironment -264 INVESTIGATED (complex distributed):** vendor
  0x454484 (0x17c8) vs tree 0x4600d8 (0x16c0), 133 vs 131 calls — the
  diff is reordering + a vendor `QString::ascii()+system` region where
  the tree has the ODevice::inst/setenv sequence; the function is
  already heavily built out (5824B vs the "2484B upstream body" the
  stale line-136 comment refers to). No clean single delta. Accepted
  wall. (The line-136 comment's "tree's 2484B" is STALE — the tree body
  is now 5824B.)
- **SESSION CHECKPOINT (after ZZ/add92) — the remaining-delta taxonomy
  is now COMPLETE:**
  - CODEGEN WALLS (identical-or-equivalent call sequences, no source
    lever): execute +1028 residual, received -608, pidForName -452,
    nextFile +280, xxExecute -296, exappExecute -232, timerEvent +412
    (TU cascade; the QMessageBox direct-kill finding stays OPEN),
    cardMessage +112, np1000_init_mount_usb_mmc +100,
    resetWifiStatus +80, initStatusIcon +52, setBacklight +40,
    qcopReceive -72, powerChange -68, Calibrate ctor -48, save -3016,
    initEnvironment -264, main/clockMessage/executeBuiltin residuals
    (-4/-8/-4... all register-alloc).
  - DEFERRED CLUSTER: FirstUse ctor -4292 (0x1f24 vs 0xe60), reloadLang-
    uages +236, FirstUse dtors +48x2, the 37 tree-only InputMethods
    DEFINED symbols — all one unit (the vendor's FirstUse = InputMethods
    REMOVED + date/time/bluestorm ADDED; add86/add88).
  - DOCUMENTED ARTIFACT: usbChange +3812 (inlining artifact).
  - OPEN BEHAVIORAL: timerEvent's QMessageBox (vendor kills directly;
    removal cascades +660 pre-UU/VV — revisit only when the whole
    applauncher.cpp TU converges).
- **VERIFIED final state**: build GREEN (bin/qpe 782454 B); counts
  4/41/69/10; NEEDED identical; opie-vendor detached HEAD @ ZZ
  (772ee8f85), np1501 main @ add92 (9d65932); nothing pushed.

### 27z-add94 reloadLanguages font-hack removed (AAA) + the FirstUse cluster status after it
- **AAA — FirstUse::reloadLanguages @0x45c738: 0xfd0 -> 0xee4 EXACT +
  INSTRUCTION-IDENTICAL.** The vendor REMOVED the "language/font hack":
  the `#ifdef Q_WS_QWS if (l=="ja"||l=="zh_CN"||l=="zh_TW"||l=="ko") {
  QFont fn = FontManager::unicodeFont(Proportional); qApp->setFont(fn,
  TRUE); } else { qApp->setFont(defaultFont,TRUE); } #endif` block. The
  call diff showed the tree's TWO setFont blocks (CJK-branch
  unicodeFont+setFont+QFont-dtor and else-branch defaultFont setFont,
  each after the operator==(QString,char*) comparisons) as tree-only;
  the vendor has NEITHER. loadPixmaps() stays (both); the remaining
  #endif closes the #ifndef QT_NO_TRANSLATION.
- **CORRECTION to add93:** add93 mislabeled reloadLanguages as part of
  the DEFERRED FirstUse cluster. It is INDEPENDENT — no InputMethods
  refs, no date/time/bluestorm refs, and the owarn strings ("language
  message"/"installing translator"/"installing translator library") are
  in BOTH binaries (not an owarn removal). The +236 was purely the font
  hack. LESSON: a "deferred cluster" label on a METHOD can be wrong —
  re-check each method's own refs before lumping it in.
- **FirstUse cluster status after AAA:**
  - DONE/independent: the 10 add86 EXACT methods (keyPressEvent,
    calcMaxWindowRect, updateButtons, previousDialog, loadPixmaps,
    newQcopChannel, message, mouseReleaseEvent, drawText, paintEvent)
    PLUS reloadLanguages (AAA) = 11 FirstUse methods EXACT.
  - DEFERRED (one unit — the vendor's FirstUse = InputMethods REMOVED +
    date/time/bluestorm ADDED): the ctor (-4292, 0x1f24 vs 0xe60), the
    dtors (+48x2 — the tree's delete inputMethods), and the 37
    tree-only InputMethods DEFINED symbols. These need the full
    FirstUse rebuild (the date/time + bluestorm cluster = the vendor-
    only UNDEF 10; data in add67).
  - nextDialog (-28, vendor-fatter): the compressed call-diff is BADLY
    MISALIGNED (55 vs 54 calls; Config/QLabel/Resource::loadPixmap/
    installTranslator/QColor/screenSaverActivate/NMMessageDialog/
    QCopEnvelope interleaved differently) — NOT cleanly identifiable
    without a full decomp-vs-source comparison. -28 is small (7 instr);
    FirstUse-adjacent. DEFERRED (low ROI for 28 bytes).
- **VERIFIED**: build GREEN; reloadLanguages 0xee4 EXACT + identical;
  counts UNCHANGED (4/41/69/10; FontManager still imported — used
  elsewhere); NEEDED identical.

### 27z-add95/96 timerEvent direct-kill, usbChange np1300 out-of-line, FirstUse date/time, the dead relinkTimed helper (increments BBB-EEE, opie-vendor 0e565784e)
- **BBB — AppLauncher::timerEvent 0xf2c -> 0xbd4 (vendor 0xaf4, now +224).** The
  add88 OPEN item (direct kill on heartbeat timeout) is CLOSED: the vendor
  has no "Application Problem" QMessageBox and no exec()==Yes gate; the
  appKillerBox guard is kept (dead in the vendor too). Residual +224 = one
  inlined QString/QMap detach block around waitingHeartbeat.remove (same
  inline-heuristic category as pidForName).
  - CORRECTION: the BBB commit said "counts unchanged". It was not: tree-only
    DEFINED went 41 -> 42. Cause: the AppLauncher TU re-inlined differently,
    so AppLauncher::execute now calls QValueListPrivate<QString>::derefAndDelete
    out of line, a weak comdat that is then exported. TU-cascade (add66-type),
    not a source change. Accepted; the export is an artifact of a gcc inline
    decision.
- **AppLauncher::isRunning -460 (tree 0x6c8 vs 0x894)**: the call-sequence diff
  is exactly the three inlined QString/QMap copy calls (operator new +
  operator= + ?) that the vendor's loop-end detach inlines and the tree's gcc
  does not. Previously (add66, 2184 B) the tree DID inline them, so this is
  TU-level inline drift, not a source gap. Not chased.
- **CCC — usbChange 0x25dc -> 0x1750 (vendor 0x16f8, now +88).** The 3.8 KB
  tree-fatter delta was np1300_mount_check (static, /proc/mounts scanner,
  single caller) being INLINED into usbChange. The vendor calls it out of line
  (a direct internal GOT address — the "?" slot in the call diff — at 0x4671D8).
  Fix: `static void __attribute__((noinline)) np1300_mount_check()`. The
  tree now has np1300_mount_check as a local symbol (0xf38). Also the
  CABLE-ADD test is spelled `!(msg.upper() == "CABLE-ADD")` (matches the
  vendor's single compare; no size change). Residual +88: 126 vs 125 calls;
  NMMessageDialog::close() placement in the CABLE-REMOVE tail.
- **DDD — FirstUse ctor 0xe60 -> 0xfac (vendor 0x1f24; gap -4292 -> -3960).**
  Added (a) Global::setDefaultBlueStormStyle() as the first statement (vendor
  call before the Config reads) and (b) the date/time cutoff step
  (vendor 0x45e298-0x45f440): QDate(2008,10,1), QTime(0,0,0,0),
  QDateTime(d,t); if valid and now.secsTo(cutoff) > 0 -> t = TimeConversion::
  toUTC(cutoff); if t != -1 settimeofday(); system("/sbin/hwclock --systohc
  --utc"). The vendor's SECOND isValid() in that path reads an uninitialised
  stack QDateTime slot (sp+280) — not reproducible; only the cutoff's own
  validity is tested (documented in the source). vendor-only UNDEF 10 -> 2.
  - CORRECTION to add93/add94: I had written that the vendor FirstUse ctor
    creates no QPushButton/taskbar. Not established: the vendor's updateButtons
    matches the tree's call sequence (5 calls, back/next setText/setEnabled), so
    the vendor DOES have back/next. What the vendor ctor lacks is the tree's
    InputMethods construction (no InputMethods reference anywhere in the vendor
    binary) and the taskbar layout block. The remaining FirstUse ctor work is:
    (1) the Config default-writes block (~60 Config reads/writes: first-boot
    light/apm/backlight defaults, e.g. writeEntry(...,0x111), (...,0x4ccc),
    (...,0x1e)), (2) removing the InputMethods/taskBar layout (this also drops
    most of the 37 tree-only InputMethods DEFINED symbols), (3) the vendor's
    QTime::start/elapsed user (now resolved — see EEE).
- **EEE — DocumentList::relinkTimed (new, EXACT 0xb0, instruction-identical).**
  The vendor has an UNREFERENCED DocumentList member at 0x42b2c0: no direct
  jal, no GOT slot, no vtable/moc entry (its address appears only in its .pdr
  procedure descriptor). Body: QTime t; t.start(); DiffAppLnks(); odebug <<
  ... << t.elapsed(); reloadDocLnks(); odebug << ... << t.elapsed(). The
  elapsed() results are discarded because odebug (ondDebug no-op stream) still
  evaluates its operands. Name is a placeholder (vendor stripped).
  - Result: vendor-only UNDEF 2 -> 0 (the vendor-only UNDEF list is EMPTY now);
    vendor-only DEFINED 4 -> 3 (DiffAppLnks is referenced, so exported — the
    add68 rule in reverse). THE TRADE: the new caller changes gcc's code for
    DiffAppLnks: 0x1978 (exact before) -> 0x1868 (-272). Verified by
    temporarily restoring HEAD~1 (DiffAppLnks back to 0x1978) and by moving
    relinkTimed textually before DiffAppLnks (still 0x1868). The shift is a
    TU-level inline/cascade effect (the tree's DiffAppLnks drops a qWarning and an
    operator== call the vendor keeps). ACCEPTED: parity gains (imports, export,
    the exact helper) outweigh the -272 on a function that is itself still
    tree-smaller; documented here so it can be revisited.
- **OpieScreenSaver::save -3016 (re-analysed)**: call-sequence diff is
  312 == 312 calls with only a 3-block reorder; the 3 KB is non-call code.
  Instruction mix: vendor has beqz 206 / b 118 / li 275 / nop 1041; tree has
  beqz 10 / b 18 / li 119 / nop 652. The vendor expands each isRunning hit
  into explicit early returns (li v0,1 + b epilogue) with a stack flag
  (`sw v0,436(sp)` then `bnez flag -> return true`); the tree folds those
  into `anyRunning`-style boolean expressions. Reproducing it means
  rewriting the whole 17 KB chain as flat `if (...) return true;` statements
  — a deliberate rewrite, not started.
- **Sweep now (opie-vendor 0e565784e)**: FirstUse ctor -3960, save -3016,
  sigStopped -612, received +492, isRunning -460, execute -408,
  DiffAppLnks -272 (EEE trade), initEnvironment -264, xxExecute -252,
  timerEvent +224, exappExecute -144, cardMessage +112.
- **Counts now**: vDEF-only 3, tDEF-only 42, tUNDEF-only 69, vUNDEF-only 0.
  NEEDED identical. Build GREEN.
- **Open items after this session**: tree-only DEFINED 42 (mostly the 37
  InputMethods symbols — needs the FirstUse InputMethods removal above);
  tree-only UNDEF 69; OpieScreenSaver::save rewrite; the AppLauncher TU
  inline-drift cluster (isRunning/execute/received/timerEvent/sigStopped — all
  shifted by TU-level gcc inlining since ZZ/AAA; one source-level fix will not
  fix the cluster); the vendor's unidentified AppLauncher QCop/exec names.

### 27z-add97 CHECKPOINT: InputMethods dropped, FirstUse first-boot defaults (increments FFF + GGG, opie-vendor d33f6c0ad)
- **FFF — the vendor has NO InputMethods.** No InputMethods symbol, no
  "inputToggled" string, no TaskBar class in the vendor binary. The tree's
  FirstUse built one (taskbar input button + inputToggled -> calcMaxWindowRect).
  Removed: the FirstUse ctor's InputMethods creation/connect/layout (the two
  dialog buttons now take width()/2), the forward decl + member, the
  #include, and inputmethods.h/.cpp from server.pro (launcher Makefile
  regenerated by qmake; it is untracked). Also removed the ja/zh CJK font
  hack from the FirstUse ctor (vendor ctor never calls setFont).
  RESULT: tree-only DEFINED 42 -> 2; tree-only UNDEF 69 -> 5. Binary 783 KB ->
  722 KB.
  - Remaining tree-only DEFINED 2: QValueListPrivate<QString>::derefAndDelete
    (the AppLauncher::execute inline-budget export from BBB) and the anonymous
    `execAutoStart` (vendor's copy is exported under a mangled
    _GLOBAL__N__ZN11NMQPowerOff... name — a naming artifact; body size 0x54c
    matches).
  - Remaining tree-only UNDEF 5, all overload selections (not missing
    features): QPixmap::convertFromImage(QImage,int) (nmqshutdown; vendor uses
    the ColorMode form), QPixmap(QString,char*,int), QTextCodec::toUnicode(
    QArray), Config::readBoolEntry const (serverapp), QFile::at(int) (main).
- **GGG — FirstUse ctor first-boot defaults.** Reproduced the vendor's ~60
  Config default writes (decomp lines 106-228 and 365-696), with keys/values
  resolved from the vendor rodata (base 0x490000):
  - TurnonSetting/TYPE sentinel -100 -> Setting/{PICTURE, MUSIC = qpeDir() +
    GBK "内置一.gif" / "音效一.mp3"}, TYPE=1.
  - qpe: Volume/VolumePercent=60; Time/AMPM=0 and Time/MONDAY=1 (MONDAY lands
    in Time — vendor quirk); Date/Separator="/", ShortOrder/LongOrder=0x111,
    ClockApplet=0.
  - locale/Location/Timezone="America/New_York"; tts/config: Volume=0x4ccc,
    VoiceSpeed=5, VoiceTone=0, Language=1, Role=0; apm: Battery/Brightness=30,
    AC/Brightness=30.
  - `Config(name, 1)` in the vendor is the Domain User enum value (the
    bool overload is private — "Sharp ROM compatibility").
  - Ctor 0xe34 -> 0x22a8 (vendor 0x1f24): gap now +900 (was -4336).
- **CORRECTIONS (to add93/add94/add96 and the FFF/GGG commit reasoning):**
  - The vendor FirstUse ctor DOES NOT construct QPushButtons (no QPushButton
    ctor call in its body, and no vendor function calls the QPushButton ctor
    except ShutdownImpl/SyncDialog/MediumMount). The vendor's updateButtons IS
    instruction-identical to the tree's (checked: normalised diff empty), and
    the "<< Back" / "Next >>" / "Finish" literals are in the vendor (used by
    updateButtons at 0x45888c). Its `back`/`next` members are therefore never
    assigned in the vendor — either the vendor's back/next dialog path is inert,
    or it dereferences unset members. Not resolved; FFF kept the tree's button
    construction (it is the only construction in the tree).
  - The vendor's updateButtons callers: previousDialog, nextDialog,
    newQcopChannel, terminated.
- **tree-only DEFINED 2 / tree-only UNDEF 5 are now the whole remaining
  symbol-parity gap** (the five are overload choices, listed above).
- **Sweep now**: FirstUse ctor +900, save -3016, sigStopped -612, received +492,
  isRunning -460, execute -408, DiffAppLnks -272 (EEE trade), initEnvironment
  -264, xxExecute -252, timerEvent +224.
- **Counts**: vDEF-only 3, tDEF-only 2, tUNDEF-only 5, vUNDEF-only 0. NEEDED
  identical; build GREEN; bin/qpe 721781 B (vendor 640532).
- **Next**: OpieScreenSaver::save rewrite (-3016; vendor branch structure
  analysed in add95/96 — flat early-return chain with a stack flag); the
  AppLauncher TU inline-drift cluster; the five overload choices; the
  unidentified vendor FirstUse back/next path.

### 27z-add98 the import set matches; FirstUse defaults; overload fixes (increments GGG-HHH, opie-vendor 905ef6970)
- **GGG (FirstUse first-boot defaults, d33f6c0ad)**: ~60 Config writes from the
  vendor ctor, keys/values resolved from rodata; ctor 0xe34 -> 0x22a8
  (vendor 0x1f24, gap now +900).
- **HHH — tree-only UNDEF 5 -> 0 (905ef6970).** Overload choices, not missing
  features: nmqshutdown convertFromImage(img,0)->QPixmap::Auto;
  nmqusbmsgbox QPixmap(path,0,0)->QPixmap::Auto; launcher toUnicode(QCString)
  ->toUnicode(.data()) (const char* overload); serverapp readBoolEntry("X")
  ->readBoolEntry("X",FALSE) (non-const overload, same value);
  splashscreen file.at(0) on QFile -> QIODevice& dev.at(0) (the vendor's at(0)
  is a VIRTUAL call through the vtable, not a direct QFile::at import).
- **Counts**: vDEF-only 3, tDEF-only 2, tUNDEF-only 0, vUNDEF-only 0. The
  whole dynamic IMPORT set now matches the vendor.
- **Remaining DEFINED differences (symbol-level only)**:
  - tree-only: QValueListPrivate<QString>::derefAndDelete (BBB TU inline effect
    — AppLauncher::execute out-of-line call) and (anonymous)::execAutoStart
    (the vendor's copy is exported under a _GLOBAL__N__ZN11NMQPowerOff...
    mangled name; the body size 0x54c matches exactly).
  - vendor-only: LayoutManager::addDocked and LayoutManager::LayoutManager().
    The tree's LayoutManager is a file-scope static in serverinterface.cpp; the
    vendor exports its ctor and addDocked with no referencing DSO and no
    referencing code found by GOT/jal scan. Not resolved; export-only.
- **Next**: OpieScreenSaver::save rewrite (-3016); the FirstUse back/next
  question; the AppLauncher inline-drift cluster; the vendor's LayoutManager
  export mechanism.

### 27z-add99 CHECKPOINT: OpieScreenSaver::save flat chain, DiffAppLnks noinline (increments III, JJJ; opie-vendor d54c3c10e)
- **III — OpieScreenSaver::save**: the two 50-deep nested isRunning chains are
  now flat `if (al->isRunning("x")) return true;` sequences. This is the vendor
  shape (the decompile nests the continuation; the instruction stream is early
  returns). save 0x3718 -> 0x3730 (vendor 0x42e0): +24, accepted. The 3 KB
  residual is NOT the chain logic: the vendor stores each hit into a stack flag,
  runs the temporary QString destructor, and re-tests the flag before returning
  (beqz 206 / li 275 / b 118 vs the tree's 10 / 119 / 24). Destructor-placement
  codegen; no clean source lever found.
- **JJJ — DocumentList::DiffAppLnks 0x1868 -> 0x1978 EXACT** (instruction-
  identical modulo link constants). The EEE trade is resolved: with the
  relinkTimed caller present, gcc reshaped DiffAppLnks (dropped a qWarning and
  an operator== call). `__attribute__((noinline))` restores the vendor's
  out-of-line function. Lesson: when a new same-TU caller perturbs a callee,
  noinline on the callee is a cheap, faithful fix (the vendor kept it out of line).
- **Sigstopped drift (-612)**: the call-sequence diff is reordering in the
  exit-status / preload path, not a missing call. It shifted with the BBB
  timerEvent edit in the same TU (-148 -> -612) while the AppLauncher total
  improved (sum |delta| ~2800 -> ~2100). Not chased.
- **Counts**: vDEF-only 3, tDEF-only 2, tUNDEF-only 0, vUNDEF-only 0. NEEDED
  identical; build GREEN.
- **Sweep now**: FirstUse ctor +900, sigStopped -612, received +492, isRunning
  -460, execute -408, initEnvironment -264, xxExecute -252, timerEvent +224.
- **Open**: the AppLauncher cluster (isRunning/execute/received/sigStopped/
  xxExecute: inline-heuristic drift in one TU); the FirstUse back/next question
  (vendor never constructs the buttons but its updateButtons is identical to
  the tree's); LayoutManager export-only; execAutoStart naming; the
  derefAndDelete export (BBB). The FirstUse +900 is the tree's QString
  temporaries around the Config writes.

### 27z-add100 the last symbol-level questions closed as artifacts (no code change)
- **LayoutManager exports (vendor-only DEFINED: addDocked, LayoutManager::LayoutManager())**:
  the vendor exports both, but no GOT slot read, jal/bal, or data reference
  inside the vendor text calls them (their GOT slots 0x4d3178/0x4d35bc are
  prefilled and never read; the other byte matches are dynsym st_value entries
  and .pdr descriptors). The tree never instantiates LayoutManager (no
  file-scope or `new` use). Export-only residual; leave unexported.
- **execAutoStart naming (tree-only/vendor-only DEFINED)**: the bodies match
  (0x54c). The vendor's exported symbol is
  `_ZN35_GLOBAL__N__ZN15QCopKeyRegisterC2Ev13execAutoStartERK9QDateTime` — the
  gcc 4.1 anonymous-namespace mangling takes its context from the preceding
  QCopKeyRegister symbol in that TU. The tree's anonymous-namespace copy
  (serverapp.cpp:1437) mangles differently. Cosmetic; no source change.
- **Counts**: vDEF-only 3, tDEF-only 2, tUNDEF-only 0, vUNDEF-only 0 — the
  remaining DEFINED differences are these 5 names (2 export artifacts, 1
  naming artifact, 1 TU-inline derefAndDelete export, plus the 3 vendor-only
  LayoutManager names counted once).

### 27z-add101 parity audit: what is left and why it is codegen (no code change)
- **Whole-binary view**: .text vendor 0x6c030 (442416 B) vs tree 0x6d550
  (447312 B): +4.9 KB. .rodata 20136 vs 20096 B. Data/BSS offsets differ only
  because of layout (the `_gp`, `_end`, `_fdata` sweep entries are NOT code).
- **Import and symbol parity**: complete (tree-only UNDEF 0, vendor-only UNDEF 0;
  DEFINED 3/2 — the LayoutManager exports and the execAutoStart / derefAndDelete
  naming artifacts, add100).
- **Compiler-flag hypothesis REJECTED**: recompiling applauncher.cpp with -O2,
  -O2 -fno-inline-functions, and -O2 -finline-limit=1000 all give isRunning
  0x6c8 (vendor 0x894). -Os gives 0x138. The vendor's larger isRunning is not
  reproduced by any flag variant, so the gap is the translation unit's inline
  budget (the vendor's detach copies inlined, the tree's not), not the flags.
- **FirstUse base dtor (+48)**: call sequence identical (5 calls each); the
  difference is inline member-destruction code (QFont/QString/QPixmap member
  releases). No source lever found.
- **Calibrate::qcopReceive (-72)**: the vendor makes one default QString
  construction through an out-of-line makeSharedNull call and destroys the
  QDataStream before the hide(); the tree's inline QString default construction
  does not call makeSharedNull. Codegen-level.
- **Remaining parity wall**: ~70 functions with identical call sequences whose
  differences are inline-heuristic (QMap/QString copy placement, destructor
  placement, TU budget). Closing them requires restructuring code to the
  vendor's exact inline shape per function; those restructurings were tried
  earlier (add66/add95/add97) and several regressed the neighbouring functions.

### 27z-add102..103 parity pass: guard removals, dispatch shapes, a behaviour fix (increments KKK-TTT, opie-vendor 7e10e8a3d)
Method: per-function call-sequence diff (fnseq) + size; the vendor-larger
functions with an extra branch/call were checked against the decomp; tree-
larger functions were checked for null guards the vendor does not have.
- **KKK checkAlarmClock**: `if(!m_desktop)` guard removed; two setStatusIcon
  dispatch sites (4,0)/(4,1). 0x218 -> 0x238 EXACT (instr-identical modulo consts).
- **LLL RunningAppBar::applicationLaunched**: the leading latin1() call is the
  operand of a debug statement (odebug no-op, operand still evaluated). 0xe8 ->
  0x104 EXACT in SIZE. CORRECTION: NOT instruction-identical — register
  allocation and branch shape (bnez vs beqz) differ; the commit wording
  "instruction-identical" was too strong.
- **MMM ServerApplication::systemMessage**: setListenModel(int) is two call
  sites (m == 1 -> true, else false). 0x1760 EXACT; call sequence 159 == 159;
  normalised instruction diff EMPTY (instruction-identical).
- **NNN apmTimeout / ChargedDone byte flag**: s_np1100ChargedDone -> unsigned
  char (sb/lbu). Size unchanged (0x5cc vs 0x5e8, -28): register choice + compare
  form; no source lever found.
- **OOO FirstUse::nextDialog**: Config::write() after writeEntry("FirstUse",0).
  0x8dc EXACT in SIZE, 55 == 55 calls; instruction diff not empty (28 lines).
- **PPP Calibrate ctor**: unconditional access()+np1000_usbHidDetected() probes
  (no &&). Call sequence 52 == 52; 0xbd8 vendor, 0xb9c now (-60).
- **QQQ/RRR Launcher guards**: procBatteryValue, typeAdded, applicationStateChanged,
  applicationAdded, initStatusIcon, procTaskChanged — the vendor dereferences
  the desktop / RunningAppBar member and tail-calls the slot. Sizes: procBattery
  0x20 EXACT, typeAdded 0x20 EXACT, applicationStateChanged 0x38 EXACT,
  applicationAdded 0x20 EXACT, initStatusIcon 0x7bc EXACT, procTaskChanged
  0x66c (vendor 0x670, -4).
- **SSS NMQPowerOff::timeout**: the stop is guarded by isActive() (inline
  id >= 0) — the tree's comment described it but the code did not. 0xb8 EXACT.
- **TTT NMQShutDown::hide — BEHAVIOUR FIX**: the tree sent NP1000_shutdown(int)
  on EVERY hide with the countdown value; the vendor sends it only when m_done is
  set (cleared first) with the constant 1. 0x154 EXACT; 9 == 9 calls.
- **Corrections recorded**: (1) two commits described results as
  "instruction-identical" where only the size matched (LLL, OOO) — the size is
  exact, the instruction stream is not; (2) the launcher object-file timestamps
  were stale after calibrate edits; a clean launcher rebuild (rm .obj/*.o) was
  done and every measurement after it is from a clean build.
- **Tried and reverted**: a do-while rewrite of createGUI's desktop loop
  (0x584, worse than 0x590); a `C > 11` rewrite of apmTimeout's counter test (no change).
- **Remaining sweep (clean build)**: save -2992, FirstUse ctor +900 (QString
  temporaries), sigStopped -612, received +492, isRunning -460, execute -408,
  nextFile +280, initEnvironment -264 (ODevice/setenv block order; the vendor
  has the same blocks, order differs), xxExecute -252, timerEvent +224,
  exappExecute -144, cardMessage +112, usbChange +88, resetWifiStatus +80,
  Calibrate::qcopReceive -72, powerChange -68, setBacklight +40, initStatusIcon
  EXACT, FirstUse dtors +48 each (member dtor inline code; tree has taskBar).
- **Open question carried**: whether the vendor FirstUse has a taskBar (its ctor
  does not create one; updateButtons is identical to the tree's). Unresolved.

### 27z-add104 decomp-audit pass: behaviour fixes and exact sizes (increments UUU-YYY, opie-vendor 029fee094)
Method (repeatable): for each function with a size or call-sequence delta, read
the vendor decompile and the tree source side by side; check every constant,
every condition and every null guard against the decompile. Helper scripts:
scratchpad/fnseq.sh 'Demangled::name' (sizes + call-sequence diff),
scratchpad/seqdiff.py, scratchpad/counts.py.
- **UUU ChargeWidget::updateStatus — behaviour**: the idle threshold is 0x385 =
  901 s (tree 897). Size unchanged (0x28c vs 0x274).
- **VVV OpieScreenSaver::setBacklightInternal — behaviour + exact**: -1 and the
  forced-on -3 load the NORMAL brightness (this+0x58); the vendor never selects
  the light-sensor value here. 0x108 -> 0xec EXACT.
- **WWW OpieScreenSaver::setBacklight — behaviour + exact**: the group is always
  apm/Battery (no AC branch); Brightness default 20 (0x14); Contrast 127.
  0x7dc -> 0x7b4 EXACT.
- **XXX Launcher::resetWifiStatus — behaviour + exact**: the popen-failure path
  falls through to setStatusIcon(6,0) (the tree returned early); per-line
  temporaries instead of assignments into the function-scope s/t (the s/t pair
  stays: it is the entry shared-null refcount pair). 0x438 -> 0x3e8 EXACT.
- **YYY np1000_init_mount_usb_mmc**: `!(disk == "")` (operator==) and the vendor's
  temporary order for the mmc command: 0x744 -> 0x6d8 (vendor 0x6e0, -8).
- **Rejected (reverted)**: the vendor's conditional-set lookup (search, pick the
  set, search again) applied to RunningAppBar::applicationLaunched/Terminated —
  both grew (0x114 vs 0x104; 0xdc vs 0xc8). applicationLaunched is restored to its
  exact 0x104; applicationTerminated stays 0xbc (-12) with its extra vendor call
  (an unnamed internal '?' call in the vendor) unidentified.
- **Open, not resolved**: cardMessage (+112: a QDataStream/QString destruction
  order difference, 60 vs 62 calls), AppLauncher cluster (inline drift),
  FirstUse ctor +900, save -2992, initEnvironment -264 (block order), usbChange
  +88, Calibrate::qcopReceive -72 (one QString default-ctor placement),
  powerChange -68 (distributed reordering), FirstUse dtors +48.
- **Counts**: vDEF-only 3, tDEF-only 2, tUNDEF-only 0, vUNDEF-only 0.

### 27z-add105 behaviour audit: received, initEnvironment, powerChange, usbChange (opie-vendor f343821f4, 3b00299ea)
- **ZZZ AppLauncher::received — behaviour**: the raise(QString) heartbeat timer is
  always 2000 ms. The vendor's isRunning() bool is compared against -5000 and never
  matches. The tree's `RAISE_TIMEOUT_MS + alreadyRunning ? 2000 : 0` gave 2000 only
  through operator precedence. Now the constant 2000. Message dispatch matches the
  vendor (12 names, same order, same fallbacks).
- **initEnvironment — behaviour**: the QWS_DISPLAY rotation default is chosen by a
  NULL test on getenv(). A QWS_DISPLAY that is set to "" is kept. The tree used
  isEmpty() and overwrote it. 0x16c0 -> 0x16d0 (vendor 0x17c8, codegen residual).
- **ServerApplication::powerChange — reviewed, behaviour equivalent**: gates, poweroff
  and suspend dispatch, resume branch, simple and loop paths, rtc handling, flag bit 3,
  and all literal strings match the vendor rodata. Size residual is codegen.
- **ServerApplication::usbChange — reviewed at the string level**: CABLE-ADD/REMOVE,
  POWER-ADD/REMOVE, RO/RW tests, fuser/kill signals (9, 23, 25), killall lists, GBK
  prompt bytes match. Size residual (+88) is codegen; control flow not yet compared
  block by block.
- **Rejected earlier (add104)**: conditional-set lookup in RunningAppBar (grew both).
- **Still open**: applicationTerminated has one unnamed internal call in the vendor;
  cardMessage (60 vs 62 calls); FirstUse ctor (+900, QString temporaries and the
  back/next question); OpieScreenSaver::save (-2992); AppLauncher isRunning/execute/
  xxExecute/sigStopped drift; Calibrate::qcopReceive; makeVisible; ChargeWidget items.
- **Not runtime-verified**: all behaviour fixes are checked against the decompile and
  the build only. The qemu VM is not used.

### 27z-add106 first runtime differential test: boot splash crash (opie-vendor 1724a4bc1)
- Harness: the noah-virt product VM (mainline 7.3 kernel, vendor rootfs, `noah_debugsh`
  serial shell) run from copies under vm/virt (not committed). A/B boot in the same
  overlay: the VENDOR qpe boots clean (desktop, no fault); the TREE qpe segfaulted right
  after the keyboard line and showed "No Qt/Embedded server" afterwards.
- Found: SplashScreen::splash() created the progress.gif QImageDecoder into a local
  `decoder` that shadowed the DirectMovie member `decoder` (@0x14). frameDone() reads the
  member, which the ctor leaves uninitialized, so the child died on its first frame.
  Markers inside the child (after readBlock, before decode) located it.
- Fix: dm.decoder is used for the decoder throughout; the vendor's decoder leak kept.
- Result: the tree qpe boots to the desktop (show touch-mode widget) with no fault and no
  server errors. Static call-trace checks had NOT caught this; this is a behaviour bug.
- Method note: the child's crash was invisible to the static audit because the bug is in
  a shadowing local, not in any constant or call sequence.

### 27z-add107 syscall-trace differential test: vendor vs tree qpe (product VM, traced kernel)
- Kernel: a traced build of the product kernel (ftrace, FTRACE_SYSCALLS, TRACING,
  TRACEPOINTS, DYNAMIC_FTRACE, KPROBE_EVENTS enabled; the product config otherwise). The
  source is `git archive HEAD` of ~/qemu-virt/linux (read only); built out of tree in
  vm/virt/kernel/build. No ptrace/strace in the guest (product config has no PTRACE).
- Setup: /etc/runOpie prelude in the guest overlay mounts tracefs, sets the buffer to
  32 MB, enables syscalls/*, and writes the trace to the UsrDisk. Both runs: same
  overlay, same kernel, same rootfs; only /opt/QtPalmtop/bin/qpe differs.
- Result: the qpe syscall trace from the boot to the desktop is IDENTICAL between the
  vendor and tree binaries: 33,472 entries, including syscall names, arguments and
  return values, after stripping timestamps and PIDs. (Opened paths: 707 each, same
  order.) With the timing-dependent calls removed: 15,976 entries, identical.
- Tool: np1501/scripts/qpe-trace-compare.py (ftrace text in, identical or the differing
  blocks out).
- Scope and limits: this covers the boot path only. Behaviour driven by QCop messages,
  dialogs, and timers after the desktop is up is not yet covered. Syscall identity
  does not prove identical user-space logic (a difference that does no syscall, such as
  a wrong constant in a computation, would not show). The splash fix (1724a4bc1) is
  verified by the absence of the fault and by identical boot syscalls after it.

### 27z-add108 QCop-driven differential test: setBacklight(int) (vendor vs tree)
- Harness: scripts/qcop-harness (qcopsend, SCN.SH, run-scn.sh). A test-only sender
  links the vendor libqpe/libqte and sends QCop messages to the running server; the
  scenario brackets the sends with ftrace markers and saves the trace.
- Scenario: QPE/System setBacklight(int) with -3 (forced on), then -1 (reset path).
- Result: the `/dev/jz-pw` opens and ioctls in the window (70 entries, with arguments)
  are IDENTICAL between the vendor and tree qpe. The tree's setBacklightInternal fix
  (VVV: normal brightness, no sensor select) produces the same device sequence as the
  vendor in this scenario.
- Caveat 1: the window also shows a 2-second timer that reads /proc/jz/mmc and
  /proc/mounts in both runs. Its phase relative to the window differs by run, so the
  first raw diff was one timer block; after normalising the pointer values, that block
  is the only difference.
- Caveat 2: pointer values differ between runs (sockets, stacks); normalise hex
  addresses (>= 6 digits) before comparing.
- Scope: two messages, one scenario. The other QCop-driven functions (WWW
  setBacklight defaults, the NMQShutDown expiry, resetWifiStatus) need their own scenarios.

### 27z-add109 first scenario unit test: setBacklight(int) (tests/qpe-scenarios)
- test_setbacklight.py compares the backlight-device syscalls of a scenario run (qpe
  /dev/jz-pw opens and ioctls, with arguments, pointers normalised) against a reference
  recorded from the vendor qpe (expected/setbacklight-jz-pw.txt, 70 lines).
- Tree build (1724a4bc1 binary): PASS. Vendor reference re-checked: PASS.
- Scope: two messages (-3, -1). Other QCop-driven functions need their own scenario.
- Identical binaries: not a compiler randomness problem (the compilers are
  deterministic). The gap is that the source is reconstructed, so the code generation
  of each function differs. Behaviour and per-function code are the achievable targets.

### 27z-add110 scenario runs: resetWifiStatus and idle battery polling (vendor vs tree)
- SCN2.SH sends QPE/System resetWifiStatus() (the message is on QPE/System, not
  QPE/Launcher); the popen fork and the "#result" output appear in both runs. The
  popen itself matches (one fork per run; the noah_net script runs in both).
- Timer-driven activity differs. Over an idle 30 s window with no message (SCN3.SH):
  - tree: battery-read bursts (5 x /dev/jz-pw opens) at 12.5, 22.5, 32.5 s, each with
    a second burst 0.3 s later. A 10 s cycle.
  - vendor: the same 10 s cycle, PLUS single bursts at 17.4, 27.4, 37.4 s, offset 5 s
    from the 10 s cycle. The tree never makes these reads.
  - Verdict: a real behaviour difference in periodic battery polling, not timing noise
    (same windows, same binaries otherwise, repeated over several periods).
- Root cause: not yet located. Checked and ruled out as the source: BatteryMeter (10 s
  + 1 s udc, same in both), apm checkinterval (config has no key, default 10 s in both).
  Candidates still open: screensaver light-sensor interval, rotate applet timer, ChargeWidget
  (runs only while charging), suspendmonitor.
- Next: find the vendor timer with the 5 s period (decompile xrefs to readStatus), then
  compare the tree's matching code.

### 27z-add111 subagent logic audit; battery-poll root cause and fixes (opie-vendor, see git log)
- Four read-only audits (serverapp; launcher and applauncher; device and screensaver;
  dialog and shutdown) ran against the vendor decompile.
- Root cause of the idle battery reads: ServerApplication::reloadPowerWarnSettings,
  checkinterval default. Vendor 5000 ms (@0x466364, readNumEntry(..., 5000)); tree had
  10000. The 5-s apmTimeout reads are the single bursts seen in the idle traces.
  Verified: the tree's idle jz-pw burst times now match the vendor's.
- Pointercal: the vendor checks /mnt/ProgFS/QtPalmtop/Settings/pointercal (rodata
  literal at 0x48de2c, verified); the tree had /etc/pointercal in initApplication and
  FirstUse::FirstUse. Fixed both.
- Correction: cleanup is inlined into initApplication; 0x4671D8 is np1300_mount_check.
- Open, not fixed: FirstUse::message TZ handling (vendor unsets TZ on an empty string;
  the null-pointer branch needs a decompile read before changing the tree); the
  FirstUse back/next button question (the constructor creates none, but updateButtons
  uses slots +0xcc/+0xf0 with no visible writer); opie-login/main.cpp:321 has the same
  /etc/pointercal path (not in this audit's scope).

### 27z-add112 launcher audit triage (opie-vendor 92e1be979)
- FIXED: AppLauncher execute/xxExecute/exappExecute sent QPE/System busy() (unnamed);
  the vendor sends busy(QString) with args[0] (nine sites). Launcher::procTaskChanged now
  guards m_desktop as the vendor does. Build green; NOT runtime-verified.
- NOT CHANGED (equivalent in practice): Launcher::systemMessage busy/allNotBusy/
  desktopBgChanged and Launcher::makeVisible keep their m_desktop guards. The Launcher
  constructor loops until newDesktop() returns, so m_desktop is non-null for every call
  after construction; the vendor's unguarded calls cannot fault in practice.
- OPEN: systemMessage nmExecuteAppByFileName gate (vendor lw_sysmsg.c:242 also requires
  a non-zero length; lw_sysmsg.c:263 tests an unassigned local_40): needs a manual decompile
  check. AppLauncher docParam gate (tree !isEmpty vs vendor pointer test; callers pass
  QString::null, so probably no effect).
- Verified by read-only subagent audits, not yet by this round's own checks: resetWifiStatus,
  procWifiTimeout, wifiWillStop, cardMessage, initStatusIcon, procStatusIconClicked,
  createGUI, AppLauncher received/isRunning/sigStopped.

### 27z-add113 device and screensaver audit (opie-vendor 71a782252)
- FIXED: getNp1000BattryPower (libqpe; tree library/power.cpp) — the strikes>=5 branch
  reports charging only when strikes == 5 (vendor disassembly 0xe8a18-0xe8a50). The tree
  compared with 0. Syntax-checked only; takes effect when the tree's libqpe is built.
- Checked and matching: readStatus, getStatus (5 reads, qsort, sums, bands, priming,
  udc INSERT), setBacklight (keys, defaults, steps), setBacklightInternal, screensaver
  timerEvent, save (100 isRunning names, level 0/1 lists), BatteryMeter timerEvent and
  onlineTimeout, updateBatteryIcon, ChargeWidget::updateStatus.
- Light-sensor timer (LS_Interval default 2000 ms) does not read the battery: the 5-second
  battery reads come from ServerApplication::apmTimeout (fixed in add111).
- Not verified: the save /dev/dsp probe, the usb-dialog flags and the level-2 gates.
- Multi-read note: each readStatus is five /dev/jz-pw opens, so one apm tick is five opens.

### 27z-add114 replacing vendor libraries with tree builds: libqpe
- Built the tree's libqpe.so.1.5.0 (MIPS, same toolchain; includes the add113 battery fix).
- Exports: 2109 vendor vs 2112 tree. The only difference is an internal resource helper
  (qembed_findImage, from the generated resource file) that the tree build exports. No
  vendor export is missing; the NEEDED list is identical.
- Image np1501-rootfs-treelib.img = custom qpe + tree libqpe. Desktop boots, no fault;
  idle battery bursts at 12.2/17.2/22.2... (same pattern as the vendor).
- Tool: scripts/swap-image.sh <base> <out> <host>:<image-path>... builds such images with
  debugfs (no mount); the replaced file's bytes were checked against the built library.
- Next: other vendor libraries, one at a time, each with an export comparison and a boot run.

### 27z-add115 replacing libopiecore2 with the tree build: regression found
- The tree's libopiecore2.so.1.9.3 (built from libopie2/opiecore) exports the same 851 symbols
  as the vendor's, with the same NEEDED list. 842 symbols are shared; 11 differ in size
  (largest: ODevice::ODevice 1528 vs 1556 bytes; OGlobalSettings::debugMode 488 vs 508;
  GenuineIntel::init 560 vs 572; OProcess dtors +8/+8; QMap<QString,QStringList>::operator[]
  2376 vs 2368).
- Image np1501-rootfs-treecore.img (treelib + tree libopiecore2) crashes at boot, before the
  desktop: "QPE Server process got SIGNAL 11", invalid read at 0x103b, epc in libc, ra in
  libqte. The desktop never comes up. Kernel panic follows.
- The treelib image (tree libqpe + tree qpe) still boots and is the last good image.
- Suspect: ODevice::ODevice (libopie2/opiecore/device/odevice.cpp). Its distribution-probe
  loop and table, or the ODeviceData layout, differ from the vendor build. Not yet decompiled
  against the vendor's version.
- Next: decompile the vendor ODevice ctor and the GenuineIntel::init path; compare the
  distribution table and the loop bounds; then retry the image.

### 27z-add116 libopiecore2 regression fixed: ODevice distribution loop bound
- Cause: ODevice::ODevice looped `i < sizeof distributions` (bytes, not the four table
  entries). Found by comparing the vendor and tree ODevice constructors' disassembly: the
  vendor's bound is the immediate 4, the tree's 48. Garbage entries reached QFile::exists.
- Fixed in libopie2 (element count). The treecore image (tree libqpe, tree qpe, tree
  libopiecore2) now boots to the desktop with no fault; idle battery reads match the vendor.

### 27z-add117 libopiemm2 and libopiepim2 replaced with tree builds
- libopiemm2: exports and NEEDED identical to the vendor's. Image treemm boots; idle
  battery pattern matches.
- libopiepim2: 1252 exports on both sides. The 22 names that differ are file-local symbols
  from anonymous namespaces whose hash suffix differs; the names are otherwise identical.
  NEEDED identical. Image treepim boots; idle battery pattern matches.
- Image chain (each adds one replacement): treelib -> treecore -> treemm -> treepim. The
  last image has the tree qpe, libqpe, libopiecore2, libopiemm2 and libopiepim2.
- Still vendor-only: libnmdesktopbase (no source), libnm, libnmturnon, librecorder,
  libmadplayer, libfreetype/libqte (libqte has tree source in qt-2.3.10 but is not built yet).

### 27z-add118 libqte replaced; full tree-library image compared with the vendor's idle run
- libqte: the tree build (/home/zhiyb/noah-re/qt-2.3.10/lib/libqte.so.2.3.10) has the same
  size, exports (12201) and NEEDED list as the vendor's; bytes differ. Image treeqte boots,
  no fault; idle battery pattern matches.
- treeqte (tree qpe, libqpe, libopiecore2, libopiemm2, libopiepim2, libqte) vs the vendor's
  30 s idle window: the open() calls match exactly per path (45 jz-pw, 39 udc, 15 mounts,
  15 mmc) and so do the getppid counts. The mmap/munmap and fd-9 read counts differ by about
  6-8 over the window, in the same bursts; the windows start about a second apart, so this
  is alignment, not a behaviour difference.
- Replaceable from source: now all of them (qpe, libqpe, libopiecore2, libopiemm2,
  libopiepim2, libqte). Still vendor-only with no source in the tree: libnmdesktopbase,
  libnm, libnmturnon, librecorder, libmadplayer; libfreetype has a 2.10.0 source tree, but the
  vendor's is a different version, so swapping it changes the ABI and is not a like-for-like swap.

### 27z-add119 audit fix pass: the libqpe §2c items (opie-vendor 6dac144eb)
The 2026-12-15 audit (audit/2026-12-15/qt-opie.md §2c) left four libqpe items parked as
"source-form, behaviour likely equal". All four were decoded in the vendor disassembly
first; **two turned out to be REAL behaviour diffs**:

1. **AppLnk::pixmap(int,int)** (vendor 0xb7bc8, was −36 B "parked codegen"). The vendor
   default-constructs `QImage unscaledIcon;` (QImage() is out-of-line — init() allocates a
   QImageData with bits=0), guards the assign with `if (unscaledIcon.isNull())` (always true
   after the default ctor, but the compiler cannot see into the external ctor, so the branch
   stays: 0xb7c6c), then `unscaledIcon = Resource::loadImage(mIconFile)` (QImage::operator=
   @0xb7fa0). Its else branch is NOT upstream's two-line scale-both-slots: it gates on
   `size == smallSize` → mPixmaps[0] scaled smallSize×smallSize (0xb80b8, key=0, reloads the
   global), else mPixmaps[1] scaled by the **literals 78×63** (0xb7cc4 `li a2,78` / 0xb7cc8
   `li a3,63`) — bigSize is never read inside the function (bigPixmap() passes it as the
   `size` argument only; both arms tail-merge into the shared convertFromImage+return block
   at 0xb7ccc). Also: the vendor .data initializers are **smallSize=18 / bigSize=63** — pinned
   by the setSmallIconSize @0xb3070 / setBigIconSize @0xb30a8 stores (0x1cb8b4 / 0x1cb8b8) —
   not upstream's 14/32, so every lazily-scaled icon differs on the NP1000. After the
   rewrite: **1316 B = vendor exact, callee multiset identical, ordered 39-call sequence
   identical** (QImage()×1 + QImage::operator=×1 replace the inline copy-ctor; the gate
   removes the 4th convertFromImage site).
2. **AlarmServer save path** (vendor helper 0xdbef8, 752 B, file-local, before initialize).
   The vendor's `saveState` (call @0xdc60c) and `AlarmServer::initialize` (call @0xdc260, via
   `lw t9,[got 0x1cc784]=0xe0000` + `addiu t9,t9,-16648` + `jalr t9`) call a **static copy of
   the Global::applicationFileName logic rooted at `$HOME/Settings/`** — the exported
   Global::applicationFileName (vendor 0x40780) still uses "/Applications/" and is NOT called
   from this TU at all. We called the exported one: alarms would persist to the wrong
   directory and miss vendor-firmware save files. QDir::mkdir's 2nd arg is acceptAbsPath
   (default TRUE — the vendor's `li a2,1` matches the 1-arg call; the audit's "/Applications/
   + recurse" guess was wrong on both counts). Added `static QString settingsFileName()` to
   alarmserver.cpp (same body as global.cpp's applicationFileName, directory swapped); both
   call sites switched. Verified: initialize **932 B = vendor exact**, profile identical
   (modulo the phantom sharedNull stub pair), the helper call uses the same
   lw-t9+addiu+jalr local-call mechanism (our linker emits the identical pattern — helper at
   0xdb878, 752 B, immediately before initialize, exactly like the vendor), helper callee
   multiset identical, "/Settings/" string confirmed in .rodata, saveState window identical.
3. **getDesktopBackgroupMode/Pixmap const bindings** (the setFileTypeToApp class, 1dcf59b25):
   dropped the explicit `-1`/`FALSE` defaults so the 1-arg calls bind the CONST
   readNumEntry/readBoolEntry overloads (const carries the defaults, non-const "For
   compatibility" does not; const impls are thin wrappers, config.cpp:1029-1032 — behavior
   identical). Per-function callee check: vendor getDesktopMode→NON-const readNumEntry,
   getDesktopBackgroupMode→CONST, getDesktopBackgroupPixmap→CONST readBoolEntry + CONST
   readEntryDirect — ours now matches per function (the two mode functions are NOT symmetric
   in the vendor, only the GOT-slot immediate differs; the old "byte-identical" comment in
   global.cpp was wrong and is corrected). Sizes unchanged (476/772/476).
4. **QPEDecoration::paint** (vendor 0x81a74): npbg/npbgpm/npp are FUNCTION-scope locals —
   ~QPainter/~QPixmap/~QImage run at function end (0x8226c/0x82284/0x8229c, after
   ~QRegion(oldClip) 0x82254, before ~QPalette 0x822f8) and drawPixmap (0x81ed0) runs before
   them; the path is built with the const-char* operator+ overload (qpeDir → QString copy →
   fromLatin1 → +=, 0x81bd4-0x81c0c — qstring.h:774 `QString tmp(s1); tmp +=
   QString::fromLatin1(s2); return tmp;`) with the concat temp destroyed right after the
   QImage ctor (0x81cb4/0x81cfc). Removed the {} wrappers, inlined the concat as a QImage-ctor
   argument, replaced the stale FIRST DRAFT comment. The call sequence now matches the vendor
   line-for-line through the whole destructor cluster. Residual +32 B (was +48) = codegen:
   our else-branch cold block (0x82ab0) runs its own brush jalr + reloads the operator= t9
   before tail-jumping the shared operator= call, where the vendor's else stub is three
   instructions (`lw t9,brush; move a0,s0; b 0x82030; li a1,10`) sharing the whole sequence —
   one extra lw pair per else pass, behaviour identical. (My callsite scanner initially
   mislabelled vtable `jalr`s (t9 from `lw t9,72(v0)`) with the last GOT name — the "extra
   QBrush::operator=" was an ExtraO button vtable call; the real delta is the t9-reload pair.)

Rebuild + overall health: libqpe.so.1.5.0 1,924,308 B; **v-only 0 / l-only 1** (the
pre-existing `_GLOBAL__N_resource.cpp...qembed_findImage` quirk) **/ size-diff 48 (was 56) /
same 1851**; NEEDED identical to the vendor; no new exports (settingsFileName is static).
Build recipe unchanged: `make PLATFORM=x86-linux QTDIR=... OPIEDIR=...` in library/
(incremental — .obj/x86-linux/).

### 27z-add120 libqpe string/call sweep (opie-vendor bbd0b9c79, 2026-12-18)

`scripts/strsweep.py` on libqpe.so.1.5.0 found six differences that size-diff had missed:
- setDesktopBackgroupPixmap: `QPEApplication::qpeDir()` + the file name (the file-local
  qpeDir() has no trailing '/'), saved as "PNG".
- getDesktopBackgroupMode reads [DeskTopBackground] LayoutMode.
- deviceTab scans /proc/mounts.
- applyStyle defaults to libtheme.so / libbluestorm.so.
- **QPEManager::drawTitle** returns on a null widget and on a null top-level extra. The
  "drawTitle −48" parked as codegen above (line ~1720) was these missing null guards.
- Audit 2c.3: drawArea uses `QString("...")` and an inner-scope QFontMetrics.

Five functions are identical. drawArea has the same calls and strings, with 141 lines of
stack-slot residue. Imports and NEEDED are identical; exports differ only by the
qembed_findImage quirk.

### 27z-add121 bin/qpe string/call sweep (opie-vendor 8800b6ed0, 2026-12-18)

First class-level pass over bin/qpe (audit item "bin/qpe class audit").
- **FirstUse**: the vendor creates no task bar and no back/next buttons, and does not delete
  taskBar. There is one more word before `back` (back/next/taskBar at +204/+208/+240). The
  buttons stay uninitialised, as in the vendor. loadPixmaps uses np1000/system/calibrate.
  The TurnonSetting Config is function-scoped and the locale Config scoped. Every FirstUse
  function is identical except the ctor (stack slots, 7980 vs 7972 B) and moc
  staticMetaObject.
- DocumentList ctor: `startInitialScan()` is called directly, not after a 10 ms singleShot.
- NMQUSBMsgBox::show/hide: QDialog's, not QWidget's.
- ChargeWidget::updateStatus: the reboot message has 10 trailing '#', not 11.
- **Calibrate::paintEvent**: `QFont f = p.font()`. The add72 note (line ~8290, "an
  UNINITIALIZED stack QFont") is wrong: the copy source is QPainter::cfont.
- Same behaviour, vendor form: `!(type() == "Folder")`, `QCopChannel::send(ch, msg)`,
  `rtcBuf[30] = { 0 }` (inline zeroing, no memset), and SIGNAL/SLOT spelling.
- Left (known): the QValueList<QString>::detach import (inlined in our nextFile), the QMap
  detach placement in AppLauncher, the LayoutManager exports and the execAutoStart
  anonymous-namespace name.

### 27z-add122 bin/qpe per-function fdiff table (opie-vendor a5b493172, 2026-12-18)

Method: `fdiff.sh` over all 672 functions common to both bin/qpe builds, the member-offset
shift heuristic, then `scripts/refdiff.sh` (ordered and multiset GOT/string references)
on every function that still differed. Result: 567 of 672 identical (was 551).
Evidence level: disassembly. GUI code was not run.

Layout bugs:
- ServerInterface vtable: aboutToAddBegin/End come before documentAdded/documentRemoved
  (Launcher's ServerInterface sub-vtable; `scripts/vtdump.py`). DocumentList called the
  wrong slots through d->serverGui.
- Launcher: no m_wifiFlag. The vendor's this+0xc4 reads are m_taskDict.count() (QGDict
  numItems at dict+16). The old member was never set, so procWifiTimeout and
  procTaskChanged tested a constant 0. The ctor zeroes only m_desktop.
- ChargeWidget: the "QTimer::isActive() is not available" helper read QTimer+24 decimal;
  the id is at +0x24, and isActive() is inline (qtimer.h:79). The ctor's WFlags constant
  is WRepaintNoErase (0x00800000, `lui 0x80`), not a "vendor-only 0x80000000 bit".

Behaviour bugs:
- Launcher::clockMessage: `QCopEnvelope(...) << -1;` is a temporary, so the message goes
  out before setStatusIcon/resetQpeLaunchTime (ours sent it at scope exit).
- Server::desktopMessage: the showTaskBar() envelope is a temporary, sent before
  activate(). The old comment said it "sends nothing"; ~QCopEnvelope is the send.
- initEnvironment: `if (env.isEmpty())`. The add104 note read `[3]==0` as a NULL
  getenv(); +12 is QStringData::len. An empty QWS_DISPLAY is overridden.
- Launcher::eventFilter: no null check on activeWindow(). systemMessage: no m_desktop
  null checks in busy()/allNotBusy()/desktopBgChanged(); nmExecuteAppByFileName tests
  `!val.isNull() && !val.isEmpty()` and formats `QString("%1######%2").arg(lnk.exec())
  .arg(app)` (sp+216 = AppLnk+40 = mExec; was tr() and .arg(val)).
- Launcher::createIMEGUI: dlsym runs only on the call that dlopens. A second call uses
  `entry` uninitialised (the vendor jumps through t9 = createIMEGUI itself). Reproduced.
- usbChange: `if (ssfdc1) cmd = "kill -25 ..."` assigns (drops the leading " ").
- apmTimeout/powerChange read the USB dialog pointers through qApp.

Source-form clues worth reusing:
- strcmp(literal, msg) means `"lit" == msg` (operator==(const char*, const QCString&)).
- `X(...).findExec(a) ? X().findExec(a) : Y().findExec(a)` shows as findExec twice.
- A destructor right after its last use means a temporary, not a named local.
- `qpeDir() + "lit"` (copy, fromLatin1, +=) vs `qpeDir() + QString::fromLatin1(...)`
  (fromLatin1 first, then copy).

Left as codegen (multiset-equal, order or regalloc only): OpieScreenSaver::save,
powerChange, usbChange (the compiler duplicates `cmd = " "`), initEnvironment theme
block layout, createIMEGUI layout, Calibrate ctor, FirstUse ctor (stack slots).
Template inlining, not source: QMap<int,QString>/QMap<QString,int> detach in
AppLauncher::received/timerEvent/pidForName, QValueList<QString>::detach in nextFile,
the extra node delete in QCopBridgePI::process.

### 27z-add123 immediate-argument sweep over bin/qpe and libqpe (opie-vendor 1f525f293, 2026-12-18)

`scripts/refdiff.sh -i` over the 672 bin/qpe and 1899 libqpe common functions. Behaviour
fixes (disassembly evidence only):
- `core/launcher/nm/nmmessagedialog.h` was a placeholder with sizeof 168. The vendor
  allocates 184 (`li a0,184` in usbChange), the size of the real libnm class (d at +168,
  the OK and cancel key lists, m_keyHandled). The libnm constructor wrote 16 bytes past our
  allocation. The header now forwards to noah-libs/libnm/nmmessagedialog.h. The
  NMDesktopBase and NMTurnonDisplay placeholders were checked: plugin-created and
  singleton respectively, with matching vtable order and member offset.
- rereadVolumes: TouchSound, KeySound and AlarmSound default to TRUE.
- NMQShutDown label: AlignCenter (0x24). The code passed AlignTop|AlignHCenter (12),
  although its own comment said 0x24.
- DirectMovie m_rect = QRect() (x2 = y2 = -1), not QRect(0,0,-1,-1).
- AppLnk::setIcon and AppLnkSet::typeBigPixmap: big icon at the literal 78x63.
Remaining -i differences are codegen: `new` sizes from template inlining, constants
kept in registers, qt_check_pointer __LINE__ values, and QPEDecoration::region's
GetButtonWidth constant reuse (its metric() calls match one for one).

### 27z-add124 noah-virt runtime test: libqpe custom title buttons, delay-slot misreads (opie-vendor cb5e09d72..543e1d4a3, 2026-12-19)

Rebuilt the product VM from the latest qemu-virt commits (QEMU 8c4b4fd9fd,
kernel 3716dac62bfc, initramfs from the kernel repo's init.c) and ran the
tree stack (qpe, libqpe, libqte, libopiecore2/mm2/pim2, VLE, rmanager,
SciCal) against the vendor images, comparing VNC screenshots.

- Desktop and VLE start screen: pixel-identical to the vendor's.
- VLE "create new experiment": fixed in VLE (notes 16 §105).
- With the tree libqpe, VLE's title bar lacked its custom buttons (the
  文件 编辑 程序 menu and five tool icons). Swapping one component at a time
  pinned it on libqpe; no earlier tree libqpe drew them either.

Cause: `QPEDecoration::np1000PaintButton` passed `(int)nm + 1` as the width
to `NMTitleButtonsInterface::drawButton`, so every image was centred about
2^31 px off-screen. The vendor passes `brect.width()`: `subu v1,s6,s1` is in
the delay slot of the `bnez` at 0x8439c and +1 follows at 0x84564. The old
decode missed the delay slot and took v1 to still hold nm. The error
survived because these paths were thought dead: the `np1000_titleButtons`
helper's inherits() strings were read as "corrupted .rodata". They are the
tail-merged "NMQWidget" @0x1801E0, "NMQDialog", "NMQMessageBox" and
"NMQMainWindow", so the helper works and every NMTBI path is live.
np1000PaintButton: 135 -> 29 diff lines.

A search for other "uninitialized / stale register" claims found:
- `Global::setFileTypeToApp` (behaviour fix): `tp = &*it` is computed in the
  delay slot of the `beqz` on b (0x42530), so it is set on both branches.
  Ours dereferenced an uninitialized pointer when b was false. 166 -> 83.
- Comment-only misreads (code already right): the ExtraOK
  `WState_Reserved1` mask (its lui is in a beqz delay slot, not stale);
  setDefaultBlueStormStyle's "corrupted" key (it is "DesktopTabBlueValue"
  @0x15D524); FirstUse's "uninitialised sp+280" (the cutoff's QTime; QDate
  has a vtable here, so it is 8 bytes).
- Confirmed genuine vendor quirks: createIMEGUI's `jalr t9` with t9 unset
  on the already-loaded path, udcInserted's strstr after a failed fopen,
  Np1000_mmc_fat_check's missing return, VLE's vlasin2 (above 0.78,
  unreachable) and CTextTable::verticalBreak's ignored return.

Lesson: a value that seems to come from nowhere is usually written in a
branch delay slot, and a "corrupted" string pointer is usually a
tail-merged literal.

**Verification (runtime).** With the full tree stack, VLE's editor screen,
its 文件 and 程序 menus and a tool-icon press are pixel-identical to the
vendor's (7 screenshots). Still large in the fdiff tables but behaving the
same in these paths: QPEDecoration::region (2601 lines), QPEManager::
eventFilter (201), paint (116).

Harness note (same day): the rebuilt QEMU's noah-virt machine takes
`-machine model=` and defaults to np1500, a 320x480 panel. The NP1501 image
lays out at 320x240, so in the first screenshots the lower half was
framebuffer area outside the screen (stale pixels; e.g. the VLE welcome
background without its buttons), and taps needed y x 2. vm/virt/run-virt.sh
now passes `model=${MODEL:-np1501}`. Re-run at 320x240 with 1:1 taps: VLE
welcome screen, editor, both menus and an icon press are pixel-identical,
vendor vs full tree stack (7/7).

Harness note 2 (same day): launch apps by hand with HOME=/, as the VM init
(and the vendor boot chain) does for qpe. With HOME=/root, Config("qpe")
reads the missing /root/Settings/qpe.conf, so OThemeStyle falls back to an
all-black palette (base and background #000000, text #ffffff; measured with
a test program in the guest). That made VLE's recent-projects QListView and
its menus black. With HOME=/ the palette is bluestorm's (base #f3f5f7), and
the re-run is again pixel-identical, vendor vs tree (7/7).

### 27z-add125 QPEDecoration::region: ExtraL..O interval widths (opie-vendor 33883cdba, 2026-12-19)

With the NMTBI paths known to be live (add124), region's custom-button
bodies were re-checked operand by operand against the vendor (jump table
@0x1809B8, gp 0x1D4730; ExtraA 0x85DE0, ExtraC 0x86A80, ExtraO 0x86760,
ExtraOK 0x868DC).

- Behaviour fix: body k computes x1 = x - closeWidth - Σ(i<k) extraW[i] -
  Σ(i≤k) interval[i] over all fifteen interval widths. The ExtraL..ExtraO
  intervals live in s7/s8/s2/s1 and are subtracted by the ExtraL..ExtraO
  bodies (ExtraO ends `subu s7; subu s8; subu s2; subu s1`). They had been
  noted as "never read", and our sum stopped at interval[10], so ExtraL..O
  buttons were placed too far right whenever a widget set those intervals.
  rawW now has 15 entries; ExtraO's clamp is blez (<= 0, same result).
- Codegen shape:
  - every body uses upstream's named `QRect r(...); region = r;`; the vendor
    shares one QRect slot (sp+332) and has a 552-byte frame (ours was 856
    with QRegion(QRect(...)) temporaries; now 552)
  - ExtraOK is the vanilla Minimize body with okWidth (corrected 2026-12-23,
    add142; this said closeWidth): r built first,
    then `if (r.left() > rect.left() + titleHeight) region = r;`
  - the Extra sums use constant indices (the vendor bodies are straight-line,
    and grow by about 4 instructions per k)
- Result: 12664 -> 13692 bytes (vendor 13592), fdiff 3536 -> 2816 lines;
  per-body subtraction operand order is identical to the vendor's. The rest
  is regalloc, stack-slot order and tail duplication (the vendor duplicates
  the interval clamp cascade on the negative paths: 28 vs 24 vptr+24 call
  sites).

**Verification.** Disassembly for the ExtraL..O arithmetic (VLE has eight
custom buttons, so no runtime path reaches ExtraL..O). Runtime for no
regression: VLE welcome, create-new, 编辑 menu open/close, icon and
icon-boundary taps, and the ? button (opens the help window): 10/10
screenshots pixel-identical, vendor vs full tree stack.

### 27z-add126 QPEDecoration::paint titleWidth gate; eventFilter shape (opie-vendor 834e3c75d, 2026-12-19)

- paint, behaviour fix: the vendor calls the virtual getTitleWidth() but
  ignores the result (no compare follows; 0x81b3c). The vanilla
  `if (titleWidth > 0)` around the title brush/pen/noah font/drawArea
  (TitleText) block is gone, so the caption is always drawn. Ours skipped
  it when width < 4*titleHeight+4 (getTitleWidth = width - 4*th - 4).
- paint, shape: `rect` and `tbr` are built after drawPixmap (the vendor
  reads crect at 76/84(widget) late); drawPixmap's y is
  widget->rect().top() - titleHeight. Size 2864 -> 2860 (equal); fdiff
  195 -> 58 lines (the commit message says 34; that was the
  normalised count). Rest: regalloc, crect base register, and the
  brush(Background) call tail-duplicated into the else arm.
- eventFilter, shape only (call multiset already equal):
  - Minimize release: `QCString channel = ("QPE/Application/" +
    appName).latin1(); QCopEnvelope(channel, "hide()");` The concat
    temporary dies right after channel; the envelope and its "hide()"
    QCString are one full-expression temporary (destroyed envelope,
    "hide()", channel, appName).
  - The release-path QPoint p has its own scope: the vendor shares one
    slot (sp+88) for every QPoint, which gcc 4.1 only does when the
    help block's p is not nested inside this p's scope. Frame 224 -> 216
    (equal).
  - Close tooltip: `if (!nm && needsOk()) discarding; else if (reserved)
    back; else close;` (upstream order).
  - fdiff 284 -> 102; the rest is one block placement and scheduling.

**Verification.** paint's gate: disassembly (VLE's windows are wider
than the threshold). Runtime for no regression: the same 10 VLE
screenshots (welcome, editor, 编辑 menu, icon and boundary taps, Help)
pixel-identical, vendor vs full tree stack.

### 27z-add127 helpExists() always TRUE; NMTBI drawButton key; decoration sweep (opie-vendor bb5ffdc1e, 2026-12-19)

Swept every QPEDecoration / QPEManager / NMTitleButtonsInterface export
against the vendor, since the NMTBI paths are now known to be live.

- QPEDecoration::helpExists, behaviour fix: the lookup (Global::helpPath()
  x "<argv0>.html") still runs once and caches helpFile and the helpexists
  bit, but the only epilogue is `li v0,1` @0x80588. The cached-path branch
  (helpFile not null) and the compute path both return TRUE. Ours returned
  the lookup result. Windows with WStyle_ContextHelp and no <argv0>.html
  lost the Help region and button, and every Extra button moved right by
  helpWidth (region subtracts helpWidth only when helpExists() &&
  ContextHelp). Now IDENTICAL (normalised). helpexists is write-only.
  **Runtime:** SciCal (no SciCal.html): the vendor shows ?, the old tree
  did not (speaker and 科学 shifted right), the new tree matches the vendor
  (the only differing pixels are a 2x34 strip at the right edge of the
  display field, consistent with the line-edit cursor).
- NMTitleButtonsInterface::drawButton: the key's "pressed" digit is
  `(state & MouseOver) && (state & Clicked)` (vendor: s8 = state&1 ?
  (state>>1)&1 : 0 at entry); ours tested MouseOver only. Only the cache
  identity changes, because the source path is also in the key. Size 1872 ->
  1900 (vendor 1912); call order equal, rest regalloc and layout.
- Comment corrections: minimize's "1accept()" @0x1801D4 is SLOT(accept()),
  not a corrupted fragment. region's needsOk chain references only
  0x1800C0/C8/D4 (QDialog/QMessageBox/QWizard, 61 inherits calls); no
  "corrupted copy" at 0x1801C0..D4 is used.
- Checked equivalent (call order equal; regalloc, data offsets, layout):
  paintButton (82 fdiff lines), minimize (47; the needsOk chain is placed
  differently, and the inverted condition gives identical code),
  np1000PaintButton (39), QPEDecoration(const QString&) (34).

Remaining fdiff sizes in the cluster: region 2816, drawButton 374,
eventFilter 102, paintButton 82, paint 58, minimize 47, np1000PaintButton
39, ctor 34; all reviewed as codegen-only.

**Verification.** helpExists: runtime (SciCal) and disassembly. Others:
disassembly. VLE 10-shot run: pixel-identical to the vendor.

### 27z-add128 qwsEventFilter re-audit (2026-12-19, no code change)

Re-read the vendor QPEApplication::qwsEventFilter (@0x8f354; Ghidra
scratch decompile, image base +0x10000) path by path against our source,
because earlier rounds had misjudged the NMTBI paths as dead. All paths match:
notBusy QCop on the first Focus; GuiServer clientMoused (Mouse, state != 0,
no local widget); the Up Up Down Down Left Left Right Right Menu counter
(reset at >= 9, "QPE/Application/test" "raise()"); the device-key set
(Key_Menu, F1..F20 minus F5/F9/F10); the active-window/winId early returns;
the grabbed path (QKeyEvent from simpleData, which = grabber > focus >
active > qApp, qApp->notify, then F11/deviceButton only when notify
returns 0); the F11 helpbrowser lookup ("<argv0>-<active name>.html", then
"<argv0>.html", on the detached helpPath()); deviceButton(int,int,int) with
keycode, is_press, is_auto_repeat; Focus-out popup closing with the
fixed-point guard; Focus-in modal raise; and the input-method block
(0xffab without inputMethodDict, AlwaysOn -> showInputMethodNew, else
0xffaa). The call multiset and every string literal are equal. The
remaining fdiff (1670 lines) is layout plus a 40-byte larger frame (ours
496, vendor 456). Verification: disassembly/decompile only.

### 27z-add129 libqpe whole-library triage after the decoration fixes (2026-12-19, no code change)

fdiff over all 1900 exported libqpe functions: 177 not identical. For each,
compared the vendor and tree multisets of named calls, virtual-call slots
and small constants (li/slti/sltiu/andi/ori/xori immediates):
- 161 are equal on all three (regalloc, layout, offsets only).
- 16 differ, all explained:
  - Template inlining: AppLnk(const QString&) x2, AppLnk(const AppLnk&),
    AppLnk::operator=, ~AppLnkSet, DocLnkSet(QString,QString),
    AppLnkPrivate::updateCatListFromArray. The vendor calls
    QValueListPrivate<QString>::derefAndDelete out of line where we
    inline the delete loop. Read AppLnk(const QString&) against the
    Ghidra decompile: same reads in the same order, the same mExec/mFile
    logic and the same Categories conversion.
  - Duplicated blocks: DocLnk::invoke (ours duplicates the append tail),
    DateBookDB::editEvent (the vendor duplicates the inlined
    QValueListPrivate::remove compare), Contact(QMap) and
    DateBookDB::loadFile (the vendor duplicates an inlined QMap insert in
    a cold tail; the call sequences are otherwise identical), and
    QPEDecoration::paint (brush tail duplication).
  - Constant counts from duplication only: PowerStatusManager::getStatus
    (read in full: voltage sampling, udc INSERT logic, 16-entry history
    with the 3500/4000 seeds, window[4..13] average, thresholds 4001/3900/
    3750/3600/3520 -> 90/80/50/20/10/3, unreachable pct 0, all match),
    qwsEventFilter (add128), Np1000_mmc_fat_check, TrieList::equal.
- Also read: WindowDecorationInterface::drawArea and NMCustomTiltebar::
  drawButton are equivalent. NMCustomTiltebar already uses the
  `(state & 1) && (state & 2)` pressed digit, the same vendor pattern
  as the add127 NMTBI fix.
Verification: disassembly/decompile only.

### 27z-add130 triage of qpe, libopiecore2/mm2/pim2 (opie-vendor 213ed16ed, 2026-12-19)

The add129 multiset triage (calls, virtual slots, small constants), run on
the other rebuilt components:
- libopiemm2: 8 non-identical, none flagged. libopiecore2: 91
  non-identical; flagged only GenuineIntel::setDisplayBrightness and
  OGlobalSettings::debugMode (one constant each, from duplication).
  libopiepim2: 53 non-identical; OPimTodoAccessXML::load and
  OPimContactAccessBackend_XML::load (inlined-template counts) and
  OPimEvent::setTimeZone (virtual-slot count, duplication).
- qpe: 107 non-identical, 18 flagged. Template inlining: AppLauncher::
  timerEvent/pidForName/received, DocumentListPrivate::nextFile,
  QCopBridgePI::process, Launcher::cardMessage. OpieScreenSaver::save's
  difference is only `li 1` (270 vs 114, the flat isRunning chain,
  add99). Two had real shape differences, now matched (behaviour unchanged):
  - powerChange: strstr(rtcBuf, "ENABLE") is tested before fclose, and
    fclose is called in each arm.
  - usbChange (declined path): cmd = " " is assigned in each arm after the
    INSERT test; the found&&mmcblk0b arm loads the " " in a bnez delay
    slot (0x46b3e4), which made it look like a single assignment.
  Call multisets are now equal for both; fdiff 501 -> 477 and 683 -> 580.
- Vendor-exported symbols missing from our dynamic tables: qpe's
  LayoutManager ctor (inlined in ours; the methods exist but are not
  exported), execAutoStart and QValueList<QString>::detach (static or
  inline in ours), and pim2's anonymous-namespace helpers. Linkage only.
Verification: disassembly. qpe boot on the VM: desktop and VLE screens
identical to the vendor.

### 27z-add131 global object sizes (2026-12-19, no code change)

Prompted by VLE's `a` (notes 16 §106, a 0x1EA3C8 misread): compared the
st_size of every exported OBJECT symbol, vendor vs tree. libqpe, qpe,
libopiecore2 and libopiemm2: all equal. libopiepim2: equal, except 16
anonymous-namespace objects that the vendor exports and ours keeps local
(linkage only). VLE: only bianliang_no differs (deliberately oversized,
notes 16 §86).

### 27z-add132 .rodata string sets (2026-12-19, opie-vendor `30b3ec44b`)

Compared the set of `.rodata` strings, vendor vs ours, since fdiff hides
literal changes. Findings:
- **libqpe writeResumeAt** (vendor 0xdbaa8) writes `/Settings/resumeat`,
  and warns "Failed to write wakeup time to /Settings/resumeat " (with a
  trailing space). Ours wrote `/var/run/resumeat`, which the vendor
  opiealarm never reads (it reads `/Settings/resumeat`), so the resume
  wakeup time was lost. Behaviour fix. opiealarm itself is not rebuilt
  (upstream source uses `/var/run/resumeat` and `/var/run/opiealarm.pid`;
  the vendor uses `/Settings/...`); recorded, not changed.
- **qpe FirstUse settingsTable** is all zeros in the vendor (.bss
  0x4d3900, 40 bytes = two entries before the next object at 0x4d3930;
  only FirstUse methods address it, no static initializer writes it). The
  ctor reads table[0].app, finds 0, and the first-use wizard launches no
  setup application. Ours had language/doctab/systemtime/addressbook.
  Behaviour fix; the table now sits at the same .bss offset with the same
  size.
- Noise: libqpe "Click to minimize this window." / "QDialog" and the qpe
  moc names `powerChange(const QString&)`/`usbChange(const QString&)` are
  present in both binaries; the string-set tool split them differently
  (suffix merging, a non-NUL byte before the string).
Checked against the disassembly; VM: the 10 VLE screenshots identical
with the new libqpe/qpe/libqte (image tree1219g).


### 27z-add133 libqpe tail: vendor build paths, qembed, order search, emu.py (2026-12-21)

Start: 1897 common exported functions, 1817 identical, 80 not (strict
fdiff, 11065 lines). End: 1846 identical; 51 not, of which 16 differ only
in absolute `.data`/`.bss` offsets (ours `.text` is 0x5b0 shorter, so the
data sections start lower) and 35 differ in code (8021 lines).

- **Vendor build paths (opt-in).** 15 of the 80 differed only in the
  QValueList Q_ASSERT `__FILE__` string. The vendor built libqpe from two
  trees: `/home/np1500/source/qt-2.3.10` (config, fileselector, global,
  qpeapplication) and `/home/log/gui/np1500/source/qt-2.3.10` (applnk,
  backend/contact, datebookdb, datebookmonth, lnkproperties, mimetype,
  qpemenubar, tzselect), read from the functions that reference each
  string. New `library/vendorpaths.mk`, run as
  `make -C library -f vendorpaths.mk PLATFORM=... QTDIR=... OPIEDIR=...`:
  it includes the generated Makefile (unchanged, not regenerated),
  overrides QTDIR for those 12 objects, sets the vendor RPATH
  (`/home/np1500/source/qt-2.3.10/lib:/home/np1500/source/opie-1.2.0/lib`)
  and runs make in a bwrap mount namespace (tmpfs on /home, our Qt tree
  bound at both paths; nothing is created on the real filesystem). The
  default build does not read the file. Result: the 15 are identical, and
  the RPATH and `.rodata` size equal the vendor's.
- **qembed_findImage** (inlinepics_p.h, behaviour fix): the vendor returns
  the image by value (`QImage()` when not found), inlined into
  resource.cpp. Ours returned a reference to a new'ed QImage, leaking one
  per lookup. Fixing it removed our extra export and its static: exports
  are now identical, and `.pdr` size and the `.text` start match.
- **Made identical by source shape:** Np1000_mmc_fat_check (plain
  continue loop; the vendor's second fgets is gcc's copied loop header),
  getNp1000BattryPower (flat strikes logic: same behaviour, the old
  "+20 bytes by design"), setFileTypeToApp, NMTitleButtonsInterface ctor
  (members in the initialiser list). Np1000_getDiskSize 92 -> 18 lines,
  StorageInfo::hasSd 23 -> 7.
- **.bss:** within a unit, the order of the statics follows gcc's
  function emission order (power.cpp: getNp1000BattryPower before
  getProcApmStatus gives the vendor order). The mmc_fat_check table and
  hasSd's table are 40 bytes in the vendor (6 ints used); ours match.
  Ours `.bss` is still 16 bytes smaller (not investigated).
- **Function-order search** (insertion moves, each scored by a real build:
  identical count, then strict diff lines): applnk 113 -> 118 of 125,
  qpeapplication 64 -> 65 of 70 (read_widget_rect), datebookmonth ->
  68 (DayItemMonth / DateBookMonthTable dtors), global 102 -> 103 of 106
  (terminateBuiltin). qpedecoration_qws and lightstyle: no improving move.
- **2007 SDK headers** (vendor-arch xlab include/qpe, include/noahmobile)
  diffed against ours for the remaining functions: no inline, default
  argument or member-order difference behind them. They differ in vendor
  additions we already model, the declaration order of non-virtual methods
  (no codegen effect), and 2007-only state: PowerStatusManager members and
  a member getNp1000BattryPower (the 2010 binary has sizeof 8 and a free
  function), Np1000_getDiskSize declared bool (tried: same code), and
  hideAppropriateWindow (not exported in 2010).
- **The 35 with code differences** (each commented in the source):
  - AppLnk family (~AppLnk, AppLnk(const QString&) x2, operator=,
    setPreloaded, AppLnkSet::~AppLnkSet, DocLnk::invoke): gcc's inlining
    of `QValueListPrivate<QString>::derefAndDelete()`. The vendor inlines
    it where ours calls the out-of-line copy (one constructor copy the
    other way round).
  - One more inlined QMap insert in the vendor: Contact(QMap),
    DateBookDB::loadFile (27d).
  - The vendor duplicates a tail: editEvent, getStatus, QPEDecoration::paint.
  - Block order, register choice or scheduling, with equal call and
    constant multisets: region, qwsEventFilter, QPEManager::eventFilter,
    minimize, paintButton, np1000PaintButton, drawArea, both drawButton,
    Process::exec, removeLru, getDiskSize, hasSd, and 12 small ones.
- **emu.py** (copied from cedict/libnmui; 16 random seeds per function,
  vendor vs our vendor-path build). New options: EMU_MODEL_DEREF (models
  derefAndDelete, including the call counter), EMU_ARGMEM (pins argument
  memory such as an event type), EMU_RET (pins a callee's result).
  - 0 mismatching for all non-AppLnk functions. Coverage: 61-90 % for most;
    25-46 % for drawRiffles, hasSd, Contact, loadFile.
  - Low coverage was covered by pinned runs and other evidence:
    region/paintButton/np1000PaintButton per region (0-20, 97-112) and
    drawArea per area: 0 mismatching. qwsEventFilter/eventFilter per
    event type: 0 mismatching, but only 2-37 % coverage (they need real
    widget pointers), so the evidence there is the add128 audit plus the
    VM.
  - Process::exec: emu.py cannot cover it (socketpair() fails on random
    results; with EMU_RET pinning it to 0, the argument-list loop walks
    random memory into the step limit). By hand: every difference is in
    the inlined destruction of the env->grep() temporary list, with the
    same loads, stores and calls in the same order under a consistent
    register renaming, plus one redundant vendor move pair.
  - AppLnk family: 0 mismatching in all seven functions (redone
    2026-12-22), 300 seeds each. The emulator now executes each library's
    own code of the two template members that one side inlines and the other
    calls (derefAndDelete, ~QString), and gives every object its own memory.
    Coverage: ~AppLnk 100 %, AppLnkSet::~AppLnkSet 98 %, DocLnk::invoke
    91 %, operator= 75 %, the constructors 61 and 63 %, setPreloaded 56 %.
    Seeds at the step limit on both sides, so without a result: 69, 260,
    0, 144, 119 and 119, 257. The default build of the current tree also
    gives 0 (60 seeds each). Negative control: a refcount decrement of 2
    in our derefAndDelete is found in all seven.
    - The first run had 22 mismatching seeds of 7 x 16. They were not
      the symbol address defect of notes 32 (EMU_PRENAMES was on): with the
      symbols at 0x50000000 the same run gives 23. 14 of the 22 were limits
      of the derefAndDelete model and go away when the bodies are executed. The other 8, and 3 seeds that had hit the step limit
      before, have different objects sharing a word at or next to address 0,
      because the random pointers overlap (traced for operator= seed 3:
      operator new returned 0, so the new list pointer and another list's
      refcount were the same word, stored in either order).
      Neither happens with separate objects.
  - removeLru has no usable seeds (the map walk needs a real red-black
    tree). By hand: same branches, except that the inlined
    QMapIterator::inc() exit with node->right == 0 skips the vendor's
    re-test of `node->right != parent`. The two are equal whenever
    parent != 0, which QMap guarantees.
  - Negative controls: getStatus with pct 3 -> 4, and restartScreenSaver
    with Dim 600 -> 601, each gave 16 of 16 mismatching. Bugs planted in
    removeLru/Process::exec were not detected (no seeds / 3 % coverage),
    so those two rely on the hand checks.
- **VM** (own slot; our library written into a copy of the rootfs image
  with swap-image.sh, because qpe is started by PID 1 and cannot be
  restarted; the guest md5 and /proc maps were checked):
  - Launcher scenario, 16 shots (tabs, schedule app with custom title
    buttons, add dialog, save box, help, resource manager, time tools),
    clock fixed: 16 of 16 pixel-identical to the vendor.
  - Key scenario, 13 shots (arrows, Return, F11, Escape through
    qwsEventFilter): the differences vs the vendor stay within the
    vendor's own run-to-run variation (focus-highlight animation, cursor
    blink).
  - qpe alive, no SIGSEGV, on all runs.

Verification: disassembly (fdiff, multisets); emu.py as above; VM
screenshots. opie-vendor: uncommitted at the time of writing.

### 27z-add134 libqpe: 64-bit cleanup of offsets and pointer-size casts (2026-12-21)
Goal: the same library/ tree also builds correctly natively on LP64 hosts;
the MIPS build stays byte-identical. Scan: every built .cpp (plus moc
output) compiled with host g++ -m64 -fsyntax-only (Qt 2 headers), plus
greps for casts of object pointers to char*/int* with constant indices,
int-held pointers, fixed-size memcpy/sizeof assumptions.
- qpedecoration_qws.cpp paintButton / np1000PaintButton: the two
  `((const unsigned char *)w)[48]` reads are `w->qt_vendor_reserved`
  (the vendor's public bool QWidget member at +48 in the np1500 Qt/E,
  zeroed by the QWidget ctor). Same lbu on MIPS.
- qpeapplication.cpp: void* dict items narrowed through long/ulong
  instead of int/uint (inputMethodHint, inputMethods, setInputMethods,
  stylusOperation, eventFilter's stylus mode). long == int width on the
  32-bit target, so the code is unchanged.
- backend/vcc.y + vcc_yacc.cpp: the always-on debug printf
  `"db: bytesLen = %d"` got an unsigned long; now `(unsigned int)bytesLen`.
  `(int)bytesLen` (and static_cast<int>) changes yylex's MIPS register
  allocation; `(unsigned int)`, `(long)` do not (tested per object).
- Left as they are (not offset or size assumptions): np1000_titleButtons
  (fixed earlier with reference casts); qdawg/sound file structs (fixed-width
  types); PowerStatusManager placeholder `int np1501_reserved[2]` (sizeof
  only); np1000_diskSizeOf computes in long like the FileSystem API, so on
  LP64 the k*blocks product does not wrap at 32 bits as the vendor's does
  (only matters above 2^31 KB*k).
Not built and not checked: quickexec.cpp, qprocess*.cpp, proxies.cpp,
findwidgetbase_p.cpp (not in library.pro).
Verification: disassembly level. Default and vendorpaths.mk builds: .text
.rodata .data .data.rel.ro .got .dynsym .dynstr identical to before; host
g++ -m64 shows no pointer/int cast warnings in the built sources.

### 27z-add135 qpe: whole-binary sweep, unit structure, function shapes (2026-12-21)
Goal: bin/qpe (core/launcher) compiles to the vendor's code. Measure: strict
fdiff (FD_STRICT=1 FD_DATA=1) of every exported function, .pdr-matched
unexported functions (FD_ADDR1/FD_ADDR2), and the static-init triples.
Start (old binary): exported 609/670 identical, unexported 104/123, sinit
67/75. Now: exported 615/671 (4339 diff lines), unexported 123/135 (456),
sinit 74/75; no unmatched function on either side.
Unit structure:
- NMQPowerOff is compiled inside serverapp.cpp, as in the vendor:
  `#include "nmqpoweroff.cpp"` at the top and `#include "moc_nmqpoweroff.cpp"`
  at the end; server.pro drops nmqpoweroff.cpp (qmake 1.07a then also drops
  moc_nmqpoweroff from the link). Shows as the execAutoStart anonymous
  namespace key `_GLOBAL__N__ZN11NMQPowerOffC2...` and the .ctors count. One
  shared sysScript helper. Cost: regalloc-only diffs in
  ServerApplication::systemMessage (cgraph order).
- server.pro SOURCES/HEADERS in the vendor's link order.
- Dead functions are present in the vendor (unreferenced, so unexported in the
  stripped binary; add45/add45c removed them as "no vendor symbol", which was
  wrong): ServerApplication::checkMemory/recoverMemory/isStarting,
  Server::cardInfoString/postDirectAccess, ServerInterface::dockWidget,
  DocumentList::start, QCopBridge::closeOpenConnections,
  ChargeWidget::setChargeState (name ours), Launcher::aboutToAddBegin/End out
  of line + empty showLoadingDocs/showDocTab, a global gbkMessage copy in
  nmqshutdown.cpp. The gbk helper body is `QString str = s; str =
  codec->toUnicode(s); return str;` (add22 missed the ctor + operator=).
Function shapes found (each now identical unless noted):
- Stored literals of the vendor's source: `__LINE__` 1203 (launcher.cpp,
  procStatusIconClicked printf) and 1503 (serverapp.cpp, usbChange
  CHECK_PTR, expanded by hand).
- OpieScreenSaver::save: the ~50 isRunning("x") tests per level are ONE `||`
  full-expression (each temporary lives to its end with a cleanup flag: the
  vendor's 50 stack slots and li 1 stores), and the level dispatch is a
  switch in case order 1, 2, 0. 2144 -> 22 lines (flag-set scheduling).
- initEnvironment: `if (theme == -100) theme = 1000;` before the 1100/1200/
  else chain (jump-threaded into the 1000 block); cfg2 at function scope
  (defaultRotation() runs before ~Config); the 1100/1200 `QString cmd`
  default-constructed right before its assignment. 445 -> 0.
- Launcher::cardMessage: OpenLEDLight_One(-1) at the end of each branch,
  before the branch's QString dies (gcc cross-jumps the three tails).
- ServerApplication::eventFilter: positive test (F32 or F1..F20 -> swallow,
  else the base call last). ChargeWidget::event: `m_timer->isActive()` guard.
- ChargeWidget::updateStatus: the not-docked mapping is a switch
  (NotPresent its own case), docked cycle is `m_state < 0 || > 4 -> 0`,
  m_udc set by if/else, the QDateTime values are temporaries.
- apmTimeout: the counters are incremented, then the new value tested (slti
  13 / slti 2); the bat==100 path returns at once when ChargedDone is set,
  each later exit sets it, the second dialog pointer is read after the first
  test. 47 -> 9 (residual below).
- gFileStorageLoaded: buffer zeroed first, fclose per path. deviceMounted:
  vendor quirk kept: a hit returns without endmntent (FILE leak).
  getWifiStatus: decode/strip/toInt on temporaries, two unused QStrings.
  np1300_mount_check: arrays zeroed whole, per-branch initialised cmd, nine
  separate 30-byte copies of the mount point (frame 848). 654 -> 22 (slot
  placement only).
- B_IS_SXC_DESKTOP_SOUND_OPENG is bool (lbu + xori 1); s_np1000UsbInserted
  is bool with `m_cycleGate = 1;` first (shared constant register).
- Server::desktopMessage: the calibrate scan has the visibility test inside
  the loop (8 lines left: index register).
- np1000_init_mount_usb_mmc: mmcInserted set by a branch; head/part in an
  inner block (die before the UsrDisk append). 65 -> 36 (slots).
Residuals (codegen only, same behaviour):
- ChargeWidget::event: the vendor tail-calls QWidget::event; ours cannot (our
  gcc promotes the bool return slot to int, and the (int) conversion blocks
  the tree tail call; tried single return, no temporary, inverted test).
- apmTimeout .bss: our gcc emits the .comm statics in first-use order of the
  emitted code; the vendor has serverApp before the four counters and those
  in reverse order. Definition order and function-local statics do not change
  it.
- applauncher.cpp (received, timerEvent, pidForName, isRunning, xxExecute):
  per-call-site inlining of QMap<..>::detach() differs (the vendor calls it
  out of line in some sites, e.g. end() in pidForName); our unit hits no
  inline limit (-fdump-ipa-inline).
- QCopBridgePI::process: one ~QValueList header-node cleanup is cross-jumped
  in ours, a separate copy in the vendor.
- Remaining larger diffs not yet worked: powerChange 350, usbChange 418
  (block layout; task-3 branch check), DocumentListPrivate::nextFile,
  Calibrate/FirstUse ctors.
Tools: a failed fdiff run must not count as identical. The sweep scripts now
score a run with neither diff lines nor IDENTICAL as ERR (a t2b 0 for
KeyFilter::registerKey was most likely such a case: the t2b-equivalent
source compiles to the same object, which gives 6, register choice).
Verification: disassembly only (strict fdiff, clean rebuilds). Host g++ -m64
-fsyntax-only (Qt 2 headers) of the changed launcher sources: no errors, no
pointer/int casts. opie-vendor: uncommitted at the time of writing.

### 27z-add136 qpe: branch-level check of the big ServerApplication methods (2026-12-21)
Method: differential emulation (emu.py: both binaries run on the same
pseudo-random memory, calls stubbed and recorded with their arguments,
string arguments compared by content, final memory compared). Local copy with
three options: random .bss/.data statics (the low-battery counters and
iTmpLightOff/iTmpDim gate whole paths), a chosen set of call return values
(e.g. readNumEntry < 0), and a dump of uncovered ranges. Float-like random
words must be off (EMU_FP=0): 0x40200000 falls inside emu.py's synthetic
object range and gives false mismatches.
- Fix: usbChange, CABLE-ADD confirmed (U-disk mode) path: the vendor returns
  after the kill -25 script; ours went on to the trailing
  `msg.upper() == "CABLE-REMOVE"` test. Behaviour was the same for real
  messages, but the vendor's control flow is now reproduced. The declined
  path does reach the tail in both.
- 0 mismatching seeds after the fix: apmTimeout (1100 seeds; coverage 97%
  with the battery value pinned at 100), setListenModel (on and off, 300
  each), reloadNp1000_light (300), powerChange (600, 97-98%), usbChange (700,
  89%). Uncovered code is the QString shared_null refcount stubs.
- The remaining fdiff lines of powerChange (350) and usbChange (415) are block
  layout and register allocation.
Verification: emulation (emu.py differential) plus disassembly.

### 27z-add137 libqpe .text/.bss residue located: qtopia_loadTranslations fallback, global.o .bss order (2026-12-22)
Start: ours `.text` 0x5b0 shorter, `.bss` 16 bytes smaller than the vendor's.
Method: `.pdr` has one record per function (2549 in both) with the address
filled in, so it gives every function start, statics included; a relink
with `-Wl,-Map` gives each object's range. Comparing the vendor-minus-ours
address shift at object boundaries: qpeapplication +1152, datebookdb +240,
contact +224, power/storage/process_unix ~+48, qpedecoration -112, applnk
-80, global -16 (sum 0x5b0).
- **qtopia_loadTranslations** (static, vendor 0x91f5c, 0xecc; ours was
  0xa4c, so +0x480, the whole qpeapplication share). The vendor tries
  `qpeDir() + "i18n/<lang>/<name>.qm"` and, when that does not load, the
  same QTranslator with `QPEApplication::exappDir() + "i18n/<lang>/<name>.qm"`,
  deleting it only when both fail (one installTranslator site for both).
  Ours had no fallback, so translations for applications under
  extendapps/program/ were never loaded. **Behaviour fix.** Now 0xecc and
  strict-fdiff identical. It was missed before because the sweeps cover
  exported functions only.
  Side effect: the larger function changes gcc 4.1's TU-wide inlining
  order (growth estimates count every inline call site), so the function
  emission order and register allocation shift in other functions.
  Searched the placement of the definition (every top-level position, with
  and without a forward declaration) and alternative spellings of the
  fallback (single install call, `||`, flag, else-if: all compile to
  different code). Best: definition before class QPEApplicationData.
  systemMessage stays identical; loadTextCodecs (36 lines, the inlined
  QStringList free loop) and qwsEventFilter (946 -> 968) keep a
  register-allocation difference at every position. Moving exappDir's
  definition does not matter (diagnostic: calling qpeDir() in the fallback
  reshuffles the same way, so the cause is the extra code, not the new
  callgraph edge).
- **global.o .bss** (the 16 bytes): the vendor has Np1000_version_check's
  `static char buf[250]` at 0x1cf6a4, then s_mmcParts (0x1cf7a0), then
  docDirCreated (0x1cf7c8), named_dawg, fixed_dawg: buf is padded to 252,
  and the object ends at 0x144 -> 0x150. Ours had s_mmcParts first, and
  docDirCreated packed into buf's 2-byte tail, ending at exactly 0x140.
  Defining Np1000_version_check after Np1000_mmc_fat_check makes gcc emit
  it just before mmc_fat_check (as in the vendor .text) and gives the
  vendor layout. `.bss` is now 0xe50 like the vendor's, and `.data`,
  `.got` and `.bss` start at the vendor addresses, which clears the
  address-only diffs.
- **Remaining .text, 0x130 (304) bytes**: exactly the st_size differences of
  the exported functions with code differences, already decoded and parked
  (27d, add129, add133): AppLnk family (QValueListPrivate<QString> delete
  loop inlined in a different set of functions; net -76), DateBookDB::loadFile
  +200 and Contact(QMap) +212 (one more inlined QMap insert in the vendor),
  editEvent +40, getStatus +20, region -100, drawArea -20, and small ones
  (+-4..16). No statics differ in size any more.
- qpeapplication .bss order (pre-existing, 2 strict lines in
  setInputMethods/setInputMethodHint): the vendor ends s_npSeqPos,
  inputMethodDict, s_inputMethods; ours ends s_inputMethods, s_npSeqPos,
  inputMethodDict. Moving the variable definitions has no effect (the order
  follows the referencing functions); not resolved.
Result (strict fdiff, FD_DATA=1, 1897 common functions): default build 66
non-identical / 5457 lines -> 53 / 5415; vendor-path build 51 / 5403 -> 38 /
5361. Sections: `.text` 0x11dc50 (vendor 0x11dd80), `.bss` 0xe50 = vendor,
vendor-path `.rodata` = vendor. Verification: disassembly only (no VM run
of the translation fallback).
Re-sweep 2026-12-22 (fdiff.sh with branch lines compared, np1501 1997e8e): default build 1836/1897
identical, vendor-path build 1850/1897 (1844/1859 before); the 8 (9) newly
differing functions only swap the operands of a `beq`/`bne`.

### 27z-add138 qpe: class audit (2026-12-22)
- vtables: all 51 vtables common to both binaries match slot for slot
  (vtdump.py). moc: all 202 moc-generated functions are identical.
- Member layout: for each non-identical function, compared the operator new
  sizes and the (instruction, offset) multiset of non-stack memory accesses.
  Fixes in core/launcher:
  - ServerApplication @0x6c usb flag is unsigned (lbu). The vendor ctor does
    clear it (sb zero,108 @0x468b4c; the old "not initialised" note was
    wrong); with the vendor's statement order the ctor is identical.
  - NMTurnonDisplay +0x24 busy flag is bool (lbu; libnmturnon's own header
    agrees). NMQShutDown::m_done is bool (hide() identical).
  - DirectMovie: m_w/m_h are one QSize (setSize goes through one base
    register at this+0x1c). pixmapFlag/scaleExitFlag are bool: the vendor
    doesn't reload the size after the flag stores, so they aren't char-typed.
    m_dx/m_dy stay ints (a QPoint broke frameDone(QPoint,QRect)).
  - Launcher::systemMessage resource-manager path: the vendor gates
    terminate + xxExecute on lnk.isValid() (mLinkFile null test @0x449144).
    This is a behaviour fix.
- Calibrate ctor (core/apps/calibrate, not changed here): the vendor zeroes
  xoff/yoff right after each of the three QWSPointerCalibrationData
  members, which needs an inline ctor in the vendor Qt header. np1000X/Y are
  one QPoint (base register this+0x204). A test compile of both changes
  gets much closer; the rest is register allocation.
- Remaining access differences: static .bss/.data placement (known residual)
  and QMap/QValueList inlining.
Verification: disassembly (strict fdiff), plus test compiles for Calibrate.

### 27z-add139 qpe: VM comparison, ours vs vendor (2026-12-22)
- Image: vendor rootfs with only bin/qpe replaced by our stripped build
  (swap-image.sh), against the unmodified vendor image. Libraries are the vendor's.
- Scenario 1: desktop, every launcher tab, QCop `usb(QString) cable-add`
  (the "enter U-disk mode?" dialog), Escape, `cable-remove`, and
  `power(QString) poweroff` (the deep-poweroff splash). 12 raw screenshots,
  all pixel-identical, clock included; the vendor run repeated gives the same.
- Scenario 2: app launch through AppLauncher, the status-bar search and
  volume popups, USB "yes" (the U-disk-mode screen), `cable-remove`, and the
  `shutdown()` dialog. 13 shots; one differs only by a 1-pixel text cursor in
  the search app's line edit (blink timing in the app, not qpe).
- qpe stays alive with no SIGSEGV in either run. First-use and Calibrate
  were not reached in these scenarios.
Verification: VM runtime (noah-virt, np1501 model), raw VNC screenshots.

### 27z-add140 qpe: Calibrate ctor (2026-12-22)
- np1000X/np1000Y are now one `QPoint np1000Off` (core/apps/calibrate): the
  vendor ctor zeroes this+0x204/0x208 through one base register (QPoint's
  inline ctor) and leaves np1000W/H unset. Calibrate::Calibrate 237 -> 159
  strict lines; no other function changes (bin/qpe 624/677 exported identical
  before and after; only calibrate.o differs).
- The vendor's Qt header also gives QWSPointerCalibrationData an inline ctor
  zeroing xoff/yoff: the vendor Calibrate ctor stores zero to +80/+84 of each
  of its three calibration-data members right after their QPoint zeroing
  loops. libqte and libqpe never construct the struct (pointers only).
  Not adopted: in our qwsmouse_qws.h the ctor (any spelling tried) shifts
  gcc's declaration numbering in qwindowsystem_qws.o and changes 7-9
  QWSServer functions; libqte loses 4 identical functions (invokeDefineCursor,
  one ~QWSServer, QMap<int,QWSClient*>::operator[], sendPropertyNotifyEvent)
  and gains 3 (clientClosed, sendMaxWindowRectEvents, the other ~QWSServer).
  With it, Calibrate::Calibrate would be 147. No behaviour depends on it:
  np1000cd's offsets are assigned before `goodcd = np1000cd`, and cd's are
  never read. Recorded in calibrate.h.
- Side note: a Qt build after touching qwsmouse_qws.h regenerates the tracked
  src/allmoc.cpp (through qt.h) and drops its hand-added `QT_NO_QWS_VNC`
  guard; the object comes out identical.
Verification: disassembly (strict fdiff sweeps of bin/qpe, libqte 11292
exports, per-object comparison of libqpe and the Qt objects).
Re-sweep 2026-12-22 (fdiff.sh with branch lines compared, np1501 1997e8e): bin/qpe exported 621/677
(624 before; Launcher::destroyGUI, Launcher::cardMessage), unexported 123/135
and static-init 74/75 with branch targets compared by in-function offset
(Server::prepareDirectAccess: `beq` operand order). Launcher::cardMessage is a
logic difference: for a setMouseMount message that is neither "on" nor "off"
the vendor skips Global::OpenLEDLight_One(-1) (`bnez` on the "off" compare to
+0x2bc, past the call); ours calls it (the source comment's quirk 3 is
backwards). Not fixed (audit 2026-12-22).
Fixed 2026-12-22: the mouse branch gets `else return` like the keyboard and net
branches; cardMessage identical, bin/qpe exported 622/677 (disassembly).

### 27z-add141 helpbrowser: the vendor build of the Opie help browser (2026-12-22)
Vendor `QtPalmtop/bin/helpbrowser` (55,856 B, stripped executable, not a quick-app).
Source: `opie-vendor/core/apps/helpbrowser` (upstream, edited in place, every change marked
`np1501 vendor:`), build `make -f np1501.mk [check|sweep|fd F=sym]` (qmake flags `-O2 -DQWS
-fno-exceptions -fno-rtti -DOPIE_NO_DEBUG`; objects helpbrowser, magictextbrowser, main, moc;
links the firmware's libqpe/libopiecore2/libqte and the rootfs crt1/crti/crtn, RPATH
`/home/log/gui/np1500/source/qt-2.3.10/lib`).
- Vendor changes (helpbrowser.cpp/.h only; magictextbrowser.* and main.cpp are upstream):
  - init(): no tool bar, menu bar (Go, Bookmarks), Backward/Forward/Home actions, bookmarks
    menu, readBookmarks() or setToolBarsMovable(); adds `browser->setHScrollBarMode(AlwaysOff)`
    before setFrameStyle. The window is just the text browser.
  - members backAction, forwardAction, mBookmarks, menu, bookm gone (sizeof 168, upstream 188);
    bookmChosen/addBookmark/removeBookmark/readBookmarks gone; the destructor saves nothing.
  - setDocument(): after setSource, `QCopChannel::send("QPE/TaskBar", "hideInputMethod(unsigned
    short)", data)` with `ds << 0xffaa`, in its own block (its destructors run before raise()).
  - new `keyPressEvent`: Key_Escape -> close(); other keys that reach the window are dropped.
  - pathSelected is upstream (not a vendor addition). The i18n .ts/.qm still list the removed
    strings (Backward, Forward, Home, Go, bookmarks).
- Callers. libqpe, i.e. every QPEApplication: QPEDecoration::help (title-bar "?" button) and
  QPEApplication::qwsEventFilter's F11 key look up "<argv0>-<active widget name>.html", then
  "<argv0>.html" (the decoration also the bare "<widget name>.html") in Global::helpPath() and
  call Global::execute("helpbrowser", file). Direct Global::execute("helpbrowser", topic):
  NEStudy, neplayer, nss ("nss-<window>.html"), pocketeng (per-screen "<UI>.html",
  "<UI>-Study/Exercise/Test.html"). libNepStudyWords.so and libnflash_ctrl.so only hold topic
  names for their host app. VLC and libdms show their own HTML help (no helpbrowser string).
  There is no helpbrowser .desktop file, so the launcher has no entry for it.
- Help files: `QtPalmtop/help/{zh_CN,en}/html` (631 .html plus png/jpg/gif; subdirectories
  desktopsearch, dms, images, mathsyn, office, pocketeng, vlp). Mostly UTF-8 with CRLF line
  endings, some declare charset=gb2312. Found via the QMimeSourceFactory file path =
  Global::helpPath() (vendor: each language under qpeDir and qpeDir/extendapps/program, then
  pics, help/html, help/en/html, docs). No top-level index.html: helpbrowser with no argument
  shows an empty page.
- Result: `check`: NEEDED/RPATH, dynamic exports and imports identical. `sweep` (strict fdiff,
  FD_DATA, every exported function including the weak ones, fdiff.sh 18d0cdd): 58/58 identical;
  .rodata, .data, .data.rel.ro identical. The stripped build has the same size as the vendor
  binary and differs in 1 byte: the dynsym st_size of the import QFrame::drawFrame (vendor 1112,
  ours 1156 from the firmware's libqte; the vendor linked an older libqte). The build is
  reproducible. 64-bit: all four sources pass `g++ -m64 -fsyntax-only -std=gnu++98 -fpermissive
  -DQWS -DOPIE_NO_DEBUG -Wall` with no warnings in our files.
- VM (vendor rootfs, helpbrowser replaced in /mnt/ProgFS/QtPalmtop/bin; runs alternated
  vendor/ours). Scenarios: (a) rmanager, title-bar "?", Down x3, Page Down, Escape; (b)
  `helpbrowser HandBookcase-first.html` (argv document), tap a link, Down x2, Escape; (c) cedict
  with the input method up, "?", Escape, F11, title close. Results: 16 screenshots x 5 runs
  identical apart from the clock and scroll offsets that also vary between vendor runs (keys
  sent quickly). The help window hides the input method, links work, and Escape closes the help
  window. Behaviour seen with both binaries: the Escape also ends the calling app
  (rmanager/cedict), and F11 on the launcher opens nothing. Two early runs of ours kept rmanager
  after Escape; 11 focused reruns (ours, ours stripped, vendor) all ended it, so this is treated
  as a race between the Escape key release and helpbrowser exiting, not a difference. pocketeng
  could not be tested (it refuses to start in the VM: sound device busy). The dmesg SIGSEGV
  count was not captured (that pipe printed nothing in the guest's serial shell).
Verification: disassembly (strict sweep) + byte comparison of the stripped file + VM runtime.

### 27z-add142 libqpe: every function and data object (2026-12-23)
`opie-vendor/library` against `libqpe.so.1.5.0`, literals and addresses resolved, names of the
stripped local functions taken from `.pdr` and the dynsym. 2108 functions: identical 2037 ->
2081 (the comparison reports 2080: `cleanStrTbl` only has another `.bss` end address, the
segment moved by 0x40). All data objects, exports, imports and NEEDED are the same.
"Same calls, other registers" in the earlier rounds had hidden differences; emu.py had also
passed the wrong `region`.

Real differences, fixed:

| place | vendor | ours before | effect |
|---|---|---|---|
| `setVolume` (qpeapplication.cpp) | default of `VolumePercent` is 60 (firstuse writes 60 too) | 50 | volume after start when the setting is missing |
| `QPEDecoration::region`, ExtraOK | position and width from the OK image | from the Close image | the OK button of an ordinary dialog's title bar was 14 pixels wide instead of 28 (the widths of the built-in images), for drawing and for clicks |
| `QPEManager::eventFilter`, release on an extra button | state cleared, then `drawTitle()` | the other way round | none found: `drawTitle()` does not read it |

Source forms and order:
- Link order: nmcustomtitlebar, nmtitlebuttonsinterface, nmqwidget, nmqdialog, nmqmessagebox,
  nmqmainwindow, then quuid, qlibrary, qlibrary_unix (`library.pro`; the generated Makefile is
  ignored by git and has to be regenerated).
- gcc 4.1 emits functions by the order of the definitions and of their callers. Earlier rounds
  had moved definitions around; upstream's order is closer to the vendor's (datebookmonth,
  global, qpedecoration_qws, qpeapplication). In qpeapplication the input method functions and
  qpeDir stand before `qwsEventFilter`.
- `Np1000_getDiskSize` uses long and three doubles, `Np1000_restartScreenSaver` QMAX,
  `StorageInfo::hasSd` `!isNull() && !isEmpty()`, `needsOk()` an early return.
- 12 units have one include that is not used, marked in the source, only to match gcc's
  declaration numbering. A stand-in, not a finding: timestring, network, qpestyle, config,
  fileselector, global, tzselect, datebookdb, contact, qpeapplication, mimetype, datebookmonth.
- The QWidget placeholders (`QT_NO_QWS_SNAP`, notes 05), left off: alone they make categories
  (3 functions) and process_unix (1) identical, the only two units where nothing else did.
  They would also do for network and qpestyle. applnk gets worse with them.

Residues (27):

| functions | difference | why it is not a source difference |
|---|---|---|
| `Categories::addCategory`, `CategoryGroup::remove`, `QMapPrivate<QString,CategoryGroup>::find`, `Process::exec` | operands of one `beq`; one redundant move pair | identical with exactly 14 more declarations, or the placeholders |
| `ConfigCache::insert`, `DateBookDB::~DateBookDB` | operand order; registers | identical with another header, but then another function of the unit is not |
| `Event(const QMap&)` (2 copies) | operands of four `beq` | an equality test; no count from 0 to 254 gives all four |
| `QPEDecoration::paintButton`, `np1000PaintButton` | registers | same instructions |
| `QPEDecoration::minimize` | jump to the epilogue instead of a copy of it, one delay slot | 72 forms of the branches tried: 32 give the same code, 40 are further away |
| `NMTitleButtonsInterface::drawButton` | which of two values lives in a register | same calls, constants, branches |
| `PowerStatusManager::getStatus` | order of blocks and of two additions, one reload | read path by path |
| `QPEApplication::qwsEventFilter` | order of the inlined QString destructor blocks | same size (11272), calls and instructions except two moves and a jump |
| applnk.cpp: `AppLnk` constructors (3), `~AppLnk` (2), `operator=`, `setPreloaded`, `execute()`, `~AppLnkSet`, `DocLnk::invoke`, `QMap<int,QPixmap>::operator[]` | `~QStringList` inlined at other places; registers | 16 out-of-line calls in both libraries, in other functions; every call difference is a whole destructor. Depends on the order of the definitions; over 6500 orders tried |
| `__tcf_0` (contact.cpp) | one duplicated block | compiler generated destructor of a static |
| `atexit` | 48 bytes instead of 64 | from the C library's static part, not from Opie |

Two functions of contact and datebookdb (`Contact(const QMap&)`, `loadFile`) had been explained
as different inlining; both are identical now with the same source.

Checked: 64-bit builds of the merged library with noah-qws' own makefiles (Linux; Windows with
MinGW), no public header changed. Not run on the device or in the VM. Not compared: line numbers
of asserts and debug information.

### 27z-add143 bin/qpe: every function and data object (2026-12-23)
`opie-vendor/core/launcher` with what is linked into the program (core/apps/calibrate,
mediummount/mediumwidget.cc) against the vendor's `bin/qpe`, same method as add142. The
vendor's file is stripped; its local names come from the dynsym, `.pdr` and the order of the
functions. 884 functions: identical 795 of 883 -> 863 of 884. The strings and the contents of
the compared data objects are the same; imports, NEEDED and RPATH too. `.data` and `.bss` have
the vendor's size. Left in the layout: `splash` and `DirectMovie::killed` exchange their two
places in `.bss`, most vtables lie 8 or 16 bytes further on, `.rodata` is 16 bytes shorter.
One weak export more: `QValueListPrivate<QString>::derefAndDelete()` (see `received`).
The shared libraries qpe loads had their own rounds and are not part of this one.
gcc 4.1.2 only: no object from another compiler in this file.

Real differences, fixed:

| place | vendor | ours before | effect |
|---|---|---|---|
| `ServerApplication::usbChange`, cable-add | reads `/proc/jz/mmc` the second time into the same buffer | into another, uninitialised one | only if the second open fails: the vendor uses the first answer, ours used garbage to decide whether the card is exported too |
| `.data` | no such variable | an invented `gDesktopSoundFlag` | none |
| `memstate` (serverapp.cpp) | upstream's variable, unused | left out | none |
| `settingsTable` (firstuse.cpp) | only the closing entry | two empty entries | none: the search stops at the first |

Nothing in the screens or the launching of apps was wrong.

Corrections to earlier sections:
- add45c, add96: `DocumentList::storageChanged()` was not removed. The unreferenced function at
  0x42b2c0 ("relinkTimed") is upstream's `storageChanged()`; only its caller is gone.
- `B_IS_SXC_DESKTOP_SOUND_OPENG` is defined in screensaver.cpp (its place in `.bss`), not in
  launcher.cpp.
- applauncher.cpp has upstream's `startTimer(RAISE_TIMEOUT_MS + alreadyRunning?2000:0)`. The `?`
  takes the whole sum, so it is always 2000 ms, as ours had it written.
- add78, nmqshutdown.cpp: the "six separate ifs" are one `||` chain; `event()` is identical.
- add136's functions, read again: `setListenModel` and `apmTimeout` identical; `usbChange` had the
  difference above; `reloadNp1000_light` and `powerChange` are residues, below.

Source forms: firstuse, splash/DirectMovie (one constructor argument), Calibrate, screensaver,
ChargeWidget, syncdialog, usbChange/powerChange, string sums instead of `fromLatin1` locals;
upstream's order of the definitions in server, documentlist, chargewidget and part of
applauncher (there it decides what gcc still inlines); moc_nmqpoweroff before serverapp.moc.
Four includes that are not used, marked in the source, only match gcc's declaration numbering:
qcopbridge, server, screensaver, documentlist. No unit was found that needs the QWidget
placeholders (`QT_NO_QWS_SNAP`). `core/launcher/vendorpaths.mk` builds with the vendor's paths in
the assert strings, for comparisons; the default build does not read it.

Residues (21):

| functions | difference | reading |
|---|---|---|
| `resetWifiStatus`, `NMQShutDown` constructor (2 copies), `exappExecute`, `Calibrate` constructor (C1), `DirectMovie::setSize`, `reloadNp1000_light`, `KeyFilter::registerKey`, `np1000_init_mount_usb_mmc`, `checkSdStatus`, `desktopMessage`, `SplashScreen::splash` | order of neighbouring instructions, operand order, registers | same size and the same instructions |
| `usbChange` | one register in three instructions | same |
| `DiffAppLnks`, `reloadAppLnks` | place of some blocks, registers | same size and the same instructions |
| `pidForName` | one test as `beq` instead of `bne`, its two targets exchanged | same |
| `executeBuiltin`, `~DocumentListPrivate` | one instruction more or less: a reload, a filled delay slot | same calls and tests |
| `AppLauncher::received` | the vendor has `derefAndDelete()` of a QStringList inlined, ours calls it | gcc's limit on the growth of the unit; the call explains the extra export |
| `powerChange` | 4 instructions more (4064 bytes, vendor 4048): which addresses and flags have a register, place of the rare blocks | every path read and executed, see below |
| `atexit` | label only | C library's static part |

`powerChange` again (same day): read completely, all 1009 instructions of the vendor's against
ours: conditions, constants, commands, calls and arguments agree on every path. Checked by
running both listings in a small interpreter with the same random answers for every condition
(cable, dialogs, flags, `/proc` files, config, results of `exec()`): 60000 runs, 2216 different
traces, 728115 calls and stores compared with their arguments, no difference; every side of every
branch was taken in both. What the called functions do is not part of that. The source is nearer:
a `goto` past the suspend loop when the charging screen ends with 1, no early return, `firstPass`
declared first. 4152 -> 4064 bytes; about 670 other forms gave nothing closer than 4060.

VM (np1501 model, the vendor's image, against the same image with our libqte, libqpe and qpe):
- 16 raw screenshots each: desktop, six tabs, volumesets, hwsetting, embeddedkonsole, the volume
  popup, the U-disk question, a test dialog. 15 are the same pixel for pixel. The first desktop
  shot differs by a blue bar at the bottom that is painted during the start; it stays or goes from
  boot to boot, with both sets of files (4 boots, one shot every second).
- OK button (add142): the vendor's apps tried show no such dialog, so a small test program opens a
  plain QDialog. Same button in both; a click on it returns 1, on the close button 0.
- `setVolume` (add142): the VM has no mixer. With `VolumePercent` taken out of qpe.conf and the
  mixer call logged by a preloaded function, both libraries set 60.
- Not reached: first use, calibration, suspend and charging (`powerChange`, see above), a card in the slot.

noah-qws: applauncher.cpp and launcher.cpp conflict in the merge (moved functions). Its
`core/launcher/noahqpe.cpp` has to define `bool B_IS_SXC_DESKTOP_SOUND_OPENG;`, because
screensaver.cpp is not built there. With that, a merged copy builds for 64-bit Linux and with
MinGW; serverapp.cpp and firstuse.cpp are not part of those builds. The host programs were not
started. Not compared: line numbers of asserts and debug information.
