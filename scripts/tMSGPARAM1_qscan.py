#!/usr/bin/env python3
"""tMSGPARAM1 W2: find every code site that reads/writes the message-queue
record fields the poster 0x56ad4 writes (queue head 0x44aa, count 0x44ac,
record stride 10: msg word @+0x422c, param1 dword @+0x422e, param2 dword
@+0x4232) and the pump's msg-table fields (0x4226).  Pure capstone scan of
work/ascend_payload.bin at FILE OFFSETS."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open('work/ascend_payload.bin', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
CODE_LO, CODE_HI = 0x14bb0, 0x82bb0

# displacements we care about (base-register memory operands)
WANT = {0x422c: 'q.msg', 0x422e: 'q.param1', 0x4232: 'q.param2',
        0x44aa: 'q.head', 0x44ac: 'q.count', 0x4226: 'msgtab.count',
        0x3068: 'msgtab.msg', 0x306a: 'msgtab.win'}

hits = set()
for ins in md.disasm(DATA[CODE_LO:CODE_HI], CODE_LO):
    if ins.disp in WANT:
        hits.add((ins.address, WANT[ins.disp], ins.mnemonic, ins.op_str))
for h in sorted(hits):
    print("%07x %-14s %s %s" % h)
print("total", len(hits))
