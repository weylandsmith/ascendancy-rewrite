#!/usr/bin/env python3
"""tPLN2-4 mutation campaign: mutants of the rule-D widening in
rewrite/src/ui/planetview.cpp; each must FAIL >=1 suite test; restore + md5."""
import hashlib, subprocess, sys, shutil

PV = "rewrite/src/ui/planetview.cpp"
GOOD = hashlib.md5(open(PV, "rb").read()).hexdigest()
BACKUP = "/tmp/tpln24_pv_backup"
shutil.copy(PV, BACKUP)

RULE_D = """    if (cell < int(ps.cellClasses.size())) {
        const bool ruins = ps.cellClasses[size_t(cell)] & 8;
        if (ruins != (item == 38)) return PlacementBlock::RockMismatch;
    }"""
RULE_C = """    if (item < 31) {
        const bool cellSurface = cell < surf;         // 0x384e5 setb
        const bool itemSurface = item < kSurfaceItemCount;  // 0x384f5 setl
        if (cellSurface != itemSurface) return PlacementBlock::SurfaceVsRing;
    }"""

MUTANTS = [
    ("M1 ring-skip-restored (the D43-4 defect itself)",
     (RULE_D,
      "    if (cell < surf && cell < int(ps.cellClasses.size())) {\n"
      "        const bool ruins = ps.cellClasses[size_t(cell)] & 8;\n"
      "        if (ruins != (item == 38)) return PlacementBlock::RockMismatch;\n"
      "    }")),
    ("M2 rule-D-deleted", (RULE_D, "")),
    ("M3 rule-D-inverted",
     ("if (ruins != (item == 38)) return PlacementBlock::RockMismatch;",
      "if (ruins == (item == 38)) return PlacementBlock::RockMismatch;")),
    ("M4 rule-C-deleted", (RULE_C, "")),
]

def run_suite():
    b = subprocess.run(["make", "-j", "6", "run_tests"],
                       cwd="rewrite/build", capture_output=True, text=True)
    if b.returncode != 0:
        return "BUILD FAILED (counts as caught)"
    r = subprocess.run(["./run_tests"], cwd="rewrite/build",
                       capture_output=True, text=True)
    return r.stdout.strip().splitlines()[-1]

caught = 0
for name, (old, new) in MUTANTS:
    s = open(PV).read()
    assert old in s, f"{name}: anchor missing"
    open(PV, "w").write(s.replace(old, new, 1))
    out = run_suite()
    failed = "0 failed" not in out or "BUILD FAILED" in out
    caught += failed
    print(f"{name}: {'CAUGHT' if failed else 'SURVIVED'} — {out}")
    shutil.copy(BACKUP, PV)

ok = hashlib.md5(open(PV, "rb").read()).hexdigest() == GOOD
print(f"restore md5 {'OK' if ok else 'FAILED'}; caught {caught}/{len(MUTANTS)}")
sys.exit(0 if ok and caught == len(MUTANTS) else 1)
