#!/usr/bin/env python3
"""t631-SHIPBUILD2-R2 probe 2 — the tab-pad luminance census on NATIVE
640x480 vendor captures (t253 corpus) vs the 8shipdes.shp record renders.

Question: does the vendor dim/grey any of the seven category faces
(x485..632, y7..76) when the category is unavailable, and which record
(1..7 vs 2..8) does each tile match?

Method: per tab rect, census the pixels; compare against each record's
decode rendered at the rect anchor (blit anchor = rect x0,y0; record bbox
L,T added per the 0x5caac law dest = anchor + bbox).
"""
import os, sys
import numpy as np
from PIL import Image

ROOT = '/home/hrethric/projects/ascendancy'
PALP = os.path.join(ROOT, 'extracted/ascend01/data/game.pal')
import struct

def load_pal():
    raw = open(PALP, 'rb').read()
    pal = np.zeros((256, 3), dtype=np.uint8)
    for i in range(256):
        v = raw[i*3:i*3+3]
        pal[i] = [(int(b) << 2) | (int(b) >> 4) for b in v]
    return pal

def parse(d):
    n = struct.unpack_from('<I', d, 4)[0]
    tsz = struct.unpack_from('<I', d, 8)[0]
    te = 0x10 + tsz
    starts = [te] + [struct.unpack_from('<Q', d, 0x10+8*k)[0] for k in range(n-1)]
    return n, starts

def decode(d, starts, k, n):
    rec = starts[k]
    nxt = starts[k+1] if k+1 < n else len(d)
    s_off = rec + 8 if k == 0 else rec + 0x18
    b_off = s_off - 0x10
    L, T, R, B = struct.unpack_from('<iiii', d, b_off)
    W, H = R - L + 1, B - T + 1
    plane = np.full((H, W), -1, dtype=np.int16)
    i = s_off
    for r in range(H):
        p = 0
        while True:
            if i >= len(d):
                return L, T, W, H, plane
            C = d[i]; i += 1
            if C == 0: break
            if C == 1:
                p += d[i]; i += 1
                continue
            cnt = C >> 1
            if C & 1:
                for j in range(cnt):
                    if p < W: plane[r, p] = d[i]
                    p += 1; i += 1
            else:
                val = d[i]; i += 1
                for j in range(cnt):
                    if p < W: plane[r, p] = val
                    p += 1
    return L, T, W, H, plane

def lum(a):
    return 0.299*a[...,0] + 0.587*a[...,1] + 0.114*a[...,2]

TABS = [('WEAPONS',485,7,515,37),('HULL',524,7,593,37),('DEFENSES',602,7,632,37),
        ('ENGINES',485,46,515,76),('SENSORS',524,46,554,76),('ENERGY',563,46,593,76),
        ('SPECIAL',602,46,632,76)]

def main():
    d = open(os.path.join(ROOT,'extracted/ascend01/data/8shipdes.shp'),'rb').read()
    n, starts = parse(d)
    pal = load_pal()
    recs = {k: decode(d, starts, k, n) for k in range(n)}
    print('record meanLum (written px, pal 6->8):')
    for k in range(n):
        L,T,W,H,plane = recs[k]
        wr = plane >= 0
        rgb = pal[plane[wr].astype(int)]
        print(f'  rec{k} {W}x{H} meanLum={lum(rgb).mean():6.1f} p10={np.percentile(lum(rgb),10):5.1f} p90={np.percentile(lum(rgb),90):5.1f}')

    for shot in sys.argv[1:]:
        im = Image.open(shot).convert('RGB')
        W0,H0 = im.size
        if (W0,H0) != (640,480):
            print(f'\n{shot}: {im.size} NOT native 640x480 — skipping (scaled shots invent colours, chrome.md F3)')
            continue
        arr = np.asarray(im).astype(np.float64)
        print(f'\n=== {shot} (native 640x480) ===')
        for name, x0, y0, x1, y1 in TABS:
            crop = arr[y0:y1+1, x0:x1+1]
            L_ = lum(crop)
            # match against each record rendered at anchor (x0,y0)
            best = []
            for k in range(2, n):
                Lr,Tr,Wr,Hr,plane = recs[k]
                if Wr != x1-x0+1 or Hr != y1-y0+1:
                    continue
                # place record pixels into crop coords: dest = anchor + (L,T)
                canvas = np.full((y1-y0+1, x1-x0+1, 3), np.nan)
                ys0, ys1 = max(0, -Tr), min(Hr, canvas.shape[0] - Tr)
                xs0, xs1 = max(0, -Lr), min(Wr, canvas.shape[1] - Lr)
                if ys1 > ys0 and xs1 > xs0:
                    sub = plane[ys0:ys1, xs0:xs1]
                    m = sub >= 0
                    tgt = canvas[Tr+ys0:Tr+ys1, Lr+xs0:Lr+xs1]
                    tgt[m] = pal[sub[m].astype(int)]
                w = ~np.isnan(canvas[...,0])
                if w.sum() < 50: continue
                diff = np.abs(canvas[w] - crop[w]).mean(axis=1)
                matchfrac = float((diff < 12).mean())
                best.append((matchfrac, k))
            best.sort(reverse=True)
            top = ', '.join(f'rec{k}={mf:.3f}' for mf,k in best[:3])
            print(f'  {name:8s} rect{x0},{y0}-{x1},{y1}: meanLum={L_.mean():6.1f} p10={np.percentile(L_,10):5.1f} | best record match: {top}')

if __name__ == '__main__':
    main()
