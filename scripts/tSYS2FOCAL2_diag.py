#!/usr/bin/env python3
"""tSYS2FOCAL-2 WITNESS DIAGNOSTICS.

Joint test of the MEASURED camera triple (f=726.2952271 [win+0x4e6e],
tilt atan(1/3)=18.434949 [win+0x4f06/0a], principal row 239 [rect 7,7..465,472
centre via the 0x53374 centre-adds]) against the t338 drawn grid mask, and
against the tSYSSCR-2 F9 fit (H=-4.50 B=15831.7 DC=48.60 R=13.98 s0=0.04843,
F1=0.8121).

Camera algebra (derived here, verified both directions):
  row(Y) = p - f*tan t + f*h*sec^2 t / (D + h*tan t + Y)
         = H  +      B        / (DC   +    Y)
  so  H = p - f*tan t ;  B = f*h/cos^2 t ;  DC = D + h*tan t ;  B*s0 = f/cos t
  x - cx = (f/cos t) * X / (DC + Y)
Free scene params: p (principal row), h (camera height), D (standoff), R (disc
radius). The record pins f, t, p; the fit pins H, B, DC, R, s0.
"""
import numpy as np, math, importlib.util, sys

spec = importlib.util.spec_from_file_location("fid", "scripts/tSYSSCR2_fidelity.py")
fid = importlib.util.module_from_spec(spec); spec.loader.exec_module(fid)
BAND = fid.BAND                       # vendor blue mask rows240..459 cols9..463
F = 726.2952271
T = math.atan(1.0/3.0); COS_T = 3/math.sqrt(10); SIN_T = 1/math.sqrt(10); TAN_T = 1/3
H_REC = 239.0 - F*TAN_T               # -3.098376
P_REC = 239.0
F9 = (-4.50, 15831.7, 48.60, 13.98, 0.04843)
LAD = np.array([253,257,261,266,270,275,280,285,291,296,302,308,315,321,328,
                335,343,350,359,367,376,385,395,406,417,428,440])

def lad_rows(H, B, DC):
    j = np.arange(13, -14, -1)
    return np.round(H + B/(DC + j)).astype(int)
def lad_rms(H, B, DC):
    return float(np.sqrt(np.mean((lad_rows(H, B, DC) - LAD)**2)))

def implied(H, B, DC, s0):
    """invert (H,B,DC,s0) -> (f, tilt, p, h, D)"""
    tan_t = (P_REC - H)/F
    t = math.atan(tan_t)
    h = B*math.cos(t)**2/F
    return dict(f_from_Bs0=B*s0, tilt_deg=math.degrees(t), p=p_rec_from(H),
                h=h, D=DC - h*tan_t, s0_implied=math.cos(t)/h, s0=s0)
def p_rec_from(H):
    return H + F*((P_REC - H)/F)   # tautology guard (p is fixed by construction)

def fit_from(p, h, D, R, t=T, f=F):
    """record-gauge parameterisation: p row, h height, D standoff, R disc."""
    H = p - f*math.tan(t)
    B = f*h/math.cos(t)**2
    DC = D + h*math.tan(t)
    s0 = math.cos(t)/h
    return (H, B, DC, R, s0)

def score(p): return fid.score(p)

def climb(p0, step0, free):
    p = np.array(p0, float); step = np.array(step0, float); cur = score(p)
    for _ in range(80):
        imp = False
        for i in free:
            for sg in (1, -1):
                q = p.copy(); q[i] += sg*step[i]
                v = score(q)
                if v > cur + 1e-9: cur, p, imp = v, q, True
        if not imp:
            step *= 0.5
            if step.max() < 1e-7: break
    return cur, p

def coarse(prange, hrange, Drange, Rrange):
    best = None
    for p in prange:
        for h in hrange:
            for D in Drange:
                for R in Rrange:
                    v = score(fit_from(p, h, D, R))
                    if best is None or v > best[0]: best = (v, p, h, D, R)
    return best

def show(tag, p):
    H, B, DC, R, s0 = p
    im = implied(H, B, DC, s0)
    print(f"{tag:34s} F1={score(p):.4f} H={H:8.3f} B={B:9.1f} DC={DC:7.3f} "
          f"R={R:6.3f} s0={s0:.6f}")
    print(f"{'':34s} ladder rms={lad_rms(H,B,DC):.3f} "
          f"exact {int((lad_rows(H,B,DC)==LAD).sum())}/27 | implied: "
          f"tilt={im['tilt_deg']:.4f}deg h={im['h']:.4f} D={im['D']:.4f} "
          f"B*s0={im['f_from_Bs0']:.3f} s0_implied={im['s0_implied']:.6f}")

print("== measured constants ==")
print(f"f={F} tilt={math.degrees(T):.6f}deg H_record={H_REC:.4f} "
      f"B*s0(record)={F/COS_T:.4f} h(record,s0=.04843)={COS_T/0.04843:.4f}")
show("F9 fit (baseline)", F9)

mode = sys.argv[1] if len(sys.argv) > 1 else "all"

if mode in ("all", "A"):
    print("\n== A: record pins f,t,p EXACTLY; free h, D, R ==")
    b = coarse([P_REC], np.arange(18.5, 20.61, 0.2), np.arange(38.0, 46.01, 0.25),
               np.arange(13.0, 15.01, 0.2))
    print("coarse:", [round(v, 4) for v in b])
    # free in (h, D, R) space; p stays pinned at P_REC
    def sc(h, D, R): return score(fit_from(P_REC, h, D, R))
    q = np.array([b[2], b[3], b[4]]); st = np.array([0.005, 0.01, 0.01]); cur = sc(*q)
    for _ in range(60):
        imp = False
        for i in range(3):
            for sg in (1, -1):
                w = q.copy(); w[i] += sg*st[i]; v = sc(*w)
                if v > cur + 1e-9: cur, q, imp = v, w, True
        if not imp:
            st *= 0.5
            if st.max() < 1e-7: break
    show("A record f,t,p fixed (best)", fit_from(P_REC, *q))
    print(f"{'':34s} -> h={q[0]:.4f} D={q[1]:.4f} R={q[2]:.4f} F1={cur:.4f}")

if mode in ("all", "B"):
    print("\n== B: record pins f,t EXACTLY; p ALSO FREE (is the tilt or the ROW "
          "the binding constraint?) ==")
    b = coarse(np.arange(236.0, 242.01, 0.5), np.arange(19.0, 20.11, 0.1),
               np.arange(41.0, 43.51, 0.2), np.arange(13.4, 14.61, 0.1))
    print("coarse:", [round(v, 4) for v in b])
    def sc(p, h, D, R): return score(fit_from(p, h, D, R))
    q = np.array(b[1:]); st = np.array([0.05, 0.02, 0.02, 0.02]); cur = sc(*q)
    for _ in range(60):
        imp = False
        for i in range(4):
            for sg in (1, -1):
                w = q.copy(); w[i] += sg*st[i]; v = sc(*w)
                if v > cur + 1e-9: cur, q, imp = v, w, True
        if not imp:
            st *= 0.5
            if st.max() < 1e-7: break
    p = fit_from(*q)
    show("B record f,t fixed, p free", p)
    print(f"{'':34s} -> p={q[0]:.3f} h={q[1]:.4f} D={q[2]:.4f} R={q[3]:.4f} "
          f"F1={cur:.4f}")

if mode in ("all", "C"):
    print("\n== C: free-5 (no record constraint) — the metric's own optimum ==")
    v, p = climb(list(F9), [1.0, 20.0, 0.05, 0.02, 0.00005], range(5))
    show("C free-5", p)

if mode in ("all", "D"):
    print("\n== D: metric sensitivity — F1 vs a pure H shift off the F9 fit ==")
    for dH in (-2.0, -1.5, -1.0, -0.5, 0.0, 0.5, 1.0, 1.4, 2.0):
        p = list(F9); p[0] += dH
        print(f"   H={p[0]:7.3f} F1={score(p):.4f}")
    print("   => the pixel metric's H tolerance; a 1.4 px H error alone costs "
          "this much")

if mode in ("all", "E"):
    print("\n== E: tolerance metric (dilate both masks by 1 px) — does the "
          "record gauge close the gap under +-1px? ==")
    from scipy.ndimage import binary_dilation
    st_ = np.ones((3, 3), bool)
    BD = binary_dilation(BAND, st_)
    def score_tol(p):
        d = fid.drawn_mask(*p)
        inter = int((binary_dilation(d, st_) & BD).sum())
        a = int(binary_dilation(d, st_).sum())
        return 2*inter/(a + int(BD.sum()))
    for tag, p in (("F9 fit", F9),
                   ("A record f,t,p", fit_from(P_REC, 19.5888, 42.2204, 13.98)),
                   ("record+D fit", fit_from(P_REC, 19.5888, 42.0304, 13.98))):
        print(f"   {tag:16s} F1={score(p):.4f} F1_tol1={score_tol(p):.4f}")
