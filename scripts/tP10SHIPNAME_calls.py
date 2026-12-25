import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
LO, HI = int(sys.argv[1], 16), int(sys.argv[2], 16)
KEYS = ("0x56ad4", "0x56730", "0x56d1c", "0x56ce4", "0x55748", "0x3c978",
        "0x5526c", "[ebx + 8]", "[ebx + 0xc]", "[esi + 8]", "[edi + 8]",
        "call ")
for ins in md.disasm(data[LO:HI], LO):
    s = f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}"
    if ins.mnemonic == "call" or "0x56" in s or "0x552" in s:
        print(s)
