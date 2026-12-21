# 21 — the dictionary-family vendor libraries

The shared libraries the dictionary apps link (cedict, newecdic and about 20 more, plus
engspirit, ebook, AVTeach* and others): libSysThread, libspeakword, libDictQueryServer,
libDictQueryClient, libCaptureWord, libDictSetup, libreadafter, libNMCommonWidget,
libStudyEngine, libdictDataParser, libNMGui, libDictEngine, libTTS. Vendor files:
`mnt/ProgFS/QtPalmtop/lib/`. Sources: `opie-vendor/noah-libs/<libname>/` (`make`,
`make check`, `make sweep`, `make fd F=<sym>`).

## Survey (2026-12-21; ELF and disassembly)

Common to all 13: gcc/g++ 4.1.2 (libspeakword turned out to be C, see its section),
`-O2 -fPIC -fno-exceptions -fno-rtti` (no frame pointers except
in one alloca-style function each in dictDataParser and DictEngine; .eh_frame 4 bytes; no
typeinfo). No SONAME (the `.so.1` names are symlinks). RPATH
`/home/1500/source/np1500_sdk/qt-2.3.10/lib`. NEEDED carries libraries nothing is imported
from (libqpe/libqte in the C libraries), so each Makefile keeps the vendor list with
`--no-as-needed`. Vtables are weak symbols (V) even when the key method is defined in the
library: this toolchain's behaviour, not a sign of inline virtuals.

| lib | language / content | text | functions (exported + unexported) | objects |
|---|---|---|---|---|
| SysThread | C++, CSysThread | 1 KB | 12+0 | 1 |
| speakword | C API over libmadplayer | 9 KB | 17+9 | 1 |
| DictQueryServer | C++/Qt QCop server | 7.5 KB | 23+3 | 2 |
| DictQueryClient | C++/Qt (+ `newword` word-book window) | 16 KB | 32+13 | 3 |
| CaptureWord | C++/Qt window | 15 KB | 37+7 | 2 |
| DictSetup | C++/Qt, CDictSetup + SetupDialog | 27 KB | 34+4 | 3 |
| readafter | C++/Qt, ReadAfter + ColorProcessBar | 16 KB | 60+6 | 2 |
| NMCommonWidget | 14 widget classes | 68 KB | 269+92 | 28 |
| StudyEngine | 10 classes (StudyWordList etc.) | 92 KB | 254+76 | 18 |
| dictDataParser | ParserBase + 18 format parsers | 171 KB | 210+24 | 20 |
| NMGui | NMQTextView/NMQRichText*: Qt 2.3 qtextview/qrichtext renamed, + AutoScreen | 207 KB | 338+52 | 7 |
| DictEngine | C, dictionary formats (in-house) | 271 KB | 414+120 | 36 |
| TTS | C: vendor glue + iFlytek AiSound 5 engine (GUID-obfuscated, licensed) | 312 KB | 454+299 | 104 |

Unexported counts are .pdr entries minus exported functions (static functions, C2/D2 copies).
Objects = .comment strings minus the four crt files.

libTTS: the engine part is commercial (iFlytek AiSound 5: `ivTTS_*`, 453 `SYM<guid>` symbols,
`Aisound5_CBLogISNULL.log`, data in `/mnt/Data/tts/Resource.dat`). Decision: only the vendor's
glue layer is reconstructed, and the engine stays a vendor binary (see the libTTS section).

## Header requests from the app agents (2026-12-21)

Declarations the app reconstructions needed ahead of the library work. Each was checked in
the library's disassembly, and cedict was rebuilt byte-identical:
- dictengine.h: `unsigned int NEC_GetDuplicatedEntryCount()` with no argument. It
  tail-jumps to a static function that reads only globals and returns an unsigned
  quotient. With the declaration fixed, the call compiles to the vendor's CALL16 form;
  newecdic's old cast produced a GOT16 load.
- dictengine.h: `struct FuzzySearchContext` (277 bytes, packed), layout from
  FuzzySearchInit/Final/NEC_FuzzySearchIndex. FuzzySearchInit returns 0/1/-1 and clears the
  context itself. It compiles the word ('*' and '?') with pcre_compile, stores the literal
  prefix at +1 and the pattern at +0x100. `highest` at +0x111 keeps `total` from counting
  an entry twice when stepping back and forth.
- nmcommonwidget.h: E_ButtonFlag 0..23, named after libNMCommonWidget's picture table
  (0x601a0: per id the normal/_clk/_gry `dui_att_<x>.png`; the lookup maps id 24 to id 0
  and state 3 to state 0, with no other bounds check).
- dictengine.h: the 分级词典 (gradedic) `GRADE_*` and 常备 (standingdic) `STD_*` sections.
  The arity of each function was checked in its code: GRADE_DictInit hands its argument to
  `fopen(.., "rb")`, and GRADE_FuzzySearchIndex takes a fifth argument on the stack. Every
  call but GRADE_DictInit takes the grade first. STD_DictFinal returns 0, 3 (not open) or 8
  (fclose failed). STD_GetEntryCount builds a 24-bit count from three bytes. Return
  signedness is not visible in the callee, so it follows the NEC_ functions.
- dictquery.h: E_NM_DICTNAME ids 12..18 (常备: `DICT_CB_*`) and 20 (`DICT_GRADE`), from
  libdictDataParser's `ParseFactory::Produce`. Its 46-entry jump table constructs a
  CHANGBEIParser for 12..18 (after storing the id in `g_wCBDict`) and a GradeParser for 20,
  and returns no parser for 19.
- dictengine.h: the 古汉语 (ancientchi) `GC*` section. GCInit hands its argument to fopen and
  returns 1 (also when already open) or 0. The 16-bit parameters are masked in the code.
  GCGetAttrNum freads one byte into `*num`.
- dictdataparser.h: `GCParser`. Its vtable has its own destructors, Parse and
  ParseHeadword, then ParserBase's. `ParseFactory::Produce(10)` constructs one.
  DispParse/DispHeadwordParse return QString, and `ylBufferParse` returns `QString &`. The
  static `ParserBase::ParseInlinePinyin(QString &, QChar)` returns its first argument. All
  of these are declared, although no app calls Disp* or ParseInlinePinyin: the set of
  declarations was chosen for the declaration-count effect described under
  libDictQueryClient ("Header"). ancientchi must drop its provisional declarations
  entirely. With them removed, every ancientchi object is identical.
- Checks for the last two items: cedict, newecdic, gradedic and standingdic were built with
  the old and the new headers, and every object and binary is identical (cedict also equals
  the reference build). gradedic and standingdic are also identical with their provisional
  declarations removed.

## libSysThread

`noah-libs/libSysThread/` (systhread.h, systhread.cpp). Status: complete.

- CSysThread: vtable `~CSysThread, SuspendThread, ResumeThread, start, run, wait, stop` (all
  virtual). The state is four exported globals, not members: `bSuspend`, `stopped` (bool),
  `id` (pthread_t), `attr` (pthread_attr_t, unused). The flags are declared `volatile`: the
  vendor reloads them on every pass of SuspendThread's loop.
- Behaviour (kept, commented): start() creates a detached thread with default attributes and
  prints `Create thread error!\r` on failure; StartThread calls the virtual run(); the
  destructor only sets `stopped`; SuspendThread busy-waits in the caller until ResumeThread()
  or stop(); wait(ms) is usleep(ms*1000) unless ms is (unsigned long)-1.
- Source shapes: `while (bSuspend) { if (stopped) break; }` (not `bSuspend && !stopped`);
  `if (pthread_create(...) != 0) puts(...); else pthread_detach(id);`.
- Order: the natural definition order (ctor, dtor, SuspendThread, ResumeThread, run,
  StartThread, stop, start, wait) gives the vendor's function order.
- Checks: strict sweep 12/12 identical; `make check` identical (NEEDED, RPATH, exports,
  imports). Every allocated section (.text, .rodata, .data, .data.rel.ro, .got, .dynsym,
  .dynstr, .hash, .rel.dyn) is byte-identical; after `strip` the file differs from the vendor's
  in one byte only, the address field of the non-allocated `.mdebug.abi32` section header.
- VM (2026-12-21, vendor rootfs on a fresh overlay): eedic (imports CSysThread for its
  TTSInitThread/SpeakwordInitThread) started three times in one session with
  `LD_LIBRARY_PATH` pointing at a directory holding the vendor library, ours, the vendor's
  again (`/proc/<pid>/maps` confirmed ours was loaded). Taps on the on-screen keyboard (a
  lookup with list and preview), 6 frames each: ours is pixel-identical to the first vendor
  run in every frame; the two vendor runs differ from each other only by the blinking cursor
  (1-pixel column in the input line). stdout empty in all runs, no crash.

## libspeakword

`noah-libs/libspeakword/` (speakword.h, speakword.c). Status: complete with documented
residuals: 15/17 exported functions identical; `make check` identical.

- What it does: plays word pronunciations from `/opt/QtPalmtop/data/realmp3_Sound.bin`
  (XOR-keyed mp3 records sorted by name, ~249 MB) through libmadplayer's `PlayMP3_Buf`.
  Headwords map to record names through the Longman index `longman_mp3_index.bin`
  (both files are in `/mnt/Data`). Repeats run in a detached thread
  (`_RepeatByMp3NameIndex_thread`, exported).
- Language: C, built with gcc (disassembly + experiment). The .bss objects lie in the order
  a programmer would declare them (`s_mode, s_bInited, s_fpIndex, s_bIndexOk, s_buf, ...`).
  For uninitialised statics, g++ 4.1 emits them in the order the call-graph analysis
  first references them, while gcc's C front end keeps declaration order (checked on
  a three-variable test file). `bool` returns are C99 `_Bool` (`stdbool.h`), which compiles
  the same as C++ `bool`. `ptSpeakLmecEntry` must be initialised (`= NULL`): as a C common
  symbol it would land in `.sbss` and add a section symbol to .dynsym.
- Return types (from the generated code; mismatched types block sibling calls):
  `SpeakwordByMp3Name/ByMp3NameIndex/RepeatByMp3Name/IsPlaying` bool;
  `ByLongmanIndex/RepeatByLongmanIndex/ExistsByHeadword` unsigned char;
  `ByHeadword/RepeatByHeadword/ExistsByMp3Name/Speakword_Init/GetLastPlaytime` int.
- Behaviour quirks (kept, each commented in the source): `Speakword_Init` ignores its
  directory argument. `SpeakwordRepeatByLongmanIndex` ignores the count and plays once.
  `SpeakwordRepeatByHeadword` returns nothing when the word is not found, and
  `SpeakwordRepeatByMp3Name` returns nothing when `SpeakwordByMp3Name` fails (in practice v0
  still holds the callee's false). A headword whose first match is entry 0 is reported not
  found (the walk-back loop returns `mid` after it wraps to -1). `ReadLongmanEntry`'s second
  loop runs on after the length wraps when the first field has no tab. The XOR loop's 4-byte
  block count is `(n << 2) >> 2`, which is just n. `SpeakwordSetMode` stores a value nothing
  reads.
- Function order: gcc 4.1 emits functions in reverse postorder of its call graph. The walk
  starts at the most recently created node, and nodes for external callees are created
  during analysis, which takes the last-defined function first. So emission order depends
  on the definition order only indirectly. `-fdump-ipa-cgraph` dumps the node list, and a
  postorder model over that dump reproduces the compiler's order exactly. A definition order
  giving the vendor's order was found with that model plus a hill-climb (it is not the
  vendor's file order, which cannot be recovered).
- Checks (2026-12-21): function order, every section's address and size, and the .bss
  layout are identical. Byte-identical sections: .rodata, .data, .dynstr, .hash, .rel.dyn,
  .gnu.version(_r), .init, .fini, .MIPS.stubs, .ctors/.dtors, .eh_frame, .dynamic.
  .text and .dynsym differ: from `SpeakwordByMp3NameIndex` on, the functions sit 0xc higher,
  because three unexported functions have different sizes.
- Residuals (strict fdiff lines; register allocation and block layout, semantics equal):
  `SpeakwordExistsByHeadword` 2 (v0 instead of v1 for one load in the inlined
  ExistsByLongmanIndex). `SpeakwordRepeatByMp3Name` 4: the vendor keeps a separate
  `li v0,1` on each early exit, while gcc cross-jumps them into the success path.
  Unexported, by .pdr range: ReadLongmanEntry 44, FindHeadwordIndex 52, FindMp3Index 63,
  ReadLongmanHeadword 3, ReadMp3NameByIndex 3. NormalizeWord, GetLongmanEntryOffset,
  PlayFinished and EnsureInit are identical. Things tried without effect: declaration orders,
  bool/int/unsigned char types for flags and helpers, loop forms, `goto`-shared exits,
  and the flags -fno-crossjumping, -fno-strict-aliasing, -mips2/-mips32 and -fno-gcse.
- Header: `speakword.h` now declares the full API with the real types and works from C and
  C++. newecdic is the only app tree that includes it (engspirit has its own copy). Its two
  objects that include it (necdetailwnd.o, necmainwnd.o) were compiled with the old and the
  new header, and `objdump -d -s -r` output is identical.
- VM (2026-12-21, vendor rootfs, fresh overlay):
  - Harness `swtest` dlopens the library. Its executable interposes `InitMp3`, `StopMp3`,
    `PlayMP3_Buf` and the other libmadplayer calls, and hashes every buffer handed to the
    player. It exercises 20 headwords (`ExistsByHeadword`, `ByHeadword`, the entry and mp3
    name in `ptSpeakLmecEntry`, `ExistsByMp3Name`, `ByMp3Name`), 41 record and 11 Longman
    indexes, the repeat thread, `Final` and re-`Init`. Output was byte-identical for vendor,
    ours and vendor (235 lines, md5 1c4ea481…), including 56 `PlayMP3_Buf` calls whose
    decoded buffers start with an MP3 frame sync. The harness hangs at process exit with
    both libraries (LinuxThreads exit; killed).
  - GUI: newecdic run vendor, ours, vendor (`/proc/<pid>/maps` showed ours loaded). Lookup
    "book", open the entry (speaker icon enabled, i.e. ExistsByMp3Name true), tap the
    speaker, tap 复 (repeat). stdout was identical in all three runs, including the two
    `audio: /dev/dsp` open attempts from libmadplayer (the VM has no sound device). Screens
    are identical except the blinking cursor and the last frame, where the text auto-scroll
    position depends on timing: ours equals the second vendor run there. No crash.

## libTTS (glue layer)

`noah-libs/libTTS/`: tts.h (the apps' header), tts.c, aitts.c/h, ittsplat.c, ttschar.c,
ttstag.c, dictmmap.c/h, ivtts.h (our engine interface), ivtts_none.c. Status: glue complete
with documented residuals. 77 of 82 glue functions are identical (strict sweep), `make check`
is identical, and on the VM ours with the vendor engine gives the same engine calls and PCM as
the vendor library. The iFlytek AiSound 5.0.4 engine is not reconstructed (decision: keep it as
a vendor binary and replace it later with an open-source TTS).

### The glue/engine boundary (disassembly)

- The glue is the first six objects of the library (by `.comment` and .pdr order): ttstag,
  ittsplat, aitts, ttschar, tts, dictmmap, at .text 0xee40–0x13c0c. The engine starts at
  0x13c10 (98 objects). The glue has 82 functions. `make check` compares 96 dynamic symbols
  outside the engine: 9 TTS_*, 33 AiTTS_*, 18 iTTS_* (with the variable iTTS_Range_ary),
  14 Is*, InsertTag/InsertTagAdd, covert_range, _DictMMap/_DictMMapFd/_DictMMapFdLength/
  _UnmapDict, the variables hiTTS, pMap and g_tAudioFmt, ivTTS_SetAttrs/ivTTS_GetAttrs, and
  11 linker/crt symbols. ivTTS_SetAttrs/GetAttrs carry the engine's prefix but are glue:
  they only loop over ivTTS_SetParam/GetParam.
- The glue calls six engine entry points and nothing else: ivTTS_CreateG, ivTTS_Destroy,
  ivTTS_SetParam, ivTTS_GetParam, ivTTS_Run, ivTTS_Exit. Every call goes through the GOT.
  It calls no SYM* function and reads no engine data. The engine calls back only through
  the callbacks the glue hands it.
- Layers: tts.c is the API for the apps (one instance over the mmapped Resource.dat; speed
  and role are read from `/opt/QtPalmtop/Settings/tts.conf` before each sentence). aitts.c is
  the AiTTS instance (0x20494 bytes, including the engine's 0x1f400-byte heap) with a
  synthesis thread. Every call is a message to that thread, and AiTTS_SendMessage blocks
  until the thread posts the result. ittsplat.c is the platform layer (pthread, semaphores,
  /dev/dsp). ttstag.c/ttschar.c insert the engine tags into the GBK text.

### Build and source shape

- C, built with gcc, linked with g++ like the other libraries. hiTTS and pMap are common
  symbols in .sbss, which g++ never emits.
- `-O2 -fPIC -w -fno-unit-at-a-time` for five objects. Evidence: in all six objects the
  vendor's function and .rodata order is the source order, and for dictmmap.o no definition
  order produces it in unit-at-a-time mode (`_UnmapDict` is always emitted first). Building
  ttstag, ittsplat or aitts in unit-at-a-time mode changes their function order. The flag also
  fixed the codegen of covert_range and other functions.
- ttschar.o is the exception (`CFLAGS_ttschar = -O2 -fPIC -w`). The vendor keeps its two
  never-written `static const char *` variables in .data.rel.ro and loads them through
  memory. Only unit-at-a-time's "never written" analysis does that: with the flag they land in
  .data, and as `const char *const` the loads are folded away. ttschar's function order and
  code are the same in both modes.
- Shapes taken from the generated code (each changes the code): the instance and the
  platform handles are integers (`AiTTSHandle`, `iTTSHandle`); the state flags and the
  message slot are `volatile`; the AiTTSMsg fields and the engine attribute id/value are
  `unsigned long`; callbacks return `ivStatus` (unsigned short). In AiTTS_Thread the idle
  `switch` has one `AiTTS_SetResult(h, 0x8005)` per case, and the loop is
  `while ((msg = AiTTS_GetMessage(h))) { ... if (h->quit) break; }`.
- Data (2026-12-21, byte comparison): .rodata identical except the jump-table words, which
  are gp-relative. .data identical except the two crt words (`__dso_handle`, `p`).
  .data.rel.ro has the same pointer order. .sbss and .bss have the same sizes (the .bss
  order is not checked).
- Two data bugs that the code sweep could not show, found by the VM comparison and fixed:
  the hanzi voice tags were swapped (role 3 is `[g1][mc3]`), and the first entry of the
  full-width sentence-symbol table is 0xa1a3 (`。`), not 0xa3a1 (`！`). Lesson: compare the data
  sections byte by byte, not only the code.

### Behaviour (kept, each commented in the source)

- `TTS_Init` allocates a new DictMap on every call (the old one leaks), returns 0 when
  already initialised, and returns 10 when the resource cannot be mapped. `TTS_Uninit` does
  not free the DictMap. `TTS_PlaySound`/`PlaySoundAdd` ignore the TTSParam block: speed
  (VoiceSpeed 0..10) and role (Role 0/1 → engine role 3/4) come from tts.conf, and the volume
  sent is always 32767. They return 0 (started), 1 (not initialised) or 3 (busy, or the
  synthesis start failed). `TTS_PlayStop` returns 4 when not initialised or idle and 5 after
  a cancel; Pause returns 6/7 and Resume 8/9 (VM). `TTS_TtsModeChanged` sets a flag nothing
  reads.
- `AiTTS_Create` waits forever when ivTTS_CreateG fails: nothing posts the result.
  AiTTS_Create leaks the instance when the log file
  `/opt/QtPalmtop/Settings/Aisound5_CBLogISNULL.log` cannot be created.
- The pause and output callbacks pass the instance, not the user pointer (they are the same
  in libTTS). `iTTS_SemDestroy` frees the semaphore only when sem_destroy fails.
  `covert_range` compares only the first five steps.
- `_DictMMapFdLength` has an inverted test: when the requested range fits in the file it
  maps the rest of the file, otherwise the requested length. It compares mmap's result with
  0 instead of MAP_FAILED and closes fd -1 after a failed open. For `_DictMMap` (the only
  user) the result is the whole file either way.
- InsertTag: `[g2][me20]` (role 3) or `[g2][me17]` before letter runs, `[g1][mc3]` (role 3)
  or `[g1][mc4]` before hanzi runs, `[s<speed>]` after each. A line break becomes `；` plus the
  break. `]*|<>` (InsertTagAdd: `]*|`) are dropped. Verified on the VM with 13 texts.

### Engine options (Makefile)

- `ENGINE=vendor` (default): `-L. -lTTSengine`, where libTTSengine.so is a copy of the vendor
  libTTS.so made by the Makefile (gitignored, never committed). It is installed next to our
  libTTS.so. Our library comes first in symbol lookup, so its TTS_*/AiTTS_*/iTTS_* are used
  everywhere, also by the copy; the copy only supplies the ivTTS_* engine.
- `ENGINE=none`: ivtts_none.c. ivTTS_CreateG and Destroy succeed (CreateG must succeed
  because of the hang above), and SetParam, GetParam, Run and Exit return 0xffff. TTS_Init
  succeeds and every PlaySound returns 3 before /dev/dsp is opened.
- `make check` drops the engine's exports (SYM*, the engine's ivTTS_*) on both sides. With
  ENGINE=vendor it prints, then drops, the extra `NEEDED libTTSengine.so` and the six
  engine imports. Everything else is identical for both engines.

### Replacing the engine

What a replacement for libTTSengine.so must provide (ivtts.h; contracts from the
disassembly, and the call sequence and values observed on the VM with the vendor engine):
- `ivTTS_CreateG(&tts, heap, 0x1f400, user, res, 1, log, key)`. The heap is inside the
  instance (+0x14) and user is the instance. `res` is one 36-byte ivResPack:
  `{param, read(param, buf, offset, size), 0, size}` over the mmapped Resource.dat
  (6797312 bytes). `log` is `{FILE *, write}`, and the glue's write callback discards.
  `key` is the licence string. It must return 0, otherwise AiTTS_Create hangs.
- Right after creation the glue calls SetParam in this order: 0x401 output callback, 0x206
  progress callback, 0x000 parameter-change callback, 0x101 = 936 (GBK), 0x100 = 1,
  0x102 = 1 (inline tags on), 0x501 = 1, 0x504 = 0, 0x600 = 0 (the vendor engine rejects
  0x600 with 0x8001, and the glue ignores that).
- Per sentence: SetParam 0x100 language, 0x500 role (3/4), 0x502 speed, 0x503 pitch,
  0x504 volume (32767). Then GetParam 0x500, 0x504, 0x502, 0x503 (the tags are built from the
  values read back), SetParam 0x200 = 0 (text input), 0x201 text pointer, 0x202 length. Then
  the glue opens /dev/dsp (SETFMT 16, SPEED 16000, CHANNELS 2) and calls `ivTTS_Run`, then
  `ivTTS_Exit` (the vendor returns 0x8005 after a finished run), then closes /dev/dsp.
  `ivTTS_Destroy` is called at TTS_Uninit.
- Callbacks, all called from inside ivTTS_Run on the synthesis thread with the instance as
  the first argument. Output `(user, 0x210, pcm, bytes)`: 16-bit mono 16 kHz PCM, written
  to /dev/dsp duplicated to stereo in chunks of 2048 samples. It returns 0, or 0xffff when the
  write fails. Progress `(user, pos, len)`. Parameter change `(user, id, value)`: the vendor
  engine reports 0x100 (language 1/2 at each tag switch), 0x510 (voice 3/4), 0x511 (voice
  17/20) and 0x502 (speed). The glue's state changes are id 0xff. A non-zero return from a
  callback stops synthesis.
- Pause, resume and cancel happen inside the callbacks: the glue handles pending messages
  there. Pause blocks the callback until resume; cancel calls `ivTTS_Exit` from inside the
  callback and resets /dev/dsp (SNDCTL_DSP_POST, SNDCTL_DSP_RESET). The engine must
  return from ivTTS_Run after an Exit made during a callback.
- The engine must understand the inline tags in the text: `[g1]`/`[g2]` (hanzi/letters),
  `[mc3]`/`[mc4]`/`[me17]`/`[me20]` (voices), `[s<n>]` (speed 0..10). Text is GBK, and line
  ends arrive as `；` plus the break.

### Residuals (strict fdiff lines; semantics equal)

InsertTag and InsertTagAdd 305 each (one macro; block structure: about 400 lines differ even
with register names ignored; the VM shows the same output), iTTS_AudioWrite 75 (`count`
stays live across write(); placement of the pointer increment), IsLangRoute 47,
AiTTS_DoMessage 17 (register allocation of `msg`; the same detail in AiTTS_Thread was fixed by
the loop form). Tried without effect: condition orders in InsertTag's character test, case
orders and per-case bodies, GetMessage return types, loop forms in DoMessage.

### Header

`tts.h` now works from C and C++. It declares `int TTS_Uninit()` (was `void`), a `TTSParam`
typedef, `TTS_PlaySoundAdd`, and the return codes. All its users (cedict, newecdic,
gradedic) were built in a copy with the old and the new header: every object and binary is
identical, and cedict is byte-identical to the reference build.

### VM (2026-12-21, vendor rootfs, fresh overlay)

- Harness `ttstest` dlopens libTTS. The executable (`-rdynamic`) interposes the six
  ivTTS_* entry points, wraps every engine callback, and interposes open/ioctl/write/close
  for /dev/dsp (the VM has none). It logs every engine call and callback and hashes the PCM
  per utterance. In the control section writes are slowed to real time so that pause and
  stop land mid-utterance. It covers 13 texts (English, hanzi, mixed, line breaks, ASCII
  and full-width symbols, blanks, single characters) with PlaySound and PlaySoundAdd, two
  tts.conf settings (VoiceSpeed 9/Role 1 and out-of-range values), busy/pause/resume/stop,
  and Uninit. Runs: vendor, ours + vendor engine, vendor again. Both the main-thread lines
  and the synthesis-thread lines (compared separately because they interleave) are
  identical in all three runs: 1020 lines plus the control section, 31 utterances, 17
  distinct PCM hashes. Without Resource.dat the vendor and ENGINE=none outputs are
  byte-identical (TTS_Init 10, PlaySound 1), and ours with the vendor engine differs only
  in the harness's line naming the engine copy.
- Harness pitfalls: `dlsym(handle, "ivTTS_*")` on our library returns the MIPS lazy-binding
  stub of the undefined symbol, which resolves back to the interposer and recurses until
  the stack overflows in ld.so. The engine has to be looked up in libTTSengine.so.
  `dlsym(RTLD_NEXT, "open")` crashed the same way, so libc is reached with `syscall()`.
- newecdic GUI (type "book", open the entry, TTS button (105,13), wait, TTS again;
  `/proc/<pid>/maps` checked): vendor, ours + engine and ENGINE=none give identical logs, and
  every frame after the entry opens is identical. The TTS button starts the auto-scroll
  reader; the VM cannot play sound in any of the three. Vendor without Resource.dat: "Tts_Init
  failed", the TTS button is greyed out and the tap does nothing. Neither case crashes.
  So ENGINE=none degrades differently from a missing resource: the button stays enabled and
  nothing is spoken. TTS_Init cannot fail without the CreateG hang.

## libDictQueryServer

`noah-libs/libDictQueryServer/` (dictqueryserver.h, dictqueryserver.cpp, Makefile running
Qt 2.3's moc). Status: complete. 23/23 exported functions are identical (strict sweep), and
`make check` is identical. Every allocated section is byte-identical except where two weak
comdat functions are swapped (see Residual).

- What it does: a dictionary app creates the process's one server with
  `DictQueryServer::Instance(id)` (cedict and newecdic do, for 11 and 3). The server listens
  on the QCop channel `NP1000/Dict_<name>` and re-emits four messages as `ReceiveMessage`
  signals:
  - `QueryWordMessage`: QString word.
  - `QueryWordIndexMessage`: UINT16 dict, UINT32 index.
  - `AddtoNewWordMessage`: UINT16 flag, UINT32 index, UINT16 dict.
  - `QueryOtherDictMessage`: UINT16 dict, UINT32 index, QString text.
  The message name must match exactly, so `QueryWordMessage(QString)` is ignored. Channel
  names by id (VM-confirmed): 0 concisece, 1 lmdd_dict, 2 and 44 longman, 3 newecdic,
  4 newstandard, 5 ecdic, 6 eedic, 7 modernchi, 8 idiomdic, 9 chidic, 10 ancientchi,
  11 cedict, 12 standingdic, 19 classdic, 20 gradedic, 36 userdic, 37 newword, 38 abbrevdic,
  39 and 40 newtech, 41 prodic, 42 cartondic, 43 graphicdic, 46 multinational, 56 searchall,
  57 lsjl, 59 translate, 60 WDJK. Other ids get no channel. dictquery.h now names these
  ids (`DICT_*`).
- Header: the class moved out of libDictQueryClient's dictquery.h into
  `libDictQueryServer/dictqueryserver.h`, which now has the full class: the four signals in
  the vendor's moc order, the private slot `DealQueryMessage`, and the members (layout from
  the code, 0x40 bytes). dictquery.h includes it, so the apps still include only
  dictquery.h. dictquery.h also gains `UINT16`, the ids above, and `DICT_NONE = 58` (the
  initial value of the library's static id).
- Source shapes taken from the code: the comparisons are written `"QueryWordMessage" == msg`
  (strcmp(literal, msg)), and `m_channel(0)` is in the initializer list. Each case is
  written out (`channel += name; m_channel = new QCopChannel(channel, this); break;`, which
  gcc cross-jumps). Id 44 has its own copy of the longman case, placed before
  `multinational`: with `case 2: case 44:` sharing a body, gcc lays the blocks out in a
  different order.
- Behaviour quirks (kept, commented): `connect()` is also called when no channel was
  created (unknown id). The destructor deletes the singleton `m_pQueryServer` before
  clearing it, so deleting the instance would recurse (the apps never delete it). The id
  is kept in a static that nothing reads.
- Residual: the two implicit `QCString` destructors (weak comdat functions with no source)
  are emitted complete-object first; the vendor has the deleting one first. This shifts
  them by 0x50 and changes two .dynsym values, two .got entries and two .dynstr bytes. The
  order did not change with definition order (all 24), include order, copy-initialisation,
  `-fno-unit-at-a-time` or `-O3`. Every other allocated section is byte-identical
  (.text outside those two functions, .rodata, .data, .data.rel.ro, .bss, .rel.dyn, .hash,
  .dynamic, .pdr, ...).
- Header check (2026-12-21): cedict, newecdic, gradedic and standingdic were built with the
  old (HEAD) and the new headers (this split plus the GRADE_/STD_/id requests). cedict,
  gradedic and standingdic are identical in every object and binary, and cedict equals the
  reference build. newecdic changes in one instruction of
  `NECPropertyWnd::procWordListClicked` (the operand order of an `addu`), which now matches
  the vendor. The cause is gcc's declaration-count effect (see libDictQueryClient,
  "Declaration-count effect"), not the enum's values. Strict fdiff over newecdic's 161
  dynamic functions: 157 → 158 identical. This split is committed (HEAD); the later header
  set keeps that state.
- VM (2026-12-21): the harness `dqstest` (a QWS client) creates a server for each id 0..62
  and lists the registered `NP1000/Dict_*` channels. It then sends every message type to
  `Instance(DICT_NEC)` over QCop and prints the signals. Vendor, ours and vendor again
  produce identical output (114 lines), except the last case: an empty
  QueryWordIndexMessage, where the stream reads past its end and the values differ
  between the two vendor runs as well.

## libDictQueryClient

`noah-libs/libDictQueryClient/` (dictquery.h, dictquery.cpp, newword.h, newword.cpp, Makefile
running Qt 2.3's moc on newword.h). Status: complete. 32/32 exported functions are identical
(strict sweep), `make check` is identical, and every allocated section is byte-identical. The
stripped library differs from the vendor's in one byte: the `sh_addr` of the non-allocated
`.mdebug.abi32` section header, because our toolchain's crt objects add `.debug_*` sections.

- What it does: `DictQueryClient` is the sending side of the cross-dictionary queries. Each
  call builds the channel `NP1000/Dict_<name>` and the program name for the id, runs
  `LaunchEXE(exe, "-EXT", channel)`, then sends one QCop message:
  - `Query(QString word, id)`: `QueryWordMessage` (QString). Ids 0-12, 19, 20, 36-44, 46,
    56, 57, 59 and 60, with the same names as the server (2 and 44 longman, 39 and 40 newtech).
  - `Query(UINT32 index, id)`: `QueryWordIndexMessage` (INT16 id, INT32 index). The same ids
    except 59 and 60.
  - `Query(QString word, UINT32 index, id)`: `QueryOtherDictMessage` (INT16 id, INT32 index,
    QString). Only for 36 userdic, 41 prodic, 42 cartondic, 46 multinational and 56
    searchall. Any other id returns 1 without launching or sending.
  - `LaunchEXE`: calls `Global::execute(exe, arg)`, then checks
    `QCopChannel::isRegistered(channel)` up to 5 times, sleeping 0.3, 0.6, ... 1.5 s between
    checks (4.5 s in all). Once the channel is registered it returns 0, after a further 1.5 s
    sleep if the program name starts with ecdic, longman or gradedic. Otherwise it returns 1.
    It prints traces: `__PRETTY_FUNCTION__` with the vendor's source line numbers 748 and 766,
    and the strings `iLaunchTimes++ < MAX_LAUNCH_TIMES[1]`. The return type is an enum (its
    name is in the trace string, `E_QueryResult`). The message is sent even when the launch
    fails.
  - `AddWordToNewWord(lang, index, id)`: opens the `newword` dialog (word book group list) at
    (70,60). lang 1 selects the Chinese word book, anything else the English one (newecdic
    passes 0; cedict and ancientchi pass 1).
- `newword` (an NMQDialog, 236 bytes): runs `WBInit($OPIEDIR/Settings/WordBook.bin)`. If the
  book has no groups it creates `我的生词本`. It lists the groups, with the default group first
  and marked `(默认)`. A click on a group, or Enter (as an Accel event), saves the word with
  `WBAddWordToGroup`. The result is shown with `QMessageBox::information`:
  - `单词保存已满` when the group already has 100 words;
  - `生词保存成功!` on success (WB 22);
  - `单词已存在` when the word is already there (17).
  Escape closes the dialog (WBUnInit). The `WB*` functions are libDictEngine's, which is not
  in NEEDED: the apps load it. Their declarations, `tagWord` (6 bytes, packed) and
  `E_WB_Dict` are in newword.h for now (arities and argument widths from libDictEngine's
  code; the return codes come from these call sites).
- Vendor quirks (kept, commented):
  - An id without a case still launches an empty program name and sends to `NP1000/Dict_`.
  - A failed save calls `WBAddWordToGroup` a second time to read the reason.
  - The dialog's flags argument is passed as NMQDialog's `modal`.
  - `removeItem(i)` is called before the default group is inserted. It never removes
    anything, because the list holds only i items at that point.
  - The message boxes use `QObject::tr`, the caption and `(默认)` use `newword::tr`.
  - `AddWordToNewWord` is declared `int`, because the apps are compiled that way: with
    `void`, cedict's `HYDCDDetailWnd::ButtonClicked` changes. It returns no value. The
    `memset` of the tagWord is also needed: without it, gcc tail-calls `show()`, which the
    vendor does not.
  - `buffer[32]` and `nameBuffer[32]` are exported and unused.
- Source shapes that layout needs:
  - `newword::event` handles the keys in a `switch`. With if/else, the blocks come out in a
    different order.
  - As in the server, id 44 has its own copy of the longman case, placed before
    multinational.
  - The `<<` operations are separate statements.
  - Definition order: dictquery.cpp ends with `AddWordToNewWord`. newword.cpp runs ctor,
    dtor, closeEvent, event, initTitleList, procTitleListClicked, and gets the GBK codec
    from a `static inline` function. Both determine the order in which g++ emits the
    functions, and with it .text, .ctors and .dynstr. Function order follows the call
    graph and the creation of inline clones, not the definition order alone: no permutation
    without the inline function matched, and include order made no difference.
- Header: dictquery.h declares the whole class and `E_QueryResult` (`QUERY_OK` 0,
  `QUERY_FAIL` 1). The earlier `int Query(QString, ...)` is now `E_QueryResult`. The WB*
  API (`E_WB_Dict`, `tagWord`, the functions, the return-code macros) is libDictEngine's and
  is declared in dictengine.h. newword.h includes it.
- Declaration-count effect (gcc 4.1). How many declarations (DECL_UIDs) precede a function
  can change gcc's code for it. The UIDs feed hash-table order, then SSA numbering, then
  the operand order of commutative operations. Which counts are good looks random. Two app
  functions are sensitive to the shared headers: newecdic's
  `NECPropertyWnd::procWordListClicked` (one `addu`'s operand order) and ancientchi's
  `GCWordList::delSomechar` (registers). Every single header addition flipped
  newecdic's function on its own: the GC* section, GCParser, the client class or the
  enum. So did one to eight throwaway declarations; member order and enum position made
  no difference.
  The header set was therefore chosen from legitimate scope choices only: declare or omit
  real library functions no app calls (GCParser::DispParse, DispHeadwordParse,
  ParserBase::ParseInlinePinyin), keep WB* in newword.h or move it to dictengine.h, and int
  or enum Query returns. I tested all 32 combinations on the two sensitive objects. The
  one used is the complete one: everything declared, WB* in dictengine.h, enum returns.
  This is fragile. Any later change to a header that these apps include before those
  functions can flip them again, so every header change needs the check below.
- Check (2026-12-21, redone): each app is built from a clean copy of its working-tree
  sources, with DICTINC pointing first at the HEAD header set and then at the current one.
  The outputs are compared with cmp, and the strict sweep is run for newecdic and
  ancientchi. cedict, newecdic, gradedic and standingdic are identical to their HEAD-header
  builds in every object and binary; cedict equals the reference build. newecdic's sweep is
  228/231, the same as with the HEAD headers (this sweep counts one function more than the
  newecdic Makefile's 226/230). ancientchi cannot be built with the HEAD headers, which lack
  GC*. It is identical to its build with the previous working-tree headers, and its sweep
  is 200/201. libDictQueryClient and libDictQueryServer are unchanged.
  An earlier check that reported newecdic identical compared against a stale newecdic
  build and was wrong: with that header set, procWordListClicked had flipped back to the
  non-vendor operand order.
- `opie-vendor/noah-apps/dictcommon/hdrcheck.sh` (2026-12-21) is that check as a script:
  `hdrcheck.sh [-r REV] [-d SCRATCH] [-k] [-j N] [APP...]`, with the toolchain on PATH. It
  builds every dictionary app (each noah-apps directory whose Makefile includes
  dictinc.mk) from a clean scratch copy of its working-tree sources twice. The first build
  uses the noah-libs headers of REV (default HEAD), the second the working-tree headers;
  both go through the app's own Makefile with `DICTLIBS` pointing at the exported set. It
  cmp's every object and the binary and prints one line per app: `identical (n files)`,
  `DIFFERS: <files>` or `build failed ...: <first error>`. The exit status is 0 only if all
  are identical. The scratch directory is a mktemp directory, kept on failure. Verified
  (2026-12-21):
  - With the committed headers, all five apps (ancientchi, cedict, gradedic, newecdic,
    standingdic) are identical, also against `-r 4fd23269c~1`, and cedict equals the
    reference build.
  - Removing the `ParseInlinePinyin` declaration gives `newecdic: DIFFERS:
    necpropertywnd.o newecdic`.
  - Against 2c303cc02 (before the GRADE_/STD_ additions), gradedic reports a build
    failure.
  - One to four throwaway `extern int` declarations before `class DictQueryClient` left
    newecdic identical. Which counts are bad depends on the whole header set and can't be
    predicted, so the script has to be run on every header change.
- VM (2026-12-21): the harness `dqctest` (a QWS client) defines `Global::execute`,
  `QCopChannel::isRegistered`, `usleep`, `QMessageBox::information` and the WB functions
  itself, so the library's calls reach it. Each one logs its arguments and returns scripted
  values. The harness receives the library's messages on real channels and prints them. It
  covers:
  - all three queries for ids 0..62;
  - the launch wait (never registered; registered at the third check, for six programs);
  - the dialog: groups, list contents, Enter in five WB situations, clicks, Escape.
  Vendor, ours and vendor again give identical output (1397 lines, same md5), including the
  Chinese strings and the messages' bytes.
