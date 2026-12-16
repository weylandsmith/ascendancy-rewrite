#!/usr/bin/env python3
"""t631-SHIPLISTALIGN v10 — FINAL: both halves measured in guest px relative
to each half's own PLANLIST panel left edge, using row slots derived from the
measured frame, teal hover band EXCLUDED from ink.

VENDOR  frame img x155..667 y154..537 == guest 120,120..520,420 (windows.txt
        PLANLIST rect) -> scale 1.2800 img/guest. Teal hover band img rows
        248..339 => row pitch 92 img px => slots at img y 156/248/340/432.
REWRITE frame verticals img x969 (y138..546) and x1492 (y142..537) =>
        interior width 522 img px for the same 400-guest panel -> scale
        1.3050 img/guest; slots at 4 equal divisions of img y 143..537.
"""
import numpy as np
from PIL import Image

P = "work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png"
a = np.array(Image.open(P).convert("RGB")).astype(int)
TEAL = ((abs(a[:, :, 0] - 16) < 16) & (abs(a[:, :, 1] - 69) < 18) &
        (abs(a[:, :, 2] - 77) < 18))
NAMES = ["Shipyard", "Ship", "Orbital Shield/Docks", "Orb Missile/Cloaker"]


def measure(name, fx0, fx1, fy0, fy1, scale, slots):
    print(f"\n### {name}  panel interior img x{fx0}..{fx1} "
          f"({(fx1-fx0)/scale:.0f} guest px wide), scale {scale:.4f}")
    for i, (y0, y1) in enumerate(slots):
        blk = a[y0:y1 + 1, fx0 + 1:fx1 - 1]
        mx, mn = blk.max(axis=2), blk.min(axis=2)
        ink = ((mx > 105) | ((mx - mn) > 40)) & ~TEAL[y0:y1 + 1, fx0 + 1:fx1 - 1]
        white = (mx > 185) & ((mx - mn) < 70)
        cols = np.where(ink.any(axis=0))[0]
        if len(cols) == 0:
            print(f"  {NAMES[i]:22s}: empty")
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
        for u, v in runs:
            wf = white[:, u:v + 1].sum() / max(1, ink[:, u:v + 1].sum())
            kind = "LABEL" if wf > 0.5 else "art"
            g0, g1 = u / scale, v / scale
            parts.append(f"{kind} g[{g0:6.1f},{g1:6.1f}] w{g1-g0:5.1f}")
        print(f"  {NAMES[i]:22s}: " + " | ".join(parts[:4]))


measure("VENDOR", 155, 667, 154, 537, 1.28,
        [(156, 247), (248, 339), (340, 431), (432, 523)])
measure("REWRITE", 969, 1492, 142, 537, 1.305,
        [(143, 241), (242, 340), (341, 439), (440, 537)])
