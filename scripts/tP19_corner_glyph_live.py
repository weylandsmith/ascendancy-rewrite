#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19-CORNERPROBE — WHICH corners actually PAINT the "Exit <ESC>" glyph?

Follow-up to tP19_corner_index_live.py, which measured (13/13, guards clean)
that the vendor's corner INDEX [core+0x24da8] is nonzero at EXACTLY the four
corner pixels (0,0)=0 (639,0)=1 (0,479)=2 (639,479)=3 and -1 everywhere else.

The index drives fn_0x5a1e4 -> fn_0x30a60 with shape id = index+4 (0x5479d
`lea edx,[eax+4]`), i.e. mouse.shp k4..k7. The FIRST frame census of this task
found the glyph PAINTING at the top-left corner (3438 px changed, 90 lime px in
the 78x47 TL box) and NOT at the bottom-right (4 px = the cursor arrow alone).
This script censuses ALL FOUR corners plus near-corner controls, because the
port's own shape library refuses k5..k7 on the canonical dims gate and only
decodes them via the t367 corner-anchor fallback (exitpopup.h ART section) — if
the VENDOR likewise renders nothing for shapes 5/6/7, the vendor's observable
corner glyph is TOP-LEFT ONLY, and the port's bottom-right glyph is invented.

Detector: the glyph's lime text. Decoded k5 plane
(work/r1/d1page/img/mouse_k5.png, 312x188 = 4x of 78x47) holds 1440 lime
(116,228,8) px, i.e. 90 lime px at 1:1 — so a full glyph on screen measures 90.
The map chrome around all four corners contains no lime (censused: the BR box's
top colours are (0,0,0)/(8,12,16)/(99,97,99)/(74,113,115)).

MOTION ONLY. A LEFT BUTTON HELD while the corner index != -1 pops a screen
state (fn_0x549d1..0x54a1c -> fn_0x57020), so clicking is forbidden.

Run: /home/hrethric/tools/revenv/bin/python scripts/tP19_corner_glyph_live.py
"""
import os, os.path as P, subprocess, sys, time
import numpy as np
from PIL import Image

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
OUT = P.join(ROOT, "work/r1/tP19corner2")
os.makedirs(OUT, exist_ok=True)
LIME, NAVY = (116, 228, 8), (12, 32, 48)
BOXES = {"TL": (0, 0, 78, 47), "TR": (562, 0, 640, 47),
         "BL": (0, 433, 78, 480), "BR": (562, 433, 640, 480)}

PROBES = [("base_tl", 0, 0),          # baseline AT a corner: the cursor arrow
                                          # is then inside the TL box, so the
                                          # arrow's white px cannot pollute any
                                          # corner's delta (tP19 lesson: park at
                                          # 200,400 and every corner box shows
                                          # the arrow moving in/out).
          ("tl_in1", 1, 1), ("tl_in5", 5, 5), ("tl_in24", 23, 23),
          ("tr_exact", 639, 0), ("tr_in1", 638, 1), ("tr_in24", 616, 1),
          ("bl_exact", 0, 479), ("bl_in1", 1, 478), ("bl_in24", 1, 456),
          ("br_exact", 639, 479), ("br_in1", 638, 478),
          ("br_slot7", 619, 457),
          ("back_tl", 0, 0)]           # leave-clear control: identical to
                                       # base_tl if nothing latched


def vnc(x, y):
    return subprocess.run([sys.executable, P.join(ROOT, "scripts/r287_vncinput.py"),
                           "move", str(x), str(y)],
                          capture_output=True, text=True, timeout=30)


def grab(name):
    tmp = P.join(OUT, f"{name}.png")
    subprocess.run(f"timeout 25 env DISPLAY=:9 import -window root {tmp}",
                   shell=True, capture_output=True, timeout=40)
    return np.asarray(Image.open(tmp).convert("RGB")).astype(int)[100:580, 80:720]


def lime_bbox(f, box):
    x0, y0, x1, y1 = box
    s = f[y0:y1, x0:x1]
    ys, xs = np.where(np.abs(s - np.array(LIME)).sum(axis=2) <= 12)
    if not len(xs):
        return 0, None
    return len(xs), (int(xs.min()) + x0, int(ys.min()) + y0,
                     int(xs.max()) + x0, int(ys.max()) + y0)


frames = {n: (vnc(x, y), time.sleep(1.4), grab(n))[2] for n, x, y in PROBES}
base = frames["base_tl"]
print("baseline frame = base_tl (0,0). NOTE the lime COUNT below is ABSOLUTE, "
      "not a delta: the cursor arrow contains no lime px, so lime is a direct "
      "glyph detector even with the arrow in frame. 'chg' is the delta vs "
      "base_tl, which is itself a corner (index 0) — read chg for the THREE "
      "non-baseline corners only.")

print(f"{'probe':12s} {'xy':>9s}  " + "  ".join(f"{k:>28s}" for k in BOXES))
for name, x, y in PROBES:
    f = frames[name]
    cells = []
    for k, b in BOXES.items():
        chg = int((np.abs(f[b[1]:b[3], b[0]:b[2]] -
                          base[b[1]:b[3], b[0]:b[2]]).sum(axis=2) > 12).sum())
        n, bb = lime_bbox(f, b)
        cells.append(f"chg={chg:5d} lime={n:4d} bbox={bb}")
    print(f"{name:12s} {x:4d},{y:4d}  " + "  ".join(f"{c:>28s}" for c in cells),
          flush=True)

print("\nREAD: a corner that PAINTS the glyph shows chg ~3400 with lime=90 and a")
print("lime bbox spanning the 78x47 box. lime=0/chg~4 (the cursor arrow) means")
print("that corner renders NOTHING for its shape id. The park frames bracket the")
print("run: any nonzero cell in park_again means the glyph latched and the")
print("leave-clear law is what is under test, not the extent.")
