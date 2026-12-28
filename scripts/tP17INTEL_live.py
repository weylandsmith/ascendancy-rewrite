#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP17-HOTFACE-INTEL — does the Intelligence rail row have a hover face on
the SPECIES MENU (screen 7)?

Drives the LIVE production vendor session (display :9) through
r287_vncinput.py (RFB->XTEST, the only motion channel SDL accepts — r287
header law) and captures via `DISPLAY=:9 import -window root` (root 800x600,
game origin +80+100, t250 law). Protocol per tP16HOTRAIL_live.py, extended:

  S0 neutral map point (200,400)            baseline (all rows navy)
  S1 CLICK RACES centre (553,301)           opens the species menu (msg 1 p1 7)
  S2 park (200,400) INSIDE the menu         INTEL rect COLD baseline on scr 7
  S3 hover (553,325)                        Intel-EXCLUSIVE band y317-333
  S4 census hot                             (cannot be RACES: that rect ends 316)
  S5 park (200,400)                         leave-clear test
  S6 Escape                                 back to map
  S7 map baseline re-census                 sanity: map rail intact

SAFETY: exactly ONE click the whole protocol (the RACES rail button, which
only opens a screen). Inside the species menu: MOVE ONLY, never click — a
stray click on a diplomacy row could send an AI message. Escape closes.
The game is idle (no turns advance from hover/Escape).

Run: /home/hrethric/tools/revenv/bin/python scripts/tP17INTEL_live.py
"""
import os, os.path as P, subprocess, sys, time
ROOT = P.dirname(P.dirname(P.abspath(__file__)))
sys.path.insert(0, P.join(ROOT, "scripts"))
from tP17INTEL_census import crop, resolve_shift, census

OUT = P.join(ROOT, "work/r1/tP17INTEL")
os.makedirs(OUT, exist_ok=True)


def vnc(verb, *args):
    r = subprocess.run([sys.executable, P.join(ROOT, "scripts/r287_vncinput.py"),
                        verb, *[str(a) for a in args]],
                       capture_output=True, text=True, timeout=30)
    return r.returncode, (r.stdout + r.stderr).strip()[-120:]


def grab(name):
    tmp = P.join(OUT, f"{name}.png")
    r = subprocess.run(f"timeout 25 env DISPLAY=:9 import -window root {tmp}",
                       shell=True, capture_output=True, timeout=40)
    if r.returncode != 0:
        sys.exit(f"import failed: {r.stderr[:200]}")
    a = crop(tmp)
    return a


def main():
    steps = [("S0_map_neutral", None, None),
             # click y=295: inside RACES (286-316) but ABOVE the Intel rect
             # (303-333) — y301 would sit in the 14-row overlap band whose
             # z-order winner is not measured (tP16 F5.3).
             ("S1_open_races", "click", (553, 295)),
             ("S2_scr7_cold", "move", (200, 400)),
             ("S3_scr7_hover", "move", (553, 325)),
             ("S4_scr7_hoverB", "move", (500, 320)),
             ("S5_scr7_leave", "move", (200, 400)),
             ("S6_map_back", "key", ("Escape",)),
             ("S7_map_neutral", "move", (200, 400))]
    results = {}
    for name, verb, arg in steps:
        if verb:
            rc, msg = vnc(verb, *arg)
            print(f"{name}: {verb} {arg} rc={rc} {msg}")
            time.sleep(1.5 if verb == "click" else 1.2)
        else:
            time.sleep(1.2)
        a = grab(name)
        sh = resolve_shift(a)
        c = census(a, sh)
        results[name] = c
        print(f"{name} shift={sh} " + "  ".join(f"{k} n={v[0]} t={v[1]}"
                                                for k, v in c.items()))
    print("\nVERDICT LOGIC (Intel-exclusive band y317-333, teal=pal150):")
    def intel_teal(n): return results[n]["INTEL_ONLY"][1]
    cold, hot, hotB, leave = (intel_teal("S2_scr7_cold"),
                              intel_teal("S3_scr7_hover"),
                              intel_teal("S4_scr7_hoverB"),
                              intel_teal("S5_scr7_leave"))
    print(f"  intel-band teal: cold={cold} hover(553,325)={hot} "
          f"hover(500,320)={hotB} leave={leave}")
    if cold < 100 and (hot > 300 or hotB > 300):
        print("  => HOVER FACE PRESENT on screen 7 (teal appears under pointer)")
        print("     leave-clear:" , "YES" if leave < 100 else "NO (persists)")
    elif cold < 100 and hot < 100 and hotB < 100:
        print("  => NO HOVER FACE for Intelligence on screen 7 (negative witness)")
    else:
        print("  => AMBIGUOUS: cold baseline not clean or partial teal; "
              "inspect frames")


if __name__ == "__main__":
    main()
