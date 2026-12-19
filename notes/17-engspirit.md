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

`mnt/ProgFS/QtPalmtop/bin/engspirit`, 3,287,068 bytes, stripped of .symtab.
.dynsym has 4,627 defined symbols (2,216 T, 2,142 W, 134 B), but only the
ones something references through the GOT: functions nothing calls (unused
accessors, the second constructor/destructor copy) are ordinary non-static
members missing from .dynsym, so their names are lost and ours are guesses.
They are compared by address range instead of by the sweep.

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

- Address order is **not** source order. This g++ behaves as unit-at-a-time
  even at -O0 (`-fno-unit-at-a-time` changes nothing; the C compiler does emit
  in source order). Functions are output in reverse postorder of GCC 4.1's
  `cgraph_postorder` (ipa.c): a depth-first walk over *callers*, starting from
  the newest call-graph node. Nodes of defined functions are created in
  definition order; functions are analysed in reverse definition order (LIFO
  queue), and a call to a function not defined yet in the TU creates its node
  then, so external callees are the newest nodes and their callers are
  pulled together. Net effect: functions calling nothing external keep
  source order, callers of external functions come after them grouped along
  call chains, and the cloned constructors/destructors come late. Small test
  cases (2026-12-19) match this model exactly. The source order that gives
  the vendor's layout can therefore be computed by simulating it over the
  TU's call graph (header inline functions are nodes too); not done yet, so
  our layout differs while each function matches.
- Each TU's weak functions come last, and the TU's iostream static-init
  functions sit wherever the call-graph order puts them (often mid-TU), so
  `.ctors` entries are not exact TU ends.
- `.ctors` has 78 entries. They are the `ios_base::Init` objects of TUs that
  include `<iostream>`, not real global objects. TUs without iostream (main.cpp,
  the startwin TU) have no entry.
- The source TUs (to 0x68bf58) are followed by their moc TUs (the
  `*_metaObj_Unloader` ones) in the same order: the usual qmake layout with
  separate `moc_*.cpp`.
- .bss is laid out in reverse definition order within a TU (the static
  `__ioinit` defined by `<iostream>` is last); .data is in definition order.
- Four `QValueList` instances embed the vendor's include path in their
  `Q_ASSERT` string (`/home/1500/source/np1500_sdk/qt-2.3.10/include/...`).
  GCC 4.1 has no prefix map, so matching it needs the headers at that path.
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
- Locals: scalars whose address is never taken get the lowest slots, in
  reverse declaration order (a variable declared earlier is higher); class
  objects and address-taken variables follow in forward order.
- `if (x) {} else {...}` (empty then-branch) is common in the vendor code; it
  gives `nor/srl` + `xori/andi`, or keeps a bool across a temporary's
  destructor and tests it afterwards.
- An extra `sltiu`/`sltu` before a NULL test means the assignment was inside
  the condition. A compound `&&`/`||` with a call is saved to a temporary
  first; direct branches mean nested `if`s. A vendor else-branch placed first
  means the condition was inverted.
- A return-value slot that is stored and reloaded means more than one
  `return` statement (e.g. one per branch).
- A function's frame grows when results are kept in named locals
  (`NsrFile *nsr = get_nsrhandle(); nsr->save();` vs a chained call).
- moc: `private slots` / `protected slots` show in staticMetaObject as
  `sw zero` / `li 2` access codes, so the slot access is recoverable.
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

### Wave 1 (parallel units), 2026-12-19

The work is split into units (u00..u40, by address range; packs in a scratch
directory). Each unit builds alone (`make unit U=<name>` from
`unit_<name>.mk`), declares what it needs from other units in `prov_<name>.h`,
and is checked by the sweep; unexported functions by address range.

| Unit | Contents | Identical |
|---|---|---|
| r1 | settings TU (MainHelpWnd, system_set, CaptureHintWnd, SysEnv, CaptureSysKey), startwin, main | 100 / 100 |
| u03 | IniFile, second half of the maze code, PetPrimp accessors | 53 / 53 |
| u04 | ResPack, PetPrimp, MissionRes, first ResBase accessors | 69 / 69 |
| u05–u09 | ResBase, Consume/Decorate/EquipmentObject, hospital | 107 / 107 |
| u22 | drum and piano games, music list, colour-text and time-info chains | 103 / 103 |
| u23 | QPianoKey, myButton, myPopMenu, pet-role helpers | 57 / 57 |
| u36–u37 | LsrFile and review info, WordQueue | 95 / 95 |

Integration still to do: merge the split TUs (petprimp.cpp into respack.cpp,
resbase_u05.cpp into resbase.cpp, travelmaze.cpp with the u02 maze half,
gamebasview_b.cpp with game_bas_view), replace the `prov_*.h` declarations
with the real headers, then compute the source orders for the vendor layout.

More vendor behaviour (kept literally, commented in the sources): IniFile
never stores its file name and reads words with an unbounded `fscanf("%s")`
into a 260-byte buffer; TravelMaze `exit(1)`s on allocation failure;
ResPack::get_delete_decorate deletes through an erased iterator;
home_listDecorate falls off the end without a return value; the hospital
measures GBK text as Latin-1 (touch areas too wide); TimeInfoChain never
closes its file; `rand() % music.Size()` traps when there are no songs;
the LsrFile constructor leaves members uninitialised on failure that the
destructor frees.

Not yet: the other units; RPATH; a VM run of our build (needs the whole
program).
