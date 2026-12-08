#!/usr/bin/env python3
"""tSYS2PA-SCALE2: separate the selection box from the sphere in the Crell II
witness, then fit the sphere against planets.shp at the tA1-correct dims.

Why: the first pass (tSYS2PA_scale.py) used the WRONG dims law (u32 pair at
rec+0x10 instead of the tA1 bbox-diff law shp.cpp:165 r.width = R-L+1), so its
record sizes (47x46) were HALF the real content (rec39 = 95x95). Its blob bbox
24x23 also conflated F3's white selection box with the sphere.
"""
import os, struct
import numpy as np
from PIL import Image

REPO = "/home/hrethric/projects/ascendancy"
SHP = os.path.join(REPO, "extracted/ascend01/data/planets.shp")
IMG = os.path.join(REPO, "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png")

PAL = None
def load_pal():
    p = os.path.join(REPO, "extracted/ascend01/data/game.pal")
    d = open(p, "rb").read()
    lut = []
    for i in range(256):
        r, g, b = d[3*i], d[3*i+1], d[3*i+2]
        lut.append(((r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4)))
    return lut


def shp_load(path):
    d = open(path, "rb").read()
    n = struct.unpack_from("<I", d, 4)[0]
    tsz = struct.unpack_from("<I", d, 8)[0]
    starts = [0x10 + tsz] + [struct.unpack_from("<Q", d, 0x10 + 8 * k)[0]
                             for k in range(n - 1)]
    out = []
    for k in range(n):
        a = starts[k]
        s_off = a + (8 if k == 0 else 0x18)
        b_off = s_off - 0x10
        L, T, R, B = struct.unpack_from("<iiii", d, b_off)
        w, h = R - L + 1, B - T + 1
        # S9 RLE walk from s_off
        grid = [[-1] * w for _ in range(h)]
        p = s_off
        ok = True
        for row in range(h):
            x = 0
            while True:
                if p >= len(d): ok = False; break
                c = d[p]; p += 1
                if c == 0: break
                if c == 1:
                    x += d[p]; p += 1
                elif c & 1:
                    cnt = c >> 1
                    for i in range(cnt):
                        if 0 <= x < w: grid[row][x] = d[p + i]
                        x += 1
                    p += cnt
                else:
                    cnt = c >> 1
                    v = d[p]; p += 1
                    for i in range(cnt):
                        if 0 <= x < w: grid[row][x] = v
                        x += 1
            if not ok: break
        out.append(dict(k=k, L=L, T=T, W=w, H=h, grid=grid, ok=ok))
    return out


def main():
    global PAL
    PAL = load_pal()
    a = np.asarray(Image.open(IMG).convert("RGB")).astype(int)
    x0, y0, x1, y1 = 272, 198, 310, 234
    print("=== pixel map of the Crell II body region "
          f"({x0},{y0})-({x1},{1}) ===".replace("(1)", f"({y1})"))
    print("  . = black/dark, W = near-white(>=230 all), o = chromatic")
    for y in range(y0, y1 + 1):
        row = f"{y:4d} "
        for x in range(x0, x1 + 1):
            r, g, b = a[y, x]
            if max(r, g, b) <= 12:
                row += "."
            elif min(r, g, b) >= 225:
                row += "W"
            else:
                row += "o"
        print(row)

    # white box geometry
    sub = a[y0:y1+1, x0:x1+1]
    wht = (sub[:, :, 0] >= 230) & (sub[:, :, 1] >= 230) & (sub[:, :, 2] >= 230)
    ys, xs = np.where(wht)
    if len(ys):
        bx0, bx1 = xs.min() + x0, xs.max() + x0
        by0, by1 = ys.min() + y0, ys.max() + y0
        print(f"\nwhite box bbox ({bx0},{by0})-({bx1},{by1}) "
              f"{bx1-bx0+1}x{by1-by0+1} px={len(ys)} "
              f"fill={len(ys)/((bx1-bx0+1)*(by1-by0+1)):.3f}")
        print("per-row white counts:",
              {int(y + y0): int(wht[y-y0].sum()) for y in range(wht.shape[0])
               if wht[y-y0].sum()})
    # sphere = chromatic px
    chr_ = (sub.max(axis=2) - sub.min(axis=2) > 12) & (sub.max(axis=2) > 40) & ~wht
    ys, xs = np.where(chr_)
    sx0, sx1 = xs.min() + x0, xs.max() + x0
    sy0, sy1 = ys.min() + y0, ys.max() + y0
    print(f"\nsphere chromatic bbox ({sx0},{sy0})-({sx1},{sy1}) "
          f"{sx1-sx0+1}x{sy1-sy0+1} px={len(ys)}")
    print("per-row chromatic counts:",
          {int(y + y0): int(chr_[y-y0].sum()) for y in range(chr_.shape[0])
           if chr_[y-y0].sum()})

    recs = shp_load(SHP)
    print("\n=== fit: rec39 (Crell II = 5*7+4, tSYS2-DETAIL save-RAM cross-check) ===")
    for k in (39, 34, 44, 49, 54, 29, 24, 30, 35, 40, 45, 50):
        r = recs[k]
        print(f"rec{k:2d} L={r['L']:4d} T={r['T']:4d} W={r['W']:3d} H={r['H']:3d} "
              f"ok={r['ok']} opaque={sum(1 for y in range(r['H']) for x in range(r['W']) if r['grid'][y][x]>=0)}")

    # scale candidates from the box: box = 2*round(half*scale)+1
    r = recs[39]
    for s in (0.25, 0.5):
        print(f"\nscale {s}: box would be x {2*round(abs(r['L'])*s)+1} x "
              f"{2*round(abs(r['T'])*s)+1}, content "
              f"{round(r['W']*s)}x{round(r['H']*s)}")

    print("\n=== exact-RGB fit of every record at scale 0.20..0.60 vs the "
          "chromatic sphere px (nearest sampling of the record content) ===")
    crop = a[sy0:sy1+1, sx0:sx1+1]
    cmask = chr_[sy0-y0:sy1-y0+1, sx0-x0:sx1-x0+1]
    W, H = crop.shape[1], crop.shape[0]
    results = []
    for r in recs:
        if not r["ok"]:
            continue
        for si in range(20, 61):
            s = si / 100.0
            tw, th = max(1, round(r["W"] * s)), max(1, round(r["H"] * s))
            if abs(tw - W) > 1 or abs(th - H) > 1:
                continue
            # nearest-sample the record grid into tw x th, aligned to content
            yi = np.clip((np.arange(th) * (r["H"] / th) + 0.5).astype(int), 0, r["H"] - 1)
            xi = np.clip((np.arange(tw) * (r["W"] / tw) + 0.5).astype(int), 0, r["W"] - 1)
            g = np.array([[r["grid"][yy][xx] for xx in xi] for yy in yi], dtype=int)
            rgb = np.zeros((th, tw, 3), dtype=int)
            for yy in range(th):
                for xx in range(tw):
                    v = g[yy, xx]
                    rgb[yy, xx] = PAL[v] if v >= 0 else (0, 0, 0)
            op = g >= 0
            n = int(cmask.sum())
            exact = int(((np.abs(rgb - crop).max(axis=2) <= 2) & cmask & op).sum())
            results.append((exact / max(n, 1), r["k"], s, tw, th, exact, n,
                            int(op.sum())))
    results.sort(reverse=True)
    for frac, k, s, tw, th, exact, n, opq in results[:12]:
        print(f"  rec{k:2d} s={s:.2f} -> {tw}x{th}: exact-RGB match "
              f"{exact}/{n} chromatic px = {frac*100:.1f}%  (record opaque {opq})")
    if not results:
        print("  no size-matched candidate in 0.20..0.60 for a "
              f"{W}x{H} blob: every ladder step rounds elsewhere")
        print("  ladder x 0.25:", [(r['k'], r['W'], round(r['W']*0.25)) for r in recs if r['ok']][:12])


main()
