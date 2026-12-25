import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0


def dis(lo, hi, label):
    print(f"\n===== {label} {lo:#x}..{hi:#x} =====")
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}")


# 1. every read/write of a dword at [reg+0xc9] across the code range
print("===== dword [reg+0xc9] refs across code =====")
for ins in md.disasm(data[CODE_LO:CODE_HI], CODE_LO):
    if "+ 0xc9]" in ins.op_str and "word" not in ins.mnemonic:
        print(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}")
