#!/usr/bin/env python3
"""tSYSSCR-2 F7: JOINT pinhole fit (tilted camera over plane z=0 disc).
Model (Gx=1 grid cell units):
  y(t) = H + B/(t + C)          constant-depth grid lines (t = depth from cam
                                along ground axis, t = Y + D)
  s(y) = s0*(y - H)             spine spacing along a row (s0 = Gx cos th/h)
  w(y) = s0*(y-H)*sqrt(R^2-(t(y)-D)^2)    disc chord half-width
  derived: sin(th)=C*s0^2, h=cos th/s0, f=B*s0*cos th  (B=f h/cos^2 th check)
Measurements (t338 capture, scripts tSYSSCR2_lines/trace):
  LADDER 27 rows (m=0 FAR rim); rows 0..2 and 26 are near-tangent -> downweight.
  FAN spacings 6 rows; CHORD half-widths 7 rows.
"""
import numpy as np

LADDER = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308, 315,
          321, 328, 335, 343, 350, 359, 367, 376, 385, 395, 406, 417, 428, 440]
FAN = {300: 14.70, 330: 17.02, 346: 17.11, 380: 19.03, 410: 20.06, 435: 21.25}
CH = {253: 62.0, 268: 132.0, 293: 187.5, 346: 221.0, 400: 196.5, 425: 146.0,
      440: 111.5}
y = np.array(LADDER, float)
m = np.arange(len(y))

def residuals(H, B, C, D, R, wl=1.0, wc=1.0):
    t = B/(y - H) - C
    rl = (H + B/(t + C)) - y
    rl = rl*wl
    rc = []
    for yy, wmeas in CH.items():
        tt = B/(yy - H) - C
        s = R*R - (tt - D)**2
        rc.append((s0_est*(yy - H)*np.sqrt(max(s, 0.0)) - wmeas)*wc)
    rs = []
    for yy, smeas in FAN.items():
        rs.append((s0_est*(yy - H) - smeas)*1.0)
    return np.concatenate([rl, np.array(rc), np.array(rs)]), t

# s0 and H interplay: s0 from fan given H; do full 5-par Nelder-Mead by hand.
def cost(p):
    global s0_est
    H, B, C, D, R = p
    if not (-300 < H < 240) or B <= 0 or C <= 0 or R <= 0 or D <= 0:
        return 1e18
    ys = np.array(list(FAN), float); sp = np.array(list(FAN.values()))
    s0_est = np.sum(sp*(ys - H))/np.sum((ys - H)**2)   # LS slope through (H,0)
    r, t = residuals(H, B, C, D, R)
    if np.any(t < 1.0):     # nothing behind/near the camera
        return 1e18
    return float(np.sum(r*r))

# seeds: fan slope at trial H, ladder K from far rows
best = None
for H in np.arange(-260.0, 245.0, 1.0):
    ys = np.array(list(FAN), float); sp = np.array(list(FAN.values()))
    s0e = np.sum(sp*(ys - H))/np.sum((ys - H)**2)
    if s0e <= 0: continue
    for K in np.arange(30.0, 90.0, 0.25):     # K = t_far + C ; y_far = H + B/K
        for C in np.arange(0.5, 30.0, 0.5):
            Bv = (LADDER[0] - H)*K
            Dv = K - C + 13.0                  # assume ~27 lines centred-ish
            Rv = 14.0
            v = cost((H, Bv, C, Dv, Rv))
            if best is None or v < best[0]:
                best = (v, H, Bv, C, Dv, Rv)
print("coarse:", [f"{v:.4f}" if i == 0 else f"{v:.2f}" for i, v in enumerate(best)])

# coordinate descent refine
p = np.array(best[1:]); step = np.array([2.0, 20.0, 0.2, 0.5, 0.2])
cur = cost(p)
for _ in range(2000):
    imp = False
    for i in range(5):
        for sg in (1, -1):
            q = p.copy(); q[i] += sg*step[i]
            v = cost(q)
            if v < cur - 1e-12:
                cur, p, imp = v, q, True
    if not imp:
        step *= 0.5
        if step.max() < 1e-6: break
H, B, C, D, R = p
sinth = C*s0_est*s0_est
th = np.arcsin(min(sinth, 1.0)); h = np.cos(th)/s0_est; f = B*s0_est*np.cos(th)
print(f"FIT rms={np.sqrt(cur/len(LADDER+len(CH)+6)):.2f}px  H={H:.1f} B={B:.1f} "
      f"C={C:.3f} D={D:.2f} R={R:.2f}")
print(f"camera: pitch={np.degrees(th):.2f}deg h={h:.2f}cells f={f:.1f}px s0={s0_est:.5f}")
print(f"check B = f h/cos^2: {f*h/np.cos(th)**2:.1f} vs {B:.1f}")
r, t = residuals(H, B, C, D, R)
print("ladder resid px:", " ".join(f"{v:+.1f}" for v in r[:27]))
print("t ladder (depth cells, far->near):", " ".join(f"{v:.1f}" for v in t))
print(f"t_far={t[0]:.2f} t_near={t[-1]:.2f}  D-R={D-R:.2f} D+R={D+R:.2f}")
i = 27
for yy in sorted(CH):
    print(f"chord y={yy}: meas {CH[yy]:6.1f} fit {CH[yy]+r[i]:6.1f}  t={B/(yy-H)-C:6.2f} Y={B/(yy-H)-C-D:+.2f}")
    i += 1
for yy in sorted(FAN):
    print(f"fan   y={yy}: meas {FAN[yy]:5.2f} fit {s0_est*(yy-H):5.2f}")
# sun height at t=D:
sun_y = 237.4
q = (sun_y - H)*np.cos(th)**2/B
hs = h - q*D/(1 + q*np.tan(th))
print(f"[sun] y=237.4 at t=D: hs={hs:.2f} cells above plane; plane-centre row {H + B/(D+C):.1f}")
stalks = [(143,265),(163,275),(179,284),(204,448),(217,364),(236,322),(244,301),(395,278)]
print("[stalks] bottom -> plane (cells, sun-centre origin):")
for sx, sy in stalks:
    tt = B/(sy - H) - C
    X = (sx - 238.0)*np.cos(th)*(tt + C)/f
    Y = tt - D
    print(f"  ({sx},{sy}) -> X={X:+.2f} Y={Y:+.2f} r={np.hypot(X,Y):.2f}")
