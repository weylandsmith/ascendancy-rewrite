#!/usr/bin/env python3
"""t631-RSHOVER: disassemble the reswin msg handler 0x47614.. from LIVE save
bytes (the restored image differs in this region - RSART F1 pitfall)."""
import os, sys, zipfile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, ROOT + "/scripts")
import r1_sav_scan as SS

sav = sys.argv[1] if len(sys.argv) > 1 else ROOT + "/work/r1/playcap/save/46.sav"
lo = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x47614
hi = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x47e00
outp = sys.argv[4] if len(sys.argv) > 4 else "/tmp/reswin_handler_live.asm"

mem = zipfile.ZipFile(sav).read("Memory")
pay = open(ROOT + "/work/ascend_restored.bin", "rb").read()
votes, _ = SS.find_base(mem, SS.build_anchors(pay))
B = votes.most_common(1)[0][0]
md = Cs(CS_ARCH_X86, CS_MODE_32)
lines = [f"{i.address:x}:\t{i.mnemonic} {i.op_str}"
         for i in md.disasm(mem[B + lo:B + hi], lo)]
open(outp, "w").write("\n".join(lines) + "\n")
print("BASE", hex(B), "lines", len(lines), "->", outp)
# diff against the restored image over the same range
diff = sum(1 for a, b in zip(mem[B + lo:B + hi], pay[lo:hi]) if a != b)
print("bytes differing vs restored image in range:", diff)
