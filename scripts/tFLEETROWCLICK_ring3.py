#!/usr/bin/env python3
"""tFLEETROWCLICK W1b — read the RUNTIME bytes of the ring-A resolver jump
site (static 0x55e86) out of a save, and follow its operand to the live table.

Why: the file image at static 0x41220 is NOT a table of code pointers
(0xb08b0000, 0xfec10f8a ...) — docs/re/_wip_t309.md records that jmp-table
immediates are relocated in RAM, so the operand displacement of
`jmp DWORD PTR cs:[eax*4+disp32]` is itself patched at load. Read the opcode
bytes from the save image (guest linear = B + static, OQ-011) and resolve the
displacement from there.

Cross-checks the base law with the FLEETWND kind-jump template at static
0x51cb0 = {0x51fb5 x3, 0x51ff6, 0x52037} (tGATEOWNER F1).
"""
import os
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import r1_sav_scan as SS  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PAY = os.path.join(ROOT, "work", "ascend_restored.bin")


def show_table(mem, off, label, P0):
    row = struct.unpack_from("<9I", mem, off)
    print(f"    {label} @mem {hex(off)}:")
    for i, v in enumerate(row):
        tag = f"static {v - P0:#x}" if P0 + 0x1000 < v < P0 + 0x90000 else "not code-shaped"
        print(f"      code {i}: {v:#x} -> {tag}")


def main():
    pay = open(PAY, "rb").read()
    anch = SS.build_anchors(pay)
    for path in sys.argv[1:]:
        try:
            mem = zipfile.ZipFile(path).read("Memory")
        except Exception:
            continue
        votes, _ = SS.find_base(mem, anch)
        if not votes:
            continue
        B, nv = votes.most_common(1)[0]
        if nv < 5:
            continue
        P0 = B - 0x88
        tmpl = [struct.unpack_from("<I", mem, B + 0x51CB0 + i * 4)[0] for i in range(5)]
        ok = tmpl == [P0 + 0x51FB5] * 3 + [P0 + 0x51FF6, P0 + 0x52037]
        print(f"== {os.path.relpath(path, ROOT)} B={B:#x} P0={P0:#x} base_law_ok={ok}")
        for static, label in ((0x55E86, "ring-A resolver jmp"),
                              (0x52067, "FLEETWND kind jmp")):
            fb = pay[static:static + 8]
            rb = mem[B + static:B + static + 8]
            disp_f = struct.unpack_from("<I", rb, 4)[0]
            print(f"  {label} @{static:#x} file={fb.hex(' ')} ram={rb.hex(' ')} "
                  f"same={fb == rb} disp32={disp_f:#x}")
            # ram disp32 is a GUEST-LINEAR address (0x211100 == P0+0x51cb0, the
            # relocated FLEETWND table tGATEOWNER found at member 0x211188).
            # mem_off = B + static = B + (guest - P0) = guest + 0x88.
            off = disp_f - P0 + B
            if 0 <= off < len(mem) - 40:
                show_table(mem, off, f"guest {disp_f:#x}", P0)
        return


if __name__ == "__main__":
    main()
