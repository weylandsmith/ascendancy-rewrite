#!/usr/bin/env python3
"""tSYS2-SUN probe 3: fit the t338 stalk bottoms to Icarus save geometry.

Camera inverse (F9 law, zs=1): Y = B/(y-H) - DC ; X = (x-cx)/((y-H)*s0)
H=-4.50 B=15831.7 DC=48.60 s0=0.04843 cx=238.

Hypotheses:
  H1 p = (pair - star_xy) / Gx  (single global scale, no rotation)
  H2 H1 + one global yaw theta
  H3 p = pair / Gx (no star subtraction)
Observed F8 stalk bottoms (screen x, ybot): sun (236,322) plus planets.
"""
import os, sys, struct, math, itertools
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names

H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0
STALKS = {"sun": (236, 322), "p1": (143, 265), "p2": (163, 275),
          "p3": (179, 284), "p4": (204, 448), "p5": (217, 364),
          "p6": (244, 301), "p7": (395, 278)}

def to_plane(x, y):
    Y = B / (y - H) - DC
    X = (x - CX) / ((y - H) * S0)
    return X, Y

RUN = "work/r1/dbg-t338-20261107-224027"
slots = load_slots(RUN, idx=None)
fname, mem, Hh = [s for s in slots if s[0] == "56.sav"][0]
names = find_star_names(mem, Hh)
star = None
for p, nm in names:
    if nm == "Icarus":
        sx, sy = struct.unpack_from("<2f", mem, p + Hh - 0x14)
        ptrs = struct.unpack_from("<5I", mem, p + Hh + 0x2A)
        planets = []
        for q in ptrs:
            if q == 0: continue
            m = q + 0x88 + 0x24
            z = mem[m:m+30].find(b"\x00")
            pn = mem[m:m+(z if 0 <= z <= 25 else 0)].decode("ascii", "replace")
            if not pn.startswith("Icarus"): continue
            ox = struct.unpack_from("<f", mem, m + 0x57)[0]
            oy = struct.unpack_from("<f", mem, m + 0x5f)[0]
            planets.append((pn, ox, oy))
        star = ((sx, sy), planets)
        break
print("Icarus star_xy", star[0], "planets:", star[1])

rel = [(nm, ox - star[0][0], oy - star[0][1]) for nm, ox, oy in star[1]]
print("rel vectors:", [(nm, round(rx,1), round(ry,1), round(math.hypot(rx,ry),1)) for nm,rx,ry in rel])

obs = {k: to_plane(x, y) for k, (x, y) in STALKS.items()}
for k, (X, Y) in sorted(obs.items()):
    print(f"obs {k}: plane ({X:+7.2f},{Y:+7.2f}) r={math.hypot(X,Y):6.2f}")

# H1: scale-only. Try to match 4 rel vectors to 4 of the 7 observed via a
# global scale Gx and axis alignment (screen Y up = plane +Y? test both signs
# and x/y swaps). Score = rms after best scale per candidate assignment.
import numpy as np
obs_pts = np.array([obs[k] for k in obs]); obs_keys = list(obs)
rel_pts = np.array([[rx, ry] for _, rx, ry in rel]); rel_names = [n for n,_,_ in rel]

def score(assign, transform):
    # transform: 2x2 matrix M with p_obs = M @ rel / 1 ; solve scale by least squares
    A = []; b = []
    for oi, ri in assign:
        v = transform @ rel_pts[ri]
        A.append(v); b.append(obs_pts[oi])
    A = np.array(A); b = np.array(b)
    # p = s * A + t (allow translation t too: sun offset) -- fit s,t
    M = np.hstack([A.reshape(-1,1), np.ones((len(A)*2,1))]) if False else None
    # separate per-axis scale allowed? keep isotropic: solve s,t least squares
    Adm = np.zeros((2*len(assign), 2))
    rhs = np.zeros(2*len(assign))
    for i,(oi,ri) in enumerate(assign):
        v = transform @ rel_pts[ri]
        Adm[2*i]   = [v[0], 1.0]; rhs[2*i]   = obs_pts[oi][0]
        Adm[2*i+1] = [v[1], 1.0]; rhs[2*i+1] = obs_pts[oi][1]
    sol, res, *_ = np.linalg.lstsq(Adm, rhs, rcond=None)
    pred = Adm @ sol
    rms = float(np.sqrt(((pred-rhs)**2).mean()))
    return rms, sol

best = []
transforms = {
    "ident":       np.array([[1,0],[0,1]], float),
    "flipY":       np.array([[1,0],[0,-1]], float),
    "swap":        np.array([[0,1],[1,0]], float),
    "swapFlipY":   np.array([[0,1],[-1,0]], float),
}
for tname, T in transforms.items():
    for assign in itertools.permutations(range(len(obs_pts)), len(rel_pts)):
        rms, sol = score(list(enumerate(assign)), T)
        best.append((rms, tname, assign, sol))
best.sort(key=lambda t: t[0])
for rms, tname, assign, sol in best[:6]:
    print(f"rms {rms:6.2f} {tname} scale={sol[0]:8.2f} t=({sol[1]:7.2f},{sol[1]:7.2f}) assign=" +
          ", ".join(f"{rel_names[i]}->{obs_keys[j]}" for i, j in enumerate(assign)))

# H2: add global rotation. brute force theta, optimal isotropic fit per perm
best2 = []
for th in range(0, 3600):
    a = math.radians(th/10.0)
    Rm = np.array([[math.cos(a), -math.sin(a)], [math.sin(a), math.cos(a)]])
    for tname, T in transforms.items():
        M = Rm @ T
        for assign in itertools.permutations(range(len(obs_pts)), len(rel_pts)):
            rms, sol = score(list(enumerate(assign)), M)
            best2.append((rms, tname, th/10.0, assign, sol))
best2.sort(key=lambda t: t[0])
for rms, tname, th, assign, sol in best2[:6]:
    print(f"H2 rms {rms:6.2f} {tname} th={th:6.1f} scale={sol[0]:8.2f} assign=" +
          ", ".join(f"{rel_names[i]}->{obs_keys[j]}" for i, j in enumerate(assign)))
