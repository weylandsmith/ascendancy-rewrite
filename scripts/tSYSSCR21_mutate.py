#!/usr/bin/env python3
# tSYSSCR-21 mutation campaign: prove the roster-law pins (P1-P8,
# test_roster_tsysscr21.cpp + re-keyed tplace1/tbl1/homeplanets/t409 pins).
# Skill rules: WORKING paths only, count==1 apply-assert, restore = copy-back
# THEN md5-verify, os.utime after restore, line-buffered log, verdict =
# run_tests exit code (skill 1a), crash = caught (skill 13).
import hashlib, os, shutil, subprocess, sys
sys.stdout.reconfigure(line_buffering=True)

ROOT = "/home/hrethric/projects/ascendancy"
BUILD = os.path.join(ROOT, "rewrite/build")
CAMP = os.path.join(ROOT, "rewrite/src/game/campaign.cpp")
MENU = os.path.join(ROOT, "rewrite/src/ui/speciesmenu.cpp")
MAIN = os.path.join(ROOT, "rewrite/src/main.cpp")
SNAP = "/tmp/t21_snap"

FILES = [CAMP, MENU, MAIN]
os.makedirs(SNAP, exist_ok=True)
pristine = {}
for f in FILES:
    shutil.copy2(f, os.path.join(SNAP, os.path.basename(f)))
    pristine[f] = hashlib.md5(open(f, "rb").read()).hexdigest()

def restore():
    for f in FILES:
        shutil.copy2(os.path.join(SNAP, os.path.basename(f)), f)
        os.utime(f, None)
        got = hashlib.md5(open(f, "rb").read()).hexdigest()
        assert got == pristine[f], f"RESTORE VERIFY FAILED {f}"

def apply(path, old, new):
    s = open(path).read()
    n = s.count(old)
    assert n == 1, f"ANCHOR count {n} in {path}: {old[:60]!r}"
    open(path, "w").write(s.replace(old, new))

MUTANTS = [
    ("M1_modulus_20", CAMP,
     "const int v = int((s >> 16) & 0x7fffu) % 21;  // idiv 21 @0x22fba",
     "const int v = int((s >> 16) & 0x7fffu) % 20;"),
    ("M2_no_rejection", CAMP,
     "            if (!collision) { row[size_t(r)] = v; break; }",
     "            (void)collision; row[size_t(r)] = v; break;"),
    ("M3_row0_draws", CAMP,
     "    row[0] = playerSpecies;  // NO DRAW (0x22f8d)\n"
     "    uint32_t s = seed ^ kRosterStreamSalt;",
     "    uint32_t s = seed ^ kRosterStreamSalt;\n"
     "    s = s * 0x41C64E6Du + 0x3039u;  // MUTANT: row 0 consumes a draw\n"
     "    row[0] = playerSpecies;"),
    ("M4_scan_off_by_one", CAMP,
     "            for (int i = 0; i < r; ++i)",
     "            for (int i = 0; i < r - 1; ++i)"),
    ("M7_salt_change", CAMP,
     "    uint32_t s = seed ^ kRosterStreamSalt;",
     "    uint32_t s = seed ^ 0x5206u;  // MUTANT salt off-by-one"),
    ("M5_ui_reascending", MENU,
     "    return camp.speciesRoster();",
     "    std::vector<int> asc(size_t(camp.ownerCount()), -1);\n"
     "    asc[0] = camp.playerSpecies();\n"
     "    for (int sp = 0, o = 1; sp < 21 && o < int(asc.size()); ++sp) {\n"
     "        if (sp == camp.playerSpecies()) continue;\n"
     "        asc[size_t(o++)] = sp;\n    }\n    return asc;"),
    ("M6_main_ascending_dips", MAIN,
     "    for (int ri = 1; ri < int(rosterSpecs.size()); ++ri) {\n"
     "        const int specnum = rosterSpecs[size_t(ri)];",
     "    for (int ri = 1; ri < int(rosterSpecs.size()); ++ri) {\n"
     "        const int specnum = ri;  // MUTANT ascending"),
]

def verdict():
    r = subprocess.run(["./run_tests"], cwd=BUILD, capture_output=True, text=True)
    out = r.stdout + r.stderr
    failed = out.count("FAILED")
    return r.returncode, failed, out

print("=== PRE-FLIGHT (skill 8a: build + suite green before mutant 1) ===")
b = subprocess.run(["cmake", "--build", ".", "-j8"], cwd=BUILD, capture_output=True, text=True)
assert b.returncode == 0, "pre-flight build failed:\n" + b.stderr[-2000:]
rc, failed, out = verdict()
tail = out.strip().splitlines()[-1] if out.strip() else "?"
print(f"pre-flight suite rc={rc} tail={tail!r}")
assert rc == 0, "pre-flight suite NOT green — aborting (skill 8a)"

n_caught = 0
for name, path, old, new in MUTANTS:
    try:
        apply(path, old, new)
    except AssertionError as e:
        print(f"{name}: PATCH-MISS {e} — ABORT (skill 11)")
        restore()
        sys.exit(2)
    b = subprocess.run(["cmake", "--build", ".", "-j8"], cwd=BUILD, capture_output=True, text=True)
    if b.returncode != 0:
        print(f"{name}: CAUGHT (build-fail, pre-flight build succeeded)")
        n_caught += 1
    else:
        rc, failed, out = verdict()
        if rc != 0:
            names = [l.split()[0] for l in out.splitlines()
                     if l.startswith("  ") and l.rstrip().endswith("FAILED")]
            print(f"{name}: CAUGHT rc={rc} failed={failed} tests={names[:6]}")
            n_caught += 1
        else:
            print(f"{name}: MISSED rc={rc}")
    restore()

print(f"=== MUTATION {n_caught}/{len(MUTANTS)} CAUGHT ===")
b = subprocess.run(["cmake", "--build", ".", "-j8"], cwd=BUILD, capture_output=True, text=True)
rc, failed, out = verdict()
print(f"AFTER-RESTORE build rc={b.returncode} suite rc={rc} tail={out.strip().splitlines()[-1] if out.strip() else '?'}")
for f in FILES:
    got = hashlib.md5(open(f, "rb").read()).hexdigest()
    print("md5-ok" if got == pristine[f] else f"MD5-MISMATCH {f}", f)
