#!/usr/bin/env python3
"""tSYS2-LANES-P probe 5: WITNESS FIT of the dropline law on t338.

F14 law (static): lane item = line stub -> (stub.x, PLANE, stub.z); stub =
current-star + dir(cur->far)*|T| (T = lane rec +8, parallel B-A 58/58);
colour pal144 iff stub.y >= plane.

This probe:
 (a) |T| vs |B-A| regression over 58 lanes (is |T| constant or lane-length
     coupled?).
 (b) solve each observed streak's STUB (X,Y,height) in the port field frame
     exactly (drop-line foot = bottom end at z=0; top end = stub projection
     through fieldProject) — done by hand in notes; here verify numerically.
 (c) YAW/AXIS CONSISTENCY: does ONE rotation + ONE uniform scale map the
     strategic horizontal deltas (Icarus->far) onto the solved stub azimuths,
     with height = strategic dz scaled by the SAME scale?
 (d) predict the THIRD admitted Icarus lane (Pulveran): where does its
     dropline land (off-screen? below plane -> pal114?).
 (e) census the t338 frame for pal114 (index 0x72) near-vertical runs in the
     field area — is the third streak there in the BELOW-PLANE colour?
"""
import os, sys, struct, math, itertools
import numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = os.path.join(RUN, "10_state16_screen.png")
PAL = "extracted/ascend01/data/game.pal"
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
kCos = 0.8660254037844387; kTan = 0.5773502691896257
h_cam = kCos / S0; C = h_cam * kTan

def project(X, Y, z, zs=1.0):
    den = (DC + Y) - C + (h_cam - z) * kTan
    if den <= 1e-9: return None
    return (CX + zs * B * S0 * X / den, H + zs * B * (h_cam - z) / (h_cam * den))

def solve_stub(xb, yb, xt, yt):
    """foot (xb,yb) at z=0 on screen -> plane (X,Y); stub at same (X,Y),
    unknown height z solving the top-end screen point; return (X,Y,z,err)."""
    Y = B / (yb - H) - DC
    X = (xb - CX) / ((yb - H) * S0)
    best = None
    for z in np.linspace(-30, 30, 6001):
        p = project(X, Y, z)
        if p is None: continue
        e = math.dist(p, (xt, yt))
        if best is None or e < best[3]: best = (X, Y, z, e)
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

# (a) |T| vs |B-A|
ds_, ts_, rows = [], [], []
for i in range(n):
    rb = POOL + i * 39
    p0, p4 = struct.unpack_from("<2I", mem, rb)
    T = np.array(struct.unpack_from("<3f", mem, rb + 8))
    a, b = bybase.get(p0), bybase.get(p4)
    if not (a and b): continue
    d = xyz[b] - xyz[a]
    ds_.append(float(np.linalg.norm(d))); ts_.append(float(np.linalg.norm(T)))
    rows.append((i, a, b, mem[rb+0x20], T, d))
ds_ = np.array(ds_); ts_ = np.array(ts_)
A = np.vstack([ds_, np.ones_like(ds_)]).T
k, c = np.linalg.lstsq(A, ts_, rcond=None)[0]
resid = ts_ - (k*ds_ + c)
print(f"(a) |T| = {k:.4f}*|d| + {c:.1f}; resid rms {resid.std():.1f} on mean {ts_.mean():.1f} "
      f"(|T| range {ts_.min():.0f}..{ts_.max():.0f})")

# (b) solve stubs for the two observed streaks (bottom end = foot z=0)
streaks = {"left": ((141.0, 265.0), (141.0, 170.0)),   # bottom, top (F3: x141@y155->x145@y265; use measured ends)
           "right": ((393.0, 278.0), (397.0, 219.0))}
sols = {}
for nm2, ((xb, yb), (xt, yt)) in streaks.items():
    X, Y, z, e = solve_stub(xb, yb, xt, yt)
    sols[nm2] = (X, Y, z)
    print(f"(b) {nm2}: stub plane ({X:.2f},{Y:.2f}) height {z:+.2f} cells, "
          f"horiz r {math.hypot(X,Y):.2f}, top-end fit err {e:.2f}px")

# (c) axis/yaw consistency with strategic deltas
ic = xyz["Icarus"]
icl = [(i, (b if a=="Icarus" else a), mb, T, d) for (i, a, b, mb, T, d) in rows
       if (a == "Icarus" or b == "Icarus") and (mb & mask)]
# observed azimuth/height per streak; assign lanes by |T| order guess: try all
# assignments of {left,right} to two of the three lanes
print("(c) strategic deltas (Icarus->far):")
for (i, far, mb, T, d) in icl:
    az = math.degrees(math.atan2(d[1], d[0])) % 360
    print(f"    lane{i:2d} {far:10s} d=({d[0]:+.0f},{d[1]:+.0f},{d[2]:+.0f}) "
          f"|d| {np.linalg.norm(d):6.1f} az {az:6.1f} dz/|dh| {d[2]/math.hypot(d[0],d[1]):+.3f}")
obs = {}
for nm2, (X, Y, z) in sols.items():
    az = math.degrees(math.atan2(Y, X)) % 360
    obs[nm2] = (az, math.hypot(X, Y), z)
    print(f"    solved {nm2}: az {az:6.1f} r {math.hypot(X,Y):6.2f} h {z:+.2f} "
          f"h/r {z/math.hypot(X,Y):+.3f}")
for (nmA, nmB) in itertools.combinations(obs, 2):
    daz_obs = (obs[nmA][0] - obs[nmB][0]) % 360
    for (i1, f1, mb1, T1, d1), (i2, f2, mb2, T2, d2) in itertools.permutations(icl, 2):
        daz_str = (math.degrees(math.atan2(d1[1], d1[0])) - math.degrees(math.atan2(d2[1], d2[0]))) % 360
        if abs((daz_obs - daz_str + 180) % 360 - 180) < 6.0:
            sA = obs[nmA][1] / math.hypot(d1[0], d1[1]); sB = obs[nmB][1] / math.hypot(d2[0], d2[1])
            hA = obs[nmA][2] / d1[2] if d1[2] else float('nan')
            hB = obs[nmB][2] / d2[2] if d2[2] else float('nan')
            print(f"    ASSIGN {nmA}=lane{i1}->{f1}, {nmB}=lane{i2}->{f2}: daz match "
                  f"({daz_obs:.1f} vs {daz_str:.1f}); horiz scale {sA:.1f}/{sB:.1f} "
                  f"u/cell; height scale {hA:.1f}/{hB:.1f}")

# (e) pal114 vertical-run census in the field area (1px near-vertical runs >=12px)
img = np.array(Image.open(IMG).convert("P"))
pal = open(PAL, "rb").read()
def rgb(idx):
    r, g, b = pal[idx*3], pal[idx*3+1], pal[idx*3+2]
    return (r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4)
print(f"(e) pal144 rgb {rgb(144)}  pal114 rgb {rgb(114)}")
h, w = img.shape
runs = {}
for x in range(7, 466):
    col = img[7:473, x]
    for idx in (114, 144):
        ys = np.where(col == idx)[0] + 7
        if len(ys) == 0: continue
        # near-vertical runs allowing +-1 x drift
        run = [ys[0]]
        for y in ys[1:]:
            if y - run[-1] <= 2 and abs(int(np.where(img[y, max(0,x-1):x+2] == idx)[0][0]) - 1) <= 1:
                run.append(y)
            else:
                if len(run) >= 12: runs.setdefault(idx, []).append((x, run[0], run[-1]))
                run = [y]
        if len(run) >= 12: runs.setdefault(idx, []).append((x, run[0], run[-1]))
for idx in (114, 144):
    rr = runs.get(idx, [])
    print(f"    pal{idx}: {len(rr)} runs>=12px: {rr[:8]}")
