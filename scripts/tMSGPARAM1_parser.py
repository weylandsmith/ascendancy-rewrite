#!/usr/bin/env python3
"""tMSGPARAM1 W1: measure the window-record field offsets the windows.txt
PARSER stores each keyword's value into, by finding the keyword strings in
work/ascend_payload.bin and every code site that references them as immediates
(pointer law: code immediates ARE payload file offsets).

usage: tMSGPARAM1_parser.py
"""
import re
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open('work/ascend_payload.bin', 'rb').read()
CODE_LO, CODE_HI = 0x14bb0, 0x82bb0   # obj0 code segment (pointer-law doc)

KEYS = ["SENDMESSAGE", "SENDPARAM1", "SENDPARAM2", "HELPINDEX", "MOUSEFOCUS",
        "WINITEMS", "SHAPEFRAME", "SOUNDCHANNEL", "PARENT", "MSG", "TITLE"]

offs = {}
for k in KEYS:
    pat = (k + "\0").encode()
    hits = []
    start = 0
    while True:
        i = DATA.find(pat, start)
        if i < 0:
            break
        # require it to look like a standalone string (preceded by 0 or non-alnum)
        prev = DATA[i-1:i]
        if prev == b"\0" or not prev.isalnum():
            hits.append(i)
        start = i + 1
    offs[k] = hits

print("== string offsets (payload file offsets) ==")
for k in KEYS:
    print("  %-12s %s" % (k, ["0x%x" % h for h in offs[k]]))

# scan code for immediate references to those offsets
print("\n== immediate xrefs in code [%x,%x) ==" % (CODE_LO, CODE_HI))
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
targets = {}
for k, hs in offs.items():
    for h in hs:
        targets[h] = k

refs = []
buf = DATA[CODE_LO:CODE_HI]
for ins in md.disasm(buf, CODE_LO):
    for op in ins.operands:
        if op.type == 3:  # imm
            v = op.imm & 0xffffffff
            if v in targets:
                refs.append((ins.address, targets[v], ins.mnemonic, ins.op_str,
                             ins.bytes.hex()))
for r in refs:
    print("  %07x  %-12s  %s %s   [%s]" % r)
print("total refs:", len(refs))
