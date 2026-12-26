#!/usr/bin/env python3
"""tP10-SUNSIZE witness measure: the PORT's drawn field sun vs the vendor's
measured 18x19 warm component (docs/re/_wip_tP10SUNSIZE.md F1).

Measures the warm-family connected component nearest the sun's projected point
in a port screenshot, and prints its bbox + size next to the vendor number.
"""
import sys
import numpy as np
from PIL import Image

path = sys.argv[1] if len(sys.argv) > 1 else "/tmp/tP10sunsz/sysview.png"
a = np.array(Image.open(path).convert("RGB")).astype(np.int32)
print("shot", a.shape)
r, g, b = a[..., 0], a[..., 1], a[..., 2]
# warm family in the port's CVD-ish palette: reds/ambers/whites with r>g>b
warm = (r > 120) & (r > b + 25) & (g < r + 40) & ~((r > 240) & (g > 240) & (b > 240))
# restrict to the field window (BatModeWnd 7,7-465,472)
mask = np.zeros_like(warm)
mask[7:473, 7:466] = warm[7:473, 7:466]
# connected components (8-neighbour, 2-px dilation to link a dithered skirt)
def dilate(m):
    out = m.copy()
    H, W = m.shape
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            if dy == 0 and dx == 0:
                continue
            ys0, ys1 = max(0, dy), H + min(0, dy)
            xs0, xs1 = max(0, dx), W + min(0, dx)
            oy0, oy1 = max(0, -dy), H - max(0, dy)
            ox0, ox1 = max(0, -dx), W - max(0, dx)
            out[ys0:ys1, xs0:xs1] |= m[oy0:oy1, ox0:ox1]
    return out
d = mask.copy()
for _ in range(2):
    d = dilate(d)
lab = np.zeros(d.shape, np.int32)
cur = 0
comps = []
for y in range(d.shape[0]):
    for x in range(d.shape[1]):
        if d[y, x] and lab[y, x] == 0:
            cur += 1
            st = [(y, x)]
            lab[y, x] = cur
            while st:
                cy, cx = st.pop()
                for dy in (-1, 0, 1):
                    for dx in (-1, 0, 1):
                        ny, nx = cy + dy, cx + dx
                        if 0 <= ny < d.shape[0] and 0 <= nx < d.shape[1] and d[ny, nx] and lab[ny, nx] == 0:
                            lab[ny, nx] = cur
                            st.append((ny, nx))
            yy, xx = np.nonzero((lab == cur) & mask)
            if len(xx) >= 12:
                comps.append((len(xx), xx.min(), xx.max(), yy.min(), yy.max()))
comps.sort(reverse=True)
print("warm components (n>=12 px), largest first:")
for n, x0, x1, y0, y1 in comps[:8]:
    print("  n=%4d bbox x%d..%d y%d..%d  w=%d h=%d" % (n, x0, x1, y0, y1, x1-x0+1, y1-y0+1))
print("\nVENDOR MEASURE (t338 capture, palette-exact): the field sun's warm")
print("component is n=251 bbox x227..244 y229..247 = 18x19 px with a 7x6 white")
print("core (docs/re/_wip_tP10SUNSIZE.md F1/F2).")
