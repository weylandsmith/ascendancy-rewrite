#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2LANES-2 WITNESS 4: WHICH sprite library paints the disc at a lane
dropline's top end in the t338 capture — FOOTPRINT match (shape), which is
robust to any palette remap the vendor blit applies.

Context. scripts/tSYS2LANES2_witness2.py measured, at probe5's solved streak
top (141,170), a DISC of lanes-family palette pixels spanning x 126..153
(28 px) x y ~144..172 (29 px) whose BOTTOM EDGE is the first visible pal144
dropline row. lanes.shp recs 1..3 are 118x119 content (bbox (-59,-59,58,59),
exact-span walk) so at the field scale 0.25 (tSYS2PLANETART F5/F12) they are
29.5x29.75 px — the measured size. Exact-RGB template matching (witness3)
fails, so test the SHAPE instead.

Competing hypothesis (D44 item 7 says the background should show "pictures of
galaxies, nebulae"): the disc is a kind-4 DECOR item, whose producer 0x1d745
uses batfx table index 3 = data\nebulae.shp. Both libraries are matched here so
the answer discriminates.

Score = footprint agreement: +1 where the sprite's painted mask agrees with
"not background", -1 where it disagrees, normalised by painted count.
"""
import struct
import sys

import numpy as np
from PIL import Image

RUN = "work/r1/dbg-t338-20261107-224027"
IMG = RUN + "/10_state16_screen.png"
LIBS = ["extracted/ascend01/data/lanes.shp",
        "extracted/ascend01/data/nebulae.shp"]
STREAKS = [((145, 265), (141, 170)), ((393, 278), (397, 219))]


def load_lib(path):
    d = open(path, "rb").read()
    assert d[:4] == b"1.10"
    n, tsz = struct.unpack_from("<II", d, 4)
    starts = [0x10 + tsz]
    for k in range(1, n):
        starts.append(struct.unpack_from("<Q", d, 0x10 + 8 * (k - 1))[0])
    starts.append(len(d))
    out = []
    for k in range(n):
        s, e = starts[k], starts[k + 1]
        if k == 0:
            W, H = struct.unpack_from("<II", d, s)
            hs = 8
        else:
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
        if not (ok and rows):
            continue
        arr = np.full((len(rows), max(len(r) for r in rows)), -1, np.int16)
        for y, r in enumerate(rows):
            arr[y, :len(r)] = [-1 if v is None else v for v in r]
        out.append((k, int(W), int(H), arr, ok and p == e))
    return out


def scaled_mask(arr, sc):
    H, W = arr.shape
    dh, dw = int(round(H * sc)), int(round(W * sc))
    ys = np.minimum((np.arange(dh) + 0.5) / sc, H - 1).astype(int)
    xs = np.minimum((np.arange(dw) + 0.5) / sc, W - 1).astype(int)
    return arr[np.ix_(ys, xs)] >= 0


def main():
    scr = np.array(Image.open(IMG).convert("RGB"), dtype=np.int16)
    Himg, Wimg, _ = scr.shape
    bg = scr.sum(axis=2) < 60          # the field background is near-black
    for path in LIBS:
        recs = load_lib(path)
        print(f"\n### {path.split('/')[-1]}: {len(recs)} decodable records")
        for (k, W, H, arr, exact) in recs:
            best = None
            for s16 in range(3, 10):
                sc = s16 / 16.0
                mask = scaled_mask(arr, sc)
                dh, dw = mask.shape
                if dw < 10 or dw > 90:
                    continue
                for (foot, top) in STREAKS:
                    for cy in range(top[1] - 26, top[1] + 12):
                        y0 = cy - dh // 2
                        if y0 < 0 or y0 + dh > Himg:
                            continue
                        for cx in range(top[0] - 18, top[0] + 19):
                            x0 = cx - dw // 2
                            if x0 < 0 or x0 + dw > Wimg:
                                continue
                            win = mask ^ bg[y0:y0 + dh, x0:x0 + dw]
                            agree = mask.sum() - win.sum()
                            score = agree / mask.sum()
                            if best is None or score > best[0]:
                                best = (score, sc, cx, cy, dw, dh,
                                        int(mask.sum()), (foot, top))
            if best and best[0] > 0.7:
                (score, sc, cx, cy, dw, dh, ntp, st) = best
                print(f"  rec{k} ({W}x{H}) FOOTPRINT {score:.3f} at scale {sc:.3f}"
                      f" centre ({cx},{cy}) size {dw}x{dh}"
                      f" painted {ntp} px  streak top {st[1]}"
                      f" offset ({cx-st[1][0]:+d},{cy-st[1][1]:+d})")
            else:
                print(f"  rec{k} ({W}x{H}) best footprint "
                      f"{best[0]:.3f} (below 0.70) — no match")
    return 0


if __name__ == "__main__":
    sys.exit(main())
