#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tABILEVENT mutation proof.

Proves the D44-item-2 pins actually bind the DEFERRED completion law:
mutate campaign.cpp back toward the old inline-completion shape (or break the
notice leg) and require run_tests to FAIL. md5-verified restore after each.

M1 INLINE COMPLETION RESTORED: the fire site sets owned+seen again (the pre-
   tABILEVENT shape) -> tres23 deferral pin must fail (no notice next tick).
M2 PROGRESS WRITE DROPPED: the body no longer fills the accumulator -> the
   row never completes from the ability.
M3 TARGET CLEARED AT THE FIRE SITE (0x46c67 hoisted into the body) -> the
   tick can no longer complete it.
M4 NOTICE LEG DROPPED from researchPhase (topic-0 post removed) -> the D44
   defect returns.
"""
import hashlib
import re
import subprocess
import sys

SRC = "/home/hrethric/projects/ascendancy/rewrite/src/game/campaign.cpp"
BUILD = "/home/hrethric/projects/ascendancy/rewrite/build"
ORIG = open(SRC, "rb").read()
ORIG_MD5 = hashlib.md5(ORIG).hexdigest()

BODY_BLOCK = """                const int t = queuedTech[o];
                if (t >= 0) techProgress[o] = tree_->all()[t].runtimeCost();
"""
BODY_M1 = """                const int t = queuedTech[o];
                if (t >= 0) { techProgress[o] = tree_->all()[t].runtimeCost();
                    ownedTech[o][t] = true; seenTech[o][t] = true; }
"""
BODY_M2 = """                const int t = queuedTech[o];
"""
BODY_M3 = """                const int t = queuedTech[o];
                if (t >= 0) { techProgress[o] = tree_->all()[t].runtimeCost();
                    queuedTech[o] = -1; }
"""
NOTICE_BLOCK = """            if (o == static_cast<size_t>(kPlayer)) {
                events_.push_back({turn_,
                    std::string("player Science Report: Our researchers have") +
                        " discovered " + tq.name + ".",
                    -1, 0});"""
NOTICE_M4 = """            if (false) {
                events_.push_back({turn_,
                    std::string("player Science Report: Our researchers have") +
                        " discovered " + tq.name + ".",
                    -1, 0});"""

MUTANTS = [
    ("M1 inline completion restored", BODY_BLOCK, BODY_M1),
    ("M2 progress write dropped", BODY_BLOCK, BODY_M2),
    ("M3 target cleared at fire site", BODY_BLOCK, BODY_M3),
    ("M4 notice leg dropped", NOTICE_BLOCK, NOTICE_M4),
]

FILTERS = ["tres23", "species_free_research"]


def build() -> bool:
    r = subprocess.run(["cmake", "--build", BUILD, "-j4"],
                       capture_output=True, text=True)
    return r.returncode == 0


def run_tests() -> int:
    """Run the filtered pins; return the failure count (99 = build/run error)."""
    bad = 0
    for f in FILTERS:
        r = subprocess.run([f"{BUILD}/run_tests", f], capture_output=True,
                           text=True)
        m = re.search(r"(\d+) tests, (\d+) skipped, (\d+) failed", r.stdout)
        if not m:
            print("   run_tests produced no summary:", r.stdout[-400:],
                  r.stderr[-200:])
            return 99
        ran, skipped, failed = map(int, m.groups())
        print(f"   filter {f!r}: {ran} ran, {skipped} skipped, {failed} failed")
        if ran == 0:
            return 99
        bad += failed
    return bad


def restore() -> None:
    open(SRC, "wb").write(ORIG)
    assert hashlib.md5(open(SRC, "rb").read()).hexdigest() == ORIG_MD5, \
        "RESTORE FAILED — campaign.cpp is NOT the original bytes"


def main() -> int:
    caught = 0
    for name, old, new in MUTANTS:
        if old not in ORIG.decode():
            print(f"SKIP {name}: anchor not found (source drifted)")
            continue
        open(SRC, "w").write(ORIG.decode().replace(old, new, 1))
        if not build():
            print(f"MUTANT {name}: BUILD FAILED (counts as caught)")
            caught += 1
            restore()
            continue
        fails = run_tests()
        ok = fails > 0
        caught += ok
        print(f"MUTANT {name}: {'CAUGHT' if ok else 'SURVIVED'} ({fails} failures)")
        restore()
    build()  # back to the real source so the tree is buildable
    print(f"\n{caught}/{len(MUTANTS)} mutants caught")
    return 0 if caught == len(MUTANTS) else 1


if __name__ == "__main__":
    sys.exit(main())
