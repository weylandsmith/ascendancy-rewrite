#!/usr/bin/env python3
"""tP10SUNSIZE probe 11 — VALIDATE THE BLIT MODEL ON THE HEADER DISC, then
re-test the field sun with whichever model survives.

Ground truth pair (tSYSSCR7 F15/F16, byte-verified at the debugger fire): the
STATE-16 HEADER disc is suns.shp record [star+0] drawn by 0x5d5a1 at scale
0x3333/0x10000 = 0.2 into surface rect {474,7,632,37}, raw index copy. In the
t338 capture the star is Icarus (starstat type 12, tSYS2-SUN F1) so the header
disc there is rec 12 at 0.2 -> 76x77 * 0.2 = 15.2x15.4, and the measured header
disc is x482..496 y15..28 = 15x14 (tSYSSCR3 F5). SAME RECORD, SAME SESSION as
the field sun — so the header is a controlled test of the resampling model.

Two candidate models:
  DEST-ITERATED (nearest subsample): dest px i samples source px floor(i/s).
      A 26%-opaque source can never exceed ~26% dest coverage.
  SOURCE-ITERATED (tSYSSCR7 F17's reading: 4-source-byte groups, dest advanced
      by step-delta tables from the fractional accumulator, later writes
      overwrite): coverage = 1-(1-p)^(1/s^2) ~ solid for p=0.26 at s=0.2.
Score both against the measured header disc; the winner is the model.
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

# ---- the measured header disc in the t338 capture
HX0, HY0, HX1, HY1 = 480, 13, 500, 31
hdr = img[HY0:HY1, HX0:HX1].astype(np.int16)
import collections
c = collections.Counter(hdr.reshape(-1).tolist())
print("header patch %dx%d x%d..%d y%d..%d census:" % (hdr.shape[1], hdr.shape[0], HX0, HX1-1, HY0, HY1-1))
print("  ", {int(k): int(v) for k, v in sorted(c.items(), key=lambda kv: -kv[1])[:18]})


def render_src_iter(a, s, ox, oy, shape):
    dh, dw = shape
    canvas = np.full((dh, dw), -1, dtype=np.int16)
    ys, xs = np.nonzero(a >= 0)
    dx = (xs * s).astype(np.int32) + ox
    dy = (ys * s).astype(np.int32) + oy
    vals = a[ys, xs]
    order = np.lexsort((dx, dy))
    ok = (dx[order] >= 0) & (dx[order] < dw) & (dy[order] >= 0) & (dy[order] < dh)
    canvas[dy[order][ok], dx[order][ok]] = vals[order][ok]
    return canvas


def render_dst_iter(a, s, ox, oy, shape):
    dh, dw = shape
    H, W = a.shape
    canvas = np.full((dh, dw), -1, dtype=np.int16)
    xs = np.clip((np.arange(dw) / s).astype(int), 0, W - 1)
    ys = np.clip((np.arange(dh) / s).astype(int), 0, H - 1)
    canvas[:, :] = a[np.ix_(ys, xs)]
    return canvas


def score(pred, tgt, label):
    op = pred >= 0
    n = int(op.sum())
    if n == 0:
        return 0.0
    agree = int(((pred == tgt) & op).sum())
    # agreement restricted to the target's non-background px (bg = 0 and 200-ish chrome)
    return agree / n


print("\n=== HEADER DISC MODEL TEST (rec 12 @ 0.2, source-iterated) ===")
r = rec[12]
best = []
for name, fn in (("src-iter", render_src_iter), ("dst-iter", render_dst_iter)):
    bb = None
    for s in (0.2, 0.25):
        dh = int(np.ceil(r["H"] * s)) + 1
        dw = int(np.ceil(r["W"] * s)) + 1
        for oy in range(0, hdr.shape[0] - 0):
            for ox in range(0, hdr.shape[1] - 0):
                canvas = np.full(hdr.shape, -1, dtype=np.int16)
                ys, xs = np.nonzero(r["idx"] >= 0)
                dx = (xs * s).astype(np.int32) + ox
                dy = (ys * s).astype(np.int32) + oy
                if name == "src-iter":
                    vals = r["idx"][ys, xs]
                    order = np.lexsort((dx, dy))
                    okm = (dx[order] >= 0) & (dx[order] < hdr.shape[1]) & (dy[order] >= 0) & (dy[order] < hdr.shape[0])
                    canvas[dy[order][okm], dx[order][okm]] = vals[order][okm]
                else:
                    sub = render_dst_iter(r["idx"], s, ox, oy, hdr.shape)
                    canvas = sub
                sc = score(canvas, hdr, name)
                cov = int((canvas >= 0).sum())
                if bb is None or sc > bb[0]:
                    bb = (sc, s, ox, oy, cov)
    print("  %-9s best agree %.1f%% at s=%.2f offset=(%d,%d) opaque=%d"
          % (name, bb[0]*100, bb[1], bb[2], bb[3], bb[4]))
