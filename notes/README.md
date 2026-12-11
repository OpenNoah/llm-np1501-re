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
| [04-qt-build-config.md](04-qt-build-config.md) | vendor libqte build config evidence, configure invocation, link inputs, FILE-symbol comparison |
| [05-qt-customizations.md](05-qt-customizations.md) | vendor source-edit inventory (per file) + round log 1a→1h |
| [06-opie.md](06-opie.md) | opie repo dating, vendor snapshot window, vendor opie headers, runOpie lineage, nm* libs |
| [07-vendor-archives.md](07-vendor-archives.md) | NAS inventory: Ingenic FTP backups, xLab archives, NP1300-sys container |
| [08-ime-architecture.md](08-ime-architecture.md) | vendor IME subsystem end-to-end (QPE/IME, InputClass, KeyBD plugins, widget integration) |
| [09-re-tooling.md](09-re-tooling.md) | Ghidra setup, scripts, ELF/GOT address facts, diff methodology, C.n uid artifact |

Companion ledger: [../re/libqte-trim-map.md](../re/libqte-trim-map.md) — per-round
evidence chain + define list (authoritative for the qconfig reconstruction).

## Status (round 1h, 2026-12-11)
- libqte.so.2.3.10 rebuild: **6,310,700 B** vs vendor **6,342,115 B** (Δ −31,415)
- symbol diff: vendor-only 442 / local-only 400 / size-diff **381** / same-size 12,903
  (bulk of v/l-only = C.n uid-shift noise; resolves as vendor header edits land)
- DONE & size-exact: qclipboard (QClipboardData), color/PPM trims, qwsmouse
  (NP1000T handler 13/14, calibration xoff/yoff, transform, handleMouseData,
  mouse factory), qkeyboard (factory puts-markers, TTY→Usb(TRUE) routing,
  PC101(bool)+metaKey, Usb readKeyboardData; Tty/Samsung/PC101 ctors)
- Remaining libqte work (priority order):
  1. **IME group**: QLineEdit/QMultiLineEdit (focusInEvent +1132/+1044, qcopReceive,
     slot/signalCursorPosChange, cursorPosition, xPosToCursorPos, setCursorPosition,
     members @0xb8/0xc2/0xc4/0xc6...), QWidget (+2 slots hideInputMethod*),
     QWSServer::sendIMEvent/updateClientCursorPos, QWSInputMethod class —
     dumps in re/libqte-ime.c; protocol decoded (see 08-ime-architecture.md)
  2. **doKey** (+620B vendor rewrite: 66-entry jump table keys 0x1c-0x5d,
     5 toggled bools, modifiers@0x30, static@0x543e44, keyMap() calls)
  3. iconview (29 sz-diffs, vendor ~2KB larger), qrichtext (12), qxml (16,
     ~QXmlAttributes vendor 872 vs ours 352), qstring (15), qgfxraster (20),
     qwindowsystem_qws (11 + orgPaintEvent 1048B vendor-only), sendMouseEvent
     statics, qdir nm_* functions, gbkan table, setNMScale, VNC g_buffer,
     qtranslator (+364 vendor), qtextview (+540 vendor), qfontfactoryttf (+336)
  4. micro-diffs: readMouseData +24 (gcc entry-check proof), writeCalibration
     +8 (regalloc), sendFiltered +4 (alloc)
  5. byte-exact stage: mirror build path (/home/log/gui/np1500/source/qt-2.3.10
     symlink), .debug_* surgery (crti/crtn zhaoyf DWARF), C.n uid convergence,
     function-order/layout matching
- Then: libqte-mt (qt-2.3.10-mt tree, -thread), opie libs + qpe (window
  [2005-02-01, 2005-04-05) of opieproject/opie + vendor mods; nm*/recorder/
  madplayer vendor .so from rootfs as link inputs), apps/plugins (vendor-only
  education apps = non-reproducible, document)
- Native toolchain (build/tc412): COMPLETE, verified (see 03) — still OPEN:
  A/B native vs prebuilt gcc default -mips flags before trusting native codegen
- Git: qt-2.3.10@eb2e0b0 (rounds 1f-1h), np1501@5dc9566 (notes part 6)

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
2. ~~native toolchain~~ DONE (03); A/B native-vs-prebuilt codegen flags: open
3. ~~clean Qt build + iterate to symbol-level match~~ IN PROGRESS (round 1h; 05)
4. IME group + doKey + remaining file groups → function-level exact (05/08)
5. byte-exact libqte (layout, strings, DWARF surgery, mirror paths)
6. libqte-mt
7. opie libs + qpe (06); vendor nm*/recorder/madplayer .so as link inputs
8. document non-reproducible vendor-only apps
