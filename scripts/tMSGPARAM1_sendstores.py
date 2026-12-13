#!/usr/bin/env python3
"""tMSGPARAM1 W3: every store in the code segment into the record fields
+0x45 (SENDMESSAGE word), +0x47 (SENDPARAM1 dword), +0x4b (SENDPARAM2 dword),
+0x4f (byte) — the SEND* trio per the ctor initialisers at 0x30bc7..0x30bdf.
usage: tMSGPARAM1_sendstores.py [LO HI]
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open('work/ascend_payload.bin', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
lo = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x14bb0
hi = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x82bb0
WANT = (0x45, 0x47, 0x4b, 0x4f)

for ins in md.disasm(DATA[lo:hi], lo):
    if ins.disp in WANT and ins.mnemonic.startswith(('mov', 'or', 'and', 'xor', 'lea', 'c6', 'c7')):
        ops = ins.operands
        if len(ops) >= 1 and ops[0].type == 3:
            print("  %07x  %-40s ; -> +0x%02x" % (ins.address, "%s %s" % (ins.mnemonic, ins.op_str), ins.disp))
