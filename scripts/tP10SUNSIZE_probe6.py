#!/usr/bin/env python3
"""tP10-SUNSIZE probe 6 — SCORE: suns.shp record[sunType] at field scale vs the
measured 18x19 field sun (t338), and the star's sun-type read from the capture's
own save (56.sav).

Model (all cited, none invented):
  draw  : FUN_0005d5a1 scaled blit, SX=SY=DWORD[item+0xf], raw index copy,
          0xff = transparent, sub-pixel step tables -> dest pixel i samples
          source pixel floor(i/sx) (tSYSSCR7 F17 dither mechanism).
  scale : scale16 = round(16384.0*zoom/z) clamped <= 131072 (0x1c5a3..0x1c77d,
          tSYS2PLANETART F5). The sun item's depth z == zoom (the sun sits at
          the plane centre at camera height, tSYSZOOM F5 + the port's
          fieldDepth identity), so the sun's scale is 16384/65536 = 0.25.
  record: star record WORD +0 = sun-type index into suns.shp (tSYSSCR7 F16).
  dims  : bbox-diff law (tA1 / FUN_00061058) — probe5 confirmed the walk ends
          EXACTLY at each record's span end for all 13 suns records.
"""
import struct, os
import numpy as np
from PIL import Image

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

# ---- measured target: the t338 field sun, palette-exact index map
idx = np.load("/tmp/t338_idx_exact.npy")
Y0, Y1, X0, X1 = 229, 248, 227, 245          # probe1/2 component-8 bbox
tgt = idx[Y0:Y1, X0:X1].astype(np.int32)
WARM = set([15, 16, 17, 79, 80, 81, 82, 83, 84, 85, 86, 87,
            113, 114, 115, 116, 117, 118, 119, 228, 229, 230, 231, 232, 233])
tgt_warm = np.isin(tgt, list(WARM))
print("target patch %dx%d at x%d..%d y%d..%d ; warm px %d (%.0f%%)"
      % (tgt.shape[1], tgt.shape[0], X0, X1-1, Y0, Y1-1,
         tgt_warm.sum(), 100.0*tgt_warm.mean()))
print("target warm index set:", sorted(set(tgt[tgt_warm].tolist())))
for k in sorted(recs):
    a = recs[k]["idx"]
    w = np.isin(a, list(WARM))
    print("  rec k%-2d %dx%d warm_px %5d warm idx set %s"
          % (k, recs[k]["W"], recs[k]["H"], w.sum(), sorted(set(a[w].tolist()))))

# ---- score: scale record by s, subsample model, best offset (dest origin free)
def scaled(rec, s):
    a = rec["idx"]; W, H = rec["W"], rec["H"]
    dw, dh = max(1, int(round(W*s))), max(1, int(round(H*s)))
    xs = (np.arange(dw) / s).astype(int)
    ys = (np.arange(dh) / s).astype(int)
    xs = np.clip(xs, 0, W-1); ys = np.clip(ys, 0, H-1)
    return a[np.ix_(ys, xs)]

print("\nSCORE sweep (dest origin free, +-14 px; score = warm-index agreement over")
print("the target's warm px, counting a transparent prediction as a miss)")
best = []
for k in sorted(recs):
    for s16 in range(10000, 34000, 512):
        s = s16 / 65536.0
        sc = scaled(recs[k], s)
        sh, sw = sc.shape
        if sh < tgt.shape[0] or sw < tgt.shape[1]:
            continue
        bs, bo = -1, None
        for oy in range(0, sh - tgt.shape[0] + 1):
            for ox in range(0, sw - tgt.shape[1] + 1):
                win = sc[oy:oy+tgt.shape[0], ox:ox+tgt.shape[1]]
                vis = win >= 0
                agree = ((win == tgt) & vis & tgt_warm).sum()
                sc_score = agree / max(1, tgt_warm.sum())
                if sc_score > bs:
                    bs, bo = sc_score, (ox, oy, int(vis[tgt_warm].sum()))
        best.append((bs, k, s16, bo))
best.sort(reverse=True)
for bs, k, s16, bo in best[:12]:
    print("  rec k%-2d scale %d/65536=%.3f -> %dx%d  agree %d/%d = %.1f%%  offset %s"
          % (k, s16, s16/65536.0,
             max(1, int(round(recs[k]['W']*s16/65536.0))),
             max(1, int(round(recs[k]['H']*s16/65536.0))),
             bo[2], int(tgt_warm.sum()), 100*bs, bo[:2]))
