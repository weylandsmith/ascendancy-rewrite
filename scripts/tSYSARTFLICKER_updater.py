#!/usr/bin/env python3
"""t631-SYSARTFLICKER: esp-normalised walk of the system-view ITEM BUILDER
(fn 0x1bfa4, the updater whose append site 0x1c350 feeds display list A).

WHY THIS EXISTS: docs/re/_wip_t631SHIPLISTALIGN.md F19 records that hand-tracing
pushes produced a WRONG arg map. This helper models push/pop/call/ret/add-esp/
sub-esp so every `[esp+disp]` in the listing is reported as a FRAME-RELATIVE
offset disp0 = disp - (esp_now - esp_at_fn_entry). Any esp-affecting
instruction outside the modelled set is REPORTED, never guessed.

Goal (assignment FIRST PROBE): enumerate every branch in the builder that can
SKIP an item (i.e. jump to the loop-continue at 0x1c355) and name the field or
window word each gate reads, so the gates can be ranked by which GAME STATE
flips them.

Usage: tSYSARTFLICKER_updater.py [sav] [lo] [hi]
"""
import os, re, struct, sys, zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sav = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, "work/r1/playcap/save/56.sav")
LO = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x1bfa4
HI = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x1c9f2

mem = zipfile.ZipFile(sav).read("Memory")
pay = open(os.path.join(ROOT, "work/ascend_restored.bin"), "rb").read()
try:
    import r1_sav_scan as SS
    votes, _ = SS.find_base(mem, SS.build_anchors(pay))
    B = votes.most_common(1)[0][0]
except Exception as e:                                    # noqa: BLE001
    sys.stderr.write(f"anchor scan unavailable ({e}); assuming payload at 0\n")
    B = 0

md = Cs(CS_ARCH_X86, CS_MODE_32)
ESP_RE = re.compile(r"\[esp\+0x([0-9a-f]+)\]|\[esp\]$")

esp = 0            # delta from esp at function entry (entry esp = 0)
entry_esp = 0
unmodelled = []
addr = LO
while addr < HI:
    ins = None
    for i in md.disasm(mem[B + addr:B + min(addr + 16, HI)], addr):
        ins = i
        break
    if ins is None:
        addr += 1
        continue
    m, ops = ins.mnemonic, ins.op_str
    note = ""
    # normalise [esp+disp] -> frame offset (disp relative to esp at fn entry)
    def norm(mm, _esp=esp):
        d = int(mm.group(1), 16) if mm.group(1) else 0
        return f"[frame+0x{d - _esp:x}]"
    shown = ESP_RE.sub(norm, ops)
    if m == "push":
        esp -= 4
    elif m == "pop":
        esp += 4
    elif m == "call":
        note = f"CALLED (esp+4 return)"
        esp -= 4          # return address; callee pops its args (c) or caller does
    elif m.startswith("add esp,"):
        esp += int(ops.split(",")[1], 16)
    elif m.startswith("sub esp,"):
        esp -= int(ops.split(",")[1], 16)
    elif m in ("ret", "retf"):
        note = "RET"
    elif m in ("lea",) and False:
        pass
    for bad in ("pusha", "popa", "enter", "leave", "pushf", "popf", "xchg esp",
                "mov esp", "cld", "std"):
        if m.startswith(bad.split()[0]) and bad.split()[0] != "cld" and bad.split()[0] != "std":
            unmodelled.append((hex(addr), m + " " + ops))
    mark = ""
    if m.startswith("j") and m != "jmp":
        mark = f"   <== BRANCH to {ops}"
    elif m == "jmp":
        mark = f"   -> {ops}"
    print(f"{addr:#x}\tesp{esp:+d}\t{m} {shown}{('  ' + note) if note else ''}{mark}")
    addr = ins.address + ins.size

print("\nUNMODELLED esp-affecting instructions:", unmodelled or "none")
