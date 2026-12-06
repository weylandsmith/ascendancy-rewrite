#!/usr/bin/env python3
"""tSYS2-SUN probe 6: does the orbit-pair law hold at THE SHOT'S TURN?

For each save in the t338 bank: turn u16 @ member 0x254e10 (turn counter
law), Icarus rel vectors (pair - star_xy), fit ONE global yaw + ONE isotropic
scale to the 4 observed stalk points in radius-rank order
(obs r3.25/5.76/7.56/9.72 <-> rel r 535/1166/1194/1514). Report per-save
angle spread and fitted scale. If one save collapses the spread, that save IS
the screen state and the law + scale are MEASURED.
"""
import os, sys, struct, math
import numpy as np
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
TURN_M = 0x254e10
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
def to_plane(x, y):
    return ((x - CX) / ((y - H) * S0), B / (y - H) - DC)
STALKS = [(244, 301), (217.5, 364), (179, 284), (163.5, 275), (143, 265), (395, 278), (204, 448)]
obsA = np.array([to_plane(x, y) for x, y in STALKS])
obs_r = np.hypot(obsA[:,0], obsA[:,1])
obs_th = np.degrees(np.arctan2(obsA[:,1], obsA[:,0]))
print("obs stalks (rank by r):")
for i in np.argsort(obs_r):
    print(f"  r={obs_r[i]:6.2f} th={obs_th[i]:+7.1f}  screen {STALKS[i]}")

slots = load_slots(RUN, idx=None)
print("\nsave  turn  yaw-spread(deg)  fitted-scale  per-planet dth")
for fname, mem, Hh in sorted(slots):
    turn = struct.unpack_from("<H", mem, TURN_M)[0]
    names = find_star_names(mem, Hh)
    ic = None
    for p, nm in names:
        if nm == "Icarus":
            sx, sy = struct.unpack_from("<2f", mem, p + Hh - 0x14)
            ptrs = struct.unpack_from("<5I", mem, p + Hh + 0x2A)
            pl = []
            for q in ptrs:
                if q == 0: continue
                m = q + 0x88 + 0x24
                if not (0 <= m < len(mem)): continue
                z = mem[m:m+30].find(b"\x00")
                pn = mem[m:m+(z if 0 <= z <= 25 else 0)].decode("ascii","replace")
                if not pn.startswith("Icarus"): continue
                ox = struct.unpack_from("<f", mem, m + 0x57)[0]
                oy = struct.unpack_from("<f", mem, m + 0x5f)[0]
                pl.append((pn, ox - sx, oy - sy))
            ic = pl
            break
    if not ic or len(ic) != 4:
        print(f"{fname} turn={turn} icarus planets={len(ic) if ic else 0}"); continue
    rel = np.array([[rx, ry] for _, rx, ry in ic])
    rr = np.hypot(rel[:,0], rel[:,1])
    order = np.argsort(rr)          # rank planets by r
    oidx = np.argsort(obs_r)[:4]    # 4 innermost stalks (planets expected)
    O = obsA[oidx]; orr = np.sort(obs_r)[:4]
    ratio = orr / rr[order]
    sc = ratio.mean(); spread = ratio.std()
    pth = np.degrees(np.arctan2(rel[:,1], rel[:,0]))
    dth = np.degrees(np.arctan2(O[:,1], O[:,0])) - pth[order]
    dth = (dth + 180) % 360 - 180
    print(f"{fname} turn={turn:4d} scale={sc:.6f}+-{spread:.6f} yaw mean={dth.mean():+7.1f} spread={dth.max()-dth.min():5.1f} per={np.round(dth,1)}")
