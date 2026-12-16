#!/usr/bin/env python3
"""t631-SHIPLISTALIGN v8 — FINAL measurement of the vendor PLANLIST rows.

Frame anchors measured (scripts/t631SHIPLISTALIGN_measure2.py, this witness):
  PLANLIST LIGHT tan frame line: img x155..667, y154..537
  == windows.txt PLANLIST guest rect 120,120 .. 520,420 (400 x 300 guest px)
  => scale = (667-155)/400 = 1.2800 img px per guest px.
Interior = img x156..666, y155..536. Rows: 4 slots over guest y 121..419
  (pitch 74.5 guest = 95.4 img; the teal hover band measured img 248..339
   = 92 img px tall, so slots are ~92 img px starting at the interior top).

Per row we report, in GUEST px relative to the panel left edge (guest x120):
  ART   = the widest non-white ink run in the row (the sprite)
  LABEL = the first near-white text run to the right of the art
The teal hover band is excluded from ink.
"""
import numpy as np
from PIL import Image

P = "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(P).convert("RGB")).astype(int)

FX0, FX1, FY0, FY1 = 155, 667, 154, 537          # frame (img px)
GW, GH = 400, 300                                 # guest panel size
S = (FX1 - FX0) / GW                              # 1.28 img px per guest px
print(f"frame img x{FX0}..{FX1} y{FY0}..{FY1}; scale {S:.4f} img/guest")

sub = a[FY0 + 1:FY1, FX0 + 1:FX1 - 20]           # interior, minus scrollbar
mx, mn = sub.max(axis=2), sub.min(axis=2)
teal = ((abs(sub[:, :, 0] - 16) < 16) & (abs(sub[:, :, 1] - 69) < 18)
        & (abs(sub[:, :, 2] - 77) < 18))
white = (mx > 185) & ((mx - mn) < 70)
ink = ((mx > 105) | ((mx - mn) > 40)) & ~teal

NROWS = 4
H = FY1 - FY0 - 1
print(f"interior {sub.shape[1]}x{sub.shape[0]} img px "
      f"= {sub.shape[1]/S:.1f} x {(sub.shape[0])/((FY1-FY0)/GH):.1f} guest px")
pitch = sub.shape[0] / NROWS
rows = []
for i in range(NROWS):
    y0, y1 = int(i * pitch), int((i + 1) * pitch)
    ci, cw = ink[y0:y1], white[y0:y1]
    cols = np.where(ci.any(axis=0))[0]
    if len(cols) == 0:
        print(f"row{i}: EMPTY")
        continue
    runs, s, p = [], cols[0], cols[0]
    for x in cols[1:]:
        if x - p > 8:
            runs.append((s, p))
            s = x
        p = x
    runs.append((s, p))
    runs = [(u, v) for u, v in runs if v - u >= 4]
    parts = []
    art = label = None
    for u, v in runs:
        tot = max(1, ci[:, u:v + 1].sum())
        wf = cw[:, u:v + 1].sum() / tot
        gx0, gx1 = u / S, v / S
        kind = "LABEL" if wf > 0.5 else "ART"
        if kind == "ART" and art is None:
            art = (gx0, gx1)
        elif kind == "LABEL" and label is None and art and u > art[1]:
            label = gx0
        parts.append(f"{kind} g[{gx0:6.1f},{gx1:6.1f}] w{(v-u+1)/S:5.1f} wf{wf:.2f}")
    rows.append((art, label))
    print(f"row{i}: " + " | ".join(parts))

print("\n--- derived law check (guest px, panel-left relative) ---")
for i, (art, label) in enumerate(rows):
    if art is None:
        continue
    tail = f" label g{label:.1f}  label-art {label-art[1]:.1f}" if label else " (no label run)"
    print(f"row{i}: art g{art[0]:.1f}..{art[1]:.1f} w{art[1]-art[0]:.1f}"
          f"  art-left-from-panel {art[0]:.1f}{tail}")
