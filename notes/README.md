# np1501 vendor-binary reproduction — notes index & status

Goal: reproduce the np1501 (Noah device, JZ4740) vendor firmware binaries
bit-exactly: vendor rootfs extracted → toolchain fingerprinted → matching
cross toolchain built natively (x86_64 host) → qt-2.3.10 + opie rebuilt →
every vendor customization reverse-engineered from the binaries until
compiled output matches byte-for-byte.

## Note files
| file | topic |
|---|---|
| [01-environment.md](01-environment.md) | host env, local trees, CPU correction |
| [02-vendor-firmware.md](02-vendor-firmware.md) | vendor fingerprints, libqte facts, QtPalmtop layout, build dates/trees, runtime env, string harvest |
| [03-toolchain.md](03-toolchain.md) | Ingenic toolchain provenance, prebuilt ground truth, native tc412 rebuild (DONE) |
| [04-qt-build-config.md](04-qt-build-config.md) | vendor libqte build config evidence, configure invocation, link inputs, FILE-symbol comparison, **MT (libqte-mt) build mechanics + mt1 status** |
| [05-qt-customizations.md](05-qt-customizations.md) | vendor source-edit inventory (per file) + round log 1a→ime45 |
| [06-opie.md](06-opie.md) | opie repo dating, vendor snapshot window (pinned [589bf9e74,73ee07a3d)), vendor headers, runOpie lineage, nm* libs, **opie RE rounds 1-12 (libqpe vendor rewrites, ABI/delay-slot findings, gp correction, backlog)** |
| [07-vendor-archives.md](07-vendor-archives.md) | NAS inventory: Ingenic FTP backups, xLab archives, NP1300-sys container |
| [08-ime-architecture.md](08-ime-architecture.md) | vendor IME subsystem end-to-end (QPE/IME, InputClass, KeyBD plugins, widget integration) |
| [09-re-tooling.md](09-re-tooling.md) | Ghidra setup, scripts, ELF/GOT address facts, .MIPS.stubs resolver + callcmp2, diff methodology, C.n uid artifact, traps |

Companion ledger: [../re/libqte-trim-map.md](../re/libqte-trim-map.md) — per-round
evidence chain + define list (authoritative for the qconfig reconstruction).

## Status (opie round 13, 2026-12-12)
- **libqpe.so.1.5.0 rebuild: v-only 0 / l-only 6 / size-diff 105 /
  same-size 1992** (was v-only 4 at opie round 5 start). File size
  1720596 vendor vs 1907910 ours (+187314 — .rodata/.got layout,
  convergence-phase). This session's SIZE-EXACT additions:
  QPEDecoration::paintButton 0x5d0 (table verified), WDI::drawButton
  0x240 (+ minimizeImage 5th IMAGE_METHOD), WDI::metric 0x1d0,
  windowData 0x198 (vendor removed whatsThis caption branch),
  np1000_diskSizeOf helper 0x1d0, helpPath 1639 insns (vendor adds
  exappDir up-front + 2nd per-language help entry), help 886 insns
  (vendor adds 2nd candidate "<widgetname>.html" + per-iteration
  exists fallback). Big rewrites landed: region
  (−9496→−1320 parked: our gcc DCEs vendor's dead GIW clamp cascade),
  drawArea TitleText ellipsis rewrite (+12 parked),
  Np1000_getDiskSize free fn (helper exact, body −40 parked),
  setFileTypeToApp (−8 parked).
- **Cross-cutting ABI/RE findings** (06 rounds 6-11): doubles passed as
  GPR word pairs (32-bit FP regs, even-aligned pairs); stack args start
  at 16(sp_call); non-POD classes returned via sret (a0) — region/
  caption/palette; DELAY-SLOT CAPTURES everywhere (vendor gcc parks
  value computations in jalr delay slots — always check before calling
  a value garbage); corrupted vendor string refs (use intended strings,
  document); NMTBI vtable: slot5=GetButtonWidth slot6=GetButtonInterval-
  Width (NMTBI does NOT inherit WDI).
- **gp/link "anomaly" from round 11 — RETRACTED (round 12)**: it was a
  hand-arithmetic slip (helpPath gp = 0x190000−30680+0x47418 =
  **0x1CFC40**, not 0x1CFC20) plus the old opdis.py `+= lo` bug (fixed
  in 527276c). Library-wide rescan: our libqpe uses a CONSTANT gp
  0x1CFC40 for all 1937 functions, vendor a constant 0x1D4730 for
  1721/1725 (4 = parser artifacts, e.g. `jr ra` thunks) — same scheme.
  helpPath's slots are FILLED at the correct gp; the zero .got slots
  (ours 642 / vendor 650) are import slots filled by dynamic relocs at
  load time — normal for PIC .so. Nothing to fix in the link; gp
  immediates differ only via .got layout (byte-exact phase work).
- Remaining big vendor rewrites (06 backlog): ~~help −800~~ DONE
  size-exact (round 13), ~~helpPath −328~~ DONE size-exact (round 12;
  "corrupted suffix" was a misread — string pool intact, "/html" is
  tail-shared), then qwsEventFilter −8804, StorageInfo::update +3064,
  Resource::findPixmap −2280, hasSd −1788, QPEDecoration::paint −1620,
  AppLnkPrivate ctor −1596, eventFilter −1444, Config::setGroup +1120,
  ... then bin/qpe round, then convergence.
- Tooling breakthroughs (09): .MIPS.stubs dynsym-index resolver →
  callcmp2.py exact call diffs; jalrscan2.py; replica-compile technique;
  GOT16+LO16 local-call form. opie-compare.py + diff-fn.py (normalized
  shape diffs) drove this round.
- Runtime-correctness fix (ime44): freetype.h FT_Bitmap_Size completed
  to the 16-byte freetype-2.x layout (device runs libfreetype 2.3.x;
  vendor stride-16 proof) — our old 4-byte struct would mis-scan
  available_sizes[] on device.
- MT build mechanics + gotchas + vendor-MT-lib internals: 04 (bottom)
  and 09.
- Next: finish libqpe vendor rewrites (06 backlog above), bin/qpe build
  round, then byte-exact convergence (cgraph
  residuals, .debug_* surgery, build-path fakes, C.n uid convergence),
  then apps/plugins documentation pass.
- Git: qt-2.3.10@852947c (ime45), qt-2.3.10-mt@dd5695f,
  np1501@527276c+ (notes, reports, scripts),
  opie-vendor@9c35b200c (detached HEAD; vendor-mods ledger)

### Qt phase (done — through round mt1)
- **libqte.so.2.3.10 rebuild: 6,342,115 B = vendor file size EXACT**
  - symbol diff: vendor-only 99 / local-only 99 / size-diff **69** /
    same-size **13,558** (99.5%)
  - libqte-mt.so.2.3.10 rebuild (qt-2.3.10-mt tree): 6,369,600 B vs
    vendor 6,369,248 (Δ +352); mt1: v/l-only 100/100, size-diff **73**,
    same-size **13,652** (99.5%)
  - ALL remaining size-diffs call-verified (callcmp2 + jalrscan2): ZERO
    semantic call deltas left — they are gcc layout/regalloc/tail-dup
    coin-flips (inlined QMap/QGList/QGlyphTree monsters dominate:
    setExtensionType +156, paintCell was +156 → fixed, balance +104,
    sendMouseEvent +64 wake-dup, ...). Parked for byte-exact phase.
- RE rounds through **ime45** (05 has the full log): ime38-45 alone made
  EXACT: QWSManager handlers (handleMove removed), QFrame::drawFrame
  (StyledPanel concentric-rect loop), QPopupMenu::mouseReleaseEvent
  (tryMenuBar removed), QSharedMemoryManager ctors + internal_free
  (PAGE_SIZE=4096), fillQueue (Focus get_focus removed + prepend→append,
  instruction-identical), QTable::paintFocus (colorGroup foreground),
  qcopReceive ×2 (by-value QDataStream), QMultiLineEdit::paintCell
  (word-wrap arrow removed, instruction-identical).

## Constraints (user)
- NO Noahedu/vendor source exists locally or on NAS (only Ingenic generic
  examples) — all vendor RE from binaries (Ghidra + build-and-diff loop).
  (xLab archives add vendor *headers* from an EARLIER device — helpful,
  not authoritative for np1500/1501 codegen.)
- Toolchain rebuilt natively on x86_64 (done; prebuilt stays codegen ground truth).
- All code changes recorded in git repos; never push; commit footer
  `Generated with AI assistance: Qwen4 35B A3B MXFP8 (model: basalt/Qwen4-35B-A3B-MXFP8)`.
- JZ4740 = XBurst MIPS32**R1** + MXU (NOT R2; mainline kernel info wrong).

## Plan (current)
1. ~~fingerprint vendor libqte → qconfig/flags~~ DONE (04)
2. ~~native toolchain~~ DONE (03); prebuilt = codegen ground truth (validated
   by 99.5% symbol match); A/B native-vs-prebuilt flags: still open, moot
3. ~~clean Qt build + iterate to symbol-level match~~ DONE to 99.5%
   (05; size-diff 69 non-MT / 73 MT, all call-verified codegen)
4. ~~IME group + doKey + remaining file groups~~ DONE (rounds ime1–45, 05/08)
5. **opie libs + qpe** (06): fork pinned @589bf9e74 window (opie-vendor
   tree); libs all built (libqpe.so.1.5.0 + opie2 family, versions/
   NEEDED/SONAME exact); libqpe vendor RE IN PROGRESS: v-only 0 /
   size-diff 105 / same 1992; done size-exact this session: paintButton,
   WDI drawButton/metric, windowData, helpPath, help; next:
   qwsEventFilter −8804, StorageInfo::update +3064, findPixmap −2280,
   hasSd −1788, paint −1620, ... then bin/qpe round
6. libqte-mt: build+validate DONE (mt0/mt1); remaining MT-unique diffs
   (insertSubstitution +224 etc.) parked with the codegen set
7. byte-exact libqte+mt (layout, strings, DWARF surgery, mirror paths,
   cgraph convergence)
8. document non-reproducible vendor-only apps
