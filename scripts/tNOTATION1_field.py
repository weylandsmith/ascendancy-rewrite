#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tNOTATION-1-AUDIT leg 4: does a given DS field have ANY writer at all?

Answers the exact question the tNOTATION-1 failure signature poses --
"field X reads 0 in N/N saves AND no absolute-address writer exists" -- by
enumerating, from the SAVE's runtime code bytes (ground truth, immune to the
restored-image notation split), every instruction in the code span that
mentions DS X in ANY addressing form:

  ABS       bare absolute  `mov eax, [0x248a54]`
  IDX       absolute on an index/base  `mov ax, [eax*2 + 0x2b1d60]`
  RELOCATED the same site as seen through the restored image's payload
              notation (image u32 == DS + 0x82bb0) -- reported so a reader can
              see what a link-time-notation census would and would not find.

Plus a save-side reading of the field across every available save, so "reads 0
in N/N saves" is measured rather than inherited.

Usage: tNOTATION1_field.py 0xa200c [0x9f100 ...]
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
DS_LIMIT = 0x82BB0
NON_STORE = {"cmp", "test", "scasb", "scasd", "fld", "fldenv", "fxam"}


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    if len(hs) != 1:
        raise RuntimeError(f"{path}: BDA header shift not unique ({hs})")
    return mem, hs[0]


def main():
    targets = [int(x, 16) for x in sys.argv[1:]]
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem, H = save_mem(fs[-1])
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    res = open(f"{ROOT}/work/ascend_restored.bin", "rb").read()
    print(f"code-span save={os.path.basename(fs[-1])} P0={p0:#x}")
    code = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    md = Cs(CS_ARCH_X86, CS_MODE_32)

    sites = collections.defaultdict(list)
    a = CODE_LO
    while a < CODE_HI:
        got = False
        for ins in md.disasm(bytes(code[a - CODE_LO:a - CODE_LO + 16]), a):
            got = True
            a = ins.address + ins.size
            s = ins.op_str
            m = re.search(r"\[([^\]]*?)0x([0-9a-f]{4,8})\]", s)
            if not m:
                continue
            base, v = m.group(1).strip(), int(m.group(2), 16)
            if not (DS <= v < DS + 0x200000):
                continue
            ds = v - DS
            raw = bytes(ins.bytes)
            pk = struct.pack("<I", v)
            first = s.split(",")[0]
            pos = raw.find(pk) if "[" in first else raw.rfind(pk)
            img = struct.unpack_from("<I", res, ins.address + pos)[0] \
                if pos >= 0 else None
            kind = "ABS" if base == "" else "IDX"
            wr = (ins.mnemonic not in NON_STORE
                  and ("[" in first or ins.mnemonic in
                       ("xchg", "xadd", "cmpxchg", "fstp", "fst")))
            sites[ds].append((ins.address, kind, "STORE" if wr else "load",
                              ins.mnemonic, s, img))
        if not got:
            a += 1

    print(f"code-span saves: 1 (P0 {p0:#x}); save-field census over "
          f"{len(fs)} saves in work/r1/playcap/save\n")
    for T in targets:
        hits = sites.get(T, [])
        n_img_kept = sum(1 for h in hits if h[5] == T)
        n_img_reloc = sum(1 for h in hits if h[5] == T + DS_LIMIT)
        print(f"== DS {T:#x} (linear {DS + T:#x}) ==")
        print(f"  runtime sites mentioning it : {len(hits)} "
              f"({sum(1 for h in hits if h[2]=='STORE')} STORE)")
        print(f"  image notation of those     : KEPT {n_img_kept}  "
              f"RELOCATED(+0x82bb0) {n_img_reloc}")
        for a_, kind, k, mn, ops, img in sorted(hits):
            print(f"    {a_:#07x} {kind:<3} {k:<5} {mn:<8} {ops}"
                  f"   image={img and hex(img)}")
        vals = collections.Counter()
        n = 0
        for f in fs:
            try:
                m2, h2 = save_mem(f)
            except RuntimeError:
                continue
            n += 1
            vals[struct.unpack_from("<I", m2, DS + T + h2)[0]] += 1
        print(f"  runtime u32 value across {n} saves: "
              + ", ".join(f"{k:#x}x{v}" for k, v in vals.most_common(6)))
        print()
    return 0


if __name__ == "__main__":
    sys.exit(main())
