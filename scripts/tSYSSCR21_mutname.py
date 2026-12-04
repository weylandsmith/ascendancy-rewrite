#!/usr/bin/env python3
# tSYSSCR-21 mutation NAMING pass: re-run M5/M6 standalone to capture the
# failing TEST NAMES for the ledger (the main sweep scored exit codes per
# skill rule 1a but printed empty name lists). Restore = copy-back + md5.
import hashlib, os, shutil, subprocess, sys
sys.stdout.reconfigure(line_buffering=True)
ROOT = "/home/hrethric/projects/ascendancy"
BUILD = os.path.join(ROOT, "rewrite/build")
MENU = os.path.join(ROOT, "rewrite/src/ui/speciesmenu.cpp")
MAIN = os.path.join(ROOT, "rewrite/src/main.cpp")
SNAP = "/tmp/t21_snap"
pristine = {f: hashlib.md5(open(f, "rb").read()).hexdigest() for f in (MENU, MAIN)}

def restore():
    for f in (MENU, MAIN):
        shutil.copy2(os.path.join(SNAP, os.path.basename(f)), f)
        os.utime(f, None)
        assert hashlib.md5(open(f, "rb").read()).hexdigest() == pristine[f]

def apply(path, old, new):
    s = open(path).read()
    assert s.count(old) == 1, f"anchor {path}"
    open(path, "w").write(s.replace(old, new))

def names(out):
    # harness format: "  test_name        FAIL file:line expr" (name and FAIL
    # on the SAME line; the FAILED summary line follows).
    out_names = []
    for line in out.splitlines():
        if "FAIL " in line and not line.strip().startswith("FAILED"):
            out_names.append(line.split()[0])
    return sorted(set(out_names))

M = [
    ("M5_ui_reascending", MENU, "    return camp.speciesRoster();",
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
for name, path, old, new in M:
    apply(path, old, new)
    b = subprocess.run(["cmake", "--build", ".", "-j8"], cwd=BUILD, capture_output=True, text=True)
    if b.returncode:
        print(f"{name}: CAUGHT build-fail")
    else:
        r = subprocess.run(["./run_tests"], cwd=BUILD, capture_output=True, text=True)
        print(f"{name}: rc={r.returncode} failing={names(r.stdout + r.stderr)}")
    restore()
print("naming pass done; md5 verified")
