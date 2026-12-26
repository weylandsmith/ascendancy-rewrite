#!/usr/bin/env python3
"""tP10-SUNSIZE probe 3: does the FIELD sun equal suns.shp record [star sunType]
drawn at the field sprite scale?

LAW ALREADY BANKED (do not re-derive):
  * the field star is a kind-0 ITEM that gets a sprite: builder 0x1ce1c resolves
    slot = WORD[wnd+0x19c6+2*idx] and the STAR call site 0x1d417/0x1d434 passes
    CLASS 1 = suns.shp (batfx.txt line 1) — _wip_tSYS2LANES-F20 F?, _wip_tSYS2BG2
    F5, _wip_tSYS2PLANETART F4 ("the sun gets art by the same law").
  * renderer 0x1a4f8 shape arm 0x1a6d8: blit 0x5d5a1 with SX=SY=DWORD[item+0xf],
    record = DWORD[item+7], table = 0x1fc34(mgr,[item+5]) — _wip_tSYS2PLANETART F2.
  * scale law 0x1c5a3..0x1c77d: scale16 = round(16384.0*zoom/z), ceiling 131072
    — _wip_tSYS2PLANETART F5. At the record camera (z == zoom) that is 16384 =
    0.25 — MEASURED 13/13 on ship items (_wip_tP9SHIPGONE1 S5i-2).
  * record select = star record WORD +0 = sun-type index 0..12 (tSYSSCR7 F16).
MEASURED THIS ITERATION (probe1/probe2): the t338 field sun's warm disc is
18x19 px (x227..244, y229..247) with a 7x6 white core.

This probe: decode every suns.shp record with the golden walkRows law, report
each record's WARM-CONTENT bbox (frames are 150x150 with transparent margin),
and score record[sunType] x scale against the measured disc.
"""
import struct, sys, os
import numpy as np
from PIL import Image

ROOT = "/home/hrethric/projects/ascendancy"
DATA = ROOT + "/extracted/ascend01/data"


def walk_rows(img, i, W, H):
    # img is a numpy uint8 view (bytes slicing into an int16 array raises)
    """Golden row-walk (rewrite/src/formats/shp.cpp:41-95): C==0 end row,
    C==1 skip img[i++] pixels, else n=C>>1 of (C&1 ? literal copy : run fill)."""
    out = np.full((H, W), -1, dtype=np.int16)
    ok = True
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
            if p > W:
                return out, False
    return out, ok


def load_lib(name):
    d = open(os.path.join(DATA, name), "rb").read()
    count, tsz = struct.unpack("<II", d[4:12])
    starts = [0x10 + tsz]
    for j in range(1, count):
        starts.append(struct.unpack("<I", d[0x10 + (j-1)*8:0x14 + (j-1)*8])[0])
    starts.append(len(d))
    arr = np.frombuffer(d, dtype=np.uint8)
    recs = {}
    for k in range(count):
        s = starts[k]
        sp = s + 8 if k == 0 else s + 0x18
        H, W = struct.unpack("<HH", d[s:s+4])          # t427 F6: u16 pair rec+0
        L, T, R, B = struct.unpack("<4i", d[sp-0x10:sp])  # signed bbox quad
        W = int(W) + 1; H = int(H) + 1
        if not (1 <= W <= 300 and 1 <= H <= 300):
            recs[k] = None
            continue
        idx, ok = walk_rows(arr, sp, W, H)
        recs[k] = dict(idx=idx, W=W, H=H, bbox=(L, T, R, B), ok=ok)
    return recs


WARM = set([15, 16, 17, 79, 80, 81, 82, 83, 84, 85, 86, 87,
            113, 114, 115, 116, 117, 118, 119, 228, 229, 230, 231, 232, 233])
CORE = set([15, 16, 17, 79, 80, 81, 87])

suns = load_lib("suns.shp")
print("suns.shp records: warm-content bbox (opaque = idx>=0) per record")
for k, r in sorted(suns.items()):
    if r is None:
        print("  k%-2d unparsable frame" % k); continue
    a = r["idx"]
    op = a >= 0
    ys, xs = np.nonzero(op)
    warmm = np.isin(a, list(WARM)) & op
    wys, wxs = np.nonzero(warmm)
    ob = ("%dx%d x%d..%d y%d..%d" % (xs.max()-xs.min()+1, ys.max()-ys.min()+1, xs.min(), xs.max(), ys.min(), ys.max())) if len(xs) else "EMPTY"
    wb = ("%dx%d" % (wxs.max()-wxs.min()+1, wys.max()-wys.min()+1)) if len(wys) else "-"
    print("  k%-2d frame %dx%d walk_ok=%s opaque %s warm %s n=%d bboxquad=%s"
          % (k, r["W"], r["H"], r["ok"], ob, wb, int(warmm.sum()), r["bbox"]))
