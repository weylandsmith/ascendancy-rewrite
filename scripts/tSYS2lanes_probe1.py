#!/usr/bin/env python3
"""tSYS2-LANES probe 1: (A) lane endpoint law — the draw path projects
ENDPOINT STAR RECORD +8 (the star's own xyz triple) per disasm 0x28603/
0x28619; the cached f32 pairs at lane +8..+0x1c are NOT read by the drawer.
Test what the cached pair IS, and whether the two diagonal streaks are the
projections of Icarus's lane-endpoint stars. (B) mask: the viewer mask lives
at DATA-segment 0x6774 (ships.md: image 0x89324 IS payload 0x6774 — reading
B+0x82bb0+0x89324 double-offsets; probe9 fell into this trap). (C) palette
indices of the streak pixels vs the 0x29bb0 colour-law bases."""
import os, sys, struct, math
import numpy as np
from PIL import Image
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = os.path.join(RUN, "10_state16_screen.png")
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
def to_plane(x, y):
    Y = B / (y - H) - DC
    X = (x - CX) / ((y - H) * S0)
    return X, Y
def to_screen(X, Y):
    y = B / (Y + DC) + H
    x = CX + X * (y - H) * S0
    return x, y

slots = load_slots(RUN, idx=None)
fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
DS = 0x242000 + Hh
names = find_star_names(mem, Hh)
bybase = {p - 0x1c: nm for p, nm in names}
starxyz = {nm: struct.unpack_from("<3f", mem, p + Hh - 0x14) for p, nm in names}
POOL = 0x16147 + DS
n = struct.unpack_from("<H", mem, 0x177d3 + DS)[0]
mask_wrong = mem[0x89324 + DS]
mask_right = mem[0x6774 + DS]
print("lane count", n, "mask@img0x89324+DS(double-offset)=0x%02x  mask@data0x6774+DS=0x%02x" % (mask_wrong, mask_right))
ic = starxyz["Icarus"]
rows = []
for i in range(n):
    rb = POOL + i * 39
    p0, p4 = struct.unpack_from("<2I", mem, rb)
    n0, n4 = bybase.get(p0), bybase.get(p4)
    f = struct.unpack_from("<6f", mem, rb + 8)
    w21 = struct.unpack_from("<H", mem, rb + 0x21)[0]
    b23 = mem[rb + 0x23]; mb = mem[rb + 0x20]
    rows.append((i, mb, w21, b23, n0, n4, f))
adm = [r[0] for r in rows if r[1] & mask_right]
print("admitted lanes by mask:", len(adm), adm[:80])
print("admitted touching Icarus:", [(r[0], r[4], r[5], hex(r[1]), r[2], hex(r[3]))
      for r in rows if (r[1] & mask_right) and (r[4] == "Icarus" or r[5] == "Icarus")])

h1 = h2 = h3 = 0
for (i, mb, w21, b23, n0, n4, f) in rows:
    if not (n0 and n4):
        continue
    a = np.array(starxyz[n0]); b = np.array(starxyz[n4])
    c = np.array(f[:3]); d = np.array(f[3:])
    if np.allclose(c, a, atol=1.0) and np.allclose(d, b, atol=1.0): h1 += 1
    if np.allclose(c, a - b, atol=1.0) or np.allclose(c, b - a, atol=1.0): h2 += 1
    if np.allclose(c + d, 0, atol=0.01): h3 += 1
print("cached==(A,B):", h1, " cached[0:3]==A-B/B-A:", h2, " negation-pairs:", h3, "of", n)
for (i, mb, w21, b23, n0, n4, f) in rows[:6]:
    if not (n0 and n4):
        continue
    a = np.array(starxyz[n0]); b = np.array(starxyz[n4]); c = np.array(f[:3])
    print(f" rec{i:2d} |c|={np.linalg.norm(c):8.1f} |A-B|={np.linalg.norm(b-a):7.1f} unit(A-B)={(b-a)/np.linalg.norm(b-a)} c={c}")

im = Image.open(IMG).convert("RGB"); px = im.load()
def is_yellow(r, g, b):
    return g > 170 and r > 120 and b < 120 and g > b + 80 and r < g + 40
pal = np.frombuffer(mem[Hh + 0x83579: Hh + 0x83579 + 768], dtype=np.uint8).reshape(256, 3).astype(int)
def palidx(r, g, b):
    d = ((pal - np.array([r, g, b])) ** 2).sum(axis=1)
    return int(d.argmin()), int(d.min())
streaks = {"left": (139, 148, 170, 270), "right": (391, 400, 215, 283)}
for nm2, (x0, x1, y0, y1) in streaks.items():
    pts = [(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1) if is_yellow(*px[x, y])]
    idxs = {}
    for (x, y) in pts:
        pi, dd = palidx(*px[x, y])
        idxs[pi] = idxs.get(pi, 0) + 1
    top = sorted(idxs.items(), key=lambda kv: -kv[1])[:8]
    yt = min(p[1] for p in pts); yb = max(p[1] for p in pts)
    print(nm2, "px", len(pts), "ytop", yt, "ybot", yb, "palidx top", top)
    for yy in (yt, yb):
        xs = [p[0] for p in pts if p[1] == yy]
        xc = (min(xs) + max(xs)) / 2
        print(f"   y={yy} x={xc:.1f} -> plane {tuple(round(v,2) for v in to_plane(xc, yy))}")

lanes = [r for r in rows if (r[1] & mask_right) and (r[4] == "Icarus" or r[5] == "Icarus")]
print("\nprojection of Icarus lane endpoints (plane = rel*s, which axes?):")
for (i, mb, w21, b23, n0, n4, f) in lanes:
    other = starxyz[n4] if n0 == "Icarus" else starxyz[n0]
    nm_other = n4 if n0 == "Icarus" else n0
    rel = np.array(other) - np.array(ic)
    for lbl, (X, Y) in (("xz", (rel[0], rel[2])), ("xy", (rel[0], rel[1])), ("zy", (rel[2], rel[1]))):
        sx, sy = to_screen(X, Y)
        print(f"  rec{i:2d} {nm_other:10s} {lbl} rel=({X:7.1f},{Y:7.1f}) -> screen ({sx:7.1f},{sy:7.1f})")
