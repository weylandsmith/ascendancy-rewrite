#!/usr/bin/env python3
"""t631-SYSARTFLICKER: read the VENDOR's system-view zoom scalars out of the
banked BatModeWnd window object, so the port's zoom clamp is a MEASURED pair of
bounds instead of an invented constant.

WHY: the port advances the system-view zoom as `zs *= 1/factor` with NO bound
(ui.cpp:7180), while the vendor's zoom handler 0x1ce68 clamps it
(work/r331_disasm.txt 0x1ced2..0x1cef6):

    0x1cec2  fld  DWORD [ebx+0x4f16]      ; zoom
    0x1cec8  fmul DWORD [esp+0x4]         ; *= (1 + edx*0.01*speed)
    0x1cecc  fst  DWORD [ebx+0x4f16]      ; store the new zoom
    0x1ced2  fcomp DWORD [ebx+0x4e6e]     ; zoom vs LOWER BOUND
    0x1cedb  jae  0x1cee5                 ;   >= lower -> keep
    0x1cedd  mov  eax, [ebx+0x4e6e]       ;   else clamp UP to the lower bound
    0x1cee5  fld  DWORD [ebx+0x4f16]
    0x1ceeb  fcomp DWORD [ebx+0x4f1a]     ; zoom vs UPPER BOUND
    0x1cef4  jbe  0x1cf02                 ;   <= upper -> keep
    0x1cef6  mov  eax, [ebx+0x4f1a]       ;   else clamp DOWN to the upper bound
    0x1cefc  mov  [ebx+0x4f16], eax

So the clamp pair is [win+0x4e6e] (lower) and [win+0x4f1a] (upper). 0x4e6e is
the value the projector 0x53374 takes as its focal and which
docs/re/_wip_tSYS2BG2.md F8 measured at 726.2952270507812 in every readable
save; docs/re/_wip_tSYS2BG.md F8 already states the handler "clamps between
[wnd+0x4e6e] and [wnd+0x4f1a]". This script MEASURES BOTH values (and the live
zoom) across the save bank so the port clamp is cited numbers, not a guess.

Window-block addressing is the tSYSVIEWBANK-1-CORRECTED form (docs/re/
_wip_tSYSVIEWBANK1.md F1/F5, scripts/tSYS2BG2_nebwin.py:124 note): the scan
indexes a u32 VIEW, so the window base is 4*i, NOT 4*i - CAP_OFF.
"""
import glob
import os
import struct
import sys
import zipfile

import numpy as np

DS = 0x242000
SIG_OFF = 0x48518
CAP_OFF = 0x1d2e
CNT_OFF = 0x1d32
NEBTOG_OFF = 0x504a
ZOOM_OFF = 0x4f16      # the zoom scalar handler 0x1ce68 clamps
FLOOR_OFF = 0x4e6e     # lower clamp == the 0x53374 focal
CEIL_OFF = 0x4f1a      # upper clamp
MAGIC_OFF = 0x0        # 0x12345678 window magic (tSYSVIEWBANK1 F1)
NAME_OFF = 0x20        # class-name string pointer slot


def f32(mem, base, off):
    return struct.unpack_from("<f", mem, base + off)[0]


def main(paths):
    savs = []
    for p in paths:
        if os.path.isdir(p):
            savs += sorted(glob.glob(os.path.join(p, "*.sav")))
        else:
            savs.append(p)
    if not savs:
        print("harness-error: no saves")
        return 2
    rows = []
    for p in savs:
        try:
            mem = zipfile.ZipFile(p).read("Memory")
        except Exception as e:  # noqa: BLE001
            print(f"  SKIP {os.path.basename(p)} ({e})")
            continue
        # data-segment slide H, same signature as tSYS2BG2_nebwin.find_H
        H = None
        for h in range(0, 0x2000):
            if (struct.unpack_from("<4I", mem, DS + SIG_OFF + h) ==
                    (639, 479, 640, 480) and
                    mem[DS + 0x48528 + h:DS + 0x48528 + h + 4] == b"DATA"):
                H = h
                break
        if H is None:
            continue
        b = DS + H
        a = np.frombuffer(mem, dtype=np.uint8)
        n = len(a)
        lim = n - NEBTOG_OFF - 4

        def u32(off):
            return np.frombuffer(mem, dtype="<u4", offset=off,
                                 count=(n - off) // 4)
        cap, cnt, tog = u32(CAP_OFF), u32(CNT_OFF), u32(NEBTOG_OFF)
        m = min(len(cap), len(cnt), len(tog), lim)
        cand = np.flatnonzero((cap[:m] == 0x80) & (cnt[:m] <= 0x80) &
                              (tog[:m] == 0xFFFFFFFF))
        for c in cand:
            base = 4 * int(c)                     # CORRECTED base (F5)
            if base + NEBTOG_OFF + 4 > n:
                continue
            magic = struct.unpack_from("<I", mem, base + MAGIC_OFF)[0]
            zoom = f32(mem, base, ZOOM_OFF)
            floor_ = f32(mem, base, FLOOR_OFF)
            ceil_ = f32(mem, base, CEIL_OFF)
            rows.append((os.path.basename(p), base, magic, zoom, floor_, ceil_))
    if not rows:
        print("NO WINDOW BLOCK RESIDENT in any save")
        return 1
    print(f"{'save':<16} {'base':>10} {'magic':>12} {'zoom 4f16':>12} "
          f"{'floor 4e6e':>12} {'ceil 4f1a':>12}")
    for r in rows[:40]:
        print(f"{r[0]:<16} {r[1]:>10} {r[2]:>#12x} {r[3]:>12.6f} "
              f"{r[4]:>12.6f} {r[5]:>12.6f}")
    zs = [r[3] for r in rows]
    fl = [r[4] for r in rows]
    cl = [r[5] for r in rows]
    print(f"\nN={len(rows)}  zoom distinct={sorted(set(round(v,6) for v in zs))[:8]}")
    print(f"floor distinct={sorted(set(round(v,6) for v in fl))[:8]}")
    print(f"ceil  distinct={sorted(set(round(v,6) for v in cl))[:8]}")
    # the ratio the port needs: ceil/floor = the total zoom range the vendor
    # allows about the focal
    if fl and cl:
        print(f"ceil/floor = {cl[0]/fl[0]:.6f}   zoom/floor = {zs[0]/fl[0]:.6f}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:] or ["work/r1/playcap/save"]))
