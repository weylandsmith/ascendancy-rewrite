#!/usr/bin/env python3
"""tP10SUNSIZE probe 10 — THE BLITTER DIRECTION IS THE KEY: rescore the field
sun against suns.shp with a SOURCE-ITERATION (last-write-wins) resample.

WHY probe8/probe9's negative was NOT decisive: they modelled the downscale as
DEST-iterated subsampling (dest px i samples source px i/s), which for scale
0.25 can only ever reproduce the SOURCE's own opaque fraction (suns.shp k12 =
26%) — so a solid 73%-opaque measured disc could never match, whatever the
record. tSYSSCR7 F17 read the vendor blitter 0x5d5a1's inner loop
(0x5dd8f..0x5dde9) as a 4-SOURCE-Pixel group whose DEST pointer advances by
sub-pixel step-delta tables [ebx*4+0x8458]/[ebx*4+0x8b008] built from the
fractional scale accumulators — i.e. the loop iterates SOURCE pixels and
advances DEST by s each time. At s<1 several source pixels land in the same
dest pixel and the LAST WRITE WINS. That model can turn a sparse dithered
sprite into a solid downscaled disc, and it is the model the header-disc fire
evidence supports (raw source index bytes at the dest, "dither = subsample
phase"). Rescore under THAT model.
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
WX0, WY0, WX1, WY1 = 205, 215, 268, 262
win = img[WY0:WY1, WX0:WX1].astype(np.int16)
WARM = set([15, 16, 17, 79, 80, 81, 82, 83, 84, 85, 86, 87,
            113, 114, 115, 116, 117, 118, 119, 228, 229, 230, 231, 232, 233])
warm = np.isin(win, list(WARM))
print("window %dx%d; warm px %d (%.0f%% of window)"
      % (win.shape[1], win.shape[0], warm.sum(), 100*warm.mean()))


def render(rec, s, ox, oy, shape):
    """SOURCE-iterated blit: for each source px in raster order, dest =
    (ox + floor(x*s), oy + floor(y*s)); opaque writes overwrite (last wins).
    Returns a FULL-WINDOW canvas (the vendor blit writes into the window)."""
    a = rec["idx"]
    W, H = rec["W"], rec["H"]
    dh, dw = shape
    canvas = np.full((dh, dw), -1, dtype=np.int16)
    ys, xs = np.nonzero(a >= 0)
    dx = (xs * s).astype(np.int32) + ox
    dy = (ys * s).astype(np.int32) + oy
    vals = a[ys, xs]
    order = np.lexsort((dx, dy))          # raster order over dest writes
    canvas[dy[order], dx[order]] = vals[order]
    return canvas


print("\nSOURCE-ITERATION model: score = exact-index agreement over the drawn")
print("footprint, and warm-coverage overlap with the measured disc.")
rows = []
for k in (12, 1, 9, 2, 8, 11, 7):
    rec = recs[k]
    for num, den in ((1,4),(1,3),(1,2),(2,3),(3,4),(1,1)):
        s = num/den
        dw, dh = int(np.ceil(rec["W"]*s))+1, int(np.ceil(rec["H"]*s))+1
        if dh > win.shape[0] or dw > win.shape[1]:
            continue
        best = None
        for oy in range(0, win.shape[0]-dh+1):
            for ox in range(0, win.shape[1]-dw+1):
                c = render(rec, s, ox, oy, win.shape)
                op = c >= 0
                n = int(op.sum())
                if n == 0:
                    continue
                agree = int(((c == win) & op).sum())
                warmagree = int((np.isin(c, list(WARM)) & op & warm).sum())
                sc = agree / max(1, n)
                if best is None or sc > best[0]:
                    best = (sc, n, agree, warmagree, ox, oy)
        if best:
            rows.append((best[0], k, num, den, best[1], best[2], best[3], best[4], best[5], dw, dh))
rows.sort(reverse=True)
print("  agree%  rec  scale   drawn  opaque_px  agree  warm_overlap  offset")
for r in rows[:15]:
    print("  %5.1f%%  k%-2d  %d/%d  %3dx%-3d %7d %7d %9d   (%d,%d)"
          % (r[0]*100, r[1], r[2], r[3], r[9], r[10], r[4], r[5], r[6], r[7], r[8]))
