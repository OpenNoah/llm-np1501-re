# Vendor IME architecture (np1500/1501 + NP1000 lineage)

Sources: np1501 libqte binary RE (re/libqte-ime.c dumps, .rodata strings,
symbol lists) + xLab vendor headers (06-opie.md). Headers = earlier device
(NP1000, 2007) — architecture/naming authoritative-informed, exact source
NOT. Binary = ground truth for np1500/1501.

## Big picture
Qtopia-style **input-method plugin system** (QLibrary-loaded widgets) glued
into Qt/Embedded via **QCop channels**:
- Plugin side (opie/qpe apps, NP1000 headers): InputMethod struct
  (library/widget/libName/newIM/interface union, id() ushort, caption()
  vendor-added), InputMethodInterface impls = KeyBD classes:
  EngKeyBDImpl (English keyboard), PinYinKeyBD (pinyin), handwriting, ...
  `enum InputClass {ENGLISHKEY, SYMBOLKEY, PINYINMETHOD, NUMKEY, HANDWRITING}`
  (NP1000OpiePublic.h) + SetInputMethods::SelectInputMethod(int).
- Widget side (vendor libqte patches — RECONSTRUCTION TARGET):
  QLineEdit/QMultiLineEdit register with QCopChannel("QPE/QLineEdit" /
  "QPE/QMultiLineEdit"), expose qcopReceive slot, announce cursor-position
  changes, and report/receive IME state on **QPE/IME** channel.
- IME daemon side (qpe/opie app): listens on QPE/IME, drives the plugin
  widgets, sends setInputMethods(unsigned short) etc.

## Widget-side protocol (decoded from np1501 libqte)
QCop messages observed as strings in libqte .rodata:
- channels: "QPE/QLineEdit", "QPE/QMultiLineEdit", "QPE/IME"
- signal: "2received(const QCString&,const QByteArray&)" (QCopChannel::
  received) → slot "1qcopReceive(const QCString&,const QByteArray&)"
- "setInputMethods(unsigned short)" — QPE/IME message with QDataStream'd
  short (vendor QLineEdit member @0xc2)
- "…short)" fragment @0x4dbef8 — second QPE/IME send (member @0xc4) —
  likely "setDefInputMethods(unsigned short)" or similar (QMultiLineEdit
  has setDefInputMethods(ushort,ushort) symbol!)
- "…InputMethod()" @0x4dbe54 — 2-arg send in readonly/no-IME branch
  (likely "setInputMethodsEnabled(bool)"-family or "clearInputMethod()")
- slots/signals added: chooseIME(), charFeedback(QString),
  slotCursorPosChange()/slotCursorPosChange(int,int),
  cursorPosChanged(int,int), signalCursorPosChange()/
  signalCursorPosChange(int,int), hideInputMethod(),
  hideInputMethodFocusOut() (QWidget +2 PMFs; QLineEdit +4; QMultiLineEdit +3)
- debug strings: "---QLineEdit/QMultiLineEdit: def IMS=0x%4x, def IM=0x%4x"
- statics: bChooseIME (.bss, one per widget TU), channel pointers (.bss),
  QCopChannel* static @data+0x4aa4, gate flag @data+0x4a91

## QLineEdit::focusInEvent (vendor 1352B vs ours 220B) — decoded shape
```
d->pmDirty = TRUE;  cursorOn = FALSE;  blinkOn();
if (reason()==Tab) selectAll();
d->pmDirty = TRUE;  repaint(...rect form...);
if (!isReadOnly() && memberC6) {
    if (reason() != 2 || staticFlag@0x4a91 == 0) {
        if (!qcopChannel@0x4aa4) qcopChannel = new QCopChannel("QPE/QLineEdit");
        qcopChannel->disconnect(SIGNAL(received(...)), this, SLOT(qcopReceive(...)));
        qcopChannel->connect(SIGNAL(received(...)), this, SLOT(qcopReceive(...)));
        QGArray arr; QDataStream ds(&arr, IO_WriteOnly); ds << (short)memberC2;
        QCopChannel::send("QPE/IME", "setInputMethods(unsigned short)", arr);
        QGArray arr2; QDataStream ds2(&arr2, IO_WriteOnly); ds2 << (short)memberC4;
        QCopChannel::send("QPE/IME", <string@0x4dbef8>, arr2);
        cleanup (QGArray/QDataStream dtors);
    }
} else {
    QCopChannel::send("QPE/IME", <string@0x4dbe54>);   // 2-arg form
}
```
QMultiLineEdit::focusInEvent (vendor 1216 vs ours 172): same pattern with
(int,int) cursor-position variants + def IMS/IM debug print.

## QWSServer-side (vendor-only symbols)
- QWSServer::sendIMEvent(IMState, QString const&, int, int) @0x1fdd84 —
  IMState = vendor enum (find in qwindowconstructor.h/qwsserver decls)
- QWSServer::updateClientCursorPos() @0x1ff274
- QWSInputMethod class: mouseHandler(int,int), setMicroFocus(int,int),
  reset(), ctor/dtor @0x1f07xx — vendor Q_OBJECT class (fwd-declared in
  2020 tree's qwindowsystem_qws.cpp — the decl was REAL)
- QWSDisplay::sendIMMouseEvent(int,bool) @0x1b5960

## RE plan (IME group)
1. Headers first: qlineedit.h/qmultiedit.h/qwidget.h/qwindowconstructor.h
   additions (members @0xb8/0xc2/0xc4/0xc6 QLineEdit; slots/signals;
   IMState enum; QWSInputMethod class) — derive from vendor symbol lists +
   PMF counts (QLineEdit 15, QMultiLineEdit 27, QWidget 39) + dumps
2. Implementations from re/libqte-ime.c dumps (33 fns) + follow-up Ghidra
   runs for hideInputMethod*/chooseIME/charFeedback locations (not yet
   found as symbols — may be inline/signal-only or named differently)
3. A/B iterate per function (diff-fn.py)
C.n uid shifts in allmoc.o will converge once headers match exactly
(vendor headers carry ~24 extra DECLs total across qt.h graph — some are
these IME slots).
