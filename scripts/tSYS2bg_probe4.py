#!/usr/bin/env python3
"""tSYS2-BG probe 4 (D43 item 6): FIND THE LIVE BatModeWnd WINDOW STRUCT IN A
STATE-16 SAVE AND READ THE BACKGROUND PASS'S CAMERA CONSTANTS.

The background pass fn 0x1e698 reads ONLY these window fields (F1/F8):
  +0x4e6e f32 PINHOLE FOCAL handed to 0x53374 (no writer image-wide -> it is
          a construction/init constant; the zoom handler 0x1ce68 only CLAMPS
          wnd+0x4f16 between [0x4e6e] and [0x4f1a])
  +0x4f16 f32 camera-to-plane distance (THE ZOOM SCALAR -- NOT read by the bg pass)
  +0x4f1a f32 zoom clamp high bound (sprite-size term 0x1c5a3)
  +0x4f20 u32 fixed-point screen CENTRE x (sar 16 at the 0x53374 call)
  +0x4f22 u32 fixed-point screen CENTRE y
  +0x4f26 i32 = 35 (0x23) set at init 0x1cbb5 -- the grid-radius seed
  +0x4f2e byte  (the 0x5e940 clear/fill colour arg, frame painter 0x1d878)
  +0x4f2f dword hold-state (tSYS2-ROTATE F2)
  +0x503a dword TOGGRID toggle (init 0xffffffff @0x1ad76)
  +0x5046 dword (toggle gate for the 0x3542 layer; init 0xffffffff @0x1ad8c)
  +0x4e46..0x4e66 the 3x3 camera matrix the bg pass rotates by (0x530b4)

SIGNATURE SEARCH: the init block 0x1ad76/0x1ad8c/0x1cbb5 writes
  +0x503a = 0xffffffff, +0x5046 = 0xffffffff, +0x4f26 = 35.
Scan the whole save image for a base b with all three, then dump the fields.
BatModeWnd runtime address in the t338 session = 0xfdc924 (ships.md S: member
0xfdc924, table 0x2478e8) -- reported alongside for cross-check.
"""
import os, sys, struct, zipfile, re, glob

RUN = "work/r1/dbg-t338-20261107-224027"
saves = sorted(glob.glob(os.path.join(RUN, "save", "*.sav")))
print("saves:", len(saves))

def f32(mem, p):
    try:
        return struct.unpack_from("<f", mem, p)[0]
    except Exception:
        return None

found = 0
for path in saves:
    try:
        mem = zipfile.ZipFile(path).read("Memory")
    except Exception as e:
        print(f"{os.path.basename(path)}: {e}")
        continue
    hits = []
    # scan dword-aligned for +0x503a == -1 and +0x5046 == -1 and +0x4f26 == 35
    pat = re.compile(re.escape(struct.pack("<II", 0xFFFFFFFF, 0xFFFFFFFF)))
    for m in pat.finditer(mem):
        p = m.start()
        b = p - 0x503a
        if b < 0:
            continue
        try:
            if struct.unpack_from("<I", mem, b + 0x4f26)[0] != 35:
                continue
        except Exception:
            continue
        hits.append(b)
    if not hits:
        continue
    print(f"\n== {os.path.basename(path)}: {len(hits)} signature hit(s) "
          f"at bases {[hex(h) for h in hits[:8]]}")
    for b in hits[:4]:
        print(f"  base {hex(b)} (BatModeWnd runtime 0xfdc924 -> delta "
              f"{hex(b - 0xfdc924) if b >= 0xfdc924 else 'n/a'})")
        for off, name, kind in [
            (0x4e6e, "FOCAL (0x53374 scale)", "f"),
            (0x4f16, "cam-to-plane ZOOM", "f"),
            (0x4f1a, "zoom clamp hi", "f"),
            (0x4f1e, "0x1cbe9 init f32", "f"),
            (0x4f20, "screen centre (u32/f32)", "x"),
            (0x4f22, "screen centre y", "x"),
            (0x4f26, "grid seed (=35)", "i"),
            (0x4f2a, "grid radius R", "f"),
            (0x4f2e, "clear colour byte", "b"),
            (0x4f2f, "hold state", "i"),
            (0x1d22, "plane offset", "f"),
            (0x503a, "TOGGRID", "i"),
            (0x5046, "toggle gate", "i"),
        ]:
            raw = mem[b + off:b + off + 4]
            if len(raw) < 4:
                continue
            u = struct.unpack("<I", raw)[0]
            f = struct.unpack("<f", raw)[0]
            if kind == "b":
                print(f"     +0x{off:04x} byte={raw[0]} u32={u}")
            elif kind == "x":
                print(f"     +0x{off:04x} u32={u} (sar16={u >> 16}) f32={f:.4f}")
            else:
                print(f"     +0x{off:04x} u32={u:#x} f32={f:.6g}")
        # camera matrix 0x4e46..0x4e66 (nine f32, read window of 0x530b4)
        m = struct.unpack_from("<9f", mem, b + 0x4e46)
        print("     cam matrix 0x4e46..0x4e66:", [round(v, 6) for v in m])
        found += 1
print(f"\ntotal candidate window structs: {found}")
