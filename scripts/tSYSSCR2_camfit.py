#!/usr/bin/env python3
"""tSYSSCR-2 F2: fit the vendor state-16 field camera.
1) silhouette conic fit of the grid disk
2) camera model: plane z=0 disk radius R, camera elevation e at distance d
   looking at origin; pinhole f px, principal point (cx0,cy0).
3) ring radii + spoke angles via plane homography inverse.
"""
import numpy as np, json
from PIL import Image

IMG = "work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
im = Image.open(IMG).convert("RGB"); px = im.load()

def is_blue(r, g, b):
    return b > 90 and b > r + 40 and g > r + 20 and g < 220 and r < 120

# grid mask
mask = np.zeros((480, 640), bool)
for y in range(7, 473):
    for x in range(7, 466):
        if is_blue(*px[x, y]):
            mask[y, x] = True

# boundary points: per-row min/max x, per-col min/max y, in the grid band
pts = []
for y in range(240, 470):
    xs = np.where(mask[y, 7:466])[0]
    if len(xs) > 3:
        pts.append((xs[0] + 7, y)); pts.append((xs[-1] + 7, y))
for x in range(7, 466):
    ys = np.where(mask[240:470, x])[0]
    if len(ys) > 3:
        pts.append((x, ys[0] + 240)); pts.append((x, ys[-1] + 240))
pts = np.array(pts, float)

# conic fit: Ax^2+Bxy+Cy^2+Dx+Ey+F=0
X, Y = pts[:, 0], pts[:, 1]
M = np.c_[X*X, X*Y, Y*Y, X, Y, np.ones(len(X))]
_, _, Vt = np.linalg.svd(M, full_matrices=True)
A, B, C, D, E, F = Vt[-1]
# ellipse center
den = B*B - 4*A*C
cx = (2*C*D - B*E) / den
cy = (2*A*E - B*D) / den
# semi-axes
val = A*cx*cx + B*cx*cy + C*cy*cy - F
cu, cvt = np.linalg.eig([[A, B/2], [B/2, C]])
a = np.sqrt(val/cu[0]); b = np.sqrt(val/cu[1])
if a < b: a, b = b, a
ang = np.degrees(np.arctan2(cvt[1, 0], cvt[0, 0]))
print(f"conic: center=({cx:.1f},{cy:.1f}) a={a:.1f} b={b:.1f} rot={ang:.2f}deg")

# camera fit: for disk radius R=1, params (f, d, e). screen center fixed (cx0,cy0).
# camera pos C = (0, -d*cos e, d*sin e); fwd = -C/d; right=(1,0,0);
# up = fwd x right? build properly:
def project(p, f, d, e, cx0, cy0):
    C = np.array([0.0, -d*np.cos(e), d*np.sin(e)])
    fwd = -C / np.linalg.norm(C)
    right = np.array([1.0, 0.0, 0.0])
    up = np.cross(fwd, right)  # check sign below
    up = -up
    v = np.asarray(p) - C
    zc = v @ fwd
    return np.array([cx0 + f*(v@right)/zc, cy0 - f*(v@up)/zc])

def silhouette_resid(th):
    f, d, e = th
    ths = np.linspace(0, 2*np.pi, 180, endpoint=False)
    P = np.c_[np.cos(ths), np.sin(ths), np.zeros_like(ths)]
    S = np.array([project(p, f, d, e, cx, cy) for p in P])  # principal pt = conic center? no, use fit var
    # conic of the projected ellipse from these samples
    Xs, Ys = S[:, 0], S[:, 1]
    Ms = np.c_[Xs*Xs, Xs*Ys, Ys*Ys, Xs, Ys, np.ones(len(Xs))]
    _, _, Vts = np.linalg.svd(Ms, full_matrices=True)
    c = Vts[-1]
    # normalise both conics (F=1 style scaling by norm)
    c0 = np.array([A, B, C, D, E, F]); c0 = c0/np.linalg.norm(c0); c = c/np.linalg.norm(c)
    if np.dot(c0, c) < 0: c = -c
    return np.abs(c0 - c)

# grid search then refine (principal point unknown too: fit cx0, cy0 as well)
def resid5(th):
    f, d, e, cx0, cy0 = th
    ths = np.linspace(0, 2*np.pi, 180, endpoint=False)
    P = np.c_[np.cos(ths), np.sin(ths), np.zeros_like(ths)]
    S = np.array([project(p, f, d, e, cx0, cy0) for p in P])
    Xs, Ys = S[:, 0], S[:, 1]
    Ms = np.c_[Xs*Xs, Xs*Ys, Ys*Ys, Xs, Ys, np.ones(len(Xs))]
    _, _, Vts = np.linalg.svd(Ms, full_matrices=True)
    c = Vts[-1]
    c0 = np.array([A, B, C, D, E, F]); c0 = c0/np.linalg.norm(c0); c = c/np.linalg.norm(c)
    if np.dot(c0, c) < 0: c = -c
    return c0 - c

best = None
import itertools
for e in np.radians(np.arange(10, 60, 2)):
    for d in np.arange(1.5, 8.0, 0.25):
        for f in np.arange(200, 1400, 50):
            r = resid5([f, d, e, cx, cy])
            s = float(np.sum(r*r))
            if best is None or s < best[0]:
                best = (s, f, d, e)
print(f"grid best: sse={best[0]:.5f} f/R={best[1]:.1f} d/R={best[2]:.2f} e={np.degrees(best[3]):.1f}deg (principal=conic center)")

# refine all 5 with coordinate descent (no scipy in revenv)
th = np.array([best[1], best[2], best[3], cx, cy], float)
step = np.array([20.0, 0.5, np.radians(2.0), 4.0, 4.0])
cur = float(np.sum(resid5(th)**2))
for it in range(400):
    improved = False
    for i in range(5):
        for sgn in (+1, -1):
            t2 = th.copy(); t2[i] += sgn*step[i]
            v = float(np.sum(resid5(t2)**2))
            if v < cur:
                cur, th, improved = v, t2, True
    if not improved:
        step *= 0.5
        if step.max() < 1e-5: break
f, d, e, cx0, cy0 = th
print(f"refined: sse={cur:.6f} f/R={f:.1f} d/R={d:.3f} e={np.degrees(e):.2f}deg pp=({cx0:.1f},{cy0:.1f})")

# where does the ORIGIN (sun) project?
o = project(np.zeros(3), f, d, e, cx0, cy0)
print(f"origin(sun) projects to ({o[0]:.1f},{o[1]:.1f})")
# horizon y (plane at infinity along -y): y = cy0 - f*tan(e)
print(f"horizon y = {cy0 - f*np.tan(e):.1f}")

# inverse homography screen->plane (z=0): ray-crop
def unproject(sx, sy, f, d, e, cx0, cy0):
    C = np.array([0.0, -d*np.cos(e), d*np.sin(e)])
    fwd = -C/np.linalg.norm(C)
    right = np.array([1.0, 0.0, 0.0]); up = -np.cross(fwd, right)
    dirv = (sx-cx0)*right + (-(sy-cy0))*up + f*fwd
    t = - (C @ np.array([0,0,1.0]) + 0) / (dirv @ np.array([0,0,1.0]))
    # solve C + t*dirv has z=0: Cz + t*dirv_z = 0
    t = -C[2]/dirv[2]
    P = C + t*dirv
    return P[:2]

json.dump(dict(conic=[A,B,C,D,E,F], cam=dict(f=f,d=d,e=float(e),cx0=cx0,cy0=cy0)),
          open("/tmp/t2_cam.json","w"), indent=1)

# ring radii: scan the column x=cx0 downward from origin y to silhouette bottom;
# blue crossings = ring intersections along +y world axis
colx = int(round(cx0))
cross = []
prev = False
for y in range(int(o[1])+2, 470):
    hit = mask[y, colx-1:colx+2].any()
    if hit and not prev: cross.append(y)
    prev = hit
print("ring crossings down +y column:", cross)
for y in cross:
    p = unproject(colx, y, f, d, e, cx0, cy0)
    print(f"  y={y} -> plane (x={p[0]:+.3f}, y={p[1]:+.3f}) r={np.hypot(*p):.3f}")
