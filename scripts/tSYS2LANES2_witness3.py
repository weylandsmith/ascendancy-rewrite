#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2LANES-2 WITNESS 3: TEMPLATE-MATCH lanes.shp records 0..3 against the
disc the t338 witness paints at each lane dropline's top end.

Why this is the decisive test: the witness map (scripts/tSYS2LANES2_witness2.py)
shows a DISC ~31x29 px whose BOTTOM EDGE is the first visible pal144 dropline
row — exactly what the renderer order predicts (line first at 0x1a525..0x1a572,
shape second at 0x1a6d8, the shape centred on the projected stub = the line's
top end). lanes.shp recs 1..3 are 118x119 content (bbox (-59,-59,58,59)) so at
the witnessed field scale 0.25 (tSYS2PLANETART F5/F12: scale16 =
round(16384*zoom/z) = 0.25 at the default camera) they are 29.5x29.75 px — the
measured size. rec0 is the k==0 header class, 58x58 -> 14.5 px.

Match law: EXACT palette-index match, compared as RGB against extracted
game.pal with the (v<<2)|(v>>4) scale (the scale probe3 measured exact
307200/307200 on this capture family). A record pixel that is transparent (RLE
skip) contributes nothing — the vendor blit leaves the destination untouched.
Score = exact hits / compared painted pixels, slid over a window around the
probe5-solved streak top.
"""
import struct
import sys

import numpy as np
from PIL import Image

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = RUN + "/10_state16_screen.png"
SHP = "extracted/ascend01/data/lanes.shp"
PAL = "extracted/ascend01/data/game.pal"
# probe5 solved streaks (docs/re/_wip_tSYS2LANES.md F15): foot -> top.
STREAKS = [((145, 265), (141, 170)), ((393, 278), (397, 219))]


def load_lib(path):
    d = open(path, "rb").read()
    assert d[:4] == b"1.10"
    n, tsz = struct.unpack_from("<II", d, 4)
    starts = [0x10 + tsz]
    for k in range(1, n):
        starts.append(struct.unpack_from("<Q", d, 0x10 + 8 * (k - 1))[0])
    starts.append(len(d))
    recs = []
    for k in range(n):
        s, e = starts[k], starts[k + 1]
        if k == 0:
            W, H = struct.unpack_from("<II", d, s)
            hs, bb = 8, (0, 0, int(W) - 1, int(H) - 1)
        else:
            # tA1 F2 dims law: CONTENT dims = bbox difference at rec+8 (the
            # u16 pair at rec+0 is the CANVAS, the u32 pair at rec+0x10 the
            # R/B corner). tSYS2LANES2_lanesshp.py proves bbox-diff is the
            # reading whose row-RLE walk consumes the directory span EXACTLY
            # (11151/11151, 9149/9149, 9951/9951) while the canvas pair
            # overruns.
            bb = struct.unpack_from("<iiii", d, s + 8)
            W, H = bb[2] - bb[0] + 1, bb[3] - bb[1] + 1
            hs = 0x18
        p, rows, ok = s + hs, [], True
        for _ in range(H):
            row = []
            while True:
                if p >= e:
                    ok = False
                    break
                c = d[p]
                p += 1
                if c == 0:
                    break
                if c == 1:
                    ln = d[p]
                    p += 1
                    row.extend([None] * ln)
                    continue
                if c & 1:
                    ln = c >> 1
                    row.extend(d[p:p + ln])
                    p += ln
                    continue
                v = d[p]
                p += 1
                row.extend([v] * (c >> 1))
            if not ok:
                break
            rows.append(row)
        exact = ok and p == e
        if rows and exact:
            arr = np.full((len(rows), max(len(r) for r in rows)), -1, np.int16)
            for y, r in enumerate(rows):
                arr[y, :len(r)] = [-1 if v is None else v for v in r]
            recs.append((k, int(W), int(H), bb, arr, True))
        else:
            recs.append((k, int(W), int(H), bb, None, False))
    return recs


def scaled(arr, W, H, sc):
    dw, dh = int(round(W * sc)), int(round(H * sc))
    ys = np.minimum((np.arange(dh) + 0.5) / sc, H - 1).astype(int)
    xs = np.minimum((np.arange(dw) + 0.5) / sc, W - 1).astype(int)
    return arr[np.ix_(ys, xs)]


def main():
    scr = np.array(Image.open(IMG).convert("RGB"), dtype=np.int16)
    raw = open(PAL, "rb").read()
    pal = np.array([(r << 2 | (r >> 4), g << 2 | (g >> 4), b << 2 | (b >> 4))
                    for r, g, b in zip(raw[0::3], raw[1::3], raw[2::3])],
                   dtype=np.int16)
    Himg, Wimg, _ = scr.shape
    recs = load_lib(SHP)
    print("lanes.shp records:",
          [(k, f"{w}x{h}", "exact-span" if e else "no-exact-span")
           for k, w, h, bb, a, e in recs])
    for (foot, top) in STREAKS:
        print(f"\n=== streak top {top} (foot {foot}) ===")
        best = []
        for (k, W, H, bb, arr, exact) in recs:
            if arr is None:
                continue
            for s16 in (3, 4, 5, 6, 7, 8):
                sc = s16 / 16.0
                sm = scaled(arr, W, H, sc)
                dh, dw = sm.shape
                if dw < 8:
                    continue
                smrgb = pal[np.clip(sm, 0, 255)]
                m = sm >= 0
                tot = int(m.sum())
                if tot < 100:
                    continue
                for cy in range(top[1] - 24, top[1] + 10):
                    y0 = cy - dh // 2
                    if y0 < 0 or y0 + dh > Himg:
                        continue
                    for cx in range(top[0] - 16, top[0] + 17):
                        x0 = cx - dw // 2
                        if x0 < 0 or x0 + dw > Wimg:
                            continue
                        win = scr[y0:y0 + dh, x0:x0 + dw]
                        eq = (np.abs(win - smrgb).sum(axis=2) == 0) & m
                        hit = int(eq.sum())
                        r = hit / tot
                        if r > 0.45:
                            best.append((r, k, sc, cx, cy, dw, dh, tot))
        best.sort(key=lambda t: (-t[0], t[1], t[2]))
        if not best:
            print("  NO template/scale/position above 45% exact-palette match.")
            print("  Honest negative: the sprite arm exists in the disasm but a")
            print("  lanes.shp record did NOT paint at this dropline top in the")
            print("  t338 capture — so either the frame/scale model or the")
            print("  'sprite sits at the stub' placement is wrong for this frame.")
            continue
        for r, k, sc, cx, cy, dw, dh, tot in best[:10]:
            print(f"  {r*100:5.1f}%  rec{k} scale {sc:.3f} centre ({cx},{cy}) "
                  f"{dw}x{dh} over {tot} painted px")
        r, k, sc, cx, cy, dw, dh, tot = best[0]
        print(f"  BEST: rec{k} scale {sc:.3f} centre ({cx},{cy}) size "
              f"{dw}x{dh}; probe5 solved stub ({top[0]},{top[1]}) offset "
              f"({cx-top[0]:+d},{cy-top[1]:+d}) px")
    return 0


if __name__ == "__main__":
    sys.exit(main())
