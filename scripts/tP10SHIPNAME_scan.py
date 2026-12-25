import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
LO, HI = int(sys.argv[1], 16), int(sys.argv[2], 16)
# print only the interesting instructions: window-manager calls, sends, msg compares
INTEREST = ("0x56d1c", "0x56ad4", "0x56ce4", "0x55748", "0x5526c", "0x3c978",
            "dword ptr [ebx + 8]", "dword ptr [ebx + 0xc]", "dword ptr [esi + 8]",
            "dword ptr [edi + 8]")
for ins in md.disasm(data[LO:HI], LO):
    s = f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}"
    if any(k in s for k in INTEREST) or ins.mnemonic.startswith("cmp") and "0x" in ins.op_str:
        print(s)
