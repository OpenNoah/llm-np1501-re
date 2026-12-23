# libmadplayer.so reconstruction (NP1501, JZ4740, MIPS o32)

Vendor binary: `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libmadplayer.so` (stripped,
231 FUNC + 28 OBJECT exports, no SONAME, NEEDED `libm.so.6 libc.so.6`).

Source: `opie-vendor/noah-libs/libmadplayer/` (Makefile, `make check VENDOR=<path>`).
Differential tests: `np1501/tests/libmadplayer/` (`run-diff.sh`, `harness.c`).

## What is in the binary

| Part | Upstream | Source in the tree | Notes |
|---|---|---|---|
| libmad | 0.15.1b (`mad_build` string, `mad_version`) | `mad/` | 39 exports; vendor patch: `mad.h` FPM line |
| libid3tag | 0.15.1b (`id3_build`, `id3_version`) | `id3tag/` | 126 exports; vendor patch: `util.c` zlib-free |
| madplay front end | 0.15.2b (`madplay_*` strings) | `madplay/` | 44 upstream exports + `madplayer` (= `main()`), patched |
| vendor wrapper | none | `mp3wrap.c`, `mp3wrap.h` | 19 exports (+ 2 hand-off objects and `reclaim_mem_hight`) |

The version strings are the upstream ones; the sources came from Debian's `*.orig.tar.gz`
of libmad 0.15.1b, libid3tag 0.15.1b and madplay 0.15.2b (the SourceForge paths did not
resolve). The Debian tarballs were not checked against upstream checksums.

### Compiler

The `.comment` section has 27 entries for GCC 3.3.1 and 25 for GCC 4.1.2. The evidence
matches that split:

- The libmad and libid3tag functions carry an unconditional GP prologue
  (`lui gp / addiu gp / addu gp,gp,t9`), including 46 leaf functions that never use GP.
  GCC 4.1.2 omits it in such functions. That is the 3.3.1 behaviour; the workspace has
  only 4.1.2, so those two families cannot be reproduced byte for byte.
- madplay matches GCC 4.1.2 at `-O0` exactly for its 44 upstream exports. The wrapper's
  code is of the same kind (7 of 20 functions identical; see the counts below).

## gcc 3.3.1 (2026-12-23): libmad and libid3tag identical

`scripts/build-gcc331.sh` builds cc1 of gcc 3.3.1 for mipsel-linux (GNU's source, one line patched
for current host compilers) and a wrapper that uses the 4.1.2 toolchain's assembler and
headers. With it **all 39 libmad and 126 libid3tag exports are identical** (`scripts/ncmp.py VENDOR
OURS id3 mad_`), and the imports are too (memcmp). Statements further down that this cannot be
done are superseded.

- libmad: `-O -fforce-mem -fthread-jumps ...` (its configure's list); libid3tag: `-O2`, compiled in
  its directory (`__FILE__` is "tag.c").
- cc1 alone does not define `__GNUC__`; without it the headers drop `noreturn` and every function
  with an assert() differs.
- The vendor's 3.3.1 objects have no usable symbol sizes: fdiff.sh reports false differences,
  ncmp.py takes our sizes and resolves the GOT.
- The 4.1.2 part (madplay and the player wrapper, -O0) is identical too, see the next section.
- Not identical: 7 static functions of libmad, which are not in the 165 (free_bitrate, receive,
  III_decode, III_scalefactors, III_scalefactors_lsf, III_exponents, III_huffdecode). They are
  upstream's text. What differs is what gcc's loop pass moves out of the loops, and one copied loop
  test. Its limit depends on the number of registers gcc may use: with a limit of 37 to 60 in place of our
  cc1's 65 or more free_bitrate is identical, so the vendor's compiler was configured a little
  differently. No combination of the optimization flags and no single other flag gives the rest.
- Other vendor files with 3.3.1 objects: libmpfr, libchshw (all of it), libprecise, libPLObjectImpl,
  HandBookcase, read, NEStudy, neplayer, WDJK, GDK, grammar, ChineseSearch, WikipediaSearch (2-5 objects each).

## The wrapper is in player.c's unit (2026-12-23)

- All 14 wrapper functions, mp3_thread and mp3_format_time, and every static function of madplay are
  identical. Measured on the whole .text, instruction by instruction in link order (madplay, the
  wrapper's unit, libmad, libid3tag; the Makefile has that order now): 51896 instructions, differences
  only in the 7 functions above and in padding.
- As the audit of 2026-12-15 found, the vendor's wrapper is a part of player.c with static state. The
  Makefile passes `-DMP3WRAP_IN_PLAYER`; player.c then includes mp3wrap.c, and mp3wrap.o has only
  get_free_mem and reclaim_mem, as in the vendor. Without the macro the two files build separately
  as before, with hidden state.
- Real differences fixed: decode_input_read's buffer is 40000 bytes (ours had 40008) of signed char,
  and the start and stop parameters of the wrapper's definitions are unsigned (their
  prototypes for the callers still say int; same calls). message() keeps upstream's body behind the vendor's
  `return 0;`. mp3_cmd is not volatile in the vendor; the source has volatile for newer compilers.
- run-diff.sh: all five scenarios identical (stdout, WAVE, PCM).

## Build

- `make` (all three upstream trees + `mp3wrap.c`), `make check VENDOR=...`.
- Flags: madplay `-O0 -fPIC -DHAVE_CONFIG_H -DDEBUG -DAUDIO_DEFAULT=audio_oss
  -Dmain=madplayer`; libmad `-DNDEBUG -DFPM_MIPS -DASO_INTERLEAVE2 -DASO_ZEROCHECK` and
  the configure `-O` list; libid3tag `-O`; the wrapper `-O0` with madplay's feature macros.
  (The MP_OPT/MAD_OPT/ID3_OPT variables pick the families' flags.)
- The vendor build strings fix the configuration: libmad `NDEBUG FPM_MIPS ASO_INTERLEAVE2
  ASO_ZEROCHECK`; madplay `DEBUG AUDIO_DEFAULT=audio_oss ENABLE_NLS`. `config.h` files are
  hand-written (no configure is run).
- Link: `-shared -nodefaultlibs -lm -lc`, no SONAME. pthread_*/sem_* stay undefined and
  resolve from the global scope (qpe), as the vendor's do. Our `.so` keeps its symbol table
  (345 KB; the vendor's is stripped at 324 KB).

## Verification

Exports and NEEDED: identical (`make check`): 231 FUNC + 28 OBJECT, same names and OBJECT
sizes; NEEDED `libm.so.6 libc.so.6`. Imports differ by one symbol, which the audit of
2026-12-15 found: the vendor imports `memcmp` and ours does not. It comes from 12 vendor
`memcmp` calls, 10 in `id3_compat_fixup` and 2 in tag.c. These match one-to-one the
`strcmp(id, "XXXX")` calls in our source, so GCC 3.3.1 folded them into memcmp. That is a
compiler artifact (inferred from the count match), not a source change.

**Independent audit 2026-12-15** ([../audit/2026-12-15/libmadplayer.md](../audit/2026-12-15/libmadplayer.md), partial):
- Build reproduces, byte-identical to the tree's .so.
- Strict comparison (immediates, strings, call targets, jump tables): 134 of 147 madplay
  functions are identical, and the 13 that differ have codegen explanations.
- **The vendor wrapper is compiled inside player.c**, not as a separate file. Evidence:
  - only `static` variables get the GOT-page + offset access form (replica compile);
  - the same addresses are accessed that way from both wrapper and player.c functions;
  - the vendor player.c assert line numbers are about 540 higher than ours.
- **Undocumented vendor patch:** `tty_filter`'s `stop:` calls `stop_audio(player, 0)`; upstream
  and ours pass 1 (player.c:2417). It is dead code (tty_filter is never installed).
- The harness was not re-run by the audit, and libmad/libid3tag were not compared against
  upstream function by function.

Function comparison. The vendor's dynsym sizes are 0 for the libmad exports and the
`cmp-dynfuncs.py` metric is not usable for them, so the comparison uses the vendor's
`.pdr` table (one entry per compiled function; a function ends at its last `jr $ra` plus the
delay slot). The GP prologue is skipped on both sides. Shape = opcodes and registers with
immediates, GOT offsets and branch targets masked.
**Metric caveat (audit 2026-12-15):** "ends at its last `jr $ra`" undercounts the GCC 3.3.1
objects, because they place out-of-line blocks after the epilogue. For example,
`id3_utf8_length` is 96 bytes by this metric and 688 by `.pdr` span. Using the span, the audit
measured libmad at 7 size-equal / 4 shape-equal and libid3tag at 10 / 5. The function counts
also differ (libmad 64 vendor vs 53 ours, libid3tag 156 vs 143) because GCC 4.1.2 inlines
statics. So the libmad/libid3tag rows below are not meaningful.

| Family | Functions | Size identical | Shape identical (size-equal) |
|---|---|---|---|
| madplay upstream-named exports | 44 | 44 | 44 of 44 |
| madplayer + wrapper exports | 20 | 7 | 7 of 7 (13 differ by 4..16 bytes) |
| libmad exports | 39 | 7 | 4 of 7 |
| libid3tag exports | 126 | 8 | 7 of 8 |

The provided `cmp-dynfuncs.py` on the 231 common FUNC names: bytes identical 8, shape
identical 32 (size differences from the zero vendor sizes and the GP prologue).

Local (static) madplay functions, by shape against the vendor's `.pdr` functions: the
unpatched ones match; patched ones are within a few instructions (`decode` 1656 bytes
identical in size; `play_one` 2520 vs 2524; `setup_filters` 348 vs 336 (prologue); `message`
52 = 52; `mp3_cmd_filter` 800 vs 792; `decode_input_read` 1796 vs 1872, mostly addressing of
the file-local state).
**Correction (audit 2026-12-15):** the vendor order is tty_filter → **mp3_cmd_filter** →
addfilter → setup_filters. With correct pairing, `addfilter` and `setup_filters` are identical;
the "348 vs 336" came from a misaligned pairing. The `decode_input_read` figures mix measures
(vendor span vs our size); with the GP prologue excluded they are vendor 1860, ours 1784.
`message()` matches in result, but the vendor keeps a 40-byte frame (unused locals).

Runtime (qemu-user, `np1501/tests/libmadplayer/run-diff.sh VENDOR OURS WORK MP3`):

| Scenario | What | Result |
|---|---|---|
| wrapper | InitMp3/DestroyMp3, idle queries, Stop/Pause/Continue idle, register_callback, reclaim_mem(0) | stdout identical |
| tags | `madplayer -T` (ID3 read, no output) | identical |
| decode | `madplayer -t 3 -o wave:` (plain file, mode 0) | WAVE identical (529,964 bytes) |
| seek | `madplayer -s 2 -t 3 -o wave:` | WAVE identical |
| buf | `playMp3Buf()` (synchronous, mode 2 XOR memory input); `/dev/dsp` and its ioctls faked by the harness | PCM identical (529,920 bytes; not silent) |

stdout, exit status, stderr (PIDs masked) and all written files compare equal for all five.

## Vendor code and patches

Upstream code is unchanged except the points below. Each is marked `RE:` in the source.
**Missed patch (audit 2026-12-15):** vendor `tty_filter` (0x15e18) calls `stop_audio(player, 0)`
at its `stop:` label; upstream passes 1. It is not reproduced and not marked, and it is dead in
the vendor because tty_filter is never installed.

madplay (`madplay/madplay.c`, `madplay/player.c`):

- `main()` (`madplayer`): `optind = 1` on entry; after `get_options()` it sets
  `mp3_decoder_player = &player` and `sem_post(mp3_decoder_threadSem)`; no version banner.
- `player_run()`: no `setup_tty()`; TTYCONTROL is cleared.
- `setup_filters()`: always adds `mp3_cmd_filter` (no TTYCONTROL test, result ignored).
- `mp3_cmd_filter()` (vendor 0x164d8): the upstream `tty_filter` switch, with `readkey` replaced
  by the wrapper's command byte. Cases: `s` stop, `p` pause, `f`/`>`/^N next, `b`/`<`/^P back,
  `q`/`Q`/^C quit, `r` seek (REPLAY). Info/time/gain keys are not handled.
- `message()`: stub returning 0 (the vendor prints nothing from madplay).
- `decode()`, `play_one()`: mode checks (fstat/mmap only for files; ID3 only in mode 0;
  the stdin/open and file-size/`reclaim_mem` block only for files).
- `decode_input_read()`: three sources by `mp3_mode`: plain `read()`; a byte range of a file
  XOR-decoded with `mp3_range.key`; a memory buffer XOR-decoded at copy time (in
  `mp3wrap.c`).

libid3tag (`id3tag/util.c`): `id3_util_compress()` allocates and resizes the upstream
size without deflating; `id3_util_decompress()` returns a `newlength` buffer. No zlib: the
vendor imports no `compress2`/`uncompress`.

libmad (`mad/mad.h`): the tarball's `mad.h` has `FPM_INTEL`; configure rewrites that line
from the FPM setting, here `FPM_MIPS`.

Wrapper (`mp3wrap.c`): the state is one block addressed from GOT slot 0x8b24c (value
0x90000; fields at negative offsets, e.g. the path at -0x4834, the command byte at -0x4530,
the callback at -0x4734, the playing flag at -0x4730, the membuf descriptor at -0x4854, the
range descriptor at -0x4844, the start/stop strings at -0x5c4c/-0x5c3c, the argv table at
-0x5dec). **Audit 2026-12-15:** this GOT-page + negative-offset form is how GCC addresses
*file-static* variables. The same addresses are used by player.c functions, so the vendor
wrapper and player.c are one translation unit (wrapper code placed at the top of player.c).
The thread entry is 0xb5e8 (the `pthread_create` start routine); the format helper
at 0xcc3c returns the address of a local buffer (RE: kept as is).

Command protocol: the wrapper writes one byte (`'p'`, `'q'`, `'r'`) and waits for madplay to
clear it. `'p'` pauses and resumes; `'q'` stops; `'r'` seeks (restart from `global_start`).

Constants recovered: `reclaim_mem_hight` initial value 0x4400 (KB), the default start/stop
strings "00:00:00.0" / "23:59:59.9", the argv template `madplayer -v -s START -t STOP PATH`.

## Open items

1. Playback threads are not run: qemu-user cannot clone (EINVAL under this glibc), so
   `playmp3`, `repeatPlaymp3`, `playABmp3`, `PlayMP3_File`, `PlayMp3File`, `PlayMP3_Buf` and
   the pause/stop/seek control path through the thread were verified by reading only.
   Mode 1 (`PlayMP3_File`/`PlayMp3File` range input) is not exercised at all. Needs a
   product-VM run comparing vendor and reconstruction (the `wrapper`/`buf` scenarios
   only cover the synchronous entry points).
2. libmad and libid3tag codegen: the vendor objects are GCC 3.3.1; the 4.1.2 build is
   semantically the same (same PCM, same tags on the tested inputs) but differs in size and
   shape (7 of 39 and 8 of 126 sizes). Only a GCC 3.3.1 toolchain would close this.
3. (Solved 2026-12-23, see above.) The wrapper's 13 non-matching functions differ by 4..16 bytes (branch layout and locals
   at -O0). `decode_input_read` is 76 bytes short because the file-local state is
   addressed through GOT bases in the vendor and as hidden globals here. (The audit of
   2026-12-15 explains why: the vendor state is file-static, in player.c's TU. Merging
   mp3wrap.c into player.c should reproduce the addressing.)
4. Vendor quirks kept, not fixed: `FUN_0001cc3c`-style formatter returns a local buffer;
   `setPlayerPostion()` has a 256-byte scratch buffer; the divisor in `getTotalTime()`
   is not checked; `PlayMp3File()` does not rewrite the time strings; the mode-2 `decode()`
   path reads an unset `stat` buffer (as the vendor does).
5. Our build is not stripped; the vendor's is. `LOCALEDIR` is the vendor's relative path
   (`../mp3decoder/mipsel/share/locale`); no message catalogue is shipped here.

## Commits

opie-vendor (branch noah-libs-work; these commits are not on master):

- `e2794cacf` upstream sources (as shipped in the Debian orig tarballs)
- `e427b569d` build configuration (Makefile, config.h, .gitignore)
- `a7646ecfc` vendor patches to the upstream sources
- `7910f4cd1` vendor wrapper (mp3wrap.c/.h)

## Approximation audit, round 2

Scope: the 26 real `RE:` markers in `opie-vendor/noah-libs/libmadplayer/` (the grep also
matches 7 `MAD_FLOW_IGNORE:` lines in mad/decoder.c, which are not markers). Oracle: the
`run-diff.sh` scenarios (`wrapper`, `tags`, `decode`, `seek`, `buf`). No code change.

| Item (file:line) | Class | Evidence |
|---|---|---|
| wrapper interface note (mp3wrap.h:5) | N/A | Interface note. |
| vendor quirks header (mp3wrap.c:16) | N/A | Header note. |
| command byte is signed (mp3wrap.c:39) | UNRESOLVED | Read by the playback thread (not run). |
| format helper returns a local buffer (mp3wrap.c:62) | UNRESOLVED | Helper not exercised by the scenarios. |
| vbr_frames without zero check (mp3wrap.c:120) | UNRESOLVED | Needs a VBR input with zero frames (not in the test set). |
| scratch buffer left over from the build (mp3wrap.c:137) | UNRESOLVED | No test observes it. |
| branch layout note (mp3wrap.c:151) | N/A | Layout only. |
| start/stop strings not rewritten in PlayMP3File (mp3wrap.c:382) | UNRESOLVED | PlayMp3File (mode 1) not exercised. |
| madplayer interface (player.c:90) | N/A | Interface note. |
| no messages from madplay (player.c:231) | CONFIRMED | stdout identical in all scenarios. |
| decode_input_read three sources (player.c:459) | UNRESOLVED (partly) | Modes 0 (`decode`, `seek`) and 2 (`buf`) identical; mode 1 (byte range, XOR key) not exercised. |
| buffer mode skips stat (player.c:1819) | CONFIRMED | `buf` scenario identical. |
| buffer mode has no input file (player.c:1925) | CONFIRMED | `buf` scenario identical. |
| size and reclaim memory before a file (player.c:1949) | CONFIRMED | `decode` scenario: identical WAVE output. |
| only for plain files (player.c:1983) | CONFIRMED | `decode` scenario. |
| command filter always installed (player.c:2457) | UNRESOLVED | Filter runs in the playback loop (thread); not run. |
| control filter replaces tty_filter (player.c:2466) | UNRESOLVED | Same. |
| setup_tty not called (player.c:2833) | CONFIRMED | No tty in the harness; all scenarios identical. |
| hand-off globals (madplay.c:59) | CONFIRMED | `wrapper` scenario identical. |
| getopt reset on each entry (madplay.c:747) | UNRESOLVED | Repeated madplayer() calls in one process not exercised. |
| publish the player to the wrapper (madplay.c:780) | CONFIRMED | Scenarios that enter madplayer (`decode`, `seek`) identical. |
| no version banner (madplay.c:788) | CONFIRMED | stdout identical. |
| zlib-free id3 compress (id3tag/util.c:29, :99) | UNRESOLVED | compress/decompress not exercised. |
| id3 decompress returns a newlength buffer (util.c:128) | UNRESOLVED | Same. |
| FPM_INTEL replaced by FPM_MIPS (mad/mad.h:28) | CONFIRMED | PCM output identical (`decode`, `seek`). |

Not markers, but approximations in the build: (a) libmad and libid3tag are GCC 3.3.1 in the
vendor and 4.1.2 here (sizes and shapes differ; same PCM and tags on the test inputs):
UNRESOLVED (toolchain not available). (b) playback threads (playmp3, repeatPlaymp3, playABmp3,
PlayMP3_File, PlayMp3File, PlayMP3_Buf): UNRESOLVED (qemu-user cannot clone; product-VM run
needed).

Numbers: 26 markers; N/A 4, CONFIRMED 10, UNRESOLVED 12; plus the two build-level items.
