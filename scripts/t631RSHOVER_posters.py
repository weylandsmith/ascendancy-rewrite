#!/usr/bin/env python3
"""t631-RSHOVER: find every poster of a message to a window handle
(call 0x56ca4 = the WM's "post msg edx-id ebx to window" dispatcher, per
_wip_t337) and the msg id it carries, so the reswin handler arms
(0x47614 dispatch) can be labelled with their INPUT EDGE.

Method: linear-sweep the obj0 code range from LIVE save bytes; for every
`call 0x56ca4` walk back up to 24 bytes for the last `mov ebx, imm8/imm32`
(the id register per 0x56ad4's ebx->slot law and the 0x56aa4 precedent
`mov ebx,7 / call 0x56ca4`), print site + id + enclosing function start."""
import os, sys, zipfile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, ROOT + "/scripts")
import r1_sav_scan as SS

sav = ROOT + "/work/r1/playcap/save/46.sav"
mem = zipfile.ZipFile(sav).read("Memory")
pay = open(ROOT + "/work/ascend_restored.bin", "rb").read()
votes, _ = SS.find_base(mem, SS.build_anchors(pay))
B = votes.most_common(1)[0][0]
LO, HI = 0x14bb0, 0x82bb0
code = mem[B + LO:B + HI]
md = Cs(CS_ARCH_X86, CS_MODE_32)
ins = list(md.disasm(code, LO))
byaddr = {i.address: i for i in ins}
order = sorted(byaddr)
print("insns", len(ins))
hits = []
for i in ins:
    if i.mnemonic == "call" and i.op_str.strip() == "0x56ca4":
        # walk back for the last mov ebx, imm
        idx = order.index(i.address)
        mid = None
        for k in range(idx - 1, max(idx - 14, -1), -1):
            p = byaddr[order[k]]
            if p.mnemonic == "mov" and p.op_str.startswith("ebx, 0x"):
                mid = p.op_str.split(", ")[1]
                break
            if p.mnemonic in ("call", "jmp", "ret", "jne", "je", "jb", "jbe",
                              "ja", "jae", "push"):
                break
        hits.append((hex(i.address), mid))
for a, m in hits:
    print("post-site", a, "msgid", m)
print("total posters", len(hits))
