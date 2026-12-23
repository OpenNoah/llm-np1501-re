# 58 — neplayer (动画演示, the vendor's .nwf animation player): reconstruction

`bin/neplayer` plays `.nwf` movies: 动画演示 of HandBookcase, 学习指引 of VLE and VLO,
the help of engspirit. It needs nine libraries of the vendor's own:

| library | what it is | state |
|---|---|---|
| libOSAL | threads, semaphores, timers | done, 35/35 |
| libAbstractLayer | a Windows-like layer over Qt: DC, fonts, bitmaps, files, media | done, 182/182 |
| libGetRandomWordListEngine | word lists out of a dictionary | done, 5/5 |
| libNeplayerEngine | movies, messages, rich text | done, 131/132 |
| libnflash_nor_ctrl | the simple instructions: text, pictures, sound, areas, rich text | done, 262/263 |
| libnflash_ctrl | the controls: menus, text reader, video with subtitles, quizzes | done, 269/269 |
| libnepexam | exercises and scored tests | done, 274/274 |
| libNepStudyWords | word games, writing on the board | done, 252/252 |
| libNMqHWInput | handwriting: one class, `IMHWFrame`, and the association lookup | done, 66 of 74 as they lie, 70 of 74 without shifted addresses |

**The program itself is done:** 153 of 159 exported and 53 of 54 unexported functions identical, the
other seven accounted for below.

`NEClassical` and `NEStudy` are one binary and share about 55 KB of code with neplayer.

**Not touched:** `lib/libplayer.so`, the Flash player with the `swf_*` functions. It is a commercial product of
another company, **XIP Flash by Xiptech** (Xipos Technology Inc.): it holds the texts `XIPTECH Player` (its HTTP user agent) and
`www.xiptech.com`, and the company's site of 2009 (archive.org) offers it as its own Flash player in C for embedded devices. No open
release was found. Linked in: zlib 1.2.3, expat 2.0.0 and the IJG JPEG library, which are open source.
**Decision (user, 2026-12-23):** on the device it is linked as it is (the vendor's copy, never committed); a port may try an
open-source Flash player. Scan of the Flash movies that lie unprotected in the firmware's packages (23 different ones): 22 are
standard Flash 6 and one Flash 8, all `CWS`; the only `FSCommand` is `quit`, the only one libnflash_nor_ctrl handles. The protected
movies were not looked at. Xiptech's own format XWF is named on its site, but no such name is in the library.
**The company** (its site, archive.org copies of 2003 to 2012): 广州市百飞计算机科技有限公司 in Guangzhou, founded in 2003,
embedded software and OEM work: XIPOS, a CPU emulator, uClinux for MIPS, and "XIP Flash是我们公司开发的FlashPlayer" (SWF 3 to 6,
all in C, for ARM and MIPS). In 2003 it was called xflash and did Flash 4. Another MIPS device with it: the netbook
Skytone Alpha-400 (Ingenic Jz4730), whose software also has a Flash plugin named `libplayer.so`.
In our library: ActionScript's `$version` is `XIP 9,0,0,0`, the HTTP header `x-flash-version: 9,0,22,0`. The ASSERT texts hold
source paths below `np1000/np1000_SDK_1.2/player-final/player-new/trunk/` with `player/` and `oldswf/`: it was compiled for this
family of devices, by whom is not known. No copyright text of its own.
**Correction (2026-12-23):** an earlier version of this note said that only `bin/flash` and konqueror use it. That
was wrong. libnflash_nor_ctrl loads it with `dlopen` for media kind 4 of the instruction `012a`, and
**100 of the 159 shipped movies are that: a Flash file (`CWS`) wrapped in a movie.** They are all the movies in
`.ssl` and `.pst` packages, so 动画演示 of HandBookcase too. The 43 in `.syn` packages are videos (AVI, kind 0).
Without the library neplayer draws "Loading..." and ends such a movie at once. (Kinds: counted with the vendor's own
code under qemu-user; the data itself looked at in the 73 movies without protection that have media.) The interface is
in `libnflash_nor_ctrl/flash.h`.

Sources: `opie-vendor/noah-apps/neplayer/`, `opie-vendor/noah-libs/<library>/` (`make`, `make check`, `make sweep`, `make fd F=<sym>`).

## Checks (2026-12-23)

`make check` (NEEDED, SONAME, RPATH, exports, imports) is identical for all nine libraries and
the program, and `np1501/scripts/datacmp.py` finds no differing data object in any. Strict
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
- **libnflash_ctrl:** every function identical, every loaded section byte-identical.
- **libnflash_nor_ctrl: 262 of 263.** `NM_Track_DIB`: one static function stands at another place, so
  one address differs. A few functions are in another order.
- **neplayer:**
  - `Get3desKey`: `n = 3` and `i = 1` are set a few instructions later.
  - `setStrToStr_secend_decrypt`: `*pos` and its copy are in each other's register.
  - `fillBlank::setString`: two registers exchanged; `start` is set to 0 once instead of twice.
  - `atexit` is libc's own code, not ours. `NFlashPlay::customEvent` and `popKeyboard::paintEvent2`
    differ only in offsets into .bss: the whole image lies 0x20 lower, because the vendor's linker wrote
    one more program header (GNU_STACK). With resolved addresses both are identical.
  - Unexported: the second copy of the `wordTaxis` constructor has other registers.
  - All references to .data and .bss resolve to the same section offsets (174; five that seemed to
    differ go through another register). Two files have some functions in another order.
- **libnepexam, libNepStudyWords:** every function identical, every loaded section byte-identical.
- **libNMqHWInput:** no data object differs; the functions are in the vendor's order.
  - Constructor of `IMHWFrame` (two copies): 6 lines, the operands of one compare and the place of one store.
  - `LianXiangImeApp`: about 10 instructions, the last test of the search's state. Run under qemu-user against
    the vendor's with all 65,536 codes: same output, same crashes (257 codes, see the vendor's faults below).
  - The search for a pinyin syllable (unexported): about 15 instructions, the same test, and two blocks in another
    place; 16 bytes shorter. Run the same way with 531,758 key sequences (every one of 1 to 4 letters and 20,000
    random ones): same output.
  - `mouseReleaseEvent`, `paintEvent`, `PLianXiangImeKeyApp` and one small static function differ in addresses only.
  - The association lookup is an older copy of libnmime_pinyin's second object with other names, and is
    compiled from that file (`engine.h`). `PLianXiangImeKeyApp` comes with it; `IMHWFrame` does not use it.
- **Flow graphs** compared with `cfgx.py` (exported and unexported functions of the program and the nine libraries): it stops at three,
  which are the known residues `NM_RichText_Typeset`, `LianXiangImeApp` and the pinyin search. None is a fault: the first is the
  compare without effect, the others make the same tests in another order (and gave the same output, see above).
- g++ of a 64-bit host accepts the sources of the nine libraries, with `_WIN64` too for the last three (syntax check
  only); no pointer is kept in an integer.

### What made functions identical

- **libNeplayerEngine was compiled without `-DQWS`**, that is with Qt's X11 declarations, where
  QPixmap is 4 bytes larger than on the device. Its copies of `QPixmap::width()` and `height()`
  read the wrong member. It works because libAbstractLayer, compiled correctly, is linked
  first and its copies are the ones used. libnflash_ctrl, libnflash_nor_ctrl, libnepexam
  and libNepStudyWords have the same fault.
- **neplayer is C++ at -O2 with `-DQWS`; its C part (the protection) was built by gcc 3.3.1**, as the
  vendor's .comment says. `OLDCC=` compiles it with gcc 4.1.2 instead: same behaviour, other code.
- **A `const` on a static array of QString** changes the loop that destroys it. **An unused include**
  (`qlineedit.h` in `wordtaxis.cpp`) changes the registers of a constructor.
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

A `V1.00` movie:

| at | what |
|---|---|
| 0 | `NEPLAYER`, `V1.00` (the other version is `V0.99`) |
| 13, 14 | screen type, colours (2 bytes), width, height (2 bytes each), codec type |
| 30, 31 | for the protection; 31 is ff in a movie without it |
| 64 | number of parts, 8 (`V0.99`: 10) |
| 65 | their offsets, 4 bytes each, little-endian (`V0.99`: 3 bytes); ffffffff = none: tags, two for the protection, one unused, instructions, pictures, texts, sound and video |

- **Resources:** a 2-byte count, a 4-byte offset for each and one more for the end, then the data.
- **Tags:** 3-byte offsets of instructions.
- **Instructions:** 2 bytes of code, 2 bytes of length (all of it), parameters. `011c` ends the movie.
  The two versions have separate tables, 91 instructions together; the 159 shipped movies use 14.
- **`011d`** (keys and touch areas): the number of key bytes, the keys (`fd fd fd` is an area), then for each
  a 3-byte target and, for an area, x, y, w, h of 12 bits.
- **Rich text:** `05 10` size, `05 11` colour, `05 12` background, `05 13` style, `05 14` spacing (4 bytes each),
  `05 17` word look-up on or off (6), `0b 10 type text 0b` a link. Links are only drawn; a tap does nothing.
- **Word games** (`1101` lines, `1102` listening, `1103` cards, `1104` planets, `1105` reading at a glance): the resource and the number of
  words; the resource has a 2-byte offset per word, then word, 0, meaning, 0 (`1105`: words only).
- **Exercises:** a choice is the answer, the number of choices, the question, 0, the choices with line ends
  between, 0. A sentence to fill in is the length of the answer and the text with the answer between two `ff`.

Command line: `neplayer FILE [offset length type]`; the last three count only when all are given. The callers
send `neplayer######FILE######offset######length######type` to the launcher. Left and Right go to the previous and
next tag, Enter pauses, Escape closes.

## VM run (2026-12-23)

np1501 VM, the same taps and keys with the vendor's player and libraries and with ours (seen in
`/proc/PID/maps`), screenshots compared pixel by pixel. The shipped movies have no links, scored tests, word games or
tags, so small movies of our own were made for them. First run: player and six libraries ours, libnepexam,
libNepStudyWords and libNMqHWInput the vendor's in both.

| what | result |
|---|---|
| rich text with links, colours, scrolling | identical |
| choice; sentence to fill in, with the soft keyboard | identical but for the blinking text cursor |
| a scored test of three questions to its result menu | identical, 13 frames |
| text reader, tap on a word (look-up window) | identical; one frame caught the window half drawn |
| touch areas, tags with Left and Right, closing with Escape | identical |
| a second player started over the first, closed one after the other | identical; one frame earlier in "打开课件..." |
| shipped movies: 数学同步 Q3, a video inside a `.syn` package (offset and length given) | identical |
| shipped movie with subtitles (疯狂脱口秀 高一英语脱口而出-1) | the same controls and calls; sentences follow the clock, so frames of two runs differ, of two vendor runs too |
| 学习指引 of VLE and VLO, help of engspirit, 动画演示 of HandBookcase (Flash, with the vendor's libplayer.so) | our player started by the caller; same pages, buttons work, closing returns to the caller; differences only where a page was still loading or something blinks |

VLO is np1380's, and its help movie is missing from np1501's data; another movie took its place.

Second run, with all nine libraries ours:

| what | result |
|---|---|
| scored tests: true or false, several choices, reading, choice by ear, own kinds (UDF), rich text questions | identical |
| the whole test of four kinds to its result (12 frames) | identical |
| correction of a sentence | identical |
| word game: lines between words and meanings | same pages and lines; the meanings are shuffled |
| word game: listening | same pages; the words' places are shuffled with `srand(time(0))` |
| word game: cards | same pages; the cards are shuffled |
| word game: planets | same; one frame shows the rocket one step further |
| word game: reading at a glance | same pages; each word appears at a random place |
| writing on the board (pen, eraser, page) | identical |
| the exercises of a shipped dialogue movie: 填 (sentence to fill in) and 句 (word order) | work alike; the sentence is the one being spoken when the button is tapped and the holes and the order are random, so the frames differ |
| handwriting window (a small program that opens `IMHWFrame`, as no movie can) | identical but for the clock of the desktop behind; the same characters sent |

**Sound and video** can't be heard on the VM. A stand-in for libmadplayer and libmplayer wrote down each
call with a checksum of the data it was given: the same calls, offsets, lengths, keys and data. In the movie with
subtitles the start time in ms follows the moment of the key press.

**A crash when the sentence exercise is confirmed:** the vendor's player died in 2 of 16 runs (exit 136, then 139), ours in
0 of 16. The second one was caught with a signal handler: the GUI thread was in `QTimer` -> `QLineEdit::blinkSlot()` ->
`paintEvent()`, deleting the field's pixmap, which was no longer valid. By the code, the movie's thread creates the input field and
deletes it when the answer is confirmed (`EX_ExamFillBlank()`, `EX_DeleteEdit()`), so the two threads use one widget at the same
time. Our code is identical there and must have the same fault; that ours did not crash is chance. Filling new and freed
memory with a pattern (10 of the runs) did not bring it out. That the first crash had this cause too is likely, not shown.

Not run: recording, `V0.99` movies, movies with protection of the first edition.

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
- **neplayer:**
  - A tap between two buttons of the control keyboard counts as button 9; a keyboard type above 3 reads
    past the pictures.
  - A name of 256 bytes or more overruns `aucFileName`; the file is opened once and never closed.
  - It runs `killall -9 audio` when it starts. The data of its events is never freed.
  - The word order exercise has room for 30 words and does not check.
  - `deryptDvdResource` starts at `pos % 8 * 8` instead of `pos / 8 * 8`, so it reads the wrong bytes
    from address 8 on. The second
    edition's loop over the key places goes one too far.
- **libnflash_nor_ctrl, libnflash_ctrl:** the text reader's speed is always 0 (integer division) and only half
  of its row table is cleared; `NM_Inst*()` return a long, but the engine calls them as functions
  that return a byte.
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

- **libnepexam:**
  - The input fields are made and deleted by the movie's thread while the GUI thread paints them: crashes now and then (see above).
  - Row tables of 300 bytes are not checked against the length of a text.
  - A rich text with an unknown mark makes `RTE_Create` loop for ever.
  - The resource of a correction is searched from its first byte for two zeros: zeros in the two bytes per word
    before the text make the buffers too small, and the player crashes (seen on the VM, vendor and ours).
  - `EX_EE_SetExplainAddr` reads one result past the current one; several functions that should return a value do not.
  - The labels right and wrong of the last kind of true or false questions stand in the wrong text.
- **libNepStudyWords:**
  - `SW_FilterWords` neither frees nor counts a removed first word, so the game waits for more words than there are.
  - `FreeQueueList` writes to a freed item; `DisplayAnimate` goes on with a freed list when a picture is missing.
  - A missing sound file is not checked; the difficulty of three games is not set when the settings open.
- **libNMqHWInput:**
  - The last step of the association search takes the middle byte of the offset for the high one too. Only the
    last character of `lianXiang.mb` (GBK fb 6e) gets there: looking it up crashes. libnmime_pinyin has the same (notes 43).
  - A missing `lianXiang.mb` is reported with a `printf` that lacks its argument, then read all the same.
  - `addStrokePoint` compares with the place the new point goes to, not with the last point.
  - Each paint leaks a QPainter, each recognition a copy of the strokes; the destructor leaves out the dictionary and more.
  - The rectangle of the "next" arrow is chosen by the state of the "previous" arrow.
  - With no key pressed a rectangle is read from before the table; it lies off the screen.
  - Nothing in the nine libraries sends the event that opens it (1012), so no movie can show it in neplayer.

**Correction:** the survey said that commands fall through to the case `MSG_CLOSE`. They do not.

## For a port (64-bit Linux, Windows)

| where | what |
|---|---|
| libOSAL | pthread, `sched_setscheduler`, SIGALRM timer: replace; the handle freed by its thread hurts more on a fast host |
| libAbstractLayer | `dlopen` of the media libraries by name; `NM_LONG` and `NM_DWORD` are 32 bits on every host |
| libNeplayerEngine | the file is opened twice, and the descriptor of `open()` is only closed again: leave it out; `(unsigned short *)&long` only works on little-endian hosts; a debug `printf` has `%x` for a pointer |
| neplayer | `system("killall -9 audio")`, `rm /tmp/*.wav` and the like: replace; QCop messages to the task bar and the input method (`QPE/TaskBar`, `QPE/IME`); `VolumeControl` and `helpbrowser` are started as programs; `libimport_captureword.so` by `dlopen` |
| recordings | `/tmp/rpc_dub_%x.wav`, `/tmp/VP_RecordAct%d.wav`, `/tmp/VP_RecordFL.wav`, `/tmp/record_%d.wav` |
| pictures | `$OPIEDIR/pics/np1000/Acsync/`, `$OPIEDIR/pics/np1000/vainteract/skin1/`; absolute: `/opt/QtPalmtop/pics/np1000/neplayer/`, `/mnt/ProgFS/QtPalmtop/pics/np1000/{neplayer,systemsettings}/` |
| media libraries | `libmadplayer.so`, `libmplayer.so`, `libplayer.so`, `libimport_casdms.so` by `dlopen`; they get a file, an offset, a length and a byte to combine the data with |
| movies | little-endian and read byte by byte, no structures from the file: nothing to change on a 64-bit host |
| QPixmap | build everything with `-DQWS`: `nmal.h` stops with `#error` otherwise, unless `NM_VENDOR_X11_QT` is defined, which only our MIPS Makefiles do for the comparison. Nothing relies on the wrong declarations: libNeplayerEngine, libnflash_ctrl and libnflash_nor_ctrl built with `-DQWS` ran like the vendor's on the VM (links, a scored test, text reader, a shipped movie; 21 frames, all identical but for one blink of the cursor), and a 64-bit host's g++ accepts all sources that way (syntax check) |
| the program | libNeplayerEngine calls `createNePlay`, `getXorValueForPlay` and `noah_decrypt`, which are in neplayer itself (`noahplay.c`): link them in |
| functions without a return value | libnflash_ctrl's `NM_InstRPCPlayMedia*` (`inst.cpp`) end without `return`, as the vendor's: undefined with a modern compiler, add `return 0` |
| handwriting | the recogniser is the vendor's `3rdParty/libchshw.so` (MIPS only) with `CHS_Unicode_LittleEndian.dic`; the `char` buffers it fills are read as 16-bit little-endian |
| input fields of the exercises | `EX_CreateEdit()`, `EX_DeleteEdit()` and their like in `correction.cpp` and `udf.cpp` must run in the GUI thread: Qt widgets can't be used from the movie's thread, a host will crash sooner than the device |
| word games | pictures and sounds under `$OPIEDIR`; the order of the words is `srand(time(0))` |

### Without libnepexam, libNepStudyWords and libNMqHWInput

neplayer starts and plays the shipped movies (Flash ones need `swf_*` as well) with stand-ins for these three (from the symbols the finished
parts import and the engine's source). **Tried on the VM (2026-12-23):** a shipped movie looks the same as with the real
libraries (数学同步 Q3, 4 frames), one with subtitles plays, and movies with a scored test and with a word game go on behind them:

| library | needed |
|---|---|
| libnepexam (C linkage) | `NM_GetNepExamEnvSize()` any size above 0; `NM_ConstructExam`, `NM_DestructExam`, `NM_OnMsg_Exam` empty; **`NM_Leap_Addr()` must return 0**, or the engine skips every instruction; 17 `NM_Inst*` returning 0 |
| libNepStudyWords (C++) | `NM_GetStudyWordsEnvSize()`, `NM_GetBBSEnvSize()` above 0; `NM_IsInBBS()` 0; `NM_OnMsg_StudyWord`, `NM_OnMsg_BBS` empty; 13 `NM_Inst*` returning 0 |
| libNMqHWInput | the class `IMHWFrame` with its constructor; made only when a movie asks for handwriting |

A movie with exercises or word study then passes over them.
