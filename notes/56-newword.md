# 56 — newword (生词库, the word book): reconstruction

The user's saved words, in groups, for English and for Chinese. The dictionaries
add words with a dialog of their own (libDictQueryClient); newword shows and
edits the groups. The data is `$OPIEDIR/Settings/WordBook.bin`, read and
written by libDictEngine's `WB*` functions (format in `wordbook.c`).

Sources: `opie-vendor/noah-apps/newword/` (`make`, `make check`,
`make fd F=<mangled>`). One source file per vendor object.
- `wbentrywnd`: the first window, English or Chinese
- `wbmainwnd`: the groups; add, rename, delete, set or cancel the default group
- `wbaddwnd`: the name of a new or renamed group
- `wbwordlistwnd`: the words of a group with the marked word's entry
- `wbextmsg`: a receiver for a dictionary's message; its slot is empty
- `wblistbox`, `mylistbox`: list boxes that leave some keys to the window
- `wbworddetailwnd`: an entry window that nothing opens
- `wbglobal.h`: shared state, and the `WB*` functions `dictengine.h` does not declare

## Checks (2026-12-23)

- **All 156 functions identical** (strict comparison), exported and unexported.
- **`make check`:** NEEDED, RPATH, imports and exports identical.
- **Sections:** the vendor's addresses and sizes (.pdr, not loaded, is 32 bytes
  shorter). In .text `WBWordListWnd::GetButtonImage` and some compiler-made
  copies (thunks, destructors) are in another place, so addresses differ in
  the tables; no effect on behaviour. All 14 vtables have the same entries.
- g++ 14 accepts the sources for a 64-bit host (syntax check only), without
  pointer/integer warnings.

## Vendor behaviour (kept literally)

Verification: disassembly, and the VM where noted.

- **The default group is recognised by the start of its name:** the test compares only as many
  bytes as the default group's name has. With "alpha" as default, "alphabet"
  counts as the default group too (VM): opening it shows the words of "alpha", and
  renaming or deleting it renames or deletes "alpha" (deleting: from the code).
- **After a rename of the default group** its suffix is "(默认)" from the source;
  otherwise it is the translated "(Default)".
- **The first group** can be neither renamed nor deleted. A book without groups gets
  我的生词本 (VM). At most 50 groups.
- **The length check of a name is always true** (`"" != text || length < 10`); only
  the input line's limit of 10 characters counts.
- **Page Down on the last page** goes to the last 8 words, the mark keeps its row (VM).
- **Deleting a group's last word:** the code goes on with an empty word list and
  reads word 0 of a zero-sized block, unless the engine reports an error first.
- **Leaks:** windows, their private data and the parsers of `ParseFactory::Produce` are
  never deleted. A NULL parser crashes in `getWordFromDicts` (checked only in
  `getContentFromDicts`).
- **`-EXT`** only waits for messages and does nothing with them.
- `main` has no return if the word book can't be opened (0 in practice).
- An index beyond a dictionary's end shows uninitialised text (VM, by a wrong
  fixture; the engine does not report it).

## VM run (2026-12-23)

np1501 VM; the word book was written by a small program with the vendor's own
engine (4 English groups, one Chinese). Same input for vendor and ours, fresh files
each time.
- Two rounds of: the first window by keys and by touch, setting and cancelling the
  default, renaming to the same name, an empty name, browsing, deleting a word, opening
  a word in its dictionary. One round of: a 20-word group by pages and the scroll bar,
  adding a group, renaming it, deleting groups (also the default one), no word book.
- **The word book written is identical** in every pair, and so are output and exit codes.
- **Screens** (together with lsjl): 204 pairs, 191 equal. The others are timing: text
  cursor, busy sign, keyboard sliding in or out, a word already open in its dictionary, and in
  two pairs one column of pixels at the left edge left by the previous window
  (equal in the third pair).
- Not exercised: 50 groups, deleting a group's last word, `-EXT`.

## For a port

- **Files:** `$OPIEDIR/Settings/WordBook.bin` (read and written), `$OPIEDIR/data/` (dictionaries).
  `OPIEDIR` is read into the global `WB_opiepath` before `main`; unset it is a null string,
  and the paths start at `/`.
- **`char path[256]`** takes `$OPIEDIR/data/` unchecked: fails with a long host path.
- **File format:** group names are 32 bytes of GBK, words 6 bytes packed (dictionary 16 bit, index 32
  bit), little endian; independent of the pointer size.
- **Text:** the sources are UTF-8, the vendor's string literals GBK (`-fexec-charset=GBK`), and
  `main` sets GBK as the codec for `tr`. A UTF-8 build needs another codec there, but
  the group names in the file stay GBK.
- **Qt changes of the vendor:** Accel events delivered to `event()`, `qt_vendor_reserved` (marks a
  window that goes "back"), the title bar's own buttons (`SetCustomButtons`,
  `GetButtonImage`), and its repaint through `topData()->qwsManager`.
- **Pictures** come from `Dict_qembed_findData`, a file name below `$OPIEDIR`.
- **System calls:** none beyond files; words are opened over QCop (libDictQueryClient).
- **Vendor faults worth fixing on a host:** the comparison by the name's start (it can delete
  the wrong group), the empty word list, the NULL parser.
