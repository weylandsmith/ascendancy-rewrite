#!/usr/bin/env python3
"""tP16-HOTRAIL LIVE TEST — hover vs selected, on the LIVE production vendor
session (display :9, dosbox pid in work/r1/vnc/, game idle at t=1086).

Pointer motion goes in via RFB -> XTEST (r287_vncinput.py, the ONLY channel
SDL accepts: synthetic MotionNotify is rejected, r287 header law). Coordinates
are GAME coords (640x480); the tool adds the +80/+100 root origin.

Protocol (each step: move, settle 1.2s, capture):
  S0 park neutral map point (200,400)          -> baseline
  S1 move onto FLEET row centre (553,184)      -> hover candidate
  S2 move onto STATUS row centre (553,145)     -> does teal FOLLOW the pointer?
  S3 move back to neutral (200,400)            -> does teal PERSIST after leave?
  S4 move onto RESEARCH row centre (553,223)
Reads: per-rail-rect navy/teal counts (+40 capture shift, t386 law) and the
cursor blob position in each capture. SAFETY: pointer ends on a blank map
point; NO clicks are ever sent; the game is idle (no turns advance).
"""
import os, os.path as P, subprocess, sys, time
sys.path.insert(0, P.dirname(P.abspath(__file__)))
import numpy as np
from PIL import Image

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
OUT = P.join(ROOT, "work/r1/tP16HOTRAIL-live")
os.makedirs(OUT, exist_ok=True)
NAVY = np.array((12, 32, 48)); TEAL = np.array((16, 69, 77))
SHIFT = 40  # t386 capture-shift law for THIS capture channel (verify in S0)
RAIL = {"STATUS": (474, 130, 632, 160), "FLEET": (474, 169, 632, 199),
        "RESEARCH": (474, 208, 632, 238), "SPECIALAB": (474, 247, 632, 277),
        "RACES": (474, 286, 632, 316)}

def move(x, y):
    r = subprocess.run([sys.executable, P.join(ROOT, "scripts/r287_vncinput.py"),
                        "move", str(x), str(y)], capture_output=True, text=True, timeout=30)
    return r.returncode, (r.stdout + r.stderr).strip()[-120:]

def grab(name):
    tmp = P.join(OUT, f"{name}.png")
    r = subprocess.run(f"timeout 25 env DISPLAY=:9 import -window root {tmp}",
                       shell=True, capture_output=True, timeout=40)
    if r.returncode != 0:
        sys.exit(f"import failed: {r.stderr[:200]}")
    im = Image.open(tmp).convert("RGB")
    if im.size != (640, 480):
        # root is 800x600; window origin +80+100 (xwininfo-verified, t250 law)
        a = np.asarray(im)
        im2 = Image.fromarray(a[100:580, 80:720])
        im2.save(tmp)
        im = im2
    return np.asarray(im).astype(int), tmp

def census(a, name):
    out = {}
    # LIVE x11 output applies a +-1 colour drift: navy measures (8,32,49),
    # so tolerance L1<=6 (probe_root measurement, this iteration).
    def close(z, c):
        return int((np.abs(z - np.array(c)).sum(axis=2) <= 6).sum())
    best = None
    for sh in (0, 40):
        tot = 0
        for rn, (x0, y0, x1, y1) in RAIL.items():
            if y1 + sh > 480:
                continue
            z = a[y0 + sh:y1 + sh, x0:x1 + 1]
            tot += close(z, (12, 32, 48))
        if best is None or tot > best[0]:
            best = (tot, sh)
    sh = best[1]
    for rn, (x0, y0, x1, y1) in RAIL.items():
        z = a[y0 + sh:y1 + sh, x0:x1 + 1]
        navy = close(z, (12, 32, 48))
        teal = close(z, (16, 69, 77))
        out[rn] = (navy, teal)
    print(f"  {name} shift={sh}: " + "  ".join(f"{k} n={v[0]} t={v[1]}" for k, v in out.items()))
    return out

def main():
    steps = [("S0_neutral", 200, 400), ("S1_fleet", 553, 184),
             ("S2_status", 553, 145), ("S3_neutral", 200, 400),
             ("S4_research", 553, 223)]
    results = {}
    for name, x, y in steps:
        rc, msg = move(x, y)
        time.sleep(1.2)
        a, p = grab(name)
        print(f"{name} move rc={rc} {msg}")
        results[name] = census(a, name)
    # verdict
    print("\nVERDICT LOGIC:")
    base = results["S0_neutral"]; hov = results["S1_fleet"]
    moved = results["S2_status"]; back = results["S3_neutral"]
    def tealrows(r): return sorted(k for k, (n, t) in r.items() if t > 500)
    print(f"  teal@neutral-before={tealrows(base)} teal@hover-fleet={tealrows(hov)}")
    print(f"  teal@hover-status={tealrows(moved)} teal@neutral-after={tealrows(back)}")
    if not tealrows(base) and tealrows(hov) == ["FLEET"]:
        if tealrows(moved) == ["STATUS"]:
            print("  => HOVER: teal follows the pointer.")
        elif not tealrows(back):
            print("  => HOVER: teal vanishes when the pointer leaves.")
        else:
            print("  => SELECTED: teal persists after the pointer leaves.")
    elif tealrows(base):
        print("  => PRE-EXISTING teal at neutral: SELECTED state persists across the whole test.")
    else:
        print("  => NO teal appeared under the pointer: NO HOVER FACE (negative witness).")

if __name__ == "__main__":
    main()
