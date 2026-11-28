"""tFIRSTCONTACT probe 3: find any code that special-cases the Hanshak /
SA_KnowRaces (ability id 4) in the dialogue or contact paths.

Two shapes:
  (a) cmp byte [reg+disp], 4   with disp in 0..0x1ff  (row/species field == 4)
  (b) sar 0x18 then cmp .., 4  (row+0x19a high byte == 4) — reported as any
      'cmp <reg>, 4' sitting within 12 bytes after a '+0x19a' load.
"""
from capstone import *

data = open('work/ascend_restored.bin', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

insns = []
a = 0
while a < len(data):
    got = list(md.disasm(data[a:min(len(data), a + 16)], a))
    if not got:
        a += 1
        continue
    insns.append(got[0])
    a = got[0].address + got[0].size

print("decoded", len(insns))
by_addr = {i.address: k for k, i in enumerate(insns)}

n = 0
for k, i in enumerate(insns):
    # (a)
    if i.mnemonic == "cmp" and len(i.operands) == 2:
        mem, imm = i.operands[0], i.operands[1]
        if mem.type == CS_OP_MEM and imm.type == CS_OP_IMM and imm.imm == 4 \
           and 0 <= mem.mem.disp <= 0x1ff and mem.mem.index == 0:
            print(f"{i.address:#08x}  (a) {i.mnemonic} {i.op_str}")
            n += 1
    # (b)
    if i.mnemonic == "cmp" and len(i.operands) == 2 and i.operands[1].type == CS_OP_IMM \
       and i.operands[1].imm == 4:
        for back in range(max(0, k - 4), k):
            j = insns[back]
            if "0x19a" in j.op_str:
                print(f"{i.address:#08x}  (b) {i.mnemonic} {i.op_str}   <- after {j.mnemonic} {j.op_str} @{j.address:#x}")
                n += 1
                break
print("TOTAL", n)
