#!/usr/bin/env python3
# tADJ-AI-BUILD mutation campaign (skill mutation-campaign rules 1,2,3,8,11).
# Usage: r_tadjai_mutate.py M1|M2|...|M7  — applies ONE mutant, rebuilds,
# runs run_tests, prints CAUGHT/MISSED + first FAIL lines, ALWAYS restores.
import subprocess, sys, os, shutil, hashlib, time

CPP = "rewrite/src/game/campaign.cpp"
HDR = "rewrite/src/game/campaign.h"
SNAP = "/tmp/tadjai_cpp_pristine.cpp"
BUILD = "rewrite/build"

MUTANTS = {
    # threshold A 18 -> 22 (arm A must fire at q=13 with home adj 6)
    "M1": ("kOrbitalShieldThreshold = 18", "kOrbitalShieldThreshold = 22"),
    # threshold B 22 -> 18 (sA fixture qa 19..22 must NOT fire arm B)
    "M2": ("kOrbitalWeaponThreshold = 22", "kOrbitalWeaponThreshold = 18"),
    # lane adj law 2*(3-hops) -> 2*(2-hops) (hops-2 fixture fires at 17>16)
    "M3": ("hops >= 0 && hops < 3 ? 2 * (3 - hops) : 0",
           "hops >= 0 && hops < 3 ? 2 * (2 - hops) : 0"),
    # ring gate >=2 -> >=1 (ring-gate test: 9 occupied must return -1)
    "M4": ("if (10 - occupiedRing < 2) return -1;",
           "if (10 - occupiedRing < 1) return -1;"),
    # arm-A list cap 2 -> 3 (third list byte = item 0 Factory req 255 leaks)
    "M5": ("const int cap = arm == 0 ? 2 : 3;",
           "const int cap = arm == 0 ? 3 : 3;"),
    # wiring: selector call removed (law fn intact; source pin must catch)
    "M6": ("if (const int pick = aiOrbitalBuildPick(o, s); pick >= 0) {",
           "if (const int pick = -1; pick >= 0) {"),
    # threat order swap armA<->armB divisors
    "M7": ("arm == 0 ? shieldThreatFor(star)\n                                    : orbitalThreatFor(star)",
           "arm == 0 ? orbitalThreatFor(star)\n                                    : shieldThreatFor(star)"),
}

def md5(p):
    return hashlib.md5(open(p, "rb").read()).hexdigest()

def main():
    name = sys.argv[1]
    old, new = MUTANTS[name]
    target = HDR if name == "M3" else CPP
    snap = SNAP if target == CPP else "/tmp/tadjai_hdr_pristine.h"
    if not os.path.exists(snap):
        shutil.copy2(target, snap)
    pristine = md5(snap)
    # restore-first (rule 11), then assert anchor on the just-restored file
    shutil.copy2(snap, target)
    os.utime(target, None)
    src = open(target).read()
    n = src.count(old)
    if n != 1:
        print(f"{name} PATCH-MISS anchor count={n}")
        sys.exit(2)
    open(target, "w").write(src.replace(old, new, 1))
    b = subprocess.run(["cmake", "--build", ".", "--target", "run_tests", "-j8"],
                       cwd=BUILD, capture_output=True, text=True)
    if b.returncode != 0:
        # count BUILD-FAIL as caught only if preflight build works (rule 8a2)
        shutil.copy2(snap, target); os.utime(target, None)
        b2 = subprocess.run(["cmake", "--build", ".", "--target", "run_tests", "-j8"],
                            cwd=BUILD, capture_output=True, text=True)
        print(f"{name} BUILD-FAIL (preflight-ok={b2.returncode==0})")
        print(b.stderr[-800:])
        sys.exit(0 if b2.returncode == 0 else 3)
    t = subprocess.run(["./run_tests"], cwd=BUILD, capture_output=True, text=True)
    fails = [l for l in t.stdout.splitlines() if "FAIL" in l]
    verdict = "CAUGHT" if (t.returncode != 0 or any("tests, " in l and not l.strip().endswith("0 failed") for l in t.stdout.splitlines())) else "MISSED"
    # verdict per rule 1b: parse the harness summary "N tests, X skipped, Y failed"
    summary = [l for l in t.stdout.splitlines() if "tests," in l and "failed" in l]
    caught = t.returncode != 0 or (summary and not summary[-1].strip().endswith("0 failed"))
    verdict = "CAUGHT" if caught else "MISSED"
    shutil.copy2(snap, target)
    os.utime(target, None)
    ok = md5(target) == pristine
    print(f"{name} {verdict} rc={t.returncode} summary={summary[-1].strip() if summary else 'NO-SUMMARY'} restored={ok}")
    for l in fails[:4]:
        print("  FAIL:", l.strip()[:160])

main()
