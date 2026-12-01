#!/usr/bin/env python3
"""tSYSSCR-2 F6: camera fit from the measured grid-line families.

MODEL (camera horizontal, zero yaw/roll, over a plane z=0 disc radius R):
  camera at (0, -D, Hh) looking along +Y; pinhole f; principal point (cx0,cy0)
  screen x = cx0 + f*X/(Y+D)
  screen y = cy0 + f*Hh/(Y+D)
Consequences (all measured-verified in F3):
  * constant-Y grid lines -> horizontal screen rows:  y_m = cy0 + f*Hh/(m*G+D)
    => 1/(y_m - cy0) is LINEAR in m with step G/(f*Hh).
  * constant-X grid lines fan to the vanishing point (cx0, cy0); along a scan
    row y the crossings are UNIFORM with spacing s(y) = (G/Hh)*(y - cy0)
    => slope of s vs y gives G/Hh, zero-crossing gives cy0 (independent check).
  * tangent points of the disc: x = cx0 +- f*R/D at row cy0 + f*Hh/D (image of
    the plane centre).
Measured inputs (scripts/tSYSSCR2_lines.py, t338 capture):
  LADDER (far->near, 27 rows, x-independent +-1px over 240px width)
  FAN spacing per row; widest row extents; sun core centroid.
"""
import numpy as np

LADDER = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308, 315,
          321, 328, 335, 343, 350, 359, 367, 376, 385, 395, 406, 417, 428, 440]
# row -> (first_x, last_x, spacing) from tSYSSCR2_lines.py row runs
FAN = {300: (46, 430, 14.70), 330: (27, 449, 17.02), 346: (17, 459, 17.11),
       380: (33, 444, 19.03), 410: (58, 419, 20.06), 435: (111, 366, 21.25)}

# --- 1. cy0 from ladder linearity: 1/(y-cy0) linear in index m ---
def lin_resid(cy0):
    u = np.array([1.0 / (y - cy0) for y in LADDER])
    m = np.arange(len(u))
    c = np.polyfit(m, u, 1)
    r = u - np.polyval(c, m)
    return float(np.std(r) / np.mean(u)), c

best = None
for cy0 in np.arange(60.0, 250.0, 0.25):
    if any(y - cy0 < 2 for y in LADDER):
        continue
    rel, c = lin_resid(cy0)
    if best is None or rel < best[0]:
        best = (rel, cy0, c)
rel, cy0, (slope, icept) = best
print(f"[ladder] best cy0={cy0:.2f}  rel-resid={rel*100:.3f}%  "
      f"step du={slope:.6f}  u(m=0)={icept:.6f}")
# residuals profile for a couple of candidate cy0
for cand in (cy0 - 20, cy0, cy0 + 20):
    r, _ = lin_resid(cand)
    print(f"   cy0={cand:7.2f} rel-resid {r*100:.3f}%")
D_over_G = icept / slope          # D/G
print(f"[ladder] D/G = {D_over_G:.3f}")

# --- 2. cy0 + G/Hh from the fan spacing law s(y) = (G/Hh)*(y-cy0) ---
ys = np.array(list(FAN), float)
sp = np.array([FAN[y][2] for y in ys])
c2 = np.polyfit(ys, sp, 1)
cy0_fan = -c2[1] / c2[0]
G_over_Hh = c2[0]
print(f"[fan]    s(y)={c2[0]:.5f}*y + {c2[1]:.3f} -> cy0={cy0_fan:.1f}  G/Hh={G_over_Hh:.5f}")
pred = np.polyval(c2, ys)
print("   fan spacing fit:", [f"y{int(y)} {s:.2f} vs {p:.2f}" for y, s, p in zip(ys, sp, pred)])

# --- 3. combine: R (disc radius in grid cells) from the tangent width ---
# widest row: x17..459 at y=346 -> half-width 221 = f*R/D ; row of the plane
# centre image = cy0 + f*Hh/D
CY0 = float(np.mean([cy0, cy0_fan]))
A = 346.0 - CY0                     # = f*Hh/D
fR_over_D = 221.0
# f*Hh = A*D ; G/Hh known -> f*G/D = G_over_Hh * A
fG_over_D = G_over_Hh * A
N = fR_over_D / fG_over_D           # R/G = number of grid cells to the rim
print(f"[combine] cy0={CY0:.1f}  f*Hh/D={A:.1f}  f*R/D=221  f*G/D={fG_over_D:.2f} -> R/G={N:.2f} grid cells to rim")
print(f"[combine] D/G from ladder = {D_over_G:.2f} -> D/R = {D_over_G/N:.2f}")
# ratios: Hh/R and f/R (set R=1)
R = 1.0
G = R / N
Hh = G / G_over_Hh
f = fR_over_D * R / 1.0 * (1.0)     # f*R/D = 221 -> f = 221*D/R
D = D_over_G * G
f2 = fR_over_D * D / R
print(f"[model] R=1: G={G:.4f} Hh={Hh:.4f} D={D:.4f} f={f2:.1f}  (Hh/R={Hh:.3f}, D/R={D:.3f}, f/R={f2:.1f})")
print(f"[model] cy0={CY0:.1f}  cx0=238 (measured central spine x=238 all rows)")
# predicted ladder vs measured
u = lambda m: (m*G + D) / (f*Hh)
print("ladder check (m from far rim -N..+N):")
for i, ym in enumerate(LADDER):
    m = i - (len(LADDER)-1)/2
    ypred = CY0 + 1.0/((m*G + D)/(f*Hh))
    print(f"  m={m:+3d} measured {ym} predicted {ypred:7.1f}")
# --- 4. sun altitude ---
sun_y, sun_x = 237.4, 234.0
h_sun = Hh - (sun_y - CY0) * D / f
print(f"[sun] core ({sun_x},{sun_y}) -> world height above plane = {h_sun:.3f} R "
      f"(plane centre image row = {CY0 + f*Hh/D:.1f})")
# --- 5. stalk bottoms -> plane coords (sanity: inside the disc?) ---
stalks = [(143,265),(163,275),(179,284),(204,448),(217,364),(236,322),(244,301),(395,278)]
print("[stalks] bottom -> plane (X,Y) in R units:")
for sx, sy in stalks:
    depth = f*Hh/(sy - CY0)          # = Y + D
    Y = depth - D
    X = (sx - 238.0) * depth / f
    print(f"  ({sx},{sy}) -> X={X:+.3f} Y={Y:+.3f} r={np.hypot(X,Y):.3f}")
