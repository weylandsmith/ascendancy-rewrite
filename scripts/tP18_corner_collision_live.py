#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP18 — does the VENDOR's corner "Exit" popup collide with RACE7CONTROL?

Found while witnessing the port: the port's t419 corner popup (kCornerProbePx =
24, a LABELLED PORT DEFAULT — exitpopup.h:34 says "no vendor capture covers the
corner probe") fires when the pointer is within 24 px of both a horizontal and a
vertical screen edge, and paints a 78x47 glyph flush to the corner
(exitpopup.h exitPopupRect). Slot 7's rect is 611,449-627,465 on a 640x480
field, so its lower-right region (x>=616 AND y>=456) is INSIDE that probe box:
the port painted "Exit <ESC>" over slots 5-7 when probed at (619,457).

THE QUESTION IS VENDOR BEHAVIOUR: does the original also pop the corner glyph
there (in which case the port matches and the strip simply cannot be hovered at
its lower-right), or not (in which case the port's 24 px default swallows part
of a control the vendor keeps hoverable)?

LIVE VENDOR, display :9, MOTION ONLY (never click — a click on the corner glyph
performs the Escape action, and a click on a slot sends msg 62 and toggles a
race filter). Probe points:
  (619,457) INSIDE the port's corner box (dx=21, dy=23 from the 640x480 corner)
  (619,450) slot 7 but OUTSIDE the box (dy=30 > 24)
  (612,449) slot 7 top-left corner (dx=28, dy=31 — outside the box)
  (200,400) park (baseline)
Detector: the corner glyph's own colours. A popup in the bottom-right corner
paints a large navy field + white glyph text + green text into x>562, y>433;
the strip's own backdrop there is the k19 chrome (idx200 grey-teal (77,113,117)
dominant, per the t425b decode) with the slot faces. So count px matching the
popup navy (12,32,48) and the glyph white (255,255,255) in the corner box.

Run: /home/hrethric/tools/revenv/bin/python scripts/tP18_corner_collision_live.py
"""
import os, os.path as P, subprocess, sys, time
import numpy as np
from PIL import Image

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
OUT = P.join(ROOT, "work/r1/tP18corner")
os.makedirs(OUT, exist_ok=True)
NAVY, WHITE, GREEN = (12, 32, 48), (255, 255, 255), (117, 231, 8)
# The port's bottom-right glyph rect on a 640x480 field: 562,433 - 639,479.
BOX = (562, 433, 640, 480)
SLOT7 = (611, 449, 628, 466)


def vnc(verb, *args):
    return subprocess.run([sys.executable, P.join(ROOT, "scripts/r287_vncinput.py"),
                           verb, *[str(a) for a in args]],
                          capture_output=True, text=True, timeout=30)


def grab(name):
    tmp = P.join(OUT, f"{name}.png")
    subprocess.run(f"timeout 25 env DISPLAY=:9 import -window root {tmp}",
                   shell=True, capture_output=True, timeout=40)
    return np.asarray(Image.open(tmp).convert("RGB")).astype(int)[100:580, 80:720]


def close(a, c, tol=8):
    return int((np.abs(a - np.array(c)).sum(axis=2) <= tol).sum())


STEPS = [("A_park", (200, 400)), ("B_corner_inbox", (619, 457)),
         ("C_slot7_dy30", (619, 450)), ("D_slot7_topleft", (612, 449)),
         ("E_park_again", (200, 400))]
frames = {}
for name, (x, y) in STEPS:
    r = vnc("move", x, y)
    print(f"{name}: move {(x,y)} rc={r.returncode}", flush=True)
    time.sleep(1.3)
    frames[name] = grab(name)
    x0, y0, x1, y1 = BOX
    box = frames[name][y0:y1, x0:x1]
    s7 = frames[name][SLOT7[1]:SLOT7[3], SLOT7[0]:SLOT7[2]]
    print(f"   corner box {BOX}: navy={close(box, NAVY):5} white={close(box, WHITE):5} "
          f"green={close(box, GREEN):4} | slot7 rect: navy={close(s7, NAVY):4} "
          f"facepx={int((np.abs(s7 - s7.reshape(-1,3)[0]).sum(axis=1) > 6).sum())}")
print("\nREAD: a corner POPUP shows as a large NAVY field + white/green glyph px")
print("in the corner box that are ABSENT in the park frame. If B pops and C/D do")
print("not, the vendor's corner probe is ~ the port's 24 px default and slot 7's")
print("lower-right genuinely cannot be hovered in the vendor either.")
