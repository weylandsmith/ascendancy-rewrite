#!/usr/bin/env python3
"""tP16-HOTFACE-RAIL v4: per-frame per-rect RAIL COLOUR STATE census.

Instead of a median baseline (which baked in a per-run pointer park position),
classify each rail rect in each map+rail frame by direct colour counts:
  navy  (12,32,48)  = game.pal 242 cold fill (t400 S5)
  teal  (16,69,77)  = game.pal 150 -- the widget-law HOT fill (tP14/tP15)
  purple(77,60,85)  = game.pal 202 -- ON+hot
  arrow px          = near-white >=200 all channels AND near-black neighbours
                      (vendor cursor is a white/black bitmap, tP14 F10)
Report per rect: n_frames_navy_dominant, n_frames_teal_dominant, and for every
teal-dominant frame whether an arrow blob sits INSIDE the rect.
"""
import os
import sys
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
NAVY = np.array((12, 32, 48))
TEAL = np.array((16, 69, 77))
PURPLE = np.array((77, 60, 85))

def frames(root):
    for dp, _, fs in os.walk(root):
        if "dbx-build" in dp:
            continue
        for fn in sorted(fs):
            if fn.lower().endswith(".png"):
                yield os.path.join(dp, fn)

def is_map(a):
    for sh in (0, 40):
        ok = 0
        for (_x0, y0, _x1, y1) in RAIL.values():
            z = a[y0 + sh:y1 + sh, 474:633].astype(int)
            if z.shape[0] < 10:
                continue
            if float((np.abs(z - NAVY).sum(axis=2) == 0).mean()) > 0.30:
                ok += 1
        if ok < 4:
            continue
        ty0, ty1 = 7 + sh, 43 + sh
        if ty1 > 480:
            continue
        tp = a[ty0:ty1, 476:631].astype(int)
        r, g, b = tp[..., 0], tp[..., 1], tp[..., 2]
        if int(((g > 120) & (r < 100) & (b < 120)).sum()) > 30:
            return True, sh
    return False, None

def arrow_blob(z):
    """Largest connected near-white blob >=40 px; return (px, bbox) or (0,None)."""
    w = (z > 200).all(axis=2)
    if w.sum() < 40:
        return 0, None
    # cheap flood via scipy-free BFS on a small mask
    seen = np.zeros_like(w, dtype=bool)
    best = 0
    box = None
    H, W = w.shape
    ys, xs = np.nonzero(w)
    for sy, sx in zip(ys, xs):
        if seen[sy, sx]:
            continue
        stack = [(sy, sx)]
        seen[sy, sx] = True
        pts = []
        while stack:
            y, x = stack.pop()
            pts.append((y, x))
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    ny, nx = y + dy, x + dx
                    if 0 <= ny < H and 0 <= nx < W and w[ny, nx] and not seen[ny, nx]:
                        seen[ny, nx] = True
                        stack.append((ny, nx))
            if len(pts) > 400:
                break
        if len(pts) >= 40 and len(pts) > best:
            best = len(pts)
            yy = [p[0] for p in pts]
            xx = [p[1] for p in pts]
            box = (min(xx), min(yy), max(xx), max(yy))
    return best, box

def main():
    stats = {k: {"navy": 0, "teal": 0, "purple": 0, "other": 0} for k in RAIL}
    teal_hits = []
    n_map = 0
    for p in frames(ROOT):
        try:
            im = Image.open(p)
            if im.size != (640, 480):
                im.close(); continue
            a = np.asarray(im.convert("RGB"))
        except Exception:
            continue
        ok, sh = is_map(a)
        if not ok or sh is None:
            im.close(); continue
        n_map += 1
        for name, (x0, y0, x1, y1) in RAIL.items():
            ry0, ry1 = y0 + sh, y1 + sh
            if ry1 > 480:
                continue
            z = a[ry0:ry1, x0:x1 + 1].astype(int)
            d = np.abs(z - NAVY).sum(axis=2)
            navy = int((d == 0).sum())
            teal = int((np.abs(z - TEAL).sum(axis=2) == 0).sum())
            purp = int((np.abs(z - PURPLE).sum(axis=2) == 0).sum())
            if teal > 300 or purp > 300:
                apx, bbox = arrow_blob(z)
                stats[name]["teal" if teal > purp else "purple"] += 1
                teal_hits.append((name, teal, purp, apx, bbox, sh, p))
            elif navy > 2000:
                stats[name]["navy"] += 1
            else:
                stats[name]["other"] += 1
        im.close()
    print(f"map+rail frames: {n_map}")
    for k, s in stats.items():
        print(f"  {k:10s} navy={s['navy']:5d} teal/purple={s['teal']+s['purple']:4d} other={s['other']:5d}")
    print("\nHOT-COLOURED rect-instances (teal>300 or purple>300):")
    for name, teal, purp, apx, bbox, sh, p in teal_hits[:60]:
        print(f"  {name:9s} teal={teal:5d} purple={purp:5d} arrow_px={apx:4d} bbox={bbox} shift={sh} {os.path.relpath(p, ROOT)}")
    if not teal_hits:
        print("  NONE — no rail rect in any captured frame shows the widget-law hot fill.")

if __name__ == "__main__":
    main()
