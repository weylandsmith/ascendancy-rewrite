#!/usr/bin/env python3
"""tP16-HOTFACE-RAIL sweep v3.

Question: does ANY captured frame hold the pointer on a rail button, and does
the rail rect change appearance when it does?

Classifier (map screen): rail fill (12,32,48) dominant in >=4 of the 6 rail
rects AND TURNCOUNT panel (windows.txt ln521 474,7-632,43, shift-tolerant)
holds LED-green digits on black (same discriminator as tP15 sweep).
Baseline: per-pixel MEDIAN over all classified map frames, per shift.
Per (frame, rect): diff vs baseline (L1>24). For top frames report the diff
bounding box + the diff's top colours, so an ARROW (compact white/black blob,
~102 px per tP14 F10) is distinguishable from a HOT FACE (broad, new hue).
"""
import os
import sys
from collections import Counter
import numpy as np
from PIL import Image

ROOT = sys.argv[1] if len(sys.argv) > 1 else "work/r1"
RAIL = {
    "STATUS":    (474, 130, 632, 160),
    "FLEET":     (474, 169, 632, 199),
    "RESEARCH":  (474, 208, 632, 238),
    "SPECIALAB": (474, 247, 632, 277),
    "RACES":     (474, 286, 632, 316),
    "INTEL":     (474, 303, 632, 333),
}
FILL = np.array((12, 32, 48))

def frames(root):
    for dp, _, fs in os.walk(root):
        if "dbx-build" in dp:
            continue
        for fn in sorted(fs):
            if fn.lower().endswith(".png"):
                yield os.path.join(dp, fn)

def is_map(a):
    """(ok, shift) — rail fill in >=4 rects AND LED-green turnpanel."""
    for sh in (0, 40):
        ok = 0
        for (_x0, y0, _x1, y1) in RAIL.values():
            z = a[y0 + sh:y1 + sh, 474:633].astype(int)
            if z.shape[0] < 10:
                continue
            if float((np.abs(z - FILL).sum(axis=2) == 0).mean()) > 0.55:
                ok += 1
        if ok < 4:
            continue
        ty0, ty1 = 7 + sh, 43 + sh
        if ty1 > 480:
            continue
        tp = a[ty0:ty1, 476:631].astype(int)
        r, g, b = tp[..., 0], tp[..., 1], tp[..., 2]
        green = int(((g > 120) & (r < 100) & (b < 120)).sum())
        if green > 30:
            return True, sh
    return False, None

def main():
    bands, paths = {0: [], 40: []}, {0: [], 40: []}
    n = 0
    for p in frames(ROOT):
        try:
            im = Image.open(p)
            if im.size != (640, 480):
                im.close(); continue
            a = np.asarray(im.convert("RGB"))
        except Exception:
            continue
        n += 1
        ok, sh = is_map(a)
        if ok and sh is not None:
            y0, y1 = 130 + sh, min(333 + sh, 479)
            bands[sh].append(a[y0:y1 + 1, 474:633])
            paths[sh].append(p)
        im.close()
    print(f"scanned {n} 640x480 pngs; map+rail frames: shift0={len(paths[0])} shift40={len(paths[40])}")
    for sh in (0, 40):
        if len(paths[sh]) < 4:
            continue
        stack = np.stack(bands[sh])
        base = np.median(stack, axis=0).astype(np.uint8)
        print(f"\n### shift {sh}: {len(paths[sh])} frames")
        rows = []
        for i, p in enumerate(paths[sh]):
            z = stack[i].astype(int)
            zb = base.astype(int)
            d = (np.abs(z - zb).sum(axis=2) > 24)
            for name, (x0, y0, x1, y1) in RAIL.items():
                ry0 = y0 - (130 + sh)
                ry1 = min(y1 - (130 + sh), d.shape[0])
                dr = d[ry0:ry1, x0 - 474:x1 - 474 + 1]
                dv = int(dr.sum())
                if dv < 8:
                    continue
                ys, xs = np.nonzero(dr)
                bbox = (int(xs.min()), int(ys.min()), int(xs.max()), int(ys.max()))
                w = bbox[2] - bbox[0] + 1
                h = bbox[3] - bbox[1] + 1
                # other rects dirty in this frame?
                others = sum(
                    1 for n2, (a0, b0, a1, b1) in RAIL.items()
                    if n2 != name and d[b0 - (130 + sh):min(b1 - (130 + sh), d.shape[0]), a0 - 474:a1 - 474 + 1].sum() > 40
                )
                zz = z[ry0:ry1, x0 - 474:x1 - 474 + 1][dr]
                top = Counter(map(tuple, zz)).most_common(3)
                rows.append((dv, name, others, w, h, bbox, top, p))
        rows.sort(reverse=True)
        for dv, name, others, w, h, bbox, top, p in rows[:14]:
            print(f"  {name:9s} dv={dv:5d} others={others} bbox_wh={w}x{h} @x{bbox[0]+474},y{bbox[1]+130+sh} "
                  f"topdiff={top} {os.path.relpath(p, ROOT)}")
        if not rows:
            print("  NO frame differs from the median baseline in ANY rail rect (dv>=8).")

if __name__ == "__main__":
    main()
