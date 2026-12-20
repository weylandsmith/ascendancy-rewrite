#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9SYSWITE-1 scan — the white-disc census the player photographed.

Counts PURE-WHITE clusters (all channels > 230) in the system-field region of a
screenshot and reports each cluster's pixel count and bbox. The claim under test
(docs/re/_wip_tP9SYSWITE1.md W1): the port paints a filled owner-colour disc
OVER the planet sprite for every body, and kOwnerRgb[0] = {255,255,255}
(rewrite/src/ui/layout.cpp) makes that disc pure white for the player. The
port's own disc primitive is ui.cpp filledCircle(rad) with
dx*dx+dy*dy <= rad*rad, so a cluster's px count should equal the filledCircle
count for some integer radius: 2->13, 3->29, 4->49, 5->81, 7->141.

The player's witness (scratchpad/t688-...-system-1.png, 512x384 = the port's
640x480 at 0.8 scale) has FOUR clusters: 82 px (11x11 bbox) and three of
22-26 px (5x6 bbox) — i.e. radius 7 and radius 4 at 0.8 scale, which is exactly
the port's `d.radius = colonised ? 7 : 4` (sysview.cpp:288).

Usage: tP9SYSWITE1_scan.py <png> [x_max]
Exit 0 always (a measurement, not a gate).
"""
import sys
from collections import deque

from PIL import Image
import numpy as np


def filled_circle_px(rad: int) -> int:
    return sum(1 for dy in range(-rad, rad + 1)
               for dx in range(-rad, rad + 1) if dx * dx + dy * dy <= rad * rad)


def clusters(mask):
    h, w = mask.shape
    seen = np.zeros_like(mask, bool)
    out = []
    ys, xs = np.nonzero(mask)
    for y0, x0 in zip(ys, xs):
        if seen[y0, x0]:
            continue
        q = deque([(y0, x0)])
        seen[y0, x0] = True
        pts = []
        while q:
            y, x = q.popleft()
            pts.append((y, x))
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    ny, nx = y + dy, x + dx
                    if 0 <= ny < h and 0 <= nx < w and mask[ny, nx] and \
                            not seen[ny, nx]:
                        seen[ny, nx] = True
                        q.append((ny, nx))
        out.append(pts)
    return out


def main():
    path = sys.argv[1]
    xmax = int(sys.argv[2]) if len(sys.argv) > 2 else 430
    im = Image.open(path).convert("RGB")
    a = np.array(im)
    field = a[:, :xmax]
    white = (field[:, :, 0] > 230) & (field[:, :, 1] > 230) & \
            (field[:, :, 2] > 230)
    print(f"image {path} size={im.size} field x<{xmax} white_px={int(white.sum())}")
    print("filledCircle px ladder: " +
          " ".join(f"r{r}={filled_circle_px(r)}" for r in range(1, 13)))
    hits = []
    for pts in clusters(white):
        if len(pts) < 9:
            continue
        yy = [p[0] for p in pts]
        xx = [p[1] for p in pts]
        w = max(xx) - min(xx) + 1
        h = max(yy) - min(yy) + 1
        # a filled disc's fill/bbox ratio ~0.785; report it so a ring or a text
        # glyph is distinguishable from a disc without eyeballing
        print(f"  cluster n={len(pts)} bbox={w}x{h} "
              f"at=({min(xx)},{min(yy)})-({max(xx)},{max(yy)}) "
              f"fill_ratio={len(pts)/(w*h):.2f}")
        hits.append((w, h, len(pts)))
    print(f"clusters(>=9px): {len(hits)}")
    # scale-invariant check: does each cluster match a filledCircle radius at
    # some uniform scale s in [0.6,1.0]?
    for w, h, n in hits:
        best = min(((abs(filled_circle_px(r) * s * s - n), r, s)
                    for r in range(1, 13) for s in (1.0, 0.9, 0.8, 0.75, 0.7)),
                   key=lambda t: t[0])
        print(f"  n={n} bbox={w}x{h} best fit filledCircle r={best[1]} "
              f"scale={best[2]} (predicted {filled_circle_px(best[1])*best[2]**2:.0f} px)")


if __name__ == "__main__":
    main()
