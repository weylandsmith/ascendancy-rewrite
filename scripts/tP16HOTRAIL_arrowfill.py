#!/usr/bin/env python3
"""tP16-HOTRAIL v5 — arrow-vs-fill correlation census.

For every map+rail frame: locate the vendor cursor blob (near-white >=40px)
and classify each of the six rail rects navy(cold)/teal(hot)/other. Report
the contingency: arrow-in-rect vs that rect's fill. This separates
HOVER-HIGHLIGHT from LAST-CLICK-HIGHLIGHT: a frame with the arrow in rect A
while rect B (B != A) is teal REFUTES hover; arrow-in-teal-rect only is
consistent with hover.
"""
import os, sys
import numpy as np
from PIL import Image

ROOT = sys.argv[1] if len(sys.argv) > 1 else "work/r1"
RAIL = {
    "STATUS":    (474, 130, 632, 160),
    "FLEET":     (474, 169, 632, 199),
    "RESEARCH":  (474, 208, 632, 238),
    "SPECIALAB": (474, 247, 632, 277),
    "RACES":     (474, 286, 632, 316),
}
NAVY = np.array((12, 32, 48)); TEAL = np.array((16, 69, 77))

def frames(root):
    for dp, _, fs in os.walk(root):
        if "dbx-build" in dp: continue
        for fn in sorted(fs):
            if fn.lower().endswith(".png"):
                yield os.path.join(dp, fn)

def is_map(a):
    for sh in (0, 40):
        ok = 0
        for (_x0, y0, _x1, y1) in RAIL.values():
            z = a[y0+sh:y1+sh, 474:633].astype(int)
            if z.shape[0] < 10: continue
            if float((np.abs(z-NAVY).sum(axis=2) == 0).mean()) > 0.30: ok += 1
        if ok < 4: continue
        ty0, ty1 = 7+sh, 43+sh
        if ty1 > 480: continue
        tp = a[ty0:ty1, 476:631].astype(int)
        r, g, b = tp[...,0], tp[...,1], tp[...,2]
        if int(((g > 120) & (r < 100) & (b < 120)).sum()) > 30:
            return True, sh
    return False, None

def arrow_tip(a):
    """Largest near-white blob in the right third (rail area) >= 40 px;
    returns (cx, cy) screen coords or None."""
    reg = a[:, 400:640]
    w = (reg > 200).all(axis=2)
    if w.sum() < 40: return None
    seen = np.zeros_like(w); best = 0; box = None
    ys, xs = np.nonzero(w)
    for sy, sx in zip(ys, xs):
        if seen[sy, sx]: continue
        stack=[(sy,sx)]; seen[sy,sx]=True; pts=[]
        while stack:
            y,x=stack.pop(); pts.append((y,x))
            for dy in (-1,0,1):
                for dx in (-1,0,1):
                    ny,nx=y+dy,x+dx
                    if 0<=ny<w.shape[0] and 0<=nx<w.shape[1] and w[ny,nx] and not seen[ny,nx]:
                        seen[ny,nx]=True; stack.append((ny,nx))
            if len(pts)>400: break
        if len(pts)>=40 and len(pts)>best:
            best=len(pts)
            yy=[p[0] for p in pts]; xx=[p[1] for p in pts]
            box=(min(xx)+400,min(yy),max(xx)+400,max(yy))
    if box is None: return None
    return ((box[0]+box[2])//2, (box[1]+box[3])//2, best, box)

def main():
    from collections import Counter
    cont = Counter()          # (rect, arrow_in_rect?, fill) -> count
    rows = []
    n_map = 0
    for p in frames(ROOT):
        try:
            im = Image.open(p)
            if im.size != (640, 480): im.close(); continue
            a = np.asarray(im.convert("RGB"))
        except Exception: continue
        ok, sh = is_map(a)
        if not ok or sh is None: im.close(); continue
        n_map += 1
        fills = {}
        for name,(x0,y0,x1,y1) in RAIL.items():
            z = a[y0+sh:y1+sh, x0:x1+1].astype(int)
            navy = int((np.abs(z-NAVY).sum(axis=2)==0).sum())
            teal = int((np.abs(z-TEAL).sum(axis=2)==0).sum())
            fills[name] = "teal" if teal>300 else ("navy" if navy>2000 else f"other(t{teal},n{navy})")
        at = arrow_tip(a)
        for name,(x0,y0,x1,y1) in RAIL.items():
            inrect = bool(at and (x0-4 <= at[0] <= x1+4 and y0+sh-4 <= at[1] <= y1+sh+4))
            cont[(name, inrect, fills[name])] += 1
            if inrect and fills[name] != "navy":
                rows.append((p, sh, name, fills[name], at))
        # also: arrow in rect A while ANOTHER rect is teal -> hover refuter
        if at:
            hot = [n for n,f in fills.items() if f=="teal"]
            ain = [n for n,(x0,y0,x1,y1) in RAIL.items()
                   if (x0-4 <= at[0] <= x1+4 and y0+sh-4 <= at[1] <= y1+sh+4)]
            for h in hot:
                if ain and ain[0] != h:
                    rows.append((p, sh, f"REFUTE:{h}-hot-but-arrow-in-{ain[0]}", "refuter", at))
        im.close()
    print(f"map+rail frames: {n_map}")
    print("\ncontingency (rect, arrow_in_rect, fill) -> frames:")
    for k in sorted(cont):
        if cont[k] > 1 or k[1]:
            print(f"  {k} -> {cont[k]}")
    print(f"\narrow-in-hot-rect and REFUTER frames ({len(rows)}):")
    seen = set()
    for p, sh, name, fill, at in rows:
        key = (os.path.dirname(p), name, fill)
        if key in seen: continue
        seen.add(key)
        print(f"  {name:35s} fill={fill:12s} arrow={at[:3]} shift={sh} {os.path.relpath(p, ROOT)}")

if __name__ == "__main__":
    main()
