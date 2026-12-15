# libmadplayer audit (read-only) — PARTIAL, stopped on request

Auditor scratch: `<scratch>/audit/`
(build copy `mad-build/`, tools `tools/{fnlist,cmpall,pair,fdiff,jt,scmp,scmp2,vlines}.py`,
pairing `pairs.json`, vendor/ours disassembly `v.dis`/`o.dis`, `.pdr` function lists `v.fn`/`o.fn`).
No repo files were modified and nothing was committed.

Vendor = `np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/libmadplayer.so`.
Ours = build of `git archive HEAD noah-libs/libmadplayer` (opie-vendor branch `noah-libs-work`, HEAD 8ce8a3e16).

## 1. Build / make check — DONE

- `make` in the copy builds cleanly. The only warning is `mp3wrap.c:75: function returns address of local
  variable`, which is the documented quirk. The resulting `.so` is byte-identical to the
  `libmadplayer.so` left in the tree (345,523 bytes), so the build is deterministic.
- `make check VENDOR=…`: `NEEDED: identical (2 entries)` and `exports: identical (259 FUNC+OBJECT)`.
  - Recount: 231 FUNC + 28 OBJECT on both sides. OBJECT sizes are identical.
- **Import difference (not in notes):** the vendor imports `memcmp`; ours does not. All other
  undefined symbols match.
  - The 12 vendor `memcmp` calls are 10 in `id3_compat_fixup` and 2 in tag.c statics
    (0x32dc0, 0x33cf0).
  - Our source has exactly 10 `strcmp(id, "<const>")` calls in compat.c:430–459 and 2 in tag.c
    (:358, :682), and our build calls `strcmp` 10× in `id3_compat_fixup`.
  - So GCC 3.3.1 folded `strcmp(char[5], const)` into `memcmp`. This is a compiler artifact, not a
    source change. The count match is the evidence; the mechanism is inferred.
- `.comment`: vendor has 22×4.1.2, then 27×3.3.1, then 3×4.1.2 (52 entries). Ours has 51×4.1.2.
  - Ours = 46 objects + 5 crt entries. The vendor therefore has 20 non-crt 4.1.2 objects
    (17 madplay + 3) and 27 3.3.1 objects (11 libmad + 16 libid3tag).
  - Inference: one libid3tag object (probably the empty `debug.o`) is not linked in the vendor, and
    the vendor has 2–3 extra 4.1.2 objects. One holds `get_free_mem`/`reclaim_mem`, linked after
    `audio_oss.o`; the rest are unknown. Cosmetic.
- Notes' compiler split claim (27 × 3.3.1 / 25 × 4.1.2): confirmed.
- Version strings confirmed: "MPEG Audio Decoder 0.15.1 (beta)", "ID3 Tag Library 0.15.1 (beta)",
  "madplay 0.15.2 (beta)". Build strings confirmed: `NDEBUG FPM_MIPS ASO_INTERLEAVE2 ASO_ZEROCHECK`
  and `DEBUG AUDIO_DEFAULT=audio_oss ENABLE_NLS`. LOCALEDIR string confirmed:
  `../mp3decoder/mipsel/share/locale`.

## 2. Difftest harness — NOT RE-RUN (unchecked)

There was no time to re-run `np1501/tests/libmadplayer/run-diff.sh` from a copy. The runtime claims
(wrapper/tags/decode/seek/buf identical) remain **unverified by this audit**.

## 3. Function-level comparison — DONE for madplay + wrapper, partial for libmad/libid3tag

Method:
- Functions come from `.pdr` on both sides. Size = span to the next `.pdr` entry, minus trailing
  zero padding, and excluding the GP prologue.
- Vendor statics are paired by object and source order. The vendor's madplay link order is
  madplay, version, resample, filter, tag, crc, rgain, **[wrapper]**, player, audio, aiff, cdda,
  hex, null, raw, snd, wave, oss, [mem].
- "Shape" masks all immediates. "Strict" (`scmp.py`) keeps immediates, resolves global-GOT symbols,
  local call targets, `.rodata` string contents and data addresses, and compares switch jump
  tables (`jt.py`).

### Counts

Function counts per family: madplay 147 = 147 and wrapper+mem+`__fstat` 22 = 22. libmad has 64
vendor functions vs 53 ours; libid3tag has 156 vs 143. The gap comes from 4.1.2 inlining static
helpers (`-finline-functions` / called-once), so the libmad and libid3tag static functions cannot be
paired one to one.

**Notes metric flaw:** for the GCC 3.3.1 code, "function ends at its last `jr ra` plus delay slot"
undercounts badly, because GCC 3.3.1 places out-of-line blocks after the epilogue. For example,
vendor `id3_utf8_length` is 96 bytes by that metric but 688 by span, and 0x2dc90–0x2dedc lies after
the `jr ra`. So the notes' "size identical" counts for libmad/libid3tag (7/39, 8/126) are not
meaningful.

My counts, by span without the GP prologue:

| Family | n | size-equal | shape-equal | both |
|---|---|---|---|---|
| madplay (upstream-named + statics) | 147 | 142 | 141 (144 after fixing the order pairing, see below) | 141+ |
| wrapper + `madplayer`? | see below | | | |
| libmad exports | 39 | 7 | 4 | 4 |
| libid3tag exports | 126 | 10 | 5 | 5 |

- Wrapper (19 functions + 2 mem functions): 6 of 21 are shape-identical (`playmp3`,
  `repeatPlaymp3`, `DestroyMp3`, `StopMp3`, `IsMp3OnIdle`, and in strict mode also these). The
  notes' 7/20 includes `madplayer`, which is shape-identical. Consistent.
- **Strict** comparison of all 147 madplay functions: 134 are identical. The 13 that differ are
  listed in §4.

### Switch jump tables

All 16 madplay/wrapper jump tables match in pattern, including `tty_filter` and `mp3_cmd_filter`.

## 4. Discrepancies

### D1 (structural, codegen; HIGH confidence) — the vendor wrapper is in player.c's translation unit

- **Evidence A (replica compile):** with `mipsel-linux-gcc 4.1.2 -O0 -fPIC`, only a `static`
  variable is accessed as `lw rX,%got(sym)(gp); lb rY,%lo(sym)(rX)`. That is the GOT page base
  0x90000 (slot gp-32740) plus a negative offset. `extern`, `extern hidden` and `hidden` definitions
  all produce `lw; lb 0(rX)` instead.
- **Evidence B:** the same addresses are accessed in page form from wrapper functions and from
  player.c functions:
  - the mode at 0x8b7a8 (B-0x4858) by `decode` 0x142e8, `play_one` 0x14960 and
    `decode_input_read` 0xded0;
  - the command byte at 0x8bad0 (B-0x4530) by `mp3_cmd_filter` 0x164d8 and by
    `mp3_thread`, `playmp3`, `playABmp3`, `setPlayerPostion`, `Stop`, `Pause`, `Continue`, and the
    `PlayMP3*`/`playMp3Buf` functions;
  - membuf B-0x4854 and range B-0x4844 by `decode_input_read` and the wrapper.

  A `static` cannot be shared across translation units, so the wrapper and player.c are one TU.
- **Evidence C:** the vendor `assert()` `__LINE__` values in player.c are 539–546 lines higher than
  ours:

  | Function | Vendor line | Our line |
  |---|---|---|
  | `detail` | 795 | 256 |
  | `show_id3` | 1219/1249/1255 | 674/704/710 |
  | `show_rgain` | 1299 | 754 |
  | `use_rgain` | 1663 | 1117 |
  | `process_id3` | 1827/1889 | 1281/1343 |
  | `decode_input_read` | 1072 | ≈527 |

  That fits ~540 lines of wrapper code at the top of the vendor's player.c (our mp3wrap.c is 527
  lines). The vendor's link order also places the wrapper functions (0xb270–0xce54) immediately
  before `player_init`.
- **Consequences in ours:**
  - `decode_input_read` is 76 bytes longer in the vendor and `mp3_cmd_filter` 8 bytes shorter
    (vendor 792/1872 vs ours 800/1796 by span);
  - `PlayMp3File`, `PlayMP3_File` and others address struct fields differently;
  - the `mp3wrap.h` comment ("declared hidden …") describes a workaround, not the vendor design.
- **Suggested fix:** move the mp3wrap.c body into madplay/player.c, after the includes and before
  `player_init`. Make `mp3_cmd`, `mp3_mode`, `mp3_membuf`, `mp3_range` and the other state `static`
  (plain `char`, not `volatile`; see D5). Keep `get_free_mem`/`reclaim_mem` in a separate object
  linked after `audio_oss` (vendor 0x21260/0x21390). Order the functions as in the vendor:
  `register_callback`, `getCurTime`, `getTotalTime`, thread, `playmp3`, `repeatPlaymp3`,
  `playABmp3`, `setPlayerPostion`, `InitMp3`, `DestroyMp3`, `StopMp3`, `PauseMp3Play`,
  `ContinueMp3Play`, `IsMp3OnIdle`, `PlayMP3_File`, `PlayMp3File`, `PlayMP3_Buf`, `playMp3Buf`, and
  the formatter **last** (vendor 0xcc3c, so it needs a prototype). Our order is different: the
  formatter comes first and `setPlayerPostion` sits before `register_callback`.
- **Severity:** codegen/layout. Semantics are unchanged.

### D2 (vendor patch missed; logic in dead code) — `tty_filter` `stop:` label

- Vendor `tty_filter` (0x15e18, 1716 bytes, same size and shape as ours) does
  `lw a0,48(s8); move a1,zero; jal stop_audio(0x15988)` at its `stop:` label. Ours
  (madplay/player.c:2417, upstream) passes `li a1,1`. This is the only strict difference in the
  function.
- `tty_filter` is never installed by the vendor (`setup_filters` always adds `mp3_cmd_filter`), so
  there is no runtime effect.
- **Fix:** `stop_audio(player, 0);` with an `RE:` comment. **Severity:** logic, unreachable code.
- The notes' claim that upstream code is unchanged except the listed points is therefore slightly
  wrong.

### D3 (function order) — `mp3_cmd_filter` position

- The vendor places `mp3_cmd_filter` (0x164d8) directly after `tty_filter` and before `addfilter`
  (0x167f0) and `setup_filters` (0x1689c). Ours places it after `setup_filters`
  (player.c:2472).
- **Fix:** move the definition to between `tty_filter` and `addfilter`. With that, the forward
  declaration at player.c:94 is still needed only if it is used earlier. **Severity:** layout.
- The notes' "setup_filters 348 vs 336 (prologue); mp3_cmd_filter 800 vs 792" was measured against
  a misaligned order. With correct pairing, `addfilter` and `setup_filters` are **identical** in
  size and strict form.

### D4 `play_one` (vendor 0x14960, frame 160 vs ours 152) — codegen only

The reclaim block at player.c:1949–1962 differs in three ways:
- (a) after `get_free_mem` the vendor sets `kb = 0` (`sw zero,64(s8)`);
- (b) the vendor computes `kb = ftell(fp)/1024` straight into the variable through a division temp
  (136(s8)), while ours goes through `local_18`;
- (c) the branch order is `slti kb,15361; bnez → else`, so the then-branch is
  `reclaim_mem(17408)`. The vendor source is therefore
  `if (kb > 0x3c00) reclaim_mem(0x4400); else reclaim_mem(kb + 0x800);`.

Suggested source:
`int freemem = get_free_mem(); int kb = 0; FILE *fp = fopen(file,"r"); fseek(fp,0,SEEK_END); kb = ftell(fp)/1024; fclose(fp); if (freemem < kb + 0x800) { if (kb > 0x3c00) reclaim_mem(0x4400); else reclaim_mem(kb + 0x800); }`
(the variable order is a guess). Our source also uses Ghidra names (`iVar1`, `local_18`).
Semantics are equal.

The comment at player.c:1950 says get_free_mem returns "MB". It actually returns
`free_kB >> 10`... see D8. Re-check the units in the comment: `kb` is KiB and the threshold is
+0x800 KiB.

### D5 `mp3_cmd` declared `volatile signed char` (mp3wrap.c:39, mp3wrap.h)

- The vendor loads the byte with a plain `lb` in loops (`setPlayerPostion`, `PauseMp3Play`,
  `ContinueMp3Play`, `mp3_cmd_filter`). Ours emits `lbu; sll 24; sra 24` because of `volatile`.
- The vendor's type is plain (non-volatile) `char`.
- **Fix:** `static char mp3_cmd;`. **Severity:** codegen. At -O0 every access is a memory access, so
  there is no semantic change.

### D6 `decode_input_read` buffer size

- The vendor frame is 40064. Its buffer runs s8+48..+40048 (exactly 40000), the return temp is at
  0x9c70, and the arguments are at 0x9c80. Ours declares `unsigned char buf[40008]`
  (player.c:466), so the arguments are at 0x9c88. Our comment says 40000.
- The vendor's `buf` and key are signed `char` (`lb` and sign-extension), and its loop compare is
  signed (`slt`).
- **Fix:** `char buf[40000]`, `int i`. Semantics are equal, and the XOR byte result is the same.
- Mode logic verified field by field against the vendor:
  - range at 0x8b7bc: +0 consumed, +4 start, +8 length, +12 key;
  - membuf at 0x8b7ac: +0 data, +4 pos, +8 len;
  - the min() conditions, the EINTR loop and the done/eof paths.

  All match.

### D7 `message()` stub (vendor 0xd2d8)

- The vendor frame is 40 bytes with s8 at 32; ours is 8. The vendor keeps unused locals,
  presumably the upstream `int len, newline, result; va_list args;` (inference; not replica-tested).
  Both return 0. Codegen only.

### D8 wrapper functions (strict, after normalising stack slots) — all codegen; no semantic difference found

| Function | Vendor | Difference |
|---|---|---|
| `register_callback` | 0xb270 | Vendor `beqz; b` layout: `if (index == 0) store; else ;` with an empty else, vs ours (mp3wrap.c:154). |
| `getCurTime` | 0xb2cc | Vendor tests the `mad_timer_compare` result directly (no `iVar1` temp). |
| `getTotalTime` | 0xb3e0 | The vendor initialises a local `mad_timer_t t = {0,0}` (8-byte `.rodata` constant at 0x39e60, copied at entry). The rate is a **ternary** `stats.vbr ? (vbr_rate*125)/vbr_frames : bitrate*125`: the vbr arm comes first and there is a temp copy. Offsets verified: 436 total_bytes, 440/444 total_time, 492 vbr, 496 bitrate, 500 vbr_frames, 504 vbr_rate. A `break 7` divide-by-zero trap is present in both. |
| thread | 0xb5e8 | The vendor copies argv from a **local initialised array** (7 words from a `.data.rel.ro` template at 0x8a214), i.e. `char *argv[] = {"madplayer","-v","-s",start,"-t",stop,path};`. Ours uses a static table plus a loop (mp3wrap.c:55–57, 170–171). The vendor resets the strings with inline 11-byte moves (`strcpy(start, "00:00:00.0")`-style, or a struct copy); ours calls `memcpy(…, 11)`. The `memset(&membuf, 0, 16)` / `memset(&range, 0, 16)` order and the rest match. |
| `playABmp3`, `PlayMP3_File`, `PlayMp3File`, `PlayMP3_Buf`, `playMp3Buf` | | Struct-field addressing (D1) and temporaries. Returns checked: `PlayMP3_File`/`PlayMp3File` return 1 when busy and `PlayMP3_Buf`/`playMp3Buf` return -1; ours matches. Detailed line-by-line review of these five beyond the strict diff is **UNFINISHED**: the strict diff showed no call, constant or string differences other than addressing. |
| `mp3_format_time` | 0xcc3c | The vendor initialises `buf` from "00:00:00.000" with inline moves (`char buf[13] = "00:00:00.000";`) where ours calls `memcpy`. The vendor computes `tenths/36000` first, then `(t/10)%3600`, then `/60`, `(t/10)%60` and `t%10`, with intermediates stored. The `sprintf` argument values are the same. |
| `InitMp3` | | Different branch order and an `iVar2` temp. |
| `PauseMp3Play`/`ContinueMp3Play` | | Only the volatile difference (D5). |
| `setPlayerPostion` | | `li v1,256; move a2,v1` vs `li a2,256`, plus volatile. |
| `reclaim_mem` | | The vendor clamps the parameter in place, with no `local_res0` copy, and uses the branch order `if (p) {…} else 0`. |
| `get_free_mem` | 0x21260 | 30 strict diff lines, **NOT REVIEWED** (unfinished). |

### D9 madplay assert strings

- The vendor `__FILE__` values are "madplay.c", "player.c" and "audio_cdda.c" (compiled in the
  source directory). Ours are "madplay/madplay.c" and so on.
- The madplay.c assert line is 736 in the vendor and 728 in ours, so the vendor's madplay.c has 8
  more lines before `get_options`'s assert (unexplained).
- Cosmetic.
- **Fix (optional):** compile from inside `madplay/` (e.g. `cd madplay && $(CC) … -c player.c`).

### libmad / libid3tag

- Only the call-multiset comparison was done. Excluding inlining artifacts (callees of inlined
  statics appear only on our side, and the vendor shares one `__assert_fail` site per function via
  cross-jumping), the one real difference is `strcmp`→`memcmp` (above).
- Asserts are present in both: the vendor `.rodata` has "field.c", "frame.c", "file.c" and the
  `id3_*` function-name strings, and our libid3tag has no NDEBUG either. That matches.
- **UNCHECKED:** a per-function semantic comparison of libmad and libid3tag against upstream 0.15.1b
  (constants, FPM_MIPS `mad_f_mul` asm, ASO paths), and verification of the `id3tag/util.c`
  zlib-free patch against vendor `id3_util_compress` 0x32014 / `id3_util_decompress` 0x320cc.
- The libmad jump tables were not compared. Two libid3tag tables differ in block layout
  (`id3_field_init` was misparsed by my tool; `id3_field_finish` has a different target pattern,
  probably layout); **not resolved**.

## 5. Notes accuracy (np1501/notes/13-libmadplayer.md, 10-noah-libs.md)

Proposed corrections:

1. "## Commits — opie-vendor (branch master)". The four commits `e2794cacf`, `e427b569d`,
   `a7646ecfc` and `7910f4cd1` are **not on master**; `git branch --contains` lists only
   `noah-libs-work`. Change to "(branch noah-libs-work)".
2. "Exports and NEEDED: identical" is fine, but add: "imports differ by `memcmp` (vendor only;
   GCC 3.3.1 folds `strcmp(id, "XXXX")` on char[5] into memcmp in id3_compat_fixup (10) and tag.c
   (2))".
3. Function comparison metric: "a function ends at its last `jr $ra` plus the delay slot" is wrong
   for the GCC 3.3.1 objects, which have out-of-line blocks after the epilogue. Use the `.pdr` span.
   The libmad/libid3tag "size identical" counts (7/39, 8/126) depend on this metric. By span I get
   libmad 7 size / 4 shape and libid3tag 10 size / 5 shape. Also say that libmad has 64 vs 53
   functions and libid3tag 156 vs 143 (4.1.2 inlines statics).
4. Local madplay functions: replace "`setup_filters` 348 vs 336 (prologue); `mp3_cmd_filter` 800 vs
   792". The vendor order is tty_filter → **mp3_cmd_filter** → addfilter → setup_filters; with
   correct pairing, addfilter and setup_filters are identical. Also add the `tty_filter`
   `stop_audio(player, 0)` vendor patch (D2) to "Vendor code and patches".
5. "Upstream code is unchanged except the points below": add the `tty_filter` patch (D2).
6. "Wrapper (mp3wrap.c): the state is one block addressed from GOT slot 0x8b24c" and Open item 3
   ("addressed through GOT bases in the vendor and as hidden globals here"). Restate: the GOT 0x90000
   page form is how GCC addresses **file-static** variables. The vendor wrapper and player.c are one
   translation unit (D1 evidence A/B/C).
7. "`decode_input_read` 1796 vs 1872": these are the vendor's span and our size. State the measure.
   With the GP prologue excluded: vendor 1860, ours 1784.
8. "madplay matches GCC 4.1.2 at -O0 exactly for its 44 upstream exports": confirmed in strict mode.
   Optionally add "134 of 147 madplay functions identical in strict comparison (immediates, strings,
   call targets)".
9. "`message()`: stub returning 0": add that the vendor keeps a 40-byte frame (unused locals).
10. mp3wrap.h comment "declared hidden here so the reconstruction exports the same names":
    accurate as a description of ours, but see D1.
11. `play_one` comment (player.c:1950) "free memory (MB, from get_free_mem)": the comparison is
    against KiB (`kb + 0x800`). Unverified, because the `get_free_mem` review is unfinished (it
    returns the meminfo free column >> 10). Flag for re-check.
12. Audit numbers: the table has 25 rows, with util.c:29/:99 in one row. Counting markers:
    N/A 4, CONFIRMED 10, UNRESOLVED 12 = 26. This matches the stated numbers and 10-noah-libs.md
    ("10/0/12 (+2 build-level, 4 N/A)"). No correction needed, except that D2 adds an unmarked
    vendor patch.
13. Stated `.so` sizes (345 KB ours, 324 KB vendor): ours is 345,523 bytes. Fine.

## Remaining / unchecked

- Re-running the difftest harness (task 2).
- Line-by-line review of `get_free_mem` and of `playABmp3`, `PlayMP3_File`, `PlayMP3_Buf` and
  `playMp3Buf` beyond the strict diff.
- libmad and libid3tag semantic comparison against upstream, including the `util.c` patch and the
  FPM/ASO paths.
- Explaining the vendor's extra 4.1.2 objects and the missing libid3tag object.
- Replica tests to pin the exact source forms for D7/D8 (`strcpy` vs initialiser inline moves).
