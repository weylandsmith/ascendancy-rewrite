#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9-RSHOVERETA-Q12 line reader: read a TEXT LINE out of a screenshot by
greedy vendor-glyph decoding (no OCR, no vision).

Method: build the ink mask (green text), segment it into horizontal ink bands,
and for each band decode left-to-right: at each x pick the printable glyph
whose vendor template (fnt.md law: advance == glyph width, 0xFF = bg) has the
fewest mismatches over its own width, then advance by that width. Exact vendor
glyphs at scale 1 mean a correct line decodes with ~zero mismatches, so the
mismatch count per char is the confidence, not a heuristic score.

CALIBRATION (required before any witness is believed): --selftest decodes the
refcap header band of docs/assets/refcap/original-species-research.png, which
glyphfit measured as bigfont 'Minions Knowledge' cov=1.000 strays=0 at
(191,55). The decoder must print that string with mean mismatch 0.00.

usage:
  ~/tools/revenv/bin/python scripts/tP9RSHOVERETA_readline.py --selftest
  ~/tools/revenv/bin/python scripts/tP9RSHOVERETA_readline.py --img shot.png \
      [--rect x0,y0,x1,y1] [--face big|sm] [--scale 1] [--min-ink 6]
"""
import argparse
import struct
import sys

import numpy as np
from PIL import Image

FNT = {"big": "extracted/ascend01/data/bigfont.fnt",
       "sm": "extracted/ascend01/data/smfont.fnt"}
PRINTABLE = [chr(c) for c in range(32, 127)]


def load_face(path):
    d = open(path, "rb").read()
    magic, n, h, _ = struct.unpack_from("<4I", d, 0)
    assert magic == 0x2E31 and n == 128, path
    offs = struct.unpack_from("<128I", d, 16)
    W, PX = [], []
    for i in range(n):
        w = struct.unpack_from("<I", d, offs[i])[0]
        W.append(int(w))
        PX.append(d[offs[i] + 4: offs[i] + 4 + w * h])
    return W, h, PX


def glyph_masks(face, scale=1):
    W, h, PX = face
    out = {}
    for c in PRINTABLE:
        ci = ord(c)
        w = max(1, W[ci])
        m = np.zeros((h * scale, w * scale), dtype=bool)
        px = PX[ci]
        if W[ci]:
            for y in range(h):
                for x in range(w):
                    if px[y * w + x] != 0xFF:
                        if scale == 1:
                            m[y, x] = True
                        else:
                            m[y * scale:(y + 1) * scale,
                              x * scale:(x + 1) * scale] = True
        if c == " ":
            out[c] = m                      # zero-ink space is a real glyph
        elif m.any():
            out[c] = m
    return out


def ink_mask(path, color="green"):
    a = np.asarray(Image.open(path).convert("RGB")).astype(int)
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    if color == "green":
        return (g >= 80) & (g > r + 40) & (g > b + 30)
    if color == "white":
        return (r >= 180) & (g >= 180) & (b >= 180)
    return (a.sum(axis=2) > 300) & ((a.max(axis=2) - a.min(axis=2)) < 90)


def bands(mask, min_ink=6):
    """Group ink rows into text lines: contiguous rows with ink, gaps >= 2
    rows split a line (vendor faces have descenders that touch)."""
    rows = np.nonzero(mask.any(axis=1))[0]
    if len(rows) == 0:
        return []
    out, start, prev = [], rows[0], rows[0]
    for r in rows[1:]:
        if r - prev > 1:
            out.append((start, prev + 1))
            start = r
        prev = r
    out.append((start, prev + 1))
    return [(y0, y1) for y0, y1 in out
            if int(mask[y0:y1].sum()) >= min_ink]


def decode_band(mask, y0, y1, glyphs, hface, x0=None, x1=None, pad=1):
    """Decode one ink band by DP tiling: columns [left,right) are partitioned
    into consecutive glyph windows, each scored by symmetric difference
    against the vendor template (slid vertically over the band). Exact tiling
    means a true vendor line scores ~0 and no tiny-glyph impostor can pack
    into a wide glyph's ink (the greedy failure mode this replaces).
    The band may be shorter than the face (no descenders), hence the dy slide."""
    lo = x0 if x0 is not None else 0
    hi = x1 if x1 is not None else mask.shape[1]
    sub = mask[y0:y1]
    xs = np.nonzero(sub[:, lo:hi].any(axis=0))[0]
    if len(xs) == 0:
        return "", 0.0
    left = max(lo, lo + int(xs[0]) - 2)   # vendor glyphs have blank LEADING
    right = lo + int(xs[-1]) + 1          # columns; start 2 early
    bh = y1 - y0
    dys = list(range(max(0, -(hface - bh)), hface - bh + 1))
    INF = float("inf")
    n = right - left
    dp = [INF] * (n + 1)
    bk = [None] * (n + 1)
    dp[0] = 0
    for i in range(n):
        if dp[i] == INF:
            continue
        # blank column: a zero-cost width-1 skip (word gap; the advance==width
        # law means REAL glyphs tile with no gaps, so a blank column between
        # glyphs is a word space by construction)
        if not mask[y0:y1, left + i].any():
            if dp[i] < dp[i + 1]:
                dp[i + 1] = dp[i]
                bk[i + 1] = (" ", 1)
        for c, gm in glyphs.items():
            w = gm.shape[1]
            if i + w > n:
                continue
            bestg = INF
            for dy in dys:
                wy0 = max(0, -dy)
                wy1 = min(bh, hface - dy)
                win = mask[y0 + wy0:y0 + wy1, left + i:left + i + w]
                gsub = gm[dy + wy0:dy + wy1]
                if win.shape[1] < w:
                    continue
                inter = int((gsub & win).sum())
                score = int(gsub.sum()) + int(win.sum()) - 2 * inter
                if score < bestg:
                    bestg = score
            if bestg < INF and dp[i] + bestg < dp[i + w]:
                dp[i + w] = dp[i] + bestg
                bk[i + w] = (c, w)
    # backtrack
    out = []
    i = n
    while i > 0 and bk[i] is not None:
        c, w = bk[i]
        out.append(c)
        i -= w
    out.reverse()
    s = "".join(out)
    # blank-column skips are word gaps (advance==width law): collapse runs
    import re
    s = re.sub(r" {2,}", " ", s)
    return s, dp[n] / max(1, len(out)) if out else 0.0


def read(path, rect, face_name, scale, color, min_ink):
    mask = ink_mask(path, color)
    x0, y0, x1, y1 = rect
    m = mask[y0:y1, x0:x1]
    glyphs = glyph_masks(load_face(FNT[face_name]), scale)
    hface = next(iter(glyphs.values())).shape[0]
    res = []
    for (a, b) in bands(m, min_ink):
        s, mm = decode_band(mask, y0 + a, y0 + b, glyphs, hface, x0, x1)
        res.append((y0 + a, y0 + b, s, mm))
    return res


def selftest():
    p = "docs/assets/refcap/original-species-research.png"
    for face in ("big", "sm"):
        print(f"--- face {face} ---")
        for (a, b, s, mm) in read(p, (40, 40, 640, 100), face, 1, "green", 6):
            print(f"  band y{a}..{b} mismatch/char={mm:.2f}  {s!r}")
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--img")
    ap.add_argument("--rect", default="0,0,640,480")
    ap.add_argument("--face", default="big")
    ap.add_argument("--scale", type=int, default=1)
    ap.add_argument("--color", default="green")
    ap.add_argument("--min-ink", type=int, default=6)
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    if not a.img:
        print("harness: --img required")
        return 2
    rect = tuple(int(v) for v in a.rect.split(","))
    for (yy0, yy1, s, mm) in read(a.img, rect, a.face, a.scale, a.color,
                                  a.min_ink):
        print(f"y{yy0}..{yy1} mismatch/char={mm:.2f}  {s!r}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
