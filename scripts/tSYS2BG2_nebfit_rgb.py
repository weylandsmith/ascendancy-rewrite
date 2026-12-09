#!/usr/bin/env python3
"""tSYS2-BG2 F11: DOES nebulae.shp RENDER THE PAINTED BACKGROUND PICTURES?

The vendor kind-4 path (docs/re/_wip_tSYS2BG2.md F2/F4/F5) blits
nebulae.shp[record] at the projected table position with scale 0x10000 = 1:1
pixels, flags 0. The placement TABLE is measured but the capture's camera yaw
is not, so POSITION cannot be predicted; IDENTITY and SCALE can, by fitting.

This script fits in RGB (not palette-index) space: the t338 PNG's palette is
not game.pal exactly (12.3% of its px have no exact game.pal match — the
capture is a PNG re-encode of the DOS palette, so exact-index matching is the
wrong discriminator; see the index-space run in this file's sibling notes).

For each decoded record, slide its WRITTEN-pixel mask over the BatModeWnd
field and score
    mad   = mean |record RGB - capture RGB| over written px
    near  = #written px within tol (default 24 per channel)
A true placement must have `near` ~= written px (occluders - planets, lanes,
grid, text - are drawn AFTER the nebulae per F6, so a few occluded px are
expected to miss; the ranking's SEPARATION from the runner-up is the
discriminator).

Usage: tSYS2BG2_nebfit_rgb.py [png ...] [--tol 24] [--step 2]
"""
import struct
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
from tSYS2BG2_nebfit import decode_record, load_pal  # noqa: E402

SHP = "/home/hrethric/projects/ascendancy/extracted/ascend01/data/nebulae.shp"
PAL = "/home/hrethric/projects/ascendancy/extracted/ascend01/data/game.pal"
# BatModeWnd field (windows.txt verbatim, as used across tSYS2-*).
FIELD = (1, 7, 466, 473)


def main(pngs, tol=24, step=2):
    im = Image.open(pngs[0]).convert("RGB")
    img = np.asarray(im).astype(np.int16)
    x0, y0, x1, y1 = FIELD
    field = img[y0:y1 + 1, x0:x1 + 1]
    fh, fw, _ = field.shape
    pal = load_pal(PAL).astype(np.int16)

    raw = open(SHP, "rb").read()
    N = struct.unpack_from("<I", raw, 4)[0]
    tsz = struct.unpack_from("<I", raw, 8)[0]
    starts = [0x10 + tsz] + [struct.unpack_from("<Q", raw, 0x10 + 8 * k)[0]
                             for k in range(N - 1)]
    print(f"capture {pngs[0]} field {FIELD} tol {tol} step {step}")
    results = []
    for k in range(N):
        d = decode_record(raw, k, starts)
        if d is None:
            print(f"  rec {k}: DECODE FAIL")
            continue
        wr, buf = d["wr"], d["buf"]
        rgb = pal[buf]                          # rows x stride x 3
        rows, W = wr.shape
        wm = wr.astype(np.float32)
        tot = int(wr.sum())
        best = None
        second = None
        for ay in range(0, fh - rows + 1, step):
            for ax in range(0, fw - W + 1, step):
                win = field[ay:ay + rows, ax:ax + W]
                err = np.abs(win - rgb).max(axis=2)      # per-px max channel
                near = float(((err <= tol) & wr).sum())
                mad = float((err * wr).sum() / max(1, tot))
                key = (-near, mad)
                if best is None or key < best[0]:
                    second = best
                    best = (key, near, mad, ay, ax)
        if best is None:
            continue
        _, near, mad, ay, ax = best
        s2 = second[1] if second else 0.0
        results.append((near / tot, mad, k, ay + y0, ax + x0, tot,
                        d["W"], d["H"], s2 / tot))
        print(f"  rec {k} {d['W']}x{d['H']} written {tot}: near {near:.0f} "
              f"({100*near/tot:.1f}%) mad {mad:.1f} at top-left "
              f"({ax+x0},{ay+y0}); runner-up near {100*s2/tot:.1f}%")
    results.sort(reverse=True)
    print("\nRANKING by near-fraction (record identity candidate):")
    for cov, mad, k, ty, tx, tot, W, Hh, second in results:
        print(f"  rec {k} {W}x{Hh}: near {100*cov:.1f}% mad {mad:.1f} "
              f"top-left ({tx},{ty}) [runner-up {100*second:.1f}%]")


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    tol = 24
    step = 2
    for a in sys.argv[1:]:
        if a.startswith("--tol="):
            tol = int(a.split("=")[1])
        if a.startswith("--step="):
            step = int(a.split("=")[1])
    main(args or [
        "/home/hrethric/projects/ascendancy/work/r1/dbg-t338-20261107-224027/"
        "10_state16_screen.png"], tol=tol, step=step)
