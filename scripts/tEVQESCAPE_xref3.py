#!/usr/bin/env python3
"""tEVQ-ESCAPE v3: aligned xref census (fast).

For each byte occurrence of a disp32, walk forward from the nearest aligned
function anchor (Ghidra fn start or direct call/jmp target) and report the
instruction that actually covers those bytes, if that instruction's operands
use the disp as a base+disp32 memory displacement. Hits not covered by any
anchored decode are reported as UNANCHORED (data, or code reachable only
through a vtable with no anchor).

Usage: /home/hrethric/tools/revenv/bin/python scripts/tEVQESCAPE_xref3.py [disp32 ...]
"""
import bisect
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

PATH = "work/ascend_restored.bin"
FN_TSV = "work/functions_full.tsv"
LO, HI = 0x14BB0, 0x82BB0

data = open(PATH, "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True


def anchors():
    s = set()
    with open(FN_TSV) as fh:
        next(fh)
        for line in fh:
            p = line.split()
            if len(p) >= 2:
                s.add(int(p[0], 16))
    for a in range(LO, HI - 5):
        if data[a] in (0xE8, 0xE9):
            t = a + 5 + int.from_bytes(data[a + 1:a + 5], "little", signed=True)
            if LO <= t < HI:
                s.add(t)
    return sorted(s)


ANCH = anchors()


def decode_hit(i, disp):
    """Return (addr, mnemonic, op_str) if some anchored decode puts bytes at i
    inside an instruction referencing disp; else None."""
    k = bisect.bisect_right(ANCH, i) - 1
    for a in ANCH[max(0, k - 6):k + 1]:
        if not (LO <= a <= i):
            continue
        pos = a
        for _ in range(4000):
            if pos > i + 12:
                break
            seq = list(md.disasm(data[pos:pos + 16], pos))
            if not seq:
                break
            ins = seq[0]
            if ins.address <= i < ins.address + ins.size:
                for op in ins.operands:
                    if op.type == 3 and op.mem.disp == disp:
                        return (ins.address, ins.mnemonic, ins.op_str)
                return None
            pos += ins.size
    return None


def main(disps):
    print(f"anchors: {len(ANCH)}")
    for d in disps:
        pat = d.to_bytes(4, "little")
        real, unanchored = {}, []
        start = LO
        while True:
            i = data.find(pat, start, HI)
            if i < 0:
                break
            start = i + 1
            hit = decode_hit(i, d)
            if hit:
                real[hit[0]] = (hit[1], hit[2])
            else:
                unanchored.append(i)
        print(f"\n=== [base+0x{d:x}] ALIGNED refs: {len(real)} ===")
        for a in sorted(real):
            m, o = real[a]
            print(f"  {a:#07x}  {m}\t{o}")
        if unanchored:
            print(f"  UNANCHORED byte hits ({len(unanchored)}): "
                  + ", ".join(f"{u:#x}" for u in unanchored))


if __name__ == "__main__":
    main([int(a, 16) for a in sys.argv[1:]] or [0x489E, 0x48A2, 0x484C4])
