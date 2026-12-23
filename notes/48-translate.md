# 48 — translate (双向翻译, text translation both ways): reconstruction

An application with three choices: English to Chinese, Chinese to English, and
the translation of a text file. The vendor's program contains two translation engines. According to
its help page they are 译星 (Transtar) by 中国软件与技术服务股份有限公司 (CS&S), a commercial product.
**The engines are not in our repository and these notes do not describe them.**
`make ENGINEDIR=<dir>` builds the program with engine sources from elsewhere; the PC port is to
use another engine behind `transengine.h`. The engines' data is in the firmware, in
`$OPIEDIR/data/sxfy/dict/`.

Sources: `opie-vendor/noah-apps/translate/` (`make`, `make check`, `make fd F=<symbol>`).
- `mainwindow`: the start window; `translatemainwindow`: source and result text, the
  buttons 全 (file), 译 (translate), 清 (clear) and read aloud
- `myqfiledialog`: the direction of the file translation, the file browser, the
  progress window, the result (`MyTextbrowser`) and the saving
- `transextmsg`: the receiver of the dictionary query service (`-EXT`)
- `mytts`, `myskinbutton`, `formtextdefin`: TTS, picture buttons, texts
- `transengine.h`: the interface of the two engines

## The interface of the engines

`transengine.h`: `MulTranInit`, `MulTranStr`, `MulTranExit` (Chinese to English); `IniTTranstarEC`,
`TranEtoCTextFlow`, `FreeTTranstarEC` (English to Chinese). GBK text both ways, synchronous calls,
one text at a time. The buffer for `MulTranStr`'s result must have 0x500 bytes.

## The vendor binary

`mnt/ProgFS/QtPalmtop/bin/translate` (372,636 bytes), stripped of .symtab, gcc 4.1.2 objects only.

## Checks (2026-12-23)

- **`make check`** (built with engines): NEEDED, RPATH, imports and exports identical.
- **Data:** all objects have the vendor's initial contents (datacmp.py).
- **User interface:** all functions identical but 6 (115 lines), which were read. No difference in
  behaviour is known.

| function | lines | difference |
|---|---|---|
| `txtToRichTxt` | 2 | a string address |
| `MySkinButton::drawButton` | 4 | the order of two argument registers |
| `translatefileC2E` | 8 | the order of two byte stores |
| `translatefileE2C` | 26 | registers |
| `saveTranslateResult` | 28 | the order of the blocks that release strings |
| `MyFileTranslateDialog::perform` | 47 | the vendor binary has a second copy of the closing code; registers |

## Vendor behaviour (kept literally)

Verification: disassembly.

- **The sentence buffer** of the English file translation (`translatefileE2C`, 2048 bytes) has no limit:
  a longer text without a sentence end overwrites the stack.
- **GetDiskFreeSize** counts bytes in an `int`: with 2 GB free or more the result is wrong, and
  saving can fail for "no space". It also runs `cat /proc/jz/ssfdc`.
- **translatefile** does not check `fopen`.
- **An empty text** returns without freeing the English engine's buffers.
- The windows of `TransExtMsg` and of the file translation are never deleted.
- The slot `stopsound()` does not exist: a change of the text does not stop the TTS.

## VM run (2026-12-23)

Vendor binary, ours and the vendor binary again in the np1501 VM, same clicks. 65 frames each:
- an English sentence typed and translated, read aloud, cleared, direction changed
- a Chinese sentence typed with pinyin and translated
- an English file translated and saved, then again with "overwrite" yes and Escape
- a Chinese file translated and saved; a file over 5 KB refused
- the start window with the keys

Every frame of ours equals a vendor run, or differs by the blinking text cursor or the desktop's clock only.
The saved translations, the settings and the output are the same.

In a second run five frames show another number of repeats of a held key (Escape, arrows, Enter); two vendor runs differ from
each other in this way too.

Not exercised: whether the sound is right, the messages for a full disk or a file that cannot be read, `-EXT`.

## Open

- The names of the unexported functions, and of the types and members, are ours.
- `<qsound.h>` in `translatemainwindow.cpp` is a stand-in: the vendor's file had more declarations
  there, which ones is not known.
