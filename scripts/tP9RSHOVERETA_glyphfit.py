#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9-RSHOVERETA-MG: read a vendor TEXT BAND out of a screenshot by template
matching the vendor .fnt glyph atlas (docs/re/fnt.md law: u32 magic '1.'|N=128|
HEIGHT|255, offsets[128], per-glyph u32 width + width*HEIGHT bytes, 0xFF bg,
ink 0xF3 for smfont/bigfont; advance == glyph width).

Why: the Q12 witness is a PIXEL reading ("does the pane band read '(37 days)'
or '(No Progress)'?"). Vision is not evidence (tRIG-1 phase B law), so the
band is read by template fit against the vendor faces, at scale 1 or 2 (the
dfsg scaler is 2x for the 1280x960 canvas).

CALIBRATION (built into --selftest): the refcap
docs/assets/refcap/original-species-research.png header reads
'Minions Knowledge' (vision-checked once, 2026-12-22) — a known string at a
known band. The matcher must find it, else the mid-game reading is worthless.

usage:
  ~/tools/revenv/bin/python scripts/tP9RSHOVERETA_glyphfit.py --selftest
  ~/tools/revenv/bin/python scripts/tP9RSHOVERETA_glyphfit.py \
      --img shot.png --rect x0,y0,x1,y1 --cands "(37 days),(No Progress)" \
      [--scale 2] [--color green|white]
Exit 0 = a candidate fit >= --min-cov; 1 = none; 2 = harness error.
"""
import argparse
import struct
import sys

import numpy as np
from PIL import Image

FNT = {"sm": "extracted/ascend01/data/smfont.fnt",
       "big": "extracted/ascend01/data/bigfont.fnt"}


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


def text_mask(face, s, scale=1):
    """Boolean ink mask for string s at integer scale (advance == width)."""
    W, h, PX = face
    cols = sum(max(1, W[ord(c)] if ord(c) < 128 else W[ord(" ")]) for c in s)
    cols = max(1, cols)
    m = np.zeros((h * scale, cols * scale), dtype=bool)
    x = 0
    for c in s:
        ci = ord(c) if ord(c) < 128 else ord(" ")
        w = W[ci]
        px = PX[ci]
        for yy in range(h):
            for xx in range(w):
                if px[yy * w + xx] != 0xFF:
                    if scale == 1:
                        m[yy, x + xx] = True
                    else:
                        m[yy * scale:(yy + 1) * scale,
                          (x + xx) * scale:(x + xx + 1) * scale] = True
        x += max(1, w)
    return m


def ink_mask(img, color):
    a = np.asarray(Image.open(img).convert("RGB")).astype(int)
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    if color == "green":
        m = (g >= 80) & (g > r + 40) & (g > b + 30)
    elif color == "white":
        m = (r >= 180) & (g >= 180) & (b >= 180)
    else:  # any bright ink
        m = (a.sum(axis=2) > 300) & ((a.max(axis=2) - a.min(axis=2)) < 90)
    return m


def fit(mask, tmpl, rect, scale, step=1):
    """Slide tmpl over mask inside rect; return (best_cov, best_strays, x, y)."""
    x0, y0, x1, y1 = rect
    th, tw = tmpl.shape
    best = (-1.0, 10 ** 9, 0, 0)
    tot = int(tmpl.sum())
    if tot == 0:
        return best
    for y in range(y0, max(y0, y1 - th), step):
        for x in range(x0, max(x0, x1 - tw), step):
            win = mask[y:y + th, x:x + tw]
            if win.shape != tmpl.shape:
                continue
            hit = int((tmpl & win).sum())
            cov = hit / tot
            strays = int((~tmpl & win).sum())
            if cov > best[0] + 1e-9 or (abs(cov - best[0]) <= 1e-9
                                        and strays < best[1]):
                best = (cov, strays, x, y)
    return best


def selftest():
    face = load_face(FNT["sm"])
    print(f"smfont h={face[1]} n={len(face[0])}")
    m = ink_mask("docs/assets/refcap/original-species-research.png", "green")
    print("green px in refcap:", int(m.sum()))
    for s in ("Minions Knowledge", "Minions", "Knowledge", "Allows",
              "(No Progress)", "(37 days)"):
        for sc in (1, 2):
            t = text_mask(face, s, sc)
            cov, strays, x, y = fit(m, t, (0, 0, 640, 480), sc, step=1)
            print(f"  sm scale{sc} {s!r:20s} cov={cov:.3f} strays={strays} "
                  f"at ({x},{y})")
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--img")
    ap.add_argument("--rect", default="0,0,640,480")
    ap.add_argument("--cands", default="")
    ap.add_argument("--face", default="sm", choices=["sm", "big"])
    ap.add_argument("--scale", type=int, default=0)  # 0 = try 1 and 2
    ap.add_argument("--color", default="green")
    ap.add_argument("--min-cov", type=float, default=0.85)
    ap.add_argument("--step", type=int, default=1)
    a = ap.parse_args()
    if a.selftest:
        return selftest()
    if not a.img or not a.cands:
        print("harness: --img and --cands required")
        return 2
    face = load_face(FNT[a.face])
    m = ink_mask(a.img, a.color)
    rect = tuple(int(v) for v in a.rect.split(","))
    scales = [a.scale] if a.scale else [1, 2]
    best = None
    for s in a.cands.split(","):
        for sc in scales:
            t = text_mask(face, s, sc)
            cov, strays, x, y = fit(m, t, rect, sc, step=a.step)
            print(f"{s!r:22s} face={a.face} scale={sc} cov={cov:.3f} "
                  f"strays={strays} at=({x},{y})")
            if best is None or cov > best[0]:
                best = (cov, s, sc, x, y)
    if best and best[0] >= a.min_cov:
        print(f"MATCH {best[1]!r} scale={best[2]} cov={best[0]:.3f} "
              f"at=({best[3]},{best[4]})")
        return 0
    print("NO FIT above threshold")
    return 1


if __name__ == "__main__":
    sys.exit(main())
