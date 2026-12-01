#!/usr/bin/env python3
"""tSYSSCR2 fidelity (vectorised): render the port grid law in python and
score the grid-pixel overlap vs the t338 vendor capture; fit (H,B,DC,R,s0)."""
import numpy as np
from PIL import Image

vend = Image.open("work/r1/dbg-t338-20261107-224027/10_state16_screen.png").convert("RGB")
vp = vend.load()
def is_blue(r, g, b):
    return b > 90 and b > r + 40 and g > r + 20 and r < 160
MASK = np.zeros((480, 640), bool)
for y in range(240, 460):
    for x in range(9, 464):
        if is_blue(*vp[x, y]):
            MASK[y, x] = True
BAND = MASK[240:460, 9:464]
YS = np.arange(200, 471)
JS = np.arange(-13, 14)
TT = np.linspace(0, 2 * np.pi, 3000)

def drawn_mask(H, B, DC, R, s0):
    d = np.zeros((480 - 240, 640 - 9), bool)   # rows 240..479, cols 9..639
    # ladder rows
    yl = np.round(H + B / (DC + JS)).astype(int)
    ok = (yl >= 240) & (yl < 460)
    Yl = B / (np.where(ok, yl, 1) - H) - DC
    wl = s0 * (np.where(ok, yl, 1) - H) * np.sqrt(np.clip(R * R - Yl * Yl, 0, None))
    for yy, w in zip(yl[ok], wl[ok]):
        x0 = max(9, int(round(238 - w))); x1 = min(463, int(round(238 + w)))
        if x0 <= x1:
            d[yy - 240, x0 - 9:x1 - 9 + 1] = True
    # spines
    for i in JS:
        Yb = B / (YS - H) - DC
        inside = np.abs(Yb) < R
        w = np.zeros_like(Yb)
        w[inside] = s0 * (YS[inside] - H) * np.sqrt(R * R - Yb[inside] ** 2)
        x = 238 + s0 * (YS - H) * i
        sel = (inside & (np.abs(x - 238) <= w) & (x >= 9) & (x <= 463)
               & (YS >= 240) & (YS < 460))
        d[YS[sel] - 240, np.round(x[sel]).astype(int) - 9] = True
    # rim ellipse
    Xr, Yr = R * np.cos(TT), R * np.sin(TT)
    den = DC + Yr
    ok = den > 1
    yr = H + B / np.where(ok, den, 1)
    xr = 238 + s0 * (yr - H) * Xr
    ok &= (xr >= 9) & (xr < 464) & (yr >= 240) & (yr < 460)
    d[np.round(yr[ok]).astype(int) - 240, np.round(xr[ok]).astype(int) - 9] = True
    return d[:460 - 240, :464 - 9]

def score(p):
    d = drawn_mask(*p)
    inter = int((d & BAND).sum())
    return 2 * inter / (d.sum() + BAND.sum())

if __name__ == "__main__":
    import sys
    mode = sys.argv[1] if len(sys.argv) > 1 else "constrained"
    if mode == "free":
        p = np.array([-26.11, 18004.5, 51.76, 13.5, 0.04630])
        step = np.array([2.0, 40.0, 0.2, 0.05, 0.0002])
    else:
        # CONSTRAINED family: the outermost ladder lines (j=+-13) land on the
        # measured rim rows 253/440 EXACTLY: H + B/(DC+-R) = 253/440.
        best = None
        for DC in np.arange(40.0, 70.0, 0.5):
            for Rd in np.arange(12.6, 14.4, 0.2):
                B = 187.0 / (1.0 / (DC - Rd) - 1.0 / (DC + Rd))
                H = 253.0 - B / (DC + Rd)
                for s0 in np.arange(0.0455, 0.0521, 0.0005):
                    v = score((H, B, DC, Rd, s0))
                    if best is None or v > best[0]:
                        best = (v, H, B, DC, Rd, s0)
        print("coarse:", [f"{v:.4f}" for v in best])
        p = np.array(best[1:]); step = np.array([1.0, 20.0, 0.05, 0.02, 0.00005])
    cur = score(p)
    for _ in range(60):
        imp = False
        for i in range(5):
            for sg in (1, -1):
                q = p.copy(); q[i] += sg * step[i]
                v = score(q)
                if v > cur + 1e-6:
                    cur, p, imp = v, q, True
        if not imp:
            step *= 0.5
            if step.max() < 1e-5:
                break
    d = drawn_mask(*p)
    inter = int((d & BAND).sum())
    print(f"FIT[{mode}]: H={p[0]:.2f} B={p[1]:.1f} DC={p[2]:.3f} R={p[3]:.2f} "
          f"s0={p[4]:.5f} F1={cur:.4f} inter={inter}/{int(BAND.sum())} "
          f"drawn={int(d.sum())}")
    lad = np.round(p[0] + p[1] / (p[2] + 13.0 - np.arange(27)))
    LAD = np.array([253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302,
                    308, 315, 321, 328, 335, 343, 350, 359, 367, 376, 385,
                    395, 406, 417, 428, 440])
    print("rows:", lad.astype(int).tolist())
    print("meas:", LAD.tolist(), "exact:", int((lad == LAD).sum()), "/27")
