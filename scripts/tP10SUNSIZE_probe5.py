#!/usr/bin/env python3
"""tP10-SUNSIZE probe 5 — does suns.shp record [star sunType] at field scale
0.25 REPRODUCE the measured 18x19 field sun?

Three questions, answered in order:
 (A) ROW-WALK INTEGRITY: t427 F6 says the suns.shp row-walk consumes the record
     span EXACTLY at H=150 (the canvas), while the tA1 dims law says the DRAW
     dims are the bbox diff (k12: 76x77). Walk both ways, report where the
     stream ends, and print the coherent one.
 (B) THE t338 STAR's sun-type: read 56.sav's Icarus star record WORD +0
     (star table stride 96, name at +0x1c — tSYSSCR7 F16 / t248 law).
 (C) SCORE: scale record[sunType] by s in 0.18..0.35 with the subsample-phase
     model (dest (i,j) samples src floor(i/s)) and score exact-index agreement
     against the measured field-sun pixels (probe1/probe2: warm disc
     x227..244 y229..247, palette-exact index map).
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
                return out, False, i
            C = int(img[i]); i += 1
            if C == 0:
                break
            if C == 1:
                if i >= len(img):
                    return out, False, i
                p += int(img[i]); i += 1
                continue
            n = C >> 1
            if C & 1:
                if i + n > len(img):
                    return out, False, i
                if p + n <= W:
                    out[r, p:p+n] = img[i:i+n]
                i += n
            else:
                if i + 1 > len(img):
                    return out, False, i
                v = int(img[i]); i += 1
                if p + n <= W:
                    out[r, p:p+n] = v
    return out, True, i


d = open(DATA + "/suns.shp", "rb").read()
arr = np.frombuffer(d, dtype=np.uint8)
count, tsz = struct.unpack("<II", d[4:12])
starts = [0x10 + tsz]
for j in range(1, count):
    starts.append(struct.unpack("<I", d[0x10 + (j-1)*8:0x14 + (j-1)*8])[0])
starts.append(len(d))

print("(A) ROW-WALK INTEGRITY for suns.shp (span end vs record span)")
print("rec  span        bbox-diff WxH  walk(W,H) end  slack |  canvas 150 walk end  slack")
recs = {}
for k in range(count):
    s = starts[k]; nxt = starts[k+1]
    s_off = s + 8 if k == 0 else s + 0x18
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack("<4i", d[b_off:b_off+16])
    W, H = R - L + 1, B - T + 1
    _, ok1, e1 = walk_rows(arr, s_off, W, H)
    _, ok2, e2 = walk_rows(arr, s_off, 150, 150)
    recs[k] = (W, H, s_off, nxt)
    print("k%-2d %6d..%6d  %4dx%-4d  %s %6d %6d | %s %6d %6d"
          % (k, s, nxt, W, H, "ok " if ok1 else "FAIL", e1, nxt - e1,
             "ok " if ok2 else "FAIL", e2, nxt - e2))
