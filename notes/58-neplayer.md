# 58 — neplayer (动画演示, the vendor's .nwf animation player): reconstruction in progress

`bin/neplayer` plays `.nwf` movies: 动画演示 of HandBookcase, 学习指引 of VLE and VLO,
the help of engspirit. It needs nine libraries of the vendor's own:

| library | what it is | state |
|---|---|---|
| libOSAL | threads, semaphores, timers | done, 35/35 |
| libAbstractLayer | a Windows-like layer over Qt: DC, fonts, bitmaps, files, media | done, 182/182 |
| libGetRandomWordListEngine | word lists out of a dictionary | done, 5/5 |
| libNeplayerEngine | movies, messages, rich text | done, 131/132 |
| libnflash_nor_ctrl, libnflash_ctrl | the controls in a movie | not begun |
| libnepexam, libNepStudyWords | exercises, word study | not begun |
| libNMqHWInput | handwriting input; neplayer uses one class of it | not begun |

`NEClassical` and `NEStudy` are one binary and share about 55 KB of code with neplayer.

**Not touched:** `lib/libplayer.so`, the Flash player with the `swf_*` functions. Its origin and
licence are unknown. Only `bin/flash` and konqueror use it; nothing here does.

Sources: `opie-vendor/noah-libs/<library>/` (`make`, `make check`, `make sweep`, `make fd F=<sym>`).

## Checks (2026-12-23)

`make check` (NEEDED, SONAME, RPATH, exports, imports) is identical for all four. Strict
comparison of all functions, unexported ones included:

- **libOSAL, libAbstractLayer, libGetRandomWordListEngine:** every function identical, every loaded
  section byte-identical (libOSAL but for one byte in .dynamic).
- **libNeplayerEngine: 131 of 132.** .data, .data.rel.ro, .bss and .dynstr are byte-identical, the
  functions are in the vendor's order, and all addresses built from the GOT's local entries (140)
  were compared as section and offset.
  - `NM_RichText_Typeset`: the vendor compares `len - i - n` with 6 and does nothing with the
    result (12 instructions); about 100 ways to write that were tried, the compiler drops them all.
    All other instructions are identical. As the code behind it lies lower, one constant that
    depends on the position differs in `~T_RowInfo()`; it is counted as identical.
  - Two constants in .rodata, the colour table and a zero rectangle, are in the other order.
- g++ of a 64-bit host accepts the libNeplayerEngine sources (syntax check only); no pointer is
  kept in an integer.

### What made functions identical

- **libNeplayerEngine was compiled without `-DQWS`**, that is with Qt's X11 declarations, where
  QPixmap is 4 bytes larger than on the device. Its copies of `QPixmap::width()` and `height()`
  read the wrong member. It works because libAbstractLayer, compiled correctly, is linked
  first and its copies are the ones used. libnflash_ctrl, libnflash_nor_ctrl and libnepexam
  have the same fault.
- **Signedness shows at -O0:** a conversion between signed and unsigned, or between pointer types,
  is an extra `move`; one between `int` and `long` is not.
- **The balance of a `switch` shows cases that do nothing:** the tree for 7 values has another root
  than that for 8, so one more ignored message must exist; which one can't be seen.
- **The order of functions** of g++ 4.1 at -O0 follows the call graph and can be computed.

### Vendor data

The three glyph tables of libNeplayerEngine (pinyin, phonetics, symbols) are not in the source:
`glyphs.py` makes `glyphs.inc` from the vendor's library at build time (git-ignored).
`md5.cpp` is RSA's published MD5 of 1990 with its notice.

## The movies

`.nwf` starts with 64 bytes: `NEPLAYER`, a version, screen and codec data, two bytes for the
protection. Then the number of parts and their offsets, 4 bytes each in `V1.00` and 3 in the other
version (`V0.99`): tags, instructions, five kinds of resources. The two versions have
separate instruction tables, 91 instructions together. The 159 shipped movies use 14 of them.

Command line: `neplayer FILE [offset length type]`; the last three count only when all are given.

## VM run (2026-12-23)

np1501 VM, the vendor's neplayer with the vendor's libraries and with our four (seen in
`/proc/PID/maps`): two movies, three screenshots each at the same moments, with taps between.
**All 6 pairs are identical.** Not exercised: links, exercises, tags, control movies, sound
(the VM has no /dev/dsp).

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly only.

- **libOSAL:** a thread frees its own handle when it ends, so the owner may use freed memory;
  `NM_Task_SetPriority` has its range test inverted and passes a `pthread_t` as a pid.
- **libAbstractLayer:** `NM_SetMemDCColorKey` copies with `bitBlt()` into a QImage cast to a paint
  device; `NM_GetWindowText` can write one byte past the buffer; the first call of each media
  function only loads its library and does nothing; `getCurTime` and `PauseMp3Play` test the
  pointer of another function; `NM_CreateLogFont` makes nothing for charset 0.
- **libGetRandomWordListEngine:** the words are not random but the following entries, then the
  preceding ones; the dictionary is never closed; a word of 100 bytes or more overruns a buffer.
- **libNeplayerEngine:**
  - The device hash for the protection is made from fixed texts ("OKWAP", "i885", one serial number).
  - `NM_Play` with a new file changes the file under the thread that still plays the old one.
  - The message queue is looked at before its semaphore is taken.
  - Tags of `V1.00` movies have 4 bytes but are read as 3. The search for the current tag starts
    behind the table (two bytes past the buffer) and leaves out the first entry.
  - Reading the head clears one byte more than it allocated.
  - `NM_DrawCustomChar` reads its table before it checks the type.
  - `newLink` returns nothing if there is no link; a link's length and width can be those of the
    call before.

**Correction:** the survey said that commands fall through to the case `MSG_CLOSE`. They do not.

## For a port (64-bit Linux, Windows)

| where | what |
|---|---|
| libOSAL | pthread, `sched_setscheduler`, SIGALRM timer: replace; the handle freed by its thread hurts more on a fast host |
| libAbstractLayer | `dlopen` of the media libraries by name; `NM_LONG` and `NM_DWORD` are 32 bits on every host |
| libNeplayerEngine | the file is opened twice, and the descriptor of `open()` is only closed again: leave it out; `(unsigned short *)&long` only works on little-endian hosts; a debug `printf` has `%x` for a pointer |
| QPixmap | compile everything with the same Qt declarations; the symbol order that saves the vendor's build must not be relied on |
| the program | `createNePlay`, `getXorValueForPlay`, `noah_decrypt`, all `NM_Inst*` and `NM_OnMsg_*` come from neplayer itself |
