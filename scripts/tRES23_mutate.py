#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tRES23 mutation campaign (the human ability-fire path, docs/re/ability-fire-tres23.md).

Mutates each tRES23 law one at a time and requires the suite to CATCH it.
Restores every file and verifies md5 afterwards; rebuilds the restored tree
so a stale mutant binary can never make a later suite run lie.

M1 = THE ORIGINAL DEFECT (player auto-fire): the player row goes back through
     the AI auto-fire leg (the pre-tRES23 documented default). The vendor
     skips the player row (0x3eb2c autoplay gate, toggle 0 in 317/317 saves)
     -> tres23_player_row_counts_but_never_auto_fires + the AI-split pin fail.
M2 = the fire gate dropped (0x43b7c `cad > counter -> return 0`): an unready
     USE ABILITY click fires the effect -> tres23_fire_gate_not_ready_touches
     _nothing fails.
M3 = the reset-on-fire dropped (0x441c9 -> 0x4400a store): the charge survives
     a fire -> tres23_ready_fire_completes_queued_row_and_consumes_charge and
     the empty-queue WASTE pin fail.
M4 = the readiness notice moved from EXACT equality (0x3e803) to >= : the
     event24 notice repeats every turn past cadence ->
     tres23_player_gets_ready_notice_once_at_exact_maturity fails.
M5 = the abresNN result-panel swap dropped in ui.cpp (the 0x37cad panel
     replace): the wiring pin fails.
M6 = the abres census relaxed to accept a passive index (a result panel for a
     passive ability has no Use^Ability button to reach it): census fails.
"""
import hashlib, subprocess, sys, shutil

CP = "rewrite/src/game/campaign.cpp"
UI = "rewrite/src/ui/ui.cpp"
AL = "rewrite/src/ui/abilitylaw.cpp"
FILES = (CP, UI, AL)
GOOD = {p: hashlib.md5(open(p, "rb").read()).hexdigest() for p in FILES}
BACKUP = {p: f"/tmp/tres23_{p.split('/')[-1]}.bak" for p in FILES}
for p in FILES:
    shutil.copy(p, BACKUP[p])

# M1: restore the pre-tRES23 auto-fire for the player row.
M1_GOOD = """            ++charge_[o];
            if (o == kPlayer) {"""
M1_BAD = """            ++charge_[o];
            if (false) {  // M1: player auto-fire re-creep (pre-tRES23 default)"""

# M2: drop the readiness gate in the human fire path.
M2_GOOD = "    if (cad > charge_[owner]) return false;            // 0x43b7c/0x43b82"
M2_BAD = "    (void)cad;  // M2: 0x43b7c readiness gate dropped"

# M3: drop the reset-on-fire store.
M3_GOOD = "    charge_[owner] = 0;                                // 0x441c9 -> 0x4400a"
M3_BAD = "    // M3: reset-on-fire store dropped (charge survives the fire)"

# M4: exact equality -> at-or-after (notice repeats every turn past cadence).
M4_GOOD = "                if (charge_[o] == abilityChargeTurns(ab))"
M4_BAD = "                if (charge_[o] >= abilityChargeTurns(ab))  // M4"

# M5: the fire stops swapping the abresNN result panel (0x37cad's 0x33f40).
M5_GOOD = "                                abilityResult = true;  // 0x37cad panel swap"
M5_BAD = "                                abilityOpen = false;   // M5: no panel swap"

# M6: the abres census accepts a passive index (14 blocks, wrong set).
M6_GOOD = """        const bool expect = (k >= 5 && k <= 14) || k == 16 || k == 17 ||
                            k == 19 || k == 20;"""
M6_BAD = """        const bool expect = (k >= 5 && k <= 14) || k == 16 || k == 17 ||
                            k == 19 || k == 20 || k == 15;  // M6"""

MUTANTS = [
    ("M1 player auto-fire re-creep (THE DEFECT)", CP, M1_GOOD, M1_BAD),
    ("M2 fire readiness gate dropped", CP, M2_GOOD, M2_BAD),
    ("M3 reset-on-fire store dropped", CP, M3_GOOD, M3_BAD),
    ("M4 readiness notice at >= instead of ==", CP, M4_GOOD, M4_BAD),
    ("M5 abres result-panel swap dropped", UI, M5_GOOD, M5_BAD),
    ("M6 abres census accepts a passive index", AL, M6_GOOD, M6_BAD),
]


def apply(path, old, new):
    s = open(path).read()
    if s.count(old) != 1:
        raise SystemExit(f"anchor not unique in {path}: {s.count(old)} occurrences")
    open(path, "w").write(s.replace(old, new))


results = []
for name, path, old, new in MUTANTS:
    apply(path, old, new)
    b = subprocess.run(["cmake", "--build", "rewrite/build", "-j8"],
                       capture_output=True, text=True, cwd=".")
    if b.returncode != 0:
        results.append((name, "BUILD-FAIL (counts as caught)"))
    else:
        t = subprocess.run(["./rewrite/build/run_tests"], capture_output=True,
                           text=True, cwd=".")
        fails = [l.strip() for l in t.stdout.splitlines() if "FAIL" in l]
        n = [l for l in t.stdout.splitlines() if "tests," in l]
        results.append((name, f"{'CAUGHT' if fails else 'SURVIVED'} :: "
                              f"{n[-1] if n else '?'} :: {fails[:2]}"))
    shutil.copy(BACKUP[path], path)

# Rebuild the restored tree so the campaign never leaves a mutant binary behind.
subprocess.run(["cmake", "--build", "rewrite/build", "-j8"],
               capture_output=True, text=True, cwd=".")

ok = True
for name, r in results:
    print(f"{name}: {r}")
    if "CAUGHT" not in r and "BUILD-FAIL" not in r:
        ok = False

for p in FILES:
    got = hashlib.md5(open(p, "rb").read()).hexdigest()
    if got != GOOD[p]:
        print(f"RESTORE FAILED for {p} ({got} != {GOOD[p]})")
        ok = False
print("ALL CAUGHT + RESTORED" if ok else "CAMPAIGN FAILED")
sys.exit(0 if ok else 1)
