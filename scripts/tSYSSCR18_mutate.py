#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-18 mutation campaign: prove the colonised-orbit ARGMAX pins.

Rules followed (skill mutation-campaign): pristine snapshots taken BEFORE
launch; restore = copy-back + md5 verify + os.utime (rule 11: verify-only is
not a restore); anchor asserted count==1 before each patch (rule 2); one
mutant at a time, serial (rule 3); verdict from the suite summary line
"N tests, X skipped, Y failed" with Y>0 == CAUGHT, plus exit code (rule 1b:
never decide from an anchored per-line grep); BUILD-FAIL counts as caught
ONLY because pre-flight built clean (rule 8a2); line-buffered stdout + pgrep
is the liveness test (rule 9).

Targets the tSYSSCR-18 law surfaces: the FUN_00039b28 score legs (including
the F4 correction sites), the FUN_004105c tie-break, the per-record draw
site, and the accessor wiring.
"""
import hashlib
import os
import shutil
import subprocess
import sys

sys.stdout.reconfigure(line_buffering=True)

ROOT = "/home/hrethric/projects/ascendancy"
BUILD = os.path.join(ROOT, "rewrite/build")
HDR = os.path.join(ROOT, "rewrite/src/game/campaign.h")
CPP = os.path.join(ROOT, "rewrite/src/game/campaign.cpp")
SNAP = "/tmp/tsysscr18_snap"

MUTANTS = [
    # name, file, old, new, expected catcher
    ("M1 score: drop the class-1 leg (the F4 correction reversed)", HDR,
     "            else if (c == 1) ++score;",
     "            else if (false) ++score;",
     "P1 score law table"),
    ("M2 score: class-1 becomes TRAIT-GATED (the tSYSSCR-17 misread)", HDR,
     "            else if (c == 1) ++score;",
     "            else if (c == 1 && traitLive) ++score;",
     "P1 score law table"),
    ("M3 score: barren leg unconditional (trait gate removed)", HDR,
     "            else if (traitLive) ++score;",
     "            else ++score;",
     "P1 score law table + P4 trait flip"),
    ("M4 score: rich leg +2 -> +1", HDR,
     "            if (c >= 2) score += 2;",
     "            if (c >= 2) ++score;",
     "P1 score law table"),
    ("M5 score: rock bit masked off before the >=2 compare (0x39b5d is a RAW\n     zero-extended read: class 1|8 must score +2, not +1)", HDR,
     "            if (c >= 2) score += 2;\n            else if (c == 1) ++score;",
     "            if ((c & 7) >= 2) score += 2;\n            else if ((c & 7) == 1) ++score;",
     "P1 rock rows ({9,1,1}==4, {8,0,0}==2)"),
    ("M6 argmax: tie-break flipped to HIGHEST index (0x4110d jbe -> jb)", HDR,
     "            if (best < 0 || s > best) { best = s; bi = static_cast<int>(i); }",
     "            if (best < 0 || s >= best) { best = s; bi = static_cast<int>(i); }",
     "P2 argmax law table (three-way tie)"),
    ("M7 seed site removed (per-record terrain never seeded -> argmax has no\n     terrain; the accessor degenerates to record 0)", CPP,
     "    seedColonisationOrbits();",
     "    // seedColonisationOrbits();  MUTANT",
     "P3 domain + P4 agreement + P6 wiring + P7 display"),
    ("M8 accessor wiring reverted to the record-0 default (the pre-tSYSSCR-18\n     behaviour, the measured 42% naming cost)", HDR,
     "        const int idx = colonArgmaxOrbit(colonTerrainFor(star), trait);",
     "        const int idx = 0; (void)trait; (void)colonTerrainFor(star);",
     "P4 agreement + P6 wiring + P7 display"),
    ("M9 per-record draws served off worldLcg_ (breaks the isolated-stream\n     discipline: gate-3l byte identity is what protects every other law)", CPP,
     "            const int size = colonNext() % 5;   // 0x23a86/95 per RECORD",
     "            const int size = worldNext() % 5;   // MUTANT: wrong stream",
     "P6 wiring text-pin (body must not call worldNext)"),
    ("M10 trait leg keyed on the WRONG ability (KnowRaces instead of the\n     row+0x19d == 2 == SA_BuildOnBlack gate at 0x410ca)", HDR,
     "            ability_[size_t(own)] == SpeciesAbility::BuildOnBlack;",
     "            ability_[size_t(own)] == SpeciesAbility::KnowRaces;",
     "P4 trait-live agreement loop"),
]


def md5(p):
    with open(p, "rb") as f:
        return hashlib.md5(f.read()).hexdigest()


def snapshot():
    os.makedirs(SNAP, exist_ok=True)
    hashes = {}
    for p in (HDR, CPP):
        shutil.copy2(p, os.path.join(SNAP, os.path.basename(p)))
        os.utime(p, None)
        hashes[p] = md5(p)
    return hashes


def restore(hashes):
    for p, h in hashes.items():
        shutil.copy2(os.path.join(SNAP, os.path.basename(p)), p)
        os.utime(p, None)  # rule 8b: make must not see a stale mtime
        if md5(p) != h:
            print(f"FATAL: restore md5 mismatch for {p} — ABORT campaign")
            sys.exit(3)


def build():
    r = subprocess.run(["cmake", "--build", ".", "-j8"], cwd=BUILD,
                       capture_output=True, text=True, timeout=900)
    return r.returncode == 0, r.stdout + r.stderr


def suite():
    r = subprocess.run(["./run_tests"], cwd=BUILD, capture_output=True,
                       text=True, timeout=1800)
    out = r.stdout + r.stderr
    failed = None
    for line in out.splitlines():
        if "tests," in line and "skipped," in line and "failed" in line:
            try:
                failed = int(line.split("skipped,")[1].split("failed")[0].strip())
            except Exception:
                failed = None
    names = [l.split()[0] for l in out.splitlines() if l.strip().startswith("FAIL")]
    return r.returncode, failed, names, out


def main():
    hashes = snapshot()
    print("pre-flight build ...", flush=True)
    ok, out = build()
    if not ok:
        print("FATAL: pre-flight build FAILED — campaign invalid (rule 8a2)")
        print(out[-3000:])
        sys.exit(2)
    rc, failed, names, out = suite()
    if failed != 0:
        print(f"FATAL: pre-flight suite not green (failed={failed}) — poisoned "
              f"snapshot suspected (rule 8); ABORT")
        print(out[-2000:])
        sys.exit(2)
    print(f"pre-flight GREEN ({failed} failed)\n", flush=True)

    caught = 0
    for i, (name, path, old, new, expect) in enumerate(MUTANTS):
        restore(hashes)  # always start from pristine (rule 11)
        src = open(path).read()
        n = src.count(old)
        if n != 1:
            print(f"[{i}] {name}\n    PATCH-MISS (anchor count {n}, want 1) — "
                  f"NOT COUNTED")
            continue
        open(path, "w").write(src.replace(old, new, 1))
        print(f"[{i}] {name}\n    expect caught by: {expect}", flush=True)
        ok, bout = build()
        if not ok:
            print("    CAUGHT (build failure; pre-flight built clean)", flush=True)
            caught += 1
            restore(hashes)
            continue
        rc, failed, names, out = suite()
        if failed is None:
            verdict = "CAUGHT (crash: suite died before its summary, rc=%d)" % rc \
                if rc != 0 else "SURVIVED (unparsable summary)"
            if rc != 0:
                caught += 1
        elif failed > 0:
            verdict = f"CAUGHT ({failed} failed: {', '.join(names[:6])})"
            caught += 1
        else:
            verdict = "MISSED (suite green — pin is weak)"
        print(f"    {verdict}", flush=True)
        restore(hashes)

    ok, _ = build()
    rc, failed, names, out = suite()
    print(f"\nAFTER-RESTORE: build {'OK' if ok else 'BROKEN'}, "
          f"suite failed={failed} rc={rc}")
    if failed != 0:
        print("   failing:", names[:10])
    print(f"RESULT: {caught}/{len(MUTANTS)} caught")
    sys.exit(0 if caught == len(MUTANTS) and failed == 0 else 1)


if __name__ == "__main__":
    main()
