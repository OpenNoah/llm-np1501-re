# 21 — the dictionary-family vendor libraries

The shared libraries the dictionary apps link (cedict, newecdic and about 20 more, plus
engspirit, ebook, AVTeach* and others): libSysThread, libspeakword, libDictQueryServer,
libDictQueryClient, libCaptureWord, libDictSetup, libreadafter, libNMCommonWidget,
libStudyEngine, libdictDataParser, libNMGui, libDictEngine, libTTS. Vendor files:
`mnt/ProgFS/QtPalmtop/lib/`. Sources: `opie-vendor/noah-libs/<libname>/` (`make`,
`make check`, `make sweep`, `make fd F=<sym>`).

## Survey (2026-12-21; ELF and disassembly)

Common to all 13: gcc/g++ 4.1.2 (libspeakword turned out to be C, see its section),
`-O2 -fPIC -fno-exceptions -fno-rtti` (libNMGui turned out to be built without -fPIC, see
its section; no frame pointers except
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
- dictengine.h: the 新科技 (newtech) section, with the newtech agent's amendment. These are
  NT*/NTCE* over data/NTechCE.bin, plus the shared headword helpers
  GetSortHeadWordOption, SetSortHeadWordOption, PreprocHeadword and StartsWith, all with C
  linkage. The types were checked against libDictEngine's entry code (disassembly):
  - `count` (NT/NTCEGetWordListByIndex) and `n` (NTCEGetAttrIndex) are masked to 16 bits,
    so `unsigned short`.
  - StartsWith returns 0 or 1. It is declared `bool` because newtech's `bool IsSubString`
    returns its result unconverted.
  - The sort option is a 32-bit word that is loaded and stored unchanged.
  - PreprocHeadword leaves only a scratch address in v0, so it is declared `void`.

  Declared in addition, though newtech doesn't call them: NTCEGetWordByIndex (shaped
  like NTGetWordByIndex) and NTFuzzySearchInit/Index/Final. Init is a tail jump to
  FuzzySearchInit, Index has NEC_FuzzySearchIndex's shape, and Final is an empty function.
  `NTConvertString(char *dst, const char *src)` is not declared. It lowercases A-Z, maps
  two GBK lead bytes and writes no NUL.

  The requested section alone flipped newecdic's `procWordListClicked` (hdrcheck.sh:
  DIFFERS). I tested all 32 subsets of the five uncalled functions. About a third keep
  newecdic, ancientchi and newtech identical, but declaring all five does not. Check
  (2026-12-21):
  - hdrcheck.sh reports all six apps identical, with newtech built as-is.
  - newtech is also identical with its provisional `ntengine.h` reduced to
    `#include "dictengine.h"`.
  - libDictQueryClient.so is unchanged.
- The 朗文当代 (lmdd_dict) declarations (2026-12-22). Every addition to a shared header changed
  another app:
  - the Lmdd* section in dictengine.h changed newtech's display.o;
  - LmddEntryParser in dictdataparser.h changed newecdic's necpropertywnd.o and newtech's
    display.o;
  - `NMIcon3Button::changeButtonFlag` in nmcommonwidget.h changed newecdic's
    necpropertywnd.o.

  Declaring changeButtonFlag together with other real NMIcon3Button members (all 64
  subsets of the destructor, setEnabled, the three event handlers and drawBackground)
  always changed one of newecdic, newtech (dictinfo.o) or ancientchi. The best candidate
  turned newtech's GetButtonImage from identical to 6 lines off.

  So the declarations went where only lmdd_dict sees them:
  - libDictEngine/lmddengine.h (tagLmddWord, 0x93a4 bytes, and the Lmdd* functions);
  - libdictDataParser/lmddparser.h (LmddEntryParser, 24 bytes);
  - changeButtonFlag under `#ifdef NMCOMMONWIDGET_CHANGEBUTTONFLAG` (lmdd_dict defines it,
    as readafter.h's `READAFTER_LIBRARY` gates the library-only part);
  - libmadplayer/madplayer.h (IsMp3OnIdle, StopMp3, DestroyMp3; C linkage), with the
    directory added to dictinc.mk. mp3wrap.h is the library's internal state.

  The types are lmdd_dict's (argument masking not checked against libDictEngine). The
  parser's layout was checked against libdictDataParser's disassembly:
  - its constructor stores 1 at +0x10 and 0 at +0x14;
  - ParseFactory::Produce allocates 24 bytes;
  - its vtable adds ParseExplainForPinyin, MarkBold and ChangeLing (each returns a QString,
    with the result pointer in a0) after ParserBase's slots.

  Declaring those, and the five base overrides, changed lmdd_dict's own code, so they are
  named only in a comment. Check (2026-12-22):
  - hdrcheck.sh reports all nine apps identical, and cedict equals the reference build;
  - a copy of lmdd_dict with its four provisional headers removed builds byte-identical
    (objects and binary) to the same copy with them.

- idiomdic (成语大辞典, notes 33) needed the idiom engine, three more CB* functions, IDIOMParser
  and the static ParserBase::ParseInlineColorPinyin (2026-12-22):
  - libDictEngine/idiomengine.h (IdiomEntry 0x620 bytes, CBEntry 0x83c8 bytes, the functions)
    and libdictDataParser/idmparser.h (IDIOMParser), for idiomdic only. Argument widths and
    return values were read in libDictEngine's code.
  - ParseInlineColorPinyin has to be in the class. Declared for every app, that one line changed
    ancientchi (attrdisplay.o), lmdd_dict (display.o, listdlg.o), newecdic (necpropertywnd.o)
    and idiomdic's own copyright.cpp (GetButtonImage: identical to 6 lines off). It is therefore
    under `#ifdef DICTDATAPARSER_COLORPINYIN`, which idmparser.h defines.
  - Check: idiomdic's binary is unchanged without its two provisional headers (same md5), and
    hdrcheck.sh reports the other ten apps identical.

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
  .text and .dynsym differ where FindMp3Index is 4 bytes short (2026-12-23).
- Residuals (2026-12-23, all 28 functions compared with resolved addresses, 25 identical):
  `FindMp3Index` 9 (one register copy and the start of the loop), `SpeakwordExistsByHeadword` 4 (one
  register), `SpeakwordRepeatByMp3Name` 2 (the order of two instructions at the end). What solved
  the others: the buffers are `char` arrays (our `unsigned char` with casts kept gcc from
  propagating the address), ReadLongmanEntry fills a struct of two 128-byte strings, and
  FindHeadwordIndex keeps its result in `mid` and has one exit. SpeakwordRepeatByMp3Name sets the
  playing flag before it clears the stop flag, and clears it before the repeat flag.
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
with documented residuals. 73 of 82 glue functions are identical (strict sweep), `make check`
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

Counts from the fdiff.sh of 2026-12-22, which also compares branch instructions (the earlier
version dropped every branch line, so the sweep said 77/82): InsertTag and InsertTagAdd 426
each (one macro; block structure: about 400 lines differ even with register names ignored; the
VM shows the same output), iTTS_AudioWrite 92 (`count` stays live across write(); placement of
the pointer increment), IsLangRoute 79, AiTTS_DoMessage 27 (register allocation of `msg`; the
same detail in AiTTS_Thread was fixed by the loop form), and AiTTS_GetAttrs, AiTTS_SetAttrs,
ivTTS_GetAttrs, ivTTS_SetAttrs 2 each (the vendor puts `move s3,a0` before the first branch,
ours puts it in the branch's delay slot). Tried without effect: condition orders in InsertTag's character test, case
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

## libCaptureWord

`noah-libs/libCaptureWord/` (captureword.h, cwengine.h, captureword.cpp, Makefile running Qt
2.3's moc on captureword.h). Status: complete with one residual function. 36/37 exported
functions are identical (strict sweep), and `make check` is identical (NEEDED, exports,
imports). .rodata, .data.rel.ro and .hash are byte-identical.
.text differs only inside `showWordDetail` and in what follows it (647 strict-fdiff lines
with branches compared, 74 with registers and branch targets masked; .text is 0x10 longer;
.dynsym and .dynstr differ through the shifted addresses). Verified 2026-12-21.

- What it does: `CaptureWord` (an NMQDialog, 248 bytes) is the popup the dictionary apps
  open on a selected word (cedict, newecdic, gradedic, standingdic, ancientchi and newtech
  all include it). The constructor:
  - cuts the word to 32 characters, sets the codec to GBK and the caption to
    `tr("CaptureWord")`;
  - places itself at x 20, 12 pixels below the selection point, or 121 above it when
    fewer than 112 pixels remain below (y 240);
  - makes itself 280x85 with title-bar buttons 4..7 and a rich-text NMQTextView (no frame,
    no horizontal scroll bar, viewport disabled);
  - runs `Speakword_Init($OPIEDIR/data/)`, then `showWordDetail`.
- `showWordDetail`, English (first character below 0x80): 新英汉 (`NEC_DictInit` on
  data/NewNec.bin and NecSpd.bin) through NECEntryParser.
  - `NEC_GetEntryIndexByHeadword(word, 0)`. If the headword lists variants ("a,b"), each
    variant must equal the first, or the word counts as not found.
  - Up to 10 entries from there are compared with `WordCmp` (sort option 4) and, after
    `PreprocHeadword` (option 12), with strcmp. The first equal one is taken. If a headword
    cannot be read, or WordCmp differs, the first entry is kept.
  - Not found: `BxckInit(data/Morphology.bin)`, then `Bxck_GetOrigiwordByHeadword` (base
    form). Otherwise, for words of 4 or more letters, the suffixes are stripped: -s then
    -es; -er as -r then -er; -est as -st then -est. Finally the fuzzy lookup
    `NEC_GetEntryIndexByHeadword(word, 1)`, or entry 1.
  - It shows the entry as `<font >%1</font>` in font noah 16. The word becomes the
    preprocessed, stripped headword. The mp3 name (entry +0xed1) is stored for the speak
    button.
- `showWordDetail`, Chinese: the word goes to GBK.
  - 成语 first: `IdiomInit(data/idiom.bin) == 1`, then `IdiomSearchWordIndexByEnter`, shown
    through IDIOMParser.
  - Otherwise 现代汉语: `XH_EngineInit(data/NewXHSJ.bin, 1)`, `XH_GetIndexFromWord`,
    `XH_GetExplFromIndex`, shown through XHSYParser (its member at +16 set to 1).
  - In both, `([^)]*)` is removed from the headword.
- Buttons:
  - 4 `Query(word, DICT_SOUCI)` and 5 `Query(word, DICT_SOUJU)`; each `accept()`s on
    success.
  - 6 `AddWordToNewWord(!english, index, dict)`.
  - 7 and F5 `SpeakwordByMp3Name`.
  - Images `/pics/np1000/dict/` jump, souju, save, truevoice (`_clk` when state has bits 1
    and 2). The speak button shows truevoice_gry for Chinese words and for words without a
    recording.
  - Tooltips: three English, one `句子搜学`.
  - `aboutToQuit` → `procAppQuit`: `XH_EngineUninit(0, 1)` after a 现代汉语 lookup,
    otherwise NEC_DictFinal and BxckFinal, then Speakword_Final.
- Vendor quirks (kept, commented):
  - The idiom engine is never closed.
  - `m_info` is never freed.
  - The info block is allocated with plain `new`, so the speak button passes uninitialized
    heap bytes as the mp3 name after a Chinese lookup.
  - Two `stripWhiteSpace().ascii()` and one `m_word.ascii()` results are unused.
  - The rect argument is stored and never used.
- Source shapes that layout needs:
  - Definition order: showWordDetail first, then procAppQuit, GetButtonWidth,
    GetButtonIntervalWidth, keyPressEvent, GetButtonTip, addToWorkbook, GetButtonImage,
    ButtonClicked, the destructor, the constructor. It was found with the hill climb
    (tools/osort.py) given the static initializer's vendor address. With it every
    function, the static initializer included, is emitted in the vendor's order, and
    .rodata matches.
  - GetButtonTip's switch lists the cases in the order 7, 6, 4, 5: that orders the strings.
  - ButtonClicked is an if/else chain.
  - procAppQuit calls Speakword_Final once, after the if/else.
  - GetButtonImage picks the image with a pointer conditional (`cond ? a[1] : a[0]`).
  - The Morphology.bin path is a temporary inside the BxckInit call.
- Residual `showWordDetail` (8 KB). Same calls in the same order, same conditions.
  - Known since 2026-12-22: the looked-up index and the final one are two variables; the ten-entry
    loop is a `for`; the base-form search is `if (found == -1 && BxckInit(...))`, not nested.
  - Left: two string releases and the exits of the variant loop stand elsewhere, and the vendor
    keeps the constant 10 in a register. gcc places the first by branch frequency. The second
    follows from an extra block before the ten-entry loop.
- Header: captureword.h now declares the whole class (members at the vendor offsets,
  `procAppQuit` a protected slot as in the metaobject). That makes newtech's
  `NTDictInfo::GetButtonImage` identical: newtech goes from 219/221 to 220/221 (the
  declaration-count effect, in the good direction). The libDictEngine and libdictDataParser
  API that only this library uses (Idiom*, XH_*, Bxck*, EndsWith, WordCmp, IDIOMParser,
  XHSYParser) is declared in the private cwengine.h, with types from the libraries' code.
  Declaring it in dictengine.h or dictdataparser.h changed newecdic's
  `NECPropertyWnd::procWordListClicked` and, with all three, cedict's hydcdpropertywnd.o.
  hdrcheck.sh (2026-12-21): ancientchi, cedict, gradedic, newecdic and standingdic are
  identical. newtech DIFFERS in dictinfo.o, which is the improvement just described.
  cedict still equals the reference build.
- VM (2026-12-21): the harness `cwtest` interposes Query, AddWordToNewWord,
  SpeakwordByMp3Name and the engine finalizers, and uses the real engines and data. For 22
  words it prints the popup's caption, geometry, word, info, text, font, the button tips
  and image checksums. It then presses buttons 3..8 (Query returning 0 and 1), F5 and F4,
  and runs procAppQuit.
  - The words cover English exact, case, spaces, -s, -es, -er, -est, Bxck base forms,
    variant headwords, the fuzzy fallback and a long word; Chinese idiom, 现代汉语
    (one and several characters, a rare character); and the empty word.
  - Vendor and ours give identical output (1339 lines, same md5). A second vendor run
    differs only in the uninitialized mp3 bytes after the two idiom lookups.

## libDictSetup

`noah-libs/libDictSetup/` (dictsetup.h, setupdialog.cpp, dictsetup.cpp, Makefile running Qt
2.3's moc on dictsetup.h). Status: complete. 34/34 exported functions are identical (strict
sweep), `make check` is identical, and every allocated section is byte-identical, function
addresses included. The stripped library is 32 bytes longer than the vendor's, in the
non-allocated `.pdr` (one more procedure record, from our toolchain's crt objects), which
shifts the section headers after it. Verified 2026-12-21.

- What it does: the shared dictionary settings, `$OPIEDIR/Settings/dictSetup.conf`, group
  `dictSetup`. Keys and defaults:
  - SoundModel 0 (0 自动朗读, 1 手动朗读);
  - RereadNum 5 (0 无限, 1..5);
  - RereadModel 0 (0 直接复读, 1 间隔复读);
  - FlashSound 0 (动漫词典声音: 0 开启, 1 关闭);
  - FontSize 1.
- `CDictSetup` (4 bytes, a `Config *`):
  - GetFontSize/SetFontSize;
  - DefaultConfig writes all five defaults, without `write()`;
  - GetOptions returns a malloc'ed, zeroed 20-byte block (SoundModel, RereadNum,
    RereadModel, FontSize, FlashSound) that the caller frees.
- `SetupDialog` (288 bytes, an NMQDialog, 词典设置, 320x240, shown maximized):
  - four rows, each an icon (`/pics/np1000/dict/deco_set_*.png` through
    Dict_qembed_findData), a label and a combo box, for SoundModel, RereadNum, RereadModel
    and FlashSound;
  - buttons 恢复默认值 (DefaultConfig: combos and file entries to the defaults), 确定
    (WriteInConfig: the four combos plus FontSize 1, `write()`, close) and 取消 (close);
  - Escape as an Accel event closes it;
  - the constructor runs ReadOutConfig;
  - GetButtonImageSrc returns a null string;
  - ButtonClicked does nothing.
- Vendor quirks (kept, commented):
  - the RereadModel icon's file name is `deco_set_repeatmode .png`, with a space;
  - ButtonClicked's only code is an unused QString;
  - WriteInConfig always writes FontSize 1;
  - the member at +0x11c is zeroed and never used.
- Header: dictsetup.h declares both classes, with the members at the vendor offsets and
  the three public slots in the metaobject's order. `CDictSetup::Options` keeps the apps'
  field names (`i0`, `soundMode`, `repeat`); comments give the keys. Note that `soundMode`
  is RereadNum and `repeat` is RereadModel. The block gained the last two fields
  (fontSize, flashSound). hdrcheck.sh (2026-12-21): no app object that includes
  dictsetup.h changed. The only DIFFERS is newtech's dictinfo.o, from captureword.h (see
  libCaptureWord). cedict still equals the reference build.
- Source shapes that layout needs:
  - Two compilation units, as in the vendor: setupdialog.cpp (SetupDialog, with the
    thunks and `QGList::count` after it) and dictsetup.cpp (CDictSetup). Then the moc
    object, which holds the only static initializer.
  - GetOptions reads each entry into a local before storing it. With
    `opt->x = readNumEntry(...)` the store is scheduled before the key's destructor.
  - Definition orders: setupdialog.cpp ctor, GetButtonImageSrc, dtor, ButtonClicked,
    event, WriteInConfig, ReadOutConfig, DefaultConfig; dictsetup.cpp ctor, dtor,
    GetOptions, DefaultConfig, SetFontSize, GetFontSize. Both were found by exhaustive
    search over definition orders.
  - `event` calls `close(FALSE)`, not `close()`. Function emission follows the cgraph
    postorder, and the newest nodes are inline clones. Each constructor has six inlined
    `operator+(QString, const char *)`. Which constructor gets the newest clone is decided
    by ties in the inliner's heap, and that is what puts the vendor's C2 before C1. The
    tie order depends on the other inline call sites in the unit. Dropping the one
    `QWidget::close()` call site gives the vendor's order. No definition order does it
    without that change: 5040 orders with the constructor first, and part of the rest,
    were tried.
  - A `picPath()` inline helper also gave C2 first, but added a QString temporary to both
    constructors.
- VM (2026-12-21): the harness `dstest` runs with a scratch OPIEDIR, `pics` linked to the
  real one.
  - CDictSetup: GetOptions with no file, Get/SetFontSize, DefaultConfig.
  - SetupDialog twice (without, then with a settings file): caption, geometry, flags, the
    vendor byte, focus proxy, the metaobject slots, every child widget (class, geometry,
    text, pixmap size, combo items and current item, font) and the title-bar virtuals.
  - It then runs ReadOutConfig, DefaultConfig and WriteInConfig, presses the three
    buttons, and sends Accel Return, Accel Escape and KeyPress Escape. The settings file
    is printed after each step.
  - Vendor, ours and the vendor again give identical output (141 lines, same md5).

## libreadafter

`noah-libs/libreadafter/` (readafter.h, colorprocessbar.h, readafter.cpp, Makefile running
Qt 2.3's moc on readafter.h). Status: complete with one residual. 59/60 exported functions
are identical (strict sweep) and `make check` is identical. The exception is
`ReadAfter::event`, 10 lines (45 before 2026-12-23, see below). Because `event` is a different size, the
addresses after it cannot match. Verified 2026-12-21.

- What it does: the read-after (跟读) dialog that the dictionary apps open (10 apps
  use it, among them newecdic, gradedic and newtech) (`ReadAfter`, an NMQDialog, caption `tr("Follow Me")`, 200x123). Under a ColorProcessBar,
  a label shows speaking.../recording.../playing....
  - `readWord(const QString &)` or `readWord(uint)` resets it and runs it modally. The
    uint form sets the mode to the Longman index.
  - The Show event starts a 500 ms timer. Its first tick speaks the word through
    libspeakword. setMode picks how: by headword (mode 0), by Longman index (mode 1), or
    by MP3 name in GBK (mode 2, used by the apps).
  - While the word plays, a 100 ms timer advances the bar's 15 steps. When the bar is full
    and the word has stopped, the recording length becomes 3 x the last play time.
  - record() records `/tmp/readafter.wav` through librecorder. If InitRecordWAV fails, the
    dialog closes and shows 'readafter not available' / 'audio device busy'.
  - When the recording ends, the word is spoken again, then the recording is played.
    After it, stopPlayRecord, askAction and score set state 4 and accept().
  - accept() stops whatever the current state runs and calls Speakword_Init again.
    Escape (as an Accel event), Close and WindowDeactivate all accept.
  - cancel() sets a flag that the speak and playback checks honour.
  - The application's aboutToQuit runs Speakword_Final.
- ColorProcessBar: Qt 2.3's QProgressBar copied into a header, every function inline (the
  library exports them as weak symbols), with no Q_OBJECT (the vtable uses QFrame's
  metaobject) and no d pointer (sizeof 208). The vendor's changes:
  - segmented units coloured by position (green, yellow, red thirds);
  - unit height 24 (Qt: 12);
  - the text width forced to 2 and no drawText (the "100%" metrics are still computed);
  - the segmented bar is used for every style but Motif, and the Motif mask draws nothing.
- Vendor quirks (kept, commented):
  - PlayWAVFile is declared with one argument. librecorder's real signature is
    `(name, loop)`, so loop is whatever is left in a1.
  - If InitPlayWAV fails, playRecord returns with no timer running. The dialog stays open
    in state 3 until Escape, Close or deactivation (the VM harness's watchdog rejects it).
  - m_time, m_index and m_cancelled are not initialized by the constructor.
  - The destructor deletes only the record timer, the bar and the layout.
  - The Speakword_Init result is stored but never read.
  - In ColorProcessBar the colour starts as `QColor(QColorGroup::Highlight)` (a role
    number used as an RGB value), and the computed text width is overwritten with 2.
- Header: readafter.h declares the full class (members at the vendor offsets, the six
  protected slots in the metaobject's order), but only under `READAFTER_LIBRARY`, which the
  library's Makefile defines. The apps see the constructor, destructor, setMode,
  readWord(QString) and a padding array that makes the object 264 bytes. The extra
  declarations add no virtual functions, so the layout and vtable are the same either way.
  - Declaring the full class to the apps changed newtech's display.o
    (`NTDisplay::GetButtonImage`, the declaration-count effect above). Each addition was
    harmless alone. Adding throwaway method declarations to the HEAD header flipped it
    from 17 to at least 64 and left it alone at 16 or fewer and at 80 or more, so the
    pattern looks random.
  - hdrcheck.sh (2026-12-21): ancientchi, cedict, gradedic, newecdic and standingdic are
    identical. newtech differs only in dictinfo.o, the captureword.h improvement
    (newtech 220/221). cedict still equals the reference build.
- Source shapes the code needs:
  - m_speakInit and m_cancelled are `uchar`, not bool. With bool the byte stores in the
    constructors and readWord are scheduled differently. With `char`, procPlaywaveCheck
    and procSpeakwordCheck change.
  - accept() and event() are if/else chains, not switches, and each branch of event()
    returns its own `NMQDialog::event(e)`.
  - init() spells the result as `if (!Speakword_Init(dir)) m_speakInit = FALSE; else
    m_speakInit = TRUE;`.
  - drawContents: the thresholds reuse the unit computation's `bar.width() - textw - 2`,
    and the red test comes first (`if (pos >= w * 2 / 3) red; else if (pos >= w / 3)
    yellow; else green`). With `pos <` tests, the thresholds from `bar.width() - 4` gave
    150 lines and the shared subexpression gave 30.
- `ReadAfter::event` (solved 2026-12-23 but for 10 lines): the vendor's function has no `return`
  before its last statement, `NMQDialog::event(e);`. So the call is a jump (`jr t9`), and the callers
  get the result because it is still in v0. The source has that form for gcc 4 only, other compilers
  get the return. The 10 lines: gcc copied this call behind the timer's start in the vendor.
- Function order: not the vendor's (unresolved; nm -n, 2026-12-21). The definition order in
  readafter.cpp is the best the osort hill climb found (from the original order). Four more
  climbs from random orders did worse (23 to 25 of 54 symbols in common order). What still
  differs:
  - procAppQuit and stopPlayRecord are swapped, and record comes later.
  - The vendor emits the deleting destructor (D0) between accept and event, apart from
    D1/D2, and its two thunks before the ColorProcessBar block. Its D1 thunks come last.
    Ours emits D0/D1/D2 together and all four thunks after the weak functions.
  - The ColorProcessBar destructors come before setIndicator and drawContentsMask in the
    vendor.
  Reordering the in-class definitions in colorprocessbar.h moves only the ColorProcessBar
  functions, not the thunks. The order affects addresses only. The code of every function
  but `event` is identical.
- VM (2026-12-21): the harness `ratest` interposes librecorder, libmadplayer and
  libspeakword (plus usleep, remove and QMessageBox::information). Each stub logs its
  arguments and the dialog's state: m_state, m_time, the label, the bar's
  steps/progress/indicator, and a checksum of the bar grabbed into a pixmap. The stubs
  return scripted values, and the dialog's own timers drive it.
  - Scenarios: modes 0 and 2, a GBK word, readWord(uint), InitRecordWAV failing,
    InitPlayWAV failing, Escape while speaking, cancel() while speaking and while playing
    back, Close while recording, and the bar in a Motif-reporting style with an auto
    mask.
  - Two values are not deterministic in the vendor library either, so they are not
    printed: m_time before the first SpeakwordGetLastPlaytime (uninitialized), and the
    bar while the progress timer races the speak timer.
  - Vendor, ours and the vendor again give identical output (443 lines, 193 bar
    checksums, same md5).

## libNMGui

`noah-libs/libNMGui/`: nmqtextview.h/.cpp (NMQTextView), nmqrichtext_p.h/nmqrichtext.cpp (the
rich-text engine), autoscreen.h/.cpp (AutoScreen), nmqstylesheet.h (NMQStyleSheet, inline +
moc), nmgui.h (the apps' header, unchanged), Makefile (moc on nmqtextview.h, nmqstylesheet.h
and autoscreen.h). Status: complete with residuals.
- 329/338 exported functions are identical (2026-12-23; 327 before; strict sweep, with the fdiff.sh of 2026-12-22 that
  compares branches). `make check` is identical (NEEDED, SONAME, RPATH, exports, imports).
- .rodata, .data.rel.ro and .eh_frame are byte-identical. .data, .ctors, .dtors and .rel.dyn
  differ only by pointers shifted with .text (createRichText and ttsfunc_dlclose, see Residuals).
- The exported functions are in the vendor's address order, except one QList destructor
  variant. Of the 11 static functions, 10 differ only in addresses; isGbkHanzi differs in 34
  lines.
- Verified 2026-12-22.

- Base: the vendor copied Qt 2.3's qtextview.cpp, qrichtext.cpp and qrichtext_p.h (the
  Qtopia-patched qt-2.3.10 tree, QT_NO_DRAGANDDROP, QT_NO_PROPERTIES) and renamed QTextView,
  QRichText, QText* and QtTriple to NMQ*. QTextCustomItem keeps its Qt name: the library imports
  it from libqte. The sources here are those files renamed the same way, with the vendor's
  changes applied. Objects in the vendor's order: nmqtextview, nmqrichtext, autoscreen, then
  the three moc files.
- Built without -fPIC (Makefile comment). The vendor's rich-text code never calls the empty
  `~NMQRichTextFormatter`. gcc 4.1 marks a function const only if it binds locally, which
  without -fPIC every function does. With -fPIC the calls stay, the sweep was 304/338
  (325 without), and the order gcc emits the rich-text functions in differs. The other
  libraries so far match with -fPIC.
- What the vendor added to the view (names ours):
  - A tap on a Latin word or a GBK hanzi word selects the whole word. A tap on an image
    selects the image, and the release emits `imageClicked(n)`: the image's number in the
    document, counted from 1. When a selection ends, `textSelected(text, rect, pos, method)`
    is emitted: the lines' rectangle and the pen position in global coordinates, and
    SelectByTap or SelectByDrag (the selection left the item it started in).
  - A drag grows the selection by whole words.
  - `visibleText()`: the text from the line under the top edge to the line above the bottom
    edge.
  - `setPageKeyEnabled(on)` / `getPageKeyEnabled()`: with `on` FALSE, an event filter
    (PageKeyEater) takes the page keys away from the view so its parent gets them.
  - keyPressEvent scrolls by the scroll bars' line steps (Qt: 10 pixels).
  - styleSheet() creates an NMQStyleSheet on first use (deleted with the view): `<img>` makes
    an NMQTextImage, every other tag goes to QStyleSheet::tag.
  - createRichText uses a margin of 4 when the view is narrower than 240 pixels (8 otherwise).
  - QTextViewData gains selrect, selpos, imageindex, three NMQtTriple (origin, start, end),
    three flag bits (tap, image selection, dragged), two bits that init() clears and nothing
    reads, and the page-key filter with its flag.
- Rich-text changes:
  - isBreakable is the vendor's own: Latin text breaks after anything but a letter or '&',
    and more Unicode rows count as breakable or not.
  - A selected image is XOR-filled with orange (0xfa,0x84,0x57). drawLine skips the
    highlight fill for custom items and passes the selection in the new
    `NMQTextOptions::itemSelected`.
  - `NMQRichTextFormatter::right` tests `currentoffset <= len - 1` (Qt: `<`), so the offset
    can reach the end of a multi-character item before moving on.
  - parsePlainText: an entity (`&...;`) ends a word when only one word is wanted (Qt reads
    on). Plain text converted with &nbsp; therefore breaks at the entities.
  - The last two were found by the VM harness, after the fdiff fix (below): the old sweep
    showed `right` as a 2-line operand swap and parsePlainText as scheduling.
- AutoScreen (dlopen of libTTS for `TTS_GetCurrentState`): procScrollScreen(view, player)
  hands the visible text to the application's `TTSPlayer::playTTS`. A 2 s timer then
  scrolls on when the engine is idle, and finishAutoScreen is emitted at the end.
  ttsfunc_dlclose and dl_TTS_GetCurrentState are exported free functions. TTSPlayer has no
  symbols in the library.
- Vendor quirks (kept, commented): U+0888 is dropped from words, plain text and entities;
  the "QTextImage: cannot load %s" warning in createRichText was not renamed; NMQStyleSheet
  builds an "hr" string it never compares; AutoScreen reads one value and drops it.
- Header: nmgui.h stays the apps' header. It declares `NMQTextView : QTextView` with no data
  members and a padded AutoScreen. The apps import only `NMQTextView::` and `AutoScreen::`
  symbols, the vtable layout and object sizes are the same, and the `QTextView::` imports in
  newtech, ancientchi, newword and libStudyEngine are real QTextView objects. The library
  uses its own headers, which the apps never see. hdrcheck.sh (2026-12-22, HEAD 490a7eb66 vs
  the working tree with the new libNMGui headers): all nine apps identical (ancientchi,
  cedict, gradedic, HandBookcase, lmdd_dict, newecdic, newtech, oxforddict, standingdic).
- Source shapes the code needs:
  - textview function order from the osort hill climb (62/62 of the ordered symbols).
  - press: the tapped image's position goes into one local NMQtTriple assigned to
    selorigin and selstart.
  - release: the selection method is computed into a local before `emit textSelected`.
  - parseWord spells the U+0888 test `QChar( 0x88, 0x08 )`; the other sites
    `QChar( (ushort)0x0888 )`.
  - isGbkHanzi converts through a temporary (`strcpy( gbk, codec->fromUnicode( s ).data() )`)
    into a `char` buffer.
- Residuals (strict fdiff lines; semantics checked by hand, the same in each):
  (2026-12-23, addresses resolved: 341 of 350 paired functions identical, 9 left; two of these only
  because the tool has no name for the vendor's atexit functions.)
  - createRichText 1348: four times the same map lookup; gcc inlines the `~QString` calls of some of
    them and not of others, and the vendor's choice is another one. Size 8 bytes apart.
  - viewportMousePressEvent 178: registers (which of two addresses lives on the stack).
  - ttsfunc_dlclose 10: the vendor has the function's end twice.
  - atEndOfLine 4, the NMQTextRichString copy constructor 4, makeTextFormat 2, remove 2:
    commutative operand orders. These come and go with unrelated edits in the unit.
  - Solved: isGbkHanzi (three small predicates on a pointer to a `char` buffer), setText, init and
    `QMap<QString,QString>::operator[]`. The last three depend on gcc's declaration numbers (an include
    in front of the unit is enough: <sys/types.h>); setText and init reload `d` or not with it.
  - The image tap builds both triples before it stores one, and keeps the line's rectangle in a local.
- fdiff.sh (2026-12-22): its line pattern stopped at the space before a branch target's
  `<sym+0x..>`, so every branch and jump line was dropped from the comparison. Flipped
  conditions and different targets did not show. Now branch targets are kept (`+offset`
  inside the function, `<sym>` at a symbol), and unparsed lines are printed, not dropped.
  The earlier libraries were re-swept: libDictQueryServer, libDictQueryClient and
  libDictSetup are unchanged; libTTS is 73/82 (was 77/82); libCaptureWord and libreadafter
  keep their one residual each.
- VM (2026-12-22): the harness `nmtest` shows an NMQTextView (220x200) and drives it through
  the following, printing after each step the contents size and position, documentTitle,
  visibleText, the selection and a checksum of the viewport grabbed into a pixmap:
  - documents: headings, fonts, alignment, lists, blockquote, pre, a table, a rule,
    entities, images from the default mime source factory, links, GBK text, plain and
    auto-detected text, append, a context, paper and link colours, `<qt bgcolor text>`;
  - taps on words and images, drags, selectAll and clearSelection;
  - keys with and without the page-key filter;
  - heightForWidth, and AutoScreen over a long document with a logging TTSPlayer (libTTS
    is not loadable in the VM, so TTS_GetCurrentState is -1 and the run ends at the
    watchdog after one playTTS).
  - Vendor, ours and the vendor again give identical output (163 lines, same md5). Before
    the `right` and parsePlainText fixes, ours laid out the &nbsp; document 37 pixels
    wider, gave a different drag rectangle, and hung in the long-document drag.

## libNMCommonWidget

`noah-libs/libNMCommonWidget/`: one .h/.cpp pair per widget class (nmicon2button, nmicon3button,
nminputwidget, nmmainfunwidget, nmmainnewwordwidget, nmwndheader, nmwndfooter, nmlineedit,
nmlistbox, nmexplainwidget, nmfollowlist, nmcategorylist, nmmessagedialog, nmtimermsgbox),
dictqembed.cpp (`Dict_qembed_findData`), nmcommondefs.h (the enums), nmbuttonpics_p.h (the
button picture table), nmcommonwidget.cpp (empty, see below), nmcommonwidget.h (the apps'
header, unchanged), Makefile (moc on the 12 headers with Q_OBJECT). Status: complete with
residuals.
- 261/269 exported functions are identical (strict sweep). `make check` is identical
  (NEEDED, SONAME, RPATH, exports, imports).
- Every section has the vendor's size except .text, which is 0x10 short (drawContents, see
  Residuals); the sections after it sit 0x10 lower. .data, .eh_frame, .rel.dyn, .hash,
  .gnu.version(_r) and .MIPS.stubs are byte-identical. .rodata (strings, moc metadata)
  differs only in 5 jump-table bytes, and .data.rel.ro (the picture tables, vtables, moc
  tables), .ctors and .dtors only by pointers 0x10 lower, all from that shift. .got has the
  shift plus the entries of the out-of-order functions. .dynstr has the same strings in a
  different order, which follows the function order.
- Function order: about 16 of the 361 functions are out of the vendor's order (see
  Residuals). Of the static functions, the two `picName` copies have the vendor's code
  (compared by hand); the static initialisers have the vendor's sizes (not compared
  instruction by instruction).
- Verified 2026-12-22.

- Build: -O2 -fPIC -fno-exceptions -fno-rtti, as the other dictionary libraries; the vendor
  has no SONAME and an RPATH naming its SDK. Objects in the vendor's order: the widget
  classes, dictqembed, nmtimermsgbox, one empty object, then the moc objects. The vendor
  library has 32 `.comment` entries; minus the four crt files that is 28 objects, but only 27
  contribute code or data. nmcommonwidget.cpp stands in for the empty one (its name and
  position are unknown: all `.comment` entries are the same string).
- VENDORPATHS (Makefile, default 1): `QStringList::operator[]` in NMCategoryList inlines
  QValueList's ASSERT, whose `__FILE__` is the vendor's Qt include path, a string in
  .rodata. make runs itself again under bwrap with our Qt tree mounted at the vendor's path
  (a tmpfs over /home, the existing entries bound back), as HandBookcase does.
  `VENDORPATHS=0` builds without bwrap; then only that string differs.
- The classes (sizes from the vendor's `operator new` calls; names of parameters, members
  and enumerators ours):
  - NMIcon2Button, NMIcon3Button: picture buttons over a 24x3 table of
    `/pics/np1000/dict/dui_att_*.png` names (normal, `_clk`, `_gry`); id 24 falls back to
    row 0. Each object has its own static copy of the table and of `picName` (two copies in
    .data.rel.ro, as in the vendor). Icon2 toggles on each click; Icon3 shows the pressed
    picture while pressed and the grey one when disabled. Both emit
    `clicked(E_ButtonFlag, E_ButtonClickState)`.
  - NMInputWidget: a caption and an NMLineEdit over a background picture. A FuzzyKeyEater
    event filter swallows `?` and `*` while the line is empty. The text is kept in the
    static `NMInputWidget::commonText` (shared by all input widgets; `resetCommonText` puts
    it back). Signals textChanged, pressFunKey.
  - NMLineEdit: QLineEdit that emits `pressFunKey(key)` on every key release. Not libnm's
    NMLineEdit (a different class of the same name).
  - NMMainfunWidget, NMMainNewwordWidget: the dictionary main screens' function lists (4
    items with icons, 2 text items); `clicked(id)`.
  - NMWndHeader, NMWndFooter: caption bars with an icon and a row of added buttons. The
    footer has no Q_OBJECT.
  - NMListBox: QListBox with an id per item (`QMap<QListBoxItem*,int>*`) and signals for
    Down on the last item, Up on the first, and Enter.
  - NMExplainWidget: an NMQTextView (libNMGui) filling the widget; forwards textSelected.
  - NMFollowList: a 1x3 grid (left widget, right widget, scroll bar) with a waiting label.
  - NMCategoryList: a QFrame showing a QStringList in columns, 25 pixels per row, with a
    hand picture at the current item; keys move the current item, `pressed(i)`.
  - NMMessageDialog::information(parent, text, msec, w, h): a centred modal box, deleted by
    its single-shot timer. NMTimerMsgBox::information(background, icon, caption, text): a
    box closed (not deleted) by a 2 s timer; the last one is kept in `m_spMesssageBox`.
  - `Dict_qembed_findData(name)`: `$OPIEDIR` + name, or a null string for a null name.
    Nothing is embedded in spite of the name.
- Vendor quirks (kept, each commented in the source): NMMessageDialog and NMTimerMsgBox pass
  `QDialog(parent, name, TRUE, WStyle_Customize)` whatever modal and flags they are given;
  the NMFollowList constructor ignores rows and cols; NMMainfunWidget checks `m_iconsOn[i]`
  but draws `m_icons[i]`, repaints item 0 two pixels taller instead of lower on release, and
  repaints the previously pressed item without the 2-pixel offset of items 1-3 on press;
  NMCategoryList's press handler has no break (the last item under the pen wins);
  `NMIcon3Button::changeButtonFlag` deletes the old pictures without clearing the pointers
  (they are overwritten right after); `NMLineEdit::event` calls
  `topLevelWidget()->isActiveWindow()` on FocusOut and drops the result.
- Header: the library's class headers are private; nmcommonwidget.h stays the apps' header
  (padded classes, app-facing declarations). One difference is noted there:
  NMMessageDialog::information sets no return value in the library (void in the private
  header), while the apps' header says `int`. The reconstruction changed no app header. The
  one later change, changeButtonFlag for lmdd_dict, is gated by a macro (see "Header
  requests from the app agents").
- Source shapes the code needs (each found by compiling variants against the strict fdiff):
  - `NMIcon3Button::setEnabled`: one `update()` after the if/else.
  - `NMLineEdit::event`: an if chain with its own `return QLineEdit::event(e)` inside the
    FocusOut branch (the vendor has two calls).
  - `NMMainfunWidget::mousePressEvent`: the old item is repainted through a QRect, and the
    loop returns after a hit.
  - NMCategoryList::keyPressEvent is an if/else chain (not a switch).
  - NMMessageDialog::information stores the height before the width.
  - `picName` copies `state` into a local before the fallback test (the vendor's code has
    the copy).
  - `NMInputWidget::commonText` is initialised `= 0`: the vendor's static initialiser calls
    `QString(const char *)` with a null pointer, not the inline default constructor.
  - Function order from the osort hill climb per object, each order checked against the
    sweep. gcc's inlining depends on definition order: osort's first NMListBox order made
    insertItem and ID differ by 461 and 532 lines. An exhaustive search of NMListBox's 5040
    orders gave 280 with the vendor's emission order; 154 of them keep every function's
    size, and the one closest to the old order is used. -fdump-ipa-cgraph's "Optimized
    callgraph" section predicts the emission order exactly (the HandBookcase agent's
    cgorder.py; its default "Final callgraph" section does not).
- Residuals (strict fdiff lines; semantics checked by hand, the same in each):
  - NMCategoryList::drawContents 315: register allocation. The vendor keeps `off + 2` as a
    loop invariant of its own (one more spill slot, frame 216 against 208, and 5 more
    instructions: the 0x10 .text difference). gcc here re-merges it into `(x + 2) + off`
    however it is spelled (named, hoisted, bracketed).
  - NMCategoryList::mouseReleaseEvent 8, keyPressEvent 6: commutative operand orders.
  - NMMainfunWidget C1/C2/D2 2 each, NMMainNewwordWidget D1 and mouseReleaseEvent 2 each:
    commutative operand orders, the first ones in the compiler-generated array loops. They
    do not move with source spelling.
  - The drawContents form matters for the order too: with `drawText(QRect(...), ...)` the
    function is 305 lines away, but the constructors move after it and nmcategorylist's
    strings in .rodata come out in a different order. The plain form is kept: the strings
    match and the order is closer.
  - Function order (about 16 functions): no definition order reaches the vendor's for
    NMMainfunWidget (best 7/10 over all 5040 orders) or NMCategoryList (osort and every
    order two moves away: 9/12, the constructors and mousePressEvent). The rest are single
    functions in NMIcon3Button, NMMainNewwordWidget, NMWndFooter, NMMessageDialog and
    NMTimerMsgBox, where osort's best is one short; the weak FuzzyKeyEater destructors and
    `QObject::metaObject` come out three functions early (osort scores strong symbols
    only).
- VM (2026-12-22): the harness `cwtest` creates every class, drives it with method calls,
  mouse and key events, and prints after each step the geometry, the signals emitted and a
  checksum of the widget grabbed into a pixmap; then both message boxes run with their
  timers. Vendor, ours and the vendor again give identical output (513 lines,
  same md5), on the final build. The harness prints signal arguments, item ids, the
  scroll-bar values and the top-level widgets, so it checks behaviour, not only the
  pictures.

## libNETEngine, libNETEngine_EC, libNETEngine_CE (prodic's 专业词典 engines)

`noah-libs/libNETEngine/`: one directory for the three libraries (`make`, `make check`,
`make sweep`, `make fd L=EC|CE F=<sym>`). Status: complete with one residual instruction
(unzip_mixedstring, below): EC 42/43 and CE 45/46 functions identical (strict sweep, exported by name and static ones by
the vendor address ranges in `statics.EC`/`statics.CE`), `make check` identical for all
three, behaviour identical (qemu-user and VM harness).

- Files: `netengine.h` (the app API, C linkage, for prodic), `nethelp.h` (the shared
  helpers), `netec.c` and `netce.c` (the two engines), `headword.c`, `decode.c`,
  `huffman.c` (helpers), `statics.EC`, `statics.CE`.
- Build: C, gcc 4.1.2 `-O0 -g -fPIC` (frame pointer, every local on the stack), linked with
  g++ `-shared -nodefaultlibs --no-as-needed`, NEEDED libpcre libqte libstdc++ libm libgcc_s
  libc, the vendor RPATH, no SONAME. The vendor objects were built with `-g`: it is needed
  for `DT_MIPS_UNREFEXTNO` (32 in EC). libNETEngine.so has no code: it is the crt files plus
  the NEEDED list.
- Objects: each engine library has four (.comment): its engine plus three helper units that
  are byte-identical in EC and CE. So `headword.o`, `decode.o` and `huffman.o` are compiled
  once and linked into both libraries.
- Shared helpers (`nethelp.h`): the same names and groups are exported by libDictEngine
  (built `-O2` there), which can compile these files or copy them:
  - headword.c: Set/GetSortHeadWordOption, PreprocHeadword, WordCmp, StrCmpIgnoreCase,
    FuzzySearchInit/Final, FuzzyMatch, StartsWith, EndsWith.
  - decode.c: ResetDecodeContext, ReadVar, ReadVarEX, ReencodeChn, ReadFlaggedINT, ReadINT,
    ReadStr, ReadFlagAndINT, ReverseBytes, ReadInt24LE, LoadHfmCodeTable, SeedAndRead,
    unzip_byte/string/bits/mixedstring.
  - huffman.c: PutCode, SortHuffmantable, Decode.
  - `struct FuzzySearchContext` (277 bytes, packed) has the libDictEngine layout.
  - Of all these, the engines themselves call only StrCmpIgnoreCase (both) and
    unzip_mixedstring (CE). prodic imports only the ECNET_/CENET_ API.

### EC and CE differences (the engine objects; everything else is shared)

| | EC (`netec.c`) | CE (`netce.c`) |
|---|---|---|
| file | `"DIC" ff fc`, type 0x60, `"v1.00"`, 32-bit count at 0xc; five 24-bit table offsets at 0x10 (0xffffff: absent); a 32-bit offset per entry from 0x20 | 64 bytes starting `"dict"`; at 0x40 type 8, 28 unused bytes, 24-bit count, three {24-bit offset, 16-bit length} tables, 20 skipped bytes, seven 24-bit and ten 32-bit values (offsets from 0x40; the first of each locates the 24-bit entry-offset table and the entry base) |
| entry | prefix-code bit stream decoded by `decode_dic` (code records `{length, code, symbol}` per table): the headword up to 0x0d with table 1, the text up to 0x00 with table 4 (table 3 between `^` marks), bytes from 0x80 up as pairs mapped by table 5 | 16-bit length + bit stream: headword up to a tab, then text up to a newline, each by `unzip_mixedstring` with two canonical tables (byte 2 switches; each call starts in table 1) |
| `ptDict` | 0x3d bytes | 0x89 bytes |
| GetEntryByIndex | returns a byte | returns an int (`netengine.h` declares int, right for both) |
| GetHeadwordByIndex | -1 on failure; `size` ignored; a NULL buffer is written to (SIGSEGV) | 0 on failure; clears `size` bytes first; drops a leading `+`/`*`; NULL returns 0 |
| WipeScript | no-op (vendor bug: compares the 0xa2 byte itself with `"rst"`) | cuts at 0xa2 followed by r/s/t |
| searching | SearchHeadword calls **CENET_**WipeScript, imported from libNETEngine_CE (prodic loads CE first) | its own |
| exports | also decode_dic, EnsureDictInited | EnsureDictInited is static |

### Vendor bugs kept (commented in the source)

DictInit clears `ptDict` first, so the "already open" results 1 and 3 never happen and a
second call leaks the open dictionary. GetEntryIndexByHeadword has no return statement (the
caller gets whatever SearchHeadword left in v0, which is in practice its result).
GetWordlistByIndex compares the byte size with a record count. EC sizes its pair table as
`first - off_quote`. EC's decode_dic stores `*text = 0` twice. FuzzySearchInit allocates the
pattern (`2 * strlen`) without room for the terminator. A word of only `*`s (`"*"` becomes
`".*"`) or the empty word (`malloc(0)`) fills it exactly, and pcre_compile reads heap bytes
past it. The result varies between runs, for the vendor library too: in the VM, `"*"`
compiled in one vendor run and failed ("missing )") in another. Under qemu-user it failed
with "nothing to repeat". CE's unzip_* do not bound the bit stream: an entry whose stream
lacks its terminator reads past the malloc'd entry buffer (seen with a faulty test file:
the text then depends on the heap). EC's decode_dic reads at most 4096 bytes of an entry,
and nothing bounds the headword or text it writes.

### Source shapes (gcc 4.1 -O0)

- Scalars get stack slots in reverse declaration order over the whole function (inner
  blocks lowest), then addressed variables and arrays in declaration order. Compiler
  temporaries go above them.
- Comparison operand order, statement versus declaration initialisers, and
  `if (p) x; else return -1;` (else block placed after the join) all show in the code.
- Argument types change evaluation order: a `char *` buffer is loaded late,
  `unsigned char *`/`void *`/struct pointers early.
- Static tables are brace lists: gcc folds strlen of a string-initialised const array, the
  vendor calls strlen at run time. Brace-initialised 2-byte local arrays become `C.N`
  statics emitted before the deferred string constants.
- CE's header fields at fixed offsets need a packed one-member struct type (`CEValue`);
  plain `uint32_t` arrays compile to computed addresses.

### Residuals

- unzip_mixedstring (shared, so both engines): one instruction, `bne v0,v1` in the vendor and
  `bne v1,v0` in ours (the operands of an equality test, same result). About 120 spellings and
  type combinations tried.
- ReadFlagAndINT's `lb`/`lbu` residual is solved (2026-12-22): `cur` is a plain char and the AND
  is `cur & (char)pow(...)`.
- libNETEngine.so: every vendor section is byte-identical. Only the address field of the
  empty non-allocated `.mdebug.abi32` header differs (0x15f, vendor 0x15b). It equals the
  size of `.debug_line`, which holds build directory paths, so it depends on where the crt
  files and objects were built.
- EC and CE: every allocated section except .text is byte-identical. .text differs in one byte
  (that `bne`).
- Checked against libDictEngine too (2026-12-22): it exports the same helpers built `-O2`, which
  shows types that `-O0` hides. Five corrections came from it, none of which changes the `-O0`
  code: ReadVar's n and EndsWith's two lengths are unsigned, ReadINT compares `(int)i - (int)r`,
  unzip_byte adds 4 to a `void *`, PreprocHeadword's code_value is a brace list and two of its
  range tests are parenthesised. At `-O2` 28 of the 29 helpers are then identical to
  libDictEngine's (compiled alone); PreprocHeadword still differs (30 fdiff lines since
  headword.c includes locale.h and pthread.h, 310 before; see libDictEngine).
- Sweep of 2026-12-22 with fdiff.sh comparing branch lines: EC 42/43, CE 45/46. The harness
  below ran before the five corrections; it was not rerun, because .text changed only in the
  ReadFlagAndINT byte, which now equals the vendor's.

### Behaviour harness (2026-12-22)

`ht` links both engines and calls the API with the vendor or our libraries first on
`LD_LIBRARY_PATH`. It covers:
- open errors: NULL, a missing file, the other engine's file, NTechCE.bin (type 0x36);
- every headword (size 0xff, and 6 for a sample), with indexes past the end;
- every entry, with indexes past the end;
- exact and nearest searches of every headword, plus mutations (suffix, prefix,
  upper case, last byte decremented) and edge strings;
- 1500 word-list argument combinations;
- WipeScript on both engines;
- StrCmpIgnoreCase, WordCmp, StartsWith and EndsWith on adjacent headwords;
- PreprocHeadword under ten sort options;
- 17 fuzzy patterns matched against every headword;
- NULL buffers, called in forked children.

Data:
- EC: the one sample in the rootfs, `专业词典/计算机.dic` (10953 entries).
- CE: no type-8 file exists anywhere in the rootfs (all `/mnt/Data/*.bin` "dict" files
  have other types). Two synthetic files were written by a generator with real canonical
  tables, GBK and ASCII headwords, `+`/`*` prefixes, 0xa2 script marks, duplicates,
  headwords over 0xff and texts over 0x800 (1505 and 1504 entries). They are scratch data,
  not in the repo.

The fuzzy words that hit the unterminated-pattern bug (`"*"`, `"**"`, `""`) run in forked
children with only the exit status compared, because their results vary between runs.

Results:
- qemu-user: vendor and ours give byte-identical output (EC 115617 lines, CE 32496 and
  31033). Every valid CE entry decodes exactly to the generated text (checked against the
  generator); the 10 oversized ones return 0 with the vendor's "leon" message. Both
  libraries crash the same way on EC GetHeadwordByIndex with a NULL buffer.
- VM (vendor rootfs, fresh overlay; `/proc/<pid>/maps` confirmed which copy was loaded):
  two passes, vendor and ours identical in both (same md5 per case). The CE outputs are
  byte-identical to the qemu-user ones. EC differs from qemu-user in one line: the status of
  the NULL-buffer crash carries the core-dump bit in the VM.

## libDictEngine

`noah-libs/libDictEngine/` (one source per vendor object, `engine.h`, `functions.txt`, Makefile):
the dictionary engines, C, 270 KB of code. Status 2026-12-23: all 534 functions written, 480
identical (strict fdiff, static functions included); `make check` identical (NEEDED, SONAME,
RPATH, exports, imports); .text is 0x40 bytes short, .rodata and .data have the vendor's size. Behaviour identical to the vendor's under qemu-user for every unit
except dictmmap (no caller, all four functions identical), and in a short run on the VM under
the vendor's apps (both below).

- `make` builds the library, `make sweep [U=unit]` compares every function by address range
  (functions.txt has the vendor's addresses), `make fd F=name` shows one diff.
- The apps' headers in the same directory (dictengine.h, the `*engine.h` files) are C++ and
  declare the callers' side. The engines do not include them.
- headword.c, decode.c and huffman.c are compiled from `../libNETEngine` (the same sources, `-O0`
  there and `-O2` here).

### Units (the vendor's link order)

| unit | exports | what | harness data (qemu-user) | identical |
|---|---|---|---|---|
| bxck | Bxck_ | inflected forms to base words, Morphology.bin | real | 5/6 |
| ee | EE_, XX* | 英英, EngEng.bin | real | 18/20 |
| abbrev | ABBREV_, Abb* | 缩略语, breviary.bin | real | 18/20 |
| fjxx | FJXX_ | GradeLearn.bin (used by znbdc) | real | 11/13 |
| grade | GRADE_ | 分级词典, FenJDict.bin | real | 8/10 |
| gc | GC* | 古汉语, GuChnDic.bin | real | 11/12 |
| history | HR* | 回顾: the words looked up last, HistoryRecord.bin | files it writes | 6/7 |
| nt | NT*, NTCE* | 新科技, NTechCE.bin | real | 18/19 |
| nkb | Nkb_ | 新课标, NewKeBiao.bin | real | 21/22 |
| chs | CHS* | unknown dictionary of 30448 entries, no caller | **synthetic only** | 8/8 |
| wordbook | WB* | 生词库, WordBook.bin | files it writes | 13/20 |
| znbdc | ZNBDC_, WM*, user*, ... | 智能背单词 | real, and files it writes | 19/23 |
| lmce | Lmce_ | 汉英大辞典, hydcd.bin | real | 21/23 |
| meta | Meta_ | one interface to the others (lsjl, newword, searchall) | real; three synthetic files | 9/10 |
| mul | Mul_ | 多国语, `*.lan` | real 汉日.lan, synthetic for the other languages | 15/21 |
| nec, necadd | NEC_, NEC_*_Add | 新英汉, NewNec.bin + NecSpd.bin; NecBu.bin | real | 31/33, 7/8 |
| idiom | Idiom* | 成语, idiom.bin | real | 13/15 |
| headword, decode, huffman | | helpers | real (libNETEngine's harness) | 10/11, 16/16, 4/4 |
| std | STD_ | 常备词典, FenLDict.bin | real | 10/10 |
| usr | Usr_ | 自建词典 | files it writes | 12/13 |
| xh | XH_, CY_, ZD_ | 现代汉语, NewXHSJ.bin | real | 48/51 |
| ct | CT_ | 插图词典, pictures for longman.bin | **synthetic only** | 12/13 |
| nmd | NMD_ | 动漫词典 | **synthetic only** | 17/18 |
| srch | SRCH_ | search for dictionary files | files it writes | 18/18 |
| clsfy | Clsfy* | 分类百科, FenLDict.bin | real | 7/8 |
| lmec | Lmec_ | 朗文双解, longman.bin | **synthetic**; longmandd.bin (same format) real | 16/17 |
| tj | TJ_ | 图解词典, 图解词典.tjd | real | 9/10 |
| ox | OX* | 牛津, oxford.ox | real (a user file, not in the firmware) | 10/13 |
| cb | CB*, CBCE* | 诺亚词霸, its two files | real | 9/12 |
| lmdd | Lmdd* | 朗文当代, longmandd.bin | real | 26/26 |
| dictmmap | _DictMMap* | mapped files, no caller | not run | 4/4 |

The formats are described at the top of each source. For the units marked synthetic the format is
known from the code only: the files were generated from what the vendor's functions read, so a
misreading that both libraries share would not show.

### Layout and build

- Flags: `-O2 -fPIC`, C front end. dictmmap.o alone needs `-fno-unit-at-a-time`: its order cannot
  come from unit-at-a-time (the same object in libTTS was built that way too).
- Order: .text is 0x40 bytes shorter than the vendor's (6 of the residuals are 8 to 28 bytes shorter,
  4 are 4 to 8 longer), so .rodata starts 0x40 lower; its size and .data's and .bss's address and size are the
  vendor's. .data is byte-identical; .rodata differs in 2212 bytes: jump tables (they hold code
  addresses) and the order of some strings. 61 of the 534 functions are at the vendor's address.
- Function order inside an object: gcc emits functions roughly from the last to the first of the
  source, callees before callers, so the vendor's sources started with the init and final
  functions. 25 of the 34 objects have the vendor's order. lmdd has one pair the wrong way round.
  For xh an order was found but not used, because XHGetIndexFromAddr would no longer be identical.
  For ee abbrev nt mul usr nmd srch none was found: where one of our functions holds an inlined
  helper that is called more than once, gcc emits it late, so the vendor probably had the code
  written out there.
- The order matters for data: `char a[0x480] = ""` and `char b[0x80] = ""` share one constant in
  .rodata, which gets the size of the first one compiled (std.c: 1152 bytes or 128).
- `_PACKED` (64 bytes, exported, not used) is xh.c's file header: `struct XHHeader { ... } _PACKED;`
  without the macro declares a variable. Symbol number and address equal the vendor's only with it
  in xh.c.
- meta.c declares `void WipeScript();` without its parameter: with a prototype gcc gives
  Meta_SearchWord another frame (119 lines become 300).
- **The number of declarations before a function can decide its registers.** gcc 4.1 keeps a
  function's variables in a hash table by declaration number (measured: the code repeats with a
  period of 509 added declarations), and the order of that table decides which variable gets a
  register. At -O0 nothing of this shows. PreprocHeadword's 310 diff lines were 30 with 371 (or
  371 + 509 n) more declarations in front of it. 33 of 10903 tried sets of C library headers give that
  number; headword.c has the smallest of them (locale.h and pthread.h added), the vendor's own list is
  not known. libNETEngine's three libraries do not change. All units were tried with 0 to 508 added
  declarations: no other gets more identical functions (Lmce_GetEntryByIndex and LmceSearch match
  with different numbers, EE_GetIndexByHeadword gets closer but not identical).
- An enum type for a loop variable keeps gcc 4.1 from strength-reducing it (Meta_SearchWord).

### Vendor bugs kept

Each has a `Vendor quirk` comment at the place. By effect:

Wrong results in normal use:
- FJXX_GetHeadwordByIndex copies the word from a pointer it has just freed and cleared: it crashes
  for every entry that is found, and with it FJXX's searches and word lists. znbdc, the only user of
  FJXX_*, does not call them.
- Meta_* opens the grades' FenJDict.bin with the engine of longman.bin, so grades work only if the
  application has opened them itself. Meta_DictFinal leaves idiom.bin and breviary.bin open.
  Meta_GetDictTitle's titles do not follow the dictionary numbers.
- GRADE_GetWordlistByIndex returns the entries index, +1, +3, +6, +10 and so on (the running number
  is added twice), and never the last one of a grade.
- The previous and next functions of the Chinese dictionary: XH_GetPreLemmaByIndex reads the record
  at position 0, CY_GetPreLemmaByIndex returns the next entry, and the lists of
  ZD_/CY_GetPreNFrmIndex have the headwords before index with the numbers after it.
- Usr_AddWord finds a stored word with capitals only if it is the first of the file, so such a word
  can be added twice. Usr_GetDataPreByIndex stores wrong numbers.
- SRCH: SrchCreateFile (the first record of a new list) always crashes; SRCH_TrimFilePath writes the
  number to the wrong place and changes nothing; SRCH_DeleteFilePathFromIniFile deletes the file, but
  updates the list only if that was its one record.
- Mul_StartsWith does not compare the characters: any word at least as long as the prefix matches.
- NEC_GetDuplicatedEntryCount depends on what is on the stack.
- OXGetAttrDataByAddr puts its size together without parentheses (`a + b << 8 + c << 16 ...`), reads
  nothing and so never gives an attribute. CBInit loses its copy of the path, so a dictionary is
  never opened again by itself.
- HR*: only 199 of the 200 history slots are used.
- The binary searches of grade and lmec return place 0 without looking at it if the words down to
  place 1 are equal. STD_GetEntryIndexByHeadword returns any one of equal words.

Memory and files:
- Opening again after closing: GRADE_DictFinal keeps the pointers to its freed tables; the next init
  uses them and the next final frees them twice. Nkb_DictInit forgets an open dictionary.
- NkbSearch without entries (also: no dictionary open) never ends.
- Lengths read as signed bytes (gc nt chs idiom lmdd): a record whose length has a low byte of 0x80
  or more is taken 256 bytes too short.
- Texts that are not limited or not terminated: lmec, necadd, mul, cb, lmdd, the *ConvertString
  functions, the fuzzy searches of nt and ox (the headword without its NUL).
- Meta_GetEntryByIndex passes uncleared memory to Lmec_GetEntryByIndex, which or-s offsets into it.
- XH_EngineInit without memory for its last block frees everything and then uses it.
  CT's search reads in front of its blocks for a word before the first one.
- Files left open or memory not freed on failures: nec, nkb, lmce, fjxx, std, cb, ee, abbrev, ox.
- znbdc: a grade above 31 overwrites any part of the memory file. SRCH_EngineInit and
  Usr_EngineInit pass their path to a shell as it is.
- 32-bit fields read through unaligned pointers (tj, ct): works by the MIPS kernel's emulation only.
- dictmmap: a failed mmap (-1) is not noticed; the unmapping uses the wrong length.

### Residuals (strict fdiff lines)

54 functions differ, 35 of them by 10 lines or less (operand order, one register, one delay slot).
The largest: HRAddAWord 186, WBCreateNewGroup 175, WBRenameAGroup 138, Meta_SearchWord 133 (block
order, and one call the vendor has twice), WBDeleteAGroup 118, Usr_AddWord 114. (Counted with the
addresses resolved, as in the libdictDataParser audit; the numbers in the sources are of this kind.)
TrimWordHead (2 with fdiff.sh only) differs in the address of its jump table, because .rodata starts
lower. The functions with a residual have a comment that says what it is.

2026-12-23, found by a search over equivalent forms and by reading: AbbFuzzyMatch 111 to 2,
XXFuzzyMatch 66 to 4, OXDecodeText 226 to 4 (its registers followed from where the variables are
declared), NEC_GetEntryByIndex_Add 72 to 0, userRemoveAllReview 0, AbbPreprocHeadword's two
tables are statics of the function (an address the old sweep did not compare), WBAddWordToGroup 46 to 30. WBCreateNewGroup's lines went up (89
to 175) because the vendor adds up wordsPos and has a helper for the free slot: 21 lines differ
without the names of registers, 39 before. The harness runs on the new build are identical (below).

How they were checked (with the 57 of 2026-12-22), besides the harness below:
- 40 by an equivalence checker: it executes the vendor's function and ours together, symbolically,
  on all paths, and compares every condition, call, argument, store and return value.
  (Test of the checker: of 300 planted errors it reported 290; the other 10 change nothing.)
- 17 by reading both disassemblies, every block paired and every differing line explained:
  OXDecodeText, OXLoadNodes, Meta_SearchWord, WBDeleteAGroup, WBCreateNewGroup, WBReadGroupList,
  Usr_AddWord, AbbFuzzyMatch, XXFuzzyMatch, PreprocHeadword, NMDDecodeEntry, WMResetConfig,
  ZNBDC_DictInit, NEC_GetHeadwordByIndex_Add, Lmce_ConvertString, GRADE_DictInit, Mul_WordCmp.
  Four of them were read in an earlier form and changed a little since: OXDecodeText (only the order of
  the declarations; not read again in full), ZNBDC_DictInit, NEC_GetHeadwordByIndex_Add and
  Lmce_ConvertString (the 2 to 4 lines left were read again). Usr_AddWord has one array a byte
  shorter, as in the vendor's.
- No difference in behaviour was found. Two are equal only because of the values that occur:
  GRADE_DictInit tests its flag with > 0 (it is 0 or 1), and ZnbdcConfigInit (inlined in
  ZNBDC_DictInit) cuts the number of teams to 16 bits (the vendor does not; it is the number of
  words / 20) and does not cut the grade (the vendor does; it is 1 to 31).

### Source shapes that gave matches

All found by trying forms against the strict diff; the vendor's text is not known, only that these
forms give its code.
- The `*_FuzzySearchIndex` functions: the fetch is the loop condition,
  `while (memset(..), Get(..) == ok) { ... if (back == 0) i++; else i--; } return -1;`.
- The binary searches end with `if (nearest != 1) mid = -1; else if (...) mid++; return mid;`.
- Order and number of the local declarations decide registers and the operand order of commutative
  instructions; so does a dead `= 0`.
- Helpers such as ReadLong have the inner loop written out, with the byte declared first.
- Two equal calls at the ends of two branches stay separate if one branch returns itself
  (SRCH_TrimFilePath).
- Variables declared at their first use, not at the top: one array or pointer declared later moves
  most registers of the function (OXDecodeText, NEC_GetEntryByIndex_Add).
- The dictionaries' decoders test `if (c != '\t') { store } else { next field }`.

### Behaviour harness (qemu-user, 2026-12-22)

One test program per unit calls every export of the vendor's library and of ours with the same
arguments and compares the output (results, whole output buffers over a fill pattern, files
written): whole dictionaries or samples of them, searches with every kind of mutated word, fuzzy
patterns in both directions, indexes out of range, damaged and cut files, malloc failing at each
call. All 30 are identical on the final build (2026-12-23, 480 identical functions), between 700 and 353,000 lines each. meta runs on
our own engines there, znbdc on our grade. Crashes are the same in both and run in forked children.

### VM (2026-12-22, vendor rootfs, vendor apps)

A short run with the vendor's library and with ours, the same clicks. Done with the build that had 442
identical functions; the one with 477 was run on 2026-12-23 under our searchall only (notes 36: no
difference in behaviour found). With the 442 one:
newecdic, newtech, lmdd_dict, searchall and modernchi (one lookup each; the first three with 回顾).
With the build before its last function reordering: newword (view and delete a word; create, rename
and delete a group; WordBook.bin identical) and lsjl. Settled screens are the same but for the text
cursor. The others were caught while a window was painting or loading; in one of our four searchall
runs a click came while the list was still loading and opened another row, with the right entry.

Not reached on the VM: the vocabulary trainer (znbdc; it needs content that is not on the device),
usr (userdict), srch, ct, chs, nmd, tj, ox and longman.bin.

## libdictDataParser

`noah-libs/libdictDataParser/`: ParserBase and one .h/.cpp pair per parser class (chsparser,
ntparser, gcparser, longmanentryparser, mullangparser, necentryparser, nkbparser, changbeiparser,
engengparser, abbrevparser, xhsyparser, ntceparser, dmparser, idiomparser, gradeparser, oxparser,
lmceparser, lmddentryparser), parsefactory.{h,cpp}, phonetictable.h (an initializer macro), the
apps' headers dictdataparser.h, lmddparser.h, xhparser.h and idmparser.h, Makefile (no moc: no
QObject).
Status: complete with residuals.
- 208/210 exported functions are identical (strict sweep, 2026-12-23). `make check` is identical
  (NEEDED, SONAME, RPATH, exports, imports).
- Every section has the vendor's size; .data, .data.rel.ro, .rel.dyn, .hash and .eh_frame are
  byte-identical. .rodata differs in 183 bytes (string order).
- Code the sweep does not see (no exported symbol): the static initializers of the picture tables
  (compared by address range; every table slot gets the vendor's string) and GCParser's static
  MarkPrivateChars (identical).
- Function order: the vendor's, except in ParserBase (18 of 23 in order), Longman (16/18), EngEng
  (7/8), Grade (8/9), Lmce (12/15) and Lmdd (18/22). In ParserBase and Longman the definitions are
  where all functions come out identical: gcc's output for one function depends on the ones before
  it, so rerun the full sweep after moving or changing anything.
- VM (2026-12-22): the harness dptest calls ParseFactory::Produce for ids 0..47 and, on every
  parser (plus AbbrevParser, MulLangParser for each language letter, and a plain ParserBase),
  Parse with eight m_parts values on three synthetic entries full of the marks, every virtual,
  CharToImageSrc for four font sizes, every class-specific member and the static helpers. Each
  test runs in a forked child, so a crash is printed and the next test runs. Vendor, ours and the
  vendor again give identical output (4026 lines, the same md5, 35 identical CRASH lines: 16 are
  Parse(0) on parsers without a null test, 19 are GCParser tests on the synthetic entries).
  The harness found a bug of ours, now fixed: ParseMulSpecial's table range test was signed
  (the vendor's is unsigned, `sltiu`); the fix also brought its fdiff from 100 to 84 lines.
  It also showed a vendor read past an unterminated buffer in GCParser::DispHeadwordParse
  (documented below; the harness now terminates that input).
- Real data (2026-12-23, qemu-user): every entry of the 20 dictionary files or lists found in the
  firmware's data (1,049,664 entries) through its parser, vendor and ours: identical, no crash in
  Parse. Covered: Lmdd, Lmce, NEC (and its supplement), Grade (its first list), GC, the six CHANGBEI
  lists, NT, NTCE, IDIOM, Abbrev, EngEng, XHSY (both dictionaries), Nkb. For part of the entries
  also Parse with six other m_parts values and the class-specific members on the entry's text (106
  of these member calls crash, the same ones in both libraries: text the member never gets). A
  library with two planted errors is reported as different. No real data is there for Longman,
  Oxford, CHS, DM and MulLang: those rest on identical code and dptest. dptest was run again:
  the same output from both, 35 identical CRASH lines.
  The records come from our libDictEngine built for the host, as qemu-user does not fix up the
  engine's unaligned loads (the device's kernel does).

- Build: -O2 -fPIC -fno-exceptions -fno-rtti, as the other dictionary libraries; no SONAME,
  the vendor's RPATH. Objects in the vendor's address order: parserbase, parsefactory, then the
  parsers. libDictEngine is not in NEEDED although NTCEParser calls NTCEGetAttrIndex and
  NTGetWordByIndex (the apps that use NTCEParser load libDictEngine).
- The library ships no header. The classes' own headers are private; the apps keep
  dictdataparser.h (ParserBase, LmceParser, NECEntryParser, GCParser, ParseFactory with the
  apps' declarations), lmddparser.h (lmdd_dict), xhparser.h (modernchi) and idmparser.h
  (idiomdic). The reconstruction changed none of their declarations. Two differences from the apps' view, noted in parserbase.h:
  m_parts is a `long` in the library (an `int` gives different code), and the Mark* functions
  return QString (MarkPhonetic a QString &), not void.
- ParserBase (16 bytes: vtable, the picture directory, the font size, m_parts): Parse renders the
  parts selected by m_parts as rich text; the static helpers turn the dictionaries' escapes into
  text: `\b<GBK char>\b` private characters (a 1175-entry table to U+F24E..), pinyin letters and
  phonetic symbols as ASCII between marks (GBK tables, cached as Unicode on first use), HTML
  special characters. ParseInlinePhonetic replaces the marks by U+0888 (or brackets); the
  parsers remove U+0888 later.
- ParseFactory::Produce(id): a new parser with the pictures in `$QPEDIR/pics/np1000/dict/`, 0 for
  ids without one: 0 CHS(12), 1 Lmdd(16), 2/5/43/44 Longman(16), 3 NEC(16), 4 Nkb(16), 6/38
  EngEng(16), 7/9 XHSY(16), 8 IDIOM(16), 10 GC(16), 11 Lmce(12), 12..18 CHANGBEI(12, after
  storing the id in g_wCBDict), 20 Grade(16), 39 NT(12), 40 NTCE(12), 42 DM(16), 45 OX(12)
  (font sizes in brackets). AbbrevParser and MulLangParser are not produced (no app constructs
  them either).
- The parser classes, each with its entry layout in its header: CHSParser (简明汉英), NTParser
  and NTCEParser (新科技), GCParser (古汉语), Longman (朗文 dictionaries), MulLangParser (多国语,
  per-language escapes, GBK with embedded UTF-16), NECEntryParser (新英汉), NkbParser,
  CHANGBEIParser (常备, layout by g_wCBDict), EngEngParser, AbbrevParser, XHSYParser (现代汉语),
  DMParser (卡通), IDIOMParser (成语), GradeParser (分级), OXParser (Oxford), LmceParser (cedict),
  LmddEntryParser (朗文当代).
- Static data: the picture-name arrays are file-static `QString[3]` arrays per object (12, 16,
  24 pixels; the bss addresses match the vendor's: IDIOM 0x725b0, XHSY 0x725a0, Longman four at
  0x72570.., Lmce two at 0x725c0, Lmdd two at 0x725e0). The phonetic symbol table exists three
  times in the vendor's .data (ParserBase's, and two in LmddEntryParser, for ParsePhoneticInHead
  and ParsePhonetic, each with its own cache in .bss): phonetictable.h is an initializer macro
  so each copy is the vendor's. The phonetic tables are not const (the vendor has them in .data).
- Vendor quirks (kept, each commented in the source): CHANGBEIParser converts the headword from
  GBK twice (latin1 in between); Lmdd ParsePhoneticInHead stores only empty conversions in its
  cache, so each symbol is converted again (same text); DMParser drops the result of a
  replace(); GCParser calls strlen
  before the null test, rewrites the entry in place, and DispHeadwordParse copies 51 bytes into
  an unterminated buffer (the private-character pass then reads the stack); IDIOM and XHSY never
  use the third (24-pixel) picture; LmceParser::ParseCompound always drops the first character;
  LmddEntryParser::ParseDefinition passes the GBK text through QString(const char *) and latin1(),
  ParseExplainForPinyin removes "<\font>" (a form feed: meant "</font>") and returns GBK bytes as
  Latin-1 characters; Longman/Lmdd ParsePOS mark bold runs and then drop the marks; MulLangParser
  drops replace() results, removes the U+0008 marks before parsing, and decodes a special word
  inside a GBK run as UTF-16; ParserBase repeats the previous character for a private character
  with no table entry; ParseFactory has no case for MulLangParser (DICT_MULTINATIONAL) or
  AbbrevParser.
- Source shapes the code needs (each found by compiling variants against the strict fdiff):
  - m_parts tests through `ParserBase::HasPart(long part) const`, declared in the class and
    defined inline after it as `(m_parts & part) == part`: gives the vendor's unfolded
    `andi; li 1; beq` and its block layout (a plain `&` folds to bnez; a switch on `m_parts & 1`
    gave the compare but not the layout). This also makes OXParser::Parse identical (the
    oxforddict app's own OXParser, notes 30, has the same residual).
  - `long m_parts`: with `int`, gcc's type-based alias analysis moves the load across the
    QString reference-count store.
  - Loop index types per function: `int i` (and `int start = -1`) in the MarkBold/MarkItalic
    loops of EngEng, Abbrev, Grade, MulLang, Longman, Lmdd, GradeParser::doHeadwordReplace and
    the Longman/Lmdd ParsePOS and MarkPhonetic; `uint` in CHANGBEI MarkBold and ParserBase.
  - Entry structs (EngEngEntry, AbbrevEntry, GradeEntry) fix the strlen operand order.
  - Distinct stack slots for two colour buffers come from different element types (char /
    unsigned char); one buffer when the vendor reuses one (OX, Lmce).
  - A named `QString s` per block where the vendor shares the stack slot (OXParser::Parse,
    LmceParser::Parse's headword block).
  - DMParser: `QString t(x); x = t.stripWhiteSpace();` with t alive to the end of the block.
  - LmddEntryParser::ParsePhonetic is static (the string comes in a1), FilterExplain is not.
  - LmddEntryParser::MarkImages builds the GBK pattern in a named QString before the replace.
  - Mark loops: `r.at(i) == '\x04'` (QChar against char), not `== QChar(0x0004)`: this gives the
    vendor's block placement of the second QCharRef store in all Mark*/ParsePOS functions.
  - `static const QString` picture tables (the initializers' code, and CharToImageSrc).
  - Longman CharToImageSrc compares two of its four characters by `cell()` and `row()`.
  - ParseFactory::Produce: two equal cases for XHSY and for Longman, not shared labels; then the
    blocks are in source order. g_wCBDict is defined in parsefactory.cpp (.bss order).
  - Longman/Lmdd ChangeLing: the mark is a QChar, `if (!in)` first.
  - Longman ParseAttribute: `open = !open` before the test, `src.at(i++)`, and the declaration order.
  - Lmdd ParseOtherDefinition: an if / else if with equal bodies, not `||`.
  - MulLangParser: the entry's words through a packed struct (the vendor reads them unaligned; plain
    int loads were a real difference); ParseMulSpecial's table is `char [128][2][3]`, its loop
    unsigned; reversed comparisons (`uniMark == ...`) in ParseGBKEmbededUnicode.
- Residuals (strict fdiff lines; semantics the same):
  - AbbrevParser::MarkBold 2: `start = -1` is loaded one instruction later. Definition orders,
    declaration orders and includes tried.
  - XHSYParser::delRepeatedRowFlag 8: the vendor increments i and then takes the character's
    offset, ours takes the offset of i + 1.

## libStudyEngine

`noah-libs/libStudyEngine/`: one .h/.cpp pair per vendor object (studywordlist, studydisplay,
studydisplayexam, studyanswerresult, studydisplaytext, mybutton, studybutton, mynmqtextview,
mycaptureword), studylistbox.h, studydata.h (the shared globals and the CB* records),
studyengine.h (the apps' header), functions.txt (all 281 functions: address, size, object), Makefile
(moc on the 8 headers with Q_OBJECT). The windows of the 诺亚词霸 dictionary, opened by the 学习
button of the dictionary apps. Status: complete with residuals.
- 252/254 exported functions are identical (strict sweep, 2026-12-22). The 27 local ones (the
  static initialiser and its two wrappers, and the moc cleanUp objects) match in size and in
  code with addresses masked. `make check` is identical (NEEDED, SONAME, RPATH, exports, imports).
- Every section has the vendor's size except .text, which is 0x20 short (the residuals); the
  sections after it sit 0x20 lower.
- Function order: 247 of 257 exported symbols (crt included) are in the vendor's order (longest
  common subsequence). The rest are mostly in studywordlist, studydisplay and studydisplayexam.

- The windows (sizes from the vendor's `operator new` calls; member and parameter names ours):

  | class | bytes | what |
  |---|---|---|
  | StudyWordList | 236 | the entry's attributes (a StudyListBox, 196 bytes) and the first text of the current one; opens the next two |
  | StudyDisplay | 0x510c | the texts of one attribute: previous/next, selection popup (capture word, translate, TTS) |
  | StudyDisplayExam | 0x5110 | the exam questions: four answer buttons, analysis, previous/next |
  | StudyAnswerResult | 240 | the right/wrong box, animated, closes itself |
  | StudyDisplayText | 220 | the analysis of a question |
  | StudyButton | 232 | the exam window's picture button |
  | MyCaptureWord | 248 | a changed copy of libCaptureWord's CaptureWord: no 成语 lookup, the two search buttons do nothing |
  | MyNMQTextView | 196 | a text view without selection by the pen |
  | MyButton | 184 | a picture button nothing uses |
- Data: libDictEngine's `CB*` functions. The caller opens the file (`CBInit`) and passes the
  entry's index. The records are packed: attribute name 34 bytes (16-bit kind: 0 text, 1 exam
  question), entry 0x83c8 bytes. 诺亚词霸（英） has 14608 entries, （汉） 22295; no text reaches
  the 0x5000-byte buffers (all texts of both files read).
- Marks in the texts (real data): 0x0d new line, 0x09 between question, answer and analysis, 0x06
  in questions (removed), 0x07 pinyin (Chinese file). The code also handles 0x03 (phonetics) and
  0x08 (removed), which neither file contains.
- Header: studyengine.h declares only StudyWordList's constructor. The full class there changed
  lmdd_dict (display.o) and newstandard (wordlist.o), so it is in the library-private
  studywordlist.h. The two cannot be included together.
- Vendor bugs and quirks (kept, commented in the source): the caption is `tr("entend study")`
  (the translation file has the same key, so it shows 扩展学习); the title goes through latin1(), so
  a Chinese headword is not shown; StudyWordList's tips for buttons 4 and 5 are swapped; only the
  first 16 of the 64 attributes are listed; the text buffers are cleared by 4 bytes only; the
  global record, the key events and MyCaptureWord's m_info are never freed; m_info is
  uninitialised when no entry is found; the pictures come from `/opt/QtPalmtop`, not qpeDir().
- Source shapes the code needs:
  - StudyWordList::procSelected must be defined after displayWordList. gcc's
    inlining follows the definition order: in osort's order it differed by 602 lines.
  - `#include <qlayout.h>` and `<qpushbutton.h>` in studywordlist.cpp.
  - g_CB_pttAttr points to a struct with the array of 64 names in it (`g_CB_pttAttr->attr[i]`), as
    CBEntry has its arrays. This made displayWordList identical and left 10 lines in
    displayWordContent: the operand order of five comparisons.
  - displayWordContent has an unused `rect()` statement for those five. It is a stand-in, commented
    as such; it changes only gcc's numbering.
  - Button and key handlers are switches; `char head[5] = { 0 }` with
    `int c = (unsigned char)head[0]` for the first character.
- Residuals (strict fdiff lines; with registers masked, only the instructions named differ):
  - parseString 99: the vendor has one more register move. Nothing in the library calls it.
    A `switch (pos)` gives the vendor's registers and leaves only the move (67 lines); not used,
    as nothing else supports it.
  - MyCaptureWord::showWordDetail 554: as libCaptureWord's, and the Chinese lookup stands at
    another place. With a `switch` on XH_EngineInit's result only 19 lines are left with registers
    masked (258 without), but libCaptureWord's copy gets worse with that form, so it is not used.
- VM (2026-12-22): the harness `sttest` opens every window over the real files, drives it with
  method calls, keys and clicks (every answer button, each popup entry, the modal windows) and prints
  members, texts, picture checksums and a checksum of the grabbed widget.
  - Vendor and ours give identical output: English 10 entries (2657 lines; a second vendor run is
    also equal) and entry 14251; Chinese 7 entries; 20 words for MyCaptureWord.
  - A mode that puts the marks 0x03, 0x04, 0x06, 0x07 and 0x08 before every text is identical too.
  - Four planted bugs are found, two of them only in that mode.
  - Repeated 2026-12-23 with the final source: entry 14251 with 20 word captures inside the windows,
    and 22 words through libCaptureWord: identical, except for uninitialised mp3 bytes that also
    differ between two vendor runs. The live newecdic was not compared: the guest hangs after the
    first tap, with the vendor's libraries too.
- 64-bit: record layouts checked by static assertions and `g++ -m64 -fsyntax-only` clean; not
  run.

## libTxtView

`noah-libs/libTxtView/` (txtview.h, txtviewfile.h, src/: one source per vendor object, Makefile
with check, sweep and sweep-local, pdrsweep.py). The vendor's text reader: TVViewWnd (a
full-screen NMQDialog that lays text out itself) and its dialogs, behind a C API. Users in the
firmware: HandBookcase (TV_OpenFileInSSL, TV_SetOption), ChineseSearch and WikipediaSearch
(TV_SetOption); no dlopen users. Status 2026-12-23: all functions written, two differ from the
vendor's code (below). make check (NEEDED, SONAME, RPATH, exports, imports) identical; 339/341
exported functions identical, unexported 36/43 by .pdr position.

- Layout (.comment: 24 objects, the vendor's link order): txtview (the C API and its globals),
  libTTS's dictmmap.c (identical to the vendor's copy, compiled from there), tvviewwnd,
  tvload, tvskinbutton, tvoptionwnd, tvfontsetwdt, tvframelabel, tvpalette (TVColorCell,
  TVPalette), tvoptionpreview, tvinputwnd, tvmsgwnd, tvconfig, tvbookmarkwnd (TVBookmarkWnd,
  TVBookMarkItem), then the ten moc objects in the same order. `__FILE__` is
  "src/tvviewwnd.cpp", so the sources live in src/ and are compiled by that path.
- Shared code: TVSkinButton is HandBookcase's NK2SkinButton and TVConfig its NK2Config, both
  copied and renamed (drawButton is changed from NK2SkinButton's: it scales the picture with
  QImage::smoothScale).
  tvLoadPixmap is hbLoadPixmap with another directory.
- Flags: -O2 -fPIC -fno-exceptions -fno-rtti, except txtview.o (the C API), built without
  -fPIC. Evidence: TV_OpenFileInSSL and NK2_TV_OpenLocalFile match only without it (gcc 4.1
  treats getParentWidget() as const only when it binds locally, which moves stores around the
  call), while tvconfig.o (407 and 609 lines off in reload/readGroupKeys) and tvviewwnd.o need
  it. Every other function is the same either way. First library with mixed per-object PIC.
- Header and the declaration-count effect: txtview.h declares only HandBookcase's two
  functions. Built from HandBookcase's tree (its compile command, our directory first on the
  include path), hbresult.o is identical with that header, and with any of the other three
  exports declared ~HBResult's inlined QValueList code changes (all 8 subsets tried). So the
  other three are in txtviewfile.h, which no app includes.
- Fixes worth knowing (each found by strict fdiff):
  - `close(fd)` inside a member function of a QWidget subclass resolves to QWidget::close;
    the vendor's openBookmark calls ::close.
  - QFontMetrics width loops: the vendor compares an `int` index against `uint length()`
    (truncateTextWidth); the caption loop reads `QChar c = t[i]` once per iteration.
  - `if/else-if` chains, not switch, in keyPressEvent (a switch became a jump table).
  - QRect(e->globalX(), e->globalY(), 0, 0) (inline ctor) where QRect(QPoint, QSize) calls out.
  - Several store-order and branch-order inversions (m_selStart before m_selEnd; the
    non-empty branch first in procBookmarkClicked; stopTTS branch first in procTTSClicked).
  - typeset has two copies of the word-overflow loop: the source has separate non-Latin-1,
    punctuation and word-character branches (stack slots of the QChar temporaries give the
    source order). It matches with the locals declared before the first push_back(0) and the
    line-full case as the else branch that ends in break.
  - startTTS: the line indices are `unsigned long`. The 6-argument constructors: a signed loop
    index, and the width declared before it.
  - drawScreen: nested ifs for the whole-word test and the selection branch first (903 -> 20
    lines).
  - indexBetween2Point: `QPoint a, b` and a `uint ret` returned at one exit. A `return -1` in the
    middle triggers gcc's negative-return branch prediction and moves the blocks.
  - Loops that measure text read the character once (`QChar c = m_text[i]`) and use c for the
    width test and the sum; `m_text[i]` at each use reads it again (typeset, indexBetween2Point,
    the caption loop).
  - The whole-word test in drawScreen is an inline function (tvIsWordChar), not a macro: a
    macro reads the character for each condition (1261 -> 903 lines).
  - drawButton: `int d = isDown() ? 2 : 0`, a QRect for drawText, and
    `pm->size() + QSize(2 * margin, 2 * margin)`; procCaptureWord returns early on an empty word.
- Fixed 2026-12-23, a real difference: procBookmarkClicked with more than 9 bookmarks removes the
  last key of the group (`keys.last()`), not the first. The old diff of 34 lines had it as one offset
  (node->prev, 4, for node->next, 0). The VM scenarios never had 10 bookmarks.
- m_curLine and m_lastLine are `unsigned long`: the vendor moves their stores past a load of an
  unsigned int, which gcc does only for another type. With that, `QString text` before `cur` and
  m_selEnd after m_selStart, iniMember and procBookmarkClicked are identical.
- Order-sensitive functions: iniMember, the three ~TVViewWnd variants and indexBetween2Point
  change with unrelated edits in tvviewwnd.cpp and with the order of its definitions, because gcc's
  choices depend on declaration numbers. <qcombobox.h> as the second include gives the numbers with
  which all but the last are identical. Re-check them after any edit in that file.
- Residuals (diff lines, 2 functions, both TVViewWnd): drawScreen 24 (two swapped stack slots and the
  order of zero stores) and indexBetween2Point 294 (register names and block placement; the same
  number of instructions since the row distance is tested before `found`).
- Equivalence of the large residuals, shown without the diff: a harness loads both libraries under
  qemu-mipsel, builds the same random TVViewWnd state for each (text in Latin-1 and Chinese,
  line table, keywords, Find text, selection, page) and compares the return value, the output
  arguments, the object, the line table and every QFontMetrics and QPainter call with its
  arguments. The calls are interposed, so character widths are synthetic. On the final build:
  indexBetween2Point 20000 cases, drawScreen 20000, typeset 20000 (typeset is also identical by
  fdiff, a control): 0 mismatches.
  - Coverage of the vendor's code: indexBetween2Point all but 8 of 498 instructions, drawScreen all
    but 111 of 1102, typeset all but 7 of 374. drawScreen's unreached code is the copy a shared
    m_keywords list makes on begin() (it can't be shared here), out-of-range paths of
    QString::at and vector::at, and exits for a shared-null string.
  - Sensitivity: one-instruction changes to the vendor's code (branch inverted, constant +-1,
    comparison operands swapped, signedness of a comparison, add turned into subtract) are
    detected in 184 of 210 cases for indexBetween2Point, 275 of 361 for drawScreen, 125 of 143
    for typeset. The survivors in drawScreen are unreached code (27), comparisons whose
    signedness matters only for values of 2^31 and more (23), and mostly allocation sizes,
    reference counts and bounds checks, which the harness doesn't observe. So signedness is not
    tested by it; in drawScreen the counts of signed and unsigned comparisons equal the
    vendor's, in indexBetween2Point ours had three more unsigned ones (21 against 18) on 2026-12-22.
  - Run again on the build of 2026-12-23: 14000 cases of each function, 0 mismatches.
  - Vendor behaviour kept: typeset never ends when the text width is less than one character.
- Definition order of tvviewwnd.cpp: not recovered. The longest common subsequence of our
  emitted order and the vendor's is 61 of 73 functions.
- Unexported functions: `make sweep-local` pairs the i-th .pdr entry of both libraries (the
  vendor is stripped). 430 entries on both sides. tvload's static initialiser comes before
  tvLoadIconSet in the vendor; no definition order (all 720) reproduces that, nor
  -fno-unit-at-a-time. Untested inference, not a finding: gcc 4.1 may create the static
  constructor and destructor functions last, which would leave no way to emit a normal function
  after them.
- 64-bit: host g++ -m64 -fsyntax-only clean (sources and moc output), no pointer/int casts or
  numeric offsets (qt_vendor_reserved by name).
- VM: a harness (tvtest) calls each C API function under the running qpe; seven scripted scenarios
  (paging, full screen, Find with typed text, the options dialog, adding bookmarks, the bookmark
  window: open at a bookmark, delete, clear all; text selection by dragging forward, backward, on
  one row, in Chinese, past the last line and on a later page; a tap, which selects nothing; the
  selection menu's "capture word" and "translate" entries, each with an English and a Chinese
  selection, opening the dictionary window and the translate program with the selected text),
  vendor/ours/vendor: all 76 screenshots per run identical but the desktop clock and the blinking
  text cursor of an input field (Find, translate); program output, option.conf and
  GeneralBookmark.conf identical. Vendor behaviours kept: Escape in full screen closes the reader;
  the trash icon clears all bookmarks.
