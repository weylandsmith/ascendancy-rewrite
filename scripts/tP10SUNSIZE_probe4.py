#!/usr/bin/env python3
"""tP10-SUNSIZE probe 4 — HYPOTHESIS TEST: the FIELD sun is suns.shp record
[star sunType] drawn at the FIELD SPRITE SCALE (0.25 at the record camera).

Banked laws this leans on (all cited, none re-derived here):
  * field star = kind-0 item WITH a sprite: star item build 0x1d41a..0x1d434
    passes CLASS 1 = suns.shp, record from the per-window slot table
    (docs/re/_wip_tSYS2PLANETART.md F4 "the sun gets art by the same law";
    docs/re/_wip_tSYS2LANES-F20.md: "CLASS 1 = suns.shp, RECORD = star type").
  * renderer 0x1a4f8 shape arm 0x1a6d8 blits 0x5d5a1 with SX=SY=DWORD[item+0xf]
    (tSYS2PLANETART F2).
  * scale16 = round(16384.0*zoom/z) (0x1c5a3..0x1c77d, tSYS2PLANETART F5) =
    0.25 when z == zoom; MEASURED 0.25 on 13/13 ship items at the record camera
    (_wip_tP9SHIPGONE1 S5i-2).
  * record select = star record WORD +0 = sun-type index 0..12 (tSYSSCR7 F16);
    the t338 capture's star is Icarus, Red Dwarf TYPE 12 (tSYS2-SUN F1).
  * record DIMS law = bbox-diff (tA1, FUN_00061058): w = R-L+1, h = B-T+1.

Measured target (probe1/probe2, palette-exact): the t338 FIELD sun's warm disc
is 18x19 px (x227..244, y229..247) with a 7x6 white core, index families
{15,16,17,79..87,113..119,228..233}.

Prediction to test: suns.shp k12 content bbox is 76x77 (bboxquad (-38,-39,37,37))
-> 76*0.25 = 19.0, 77*0.25 = 19.25 -> a 19x19 draw. Score the scaled record
against the measured pixels (subsample-phase model: dest pixel (i,j) samples
source pixel (i/sx, j/sy) floor, 0xff = transparent).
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
                if i >= len(img):
                    return out, False
                p += int(img[i]); i += 1
                continue
            n = C >> 1
            if C & 1:
                if i + n > len(img):
                    return out, False
                if p + n <= W:
                    out[r, p:p+n] = img[i:i+n]
                i += n
            else:
                if i + 1 > len(img):
                    return out, False
                v = int(img[i]); i += 1
                if p + n <= W:
                    out[r, p:p+n] = v
    return out, True


def load_lib(name):
    d = open(os.path.join(DATA, name), "rb").read()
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
        if not (1 <= W <= 4096 and 1 <= H <= 4096):
            recs[k] = None; continue
        idx, ok = walk_rows(arr, s_off, W, H)
        recs[k] = dict(idx=idx, W=W, H=H, L=L, T=T, R=R, B=B, ok=ok,
                       canvas=struct.unpack("<4H", d[s:s+8]))
    return recs


WARM = set([15, 16, 17, 79, 80, 81, 82, 83, 84, 85, 86, 87,
            113, 114, 115, 116, 117, 118, 119, 228, 229, 230, 231, 232, 233])

suns = load_lib("suns.shp")
print("suns.shp per record: bbox-diff content dims (tA1 law) + warm census")
for k in sorted(suns):
    r = suns[k]
    if r is None:
        print("  k%-2d bad dims" % k); continue
    a = r["idx"]
    op = (a >= 0) & (a != 0xff)
    ys, xs = np.nonzero(op)
    wm = np.isin(a, list(WARM))
    fam = sorted(set(a[wm].tolist()))
    print("  k%-2d content %dx%d (L,T=%d,%d) canvas=%s walk_ok=%s opaque %s warm_px=%d warm_fam=%s"
          % (k, r["W"], r["H"], r["L"], r["T"], r["canvas"], r["ok"],
             ("%dx%d" % (xs.max()-xs.min()+1, ys.max()-ys.min()+1)) if len(xs) else "-",
             int(wm.sum()), fam[:14]))

print("\nk12 content ASCII (warm='#', other opaque='.', transparent=' '):")
r = suns[12]
a = r["idx"]
for y in range(r["H"]):
    row = []
    for x in range(r["W"]):
        v = int(a[y, x])
        if v < 0 or v == 0xff:
            row.append(" ")
        elif v in WARM:
            row.append("#")
        else:
            row.append(".")
    if y % 2 == 0:
        print("%3d %s" % (y, "".join(row)))
