#!/usr/bin/env python3
"""tP10SUNSIZE probe 12 — VALIDATE THE 0x5d5a1 RESAMPLE MODEL ON THE HEADER
DISC, SWEIPPING THE SUB-PIXEL PHASE (probe 11 had a phase bug).

probe11's dest-iterated sweep varied only the INTEGER dest origin. At scale
s = 0.2 the source sample of dest pixel x is floor((x-ox)/s) = 5*(x-ox), so
moving ox by one dest pixel shifts the source sample by exactly 1/s = 5 source
pixels — always the SAME phase modulo 5. probe11 therefore tested exactly ONE
sub-pixel phase and its 5.6% header score says nothing about the model.

The vendor blitter's fractional accumulator (tSYSSCR7 F17: dest advanced by
step-delta tables [ebx*4+0x8458]/[ebx*4+0x8b008] built from the fractional
accumulators edx/ecx) means the origin can sit at a SUB-PIXEL offset, i.e.
source sample = floor(x/s + phi) for phi in [0,1). Sweep phi.

GROUND TRUTH: the t338 header disc is suns.shp rec [star+0] at scale 0.2
(tSYSSCR7 F15/F16 — the fire's esi held decoded rec-11 row bytes byte-identical
to the file, for the b2 session's star Vega). The t338 session's star is
Icarus, starstat type 12 (tSYS2-SUN F1), so the t338 header disc is rec 12 at
0.2 into surface rect {474,7,632,37} (screen = surface + (2,7) per tSYSSCR7
F12). Measured header disc: x482..496 y15..28 (tSYSSCR3 F5).
If a (scale, phase, origin) reproduces the header disc at high exact-index
agreement, the model is VALIDATED and can be applied to the field sun; if not,
offline blit modelling is NOT a trustworthy instrument for this seam and the
seam needs a runtime witness instead (say so, do not guess).
"""
import struct, os
import numpy as np

ROOT = "/home/hrethric/projects/ascendancy"
DATA = ROOT + "/extracted/ascend01/data"


def walk_rows(img, i, W, H):
    out = np.full((H, W), -1, dtype=np.int16)
    for r in range(H):
        p = 0
        while True:
            if i >= len(img):
                return out, False
            C = int(img[i]); i += 1
            if C == 0:
                break
            if C == 1:
                p += int(img[i]); i += 1
                continue
            n = C >> 1
            if C & 1:
                if p + n <= W:
                    out[r, p:p+n] = img[i:i+n]
                i += n
            else:
                v = int(img[i]); i += 1
                if p + n <= W:
                    out[r, p:p+n] = v
    return out, True


d = open(DATA + "/suns.shp", "rb").read()
arr = np.frombuffer(d, dtype=np.uint8)
count, tsz = struct.unpack("<II", d[4:12])
starts = [0x10 + tsz]
for j in range(1, count):
    starts.append(struct.unpack("<I", d[0x10 + (j-1)*8:0x14 + (j-1)*8])[0])
starts.append(len(d))
rec = {}
for k in range(count):
    s = starts[k]
    s_off = s + 8 if k == 0 else s + 0x18
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack("<4i", d[b_off:b_off+16])
    W, H = R - L + 1, B - T + 1
    idx, ok = walk_rows(arr, s_off, W, H)
    rec[k] = dict(idx=idx, W=W, H=H, L=L, T=T)

img = np.load("/tmp/t338_idx_exact.npy")


def fit(target, box, recs, scales, label):
    """Score dest-iterated resample with an explicit sub-pixel phase."""
    tx0, ty0, tx1, ty1 = box
    tgt = img[ty0:ty1, tx0:tx1].astype(np.int16)
    th, tw = tgt.shape
    # only score where the target is not the surrounding backdrop
    bg = np.isin(tgt, [0, 1, 200, 196, 201])
    results = []
    for k in recs:
        a = rec[k]["idx"]
        for s in scales:
            for phy_i in range(0, 20):        # phase in 1/20ths of a dest px
                for phx_i in range(0, 20):
                    phy = phy_i / 20.0
                    phx = phx_i / 20.0
                    ys = np.clip(((np.arange(th) + phy) / s).astype(int), 0, a.shape[0] - 1)
                    xs = np.clip(((np.arange(tw) + phx) / s).astype(int), 0, a.shape[1] - 1)
                    pred = a[np.ix_(ys, xs)]
                    op = (pred >= 0) & (~bg)
                    n = int(op.sum())
                    if n < 20:
                        continue
                    agree = int(((pred == tgt) & op).sum())
                    results.append((agree / n, n, agree, k, s, phx, phy))
    results.sort(reverse=True)
    print("\n%s — top 10 (agreement over predicted-opaque-and-target-foreground):" % label)
    for r in results[:10]:
        print("  %5.1f%%  n=%3d agree=%3d  rec k%-2d s=%.3f phase=(%.2f,%.2f)"
              % (r[0]*100, r[1], r[2], r[3], r[4], r[5], r[6]))
    return results


# (1) HEADER GROUND TRUTH: rec 12 at scale 0.2, measured disc x482..496 y15..28
fit(None, (481, 14, 498, 30), [12, 11, 1, 9], [0.2, 0.25, 1/3, 0.5],
    "HEADER disc (t338, x481..497 y14..29), rec12/11/1/9")

# (2) THE FIELD SUN under the same model
fit(None, (227, 229, 245, 248), [12, 1, 9, 2],
    [0.2, 0.25, 1/3, 0.375, 0.5, 0.75, 1.0],
    "FIELD sun (t338, x227..244 y229..247)")
