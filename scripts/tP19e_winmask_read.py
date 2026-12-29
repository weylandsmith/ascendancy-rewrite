#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19e: read the RACECONTROLS control table AND the race-visible filter mask
out of a save, and prove which of them can grey a strip slot.

WHY THIS SCRIPT EXISTS. docs/re/_wip_tP18RACECTRL.md F16 left two things open:
what the control record's +0xa field IS, and whether the grey slots come from
the +0xa flags or from the window's race-visible mask [win+0xd8]. F16's back-
pointer hunt found ZERO hits because it searched for the array's MEMBER INDEX;
the stored form is the GUEST-PHYSICAL value (member - 0x88, the POINTER-VALUE
LAW, docs/re/ships.md S26 c.1). With that conversion the pointer is found and
it points at base+0xb8 of the window record: THE CONTROL TABLE IS EMBEDDED IN
THE WINDOW RECORD, which means every field offset above +0xb8 belongs to the
TABLE, not the record. Reading base+0xd8 therefore reads control record 2's
rect x1 (539 = 0x21b, windows.txt RACE3CONTROL x1), NOT a mask — the trap this
script exists to prevent repeating.

THE TWO QUANTITIES, read separately here:
  * the per-slot FLAGS WORD at table+0xa (painter 0x322f4: frame = shapeframe
    + J[flags], J = {0:+4 grey, 1:+0, 3:+1, 5:+2 visible, 7:+3 hover}, 2/4/6
    -> error reporter 0x2a438 #0x48a); bit0 is set by the windows.txt loader
    loop 0x58ae6..0x58b3e for k < word[state+0xd88] and by nothing else, so
    bit0 == "within the race count";
  * the window's race-visible mask, read by the STAR/SYSTEM/SHIP paint legs
    (0x29976 `mov cl,[eax+0xd8]` / 0x2997c `test edx,ecx; je skip`) and toggled
    per bit by the message handler at 0x27824..0x27846. The window those legs
    read is COSMOSWnd, whose +0xd8 is a real record field (its +0xab table is
    NOT embedded at +0xb8, so the offset is unambiguous there).

usage: tP19e_winmask_read.py [sav ...]     (default: the production ring saves)
"""
import glob
import os
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from r1_sav_scan import build_anchors, find_base  # noqa: E402

MEMBER = 0x82BB0
MAGIC = 0x12345678            # window record magic, at record+0x00
NAME_OFF = 0x20              # NAME string at record+0x20
CTRL_TABLE_OFF = 0xb8        # RACECONTROLS: the control table is EMBEDDED here
CTRL_FLAGS = 0x0a
CTRL_FRAME = 0x0c
CTRL_STRIDE = 14
MASK_OFF = 0xd8              # race-visible mask (the star-paint leg reads it)
RACE_CTRL = 0x255B98 - 0x242000   # state(0x12e10) + 0xd88 = the race count
# The painter's jumptable at code 0x1f1744, read out of the save and decoded
# against P0 (F19): flags -> the member ADDED to the control's shapeframe.
FLAG_FACE = {0: 4, 1: 0, 2: None, 3: 1, 4: None, 5: 2, 6: None, 7: 3}
FACE_NAME = {0: "+0 base", 1: "+1 pressed", 2: "+2 VISIBLE", 3: "+3 hover",
             4: "+4 GREY"}


def find_window(mem, name):
    """Window record whose NAME at +0x20 matches, anchored on the magic."""
    pat = name.encode()
    start = 0
    while True:
        i = mem.find(pat, start)
        if i < 0:
            return None
        base = i - NAME_OFF
        if base >= 0 and struct.unpack_from("<I", mem, base)[0] == MAGIC:
            return base
        start = i + 1


def main():
    savs = sys.argv[1:] or sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"))
    pay = open(f"{ROOT}/work/ascend_payload.bin", "rb").read()
    anch = build_anchors(pay)
    tally = {}
    for sav in savs:
        try:
            mem = zipfile.ZipFile(sav).read("Memory")
        except Exception as e:
            print(f"{os.path.basename(sav)}: unreadable {e}")
            continue
        votes, _ = find_base(mem, anch)
        if not votes:
            print(f"{os.path.basename(sav)}: no anchor vote")
            continue
        B = votes.most_common(1)[0][0]
        rc = find_window(mem, "RACECONTROLS")
        cos = find_window(mem, "COSMOSWnd")
        cnt = struct.unpack_from("<H", mem, B + MEMBER + RACE_CTRL)[0]
        if rc is None:
            print(f"{os.path.basename(sav)}: RACECONTROLS record not found")
            continue
        ptr = struct.unpack_from("<I", mem, rc + 0xab)[0]
        table = ptr + 0x88            # POINTER-VALUE LAW: member = phys + 0x88
        embedded = table == rc + CTRL_TABLE_OFF
        flags = [struct.unpack_from("<H", mem, table + CTRL_FLAGS
                                    + CTRL_STRIDE * i)[0] for i in range(7)]
        frames = [struct.unpack_from("<H", mem, table + CTRL_FRAME
                                     + CTRL_STRIDE * i)[0] for i in range(7)]
        ids = [struct.unpack_from("<H", mem, table + CTRL_STRIDE * i)[0]
               for i in range(7)]
        mask = mem[cos + MASK_OFF] if cos is not None else None
        if mask is None:
            mask_txt = "COSMOSWnd record not found"
        elif mask == 0xFF:
            mask_txt = "0xff all seven visible"
        else:
            clear = [str(b) for b in range(7) if not mask & (1 << b)]
            mask_txt = f"{mask:#04x} bits clear: " + ",".join(clear)
        print(f"{os.path.basename(sav)}: race count word[state+0xd88]={cnt}")
        print(f"  RACECONTROLS member {rc:#x} (DS {rc - MEMBER:#x}) "
              f"+0xab={ptr:#x} -> table member {table:#x} "
              f"({'EMBEDDED at +0xb8' if embedded else 'HEAP'}) "
              f"count[+0xaf]={struct.unpack_from('<H', mem, rc + 0xaf)[0]} "
              f"current[+0xb1]={struct.unpack_from('<H', mem, rc + 0xb1)[0]:#x}")
        print(f"  NOTE base+0xd8 = {mem[rc + MASK_OFF]:#04x} is NOT a mask: it "
              f"is table+0x{rc + MASK_OFF - table:x} = control record "
              f"{(rc + MASK_OFF - table) // CTRL_STRIDE} field "
              f"+0x{(rc + MASK_OFF - table) % CTRL_STRIDE:x}")
        cos_txt = f"{cos:#x}" if cos is not None else "NOT FOUND"
        print(f"  COSMOSWnd member {cos_txt} mask[+0xd8]={mask_txt}")
        print("  slot: id  flags  shapeframe  face = frame + J[flags]")
        for i in range(7):
            j = FLAG_FACE.get(flags[i])
            got = f"{frames[i] + j} ({FACE_NAME[j]})" if j is not None \
                else "ASSERT (error reporter 0x2a438 #0x48a)"
            print(f"    {i}:  {ids[i]:3d}  {flags[i]:#5x}  {frames[i]:5d}   "
                  f"{got}{'   <- enabled' if flags[i] & 1 else ''}")
        key = (cnt, tuple(flags), mask, embedded)
        tally.setdefault(key, []).append(os.path.basename(sav))
    print("\nTALLY (race count, per-slot flags, COSMOSWnd mask, table embedded)")
    for k in sorted(tally, key=str):
        print(f"  count={k[0]} flags={list(k[1])} mask="
              f"{k[2] if k[2] is None else hex(k[2])} embedded={k[3]}: "
              f"{len(tally[k])} saves {tally[k][:2]}"
              f"{'...' if len(tally[k]) > 2 else ''}")
    print("\nREAD THIS: the grey arm is flags bit0 (the loader sets bit0 only for\n"
          "k < word[state+0xd88], 0x58ae6..0x58b3e), and the painter 0x322f4\n"
          "never reads +0xd8 at all — so a mask of 0xff with three slots at\n"
          "flags 0 proves the grey is the ENABLED flag, not the filter mask.")


if __name__ == "__main__":
    main()
