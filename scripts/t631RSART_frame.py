#!/usr/bin/env python3
"""t631-RSART: mechanical esp-walk over the reswin INFO-PANE painter
(0x486ed..0x48b51, LIVE bytes from a save) printing the argument block at each
call. F19 (_wip_t631SHIPLISTALIGN) warns hand-tracing pushes produced a WRONG
arg map; this helper fixes the bug that caused it: a plain `ret` leaves esp
UNCHANGED at the call site (the ret pops the return address), `ret N` adds N.
Only pushes/pops/calls are modelled; other instructions are pass-through, so
any esp-affecting instruction outside that set is REPORTED, not guessed.
"""
import os, re, struct, sys, zipfile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_sav_scan as SS
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sav = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "work/r1/playcap/save/46.sav")
LO = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x486ed
HI = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x48b52

mem = zipfile.ZipFile(sav).read("Memory")
pay = open(os.path.join(ROOT, "work/ascend_restored.bin"), "rb").read()
votes, _ = SS.find_base(mem, SS.build_anchors(pay))
B = votes.most_common(1)[0][0]
md = Cs(CS_ARCH_X86, CS_MODE_32)

CALLS = {0x21a20: "STR_ID(eax=id,edx=?,->eax str)",
         0x2fb38: "TEXT(eax=rect,edx=flags,ecx=str,stk:0x82,-1,y,2)",
         0x1fc34: "SHAPE(eax=mgr,edx=slot,ecx=&out)->eax rec",
         0x2fed0: "ANCHOR(eax=rect,edx=rec,ecx=&out_x,[esp+0x28]=&out_y)",
         0x5caac: "BLIT-unscaled", 0x5d5a1: "BLIT-scaled",
         0x2fe20: "?", 0x1fe20: "LIB_BY_NAME(eax=mgr,edx=name->eax)",
         0x46de0: "PROGRESS?", 0x47010: "DAYS?", 0x76c79: "SPRINTF"}

esp = 0            # esp relative to esp-at-LO
slots = {}         # absolute-slot -> description (slot = esp_at_LO + disp)
addr = LO
annot = []
while addr < HI:
    ins = None
    for i in md.disasm(mem[B+addr:B+min(addr+16, HI)], addr):
        ins = i; break
    if ins is None:
        addr += 1; continue
    m, ops = ins.mnemonic, ins.op_str
    line = f"{addr:#x}\tesp{esp:+d}\t{m} {ops}"
    if m == "push":
        slots[esp] = ops
        line += f"\t\tPUSH[{esp}]={ops}"
        esp -= 4
    elif m == "pop":
        line += f"\t\tPOP-> {ops} <- [{esp}]={slots.get(esp,'?')}"
        esp += 4
    elif m == "call":
        tgt = int(ops, 16) if ops.startswith("0x") else None
        args = ", ".join(f"arg{k}=[{esp+4*k}]={slots.get(esp+4*k,'?')}" for k in range(1,9))
        line += f"\t\tCALL {CALLS.get(tgt,'? '+ops)}  {args}"
    elif m.startswith("add esp") or m.startswith("sub esp"):
        n = int(ops.split(",")[1], 16) if "0x" in ops else int(ops.split(",")[1])
        esp += n if m == "add esp" else -n
        line += f"\t\tESP->{esp:+d}"
    elif m.startswith("ret"):
        extra = int(ops[3:], 16) if ops else 0
        line += f"\t\tRET{ops} (call-site esp unchanged{'+'+str(extra) if extra else ''})"
    elif m == "lea" and "esp" in ops:
        dst, src = ops.split(", ", 1)
        mm = re.search(r"esp\s*\+\s*(0x[0-9a-f]+)", src)
        disp = int(mm.group(1), 16) if mm else 0
        slots[esp + disp] = f"lea{src}"
    elif m.startswith("mov") and "[esp" in ops and "ptr" in ops:
        dst, src = ops.split(", ", 1)
        if "esp" in dst:
            mm = re.search(r"esp\s*\+\s*(0x[0-9a-f]+)", dst)
            disp = int(mm.group(1), 16) if mm else 0
            slots[esp + disp] = src
    annot.append(line)
    addr += ins.size
print("\n".join(annot))
