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
  (the vendor's SDK path; every build links with it, see Integration).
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
  TU's call graph (header inline functions are nodes too); done at
  integration (below), with real-compile hill climbing where the model
  mispredicts.
- Each TU's weak functions come last, and the TU's iostream static-init
  functions sit wherever the call-graph order puts them (often mid-TU), so
  `.ctors` entries are not exact TU ends.
- `.ctors` has 78 entries. They are the `ios_base::Init` objects of TUs that
  include `<iostream>`, not real global objects. TUs without iostream (main.cpp,
  the startwin TU) have no entry.
- The source TUs (to 0x68bf58) are followed by their moc TUs (the
  `*_metaObj_Unloader` ones) in the same order: the usual qmake layout with
  separate `moc_*.cpp`.
- .bss within a TU: globals in definition order, then the file statics
  (`__ioinit` from `<iostream>` among them): each function, in source order,
  moves the statics it references (in reference order) to the front;
  unreferenced statics are dropped. (An earlier note here said "reverse
  definition order"; small test files show the rule above.) .data is in
  definition order.
- Four `QValueList` instances embed the vendor's include path in their
  `Q_ASSERT` string (`/home/1500/source/np1500_sdk/qt-2.3.10/include/...`).
  GCC 4.1 has no prefix map, so matching it needs the headers at that path
  (`make VENDORPATHS=1` builds in a private mount namespace where the Qt tree
  appears there; /home/1500 is never created on the real filesystem).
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
- `PARTIAL=1` makes the link ignore unresolved symbols (test builds only;
  the default full build resolves everything). `provisional.h` is gone.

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

(The units and `make unit` were removed at integration, below.)

### Integration, 2026-12-20

One build of the whole program (`make`; `make VENDORPATHS=1` for the vendor's
header path and RPATH, see below). The unit split, `provisional.h`, the
`prov_*.h` files and `make unit` are gone; every class has its real header.

TU merges along the vendor's static-init boundaries: petprimp into respack,
the ResBase/Consume/Decorate/Equipment chain re-split, gamebasview_b into
gamebasview, petstatus into petrole, startslots into startwin. `main.cpp` and
11 headers include `<iostream>` (the vendor has an `ios_base::Init` in each of
those TUs and their moc TUs). The CWJL dictionary code is 10 objects
(cwjlendian, cwjlfileio, cwjldictfile, cwjlheadinfo, cwjldirtable, cwjlaz,
cwjlliju, cwjlword, cwjlpic, cwjldictapi): the boundaries show as alignment
padding in the vendor's .text and in .bss (`g_fileHead` at 0x73b080, a fresh
16-byte aligned object after T4/T3/T2Bytes).

Layout (how it was matched):
- Function order: emission order is the reverse of `cgraph_postorder` (see
  "Translation units"); the source order per TU was searched with a model of
  it, scored against the vendor order, and checked by compiling. Where the
  model is wrong, a hill climb on real compiles (single-function moves,
  Kendall distance) finished the job.
- Object boundaries: MIPS gas pads each object's .text to 16 bytes. Padding
  appears at the end of an object's own .text (before its comdats) and at its
  end; a 16-aligned non-comdat function after padding starts a new object.
- Vtable order is the reverse of the order in which the key methods are
  defined; for the moc TUs that is the class order in the header (shop.h,
  randtrigger.h, sysset.h follow the vendor's moc order).
- .bss: globals in DEFINITION order (not reverse, as noted earlier), then the
  file statics: each function, in source order, moves the statics it
  references (in reference order) to the front. Unreferenced statics are
  dropped. maze.cpp defines init_Maze after printmaze for this reason. Three
  unreferenced words in the vendor's .bss (newcreate, randtrigger, after
  nsr_file) are filled by unreferenced globals named by us.

Checks (vendor binary vs `make VENDORPATHS=1`, 2026-12-20):
- Strict sweep (FD_STRICT=1 FD_DATA=1, exported functions): 2207 / 2211;
  the rest: the three documented exceptions below plus
  T_smart_role::walk_animation_pic_load (identical code; only the decoded
  bytes of a pointer table differ, since pointers move with .text).
- Every function, named or not (5220, paired by code): 5212 identical apart
  from addresses; 6 differ (listed under Open); 2 are libc start-up code.
- Data each function references: .data/.bss addresses all at one shift from
  the vendor's (147 functions), .rodata contents equal (1460 functions).
- Sections: every allocated section has the vendor's size except .text (0xa0
  short, the exceptions below); addresses are equal up to and including
  .text. `make check`: NEEDED, imports and exports identical. RPATH and the
  21 qvaluelist.h path strings as in the vendor.
- Order: 89 of 100 vendor objects have the vendor's function order. 1552 of
  5180 functions are at the exact vendor address and 4760 at the address the
  documented exceptions predict.
- ~~The vendor's .pdr has 18 more records and .comment one more compiler
  string: the vendor linked one object more, whose code was all discarded
  (comdat duplicates). Not identified.~~ Resolved 2026-12-21 (opie-vendor
  `12131c072`), see "The 18 extra .pdr records and the 116th object" below.

### The 18 extra .pdr records and the 116th object (2026-12-21)

.pdr holds one 32-byte record per function per input object, in link
order, including comdat copies the linker later discards; .comment holds
one 18-byte "GCC: (GNU) 4.1.2" string per object. Comparing the per-object
.pdr slices:

- Object link order was already the vendor's: all 109 objects' slices line
  up at the same offsets. The out-of-order objects listed under Open are
  about function order inside an object.
- The 18 extra records are all `QGList::count()`, one per object. Any unit
  that includes `<qlist.h>`/`<qglist.h>` emits it and QGList's vtable as
  comdat copies (count() is QGList's key method and inline); the copies
  are discarded at link, so only .pdr shows them. Objects: balancewnd,
  decorateobj, drumwnd, eraserbasview, eraserwordview, gamebaseview,
  gamebasview, gamelineview, linewordview, musicianwnd, nsrfile,
  randtrigger, resbase, respack, ressave, sysset, wordqueue, and one
  record between qtextformat.o and qpetsoundplayer.o. The earlier
  comments in respack.cpp, sysset.cpp and wordqueue.h saying those vendor
  units had no QGList were wrong: respack.cpp now uses the real inifile.h,
  sysset.cpp the real graph.h.
- .comment: vendor 116 objects, ours 115. A unit containing only
  `#include <qlist.h>` adds exactly one QGList::count .pdr record, one
  .comment string and no allocated bytes (tested). It is modelled as
  `qlistonly.cpp`, linked after qtextformat. Its name is unknown. Not
  excluded: qpetsoundplayer.cpp included the header itself and the 116th
  object is entirely empty.
- mybutton.cpp: the gel_link helpers now come before the Qt includes (the
  vendor emits them before every header inline); the struct is guarded in
  mybutton.h. gel_link_free is still emitted last (vendor: fifth);
  making it static drops it at -O0.

Checked (`make VENDORPATHS=1`): against the previous build every allocated
section is byte-identical (only .comment, .pdr, .symtab, .strtab change);
against the vendor .comment is identical (0x828) and .pdr has the same size
(0x39ea0); `make check` identical; strict sweep 2207/2211 T (4349/4353
T+W), unchanged per function (Re-sweep 2026-12-22 (fdiff.sh with branch lines compared, np1501 1997e8e): 2206/2211 T, 4348/4353 T+W; Back_DepositArea::clack_depo_down's branch goes to the jump over an else block in the vendor, straight to the end in ours: same target). At the .pdr level (discarded comdats
included) the emission order still differs in 33 objects; that order is a
more detailed target for the function-order search than .text.

Found by comparing every function (named or not) and the data it references,
not by the sweep (which normalises branch opcodes and ignores .rodata
constants): BasketGameWindow::paintpixmapbak had all 27 `length < 13` tests
inverted; T_smart_role::health_add uses 0.5f (not 0.3f) three times and
hunger_add 0.5f (not 0.9f); T_head_movie::keyReleaseEvent prints the
mouseReleaseEvent message ("mouse Release !", one shared literal).

**2026-12-23, resolved strings and addresses compared: 4319 of 4357 identical** (4316 before). The
sweep had passed two real errors of ours, both fixed:

- BasketGameWindow::paintpixmapbak: the x offsets 10 and 30 were swapped for words of 13 or more
  letters (64 places);
- ShoppingArea::bye_box_show: the price of a consumable is drawn at y + 84, ours had 104.

The NsrSelectLibWnd constructors are identical with a plain `return` when opendir() fails (no
helper variables; nothing follows, so the behaviour is the same). Of the other 38, three are the
functions listed under Open; the rest are unnamed statics and Qt header paths in the comparison.

Open:
- Two functions keep a jump that the RTL jump pass forwards in every source
  form tried: BasketGameWindow::mouseReleaseEvent and
  Back_DepositArea::clack_depo_down (one branch target each).
- QString::unicode() (the copy in the binary comes from myButton's object):
  the vendor's layout is `if (!d) return &QChar::null; return d->unicode;`;
  our qt-2.3.10 has `d ? d->unicode : &QChar::null`.
- StudySelectGradeWnd::selectedGrade (documented).
- Objects not in vendor order (functions out of place): wordqueue+wqwindows
  44, shop 25, room 12, QScreenWindows 11, respack 8, graph 6, mapitems 3,
  randtrigger 2, basegamewindow 1, mybutton 1 (gel_link_free), lsrfile 1.

Tools: `scripts/mipsdis.py` crashes on symbol sizes >= 0x10000
(`int(p[2])`), and fdiff then reports an empty diff as identical
(game_line_view::Init_window was wrongly "identical"); parse with base 0.

### Invalid free on SIGTERM (vendor libmplayer), 2026-12-21

One VM run of ours printed glibc `double free or corruption (out)` next to the autosave
messages. Cause: `libmplayer.so` (vendor library, used for the intro movie) installs MPlayer's
exit handlers for HUP/INT/QUIT/ILL/ABRT/FPE/BUS/SEGV/PIPE/TERM and leaves them installed; on
SIGTERM (how the test script ended runs) the handler calls `exit_player()` → `m_config_free()`,
which frees a pointer that is not a heap block. The save code is not involved; the message only
appeared next to the save output because stdout was buffered.

Evidence (VM runtime, `MALLOC_CHECK_=3`, preloaded helpers for fixed seeds, unbuffered stdout
and keeping the default SIGABRT action so a core is written; the same helpers for both
binaries): the long route ending in SIGTERM gives `free(): invalid pointer` in ours 3/3 and in
the vendor 1/1. Both cores (gdb-multiarch, stack scan because libc is stripped) show
`abort ← free ← m_config_free+508` in libmplayer at the same stack offset, with only Qt
event-loop frames and `main` below, and no engspirit function. SIGTERM at the start menu
(no game, no save) reproduces it in both binaries; a normal exit through 退出游戏 is clean in
both (ends with `Nsr Destructor.`). Not an engspirit bug; nothing to change.
