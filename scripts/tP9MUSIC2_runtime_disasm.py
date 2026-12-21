#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP9MUSICCYCLE-2: notation-free disassembly + writer census from RUNTIME code.

WHY THIS EXISTS (the finding that made it):
  work/ascend_restored.bin carries TWO notations for the same guest address.
  The loader relocates a data-segment immediate to guest-linear (0x248a52) at
  some sites and leaves it link-time DS-relative (0x6a54) at others;
  scripts/r1_restore_sites.py rewrites the RELOCATED ones to payload-file
  offset notation (rv - P0 = 0x89602) and leaves the others as DS offsets.
  A disp32 scan of the restored image for one notation therefore MISSES the
  sites written in the other, and mapping a payload-offset-notation address
  through the DS law (linear = 0x242000 + A) lands on a DIFFERENT address
  (0x2cb604) that is BSS zero in every save. That is exactly what produced
  _wip_tP9MUSICCYCLE.md F4/F8's "pump last-tune word is 0 in 1304/1304".

  The save state's code bytes are the loader's output: ground truth, no
  notation ambiguity. This script disassembles the pump FROM A SAVE and does a
  writer census over the whole runtime code image.

ADDRESS LAWS USED (docs/re/r1-savestate.md, OQ-011 CLOSED):
  H        = save Memory member header size (BDA-derived, never hard-coded)
  P0       = guest-physical image base, anchored on the window-class vtable
             record at DS 0x5af0 whose first entry is P0 + 0x2b3cc (verified)
  payload offset p -> guest linear P0 + p ; member index = linear + H
  DS offset d      -> guest linear 0x242000 + d  (d < 0x82bb0)
  restored-image addr A >= 0x82bb0 -> DS offset A - 0x82bb0

Run: /home/hrethric/tools/revenv/bin/python scripts/tP9MUSIC2_runtime_disasm.py
"""
import glob
import os
import re
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
DS = 0x242000
DS_LIMIT = 0x82bb0           # payload offsets >= this are BSS-side notation
CODE = (0x14bb0, 0x82bb0)    # obj0 code, payload offsets
TAIL = bytes.fromhex("8b9208020000")
WINDOW = range(0x6a40, 0x6a80)


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def anchor_p0(mem, H):
    """P0 from the window-class vtable at DS 0x5af0 (entry0 == P0 + 0x2b3cc)."""
    p0 = struct.unpack_from("<I", mem, DS + 0x5af0 + H)[0] - 0x2b3cc
    if struct.unpack_from("<I", mem, DS + 0x5af0 + 4 + H)[0] != p0 + 0x30d08:
        raise SystemExit("anchor selftest failed: vtable entry1 mismatch")
    return p0


def audio_object(mem, H):
    for m in re.finditer(re.escape(TAIL), mem):
        p = m.start()
        if p >= 5 and mem[p - 5] == 0xB8:
            v = struct.unpack_from("<I", mem, p - 4)[0]
            if 0x100000 < v < 0x400000:
                return v
    return None


def load_latest():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    if not fs:
        raise SystemExit("no live-ring saves")
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    hs = bda_h(mem)
    if len(hs) != 1:
        raise SystemExit(f"H ambiguous {hs}")
    return fs[-1], mem, hs[0], anchor_p0(mem, hs[0])


def main():
    path, mem, H, P0 = load_latest()
    print(f"save={os.path.basename(path)} H={H:#x} P0={P0:#x} "
          f"(member = linear + H)")
    B = P0 + H + CODE[0]
    code = bytearray(mem[B:P0 + H + CODE[1]])
    print(f"runtime code slice member {B:#x}..{B+len(code):#x} "
          f"({len(code):#x} bytes)")
    md = Cs(CS_ARCH_X86, CS_MODE_32)

    def show(off, n, label):
        print(f"\n--- {label} (runtime bytes, payload off {off:#x}) ---")
        for ins in md.disasm(bytes(code[off - CODE[0]:off - CODE[0] + n]), off):
            note = ""
            m = re.search(r"0x([0-9a-f]{5,8})\]", ins.op_str)
            if m:
                v = int(m.group(1), 16)
                if v >= DS:
                    note = f"   ; DS {v - DS:#x}"
                elif v >= P0:
                    note = f"   ; payload {v - P0:#x}"
            print(f"  {ins.address:x}: {ins.mnemonic:<8} {ins.op_str}{note}")

    show(0x54b79, 0x1c0, "MUSIC PUMP (FUN_00054650 music block)")

    # ---- writer census over the WHOLE runtime code image ------------------
    print("\n--- WRITER CENSUS: every runtime-code access to DS 0x6a40..0x6a80"
          " ---")
    a = CODE[0]
    hits = []
    while a < CODE[1]:
        got = False
        for ins in md.disasm(bytes(code[a - CODE[0]:a - CODE[0] + 16]), a):
            got = True
            a = ins.address + ins.size
            m = re.search(r"0x([0-9a-f]{5,8})\]", ins.op_str)
            if not m:
                continue
            v = int(m.group(1), 16)
            ds = v - DS if v >= DS else (v if v < DS_LIMIT else v - DS_LIMIT)
            if ds in WINDOW:
                # store if the DS operand is the destination (first operand)
                dst = ins.op_str.split(",")[0]
                kind = "STORE" if ("0x%x]" % v) in dst or \
                       ("[%d]" % v) in dst else "load "
                hits.append((ins.address, kind, ins.mnemonic, ins.op_str, ds))
        if not got:
            a += 1
    for h in hits:
        print(f"  {h[0]:#x} {h[1]} {h[2]:<10} {h[3]:<42} -> DS {h[4]:#x}")
    print(f"\ntotal refs {len(hits)}; STORES: "
          f"{[hex(h[0]) + '->DS' + hex(h[4]) for h in hits if h[1] == 'STORE']}")

    # ---- corrected field readings from THIS save --------------------------
    esi = audio_object(mem, H)
    def dsread(d, fmt):
        return struct.unpack_from(fmt, mem, DS + d + H)[0]
    print("\n--- corrected field readings (DS law, live ring save) ---")
    print(f"  audio obj linear        {esi:#x}")
    print(f"  obj+0x6fc cur tune      {struct.unpack_from('<h', mem, esi + 0x6fc + H)[0]}")
    print(f"  DS 0x6a50 dword         {dsread(0x6a50, '<I'):#x}")
    print(f"  DS 0x6a52 dword         {dsread(0x6a52, '<I'):#x}")
    print(f"  DS 0x6a54 w (LAST TUNE) {dsread(0x6a54, '<h')}")
    print(f"  DS 0x6a58 ramp          {dsread(0x6a58, '<i')}")
    print(f"  DS 0x2044 tick          {dsread(0x2044, '<I')}")
    print(f"  DS 0x484ec mouse X      {dsread(0x484ec, '<I')}")
    print(f"  obj+0x223               {struct.unpack_from('<i', mem, esi + 0x223 + H)[0]}")
    print(f"  obj+0x227 playing       {struct.unpack_from('<i', mem, esi + 0x227 + H)[0]}")
    print(f"  obj+0x22b               {struct.unpack_from('<i', mem, esi + 0x22b + H)[0]}")
    print(f"  [OLD F4 address 0x89604 read as DS {DS + 0x89604:#x}] "
          f"{dsread(0x89604, '<h')}  <- the address F4 measured: BSS zero")
    print(f"  [0x89604 read CORRECTLY as payload off -> DS {0x89604 - DS_LIMIT:#x}] "
          f"{dsread(0x89604 - DS_LIMIT, '<h')}")


if __name__ == "__main__":
    sys.exit(main())
