#!/usr/bin/env python3
"""t631-RSART W2: precise MEASUREMENT of the vendor research info-pane layout.

Witness: work/screens/t252/research_open.png — an 800x600 screenshot whose
640x480 game viewport sits at screen offset (80,60). The offset is MEASURED:
the chrome columns at screen x 80..86 / 713..719, and the pane divider at
screen 557..564 -> game 477..484 == the tPF-11 measured texture band.
ALL OUTPUT IS GAME COORDINATES (game = screen - (80,60)).

Masks: text = green-dominant (the pane's text pen is palette 0xf3 green);
ring = orange-dominant; content = not near-black.
"""
import sys
from PIL import Image

SRC = sys.argv[1] if len(sys.argv) > 1 else "work/screens/t252/research_open.png"
OX, OY = 80, 60
im = Image.open(SRC).convert("RGB")
W, H = im.size
assert (W, H) == (800, 600), f"unexpected {W}x{H}"
px = im.load()

def G(gx, gy):                      # game coord -> pixel
    return px[gx + OX, gy + OY]

PANEL = range(484, 633)             # game x, pane interior (tPF-11 band ends 484)

def is_text(p):
    r, g, b = p
    return g > 90 and g - r > 20 and g - b > 10 and b < 200

def is_ring(p):
    r, g, b = p
    return r > 110 and r - g > 45 and r - b > 40

def is_content(p):
    return sum(p) > 90

def bbox(y0, y1, mask, xs=PANEL):
    pts = [(x, y) for y in range(y0, y1) for x in xs if mask(G(x, y))]
    if not pts:
        return None
    xs2 = [p[0] for p in pts]; ys2 = [p[1] for p in pts]
    return min(xs2), min(ys2), max(xs2), max(ys2)

def show(name, bb):
    if bb is None:
        print(f"{name:30s} (no content)"); return
    x0, y0, x1, y1 = bb
    print(f"{name:30s} x {x0}..{x1} (w {x1-x0+1:3d}) y {y0}..{y1} (h {y1-y0+1:3d}) "
          f"centre ({(x0+x1)/2:.1f},{(y0+y1)/2:.1f})")

show("ring (orange) y70..140", bbox(70, 140, is_ring))
show("disc content  y70..140", bbox(70, 140, is_content))
# text bands below the disc
y = 50; bands = []
while y < 300:
    if bbox(y, y + 1, is_text):
        y0 = y
        while y + 1 < 300 and bbox(y + 1, y + 2, is_text):
            y += 1
        bands.append((y0, y + 1))
    y += 1
for (a, b) in bands:
    show(f"text band y{a}..{b}", bbox(a, b, is_text))
show("item art y225..300", bbox(225, 300, is_content))
show("item art y283..350", bbox(283, 350, is_content))
