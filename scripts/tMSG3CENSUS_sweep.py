#!/home/hrethric/tools/revenv/bin/python3
"""tMSG3CENSUS step 1 — build a cached instruction index for the code region.

work/ascend_restored.bin is base-0 (file offset == address). Code region
[0x14bb0,0x82bb0) per the pointer law (OQ-011 CLOSED, docs/re/r1-savestate.md).

Method is the flowmap-fleetlist.md F0 linear sweep (advance by ins.size,
resync +1 on gaps) — a raw byte scan finds bytes, not operands.

Writes scratchpad/msg3_insn_index.pkl:
  insns:  {addr: (mnemonic, op_str, size)}
  funcs:  sorted list of function-start addrs (push ebp / mov ebp,esp prologues
          that are also a call target or follow a ret/int3 gap)
Pure extraction: prints counts only, no conclusions. Later tMSG3CENSUS_*.py
probes load the pickle so each probe is cheap.
"""
import pickle
import os
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0

md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

insns = {}
addr = CODE_LO
while addr < CODE_HI - 15:
    chunk = DATA[addr:addr + 15]
    got = False
    for ins in md.disasm(chunk, addr):
        insns[ins.address] = (ins.mnemonic, ins.op_str, ins.size)
        addr = ins.address + ins.size
        got = True
        if addr >= CODE_HI - 15:
            break
    if not got:
        addr += 1

# Function starts: a 'push ebp; mov ebp,esp' prologue whose preceding decoded
# byte-boundary is a terminator (ret / retf / jmp / int3 / nop-padding) OR which
# is the target of some E8 rel32 / push-addr reference. Both heuristics unioned,
# because the game's window handlers are entered via a table (no direct call).
targets = set()
for a, (mn, ops, sz) in insns.items():
    if mn in ("call", "jmp", "push") and ops.startswith("0x"):
        try:
            targets.add(int(ops.split()[0], 16))
        except ValueError:
            pass

starts = set()
addrs = sorted(insns)
pos = {a: i for i, a in enumerate(addrs)}
for a in addrs:
    mn, ops, sz = insns[a]
    if mn == "push" and ops == "ebp":
        nxt = a + sz
        if nxt in insns and insns[nxt][0] == "mov" and insns[nxt][1].startswith("esp"):
            starts.add(a)
            continue
    if a in targets and mn in ("push", "mov", "sub", "xor", "test", "pop", "lea"):
        starts.add(a)

os.makedirs("scratchpad", exist_ok=True)
with open("scratchpad/msg3_insn_index.pkl", "wb") as fh:
    pickle.dump({"insns": insns, "starts": sorted(starts), "targets": sorted(targets),
                 "lo": CODE_LO, "hi": CODE_HI}, fh)

print(f"decoded {len(insns)} insns in [{CODE_LO:#x},{CODE_HI:#x})")
print(f"function-start candidates: {len(starts)}")
print(f"direct call/jmp/push targets: {len(targets)}")
print(f"pickle bytes: {os.path.getsize('scratchpad/msg3_insn_index.pkl')}")
