# QCop scenario harness (noah-virt product VM, traced kernel)

Test-only tooling; nothing here ships with qpe.

- `qcopsend.cpp` — sends one QCop message from the guest (`qcopsend <channel> <message> [int]`).
  Build with the 4.1.2 MIPS toolchain against the vendor libqpe/libqte (see the notes, add108).
  Run in the guest with `LD_PRELOAD=/opt/qt-2.3.10/lib/libfreetype.so.6`,
  `QTDIR/OPIEDIR/QPEDIR` and `LD_LIBRARY_PATH` set as in the runOpie prelude.
- `SCN.SH` — guest-side scenario: re-enables syscall tracing, marks the trace, sends the
  messages, marks again, saves the trace to the UsrDisk.
- `run-scn.sh <tag>` — host-side: boot the copy VM (kept overlay), run SCN.SH, stop, copy the trace out.
  Paths point at the workspace copies (vm/virt); adjust for another checkout.
- Compare two windows with `../qpe-trace-compare.py` (after address normalisation; see add108).
