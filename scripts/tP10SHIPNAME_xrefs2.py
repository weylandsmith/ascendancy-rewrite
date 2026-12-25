import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)


def calls_to(t):
    out, i = [], CODE_LO
    while True:
        i = data.find(b"\xe8", i + 1, CODE_HI)
        if i < 0:
            break
        if (i + 5 + int.from_bytes(data[i + 1:i + 5], "little", signed=True)) & 0xFFFFFFFF == t:
            out.append(i)
    return out


def imm_refs(t):
    out, i, tb = [], CODE_LO, t.to_bytes(4, "little", signed=True)
    while True:
        i = data.find(tb, i + 1, len(data))
        if i < 0:
            break
        out.append(i)
    return out


def dis(lo, hi, label):
    print(f"\n===== {label} {lo:#x}..{hi:#x} =====")
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}")


def mem_disp(disp, lo, hi, label):
    """Find `disp` as a 4-byte displacement (any instruction form) in a range."""
    out, i, tb = [], lo, disp.to_bytes(4, "little", signed=True)
    while True:
        i = data.find(tb, i + 1, hi)
        if i < 0:
            break
        out.append(i)
    print(f"\n{label} ({disp:#x}) raw 4-byte occurrences in [{lo:#x},{hi:#x}): {[hex(x) for x in out]}")
    for a in out:
        s = max(lo, a - 12)
        for ins in md.disasm(data[s:a + 8], s):
            if disp in (getattr(ins, 'bytes', b''),):
                pass
        print(f"  @{a:#x} context:")
        for ins in md.disasm(data[max(lo, a - 10):a + 6], max(lo, a - 10)):
            print(f"     {ins.address:05x}  {ins.mnemonic} {ins.op_str}")


for t in [0x3c978, 0x55748, 0x4eda0, 0x49d2c]:
    print(f"calls to {t:#x}: {[hex(a) for a in calls_to(t)]}")

print("\nglobals:")
for g in [0x74520, 0x74524, 0x77]:
    refs = imm_refs(g if g > 0x100 else g)
    print(f"  {g:#x}: {[hex(x) for x in refs][:40]} ({len(refs)})")
