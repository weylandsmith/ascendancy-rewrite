#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19-CORNERPROBE — CONFIRMATION SWEEP with a paint-lag control.

Why a second sweep: the first run (scripts/tP19_corner_glyph_live.py) used its
FIRST probe (0,0) as the baseline frame, and the glyph was ABSENT there but
PRESENT on the second visit to the same pixel (TL box: 0 lime px at base_tl,
90 lime px at back_tl). Either the first move event had not been pumped when
that frame was grabbed, or the glyph latches a frame late. Either way the
baseline was contaminated, so this sweep parks at a NEUTRAL point before every
corner and grabs TWICE per corner (early/late) to separate lag from truth.

MEASURED ALREADY (this task, do not re-derive):
  * the corner index [core+0x24da8] is nonzero at EXACTLY the four corner
    pixels, 13/13 probes with all three guards clean
    (scripts/tP19_corner_index_live.py, work/r1/tP19CORNER_index_live.out);
  * the static predicate is equality, not a band
    (scripts/tP19CORNER_probe.py, fn_0x54650 0x5473b..0x54783).
WHAT THIS SWEEP SETTLES: which corners actually PAINT the 78x47 glyph, where
the painted bbox sits relative to the cursor (the anchor), and whether the top
right corner really renders nothing (first sweep: 2 px/row at x638-639 = the
cursor arrow only, zero lime).

MOTION ONLY — a LEFT BUTTON HELD with the corner index != -1 pops a screen
state (fn_0x549d1..0x54a1c -> fn_0x57020).

Run: /home/hrethric/tools/revenv/bin/python scripts/tP19_corner_glyph_confirm.py
"""
import os, os.path as P, subprocess, sys, time
import numpy as np
from PIL import Image

ROOT = P.dirname(P.dirname(P.abspath(__file__)))
OUT = P.join(ROOT, "work/r1/tP19corner3")
os.makedirs(OUT, exist_ok=True)
LIME = (116, 228, 8)
PARK = (300, 300)
CORNERS = [("TL", 0, 0), ("TR", 639, 0), ("BL", 0, 479), ("BR", 639, 479)]


def vnc(x, y):
    return subprocess.run([sys.executable, P.join(ROOT, "scripts/r287_vncinput.py"),
                           "move", str(x), str(y)],
                          capture_output=True, text=True, timeout=30)


def grab(name):
    tmp = P.join(OUT, f"{name}.png")
    subprocess.run(f"timeout 25 env DISPLAY=:9 import -window root {tmp}",
                   shell=True, capture_output=True, timeout=40)
    return np.asarray(Image.open(tmp).convert("RGB")).astype(int)[100:580, 80:720]


def lime_px(f):
    ys, xs = np.where(np.abs(f - np.array(LIME)).sum(axis=2) <= 12)
    return len(xs), (int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())) \
        if len(xs) else None


def delta_bbox(a, b, region=None):
    d = np.abs(a - b).sum(axis=2) > 12
    if region:
        m = np.zeros_like(d)
        x0, y0, x1, y1 = region
        m[y0:y1, x0:x1] = True
        d &= m
    ys, xs = np.where(d)
    return len(xs), (int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max())) \
        if len(xs) else None


# Neutral baseline: park, settle, grab. Every corner measurement is a delta
# against THIS frame after returning to the same park, so a mid-map animation
# cannot masquerade as a glyph.
vnc(*PARK); time.sleep(2.0)
base = grab("park0")
print(f"park0 lime px={lime_px(base)[0]}  (must be 0: the map chrome has no lime)")

results = {}
for name, x, y in CORNERS:
    vnc(*PARK); time.sleep(1.2)
    vnc(x, y)
    time.sleep(1.4)
    early = grab(f"{name}_early")
    time.sleep(1.6)
    late = grab(f"{name}_late")
    vnc(*PARK); time.sleep(1.2)
    ctrl = grab(f"{name}_ctrl")     # back at the park: must match base
    n_late, bb_late = lime_px(late)
    n_early, bb_early = lime_px(early)
    d, dbb = delta_bbox(late, base)
    dc, _ = delta_bbox(ctrl, base)
    results[name] = (n_early, n_late, bb_late, d, dbb, dc)
    print(f"{name} ({x:3d},{y:3d})  lime early={n_early:3d} late={n_late:3d} "
          f"lime_bbox={bb_late} | delta_vs_park={d:5d} bbox={dbb} | "
          f"return-to-park delta={dc}", flush=True)

print("\nANCHOR READ (painted glyph bbox vs the cursor pixel):")
for name, x, y in CORNERS:
    n_e, n_l, bb, d, dbb, dc = results[name]
    if bb:
        print(f"  {name}: cursor ({x},{y}) lime bbox {bb} "
              f"-> lime offset from cursor ({bb[0]-x},{bb[1]-y})..({bb[2]-x},{bb[3]-y})")
    else:
        print(f"  {name}: cursor ({x},{y}) NO GLYPH (lime 0 early and late)")
print("\nA return-to-park delta of ~0 means the map is static and the deltas above")
print("are the glyph. lime bbox 78x47-ish flush to the corner = the vendor's")
print("anchor posture; lime 0 = that corner renders nothing for its shape id.")
