#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP18-HOTFACE-RACECONTROLS — do the seven RACEnCONTROL slots have a hover face?

LIVE production vendor session (display :9), motion ONLY — ZERO clicks, so no
filter can toggle and no screen need be opened: the strip's STATE list is
"3 1 7 13" (windows.txt ln418), so it is ALREADY on screen on the map screen the
session sits on. Pointer motion goes through r287_vncinput.py (RFB->XTEST, the
only channel SDL accepts — r287 header law); captures are
`DISPLAY=:9 import -window root` (root 800x600, game origin +80+100, t250 law).

Protocol (all coords game-relative, from windows.txt ln429-435 verbatim):
  S0 park (200,400)            cold baseline (pointer far from the strip)
  S1 (487,457) SLOT 1 centre   RACE1CONTROL 479,449-495,465
  S2 (553,457) SLOT 4 centre   RACE4CONTROL 545,449-561,465
  S3 (500,457) GAP 1/2         496..500 is between slots -> per-slot test
  S4 (476,444) STRIP backdrop  inside the strip, outside every slot
  S5 (620,446) SLOT 7 corner   RACE7CONTROL 611,449-627,465 near-edge
  S6 park (200,400)            leave-clear test
  S7 park (200,200)            second cold position (drift control)

SAFETY: no clicks, no keys. Hovering a slot can only set a hover/paint state;
the filter toggle is SENDMESSAGE 62 which fires on CLICK only. The game is idle
(t=1086, no turns advance). Pointer is parked off-UI at the end.

Run: /home/hrethric/tools/revenv/bin/python scripts/tP18RACECTRL_live.py
"""
import os, os.path as P, subprocess, sys, time
ROOT = P.dirname(P.dirname(P.abspath(__file__)))
sys.path.insert(0, P.join(ROOT, "scripts"))
from tP18RACECTRL_census import crop, shift_resolve, census

OUT = P.join(ROOT, "work/r1/tP18RACECTRL")
os.makedirs(OUT, exist_ok=True)


def vnc(verb, *args):
    r = subprocess.run([sys.executable, P.join(ROOT, "scripts/r287_vncinput.py"),
                        verb, *[str(a) for a in args]],
                       capture_output=True, text=True, timeout=30)
    return r.returncode, (r.stdout + r.stderr).strip()[-100:]


def grab(name):
    tmp = P.join(OUT, f"{name}.png")
    r = subprocess.run(f"timeout 25 env DISPLAY=:9 import -window root {tmp}",
                       shell=True, capture_output=True, timeout=40)
    if r.returncode != 0:
        sys.exit(f"import failed: {r.stderr[:200]}")
    return crop(tmp)


STEPS = [("S0_cold_park200x400", None, None),
         ("S1_slot1",   "move", (487, 457)),
         ("S2_slot4",   "move", (553, 457)),
         ("S3_gap1_2",  "move", (500, 457)),
         ("S4_backdrop", "move", (476, 444)),
         ("S5_slot7",   "move", (620, 446)),
         ("S6_leave_park", "move", (200, 400)),
         ("S7_cold_park200x200", "move", (200, 200))]

frames = {}
for name, verb, arg in STEPS:
    if verb:
        rc, msg = vnc(verb, *arg)
        print(f"{name}: {verb} {arg} rc={rc} {msg}", flush=True)
        time.sleep(1.2)
    else:
        time.sleep(1.2)
    frames[name] = grab(name)
    print(f"{name}: grabbed", flush=True)

REF = "S0_cold_park200x400"
for name in frames:
    print(f"\n#### {name} (ref {REF})")
    census(P.join(OUT, name + ".png"), P.join(OUT, REF + ".png"))
print("\nVERDICT LOGIC: a slot has a hover face iff its `diff` is large with a")
print("consistent cold->hot colour pair while the OTHER slots stay diff~0, and")
print("the gap/backdrop frames stay diff~0 (per-slot, not strip-level).")
