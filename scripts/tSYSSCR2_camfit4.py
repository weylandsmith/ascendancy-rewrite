#!/usr/bin/env python3
"""tSYSSCR-2 F7: camera fit, tilted-camera plane model.
Camera height h above plane z=0, PITCH theta (looking down), pinhole f,
principal row H (the horizon, off-screen above), principal col 238.
Row y of image <-> world depth t = Y + D (distance along view-ground axis):
    y = H + B/(t + C),  B = 2 f h tan(theta), C = h tan(theta)   [derivation
    in docstring below]
DERIVATION: camera C=(0,-D,h), view v=(0,cos th,-sin th), up u=(0,cos th? ..)
  w=(X,t,-h) w.r.t. camera; depth w.v = t cos th + h sin th;
  w.u = t cos th - h sin th (u=(0,cos th, sin th) with up tilted back);
  y = cy0 - f w.u/w.v ; horizon H = cy0 - f. Then
  y - H = f(1 - w.u/w.v) = f(2 h sin th)/(t cos th + h sin th)
        = 2 f h tan th / (t + h tan th)  => B = 2 f h tan th, C = h tan th. QED
CONSTRAINT: B = 2 f C  (strong consistency across ladder/fan/chords).
Fan (constant-X spines, spacing Gx): s(y) = f*Gx/(t+C... ) = f*Gx/(t) with
  t = B/(y-H) - C  -> s(y) = f*Gx*(y-H)/(B - C*(y-H)).
Chord half-width at row y (disc radius R, centre depth D): w = f*r/t,
  r = sqrt(R^2 - (t-D)^2).
LADDER rows (constant-Y grid lines, unit spacing Gy=Gx=1): y_m = H + B/(t0+m+C).
Unknowns: H, B, t0+C, f, C, R, D  (scale fixed Gx=1 cell).
"""
import numpy as np
from itertools import product

LADDER = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308, 315,
          321, 328, 335, 343, 350, 359, 367, 376, 385, 395, 406, 417, 428, 440]
FAN = {300: 14.70, 330: 17.02, 346: 17.11, 380: 19.03, 410: 20.06, 435: 21.25}
CH = {253: 62.0, 268: 132.0, 293: 187.5, 346: 221.0, 400: 196.5, 425: 146.0,
      440: 111.5}

# --- step 1: ladder fit: y_m = H + B/(m + K), K = t0 + C ---
m = np.arange(len(LADDER)); y = np.array(LADDER, float)
def lad_resid(H):
    u = 1.0/(y - H)
    c = np.polyfit(m, u, 1)
    if c[0] <= 0:
        return None
    r = u - np.polyval(c, m)
    return float(np.std(r)/np.mean(u)), c
best = None
for H in np.arange(-3000.0, 245.0, 0.5):
    res = lad_resid(H)
    if res is None: continue
    rel, c = res
    if best is None or rel < best[0]:
        best = (rel, H, c)
rel, H, (c0, c1) = best
B = 1.0/c0; K = c1/c0
print(f"[ladder] H={H:.1f}  rel-resid={rel*100:.3f}%  B={B:.1f}  K=t0+C={K:.3f}")
pred = H + B/(m + K)
print("  resid px:", " ".join(f"{v:+.1f}" for v in (pred - y)))

# --- step 2: fan fit s(y) = f*(y-H)/(B - C*(y-H)) (Gx=1) ---
# linearise: 1/s = (B - C(y-H))/(f (y-H)) = B/f * 1/(y-H) - C/f
ys = np.array(list(FAN), float); sp = np.array(list(FAN.values()))
u = 1.0/sp; v = 1.0/(ys - H)
cc = np.polyfit(v, u, 1)   # u = cc0*v + cc1
f = 1.0/cc[0]; Cc = -cc[1]/cc[0]
print(f"[fan]    f={f:.1f}px  C={Cc:.3f} cells  (fit resid: "
      + " ".join(f"{s:.2f}v{1/(cc0v:=cc[0]*vv+cc[1]):.2f}" for s, vv in zip(sp, v)) + ")")
# consistency: B ?= 2 f C
print(f"[check]  B_ladder={B:.1f}  2fC={2*f*Cc:.1f}  ratio {B/(2*f*Cc):.3f}")

# --- step 3: chords: w = f*sqrt(R^2-(t-D)^2)/t,  t(y)=B/(y-H)-C ---
t = {yy: B/(yy - H) - Cc for yy in CH}
print("[chord]  t(y):", {yy: round(vv,2) for yy, vv in t.items()})
# least squares over R, D
bestc = None
for R in np.arange(5.0, 40.0, 0.05):
    for D in np.arange(5.0, 60.0, 0.1):
        sse = 0.0
        for yy, w in CH.items():
            s = R*R - (t[yy]-D)**2
            if s < 0: sse += 1e6; continue
            sse += (f*np.sqrt(s)/t[yy] - w)**2
        if bestc is None or sse < bestc[0]:
            bestc = (sse, R, D)
sse, R, D = bestc
print(f"[chord]  R={R:.2f} D={D:.2f} sse={sse:.1f}px^2 rms={np.sqrt(sse/len(CH)):.2f}px")
for yy, w in CH.items():
    s = R*R - (t[yy]-D)**2
    wp = f*np.sqrt(max(s,0))/t[yy]
    print(f"   y={yy}: t={t[yy]:6.2f} w_meas={w:6.1f} w_fit={wp:6.1f}")

# --- derived camera ---
# B = 2 f C exactly by construction of C? B=2fC check above. pitch/height split:
# C = h tan(th). Sun anchor later. Grid extents:
t_near_edge = B/(446 - H) - Cc
t_far_edge = B/(253 - H) - Cc
print(f"[disc]   t_far_edge={t_far_edge:.2f} t_near_edge={t_near_edge:.2f} "
      f"(D={D:.2f} R={R:.2f}: D+R={D+R:.2f} D-R={D-R:.2f})")
print(f"[grid]   ladder spans t={K:.2f}..{K+len(LADDER)-1:.2f} (27 unit lines)")
# rows per world unit near centre:
print(f"[rows]   dy/dt at centre = B/(D+C)^2 = {B/(D+Cc)**2:.2f} px/cell")
# f*h*tan relation: C = h tan(th); choose pitch: sun height needs both.
# report family: for candidate pitches, h = C/tan(th), f fixed:
for th in (10, 15, 20, 25, 30, 35, 40):
    h = Cc/np.tan(np.radians(th))
    print(f"   pitch {th:2d}deg -> h={h:.1f} cells  standoff D={D:.1f}  h/D={h/D:.3f}")
