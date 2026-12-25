#!/usr/bin/env python3
"""tP10-SHIPBGR witness census: does the PORT now render the GIZLIST rail the
way the vendor witness does (docs/re/_wip_tP10SHIPBGR.md F2)?

Usage: tP10SHIPBGR_census.py PORT_PNG [VENDOR_PNG ...]

Compares, over the windows.txt GIZLIST rect 485,86-632,471:
  INTERIOR 486,87-631,470  -> must be dominated by palette 0xf2 (12,32,49)
  PERIMETER of 485,86-632,471 -> must be dominated by palette 0x31 (36,56,60)
The vendor witness numbers (design2_defenses_game.png, measured F2): interior
76.6% navy of the full rect, perimeter 1060/1060 samples = 0x31.
"""
import sys
from collections import Counter
from PIL import Image

PAL = open('/home/hrethric/projects/ascendancy/extracted/ascend01/data/game.pal', 'rb').read()
conv = lambda v: (v << 2) | (v >> 4)
pal = [(conv(PAL[i*3]), conv(PAL[i*3+1]), conv(PAL[i*3+2])) for i in range(256)]
NAVY = pal[0xf2]   # (12, 32, 48)
TEAL = pal[0x31]   # (36, 56, 60)
X0, Y0, X1, Y1 = 485, 86, 632, 471


def near(c, t, tol=14):
    return all(abs(a - b) <= tol for a, b in zip(c, t))


def report(path):
    im = Image.open(path).convert('RGB')
    scale = im.width / 640.0
    px = im.load()

    def at(x, y):
        return px[min(int(x * scale), im.width - 1), min(int(y * scale), im.height - 1)]

    inter = Counter()
    for y in range(Y0 + 1, Y1):
        for x in range(X0 + 1, X1):
            inter[at(x, y)] += 1
    per = Counter()
    for x in range(X0, X1 + 1):
        per[at(x, Y0)] += 1
        per[at(x, Y1)] += 1
    for y in range(Y0 + 1, Y1):
        per[at(X0, y)] += 1
        per[at(X1, y)] += 1

    it = sum(inter.values())
    navy = sum(n for c, n in inter.items() if near(c, NAVY))
    pt = sum(per.values())
    teal = sum(n for c, n in per.items() if near(c, TEAL))
    print(f"{path}  (scale {scale:.4f})")
    print(f"  INTERIOR 486,87-631,470: navy 0xf2 {navy}/{it} = {100*navy/it:.1f}%"
          f"   {'PASS' if navy/it >= 0.60 else 'FAIL'} (vendor 76.6%)")
    print(f"  PERIMETER of 485,86-632,471: teal 0x31 {teal}/{pt} = {100*teal/pt:.1f}%"
          f"   {'PASS' if teal/pt >= 0.90 else 'FAIL'} (vendor 100%)")
    print(f"  interior top-5: {inter.most_common(5)}")
    print(f"  perimeter top-3: {per.most_common(3)}")
    return navy / it >= 0.60 and teal / pt >= 0.90


if __name__ == '__main__':
    ok = True
    for p in sys.argv[1:]:
        ok = report(p) and ok
    sys.exit(0 if ok else 1)
