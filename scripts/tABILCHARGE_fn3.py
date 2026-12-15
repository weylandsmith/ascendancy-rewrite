#!/usr/bin/env python3
"""t631-ABILCHARGE probe 24: find the function boundaries of the block containing
0x3b28f (countdown formatter #2) and 0x3b6d3/0x3b7ed (the only msg-1 senders),
by finding call targets that land in 0x3af00..0x3b250, then enumerate callers.
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

# all call targets in the candidate range
targets = {}
for o in range(0x14bb0, 0x82bb0-5):
    if data[o] == 0xe8:
        t = o + 5 + struct.unpack("<i", data[o+1:o+5])[0]
        if 0x3ae00 <= t < 0x3b300:
            targets.setdefault(t, []).append(o)
print("call targets landing in 0x3ae00..0x3b300:")
for t in sorted(targets):
    print(f"  {hex(t)} <- {[hex(x) for x in targets[t]]}")

# also: ret-terminated function start hunt scanning forward from 0x3ae00 for
# a `ret` followed by a prologue
print("\nforward-walk from 0x3ae00 looking for function starts:")
addr = 0x3ae00
seen = []
for ins in md.disasm(data[0x3ae00:0x3b260], 0x3ae00):
    seen.append(ins)
for i, ins in enumerate(seen):
    if ins.mnemonic == "ret" and i+1 < len(seen):
        nxt = seen[i+1]
        if nxt.mnemonic in ("push", "sub", "mov", "enter"):
            print(f"  fn start candidate {hex(nxt.address)} (after ret at {hex(ins.address)})")
