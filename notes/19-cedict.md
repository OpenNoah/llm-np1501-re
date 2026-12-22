# 19 — cedict (汉英大辞典, Chinese-English dictionary): reconstruction

The dictionary app. The main window has an input line (the vendor input
methods) and four entries (word book, history, settings, About). Typing opens
the word list (HYDCDListWnd): headwords on the left, a preview of the current
entry on the right. A headword opens the entry window (HYDCDDetailWnd), with
tabs for examples and compounds (HYDCDSXDetailWnd) and see-also
(HYDCDPropertyWnd). HYDCDDictInfo is the About window; HYDCDExtMsg receives
lookups from other apps over QCop.

Data: `$OPIEDIR/data/hydcd.bin` (= `/mnt/Data/hydcd.bin`, 25 MB), read
through libDictEngine (`Lmce_*`). State written by the libraries:
`/mnt/Settings/dictSetup.conf` (font size), `HistoryRecord.bin`,
`WordBook.bin` (`/Settings` is a symlink to `mnt/Settings`).

Sources: `opie-vendor/noah-apps/cedict/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/cedict`, stripped of .symtab.

- Built **-O2 -fno-exceptions -fno-rtti -DQWS** (eh_frame 4 bytes, no
  typeinfo) with the firmware's g++ 4.1.2. The GBK string literals
  (调试/警告/错误, the 诺亚词霸 path) mean GBK sources; ours are UTF-8 built
  with `-finput-charset=UTF-8 -fexec-charset=GBK`, as engspirit.
- RPATH `/home/1500/source/np1500_sdk/qt-2.3.10/lib`. NEEDED includes
  libraries nothing is imported from (pcre, freetype, madplayer, SysThread,
  speakword), so the link keeps the vendor list in order.
- 15 objects (21 .comment strings minus 6 crt), in link order: main,
  hydcdlistwnd, hydcdmainwnd, hydcddetailwnd, hydcdpropertywnd,
  hydcdsxdetailwnd, hydcddictinfo, hydcdextmsg, then the 7 moc objects, whose
  order differs (list, main, property, detail, sx, dictinfo, extmsg).
- 229 exported T/W functions and 56 unexported ones (found through .pdr:
  C2/D2 copies, static initialisers, moc helpers). Each unexported function
  was paired with ours by comparing address ranges; all 56 are labelled.
- The windows derive from NMQWidget (libqpe; sizeof 200: QWidget, then
  NMTitleButtonsInterface at +156). HYDCDExtMsg derives from QObject.
  TranslateCanceler (in a header shared by detail, sx and dictinfo) and
  HYDCDWordListKeyEater are QObject event filters with an inline (weak)
  eventFilter.
- Library headers written from the imports and call sites: dictengine.h,
  dictdataparser.h, dictquery.h, dictsetup.h, captureword.h, tts.h,
  nmcommonwidget.h, nmgui.h, studyengine.h. Return types matter for the code
  (register choice after the call): `int TTS_PlayStop()` (libTTS returns 5),
  `int Lmce_DictFinal()`. `DictQueryClient::AddWordToNewWord` is declared
  `int` although the library looks void: only that reproduces the vendor's
  registers (nothing reads the value).

## Checks (2026-12-21)

- Strict sweep (fdiff.sh, FD_STRICT=1 FD_DATA=1) over the 224 common exported
  functions (the other 5 vendor exports are crt symbols): **221 identical** (2026-12-22).
  The 56 unexported functions are all identical (address-range compare;
  HYDCDDetailWnd C2 differs only in a trailing padding nop).
- `make check`: NEEDED, RPATH, imports and exports identical.
- Not identical (each commented in the source):
  - `main` (312 lines with branch lines, mostly shifted offsets): same instructions. The vendor lays out the
    `Lmce_DictInit` failure return after the main path and gives three
    spills other stack slots. No source form
    found moves it; a `bool` declaration of Lmce_DictInit does not either
    (rechecked 2026-12-22 with branch lines compared; an earlier version of
    this note said it did), and `== TRUE` moves it but changes the test.
    Where the block goes is gcc's branch prediction: a compare with a constant other than 0
    (`int ok = f() ? 1 : 0; if (ok == 1)`) places it as the vendor's and leaves 188 lines, the
    spill slots among them. Nothing suggests such a source, so it is not used.
    This also makes main 0x10 bytes shorter: everything after it is 0x10
    lower than the vendor's.
  - HYDCDListWnd::procNotFound: identical since `NMMessageDialog::information` is declared `void`
    in nmcommonwidget.h, as in the library (2026-12-22; it was `int`).
  - HYDCDSXDetailWnd::procTtsPressed (4): only the s_ttsState address (the
    global −0x10 shift; it is the one static addressed with %lo in strict
    compare).
  Matched on 2026-12-22 by the source form: HYDCDListWnd::event (Down leaves
  the switch with its own singleShot at the last entry, then one
  initTextView() for all rows; `m_index - currentItem() == 1` in PageUp) and
  procNextWord (an early return in the last branch, then one initTextView()).
  None of these depends on the function order: moving each of them to every
  position changes nothing.
- emu.py (the VLE differential emulator, cedict copy with EMU_A1PTR to pin
  event fields): 0 mismatches for main, initWordList, procNextWord,
  procNotFound and procTtsPressed (40 seeds each) and for
  HYDCDListWnd::event over all 24 key codes 0x1000..0x1017 (30 seeds each,
  type pinned to Accel; covers the differing Up/Down paths).
- Layout: of the 285 functions, 224 are at exactly vendor − 0x10 and 3 (the
  crt start before main) at the vendor address. The rest are explained under
  "Layout". .bss: every static at vendor − 0x10. .data identical; .ctors,
  .dtors, .data.rel.ro and .got differ only by the shift or by the addresses
  of the misplaced functions; the .rodata strings that are out of order all
  belong to those functions.

## Method

- Strict sweep after each object; unexported functions by address range
  (tools: acmp, vendor range vs ours, normalised like fdiff).
- Unified diffs with context to find the source shape (patterns below).
- Library return types checked in the library code when a register choice
  after a call differed.
- Layout: hill climbing over definition orders, the compiler as oracle (below).
- VM: vendor, ours and vendor again in one session with the same clicks.

### -O2 source patterns learned (each confirmed by fdiff)

- Title-button handlers are `switch`es (the vendor compares in case-label
  order, e.g. 5, 6, 4), and the success branch of an if/else is written first
  (the failure block goes out of line).
- `ke->key()` is called again in each `||` term (no local; no range folding).
- Named loop-local QStrings (`QString hw = parser->Parse...`): the temporary
  dies after the following memset. An unused named result
  (`QString unused = m_pParser->ParseHeadword(m_pBuf);`) keeps its destructor
  at the end of the scope.
- Two `return` statements where the vendor has two copies of the destructor
  calls.
- `if (!buf) { free(buf); return; }` (the vendor frees the NULL).
- `if (w % width == 0) lines = w / width; else lines = w / width + 1;`
- Branch order decides stack-slot order (GetButtonImage: the `!= 24` test
  first).
- Nested `if (g_bSelect) { if (g_bListWnd) ... else ... } else ...` in
  HYDCDDetailWnd::closeEvent; statement order around stores
  (`s_ttsState = 0;` before `m_pCanceler->m_bReported = TRUE;`).
- `static QString s_extWord("");` (constructed from "", not default) shows in
  the static initialiser.
- Config is opened with `Config::User`.

## Layout

Function order inside an object follows GCC 4.1's unit-at-a-time output: the
reverse of `cgraph_postorder` (ipa.c), a depth-first walk over callers that
starts from the newest call-graph node (see notes 17, "Translation units").
At -O2 the newest nodes are the **inline copies** made by the inliner
(`-fdump-ipa-cgraph` shows them), so which function gets the last inline copy
decides what comes last. The search was therefore done with real compiles:

- osearch: hill climbing over the order of the top-level definitions (single
  moves and swaps, then a two-move escape), each candidate compiled (0.25 s),
  scored by the LCS against the vendor order (all 56 unexported functions
  labelled), then the matching prefix, then the Kendall distance. File
  statics are blocks too, and a .bss target can be added to the score.
- .bss order of file statics: each function, in definition order, moves the
  statics it references (in reference order) to the front; the static
  initialiser counts as the last function (confirmed by small tests). So the
  .bss order constrains the definition order too (SX: closeEvent must be the
  last function using s_ttsState/s_buf).
- Where a static is declared does not matter, only where it is used; the
  statics were put back at the top (object file byte-identical).
- The definition order changes code, not only layout:
  HYDCDListWnd::initWordList is identical only when procNotFound is defined
  before it (it was the 39-line "register allocation" difference).
- The comdat vtables of classes without a key method (QPaintEvent,
  TTSPlayer, TranslateCanceler, QKeyEvent) are emitted in first-use order, so
  they followed the ListWnd order.

Result per object (named and labelled functions in vendor order):
main, hydcdpropertywnd, hydcdextmsg exact; hydcddictinfo 33/34,
hydcdsxdetailwnd 34/35, hydcdmainwnd 12/13, hydcdlistwnd 37/39,
hydcddetailwnd 52/56. What is left:

- **C1/C2 placement** (dictinfo, sx, mainwnd, listwnd): the vendor emits the
  base-object constructor (C2) apart from the complete one (C1), e.g. MainWnd
  `procMainEntryClicked, C2, inputChanged, C1`. Ours keeps them together. For
  MainWnd all 720 definition orders were compiled and none gives the vendor's
  placement, so the vendor's source differed in something that leaves no code
  (an inline helper, a header with inline functions, or similar). Include
  order (single moves) does not change it either. Open.
- hydcddetailwnd: procTtsPressed/procUninitSound swapped, and the static
  initialiser three functions early; no single or double move fixes them.

## Vendor behaviour (kept literally, commented in the source)

Verification: disassembly unless marked (VM).

- HYDCDMainWnd::inputChanged copies the input into `QChar buf[10] = {0}`
  while the input allows 30 characters (stack overflow for long input).
- HYDCDPropertyWnd reads the 4-byte see-also indexes with unaligned `lw`
  (kernel fix-up on MIPS); the Enter path does not skip -1 entries; the
  click path's qDebug prints the entry after the chosen one.
- HYDCDListWnd: PageDown sets m_index to g_totalNum (one past the end);
  Prior at the top sets m_index = 1; every tap/Enter connects
  detail->clicked() to captureFocus() again; initTextView leaks its
  5207-byte buffer on failure; Enter with no match asks "search all?" and
  queries dictionary 56; Up/Down are debounced 100 ms through changeflag().
- HYDCDDictInfo::event treats WindowDeactivate (25) as a key event (reads
  past a plain QEvent).
- procTtsPressed (dictinfo, sx, detail) copies GBK text into 2*len-1 bytes:
  no terminating NUL when every character is double-byte.
- The text views get setUpdatesEnabled(FALSE) in the constructors.
- HYDCDSXDetailWnd installs the canceler on the view itself, not its
  viewport; its attribute buffer (m_count * 2048) is freed in closeEvent;
  a WindowDeactivate test inside the Accel branch is dead.
- HYDCDDetailWnd: the constructor returns early when TTS_Init fails (no
  AutoScreen, menu, parser, footer or buttons); initTextView mallocs
  m_pBuf/m_pAttr on every call (leak); procSelTextSouci warns about
  selections over 128 characters but still converts them into a 128-byte
  buffer; closeEvent sets the canceler's m_bReported; Escape still posts the
  title-bar repaint and falls into NMQWidget::event. Keys: Left/F9 previous
  entry, Right/F10 next.
- SetupDialog objects (list window title button) are never deleted.
- Startup prints `QObject::connect: Incompatible sender/receiver arguments
  NMMainfunWidget::clicked(int) --> HYDCDMainWnd::procMainEntryClicked(E_MainfunFlag)`.
  Harmless: Qt 2.3's connect only warns (CHECK_RANGE) and still connects;
  the entries work (VM: 生词库 opens the word book).

## VM run (2026-12-21)

vm/virt, vendor rootfs (np1501-rootfs.img) on a fresh qcow2 overlay, the user
disk also behind an overlay, virtio-net for the file transfer. One session:
vendor, ours, vendor again, each started from the shell after restoring
`/mnt/Settings/{dictSetup.conf,HistoryRecord.bin,WordBook.bin}`. The font
size is stored, so without the restore the runs drift apart.

Clicks (raw-screenshot coordinates): pinyin "ou" on the on-screen keyboard,
the first candidate 偶 (list window with preview), the second headword
(entry window), zoom twice, next, previous twice, save to word book, 例证
(examples window) and close, a list tap from the entry window and close,
back to the list, Down, Down, Enter (entry window), back.

Result: no crash; stdout byte-identical in all three runs (11 lines, same md5); the
three settings files have the same md5 after each run (history and word book
written by the run). Screenshots: 16 of 20 frames pixel-identical; frames 0-3
differ by 19 pixels in a 1×19 column of the input line (the blinking cursor),
by the same amount between the two vendor runs.

## Open

- C1/C2 placement in four objects and two order mismatches in hydcddetailwnd
  (see Layout).
- The four ListWnd/main code differences (see Checks); main is a recorded
  decision.
