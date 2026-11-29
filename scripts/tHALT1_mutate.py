#!/usr/bin/env python3
# tHALT-1 mutation sweep. Mutants apply to WORKING paths; restore = cp from
# the pristine snapshot FIRST, then md5-verify, then os.utime (skill 8b/11).
# Verdict: exit code first; "rc!=0 && no FAIL lines" = CAUGHT (crash).
import hashlib, os, shutil, subprocess, sys, json

ROOT = "/home/hrethric/projects/ascendancy"
UI = ROOT + "/rewrite/src/ui/ui.cpp"
SNAP = "/tmp/thalt1_snap"
os.makedirs(SNAP, exist_ok=True)

def md5(p):
    return hashlib.md5(open(p, "rb").read()).hexdigest()

pristine = md5(UI)
shutil.copy2(UI, SNAP + "/ui.cpp")
os.utime(UI, None)

MUTANTS = [
    # name, old (count==1), new
    ("M1_star_gt0", "return ev.star >= 0;", "return ev.star > 0;"),
    ("M2_victory_substring",
     'if (ev.text.rfind("VICTORY", 0) == 0) return true;',
     'if (ev.text.find("VICTORY") != std::string::npos) return true;'),
    ("M3_toggle_to_on", "contMode = !contMode;", "contMode = true;"),
    ("M4_nextturn_cancel_back",
     'std::printf("ui click next-turn\\n");',
     'std::printf("ui click next-turn\\n");\n                    if (contMode) { contMode = false; std::printf("ui cont advance cancelled\\n"); }'),
    ("M5_pump_gate_dropped",
     "if (contMode && !autoplay && noticeQueue.empty() &&\n            SDL_GetTicks() >= nextAuto) {",
     "if (contMode && !autoplay && SDL_GetTicks() >= nextAuto) {"),
    ("M6_disarm_wrong_base",
     "if (contMode && !noticeQueue.empty()) {",
     "if (contMode && camp.events().empty()) {"),
]

results = []
for name, old, new in MUTANTS:
    s = open(SNAP + "/ui.cpp").read()
    if s.count(old) != 1:
        print(f"{name}: ANCHOR-ERROR count={s.count(old)}", flush=True)
        results.append((name, "ANCHOR-ERROR"))
        continue
    open(UI, "w").write(s.replace(old, new))
    b = subprocess.run("cmake --build build -j8", shell=True,
                       cwd=ROOT + "/rewrite", capture_output=True, text=True)
    if b.returncode != 0:
        verdict, fails = "CAUGHT (compile error)", []
    else:
        r = subprocess.run("./build/run_tests", shell=True,
                           cwd=ROOT + "/rewrite", capture_output=True, text=True)
        out = r.stdout
        fails = [l.strip() for l in out.splitlines() if "FAIL" in l][:3]
        summ = [l for l in out.splitlines() if "tests," in l]
        green = r.returncode == 0 and summ and summ[-1].endswith("0 failed")
        verdict = "MISSED " + (summ[-1] if summ else "?") if green else \
            ("CAUGHT (crash)" if r.returncode != 0 and not fails
             else "CAUGHT " + (summ[-1] if summ else "?"))
    # restore: copy back FIRST, then verify
    shutil.copy2(SNAP + "/ui.cpp", UI)
    os.utime(UI, None)
    if md5(UI) != pristine:
        print("RESTORE-MISMATCH — ABORT", flush=True)
        sys.exit(3)
    print(f"{name}: {verdict}  {fails}", flush=True)
    results.append((name, verdict))

b = subprocess.run("cmake --build build -j8", shell=True, cwd=ROOT + "/rewrite",
                   capture_output=True, text=True)
r = subprocess.run("./build/run_tests", shell=True, cwd=ROOT + "/rewrite",
                   capture_output=True, text=True)
summ = [l for l in r.stdout.splitlines() if "tests," in l]
print("AFTER-RESTORE:", "OK " + (summ[-1] if summ else "?") if
      r.returncode == 0 and summ and summ[-1].endswith("0 failed") else
      "RED " + (summ[-1] if summ else "?"), flush=True)
caught = sum(1 for _, v in results if v.startswith("CAUGHT"))
print(f"SWEEP {caught}/{len(MUTANTS)} CAUGHT", flush=True)
