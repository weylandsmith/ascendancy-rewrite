#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tNOTATION-1-AUDIT leg 2: build the runtime-ground-truth ABSOLUTE-SITE TABLE.

Decodes the code span from a SAVE's runtime bytes (loader output = ground
truth), records for every absolute-form memory operand:
    addr, true DS offset, the u32 the RESTORED IMAGE carries at that disp32
    field, load/store, disasm text
and writes work/tNOTATION1_sites.tsv. This table is what adjudicates whether a
data address V >= 0x82bb0 cited in docs/re is (a) a genuine DS offset or
(b) payload-file notation for DS V-0x82bb0 (the tNOTATION-1 ambiguity).

Run under /home/hrethric/tools/revenv/bin/python (capstone lives there).
"""
import glob
import json
import os
import re
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000
DS_LIMIT = 0x82BB0


NON_STORE_MNEM = {"cmp", "test", "scasb", "scasd", "repe", "repne"}


def is_store(mnem, mem_is_first_operand):
    """True iff the memory operand is written. cmp/test never write; xchg does
    (both sides); everything else with the memory operand as destination
    writes. Fixes the naive 'first operand has ptr [' test, which counted
    `cmp dword ptr [X], 0` as a store."""
    if mnem in NON_STORE_MNEM:
        return False
    if mnem in ("xchg", "xchg8b", "cmpxchg", "cmpxchg8b", "xadd"):
        return True
    return mem_is_first_operand


def main():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    res = open(f"{ROOT}/work/ascend_restored.bin", "rb").read()
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    sites = []
    a = CODE_LO
    while a < CODE_HI:
        got = False
        for ins in md.disasm(bytes(code[a - CODE_LO:a - CODE_LO + 16]), a):
            got = True
            a = ins.address + ins.size
            s = ins.op_str
            if "ptr [" not in s:
                continue
            i = s.index("ptr [") + 5
            if not s[i:].startswith("0x"):
                continue                       # base-relative: notation-immune
            m = re.search(r"\[0x([0-9a-f]+)\]", s)
            if not m:
                continue
            v = int(m.group(1), 16)
            if DS <= v < DS + 0x200000:
                ds = v - DS
            elif v < DS_LIMIT:
                ds = v
            elif v >= p0 and (v - p0) >= DS_LIMIT:
                ds = v - p0 - DS_LIMIT
            else:
                continue
            raw = bytes(ins.bytes)
            pk = struct.pack("<I", v)
            memdst = "ptr [" in s.split(",")[0]
            pos = raw.find(pk) if memdst else raw.rfind(pk)
            if pos < 0:
                continue
            img = struct.unpack_from("<I", res, ins.address + pos)[0]
            sites.append({"addr": ins.address, "ds": ds, "img": img,
                          "store": 1 if is_store(ins.mnemonic, memdst) else 0,
                          "mn": ins.mnemonic, "ops": s})
        if not got:
            a += 1
    out = f"{ROOT}/work/tNOTATION1_sites.tsv"
    with open(out, "w") as f:
        f.write("addr\tds\timage_disp\tnotation\tkind\tmnem\top_str\n")
        for s in sites:
            note = ("KEPT" if s["img"] == s["ds"] else
                    "RELOCATED" if s["img"] == s["ds"] + DS_LIMIT else "OTHER")
            f.write(f"{s['addr']:#x}\t{s['ds']:#x}\t{s['img']:#x}\t{note}\t"
                    f"{'STORE' if s['store'] else 'load'}\t{s['mn']}\t"
                    f"{s['ops']}\n")
    json.dump({"save": os.path.basename(fs[-1]), "H": H, "P0": p0,
               "n_sites": len(sites)},
              open(f"{ROOT}/work/tNOTATION1_sites.meta.json", "w"), indent=1)
    n_kept = sum(1 for s in sites if s["img"] == s["ds"])
    n_rel = sum(1 for s in sites if s["img"] == s["ds"] + DS_LIMIT)
    print(f"{len(sites)} absolute sites -> {out}")
    print(f"KEPT {n_kept}  RELOCATED {n_rel}  OTHER {len(sites)-n_kept-n_rel}")
    hi = [s for s in sites if s["ds"] >= DS_LIMIT]
    print(f"sites with TRUE DS >= 0x82bb0: {len(hi)} "
          f"(distinct DS {len(set(s['ds'] for s in hi))}); "
          f"notation KEPT {sum(1 for s in hi if s['img']==s['ds'])} "
          f"RELOC {sum(1 for s in hi if s['img']==s['ds']+DS_LIMIT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
