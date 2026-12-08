#!/usr/bin/env python3
"""tSYS2PA-SCALE: the system-view FIELD sprite scale, measured.

Why this exists: F5 (_wip_tSYS2PLANETART.md) cites the updater instruction
  scale16 = clamp(round(16384.0 * zoom / z), [0x4a2]?, 131072.0)
with the FLOOR taken as the 32768.0 immediate at 0x1c5f7 (0.5). But the
witness 79_crell_after.png shows Crell II -- record 5*7+4 = 39, whose CONTENT
bbox is 95x95 (tA1 bbox-diff law, shp.cpp:165) -- as a 23x23 blob. 23/95 =
0.242, BELOW a 0.5 floor. Either the floor is not 0.5 or the scale is not what
F5 says. This script measures scale directly, two ways:

 (A) PER-BODY: the vendor's scale is 1/z (F5). The port's own measured camera
     law (sysview.h F9: y = H + zs*B/(DC+Y), H=-4.50, B=15831.7, DC=48.60)
     inverts to (DC+Y) = zs*B/(y_foot - H). So if scale = K/(DC+Y) then
     size_px * (y_foot - H) = K' IS CONSTANT across bodies in one frame.
     y_foot = the row where the body's pal144 (211,255,8) stalk MEETS the
     plane (tSYS2-SUN F1: stalks hang from the body straight down to the plane
     point). Measure both per body and test the product for constancy.
 (B) THE SELECTION BOX: renderer 0x1a799..0x1a843 draws the selected item's
     box with the record bbox half-extents TIMES scale_float, so the box size
     gives the scale of the SELECTED body independently of the camera.
"""
import sys, os, struct
import numpy as np
from collections import deque
from PIL import Image

REPO = "/home/hrethric/projects/ascendancy"
SHP = os.path.join(REPO, "extracted/ascend01/data/planets.shp")
H_CAM, B_CAM, DC_CAM = -4.50, 15831.7, 48.60


def shp_records(path):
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
        out.append((L, T, R - L + 1, B - T + 1))   # left, top, W, H (tA1 law)
    return out


def blobs(a, region, minpx=40):
    """Opaque blobs (non-black, non-stalk-green, non-grey) in region."""
    x0, y0, x1, y1 = region
    sub = a[y0:y1 + 1, x0:x1 + 1]
    mx = sub.max(axis=2)
    black = mx <= 8
    stalk = (sub[:, :, 0] > 180) & (sub[:, :, 1] > 200) & (sub[:, :, 2] < 90)
    grey = (np.abs(sub[:, :, 0] - sub[:, :, 1]) <= 6) & \
           (np.abs(sub[:, :, 1] - sub[:, :, 2]) <= 6)
    mask = ~(black | stalk | grey)
    lab = np.zeros(mask.shape, int)
    res = []
    for i in range(mask.shape[0]):
        for j in range(mask.shape[1]):
            if not mask[i, j] or lab[i, j]:
                continue
            q = deque([(i, j)]); lab[i, j] = 1; px = []
            while q:
                y, x = q.popleft(); px.append((y, x))
                for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1),
                               (1, -1), (-1, 1), (-1, -1)):
                    ny, nx = y + dy, x + dx
                    if 0 <= ny < mask.shape[0] and 0 <= nx < mask.shape[1] \
                       and mask[ny, nx] and not lab[ny, nx]:
                        lab[ny, nx] = 1; q.append((ny, nx))
            if len(px) < minpx:
                continue
            ys = [p[0] for p in px]; xs = [p[1] for p in px]
            res.append(dict(px=len(px), x0=min(xs) + x0, x1=max(xs) + x0,
                            y0=min(ys) + y0, y1=max(ys) + y0))
    return res


def stalk_foot(a, b, xcol_lo, xcol_hi, ymax):
    """Rows below the blob where pal144 stalk px exist in the blob's column
    band; return the LAST such row (the plane foot)."""
    rows = []
    for y in range(b["y1"] + 1, min(ymax, a.shape[0])):
        seg = a[y, xcol_lo:xcol_hi + 1]
        m = (seg[:, 0] > 180) & (seg[:, 1] > 200) & (seg[:, 2] < 90)
        if m.any():
            rows.append(y)
    if not rows:
        return None, 0
    # contiguous run from the top (a stalk, not a distant lane)
    run = [rows[0]]
    for y in rows[1:]:
        if y == run[-1] + 1:
            run.append(y)
        else:
            break
    return run[-1], len(run)


def main(path):
    recs = shp_records(SHP)
    ladder = sorted({(w, h) for (L, T, w, h) in recs})
    print("planets.shp content-size ladder (tA1 bbox-diff):", ladder)
    a = np.asarray(Image.open(path).convert("RGB")).astype(int)
    print("\nwitness", os.path.basename(path), a.shape[1], "x", a.shape[0])
    reg = (8, 7, 465, 472)
    bs = [b for b in blobs(a, reg) if b["px"] >= 40]
    bs.sort(key=lambda b: -(b["x1"] - b["x0"]))
    print(f"\n(A) per-body scale test: size_px * (y_foot - H) should be CONSTANT")
    print("    blob bbox            px   stalk_foot  runlen  (y_foot-H)  K'")
    for b in bs:
        w = b["x1"] - b["x0"] + 1
        h = b["y1"] - b["y0"] + 1
        cx = (b["x0"] + b["x1"]) // 2
        foot, runlen = stalk_foot(a, b, b["x0"], b["x1"], 472)
        if foot is None:
            foot, runlen = stalk_foot(a, b, cx - 3, cx + 3, 472)
        if foot:
            k = w * (foot - H_CAM)
            print(f"    ({b['x0']},{b['y0']})-({b['x1']},{b['y1']}) {w}x{h} "
                  f"{b['px']:5d}  {foot:5d}     {runlen:4d}  "
                  f"{foot - H_CAM:8.1f}  {k:8.0f}")
        else:
            print(f"    ({b['x0']},{b['y0']})-({b['x1']},{b['y1']}) {w}x{h} "
                  f"{b['px']:5d}  no stalk")
    print("\n    scale implied per blob = size / content_size for each ladder "
          "step, using the stalk-foot depth:")
    for b in bs:
        w = b["x1"] - b["x0"] + 1
        cx = (b["x0"] + b["x1"]) // 2
        foot, _ = stalk_foot(a, b, b["x0"], b["x1"], 472)
        if foot is None:
            foot, _ = stalk_foot(a, b, cx - 3, cx + 3, 472)
        if not foot:
            continue
        depth = B_CAM / (foot - H_CAM)          # DC+Y cells
        ratios = [(w / cw, cw) for (cw, ch) in ladder]
        near = min(ratios, key=lambda t: abs(t[0] - 0.25))
        print(f"    blob {w}px foot y{foot} depth(DC+Y)={depth:7.2f} cells  "
              f"size/95={w/95:.3f} size/71={w/71:.3f} size/52={w/52:.3f} "
              f"size/38={w/38:.3f} size/24={w/24:.3f}")
    print("\n(B) selection-box scale (selected body only)")
    sub = a[7:473, 8:466]
    wht = (sub[:, :, 0] >= 240) & (sub[:, :, 1] >= 240) & (sub[:, :, 2] >= 240)
    lab = np.zeros(wht.shape, int)
    for i in range(wht.shape[0]):
        for j in range(wht.shape[1]):
            if not wht[i, j] or lab[i, j]:
                continue
            q = deque([(i, j)]); lab[i, j] = 1; px = []
            while q:
                y, x = q.popleft(); px.append((y, x))
                for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1),
                               (1, -1), (-1, 1), (-1, -1)):
                    ny, nx = y + dy, x + dx
                    if 0 <= ny < wht.shape[0] and 0 <= nx < wht.shape[1] \
                       and wht[ny, nx] and not lab[ny, nx]:
                        lab[ny, nx] = 1; q.append((ny, nx))
            if len(px) < 30:
                continue
            ys = [p[0] for p in px]; xs = [p[1] for p in px]
            w = max(xs) - min(xs) + 1; h = max(ys) - min(ys) + 1
            fill = len(px) / (w * h)
            print(f"    near-white comp bbox ({min(xs)+8},{min(ys)+7})-"
                  f"({max(xs)+8},{max(ys)+7}) {w}x{h} px={len(px)} "
                  f"fill={fill:.2f} ({'HOLLOW(box)' if fill < 0.5 else 'solid'})")


main(sys.argv[1] if len(sys.argv) > 1 else
     os.path.join(REPO, "work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png"))
