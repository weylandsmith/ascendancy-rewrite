#!/usr/bin/env python3
"""tSYS2-LANES-P probe 4 (F14 follow-up): THE KIND-3 LANE ITEM IS A DROPLINE.

Static law (work/r331_disasm.txt updater fn 0x1bfa4, kind-3 arm 0x1c607):
  source point = lane record cached triple: +8/+c/+10 if lane+0 == current
  star record (item+0x33 bit0 set at producer 0x1d662), else +0x14/18/1c.
  item+0x23 = -1 (DRAW) iff |camera-rel source| < view radius (0x1c4f2).
  SECOND ENDPOINT (0x1c7b4) = (src.x, PLANE_Y, src.z) — same x/z, y replaced
  by the plane constant [esp+0x108] = wnd+0x4f16*0.125 + wnd+0x1d22 — then
  projected. COLOUR (0x1c9a7): src.y - PLANE_Y >= 0 -> pal144 else pal114.
So the drawn line is stub -> its foot on the camera plane: a VERTICAL-in-world
dropline. This probe tests that against the t338 capture:
  (1) is the cached triple T collinear with the lane's endpoint-star delta?
  (2) what is |T|?
  (3) project T and its plane-foot through the F9 field camera with ONE scale
      S (strategic units -> plane cells) and a yaw, and fit the two observed
      streak segments (left (141,170)-(145,265), right (397,219)-(393,278)).
"""
import os, sys, struct, math, itertools
import numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = os.path.join(RUN, "10_state16_screen.png")
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0

def to_screen(X, Y):
    y = H + B / (Y + DC)
    return (CX + X * (y - H) * S0, y)

slots = load_slots(RUN, idx=None)
fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
DS = 0x242000 + Hh
names = find_star_names(mem, Hh)
bybase = {p - 0x1c: nm for p, nm in names}
xyz = {nm: np.array(struct.unpack_from("<3f", mem, p + Hh - 0x14)) for p, nm in names}
POOL = 0x16147 + DS
n = struct.unpack_from("<H", mem, 0x177d3 + DS)[0]
mask = mem[0x6774 + DS]

print(f"stars {len(xyz)}  lanes {n}  viewer mask 0x{mask:02x}")

# (1)/(2): collinearity of the cached triples with the endpoint delta
coll = par = anti = other = 0
rows = []
for i in range(n):
    rb = POOL + i * 39
    p0, p4 = struct.unpack_from("<2I", mem, rb)
    T0 = np.array(struct.unpack_from("<3f", mem, rb + 8))
    T1 = np.array(struct.unpack_from("<3f", mem, rb + 20))
    a, b = bybase.get(p0), bybase.get(p4)
    if not (a and b):
        continue
    d = xyz[b] - xyz[a]
    nT, nd = np.linalg.norm(T0), np.linalg.norm(d)
    if nd < 1e-6 or nT < 1e-6:
        continue
    cos = float(np.dot(T0, d) / (nT * nd))
    cos1 = float(np.dot(T1, d) / (nT * nd))
    if cos > 0.999: par += 1
    elif cos < -0.999: anti += 1
    else: other += 1
    rows.append((i, a, b, mem[rb+0x20], mem[rb+0x23], nT, cos, cos1))
print(f"(1) collinearity T0=lane+8 vs (B-A): parallel {par} antiparallel {anti} "
      f"other {other}  (of {len(rows)} resolvable lanes)")
print(f"(2) |T| range: {min(r[5] for r in rows):.1f} .. {max(r[5] for r in rows):.1f}")
# T1 == -T0 exact?
neg = all(np.allclose(np.array(struct.unpack_from('<3f', mem, POOL+i*39+20)),
                      -np.array(struct.unpack_from('<3f', mem, POOL+i*39+8)))
          for (i, *_r) in rows)
print("    T1 == -T0 for all resolvable lanes:", neg)

# Icarus lanes with their slot choice (lane+0 == Icarus -> use T0 else T1)
ic = xyz["Icarus"]
print("\nIcarus lanes (slot the updater would use, dir from Icarus to the far star):")
iclanes = []
for (i, a, b, mb, b23, nT, cos, cos1) in rows:
    if a == "Icarus" or b == "Icarus":
        far = b if a == "Icarus" else a
        T = np.array(struct.unpack_from("<3f", mem, POOL + i*39 + (8 if a == "Icarus" else 20)))
        d = xyz[far] - ic
        cosd = float(np.dot(T, d) / (np.linalg.norm(T) * np.linalg.norm(d)))
        adm = bool(mb & mask)
        iclanes.append((i, far, mb, b23, T, d, cosd, adm))
        print(f"  lane{i:2d} {far:12s} mask 0x{mb:02x} adm {int(adm)} b23 {b23} "
              f"|T| {np.linalg.norm(T):7.1f} |d| {np.linalg.norm(d):7.1f} cos(T,d) {cosd:+.4f}")

# (3) FIT: project stub T/S (plane point (X,Y) = horizontal components rotated
# by yaw; height z = third component / S scaled by height factor k) and its
# foot at plane height y0, vs the observed streaks.
# The F9 camera is a ground-plane pinhole: screen y = H + zs*B/(DC+Y) with Y
# the DEPTH; height enters as in fieldProject: den = (DC+Y) - C + (h-z)*tan.
kCos = 0.8660254037844387; kTan = 0.5773502691896257
h_cam = kCos / S0            # 18.705 cells
C = h_cam * kTan             # 10.800
def project(X, Y, z, zs=1.0):
    den = (DC + Y) - C + (h_cam - z) * kTan
    if den <= 1e-9: return None
    y = H + zs * B * (h_cam - z) / (h_cam * den)
    x = CX + zs * B * S0 * X / den
    return (x, y)

streaks = {"left": ((141.0, 170.0), (145.0, 265.0)),
           "right": ((397.0, 219.0), (393.0, 278.0))}
# observed streak foot (bottom end) plane coords
for nm2, (p1, p2) in streaks.items():
    for tag, (x, y) in (("top", p1), ("bot", p2)):
        Y = B / (y - H) - DC
        X = (x - CX) / ((y - H) * S0)
        print(f"streak {nm2} {tag}: screen({x:.0f},{y:.0f}) -> plane X {X:8.2f} Y {Y:8.2f}")

# Fit S (strategic units per plane cell) and the axis mapping: try the three
# axis assignments of strategic (x,y,z) -> plane (X, Y, height) and yaw sweep.
best = []
for perm in itertools.permutations(range(3)):
    for sgn in (-1, 1):
        for (nm2, (p1, p2)) in streaks.items():
            # foot of the streak bottom on the plane: Y_plane from the bottom
            # row; the stub top gives (X_top, Y_top, z_top).
            xb, yb = p2; xt, yt = p1
            Yb = B / (yb - H) - DC
            # stub point from each Icarus lane direction
            for (i, far, mb, b23, T, d, cosd, adm) in iclanes:
                v = T if cosd > 0 else -T
                # try mapping: plane X = v[perm[0]]/S, Y = v[perm[1]]/S, z = v[perm[2]]/S
                Xv, Yv, zv = v[perm[0]], v[perm[1]], v[perm[2]]
                if abs(Xv) < 1e-6: continue
                S = None
                # solve S so the stub top projects to (xt,yt) given foot row:
                # two equations, one unknown -> solve from y then check x
                for Scand in np.linspace(1.0, 200.0, 400):
                    Xp, Yp, zp = Xv/Scand, Yv/Scand, zv/Scand
                    pr = project(Xp, Yp, zp)
                    if pr is None: continue
                    e = math.dist(pr, (xt, yt))
                    if S is None or e < S[1]:
                        S = (Scand, e)
                if S and S[1] < 12.0:
                    best.append((S[1], nm2, i, far, perm, sgn, round(S[0],1)))
best.sort()
print("\n(3) dropline-stub fits (err < 12 px, top end):")
for b in best[:12]:
    print("   err %.1f px  streak %s lane%d->%s perm %s sgn %+d S %.1f" % b)
if not best:
    print("   NONE — the stub-at-fixed-radius model does not fit the observed streaks")
