# 55 — dms 数学画板 (dynamic geometry, V1.00 20081008)

Status: **bin/dms complete** (`opie-vendor/noah-apps/dms`, links and runs with the vendor's libdms);
libdms: all class headers done and checked, units split into two parts (section 6); libdmsgiac not begun.
Reference: np1501 firmware, `mnt/ProgFS/QtPalmtop`. Started by
`apps2/dynamaths/01dms.desktop` (`Exec=dms`), help `help/zh_CN/html/dms-*.html`.

## 1. The files

| file | .text | functions (named) | what it is | users |
|---|---|---|---|---|
| bin/dms | 288,768 | 732 (607) | vendor: start window, package browser "DMV*", NK2 framework | |
| libdms.so | 4,227,776 | 8,462 (7,592) | vendor: the whole drawing program | dms, GDK, mathstat, libimport_casdms.so |
| libdmsgiac.so | 58,256 | 31 (28) | vendor: C glue to Giac | dlopen by libdms |
| libmimetex.so | 305,984 | 163 (146) | mimeTeX 1.64, small vendor changes | dlopen by libdms; bin/cas, GDK |
| libgiac.so.0.0.0 | 5,377,312 | 4,964 (3,924) | Giac 0.6.3 | libdmsgiac, libcas |
| libgmp.so.3.3.2 | 213,952 | 406 (355) | GMP 4.1.2 | libgiac, libcas, libngiac, libxcas, bin/cas, bin/prg |
| libmpfr.so.1.0.1 | 234,912 | 334 (283) | MPFR 2.2.1 | the same |
| libTTS.so | 311,808 | | already in `noah-libs/libTTS` (glue; the engine itself is not) | dlopen by libdms |

- Compilers: gcc 4.1.2 for everything except libmpfr (gcc 3.3.1). dms, libdms and libdmsgiac:
  `-O2 -fno-exceptions -fno-rtti` (libraries with `-fPIC`). 48, 327 and 5 compiled objects
  (counting the GCC strings, including the crt files).
- NEEDED: dms → libfreetype, libqpe, libnmui, libpthread, **libdms**, libqte; libdms → libqpe,
  libnmui, libpthread, libqte. RPATH as in the other apps.
- `libngiac` is a *second* Giac, version 0.8.1, and `libxcas` belongs to it (bin/cas, bin/prg).
  Not used by dms.
- Unnamed functions: 870 in libdms (589 KB), 125 in dms. 186 of them in libdms (552 KB) are
  above 1,300 bytes. The ones looked at are the initialiser of one shared header (10 colours,
  27 + 27 names such as `noahv1` ↔ `α`), which each object repeats. That header is
  reconstructed (`dmspublic.h`), so I expect most of that 13 % of the text for free; the 186
  have not all been looked at.

## 2. Known code inside the vendor's files

| part | where | result |
|---|---|---|
| NK2 framework | dms and libdms (same objects) | same code family as `nk2public/src` and the VL* apps; about 4/5 of the functions identical, but only about half of the bytes, see 5 |
| MyQHeader | libdms | Qt 2.3.10 `qheader.cpp` renamed: 74 of 77 identical, the rest 1–4 words |
| MyQTable, Item, Header, Selection | libdms | Qt 2.3.10 `qtable.cpp` renamed: 146 of 207 identical; about 8 functions really changed (init, setNumRows/Cols, swapRows/Columns, eventFilter, contentsMousePressEvent, paintFocus), `stopEdit()` added |
| CMathParser, CLexer, CStrMap, CSymTable | libdms, 11.7 KB | class names as in a C++ formula parser that GenICam also uses; exact source and licence **not found yet** |
| Qt templates, uic image code | both | from the headers / uic |

No tinyxml: the XML files are read with Qt's QDom.

## 3. Upstream libraries

GMP, MPFR and mimeTeX are in `noah-libs` (section 7); the Giac sources, builds and scripts are only
in `tmp/work/dms` (`dl`, `up`, `b`).

| | URL | sha256 | licence |
|---|---|---|---|
| GMP 4.1.2 | ftp.gnu.org/gnu/gmp/gmp-4.1.2.tar.gz | e9b345acb77faefac4ca7445c293d9f4727e926a1d892534e89de5e48eeee8a5 | LGPL 2.1+ |
| MPFR 2.2.1 | www.mpfr.org/mpfr-2.2.1/mpfr-2.2.1.tar.gz | 623381375373366e23ac9660227e2015ebdaa89439a0bac77f6b187bc38678c9 | LGPL 2.1+ |
| mimeTeX 1.64 | codeload.github.com/fftmp-forked/mimetex/tar.gz/d104e72836 (**a fork's history**, the author's site is dead and CTAN has 1.74) | afdc5dbe38a35e0df0617b4b721477277230a89c0324d869b8438fd75e7cb266 | GPL 2+ |
| Giac 0.6.1 | downloads.sourceforge.net/project/xcas/giac_xcas/0.6.1/giac-0.6.1.tar.gz | faa8388808d52ea2885750dd4fdf79823cadb73b3289ea839be7c5bb633d8d11 | GPL 2+ |
| Giac 0.7.1 | same, 0.7.1 | 68e1d4a6d499bf7521d14ffcc6d8deb12a2394af7eba55597cec8a1260a99b04 | GPL 3+ |

| library | build | identical (relocations resolved) | vendor changes |
|---|---|---|---|
| GMP | 4.1.2, `-O2`, o32 | 353 of 353 compared (355 names and sizes equal) | none |
| MPFR | gcc 3.3.1, `-O2 -ffloat-store` | 280 of 281; the last (`mpfr_init2`) differs in one word, the line number of an assertion (53 against 51) | none in the code |
| mimeTeX | 4.1.2, `-O0 -fPIC -DAA` | 143 of 144 with the patch; `get_chardef` has 8 words of register choice | see below |
| Giac | 4.1.2, `-O2 -fPIC` | exact version not available; against 0.6.1 and 0.7.1 see below | `_wei`, `_xiaoxu` and probably more |

**mimeTeX changes** (`noah-libs/libmimetex/patches/01-vendor.patch`): `main` is called
`Gifmain`, returns 0 instead of `exit(0)`, and takes only `-e` as a switch where upstream takes
any `-x`; `CreateGifFromEq(expression)` makes the name itself (`/tmp/<sec>-<usec>.gif`, a
malloc'ed string) and returns it, or 0; `NORMALSIZE` 2 instead of 3; four debug lines
(`printf("2222…")`) in `get_chardef`.

**Giac.** The library calls itself 0.6.3 (February 2007 by the Debian changelog in 0.7.1). That
tarball was not found: the author's site, his Debian archive, SourceForge, and searches for
Gentoo, FreeBSD and Mandriva copies. The Wayback Machine was offline and is worth another try.
The two neighbours give the right compiler and flags:

| of 3,922 functions, 5,007,404 bytes | functions | bytes |
|---|---|---|
| identical to both 0.6.1 and 0.7.1 | 2,028 | 1,055,628 |
| identical to 0.6.1 only | 309 | 333,100 |
| identical to 0.7.1 only | 348 | 422,900 |
| same size as one of them, not identical | 84 | 189,128 |
| in at least one, other size | 1,081 | 2,979,224 |
| in neither | 72 | 27,424 |

So 2,685 functions (68 %, but only 36 % of the bytes) are settled. Of the 5,321 names in the
library 0.7.1 lacks 15, 0.6.1 lacks 245. What separates "changed in 0.6.3" from "changed by the
vendor" can't be told without the 0.6.3 source. libdmsgiac needs little of Giac: about 35
functions (derive, integrate, simplify, regressions, statistics, gen2mathml, …).

## 4. Data, devices, commands

- **`.dms` drawings** (58 examples, 1.8–19 KB): a QDataStream, big-endian. Header: `55 AA 55 AA`,
  checksum, file size, version (`v2.0` or `v3.5`), zeros and `55 AA` filling to 0x40. The checksum
  is the sum of all bytes from 0x40 on as *signed* chars. Size and checksum hold for all 58
  files. The body (32-bit counts, QStrings, doubles) is not decoded.
- `.mtb` files and packages (`config.xml`, `content.xml`, `info.xml`), read by the DMV* classes
  through a loop mount of an ISO 9660 image on `/tmp/imag/`; not decoded. `.nwf` demo through an
  external player.
- Directories `/mnt/UsrDisk/MyDMS`, `/mnt/mmc/MyDMS`, `/tmp/tmpDMS/`; files `/tmp/nhdmstmp.dms`,
  `/tmp/tmpdms.dms`, `/tmp/tmpsendfile.dms`, `/tmp/tmptech.dms`, `/tmp/sslfile.lst`; settings
  `Settings/dmv.conf`, `dmv.ini`, `tts.conf`; pictures `pics/np1000/dms/` (335) and `nk2pub/`.
- `/proc/jz/mmc` ("INSERT" = card present); QCop `QPE/IME`, `QPE/Card`.
- Shell: `mkdir`, `rm -rf /tmp/tmpDMS/`, `umount /tmp/imag/`, `losetup -d /dev/loop%d`, `find … >
  /tmp/sslfile.lst`, `ps | grep -c`; libdms also uses popen, fork/execlp, statfs, pthreads.
- For a 64-bit Linux/Windows port: the loop mount, `/proc/jz`, the shell commands, the fixed
  `/tmp` names and the TTS engine need replacements; the file format is byte-order safe already.

## 5. bin/dms: state of the reconstruction

Complete. Sources: `noah-apps/dms` (the four DMV windows, DMVParseISO9660, DMVXmlParse, DMVHelper,
main) and `noah-apps/nkpublic/src` (dms's own revision of the NK2 framework, under the vendor's
directory name; NK2LineEdit and MyToolBar come from `nk2public`). `make`, `make check`, `make cmp`;
`make VENDORPATHS=1` builds with the vendor's Qt path in the asserts.

- **599 of 607 named functions identical.** NEEDED, RPATH, imports, exports, all 32 static
  initialisers and `.data` too; `.text`, `.data.rel.ro`, `.got` and `.bss` have the vendor's
  addresses and sizes. The functions stand in another order in `.text`.
- `.pdr` lists every function, also static and uncalled ones: 732 in both.
- The other 8 make the same calls with the same constants; only registers, instruction order or
  the order of blocks differ (checked again with an emulator that runs both versions):

  | function | words differing | |
  |---|---|---|
  | DMVParseISO9660::loadConfigInfo | 2112 of 2498 | order of blocks, one loop test duplicated |
  | DMVShowPublisher::loadPushliserInfo | 505 of 1457 | order of blocks |
  | ~NK2SearchFileDialog, ~DMVShowPublisher (deleting copies) | 141, 104 | registers in the inlined list code |
  | NK2SearchFileDialog constructor, searchDir | 10, 9 | registers |
  | NK2MessageBox::adjustSize, main | 2, 2 | registers; a bool made 0/1 once more |

- Vendor quirk in `loadPushliserInfo`: the "no data package" message comes whenever the search finds
  no file, even if names of an earlier search are still in the list. Ours tested only the list until
  2026-12-23, so the message was missing then.
- Two methods that nothing calls have invented names: `DMVDirView::openRootDir`,
  `DMVXmlParse::firstDir`.
- `mainwindow.h` and `dmsstattable.h` are stand-ins (the vendor's sizes, no members) until libdms
  is done.

**In the VM** (2026-12-23; vendor and ours, same clicks, 320x240): start window, new canvas with all
four menus, the line tools and the help, package list, folders, a question with its four tabs, the
recent list and the "no demo file" message: the same pixels, the same stdout and the same
`dmv.conf` and `dmv.ini`. Animated drawings can't be compared pixel by pixel; for 勾股定理.dms, two runs of
ours differ from the vendor only where the vendor's runs also differ among themselves (but for 2
pixels). The VM's kernel has no loop device and no ISO 9660, so `mount` and `umount` were replaced
in the VM by a script that shows an unpacked copy.

Not tried there: the SD card, 480 pixels wide (`globalScreenFlag`), a damaged package.

Files: `Settings/dmv.conf` ([GroupMtb] CountMtb, 0…: the packages found), `Settings/dmv.ini`
([GourpCount] count, index, version 0.98; [Gourp1]… sourcePath, dirPath, filename, showname: the
recent questions, 5, or 7 on the wide screen). A package has `config.xml`, `content.xml`,
`info.xml`, `icon.png` and folders with `sNNN.xml`, `.dms` and pictures.

Vendor quirks, kept: `DMVHelper` passes its window flags as "modal"; `NK2Tool` never closes
`/proc/jz/mmc`; `DMVXmlParse` ignores the result of `setContent()`; the package name is not quoted
in the mount command, so a name with spaces does not open; `NK2_NEPlayer` writes the file name into
500 bytes unchecked; one-button NK2 message boxes close by themselves after 2 seconds.

## 6. Plan

Functions that need a hand-written source (moc code, templates, thunks and inline copies
left out):

| part | functions | bytes |
|---|---|---|
| bin/dms, own code | 102 | 117,476 |
| libdms, own code | 4,563 | 3,190,856 |
| – drawing objects (110 classes: DMSPoint … DMSLinearPlanning) | 1,826 | 1,027,728 |
| – dialogs and widgets (85 classes) | 1,235 | 812,152 |
| – main window, handle, canvas (MainWindow, DMSHandle, DMathView, DMSTranslate, …) | 619 | 561,060 |
| – statistics and its table (41 classes) | 467 | 556,720 |
| – geometry functions, parser, PTree | 416 | 233,196 |
| libdms, framework and Qt copies | 548 | 196,880 |
| libdmsgiac | 24 | 56,648 |

Order:

1. **Framework**: bring the NK2 files to the dms versions, then MyQTable/MyQHeader. Both
   programs need them. *Done* (`noah-apps/nkpublic/src`, `noah-libs/libdms`).
2. **bin/dms**: the four DMV classes (117 KB with main). Gives the first program that links and
   runs with the vendor's libdms. *Done.*
3. **libdms base**: class layouts first, then the base units.
   *Headers done* (`noah-libs/libdms/*.h`): all classes of the library, with bases, virtual
   functions in table order, slots and signals, members by offset (`m_OFFSET`). Checked against
   the vendor with `make layoutcheck` (2,922 sizes and offsets at compile time, 252 virtual
   tables slot by slot; 32-bit MIPS only) and through moc: all generated functions of the
   92 headers with Q_OBJECT are identical. bin/dms uses these headers instead of its
   placeholders and is unchanged (599 of 607).
4. **libdms in two parts**, see "Split" below.
   *Part A, step 1 done* (geometry, formula parser, function solving, names, the tree and
   needle demos): 361 of 428 functions identical, the other 67 checked. `dmsgeometry.h` has the
   299 C functions, `dmsgeotypes.h` their structs. The parser is Kirill Zaborski's MathParser
   0.02 (LGPL) with the vendor's changes, kept in four files of its own. The differing geometry,
   parser and function code was run against the vendor's library on random input under qemu-user
   (3,000 rounds per geometry function, 12,000 formulas): the only differences are values the
   original leaves unset. What no run reached was read. Vendor bugs that write out of bounds or
   through wrong pointers are kept for MIPS and corrected under `#ifndef __mips__`/`#else`.
   *Part A, steps 2 to 6 done* (object base, canvas, file reading; points and lines; circles, arcs,
   angles, polygons; conics and functions; measuring, texts, variables, groups, buttons): 4,240 of the
   4,471 functions built so far are identical, the other 231 checked. Left: DMSTranslate, DMSHandle.
   *Part B done* (73 sources for its 74 units; unit 188 holds only the start-up code of `<iostream>`): of its 3,218
   functions, template and moc copies included, 3,070 are identical. The other 148 were compared by
   symbolic execution or run side by side in an interpreter on random data, a few were read; see
   `tmp/work/dms/progress-b.md`. The complete library links: 6,479 of 6,865 functions, all 251 virtual
   tables and all 255 global objects identical. Not in it: the 85 functions of DMSTranslate and DMSHandle units.
5. **libdmsgiac**, then Giac.

### Split

Complete unit lists with addresses, headers and rules: `tmp/work/dms/SPLIT.md`.

| | part A | part B |
|---|---|---|
| contents | geometry, parser, names, drawing objects, canvas, file reading, DMSTranslate, DMSHandle | widgets, dialogs, statistics, recorder/TTS, property dialog, DMathView, DMS, MainWindow |
| units / functions | 102 / 4,032 | 74 / 2,607 |
| code | 2.03 MB (72 KB done: MyQTable) | 1.84 MB |
| calls into the other part | 325 | 652 |

Order of A: maths and parser (165, 168, 167, 174), object base, canvas and file reading, points
and lines, circles and polygons, conics and functions, measuring and texts, DMSHandle.
Order of B: small widgets, object dialogs, function dialogs with DMSLinearPlanning and
DMSInequalArea, statistics, recorder, property dialog and main window.

Each part has its own list of units (`units-a.mk`, `units-b.mk`); a header belongs to the part
of its unit; `dmstypes.h`, `dmsglobals.h`, `dmsgeometry.h` belong to A.

libdms reaches Giac only through `DMSGiacFunction` (unit 116: `dlopen` of libdmsgiac.so), called by
the function objects (DMSFunction, DMSSolveFunctionRoot, DMSFunctionIntegral, DMSFunctionReal,
DMSFunctionConic), the two planning objects with their dialogs, and the statistics
(DMSStatParametersetdlg, DMSStatTable, DMSStatCalculatordlg). `DMSLoadLib` (unit 158) loads the
formula picture and TTS libraries the same way.

## 7. The upstream libraries (decided 2026-12-23)

The user's decisions: GMP, MPFR and mimeTeX go into the tree as CLucene did; for Giac a current
version is fine if its API is compatible, with a shim layer only if the shim is proven equivalent;
the GPL is acceptable.

- **GMP, MPFR, mimeTeX** are in the tree: `noah-libs/libgmp`, `noah-libs/libmpfr`,
  `noah-libs/libmimetex`. Each has the unmodified upstream files that the build needs, a
  `README.noah` with version, URL and sha256, and `make check` / `make cmp`. The vendor's changes to
  mimeTeX are a patch applied at build time. Results:

  | library | functions identical | NEEDED, SONAME, exports, imports |
  |---|---|---|
  | libgmp | 353 of 353 | identical |
  | libmpfr (gcc 3.3.1) | 280 of 281 (`mpfr_init2`: one line number) | identical but for `_DYNAMIC`, which the vendor's linker exported |
  | libmimetex | 143 of 144 (`get_chardef`: registers in 8 words) | identical |

  25 formulas drawn by the vendor's libmimetex and by ours under qemu-mipsel give the same GIF files.
- **64-bit**: the old versions do work. GMP 4.1.2 as generic C (`--host=none-unknown-linux-gnu`; as
  x86_64 its inline assembler fails) and MPFR 2.2.1 on top of it build with gcc for x86-64 and pass
  all their own tests; GMP also compiles with MinGW (32-bit limbs, not run). A port should still use
  its system's GMP/MPFR: only libgiac calls them (libdmsgiac, libdms and dms import nothing from
  either), and a current Giac wants current versions.
- **mimeTeX on 64-bit** needs `patches/02-port.patch` (no effect on MIPS): upstream moves strings
  with an overlapping `strcpy`, which draws wrong formulas with glibc on x86-64. The patch also stops
  the antialiasing from reading the row below the bitmap. On the device that row is heap data, seen
  as four stray grey pixels above the base of `\triangle`; the port draws background there. Of the
  25 formulas 24 give the vendor's GIF on x86-64, the 25th has the triangle. An empty expression
  crashes both. It compiles with MinGW (not run).
- **Giac**, after libdmsgiac.so is reconstructed (that one has to match the vendor's code like
  everything else):
  1. 0.6.1/0.7.1 are not patched up to the vendor's 0.6.3. Device builds link the vendor's libgiac
     at build time; it is never committed.
  2. The port uses a current upstream Giac behind libdmsgiac.
  3. First a table of every Giac function, class member, global and constant that libdmsgiac uses
     (about 35), with the declaration in 0.6.1, in 0.7.1 and in the current version: unchanged,
     changed or gone. Semantics too: argument order, default modes (angle unit, approximate or
     exact, complex, output format), errors (exceptions or return values).
  4. Where the API differs, a thin shim in a file of its own. Each shim function gets a written
     argument that it is equivalent: all inputs, all paths, error cases, ownership and lifetime,
     32/64-bit types. The shim stays simple enough for a short argument.
  5. That argument does not cover Giac's own changes between the versions (another form of a result,
     other simplification, other MathML). So libdmsgiac's 24 functions also run against the vendor's
     library (qemu-user) and against the new one, on a large set of expressions that includes those
     of the 58 examples and the help pages. Every difference is listed, sorted into same text,
     mathematically equal but another form, really different. The user gets that list.
  6. `_wei`, `_xiaoxu` and any other vendor function in libgiac that libdmsgiac calls have to be
     found and reproduced.

## 8. Vendor bugs in libdms

The port behaves like the device: wrong results stay on every system. Only crashes, access outside
the memory and values that are never set are corrected off MIPS (`#ifndef __mips__`, `HOST_ZERO` of
`dmshostinit.h`: such values are 0 there).

| where | what | off MIPS |
|---|---|---|
| `CalcCentroid` | leaves the last corner out of the sum | same |
| | reads the corners from address 0 | the polygon's corners |
| `CircleMoveByVector` | adds the x of the centre to y | same |
| `ConicFivePointMoveByVector` | moves against the vector | same |
| `FounctionMoveByVector` | both offsets are written into the same buffer of `ecvt` | same |
| `GetEccentricityEOfEllipse` | returns the reciprocal | same |
| `TwoCircleMakeOutTangent` | computes one case twice | same |
| `TangentPointToConic` | with one tangent x2, y2 are not set | keeps what the caller passed |
| `PointCircleMakeOutCircle` | writes the second circle instead of the first when p is inside | same |
| `GetRotateConic` | allocates 20 bytes, writes 80 | 80 |
| `GetRotatePolygon` | takes the number of corners for an address | allocated |
| `SimilarTriangle` | lengths from the x coordinates only | same |
| `_PointOnLine` | 1 if the coefficients do not fit; integer `abs` | same |
| `_TwoPointFormRectangular` | both new corners go into p4, p3 is never set | p3 is set |
| `classifyMidpointConic` | compares with 1e8 instead of 1e-8 | same |
| `compositor` | leaks its array | same |
| `_Perpendicular` | `p.y + 1` as x2 of a horizontal line (the line is the same) | same |
| `_IntersectCircles` | moves an x without its y | same |
| `_PointMirrorLine` | address 0 for a line without direction | returns the point |
| `GetDiskFreeSize` | the product overflows at 2 GB | INT_MAX |
| `VectorDivision` | divisor 0: result not set | zero vector |
| `_ConvertDegreeToArg` | reduces by 360, callers pass radians | same |
| `GetAlignmentLineOfparabolic` and the functions like it | use the standard form without asking whether there is one | computed from zeros |
| `FunctionCompute` | the range test uses `&&` and is never true; a later test finds the case | same |
| `removeObjectName` | takes one from the counters of all kinds of names | same |
| `TangentFunPoint` | no value at that point: line not set | zero line, `*ok` is 0 |
| `CMathParser` | constructor leaves Parameters, ExtFunctions, MoreParams unset | 0 |
| | `1,2` outside a function reads in front of the operator stack; more than 64 open operations write behind it | error text |
| | bytes above 127 index the tables with a negative number | the byte's own entry |
| `DMSBaseAttribute::compute` | a colour with more than three variables writes behind `rgb[3]` | the others are ignored |
| `DMSTriangleWithCenter::load`, `loadBaseAttr` | a damaged file (more lines than the object has, another type) uses address 0 | `bLoadSuccess` = false |
| `DMSAxesAndGridItem::drawAxes`, `drawCoordinates` | `"%.2f"` of a large number runs over buffers of 12 and 8 bytes | 64 bytes, same text |
| `DMSAxesAndGridItem::ZoomAxesAccRatio` | does not end when the limit of the zoom is reached before the ratio | same |
| `DMSConstrainPoint::setY` | converts with `ScreenXtoX` instead of `ScreenYtoY` | same |
| `DMSONPoint`: place outside the range | y gets an x coordinate (of the line's end point, or of the centre for circle, arc, fan) | same |
| `DMSONPoint::getObjectMaxLenght` | the length of an arc or fan is doubled; a `break` is missing behind case 0x400 | same |
| `DMSONPoint::ComputePoint` | `m_496` false: x, y are not set | the point stays where it is |
| `DMSONPoint::save`, `load` | object not set for an unknown kind | writes id 0; `bLoadSuccess` = false |
| `DMSZLine::ComputePoint`, `DMSRay::ComputePoint` | coordinates of a missing end point are not set | 0 |
| `DMSLine::FormExpession2` | cos and sin of a/b instead of its arc tangent; prefix "x=" | same |
| `DMSLengthSegment` | constructor leaves `m_512` (length is a plain number) unset | false: the length is an expression |
| `DMSParallelVector::ComputePoint` | uses vector and point, then asks whether they are there | asks first |
| `DMSMeasurementLine::ComputePoint` | uses the text of the name without asking | asks first |
| `load` of the parallel, perpendicular, bisector and segment classes | the message names DMSVectorOP | same |
| `DMSRadiusFan::getMirrorLineArc` | adds 2π to an angle in degrees | same |
| `DMSCircle::FormExpession1` | wrong signs in the text of the equation | same |
| `DMSTangentLine::load` | takes a function conic (kind 7) for a circle | treated as the conic |
| `DMSTangentLine::saveBaseAttr` | writes the number of the curve, `loadBaseAttr` does not read it | same |
| `~DMSTangentLine` | leaves itself in the list of the function conic (removes itself twice from the function) | removed |
| `DMSTangent1CLine::getTangentItem` | forgets the function conic | same |
| `DMSTwoPointConstAngle::saveBaseAttr` | writes version 1 in front of data of version 3 | same |
| `DMSBisectorAngle::load` | tests the point twice instead of point and ray | same |
| `DMSBisectorAngle::setBisectorNumber(1)` | the counter stays 1 without a point; computing crashes | nothing is moved |
| `DMSLineConstAngle::ComputePoint` | after one invalid expression the angle stays invalid | same |
| `~DMSLineConstAngle` | leaves itself in the list of its point | removed |
| `~DMSThreePointAngle` | uses its two lines without asking when a point is missing | asks first |
| `DMSAngle::drawShape` | the mark "double arc" is drawn as a pie | same |
| `DMSAngleMark` | `m_416` is read before it is set if `AnimateFocus()` comes first (no such call known) | same |
| `DMS4P::setXYCircle` | the perimeter lacks the last side | same |
| `DMS4P::setXYArea`, `DMSRegion::setRegionArea`, `DMSTrapezoidRA/IS::ComputePoint` | leak memory at every call | same |
| `DMSNP`, `DMSRegion` | constructors leave members unset (`m_508`; `m_392`, `m_404`, `m_408`, `m_416`) | 0, the area `m_392` -1 (none) |
| `DMSThreeArc`, `DMSCircle` through three points | points on one line have no centre: `save` uses the null pointer | a hidden point is written and skipped when read |
| `DMSEllipse::FormExpession` | the xy term prints a[3] instead of 2·a[3] | same |
| `DMSHyperbola::drawShape`, `load` | paints into the trace; draws before the base part is read | same |
| ellipse, hyperbola: invalid length ("1+") | the result of the parser, never set, is stored | the parser's 0 |
| conics, functions: texts of equations | `sprintf` runs over its buffers with large numbers | longer buffers, same text |
| `isOnEllipse`, `isOnHyperbola`, `isOnParabola`, `getParabolaP`, `getParabolaAngle` | use the conic without asking | ask first |
| `myBezier` | gives its input back if there are not four points | same |
| `DMSIntersectPoint::Test_PointOnLine` | a ray parallel to an axis has no points | same |
| `DMSIntersectPoint::compute` | moves two or four points without asking how many there are; crashes | only those there are |
| | leaks `m_440`, or frees it with `delete` | same |
| `DMSIntersectPoint::load`, version 0 | goes on with null pointers | `bLoadSuccess` = false |
| `DMSIntersectPoint::GetConic` | other kinds: not set | 0 |
| `DMSFunction::getFunctionConic`, `getFunctionLine` | not set if the function has another structure | 0 |
| `DMSFunction::saveBaseAttr` | takes three names out of the list of names | same |
| `DMSFunctionConic::functionSymmetry(1)` | writes x for y | same |
| `DMSFunctionReal`: polynomial | the degree is not saved (read again as a straight line), the text has `*x` for every power | same |
| | too few points for the degree, or all with the same x: coefficients never set | 0 |
| | leaks its arrays; an empty list reads element -1 | 0 points: nothing is computed |
| `DMSSolveFunctionRoot`, `DMSFunctionIntegral`: `getFunctionLine` | sets a coefficient to 0 if it *was* read correctly | same |
| `DMSFunctionIntegral::ComputePoint` | leaks the heights | freed |
| `DMSFunctionIntegral::setfunctionPara` | a wrong upper limit sets the lower one to 4 | same |
| Newton's method (`DMSSolveFunctionRoot`) | starts at a random number | same |
| `DMSParameterPoint` | constants below -5000 become +5000; results out of range become ±1000 and the point does not exist | same |
| | error flags not set when a variable is missing | counts as an error |
| `IterateNet` | writes behind its 50 elements | stops |
| `DMSVariables::setvariableexp` | "asin(", "acos(", "atan(" without the closing bracket: never returns | same |
| | looks for the names of variables in the plain text: `a = asin(1)` makes a depend on itself, and the calls run until the stack is full | such a loop is not entered in the lists |
| `DMSVariables::ComputePoint` | minus infinity: the second "=" is missing in the text | same |
| `FunctionValue`, with it `DMSVariables`, `DMSLink`, the lengths of ellipse and hyperbola | formula with an error ("x+", or `b+1` while b has no value): state 0 (good) and whatever is on the stack; shown is a random number, or 未定义 if a NaN was left there | 0 |
| `DMSVariables::setChangeExpress` | looks for the old variables in the new expression | same |
| `DMSTrace::draw` | tests y of the first point and x of the second | same |
| `DMSCalculate::setQitem`, `save` | address 0 for other kinds of objects | ignored; writes 100000 (none) |
| `load` of DMSImage, DMSCalculate, DMSCircleGugan, DMSIntervalStepGugan, DMSVectorAddMinus, DMSMeasureMentAngle, DMSVectorOP | the message names another class | same |
| `DMSCircleGugan::setAnglePoints` | gives the variable radians, all other places degrees | same |
| `DMSCircleGugan::load`, version 0 | address 0 | `bLoadSuccess` = false |
| `DMSMeasureItem::save`, `load` | the area of a bow (0xc95) is forgotten: a random number is written, the file cannot be read | written and read |
| `DMSMeasureTwoItem::ComputePoint` | distance of two lines: pointers never set | returns, the value stays |
| | the name of the object is the format of `qDebug` | `"%s"` |
| `DMSMeasureTwoItem::load` | other kinds: pointers never set | `bLoadSuccess` = false |
| `DMSVectorOP::ComputePoint` | nothing is computed for 0x210 and 0x212, and `save` and `load` use different parts for them; computing crashes (no such call known) | same |
| `DMSTangram::MirrorRegionSelf` | x of a corner for y of the axis (no effect) | same |
| `DMSGroup::Update` | does the same work once for each map | same |
| `DMSGroup` | never frees `m_492` | same |
| all objects (`DMSBaseAttribute` and what derives from it) | constructors leave members unset (coordinates of `DMSLine`, places of `DMSPointLink` and `DMSObjectPoint`, `m_384` of `DMSLink`, ...); `save` writes some of them | 0: `operator new` of `DMSBaseAttribute` clears the memory |
| `testPointLink` | asks the first object, not the one that is no point, for the kind of function | same |
| `DMSPointLink::ComputePoint` | place outside the range: y gets an x coordinate; `m_384` false: x, y are not set | same; the point stays where it is |
| `DMSPointLink::getObjectMaxLenght` | the length of an arc or fan is doubled | same |
| `DMSPointLink::load` | neither object is a point: address 0; a negative place reads in front of the array | `bLoadSuccess` = false; place 0 |
| `DMSPointLink`, `DMSONPoint` on a curve without points | element -1 of the array, or address 0 for a function | place 0; on a function the point stays |
| `DMSObjectPoint::calDistancePtoL` | vertical side: 0/0 | same |
| `DMSObjectPoint::drawPoint` | on a circle the start is always 0 or π; fan whose extent is a multiple of 360 degrees: division by zero | same; 0 |
| `DMSObjectPoint::drawMovePoint` | on a fan: the way starts at the side of the target instead of its own | same |
| `DMSObjectPoint::ComputePoint` | angle outside the range: y gets the x of the centre | same |
| `DMSObjectPoint::load`, `~DMSObjectPoint` | objects missing or side outside the list: address 0 | `bLoadSuccess` = false; asks first |
| `DMSCtrlButton::load` | speed outside the list: exception; movement without its two points: address 0 | speed 1; does not move |
| `string2mathml` | throws without libdmsgiac | empty text |
| `DMSCartoonDlg::setTimeClicked` | the table of intervals has no entry for 延迟T: takes the number behind it, 255 | 255 |
| `DMSCartoonDlg`, timer | interval 0 of an object: division by zero | the object does not move |
| `DMSPropertyDlg::SetAttrName` | text object: written through the wrong class, 8 bytes in front of its place | the right place |
| `DMSPropertyFuncDlg::SetStartPlaceClicked` | takes its parent for a `DMSPropertyDlg` | same |
| `DMSProperty...Dlg::InitUI` | check marks and widths of an unknown kind of object are not set | 0 |
| `DMSDialog::getNumValue`, `getLeftValue`, `getRightValue` | no value in the other modes | 0 |
| `DMSFunctionDlg::ShowFuncEdit`, `DMSDrawFunctionDlg` | long input or names run over buffers of 20 to 200 bytes | cut off |
| `DMSStatTable::doubleTostring` | `"%f"` of a large number runs over 260 bytes | 2000 bytes, same text |
| `DMSStatTable`, `DMSStatParametersetdlg` | more than 1,000 values write behind the arrays of `tag_StatPalette` | the first 1,000 are drawn |
| `DMSStatParametersetdlg::ComputeBinomial`, `ComputePoisson` | no return after the message for a failed computation: the numbers are freed twice | returns |
| `DMSStatParametersetdlg::dataOneSelected` | expectation: the range goes to the dialog for the correlation | same |
| `DMSStatPalettedlg` | points where the function has no value are not set | 0 |
| `DMSGraphic`, statistics | arrays from `new[]` freed with `delete` | `delete[]` |
| `DMSRecord::load` | reads two ints where `save` writes two doubles: the scale of a loaded recording is wrong | same |
| `DMSLinearPlanning::load` | version 0 or less: address 0 | `bLoadSuccess` = false |
| `MainWindow::loadMulDocObject` | loses one block for every document; does not notice a wrong size | freed; the size of the block counts |
| `MainWindow`, `DMSStatTable`, `DMSGraphic`, `DMSRecord` and four more | constructors leave members unset | 0: `operator new` clears the memory |
| conic function `x^2+` | libdmsgiac throws, nothing catches it, the program ends | open, part of the Giac step |

## 9. Not checked

All sources of bin/dms, the framework and MyQTable/MyQHeader pass gcc's syntax check for x86-64
without pointer truncation; nothing was linked or run there. The upstream libraries were compared by
code, with constants and strings only where the comparison resolves them. libTTS was not looked at
again. Which of the Giac differences are the vendor's is unknown.

The example 指数函数与对数函数的交点.dms starts a Giac thread, which qemu-user cannot create (the
vendor's library hangs there too). In the VM both libraries give the same objects, picture and saved
file.

## 10. Porting list

What differs or needs work on a 64-bit host:

- **Order of overlapping objects.** Objects with the same z are ordered by their address:
  `QCanvasItemPtr::operator<`, `<=`, `>` (`qt-2.3.10/src/canvas/qcanvas.cpp:267`, "Order same-z objects by
  identity"), used by `QCanvasItemList::sort()` for drawing and for `collisions()`. The container is
  QCanvas's list of items, not a list of dms. Measured with the vendor's library alone on the example
  files (`tmp/work/dms/fr/order.sh`):

  | heap | pictures that differ | clicks that pick another object |
  |---|---|---|
  | rising addresses, repeated | 0 of 56 | 0 of 47,211 |
  | falling against rising addresses | 54 of 54 | 4,278 of 45,756 (9 %), 41 files |
  | the C library's malloc against rising addresses | 12 of 56 | 2 of 47,211 |
  | malloc, repeated | 0 of 57 | 0 of 48,446 |
  | malloc, 100,000 bytes allocated first | 0 of 55 | 2 of 46,397 |
  | fragmented heap | 57 of 57 | 3,631 of 47,880 (8 %), 35 files |

  The size of the environment changes nothing (0 to 60,000 bytes, VM). So the device is repeatable after
  a fresh start and not after long use, and a host has its own order. Saved files never differ. For the
  user: which of two objects at the same place is drawn on top, and which one a click takes, but only among
  objects of one kind; `DMSHandle::doSelectionByPick` asks for the kinds in a fixed order (point, line,
  circle, arc, fan, bow, function and conic, region).

  dms and QCanvas stay as they are (address order, like the vendor's); the display side of a port decides.
  The change that would give creation order, in Qt only and only off the device (it makes the class
  larger): a member `uint serial` in `QCanvasItem`, set from a static counter in
  `QCanvasItem::QCanvasItem(QCanvas *)`, and in the three operators of `QCanvasItemPtr` the serial numbers
  of `that.ptr` and `ptr` in place of the two addresses, in the same places. A newer object then counts as
  the higher address, which is what a freshly started device does (first line of the table). Everything
  that sorts goes through these operators, so nothing in dms changes.
- `sem_t` (`dmsglobals.h`, `dmscanvas.cpp`, `dmsaxesandgriditem.cpp`) needs a replacement on Windows.
- `qt_screen` and the frame buffer (`dmscanvas.cpp`, `DMSLine::aliasedDrawshape`) only under `Q_WS_QWS`;
  elsewhere the line is blended with white.
- `DMSBisectorAngle::ComputePoint`, `changeValue` (two classes) and `DMSStatCalculatordlg` have arrays of variable length (gcc, not MSVC).
- `DMSCartoonDlg` has a `sem_t` too. `dms.cpp` starts `ps | grep` and reads `/proc/jz/ssfdc` and writes `/tmp/nhdmstmp.dms`; `mainwindow.cpp` uses `tmpnam()`.
- `make layoutcheck` works for 32-bit MIPS only.
- **Large numbers to int.** `(int)` of a double that does not fit, or of NaN, gives 0x7fffffff on MIPS and 0x80000000 on x86 (undefined in C).
  It happens for coordinates of steep graphs and points far away. The sources have about 550 such casts and an unknown number of silent
  conversions; a function `dmsInt(double)` that gives the device's value off MIPS would settle it. Not done, no difference seen so far.
- The exceptions of libdmsgiac have to be caught at the calls in `dmsgiacfunction.cpp` (the vendor catches none).
- Values the vendor never sets are 0 (`dmshostinit.h`, `operator new` in `dmsbaseattribute.h`); the table in section 8 says what follows from it.
