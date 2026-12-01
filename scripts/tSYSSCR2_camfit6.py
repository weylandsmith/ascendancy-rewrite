#!/usr/bin/env python3
"""tSYSSCR-2 F7: tilted-camera square-grid fit (corrected sign derivation).
Camera C=(0,-D,h) above plane z=0, pitch theta DOWN:
  v=(0,cos th,-sin th), u=(0,sin th,cos th), right=(1,0,0)
  w=P-C=(X,t,hs-h), t = Y+D
  y = cy0 - f*(t sin th + (hs-h) cos th)/(t cos th + (h-hs) sin th)
  horizon H = cy0 - f*tan th
  body at (X,Y,hs):  y - H = f(h-hs)/(cos^2 th * (t + (h-hs) tan th))
                     x = 238 + f*X/(cos th*(t + h tan th))   [hs=0 plane pts]
  PLANE ladder t=const lines:  y = H + B/(t+C), B = f h/cos^2 th, C = h tan th
  SPINE spacing along row: s(y) = f*Gx/(cos th (t+C)) = s0*(y-H),
      s0 = Gx cos th/h  -> LINEAR, zero at horizon H.
  CHORD half-width: w = (s0/Gx)*(y-H)*r(t), r = sqrt(R^2-(t-D)^2)
  t(y) = B/(y-H) - C
Derived: sin th = C*s0^2 (Gx=1); f = B*s0*cos th; h = cos th/s0.
LADDER indexed m from FAR line: t_m = t_far - m -> y_m = H + B/(K - m),
  K = t_far + C.  (Earlier camfit2/3 used +m: SIGN BUG, superseded.)
"""
import numpy as np

LADDER = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308, 315,
          321, 328, 335, 343, 350, 359, 367, 376, 385, 395, 406, 417, 428, 440]
FAN = {300: 14.70, 330: 17.02, 346: 17.11, 380: 19.03, 410: 20.06, 435: 21.25}
CH = {253: 62.0, 268: 132.0, 293: 187.5, 346: 221.0, 400: 196.5, 425: 146.0,
      440: 111.5}

# fan -> s0, H
ys = np.array(list(FAN), float); sp = np.array(list(FAN.values()))
c2 = np.polyfit(ys, sp, 1)
s0 = c2[0]; H = -c2[1]/c2[0]
print(f"[fan]    s0={s0:.5f}  H={H:.1f}  resid: "
      + " ".join(f"{a - s0*(b-H):+.2f}" for a, b in zip(sp, ys)))

# ladder LSQ over (H,B,K): y_m = H + B/(K-m)
y = np.array(LADDER, float)
def lad_sse(H, B, K, msk):
    pred = H + B/(K - np.arange(len(y)))
    return float(np.sum(((pred - y)[msk])**2))
best = None
for H2 in np.arange(-400.0, 245.0, 0.5):
    for K in np.arange(27.2, 60.0, 0.05):
        # linear solve B: y-H = B/(K-m) -> B = sum((y-H)/(K-m))/sum(1/(K-m)^2)
        w = 1.0/(K - np.arange(len(y)))
        B = np.sum((y - H2)*w)/np.sum(w*w)
        s = lad_sse(H2, B, K, np.ones(len(y), bool))
        if best is None or s < best[0]:
            best = (s, H2, B, K)
sse, H2, B, K = best
print(f"[ladder] full-fit H={H2:.1f} B={B:.1f} K={K:.3f} rms={np.sqrt(sse/27):.2f}px")
# robust: drop far 3 lines (edge-ellipse contamination suspected)
best = None
msk = np.zeros(len(y), bool); msk[3:] = True
for H2 in np.arange(-400.0, 245.0, 0.5):
    for K in np.arange(27.2, 80.0, 0.05):
        w = 1.0/(K - np.arange(len(y)))
        B = np.sum((y - H2)*w*msk)/np.sum(w*w*msk)
        s = lad_sse(H2, B, K, msk)
        if best is None or s < best[0]:
            best = (s, H2, B, K)
sse2, H3, B2, K2 = best
print(f"[ladder] drop3-fit  H={H3:.1f} B={B2:.1f} K={K2:.3f} rms={np.sqrt(sse2/24):.2f}px")
for (Hc, Bc, Kc, tag) in [(H2, B, K, "full"), (H3, B2, K2, "drop3"), (H, B2, None, "fanH")]:
    if Kc is None:
        w = 1.0/(np.arange(len(y)) * -1.0)  # solve K for fixed H
        # y = H + B/(K-m): grid K
        bb = None
        for K in np.arange(27.2, 80.0, 0.02):
            w = 1.0/(K - np.arange(len(y)))
            Bv = np.sum((y - Hc)*w*msk)/np.sum(w*w*msk)
            s = float(np.sum(((Hc + Bv/(K - np.arange(len(y))) - y)[msk])**2))
            if bb is None or s < bb[0]: bb = (s, Bv, K)
        Bc, Kc = bb[1], bb[2]
        sse3 = bb[0]
        print(f"[ladder] {tag}: H fixed={Hc:.1f} -> B={Bc:.1f} K={Kc:.3f} rms={np.sqrt(sse3/24):.2f}")
    pred = Hc + Bc/(Kc - np.arange(len(y)))
    print(f"   {tag} resid px: " + " ".join(f"{v:+.1f}" for v in pred - y))

# use fan H (exact vanishing line) + drop3 ladder B,K
Hf, Bf, Kf = H, B2, K2
# chords -> C, R, D  (t = B/(y-H) - C ; w = s0*(y-H)*r)
bestc = None
for C in np.arange(0.0, 40.0, 0.1):
    for D in np.arange(5.0, 80.0, 0.25):
        for R in np.arange(5.0, 40.0, 0.25):
            sse = 0.0
            for yy, wmeas in CH.items():
                t = Bf/(yy - Hf) - C
                s = R*R - (t - D)**2
                if s < 0: sse += 1e6; continue
                sse += (s0*(yy - Hf)*np.sqrt(s) - wmeas)**2
            if bestc is None or sse < bestc[0]:
                bestc = (sse, C, D, R)
sse_c, C, D, R = bestc
print(f"[chord]  C={C:.2f} D={D:.2f} R={R:.2f} rms={np.sqrt(sse_c/7):.1f}px")
for yy, wmeas in CH.items():
    t = Bf/(yy - Hf) - C
    s = R*R - (t-D)**2
    print(f"   y={yy}: t={t:7.2f} (Y={t-D:+.2f}) w_meas={wmeas:6.1f} "
          f"w_fit={s0*(yy-Hf)*np.sqrt(max(s,0)):6.1f}")
sinth = C*s0*s0
th = np.arcsin(min(sinth, 1.0))
h = np.cos(th)/s0
f = Bf*s0*np.cos(th)
print(f"[camera] pitch={np.degrees(th):.2f}deg  h={h:.2f}cells  f={f:.1f}px  "
      f"B={Bf:.1f} C={C:.2f} H={Hf:.1f} (Gx=1 cell)")
print(f"[grid]   ladder far line t_far={Kf-C:.2f} (Y_far={Kf-C-D:+.2f}), "
      f"27 unit lines, near line t={Kf-C-26:.2f} (Y={Kf-C-26-D:+.2f}); "
      f"disc Y in [{D-R:+.2f},{D+R:+.2f}]")
# sun height
sun_y = 237.4
# y-H = f(h-hs)/(cos^2 th (t + (h-hs) tan th)); solve for hs at t=D
q = (sun_y - Hf)*np.cos(th)**2/Bf     # = (h-hs)/(D + (h-hs) tan th)
hs = h - q*D/(1 + q*np.tan(th))
print(f"[sun]    core y=237.4 at t=D -> hs={hs:.2f} cells above plane (h_cam={h:.2f})")
# stalk bottoms -> plane coords
stalks = [(143,265),(163,275),(179,284),(204,448),(217,364),(236,322),(244,301),(395,278)]
print("[stalks] bottom -> plane (cells):")
for sx, sy in stalks:
    t = Bf/(sy - Hf) - C
    X = (sx - 238.0)*(t + C)/(Bf*s0*np.cos(th)*np.cos(th)) * np.cos(th)  # x = 238 + f X/(cos th (t+C))
    X = (sx - 238.0)*np.cos(th)*(t + C)/f
    Y = t - D
    print(f"  ({sx},{sy}) -> X={X:+.2f} Y={Y:+.2f} r={np.hypot(X,Y):.2f}")
