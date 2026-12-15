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
