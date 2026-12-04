#!/usr/bin/env python3
# tSYSSCR-16 mutation campaign: prove the home-orbit pins (0x239af draw law +
# the four display consumers of colonisedOrbit).
# Rules honoured: WORKING-path apply (8c), cp-restore THEN md5-verify (11),
# os.utime after restore (8b), rc-based verdict with crash counted CAUGHT (13),
# line-buffered stdout (9), one mutant per rebuild serial (3).
import hashlib, os, shutil, subprocess, sys
sys.stdout.reconfigure(line_buffering=True)

ROOT = "/home/hrethric/projects/ascendancy"
BUILD = os.path.join(ROOT, "rewrite/build")
CAMP = ROOT + "/rewrite/src/game/campaign.cpp"
CAMP_H = ROOT + "/rewrite/src/game/campaign.h"
SL = ROOT + "/rewrite/src/ui/statuslist.cpp"
SV = ROOT + "/rewrite/src/ui/sysview.cpp"
UI = ROOT + "/rewrite/src/ui/ui.cpp"
FILES = [CAMP, CAMP_H, SL, SV, UI]
SNAP = "/tmp/tsysscr16_snap"

DRAW = "        homeOrbit_[o] = homeNext() % n;  // k = rng % nplanets @0x239af/0x23c0"
MUTANTS = [
    # (name, file, old, new, expected_count)
    # M1: draw dropped -> always orbit I (the pre-fix port default).
    ("M1_draw_dropped_orbit_I", CAMP, DRAW,
     "        homeOrbit_[o] = 0;", 1),
    # M2: wrong modulus (star count instead of the home star's planet count)
    # -> domain violations (k >= nplanets on small stars).
    ("M2_wrong_modulus_stars", CAMP, DRAW,
     "        homeOrbit_[o] = homeNext() % int(galaxy_.stars.size());", 1),
    # M3: accessor pinned to 0 (display decoupled from the draw).
    ("M3_accessor_zero", CAMP_H,
     "                   ? homeOrbit_[owner] : 0;",
     "                   ? 0 : 0;", 1),
    # M4: status-list row wiring dropped (old front().index behaviour).
    ("M4_statuslist_wiring", SL,
     "        out.push_back({s.id, camp.colonisedOrbit(s.id)});",
     "        out.push_back({s.id, s.planets.front().index});", 1),
    # M5: system-view row wiring dropped (old pl.index==0 behaviour).
    ("M5_sysview_wiring", SV,
     "        const int oi = camp.colonisedOrbit(star);",
     "        const int oi = 0;", 1),
    # M6: notice-goto naming wiring dropped.
    ("M6_uinotice_wiring", UI,
     "                        const int oi = camp.colonisedOrbit(st);",
     "                        const int oi = 0;", 1),
    # M7: BOTH campaign event-name sites dropped to record 0 (free-pop +
    # laboratory notice naming reverts to the old default).
    ("M7_event_name_sites", CAMP,
     "const int oi = colonisedOrbit(int(s));",
     "const int oi = 0;", 2),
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
for name, f, old, new, want in MUTANTS:
    src = open(f).read()
    n = src.count(old)
    if n != want:
        print(f"{name}: PATCH-MISS (count={n} want {want}) — ABORT campaign (rule 11)")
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
