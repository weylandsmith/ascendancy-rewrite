#!/usr/bin/env python3
"""tP10SUNSIZE probe 9 — DECISIVE ALIGNMENT TEST: is the field sun suns.shp
rec 12 drawn at scale 1.0 (its own dense core) or at the field scale 0.25?

probe8 killed the 0.25-subsample hypothesis on DENSITY: the measured disc is
73% opaque-warm over its 18x19 box, while a 1-in-4 subsample of k12 (26%
opaque) tops out at ~26% coverage. probe6/probe8 both scored index agreement
inside the tight 18x19 box only.

This probe instead correlates the WHOLE record against a WIDE capture window
around the sun (x200..272, y205..275) at scales 1.0 / 0.5 / 0.25, scoring
  agree = #(predicted opaque index == measured index) / #(predicted opaque)
  cover = #(predicted opaque) / (window area)
A sprite drawn at scale 1.0 must show sparse corona pixels OUTSIDE the bright
core; the measured window shows scattered warm/other-opaque px around the disc
(probe2 ASCII), so scale 1.0 is testable, and 0.25 predicts a 19x19 blob with
no corona.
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
recs = {}
for k in range(count):
    s = starts[k]
    s_off = s + 8 if k == 0 else s + 0x18
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack("<4i", d[b_off:b_off+16])
    W, H = R - L + 1, B - T + 1
    idx, ok = walk_rows(arr, s_off, W, H)
    recs[k] = dict(idx=idx, W=W, H=H, L=L, T=T)

img = np.load("/tmp/t338_idx_exact.npy")
WX0, WY0, WX1, WY1 = 185, 190, 290, 295
win = img[WY0:WY1, WX0:WX1].astype(np.int16)
print("window %dx%d at x%d..%d y%d..%d" % (win.shape[1], win.shape[0], WX0, WX1-1, WY0, WY1-1))

# how many pixels in the window are NOT the field/grid background?
import collections
c = collections.Counter(win.reshape(-1).tolist())
print("window index census top 20:", {int(k): int(v) for k, v in sorted(c.items(), key=lambda kv: -kv[1])[:20]})

for k in (12, 1, 9, 2):
    rec = recs[k]
    a = rec["idx"]
    print("\n== rec k%d content %dx%d opaque %d (%.0f%%)"
          % (k, rec["W"], rec["H"], int((a >= 0).sum()), 100.0*(a >= 0).mean()))
    for s in (1.0, 0.5, 0.375, 0.25):
        dw, dh = int(round(rec["W"]*s)), int(round(rec["H"]*s))
        xs = np.clip((np.arange(dw)/s).astype(int), 0, rec["W"]-1)
        ys = np.clip((np.arange(dh)/s).astype(int), 0, rec["H"]-1)
        sc = a[np.ix_(ys, xs)]
        best = None
        if dh > win.shape[0] or dw > win.shape[1]:
            print("   scale %.3f -> draw %dx%d : LARGER THAN WINDOW, skipped" % (s, dw, dh)); continue
        for oy in range(0, win.shape[0]-dh+1):
            for ox in range(0, win.shape[1]-dw+1):
                sub = win[oy:oy+dh, ox:ox+dw]
                op = sc >= 0
                n = int(op.sum())
                if n == 0:
                    continue
                agree = int(((sc == sub) & op).sum())
                # also score warm-only agreement
                if best is None or agree/n > best[0]:
                    best = (agree/n, n, ox, oy)
        print("   scale %.3f -> draw %dx%d : best agree %.1f%% over %d opaque px at window offset %s"
              % (s, dw, dh, best[0]*100, best[1], best[2:]))
