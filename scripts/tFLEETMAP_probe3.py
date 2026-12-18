#!/usr/bin/env python3
"""tFLEETMAP probe 3 (v2): linear sweep disassembly of the code region;
collects every instruction referencing disp32 0x9f100 or disp32 0x8cd, and
msg-8 poster candidates into fn_0x56ca4/fn_0x56b5c. Resync +1 on desync."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)

a9f = []
a8cd = []
i = CODE_LO
while i < CODE_HI - 4:
    insns = list(md.disasm(DATA[i:i+16], i))
    if not insns:
        i += 1
        continue
    ins = insns[0]
    if ins.size == 0:
        i += 1
        continue
    op = ins.op_str
    if "[" in op:
        if "0x9f100" in op:
            a9f.append((i, ins.mnemonic, op))
        elif "0x8cd" in op:
            a8cd.append((i, ins.mnemonic, op))
    i += ins.size

print(f"### A. disp32 0x9f100 refs ({len(a9f)})")
for a, m, o in a9f:
    print(f"  {a:#07x}  {m}\t{o}")
print(f"\n### B. disp32 0x8cd refs ({len(a8cd)})")
for a, m, o in a8cd:
    print(f"  {a:#07x}  {m}\t{o}")

print("\n### C. msg-8 poster candidates (call fn_0x56ca4/fn_0x56b5c with mov ebx/edx,8 within 30B)")
for i in range(CODE_LO, CODE_HI - 5):
    if DATA[i] != 0xE8:
        continue
    rel = int.from_bytes(DATA[i+1:i+5], "little", signed=True)
    tgt = i + 5 + rel
    if tgt not in (0x56ca4, 0x56b5c):
        continue
    ctx = DATA[max(i-30, CODE_LO):i]
    if (b"\xbb\x08\x00\x00\x00" in ctx or b"\xba\x08\x00\x00\x00" in ctx
            or b"\x66\xbb\x08\x00" in ctx or b"\x66\xba\x08\x00" in ctx):
        print(f"  call {tgt:#x} @ {i:#07x}")
