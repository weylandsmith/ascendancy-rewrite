#!/usr/bin/env python3
"""t631-R3 step 5: bitmap the rewrite (left) vs original (right) bottom band and
right-rail bottom, guest coords, to see what each half actually draws below
y=430."""
from PIL import Image

im = Image.open('/home/hrethric/projects/ascendancy/work/r1/evidence/'
                't631-shipbuilder-screen-rewrite-vs-original.png').convert('RGB')
s = 822 / 640.0
L = im.crop((0, 0, 821, 617))
R = im.crop((821, 0, 1643, 617))

def is_text(p):
    r, g, b = p
    return (max(p) - min(p)) <= 26 and 55 < (0.299*r + 0.587*g + 0.114*b) < 210

def bmp(img, name, x0, x1, y0, y1, step_x=2, step_y=1):
    px = img.load()
    print(f'### {name} guest x {x0}..{x1} y {y0}..{y1}  (# = neutral text px, o = any nonblack)')
    for gy in range(y0, y1, step_y):
        line = ''
        for gx in range(x0, x1, step_x):
            p = px[min(int(gx*s), img.width-1), min(int(gy*s), 616)]
            line += '#' if is_text(p) else ('o' if sum(p) > 90 else '.')
        print(f'{gy:3d} {line}')

bmp(L, 'LEFT rewrite, design-panel bottom', 5, 125, 425, 479)
bmp(R, 'RIGHT original, design-panel bottom', 5, 125, 425, 479)
