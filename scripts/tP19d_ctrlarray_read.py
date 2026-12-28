#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP19d step 4: read the RACECONTROLS control-array shapeframe words live.

THE PRODUCER (static, save-runtime code bytes, tNOTATION-1 protocol) is
0x32000..0x32047:

  0x32006  mov  dx, word ptr [0x255b98]        ; race count
  0x3200f  test dx,dx ; jle end
  0x32014  movsx edx, ax                        ; ax = loop index i
  0x32017  imul ebx, edx, 0x1ee                 ; i * 0x1ee
  0x3201d  mov  bl,  byte ptr [ebx + 0x254e18]  ; race row i, byte +2 (colour)
  0x32023  imul ecx, edx, 0xe                   ; i * 0xe
  0x32026  xor  bh, bh
  0x32028  imul ebx, ebx, 5                     ; 5 * colour
  0x3202b  mov  edx, dword ptr [esi + 0xab]     ; control-array base (window fld)
  0x32031  add  ebx, 0x14                       ; 20 + 5*colour
  0x32034  mov  word ptr [ecx + edx + 0xc], bx  ; control[i].shapeframe
  0x32039  inc  ax ; cmp ax,[0x255b98] ; jl loop

So the SHAPEFRAME of race-control slot i is 20 + 5*race_row(i)[+2] — the race
record's COLOUR byte, NOT the slot index. Callers: 0x32128 (msg switch
`cmp eax-1,8 / ja` -> jump table cs:[0x1f1524]) and 0x52b37 (window obtained
from 0x56d1c(0x2bc35c), edx=1).

ADDRESSING (this script's earlier attempt got this wrong — recorded so nobody
repeats it): the pointer law's member index for a DS offset X is
    member(X) = B + 0x82bb0 + X        (X = the DS-relative offset, e.g. the
race table's 0x12e16; runtime disasm shows it as 0x254e16 = 0x242000 + 0x12e16)
and a u32 VALUE stored in RAM is guest-PHYSICAL: member = value - 0x88
(POINTER-VALUE LAW, docs/re/ships.md S26 c.1). Do NOT subtract P0 again.

This script reads, from a production ring autosave:
  [0x255b98] race count, [0x2bc35c] the window pointer, the window's +0xab
  control-array base, +0xd8 race-visible mask, +0xa7 class field, and the
  control array's per-slot words at +0x08/+0x0a/+0x0c/+0x0e (stride 0xe), then
  checks control[i].+0xc == 20 + 5*race_row(i)[+2].
"""
import glob
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, os.path.join(ROOT, "scripts"))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

MEMBER = 0x82BB0
RACE_BASE = 0x12E16
CNT_DS = 0x255B98 - 0x242000      # [0x255b98] race count, DS-relative
WND_DS = 0x2BC35C - 0x242000      # the window object 0x52b11/0x52b37 works on


def main():
    pay = open(f"{ROOT}/work/ascend_payload.bin", "rb").read()
    savs = sys.argv[1:] or sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                                  key=os.path.getmtime)[-3:]
    for sav in savs:
        mem = zipfile.ZipFile(sav).read("Memory")
        votes, _ = find_base(mem, build_anchors(pay))
        if not votes:
            print(f"{os.path.basename(sav)}: no anchor vote")
            continue
        B = votes.most_common(1)[0][0]

        def mb(X):                      # DS offset -> member index
            return B + MEMBER + X

        def rd(m, n):
            fmt = {1: "<B", 2: "<H", 4: "<I"}[n]
            return struct.unpack_from(fmt, mem, m)[0]

        cnt = rd(mb(CNT_DS), 2)
        rows = [mem[mb(RACE_BASE) + 0x1EE * i: mb(RACE_BASE) + 0x1EE * (i + 1)]
                for i in range(7)]
        colour = [r[2] for r in rows]
        owner = [struct.unpack_from("<H", r, 0)[0] for r in rows]
        spec = [r[1] for r in rows]
        wval = rd(mb(WND_DS), 4)
        print(f"\n{sav.split('/')[-1]}: B={B:#x} race_count[0x255b98]={cnt} "
              f"owner={owner} spec={spec} colour={colour}")
        print(f"  predicted frames 20+5*colour = {[20 + 5 * c for c in colour]}")
        print(f"  [0x2bc35c] = {wval:#x} (guest-phys) -> member {wval - 0x88:#x}"
              if wval else "  [0x2bc35c] = 0 (window not live in this save)")
        if wval:
            w = mem[wval - 0x88: wval - 0x88 + 0x620]
            if len(w) < 0x620:
                print("  window record truncated")
                continue
            print(f"  win+0xa7={struct.unpack_from('<I',w,0xa7)[0]:#x} "
                  f"win+0xab={struct.unpack_from('<I',w,0xab)[0]:#x} "
                  f"win+0xaf={struct.unpack_from('<H',w,0xaf)[0]} "
                  f"win+0xd8(mask)={struct.unpack_from('<B',w,0xd8)[0]:#04x}")
            ctrl = struct.unpack_from("<I", w, 0xab)[0]
            if ctrl:
                c = mem[ctrl - 0x88: ctrl - 0x88 + 8 * 0xe]
                print(f"  ctrl array @phys {ctrl:#x} member {ctrl-0x88:#x} "
                      f"(win+0xab), stride 0xe:")
                for i in range(8):
                    r = c[i * 0xe: i * 0xe + 0xe]
                    if len(r) < 0xe:
                        break
                    u = struct.unpack_from("<4H", r, 0)
                    pred = 20 + 5 * colour[i] if i < 7 else None
                    print(f"    slot{i}: +0={u[0]:6d} +2={u[1]:6d} "
                          f"+4={u[2]:6d} +6={u[3]:6d} raw={r.hex()}"
                          + (f"   [pred frame {pred}]" if pred else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
