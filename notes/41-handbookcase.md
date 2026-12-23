# 41 — HandBookcase (图书搜学, book search and study): reconstruction

The book reader of the 搜学 family: it finds the book packs (`*.ssl`) on
`/mnt/mmc` and `/mnt/UsrDisk`, shows them as icons, and opens one in a
start window with a search line, advanced search, a catalogue browser and
the bookmarks. Texts are shown by the vendor's text reader library
(libTxtView). ChineseSearch and WikipediaSearch are built from the same
shared sources (800 and 785 of HandBookcase's 962 functions have the same
name and size there).

- HBBookSelector, the first window: the pack icons (NMQIconViewItem from
  libnmui), the pack list in `datapacks.conf` (PACK_NUM, PACK0..), the
  search for packs (NK2SearchFileDialog: `find ... -name *.ssl` in a
  thread), delete and refresh buttons. A second constructor that opens a
  given pack directly is never called.
- HBMainWindow, a pack's start window: the input line with its history
  (`hbdata.conf`), 输入搜索 (search), 高级搜索 (HBAdvanced: title, author,
  content), 目录浏览 (HBViewMenu: the pack's directory tree, with search
  and up buttons) and 我的书签 (HBBookmark), and the "--动画演示--" link.
- HBResult, the result and text window: lists of search results by page
  (first/up/down/last, NK2SpinBox page number) and the text view
  (WSTextBrowser), with the title buttons TTS, bookmark, options (the
  reader's options dialog `TV_SetOption`) and find. A long-press
  translation goes to the dictionary query service (TranslateCanceler is
  the event filter that cancels it). Bookmarks go to
  `/mnt/Settings/HandBookcase/<create date>_2_<pack size>.conf`
  (`hbbookmark.conf` without pack info).
- HBBookmark (the bookmark list: books, then the bookmarks of one book;
  select mode for deleting), HBReadHitDialog, HBFolderSelected,
  WSDataPackView (pack information), HBThreadDialog (a wait dialog around
  a search thread).

Data: the book packs are NOH packs read by the NK2 layer's `NK2_NOH_*`
functions (a search engine loaded with dlopen from the pack's directory,
`std::list` results) and NK2ReadZip; the text of a book is encrypted with
the vendor's cipher library (below). Pack data is vendor data and is never
committed.

Sources (layout of the vendor's tree, so `__FILE__` strings come out the
vendor's):

- `opie-vendor/noah-apps/nk2public/src/`: the NK2 framework shared by the
  搜学 apps (NK2Window, NK2Dialog, NK2SkinButton, NK2MessageBox,
  NK2LineEdit, NK2InputDialog, NK2Config, NK2SearchFileDialog, NK2SpinBox,
  NK2WaitDialog, NK2PlayWnd, MyToolBar, NK2TTS), the NOH pack API
  (nk2noh), NK2ReadZip, nk2dictmmap, the rich-text copy (Qt 2.3.10
  qrichtext.cpp, qtextview/qtextbrowser renamed NK2QTextView /
  NK2QTextBrowser, vendor changes marked `RE: vendor delta`), and the
  cipher library (tqcrypt.c, tqkey.c, tqcrypt.h, tqtables.h).
- `opie-vendor/noah-apps/WikiHandPublic/src/`: WSFormat, WSTextBrowser,
  HBResult, WSDataPackView, HBThreadDialog (shared with WikipediaSearch).
- `opie-vendor/noah-apps/HandBookcase/`: the app classes, main.cpp and the
  Makefile (`make`, `make check`, `make fd F=<mangled>`; builds the shared
  sources from `../nk2public/src` and `../WikiHandPublic/src` by vpath).
  Build with `make VENDORPATHS=1` (the vendor's Qt include path in a
  bwrap, as libnmui; the path is in the binary's strings).

NK2MessageBox and NK2InputDialog are generated from the Qt 2.3.10
sources plus the deltas by scripts that are not committed. The committed
files are the result; regenerate only with the same edits.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/HandBookcase` (830,096 bytes), stripped of
.symtab.

- -O2 -fno-exceptions -fno-rtti -DQWS, g++ 4.1.2 (65 objects), GBK
  sources (ours: UTF-8 with `-fexec-charset=GBK`), plus two C objects from
  GCC 3.3.1 at the end (the cipher library). 963 exported T/W functions
  (957 compared, the rest crt) and 1483 .pdr entries, 339 of them without
  a dynamic symbol.
- 886 imports: libqte 761, libqpe 50, libTTS 4, libCaptureWord 2,
  libTxtView 2 (TV_OpenFileInSSL, TV_SetOption), libnmui 1, libDictQueryClient
  1. libDictEngine, libpcre, libNMGui, libNMCommonWidget, libdictDataParser,
  libspeakword, libmadplayer, libSysThread are NEEDED with nothing
  imported.
- Objects in link order: nk2window, nk2dialog, nk2skinbutton,
  nk2messagebox, nk2lineedit, nk2inputdialog, nk2config,
  nk2searchfiledialog, nk2spinbox, nk2waitdialog, nk2playwnd, mytoolbar,
  nk2tts, nk2noh, nk2readzip, nk2dictmmap, nk2qtextview, nk2qtextbrowser,
  qrichtext, wsformat, wstextbrowser, hbresult, wsdatapackview,
  hbthreaddialog, main, hbbookselector, hbmainwindow, hbviewmenu,
  hbadvanced, hbbookmark, hbreadhitdialog, hbpixmap, hbfolderselected, the
  moc objects in class order, then the two cipher objects.
- The executable exports its rich-text classes, so they interpose libqte's
  own QRichText* copies.

## Results (2026-12-22)

- **2026-12-23: 875 of 962 identical** (resolved addresses and strings compared; 867 with the
  same count before), plus the cipher library: 15 of its 16 exported functions, built by GCC 3.3.1
  (0 before). No behaviour changed. What stays was read completely: registers, instruction
  or block order, unnamed statics and Qt header paths in the comparison. Longest: drawLine (one
  block's place), SeniorSearch, loadBookName, findString. The older numbers below count with fdiff.
- `make check`: NEEDED, RPATH, imports and exports identical.
- Strict sweep (fdiff FD_STRICT=1 FD_DATA=1 over all 957 exported
  functions): 880 identical; 887 when operands that address .bss/.data
  through a GOT page held in a saved register are ignored (fdiff's
  tracker loses those; the layout differs, not the code). The cipher
  library's exported functions were 0/16 then (built with 4.1.2).
- Unexported functions: 339 on both sides, all paired by their code.
  The sweep does not see them, and two of the bugs below were in them.
  Strictly compared (acmp.sh), 300 are identical and 39 are not (an earlier
  "320 agree" was a looser count: calls, strings, constants, operations).
  The 39 are 10 cipher functions (emulated), 7 one-line data addresses and
  22 that were run with branch coverage or read; see the residues.
  .ctors/.dtors have the vendor's size.
- VM runtime (vendor / ours / ours with our libTxtView.so / vendor, same
  clicks and starting state, pack 古典诗词): 21 screenshots per run. The
  first 19 are identical in all four runs but for one blink of the text
  cursor; the last two are taken after the app has closed (the launcher's
  clock; another app opening). The script covers the pack list, the start
  window, the catalogue browser down to a poem, the text view and its next
  page, adding a bookmark, the reader's options dialog (font size), the
  bookmark list and opening a bookmark, advanced search and back. The app's
  settings files and stdout are identical (md5) in all four runs. The
  reader's options are stored by libTxtView in `/mnt/Settings/txtview`,
  not in `/mnt/Settings/HandBookcase`: reset both, or the first run after
  a boot shows another font size than the later ones.
- Second VM script: the ".." row of the catalogue, the catalogue search
  (百兰, a folder two levels down) and a full-text search (边: 238 results,
  second page, a result's text), typed on the soft keyboard.
  24 screenshots per run in the same four runs: ours equal the second vendor run but for the blinking text
  cursor; the settings files and stdout are identical (md5). Between the
  two vendor runs one screenshot differs as well (the soft keyboard's
  timing).
- Pack harness: a preloaded library runs the pack code inside the vendor's
  binary and inside ours (qemu-mipsel), with a stand-in for the search
  engine that logs its arguments. On all 14 packs of the rootfs (6 open;
  the other 8 are refused by both with the same error) both give
  the same status codes, directories, texts, search arguments and results
  (ISBN, name and combined searches included), and the same output of
  WSFormat's markLinkSymbol, markKeyword, delHtmlFlag, convText and
  getSummary.
- Branch coverage: every exported function with more than 40 differing lines
  outside the cipher library, and every unexported one that is not a data
  address or hbresult's static constructor (47 functions; drawLine, loadBookName, refreshPackages,
  findString, checkInput and enterDir among them), was run inside both
  binaries on the same input (qemu-mipsel, a preloaded library, fake
  framebuffer, a clock that only moves when the program waits):
  21 GUI cases (window trees, pixmap hashes, every QPainter call, config
  files) and about 3500 cases per pack on 5 packs, most of them injected
  faults (the k-th pack read, search or malloc fails, is short, empty or
  zeroed, or a synthetic text or name index). Outputs, stdout and the calls
  into the search engine are identical. Of the branches in our own source
  lines 900 of 1014 directions were taken; with the inlined Qt/STL code
  1583 of 2646 (vendor) and 1583 of 2640 (ours). The directions not taken
  were paired between the binaries by condition and by the calls, stores and
  constants behind them: 1052 pairs. The 11 left in the vendor's and 5 in ours
  were read: qemu splits a block at a page boundary, or the compiler
  duplicated a test.
- Not reached, own source: `if (p)` / `if (buf)` / `if (wait)` / `delete p`
  with a null pointer that was used just before (most of them); in
  GetFileContent everything for a page after the first (the vendor's page
  size is 0xffffffff, so there is only one); GetCoursewareName's strchr()
  fallback (it is called on the null pointer: the vendor crashes there); the
  0x7fffffff limit of GetWordCount; in SeniorSearch the third result list
  (name, ISBN and text together: the packs' names do not match their ISBN
  entries), read: the same 25 instructions; in drawLine a selection that
  ends inside an inline image, and a line past its end.
- The 30 exported residues of 40 lines or less were read against both
  disassemblies: operand order, registers, stack slots, schedule, shared
  epilogues, data addresses. hbresult's static constructor too: the same 12
  strings and 27 calls in the same order, another form of the loop that
  destroys the four icon names.
- `dictcommon/hdrcheck.sh`: identical for HandBookcase (60 files) and the
  other dictionary apps. hdrcheck now copies nk2public/ and
  WikiHandPublic/ next to the app and takes the header directories from
  the apps' Makefiles as well as dictinc.mk (HandBookcase adds libnmui and
  libTxtView).
- libTxtView: the header is noah-libs/libTxtView/txtview.h (hbresult.o is
  byte-identical with it); the app links the vendor libTxtView.so.

### Residues (strict, differing lines)

Register allocation, block placement or stack-slot order, with the same
calls and data (fd per function):

- NK2: NK2SkinButton::click 18 and drawButton 95, NK2MessageBox::init 34,
  standardIcon 6 (xpm addresses), NK2SearchFileDialog
  initUI 16, start 49, dtor 50, searchDir 73, NK2SpinBox::initUI 152,
  NK2WaitDialog ctor 12, NK2TTS::speak 44 (the vendor shares one
  epilogue).
- NOH/ReadZip: NK2_NOH_Init 12, GetCoursewareName 26, GetNextPageResult
  72 (20 with matching branch offsets), GetDirContent 92, SeniorSearch 507
  (the order of blocks); NK2ReadZip ctor 4, mread 6, loadData 8,
  getDecryptOffset 16, findFile 16, readKpText 29. Unexported:
  searchWikiName, NK2_NOH_GetFileContent, the second NK2_NOH_FolderSearch,
  getKpSize, NK2_NOH_GetFileIndex, NK2_NOH_GetWordCount, nk2GbToUnicode;
  loadPackInfo 101, intersectFileItems 12, searchBookName 8, searchEngine 6,
  the second NK2ReadZip ctor 5, listDir 4, NK2_NOH_GetFilePageCount 4; the C2/D2 copies of
  NK2SearchFileDialog 39/108, HBResult 37, NK2PlayWnd 16 and
  NK2WaitDialog 12.
- Rich text: QRichTextFormatter::drawLine 793 (same length, registers),
  NK2QTextBrowser dtors 104/123/52 (inlined QValueStack), NK2QTextView::
  setText 33, setSource 2, atEndOfLine 4, makeLineLayout 6,
  a QTextRichString copy ctor 4,
  QMapPrivate<QCString,QChar>::clear 2.
- WikiHandPublic: WSFormat findStringFirst 2, markLinkSymbol 92,
  markKeyword 102; WSTextBrowser findString 194 (a second induction
  variable), viewportMousePressEvent 102, getNextPageText 4; HBResult
  enterLemma 67, startSearch 40, D0 dtor 43 (one register in an inlined
  list loop), initUI 20, searchSenior 16,
  showPage 14, initTitleWidgets 2; TranslateCanceler::eventFilter 6.
  Unexported: wsTrimKeywords, hbresult's static constructor.
- App: HBMainWindow::checkInput 125 and dtor 49 (inlined QStringList
  destructor), HBBookSelector::refreshPackages 218, HBViewMenu::enterDir
  151, HBAdvanced::procSearch 16, HBBookmark::loadBookName 284 (as
  HBMainWindow's dtor) and initTitleWidgets 6 (data addresses only), main
  2.
- Function order: matched by hill-climbing the source order (GCC 4.1 emits
  an object's functions in reverse call-graph postorder), refusing orders
  that change a function that is already identical (the order can move
  register allocation: an unguarded order of hbbookmark took
  loadBookmarks from 0 to 260 lines). Functions in the vendor's relative
  order / functions of the object: complete for mytoolbar, nk2skinbutton,
  nk2messagebox, nk2spinbox, nk2waitdialog, wstextbrowser, wsdatapackview,
  hbmainwindow, hbviewmenu, hbadvanced, hbreadhitdialog,
  hbpixmap, hbfolderselected; open: nk2window 24/28, nk2lineedit
  10/11, nk2dialog 27/29,
  nk2inputdialog 18/19, nk2config 16/17,
  nk2searchfiledialog 14/18, nk2readzip 14/17, nk2dictmmap 3/4,
  nk2qtextview 53/55, nk2qtextbrowser 21/22, qrichtext 178/180, wsformat
  10/11, hbresult 57/63, hbbookselector 24/25, hbbookmark 16/22; nk2noh
  not measured completely. nk2tts (1/9) and hbthreaddialog (6/9) have the
  relative order right but few functions at the same index (not looked
  into). Some resulting source orders are not the natural ones.
- .pdr entries: 1483 on both sides (all functions present). The last ones
  found: NK2Dialog::setCloseForAppQuit() and customBar() const (VLE
  names), NK2MessageBox::icon()/iconPixmap() and an empty static
  setPixmap(const QPixmap&) (name from dms/GDK), an explicit empty
  ~HBReadHitDialog() (defined before keyPressEvent: that gives the vendor's
  emission order), an empty HBResult member right after showAndActive (8
  bytes; ChineseSearch and WikipediaSearch have the same unnamed gap; name
  ours), and 4 copies of QGList's vtable and its inline count(): an object
  gets them when it sees qglist.h (count() is QGList's key function).
  NK2SkinButton includes <qimage.h> as the VLE copy does; for
  nk2waitdialog, hbpixmap (<qimage.h>) and nk2tts (<qdir.h>) the header is
  a guess (commented).

### Bugs the sweep and the first VM script missed

All were in the first committed version of our sources, not in the vendor's.

- Full-text search: searchEngine() (unexported) gave the engine
  byte-swapped characters, `(cell << 8) | row`; the vendor passes
  `unicode()`. Every search sent the wrong text: 边 found
  nothing on the VM, the vendor finds 238 texts.
- The ".." row of the catalogue: HBViewMenu::enterDir() stored "-1,-1"
  (`arg(int)`); the vendor stores the unsigned value, "4294967295,4294967295".
  toUInt() of "-1" is 0, so ".." was taken for a file at offset 0
  and did not go up (seen on the VM). The sweep
  listed the function as a register residue: a residue has to be checked
  for its callees, not only counted.
- The `<hr>` line: QTextHorizontalLine::draw() on a printer draws one
  pixel higher in the vendor's copy than in stock Qt (`y-oy+height/2-1`).
  Only the printer branch, which the app never uses. Also listed as a
  register residue (7 lines), and found by running drawLine with the paint
  calls logged.
- The static blank string of nk2window and nk2dialog had six spaces, the
  vendor's has two (nothing uses it).
- The app's class headers include hbpublic.h (their moc objects have its
  statics), hbthreaddialog.cpp does not.

### 64-bit builds

The pack records (nk2noh.h, nk2readzip.h) are read from the files, so
their fields are `nk2_ulong32` (nk2types.h): the vendor's `unsigned long`
on the device, 32 bits on LP64. It is a macro because a typedef is one more
declaration and changes the MIPS code (below). The MIPS binary is
byte-identical with and without it. On x86_64 the record sizes and offsets
equal the 32-bit ones except in structures that hold pointers (never read
from a file), and the pack code gives the same output as the MIPS build on
all 14 packs under ASAN/UBSAN; before, it recognised no pack. The app
itself has not been built for x86_64.

### Findings

- Unreferenced functions of the vendor that ours has too (they are not in
  the dynamic symbols because nothing calls them): NK2MessageBox::
  textFormat()/setTextFormat(), icon()/iconPixmap(), the
  one-argument hbLoadIconSet(name), the second HBBookSelector constructor
  (it converts the file name with QString::fromLocal8Bit),
  NK2_NOH_GetFileIndex (strcasecmp, memmove), nk2GbToUnicode, wsTrimKeywords,
  WSTextBrowser::getPageText(int), several HBResult members (names ours).
  `make check`'s import list found most of them: a function that nobody
  calls still pulls its imports into the binary.
- Declaration-count effect (as notes 21 and 29): an extra declaration in
  a header changes gcc 4.1's internal numbering and so the code of other
  functions. Declaring hbLoadIconSet(name) in hbpublic.h turned
  HBViewMenu::procBtnSearchClicked from 136 to 291 differing lines; it is
  defined in hbpixmap.cpp without a declaration.
- HBResult prints the vendor's source line in a debug message
  (`[%s:%d]: run here ok`, line 1205); ours has the number literal.
- directShowMainWindow calls QPEApplication::exec() on qApp (a cast in
  the vendor source).

## The cipher library (tqcrypt)

The two C objects at the end of the binary are a vendor static library
built by GCC 3.3.1; the same functions are in ChineseSearch,
WikipediaSearch, read, WDJK, GDK, grammar and libprecise.so (which has
the names of the ten that HandBookcase does not export). Since 2026-12-23 the
code is compiled with GCC 3.3.1 -O2 too (scripts/build-gcc331.sh, as for
libmadplayer; the Makefile's OLDCC). Without that compiler, or with `OLDCC=`,
4.1.2 builds it: same behaviour, other code.

- Identical: every function but build_tq_regcode_prog (the registers of the
  lines that split a number into bytes) and buildRecode (755 instructions on
  both sides, other registers). The ten unexported functions were compared
  with libprecise.so.
- Facts of the source that the match gave: the key functions are one
  `switch (*len)`; id, crc and key are members of one struct; locals lie in
  declaration order with this compiler, so the stack offsets give the order.
- The rewrite was run against the former C (which had been checked against
  the vendor under emulation): 6000 random rounds of the eight entry points on
  MIPS and 60000 on x86_64, all equal, no sanitizer report.

- tqcrypt.c (first object): check_512png_tail256B, decrypt_one_tq,
  noah_check_Data_And_512png, check_Data_And_512png, checkForSetup,
  checkRegCode, checkNoahZip, encyclopedical_decypt_index,
  encyclopedical_decypt_hfm, getDataID, buildRecode, encrypt_tq; the
  global `bdt` (an encyclopedia pack's keys and offsets).
- tqkey.c (second object): get_tq_id, get_tq_encrypt_intXor,
  get_tq_first_encrypt_leng, getCrc (CRC-16/CCITT, or the low halves of
  the CRC-32 table), get_tq_encrypt_key_arry, divi,
  build_tq_regcode_prog, get_tq_decrypt_key_arry,
  get_tq_regfile_encrypt_key, noahStrCmp, getEncyclopedicalEncyptKeyA/B,
  DecyclopedicalEncypt, EncyclopedicalEncypt.
- The book cipher: the first max(offset & 0xff, 24) bytes of a block are
  XORed with a byte from the offset; the next eight with a key derived
  from the CRC of the book id (the digits after `"` at byte 7) and the
  cipher text; the rest with those eight bytes repeated. The registration
  check reads a 512-byte picture tail: the data id XORed with a key
  chained through the picture's bytes, a fingerprint of four 128-byte
  samples of the data, and self-checks of the tail.
- Verification of the former C (4.1.2): emulator. emu.py runs the vendor's and our function on
  the same synthetic inputs and compares memory writes, calls and return
  values. Extended for this: pointer and stack arguments, random memory
  with masks, a model of the read callback (stores the length read, or a
  short read), and models of the C library string functions, malloc,
  time/srand/rand and the library's own divi. Re-run after a fix to
  emu.py (its synthetic symbols were at 0x40000000, which is also one of
  its random words; now 0x50000000): the fix changes no result here. All
  26 functions agree in memory writes, return values and calls, 45 to
  1200 seeds each, with book-id, picture, zip-header and registration
  inputs built to reach the success paths. One explained difference:
  buildRecode calls strlen less often (e.g. 38 calls in all against 40;
  GCC 4.1 merges repeated ones); with strlen left out of the comparison
  it agrees on all 12 inputs. Calls to the library's other functions are
  models there, except divi. Not checked on the VM: whether the VM run's
  pack goes through decrypt_one_tq was not traced.
