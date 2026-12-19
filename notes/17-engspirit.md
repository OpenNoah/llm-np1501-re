# 17 — engspirit (宠物创世纪 "Petsworld"): baseline and reconstruction

English-vocabulary pet game: the player raises a pet, shops, decorates rooms,
and earns money through word games (eraser, line, basketball, swimming,
shooting, drum, piano), word queues (study / review / contest) and a word
library. Data: `/mnt/Data/pe/` (icons, help.txt), the game directory
`/mnt/UsrDisk/学习/宠物创世纪/` (movies, dict.bin, nwf, sound), saves in
`/Settings/pe/` (petData, homeData, resData, armsData).

Sources: `opie-vendor/noah-apps/engspirit/` (`make`, `make check`,
`make fd F=<mangled>`).

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/engspirit`, 3,287,068 bytes, stripped of .symtab but
every global is in .dynsym (4,627 defined symbols: 2,216 T, 2,142 W, 134 B).

- .text 0x463b80..0x6bf4c0 (2.4 MB; about 1.5× VLE). 4,356 functions.
- **Built -O0**: every function has the s8 frame pointer and keeps all
  values on the stack. -O0 code follows the source almost statement by
  statement, so exact matches are realistic; the cost is volume.
- **-fno-exceptions -fno-rtti**: no .gcc_except_table, .eh_frame is 4 bytes,
  no typeinfo symbols.
- NEEDED (in order): libqpe, libopiecore2, libnmui, libfreetype, libmadplayer,
  libpthread, libpcre, libDictEngine, libdictDataParser, libspeakword, libqte,
  libstdc++, libm, libgcc_s, libc, libdl. Nothing is imported from libnmui,
  libopiecore2 or libpcre. RPATH `/home/1500/source/np1500_sdk/qt-2.3.10/lib`
  (the vendor's SDK path; not reproduced yet).
- Imports from the vendor C libraries: libDictEngine (Nkb_DictInit/Final,
  Nkb_GetEntryByIndex, Nkb_GetEntryIndexByHeadword), libdictDataParser
  (ParserBase::ParsePhonetic), libspeakword (7: Speakword_Init/Final, ...ByMp3Name,
  IsPlaying, SetMode, Stop), libmadplayer (7: InitMp3, playmp3, repeatPlaymp3,
  StopMp3, IsMp3OnIdle, getCurTime, setPlayerPostion). libmplayer.so is loaded
  with dlopen for the movies (InitMp4Media, PlayMp4MediaFileA, IsMp4OnIdle,
  DestroyMp4Media, StopMp4Media); no header exists, the prototypes follow the
  call sites. (The JZ47xx MPlayer 1.0rc2 source tree the user has does not
  contain this wrapper layer.)
- One source path survives in .rodata: `src/QScreenWindows.cpp` (an assert).

### Translation units

- GCC 4.1 at -O0 emits functions in source order, so address order is source
  order. Each TU's weak thunks and static-init functions close it.
- `.ctors` has 78 entries. They are the `ios_base::Init` objects of TUs that
  include `<iostream>`, not real global objects. TUs without iostream (main.cpp,
  the startwin TU) have no entry.
- The source TUs (to 0x68bf58) are followed by their moc TUs (the
  `*_metaObj_Unloader` ones) in the same order: the usual qmake layout with
  separate `moc_*.cpp`.
- .bss is laid out in reverse definition order within a TU (the static
  `__ioinit` defined by `<iostream>` is last).
- Each constructor and destructor has two copies (complete and base object);
  only one is exported, the other fills the "gap" after it.

Rough TU map (from `.ctors`; boundaries move by a function or two in places):
QScreenWindows / Map* (0x463b80), IniFile, ResPack, ResBase / ConsumeObject /
DecorateObject / EquipmentObject, T_hospital*, the shop (ShoppingArea,
DepositArea, ButtonArea, VarietyShop, MainShop, shopMessageBox, ShopBox), ResSave,
the back pack (Back_*), the eraser game, the line game (game_line_view 160 KB),
BaseGameWindow, BasketGameWindow, the music games (MusicianMainWnd, DrumMainWnd,
QDrumRoll, QPianoKey), myButton / myPopMenu, T_pet_status / T_smart_role,
new_create_* / game_property_list, random_trigger_*, system_set / CaptureSysKey,
the start windows, T_room, NpcDialog / BalanceWnd, main, Graph* widgets /
QMyDatabase / NfbinFile, QPetTaskList, LibraryWnd, ShotGameWnd / SwimGameWnd /
NsrFile, LsrFile / WordQueue, the word-queue windows, SysDict, the CWJL dictionary
directory code; then the moc TUs.

Classes: 279 by name (91 with Q_OBJECT); sizes of 128 from `operator new`
calls. Largest: game_line_view 160 KB, the std/Qt template instances 164 KB
(about 1,210 functions; they come from the headers), Back_DepositArea 114 KB,
ShoppingArea 112 KB, BasketGameWindow 102 KB, T_room 90 KB.

### VM baseline

The vendor app runs on the np1501 VM (`APP=engspirit apptest.sh`): start menu
(开始游戏 / 游戏帮助 / 功能演示 / 片头动画 / 系统设置 / 退出游戏, "公测版" badge).

## Method

- Ghidra (scratch project only): `engspirit-vendor` imported and analysed; a
  full decompile of 6,173 functions takes 90 s.
  `scripts/engspirit/ghidra-fixstr.py` puts the string literals back (Ghidra
  takes the GOT page pointer for a string) and shortens the call syntax.
- `scripts/engspirit/vtslots.py CLASS` (with `ELF=` for the vendor binary)
  prints each vtable slot's method; used for the order of new virtuals and to
  name `*(vptr + off)` calls.
- `scripts/engspirit/sweep.sh OUT`: fdiff every T symbol defined in both.
- `fdiff.sh` with `FD_STRICT=1` (new, opt-in): string notes only from a GOT
  page register and only in data sections, and not for pointer-to-member
  constants; without it -O0 code gives many false differences from
  `addiu reg,reg,off` on struct and vtable pointers.
- The vendor's sources were GBK. Ours are UTF-8, compiled with
  `-finput-charset=UTF-8 -fexec-charset=GBK`; the toolchain's i386 cc1plus
  needs `GCONV_PATH` pointing at the host-i386 sysroot's gconv (set in the
  Makefile).
- While partial, the link ignores unresolved symbols (`PARTIAL=1`, default);
  classes not reconstructed yet are declared in `provisional.h` with the
  vendor's size and virtual order.

### -O0 source patterns learned (each confirmed by fdiff)

- `if (x == K)` gives `xori/sltiu` then a branch; a one-case `switch (x)`
  gives `beq` to the case and `b` past it. The vendor uses both.
- `if ((p = f()) != NULL)` gives `sw; lw; sltu`; `p = f(); if (p != NULL)`
  branches on the reloaded value directly.
- `if (!b)` on a bool gives `xori 1`; `b == false` and `if (b)` branch directly.
- A bool-returning function pointer is tested with a bare `beqz`; an int one
  gets `sltu` first (IsMp4OnIdle returns bool).
- Converting a pointer to a base class, or an `int` to `unsigned`, at a call
  adds `lw v0; move aN,v0` instead of `lw aN`.
- A `QKeyEvent *ke = (QKeyEvent *)e;` local shows as a stack store before
  `key()`.
- Locals: a variable declared earlier gets the higher stack slot.
- `delete p;` has its own null check; Ghidra shows it as `if (p) ...`. An
  explicit `if (p != NULL) delete p;` loads p twice.
- An unreachable statement after a final `return` leaves no code, but it gives
  the epilogue the -O0 two-destination cleanup dispatch (return / fall
  through). main has one; which statement it was is unknowable.

## Status

### Round 1, 2026-12-19

Files: `main.cpp`, `sysset.{h,cpp}` (CaptureSysKey only), `startslots.cpp`,
`startwin.{h,cpp}` (T_start_win, T_help, T_head_movie, T_empty_win),
`pecommon.h`, `provisional.h`.

**61 of 61 functions identical** (FD_STRICT=1 FD_DATA=1), including the moc
output for the four startwin classes and CaptureSysKey. NEEDED identical.

Vendor behaviour found (kept literally):
- T_help's constructor calls `fclose()` even when `fopen()` of help.txt
  failed: fclose(NULL) crashes if the file is missing.
- btn_animation and btn_start leave the file they probed open (no fclose).
- CaptureSysKey (Menu key) numbers screenshots engs01..engs50.png from the
  first free slot; numbers above 50 in existing names are ignored, and a
  name `engs00.png` gives n = -1, so it writes used[-1], which is the
  "scanned" flag (already set; harmless).
- main's `InitMp3()` failure message is "**PET**"; the other messages use
  "**pet**".

Not yet: the other 270-odd classes; RPATH; a VM run of our build (needs the
whole program).
