#!/usr/bin/env python3
"""t631-SHIPLISTALIGN-B2: the +0x14bb0 DELTA — are unaligned code immediates
in work/ascend_restored.bin UNRELOCATED, and which decode is right?

FOUND THIS ITERATION (see docs/re/_wip_t631SHIPLISTALIGN.md F10): the PLANLIST
row-callback installer at 0x3b71c is `mov edx,0x25d4c` in the restored image
but `mov edx,0x1f9d4c` in the LIVE save (all 20 saves). 0x1f9d4c - P0 =
0x3a8fc = 0x25d4c + 0x14bb0. So either (H1) the restored image's unaligned
immediates are stale and the true target is live-P0 = 0x3a8fc, or (H2) the
base is off and the true target is live-P0-0x14bb0 = the file value 0x25d4c.

A census over payload 0x1000..0x62000 finds 71 sites where a differing u32's
live-decoded value is EXACTLY file_value + 0x14bb0, and ALL 71 sit at
offsets with off%4 != 0 (the restore only rewrites ALIGNED differing u32s —
r1_restore_sites.py docstring), while the 348 aligned differing u32s have
delta 0 (tautologically: the restore wrote them as live-P0).

DISCRIMINATOR (this script): a callback/data pointer must land on a real
target. Score each candidate target by (a) is it a function entry in
work/functions_full.tsv, (b) is its first byte a prologue opcode
(push ebx/ecx/esi/edi/ebp, sub esp, push eax), (c) does a linear disassembly
from it reach a `ret` within 200 bytes without an obviously bogus opcode,
and (d) is it 2-byte-misaligned-start garbage (and byte ptr [eax],al = the
classic padding signature). Report per-hypothesis scores over all 71 sites,
plus the specific PLANLIST case.
"""
import os
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import r1_sav_scan as SS  # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_restored.bin")
PUSH = {0x50, 0x51, 0x53, 0x55, 0x56, 0x57, 0x55}
md = Cs(CS_ARCH_X86, CS_MODE_32)


def fn_starts():
    st = set()
    for line in open(os.path.join(ROOT, "work", "functions_full.tsv")):
        p = line.split("\t")
        try:
            st.add(int(p[0], 16))
        except (ValueError, IndexError):
            pass
    return st


def score(pay, tgt):
    if not (0x1000 <= tgt < len(pay) - 0x200):
        return dict(entry=False, prologue=False, ret=False, junk=True)
    b = pay[tgt]
    entry = tgt in FNS
    prologue = b in PUSH or pay[tgt:tgt + 3] == b"\x83\xec" + bytes([pay[tgt + 2]])
    junk = pay[tgt:tgt + 2] == b"\x00\x00" or pay[tgt:tgt + 2] == b"\x20\x00\x00\x00"[:3]
    ret, bogus = False, 0
    try:
        for ins in md.disasm(pay[tgt:tgt + 200], tgt):
            if ins.mnemonic == "ret":
                ret = True
                break
            if ins.mnemonic in ("fisttp", "hlt", "lock", "arpl") or \
               ins.mnemonic.startswith(("rep", "bnd")):
                bogus += 1
    except Exception:
        bogus += 5
    return dict(entry=entry, prologue=bool(prologue), ret=ret,
                junk=junk, bogus=bogus)


FNS = fn_starts()


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    mem = zipfile.ZipFile(sys.argv[1]).read("Memory")
    votes, _ = SS.find_base(mem, anch)
    B, nv = votes.most_common(1)[0]
    P0 = B - 0x88
    print(f"B={B:#x} P0={P0:#x} votes={nv}/{len(anch)}")
    sites = []
    for off in range(0x1000, 0x62000 - 4):
        fv = struct.unpack_from("<I", pay, off)[0]
        lv = struct.unpack_from("<I", mem, B + off)[0]
        if fv == lv or not (0x1000 <= fv < 0x62000):
            continue
        d = lv - P0
        if not (0x1000 <= d < 0x62000):
            continue
        if d - fv == 0x14bb0:
            sites.append((off, fv, d))
    print(f"+0x14bb0 class: {len(sites)} sites")
    hA = dict(entry=0, prologue=0, ret=0, junk=0, bogus=0)
    hB = dict(entry=0, prologue=0, ret=0, junk=0, bogus=0)
    for off, fv, d in sites:
        a = score(pay, d)              # H1: live - P0
        b = score(pay, d - 0x14bb0)    # H2: live - P0 - 0x14bb0 (the file value)
        for k in hA:
            hA[k] += bool(a.get(k))
            hB[k] += bool(b.get(k))
    n = len(sites)
    print(f"H1 (target = live-P0)          : entry {hA['entry']}/{n} "
          f"prologue {hA['prologue']}/{n} reaches-ret {hA['ret']}/{n} "
          f"padding-junk {hA['junk']}/{n} bogus-insns {hA['bogus']}")
    print(f"H2 (target = live-P0-0x14bb0)  : entry {hB['entry']}/{n} "
          f"prologue {hB['prologue']}/{n} reaches-ret {hB['ret']}/{n} "
          f"padding-junk {hB['junk']}/{n} bogus-insns {hB['bogus']}")
    print("\nper-site (off, file, H1 target, H1 entry/prologue/ret, H2 target, H2 entry/prologue/ret):")
    for off, fv, d in sites[:80]:
        a = score(pay, d)
        b = score(pay, d - 0x14bb0)
        print(f"  {off:#07x} file={fv:#x} H1={d:#x} "
              f"{int(a['entry'])}{int(a['prologue'])}{int(a['ret'])} "
              f"H2={d-0x14bb0:#x} {int(b['entry'])}{int(b['prologue'])}{int(b['ret'])}")
    print("\nCONTROL: aligned differing sites (delta 0 by construction) — "
          "prologue rate of the restored decode:")
    n_al = pro_al = 0
    for off in range(0x1000, 0x62000 - 4):
        if off % 4:
            continue
        fv = struct.unpack_from("<I", pay, off)[0]
        lv = struct.unpack_from("<I", mem, B + off)[0]
        if fv == lv or not (0x1000 <= fv < 0x62000):
            continue
        n_al += 1
        pro_al += bool(score(pay, fv)["prologue"])
    print(f"  aligned sites with a code-range decoded value: {n_al}, "
          f"prologue at target: {pro_al}")


if __name__ == "__main__":
    main()
