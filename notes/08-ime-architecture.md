# Vendor IME architecture (np1500/1501 + NP1000 lineage)

**STATUS (round ime5, qt-2.3.10@c403132): widget-side IME RECONSTRUCTED &
committed.** focusIn/focusOut/blinkSlot/init/ctors/setDefInputMethods/hide()
SIZE-EXACT; qcopReceive −4B; slotCursorPosChange +8B; imComposeEvent −20B;
sysHide/sysShow +20B each (codegen issue below); QWidget::event −60B.
C.n counts converged (QLineEdit 15, QMLE 27 = vendor). Remaining big items
in 05-qt-customizations.md (paintEvent/mousePress/dtors/paintCell/recalcIM).

Sources: np1501 libqte binary RE (re/libqte-ime.c, libqte-ime2.c, libqte-batch3.c
dumps, re/libqte-recalcim.c, .rodata strings, .bss/.data symbol layout, GOT-slot
resolution) + xLab vendor headers (06-opie.md). Headers = earlier device (NP1000,
2007) — architecture/naming informed, binary = ground truth.

## Big picture
Qtopia-style **input-method plugin system** (QLibrary-loaded widgets) glued
into Qt/Embedded via **QCop channels**:
- Plugin side (opie/qpe apps): InputMethod struct, InputMethodInterface impls
  = KeyBD classes: EngKeyBDImpl, PinYinKeyBD, handwriting...
  `enum InputClass {ENGLISHKEY, SYMBOLKEY, PINYINMETHOD, NUMKEY, HANDWRITING}`
  (NP1000OpiePublic.h).
- Widget side (vendor libqte patches — RECONSTRUCTION TARGET, below).
- IME daemon side (qpe/opie app): listens QPE/IME, drives plugins.

## Decoded widget-side protocol (COMPLETE as of batch3 analysis)

### QLineEdit members (qlineedit.h — appended after vanilla `ed` @0xc0)
```
short defInputMethods;   @0xc2   (lh/sh + operator<<(short) prove SIGNED short)
short curInputMethod;    @0xc4   (getCurrentInputMethod() returns it;
                                  qcopReceive "setCurInputMethod" writes it)
bool  inputMethodEnable; @0xc6   (setInputMethodEnable(bool) writes; init = TRUE)
int   lastCursorPos??;   @0xc8   (blinkSlot dedup; init = 0)
```
Vanilla layout confirmed: tbuf@0x9c, d@0xa0, cursorPos@0xa4, offset@0xa8,
maxLen@0xac, ..., ed@0xc0 (vendor object +4B shift vs our tree — see
QWidget member below).

### QMultiLineEdit members (after vanilla scrollTimer @0x134)
```
short defInputMethods;   @0x138
short curInputMethod;    @0x13a
bool  inputMethodEnable; @0x13c
int   lastCursorX??;     @0x140  (blinkTimerTimeout dedup)
int   lastCursorY??;     @0x144
```
Vanilla QMLE: contents@0x104, d@0x108, readOnly@0x10c, ..., cursorX@0x114,
cursorY@0x118, ..., scrollTimer@0x134.

### QStringData layout (for reading dumps)
ref@0, unicode@4 (QChar*), ascii@8, len@0xc. QString::isNull() = unicode()==0;
at(i)/operator[](int) const = `i<d->len ? d->unicode[i] : QChar::null` inline.
QGArray: vptr@0, d@4; array_data: ref@0, data@4, len@8; copy ctor = SHALLOW.
QDataStream(QByteArray, mode) takes QByteArray BY VALUE (shallow → shared).
QDataStream has operator<<(short)/>>(short&) OUT-OF-LINE; ushort versions are
inline forwarders → vendor's direct calls to <<(short)/>>(short&) prove the
members are signed `short`.

### Statics (.bss order = source definition order)
qlineedit.o:   bChooseIME@0x544a91 (BEFORE inBlinkOn@qlineedit.cpp:146),
               channel (QCopChannel*)@0x544aa4 (AFTER updateOffset() rightDist
               @~2433 → channel defined late in file).
qmultilineedit.o: bChooseIME@0x544b00 (BEFORE inBlinkTimer@qmultilineedit.cpp:295),
               inBlinkTimer, channel@0x544b04.
inBlinkOn/inBlinkTimer = VANILLA file-statics (already in tree).

### Strings (vendor .rodata, file offset = vaddr; anchor GOT slot value 0x4e0000)
- Channels: "QPE/QLineEdit"@0x4dbe68, "QPE/QMultiLineEdit"@0x4dca2c, "QPE/IME"@0x4dbe30
- QCop methods: "setCurInputMethod(unsigned short)"@0x4dbe00, "chooseIME()"@0x4dbe24,
  "hideInputMethod()"@0x4dbe54, "hideInputMethodFocusOut()"@0x4dbe38,
  "setInputMethods(unsigned short)"@0x4dbed8, "showInputMethodFocusIn(unsigned short)"@0x4dbef8,
  "charFeedback(QString)"@0x4dbfd4, "QPE/"@0x4dbfb4, "PinYinKeyBD"@0x4dbfbc, "handwrite"@0x4dbfc8
- Debug printf: "---lineedit: def IMS=0x%4x, def IM=0x%4x \n"@0x4dbdd4 (QLineEdit::setDefInputMethods)
  "---QMultiLineEdit: def IMS=0x%4x, def IM=0x%4x \n"@0x4dc9f8 (QMLE::setDefInputMethods)
- UNLOCATED (vendor-only, xref pending): "showInputMethod(unsigned short)"@0x4dc064,
  "cursorPosChanged(int,int)"@0x4dbfec
- NOTE: moc signature strings carry 1=slot/2=signal prefixes (SLOT(a)="1"#a,
  SIGNAL(a)="2"#a — qobjectdefs.h). BARE strings = hand-written QCop names.
  Vendor-only moc strings = exactly 6: 1qcopReceive(...), 1slotCursorPosChange(),
  1slotCursorPosChange(int, int), 2received(...), 2signalCursorPosChange(),
  2signalCursorPosChange(int, int). NO new QWidget moc strings.

### New methods (all verified size-exact targets in dumps)
- QLineEdit::getCurrentInputMethod()      = return (ushort)curInputMethod;  [12B]
- QLineEdit::setInputMethodEnable(bool)   = inputMethodEnable = b;           [8B]
- QLineEdit::setDefInputMethods(ushort,ushort):
    printf("---lineedit: def IMS=0x%4x, def IM=0x%4x \n", ims, im);
    m = (ims==0) ? 0x3fff : (ims & 0x3fff);  defInputMethods = m;
    if (im != 0 && (im & 0x3fff) != 0) curInputMethod = im;
    else { lowest set bit of m: scan i=0..15, curInputMethod = (1<<i) & m; }
- QMLE::setInputMethodEnable/setDefInputMethods: identical shapes @0x138/0x13a/0x13c.
- qcopReceive(const QCString &msg, const QByteArray &data) [both classes]:
    if (hasFocus()) {
        m = msg.data();  // QGArray::data() inline: *( *(msg+4) +4 )
        if (m && !strcmp(m, "setCurInputMethod(unsigned short)")) {
            QGArray arr(data);            // shallow copy ctor
            QDataStream ds(arr, IO_ReadOnly);
            ds >> curInputMethod;         // operator>>(short&) out-of-line
            bChooseIME = FALSE;
        } else if (m && !strcmp(m, "chooseIME()"))
            bChooseIME = TRUE;
    }
    (data==NULL path → nothing; GCC negu-trick merges paths)
- slotCursorPosChange() [QLineEdit] / slotCursorPosChange(int x, int y) [QMLE]:
    if (curInputMethod & 0x18) {
        QString t = text();
        if ( !t.isNull() && !text().isEmpty() ) {     // TWO text() calls (vendor quirk)
            // char source:
            //  QLineEdit: pos = cursorPosition(); i = pos>0 ? pos-1 : 0; ch = text()[i];
            //  QMLE:      row = (QMultiLineEditRow*)contents->locate(y)->data;  // NO null guard!
            //             ch = row->s[x];   (x = param_1 = char index)
            QByteArray arr;
            { QDataStream ds(arr, IO_WriteOnly); ds << QString(ch); }
            QString channel = "QPE/";
            channel += (curInputMethod & 8) ? "PinYinKeyBD" : "handwrite";
            QCopChannel::send(channel.ascii(), "charFeedback(QString)", arr);
        }
    }
    NOTE bit meanings: 0x18 = bits 3|4 gate; bit 3 (0x8) picks PinYin vs handwrite.
    QGList::locate(uint) — QList<T> : public QGList; contents@0x104 passed directly.
    QLNode->data = QMultiLineEditRow*; row->s = QString (first member, d ptr).
- focusInEvent [both]: vanilla body, then:
    if ( !isReadOnly() && inputMethodEnable ) {    // QMLE: reads readOnly member directly?
        if ( !channel ) channel = new QCopChannel("QPE/QLineEdit"|"QPE/QMultiLineEdit");
        QLineEdit ONLY: channel->disconnect(SIGNAL(received(const QCString&,const QByteArray&)),
                                            this, SLOT(qcopReceive(const QCString&,const QByteArray&)));
        channel->connect(same SIGNAL, this, same SLOT);
        QByteArray arr;  { QDataStream ds(arr, IO_WriteOnly); ds << (short)defInputMethods; }
        QCopChannel::send("QPE/IME", "setInputMethods(unsigned short)", arr);
        QByteArray arr2; { QDataStream ds2(arr2, IO_WriteOnly); ds2 << (short)curInputMethod; }
        QCopChannel::send("QPE/IME", "showInputMethodFocusIn(unsigned short)", arr2);
    } else
        QCopChannel::send("QPE/IME", "hideInputMethod()");   // 2-arg static send
    QLineEdit EXTRA gate (before all): if (reason() == Tab && bChooseIME) skip announces;
      (asm: reason()!=2 || bChooseIME==0 → announce; QMLE has NO reason/bChooseIME gate)
    QMLE focusIn vanilla = stopAutoScroll + blink timer start + cursorOn=TRUE + updateCell — unchanged.
- focusOutEvent [both]: FIRST statement = QCopChannel::send("QPE/IME", "hideInputMethodFocusOut()")
  (2-arg), then vanilla body unchanged.
- init() [QLineEdit only]: + inputMethodEnable = TRUE; defInputMethods = 0x3fff;
  curInputMethod = 0; lastCursorPos?? = 0; and LAST:
      connect( this, SIGNAL(signalCursorPosChange()), this, SLOT(slotCursorPosChange()) );
- blinkSlot [QLineEdit]: vanilla + tail:
    if ( hasFocus() ) d->blinkTimer.start(...); else d->blinkTimer.stop();   // vanilla
    + vendor: if (lastCursorPos?? != cursorPos) { lastCursorPos?? = cursorPos;
              emit signalCursorPosChange(); }     // out-of-line call to allmoc emit fn
- imComposeEvent [QLineEdit]: vanilla wrapped in guard:
      QString test(tbuf); test.remove(preeditStart, preeditLength);
      if ( test.length() + 1 < maxLength() ) { ...rest of vanilla body... }
      else { e->accept(); }
- blinkTimerTimeout [QMLE]: vanilla + (a) `updateCell(cursorY,0,FALSE)` UN-commented
  (after inBlinkTimer=TRUE), (b) tail:
      inBlinkTimer = FALSE;
      if ( cursorX != lastX@0x140 || cursorY != lastY@0x144 ) {
          lastX = cursorX; lastY = cursorY;
          emit signalCursorPosChange( cursorX, cursorY );   // args VERIFIED in asm
      }
- Signals/slots (metaobject): QLineEdit +4 = slot qcopReceive, slot slotCursorPosChange(),
  signal signalCursorPosChange(), signal received(const QCString&, const QByteArray&)
  (received: emit body EXISTS in allmoc @0xebc28 but NO callers found anywhere in
  rootfs — declared-only signal; C.n counts confirm: QLineEdit 15=11+4, QMLE 27=24+3,
  QWidget 39=37+2 slots).

## QWidget vendor changes (batch3 + vtable analysis)
- vtable: +2 virtual slots — **sysShow()** inserted after QPaintDevice::cmd slot /
  before unsetCursor slot; **sysHide()** inserted between QObject::disconnectNotify
  slot and showMinimized slot. (QObject/QPaintDevice vtables UNCHANGED.)
  Subclass vtables (QLineEdit/QMultiLineEdit...) +8B each = consequence.
- Layout: NEW 4-byte member @0x30 = FIRST QWidget member (before winid):
  winid moves 0x30→0x34 (setWinId reads 52(a0)=0x34 VERIFIED), widget_state
  0x34→0x38, widget_flags 0x38→0x3c, bitfields word 0x3c→0x40.
  Ctor: member = 0 (both ctors); member NOT freed in ~QWidget (same size) →
  plain int/handle, usage NOT yet located (TODO: find reader — maybe qwidget_qws.o
  or non-dumped fns). Placeholder name needed.
- Bitfield word @0x40: NEW 1-bit field at BIT 13 (0x2000), between in_show
  (bit12, unchanged) and in_show_maximized (bit13→14: vendor showMaximized
  ori 0x4000 VERIFIED). Ctor mask: vendor single `&= 0xffff800f` (clears bits
  4-14) vs ours 7 separate ANDs (bits 4-13) — codegen shape difference to
  investigate (maybe vendor header groups bitfields, or ctor source differs).
- sysHide()/sysShow(): BOTH = `bit13 ^= 1` (IDENTICAL xori 0x2000 toggle —
  vendor quirk/bug; reproduce exactly). isSysHide() const = (bit13).
- .cpp placement: sysHide@0x2e7778, sysShow@0x2e778c, isSysHide@0x2e77a0 —
  between QWidget::hasFocus() and QWidget::mouseMoveEvent() in qwidget.o.
- show(): UNCHANGED (same size; 0x2000 test inside = widget_state WState bit,
  NOT the bitfield — earlier confusion resolved).
- hide(): vendor 864 vs ours 752 (+112): decoded = vanilla with the
  `#if defined(_WS_WIN_) parentWidget()->setActiveWindow()` block ENABLED
  (isTopLevel && !isPopup && parentWidget && isActiveWindow → virtual call).
  Full verify in diff loop. event(): +60 (case bodies same type set as vanilla;
  deltas inside bodies — TBD). ctors +12 (new member init + mask shape).

## .o emission-order facts (qlineedit.o)
Our build and vendor emit functions in the SAME base order (not source order —
GCC cgraph artifact). Vendor insertions (.o order): getCurrentInputMethod/
setInputMethodEnable/setDefInputMethods between edited() and text();
qcopReceive between mouseDoubleClickEvent and focusOutEvent;
slotCursorPosChange between imComposeEvent and xPosToCursorPos. Blocks also
MOVED vs ours (blinkSlot/blinkOn earlier; setMaxLength/makePixmap/sizeHint/
minimumSizeHint later; focus pair swapped+moved; imComposeEvent later;
clear/copy/setText/insert/paste tail reshuffled) — either vendor reordered
definitions or emission order is edit-sensitive; resolve during byte-exact
phase by experiment (edit blinkSlot → rebuild → watch order).

## QWSServer-side (dumped: re/libqte-ime.c, libqte-ime2.c, libqte-batch3.c)
- QWSServer::sendIMEvent(IMState, QString const&, int, int) @0x1fdd84(G): builds
  QWSEvent protocol item (type field 0x14?? — TBD), payload {clientId@0, x, y,
  state, text setData(unicode, len*2, 1)}, sends to QWSClient(s) (focus client
  + second), caches IMState@statics-0x7c90 and client@statics+0x3df0.
- QWSServer::updateClientCursorPos() @0x1ff274(G) — dumped ime2.c.
- QWSInputMethod class: reset/setMicroFocus/mouseHandler/inputRect/ctor×2/
  font/dtor×3 — dumped batch3.c (QWS-side IM widget; fwd-decl in 2020 tree REAL).
- QWSDisplay::sendIMMouseEvent(int,bool) @0x1b5960(G) — dumped batch3.c.
- sendPropertyNotifyEvent: vendor SMALLER (1044 vs ours 1952!);
  sendKeyEventUnfiltered: ours bigger (2356 vs 1504!) — ANOMALY: our tree may
  carry code vendor doesn't (2020 additions?) — investigate in qwindowsystem phase.

## RE plan (remaining, in order)
1. ~~Write source: widget-side IME~~ ✓ DONE (c403132) — details in
   05-qt-customizations.md; codegen lessons below.
2. Big remaining deltas (dumps ready: re/libqte-batch3.c, libqte-ime2.c,
   libqte-recalcim.c): recalcIM +52, QWidget::event −60, ~QLineEdit×3
   (+184/188), ~QMLE×3 (+180/184), QLineEdit::paintEvent +584,
   mousePressEvent +364, QMLE::paintCell +396, mousePressEvent +352,
   setText/validateAndSet (+12 ours-bigger), stringShown −40, clear −24,
   sysHide/sysShow +20 each.
3. Locate xrefs of "showInputMethod(unsigned short)" / "cursorPosChanged(int,int)".
4. CursorLastTopY/CursorLastBotY (.data = −320) — find users (paintEvent?).

## Codegen lessons (gcc 4.1.2 / mipsel-linux, learned rounds ime1-ime5)
- setDefInputMethods local mask MUST be `short m` — `int`/`unsigned short`
  make gcc materialize a sext16 (sll/sra) duplicate register (+16B).
- QString double-call pattern `!t.isNull() && !text().isEmpty()`:
  vendor codegen has a dead d==0 branch (beqz d → B-block) that later
  crashes anyway — gcc artifact; our shape differs by scheduling only.
- QMLE row fetch = `contents->at(y)` (QGList::at inline = locate + ternary;
  locate stays PRIVATE — no qglist.h change needed; QGList::locate is
  private, QLNode::data private but getData() public).
- SIGNAL()/SLOT() macro text must match moc-normalized signatures EXACTLY
  (no spaces): vendor connect strings "2received(const QCString&,const
  QByteArray&)"; but QMLE ctor self-connect strings DO have spaces:
  "2signalCursorPosChange(int, int)" — vendor wrote them with spaces.
- channel connect = STATIC 4-arg form: QObject::connect(channel, SIGNAL,
  this, SLOT) (member 3-arg overload doesn't fit); disconnect = member
  form channel->disconnect(SIGNAL, this, SLOT).
- Bitfield toggles: gcc 4.1.2 ALWAYS emits RMW (srl/xori/andi/and/sll/or)
  for `field = !field` / `^= 1` / `1 - field` — vendor's bare word
  `xori 0x2000` in sysHide/sysShow is NOT producible from bitfield source
  → vendor used a word-level hack (union/cast). Ctor bitfield inits DO
  merge/match: 8 individual ANDs (one per field) identical vendor↔ours ✓.
- Parameter ABI cleanup (andi s0,a1,0xffff on ushort params) appears in
  both builds automatically ✓.