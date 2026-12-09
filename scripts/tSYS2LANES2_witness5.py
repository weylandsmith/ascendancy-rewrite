#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2LANES-2 WITNESS 5b: WHOSE SPRITE is the disc at a lane dropline's top
end — decided by EXACT PALETTE-INDEX provenance.

Why witness5 was void: it read the capture with Image.convert("P"), which
re-quantises with an ADAPTIVE palette, so its "screen indices" had nothing to do
with game.pal. Measured here instead: the capture has 203 distinct RGB colours
and ALL 203 are exactly present in game.pal under the (v<<2)|(v>>4) scale
(L1 distance 0 for all 203), so the capture is a true palettised frame and
index-set provenance is a HARD test: a blit writes indices straight out of its
record, so the disc's index set must be a SUBSET of the record that painted it
(plus the background it leaves showing).

Hypotheses for the disc (~28x29 px at probe5's solved streak top (141,170),
witness2 measured bbox x126..153 y144..172):
  H1 lane marker: batfx idx 2 = lanes.shp (renderer arm 0x1a6d8).
  H2 the FAR SYSTEM'S STAR: batfx idx 1 = suns.shp — the lane's top end IS the
     connected system's star position, so a star sprite there is expected even
     if the lane sprite arm is gated off (WORD[item+5]==0xffff).
  H3 nebula decor: batfx idx 3 = nebulae.shp.
Also reports, for lanes.shp specifically, whether ANY scale in 0.15..0.6 has a
position whose painted pixels are ALL present in the window (necessary
condition for H1) — so a negative is a real exclusion, not a scale miss.
"""
import struct
import sys
from collections import Counter

import numpy as np
from PIL import Image

IMG = "work/r1/dbg-t338-20261107-224027/10_state16_screen.png"
LIBDIR = "extracted/ascend01/data/"
LIBS = ["lanes.shp", "suns.shp", "nebulae.shp", "planets.shp"]
DISCS = [((126, 144), (153, 172))]
TOPS = [(141, 170), (397, 219)]


def load_recs(path):
    d = open(path, "rb").read()
    if d[:4] != b"1.10":
        return []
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
                    row.extend([-1] * ln)
                    continue
                if c & 1:
                    ln = c >> 1
                    row.extend(d[p:p + ln])
                    p += ln
                    continue
                row.extend([d[p]] * (c >> 1))
                p += 1
            if not ok:
                break
            rows.append(row)
        if not (ok and rows and p == e):
            continue
        arr = np.full((len(rows), max(len(r) for r in rows)), -1, np.int16)
        for y, r in enumerate(rows):
            arr[y, :len(r)] = r
        out.append((k, arr))
    return out


def main():
    scr_rgb = np.array(Image.open(IMG).convert("RGB"), dtype=np.int16)
    raw = open(LIBDIR + "game.pal", "rb").read()[:768]
    pal = np.array([(r << 2 | (r >> 4), g << 2 | (g >> 4), b << 2 | (b >> 4))
                    for r, g, b in zip(raw[0::3], raw[1::3], raw[2::3])],
                   dtype=np.int16)
    flat = scr_rgb.reshape(-1, 3)
    dist = np.abs(flat[:, None, :] - pal[None, :, :]).sum(axis=2)
    exact_all = int((dist.min(axis=1) == 0).all())
    sidx = dist.argmin(axis=1).reshape(scr_rgb.shape[:2]).astype(np.int16)
    print(f"capture is an exact palettised frame: {exact_all} (1 = every screen "
          f"colour is exactly a game.pal entry)")

    for (x0, y0), (x1, y1) in DISCS:
        reg = sidx[y0:y1 + 1, x0:x1 + 1]
        cnt = Counter(reg.reshape(-1).tolist())
        bg = [i for i, c in cnt.items() if c >= 20 and int(pal[i].sum()) < 90]
        fg = {i: c for i, c in cnt.items() if i not in bg}
        fgset = set(fg)
        print(f"\n=== disc x{x0}..{x1} y{y0}..{y1}: {len(fgset)} fg indices "
              f"(bg {sorted(bg)}); top fg {sorted(fg.items(), key=lambda t:-t[1])[:10]}")
        for name in LIBS:
            recs = load_recs(LIBDIR + name)
            covering = [k for k, arr in recs if fgset <= set(np.unique(arr[arr >= 0]).tolist())]
            best = sorted(((len(fgset & set(np.unique(a[a >= 0]).tolist())), k)
                           for k, a in recs), reverse=True)[:3]
            print(f"  {name:12s} {len(recs)} recs; FULLY COVERING records: "
                  f"{covering or 'NONE'}; best partials {best}")

    print("\nnecessary-condition scan (H1 lanes.shp at any scale/position):")
    lanes = load_recs(LIBDIR + "lanes.shp")
    Himg, Wimg = sidx.shape
    for (k, arr) in lanes:
        H, W = arr.shape
        bestrow = None
        for s16 in range(3, 11):
            sc = s16 / 16.0
            dh, dw = int(round(H * sc)), int(round(W * sc))
            ys = np.minimum((np.arange(dh) + 0.5) / sc, H - 1).astype(int)
            xs = np.minimum((np.arange(dw) + 0.5) / sc, W - 1).astype(int)
            sm = arr[np.ix_(ys, xs)]
            m = sm >= 0
            if m.sum() < 60:
                continue
            for (tx, ty) in TOPS:
                for cy in range(ty - 26, ty + 12):
                    y0 = cy - dh // 2
                    if y0 < 0 or y0 + dh > Himg:
                        continue
                    for cx in range(tx - 18, tx + 19):
                        x0 = cx - dw // 2
                        if x0 < 0 or x0 + dw > Wimg:
                            continue
                        win = sidx[y0:y0 + dh, x0:x0 + dw]
                        sel = sm[m]
                        hit = int((win[m] == sel).sum())
                        r = hit / len(sel)
                        if bestrow is None or r > bestrow[0]:
                            bestrow = (r, sc, cx, cy, dw, dh, len(sel))
        if bestrow:
            r, sc, cx, cy, dw, dh, ntp = bestrow
            print(f"  lanes.shp rec{k}: best exact-index agreement {r*100:.1f}% "
                  f"(scale {sc:.3f} centre ({cx},{cy}) {dw}x{dh}, {ntp} painted)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
