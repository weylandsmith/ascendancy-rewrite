#!/usr/bin/env python3
"""tMSGPARAM1 W2: the windows.txt parser's STORE sites.

fn 0x575e4..0x5978f is the windows.txt record parser (docs/re/audio.md S6.9:
rect stores X0/Y0/X1/Y1 -> +8/+c/+10/+14, SOUNDCHANNEL -> 0x57e7a mov WORD
[edx+0x59]).  Dump every store into a record displacement inside that span, in
address order, so the KEYWORD SCAN ORDER maps to RECORD OFFSETS — this settles
which offset SENDPARAM1 is written to (+0x47 vs the +0x4b audio.md claims).

usage: tMSGPARAM1_parserstores.py [LO HI]
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open('work/ascend_payload.bin', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
lo = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0x575e4
hi = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x5978f

WANT = {0x8: 'X0', 0xc: 'Y0', 0x10: 'X1', 0x14: 'Y1', 0x18: 'TYPE?',
        0x1e: 'SHAPEFRAME', 0x20: 'TITLE', 0x35: 'f35', 0x39: 'f39',
        0x3d: 'f3d', 0x41: 'PARENT/slot', 0x45: 'SENDMESSAGE',
        0x47: 'SENDPARAM1?', 0x4b: 'SENDPARAM2?', 0x4f: 'f4f',
        0x59: 'SOUNDCHANNEL', 0x5b: 'f5b', 0x5d: 'f5d', 0x5f: 'f5f',
        0x63: 'PARENT-SLOT', 0x67: 'CHILDREN', 0x69: 'f69', 0x6b: 'nchild',
        0x6d: 'WINITEMS'}

for ins in md.disasm(DATA[lo:hi], lo):
    if ins.mnemonic.startswith('mov') and ins.disp in WANT:
        ops = ins.operands
        if len(ops) == 2 and ops[0].type == 3:  # dest is memory
            print("  %07x  %-30s ; -> +0x%02x %s" %
                  (ins.address, "%s %s" % (ins.mnemonic, ins.op_str),
                   ins.disp, WANT[ins.disp]))
