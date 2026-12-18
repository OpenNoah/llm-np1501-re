# RE tooling & methodology

## Ghidra setup
- Ghidra 12.2 headless (/opt/ghidra_12.2_PUBLIC) + pyghidra 3.2.0 (pip --user).
- Project: np1501/ghidra-work (libqte.so.2.3.10 imported; gitignored).
- scripts/ghidra-query.py: modes prog|decomp|xrefs; usage
  `python3 scripts/ghidra-query.py decomp 'REGEX' out.c` (matches Ghidra
  function names, substring regex; batches ~30 fns in minutes; run batches
  SEQUENTIALLY in one background shell — project lock).
- Existing dumps (re/): libqte-QNP1000T.c (12), libqte-clipboard.c (32),
  libqte-vendor-statics.c, libqte-vendor-funcs.c (3), libqte-ft-users.c,
  libqte-keyboard.c (87), libqte-mouse.c (108), libqte-mousepriv.c (12),
  libqte-ime.c (33), symmap-detail.txt (round baseline).

## ELF address facts (CRITICAL — burned into multiple tools already)
- **Ghidra image base = nm/vaddr + 0x10000** (Ghidra addresses are +0x10000).
- Section mapping in vendor+our libqte: .text/.rodata offset==vaddr;
  **.data.rel.ro/.data/.got/.bss: vaddr = file offset + 0x40000**.
- .got slots are PRE-FILLED at link time with 64KB-aligned segment bases
  (e.g. slot 0x5386a0 = 0x4d0000 = .rodata string base; 0x53867c = 0x540000
  data base; 0x538684 = 0x530000 data.rel.ro; 0x538688 = 0x520000;
  0x53868c = 0x460000; 0x538690 = 0x4e0000; 0x5386dc = 0x1c0000 TEXT base).
  Code computes local-function addresses as slotValue ± offset
  (e.g. cleanupClipboardData = 0x1c0000 − 0x31cc ✓). Imported functions
  (signal, read, open...) resolve to PLT stubs.
- Ghidra pseudo-C gotchas: operator precedence misreads (divide-then-sub
  printed as /(s−x)); dropped `this` (param_1 = this in thiscall fns with
  unused event arg); delay-slot instructions attributed to wrong line;
  register naming arbitrary (s7/s8 swaps = noise). ALWAYS cross-check
  structurally-significant conclusions against raw objdump.

## Scripts (np1501/scripts/)
- qt-iterate.sh TAG — rebuild src (QTDIR=$PWD, PATH=prebuilt bin first),
  link check (NEEDED order), run compare+map+sections, write
  re/reports/round-TAG-*
- qt-iterate-mt.sh TAG [--build] — same for the MT tree
  (qt-2.3.10-mt vs ProgFS libqte-mt.so.2.3.10); --build runs the thread
  make pass (QT_THREAD_SUFFIX=-mt + QT_CXX_MT/QT_LFLAGS_MT/QT_C_MT from
  04-qt-build-config.md); reports round-TAG-mt-*. NOTE: map-symbols
  writes symmap-detail.txt to CWD → script cds into re/reports first
  (root symmap-detail.txt stays the non-MT snapshot).
- compare-symbols.py V.so L.so — symtab name→size diff (V-ONLY/L-ONLY/
  SIZE-D; delta column = ours − vendor; negative = vendor bigger)
- map-symbols.py V.so L.so QT_SRC — per-source-file buckets (uses our .o
  files for symbol→TU attribution)
- compare-sections.py, find-strings.py, resolve-got-calls.py
- diff-so-funcs.py V.so L.so [--sample N --sym RE] — SAME-SIZE functions
  only; normalizes gp-offsets→absolute (GOT-resolved), branch targets→
  function-relative
- diff-fn.py V.so L.so 'RE' [--ctx N --dump] — ANY-size single-function
  normalized difflib diff; --dump writes /tmp/opencode/dump-*.txt
  KNOWN ISSUE: idx values carry constant +2 offset vs true insn index
  (objdump parse); consistent across V/L so comparisons valid.
  gp[0x...] unresolved-slot noise when layouts differ.
- ghidra-query.py (above)

## .MIPS.stubs resolver SOLVED (round ime38-43, 2026-12-11) — callcmp2.py
Vendor libqte's 173 .MIPS.stubs entries are NOT ordinary PLT stubs. Each
16-byte stub:
    lw  t9,[gp-32752]     ; = [PLTGOT[0]] — filled at load time
    move t7,ra
    jalr t9
    li  t8,<dynsym-index> ; delay slot = .dynsym index of the target
PLTGOT[0] stays 0 in the file (no reloc); the device's loader resolves by
INDEX at call time (Ingenic loader convention). OUR builds have the
identical structure (174 stubs, same slot) — standard toolchain behavior.
→ Stub target = dynsym[li t8 imm]. Decode tables:
  /tmp/opencode/dynnames.json     (non-MT lib, 12393 entries)
  /tmp/opencode/dynnames-mt.json  (MT lib, 12495 entries)
  /tmp/opencode/stubmap.json      (stub vaddr → dynsym index)
**scripts/callcmp2.py** (in np1501/scripts? no — /tmp/opencode; copy kept
in re/ history): vendor-vs-ours call-multiset diff. Vendor side: walk
full disasm, pair `lw t9,imm(gp)` → `jalr t9`, resolve slot value:
stub-range → dynsym name; else exact nm symbol. Ours side: R_MIPS_CALL16
relocs (objdump WITHOUT -j .text — COMDAT/W symbols live in .text.*
sections; label-scan for ranges). This vindicated all earlier
"count-matched" stub attributions and gave exact call deltas.

### GOT16+LO16 local calls (second call form)
Local (same-.so) statics called via `lw t9,[slot]; addiu t9,t9,off; jalr`
(slot holds a 64KB-segment base, e.g. 0x160000/0x360000/0x370000 in
non-MT; raw hex in callcmp2 output = these). Examples: tabStopDist
(qmultilineedit), XUnionRectWithRegion (qregion_qws ×3), and the MT-lib
operator-new sites. Both binaries use the form — semantically matched.

### MT lib address facts (libqte-mt.so.2.3.10)
gp = **0x544F90** (non-MT: 0x540660); PLTGOT/.got = 0x53cfa0;
.MIPS.stubs = 0x465e10..0x466a80; .rodata 0x466ae0 (vaddr==off);
.data.rel.ro/.data vaddr = off+0x40000. Stub imm is the SAME -32752
(→ PLTGOT[0]). dynsym names via readelf -s '.dynsym' block parse.

## Methodology (the loop)
1. Vendor symbol list (nm -S -C) vs ours → V-ONLY/L-ONLY/SIZE-D buckets
2. Strings diff (.rodata objcopy → strings → comm) → vendor feature hints
3. Ghidra decomp dump for target fns → reconstruct source → rebuild →
   diff-fn/diff-so-funcs → iterate
4. Size-exact first (SIZE-D → 0 per fn), then byte-exact (layout, C.n uids,
   string addresses, DWARF surgery, mirror build paths)

### Triage shortcuts that worked (ime38-45)
- **jalrscan2.py** (/tmp/opencode): SIZE-D list × jalr-count compare
  (vendor .so exact range vs our .o label-scoped full disasm) — a jalr
  count mismatch is the strongest semantic marker; equal counts + size
  delta ⇒ codegen (park). COMDAT-safe.
- **callcmp2.py** call-multiset diff (above) — catches dup-site deltas
  (e.g. fillQueue repaintArea... drawPixmap 2v1 = paintCell arrow removal).
- Normalized sequence diff: /tmp/opencode/normalize.py + difflib with
  branch operands stripped (targets differ legitimately; gp prologue
  differs .o-vs-.so). Mnemonic-multiset diff first (cheap), then
  operand-level sequence diff to localize.
- **Replica compile** (/tmp/opencode/replica): when disasm looks
  semantically impossible (e.g. "i+=2 skipped"), extract the function
  skeleton into a standalone .cpp, compile with the SAME toolchain+flags,
  and inspect. Found: `addiu s0,s0,2` was in the beqz DELAY SLOT (both
  paths execute it) — no bug. Also: make external (non-inlinable) stubs
  or the frontend deletes the whole body (empty inline op() case).
- Delay slots cut both ways: branch-adjacent instructions execute on BOTH
  paths; never read a "sunk increment" as conditional.

### More bash/objdump traps (ime38-45)
- awk range dumps of vendor-full-disasm.txt: END pattern must be an
  EXISTING instruction address (use end−4); a non-matching end pattern
  silently dumps the whole file (histogram totals explode).
- `objdump --start/--stop-address` on the vendor .so works, but ranges
  spanning the function's real end include the NEXT function — always
  bound by nm sizes.
- Our .o: disassemble WITHOUT `-j .text` for COMDAT symbols (each W
  symbol is its own .text.* section starting at 0).
- vendor .so objdump lines have no relocations — resolve via GOT slot
  file values (+ stub decode), never via `grep R_MIPS`.
- ghidra-query.py decomp regex matches Ghidra's DEMANGLED names —
  use distinctive substrings ('setExtensionType' worked, full mangled
  pattern silently matched nothing; 'QWSServer::sendMouseEvent' matched
  sendMouseEventUnfiltered first — check the `====` header line).
- readelf (this old binutils) lacks --dyn-syms; parse `readelf -s -W`
  and split on the "Symbol table '.dynsym'" header.

## C.<uid> symbol artifact (RESOLVED as noise)
GCC names function-local statics C.<DECL_UID> (moc staticMetaObject() PMF
storage: 8B {fn,adj} in .data.rel.ro on MIPS32 = PMF; also inline-.moc
statics). Vendor 583 / ours 573 such syms; ~94/97 shared fns differ by
CONSTANT uid shifts (Δ accumulating 0→1→2→3→7→14→17→24 through allmoc.o)
= vendor headers carry ~24 more DECLs (IME slots etc.). NOT extra code —
pure numbering. Converges automatically as vendor header edits are
reconstructed. Pair by (function key, rank) not by name.

## Bash traps hit (don't repeat)
- `pkill -f` patterns self-match the invoking shell
- `set -o pipefail` + `| head` = SIGPIPE 141 false failures
- `func || handler` disables set -e inside func (stage() fixed w/ subshell)
- grep -E doesn't support \x/\b/\s escapes (use LC_ALL=C [ -~] ranges)
- nm output: names contiguous (`...E5C.448` — no space before C.n); use
  python regex on split fields, not grep ' C\.'

## Tool limits found by the 2026-12-15 audit (see ../audit/README.md)

- **cmp-callseq.py ignores `jr t9` tail calls.** It records `jalr t9`/`jal` only, so a function that
  differs only in its tail call is reported identical. In rmanager, at least 7 "identical"
  functions differ.
- **Callee-multiset checks do not see arguments.** They cannot tell which member, field or
  constant is passed. libnmturnon gotoPlayCarton passed round 4 with two wrong AppLnk fields
  (exec vs name, isValid vs exec). Use a full-immediate comparison (resolve GOT slots and local
  string/data addresses, keep all immediates) before calling a function "confirmed".
- **vt.py compares equal-size functions only.** It missed 6 wrong virtual calls in libnm. Compare
  per-function multisets of virtual-call offsets across all functions.
- **The earlier callee sweeps covered size-diff functions only.** These are the libqte "ZERO
  semantic call deltas" (note 05/README) and the libqpe 27n "0 hidden real diffs" (note 06). A
  full sweep over all common functions found 18 libqte and 33 libqpe functions with differing
  callees. Most are duplication or ordering, but some are real: NMQMainWindow::event,
  printf/puts vs qDebug, and `QIconSet::pixmap(Size,Mode)`.
- **compare-symbols.py** silently reports "vendor-only: 0" for a missing or stripped input (vendor
  libqpe is stripped, so use the dynsym tool). It and diff-fn.py hardcode
  `/opt/mipsel-linux-16.2.0-…/bin/`, which is a different toolchain from mipseltools-gcc412-lnx26.
- **opie-compare.py writes into the repo** (`np1501/re/opie/cmp-*.txt`).
- **diff-fn-sem.py** uses a CWD-relative script path, so run it from the workspace root.
- **libsciparser run-diff.sh** `cd`s first, so a relative cases path reads nothing on both sides
  and prints "IDENTICAL (0 lines)". Always pass an absolute path.
- **librecorder norm-strace.sh** strips return values. qemu-user has no /dev/dsp or /dev/mixer, so
  device paths are never exercised.
- **Shape numbers must name the classifier.** cmp-dynfuncs `--disasm` and `--shape` give very
  different counts: rmanager 87 vs 162 identical, libnm 190 vs 263.

## Traps found by the 2026-12-18 VLE audit (see ../audit/README.md)

- **A 0 in a .got slot does not make the slot dead.** Entries at index ≥ `DT_MIPS_LOCAL_GOTNO`
  are GLOBAL entries for `dynsym[DT_MIPS_GOTSYM + idx − LOCAL_GOTNO]` (VLE: 13 + idx − 101,
  i.e. sym = idx − 88). ld.so fills them at load time **without relocation records**. A 0 file
  value only means "UND symbol with no lazy stub": imported data (`Qt::black`, `qApp`,
  `QString::null`, `QApplication::main_widget`) and functions called without a stub
  (`QDialog::hide`, `QGList::clear`, `QWidget::showMaximized`). Check this index arithmetic before
  you call any path "dead", "unresolvable" or "would trap". VLE §38gq/8gBM and §9c got it wrong;
  Annotation scripts must map global slots through the dynsym, not the file word.
- **va − 0x440000 is only valid up to the end of .got (VLE 0x6479FC).** .bss is NOBITS from
  0x647A00. Reading "file words" for .bss addresses returns unrelated trailing file bytes (the
  bmp_* "garbage" of 8gBD).
- **FPU convert opcodes**: `46802021` is `cvt.d.w` (fmt 20 = W, int→double); `cvt.d.s` is
  `460000a1`-style (fmt 16). An `lwc1` followed by `cvt.d.w` reads an **int** through the FPU. It
  is not a float field.
- **`make check` in noah-libs/noah-apps needs `VENDOR=<vendor file>`.** The defaults
  (`VENDOR ?= libnm.so.1.vendor`, `rmanager.vendor`, …) do not exist, so readelf fails and
  the diff reports every NEEDED line as ours-only. Pass the fullrootfs path, e.g.
  `make check VENDOR=$FR/mnt/ProgFS/QtPalmtop/lib/libnm.so.1.0.0`.
- **Per-function identity check**: `fdiff.sh VENDOR_ELF OUR_ELF SYMBOL` (an uncommitted scratch
  wrapper around the dis2.py annotator) diffs one function's instructions with
  GOT slots resolved to symbol names, branch targets made relative and string addresses
  masked. "IDENTICAL (normalised)" is the strongest static verdict used for the 2026-12-18
  libnm/rmanager reconstructions.
- **Walker-relative offsets**: when a loop walks `v1 = base + 8`, the `lw/lwc1 N(v1)` offsets are
  relative to the walker, not the record. findObject 8gD mixed the two. Also note that
  `int* w; w += 312` steps 1248 bytes: write byte strides as `w = (int*)((char*)w + 312)`.

## String/call sweep and MIPS executable exports (2026-12-18)

Tools, now in `../scripts/` (they ran from a scratch directory before):
- `mipsdis.py ELF SYMBOL|ADDR [STOP]`: annotated objdump (GOT slots named, .rodata strings
  shown). gp is taken from each function's own `lui gp` prologue, so whole-.text ranges work.
  An unknown symbol is an error. Set `OBJDUMP` if the toolchain's objdump is not on PATH.
- `fdiff.sh VENDOR OURS SYMBOL`: normalised per-function diff. It **used to print "IDENTICAL"
  for a symbol missing from both ELFs** (an empty diff); it now exits 3 with "MISSING symbol".
  Earlier tables built from `comm -12` symbol lists were not affected.
- `strsweep.py [--multiset] VENDOR OURS`: per exported function, the set (or multiset) of
  string literals and GOT calls. Size-identical checks missed real bugs this caught (libqpe
  `bbd0b9c79`, libscical/libsciparser `5abf41470`/`4854be225`, bin/qpe `8800b6ed0`, rmanager
  `74526fc8e`). Known noise:
  - empty and fragment strings are pointer coincidences;
  - SIGNAL/SLOT differences are whitespace only;
  - a vendor `/home/<x>/qt-2.3.10/` `__FILE__` is shown as `QTDIR/`. Ours is the relative
    include path, so qvaluelist.h assert strings always differ.
- `sigfix.py VENDOR [--apply] SRC...`: rewrites SIGNAL()/SLOT() arguments to the vendor's
  spelling. It reports ambiguous matches (resolve them per function with `mipsdis.py`).

What the call sets reveal (each seen at least once this round):
- `QString(const char*)` vs `fromLatin1`: `QString("x")` vs `"x" + s` / `s + "x"`.
- `operator=(const char*)` / `makeSharedNull`: a local declared outside a loop and assigned
  inside (`s = buf`).
- a virtual call through a vtable instead of a direct one: the call went through an inline
  wrapper (`ts.atEnd()` → `dev->atEnd()`).
- `memset` in ours only: `char buf[N] = ""` (memset call) vs `= { 0 }` (inline stores).
- a call to a static helper in ours only: the vendor inlined it (`static inline`).

MIPS executable `.dynsym` (rmanager, 2026-12-18). Without `-rdynamic` an executable exports:
1. every global symbol that has a GOT entry (called or loaded through the GOT); and
2. every symbol it defines that a linked shared library **also defines** (it interposes the
   library's copy). These sit before `MIPS_GOTSYM` in .dynsym.
So an uncalled function is not exported unless a library defines it too: vendor rmanager
exports the dead `NMFileView::copyFile` only because libnmui.so has one. With `-rdynamic`
everything is exported, which is wrong for rmanager. The vendor VLE exports more than ours
even with `-rdynamic`, which is still unexplained.

Implicit destructors: an out-of-line destructor emits D0, D1 and **D2**. An implicit or inline
one emits only what is used (D1/D0, no D2 unless a derived class needs it), placed near the
TU's moc/COMDAT code. A vendor class with D1/D0 but no D2 (named or unnamed) therefore had no
user-written destructor (rmanager NMFileView/NMResultView/NMFileItem/NMResultItem).

False reference hits: searching the file for a function's address finds its `.pdr`
(procedure descriptor) entry. That is not a caller; check which section the hit is in.

## Reference-sequence comparison (2026-12-18)

- `scripts/refdiff.sh VENDOR OURS SYM` diffs the ordered GOT and string references of
  one function; `-m` compares them as a multiset. A multiset difference is a real source
  difference (or QMap/QValueList inlining). An order-only difference is block layout or
  statement/temporary order; check the destructor positions before calling it layout.
- `scripts/vtdump.py ELF _ZTV...` prints vtable slots through the relocations. Diffing
  Launcher's vtable found the ServerInterface slot-order bug that per-function fdiff only
  showed as two "lw t9,N(v0)" lines.
- fdiff.sh now exits 4 when mipsel-linux-objdump is not on PATH (it used to report
  every function as different).
- Python file edits: a latin-1 decode turns UTF-8 byte 0x85 into NEL, which
  `str.splitlines()` treats as a line break. Edit UTF-8 sources as bytes or UTF-8, and
  write to a temporary name first (open(..., 'w') truncates before an encode error).

## Immediate-argument comparison and the mipsdis gp fix (2026-12-18)

- `scripts/refdiff.sh -i VENDOR OURS SYM` compares the multiset of immediate argument
  loads (`li aN,imm`, `move aN,zero`, `addiu aN,zero,imm`). It catches literal
  arguments that the reference multiset cannot see: an enum (Config::File 0 vs
  Config::User 1), a default value, an alignment flag, a geometry, a `new` size.
- Noise to ignore: `new` sizes 12/24 from QValueList/QMap inlining, constants that the
  compiler kept in a saved register (an inline strcmp loop, a loop counter), and
  `qt_check_pointer` line numbers (__LINE__).
- Worth reading: a `li a0,N` before `operator new` whose N differs from ours. If the
  class lives in a vendor library, our allocation is the wrong size for the library's
  constructor (bin/qpe allocated 168 bytes for the 184-byte libnm NMMessageDialog).
- `mipsdis.py` used to hard-code the vendor VLE's gp (0x64c6e0) for any path
  containing "VLE", our own build included (gp 0x51cc10). Every GOT name in our VLE
  was wrong, so VLE fdiff/refdiff results before this fix overstated the differences;
  no false IDENTICAL was possible. Executables now use the canonical gp from
  `readelf -A`.
- Qt 2 trap: the digit in "2released ()" / "1close()" is the SIGNAL()/SLOT() member
  code, not a string-table artefact. QObject::connect, QTimer::singleShot and
  QAccel::connectItem reject a member string without it.

## Virtual-call comparison (2026-12-18)

- `scripts/refdiff.sh -v VENDOR OURS SYM` compares the multiset of vtable offsets a
  function calls through: `lw R,N(base)` where base was last written by `lw base,0(x)`
  (a vptr load; linear scan) and R is the target of a `jalr` or of `move t9,R` (a slot
  held in a saved register across argument setup). The GOT multiset cannot see these.
- vtdump.py numbers entries from the vtable symbol, which starts with offset-to-top and
  the typeinfo pointer: `vptr+N` is dump entry `N+8`. Two of our comments had read
  `+176` as entry 176 (sysShow) instead of entry 184 (showMaximized).
- Noise: an occasional single-offset hit where the vptr load and the slot load are split
  across blocks (NMFileView::rename +32, NMResultView::del +0); confirm with `-m`.
- A secondary base's overrides land in the primary vtable in declaration order; a
  reordered declaration shows up as a pair of swapped offsets in every caller.
