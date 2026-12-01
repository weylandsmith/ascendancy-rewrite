#!/usr/bin/env python3
"""tSYSSCR-2 F6d: PINHOLE POLAR-WEB FIT of the state-16 field.
GRID IS A POLAR WEB (measured F6c): 27 concentric rings + ~30 radial spines
(spine spacing uniform ALONG any row => straight radial lines; ring spacing
grows ~linearly with screen y near centre => rings equally spaced in ANGLE).

MODEL: plane z=0 disc radius R, centre O; camera at (0,-D,h) looking along
+Y (horizontal view axis, zero roll — rings project to FLAT horizontal rows
within +-1 px over 240 px, F3); pinhole f; principal point (238, cy0).
  k(Y) = f/(Y+D)      screen scale at depth Y
  y(X,Y) = cy0 + h*k(Y);  x = 238 + X*k(Y)
RINGS: r_j = R*sin(j*theta), j=0..26 (theta = angular ring spacing).
  ring j projects to row y_j = cy0 + f*h/sqrt(R^2 - r_j^2 + D^2 ... ) :
  chord depth at the CENTRE COLUMN (X=0): Y = sqrt(R^2 - r_j^2)  (far half)
  y_j = cy0 + f*h/(sqrt(R^2 - r_j^2) + D)
CHORDS: half-width at row y: Y = f*h/(y-cy0) - D; w = f*sqrt(R^2-Y^2)/(Y+D)
SPINES: at row y the N spines cross x = 238 +- k*sqrt(R^2-Y^2)*sin(i*2pi/N)
DATA (t338): ladder 27 rows; chords {253:62,268:132,293:187.5,346:221,
400:196.5,425:146,440:111.5}; widest row y=346 x17..459 (31 runs);
row y=440 x111..366 (13 runs); row y=410 x58..419; y=380 x33..444.
"""
import numpy as np

LADDER = [253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302, 308, 315,
          321, 328, 335, 343, 350, 359, 367, 376, 385, 395, 406, 417, 428, 440]
CH = {253: 62.0, 268: 132.0, 293: 187.5, 346: 221.0, 400: 196.5, 425: 146.0,
      440: 111.5}

# parameterise: A = f*h (px*cells), D (cells), cy0 (px), R (cells), theta
# scale-invariance: set R=1 (f scales inversely).
# residuals: chords + ladder + widest-row halfwidth
def model_chords(p):
    A, D, cy0, theta = p
    out = []
    for yy, w in CH.items():
        Y = A/(yy - cy0) - D
        s = 1.0 - Y*Y
        if s <= 0:
            out.append(1e3); continue
        out.append(A*np.sqrt(s)/(Y + D) - w)
    return np.array(out)

def model_ladder(p):
    A, D, cy0, theta = p
    out = []
    for j, ym in enumerate(LADDER):
        r = np.sin(j*theta)
        s = 1.0 - r*r
        if s <= 0:
            out.append(1e3); continue
        Y = np.sqrt(s)
        out.append(cy0 + A/(Y + D) - ym)
    return np.array(out)

def total(p):
    if p[0] <= 0 or p[1] <= -1 or p[2] > 250:
        return 1e18
    c = model_chords(p); l = model_ladder(p)
    return float(np.sum(c*c)/len(c) + np.sum(l*l)/len(l))

# coarse grid search
best = None
for cy0 in np.arange(-400.0, 245.0, 5.0):
    for A in np.arange(2000.0, 60000.0, 1000.0):
        for D in np.arange(0.05, 4.0, 0.1):
            for th in np.radians(np.arange(4.0, 12.0, 0.5)):
                v = total((A, D, cy0, th))
                if best is None or v < best[0]:
                    best = (v, A, D, cy0, th)
print("coarse:", best)
# refine
p = np.array(best[1:])
step = np.array([200.0, 0.02, 2.0, np.radians(0.2)])
cur = total(p)
for _ in range(600):
    imp = False
    for i in range(4):
        for s in (1, -1):
            q = p.copy(); q[i] += s*step[i]
            v = total(q)
            if v < cur: cur, p, imp = v, q, True
    if not imp:
        step *= 0.5
        if step.max() < 1e-6: break
A, D, cy0, th = p
print(f"FIT: A=f*h={A:.1f}  D/R={D:.3f}  cy0={cy0:.1f}  theta={np.degrees(th):.2f}deg  rms={np.sqrt(cur):.2f}")
print("ladder resid px:", " ".join(f"{v:+.1f}" for v in model_ladder(p)))
print("chord resid px:", " ".join(f"{v:+.1f}" for v in model_chords(p)))
# derived quantities (R=1):
# camera height & focal: A=f*h. Need another anchor: widest chord px 221 at
# Y=0 gives A*1/D... already in chords. Fix h in px via pitch: horizon cy0.
# Choose scale: set f via the spine spacing law at y=346:
# spine spacing dx = k*y_rel... check: N spines, at row y=346 (Y=0) k=f,
# halfwidth R*k = 221 -> f = 221 (R=1). then h = A/f, D px = D*f.
f = 221.0
h = A / f
print(f"scale set by widest chord: f/R={f:.1f}px h/R={h:.2f} D/R={D:.3f} pitch=atan(h/D)={np.degrees(np.arctan2(h,D)):.1f}deg horizon={cy0:.1f}")
# ring radii in cells:
rs = [np.sin(j*th) for j in range(27)]
print("ring radii (R=1):", [f"{r:.3f}" for r in rs])
# spine count from widest row: crossings x17..459 = 31 runs at y346
# predicted spine crossings at Y=0: x = 238 +- f*sin(i*2pi/N)*... full chord:
# every spine i crosses the centre row at x = 238 + f*R*sin(phi_i)*? NO:
# a radial line at angle phi from +Y axis crosses Y=0 at X = r*sin? radial
# line = all points (t*sin phi, t*cos phi); at Y=0 only t=0 (centre).
# CORRECTION: spines are radial; at row Y=0 (through centre) ALL spines pass
# through the centre point — but measured 31 runs along y=346 spaced 17 px!
# => the row y=346 is NOT through the plane centre; the runs ARE rings??
print("NOTE: 31 evenly spaced runs at y=346 spaced 17px = SPINES only if row")
print("avoids centre; radial lines cross an off-centre row at x=k*R'*sin(phi_i)")
