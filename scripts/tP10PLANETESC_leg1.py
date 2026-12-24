#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-PLANET-ESCAPE F4 — IS THE VENDOR'S ESC LEG 1 DEAD?

The PLANETALLOC msg-3 (keypress) handler 0x3aa0a dispatches the scan code
(ecx = the third handler arg; the tree compares it against key codes 0x13/0x17/
0x1f/0x31/0x32/1) at 0x3aea0, and the ESC arm 0x3ad05 begins:

    3ad05  mov  eax, ecx          ; eax = the SCAN CODE (1 for ESC)
    3ad07  mov  edx, [eax+0x35]   ; <- reads DS:0x36 for ESC, NOT a window
    3ad0a  test edx, edx
    3ad0c  je   0x3ad2b           ; 0 -> leg 2 (the PLSQUARE popup teardown)
    3ad0e  ... msg 2 to window [edx+0x41]

So leg 1 hides the window whose RECORD ADDRESS happens to live at DS:0x36.
Leg 2 (0x3ad2b) reads [edi+0x35] where edi IS the PLSQUARE window record
(resolved at the handler head 0x3aa42/0x3aa4a by the 'PLSQUARE' name lookup),
and posts msg 2 (WINDOW HIDE) to it = the square-popup teardown.

This script measures DS:0x36 across every banked save. If it is 0 everywhere,
leg 1 is DEAD IN PRACTICE and the live ESC effect is leg 2: close the popup,
change nothing else. If it is a plausible window-record pointer, leg 1 is live
and hides some other window (fields printed for adjudication: a window record
has +0x35 active flag, +0x41 window index (small), +0x63 send id, +0xa7 class
descriptor pointer, per 0x56d1c/0x3ad1e/0x3b560).

EXIT 0 always (a census, not an assertion).
"""
import glob
import os
import struct
import sys
import zipfile
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
D_BASE = 0x242000          # data-segment base in the save's Memory member
SIG_DIMS = (639, 479, 640, 480)
SIG_OFF = 0x48518          # signature dims offset (tORBITCELLC law)
SIG_TAG = b"DATA"


def find_h(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + SIG_OFF + h) == SIG_DIMS
                and mem[D_BASE + SIG_TAG_OFF(h):D_BASE + SIG_TAG_OFF(h) + 4]
                == SIG_TAG):
            return h
    return None


def SIG_TAG_OFF(h):
    return 0x48528 + h


def main():
    pats = [os.path.join(ROOT, "work/r1/playcap/save/*.sav"),
            os.path.join(ROOT, "work/r1/bank-*/*/save/*.sav"),
            os.path.join(ROOT, "work/r1/bank-*/*.sav")]
    files = []
    for p in pats:
        files.extend(sorted(glob.glob(p)))
    if not files:
        print("no saves found")
        return 0
    vals = Counter()
    shown = 0
    scanned = 0
    for f in files:
        try:
            mem = zipfile.ZipFile(f).read("Memory")
        except Exception as e:  # noqa: BLE001 - census, report and move on
            print(f"{os.path.basename(f)}: read failed {e!r}")
            continue
        h = find_h(mem)
        if h is None:
            continue
        scanned += 1
        off = D_BASE + h + 0x36
        if off + 4 > len(mem):
            continue
        v = struct.unpack_from("<I", mem, off)[0]
        vals[v] += 1
        if v and shown < 6:
            shown += 1
            fields = {}
            for name, fo in (("+0x35 active", 0x35), ("+0x41 winidx", 0x41),
                             ("+0x63 sendid", 0x63), ("+0xa7 class", 0xa7)):
                if v + fo + 4 <= len(mem):
                    fields[name] = hex(struct.unpack_from("<I", mem, v + fo)[0])
            print(f"NONZERO {os.path.basename(f)} ds:0x36={v:#x} {fields}")
    print(f"scanned {scanned}/{len(files)} saves")
    for v, n in vals.most_common(8):
        print(f"  ds:0x36 = {v:#010x}  in {n} saves")
    return 0


if __name__ == "__main__":
    sys.exit(main())
