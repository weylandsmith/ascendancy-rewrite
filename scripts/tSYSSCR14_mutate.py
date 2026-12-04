#!/usr/bin/env python3
# tSYSSCR-14 mutation campaign: prove the Automation x3 pins.
# Rules honoured: WORKING-path apply (rule 8c), cp-restore THEN md5-verify
# (rule 11), os.utime after restore (rule 8b), rc-based verdict with crash
# counted CAUGHT (rule 13), line-buffered stdout (rule 9), one mutant per
# rebuild serial (rule 3).
import hashlib, os, shutil, subprocess, sys
sys.stdout.reconfigure(line_buffering=True)

ROOT = "/home/hrethric/projects/ascendancy"
BUILD = os.path.join(ROOT, "rewrite/build")
CAMP = ROOT + "/rewrite/src/game/campaign.cpp"
PV = ROOT + "/rewrite/src/ui/planetview.cpp"
POP = ROOT + "/rewrite/src/ui/indpopups.cpp"
PBX = ROOT + "/rewrite/src/ui/projbox.cpp"
UI = ROOT + "/rewrite/src/ui/ui.cpp"
FILES = [CAMP, PV, POP, PBX, UI]
SNAP = "/tmp/tsysscr14_snap"

MUTANTS = [
    # (name, file, old, new)
    ("M1_law_passthrough", CAMP,
     "return item == kAutomationItem ? tableCost * 3 : tableCost;",
     "return tableCost;"),
    ("M2_law_x3_every_item", CAMP,
     "return item == kAutomationItem ? tableCost * 3 : tableCost;",
     "return tableCost * 3;"),
    ("M3_law_wrong_id", CAMP,
     "return item == kAutomationItem ? tableCost * 3 : tableCost;",
     "return item == 36 ? tableCost * 3 : tableCost;"),
    ("M4_gate_wiring_dropped", CAMP,
     "if (ps.buildAcc >= buildCostWord(pend->cost, ps.pendingItem)) {",
     "if (ps.buildAcc >= pend->cost) {"),
    ("M5_planetview_wiring_dropped", PV,
     "v.days = statusDays(ascend::game::buildCostWord(pi->cost, v.pendingItem),\n                                camp.buildAccFor(star),",
     "v.days = statusDays(pi->cost, camp.buildAccFor(star),"),
    ("M6_indpopups_wiring_dropped", POP,
     "c.days = countdownDays(ascend::game::buildCostWord(\n                                               it->cost, ps.pendingItem),\n                                           ps.buildAcc, cw.ind);",
     "c.days = countdownDays(it->cost, ps.buildAcc, cw.ind);"),
    ("M7_projbox_wiring_dropped", PBX,
     "const int days = projectBoxDays(\n        ascend::game::buildCostWord(it->cost, item),\n        camp.buildAccFor(star), cw.ind);",
     "const int days = projectBoxDays(it->cost, camp.buildAccFor(star), cw.ind);"),
    ("M8_statusrow_wiring_dropped", UI,
     "statusDays(ag::buildCostWord(\n                                                        pi->cost, pend),\n                                                    camp.buildAccFor(key.star),\n                                                    cw0.ind),",
     "statusDays(pi->cost,\n                                                    camp.buildAccFor(key.star),\n                                                    cw0.ind),"),
]

def md5(p):
    return hashlib.md5(open(p, "rb").read()).hexdigest()

def snapshot():
    os.makedirs(SNAP, exist_ok=True)
    hashes = {}
    for f in FILES:
        shutil.copy2(f, os.path.join(SNAP, os.path.basename(f)))
        hashes[f] = md5(f)
    return hashes

def restore(hashes):
    for f in FILES:
        shutil.copy(os.path.join(SNAP, os.path.basename(f)), f)
        os.utime(f, None)
        if md5(f) != hashes[f]:
            print("FATAL: restore md5 mismatch", f); sys.exit(2)

def build():
    r = subprocess.run(["cmake", "--build", ".", "-j8"], cwd=BUILD,
                       capture_output=True, text=True)
    return r.returncode, (r.stdout + r.stderr)

def run_suite():
    r = subprocess.run(["./run_tests"], cwd=BUILD, capture_output=True, text=True)
    out = r.stdout + r.stderr
    fails = [l.strip() for l in out.splitlines() if " FAIL " in l]
    return r.returncode, fails, out

hashes = snapshot()
rc, out = build()
if rc != 0:
    print("PRE-FLIGHT BUILD FAILED — aborting (rule 8a2):"); print(out[-3000:]); sys.exit(2)
rc0, fails0, out0 = run_suite()
if rc0 != 0:
    print("PRE-FLIGHT SUITE RED — aborting (rule 8a2):", fails0[:5]); sys.exit(2)
print("PRE-FLIGHT GREEN")

verdicts = []
for name, f, old, new in MUTANTS:
    src = open(f).read()
    n = src.count(old)
    if n != 1:
        print(f"{name}: PATCH-MISS (count={n}) — ABORT campaign (rule 11)")
        restore(hashes); sys.exit(2)
    open(f, "w").write(src.replace(old, new))
    rc, bout = build()
    if rc != 0:
        verdicts.append((name, "CAUGHT(build-fail)"))
        print(f"{name}: CAUGHT (build-fail)")
    else:
        rc2, fails, out = run_suite()
        if rc2 != 0:
            names = sorted({fl.split()[0] for fl in fails}) if fails else ["<crash/no-FAIL-line>"]
            verdicts.append((name, "CAUGHT " + ",".join(names[:4])))
            print(f"{name}: CAUGHT {names[:4]}")
        else:
            verdicts.append((name, "SURVIVED"))
            print(f"{name}: *** SURVIVED ***")
    restore(hashes)

rc, out = build()
if rc != 0:
    print("AFTER-RESTORE BUILD FAILED"); sys.exit(2)
rc2, fails, out = run_suite()
tail = out.splitlines()[-1] if out else ""
print("AFTER-RESTORE:", "GREEN" if rc2 == 0 else f"RED {fails[:5]}", "|", tail)
print("VERDICTS:")
for n, v in verdicts:
    print(f"  {n}: {v}")
caught = sum(1 for _, v in verdicts if v.startswith("CAUGHT"))
print(f"TOTAL {caught}/{len(verdicts)} CAUGHT")
