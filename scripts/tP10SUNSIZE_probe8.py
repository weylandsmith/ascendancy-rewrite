#!/usr/bin/env python3
"""tP10SUNSIZE probe 8 — SUBSAMPLE-PHASE fit: suns.shp rec k at scale 0.25 vs
the measured 18x19 field sun.

WHY probe6's 58% ceiling was not a refutation: the vendor blitter 0x5d5a1 is a
4-pixel-group blitter whose dest steps by SUB-PIXEL STEP-DELTA TABLES
[ebx*4+0x8458]/[ebx*4+0x8b008] built from the fractional scale accumulators
(tSYSSCR7 F17). At scale16 = 16384 (0.25) the source step is exactly 4.0, so
dest pixel i samples source pixel 4i + PHASE, where PHASE is set by the dest
origin's sub-pixel offset (0..3 in each axis). probe6 used phase 0 only, which
is ONE of 16 possible sample lattices — the fit must sweep phase.

Score: over the measured patch, agreement = #(predicted index == measured
index) / #(predicted opaque), plus coverage = #(predicted opaque)/#(patch).
Report candidates with coverage >= 0.55 ranked by agreement.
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

idx = np.load("/tmp/t338_idx_exact.npy")
Y0, Y1, X0, X1 = 229, 248, 227, 245
tgt = idx[Y0:Y1, X0:X1].astype(np.int16)
WARM = set([15, 16, 17, 79, 80, 81, 82, 83, 84, 85, 86, 87,
            113, 114, 115, 116, 117, 118, 119, 228, 229, 230, 231, 232, 233])
warmmask = np.isin(tgt, list(WARM))
th, tw = tgt.shape
print("target %dx%d, warm px %d" % (tw, th, warmmask.sum()))

results = []
for k in sorted(recs):
    rec = recs[k]
    a = rec["idx"]
    for s16 in [14336, 15360, 16384, 17408, 18432, 19456, 20480, 22528, 24576]:
        s = s16 / 65536.0
        dw, dh = int(round(rec["W"] * s)), int(round(rec["H"] * s))
        if dw < tw or dh < th:
            continue
        for phx in range(0, max(1, int(1 / s))):
            for phy in range(0, max(1, int(1 / s))):
                xs = np.clip((np.arange(dw) + phx) / s, 0, rec["W"] - 1).astype(int)
                ys = np.clip((np.arange(dh) + phy) / s, 0, rec["H"] - 1).astype(int)
                sc = a[np.ix_(ys, xs)]
                for oy in range(0, dh - th + 1):
                    for ox in range(0, dw - tw + 1):
                        win = sc[oy:oy+th, ox:ox+tw]
                        op = win >= 0
                        n_op = int(op.sum())
                        if n_op < 0.5 * th * tw:
                            continue
                        agree = int(((win == tgt) & op).sum())
                        results.append((agree / n_op, n_op / (th * tw), k, s16, phx, phy, ox, oy))
results.sort(key=lambda r: (-r[0]))
print("\ntop 20 by agreement (agreement, coverage, rec, scale16, phase, offset):")
for r in results[:20]:
    print("  agree %.1f%% cov %.0f%%  k%-2d s16=%d (%.3f) phase=(%d,%d) off=(%d,%d)"
          % (r[0]*100, r[1]*100, r[2], r[3], r[3]/65536.0, r[4], r[5], r[6], r[7]))
print("\nbest per record:")
best = {}
for r in results:
    if r[2] not in best or r[0] > best[r[2]][0]:
        best[r[2]] = r
for k in sorted(best):
    r = best[k]
    print("  k%-2d agree %.1f%% cov %.0f%% s16=%d (%.3f) phase=(%d,%d) off=(%d,%d) -> draw %dx%d"
          % (k, r[0]*100, r[1]*100, r[3], r[3]/65536.0, r[4], r[5], r[6], r[7],
             int(round(recs[k]['W']*r[3]/65536.0)), int(round(recs[k]['H']*r[3]/65536.0))))
