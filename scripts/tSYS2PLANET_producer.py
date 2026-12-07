#!/usr/bin/env python3
"""tSYS2-PLANET-ART: find the display-list item PRODUCER that writes the
field-body item fields the renderer fn 0x1a4f8 reads.

Renderer facts (disasm, this session):
  item stride 0x35 (F9/F10 tSYS2LANES), fields:
    +0x00 kind byte (1 = body disc, 3 = lane, 4 = ship, 6 = sun, 8 = text)
    +0x01 parent record ptr
    +0x05 WORD; 0xffff => renderer SKIPS the shape arm (0x1a5a7)
    +0x07 dword -> shape RECORD passed to blitter 0x5d5a1 (arg 3)
    +0x0f dword -> uniform 16.16 SCALE (args 8+9 of 0x5d5a1)
    +0x13..0x19 words: selection-box half-extents (0x1a7ad..0x1a7e9)
    +0x1f colour flag (pal144/pal114)
    +0x25/+0x27 projected point, +0x29/+0x2b second point
    +0x31/+0x33 flags
Scan the code object for writers of these fields, grouped by enclosing
function, so the kind-1 body producer can be named.
"""
import struct, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

PATH = "work/ascend_restored.bin"
data = open(PATH, "rb").read()
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0

md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

# function table (file_off, size) hex
funcs = []
with open("work/functions_full.tsv") as f:
    f.readline()
    for line in f:
        p = line.split("\t")
        if len(p) < 2:
            continue
        try:
            funcs.append((int(p[0], 16), int(p[1], 16)))
        except ValueError:
            pass
funcs.sort()
starts = [s for s, _ in funcs]

def owner(addr):
    import bisect
    i = bisect.bisect_right(starts, addr) - 1
    if i >= 0:
        s, sz = funcs[i]
        if s <= addr < s + sz:
            return hex(s)
    return "??(dark)"

# Disassemble the whole code object linearly (capstone resyncs well enough for
# a mov-pattern census; we only care about stores with small positive disp).
targets = {0x5: "word[+5]", 0x7: "dword[+7]", 0xf: "dword[+0xf]"}
hits = {}
addr = CODE_LO
buf = data[CODE_LO:CODE_HI]
for ins in md.disasm(buf, CODE_LO):
    m = ins.mnemonic.upper()
    if not m.startswith("MOV"):
        continue
    ops = ins.op_str
    # look for destination memory operand with disp in targets
    dest = ops.split(",")[0].strip()
    if dest.startswith("byte ptr [") and ops.split(",")[1].strip() in ("0x1", "1"):
        base = "KIND1"
        key = (owner(ins.address), "kind=1")
        hits.setdefault(key, []).append(hex(ins.address))
    if dest.startswith("word ptr [") and "+ 0x5]" in dest:
        key = (owner(ins.address), "word+5")
        hits.setdefault(key, []).append(hex(ins.address))
    if dest.startswith("dword ptr [") and ("+ 0x7]" in dest or "+ 0xf]" in dest):
        disp = 0x7 if "+ 0x7]" in dest else 0xf
        key = (owner(ins.address), f"dword+{hex(disp)}")
        hits.setdefault(key, []).append(hex(ins.address))

# report functions that write 2+ of the discriminating fields
score = {}
for (fn, field), addrs in hits.items():
    score.setdefault(fn, {})[field] = addrs
interesting = {fn: f for fn, f in score.items()
               if len([k for k in f if k in ("kind=1", "word+5", "dword+0x7", "dword+0xf")]) >= 2}
print("== functions writing >=2 of {kind=1, [reg+5], [reg+7], [reg+0xf]}")
def _k(kv):
    try: return int(kv[0],16)
    except ValueError: return 1<<60
for fn, f in sorted(interesting.items(), key=_k):
    print(fn, {k: v[:6] for k, v in sorted(f.items())})
print()
print("== all dword+0x7 writers (candidate shape-record stores)")
def _k2(kv):
    try: return (int(kv[0][0],16), kv[1])
    except ValueError: return (1<<60, kv[1])
for (fn, field), addrs in sorted(hits.items(), key=_k2):
    if field == "dword+0x7":
        print(fn, field, len(addrs), addrs[:8])
