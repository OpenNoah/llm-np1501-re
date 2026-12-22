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

- `make check`: NEEDED, RPATH, imports and exports identical.
- Strict sweep (fdiff FD_STRICT=1 FD_DATA=1 over all 957 exported
  functions): 872 identical; 877 when operands that address .bss/.data
  through a GOT page held in a saved register are ignored (fdiff's
  tracker loses those; the layout differs, not the code). By group: NK2
  222/234, rich text 258/269, NOH/ReadZip 23/39, WikiHandPublic 104/118,
  app classes 118/127, thunks and helpers all, the cipher library 0/16
  (other compiler, see below).
- VM runtime (vendor / ours / vendor, same clicks, pack 古典诗词): 20
  screenshots per run; 19 identical in all three runs, the last differs
  only in the launcher's clock. The script covers the pack list, the start
  window, the catalogue browser down to a poem, the text view and its next
  page, adding a bookmark, the reader's options dialog (font size), the
  bookmark list and opening a bookmark, advanced search and back. The app's
  settings files and stdout are identical (md5) in all three runs. The
  reader's options are stored by libTxtView, outside
  `/mnt/Settings/HandBookcase`.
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
  adjustSize 2, standardIcon 6 (xpm addresses), NK2SearchFileDialog
  initUI 16, start 49, dtor 50, searchDir 73, NK2SpinBox::initUI 152,
  NK2WaitDialog ctor 12, NK2TTS::speak 44 (the vendor shares one
  epilogue).
- NOH/ReadZip: NK2_NOH_Init 12, GetHelpFile 22, GetFileName 39,
  GetDataPackInfo 52, GetCoursewareName 65, GetNextPageResult 72, Search
  79, FolderSearch 91, GetDirContent 202, SeniorSearch 590; NK2ReadZip
  ctor 4, mread 6, loadData 8, getDecryptOffset 16, findFile 16,
  readKpText 29.
- Rich text: QRichTextFormatter::drawLine 793 (same length, registers),
  NK2QTextBrowser dtors 104/123/52 (inlined QValueStack), NK2QTextView::
  setText 33, setSource 2, atEndOfLine 4, makeLineLayout 6,
  QTextHorizontalLine::draw 7, QTextRichString copy ctors 2/4,
  QMapPrivate<QCString,QChar>::clear 2.
- WikiHandPublic: WSFormat findStringFirst 2, markLinkSymbol 92,
  markKeyword 102; WSTextBrowser findString 194 (a second induction
  variable), viewportMousePressEvent 102, getNextPageText 4; HBResult
  enterLemma 67, startSearch 40, dtors 14/43, initUI 20, searchSenior 16,
  showPage 14, initTitleWidgets 2; TranslateCanceler::eventFilter 6.
- App: HBMainWindow::checkInput 125 and dtor 49 (inlined QStringList
  destructor), HBBookSelector::refreshPackages 218, HBViewMenu::enterDir
  441 and procBtnSearchClicked 136 (frame layout), HBAdvanced::procSearch
  16, HBBookmark::loadBookName 284 (as HBMainWindow's dtor) and
  initTitleWidgets 6 (data addresses only), main 2.
- Function order: matched by hill-climbing the source order (GCC 4.1 emits
  an object's functions in reverse call-graph postorder) where it could
  be; open: hbresult 58/73, hbbookselector 24/30 (two swaps no source
  order reaches), wsformat 10/15, nk2noh 39/43, and nk2window/nk2dialog.
  Some resulting source orders are not the natural ones (commented).
- The vendor has 1483 .pdr entries, ours 1472: 4 are the per-object
  copies of the inline QGList::count() (objects where the vendor's code
  references it and ours does not); 7 are not found yet.

### Findings

- Unreferenced functions of the vendor that ours has too (they are not in
  the dynamic symbols because nothing calls them): NK2MessageBox::
  textFormat()/setTextFormat() (icon() and iconPixmap() are gone), the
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
the names of the ten that HandBookcase does not export). There is no 3.3.1
toolchain here, so the code is written in C and compiled with 4.1.2
(same approach as libmadplayer's libid3tag, notes 13); the functions that
nothing calls are global so that 4.1.2 keeps them.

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
- Verification: emulator. emu.py runs the vendor's and our function on
  the same synthetic inputs and compares memory writes, calls and return
  values. Extended for this: pointer and stack arguments, random memory
  with masks, a model of the read callback (stores the length read, or a
  short read), and models of the C library string functions, malloc,
  time/srand/rand and the library's own divi. All 26 functions agree on
  every input tried (40-100 seeds each; book-id, picture and registration
  inputs built to reach the success paths; buildRecode and
  build_tq_regcode_prog on 9-10 hand-picked number lists and ids each).
  The only differences in buildRecode are how often strlen is called (GCC
  4.1 merges the repeated calls); the results are the same. Not checked
  on the VM: whether the VM run's pack goes through decrypt_one_tq was
  not traced.
