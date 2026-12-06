#!/usr/bin/env python3
"""tSYS2-SUN probe 2: (a) which star is displayed in the t338 state-16 shot
(header name ink pal19 (0,170,81) band x505..600 y8..20 -> match against the
save's 50 star names); (b) fit the displayed stalk bottoms to the save-side
geometry hypotheses.

Camera law (docs/re/_wip_tSYSSCR2.md F9, t338-capture fit):
  y = H + zs*B/(DC+Y), x = cx + zs*(y-H)*s0*X ; H=-4.50 B=15831.7 DC=48.60
  R=13.98 s0=0.04843 cx=238. Screen->plane inverse: Y = zs*B/(y-H) - DC,
  X = (x-cx)/((y-H)*s0).

Hypotheses for a body's stalk-bottom plane position p (2D):
  H1 p = (pair - star_xy)/Gx            (orbit pair relative to star, scaled)
  H2 p = R(theta) . ((pair - star_xy)/Gx) (plus a single global yaw)
  H3 p = pair/Gx (galacto-centred, no star subtraction)
Stalk bottoms measured F8 (x,ybot): sun (236,322); planets (143,265)
(163,275) (179,284) (204,448) (217,364) (244,301) (395,278).
"""
import os, sys, struct, math
import numpy as np
from PIL import Image
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = os.path.join(RUN, "10_state16_screen.png")

# ---- (a) header name identification -------------------------------------
im = Image.open(IMG).convert("RGB"); px = im.load()
# pal19 green (0,170,81) per tSYSSCR-1 F12; collect columns with green ink
cols = {}
for x in range(500, 610):
    n = 0
    for y in range(8, 22):
        r, g, b = px[x, y]
        if abs(r-0) < 60 and abs(g-170) < 70 and abs(b-81) < 70:
            n += 1
    if n: cols[x] = n
xs = sorted(cols)
print("green-ink columns x500..610:", xs[:5], "...", xs[-5:] if xs else "NONE", "n_cols", len(xs))
# crude glyph-column signature: run-length of ink columns
runs = []
if xs:
    s = xs[0]; p = xs[0]
    for x in xs[1:]:
        if x == p + 1: p = x
        else: runs.append((s, p)); s = x; p = x
    runs.append((s, p))
print("glyph column runs:", runs)

# ---- save side -----------------------------------------------------------
slots = load_slots(RUN, idx=None)
fname, mem, H = [s for s in slots if s[0] == "56.sav"][0]
names = find_star_names(mem, H)
stars = {}
for p, nm in names:
    sx, sy = struct.unpack_from("<2f", mem, p + H - 0x14)
    ptrs = struct.unpack_from("<5I", mem, p + H + 0x2A)
    planets = []
    for q in ptrs:
        if q == 0: continue
        m = q + 0x88 + 0x24
        if not (0 <= m < len(mem)): continue
        z = mem[m:m+30].find(b"\x00")
        pn = mem[m:m+(z if 0 <= z <= 25 else 0)].decode("ascii", "replace")
        if not pn.startswith(nm): continue
        ox = struct.unpack_from("<f", mem, m + 0x57)[0]
        oy = struct.unpack_from("<f", mem, m + 0x5f)[0]
        planets.append((pn, ox, oy))
    stars[nm] = ((sx, sy), planets)

# name-length cross-check: header band width
band = (xs[-1] - xs[0] + 1) if xs else 0
print("header ink span px:", band)
for nm, ((sx, sy), pl) in sorted(stars.items()):
    print(f"{nm:14s} len={len(nm):2d} nplanets={len(pl)} star=({sx:8.1f},{sy:8.1f})")
