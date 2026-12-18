#!/home/hrethric/tools/revenv/bin/python3
"""tMSG3CENSUS step 2 — the dispatch mechanism + every handler-slot install.

Questions:
 A. How does the broadcast pump fn_0x56b5c reach window handlers (which slot,
    which register carries the msg id)?
 B. Every site that WRITES [reg+0xa7] (installs a handler table) -> the table
    address if statically visible.
 C. Every INDIRECT CALL through [reg+0xa7] (the dispatcher arms) with the
    slot offset (+0 / +4 / +8 / +0xc ...).
No conclusions here — raw sites.
"""
import pickle

idx = pickle.load(open("scratchpad/msg3_insn_index.pkl", "rb"))
insns = idx["insns"]

def disasm(lo, hi, label):
    print(f"\n=== {label}  [{lo:#x},{hi:#x}) ===")
    a = lo
    while a < hi and a in insns:
        mn, ops, sz = insns[a]
        print(f"  {a:#07x}  {mn} {ops}")
        a += sz

disasm(0x56b5c, 0x56c40, "fn_0x56b5c BROADCAST pump")
disasm(0x56ca4, 0x56d40, "fn_0x56ca4 TARGETED post")
disasm(0x336b4, 0x33700, "fn_0x336b4 generic handler head")
disasm(0x30f55, 0x30fc0, "fn_0x30f55 generic msg<7 arm")

print("\n=== C. indirect calls/through [reg+0xa7] ===")
import re
pat = re.compile(r"0xa7\]")
sites = []
for a in sorted(insns):
    mn, ops, sz = insns[a]
    if "0xa7]" in ops:
        sites.append((a, mn, ops))
print(f"{len(sites)} sites mentioning [reg+0xa7]")
for a, mn, ops in sites:
    print(f"  {a:#07x}  {mn:8s} {ops}")
