#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYS2FOCAL-1 (2) — IS THE VENDOR'S PITCH 30 deg OR atan(1/3) = 18.4349 deg?

scripts/tSYS2FOCAL1_win.py measured the window block's float lattice in real
saves: the five floats at [win+0x4e56..0x4e6a] are

    0.948683  -0.316228  -0.0   0.316228  0.948683

= (3,1)/sqrt(10) — a rotation by atan(1/3) = 18.4349488 deg, byte-identical to
the COB record's same-relative-offset floats (tSYS2FOCAL1_cob.py, all 14
copies). The port's background gauge assumes the camera is tilted 30 deg below
the galactic plane (kTanTh = tan 30 everywhere in sysview.cpp, and F16's
principal row Hc = H + f*tan30). If the vendor's own camera record carries a
18.4349 deg tilt, the port's pitch is wrong too — and the two hypotheses
(30 deg, f = 766.73) vs (18.4349 deg, f = 726.2952) make DIFFERENT PREDICTIONS
for where the grid's horizon row is, which the t338 capture measured: the
spine-fan vanishing row y = -26.1 (docs/re/_wip_tSYSSCR2.md F6, "the plane
horizon and the spine VP coincide at the principal row").

Horizon-row predictions (row = Hc = H + f*tan(pitch), F16's own form):
    f = 766.7293 (B*s0),  pitch 30 deg      -> Hc = 438.17
    f = 726.2952 (vendor), pitch 18.4349 deg -> Hc =  33.22
    f = 726.2952 (vendor), pitch 30 deg      -> Hc = 414.83
    f = 664.0     (F9's own 30-deg gauge), pitch 30 deg -> Hc = 378.9
The measured vanishing row is -26.1 +- ~2 px (F6) and the fitted horizon
H = -4.50 (F9, 27/27 ladder rows exact).

This script decides from the SAVE, not the fit: a 3x3 float rotation matrix
lives at [win+0x4e7a] (the leas at 0x1cb23/0x1cd66/0x1cf02/0x1d1b5/0x1d2d1 all
target +0x4e7a), and the camera LOOK vector is written at +0x4f02/+0x4f06/
+0x4f0a (0x1cd17/0x1cd25/0x1cd33, negated from the eye vector). The look
vector's elevation gives the camera pitch directly.
"""
import math
import struct
import sys
import zipfile

DS = 0x242000
SIG_OFF = 0x48518
CAP_OFF = 0x1D2E
NAME_OFF = 0x20
FOCAL_OFF = 0x4E6E
ROT_OFF = 0x4E56       # the 5-float block measured in the save
MAT_OFF = 0x4E7A       # 3x3 float matrix (lea sites)
LOOK_OFF = 0x4F02      # negated eye vector (0x1cd17/25/33)
ZOOM_OFF = 0x4F16


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, DS + SIG_OFF + h) ==
                (639, 479, 640, 480) and
                mem[DS + 0x48528 + h:DS + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def load_sav(path):
    with zipfile.ZipFile(path) as z:
        return z.read("Memory")


def f32(mem, off):
    return struct.unpack_from("<f", mem, off)[0]


def main(paths):
    print("prediction table (row = H + f*tan(pitch), H = -4.50 fit / -26.1 "
          "measured vanishing row):")
    for f, name in ((15831.7 * 0.04843, "port B*s0"),
                    (229 / math.tan(math.radians(17.5)), "vendor focal")):
        for p, pn in ((30.0, "30deg"), (math.degrees(math.atan(1/3)), "atan(1/3)")):
            print("  f=%9.4f (%s) pitch=%8.4f (%s) -> f*tan = %7.2f"
                  % (f, name, p, pn, f * math.tan(math.radians(p))))
    print()
    for path in paths:
        mem = load_sav(path)
        h = find_H(mem)
        base = None
        i = mem.find(b"BatModeWnd")
        while i >= 0:
            cand = i - NAME_OFF
            if struct.unpack_from("<I", mem, cand + CAP_OFF)[0] == 0x80:
                base = cand
                break
            i = mem.find(b"BatModeWnd", i + 1)
        if base is None or h is None:
            print("%s: window not found" % path)
            continue
        print("== %s" % path)
        rot = [f32(mem, base + ROT_OFF + 4 * k) for k in range(5)]
        print("   [win+0x4e56..6a] floats: %s" % ["%.6f" % v for v in rot])
        print("   atan2(0.316228, 0.948683) = %.6f deg  (atan(1/3) = %.6f)"
              % (math.degrees(math.atan2(rot[3], rot[4])),
                 math.degrees(math.atan(1 / 3))))
        mat = [f32(mem, base + MAT_OFF + 4 * k) for k in range(9)]
        print("   [win+0x4e7a] 3x3 matrix (row-major guess):")
        for r in range(3):
            print("      %s" % ["%9.6f" % v for v in mat[r * 3:r * 3 + 3]])
        look = [f32(mem, base + LOOK_OFF + 4 * k) for k in range(3)]
        print("   [win+0x4f02] look vector: %s" % ["%.6f" % v for v in look])
        n = math.sqrt(sum(v * v for v in look))
        if n > 0:
            print("      |look| = %.6f  elevation = %.4f deg"
                  % (n, math.degrees(math.asin(max(-1, min(1, look[2] / n))))))
        print("   [win+0x4f16] zoom f32 = %.4f" % f32(mem, base + ZOOM_OFF))
        print("   [win+0x4f1a] clamp    = %.4f" % f32(mem, base + ZOOM_OFF + 4))
        print("   [win+0x4e6e] focal    = %.7f" % f32(mem, base + FOCAL_OFF))
        # the 0x1cc62 site: +0x4ee2 = focal * ds:0x83075 ; read both
        print("   [win+0x4ee2] = %.7f   [win+0x4ee6] = %.7f   ratio %.6f"
              % (f32(mem, base + 0x4EE2), f32(mem, base + 0x4EE6),
                 f32(mem, base + 0x4EE2) / f32(mem, base + FOCAL_OFF)
                 if f32(mem, base + FOCAL_OFF) else 0.0))


if __name__ == "__main__":
    args = sys.argv[1:] or ["work/r1/playcap/save/41.sav",
                            "work/r1/playcap-20261014-214407/save/41.sav"]
    main(args)
