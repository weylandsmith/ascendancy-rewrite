#!/usr/bin/env python3
"""tABILS1 W10: pixel confirmation of the equal-column button law on the two
user witnesses of the Chamachies special-ability dialog (scratchpad/).

THE LAW (docs/re/_wip_tABILS1.md W2/W5; instruction-level, layout pass 0x34a04
at 0x34aad..0x34b1d in work/ascend_payload.bin):
    band x = [win X0+8, win X0+327], band y = [win Y0+217, win Y0+247];
    each ARMED child gets an EQUAL COLUMN of the band, in child-array order;
    a HIDDEN child takes NO COLUMN (msg 2 -> 0x30d63 clears its slot), so the
    survivor takes the WHOLE band.
ABILITYWIN windows.txt rect X0=60 Y0=100 X1=395 Y1=355 => band guest x
68..387. Two armed children -> column centres 147.5 / 307.0. One armed child
(charging dialog, child[0] hidden per tABIL-USE-2) -> centre 227.5. The
superseded reserved-slot model predicts the charging OK at 307.0 (off by ~80
guest px); the port's old text-packing law has the first label's LEFT EDGE at
the band start, not centred in column 1. Both are falsified by this script.

CALIBRATION IS INDEPENDENT OF THE PREDICTION: sx/ox are fit from the dialog's
own left/right FRAME LINES (measured per-image as the thin bright columns at a
body row, which sit at the window rect X0=60 / X1=395). Label centres are then
a pure prediction. DOSBox scaling is anisotropic, so only x is used (the band
y-band is located per-image from its own bright frame rows instead).
"""
from PIL import Image

WIN_X0, WIN_X1 = 60.0, 395.0
BAND_G = (68.0, 387.0)                     # X0+8 .. X0+327
MID_G = (BAND_G[0] + BAND_G[1]) / 2        # 227.5
CENTRES2 = ((BAND_G[0] + MID_G) / 2, (MID_G + BAND_G[1]) / 2)   # 147.5, 307.5->307


def lum(p):
    return (p[0] + p[1] + p[2]) / 3.0


def runs_of(pred, lo, hi, min_w=6, gap=18):
    runs, s = [], None
    for x in range(lo, hi):
        on = pred(x)
        if on and s is None:
            s = x
        if (not on or x == hi - 1) and s is not None:
            if x - s >= min_w:
                runs.append((s, x - 1))
            s = None
    g = []
    for a, b in runs:
        if g and a - g[-1][1] <= gap:
            g[-1][1] = b
        else:
            g.append([a, b])
    return g


def frame_cols(im, y_body):
    """The dialog's left/right frame lines at a body row: thin bright columns
    in the left 70% of the image (the right-hand UI rail is excluded)."""
    W, _ = im.size
    px = im.load()
    cand = [r for r in runs_of(lambda x: lum(px[x, y_body]) > 110, 0, int(W * 0.70),
                               min_w=2, gap=3) if r[1] - r[0] <= 6]
    return cand


def analyse(path, y_body, band_rows, want, label):
    im = Image.open(path).convert("RGB")
    px = im.load()
    cand = frame_cols(im, y_body)
    print(f"=== {label}: {path}")
    print(f"    frame-line candidates at y={y_body}: {cand}")
    if len(cand) < 2:
        print("    CANNOT CALIBRATE")
        return False
    # the frame is the OUTERMOST pair of thin bright columns; inner candidates
    # are body art (the portrait circle in the READY witness).
    L = sum(cand[0]) / 2.0
    R = sum(cand[-1]) / 2.0
    sx = (R - L) / (WIN_X1 - WIN_X0)
    ox = L - WIN_X0 * sx
    bx0, bx1 = ox + BAND_G[0] * sx, ox + BAND_G[1] * sx
    mid = ox + MID_G * sx
    print(f"    calib L{L} R{R} sx={sx:.4f} ox={ox:.1f}; band img {bx0:.0f}..{bx1:.0f}, "
          f"mid {mid:.1f}")
    y0, y1 = band_rows
    g = runs_of(lambda x: max(lum(px[x, y]) for y in range(y0, y1))
                - min(lum(px[x, y]) for y in range(y0, y1)) > 90,
                int(bx0) + 3, int(bx1) - 2)
    print(f"    label groups in band rows {y0}..{y1}: {g}")
    ok = len(g) == len(want)
    for i, (a, b) in enumerate(g):
        c = (a + b) / 2.0
        gv = (c - ox) / sx
        w = want[i]
        hit = abs(gv - w) <= 4.0
        ok = ok and hit
        print(f"      label{i+1} centre img {c:.1f} -> guest {gv:6.1f}  want {w:6.1f} "
              f"delta {gv - w:+5.2f} guest px  {'HIT' if hit else 'MISS'}")
    if not ok and len(g) != len(want):
        print(f"      GROUP COUNT {len(g)} != expected {len(want)}")
    print(f"    VERDICT: {'EQUAL-COLUMN LAW HOLDS' if ok else 'MISFIT'}")
    return ok


if __name__ == "__main__":
    a = analyse("scratchpad/Chamachies-special-ability-ready.png",
                y_body=300, band_rows=(482, 527), want=(147.5, 307.0),
                label="READY dialog, two armed children")
    b = analyse("scratchpad/chamachies-special-ability-charging.png",
                y_body=300, band_rows=(428, 469), want=(227.5,),
                label="CHARGING dialog, child[0] hidden -> one column")
    print("\nBOTH HOLD" if (a and b) else "\nNOT BOTH")
