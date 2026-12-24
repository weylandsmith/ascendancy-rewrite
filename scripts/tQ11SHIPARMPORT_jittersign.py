#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tQ11-SHIPARM-PORT W2 — IS THE ARRIVAL JITTER SIGNED?

The port must seed a ship's field triple on the state 5->4 arrival leg
(FUN_00021f58 tail 0x21f77..0x2202f, banked in _wip_tQ11SHIPARM.md W1b as
"LCG%200 on X, [0x242aee] = -200.0 on Y, LCG%200 on Z, then the quantizer
0x49aa8"). The BAND depends on the sign of the remainder: an `idiv` with a
signed dividend yields a remainder with the SIGN OF THE DIVIDEND, so a signed
draw gives jitter in (-200, 200) (ships scatter on BOTH sides of the endpoint)
while an unsigned draw gives [0, 200) (every ship in ONE quadrant of the
endpoint). The 13 banked witnesses straddle the endpoint in x (-960..+1280), so
the signed reading is the one consistent with them -- but that is inference.
This decodes the RUNTIME CODE BYTES at 0x21fe0..0x2202f (tNOTATION-1
discipline: decode from the SAVE's runtime bytes, never work/ascend_restored.bin)
and prints the exact instructions, so the port codes what the vendor does.

Prints, for the arrival tail: every instruction from 0x21fdd to 0x2202f with
its address, plus the FUN_0007824f LCG body prologue (the draw whose sign this
is) and the quantizer 0x49aa8 body.
"""
import os
import os.path as op
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, op.join(ROOT, "scripts"))
import r1_slot as S  # noqa: E402

DS = 0x242000
SAVES = ["work/r1/tP9SHIPGONE-20261222-145312/save/44.sav"]


def code_span(mem, B, a0, a1):
    """obj0 code [0x14bb0,0x82bb0) lives at blob offset B + (addr - DS)."""
    off = B + (a0 - DS)
    return mem[off:a0 + (a1 - a0) - DS + B - off + (a1 - a0) - (a1 - a0)]


def dis(mem, B, a0, a1, label):
    off = B + (a0 - DS)
    code = mem[off:off + (a1 - a0)]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = False
    print(f"\n--- {label}  0x{a0:x}..0x{a1:x} ---")
    for i in md.disasm(code, a0):
        print(f"  0x{i.address:05x}  {i.mnemonic:<8} {i.op_str}")


def main():
    pay = S.load_payload(ROOT)
    anch = S.anchors_cached(ROOT, pay)
    for rel in SAVES:
        p = op.join(ROOT, rel)
        mem = zipfile.ZipFile(p).read("Memory")
        B = S.base_of(mem, anch)
        if B is None:
            print(f"{rel}: no base")
            continue
        print(f"save {rel} B=0x{B:x}")
        dis(mem, B, 0x21fdd, 0x22035, "FUN_00021f58 arrival tail (the jitter + store)")
        dis(mem, B, 0x7824f, 0x78275, "FUN_0007824f (the LCG draw)")
        dis(mem, B, 0x49aa8, 0x49ad0, "FUN_00049aa8 (the quantizing store)")
        off = B + (0x242AEE - DS)
        print(f"\n[0x242aee] = {struct.unpack_from('<f', mem, off)[0]!r}")


if __name__ == "__main__":
    main()
