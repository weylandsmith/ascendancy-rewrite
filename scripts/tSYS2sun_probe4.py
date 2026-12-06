#!/usr/bin/env python3
"""tSYS2-SUN probe 4: EXTRACT the stalk set from the t338 capture properly
(pal144 yellow columns), then test the orbit-coupling hypotheses against the
56.sav geometry for EVERY star (not just Icarus).

Stalk law (tSYSSCR-1 F1 / tSYSSCR-2 F1): pal144-family yellow vertical
columns >=6 px; bottom end = the body's plane position; the SUN's stalk is
the one whose bottom projects to plane (0,0).
"""
import os, sys, struct, math
import numpy as np
from PIL import Image
sys.path.insert(0, "scripts")
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = os.path.join(RUN, "10_state16_screen.png")
H, B, DC, S0, CX = -4.50, 15831.7, 48.60, 0.04843, 238.0

im = Image.open(IMG).convert("RGB"); px = im.load()

def is_yellow(r, g, b):
    # pal144 family (211,255,8); allow the family ramp
    return g > 170 and r > 120 and b < 120 and g > b + 80 and r < g + 40

# column runs inside BatModeWnd
cols = {}
for x in range(9, 464):
    ys = [y for y in range(7, 473) if is_yellow(*px[x, y])]
    if len(ys) >= 6:
        cols[x] = (min(ys), max(ys), len(ys))
# cluster adjacent columns into stalks
stalks = []
cur = None
for x in sorted(cols):
    lo, hi, n = cols[x]
    if cur and x == cur["x1"] + 1 and abs(hi - cur["hi"]) <= 4:
        cur["x1"] = x; cur["hi"] = max(cur["hi"], hi); cur["lo"] = min(cur["lo"], lo)
    else:
        if cur: stalks.append(cur)
        cur = {"x0": x, "x1": x, "lo": lo, "hi": hi}
if cur: stalks.append(cur)
print(f"{len(stalks)} yellow stalk columns clusters:")
def to_plane(x, y):
    Y = B / (y - H) - DC
    X = (x - CX) / ((y - H) * S0)
    return X, Y
for s in stalks:
    xc = (s["x0"] + s["x1"]) / 2.0
    X, Y = to_plane(xc, s["hi"])
    print(f"  x {s['x0']}..{s['x1']} ytop {s['lo']} ybot {s['hi']} -> bottom plane ({X:+7.2f},{Y:+7.2f}) r={math.hypot(X,Y):6.2f} ang={math.degrees(math.atan2(Y,X)):7.1f}")

# ---- save side ----------------------------------------------------------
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

obs = []
for s in stalks:
    xc = (s["x0"] + s["x1"]) / 2.0
    X, Y = to_plane(xc, s["hi"])
    if math.hypot(X, Y) > 1.0:   # skip the sun stalk (plane origin)
        obs.append((X, Y))
obsA = np.array(obs)
print("\nobserved planet-plane points:", [(round(a,1), round(b,1)) for a,b in obs])

def match(relA, obsA):
    """best (rms, theta_deg, scale) over rotations, greedy nearest-obs match
    with one global scale solved by least squares."""
    best = None
    for th10 in range(0, 3600):
        a = math.radians(th10 / 10.0)
        c, s = math.cos(a), math.sin(a)
        Rv = np.stack([relA[:,0]*c - relA[:,1]*s, relA[:,0]*s + relA[:,1]*c], axis=1)
        # greedy assignment obs nearest to each rotated rel at unit scale
        pairs = []
        used = set()
        for i in range(len(Rv)):
            d = ((obsA - Rv[i])**2).sum(axis=1)
            j = int(np.argmin(d))
            if j in used: continue
            used.add(j); pairs.append((i, j))
        if len(pairs) < min(len(Rv), len(obsA)) or not pairs: continue
        # isotropic scale through origin: s = sum(p_r . p_o)/sum(p_r.p_r)
        num = sum(Rv[i] @ obsA[j] for i, j in pairs)
        den = sum(Rv[i] @ Rv[i] for i, j in pairs)
        if den <= 0: continue
        sc = num / den
        rms = math.sqrt(sum(((Rv[i]*sc - obsA[j])**2).sum() for i, j in pairs) / (2*len(pairs)))
        if best is None or rms < best[0]:
            best = (rms, th10/10.0, sc, pairs)
    return best

print("\n== H1/H2 (pair - star_xy), best rotation per star ==")
res = []
for nm, ((sx, sy), pl) in STARS.items():
    if not pl: continue
    relA = np.array([[ox - sx, oy - sy] for _, ox, oy in pl])
    b = match(relA, obsA)
    if b: res.append((b[0], nm, b[1], b[2], len(pl), "starrel"))
print("\n== H3 (pair raw, no star subtraction) ==")
for nm, ((sx, sy), pl) in STARS.items():
    if not pl: continue
    relA = np.array([[ox, oy] for _, ox, oy in pl])
    b = match(relA, obsA)
    if b: res.append((b[0], nm, b[1], b[2], len(pl), "raw"))
res.sort()
for rms, nm, th, sc, n, kind in res[:12]:
    print(f"rms {rms:6.2f} cells  {nm:14s} {kind:8s} n={n} theta={th:6.1f} scale={sc:9.4f} cells/unit")
