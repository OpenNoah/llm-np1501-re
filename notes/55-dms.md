# 55 — dms 数学画板 (dynamic geometry, V1.00 20081008)

Status: **survey done, reconstruction started** (`opie-vendor/noah-apps/dms`, does not link yet).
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

Sources, builds and scripts are in `tmp/work/dms` (`dl`, `up`, `b`), nothing is in the tree.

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

**mimeTeX changes** (`tmp/work/dms/mimetex-vendor.patch`, 58 lines): `main` is called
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

`make` in `noah-apps/dms` compiles 19 sources and links them to `dms-part.so`; `make cmp`
compares: **403 of 464 common functions identical**.

| class | identical | |
|---|---|---|
| DMVMainWindow | 21 of 25 | missing: clickedMyList, NK2_NEPlayer, readRecordInitList, deleteRecordFormFile |
| DMVXmlParse, DMVHelper | 5 of 5, 11 of 11 | plus the unexported DMVHelper constructors (both copies) |
| NK2PushButton, NK2Tool, NK2Table | 18, 3, 15: all | new here, in no other app |
| NK2LineEdit, MyToolBar | 25, 25: all | from `nk2public` |
| NK2Window, Dialog, Widget, SkinButton, MessageBox, InputDialog, Config, SearchFileDialog, SpinBox, WaitDialog | 257 of 332 | from `nk2public` and VLC. dms has older versions; the remaining ones need comparing one by one |
| main | no | same calls and strings, the order of the window blocks differs |
| DMVDirView, DMVParseISO9660, DMVShowWidget, DMVShowPublisher, nk2LoadPixmap/IconSet | – | not begun |

Vendor quirks seen: `DMVHelper` passes its window flags as "modal"; `NK2Tool` never closes
`/proc/jz/mmc`; `DMVXmlParse` ignores the result of `setContent()`.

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
   programs need them.
2. **bin/dms**: the four DMV classes (117 KB with main). Gives the first program that links and
   runs with the vendor's libdms.
3. **libdms base**: header, object base class (DMSBaseAttribute, DMSPoint, DMSLine), DMSObjectList,
   DMathView, DMSHandle's layout, the 350 global geometry functions. Everything else depends on
   these class layouts, so they come before any split.
4. **libdms in two halves**: *A* drawing objects + file format + DMSHandle; *B* statistics,
   property and other dialogs, TTS/record, parser. The link order in the binary gives the
   vendor's source files (`tmp/work/dms/libdms.order`).
5. **libdmsgiac**, then Giac.

Two agents could already work apart on 1+2 and 3.

## 7. How to include the upstream libraries (open: the user's decision)

- **GMP, MPFR**: unmodified upstream directories, as for CLucene; no patch needed.
- **mimeTeX**: upstream directory plus the 58-line patch.
- **Giac**: (a) keep looking for 0.6.3; (b) 0.7.1 or 0.6.1 plus a patch that rebuilds 0.6.3: about
  1,240 functions / 3.2 MB of code to compare; (c) for a port, any current Giac behind
  libdmsgiac's 24 functions, not identical but far less work.
- Giac and mimeTeX are GPL. A distributed program that links them falls under the GPL.

## 8. Not checked

The program was not run (no emulator yet). A 64-bit build of the new sources was not tried;
`mainwindow.h`, `dmvshowpublisher.h` and `dmvshowwidget.h` are stand-ins with 32-bit sizes. The upstream libraries were compared by code, with
constants and strings only where the comparison resolves them. libTTS was not looked at again.
Which of the Giac differences are the vendor's is unknown.
