#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tRESWINKEY_f4b.py — are the Z/X arm displacement immediates FIXUP-PATCHED at
runtime, or do they read raw ds-relative addresses into conventional memory?

The aligned-u32 fixup table (work/fixup_sites.tsv) lists 0x47a00 (the Z-arm
fmul disp, file 0x2504 -> rv 0x244504) and 0x47a24 (the X-arm guard disp,
file 0x24f0 -> rv 0x2444f0), but NOT the Z-arm guard disp at 0x479e9 nor the
X-arm fmul disp at 0x47a39 — both are 4-byte-UNALIGNED (0x...9 / 0...9), so
the aligned scanner cannot see them. Read the runtime CODE BYTES at those four
displacements from a save and compare against the file image.

If patched -> runtime reads the ds constant pool (0x242000+D): HI=10.0,
MULT_X=1.25, LO=0.1, MULT_Z=0.8 (measured 40/40 saves by tRESWINKEY_f4.py).
If unpatched -> the vendor reads guest-linear 0x24f4/0x24fc (conventional low
memory) and the arms are dead/garbage in the shipped game.
"""
import os, struct, sys, zipfile

SITES = {  # payload offset of the 4-byte displacement -> (label, file u32)
    0x479e9: ("Z-arm guard fcomp qword", 0x24fc),
    0x47a00: ("Z-arm fmul qword",        0x2504),
    0x47a24: ("X-arm guard fcomp dword", 0x24f0),
    0x47a39: ("X-arm fmul qword",        0x24f4),
}
D_BASE = 0x242000
PAY = open("work/ascend_payload.bin", "rb").read()

def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]

def find_base(mem, pay):
    # reuse anchor voting from r1_sav_scan
    sys.path.insert(0, "scripts")
    from r1_sav_scan import build_anchors, find_base as fb
    return fb(mem, build_anchors(pay))

def main():
    dirs = sys.argv[1:] or ["work/r1/playcap/save"]
    seen = 0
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
                except Exception:
                    continue
                hs = bda_h(mem)
                if len(hs) != 1:
                    continue
                h = hs[0]
                votes, _ = find_base(mem, PAY)
                if not votes:
                    continue
                B = votes.most_common(1)[0][0]
                P0 = B - h
                print(f"\n{p}  B={hex(B)} H={hex(h)} P0={hex(P0)}")
                for off, (label, filev) in sorted(SITES.items()):
                    rt = struct.unpack_from("<I", mem, B + off)[0]
                    fv = struct.unpack_from("<I", PAY, off)[0]
                    patched = rt != fv
                    tgt = None
                    if patched and P0 <= rt < P0 + 0x8cc83:
                        tgt = rt - P0
                    val = ""
                    if patched:
                        # read the constant it now points at (guest linear)
                        try:
                            f32 = struct.unpack_from("<f", mem, rt + h)[0]
                            f64 = struct.unpack_from("<d", mem, rt + h)[0]
                            val = f" f32={f32!r} f64={f64!r}"
                        except Exception:
                            pass
                    print(f"  disp@{off:#x} {label:22s} file={fv:#x} runtime={rt:#x} "
                          f"{'PATCHED' if patched else 'unpatched'}"
                          f"{' -> payload '+hex(tgt) if tgt is not None else ''}{val}")
                seen += 1
                if seen >= 3:
                    return
main()
