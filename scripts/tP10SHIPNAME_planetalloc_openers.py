"""Who else opens PLANETALLOC (the window whose msg-1 tail 0x3ab65 opens the
ship-name dialog)?  Find the string-pool index of 'PLANETALLOC' and every
0x56d1c (find-window-by-name) caller that passes it."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
raw = open("work/ascend_raw.bin", "rb").read()

# pool base delta: 'SHIPDESSCREEN' raw 0x864fe == payload 0x83aae (docs), and
# the 0x3b80d handler names it with immediate 0x1ef8 -> payload base 0x82bb0.
i = raw.find(b"PLANETALLOC")
base = 0x864fe - 0x1ef8
imm = (i - base) & 0xFFFFFFFF
print(f"'PLANETALLOC' raw off {hex(i)}, pool base {hex(base)}, index {hex(imm)}")

LO, HI = 0x14BB0, 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)
callers = []
j = LO
while True:
    j = data.find(b"\xe8", j + 1, HI)
    if j < 0:
        break
    if (j + 5 + int.from_bytes(data[j + 1:j + 5], "little", signed=True)) & 0xFFFFFFFF == 0x56d1c:
        callers.append(j)
print(f"0x56d1c callers ({len(callers)}):", ", ".join(hex(c) for c in callers))
print("\ncallers whose preceding window names PLANETALLOC:")
for c in callers:
    s = max(LO, c - 28)
    txt = [f"{x.address:05x}  {x.mnemonic} {x.op_str}" for x in md.disasm(data[s:c + 5], s)]
    if any(f"0x{imm:x}" in t for t in txt):
        print("\n".join(txt) + "\n---")
