#!/usr/bin/env python3
"""tSYS2FOCAL-2: falsifiable joint test of the MEASURED camera triple against
the t338 grid capture.

The measured triple (tSYS2FOCAL-1 F1/F7/F8):
  f    = 726.2952271  = float32(229/tan(17.5deg))   [win+0x4e6e]
  tilt = atan(1/3) = 18.434949 deg                  [win+0x4f06/0x4f0a]
  principal row = 239 (rect 7,7..465,472 centre)    [win+0x4f22 add]

Camera-geometry derivation (verified self-consistent both ways):
  row(Y) = H + B/(DC + Y),  horizon H = 239 - f*tan(t)
  B = f*h*sec^2(t) = f/(s0*cos t) with h = cos(t)/s0 (height of camera)
  x-cx = zs*B*s0*X/(DC+Y)  =>  B*s0 = f/cos t  (the 0.15% identity F9 already
  satisfied: 766.7293*cos(atan(1/3)) = 727.383 vs 726.295)
  DC = D + h*tan(t)  where D = camera-foot standoff from disc centre:
  NOT determined by the camera record — it is a scene parameter.

So the joint test is: freeze H, B (from f, t, s0), fit ONLY (D, R) [and
optionally s0] against the grid mask; compare F1 to the 5-free F9 fit.
Baseline F9 = (-4.50, 15831.7, 48.60, 13.98, 0.04843) -> F1 0.8121.
"""
import numpy as np, math, importlib.util, sys

spec = importlib.util.spec_from_file_location("fid", "scripts/tSYSSCR2_fidelity.py")
fid = importlib.util.module_from_spec(spec); spec.loader.exec_module(fid)

F = 726.2952271
T = math.atan(1.0/3.0)
COS_T = 3.0/math.sqrt(10.0)
SIN_T = 1.0/math.sqrt(10.0)
H_MEAS = 239.0 - F*math.tan(T)          # -3.0984
F9 = (-4.50, 15831.7, 48.60, 13.98, 0.04843)
LAD = np.array([253, 257, 261, 266, 270, 275, 280, 285, 291, 296, 302,
                308, 315, 321, 328, 335, 343, 350, 359, 367, 376, 385,
                395, 406, 417, 428, 440])

def rows(H, B, DC):
    j = np.arange(-13, 14)
    return np.round(H + B/(DC + j)).astype(int)

def rms_rows(H, B, DC):
    return float(np.sqrt(np.mean((rows(H, B, DC) - LAD)**2)))

def gauge(D, s0, R):
    h = COS_T/s0
    B = F/(s0*COS_T)
    DC = D + h*math.tan(T)
    return (H_MEAS, B, DC, R, s0)

def main():
    print(f"H_MEAS = {H_MEAS:.4f}   F9 baseline F1 = {fid.score(F9):.4f}")
    # sanity: F9's own implied standoff at 30deg tilt
    h30 = math.cos(math.radians(30))/0.04843
    D30 = 48.60 - h30*math.tan(math.radians(30))
    print(f"F9 implied standoff at 30deg tilt: D = {D30:.4f}")
    print(f"F9 ladder rms = {rms_rows(*F9[:3]):.4f} px "
          f"exact {int((rows(*F9[:3])==LAD).sum())}/27")

    # (1) naive task-reading: D = 38.28 survives -> single point
    g = gauge(38.2758, 0.04843, 13.98)
    print(f"naive D=38.28: H={g[0]:.2f} B={g[1]:.1f} DC={g[2]:.3f} "
          f"F1={fid.score(g):.4f} rows rms={rms_rows(*g[:3]):.3f}")

    # (2) fit D only (s0, R fixed at F9): coarse then refine
    best = None
    for D in np.arange(30.0, 60.0, 0.05):
        v = fid.score(gauge(D, 0.04843, 13.98))
        if best is None or v > best[0]: best = (v, D)
    print(f"D-only coarse best: F1={best[0]:.4f} D={best[1]:.2f}")
    for _ in range(8):
        step = 0.05
        v0, D0 = best
        for d in np.arange(-step, step+1e-9, step/5):
            v = fid.score(gauge(D0+d, 0.04843, 13.98))
            if v > best[0]: best = (v, D0+d)
    print(f"D-only refined: F1={best[0]:.4f} D={best[1]:.3f}")

    # (3) fit D and R
    best2 = None
    for D in np.arange(best[1]-2.0, best[1]+2.0, 0.02):
        for R in np.arange(12.0, 16.01, 0.02):
            v = fid.score(gauge(D, 0.04843, R))
            if best2 is None or v > best2[0]: best2 = (v, D, R)
    print(f"D+R best: F1={best2[0]:.4f} D={best2[1]:.3f} R={best2[2]:.3f}")

    # (4) fit D, R, s0 (B stays tied to the measured f via B=f/(s0 cos t))
    p = np.array([best2[1], best2[2], 0.04843]); step = np.array([0.05, 0.05, 0.0002])
    cur = fid.score(gauge(*p))
    for _ in range(40):
        imp = False
        for i in range(3):
            for sg in (1, -1):
                q = p.copy(); q[i] += sg*step[i]
                v = fid.score(gauge(*q))
                if v > cur + 1e-9: cur, p, imp = v, q, True
        if not imp:
            step *= 0.5
            if step.max() < 1e-6: break
    g = gauge(*p)
    print(f"D+R+s0 best: F1={cur:.4f} D={p[0]:.4f} R={p[1]:.4f} s0={p[2]:.6f}")
    print(f"  -> H={g[0]:.4f} B={g[1]:.1f} DC={g[2]:.4f} "
          f"B*s0={g[1]*g[4]:.4f} (f/cos t = {F/COS_T:.4f})")
    print(f"  rows rms={rms_rows(*g[:3]):.4f} exact {int((rows(*g[:3])==LAD).sum())}/27")
    print(f"  h = {COS_T/p[2]:.4f} cells   D = {p[0]:.4f} cells")

    # (5) the ladder-row test alone (no pixel mask): can ANY D under the
    # measured f,t reproduce the 27 measured rows to F9-level rms?
    bestR = None
    for D in np.arange(30.0, 70.0, 0.001):
        r = rms_rows(H_MEAS, F/(0.04843*COS_T), D + (COS_T/0.04843)*math.tan(T))
        if bestR is None or r < bestR[0]: bestR = (r, D)
    print(f"ladder-rms-only best over D: rms={bestR[0]:.4f} D={bestR[1]:.3f}")

if __name__ == "__main__":
    main()
