# 27 — standingdic (常备词典, reference lists): reconstruction

The "standing dictionary" of the cedict/newecdic/gradedic family (notes 19,
20, 26): six small English reference lists, each a dictionary file of its
own. The start window (CBEntryWnd) paints six buttons: 1.谚语警句
(proverbs), 2.英美姓名 (English and American personal names), 3.国家地名
(place names), 4.不规则动词 (irregular verbs), 5.构词法词头 (prefixes),
6.构词法词尾 (suffixes). A hand marker shows the current one (Up/Down,
Enter). A button opens its file with `STD_DictInit` and shows the input
window (CBInputWnd, the same as gradedic's: an input line (LineEdit) and
the picture menu 生词库, 回顾, 词典设置, 词典介绍). Typing opens the word
list (CBListWnd: 8 headwords left, the current entry right, no fuzzy
search). A headword opens the entry window (CBDetailWnd: the entry text,
title-bar buttons TTS, zoom, previous, next). CBDictInfo is the About
window (词典介绍).

Data: `$OPIEDIR/data/` (= `/mnt/Data/`) `CB_PROVERB.bin`,
`CB_PERSONNAME.bin`, `CB_PlaceName.bin`, `CB_IrrVerb.bin`,
`CB_WordHead.bin`, `CB_WordTail.bin`, read through libDictEngine's `STD_*`
functions (one open file at a time: `STD_DictInit` per list,
`STD_DictFinal` when the input window closes). Entries are formatted by
`ParseFactory::Produce(id)`: id 12 for the list's headword column, 13..18
for the six lists' entries (`g_CBDict`, set by the entry window). State
written by the libraries: `/mnt/Settings/dictSetup.conf`,
`HistoryRecord.bin`, `WordBook.bin`.

Sources: `opie-vendor/noah-apps/standingdic/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object. Library headers:
`opie-vendor/noah-libs/<lib>/` (notes 21) through
`noah-apps/dictcommon/dictinc.mk`. Until the library headers declare them,
`stdengine.h` holds PROVISIONAL `STD_*` declarations and `cbglobal.h`
PROVISIONAL casts for the E_NM_DICTNAME ids 12..18; both are requested
from the library agent.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/standingdic` (143,060 bytes), stripped of
.symtab.

- Built like gradedic: -O2 -fno-exceptions -fno-rtti -DQWS, g++ 4.1.2, GBK
  sources (ours: UTF-8 with `-fexec-charset=GBK`). The same NEEDED list
  and RPATH as gradedic.
- 13 objects in link order: main, lineedit, cbentrywnd, cbinputwnd,
  cblistwnd, cbdetailwnd, cbdictinfo, then the moc objects (lineedit,
  entry, input, list, detail, dictinfo).
- 174 exported T/W functions (169 of ours to compare, the other 5 are crt
  symbols), 316 imports, and 59 unexported functions found through .pdr
  (C2/D2 copies, the static initialisers and their `_GLOBAL__D_/_I_`
  wrappers, moc tr(), members that nothing calls). All are labelled with
  ours.
- Members that nothing calls, kept in the binary without a dynamic symbol:
  CBInputWnd::resetInput(), CBListWnd::scrollUpOne() and scrollDownOne()
  (8-row scrolling that event() does inline instead), LineEdit's
  constructor.
- Every object has a static initialiser: `cbfont.h` defines
  `static QString g_cbFontFamily("noah")` (as gradedic's gradefont.h).
  cbdetailwnd.o's builds three strings: the font family, the selected text
  and one more `static QString s_unused = ""` that no code reads (.bss and
  .text were short without it).
- The globals the windows share (`CAPTIONNAME`, `FLAG`, `g_flag`,
  `g_CBDict`, `CHANGBEI_opiepath`) are in cbentrywnd.o's .bss/.data;
  `CHANGBEI_g_inputmethod` is in cbinputwnd.o's (.bss order).
- Two TranslateCanceler revisions, as in gradedic: cbdetailwnd.o has the
  older one, cbdictinfo.o was built with the newer one (only its
  "TranslateCanceler" string is left, see notes 26). The older revision is
  now shared with gradedic: `noah-apps/dictcommon/translatecanceler_v1.h`
  (the two vendor eventFilter copies are identical, strict compare,
  normalised addresses); its header lists which vendor objects use which
  revision.
- Class sizes (operator new; every allocating function is identical):
  CBDetailWnd 240, CBListWnd 232, CBInputWnd 216, CBDictInfo 216,
  CBEntryWnd 208, LineEdit 208.

## Compared with gradedic

Verification: disassembly of both binaries. The standingdic column of the
family table is in notes 20.

- Same: CBInputWnd (= GRADEInputWnd, the same menu and handlers),
  LineEdit, CBDictInfo (= GRADEDictInfo except the TTS resource path and
  the key order in event(): F5 is tested before Enter/Escape), main, the
  TTS code (`procTtsPressed`, `tts`, AutoScreen/TTSPlayer), the zoom cycle
  12→16→24.
- Different: the start window is six painted buttons, no button class;
  the list has no fuzzy search and adds `procEnterFound` (Enter with no
  match asks to search 诺亚词霸 through the query server); the detail
  window has no pronunciation, read-after, repeat or study (学习) buttons:
  the read-after and repeat pictures are always grey.
- Imports: 316. Only in standingdic: `STD_*`, `strcat`, `strlen`,
  `QWidget::repaint(int,int,int,int,bool)`, `QPainter::drawText(int,int,
  const QString&,int)`, `QString::stripWhiteSpace`, `QString::latin1`.
  Only in gradedic: `GRADE_*`, `CB*`, the fuzzy search, `Speakword*`,
  `ReadAfter`, `StudyWordList`, NMIcon3Button, NMWndFooter::addButton,
  QTimer and the grid's widgets.

## Checks (2026-12-21)

- Strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1) over the 169 common
  exported functions: **169 identical**. The 59 unexported functions are
  identical too (tools/acmp.sh, strict, normalised addresses; label.py
  matched 57, the other two by name: the lineedit and detail constructor
  copies, which differ only in the alignment padding after them because
  the vendor emits C1 before C2).
- No function differs, so no emu.py run was needed.
- `make check`: NEEDED, RPATH, imports and exports identical.
- Sections: every loaded section has the vendor's address and size (.text
  0x13f70 at 0x409030, .rodata 0x116c, .bss 0xe0, ...). Byte-identical:
  .data, .bss, .eh_frame, .hash, .dynamic, .MIPS.stubs, .init, .fini. The
  file statics in .bss are at the vendor's addresses. The other
  differences come from the layout residues below: code addresses in
  .ctors/.dtors/.got/.data.rel.ro, gp-relative jump-table entries in
  .rodata (shifted by detail's initialiser), the order of six weak vtables
  in .data.rel.ro (with their .got and .rel.dyn entries), one .rodata
  string ("-", list) in another place, and .dynsym/.dynstr. Ours is not
  stripped (.symtab, and .debug_* from the crt objects).

## Method

As notes 26, with gradedic's sources as the template: skeleton, then one
object at a time with a strict sweep after each; unified diffs and small
source-shape searches (compiler as oracle) for the last differences; the
definition-order search for the layout; VM run vendor/ours/vendor. Header
needs went to the library agent (notes 21). The tools named below are
working scripts of this reconstruction and are not in the repository.

Source shapes this binary needed (each confirmed by the sweep): the list's
initTextView returns right after `free(buf)` when `STD_GetEntryByIndex`
fails; procValueChanged takes the count before `clear()`; in event() the
Up handler tests `m_row == 0` first and PageUp compares
`m_index - 1 == (unsigned int)currentItem()`; initWordList has the
`g_flag` branch first, the bound `m_count + 1U <= index` and the empty-input
loop `for (index = 1; ; index++) { ...; if (index == 8) break; }`; the
input constructor builds its background path in a named QString; the
detail event() switch has its cases in the order Prior, F10, Right,
Escape, Left, F9, Next, F5 (found by a random search over case orders).

### Layout

osearch (hill climbing over the definition order, the compiler as
oracle; osearch2 adds the .rodata string order) gave:

| object | the class's functions at the vendor's address |
|---|---|
| main, lineedit | all |
| cbentrywnd | all, incl. the static initialiser (23/23 in order) |
| cbinputwnd | all (17/17) |
| cblistwnd | all but GetButtonImage and GetButtonTip (and the ones after them) |
| cbdetailwnd | the order is the vendor's except the static initialiser and the C1/C2 copies |
| cbdictinfo | gradedic's order: all but GetButtonImage (and the ones after it) |

167 of the 201 uniquely named functions are at the vendor's exact address.
The searches found no order that reproduces the rest (`pairmove.py` tried
every position pair of the displaced functions and their callers).

cbdetailwnd.o's static initialiser: ours lands after the 11th emitted
function, the vendor's after the 24th. It stays after the 11th under every
single block move, in 176 random block orders, with the static definitions
moved to any block boundary, and with the TranslateCanceler header included
right before its first user. So the definition order does not decide it.
gcc 4.1's call-graph dump (`-fdump-ipa-cgraph`) shows why: the emission
order is the reverse postorder of a walk over each node's callers. The 13
functions the vendor emits before the initialiser and ours after it all
destroy QStrings, and so do the initialiser, `playTTS` and the constructor.
They are therefore ordered by their place in the caller list of the shared
inline `QString::~QString`, which follows the order in which gcc analysed
them. In ours the initialiser is analysed first (it is created last), in
the vendor after those 13 and before `playTTS` and the constructor. The
same object's weak vtables (TTSPlayer, TranslateCanceler, QPaintEvent,
QCString, QArray<char>) and weak inline copies also come out in another
order (ours: reverse class-definition order). Both are end-of-unit
emission order, which source order did not change in any test. This is
probably the same open question as gradedic's detail (playTTS) and list
(C1/C2) residues.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly unless marked (VM).

- CBEntryWnd: Escape closes the window and then falls through into the
  Up handler; the window has an int member set to -1 and never read.
- CBInputWnd: shows itself twice from its constructor; the settings dialog
  from the menu is never deleted; closeEvent calls `STD_DictFinal()`.
- CBListWnd: the parser from `ParseFactory::Produce` is asked for at every
  use and never deleted; the settings dialog from the title bar is shown
  with `show()` and never deleted; procValueChanged clears only the first
  80 bytes of its 128-byte headword buffer inside the loop;
  scrollUpOne/scrollDownOne are never called.
- CBDetailWnd: GetButtonImage still has pictures for ExtraE..ExtraG
  (read-after, repeat, a second TTS), always grey, while only four buttons
  are shown; event() reads the key field of a WindowDeactivate event as
  well; the zoom size is left unset for a font size other than
  12/16/24 (also CBDictInfo).
- CBDictInfo: the TTS copy has no terminating NUL (strncpy), so TTS can
  read past the buffer.

## VM run (2026-12-21)

vm/virt, vendor rootfs on a fresh qcow2 overlay, the user disk behind an
overlay, virtio-net for the file transfer (md5 checked in the guest). One
session: vendor, ours, vendor again for each click sequence, each run
started from the shell after deleting `/mnt/Settings/{dictSetup.conf,
HistoryRecord.bin,WordBook.bin}` and restoring the boot-time settings.

Sequence a (raw-screenshot coordinates): 英美姓名, "ko" on the on-screen
keyboard, × (hide the keyboard), the second headword, next, previous, zoom,
? (help) and its ×, back to the list, Down, Down, Enter (no effect: the
keys went to the on-screen keyboard), back to the input window, back to the
start window, close (to the launcher), more taps and keys on the launcher.

Sequence b: 英美姓名, × (hide the keyboard), 词典介绍 (About) and back,
生词库 and back, 回顾 (message "没有回顾的单词!") and back, 国家地名, "o",
×, the list's title-bar 生词库 and back, 回顾 and back, taps on the list,
back to the start window, close, taps on the launcher.

Result a: no crash (no segfault lines in dmesg, no core file). stdout is
byte-identical in all three runs (20 lines, same md5). dictSetup.conf has
the same md5 after each run; HistoryRecord.bin and WordBook.bin are not
written. Screenshots: 27 frames, ours equal to the first vendor run except
frames 2-3 (19 pixels, the input line's blinking cursor) and 19-26 (the
launcher's clock); the two vendor runs differ in the same places.

Result b: no crash. stdout byte-identical in all three runs (34 lines);
dictSetup.conf, HistoryRecord.bin and WordBook.bin are written and have
the same md5 after each run. Screenshots: ours equal to the first vendor
run except one cursor-blink frame and the launcher's clock; the two vendor
runs differ in the same way (plus three more cursor frames).

Not exercised in the VM: key handling (VNC key events did not reach the
vendor binary's windows either), TTS and speakword (no audio device), the
settings dialog, the 诺亚词霸 query.

## Open

- The layout residues above (list GetButtonImage/GetButtonTip, detail's
  static initialiser, constructor copies, weak vtables and inline copies,
  dictinfo GetButtonImage, one list string).
- PROVISIONAL `STD_*` declarations and dictionary ids 12..18 until
  libDictEngine's and the query client's headers carry them (requested).
