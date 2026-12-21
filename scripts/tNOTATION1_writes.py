#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tNOTATION-1-AUDIT leg 3: RUNTIME-BYTE [base+disp] WRITE CENSUS.

The banked [reg+DISP] writer censuses (r1_t86_write_census.py,
r1_t106_writers.py, r1_t107_writers_full.py, r1_0x54_writer_sweep.py) enumerate
opcode encodings by hand and verify each candidate is an instruction boundary
by disassembling work/ascend_restored.bin. Two liabilities:
  (1) tNOTATION-1 notation bug: NOT applicable — a [base+disp] displacement is
      a record FIELD offset, never a loader fixup target, so the restore script
      has nothing to rewrite there.
  (2) BOUNDARY VERIFICATION on the restored image IS unsafe: r1_restore_sites
      rewrites every differing aligned u32, including ones inside instructions,
      so a linear decode of the image desyncs (measured: 53 sites where image
      bytes != payload bytes inside instruction bodies, and a linear image walk
      misses known-real absolute sites). A hand-enumerated opcode list can also
      simply omit a family (INC/DEC/shifts/NEG/NOT/XCHG/POP r/m, group-1 forms).

This tool replaces both by decoding the SAVE's runtime code bytes (loader
output = ground truth) and reporting every instruction whose memory operand is
[base+DISP] (any scale/index/mod form) and which WRITES it. No opcode
enumeration, so no blind spot by construction.

Usage: tNOTATION1_writes.py 0x54 0x1c0 0xa7 ...
EXIT 0 always.
"""
import collections
import glob
import os
import re
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
NON_STORE = {"cmp", "test", "scasb", "scasd", "fld", "fldenv", "fxam",
             "fnstsw_rd"}
# FPU loads read memory; FPU stores write it.
FPU_READ = {"fld", "fldenv", "fxam"}


DISP_RE = re.compile(r"\[([^\]]*?)([+-])\s*0x([0-9a-f]+)\]")


def disp_of(ins):
    """(disp, is_record_field). Parsed from operand TEXT (ins.disp needs
    detail=True and is ambiguous). A disp32 that resolves to a valid DS
    address (bare `[0xADDR]`, or an index/base form like `[eax*2 + 0x2b1d60]`
    whose disp is an absolute address) is a RELOCATION TARGET and therefore
    exposed to the tNOTATION-1 notation bug -> is_record_field False. A small
    disp on a register base (`[esi + 0xa7]`) is a record field offset, which
    the loader never relocates -> True."""
    m = DISP_RE.search(ins.op_str)
    if not m:
        return None
    base, sign, hexv = m.group(1).strip(), m.group(2), int(m.group(3), 16)
    disp = -hexv if sign == "-" else hexv
    if base == "" and sign == "+":
        return disp, False            # bare absolute
    if hexv >= 0x10000:
        return disp, False            # absolute address on an index/base
    return disp, True


def decode_span(code):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    out = []
    a = CODE_LO
    while a < CODE_HI:
        got = False
        for ins in md.disasm(bytes(code[a - CODE_LO:a - CODE_LO + 16]), a):
            got = True
            out.append(ins)
            a = ins.address + ins.size
        if not got:
            a += 1
    return out


def main():
    targets = {int(x, 16) for x in sys.argv[1:]}
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    print(f"save={os.path.basename(fs[-1])} P0={p0:#x}")
    ins = decode_span(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
    print(f"runtime-decoded insns in [{CODE_LO:#x},{CODE_HI:#x}): {len(ins)}")

    wr = collections.defaultdict(list)
    rd = collections.defaultdict(list)
    undecoded = 0
    for i in ins:
        if not i.mnemonic:
            undecoded += 1
            continue
        d = disp_of(i)
        if d is None:
            continue
        disp, record_field = d
        if not record_field:
            # absolute-address operand: normalise linear -> DS offset so both
            # notations collapse onto one key
            v = disp
            if DS <= v < DS + 0x200000:
                disp = v - DS
            elif v >= p0 and (v - p0) >= 0x82BB0:
                disp = v - p0 - 0x82BB0
        if disp not in targets:
            continue
        first = i.op_str.split(",")[0].strip()
        mem_first = "[" in first
        # base register of the memory operand. esp-forms are STACK SLOTS and
        # share disp values by accident, so they are reported separately.
        # NOTE: ebp is NOT excluded -- this compiler uses ebp as a struct base
        # too (e.g. 0x37bb9 `mov byte ptr [ebp+0xccb],2` writes a UI-record
        # field), so dropping ebp would silently drop real record writes.
        mb = re.search(r"\[\s*(e?[a-z]+)(?:\s*\*|\s|\+|\-|\])", i.op_str)
        base = mb.group(1) if mb else "?"
        rec = (i.address, i.mnemonic, i.op_str, base)
        if i.mnemonic in NON_STORE or i.mnemonic in FPU_READ:
            rd[disp].append(rec)
        elif mem_first or i.mnemonic in ("xchg", "xadd", "cmpxchg", "fstp",
                                         "fst", "movabs"):
            wr[disp].append(rec)
        else:
            rd[disp].append(rec)
    print(f"undecoded (data-in-code) gaps skipped: {undecoded}\n")
    for t in sorted(targets):
        w, r = wr[t], rd[t]
        stack = [x for x in w if x[3] == "esp"]
        nw = [x for x in w if x[3] != "esp"]
        fam = collections.Counter(x[1] for x in nw)
        print(f"== disp +0x{t:x} : {len(nw)} record writes "
              f"(+{len(stack)} esp stack-slot writes excluded), "
              f"{len(r)} read/cmp"
              f"{('   families: ' + ', '.join(f'{k}={v}' for k, v in sorted(fam.items()))) if fam else ''}")
        for a, mn, ops, base in sorted(nw):
            print(f"   WRITE {a:#07x} [{base:<4} {mn:<8} {ops}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
