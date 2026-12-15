#!/usr/bin/env python3
"""Compare the syscall traces of two qpe runs (ftrace text output).

Input: two files saved from /sys/kernel/tracing/trace in the noah-virt guest
(ftrace syscall events, string arguments decoded by the kernel). Only lines
of the given process name are kept; timestamps, CPU and PID fields are
stripped so that two boots of the same binary compare equal.

Usage: qpe-trace-compare.py <trace-a> <trace-b> [--comm qpe] [--skip-timing]
  --skip-timing  also drop calls whose count depends on wall-clock timing
                 (gettimeofday, select, poll, nanosleep, ipc, time32, fstat)

Exit status: 0 when the (filtered) sequences are identical, 1 otherwise.
"""
import argparse
import difflib
import re
import sys

TIMING = {
    "sys_gettimeofday", "sys_select", "sys_poll", "sys_nanosleep_time32",
    "sys_ipc", "sys_time32", "sys_newfstat", "sys_fstat64",
}
LINE = re.compile(r"^\s*(?P<comm>\S+)-(?P<pid>\d+)\s+\[\d+\]\s+\S+\s+[\d.]+:\s(?P<body>.*)$")


def load(path, comm, skip_timing):
    out = []
    with open(path, errors="replace") as f:
        for line in f:
            m = LINE.match(line.rstrip("\n"))
            if not m or m.group("comm") != comm:
                continue
            body = m.group("body")
            name = re.match(r"(sys_[A-Za-z0-9_]+)", body)
            if skip_timing and name and name.group(1) in TIMING:
                continue
            out.append(body)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("a")
    ap.add_argument("b")
    ap.add_argument("--comm", default="qpe")
    ap.add_argument("--skip-timing", action="store_true")
    ap.add_argument("--show", type=int, default=20, help="max differing blocks to print")
    args = ap.parse_args()

    va = load(args.a, args.comm, args.skip_timing)
    vb = load(args.b, args.comm, args.skip_timing)
    print("lines: %s=%d %s=%d" % (args.a, len(va), args.b, len(vb)))
    sm = difflib.SequenceMatcher(None, va, vb, autojunk=False)
    ops = [o for o in sm.get_opcodes() if o[0] != "equal"]
    if not ops:
        print("IDENTICAL (%d entries)" % len(va))
        return 0
    print("%d differing block(s)" % len(ops))
    for tag, i1, i2, j1, j2 in ops[: args.show]:
        print("  %s a[%d:%d] %s" % (tag, i1, i2, va[i1:i2][:3]))
        print("  %s b[%d:%d] %s" % (" " * len(tag), j1, j2, vb[j1:j2][:3]))
    return 1


if __name__ == "__main__":
    sys.exit(main())
