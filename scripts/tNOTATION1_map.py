#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tNOTATION-1-AUDIT: restored-image notation map, built from RUNTIME bytes.

WHY (docs/BLOCKED.md pitfall tNOTATION-1): work/ascend_restored.bin carries
data-segment immediates in TWO notations at once --

  RELOCATED site : image value = rv - P0 = 0x82bb0 + DS_off   (payload-file
                   offset notation, payload 0x82bb0 <-> DS 0)
  KEPT site      : image value = DS_off                       (link-time)

so any census that scans the restored image for `disp32 == DS_off` finds ONLY
the kept sites and reports the relocated ones as "no writer exists". Both
halves of the classic failure signature ("field X reads 0 in N/N saves AND no
absolute-address writer for X") are this one artifact until a runtime-byte
decode says otherwise.

METHOD (the only sound one, and a finding in itself): instruction boundaries
come from the SAVE's runtime code bytes, NEVER from a linear disassembly of the
restored image. Measured this task: a linear capstone walk of
work/ascend_restored.bin over the code span lands on only 4592 absolute-form
sites and MISSES known-real ones (0x47dcd `mov cl,[0x7458e]`, 0x54c1e
`mov si,[0x6a54]`) because r1_restore_sites.py rewrites aligned u32s wherever
they differ -- including ones that are not instruction immediates -- so the
image's byte stream desynchronises a linear decode. The runtime bytes are the
loader's own output and decode cleanly. So: decode from the save, then read the
u32 sitting at that instruction's disp32 field IN THE IMAGE and classify it.

  image u32 == runtime DS offset            -> KEPT
  image u32 == runtime DS offset + 0x82bb0  -> RELOCATED (invisible to a
                                               link-time-notation scan)
  anything else                             -> ANOMALY (printed)

BASE-RELATIVE displacements (`[ebx + 0x1c0]`) are EXCLUDED: such a disp is a
record field offset, never a loader fixup target, so the two-notation bug
cannot touch it. That is why the [base+disp] write censuses
(r1_t86/r1_t106/r1_t107/r1_0x54_writer_sweep) are immune by construction and
the absolute-disp ones (r1_t108_disp32_audit) are exposed.

Usage:
  tNOTATION1_map.py                     # whole-code-span notation census
  tNOTATION1_map.py 0x6a54 0x9f100 ...  # per-DS-target audit (the question a
                                        # suspect census's target needs)
  tNOTATION1_map.py --reloc-list        # list every DS offset with >=1
                                        # RELOCATED site = the false-zero set
EXIT 0 always (descriptive).
"""
import glob
import os
import re
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
PAYLOAD = f"{ROOT}/work/ascend_payload.bin"
RESTORED = f"{ROOT}/work/ascend_restored.bin"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0        # obj0 code span (OQ-011 law)
DS = 0x242000                              # data segment guest linear
DS_LIMIT = 0x82BB0                         # payload file offset of DS:0


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def p0_from(mem, H):
    """P0 from the window-class vtable at DS 0x5af0 (entry0 == P0+0x2b3cc)."""
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    if struct.unpack_from("<I", mem, DS + 0x5AF0 + 4 + H)[0] != p0 + 0x30D08:
        raise SystemExit("selftest failed: window-class vtable anchor mismatch")
    return p0


def runtime_ds(v, p0):
    """Decode an ABSOLUTE immediate from RUNTIME code bytes -> DS offset."""
    if DS <= v < DS + 0x200000:
        return v - DS
    if v >= p0 and (v - p0) >= DS_LIMIT:
        return v - p0 - DS_LIMIT
    if v < DS_LIMIT:
        return v            # link-time value left unrelocated at runtime too
    return None


def runtime_sites(rcode, p0):
    """[{addr, disp_off (payload-file offset of the disp32 field), ds, mn, ops}]
    for every ABSOLUTE-form memory operand in the code span, decoded from the
    save's runtime bytes. Absolute-form = capstone renders it `ptr [0xADDR]`
    with no base register; `[eax + 0xADDR]` forms are record offsets and are
    skipped (immune to the notation bug by construction)."""
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    out = []
    a = CODE_LO
    while a < CODE_HI:
        got = False
        for ins in md.disasm(bytes(rcode[a - CODE_LO:a - CODE_LO + 16]), a):
            got = True
            a = ins.address + ins.size
            s = ins.op_str
            if "ptr [" not in s:
                continue
            i = s.index("ptr [") + 5
            if not s[i:].startswith("0x"):
                continue                       # base-relative: immune
            m = re.search(r"\[0x([0-9a-f]+)\]", s)
            if not m:
                continue
            v = int(m.group(1), 16)
            ds = runtime_ds(v, p0)
            if ds is None:
                continue
            # Locate the disp32 inside the instruction bytes. For an absolute
            # form there is no ModRM/SIB, so the disp32 sits immediately after
            # the opcode(s); when an immediate operand also equals v (e.g.
            # `cmp dword ptr [X], X`) the disp is the FIRST occurrence, and
            # when the memory operand is the source the disp is the LAST.
            raw = bytes(ins.bytes)
            packed = struct.pack("<I", v)
            mem_is_dst = "ptr [" in s.split(",")[0]
            pos = raw.find(packed) if mem_is_dst else raw.rfind(packed)
            if pos < 0:
                continue
            out.append({"addr": ins.address, "disp_off": ins.address + pos,
                        "ds": ds, "mn": ins.mnemonic, "ops": s,
                        "store": store_side(s)})
        if not got:
            a += 1
    return out


def store_side(op_str):
    """'STORE' if the memory operand is the destination (first operand)."""
    first = op_str.split(",")[0].strip()
    return "STORE" if "ptr [" in first else "load"


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    list_reloc = "--reloc-list" in sys.argv
    targets = [int(x, 16) for x in args]
    pay = open(PAYLOAD, "rb").read()
    res = open(RESTORED, "rb").read()
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    hs = bda_h(mem)
    if len(hs) != 1:
        raise SystemExit(f"H not unique: {hs}")
    H = hs[0]
    p0 = p0_from(mem, H)
    print(f"save={os.path.basename(fs[-1])} H={H:#x} P0={p0:#x} "
          f"(DS:0 linear {p0 + DS_LIMIT:#x})")

    rcode = mem[p0 + H + CODE_LO: p0 + H + CODE_HI]
    sites = runtime_sites(rcode, p0)

    kept = reloc = anom = 0
    anomalies = []
    reloc_ds = {}
    for s in sites:
        s["img"] = struct.unpack_from("<I", res, s["disp_off"])[0]
        s["payload"] = struct.unpack_from("<I", pay, s["disp_off"])[0]
        if s["img"] == s["ds"]:
            s["note"] = "KEPT"
            kept += 1
        elif s["img"] == s["ds"] + DS_LIMIT:
            s["note"] = "RELOCATED"
            reloc += 1
            reloc_ds.setdefault(s["ds"], []).append(s)
        else:
            s["note"] = "ANOMALY"
            anom += 1
            if len(anomalies) < 25:
                anomalies.append(s)
    print("\n== ABSOLUTE-disp notation census, runtime boundaries "
          f"[{CODE_LO:#x},{CODE_HI:#x}) ==")
    print(f"absolute-form sites in the code span : {len(sites)}")
    print(f"  image KEPT (link-time DS offset)   : {kept}")
    print(f"  image RELOCATED (DS + 0x82bb0)     : {reloc}")
    print(f"  ANOMALY (neither notation)         : {anom}")
    for s in anomalies:
        print(f"  ANOM {s['addr']:#x} img={s['img']:#x} "
              f"payload={s['payload']:#x} ds={s['ds']:#x} {s['ops']}")
    tot = kept + reloc
    if tot:
        print(f"FALSE-ZERO RATE for a link-time-notation absolute-disp scan: "
              f"{reloc}/{tot} = {100.0 * reloc / tot:.1f}% of sites, "
              f"{len(reloc_ds)} distinct DS fields, "
              f"{sum(1 for s in sites if s['note']=='RELOCATED' and s['store']=='STORE')} "
              f"of them STORE sites")

    if list_reloc:
        print("\n== FALSE-ZERO HAZARD SET (DS fields with >=1 relocated site) ==")
        for ds in sorted(reloc_ds):
            ss = reloc_ds[ds]
            nst = sum(1 for s in ss if s["store"] == "STORE")
            print(f"  DS {ds:#x} lin {DS + ds:#x}  {len(ss)} site(s) "
                  f"({nst} store) @ " +
                  ", ".join(f"{s['addr']:#x}{'' if s['store']=='STORE' else 'l'}"
                            for s in ss[:10]) +
                  (" ..." if len(ss) > 10 else ""))

    for T in targets:
        hits = [s for s in sites if s["ds"] == T]
        n_img_ds = sum(1 for s in sites if s["img"] == T)
        n_img_pay = sum(1 for s in sites if s["img"] == T + DS_LIMIT)
        print(f"\n== TARGET DS {T:#x} (linear {DS + T:#x}) ==")
        print(f"  runtime sites (GROUND TRUTH)      : {len(hits)} "
              f"({sum(1 for s in hits if s['store']=='STORE')} store)")
        print(f"  image reads ==DS at those sites   : {n_img_ds}"
              f"   <- a link-time census finds these")
        print(f"  image reads ==DS+0x82bb0          : {n_img_pay}"
              f"   <- the half it MISSES")
        for s in sorted(hits, key=lambda s: s["addr"]):
            rewrote = "*" if s["payload"] != s["img"] else " "
            print(f"    {s['addr']:#07x} {rewrote}{s['store']:<5} "
                  f"{s['mn']:<8} {s['ops']:<38} img={s['img']:#x} {s['note']}")
        if hits:
            print(f"  (' *' = r1_restore_sites rewrote that u32: "
                  f"{sum(1 for s in hits if s['payload'] != s['img'])}"
                  f"/{len(hits)})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
