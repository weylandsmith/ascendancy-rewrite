#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-PLANET-ESCAPE F5 — WHICH WINDOWS RECEIVE THE ESC KEY-MSG AT STATE 17?

The measured ESC chain (docs/re/_wip_tP10PLANETESC.md F1-F4):
  hotkey arm 0x54e96 at state 17 returns -1 WITHOUT popping (0x54ead
  `mov eax,-1 / jmp 0x55018` = pop-regs-and-ret, NO `xor eax,eax`), so the pump's
  consume test 0x54956 `cmp eax,-1 / jne skip` FALLS THROUGH to the key
  broadcast 0x5495b..0x54976 (msg 3, ecx = scan code, ebx = char code).
  The broadcast FUN_00056b5c delivers msg 3 ONLY TO ACTIVE WINDOWS:
     0x56c1a mov edx,[w+0x35]        ; the window's ACTIVE flag
     0x56c1f test edx,edx / jne 0x56c34            (active -> deliver path)
     0x56c23 (inactive) msg==1 -> deliver; msg==0xe -> deliver; ELSE SKIP
  so a key msg reaches a window iff [w+0x35] != 0.

THE QUESTION THIS SCRIPT ANSWERS: on a save whose state is 17 (PLANETALLOC),
which of the state-17 windows have [w+0x35] != 0? That decides whether the
PLANETALLOC msg-3 ESC arm 0x3ad05 runs at all (and therefore whether the
vendor's ESC on the planet screen closes the PLSQUARE popup, does nothing, or
takes the leg-1 wild-index path).

Window table law (read off FUN_00056ca4 + FUN_00056b5c verbatim):
  state        = [core+0x4226] >> 16
  group id     = [core + 0x3068 + state*0x4e]      (0x56b8d/0x56b94)
  slot i index = [core + 0x306a + state*0x8e + i*4], i = 31..0 (0x56bd2..0x56be6)
  record       = core + 4 + index*12               (0x56bf5 imul 0xc / 0x56bfc)
  name         = [record+0x20] (strcmp target, FUN_00056d1c 0x56d49 `add edx,0x20`)
core = 0x7a35c (DS-relative; the DS base law is the repo's D_BASE+h signature).

EXIT 0 always (a census).
"""
import glob
import os
import struct
import sys
import zipfile
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
D_BASE = 0x242000
CORE = 0x7A35C


def find_h(mem):
    for h in range(0, 0x2000):
        if (struct.unpack_from("<4I", mem, D_BASE + 0x48518 + h)
                == (639, 479, 640, 480)
                and mem[D_BASE + 0x48528 + h:D_BASE + 0x48528 + h + 4]
                == b"DATA"):
            return h
    return None


def ds(mem, h, off):
    p = D_BASE + h + off
    return struct.unpack_from("<I", mem, p)[0] if p + 4 <= len(mem) else None


def cstr(mem, h, ptr, n=24):
    """Read a DS-relative ASCIIZ string; return '' unless printable."""
    if ptr is None:
        return ""
    p = D_BASE + h + ptr
    if p + n > len(mem):
        return ""
    raw = mem[p:p + n].split(b"\0")[0]
    try:
        s = raw.decode("ascii")
    except UnicodeDecodeError:
        return ""
    return s if s.isprintable() and len(s) >= 2 else ""


def main():
    files = sorted(glob.glob(os.path.join(ROOT, "work/r1/*/save/*.sav")))
    files += sorted(glob.glob(os.path.join(ROOT, "work/r1/bank-*/**/save/*.sav"),
                             recursive=True))
    files = sorted(set(files))
    states = Counter()
    s17 = []
    for f in files:
        try:
            mem = zipfile.ZipFile(f).read("Memory")
        except Exception:  # noqa: BLE001
            continue
        h = find_h(mem)
        if h is None:
            continue
        st = (ds(mem, h, CORE + 0x4226) or 0) >> 16
        states[st] += 1
        if st == 17 and len(s17) < 12:
            s17.append((f, mem, h))
    print(f"saves scanned: {len(files)}  state histogram: "
          f"{dict(sorted(states.items()))}")
    for f, mem, h in s17:
        st = 17
        grp = ds(mem, h, CORE + 0x3068 + st * 0x4E)
        print(f"\n=== {os.path.relpath(f, ROOT)} h={h:#x} state={st} "
              f"group={[grp & 0xffff] if grp is not None else None}")
        for i in range(31, -1, -1):
            idx = ds(mem, h, CORE + 0x306A + st * 0x8E + i * 4)
            if not idx:
                continue
            rec = CORE + 4 + idx * 12
            act = ds(mem, h, rec + 0x35)
            widx = ds(mem, h, rec + 0x41)
            sid = ds(mem, h, rec + 0x63)
            cls = ds(mem, h, rec + 0xa7)
            name = cstr(mem, h, ds(mem, h, rec + 0x20))
            print(f"  slot {i:2d} idx {idx:3d} name={name:<12} "
                  f"+0x35={act if act is None else hex(act)} "
                  f"+0x41={widx if widx is None else hex(widx)} "
                  f"+0x63={sid if sid is None else hex(sid)} "
                  f"+0xa7={cls if cls is None else hex(cls)}")
        print(f"  ds:0x36 = {hex(ds(mem, h, 0x36) or 0)}  "
              f"ds:0x42 = {hex(ds(mem, h, 0x42) or 0)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
