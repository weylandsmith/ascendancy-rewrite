#!/usr/bin/env python3
"""tP10SUNSIZE probe 7 — VISUAL: measured field sun vs suns.shp records at
scale 0.25 (the cited field sprite scale), plus the t338 save's star sun-type.

Prints the measured 18x19 patch as an index-class map next to each candidate
record scaled 0.25 with the nearest-neighbour subsample model, and the full
index histograms of both (provenance by index SET, the tSYS2LANES2 law: a
blit's indices must be a subset of its source record's).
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
tgt = idx[Y0:Y1, X0:X1].astype(np.int32)

import collections
print("MEASURED field sun (t338 x227..244 y229..247) index census:")
c = collections.Counter(tgt.reshape(-1).tolist())
print("  ", {int(k): int(v) for k, v in sorted(c.items(), key=lambda kv: -kv[1])})
for k in (1, 9, 12, 2):
    a = recs[k]["idx"]
    cc = collections.Counter(a[a >= 0].reshape(-1).tolist())
    tot = sum(cc.values())
    top = {int(x): int(v) for x, v in sorted(cc.items(), key=lambda kv: -kv[1])[:16]}
    print("rec k%-2d opaque %d census top: %s" % (k, tot, top))

# class map: W=white core, o=orange/amber warm families, r=deep red, .=other/transparent
WARM_W = set([15, 16, 17, 79, 80, 81, 87])
WARM_O = set([82, 83, 84, 85, 86, 228, 229, 230, 231, 232, 233])
WARM_R = set([113, 114, 115, 116, 117, 118, 119])


def cls(v):
    if v < 0 or v == 0xff:
        return " "
    if v in WARM_W:
        return "#"
    if v in WARM_O:
        return "o"
    if v in WARM_R:
        return "."
    return "-"


print("\nMEASURED 18x19 (# core-white, o amber, . deep-red, - other opaque):")
for y in range(tgt.shape[0]):
    print("  " + "".join(cls(int(tgt[y, x])) for x in range(tgt.shape[1])))


def scaled(rec, s):
    a = rec["idx"]; W, H = rec["W"], rec["H"]
    dw, dh = max(1, int(round(W*s))), max(1, int(round(H*s)))
    xs = np.clip((np.arange(dw) / s).astype(int), 0, W-1)
    ys = np.clip((np.arange(dh) / s).astype(int), 0, H-1)
    return a[np.ix_(ys, xs)]


for k in (12, 1, 9):
    sc = scaled(recs[k], 0.25)
    print("\nrec k%d scaled 0.25 -> %dx%d (centre crop to 19x19):" % (k, sc.shape[1], sc.shape[0]))
    cy, cx = sc.shape[0]//2, sc.shape[1]//2
    for y in range(max(0, cy-9), min(sc.shape[0], cy+10)):
        print("  " + "".join(cls(int(sc[y, x])) for x in range(max(0, cx-9), min(sc.shape[1], cx+10))))
