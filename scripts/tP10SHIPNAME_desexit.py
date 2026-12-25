import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def dis(lo, hi, label):
    print(f"\n===== {label} {lo:#x}..{hi:#x} =====")
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}")


dis(0x3b94d, 0x3b990, "PLANETALLOC msg 0..3 sub-dispatch")
dis(0x3b3b6, 0x3b510, "PLANETALLOC msg 0x1c01 row-pick (arm site)")

print("\n===== SHIPDESSCREEN handler 0x4dd50..0x4f400: window-manager calls + sends =====")
WM = (0x56d1c, 0x56ad4, 0x56ce4, 0x56730, 0x56ca4, 0x5526c, 0x3c978, 0x55748,
      0x4da1c, 0x38840, 0x396cc)
for ins in md.disasm(data[0x4dd50:0x4f600], 0x4dd50):
    if ins.mnemonic == "call":
        try:
            tgt = int(ins.op_str, 16)
        except ValueError:
            print(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}   (indirect)")
            continue
        mark = "  <<< WM" if tgt in WM else ""
        print(f"{ins.address:05x}  call {ins.op_str}{mark}")
    elif ins.mnemonic == "cmp" and ("0x1c" in ins.op_str or "dx," in ins.op_str):
        print(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}")
