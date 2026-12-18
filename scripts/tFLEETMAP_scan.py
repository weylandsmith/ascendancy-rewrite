#!/usr/bin/env python3
"""tFLEETMAP: static caller/poster census for the fleet-list flow map.

work/ascend_restored.bin is base-0 (file offset == address). Code region
[0x14bb0,0x82bb0) per the pointer law.

Prints:
  1. direct E8 rel32 call sites into a target set
  2. indirect `call [reg+0x8fa]` (FF 9x) and `mov [reg+0x8fa],r32` (89 9x) /
     `mov [reg+0x8fa],imm32` (c7 8x) sites — the row-callback slot family
  3. absolute ds:0x9f100 references (disp32 byte scan, capstone-vetted)
  4. msg-id setup before each fn_0x56b5c / fn_0x56ca4 call site (backward
     window scan for `mov edx,imm` / `movsx edx,reg` / `push imm`)
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0

md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

TARGETS = {
    0x33058: "fn_0x33058 msg-8 row-select road",
    0x33320: "fn_0x33320 emit road",
    0x33458: "setter [w+0x8f6]",
    0x33460: "setter [w+0x8fa]",
    0x33468: "setter [w+0x8fe]",
    0x56b5c: "fn_0x56b5c broadcast",
    0x56ca4: "fn_0x56ca4 targeted",
    0x336b4: "fn_0x336b4 btn_hdlr",
    0x5e940: "fn_0x5e940 row hit-test",
    0x32664: "fn_0x32664 STATSHIPLST handler",
}

def sdis(lo, hi):
    return " | ".join(f"{i.address:#07x} {i.mnemonic} {i.op_str}"
                      for i in md.disasm(DATA[lo:hi], lo))

print("== 1. DIRECT CALL SITES (E8 rel32) ==")
calls = {}
for i in range(CODE_LO, CODE_HI - 5):
    if DATA[i] != 0xE8:
        continue
    rel = int.from_bytes(DATA[i+1:i+5], "little", signed=True)
    tgt = i + 5 + rel
    if tgt in TARGETS:
        calls.setdefault(tgt, []).append(i)
for t in sorted(TARGETS):
    hs = calls.get(t, [])
    print(f"\n{TARGETS[t]} @{t:#x}: {len(hs)} sites")
    for h in hs:
        # show 20 bytes of context before the call
        print(f"   site {h:#x}  ctx: {sdis(max(h-24, CODE_LO), h+5)}")

print("\n== 2. [reg+0x8fa] SITES (capstone-vetted over byte-scan hits) ==")
pat = (0x8fa).to_bytes(4, "little")
start = CODE_LO
seen = set()
while True:
    j = DATA.find(pat, start, CODE_HI)
    if j < 0:
        break
    start = j + 1
    # try to disassemble a window and find ins containing the disp
    lo = max(j - 6, CODE_LO)
    for ins in md.disasm(DATA[lo:lo+14], lo):
        if ins.address > j or ins.address + ins.size <= j:
            continue
        if "0x8fa" in ins.op_str:
            key = ins.address
            if key in seen:
                break
            seen.add(key)
            print(f"  {ins.address:#07x}  {ins.mnemonic}\t{ins.op_str}")
        break

print("\n== 3. ds:0x9f100 REFERENCES ==")
pat = (0x9f100).to_bytes(4, "little")
start = CODE_LO
seen = set()
while True:
    j = DATA.find(pat, start, CODE_HI)
    if j < 0:
        break
    start = j + 1
    lo = max(j - 6, CODE_LO)
    for ins in md.disasm(DATA[lo:lo+14], lo):
        if ins.address > j or ins.address + ins.size <= j:
            continue
        if "0x9f100" in ins.op_str:
            if ins.address in seen:
                break
            seen.add(ins.address)
            print(f"  {ins.address:#07x}  {ins.mnemonic}\t{ins.op_str}")
        break
