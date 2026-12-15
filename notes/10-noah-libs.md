# Vendor-only libraries: reconstruction program

Goal: rebuild the vendor-only libraries from their binaries so native apps can link
against them with the vendor interface. Source lives in the opie-vendor tree under
`noah-libs/<lib>/`; differential tests live in `np1501/tests/<lib>/`.

Targets (from qpe NEEDED, notes/02-vendor-firmware.md): librecorder.so.1 (done here),
libmadplayer.so, libnmturnon.so.1, libnmdesktopbase.so.1, libnm.so.1. libfreetype is a
different version from the tree source, so it stays a vendor binary.

## librecorder.so.1 (round 28a)

Source: `opie-vendor/noah-libs/librecorder/librecorder.c` (+ Makefile).

- 28 functions (26 exports + 2 crt) in a stripped C library; state lives in the library's
  own .data/.bss (the GOT slot for the state holds 0x40000, the link-time vaddr of .data,
  which is why the state accesses look like base+0x40000+offset in Ghidra).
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

Vendor quirks kept (marked RE: in the source):
- Early returns in the worker threads leave `g_playing` set (IsPlayWAVOnIdle stays 0).
- `open_dsp` leaves its device number unset when stat() fails; the reconstruction tracks
  that with `have_rdev` so a zero st_rdev can't match an open pipe. Found by the harness
  (fd 2 was matched before the fix).
- Vendor RUNPATH points at a build machine's SDK path (`/home/<user>/sdk/...`); not
  reproduced (build metadata, not behaviour).

Open items:
1. Thread bodies: run the harness (or the `recorder` app) inside the product VM, where
   threads work, against the vendor and reconstructed libraries; compare ftrace.
2. `wav_thread` calls `test_wavefile` with the header pointer as the first argument and
   a stale second register. Ours passes the header for both. Check in the VM whether the
   vendor's stale register holds the header address (if not, the vendor's in-memory
   playback never parses the header).
3. `playbuffer`: the vendor's write-count variable is not recovered by Ghidra; the
   reconstruction uses `chunk` for both the write count and the subtraction.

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
- The vendor's primary vtable has 110 entries (the QPaintDevice secondary vptr is at +440).
  A virtual clickStatusIcon adds a slot (+444), so the signal is non-virtual.

Tree fix (same round): core/launcher/nm/nmdesktopbase.h declared clickStatusIcon as a
virtual, so moc did not register it and launcher.cpp's connect(SIGNAL(clickStatusIcon(int,int)))
would fail at runtime. It is now a signal. The virtual slots before it are unchanged.

## Tools

- `np1501/scripts/cmp-dynfuncs.py VENDOR.so OURS.so [--disasm|--shape]`: per-function
  comparison by .dynsym name (works on stripped binaries). Default compares bytes; --disasm
  masks GP-relative slots and layout-dependent immediates; --shape masks all immediates and
  branch targets (opcode/register shape only). Needs the MIPS toolchain on PATH.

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
