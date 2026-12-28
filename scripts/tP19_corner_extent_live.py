#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19-CORNERPROBE — LIVE witness of the vendor's corner-probe EXTENT.

THE QUESTION (docs/re/_wip_tP18RACECTRL.md F11). The port paints the
"Exit <ESC>" glyph when the cursor is within kCornerProbePx = 24 px of BOTH
edges of a corner — a LABELLED PORT DEFAULT (exitpopup.h:34 "no vendor capture
covers the corner probe"). The 78x47 glyph flush to the bottom-right corner
(562,433)-(639,479) then covers 3 of the 7 RACECONTROLS filter slots.

THE STATIC ANSWER (scripts/tP19CORNER_probe.py, this task, F1 in
docs/re/_wip_tP19CORNERPROBE.md): the vendor's corner index at
fn_0x54650 0x5473b..0x54783 is an EXACT-PIXEL EQUALITY test — `test X,0`,
`cmp X,0x27f`, `test Y,0`, `cmp Y,0x1df` with NO subtraction and NO threshold
immediate — so the corner index is non-(-1) at EXACTLY FOUR PIXELS of 640x480.
The effect (fn_0x5a1e4 -> fn_0x30a60, cursor-shape set) is a CURSOR SHAPE
(mouse.shp k4..k7, corner-anchored 78x47), not a painted overlay.

THIS SCRIPT IS THE LIVE CONFIRMATION, and it also measures what the static read
cannot: whether the glyph rides the cursor (so it is visible at any position
where the corner index fires, and its pixels MOVE with the pointer) versus
being painted flush to the corner as the port does.

PROTOCOL: display :9, RFB->XTEST MOTION ONLY. Never click: per fn_0x549d1..
0x54a1c a LEFT BUTTON HELD while the corner index != -1 pops the screen state
(fn_0x57020), and a click on a race slot sends msg 62 and toggles a filter.

Detector = the glyph's own palette (work/r1/d1page/img/mouse_k5.png colour
census: navy (12,32,48) field 28400 px, lime (116,228,8) text 1440 px). Lime is
the discriminator — the map chrome around the bottom-right corner has no lime
in it, so lime px in the corner box == the glyph is on screen.

Run: /home/hrethric/tools/revenv/bin/python scripts/tP19_corner_extent_live.py
"""
import os, os.path as P, subprocess, sys, time
import numpy as np
from PIL import Image

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
OUT = P.join(ROOT, "work/r1/tP19corner")
os.makedirs(OUT, exist_ok=True)
NAVY, WHITE, LIME = (12, 32, 48), (255, 255, 255), (116, 228, 8)
# The port's bottom-right glyph rect on a 640x480 field: 562,433 - 639,479.
BOX = (562, 433, 640, 480)
# The three race slots the port's 24 px probe swallows (RACECONTROLS slots
# 5/6/7, windows.txt ln429-435: 567,449-583,465 / 589,449-605,465 /
# 611,449-627,465).
SLOT5, SLOT6, SLOT7 = (567, 449, 584, 466), (589, 449, 606, 466), (611, 449, 628, 466)

# Probe grid over the bottom-right corner. The static law predicts the glyph
# ONLY at (639,479); the port's default paints it across the whole 24x24 box.
PROBES = [("park", 200, 400),
          ("corner_exact", 639, 479),
          ("in1", 638, 478), ("in2", 637, 477), ("in4", 636, 476),
          ("in5", 635, 475), ("in8", 632, 472), ("in10", 630, 470),
          ("in15", 625, 465), ("in20", 620, 460),
          ("slot7_c", 619, 457),          # the port's tP18 F11 failing probe
          ("edge_x_only", 639, 460),      # x exact, y off -> static says NO corner
          ("edge_y_only", 620, 479),      # y exact, x off -> static says NO corner
          ("corner_x0y0", 0, 0),          # the top-left corner (index 0)
          ("park_again", 200, 400)]


def vnc(verb, *args):
    return subprocess.run([sys.executable, P.join(ROOT, "scripts/r287_vncinput.py"),
                           verb, *[str(a) for a in args]],
                          capture_output=True, text=True, timeout=30)


def grab(name):
    tmp = P.join(OUT, f"{name}.png")
    subprocess.run(f"timeout 25 env DISPLAY=:9 import -window root {tmp}",
                   shell=True, capture_output=True, timeout=40)
    # t250 window-origin law: game field = root crop [100:580, 80:720].
    return np.asarray(Image.open(tmp).convert("RGB")).astype(int)[100:580, 80:720]


def close(a, c, tol=8):
    return int((np.abs(a - np.array(c)).sum(axis=2) <= tol).sum())


def census(f):
    x0, y0, x1, y1 = BOX
    box = f[y0:y1, x0:x1]
    return (close(box, NAVY), close(box, WHITE), close(box, LIME))


frames = {}
rows = []
for name, x, y in PROBES:
    r = vnc("move", x, y)
    time.sleep(1.4)
    f = grab(name)
    frames[name] = f
    nv, wh, lm = census(f)
    s7 = f[SLOT7[1]:SLOT7[3], SLOT7[0]:SLOT7[2]]
    rows.append((name, x, y, nv, wh, lm, close(s7, NAVY)))
    print(f"{name:14s} ({x:3d},{y:3d}) rc={r.returncode} cornerbox "
          f"navy={nv:5} white={wh:4} LIME={lm:4} | slot7 navy={close(s7, NAVY):4}",
          flush=True)

base = frames["park"]
print("\n== DIFF vs the park frame (px changed inside the corner box) ==")
for (name, x, y, nv, wh, lm, s7n) in rows:
    x0, y0, x1, y1 = BOX
    d = int((np.abs(frames[name][y0:y1, x0:x1] - base[y0:y1, x0:x1]).sum(axis=2)
             > 12).sum())
    # Where did the lime px land? (a cursor shape MOVES; an overlay does not)
    ys, xs = np.where(np.abs(frames[name][y0:y1, x0:x1] - np.array(LIME))
                      .sum(axis=2) <= 8)
    span = f"lime bbox x[{xs.min()+x0}..{xs.max()+x0}] y[{ys.min()+y0}..{ys.max()+y0}]" \
        if len(xs) else "no lime"
    print(f"{name:14s} ({x:3d},{y:3d}) changed_in_box={d:6}  {span}")

print("\nREAD: static law (tP19CORNER_probe.py F1) predicts LIME px ONLY at the")
print("exact corner pixel (639,479), and the glyph's lime bbox should sit at the")
print("cursor (a cursor shape rides the pointer). If lime appears at in5/in10/etc")
print("the vendor has a probe BAND and the static read is incomplete.")
