#!/usr/bin/env python3
"""tSYSSCR-3: census every call to the two shape blitters
  FUN_0005caac  (unscaled blit: surface, record, x, y, ?)
  FUN_0005d5a1  (SCALED blit: carries fixed-point scale args)
For each call site, walk back up to 90 bytes of decoded instructions and report
the argument-assembly pattern: which lib-slot global (0x6fdxx / 0x69dx /
0x8957e) feeds FUN_0001fc34, plus every immediate pushed (scales, x, y, pen).
base-0 image: addr == file offset."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
LO, HI = 0x14BB0, 0x82BB0
BLITTERS = {0x5CAAC: "caac", 0x5D5A1: "d5a1"}
RESOLVER = 0x1FC34


def call_sites(target):
    out, i = [], LO
    while True:
        i = data.find(b"\xe8", i + 1, HI)
        if i < 0:
            break
        rel = int.from_bytes(data[i + 1:i + 5], "little", signed=True)
        if (i + 5 + rel) & 0xFFFFFFFF == target:
            out.append(i)
    return out


def analyse(site, back=96):
    """decode a window before the call; collect slot globals + pushed imms."""
    start = max(site - back, LO)
    slots, imms, resolver = [], [], False
    for ins in md.disasm(data[start:site + 5], start):
        if ins.mnemonic == "mov" and "word ptr [0x" in ins.op_str:
            for tok in ins.op_str.replace(",", " ").split():
                if tok.startswith("[0x") and tok.rstrip("]").isdigit() is False:
                    try:
                        v = int(tok.strip("[]"), 16)
                    except ValueError:
                        continue
                    if 0x6FD00 <= v <= 0x6FEE0 or v in (0x69D0, 0x69CE, 0x8957E):
                        slots.append(hex(v))
        if ins.mnemonic == "push" and ins.op_str.startswith("0x"):
            try:
                imms.append(int(ins.op_str, 16))
            except ValueError:
                pass
        if ins.mnemonic == "call" and ins.op_str.startswith("0x1fc34"):
            resolver = True
    return slots, imms, resolver


for tgt, tag in BLITTERS.items():
    sites = call_sites(tgt)
    print(f"=== FUN_{tgt:05x} ({tag}): {len(sites)} call sites")
    for s in sites:
        slots, imms, res = analyse(s)
        print(f"  {s:05x} slot={sorted(set(slots)) or '-'} resolver={res} imms={[hex(v) for v in imms[-6:]]}")
