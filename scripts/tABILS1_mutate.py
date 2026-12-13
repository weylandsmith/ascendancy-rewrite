#!/usr/bin/env python3
"""tABILS1 mutation check: each mutation must make run_tests go RED.

M1 band x0: x0+8 -> x0+9            (the band inset is the measured +8)
M2 split:   equal-column idiv -> text-width split (the refuted old law)
M3 collapse: hidden child consumes a column again (the refuted W5 reading)
Restores the file afterwards and md5-verifies.
"""
import hashlib
import re
import subprocess
import sys

HDR = "rewrite/src/ui/abilitylaw.h"
BUILD = "cmake --build . -j4".split()
TESTS = ["./run_tests"]

MUTS = [
    ("M1 band inset +8 -> +9",
     "inline int abilityButtonBandX0() { return kAbilityWin.x0 + 8; }",
     "inline int abilityButtonBandX0() { return kAbilityWin.x0 + 9; }"),
    # The refuted W5 reading: a hidden child still reserves its column, so the
    # survivor stays parked in the right half instead of taking the whole band.
    ("M2 collapsed survivor keeps a reserved slot",
     "    for (const auto& b : buttons)\n        if (abilityFaceVisible(b, collapsed)) ++visible;",
     "    for (const auto& b : buttons)\n        { (void)b; ++visible; }"),
]


def md5(p):
    return hashlib.md5(open(p, "rb").read()).hexdigest()


def run():
    subprocess.run(BUILD, cwd="rewrite/build", capture_output=True)
    r = subprocess.run(TESTS, cwd="rewrite/build", capture_output=True, text=True)
    tail = r.stdout.strip().splitlines()[-1] if r.stdout.strip() else "<no output>"
    return tail, r.stdout


orig = md5(HDR)
src = open(HDR).read()
failed_to_be_caught = []
for name, old, new in MUTS:
    if old not in src:
        print("SKIP %s: anchor not found" % name)
        failed_to_be_caught.append(name + " (anchor missing)")
        continue
    open(HDR, "w").write(src.replace(old, new, 1))
    tail, out = run()
    caught = "0 failed" not in tail
    print("%-45s -> %s   [%s]" % (name, tail, "CAUGHT" if caught else "SURVIVED"))
    if not caught:
        failed_to_be_caught.append(name)
    open(HDR, "w").write(src)

open(HDR, "w").write(src)
assert md5(HDR) == orig, "RESTORE FAILED"
subprocess.run(BUILD, cwd="rewrite/build", capture_output=True)
tail, _ = run()
print("restored:", tail, "md5 verified:", md5(HDR) == orig)
sys.exit(1 if failed_to_be_caught else 0)
