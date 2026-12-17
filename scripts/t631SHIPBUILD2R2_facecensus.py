#!/usr/bin/env python3
"""t631-SHIPBUILD2-R2 probe 1 — DATA side of the "dim/grey unavailable tab
faces" claim (the icon-pad = the 7 SHIPDESSCREEN tab buttons, 8shipdes.shp
records 1..7 by SHAPEFRAME n -> record n-1).

Questions:
 (b1) Does 8shipdes.shp contain MORE records than the 7 the port draws
      (i.e. spare greyed faces the port never selects)?
 (b2) Per-record mean luminance + palette census: is any of recs1..7 a
      dimmed/grey variant of another (a pair L1 ~= k*L2, k<1)?
 (b3) The ORIGINAL screenshot's tab-pad tiles (guest rects x485..632
      y7..76, scaled 1.283): per-tile mean luminance — does the original
      show ANY tile dimmer than the others, and do its tile means match
      the full-brightness record renders or dimmed ones?

Read-only. Uses the port's own decode law (shp.cpp: dims = bbox-diff of the
signed quad at stream-0x10; stream = rec+8 (k0) / rec+0x18 (k>=1); S9 row
walk, writes clamp at W, stream advances unbounded).
"""
import struct, os, sys
import numpy as np
from PIL import Image

ROOT = '/home/hrethric/projects/ascendancy'
SHP = os.path.join(ROOT, 'extracted/ascend01/data/8shipdes.shp')
PALP = os.path.join(ROOT, 'extracted/ascend01/data/game.pal')
SHOT = os.path.join(ROOT, 'work/r1/evidence/t631-shipbuilder-screen-rewrite-vs-original.png')

def load_pal():
    raw = open(PALP, 'rb').read()
    assert len(raw) == 768, len(raw)
    pal = np.zeros((256, 3), dtype=np.uint8)
    for i in range(256):
        v = raw[i*3:i*3+3]
        pal[i] = [(int(b) << 2) | (int(b) >> 4) for b in v]
    return pal

def parse(d):
    assert d[:4] == b'1.10'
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
                return L, T, W, H, plane, 'DESYNC'
            C = d[i]; i += 1
            if C == 0:
                break
            if C == 1:
                p += d[i]; i += 1
                continue
            cnt = C >> 1
            if C & 1:
                for j in range(cnt):
                    if p < W:
                        plane[r, p] = d[i]
                    p += 1; i += 1
            else:
                val = d[i]; i += 1
                for j in range(cnt):
                    if p < W:
                        plane[r, p] = val
                    p += 1
    return L, T, W, H, plane, 'ok'

def main():
    d = open(SHP, 'rb').read()
    n, starts = parse(d)
    pal = load_pal()
    print(f'8shipdes.shp: count={n} (the port draws recs 1..7 for tabs; rec0=empty-cell diamond)')
    stats = {}
    for k in range(n):
        L, T, W, H, plane, st = decode(d, starts, k, n)
        wr = plane >= 0
        idx = plane[wr]
        rgb = pal[idx].astype(np.float64)
        lum = 0.299*rgb[:,0] + 0.587*rgb[:,1] + 0.114*rgb[:,2]
        stats[k] = dict(L=L, T=T, W=W, H=H, walk=st,
                        npx=int(wr.sum()), mean=float(lum.mean()) if wr.sum() else 0.0,
                        p90=float(np.percentile(lum, 90)) if wr.sum() else 0.0,
                        ncolors=int(len(np.unique(idx))))
        print(f'  rec{k}: bbox=({L},{T})..({L+W-1},{T+H-1}) walk={st} written={stats[k]["npx"]} '
              f'meanLum={stats[k]["mean"]:.1f} p90Lum={stats[k]["p90"]:.1f} colors={stats[k]["ncolors"]}')
    # (b2) pairwise dim-variant test: for pairs of same-size records, compare
    # written-pixel sets; a dim variant has the SAME shape and lum ratio ~ const < 1.
    print('\npairwise same-shape comparison (dim-variant test):')
    dec = {}
    for k in range(n):
        dec[k] = decode(d, starts, k, n)
    for a in range(n):
        for b in range(a+1, n):
            La, Ta, Wa, Ha, pa, _ = dec[a]
            Lb, Tb, Wb, Hb, pb, _ = dec[b]
            if (Wa, Ha) != (Wb, Hb):
                continue
            both = (pa >= 0) & (pb >= 0)
            if both.sum() < 50:
                continue
            ra = pal[pa[both]].astype(np.float64)
            rb = pal[pb[both]].astype(np.float64)
            la = 0.299*ra[:,0]+0.587*ra[:,1]+0.114*ra[:,2]
            lb = 0.299*rb[:,0]+0.587*rb[:,1]+0.114*rb[:,2]
            same_shape = ((pa >= 0) == (pb >= 0)).mean()
            ratio = lb.mean()/max(la.mean(), 1e-9)
            print(f'  rec{a} vs rec{b} ({Wa}x{Ha}): sameWrittenMask={same_shape:.3f} '
                  f'lumRatio(b/a)={ratio:.3f} sameIdx={(pa[both]==pb[both]).mean():.3f}')
    # (b3) original screenshot tab pad. Calibration 821 img px / 640 guest px = 1.2828.
    im = Image.open(SHOT).convert('RGB')
    W0, H0 = im.size
    print(f'\nscreenshot {SHOT} size={im.size}')
    a = W0 / 640.0
    print(f'scale = {a:.4f} img px / guest px')
    tabs = [('WEAPONS',485,7,515,37),('HULL',524,7,593,37),('DEFENSES',602,7,632,37),
            ('ENGINES',485,46,515,76),('SENSORS',524,46,554,76),('ENERGY',563,46,593,76),
            ('SPECIAL',602,46,632,76)]
    arr = np.asarray(im).astype(np.float64)
    # the comparison image is rewrite-left | original-right (t631 calibration).
    half = W0 // 2
    for name, x0, y0, x1, y1 in tabs:
        gx0, gy0, gx1, gy1 = int(x0*a), int(y0*a), int((x1+1)*a), int((y1+1)*a)
        right = arr[gy0:gy1, half+gx0:half+gx1]
        left  = arr[gy0:gy1, gx0:gx1]
        for side, crop in (('ORIG', right), ('REWR', left)):
            lum = 0.299*crop[:,:,0] + 0.587*crop[:,:,1] + 0.114*crop[:,:,2]
            print(f'  {side} {name:8s} guest{x0},{y0}-{x1},{y1}: meanLum={lum.mean():7.1f} '
                  f'maxLum={lum.max():6.1f} minLum={lum.min():6.1f} px={crop.shape[0]*crop.shape[1]}')

if __name__ == '__main__':
    main()
