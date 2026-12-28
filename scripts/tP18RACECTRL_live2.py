#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP18 round 2 — hover ALL SEVEN RACEnCONTROL slots at their rect CENTRES.

Round 1 (tP18RACECTRL_live.py) proved a hover face exists on slots 1 and 4 and
found the confound (F3): the 17x17 slot rect is small enough that the mouse
arrow's own pixels contaminate it, and two of the six probes were aimed ABOVE
the rect top (y=444/446 vs rect y0=449) so slots 2,3,5,6,7 were never actually
hovered. Round 1 also left the FILTERED class unmeasured: cold per-slot mean
luminance is 73.1/74.3/89.7/148.2 for slots 1-4 (VISIBLE, coloured) and 33.2 for
slots 5/6/7 (FILTERED, grey per the t425b face family), and the round-1 probes
only hit visible slots.

This pass hovers every slot centre (x = 487+22i, y = 457 == (449+465)/2) with a
PARK frame between each, so each slot gets a clean cold reference and the
leave-clear is re-tested per slot. Motion only, zero clicks/keys (a click would
SENDMESSAGE 62 and TOGGLE the race filter — that would mutate the game state).

Run: /home/hrethric/tools/revenv/bin/python scripts/tP18RACECTRL_live2.py
"""
import os, os.path as P, subprocess, sys, time
ROOT = P.dirname(P.dirname(P.abspath(__file__)))
sys.path.insert(0, P.join(ROOT, "scripts"))
from tP18RACECTRL_census import crop, census

OUT = P.join(ROOT, "work/r1/tP18RACECTRL2")
os.makedirs(OUT, exist_ok=True)

PARK = (200, 400)
STEPS = []
for i in range(7):
    STEPS.append((f"HOT_slot{i+1}", "move", (487 + 22 * i, 457)))
    STEPS.append((f"PK_after_slot{i+1}", "move", PARK))


def vnc(verb, *args):
    r = subprocess.run([sys.executable, P.join(ROOT, "scripts/r287_vncinput.py"),
                        verb, *[str(a) for a in args]],
                       capture_output=True, text=True, timeout=30)
    return r.returncode, (r.stdout + r.stderr).strip()[-80:]


def grab(name):
    tmp = P.join(OUT, f"{name}.png")
    r = subprocess.run(f"timeout 25 env DISPLAY=:9 import -window root {tmp}",
                       shell=True, capture_output=True, timeout=40)
    if r.returncode != 0:
        sys.exit(f"import failed: {r.stderr[:200]}")
    return tmp


names = ["BASE_park0"]
grab("BASE_park0")
time.sleep(1.0)
for name, verb, arg in STEPS:
    rc, msg = vnc(verb, *arg)
    if rc:
        print(f"!! {name}: vnc rc={rc} {msg}", flush=True)
    grab(name)
    names.append(name)
    print(f"{name}: {verb} {arg} grabbed", flush=True)
    time.sleep(1.2)
grab("END_park")
names.append("END_park")

base = P.join(OUT, "BASE_park0.png")
print("\n=== per-frame census (ref = BASE_park0) ===")
for n in names:
    print(f"\n#### {n}")
    census(P.join(OUT, n + ".png"), base)
