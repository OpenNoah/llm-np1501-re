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

## Methodology (the loop)
1. Vendor symbol list (nm -S -C) vs ours → V-ONLY/L-ONLY/SIZE-D buckets
2. Strings diff (.rodata objcopy → strings → comm) → vendor feature hints
3. Ghidra decomp dump for target fns → reconstruct source → rebuild →
   diff-fn/diff-so-funcs → iterate
4. Size-exact first (SIZE-D → 0 per fn), then byte-exact (layout, C.n uids,
   string addresses, DWARF surgery, mirror build paths)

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
