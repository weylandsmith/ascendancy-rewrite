#!/usr/bin/env python3
"""tP10-SHIPBUILDER: name-dialog plumbing probes.

Facts already banked (work/tP10SHIPNAME_fn.txt):
  0x3c978 = THE SHIP-NAME DIALOG PREP (sole caller 0x3ab65, inside the
            PLANETALLOC msg-1 handler tail, guarded by [w+0xb0] != 0xffff).
            stages [0x74520] = design-record+0x34 (the name buffer) and
            [0x74524] = getter(34 "Name Your Ship") or getter(35 "Rename Your
            Ship?").
  0x55748 = the input-dialog opener; ONLY two callers: 0x3b08c (colony, title
            getter 31, buffer = planet+0x24) and 0x3ab9b (the ship leg, fed
            from the two globals).
This script finds: every ref to the two dialog globals, the dialog body, the
SHIPDESSCREEN exit legs, and writers of deswin+0xc9.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)


def imm_refs(val, lo=CODE_LO, hi=CODE_HI):
    out, i, tb = [], lo, val.to_bytes(4, "little", signed=True)
    while True:
        i = data.find(tb, i + 1, hi)
        if i < 0:
            break
        out.append(i)
    return out


def calls_to(t):
    out, i = [], CODE_LO
    while True:
        i = data.find(b"\xe8", i + 1, CODE_HI)
        if i < 0:
            break
        if (i + 5 + int.from_bytes(data[i + 1:i + 5], "little", signed=True)) & 0xFFFFFFFF == t:
            out.append(i)
    return out


def dis(lo, hi, label, filt=None):
    print(f"\n===== {label} {lo:#x}..{hi:#x} =====")
    for ins in md.disasm(data[lo:hi], lo):
        if filt and filt not in ins.op_str and filt not in ins.mnemonic:
            continue
        print(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}")


print("refs 0x74520 (name-buffer global):", [hex(a) for a in imm_refs(0x74520)])
print("refs 0x74524 (title global):", [hex(a) for a in imm_refs(0x74524)])
print("calls 0x55748 (dialog opener):", [hex(a) for a in calls_to(0x55748)])
print("calls 0x4eda0:", [hex(a) for a in calls_to(0x4eda0)])
print("calls 0x3c978:", [hex(a) for a in calls_to(0x3c978)])
print("calls 0x49d2c (ship status win):", [hex(a) for a in calls_to(0x49d2c)])

# writers of [reg+0xc9] inside the SHIPDESSCREEN handler region
print("\n===== +0xc9 refs in SHIPDESSCREEN handler region 0x4dd50..0x4f400 =====")
for ins in md.disasm(data[0x4dd50:0x4f400], 0x4dd50):
    if "0xc9" in ins.op_str:
        print(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}")

print("\n===== +0xab refs in SHIPDESSCREEN handler region 0x4dd50..0x4f400 =====")
for ins in md.disasm(data[0x4dd50:0x4f400], 0x4dd50):
    if "0xab" in ins.op_str:
        print(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}")
