#!/usr/bin/env python3
"""tSYSSCR-2 F8: FINAL camera fit for the state-16 field (t338 capture).

MODEL (square grid on plane z=0, tilted pinhole camera; Gx=1 grid cell):
  y = H + B/(t + C)          constant-depth grid lines (t = depth from camera
                             along the ground axis; t = D at the disc centre)
  x = cx + s0*(y - H)*X      constant-X grid lines (cx = principal column)
  w(y) = s0*(y - H)*sqrt(R^2 - (t(y)-D)^2)   disc chord half-width
  EXACTLY the tilted-pinhole projection:
     y-H = f*h/(cos^2 th * (t + h tan th)),  x-cx = f*X/(cos th*(t+h tan th))
     H = cy0 - f*tan th (horizon row), B = f*h/cos^2 th, C = h tan th,
     s0 = Gx*cos th/h.
  OBSERVABLES: H, B, s0, cx, DC := D+C, R (cells). The pitch/height/standoff
  SPLIT is a 1-parameter gauge: sin th = C*s0, h = cos th/s0, f = B*s0*cos th;
  rendering needs ONLY (H, B, DC, R, s0, cx).

MEASURED INPUTS (scripts tSYSSCR2_lines/trace, t338 capture):
  LADDER 27 constant-y lines (unit depth spacing, m = 0 far .. 26 near):
     253,257,261,266,270,275,280,285,291,296,302,308,315,321,328,335,343,350,
     359,367,376,385,395,406,417,428,440
  FAN spine spacing (uniform ALONG each row): y300:14.70 y330:17.02
     y346:17.11 y380:19.03 y410:20.06 y435:21.25
  CHORDS (disc half-width): y268:132 y293:187.5 y346:221 y400:196.5 y425:146
  RIM rows: far 253, near 440 (dense silhouette runs).
"""
import numpy as np

LADDER = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308, 315,
          321, 328, 335, 343, 350, 359, 367, 376, 385, 395, 406, 417, 428, 440]
FAN = {300: 14.70, 330: 17.02, 346: 17.11, 380: 19.03, 410: 20.06, 435: 21.25}
CH = {268: 132.0, 293: 187.5, 346: 221.0, 400: 196.5, 425: 146.0}
CX = 238.0

# 1) fan: s = s0*(y-H)
ys = np.array(list(FAN), float); sp = np.array(list(FAN.values()))
c2 = np.polyfit(ys, sp, 1)
s0 = c2[0]; H = -c2[1] / c2[0]
print(f"[fan]    s0={s0:.5f}   H={H:.2f}   resid px: "
      + " ".join(f"{a-(s0*(b-H)):+.2f}" for a, b in zip(sp, ys)))

# 2) ladder: u_m = 1/(y_m - H) linear in m;  u = (K - m)/B  (t_m = t_far - m)
y = np.array(LADDER, float)
u = 1.0 / (y - H)
c0, c1 = np.polyfit(np.arange(len(y)), u, 1)
B = -1.0 / c0            # px*cells  (u slope = -1/B for unit depth spacing)
K = -c1 / c0             # t_far + C
lad_res = (H + B / (K - np.arange(len(y)))) - y
print(f"[ladder] B={B:.1f} px.cell  K=t_far+C={K:.3f} cell  "
      f"rms={np.sqrt(np.mean(lad_res**2)):.2f}px  (u-diff const {1/B:.6f}: "
      + " ".join(f"{v:.6f}" for v in np.diff(u)) + ")")
print("   resid px: " + " ".join(f"{v:+.1f}" for v in lad_res))

# 3) rim rows give DC and R INDEPENDENTLY of the ladder-line assumption:
#    y_top = H + B/(DC+R) = 253 ; y_bot = H + B/(DC-R) = 440
import itertools
best = None
for R in np.arange(8.0, 25.0, 0.01):
    DCv = (B / (253 - H) + B / (440 - H)) / 2
    yt = H + B / (DCv + R); yb = H + B / (DCv - R) if DCv > R else 1e9
    s = (yt - 253) ** 2 + (yb - 440) ** 2
    if best is None or s < best[0]:
        best = (s, R, DCv)
sse, R_rim, DC_rim = best
DC = K - 13.0   # if the 27 ladder lines are t = D+j, j=-13..13
print(f"[rim]    rim-rows  -> R={R_rim:.2f} DC={DC_rim:.2f}")
print(f"[ladder] 27 lines  -> DC = K-13 = {DC:.2f}  (R=13 by construction)")

# 4) chords refine R with DC fixed by the ladder (or rim; try both)
def chord_rms(Rv, DCv):
    s = 0.0
    for yy, wm in CH.items():
        d = B / (yy - H) - DCv
        q = Rv * Rv - d * d
        s += (s0 * (yy - H) * np.sqrt(max(q, 0)) - wm) ** 2
    return (s / len(CH)) ** 0.5
for (RD, tag) in [(DC_rim, "rim-DC"), (DC, "ladder-DC")]:
    rr = np.arange(8.0, 25.0, 0.01)
    errs = [chord_rms(r, RD) for r in rr]
    i = int(np.argmin(errs))
    print(f"[chord]  {tag}: best R={rr[i]:.2f} rms={errs[i]:.2f}px")
    for yy, wm in CH.items():
        d = B / (yy - H) - RD
        print(f"    y={yy}: t-D={d:+.2f} w_meas={wm:6.1f} "
              f"w_fit={s0*(yy-H)*np.sqrt(max(rr[i]**2-d*d,0)):6.1f}")

R = 13.0
print(f"\n[MODEL]  H={H:.2f} B={B:.1f} DC={DC:.2f} R={R:.1f} s0={s0:.5f} cx={CX}")
print(f"         ladder rows y_j = H + B/(DC+j), j=+13..-13:")
print("   pred: " + " ".join(f"{H+B/(DC+j):.0f}" for j in range(13, -14, -1)))
print("   meas: " + " ".join(str(v) for v in LADDER))
print(f"         disc ellipse top {H+B/(DC+R):.1f} bottom {H+B/(DC-R):.1f} "
      f"(measured 253 / 440)")
print(f"         widest chord at t=D: y={H+B/DC:.1f} x {CX - s0*(H+B/DC-H)*R:.1f}"
      f"..{CX + s0*(B/DC)*R:.1f} (measured y~346 x17..459)")
print("   gauge family (image-invariant): sin th = C*s0, C = DC - D:")
for thd in (15, 20, 25, 30, 35, 40, 45):
    th = np.radians(thd); C = np.sin(th) / s0; D = DC - C
    h = np.cos(th) / s0; f = B * s0 * np.cos(th)
    ok = "OK" if D > 0 else "  "
    print(f"     pitch {thd:2d}deg: C={C:5.2f} D={D:6.2f} h={h:6.2f} f={f:7.1f}px {ok}")

# sun height (core centroid (234.0,237.4)); y_sun-H = B(1-q)/(DC - C*q),
# q = hs/h; needs the pitch gauge -> report hs in CELLS per gauge.
sun_y = 237.4
print("[sun]    core y=237.4 (centroid of min-channel>170 px, bbox x176..239 "
      "y220..241):")
for thd in (20, 30, 40):
    th = np.radians(thd); C = np.sin(th) / s0; h = np.cos(th) / s0
    qq = (B - (sun_y - H) * DC) / (B - (sun_y - H) * C)
    print(f"     pitch {thd}: q={qq:.3f} -> sun height {qq*h:.2f} cells "
          f"(plane=0); plane-centre row {H+B/DC:.1f}")

# stalk bottoms -> plane coords (plane law is gauge-free)
stalks = [(143,265),(163,275),(179,284),(204,448),(217,364),(236,322),(244,301),(395,278)]
print("[stalks] bottom -> plane (cells; Y>0 = toward camera):")
for sx, sy in stalks:
    d = B / (sy - H) - DC
    X = (sx - CX) / (s0 * (sy - H))
    print(f"  ({sx},{sy}) -> X={X:+.2f} Y={d:+.2f} r={np.hypot(X,d):.2f}")
