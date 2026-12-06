#!/usr/bin/env python3
"""tSYS2-BG probe 2 (D43 item 6): MEASURE the two inputs of the vendor
background star-field pass (fn 0x1e698) across banked saves.

Law under test (work/r331_disasm.txt fn 0x1e698, called from the state-16
frame painter 0x1d85d at 0x1d89a, i.e. BEHIND both object lists):
  for i < (u32[0x16143]>>16): item = 0x13bc5 + i*0x60 (STATIC data-seg base,
  +0x242000+H at runtime; VERIFIED 50/50 against the name grid by probe1),
  world triple at item+8/+0xc/+0x10; subtract the current-system triple
  ([0x43504]+8..); cull all-zero (0x53018) and camera-space z<=0;
  d = |rel|; v = (int16)round(d - 440.0) (ds:0x8321d = -440.0);
  class = 0 if v>220, 1 if v>0, 2 if v>-220 else 3 (0x1e9b5/0x1e9ba,
  0x1e74a..0x1e762); SPRITE INDEX = 4*WORD[item+0] + class (0x1e97b +
  0x1e786 `movsx edx,bx; shl 2; add edx,eax`); blit via 0x5caac.
MEASURES:
  (1) WORD[item+0] census over all stars, all saves -> the index base's
      range, hence the required shape-table depth 4*max+3+1.
  (2) the distance histogram + CLASS HISTOGRAM from every star as viewpoint
      -> is the 4-class ladder actually exercised in play?
  (3) the all-zero cull count (expect exactly 1: the viewpoint star).
"""
import os, sys, struct
from collections import Counter
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_star_table import load_slots, find_star_names

RUN = "work/r1/playcap"
SAVES = ["49.sav", "56.sav", "54.sav", "41.sav", "60.sav"]
MID = 440.0


def classify(d):
    v = round(d - MID)
    return 0 if v > 220 else 1 if v > 0 else 2 if v > -220 else 3


allw = Counter()
allcls = Counter()
dmin, dmax = 1e9, 0.0
cull_counts = Counter()
per_save = []
slots = {f: (m, h) for f, m, h in load_slots(RUN, idx=None)}
for want in SAVES:
    if want not in slots:
        print(f"{want}: not in bank")
        continue
    mem, H = slots[want]
    DS = 0x242000 + H
    names = find_star_names(mem, H)
    base = 0x13bc5 + DS
    T = struct.unpack_from("<I", mem, 0x16143 + DS)[0] >> 16
    words, xyz = [], {}
    for k, (a, nm) in enumerate(names):
        b = base + 96 * k
        # probe1 verified base+8 == the name-grid triple at name-0x14 (50/50)
        assert struct.unpack_from("<3f", mem, b + 8) == \
               struct.unpack_from("<3f", mem, a + H - 0x14), (want, nm)
        words.append(struct.unpack_from("<h", mem, b)[0])
        xyz[nm] = np.array(struct.unpack_from("<3f", mem, b + 8))
    allw.update(words)
    cls = Counter()
    for cn, p in xyz.items():
        culled = 0
        for nm, q in xyz.items():
            rel = q - p
            if not rel.any():
                culled += 1
                continue
            d = float(np.linalg.norm(rel))
            cls[classify(d)] += 1
            allcls[classify(d)] += 1
            dmin, dmax = min(dmin, d), max(dmax, d)
        cull_counts[culled] += 1
    per_save.append((want, T, len(words), min(words), max(words),
                     dict(sorted(cls.items()))))
    print(f"{want}: T={T} stars={len(words)} WORD[item+0] min={min(words)} "
          f"max={max(words)} -> index max 4*{max(words)}+3 = {4*max(words)+3}")
    print(f"   per-viewpoint class histogram: {dict(sorted(cls.items()))}")
print("\nWORD[item+0] census (all saves):", dict(sorted(allw.items())))
print("CLASS census (all viewpoints):", dict(sorted(allcls.items())),
      f"  d range {dmin:.1f}..{dmax:.1f}")
print("zero-vector cull count per viewpoint:", dict(sorted(cull_counts.items())))
print(f"required shape-table depth if index=4*type+class: {4*max(allw)+4}")
