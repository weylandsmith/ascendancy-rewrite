"""tFIRSTCONTACT probe 2: whole-code census of every instruction whose
displacement/immediate lands in the diplo-row contact fields or in the
per-race global arrays around the owner count (0x13b9x).

Linear capstone sweep (same shape as t442_disasm.py) but reporting by operand
VALUE RANGE, so an access via a different base register or a different field
offset of the same array still shows up.
"""
import sys
from capstone import *

data = open('work/ascend_restored.bin', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

lo = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0
hi = int(sys.argv[2], 16) if len(sys.argv) > 2 else len(data)

RANGES = [
    (0x1c0, 0x1c0, 'ROW+0x1c0 STATE'),
    (0x19a, 0x19a, 'ROW+0x19a ABILITY-DWORD'),
    (0x19d, 0x19d, 'ROW+0x19d ABILITY-BYTE'),
    (0x13b90, 0x13be4, 'GLOBAL 0x13b9x'),
    (0x12fd6, 0x12fe0, 'CONTACT MATRIX'),
    (0x48300, 0x48340, 'STAR LATCH TABLE'),
]

a = lo
n = 0
while a < hi:
    ins = list(md.disasm(data[a:min(hi, a + 16)], a))
    if not ins:
        a += 1
        continue
    i = ins[0]
    for op in i.operands:
        if op.type == CS_OP_IMM or (op.type == CS_OP_MEM and op.mem.disp):
            v = op.imm if op.type == CS_OP_IMM else op.mem.disp
            for l, h, tag in RANGES:
                if l <= v <= h:
                    print(f"{i.address:#08x}  {tag:<24} {i.mnemonic} {i.op_str}")
                    n += 1
    a = i.address + i.size
print("TOTAL", n)
