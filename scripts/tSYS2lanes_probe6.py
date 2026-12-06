#!/usr/bin/env python3
"""tSYS2-LANES-P probe 6: does ONE proper rotation + ONE uniform scale map
the lane stub triples (strategic space, |T| = 25/22|d|+2000 EXACT 58/58) into
the field-cell frame of the t338 system-view camera, so that the two observed
streaks' solved stubs (foot on plane + height) are reproduced?

Search: 24 proper rotations (signed perms, det=+1) x 2 lane assignments;
require S_horizontal == S_height and azimuth consistency within tolerance.
"""
import os, sys, struct, math, itertools
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
kCos = 0.8660254037844387; kTan = 0.5773502691896257
h_cam = kCos / S0; C = h_cam * kTan

def project(X, Y, z, zs=1.0):
    den = (DC + Y) - C + (h_cam - z) * kTan
    if den <= 1e-9: return None
    return (CX + zs * B * S0 * X / den, H + zs * B * (h_cam - z) / (h_cam * den))

def solve_stub(xb, yb, xt, yt):
    Y = B / (yb - H) - DC
    X = (xb - CX) / ((yb - H) * S0)
    best = None
    for z in np.linspace(-40, 40, 8001):
        p = project(X, Y, z)
        if p is None: continue
        e = math.dist(p, (xt, yt))
        if best is None or e < best[3]: best = (X, Y, float(z), e)
    return best

slots = load_slots(RUN, idx=None)
fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
DS = 0x242000 + Hh
names = find_star_names(mem, Hh)
bybase = {p - 0x1c: nm for p, nm in names}
xyz = {nm: np.array(struct.unpack_from("<3f", mem, p + Hh - 0x14)) for p, nm in names}
POOL = 0x16147 + DS
n = struct.unpack_from("<H", mem, 0x177d3 + DS)[0]
mask = mem[0x6774 + DS]
ic = xyz["Icarus"]
icl = []
for i in range(n):
    rb = POOL + i * 39
    p0, p4 = struct.unpack_from("<2I", mem, rb)
    T = np.array(struct.unpack_from("<3f", mem, rb + 8))
    a, b = bybase.get(p0), bybase.get(p4)
    if not (a and b): continue
    if not (a == "Icarus" or b == "Icarus"): continue
    if not (mem[rb + 0x20] & mask): continue
    far = b if a == "Icarus" else a
    d = (xyz[b] - xyz[a]) if a == "Icarus" else (xyz[a] - xyz[b])
    # slot the updater uses: bit0 set iff lane+0 == current star; T0 parallel d
    icl.append((i, far, T if np.dot(T, d) > 0 else -T))
print("admitted Icarus lanes:", [(i, f) for i, f, _ in icl])

streaks = {"left": ((145.0, 265.0), (141.0, 170.0)),
           "right": ((393.0, 278.0), (397.0, 219.0))}
sols = {k: solve_stub(v[0][0], v[0][1], v[1][0], v[1][1]) for k, v in streaks.items()}
for k, (X, Y, z, e) in sols.items():
    print(f"solved {k}: foot ({X:.2f},{Y:.2f}) h {z:+.2f} err {e:.2f}px "
          f"az {math.degrees(math.atan2(Y,X))%360:.1f}")

rots = []
for perm in itertools.permutations(range(3)):
    for signs in itertools.product((1,-1),(1,-1),(1,-1)):
        M = np.zeros((3,3))
        for r,(p,s) in enumerate(zip(perm,signs)): M[r,p]=s
        if round(np.linalg.det(M)) == 1: rots.append(M)
print(f"{len(rots)} proper rotations")

best = []
for M in rots:
    for (nmA, nmB) in itertools.permutations(sols, 2):
        for (i1, f1, T1), (i2, f2, T2) in itertools.permutations(icl, 2):
            v1 = M @ T1; v2 = M @ T2
            # field frame: (X, Y, height) = (v[0], v[1], v[2]) / S
            sA_h = math.hypot(sols[nmA][0], sols[nmA][1]) / math.hypot(v1[0], v1[1])
            sB_h = math.hypot(sols[nmB][0], sols[nmB][1]) / math.hypot(v2[0], v2[1])
            if abs(v1[2]) < 1e-6 or abs(v2[2]) < 1e-6: continue
            sA_v = sols[nmA][2] / v1[2]; sB_v = sols[nmB][2] / v2[2]
            if min(sA_h, sB_h, sA_v, sB_v) <= 0: continue
            spread = max(sA_h, sB_h, sA_v, sB_v) / min(sA_h, sB_h, sA_v, sB_v)
            best.append((spread, nmA, i1, f1, nmB, i2, f2,
                         (sA_h, sA_v, sB_h, sB_v)))
best.sort()
print("\nbest scale-consistency (spread = max/min of the 4 implied scales):")
for b in best[:8]:
    print(f"  spread {b[0]:.3f}  {b[1]}=lane{b[2]}->{b[3]}  {b[4]}=lane{b[5]}->{b[6]}  "
          f"S(h,v) {b[7][0]:.1f}/{b[7][1]:.1f} and {b[7][2]:.1f}/{b[7][3]:.1f}")
