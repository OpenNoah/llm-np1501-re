# Audit: librecorder.so.1 (round 28a) and libnmdesktopbase.so.1 (round 28b)

Read-only audit. Nothing in the repos was modified and nothing was committed. All work is in
`<scratch>/audit/rec-nmdb-private/`.
I used a private subdirectory because other agents share `audit/` and one of them overwrote my
first `v.dis`/`o.dis`.

Ground truth is objdump disassembly of the vendor binaries:
- `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/librecorder.so.1.0.0` (md5 1c3922d7…)
- `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libnmdesktopbase.so.1.0.0`

To read it I wrote an annotator, `rec-nmdb-private/annot.py`. It maps GOT slots to dynsym and
resolves local GOT page plus offset to .data/.bss/.rodata. Ghidra was not used.

Status: stopped on request. Tasks 1, 2 and 4 are done. Task 3 is done for every function, except
for the empirical direct-call experiment (see §5, UNFINISHED).

---

## 1. Build verification (Task 1): CONFIRMED

Both libraries were copied to scratch and built with the toolchain on PATH.
`QTLIBDIR`/`QTDIR` were given as absolute paths.

| check | librecorder | libnmdesktopbase |
|---|---|---|
| `make` | OK | OK (moc regenerated from the tree) |
| `make check` | "exports: identical", "NEEDED: identical" | same |
| `nm -D --defined-only` (independent of the Makefile's readelf) | identical: 36 symbols, 29 of them T | identical: 37 symbols, 20 of them T |
| `nm -D -u` | identical | identical |
| NEEDED | libqte.so.2, libstdc++.so.6, libm.so.6, libgcc_s.so.1, libc.so.6 | same |
| `cmp-dynfuncs.py` bytes | 2 identical, 16 differ, 10 size-differ (28 common) | 12/26 identical |
| `--disasm` | 2/16/10 | 18/26 |
| `--shape` | 18 identical, 0 differing, 10 size-differ | **26/26** |
| `cmp-callseq.py` | 28/28 identical | 26/26 identical |

- The build is reproducible: two independent builds give the same md5, 84c9b8b3….
- The size numbers in the notes are correct:
  - 18 of 28 dynsym functions are the same size.
  - Deltas run from −256 (getWavFileTime, 1360→1104) to +144 (test_wavefile, 1076→1220).
  - The other size differences: InitRecordWAV 1260/1244, RecordgetRecTime 92/96,
    getRecordMaxTime 212/180, getVolume 220/216, open_dsp 540/628, setVolume 204/220,
    wav_getCurTime 144/152, wav_getTotalTime 200/204.
- Vendor .text is 0x3cd0 (15.6 KB) ✓. Rebuilding the current source at -O2 gives .text 0x2450
  (9.1 KB) ✓. At -O0 ours is 0x3a30.
- libnmdesktopbase:
  - .text is 0x980 (≈2.4 KB) ✓.
  - Vendor .rodata starts 0x70 later (0x37a8 vs 0x3738) ✓.
  - .rodata bytes are identical.
  - Both vtables (`_ZTV13NMDesktopBase`, 119 words; `_ZTV6QGList`, 11 words) match entry for
    entry through relocations. Only their order inside .data.rel.ro differs.
  - The 8 functions that differ under `--disasm` differ only in string/data addresses.
  - The static init/fini (`_GLOBAL__I/D`, `__static_initialization_and_destruction_0`) are
    equivalent.
  - **Verdict: libnmdesktopbase has no logic discrepancies.**
- Minor: the Makefiles' `readelf -DWs | awk` export lists contain a stray "Name" header token.
  It appears on both sides, so it is harmless.

## 2. Differential harness (Task 2): REPRODUCED, but coverage is much narrower than the notes say

`run-diff.sh` was run from a copy, with `TC=` and `QTLIBS=` set, because the default paths are
relative to the script.

- All 8 scenarios: "stdout IDENTICAL".
- Normalised traces (`norm-strace.sh`) identical: wavfile 187 lines, mixer 114, statfs 115,
  opendsp 377, playfile 673, playmem 646, rec 656, seek 121.
- I also ran a stricter normalisation that keeps return values. It is identical apart from the
  library's own mmap/mprotect sizes. Note that `norm-strace.sh` deletes return values
  (`s/ = [^ ]+( .*)?$//`).

What the runs actually exercise on this host:

- **No `/dev/dsp`, `/dev/dsp0` or `/dev/mixer` exist.** Every `open("/dev/dsp…")` and
  `open("/dev/mixer")` returns ENOENT. As a result:
  - InitPlayWAV and InitRecordWAV fail (the scenarios print `init=-1`).
  - No mixer ioctl is ever issued (`volume=0` comes from the open-failure path).
  - No DSP_SPEED/SETFMT/STEREO/SYNC ioctl is ever issued.
  - The only ioctl in all 8 traces is `ioctl(-1, 0x20005000)` from PausePlayWAV, which fails
    with EBADF.
- clone() → EINVAL (confirmed), so no worker runs. That rules out wav_thread, playfile_thread,
  play_loop, playbuffer and recfile_thread.
- **The `rec` scenario writes no WAVE file.** `run-rec/` is empty for both vendor and ours,
  because recfile_thread never runs and InitRecordWAV failed anyway.
- In `seek`, only the two setters run. The seek arithmetic in play_loop is never reached.
- The `opendsp` scenario only takes the stat()-fails path.

So the runtime harness covers:
- getWavFileTime / test_wavefile (on files)
- statfs / getRecordMaxTime
- open_dsp on the stat-fail path
- the setters/getters
- the open-failure paths of Init*/setVolume/getVolume
- Pause/Continue/Destroy with fd −1

Everything else is verified by reading only, which this audit did (below).

## 3. Logic audit, function by function (Task 3)

### Vendor layout used as evidence

Vendor locals and globals (data accessed through GOTlocal[3]=0x40000 plus an offset):

| vendor address | meaning | ours |
|---|---|---|
| .bss 0x45280 | g_stereo | |
| 0x45284 | g_playing | |
| 0x45288 | g_loop | |
| 0x4528c | g_stream | |
| 0x45290 | g_seek_req | |
| 0x45294 | g_pos_req | |
| 0x45298 | g_play_state (byte) | |
| 0x4529c | g_play_name[256] | |
| 0x4539c | wav arg {buf, len} | |
| 0x453a4 | g_bits | |
| 0x453a8 | g_remaining | |
| 0x453ac | g_total | |
| **0x453b0** | **g_play_fd (.bss, initial 0)** | initialised to −1 |
| 0x453b4 | g_pos_val | |
| **0x453b8** | **one pthread_t shared by PlayWAVFile and wav_set_filestream** | separate g_play_tid / g_wav_tid |
| 0x453c0 | g_rec_tid | |
| 0x453c4 | g_rec_state (byte) | |
| 0x453d4 | g_rec_bytes | |
| 0x453d8 | g_rec_name[256] | |
| **.data 0x451c0** | **g_rate = 16000** | .bss, 0 |
| **0x451c4** | **g_seek_factor = 1.0f (0x3f800000)** | .bss, 0 |
| 0x451d0 | g_rec_fd = −1 | |

Vendor local (static) functions, by address:

| address | function | size |
|---|---|---|
| 0x1018 | playbuffer | 796 |
| 0x1334 | wav_thread | 1396 |
| 0x20c8 | play_loop | 1600 |
| **0x2b3c** | **an extra, unnamed sample-converter helper** | 344 |
| 0x2c94 | playfile_thread | 1352 |
| 0x37d0 / 0x38b8 | write_header ×2 | 232 each |
| 0x39a0 | recfile_thread | 1244 |
| 0x4960 / 0x4980 | stat/fstat wrappers (`__xstat`/`__fxstat`, ver 3) | |

Ours: playbuffer 692, wav_thread 1392, play_loop 1264, playfile_thread 1376, write_header 276
each, recfile_thread 1284. **None of the 8 static functions matches in size, and the converter
does not exist in ours.**

### Discrepancies (most important first)

| # | Function | Vendor evidence | Source | Severity |
|---|---|---|---|---|
| D1 | `open_dsp` compares the **inode number, not st_rdev** | stat buffer at s8+36; saves `lw v0,52(s8)` (offset 16) at 47c0; loop compares `lw v1,52(s8)` with the saved value at 4804/4810. With this toolchain's `struct stat`, offset 16 is `st_ino` and `st_rdev` is at 36 (checked with offsetof: st_ino=0x10, st_rdev=0x24, sizeof=0x90). Ours reads offset 36 (st_rdev, `lw v0,84(s8)` with buffer at s8+48). | librecorder.c:795-812 (and the RE: comment at :802-803) | **Logic difference.** The vendor returns an already-open fd whose st_ino equals /dev/dsp's inode, without checking st_dev, so it can match an unrelated file on another filesystem. Ours matches any fd on the same char device, and without the have_rdev guard would match pipes (st_rdev 0). On stat failure the vendor compares against an **uninitialised** stack slot (28(s8) is never written), not "nothing". |
| D2 | `playfile_thread`, DSP_SPEED failure path | 30c8..3160: perror, close(g_play_fd), g_play_fd=−1, printf, then `b 31c0`. **No close(fd).** The SAMPLESIZE/SETFMT/STEREO paths do close fd (2e48/2f54/305c). Call sequence: vendor `…printf play_loop close`, ours `…printf close play_loop close`. | librecorder.c:439-441 (`if (fd != 0) close(fd);`) | Logic difference, minor: the vendor leaks the WAV file fd on this path. Untestable under qemu. |
| D3 | `playbuffer`: write count / subtraction (open item 3) **resolved by reading** | The count passed to write() and subtracted from len is the stack slot **44(s8)**, which FUN_1018 never writes (an **uninitialised local**): `lw v0,44(s8)` → 40(s8) → write a2 (1214-1248); `subu len,len,44(s8)` (1298-12a8). The computed chunk (36(s8) = min(len,1024)) is used only for memcpy. | librecorder.c:256-268 (ours uses `chunk` throughout) | Logic difference that depends on a vendor UB value. ⚠ Speculation: if the slot is 0 (for example a fresh thread stack), the vendor writes 0 bytes forever until StopPlayWAV. Moot if D4 holds. |
| D4 | `wav_thread` → `test_wavefile` stale a1 (open item 2) **resolved statically** | The last call before `jalr test_wavefile` (14c0) is memcpy(hdr+26, buf+26, 18) at 1494. a1 is not touched afterwards; a0 = hdr (s8+28). The device glibc 2.3.6 memcpy (`fullrootfs/lib/libc-2.3.6.so` @0x7ecc0) advances a1 by the bytes copied on every path, so on return **a1 = a->buf + 44**. | librecorder.c:274-276, :295 | **Logic difference (inferred, not run).** The vendor calls `test_wavefile(fd=(int)&hdr, hdr=a->buf+44)`. read/lseek on a stack address as fd → EBADF, so it then validates the bytes *after* the header (the PCM data). For a normal in-memory WAV this returns −1, so the vendor never plays and clears g_playing. Ours parses the real header and plays. |
| D5 | Missing static helper at vendor 0x2b3c (344 B) | A converter `(buf, n, char a, char b)`: shift = (a!=0)+(b!=0); if b, src++ and add 0x80; n >>= shift; byte copy with stride; returns the new count. Called from playbuffer (11f8) and play_loop (2284) only when the locals 33(s8)/32(s8) are non-zero, and those are set to 0 and never changed. | not present | Dead code in the vendor, so no behaviour impact. It is still a missing function, and the notes say nothing about it. |
| D6 | `playbuffer`: missing string `"+++++++ -1   ------- "` | 12b4-12e4: when len ≤ 0, if 44(s8) == −1 then puts("+++++++ -1   ------- "); then len = 0. The string is in vendor .rodata and absent from ours (the only unique-string difference). | librecorder.c:257-260 | Logic difference, minor (one diagnostic line; depends on the D3 slot). |
| D7 | Initial values of globals | vendor .data: g_rate=16000, g_seek_factor=1.0f, g_rec_fd=−1; **g_play_fd is in .bss (0)**. Ours: g_play_fd=−1 (.data), g_rate=0, g_seek_factor=0. | librecorder.c:50-55 | g_play_fd is observable before InitPlayWAV: the vendor's DestroyPlayWAV[fast] would close(0) and print "…dsp close"; PausePlayWAV ioctls fd 0; ours does nothing or uses −1. Low severity (API misuse). g_rate and g_seek_factor are cosmetic (always written before use). |
| D8 | `wav_thread` buffer sizes | The vendor header buffer is s8+28..1052 (≈1 KB). Ours is `unsigned char hdr[44]`, but test_wavefile's fact path reads hdr[12]/hdr[13] (offsets 48-55). | librecorder.c:280 | Ours reads past the end of the 44-byte array (UB) when hdr[9] ≠ 'data'. Low severity. Using 1024 bytes would remove it. |
| D9 | Shared pthread_t | PlayWAVFile (33c8/3408) and wav_set_filestream (190c/194c) both use 0x453b8. | librecorder.c:59, :68 | Cosmetic (detach right after create). |
| D10 | Thread return values | wav_thread returns −1 on the SAMPLESIZE error and 0 elsewhere; playfile_thread returns −1 on the SAMPLESIZE error and 0 elsewhere; recfile_thread returns 0. Ours returns NULL. | | Cosmetic (detached threads). |
| D11 | `getWavFileTime` memset size | memset(buf, 0, **1024**) (1ba0); ours 256. | librecorder.c:180-183 | Cosmetic (stack only). |
| D12 | `InitRecordWAV` | The vendor stores g_rec_state=0 twice (3ea4, 3ebc). | | Cosmetic. |

### Matches (checked line by line against the disassembly)

These match in control flow, callees, argument values, constants and global effects:

- **setVolume, getVolume:** "/dev/mixer" O_RDWR; 0xc0044d00 and 0x40044d00; `(v<<8)|v`; `(v>>8)&0xff` with sra.
- **test_wavefile:**
  - RIFF/WAVE/fmt /data/fact constants
  - the lhu-based checks
  - byte-rate check with mult
  - g_remaining = hdr[10] or hdr[13]
  - return −1/0
- **getWavFileTime:** as test_wavefile, plus close placement, bgtz guard and divu.
- **wav_set_filestream, wav_seek, set_playwav_position.**
- **wav_getCurTime, wav_getTotalTime:** /32000 by magic 0x10624dd3>>11; up to 11 sleeps of 10 ms.
- **play_loop:**
  - the leftover-offset variable is always 0, so it is equivalent
  - seek: float math with unsigned→double (2^32 fix at .rodata 0x4d60) → float, float→unsigned via 2^31 at 0x4d68
  - position: lseek(pos*3200)
  - end: g_remaining = 0
- **playfile_thread:**
  - open(arg, 0, 0)
  - test_wavefile(fd, hdr)
  - the 4 ioctls 0xc0045005 ×2, 0xc0045003, 0xc0045002 with &g_bits, &16, &g_stereo, &g_rate
  - all 4 error paths skip g_playing=0 (as ours does; only the first is marked RE:)
  - except D2
- **InitPlayWAV, PlayWAVFile, DestroyPlayWAVfast, DestroyPlayWAV, Stop/Pause/Continue PlayWAV:** PAUSE 0x20005000 with arg 0.
- **IsPlayWAVOnIdle.**
- **write_header ×2:** byte-identical to each other in the vendor; same field values as ours.
- **recfile_thread:**
  - open flags 769 = O_WRONLY|O_CREAT|O_TRUNC, mode 0666
  - −2 placeholder
  - the loop, the n == −1 path, the write-error path
  - finish: printf, lseek, header_final, close g_rec_fd
- **InitRecordWAV:** SYNC 0x20005001 with arg 0; SPEED with &16000; SAMPLESIZE with &16; STEREO with &0.
- **RecordWAVFile, Stop/Pause/Continue/DestroyRecordWAV, RecordgetRecTime.**
- **getRecordMaxTime:** f_bsize at +4, f_bavail at +28 (checked with offsetof); signed (bavail*bsize)/32000.

Static-function call sequences are identical except playbuffer (D5, D6), play_loop (D5) and
playfile_thread (D2). Exported preemptible calls (test_wavefile, open_dsp, StopPlayWAV,
StopRecordWAV through the GOT) are identical, per cmp-callseq 28/28.

Who uses these entry points:
- No firmware binary under `fullrootfs` names `wav_set_filestream` or `open_dsp` in its strings.
  D4 and D3 therefore have no in-firmware consumer.
- PlayWAVFile/RecordWAVFile are used by recorder, audio, libnmdesktop, eboker and others, so D2,
  D1 and D7 are reachable.

## 4. Notes accuracy (Task 4): proposed corrections to `np1501/notes/10-noah-libs.md`

1. **Line 47:** "28 functions (26 exports + 2 crt)" counts only .dynsym FUNC entries.
   - Proposed: "26 exports plus 8 static functions (playbuffer, wav_thread, play_loop, a dead
     sample-converter at 0x2b3c, playfile_thread, two header writers, recfile_thread) and crt
     helpers; cmp-dynfuncs sees 28 (26 + _init/_fini)."
   - Also add that the source has 33 functions; the converter is not reproduced.
2. **Lines 47-49:** "the GOT slot for the state holds 0x40000, the link-time vaddr of .data" is
   wrong.
   - .data is at 0x451b0 and .bss at 0x45270. 0x40000 is the 64 KiB page value in local GOT
     entry 3. State is page + 0x5xxx.
   - Proposed: "…holds 0x40000, the 64K page of .data/.bss (state at 0x40000+0x51c0..0x53d8)".
3. **Lines 60-62:** add that none of the 8 static functions matches in size (sizes listed above).
   Size parity covers exports only.
4. **Lines 63-65:** the behaviour claims need rewording.
   - Add: "/dev/dsp and /dev/mixer do not exist under qemu-user, so InitPlayWAV/InitRecordWAV
     fail and no mixer/DSP configuration ioctl is ever issued; the only ioctl in the traces is
     PausePlayWAV's on fd −1."
   - Also: "norm-strace.sh strips return values" (a stricter comparison that keeps return
     values is also identical apart from mmap sizes).
5. **Line 73 and source :802:** "leaves its device number unset" should read "compares
   **st_ino** (struct stat offset 16), not st_rdev; on stat failure it compares against an
   uninitialised local".
   - The "so nothing matches then" in the source comment is speculation.
   - Mark the reconstruction as deviating (D1).
6. **Open item 2:** add the static result (D4). The vendor's stale a1 = a->buf+44 (glibc 2.3.6
   memcpy leaves a1 = src+n). The vendor therefore validates the PCM bytes after the header, and
   in-memory playback normally fails. Pending VM confirmation. No firmware binary calls
   wav_set_filestream.
7. **Open item 3:** replace "not recovered by Ghidra" with "the vendor uses an uninitialised
   local (stack 44(s8)) as both the write count and the decrement; ours uses chunk (deviation)".
   Also note the missing "+++++++ -1   ------- " diagnostic (D6).
8. Add the new findings D2 (fd leak on the SPEED error) and D7 (g_play_fd is 0, not −1, before
   InitPlayWAV) as known deviations.
9. **Audit table, row ":616 placeholder -2 CONFIRMED – `rec` scenario: stdout, traces and the
   written WAVE file identical":** false. No WAVE file is written (the thread never runs and
   InitRecordWAV fails).
   - Re-class as CONFIRMED (read): vendor 3a3c `li v0,-2` passed to the header writer at
     3a44-3a54.
10. **Row ":22 jz driver ioctls … CONFIRMED – traces identical (mixer and opendsp included)":**
    the traces contain no mixer or DSP-configuration ioctl.
    - Re-class as CONFIRMED (read). All ioctl numbers and argument values match the vendor
      disassembly: 0xc0044d00, 0x40044d00, 0x20005000, 0x20005001, 0xc0045002, 0xc0045003,
      0xc0045005.
11. **Row ":413 early return in the record thread":** line 413 is in **playfile_thread**. The
    record thread does not touch g_playing.
    - Also :303 and :323 are both in wav_thread (memory playback).
    - These three can be upgraded to CONFIRMED (read). The vendor branches at 15b4, 1838, 2e74
      and 2f7c/3084/3160 skip the g_playing=0 store. Runtime is still untested.
12. **Line 106 (nmdesktopbase):** "primary vtable has 110 entries". To be precise: the
    secondary vptr points at _ZTV+0x1b8 (440 = 110 words, counting the 2 header words of each
    part). The primary part has 106 virtual slots. The vtables are otherwise verified identical
    through relocations.
13. **Missing context:** `fullrootfs/mnt/ProgFS/QtPalmtop/3rdParty/librecorder.so.1.0.0`
    (44 KB, md5 9b561469…) is a different build. It has 35 defined dynsyms and no
    DestroyPlayWAVfast. The reconstruction targets the `lib/` copy; worth a line in the notes.
14. **Source comment librecorder.c:275-276:** "Behaviour is checked by the differential run" is
    false for wav_thread, which never runs in the harness.
15. **Tooling:** `run-diff.sh` defaults (TC/QTLIBS) are relative to the script, so they break
    when it is copied. That is fine in-tree; worth a line.

Not verified: that the Ghidra project contains `/vendor-librecorder.so` (I did not touch the
shared project), and the libnmdesktopbase runtime (needs QWS). That item's claims are otherwise
accurate.

## 5. UNFINISHED / not checked

- **Direct-call experiment (unfinished).** The goal was to call the vendor's local wav_thread
  (base+0x1334) on the main thread under qemu, with an LD_PRELOAD fake `ioctl`. Mode 0 uses a
  normal WAV; mode 1 puts a second valid header at +44 to probe D4 empirically.
  - The harness and shim are built (`rec-nmdb-private/exp/wavexp.c`, `fakeioctl.c`).
  - With `-L fullrootfs`, dlopen failed with "libqte.so.2: cannot open shared object file". Not
    resolved. Next try: `-L <toolchain>` with `LD_LIBRARY_PATH=qt-2.3.10/lib`, as run-diff.sh
    does.
  - D3 and D4 are therefore read and statically inferred only.
- The product-VM run (notes' open item 1) was not attempted.
- libnmdesktopbase: QWS runtime not run. Code-level equivalence is complete.
