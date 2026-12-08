#!/usr/bin/env python3
"""tSYS2PA-FIT: does a planets.shp record at scale ~0.25 reproduce the witness
field sphere? Closes the F8 pixel-fit negative, which used a CHROMA mask (175
of ~360 opaque px) and scales >= 0.45 only.

Witness: work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png, the
Crell II body at chromatic bbox (279,205)-(302,227) = 24x23 px. Its record is
39 = 5*7+4 (tSYS2-DETAIL save-RAM cross-check: Crell 5*7+4=39), content 95x95
under the tA1 bbox-diff dims law.

Method: for every record and every scale in [0.18,0.34], nearest-resample the
record content to (tw,th), slide over a +-4 px window around the witness bbox,
score EXACT-RGB agreement over the pixels where the RESAMPLED record is opaque
(the F8 caveat: the vendor blit skips transparent source px, so witness px under
transparent source px are background and must not be scored either way).
"""
import os, struct
import numpy as np
from PIL import Image

REPO = "/home/hrethric/projects/ascendancy"
SHP = os.path.join(REPO, "extracted/ascend01/data/planets.shp")
IMG = os.path.join(REPO, "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png")

PAL = np.zeros((256, 3), dtype=int)
_d = open(os.path.join(REPO, "extracted/ascend01/data/game.pal"), "rb").read()
for i in range(256):
    r, g, b = _d[3 * i], _d[3 * i + 1], _d[3 * i + 2]
    PAL[i] = ((r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4))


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
        g = np.full((h, w), -1, dtype=np.int16)
        p = s_off
        ok = True
        for row in range(h):
            x = 0
            while True:
                if p >= len(d):
                    ok = False
                    break
                c = d[p]; p += 1
                if c == 0:
                    break
                if c == 1:
                    x += d[p]; p += 1
                elif c & 1:
                    cnt = c >> 1
                    for i in range(cnt):
                        if 0 <= x < w:
                            g[row, x] = d[p + i]
                        x += 1
                    p += cnt
                else:
                    cnt = c >> 1
                    v = d[p]; p += 1
                    for i in range(cnt):
                        if 0 <= x < w:
                            g[row, x] = v
                        x += 1
            if not ok:
                break
        out.append(dict(k=k, L=L, T=T, W=w, H=h, g=g, ok=ok))
    return out


def resample(rec, tw, th):
    """Nearest resample of the record's CONTENT box to tw x th (index grid)."""
    yi = np.clip((np.arange(th) * (rec["H"] / th) + 0.5).astype(int), 0,
                 rec["H"] - 1)
    xi = np.clip((np.arange(tw) * (rec["W"] / tw) + 0.5).astype(int), 0,
                 rec["W"] - 1)
    return rec["g"][np.ix_(yi, xi)]


def main():
    a = np.asarray(Image.open(IMG).convert("RGB")).astype(int)
    recs = shp_load(SHP)
    print("record geometry (tA1 bbox-diff dims law, shp.cpp:165-183):")
    for k in (0, 4, 20, 24, 39, 44, 50, 54):
        r = recs[k]
        print(f"  rec{k:2d} L={r['L']} T={r['T']} {r['W']}x{r['H']} "
              f"opaque={int((r['g'] >= 0).sum())}")

    # witness crop: generous window so the slide can centre it
    wx0, wy0, wx1, wy1 = 270, 196, 312, 240
    crop = a[wy0:wy1 + 1, wx0:wx1 + 1]
    results = []
    for r in recs:
        if not r["ok"]:
            continue
        for si in range(18, 35):
            s = si / 100.0
            tw, th = round(r["W"] * s), round(r["H"] * s)
            if tw < 8 or th < 8 or tw > crop.shape[1] or th > crop.shape[1]:
                continue
            sub = resample(r, tw, th)
            op = sub >= 0
            if op.sum() < 40:
                continue
            rgb = PAL[np.clip(sub, 0, 255)]
            best = None
            for dy in range(0, crop.shape[0] - th + 1):
                for dx in range(0, crop.shape[1] - tw + 1):
                    win = crop[dy:dy + th, dx:dx + tw]
                    agree = int(((np.abs(win - rgb).max(axis=2) <= 2) & op).sum())
                    near = int(((np.abs(win - rgb).max(axis=2) <= 12) & op).sum())
                    sc = (agree, near)
                    if best is None or sc > best[0]:
                        best = (sc, dx, dy)
            agree, near = best[0]
            results.append((agree / op.sum(), near / op.sum(), r["k"], s,
                            tw, th, int(op.sum()), agree, near,
                            (wx0 + best[1], wy0 + best[2])))
    results.sort(reverse=True)
    print("\nTOP 15 fits (exact-RGB agreement over the resampled record's "
          "OPAQUE pixels):")
    for f, fn, k, s, tw, th, op, agree, near, pos in results[:15]:
        print(f"  rec{k:2d} scale {s:.2f} -> {tw}x{th} @({pos[0]},{pos[1]}) "
              f"exact {agree}/{op} = {f*100:.1f}%  within12 {near}/{op} = "
              f"{fn*100:.1f}%")
    print("\nrec39 specifically (the Crell II record, 5*7+4):")
    for f, fn, k, s, tw, th, op, agree, near, pos in results:
        if k == 39:
            print(f"  scale {s:.2f} -> {tw}x{th} @({pos[0]},{pos[1]}) exact "
                  f"{agree}/{op} = {f*100:.1f}%  within12 {near}/{op} = "
                  f"{fn*100:.1f}%")


main()
