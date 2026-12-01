#!/usr/bin/env python3
"""tSYSSCR-2 F6c: pinhole fit of the state-16 field grid.
MODEL: camera height Hh above plane, horizontal, looking along +Y at distance
D from disc centre (plane z=0, disc radius R, grid spacing G); pinhole f;
principal point (238, cy0). Screen: y = cy0 + f*Hh/(Y+D), x = 238 + f*X/(Y+D).
Ladder rings Y=(m-M0)*G project to y_m = cy0 + K/(m + q)  (K=f*Hh/G, q=D/G).
Fan spines: spacing along row y is s(y) = (G/Hh)*(y - cy0).
Chord half-width w(y) = f*sqrt(R^2 - Y(y)^2)/(Y(y)+D).
"""
import numpy as np

LADDER = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308, 315,
          321, 328, 335, 343, 350, 359, 367, 376, 385, 395, 406, 417, 428, 440]
FAN = {300: 14.70, 330: 17.02, 346: 17.11, 380: 19.03, 410: 20.06, 435: 21.25}
# chord half-widths (from F1/F6b row extents, disc chord at row y)
CH = {253: 62, 268: 132, 293: 187.5, 346: 221, 400: 196.5, 425: 146, 440: 111.5}

# ---- joint least squares over (cy0, K, q) on the ladder ----
m = np.arange(len(LADDER), dtype=float)
y = np.array(LADDER, float)

def ladder_resid(p):
    cy0, K, q = p
    if q - 13 <= 0 or cy0 > 240:
        return np.full_like(y, 1e3)
    return (cy0 + K/(m + q)) - y

best = None
for cy0 in np.arange(-600.0, 240.0, 1.0):
    # given cy0, solve K,q linearly-ish: 1/(y-cy0) = (m+q)/K linear in m
    u = 1.0/(y - cy0)
    c = np.polyfit(m, u, 1)      # u = c0*m + c1 -> K=1/c0, q=c1/c0
    K, q = 1.0/c[0], c[1]/c[0]
    if q - 13 <= 0:
        continue
    r = ladder_resid((cy0, K, q))
    sse = float(np.sum(r*r))
    if best is None or sse < best[0]:
        best = (sse, cy0, K, q)
sse, cy0, K, q = best
print(f"[ladder] cy0={cy0:.1f} K={K:.1f} q=D/G={q:.2f} sse={sse:.3f} rms={np.sqrt(sse/27):.2f}px")
r = ladder_resid((cy0, K, q))
print("  resid px:", " ".join(f"{v:+.1f}" for v in r))

# ---- fan: slope = G/Hh, zero at cy0 (independent cy0) ----
ys = np.array(list(FAN), float); sp = np.array(list(FAN.values()))
c2 = np.polyfit(ys, sp, 1)
print(f"[fan]    slope={c2[0]:.5f} -> G/Hh={c2[0]:.5f}; zero at y={-c2[1]/c2[0]:.1f}")
G_over_Hh = c2[0]
# scale: set G = 1 (grid cell = unit)
G = 1.0
Hh = G / G_over_Hh                      # camera height in grid units
f = K * G / Hh                          # px, since K = f*Hh/G
D = q * G
print(f"[model]  G=1: Hh={Hh:.2f} D={D:.2f} f={f:.1f}px  pitch=0 (horizon at cy0={cy0:.0f})")
# disc centre image (Y=0): y_c = cy0 + f*Hh/D
yc = cy0 + f*Hh/D
print(f"[model]  plane-centre image row y_c = {yc:.1f} (disc top ring m=0? ladder idx17={LADDER[17]})")

# ---- R from chords ----
def chord_resid(r_):
    rr = r_[0]
    out = []
    for yy, w in CH.items():
        Y = K/(yy - cy0) - D            # grid units
        s = rr*rr - Y*Y
        if s < 0: out.append(1e3); continue
        out.append(f*np.sqrt(s)/(Y + D) - w)
    return np.array(out)
rr = 13.0
for _ in range(200):
    v = chord_resid((rr,))
    rr -= 0.001*float(np.sum(v*np.sign(v)))
print(f"[chord]  R={rr:.2f} grid cells (resid px: {np.round(chord_resid((rr,)),1)})")
# tangent check at far ring: predicted chord at y=253 vs 62
for yy in sorted(CH):
    Y = K/(yy - cy0) - D
    print(f"   y={yy}: Y={Y:+.2f} cells  w_pred={f*np.sqrt(max(rr*rr-Y*Y,0))/(Y+D):.1f} vs meas {CH[yy]}")

# ---- sun height ----
sun_x, sun_y = 234.0, 237.4
Ysun = K/(sun_y - cy0) - D
h_sun = Hh - (sun_y - cy0)*D/f
print(f"[sun]    core ({sun_x},{sun_y}) -> Y={Ysun:+.2f} cells; if X=0 column: height above plane h = {Hh - (sun_y-cy0)*(D/f):.2f} cells")
print(f"[sun]    h/R = {(Hh - (sun_y-cy0)*(D/f))/rr:.3f}")

# ---- stalk bottoms -> plane coords ----
stalks = [(143,265),(163,275),(179,284),(204,448),(217,364),(236,322),(244,301),(395,278)]
print("[stalks] bottom -> plane (grid cells), r=radial:")
for sx, sy in stalks:
    dep = K/(sy - cy0)          # = (Y+D) in px per f-cell... careful units
    # (Y+D) in cells = f/(sy-cy0) * Hh... use: sy-cy0 = f*Hh/(Y+D) -> Y+D = f*Hh/(sy-cy0)
    YplusD_cells = (f*Hh/(sy - cy0))/1.0   # px*f... redo: f*Hh has px*cells; (sy-cy0) px -> cells
    YpD = f*Hh/(sy - cy0) / 1.0
    Y = YpD/G - D if False else YpD - D
    X = (sx - 238.0)*(YpD)/f
    print(f"  ({sx},{sy}) -> X={X:+.2f} Y={Y:+.2f} r={np.hypot(X,Y):.2f}")
