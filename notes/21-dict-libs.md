# 21 — the dictionary-family vendor libraries

The shared libraries the dictionary apps link (cedict, newecdic and about 20 more, plus
engspirit, ebook, AVTeach* and others): libSysThread, libspeakword, libDictQueryServer,
libDictQueryClient, libCaptureWord, libDictSetup, libreadafter, libNMCommonWidget,
libStudyEngine, libdictDataParser, libNMGui, libDictEngine, libTTS. Vendor files:
`mnt/ProgFS/QtPalmtop/lib/`. Sources: `opie-vendor/noah-libs/<libname>/` (`make`,
`make check`, `make sweep`, `make fd F=<sym>`).

## Survey (2026-12-21; ELF and disassembly)

Common to all 13: g++ 4.1.2, `-O2 -fPIC -fno-exceptions -fno-rtti` (no frame pointers except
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
