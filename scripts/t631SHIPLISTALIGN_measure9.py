#!/usr/bin/env python3
"""t631-SHIPLISTALIGN v9 — BOTH halves measured in GUEST px relative to each
half's own PLANLIST panel rect, with the teal hover band NOT excluded from
ink (it was clipping the Ship sprite in v8).

Vendor half: frame measured img x155..667 y154..537 == guest 120,120..520,420
  (windows.txt PLANLIST rect) -> scale (667-155)/400 = 1.2800 img/guest.
Rewrite half: the port draws the same logical rect kProjectListRect
  {120,120,520,420} (rewrite/src/ui/planetview.h:185) with the tan edge +
  shadow frame (ui.cpp t631-POPUPFRAME), so its frame is located the same way
  and its scale derived the same way.

Ink = anything clearly brighter/saturated than the panel fill, INCLUDING
teal-band pixels (teal is only the row band, not the background).
"""
import sys
import numpy as np
from PIL import Image

P = "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(P).convert("RGB")).astype(int)
H, W, _ = a.shape


def frame(x0, x1):
    """Locate the panel's tan edge (116,102,88) horizontal + vertical lines."""
    tan = ((abs(a[:, :, 0] - 116) <= 30) & (abs(a[:, :, 1] - 102) <= 30) &
           (abs(a[:, :, 2] - 88) <= 30))
    hs, vs = [], []
    for y in range(100, 600):
        idx = np.where(tan[y, x0:x1])[0]
        if len(idx) > 200:
            hs.append((y, int(idx.min()) + x0, int(idx.max()) + x0))
    for x in range(x0, x1):
        idx = np.where(tan[100:600, x])[0]
        if len(idx) > 150:
            vs.append((x, int(idx.min()) + 100, int(idx.max()) + 100))
    return hs, vs


for name, x0, x1 in (("VENDOR", 0, 822), ("REWRITE", 822, W)):
    hs, vs = frame(x0, x1)
    print(f"\n### {name}: h-lines {hs[:3]}  v-lines {vs[:4]}")

# The rows: 4 slots; find them from the row-band structure instead of guessing
# by measuring per-row ink columns in a window that spans the panel interior.
def rows(name, fx0, fx1, fy0, fy1, scale):
    sub = a[fy0 + 2:fy1 - 1, fx0 + 2:fx1 - 20]
    mx, mn = sub.max(axis=2), sub.min(axis=2)
    # panel fill is dark navy (8,12,20-ish) and the starfield outside is black;
    # ink = bright OR saturated, INCLUDING the teal band colour.
    ink = (mx > 100) | ((mx - mn) > 40)
    white = (mx > 185) & ((mx - mn) < 70)
    n = 4
    ph = sub.shape[0]
    print(f"\n=== {name} interior {sub.shape[1]}x{ph} img px "
          f"({sub.shape[1]/scale:.1f}x{ph/scale:.1f} guest) ===")
    for i in range(n):
        y0, y1 = int(i * ph / n), int((i + 1) * ph / n)
        ci, cw = ink[y0:y1], white[y0:y1]
        cols = np.where(ci.any(axis=0))[0]
        if len(cols) == 0:
            print(f"  row{i}: empty")
            continue
        runs, s, p = [], cols[0], cols[0]
        for x in cols[1:]:
            if x - p > 8:
                runs.append((s, p))
                s = x
            p = x
        runs.append((s, p))
        out = []
        for u, v in runs:
            if v - u < 4:
                continue
            wf = cw[:, u:v + 1].sum() / max(1, ci[:, u:v + 1].sum())
            out.append((u / scale, v / scale, (v - u + 1) / scale, wf))
        s = " | ".join(f"g[{g0:6.1f},{g1:6.1f}] w{w:5.1f} wf{wf:.2f}"
                       for g0, g1, w, wf in out[:5])
        print(f"  row{i}: {s}")


rows("VENDOR", 155, 667, 154, 537, 1.28)
