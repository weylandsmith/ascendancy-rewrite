#!/usr/bin/env python3
"""tSYSSCR-2 F7: camera fit, tilted-camera plane model (corrected derivation).
Camera C=(0,-D,h) above plane z=0, pitch theta DOWN from horizontal:
  v=(0,cos th,-sin th), u=(0,sin th,cos th), right=(1,0,0)
  w = P-C = (X, t, -h) with t = Y+D
  depth w.v = t cos th + h sin th ;  w.u = t sin th - h cos th
  screen: x = 238 + f*X/(w.v) ; y = cy0 - f*(w.u)/(w.v)
  horizon H = cy0 - f*tan th
  y - H = f*h/(cos^2 th) / (t + h tan th)   [algebra: see below]
     => B := f h / cos^2 th ,  C := h tan th ,  t(y) = B/(y-H) - C
  SPINE spacing along a row (X-const lines, spacing Gx):
     s(y) = f*Gx/(w.v) = f Gx cos th/(t+C) = (Gx cos th / h) * (y - H)
     LINEAR in y, zero EXACTLY at horizon H. slope s0 = Gx cos th / h.
  CHORD half-width at row y (disc radius R, centre depth D):
     w = f*r/(cos th (t+C)),  r = sqrt(R^2 - (t-D)^2)
  LADDER: constant-Y lines at t = t0 + m (unit spacing): y_m = H + B/(t0+m+C)
Unknowns: H, B, K(=t0+C), theta, R, D  (scale: grid cell Gx=1)
  f = B cos^3 th * s0 / Gx ... from s0=cos th/h and B=f h/cos^2 th:
      h = cos th/s0 (Gx=1) ; f = B cos^2 th / h = B s0 cos^3 th
"""
import numpy as np

LADDER = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308, 315,
          321, 328, 335, 343, 350, 359, 367, 376, 385, 395, 406, 417, 428, 440]
FAN = {300: 14.70, 330: 17.02, 346: 17.11, 380: 19.03, 410: 20.06, 435: 21.25}
CH = {253: 62.0, 268: 132.0, 293: 187.5, 346: 221.0, 400: 196.5, 425: 146.0,
      440: 111.5}

m = np.arange(len(LADDER)); y = np.array(LADDER, float)

# step 2 first: fan -> H and s0 (linear fit s = s0*(y-H))
ys = np.array(list(FAN), float); sp = np.array(list(FAN.values()))
c2 = np.polyfit(ys, sp, 1)
s0 = c2[0]; H = -c2[1]/c2[0]
print(f"[fan]    s0={s0:.5f} px/cell-per-px  H={H:.1f}  resid px: "
      + " ".join(f"{a-(s0*(b-H)):+.2f}" for a, b in zip(sp, ys)))

# step 1: ladder with H pinned -> B, K
u = 1.0/(y - H)
cl = np.polyfit(m, u, 1)
B, K = 1.0/cl[0], cl[1]/cl[0]
resl = (H + B/(m + K)) - y
print(f"[ladder] B={B:.1f} K={K:.3f} resid rms={np.sqrt(np.mean(resl**2)):.2f}px: "
      + " ".join(f"{v:+.1f}" for v in resl))

# step 3: chords over theta, R, D
def chord_sse(th, R, D):
    C = np.tan(th)/s0            # h tan th, h = cos th/s0
    f = B*s0*np.cos(th)**3
    sse = 0.0
    for yy, w in CH.items():
        t = B/(yy - H) - C
        s = R*R - (t-D)**2
        if s < 0: sse += 1e6; continue
        sse += (f*np.sqrt(s)/(np.cos(th)*(t+C)) - w)**2
    return sse

best = None
for thd in np.arange(2.0, 60.0, 0.25):
    th = np.radians(thd)
    C = np.tan(th)/s0
    # scan R,D
    for D in np.arange(max(3.0, K-20), K+40, 0.25):
        for R in np.arange(5.0, 30.0, 0.25):
            s = chord_sse(th, R, D)
            if best is None or s < best[0]:
                best = (s, thd, R, D)
sse, thd, R, D = best
# refine
for _ in range(300):
    imp = False
    for i, dstep in ((1, 0.02), (2, 0.05), (3, 0.05)):
        for sgn in (1, -1):
            cand = list(best); cand[i] += sgn*dstep
            s = chord_sse(np.radians(cand[1]), cand[2], cand[3])
            if s < cand[0] - 1e-12:
                cand[0] = s; best = cand; imp = True
    if not imp:
        break
sse, thd, R, D = best
th = np.radians(thd)
h = np.cos(th)/s0
f = B*s0*np.cos(th)**3
C = np.tan(th)/s0
print(f"[chord]  sse={sse:.1f}px^2 rms={np.sqrt(sse/7):.2f}  pitch={thd:.2f}deg "
      f"R={R:.2f} D={D:.2f}")
print(f"[model]  H={H:.1f} B={B:.1f} K={K:.2f} C={C:.3f} h={h:.2f} cells f={f:.1f}px")
for yy, w in CH.items():
    t = B/(yy - H) - C
    s = R*R - (t-D)**2
    print(f"   y={yy}: t={t:7.2f} w_meas={w:6.1f} w_fit={f*np.sqrt(max(s,0))/(np.cos(th)*(t+C)):6.1f}")
t0 = K - C
print(f"[grid]   ladder far line t0={t0:.2f}, lines t0..t0+26={t0+26:.2f}; "
      f"disc t-range D-R={D-R:.2f}..D+R={D+R:.2f}")
# sun: white core (234.0, 237.4); sun at plane centre X=0? then y_sun = H + f*(h-hs)/(cos th (D+C))... 
# y-H = f(h-hs)/(cos^2 th (t + C)) for a body at height hs at depth t:
hs = h - (237.4 - H)*np.cos(th)**2*(D + C)/f
print(f"[sun]    if at (0,D): height hs={hs:.2f} cells (plane=0, cam h={h:.2f}); "
      f"plane-centre image row = {H + B/(D+C):.1f}")
# stalk bottoms -> plane coords
stalks = [(143,265),(163,275),(179,284),(204,448),(217,364),(236,322),(244,301),(395,278)]
print("[stalks] bottom -> plane (cells, centre-relative):")
for sx, sy in stalks:
    t = B/(sy - H) - C
    X = (sx - 238.0)*np.cos(th)*(t + C)/f
    Y = t - D
    print(f"  ({sx},{sy}) -> X={X:+.2f} Y={Y:+.2f} r={np.hypot(X,Y):.2f}")
# spine spacing check on y=346: predicted s0*(346-H)
print(f"[check]  spine spacing y346 pred {s0*(346-H):.2f} meas 17.11; "
      f"spines across chord: {2*221/(s0*(346-H)):.1f} gaps")
