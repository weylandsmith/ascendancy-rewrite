#!/usr/bin/env python3
"""tSYS2-LANES probe 3: palette-index census of the t338 field with the
CORRECT 6-bit->8-bit palette scaling (game.pal entries are 0..63; the PNG
stores v*255/63 — pal[144]=(52,63,2)->(211,255,8) confirms the scale).
Purpose: find the RED-ramp (0x70..0x73) and BLUE-ramp (0x68..0x6f) pixels the
lane colour law 0x29bb0..0x29c92 predicts, and see whether the pal144 streak
bodies and the 0x6d ramp ENDS are one line or two drawers."""
import numpy as np
from PIL import Image
from collections import Counter

pal = np.frombuffer(open("extracted/ascend01/data/game.pal", "rb").read()[:768],
                    dtype=np.uint8).reshape(256, 3).astype(int)
pal8 = ((pal << 2) | (pal >> 4))  # DOS VGA 6->8 bit: 52->211, 63->255
im = Image.open("work/r1/dbg-t338-20261107-224027/10_state16_screen.png").convert("RGB")
a = np.array(im).astype(int)
d = ((a[:, :, None, :] - pal8[None, None, :, :]) ** 2).sum(-1)
idx = d.argmin(-1); err = d.min(-1)
exact = err <= 12
print("exact-match px:", int(exact.sum()), "of", exact.size)
c = Counter()
for y in range(7, 473):
    for x in range(9, 464):
        if exact[y, x]:
            c[int(idx[y, x])] += 1
print("top indices field:", c.most_common(20))

def comps(pts):
    S = set(pts); seen = set(); out = []
    for p in S:
        if p in seen: continue
        st = [p]; comp = []
        while st:
            q = st.pop()
            if q in seen: continue
            seen.add(q); comp.append(q)
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    n = (q[0] + dx, q[1] + dy)
                    if n in S and n not in seen: st.append(n)
        out.append(comp)
    out.sort(key=len, reverse=True)
    return out

for name, rng in (("RED ramp 0x70-0x73", range(0x70, 0x74)),
                  ("BLUE ramp 0x68-0x6f", range(0x68, 0x70)),
                  ("pal144", [0x90])):
    pts = [(x, y) for y in range(7, 473) for x in range(9, 464)
           if exact[y, x] and int(idx[y, x]) in rng]
    print(f"\n{name}: {len(pts)} px")
    for comp in comps(pts)[:10]:
        xs = [p[0] for p in comp]; ys = [p[1] for p in comp]
        cols = Counter(int(idx[y, x]) for (x, y) in comp)
        print(f"  comp n={len(comp)} x {min(xs)}..{max(xs)} y {min(ys)}..{max(ys)} idx {dict(cols)}")
