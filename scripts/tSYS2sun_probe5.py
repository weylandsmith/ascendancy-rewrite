#!/usr/bin/env python3
"""tSYS2-SUN probe 5: fit stalk bottoms to (orbit pair - star_xy) for the
DISPLAYED star with a global rotation + isotropic scale, allowing the extra
stalks to be ships (match 4 planets to any 4 of 7 observed stalks).

Closed form: s = sum(Rv_i . o_j)/sum(|Rv_i|^2); rms^2 per pair =
|o_j|^2 + s^2|Rv_i|^2 - 2 s (Rv_i . o_j).
"""
import os, sys, struct, math, itertools
import numpy as np
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
def to_plane(x, y):
    return ((x - CX) / ((y - H) * S0), B / (y - H) - DC)

# stalk bottoms re-measured from probe4 (cluster the 1-px AA columns):
# x141..145 -> ybot 265 ; x163..164 -> 275 ; x178..180 -> 284 ;
# x203..205 -> 448 ; x217..218 -> 364 ; x236 (sun) -> 322 ; x244 -> 301 ;
# x393..397 -> 278
STALKS = [(143, 265), (163.5, 275), (179, 284), (204, 448), (217.5, 364),
          (244, 301), (395, 278)]
obsA = np.array([to_plane(x, y) for x, y in STALKS])
sun = to_plane(236, 322)
print("sun stalk plane:", tuple(round(v, 3) for v in sun))

slots = load_slots(RUN, idx=None)
fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
names = find_star_names(mem, Hh)
STARS = {}
for p, nm in names:
    sx, sy = struct.unpack_from("<2f", mem, p + Hh - 0x14)
    ptrs = struct.unpack_from("<5I", mem, p + Hh + 0x2A)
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
    STARS[nm] = ((sx, sy), planets)

results = []
for nm, ((sx, sy), pl) in STARS.items():
    if len(pl) < 2: continue
    relA = np.array([[ox - sx, oy - sy] for _, ox, oy in pl])
    n = len(relA)
    for perm in itertools.permutations(range(len(obsA)), n):
        O = obsA[list(perm)]
        # vectorised over theta
        th = np.arange(0, 3600) / 10.0 * (math.pi / 180)
        c, s = np.cos(th), np.sin(th)
        # rotate all rel vectors by each theta: (n, T)
        rvx = relA[:, 0][:, None] * c[None, :] - relA[:, 1][:, None] * s[None, :]
        rvy = relA[:, 0][:, None] * s[None, :] + relA[:, 1][:, None] * c[None, :]
        dots = rvx * O[:, 0][:, None] + rvy * O[:, 1][:, None]   # n x T
        norms2 = (rvx ** 2 + rvy ** 2).sum(axis=0)               # T
        sc = dots.sum(axis=0) / np.maximum(norms2, 1e-9)
        resid = (O ** 2).sum(axis=1).sum() + (sc ** 2) * norms2 - 2 * sc * dots.sum(axis=0)
        rms = np.sqrt(np.maximum(resid, 0) / (2 * n))
        k = int(np.argmin(rms))
        results.append((float(rms[k]), nm, float(np.degrees(th[k]) % 360), float(sc[k]), perm))
results.sort()
print("top fits (rms cells, star, theta_deg, scale cells/unit, obs assignment):")
for r in results[:10]:
    rms, nm, thd, sc, perm = r
    print(f"  rms {rms:6.3f}  {nm:12s} th={thd:6.1f} s={sc:.6f}  {perm}")

# detail for best
if results and results[0][0] < 1.0:
    rms, nm, thd, sc, perm = results[0]
    sx, sy = STARS[nm][0]
    a = math.radians(thd)
    print(f"\nBEST {nm} star=({sx:.1f},{sy:.1f}) theta={thd} scale={sc:.6f}")
    for (pn, ox, oy), oi in zip(STARS[nm][1], perm):
        rx, ry = ox - sx, oy - sy
        px = (rx * math.cos(a) - ry * math.sin(a)) * sc
        py = (rx * math.sin(a) + ry * math.cos(a)) * sc
        o = obsA[oi]
        print(f"  {pn:12s} pred=({px:+7.2f},{py:+7.2f}) obs=({o[0]:+7.2f},{o[1]:+7.2f}) d={math.dist((px,py),(o[0],o[1])):.2f}")
    print("unmatched stalks:", [i for i in range(len(obsA)) if i not in perm])
