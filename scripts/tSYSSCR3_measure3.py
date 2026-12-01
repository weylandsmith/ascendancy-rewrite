#!/usr/bin/env python3
"""tSYSSCR-3 S3 + S2b second pass.
S3: measure the state-16 LIST-ROW sphere art in the t338 capture (row 0 band
y140..200, right of the name text) and fit planets.shp records (55) at scales
{1.0,0.5,0.3333,0.25,2.0} + fine scan, nearest-neighbour sampling (the vendor
0x5d5a1 law), exact palette-index score.
S2b second pass: same fit for the header disc vs suns.shp with RGB-TOLERANCE
(the tonal blitter 0x5cf96 remaps through a translation table, so exact-index
is the wrong yardstick; family distance <= 40/chan)."""
import struct, numpy as np
from PIL import Image

DATA = 'extracted/ascend01/data'
pal = open(f'{DATA}/game.pal', 'rb').read()
PAL = np.array([[((pal[3*i] << 2) | (pal[3*i] >> 4)),
                 ((pal[3*i+1] << 2) | (pal[3*i+1] >> 4)),
                 ((pal[3*i+2] << 2) | (pal[3*i+2] >> 4))] for i in range(256)], np.int16)

def decode(d, sp, W, H, end):
    px = np.zeros((H, W), np.int16) - 1
    pos = sp
    for row in range(H):
        col = 0
        while pos < end:
            c = d[pos]; pos += 1
            if c == 0: break
            if c == 1: col += 1; pos += 1
            elif c % 2:
                n = c >> 1
                run = np.frombuffer(d, np.uint8, n, pos)
                px[row, col:col+n] = run[:max(0, W-col)]
                col += n; pos += n
            else:
                n = c >> 1; v = d[pos]; pos += 1
                px[row, col:col+n] = v
    return px

def load_lib(lib):
    d = open(f'{DATA}/{lib}', 'rb').read()
    count, tsz = struct.unpack('<II', d[4:12])
    starts = [0x10 + tsz]
    for j in range(1, count):
        starts.append(struct.unpack('<I', d[0x10+(j-1)*8:0x14+(j-1)*8])[0])
    starts.append(len(d))
    out = []
    for k in range(count):
        s, e = starts[k], starts[k+1]
        sp = s + 8 if k == 0 else s + 0x18
        L, T, R, B = struct.unpack('<4i', d[sp-0x10:sp])
        W, H = R-L+1, B-T+1
        if W < 1 or H < 1 or W > 400 or H > 400:
            continue
        out.append((k, decode(d, sp, W, H, e)))
    return out

im = Image.open("work/r1/dbg-t338-20261107-224027/10_state16_screen.png").convert("RGB")
px = im.load()

# --- S3: measure the list-row sphere. Row 0 band y144..195, x 520..640.
# "sphere art" = pixels that are NOT black and NOT the green text family and
# NOT the chrome greys of the frame.
def is_green(r, g, b):
    return g > 60 and g > r + 40 and g >= b
def is_dark(r, g, b):
    return r < 24 and g < 24 and b < 24
xs, ys = [], []
cols = {}
for y in range(140, 205):
    for x in range(515, 640):
        r, g, b = px[x, y]
        if is_dark(r, g, b) or is_green(r, g, b):
            continue
        xs.append(x); ys.append(y)
        cols[(r, g, b)] = cols.get((r, g, b), 0) + 1
print("S3 list row0 art bbox x", min(xs), max(xs), "y", min(ys), max(ys), "n", len(xs))
top = sorted(cols.items(), key=lambda kv: -kv[1])[:10]
for c, n in top:
    print("   ", c, n)
