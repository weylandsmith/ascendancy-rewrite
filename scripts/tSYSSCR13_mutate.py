#!/usr/bin/env python3
# tSYSSCR-13 mutation campaign: prove the terraform T39b pins.
# Rules: snapshot pristine to /tmp FIRST (rule 1/8); anchors count==1 (rule 2);
# verdict = run_tests exit code (rule 1a); restore = cp-back + md5 verify +
# os.utime (rules 8b/11); serial mutants (rule 3).
import hashlib
import shutil
import subprocess
import sys
import os

ROOT = "/home/hrethric/projects/ascendancy"
SRC = f"{ROOT}/rewrite/src/game/campaign.cpp"
BUILD = f"{ROOT}/rewrite/build"
SNAP = "/tmp/tSYSSCR13_pristine_campaign.cpp"

MUTANTS = [
    ("M1 branch dropped (36 builds as normal surface item)",
     "} else if (ps.pendingItem == 36) {",
     "} else if (false && ps.pendingItem == 36) {"),
    ("M2 consume dropped (item stands, no pop_back)",
     "ps.items.pop_back();  // byte1 := 0xFF (slot freed)",
     "// MUTANT M2: pop_back removed"),
    ("M3 wrong class written (2 instead of 1)",
     "ps.cellClasses[cell] = 1;  // byte0 := 1 (barren->1)",
     "ps.cellClasses[cell] = 2;  // MUTANT M3"),
    ("M4 picker barren-leg dropped (tfDraw inert)",
     "if (tfDraw) {\n            if (ps.cellClasses[c] != 0) continue;  // barren-only (0x38554)\n        } else if (digDraw ? !(ps.cellClasses[c] & 8) : (ps.cellClasses[c] & 8))",
     "if (false && tfDraw) {\n            if (ps.cellClasses[c] != 0) continue;\n        } else if (digDraw ? !(ps.cellClasses[c] & 8) : (ps.cellClasses[c] & 8))"),
    ("M5 ordered-cell leg dropped (picker always, ordered cell ignored)",
     "const int cell =\n                        (ordered >= 0 && ordered < ps.surfaceCells)\n                            ? ordered : drawItemCell(ps);",
     "const int cell = drawItemCell(ps);  // MUTANT M5"),
]

def md5(p):
    return hashlib.md5(open(p, "rb").read()).hexdigest()

def restore():
    shutil.copy2(SNAP, SRC)
    os.utime(SRC, None)  # rule 8b: make rebuilds
    if md5(SRC) != md5(SNAP):
        print("RESTORE MD5 MISMATCH — ABORT"); sys.exit(3)

def build():
    r = subprocess.run(["make", "run_tests", "-j8"], cwd=BUILD,
                       capture_output=True, text=True, timeout=400)
    return r.returncode == 0

def run_suite():
    r = subprocess.run([f"{BUILD}/run_tests"], capture_output=True, text=True,
                       timeout=400)
    return r.returncode, [l for l in r.stdout.splitlines() if "FAIL" in l][:4]

pristine = md5(SRC)
shutil.copy2(SRC, SNAP)
assert md5(SNAP) == pristine
print(f"snapshot ok md5={pristine[:8]}")

# pre-flight (rule 8a2): clean build + green suite before mutant 1
if not build():
    print("PREFLIGHT BUILD FAIL"); sys.exit(2)
rc, fails = run_suite()
if rc != 0:
    print("PREFLIGHT SUITE RED — aborting:", fails); sys.exit(2)
print("preflight green")

caught = 0
for name, old, new in MUTANTS:
    src = open(SRC).read()
    n = src.count(old)
    if n != 1:
        print(f"{name}: ANCHOR count={n} != 1 — PATCH-MISS, aborting campaign")
        restore(); sys.exit(3)
    open(SRC, "w").write(src.replace(old, new, 1))
    ok = build()
    if not ok:
        print(f"{name}: BUILD-FAIL -> CAUGHT (compile)")
        caught += 1
    else:
        rc, fails = run_suite()
        if rc != 0:
            caught += 1
            print(f"{name}: CAUGHT {fails}")
        else:
            print(f"{name}: *** SURVIVED ***")
    restore()

# after-restore verification
if not build():
    print("AFTER-RESTORE BUILD FAIL"); sys.exit(2)
rc, fails = run_suite()
print(f"AFTER-RESTORE suite rc={rc} {'GREEN' if rc==0 else fails}")
print(f"VERDICT: {caught}/{len(MUTANTS)} CAUGHT")
sys.exit(0 if rc == 0 and caught == len(MUTANTS) else 1)
