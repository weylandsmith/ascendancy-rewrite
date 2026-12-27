#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tT377-MAGNETRON-POLARITY: decode the orderType-2 handler range gate
(0x4cb76..0x4cb99) and the planet-leg twin (0x4c831..0x4c91d) from the SAVE's
runtime code bytes, and prove the x87 predicate polarity by EXECUTION.

Same bias law as scripts/tP10SHIPL2_decode.py (measured, _wip_tP10SYSROW.md
F1/F4): code address v -> member index P0+H+v; jump-table blob at guest g ->
member g+H; table ENTRY value v -> code offset v-P0.

The ONE addition: the playcap ring writer rewrites save/*.sav continuously, so
"newest by mtime" can catch a half-written zip (BadZipFile, measured
2026-12-27). This loader takes the newest save that OPENS.

Usage (under /home/hrethric/tools/revenv/bin/python):
  tT377POL_decode.py dump START END
  tT377POL_decode.py fpu          # executed x87 polarity proof
EXIT 0 always.
"""
import glob
import os
import struct
import subprocess
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
DS = 0x242000
DS_LIMIT = 0x82BB0


def load():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime, reverse=True)
    for f in fs:
        try:
            mem = zipfile.ZipFile(f).read("Memory")
        except Exception:
            continue                       # ring writer mid-write
        hs = [h for h in range(0, 0x2000)
              if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
              and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
        if len(hs) == 1:
            H = hs[0]
            p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
            return mem, H, p0, os.path.basename(f)
    raise RuntimeError("no loadable save")


MEM, H, P0, SAVE = load()


def rt(addr, n):
    return MEM[P0 + H + addr: P0 + H + addr + n]


def annotate(ins):
    out = []
    for op in ins.operands:
        if op.type == 3 and op.mem.base == 0 and op.mem.index == 0:
            d = op.mem.disp & 0xFFFFFFFF
            if d >= DS:
                out.append(f"[DS {d - DS:#x}]")
            elif d >= DS_LIMIT:
                out.append(f"[DS {d - DS_LIMIT:#x}*(img)]")
            else:
                out.append(f"[{d:#x}?]")
        elif op.type == 2:
            v = op.imm & 0xFFFFFFFF
            if DS <= v < DS + 0x200000:
                out.append(f"imm->DS {v - DS:#x}")
    return out


def dump(lo, hi):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True   # annotate() needs operands (a mid-instruction
                      # disasm start yields insns without detail otherwise)
    code = rt(lo, hi - lo)
    n = 0
    for ins in md.disasm(code, lo):
        try:
            ann = annotate(ins)
        except Exception:
            ann = []
        tail = ("   ; " + " ".join(ann)) if ann else ""
        print(f"  {ins.address:05x}  {ins.bytes.hex():<16} {ins.mnemonic} "
              f"{ins.op_str}{tail}")
        n += 1
    print(f"# {n} lines ({SAVE} H={H:#x} P0={P0:#x}) 0x{lo:x}..0x{hi:x}")


X87 = r"""
#include <stdio.h>
#include <stdint.h>
/* The vendor leg verbatim: 0x4cb88 fild budget; 0x4cb8c fcomp dist;
   0x4cb90 fnstsw ax; 0x4cb92 sahf; 0x4cb93 jae PASS.
*/
static int lane_gate(int budget, float dist){
    uint8_t pass;
    __asm__ volatile(
        "fildl %2\n\t" "fcomps %3\n\t" "fnstsw %%ax\n\t" "sahf\n\t"
        "jae 1f\n\t" "movb $0, %b0\n\t" "jmp 2f\n" "1:\n\t" "movb $1, %b0\n" "2:\n\t"
        : "=&q"(pass) : "a"(0), "m"(budget), "m"(dist) : "cc","memory");
    return pass;
}
/* The accumulator form the vendor actually uses: acc init -1 (TRUE), the
   fail leg writes 0 (ebx=0 at 0x4cb95 after mov [esp+0x58],ebx). */
int main(void){
    struct { int budget; float dist; } c[] = {
        {1600, 4700.f}, {1600, 800.f}, {1600, 1600.f}, {1600, 1600.01f},
        {1600, 257.2f}, {1600, 4517.2f}, {0, 999999.f}
    };
    for (unsigned i = 0; i < sizeof c / sizeof *c; ++i)
        printf("budget=%d dist=%.2f -> jae PASS=%d (%s)\n", c[i].budget,
               (double)c[i].dist, lane_gate(c[i].budget, c[i].dist),
               lane_gate(c[i].budget, c[i].dist) ? "within max range"
                                                 : "beyond max range");
    return 0;
}
"""


def fpu():
    src = "/tmp/tT377POL_x87.c"
    with open(src, "w") as fh:
        fh.write(X87)
    # -m32 needs gcc-multilib headers (absent on this host, measured). Native
    # 64-bit is fine for the predicate: `fild m32`, `fcomp m32` and `sahf` are
    # all valid in long mode (only popf is not), so the flag semantics the
    # vendor sees are reproduced exactly.
    for arch in (["-m32"], []):
        r = subprocess.run(["gcc", *arch, "-O0", "-o", "/tmp/tT377POL_x87", src],
                           capture_output=True, text=True)
        if r.returncode == 0:
            print(f"# compiled ({' '.join(arch) or 'native 64-bit'})")
            break
        print(f"# gcc {' '.join(arch) or 'native'} failed: {r.stderr.strip()[:160]}")
    else:
        return 1
    return subprocess.run(["/tmp/tT377POL_x87"]).returncode


if __name__ == "__main__":
    args = sys.argv[1:]
    if args and args[0] == "fpu":
        sys.exit(fpu())
    if args and args[0] == "dump":
        args = args[1:]
    if len(args) >= 2:
        dump(int(args[0], 16), int(args[1], 16))
    else:
        print(__doc__)
