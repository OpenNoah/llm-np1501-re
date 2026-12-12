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
| [06-opie.md](06-opie.md) | opie repo dating, vendor snapshot window (pinned [589bf9e74,73ee07a3d)), vendor headers, runOpie lineage, nm* libs, **opie RE rounds 1-11 (libqpe vendor rewrites, ABI/delay-slot findings, link anomaly, backlog)** |
| [07-vendor-archives.md](07-vendor-archives.md) | NAS inventory: Ingenic FTP backups, xLab archives, NP1300-sys container |
| [08-ime-architecture.md](08-ime-architecture.md) | vendor IME subsystem end-to-end (QPE/IME, InputClass, KeyBD plugins, widget integration) |
| [09-re-tooling.md](09-re-tooling.md) | Ghidra setup, scripts, ELF/GOT address facts, .MIPS.stubs resolver + callcmp2, diff methodology, C.n uid artifact, traps |

Companion ledger: [../re/libqte-trim-map.md](../re/libqte-trim-map.md) — per-round
evidence chain + define list (authoritative for the qconfig reconstruction).

## Status (opie round 11, 2026-12-12)
- **libqpe.so.1.5.0 rebuild: v-only 0 / l-only 6 / size-diff 109 /
  same-size 1988** (was v-only 4 at opie round 5 start). File size
  1720596 vendor vs 1906734 ours (+186138 — .rodata/.got layout,
  convergence-phase). This session's SIZE-EXACT additions:
  QPEDecoration::paintButton 0x5d0 (table verified), WDI::drawButton
  0x240 (+ minimizeImage 5th IMAGE_METHOD), WDI::metric 0x1d0,
  windowData 0x198 (vendor removed whatsThis caption branch),
  np1000_diskSizeOf helper 0x1d0. Big rewrites landed: region
  (−9496→−1320 parked: our gcc DCEs vendor's dead GIW clamp cascade),
  drawArea TitleText ellipsis rewrite (+12 parked), Np1000_getDiskSize
  free fn (helper exact, body −40 parked), setFileTypeToApp (−8 parked).
- **Cross-cutting ABI/RE findings** (06 rounds 6-11): doubles passed as
  GPR word pairs (32-bit FP regs, even-aligned pairs); stack args start
  at 16(sp_call); non-POD classes returned via sret (a0) — region/
  caption/palette; DELAY-SLOT CAPTURES everywhere (vendor gcc parks
  value computations in jalr delay slots — always check before calling
  a value garbage); corrupted vendor string refs (use intended strings,
  document); NMTBI vtable: slot5=GetButtonWidth slot6=GetButtonInterval-
  Width (NMTBI does NOT inherit WDI).
- **⚠ LINK ANOMALY (convergence-critical, 06 round 11)**: vendor uses a
  CONSTANT gp (0x1D4730) library-wide; OUR builds show per-function gp
  values, and our helpPath's qpeDir GOT slot is ZERO (jalr→0 latent
  crash; slots 0x20-misplaced vs baked gp; no HI16/LO16 relocs exist —
  immediates baked at assembly). Our .got: 642 zero slots (vendor 650).
  Shape diffs never caught this (diff-fn normalizes gp operands).
  Investigate link flags/ld before byte-exact phase.
- Remaining big vendor rewrites (06 backlog): help −800 (2 exists
  sites), helpPath −328 (parked: vendor exappDir entry + corrupted
  suffix "ion "), qwsEventFilter −8804, StorageInfo::update +3064,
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
  round, then byte-exact convergence (gp/link anomaly FIRST, cgraph
  residuals, .debug_* surgery, build-path fakes, C.n uid convergence),
  then apps/plugins documentation pass.
- Git: qt-2.3.10@852947c (ime45), qt-2.3.10-mt@dd5695f,
  np1501@a0b1a4d (notes, reports, scripts),
  opie-vendor@ea9522160 (detached HEAD; vendor-mods ledger)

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
   size-diff 109 / same 1988; next: help −800, helpPath −328 (parked:
   corrupted suffix), qwsEventFilter −8804, StorageInfo::update +3064,
   findPixmap −2280, hasSd −1788, paint −1620, ... then bin/qpe round
6. libqte-mt: build+validate DONE (mt0/mt1); remaining MT-unique diffs
   (insertSubstitution +224 etc.) parked with the codegen set
7. byte-exact libqte+mt (layout, strings, DWARF surgery, mirror paths,
   cgraph convergence) — **FIRST: the libqpe gp/link anomaly (06 round
   11): vendor constant gp 0x1D4730 vs our per-function gp + helpPath
   zero qpeDir slot; shape diffs normalize gp away so this is invisible
   until byte-diff**
8. document non-reproducible vendor-only apps
