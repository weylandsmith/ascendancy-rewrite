#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tCOSPUMPSCALE_f4.py — MEASURE every constant the pump-scale arms read,
RESOLVING LOAD-TIME FIXUPS FIRST.

THE TRAP (docs/re/_wip_tRESWINKEY.md F1, re-confirmed this iteration):
work/ascend_restored.bin shows the *file* displacement for x87 pool operands.
work/fixup_sites.tsv rows are `disp_file_offset<TAB>file_value<TAB>runtime_
linear<TAB>patched_from<TAB>kind`: where a row exists, the 4 bytes at
disp_file_offset are REWRITTEN at load to `runtime_linear` (= 0x242000 +
ds-pool offset), so the file immediate (e.g. 0x83ae5) is NOT what the
instruction reads at runtime (ds:0xf35). Reading the file value yields garbage
or zero. Hence: resolve each operand through fixup_sites.tsv, then read the
ds-pool offset from the save's Memory member.

Roles (D46) of the arms whose operands are measured:
  TRIGGER   msg-3 scancode arms: reswin 0x479e1/0x47a1c, cosmos 0x275b0/0x275e4;
            BatModeWnd msg 12/13 arms 0x1af85/0x1afb5
  PREDICATE the guard operands (HI/LO)   RESOLVER the fstp [0x9f108] stores

Usage: tCOSPUMPSCALE_f4.py [save-dir ...]   (exit 0 always)
"""
import os, struct, sys, zipfile
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
IMG = os.path.join(HERE, "..", "work", "ascend_restored.bin")
FIX = os.path.join(HERE, "..", "work", "fixup_sites.tsv")
D_BASE = 0x242000
DATA = open(IMG, "rb").read()

# (label, disp_file_offset) — offset of the 4-byte displacement operand,
# i.e. instruction address + 2 for these x87 memory forms (opcode, modrm, disp32)
SITES = [
    # shared global itself
    ("scale@0x9f108",  0x275e6),   # cosmos '=' fld [0x9f108] (no fixup row)
    # reswin '-' arm 0x479e1 / '=' arm 0x47a1c
    ("res_LO",         0x479e9),   # fcomp qword [0x24fc]
    ("res_MULTDN",     0x47a00),   # fmul qword [0x850b4] -> fixup ds:0x2504
    ("res_HI",         0x47a24),   # fcomp dword [0x850a0] -> fixup ds:0x24f0
    ("res_MULTUP",     0x47a39),   # fmul qword [0x24f4]
    # cosmos '-' arm 0x275b0 / '=' arm 0x275e4
    ("cos_LO",         0x275b8),   # fcomp qword [0x83ae5] -> fixup ds:0xf35
    ("cos_MULTDN",     0x275cf),   # fmul qword [0xf3d]
    ("cos_HI",         0x275ec),   # fcomp dword [0x83ad9] -> fixup ds:0xf29
    ("cos_MULTUP",     0x27601),   # fmul qword [0xf2d]
    # BatModeWnd msg12 arm 0x1af85 / msg13 arm 0x1afb5
    ("bat_LO",         0x1af8d),   # fcomp qword [0x43e]
    ("bat_MULTDN",     0x1afa0),   # fmul qword [0x82ff6] -> fixup ds:0x446
    ("bat_HI",         0x1afbd),   # fcomp dword [0x432]
    ("bat_MULTUP",     0x1afce),   # fmul qword [0x436]
    # zoom step fn 0x1ce68: clamp +-50, x0.01, x scale
    ("zoom_CLAMP",     0x1ce7a),   # fcomp dword [0x4e0]
    ("zoom_NCLAMP",    0x1ce93),   # fcomp dword [0x4e4]
    ("zoom_STEP",      0x1ceaa),   # fmul dword [0x4e8]
    ("zoom_SCALE",     0x1ceb0),   # fmul dword [0x9f108] (fixup row -> same)
    # 4th delta reader 0x28428 guards on [win+0x57a]
    ("p28428_lo",      0x2843a),   # fcomp dword [0xfb0]
    ("p28428_hi",      0x2844f),   # fcomp dword [0xfb4]
]

def load_fixups():
    """disp_file_offset -> (runtime_linear, file_value, kind)"""
    out = {}
    with open(FIX) as fh:
        for line in fh:
            f = line.rstrip("\n").split("\t")
            if len(f) < 4:
                continue
            try:
                out[int(f[0], 16)] = (int(f[2], 16), int(f[1], 16), f[4] if len(f) > 4 else "?")
            except ValueError:
                continue
    return out

def operand(label, off, fix):
    """Return (kind, ds_pool_offset_or_None, runtime_linear_or_None, file_imm)."""
    file_imm = int.from_bytes(DATA[off:off + 4], "little")
    if off in fix:
        rt, fv, kind = fix[off]
        pool = rt - D_BASE if rt >= D_BASE else None
        return kind, pool, rt, file_imm, fv
    # no fixup row: the immediate IS the ds-pool offset (payload-relative)
    return "raw", file_imm, D_BASE + file_imm, file_imm, file_imm

def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]

def main():
    dirs = [a for a in sys.argv[1:] if not a.startswith("-")] or \
           ["work/r1/playcap/save"]
    fix = load_fixups()
    print("# operand resolution (file imm -> runtime operand)")
    resolved = []
    for label, off in SITES:
        kind, pool, rt, imm, fv = operand(label, off, fix)
        # operand width from the x87 opcode byte (2 before the disp32):
        # DC /n = qword (f64), D8 /n = dword (f32)
        opc = DATA[off - 2]
        w = "f64" if opc == 0xDC else ("f32" if opc in (0xD8, 0xD9) else f"op{opc:02x}")
        resolved.append((label, off, kind, pool, rt, imm, w))
        print(f"  {label:15s} disp@{off:x} op={opc:02x} {w:3s} file_imm={imm:#x} "
              f"{'FIXUP->' if kind != 'raw' else 'raw   '} runtime={rt:#x} ds={pool if pool is not None else '?'}")
    hist = Counter()
    rows = []
    n = 0
    for d in dirs:
        for root, _, files in os.walk(d):
            for fn in sorted(files):
                if not fn.endswith(".sav"):
                    continue
                p = os.path.join(root, fn)
                try:
                    with zipfile.ZipFile(p) as z:
                        if "Memory" not in z.namelist():
                            continue
                        mem = z.read("Memory")
                except Exception as e:
                    rows.append((p, "ERR", str(e)[:60])); continue
                hs = bda_h(mem)
                if len(hs) != 1:
                    rows.append((p, "H?", str(hs))); continue
                h = hs[0]
                try:
                    vals = []
                    for label, off, kind, pool, rt, imm, w in resolved:
                        fmt = "<d" if w == "f64" else "<f"
                        # runtime_linear already INCLUDES the 0x242000 pool
                        # base (OQ-011: linear = 0x242000 + ds_off); a guest
                        # linear L lives at Memory-member offset L + H.
                        vals.append(struct.unpack_from(fmt, mem, rt + h)[0])
                except struct.error as e:
                    rows.append((p, "OOB", str(e))); continue
                n += 1
                hist[tuple(vals)] += 1
    names = [r[0] for r in resolved]
    print(f"\n# reads: {n} saves   distinct value-tuples: {len(hist)}")
    for vals, cnt in hist.most_common():
        print(f"  n={cnt:4d}  " + "  ".join(f"{nm}={v!r}" for nm, v in zip(names, vals)))
    for p, kind, msg in rows[:10]:
        print(f"  SKIP {kind} {p} {msg}")
    if rows:
        print(f"  (total skipped {len(rows)})")
    return 0

sys.exit(main())
