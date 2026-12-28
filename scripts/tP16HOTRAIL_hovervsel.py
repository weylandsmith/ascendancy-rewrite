#!/usr/bin/env python3
"""tP16-HOTRAIL v6 — HOVER vs SELECTED discriminator.

Facts so far (F4/F5): some map frames show ONE rail row painted full-face
palette-150 teal; the bright blob at x607-617 is the row ICON (constant across
all frames of a session, present pre-click), NOT the cursor. So hover-vs-
selected must be decided by WHERE THE CURSOR IS, independently of the teal.

Cursor detector: near-white (>=200 all channels) connected blob, size 40..200,
bbox 6..16 wide and 6..18 tall (the vendor arrow is ~10x10, tP14 F10 measured
102 px), restricted to x400..582 (LEFT of the SHAPEITEM icon column x>=583)
and y in a rail rect +/-6. Map stars/lanes are thin lines: they either fail the
size window or the bbox aspect window; a vision spot-check of flagged frames
follows this census.

Cross-tab: (cursor-in-row A, teal row B) pairs.
  A==B for every teal frame      -> consistent with hover (not yet proven)
  A!=B or no cursor while B teal -> REFUTES hover; selected-state wins
  cursor in A, NO row teal       -> REFUTES hover too (hover must paint)
"""
import os, sys
import numpy as np
from PIL import Image
from collections import deque, Counter

ROOT = sys.argv[1] if len(sys.argv) > 1 else "work/r1"
RAIL = {"STATUS": (474, 130, 632, 160), "FLEET": (474, 169, 632, 199),
        "RESEARCH": (474, 208, 632, 238), "SPECIALAB": (474, 247, 632, 277),
        "RACES": (474, 286, 632, 302),      # upper, non-overlapping part
        "INTEL": (474, 317, 632, 333)}      # lower, non-overlapping part
NAVY = np.array((12, 32, 48)); TEAL = np.array((16, 69, 77))

def frames(root):
    for dp, _, fs in os.walk(root):
        if "dbx-build" in dp: continue
        for fn in sorted(fs):
            if fn.lower().endswith(".png"):
                yield os.path.join(dp, fn)

def cursors(a):
    reg = (a[:, 400:583] > 200).all(axis=2)
    out = []
    seen = np.zeros_like(reg)
    ys, xs = np.nonzero(reg)
    for sy, sx in zip(ys, xs):
        if seen[sy, sx]: continue
        q = deque([(sy, sx)]); seen[sy, sx] = True; pts = []
        while q:
            y, x = q.popleft(); pts.append((y, x))
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    ny, nx = y + dy, x + dx
                    if 0 <= ny < reg.shape[0] and 0 <= nx < reg.shape[1] and reg[ny, nx] and not seen[ny, nx]:
                        seen[ny, nx] = True; q.append((ny, nx))
            if len(pts) > 260: break
        if 40 <= len(pts) <= 200:
            yy = [p[0] for p in pts]; xx = [p[1] for p in pts]
            w = max(xx) - min(xx) + 1; h = max(yy) - min(yy) + 1
            if 6 <= w <= 16 and 6 <= h <= 18:
                out.append((min(xx) + 400, min(yy), max(xx) + 400, max(yy), len(pts)))
    return out

def main():
    tab = Counter(); rows = []
    nmap = 0
    for p in frames(ROOT):
        try:
            im = Image.open(p)
            if im.size != (640, 480): im.close(); continue
            a = np.asarray(im.convert("RGB")).astype(int)
        except Exception: continue
        best = None
        for sh in (0, 40):
            tot = 0; ok = True
            for (x0, y0, x1, y1) in RAIL.values():
                if y1 + sh > 480: ok = False; break
                z = a[y0 + sh:y1 + sh, x0:x1 + 1]
                tot += int((np.abs(z - NAVY).sum(axis=2) == 0).sum())
            if ok and (best is None or tot > best[0]): best = (tot, sh)
        if best is None or best[0] < 5 * 1200: continue
        sh = best[1]
        tp = a[7 + sh:43 + sh, 476:631]
        if int(((tp[..., 1] > 120) & (tp[..., 0] < 100) & (tp[..., 2] < 120)).sum()) <= 30:
            continue
        nmap += 1
        teal = []
        for name, (x0, y0, x1, y1) in RAIL.items():
            z = a[y0 + sh:y1 + sh, x0:x1 + 1]
            h = y1 - y0 + 1
            if int((np.abs(z - TEAL).sum(axis=2) == 0).sum()) > 0.6 * 159 * h:
                teal.append(name)
        cs = [c for c in cursors(a)
              if any(x0 - 6 <= c[0] and c[2] <= x1 + 6 and y0 + sh - 6 <= c[1] and c[3] <= y1 + sh + 6
                     for (x0, y0, x1, y1) in RAIL.values())]
        inrow = None
        for c in cs:
            cy = (c[1] + c[3]) // 2
            for name, (x0, y0, x1, y1) in RAIL.items():
                if y0 + sh - 6 <= cy <= y1 + sh + 6:
                    inrow = name
        key = (tuple(teal), inrow or "-")
        tab[key] += 1
        if teal or inrow:
            rows.append((p, sh, tuple(teal), inrow, cs[:2]))
    print(f"map+rail frames: {nmap}")
    print("contingency (teal-rows, cursor-in-row) -> frames:")
    for k, v in sorted(tab.items(), key=lambda kv: -kv[1]):
        if k != ((), "-"):
            print(f"  teal={k[0] or ('none',)} cursor_in={k[1]} -> {v}")
    print("\nflagged frames (first per directory):")
    seen = set()
    for p, sh, teal, inrow, cs in rows:
        k = (os.path.dirname(p), teal, inrow)
        if k in seen: continue
        seen.add(k)
        print(f"  teal={teal or ('none',)} cursor_in={inrow} cursors={cs} shift={sh} {os.path.relpath(p, ROOT)}")

if __name__ == "__main__":
    main()
