#!/usr/bin/env python3
"""Scenario test: QPE/System setBacklight(int) -3 then -1 (see scripts/qcop-harness).

Input: an ftrace dump of a run of SCN.SH (scripts/qcop-harness) on some qpe build.
Checks that the backlight-device syscalls (/dev/jz-pw opens and ioctls, with
arguments; pointer values normalised) equal the reference recorded from the
vendor qpe binary.

Usage: test_setbacklight.py <trace-file>   (exit 0 = pass, 1 = fail, 2 = bad input)
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
EXPECTED = os.path.join(HERE, "expected", "setbacklight-jz-pw.txt")
QPE = re.compile(r"^\s*qpe-\d+\s+\[\d+\]\s+\S+\s+[\d.]+:\s(.*)$")
PTR = re.compile(r"0x[0-9a-f]{6,}")


def signature(path):
    """Between the scn-begin/scn-end markers, the qpe backlight-device lines."""
    out, inside = [], False
    with open(path, errors="replace") as f:
        for line in f:
            if "MARK scn-begin" in line:
                inside = True
                continue
            if "MARK scn-end" in line:
                break
            if not inside:
                continue
            m = QPE.match(line.rstrip("\n"))
            if m and ("jz-pw" in m.group(1) or "sys_ioctl" in m.group(1)):
                out.append(PTR.sub("PTR", m.group(1)))
    return out


def main():
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    got = signature(sys.argv[1])
    if not got:
        print("FAIL: no qpe backlight-device events between the markers")
        return 2
    if "--record" in os.environ.get("TEST_MODE", ""):
        open(EXPECTED, "w").write("\n".join(got) + "\n")
        print("recorded %d lines" % len(got))
        return 0
    with open(EXPECTED) as f:
        want = [l.rstrip("\n") for l in f if l.strip()]
    if got == want:
        print("PASS: %d backlight-device events match the vendor reference" % len(got))
        return 0
    for i, (a, b) in enumerate(zip(want, got)):
        if a != b:
            print("FAIL at event %d:\n  want %s\n  got  %s" % (i, a, b))
            break
    else:
        print("FAIL: count differs: want %d got %d" % (len(want), len(got)))
    return 1


if __name__ == "__main__":
    sys.exit(main())
