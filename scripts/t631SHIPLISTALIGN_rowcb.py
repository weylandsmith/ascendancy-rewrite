#!/usr/bin/env python3
"""t631-SHIPLISTALIGN: find who installs the list row-paint callback.

Precedent (banked by tFLEETROW-BITE, docs/re/_wip_tFLEETROW2.md F12): the
FLEET list registers its row-art blit 0x50d10 into widget+0x8fa via
FUN_00033458, called from 0x51d86. FUN_00033458 is the SOLE writer of that
slot (verified: the only `mov [eax+0x8fa],edx` in the payload is at 0x33458).

So every list widget's row painter is discoverable as a call to 0x33458 whose
edx is loaded with a function address. Scan for E8 rel32 -> 0x33458 and print
the 8 instructions before each call site so the edx immediate is visible.
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

D = open("/home/hrethric/projects/ascendancy/work/ascend_restored.bin", "rb").read()
TARGET = 0x33458
md = Cs(CS_ARCH_X86, CS_MODE_32)

sites = []
for i in range(0x1000, len(D) - 5):
    if D[i] != 0xE8:
        continue
    if i + 5 + struct.unpack_from("<i", D, i + 1)[0] == TARGET:
        sites.append(i)
print(f"E8 call sites -> FUN_00033458 (+0x8fa setter): {[hex(s) for s in sites]}")
for s in sites:
    print(f"\n--- call site {s:#x} ---")
    for ins in md.disasm(D[s - 32:s + 5], s - 32):
        print(f"  {ins.address:05x}  {ins.bytes.hex():<10} {ins.mnemonic} {ins.op_str}")
