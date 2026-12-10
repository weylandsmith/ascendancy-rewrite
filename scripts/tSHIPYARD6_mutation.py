#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSHIPYARD-6 pin mutation check: does each pin actually BITE?

Mutates ONE law in rewrite/src/ui/shipdesign.h at a time, rebuilds, runs the
suite, and reports CAUGHT / SURVIVED. A pin set that survives its mutations is
not a pin set.

PITFALL MEASURED WHILE WRITING THIS (2026-12-09): a SHORT pattern such as
"240, 410}" also occurs inside the explanatory COMMENT above the table, so
replace(...,1) edited the COMMENT, changed no behaviour, and reported a FALSE
"SURVIVED" for a pin that in fact fails cleanly. Every pattern below is the
FULL declaration/statement and the script asserts EXACTLY ONE hit before
mutating — never let a mutation target land on a comment.
"""
import subprocess
import sys

ROOT = "/home/hrethric/projects/ascendancy"
HDR = "rewrite/src/ui/shipdesign.h"

MUTS = [
    ("hull-cost 410->400",
     'kHullBuildCost[kHullClassCount] = {70, 170, 240, 410};',
     'kHullBuildCost[kHullClassCount] = {70, 170, 240, 400};'),
    ("suffix always plural",
     'days == 1 ? " Day)" : " Days)"',
     'days == 1 ? " Days)" : " Days)"'),
    ("module sum dropped",
     "for (int c : moduleCost) sum += c;",
     "for (int c : moduleCost) sum += 0;"),
    ("0xffff sentinel returns text",
     "if (days < 0) return std::string();",
     'if (days < 0) return " (0 Days)";'),
]


def sh(cmd):
    return subprocess.run(cmd, shell=True, cwd=ROOT, capture_output=True,
                          text=True)


def main():
    orig = open(f"{ROOT}/{HDR}").read()
    results = []
    try:
        for name, a, b in MUTS:
            n = orig.count(a)
            if n != 1:
                results.append((name, f"BAD-PATTERN ({n} hits)"))
                continue
            open(f"{ROOT}/{HDR}", "w").write(orig.replace(a, b, 1))
            build = sh("cmake --build rewrite/build --target run_tests -j8")
            if build.returncode != 0:
                results.append((name, "CAUGHT(build)"))
                continue
            run = sh("./rewrite/build/run_tests")
            fails = [l for l in run.stdout.splitlines() if "FAIL" in l]
            results.append((name, f"CAUGHT ({len(fails)} failing)"
                            if fails else "SURVIVED"))
    finally:
        open(f"{ROOT}/{HDR}", "w").write(orig)
        sh("cmake --build rewrite/build --target run_tests -j8")
    for name, res in results:
        print(f"{name:34s} {res}")
    tail = sh("./rewrite/build/run_tests").stdout.strip().splitlines()[-1:]
    print("restored:", tail[0] if tail else "NO OUTPUT")
    return 1 if any("SURVIVED" in r or "BAD-PATTERN" in r for _, r in results) else 0


if __name__ == "__main__":
    sys.exit(main())
