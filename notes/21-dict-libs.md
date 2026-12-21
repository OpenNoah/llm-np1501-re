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
`Aisound5_CBLogISNULL.log`, data in `/mnt/Data/tts/Resource.dat`). Not reconstructed pending a
decision.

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
