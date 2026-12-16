#!/usr/bin/env python3
"""t631-SHIPLISTALIGN v5: locate the REWRITE half's PLANLIST panel rect from
its own frame colours, then report per-row art/label geometry NORMALISED to
each panel's own left edge and width, so the two halves compare at 1:1 in
logical (guest) units.

Method: the rewrite draws the panel with a dark shadow rect one px outside a
light edge rect (ui.cpp t631-POPUPFRAME: (67,58,49) then (116,102,88)). The
fill inside is (8,12,20). Find the vertical frame line in the right half by
scanning for the longest run of non-background pixels in a column.
"""
import numpy as np
from PIL import Image

P = "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(P).convert("RGB")).astype(int)
H, W, _ = a.shape

print("sample colours along y=300 in the right half (x, rgb):")
for x in range(820, 900):
    r, g, b = a[300, x]
    print(f"  x={x} {r:3d},{g:3d},{b:3d}")
