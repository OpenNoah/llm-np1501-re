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
- Exact fork commit TBD in opie phase via vendor-lib symbol diffs.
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
