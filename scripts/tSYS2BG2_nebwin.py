#!/usr/bin/env python3
"""tSYS2-BG2 F13: FIND THE SYSTEM-VIEW WINDOW BLOCK IN A LIVE SAVE, then read
the vendor's own kind-4 (nebula) items and the CAMERA OPERANDS the nebula
projection uses.

Why this is the decisive probe: the nebula projection (work/r331_disasm.txt
0x1c299..0x1c350) feeds the table triple RAW into 0x530b4 (camera rotation)
then 0x53374 with the focal [win+0x4e6e] and the yaw/elev pair
[win+0x4f22]/[win+0x4f20]. Seam BG-2 says that focal has NO writer in the
image, so it can only ever be measured from a LIVE SAVE. The same block also
holds the projected screen coords the vendor wrote itself.

Window-block signature (offsets are all from the disassembly of the item
producer/updater whose base register is the window object `ecx`/`ebp`):
    +0x1d2e  u32  item-array CAPACITY  (0x1cfd2 allocates 0x80 items)
    +0x1d32  u32  item COUNT           (0x1c1c5, incremented per emitted item)
    +0x1d36        item array base, stride 0x35, kind byte at +0
    +0x504a  u32  nebula DRAW toggle, init 0xffffffff at 0x1ad9b, only written
                  by the saved-window-options loader 0x1ef52
    +0x4e6e  f32  THE FOCAL passed to 0x53374 (seam BG-2, no writer in image)
    +0x4f20  i32  yaw   (used as sar 0x10 => 16.16 fixed)
    +0x4f22  i32  elev  (also sar 0x10)
    +0x1d1e  3xf32 current-star xyz, SUBTRACTED on the object path (0x1c43d)
               and NOT on the kind-4 path — the nebula is world-origin anchored.
"""
import glob
import os
import struct
import sys
import zipfile

import numpy as np

DS = 0x242000
SIG_OFF = 0x48518
TABLE_DS = 0x4348d
COUNT_DS = 0x43502
NEB_STRIDE = 13
ITEM_STRIDE = 0x35
ITEMS_OFF = 0x1d36
CAP_OFF = 0x1d2e
CNT_OFF = 0x1d32
FOCAL_OFF = 0x4e6e
YAW_OFF = 0x4f20
ELEV_OFF = 0x4f22
CURSTAR_OFF = 0x1d1e
NEBTOG_OFF = 0x504a


def find_H(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, DS + SIG_OFF + h) ==
                (639, 479, 640, 480) and
                mem[DS + 0x48528 + h:DS + 0x48528 + h + 4] == b"DATA"):
            return h
    return None


def neb_table(mem, b):
    n = struct.unpack_from("<H", mem, b + COUNT_DS)[0]
    out = []
    for i in range(min(n, 64)):
        r = mem[b + TABLE_DS + i * NEB_STRIDE: b + TABLE_DS + i * NEB_STRIDE + 13]
        if len(r) < 13:
            break
        x, y, z = struct.unpack("<3f", r[1:13])
        out.append((r[0], x, y, z))
    return n, out


def neb_slots(mem, b):
    slots = set()
    for sid in range(220):
        off = b + 0x9f10c + 0x7d0 + sid * 0x32
        nm = mem[off:off + 32].split(b"\0")[0].decode("cp437", "replace")
        if "nebulae" in nm.lower():
            slots.add(sid)
    return slots


def find_windows(mem):
    """Vectorised signature scan: capacity 0x80 at +0x1d2e AND nebula toggle
    0xffffffff at +0x504a AND count in 0..0x80 at +0x1d32."""
    a = np.frombuffer(mem, dtype=np.uint8)
    n = len(a)
    lim = n - NEBTOG_OFF - 4

    def u32(off):
        m = np.frombuffer(mem, dtype="<u4", offset=off,
                          count=(n - off) // 4)
        return m

    cap = u32(CAP_OFF)
    cnt = u32(CNT_OFF)
    tog = u32(NEBTOG_OFF)
    m = min(len(cap), len(cnt), len(tog), lim)
    cand = np.flatnonzero((cap[:m] == 0x80) & (cnt[:m] <= 0x80) &
                          (tog[:m] == 0xFFFFFFFF))
    return cand[:400], m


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
    found = 0
    for p in savs:
        try:
            mem = zipfile.ZipFile(p).read("Memory")
        except Exception as e:
            print(f"  SKIP {os.path.basename(p)} ({e})")
            continue
        H = find_H(mem)
        if H is None:
            continue
        b = DS + H
        n, recs = neb_table(mem, b)
        slots = neb_slots(mem, b)
        cand, m = find_windows(mem)
        print(f"\n{os.path.basename(p)} mem={len(mem)/1e6:.1f}MB H=0x{H:x} "
              f"neb count={n} neb slots={sorted(slots)} "
              f"window-candidates={len(cand)}")
        for c in cand[:6]:
            # ADDRESSING BUG FIXED 2026-12-11 (tSYSVIEWBANK-1). `cand` indexes a
            # u32 VIEW whose element i sits at BYTE offset CAP_OFF + 4*i, so the
            # window base is 4*i. This line used to read `int(c) - CAP_OFF`, off
            # by CAP_OFF + 3*i, which read an unrelated site and made F14 report
            # its single candidate as "count 0 with focal 0.0" -> the WRONG
            # conclusion that the window object was not resident. With the
            # corrected base the block IS resident, at ds 0xd9a89c, magic
            # 0x12345678, class-name string "BatModeWnd" at +0x20, and
            # [win+0x4e6e] focal = 726.2952270507812 (a game/ascend02.cob
            # constant, 14 copies). See docs/re/_wip_tSYSVIEWBANK1.md F1/F5.
            base = 4 * int(c)
            cnt = struct.unpack_from("<I", mem, base + CNT_OFF)[0]
            focal = struct.unpack_from("<f", mem, base + FOCAL_OFF)[0]
            yaw = struct.unpack_from("<i", mem, base + YAW_OFF)[0]
            elev = struct.unpack_from("<i", mem, base + ELEV_OFF)[0]
            cs = struct.unpack_from("<3f", mem, base + CURSTAR_OFF)
            print(f"  WINDOW linear 0x{base:x} (ds 0x{base - b:x}) count={cnt} "
                  f"focal[+0x4e6e]={focal!r} yaw[+0x4f20]={yaw} "
                  f"(16.16={yaw / 65536.0!r}) elev[+0x4f22]={elev} "
                  f"(16.16={elev / 65536.0!r}) curstar[+0x1d1e]="
                  f"{tuple(round(v, 2) for v in cs)}")
            if cnt and slots:
                for i in range(min(cnt, 200)):
                    q = base + ITEMS_OFF + i * ITEM_STRIDE
                    kind = mem[q]
                    if kind != 4:
                        continue
                    rec = mem[q + 7]
                    slot = struct.unpack_from("<H", mem, q + 5)[0]
                    scale = struct.unpack_from("<I", mem, q + 0xf)[0]
                    x25 = struct.unpack_from("<i", mem, q + 0x25)[0]
                    x27 = struct.unpack_from("<i", mem, q + 0x27)[0]
                    y29 = struct.unpack_from("<i", mem, q + 0x29)[0]
                    vis = struct.unpack_from("<I", mem, q + 0x23)[0]
                    tb = recs[rec] if rec < len(recs) else None
                    print(f"    kind4 i={i} rec={rec} slot={slot} "
                          f"scale=0x{scale:x} vis={vis} "
                          f"[+0x25]={x25} [+0x27]={x27} [+0x29]={y29} "
                          f">>16: x={x27 >> 16} y={y29 >> 16} "
                          f"table={tb}")
                found += 1
        if found:
            return 0
    print("\nNO window block with the signature found: the system-view window "
          "object is not resident in these saves (or the signature needs "
          "widening). Named residue.")
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:] or
                  ["/home/hrethric/projects/ascendancy/work/r1/playcap/save"]))
