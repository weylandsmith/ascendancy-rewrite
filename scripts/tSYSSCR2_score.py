#!/usr/bin/env python3
"""tSYSSCR-2 acceptance score: port field render vs the t338 vendor capture.
Same protocol as tSYSSCR-1 F19 (field band): sample the field interior on a
grid, count EXACT-colour matches between the port shot and the capture.
Usage: tSYSSCR2_score.py <port.png> [<vendor.png>]
"""
import sys
from PIL import Image

port = Image.open(sys.argv[1]).convert("RGB")
vend = Image.open(sys.argv[2] if len(sys.argv) > 2 else
                  "work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
                  ).convert("RGB")
pp, vp = port.load(), vend.load()
# field band (tSYSSCR-1 F19 field region): x 8..465 y 8..471, stride 3
tot = ok = 0
for y in range(8, 472, 3):
    for x in range(8, 466, 3):
        tot += 1
        if pp[x, y] == vp[x, y]:
            ok += 1
print(f"FIELD exact {ok}/{tot} = {100.0*ok/tot:.1f}%  (tSYSSCR-1 baseline 88.1%)")
# grid-structure band: rows in the disc band only
tot = ok = 0
for y in range(250, 445, 2):
    for x in range(20, 460, 2):
        tot += 1
        if pp[x, y] == vp[x, y]:
            ok += 1
print(f"DISC BAND exact {ok}/{tot} = {100.0*ok/tot:.1f}%")
