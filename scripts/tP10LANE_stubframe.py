#!/usr/bin/env python3
"""tP10-LANE-FRAME probe: the vendor lane-stub vector's PLANE fraction.

Playtest-10 item (a)+(c): the port draws a lane dropline THROUGH the sun
("sun art superimposed over red link art", "a star lane right in the middle
of the system on the x and y axes"). Port law (sysview.cpp systemLaneDrops,
docs/re/_wip_tSYS2LANES.md F14/F15/F16): stub = unit(far-cur) * kLaneStubCells
in the port's star space (x,y = plane axes, z = HEIGHT), so a lane whose
port-synthetic z dominates its delta collapses its stub onto the sun.

This probe measures, from live RAM (t338 run 56.sav, the same capture as
probe4/probe5):
  M1  star triple z-vs-r distribution (is the vendor's z uniform over +-r like
      the port's splitmix law, or planar?)
  M2  all 58 cached stubs T: |T| law re-verify + cos(T, 3D delta) +
      cos(T, 2D xy delta)  -> is the stub direction 3D or planar?
  M3  the resulting PLANE FRACTION hypot(Tx,Ty)/|T| distribution = the max
      height/radius ratio a vendor stub ever has. If the vendor stubs are
      planar-ish while the port's synthetic direction can reach h/R ~ 1, the
      collapse is a PORT ARTIFACT (synthetic z), not vendor geometry.

Read-only on the scratch capture dir. No game/ access.
"""
import os, sys, struct, math
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
fname, mem, Hh = [s for s in load_slots(RUN, idx=None) if s[0] == "56.sav"][0]
DS = 0x242000 + Hh
names = find_star_names(mem, Hh)
bybase = {p - 0x1c: nm for p, nm in names}
xyz = {nm: np.array(struct.unpack_from("<3f", mem, p + Hh - 0x14))
       for p, nm in names}

# M1: star triple z-vs-r
print("== M1 star triple z-vs-r (vendor live RAM, 56.sav) ==")
ratios = []
for nm, v in sorted(xyz.items()):
    r = float(np.linalg.norm(v))
    rz = abs(float(v[2])) / r if r > 1e-6 else float("nan")
    ratios.append(rz)
ratios = np.array(ratios)
print(f"stars {len(xyz)}  |r| range {min(np.linalg.norm(v) for v in xyz.values()):.1f}"
      f"..{max(np.linalg.norm(v) for v in xyz.values()):.1f}")
print(f"|z|/r: min {np.nanmin(ratios):.3f} median {np.nanmedian(ratios):.3f} "
      f"max {np.nanmax(ratios):.3f}  frac |z|/r>0.7: "
      f"{float(np.mean(ratios > 0.7)):.2f}")

# M2: lane stubs
POOL = 0x16147 + DS
n = struct.unpack_from("<H", mem, 0x177d3 + DS)[0]
print(f"\n== M2 lane stubs (n={n}) ==")
rows = []
for i in range(n):
    rb = POOL + i * 39
    p0, p4 = struct.unpack_from("<2I", mem, rb)
    T0 = np.array(struct.unpack_from("<3f", mem, rb + 8))
    T1 = np.array(struct.unpack_from("<3f", mem, rb + 20))
    a, b = bybase.get(p0), bybase.get(p4)
    if not (a and b):
        continue
    d3 = xyz[b] - xyz[a]
    d2 = d3.copy(); d2[2] = 0.0
    nT, n3, n2 = np.linalg.norm(T0), np.linalg.norm(d3), np.linalg.norm(d2)
    if nT < 1e-6 or n3 < 1e-6:
        continue
    cos3 = float(np.dot(T0, d3) / (nT * n3))
    cos2 = float(np.dot(T0, d2) / (nT * n2)) if n2 > 1e-6 else float("nan")
    plane_frac = float(np.hypot(T0[0], T0[1]) / nT)
    rows.append((i, a, b, nT, n3, n2, cos3, cos2, plane_frac))

cos3 = np.array([r[6] for r in rows]); cos2 = np.array([r[7] for r in rows])
nTs = np.array([r[3] for r in rows]); nds = np.array([r[4] for r in rows])
pf = np.array([r[8] for r in rows])
print(f"resolvable lanes {len(rows)}")
print(f"cos(T,3D delta): min {cos3.min():.7f}  cos(T,2D delta): min {np.nanmin(cos2):.7f}")
print(f"|T| range {nTs.min():.1f}..{nTs.max():.1f}")
# |T| = 25/22|d|+2000 re-verify
pred = 25.0/22.0 * nds + 2000.0
print(f"|T| law 25/22|d|+2000: max resid {np.abs(nTs-pred).max():.4f}")
print(f"\n== M3 PLANE FRACTION hypot(Tx,Ty)/|T| distribution ==")
print(f"min {pf.min():.3f} median {np.median(pf):.3f} max {pf.max():.3f}")
print(f"lanes with plane fraction < 0.5 (would look 'mid-system' if z were height): "
      f"{int((pf < 0.5).sum())}/{len(pf)}")
for (i, a, b, nT, n3, n2, c3, c2, p_) in rows:
    if p_ < 0.7:
        print(f"  lane {i} {a}->{b}: |T| {nT:.0f} |d3| {n3:.1f} cos3 {c3:.4f} plane-frac {p_:.3f}")

# port-side comparison: what plane fraction can the PORT's synthetic z produce?
# port: shell r in {440,365,290,215,140,65,50} (scale 1 at mapSize 1024),
# z uniform [-r,r] per star. A lane delta dz can exceed dxy easily.
rng = np.random.default_rng(1)
worst = []
for _ in range(200000):
    r1, r2 = rng.choice([440,365,290,215,140,65,50], 2)
    a1, a2 = rng.uniform(0, 2*math.pi, 2)
    z1, z2 = rng.uniform(-r1, r1, 2)
    d = np.array([r2*math.cos(a2)-r1*math.cos(a1), r2*math.sin(a2)-r1*math.sin(a1), z2-z1])
    nrm = np.linalg.norm(d)
    worst.append(abs(d[2])/nrm)
worst = np.array(worst)
print(f"\nPORT synthetic-z lane dirs: |dz|/|d| median {np.median(worst):.3f} "
      f">0.9 in {100*float((worst>0.9).mean()):.1f}% of sampled lanes "
      f"(stub plane radius collapses to {100*float(np.median(np.sqrt(1-worst**2))):.0f}% of 13 cells at median)")
