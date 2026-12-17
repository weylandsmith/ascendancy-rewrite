#!/usr/bin/env python3
"""t631-SHIPBUILD2-R3 step 2: does the ORIGINAL screenshot's bottom band hold
button chrome the rewrite lacks? Compare left (rewrite) vs right (original)
guest rows 425..479, x 5..480, band by band."""
from PIL import Image
from collections import Counter

im = Image.open('/home/hrethric/projects/ascendancy/work/r1/evidence/'
                't631-shipbuilder-screen-rewrite-vs-original.png').convert('RGB')
s = 822 / 640.0
L = im.crop((0, 0, 821, 617))
R = im.crop((821, 0, 1643, 617))

def band(img, name, y0, y1, x0=5, x1=480):
    px = img.load(); c = Counter()
    for gy in range(y0, y1):
        for gx in range(x0, x1):
            p = px[min(int(gx*s), img.width-1), min(int(gy*s), 616)]
            if sum(p) > 90:
                c[p] += 1
    print(name, 'guest y', y0, y1, 'nonblack', sum(c.values()), 'top', c.most_common(5))

band(L, 'LEFT(rewrite) ', 436, 472)
band(R, 'RIGHT(original)', 436, 472)

px = R.load()
for gy in range(466, 480):
    n = sum(1 for gx in range(640)
            if sum(px[min(int(gx*s), 821), min(int(gy*s), 616)]) > 90)
    print('R row', gy, 'nonblack', n)
