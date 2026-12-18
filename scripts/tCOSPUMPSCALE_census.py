#!/usr/bin/env python3
"""tCOSPUMPSCALE-1 (a): complete consumer census of the shared pump-scale
global ds:0x9f108 in the restored image (payload offsets, ds-pool addressing).

Every instruction whose disp32 == 0x9f108 is listed with its mnemonic and the
enclosing function start (from work/functions_full.tsv if available). A READ
(fld/fmul/fadd/fcomp) proves the delta at that site carries the scale; a WRITE
(fstp/mov to it) names the writers.

Usage: tCOSPUMPSCALE_census.py [--writes]
"""
import sys, os, bisect
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

IMG = os.path.join(os.path.dirname(__file__), "..", "work", "ascend_restored.bin")
TSV = os.path.join(os.path.dirname(__file__), "..", "work", "functions_full.tsv")
TARGET = 0x9F108

data = open(IMG, "rb").read()

# function table (addr -> name) for attribution
funcs = []
if os.path.exists(TSV):
    with open(TSV) as fh:
        for line in fh:
            f = line.rstrip("\n").split("\t")
            for tok in f:
                if tok.startswith("0x"):
                    try:
                        funcs.append((int(tok, 16), f[-1] if f[-1] else f[0]))
                    except ValueError:
                        pass
                    break
funcs.sort()
faddrs = [a for a, _ in funcs]

def owner(addr):
    i = bisect.bisect_right(faddrs, addr) - 1
    return funcs[i] if i >= 0 else (0, "?")

md = Cs(CS_ARCH_X86, CS_MODE_32)
hits = []
# linear sweep over the code modules: obj0 code [0x14bb0,0x82bb0)
LO, HI = 0x14BB0, 0x82BB0
a = LO
while a < HI:
    got = False
    for ins in md.disasm(data[a:min(HI, a + 16)], a):
        if "0x9f108" in ins.op_str:
            hits.append((ins.address, ins.mnemonic, ins.op_str, owner(ins.address)))
        a = ins.address + ins.size
        got = True
        if a >= HI:
            break
    if not got:
        a += 1

print(f"# disp32==0x9f108 sites in code [{LO:x},{HI:x}): {len(hits)}")
for addr, m, ops, (fa, fn) in hits:
    kind = "WRITE" if m in ("fstp", "mov", "movaps", "fst") else "read "
    print(f"{addr:06x} {kind} {m:6s} {ops:38s} in {fn}@{fa:x}")
