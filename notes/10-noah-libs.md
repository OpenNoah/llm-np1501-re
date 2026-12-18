# Vendor-only libraries: reconstruction program

Goal: rebuild the vendor-only libraries from their binaries so native apps can link
against them with the vendor interface. Source lives in the opie-vendor tree under
`noah-libs/<lib>/` (apps under `noah-apps/`, branch `noah-libs-work`); differential
tests live in `np1501/tests/<lib>/` (librecorder, libmadplayer) or in-tree under
`noah-libs/<lib>/tests/` (libsciparser, libscical).

Targets (from qpe NEEDED, notes/02-vendor-firmware.md): librecorder.so.1, libmadplayer.so,
libnmturnon.so.1, libnmdesktopbase.so.1, libnm.so.1 — all reconstructed. The calculator
stack (libsciparser.so, libscical.so, the scical app) and rmanager were added to the
program. libfreetype is a different version from the tree source, so it stays a vendor
binary. This file keeps the librecorder/libnmdesktopbase detail logs and the tooling
notes; the per-library RE logs and approximation audits are notes 11-15.

## Library status (2026-12-15)

Every target builds with the vendor toolchain (`mipseltools-gcc412-lnx26`, vendor flags:
`-O0 -fPIC` for the C libs, `-O2 -fPIC -DQWS -fno-exceptions -fno-rtti` for the Qt C++
libs, `-nodefaultlibs` link in the vendor NEEDED order) and passes `make check`
(NEEDED + export delta). Exceptions found by the 2026-12-15 audit: libscical's 8-line export
delta has fixable source causes (note 14), and the SciCal app's `make check` fails on 8 QGList
imports until main.cpp includes <qglist.h>.
The target is behaviour equivalence, not byte identity; each approximation-audit row is
classified CONFIRMED / FIXED / UNRESOLVED with its verification level.

**Independent audit 2026-12-15** ([../audit/README.md](../audit/README.md)): build and tool
numbers mostly reproduce, but the audit found LOGIC differences from the vendor that the
approximation audits had missed, in librecorder, libnmturnon, libnm, libscical, rmanager and
libqpe. The "audit 2026-12-15" column below summarises them. The C/F/U columns are the
pre-audit counts.

| lib / app | note | state | audit C/F/U | audit 2026-12-15 | remaining blockers |
|---|---|---|---|---|---|
| librecorder.so.1 | this file (28a) | done; 8 qemu scenarios identical (open-failure paths only, see below) | 3/0/4 | 4 LOGIC (open_dsp st_ino; fd leak; playbuffer count; wav_thread arg) | worker threads: product VM |
| libnmdesktopbase.so.1 | this file (28b) | done; shape 26/26 | — | none found | QWS runtime |
| libnmturnon.so.1 | 11 (28c, rounds 1-4) | done; exports/NEEDED identical | 10/0/3 (+1 N/A) | gotoPlayCarton 2 LOGIC; 3 UNRESOLVED code-identical | QWS paint/state |
| libnm.so.1 | 12 (29+) | done; 611-export survey + reconstruction | 11/0/29 | 12 LOGIC (partial audit) | QWS/device: NMStyle drawing, dialog layouts |
| libmadplayer.so | 13 | done; upstream libmad/libid3tag/madplay + vendor wrapper | 10/0/12 (+2 build-level, 4 N/A) | 1 DEAD (tty_filter); wrapper is in player.c's TU | threads + mode-1: product VM |
| libsciparser.so | 14 | done; difftests green (177-line case diff; 275968 formatter cases) | 16/6/0 | none found; difftests re-run green | — |
| libscical.so | 14 | C level difftest fully green (18 cases x 2000 trials x 3 seeds); Qt classes read-verified | 14/2/11 | 4 medium + 3 low LOGIC (Qt side) | QWS/device; vendor-UB deviations kept |
| scical app | 14 | done (shim); `make check` imports FAIL | 1 N/A | needs `#include <qglist.h>` | device |
| rmanager | 15 | 11 classes + main reconstructed, links over vendor libs | 0/0/41 (+6 N/A) | many LOGIC (moc tables, file ops) | QWS/product Qt/device |

Cross-cutting facts on record (details in the notes): qemu-mipsel mis-executes FP code
in static binaries of this toolchain (all difftests link dynamically); the vendor binaries
bind their GOT slots positionally to dynsym entries (no .rel.got) and reference strings
through a 0x60000 reference-point slot; vendor RPATHs (build-machine SDK paths) are not
reproduced (build metadata, not behaviour).

## librecorder.so.1 (round 28a)

Source: `opie-vendor/noah-libs/librecorder/librecorder.c` (+ Makefile).

- 26 exports plus 8 static functions in a stripped C library. The statics are playbuffer,
  wav_thread, play_loop, a dead sample converter at 0x2b3c, playfile_thread, two header
  writers and recfile_thread. cmp-dynfuncs sees 28 (26 + _init/_fini). Ours does not
  reproduce the converter, and none of the 8 statics matches in size (audit 2026-12-15).
  State lives in the library's own .data/.bss. The local GOT slot for the state holds 0x40000,
  which is the 64 KiB page of .data/.bss, not the address of .data (.data is at 0x451b0).
  That is why state accesses look like base+0x40000+0x5xxx in Ghidra.
- A different build, `QtPalmtop/3rdParty/librecorder.so.1.0.0` (35 defined dynsyms, no
  DestroyPlayWAVfast), also exists. The reconstruction targets the `lib/` copy.
- Ghidra: imported as `/vendor-librecorder.so` in the np1501 project; decompile by
  `scripts/ghidra-query.py decomp`. The local thread bodies are FUN_* names (Ghidra
  addresses = vaddr + 0x10000).
- Build: `-O0 -fPIC` matches the vendor's frame-pointer prologues (-O2 gave text 9.1 KB vs
  the vendor's 15.6 KB). Link: `g++ -nodefaultlibs -lqte -lstdc++ -lm -lgcc_s -lc`, which
  reproduces the vendor NEEDED list exactly.

Verification levels:
- exports: identical (26 functions, same names).
- NEEDED: identical (libqte, libstdc++, libm, libgcc_s, libc).
- sizes: 18 of 28 functions identical in size (incl. the 2 crt), the rest within
  -256..+144 bytes (getWavFileTime, test_wavefile, open_dsp, InitRecordWAV, ...). Size
  parity is secondary to behaviour.
- behaviour (runtime, qemu-user): `tests/librecorder/run-diff.sh` runs 8 scenarios
  (wavfile, mixer, statfs, opendsp, playfile, playmem, rec, seek) against both libraries.
  stdout identical; normalised syscall traces identical (`norm-strace.sh`).
  NOT covered: the worker threads (playfile_thread, wav_thread, recfile_thread,
  playbuffer, play_loop). qemu-user's clone() returns EINVAL with this glibc
  (linuxthreads), so pthread_create never starts a worker in the harness. Those bodies
  need a VM run (see "Open items").
  **Coverage correction (audit 2026-12-15):** qemu-user has no /dev/dsp, /dev/dsp0 or
  /dev/mixer. So InitPlayWAV and InitRecordWAV fail (`init=-1`), and no mixer or DSP
  configuration ioctl is ever issued. The only ioctl in all 8 traces is PausePlayWAV's on
  fd −1. The `rec` scenario writes no WAVE file, `seek` runs only the setters, and `opendsp`
  takes only the stat-fails path. `norm-strace.sh` strips return values; a stricter
  comparison that keeps them is also identical, apart from mmap sizes. The harness therefore
  covers the file parsers, statfs, the setters/getters and the open-failure paths. Everything
  else is verified by reading the disassembly only.

Vendor quirks kept (marked RE: in the source):
- Early returns in the worker threads leave `g_playing` set (IsPlayWAVOnIdle stays 0).
  This is confirmed by reading (vendor branches 15b4, 1838, 2e74, 2f7c/3084/3160).
- `open_dsp`: **corrected by the 2026-12-15 audit.** The vendor compares `st_ino` (struct stat
  offset 16), not `st_rdev`, and does not check st_dev. When stat() fails it compares against
  an uninitialised local. The reconstruction compares st_rdev with a `have_rdev` guard, which
  is a **deviation** (audit finding rec/D1). The harness only exercises the stat-fails path.

Known deviations found by the 2026-12-15 audit (not yet fixed in the source; details in
[../audit/2026-12-15/librecorder-nmdesktopbase.md](../audit/2026-12-15/librecorder-nmdesktopbase.md)):
- D2: on the DSP_SPEED failure path, `playfile_thread` in the vendor does not close the WAV fd;
  ours does.
- D6: the vendor prints `"+++++++ -1   ------- "` in playbuffer; ours lacks it.
- D7: the vendor's `g_play_fd` is in .bss (0), not −1. So DestroyPlayWAV before InitPlayWAV
  closes fd 0 in the vendor.
- D8: ours `wav_thread` reads past a 44-byte header array (UB); the vendor buffer is about 1 KB.
- D5: a dead vendor sample-converter static (0x2b3c) is not reproduced.
- Vendor RUNPATH points at a build machine's SDK path (`/home/<user>/sdk/...`); not
  reproduced (build metadata, not behaviour).

Open items:
1. Thread bodies: run the harness (or the `recorder` app) inside the product VM, where
   threads work, against the vendor and reconstructed libraries; compare ftrace.
2. `wav_thread` calls `test_wavefile` with the header pointer as the first argument and
   a stale second register. Ours passes the header for both. Check in the VM whether the
   vendor's stale register holds the header address (if not, the vendor's in-memory
   playback never parses the header).
   **Static result (audit 2026-12-15, not run):** the last call before test_wavefile is
   memcpy(hdr+26, buf+26, 18). The device glibc 2.3.6 memcpy leaves a1 = src+n, so the stale
   argument is `a->buf + 44`. The vendor therefore validates the PCM bytes after the header,
   and in-memory playback normally fails. No firmware binary calls `wav_set_filestream`.
3. `playbuffer`: **resolved by reading (audit 2026-12-15).** The vendor's write count and
   `len` decrement both come from stack slot 44(s8), which the function never writes (an
   uninitialised local). The computed chunk is used only for memcpy. Ours uses `chunk`, which
   is a deviation that depends on a vendor UB value.

## libnmdesktopbase.so.1 (round 28b)

Source: `opie-vendor/noah-libs/libnmdesktopbase/` (nmdesktopbase.h/.cpp, Makefile; moc from
the Qt 2.3.10 tree). 26 functions, 2.4 KB of code; the NMDesktopBase base class of the desktop
plugin (libnmdesktop.so), whose virtuals are empty stubs in the vendor build.

- Build flags: `-O2 -fPIC -DQWS -fno-exceptions -fno-rtti` (the opie mkspec flags; with RTTI
  the build adds typeinfo exports the vendor does not have).
- Verification levels:
  - exports and NEEDED: identical.
  - sizes: all 26 identical.
  - code, shape (opcodes and registers, all immediates and branch targets masked):
    26 of 26 identical (`np1501/scripts/cmp-dynfuncs.py ... --shape`).
  - exact bytes: 12 of 26 (differences are GP-relative slots and string/vtable addresses,
    which follow the link layout; .rodata starts 0x70 bytes later in the vendor).
  - runtime: not run. NMDesktopBase needs a QWS server; the surface is empty virtuals plus
    the moc signal.
- The vendor's QPaintDevice secondary vptr is at _ZTV+440, i.e. 110 words including the two
  header words of each part, so the primary part has 106 virtual slots. The 2026-12-15 audit
  verified both vtables entry by entry through relocations and found no logic discrepancies in
  this library.
  A virtual clickStatusIcon adds a slot (+444), so the signal is non-virtual.

Tree fix (same round): core/launcher/nm/nmdesktopbase.h declared clickStatusIcon as a
virtual, so moc did not register it and launcher.cpp's connect(SIGNAL(clickStatusIcon(int,int)))
would fail at runtime. It is now a signal. The virtual slots before it are unchanged.

## Tools

- `np1501/scripts/cmp-dynfuncs.py VENDOR.so OURS.so [--disasm|--shape]`: per-function
  comparison by .dynsym name (works on stripped binaries). Default compares bytes; --disasm
  masks GP-relative slots and layout-dependent immediates; --shape masks all immediates and
  branch targets (opcode/register shape only). Needs the MIPS toolchain on PATH.
- `np1501/scripts/cmp-callseq.py`: callee sequence per function. Caveats (audit 2026-12-15):
  - It ignores `jr t9` tail calls, so a function that differs only in its tail call shows as
    identical.
  - Like any callee-multiset check, it cannot see which member or argument is passed
    (libnmturnon gotoPlayCarton passed it with two wrong fields).

## Approximation audit, round 2 (librecorder)

Scope: the 8 `RE:` markers in `opie-vendor/noah-libs/librecorder/librecorder.c`. The oracle is
`tests/librecorder/run-diff.sh` (8 scenarios, qemu-user). No code change this round.

| Item (librecorder.c) | Class | Evidence |
|---|---|---|
| header note (:7) | N/A | Not an approximation. |
| jz driver ioctls, OSS names (:22) | CONFIRMED | Normalised syscall traces identical in all 8 scenarios (mixer and opendsp included). |
| test_wavefile gets the header pointer and a stale second register (:274) | UNRESOLVED | wav_thread runs only in a product VM (qemu-user cannot clone here); Open item 2. |
| early return in the playback thread leaves g_playing set (:303) | UNRESOLVED | Thread body; reading only. |
| early return in the thread (:323) | UNRESOLVED | Same. |
| early return in the record thread (:413) | UNRESOLVED | Same. |
| placeholder data length -2 until finalised (:616) | CONFIRMED | `rec` scenario: stdout, traces and the written WAVE file identical. |
| device number unset when stat() fails (:802) | CONFIRMED | Found by the harness (fd 2 matched an open pipe) and fixed; `opendsp` scenario identical. |

Numbers: 8 markers; N/A 1, CONFIRMED 3, UNRESOLVED 4. Blocker for the 4 unresolved: the worker
threads cannot be created under qemu-user (EINVAL with this glibc); the product VM run (Open
items 1 and 2) is the only way to test them.

**Corrections from the 2026-12-15 audit** (the table above is kept as written):
- `:22` ioctls: the traces contain **no** mixer or DSP-configuration ioctl, because the devices
  are absent under qemu. Re-classed as CONFIRMED by reading: all ioctl numbers and arguments
  match the disassembly (0xc0044d00, 0x40044d00, 0x20005000, 0x20005001, 0xc0045002,
  0xc0045003, 0xc0045005).
- `:616` −2 placeholder: **no WAVE file is written** in the `rec` scenario. Re-classed as
  CONFIRMED by reading (vendor 3a3c `li v0,-2` passed to the header writer).
- `:303`/`:323` are in wav_thread, and `:413` is in **playfile_thread**, not the record thread.
  All three are CONFIRMED by reading (the vendor branches skip the g_playing store). Runtime is
  still untested.
- `:274` stale register: statically resolved as `a->buf+44`, which is a deviation (Open item 2).
- `:802` open_dsp: the vendor compares st_ino, not st_rdev. The reconstruction **deviates**
  (rec/D1); it is not CONFIRMED.
- Revised: N/A 1, CONFIRMED (read) 6, deviating 2, runtime-verified 0 beyond the open-failure
  paths.

## Imports check in every noah-libs Makefile (opie-vendor c6d33ce59, 2026-12-18)

`make check VENDOR=...` now compares imported symbols as well as NEEDED and exports, in all
seven libraries (only libnm had it before). The earlier claim that "a manual comparison
found the other noah-libs imports identical" (audit README, libnm imports row) was **false**
for libscical, libsciparser and libmadplayer. libscical and libsciparser are fixed (notes/14).
libmadplayer filters `memcmp` out of the vendor list: the vendor's libid3tag was built by
gcc 3.3.1, which folds strcmp against 4-letter frame IDs into memcmp (12 sites). gcc 4.1.2
keeps strcmp, with the same behaviour. All seven now report NEEDED, exports and imports
identical.
