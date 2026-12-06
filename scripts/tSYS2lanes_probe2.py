#!/usr/bin/env python3
"""tSYS2-LANES probe 2: IS THE t338 FIELD THE GALACTIC VIEW (stalks = STARS,
streaks = LANES)? Rotation-invariant test: the 5 observed stalk bottoms + the
sun at plane (0,0) must match a SET of star positions relative to Icarus up
to a single scale S (distances are rotation-invariant). Then project each
ADMITTED lane's two endpoint stars through the F9 camera and test whether the
segment covers the observed streak pixels."""
import os, sys, struct, math, itertools
import numpy as np
from PIL import Image
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = os.path.join(RUN, "10_state16_screen.png")
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
def to_plane(x, y):
    return ((x - CX) / ((y - H) * S0), B / (y - H) - DC)
def to_screen(X, Y):
    y = B / (Y + DC) + H
    return (CX + X * (y - H) * S0, y)

slots = load_slots(RUN, idx=None)
fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
DS = 0x242000 + Hh
names = find_star_names(mem, Hh)
bybase = {p - 0x1c: nm for p, nm in names}
xyz = {nm: np.array(struct.unpack_from("<3f", mem, p + Hh - 0x14)) for p, nm in names}
ic = xyz["Icarus"]
POOL = 0x16147 + DS
n = struct.unpack_from("<H", mem, 0x177d3 + DS)[0]
mask = mem[0x6774 + DS]
lanes = []
for i in range(n):
    rb = POOL + i * 39
    p0, p4 = struct.unpack_from("<2I", mem, rb)
    lanes.append((i, mem[rb + 0x20], mem[rb + 0x23], bybase.get(p0), bybase.get(p4)))
adm = [l for l in lanes if l[1] & mask]
print(f"stars {len(xyz)} lanes {n} mask 0x{mask:02x} admitted {len(adm)}")

# observed stalk bottoms (tSYS2SUN F1/F3, F9 camera plane coords)
obs_scr = [(236, 322), (163.5, 275), (179, 284), (204, 448), (217.5, 364), (244, 301)]
obs = [to_plane(x, y) for x, y in obs_scr]
obs = [np.array(o) for o in obs]
print("observed plane pts:", [(round(a[0],2), round(a[1],2)) for a in obs])
od = sorted(round(float(np.linalg.norm(o)), 2) for o in obs)
print("observed radii:", od)
# candidate stars: nearest neighbours of Icarus in each axis pair
for axes, lbl in (((0, 1), "f0f1"), ((0, 2), "f0f2")):
    rel = {nm: xyz[nm][list(axes)] - ic[list(axes)] for nm in xyz}
    rr = sorted(((float(np.linalg.norm(v)), nm) for nm, v in rel.items() if nm != "Icarus"))
    print(f"\n{lbl}: 12 nearest stars to Icarus (raw units):",
          [(nm, round(d, 1)) for d, nm in rr[:12]])
    # distance-matrix test: pick S so obs radii match star radii
    S = rr[0][0] / od[1] if od[1] else 1
    print(f"  S from nearest-star == smallest nonzero obs radius: {S:.2f} raw/plane-unit")
    # Icarus lane neighbours projected at that S
    for (i, mb, b23, a, b) in adm:
        if a == "Icarus" or b == "Icarus":
            o = b if a == "Icarus" else a
            v = rel[o] / S
            sx, sy = to_screen(*v)
            print(f"   lane{i:2d} {o:12s} rel/S=({v[0]:7.2f},{v[1]:7.2f}) -> screen ({sx:8.1f},{sy:8.1f})")
# Observed streak segments (screen) -> plane endpoints
streaks = {"left": ((141, 170), (145, 265)), "right": ((397, 219), (393, 278))}
for nm2, (p1, p2) in streaks.items():
    a = to_plane(*p1); b = to_plane(*p2)
    print(f"\nstreak {nm2}: plane {tuple(round(v,2) for v in a)} -> {tuple(round(v,2) for v in b)}"
          f"  len {math.dist(a,b):.2f}  ang {math.degrees(math.atan2(b[1]-a[1], b[0]-a[0])):.1f}")
# Which admitted lane segments (both endpoints, projected) could give these?
# Fit per-streak: for every admitted lane, solve S,theta mapping the lane's
# 2D endpoint pair onto the streak's plane segment (2 pts -> 2 eqs x2 = 4 eqs,
# 2 unknowns -> check consistency of the RATIO only).
print("\nPER-STREAK DIRECTION/RATIO MATCH (lane chord length vs streak length, ratio of |dP| to |dStar|):")
for nm2, (p1, p2) in streaks.items():
    A = np.array(to_plane(*p1)); Bp = np.array(to_plane(*p2))
    dP = Bp - A
    cands = []
    for (i, mb, b23, a, b) in adm:
        if not (a and b):
            continue
        dS = rel[b] - rel[a]
        if np.linalg.norm(dS) < 1e-6:
            continue
        s = np.linalg.norm(dP) / np.linalg.norm(dS)
        # rotation taking dS/s onto dP: angle difference
        ang = math.degrees(math.atan2(dP[1], dP[0]) - math.atan2(dS[1], dS[0]))
        ang = (ang + 180) % 360 - 180
        # with that S and rotation, where do the endpoints land relative to A?
        th = math.radians(ang)
        R = np.array([[math.cos(th), -math.sin(th)], [math.sin(th), math.cos(th)]])
        pa = R @ (rel[a] / s); pb = R @ (rel[b] / s)
        # residual of the fit (should be ~0 at both ends by construction);
        # the informative number is where the SUN (origin) sits on the line
        # and whether the segment endpoints land near observed plane pts
        cands.append((abs(ang), i, a, b, round(float(s), 4),
                      tuple(round(v, 1) for v in pa), tuple(round(v, 1) for v in pb)))
    cands.sort()
    print(f" {nm2}: best 4 by |endpoint-plane - streak-end| consistency:")
    scored = []
    for (_, i, a, b, s, pa, pb) in cands[:40]:
        err = min(math.dist(pa, A) + math.dist(pb, Bp), math.dist(pb, A) + math.dist(pa, Bp))
        scored.append((round(err, 2), i, a, b, s, pa, pb))
    scored.sort()
    for e in scored[:4]:
        print("   err", e)
