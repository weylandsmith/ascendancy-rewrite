#!/usr/bin/env python3
"""tP10-FONTS port-side pixel witness (2026-12-25).

Law (docs/re/_wip_tP10FONTS.md F6/F10/F12): the popup family draws the BIG
face — vendor witness bands are 10-11 ink rows (bigfont h=11, caps 0..9),
NOT smfont's 7-row caps (max band any sm string reaches = 8, e.g. "No
Project"). This script measures the PORT's own square-popup capture:

  1. ink-row band heights of the popup title (white), body line (dim kDim
     green — the mask must be dim-aware or the body is invisible), and the
     button labels (white);
  2. .fnt TEMPLATE FIT of the title string in each face over the title band:
     bigfont must win (the same IoU method that scored 1.000/0.000 on the
     t728 vendor composite).

Exit 0 = the port draws bigface at the witnessed popup sites.
Usage: tP10FONTS_portmeasure.py <port-capture.png>   (640x480 native)
"""
import struct
import sys

import numpy as np
from PIL import Image

ROOT = __file__.split("/scripts/")[0]


def load_fnt(p):
    d = open(p, "rb").read()
    magic, N, H, c = struct.unpack("<4I", d[:16])
    offs = struct.unpack("<%dI" % N, d[16 : 16 + 4 * N])
    gs = []
    for i in range(N):
        w = struct.unpack("<I", d[offs[i] : offs[i] + 4])[0]
        gs.append((w, d[offs[i] + 4 : offs[i] + 4 + w * H]))
    return H, gs


def render(gs, H, s):
    tot = sum(gs[ord(ch)][0] for ch in s)
    m = np.zeros((H, tot), bool)
    x = 0
    for ch in s:
        w, b = gs[ord(ch)]
        for yy in range(H):
            for xx in range(w):
                if b[yy * w + xx] != 0xFF:
                    m[yy, x + xx] = True
        x += w
    return m


def bands(mask, y0, y1, x0, x1):
    sub = mask[y0:y1, x0:x1]
    cnt = sub.sum(axis=1)
    rows = [y0 + i for i, c in enumerate(cnt) if c > 2]
    groups = []
    for y in rows:
        if groups and y - groups[-1][1] <= 2:
            groups[-1][1] = y
        else:
            groups.append([y, y])
    return [(g[0], g[1], g[1] - g[0] + 1) for g in groups]


def fit(mask, gs, H, s, y0, x0, x1):
    m = mask[y0:y0 + H, x0:x1]
    r = render(gs, H, s)
    best = 0.0
    for off in range(0, max(1, m.shape[1] - r.shape[1] + 1)):
        inter = (m[:, off : off + r.shape[1]] & r).sum()
        union = (m[:, off : off + r.shape[1]] | r).sum()
        best = max(best, inter / union if union else 0.0)
    return best


def main():
    path = sys.argv[1]
    a = np.asarray(Image.open(path).convert("RGB")).astype(int)
    if a.shape[:2] != (480, 640):
        print(f"FAIL: capture is {a.shape[:2]}, expected 640x480 native")
        return 1
    bright = a.sum(axis=2) > 600           # white ink (title, buttons)
    # Dim body ink: kDim green-ish text on the (12,12,16) popup ground —
    # NOT bright, NOT background: distance to ground > 60, sum < 600.
    d = np.abs(a - np.array([12, 12, 16])).sum(axis=2)
    dim = (d > 60) & (a.sum(axis=2) <= 600)
    smH, sm = load_fnt(ROOT + "/extracted/ascend01/data/smfont.fnt")
    bgH, bg = load_fnt(ROOT + "/extracted/ascend01/data/bigfont.fnt")

    # Popup interior census (popup content rect ~ x 150..490; the square
    # popup is the same window family for every panel, tPF-2d/tPF5-A).
    title = bands(bright, 120, 180, 170, 470)
    body = bands(dim, 178, 335, 170, 470)
    btn = bands(bright, 337, 368, 160, 479)
    print("title bands:", title)
    print("body  bands:", body)
    print("button bands:", btn)

    fails = 0
    def tallest(groups):
        return max((h for _, _, h in groups), default=0)

    for name, groups in (("title", title), ("body", body), ("button", btn)):
        h = tallest(groups)
        ok = h >= 10  # bigface caps 10 (11 with descender); sm max 8
        print(f"{'PASS' if ok else 'FAIL'} {name} ink band height {h} "
              f"(bigface >= 10; smfont caps cap at 8)")
        fails += 0 if ok else 1

    # Template fit: the PLRES popup title is "Research" (indpopups.cpp
    # nameWord). Fit both faces over the title band at the measured top.
    if title:
        y0 = title[0][0]
        big = fit(bright, bg, bgH, "Research", y0, 170, 470)
        small = fit(bright, sm, smH, "Research", y0, 170, 470)
        ok = big >= 0.9 and big > small
        print(f"{'PASS' if ok else 'FAIL'} title 'Research' template fit: "
              f"big IoU {big:.3f} vs sm IoU {small:.3f}")
        fails += 0 if ok else 1
    else:
        print("FAIL: no title ink band (popup not open?)")
        fails += 1

    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
