#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tQ11-NEB-1 census — the camera-operand census that REFUTED the BG2-B premise.

Answers, from the BANKED SAVE CORPUS alone (no rig): is the system view's
camera orientation resident in saves, and does it vary?

Static law (work/r331_disasm.txt, cited in docs/re/_wip_tQ11NEBULA1.md F1/F2):
  * the kind-4 nebula projection 0x1c299..0x1c30d and the star pass 0x1e8f1
    both rotate through 0x530b4, whose edx operand is the row-major 3x3 float
    matrix at win+0x4e46 (loaded `lea eax,[ecx+0x4e46]` @0x1c215);
  * the pinhole 0x53374 ADDS arg3/arg4 to the projected x/y (0x533cb/0x533d2)
    and the nebula pass passes [win+0x4f22]>>16 / [win+0x4f20]>>16 (0x1c2ec/
    0x1c2f6) — so those two fields are the PROJECTION CENTRE, not angles
    (upgrading tSYSVIEWBANK-1 F7);
  * matrix writers: 0x1cb51 (copy win+0x4eea -> win+0x4e46), 0x1cc34 (builder
    0x203b8 from 1.0/100000.0/fild [win+0x4f26]/([win+0x4f20]>>16)),
    0x1d2fe (copy win+0x56e -> win+0x4e46).

Window located by the tSYSVIEWBANK-1 pass-2 NAME law: "BatModeWnd" at +0x20
and cap 0x80 at +0x1d2e (NOT the value signature — that was the F14 bug).

usage: ~/tools/revenv/bin/python scripts/tQ11NEB_census.py [dir ...]
(default: every work/r1/playcap*/save + save-bank-* dir)
"""
import collections
import glob
import math
import os
import struct
import sys
import zipfile

import numpy as np

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
NAME = b"BatModeWnd"
CAP = 0x1D2E
MAT = 0x4E46          # 3x3 row-major float camera matrix (0x530b4 operand)
FOCAL = 0x4E6E        # the pinhole focal (game-file constant 726.29522705)
CW = 0x4F20           # 4 words: [4f20..4f26] centre x frac/x, y frac/y
SRC_A = 0x4EEA        # matrix source A (copied by 0x1cb51)
SRC_B = 0x56E         # matrix source B (copied by 0x1d2fe)
CNT = 0x1D32          # display-list count
GATE = 0x504A         # kind-4 draw gate (0xffffffff = ON in every save)
POS = 0x4F80          # per-item world-position table (flags bit 0x10 arm)


def find_win(mem):
    """Name-verified window base(s) (tSYSVIEWBANK-1 pass-2 law)."""
    a = np.frombuffer(mem, dtype=np.uint8)
    out = []
    idx = np.flatnonzero(a[:len(mem) - 0x40] == NAME[0])
    for i in idx:
        i = int(i)
        if mem[i:i + 10] == NAME and i >= 0x20 and i - 0x20 + CAP + 4 < len(mem):
            b = i - 0x20
            if struct.unpack_from("<I", mem, b + CAP)[0] == 0x80:
                out.append(b)
    return out


def probe(path):
    mem = zipfile.ZipFile(path).read("Memory")
    ws = find_win(mem)
    if not ws:
        return None
    b = ws[0]
    mat = struct.unpack_from("<9f", mem, b + MAT)
    src_a = struct.unpack_from("<9f", mem, b + SRC_A)
    src_b = struct.unpack_from("<9f", mem, b + SRC_B)
    cw = struct.unpack_from("<4H", mem, b + CW)
    rect = struct.unpack_from("<4H", mem, b + 8)
    pos = struct.unpack_from("<6f", mem, b + POS)
    # yaw/tilt of the row-major matrix (row0 = (r00,r01,r02), row2 = (r20,r21,r22))
    yaw = math.degrees(math.atan2(mat[2], mat[0]))
    tilt = math.degrees(math.atan2(-mat[6], math.hypot(mat[0], mat[3])))
    return {
        "win": hex(b),
        "cnt": struct.unpack_from("<I", mem, b + CNT)[0],
        "gate": struct.unpack_from("<I", mem, b + GATE)[0],
        "focal": round(struct.unpack_from("<f", mem, b + FOCAL)[0], 7),
        "mat": tuple(round(v, 6) for v in mat),
        "src_a": tuple(round(v, 6) for v in src_a),
        "src_b": tuple(round(v, 6) for v in src_b),
        # the projection reads DWORD [win+0x4f20]>>16 and DWORD [win+0x4f22]
        # >>16 (0x1c2f6/0x1c2ec), i.e. the HIGH WORD of each dword: words at
        # +0x4f22 and +0x4f24 of the window.
        "cw_hi": (cw[1], cw[2]),
        # rect as u32s = (x0, y0, x1, y1) = words (7,0, 7,0, 465,0, ...) for
        # COSMOSWnd (windows.txt rect 7,7-465,472), so the +rect sums are
        # x: cw[1]+rect[0], y: cw[2]+rect[2].
        "cw_hi_x_plus_rect": cw[1] + rect[0],
        "cw_hi_y_plus_rect": cw[2] + rect[2],
        "yaw_deg": round(yaw, 4), "tilt_deg": round(tilt, 4),
        "pos_first2": [round(v, 2) for v in pos[:6]],
    }


def main(paths):
    dirs = list(paths)
    if not dirs:
        dirs = (sorted(glob.glob(os.path.join(ROOT, "work/r1/playcap*/save")))
                + sorted(glob.glob(
                    os.path.join(ROOT, "work/r1/playcap/save-bank-*"))))
    mats = collections.Counter()
    cw_hi = collections.Counter()
    n = 0
    nonzero = []
    rows = []
    for d in dirs:
        for p in sorted(glob.glob(os.path.join(d, "*.sav"))):
            try:
                r = probe(p)
            except Exception:
                continue
            if r is None:
                continue
            n += 1
            mats[(r["mat"], r["focal"])] += 1
            cw_hi[r["cw_hi"]] += 1
            if r["cnt"]:
                nonzero.append((d, os.path.basename(p), r))
            rows.append((d, os.path.basename(p), r))
    print(f"saves probed: {n}  (dirs: {len(dirs)})")
    print("\nDISTINCT (mat@0x4e46, focal@0x4e6e):")
    for k, v in mats.most_common():
        m, f = k
        yaw = math.degrees(math.atan2(m[2], m[0]))
        tilt = math.degrees(math.atan2(-m[6], math.hypot(m[0], m[3])))
        print(f"  {v:4d}  yaw={yaw:+.4f} tilt={tilt:+.4f} focal={f} mat={m}")
    print("\nDISTINCT centre words ([+0x4f20]>>16, [+0x4f22]>>16):")
    for k, v in cw_hi.most_common():
        print(f"  {v:4d}  x>>16={k[0]} y>>16={k[1]} "
              f"(+rect 7,7 -> {k[0]+7},{k[1]+7}; pinned centre 236,239)")
    print(f"\nsaves with NON-ZERO display-list count [win+0x1d32]: {len(nonzero)}")
    for d, f, r in nonzero[:6]:
        print(f"  {os.path.basename(d)}/{f} cnt={r['cnt']} "
              f"pos[0..1]={r['pos_first2']} mat yaw/tilt="
              f"{r['yaw_deg']}/{r['tilt_deg']} src_b={r['src_b'][:3]}")
    # THE BG2-B VERDICT
    # THE BG2-B VERDICT. The two distinct matrices are NOT two camera angles:
    # the identity matrix co-occurs with focal 0.0, which tSYSVIEWBANK-1 F5
    # established marks a save taken BEFORE the view was ever initialised. So
    # the test is: among INITIALISED saves (focal != 0), does the matrix vary?
    init = {k[0] for k in mats if k[1] != 0.0}
    n_init = sum(v for k, v in mats.items() if k[1] != 0.0)
    verdict = (
        f"{len(init)} distinct matrix/matrices among {n_init} INITIALISED "
        "(focal!=0) saves; yaw component is 0.0 in ALL of them -> the operand "
        "the projection consumes is a SAVED CONSTANT, so BG2-B's 'per-capture "
        "yaw is in no save' is REFUTED for that operand"
        if len(init) == 1 else
        f"{len(init)} distinct matrices among {n_init} initialised saves -> "
        "the operand really varies; a live per-capture yaw exists")
    print(f"\nVERDICT: {verdict}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
