#!/usr/bin/env python3
"""tMSGPARAM1: generic payload disassembler at FILE OFFSETS.

Convention (same as work/r1/abil_handler_dis.py): addresses are FILE OFFSETS
into work/ascend_payload.bin; the payload base 0x88 is NOT applied because the
docs' cited addresses are file offsets (verified at the 0x37b6c prologue).

usage: tMSGPARAM1_dis.py LO HI            (hex, inclusive-ish: disassembles
       [LO, HI) but resyncs by decoding sequentially from LO)
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open('work/ascend_payload.bin', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

lo = int(sys.argv[1], 16)
hi = int(sys.argv[2], 16)
for ins in md.disasm(DATA[lo:hi], lo):
    print("  %07x  %-22s %s %s" % (ins.address, ins.bytes.hex(),
                                   ins.mnemonic, ins.op_str))
