#!/usr/bin/env python3
"""tSYSSCR-3 S2b: find the state-16 header class-name draw: getter index 178
(0xb2) sites incl. computed (add eax,178 / lea / movzx forms) followed by a
call to FUN_00021a20 within 24 bytes. Also dump any call to the getter whose
preceding 16 bytes contain an arithmetic op with 0xb2."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
GETTER = 0x21A20
LO, HI = 0x14BB0, 0x82BB0

# collect ALL getter call sites in the whole code region
sites = []
i = LO
while True:
    i = data.find(b"\xe8", i + 1, HI)
    if i < 0:
        break
    rel = int.from_bytes(data[i + 1:i + 5], "little", signed=True)
    if (i + 5 + rel) & 0xFFFFFFFF == GETTER:
        sites.append(i)
print("total getter call sites:", len(sites))

# for each, decode the 24 bytes before and print if any immediate 176..191 appears
interesting = []
for s in sites:
    win = data[s - 24:s]
    for k in range(len(win) - 3):
        v = int.from_bytes(win[k:k + 4], "little")
        if 176 <= v <= 191:
            interesting.append(s)
            break
print("sites with imm 176..191 in preceding 24B:", [hex(s) for s in interesting])
for s in interesting:
    print(f"--- {hex(s)} ---")
    for ins in md.disasm(data[s - 40:s + 6], s - 40):
        print(f"  {ins.address:05x} {ins.mnemonic} {ins.op_str}")
