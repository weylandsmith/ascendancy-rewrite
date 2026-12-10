#!/usr/bin/env python3
"""tSYS2-DETAIL-2 F5: resolve the grey-row INK/TINT data addresses the
detail-row painter 0x15428 reads, using the FIXUP TABLE as the authority on
each operand's runtime address (the disassembly shows un-fixed-up operands;
work/fixup_sites.tsv pairs file_u32 with the runtime u32 read from a capture).

Sites (recursive-descent disasm of 0x15428 this session):
  0x15503  movzx esi, byte [0x7458e]      imm at 0x15505   (current race)
  0x15519  mov al, [eax*2 + 0x12e18]      imm at 0x1551c   (T18 team-colour)
  0x15588  call 0x21a20 -> mov eax,[ecx*4+0x10ba8] imm at 0x21a54  (DIM table)
  0x15495  mov eax, [0x48c33]             imm at 0x15497   (tint global)
Then read the RUNTIME bytes at the fixup-resolved addresses in every banked
save, and report the normal ink (0x13+4*T18) and grey ink (0x13+dim[T18]).
"""
import csv
import glob
import struct
import sys
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"
sys.path.insert(0, ROOT + "/scripts")
from r1_sav_scan import build_anchors, find_base  # noqa: E402

pay = open(ROOT + "/work/ascend_payload.bin", "rb").read()
rows = list(csv.DictReader(open(ROOT + "/work/fixup_sites.tsv"), delimiter="\t"))
by_off = {int(r["file_off"], 16): r for r in rows}

SITES = {"race_byte": 0x15505, "T18_table": 0x1551C, "dim_table": 0x21A54,
         "tint_global": 0x15497}
print("== fixup-table resolution of each operand's runtime address")
resolved = {}
for name, off in SITES.items():
    hit = None
    for d in (-3, -2, -1, 0, 1, 2, 3):
        if off + d in by_off:
            hit = by_off[off + d]
            break
    if hit is None:
        print(f"  {name:12s} imm@{hex(off)}  NO FIXUP SITE (static operand)")
        continue
    file_u32 = int(hit["file_u32"], 16)
    rt = int(hit["runtime_u32"], 16)
    # the operand field is the 4 bytes at `off`; extract it from either side
    def field(v):
        shift = 8 * (off - (int(hit['file_off'], 16)))
        return (v >> shift) & 0xFFFFFFFF if shift >= 0 else None
    f = field(file_u32)
    r = field(rt)
    resolved[name] = r
    print(f"  {name:12s} imm@{hex(off)} file={f:#010x} runtime={r:#010x} "
          f"class={hit['class']}" if f is not None else
          f"  {name:12s} imm@{hex(off)} whole-slot file={file_u32:#x} "
          f"runtime={rt:#x} class={hit['class']}")

anch = build_anchors(pay)
print("\n== runtime values in banked saves (member offset = B + (runtime - P0), "
      "P0 = 0x1bf450)")
P0 = 0x1BF450
for path in sorted(glob.glob(ROOT + "/work/r1/playcap/save/*.sav")):
    mem = zipfile.ZipFile(path).read("Memory")
    votes, _ = find_base(mem, anch)
    if not votes or votes.most_common(1)[0][1] < 5:
        continue
    B = votes.most_common(1)[0][0]
    def at(rt_addr, size=1):
        o = B + (rt_addr - P0)
        if o < 0 or o + size > len(mem):
            return None
        return mem[o] if size == 1 else struct.unpack_from("<I", mem, o)[0]
    race_addr = resolved.get("race_byte")
    t18_addr = resolved.get("T18_table")
    dim_addr = resolved.get("dim_table")
    tint_addr = resolved.get("tint_global")
    race = at(race_addr) if race_addr else None
    t18 = at(t18_addr + 2 + 494 * race) if (t18_addr and race is not None) else None
    dim = at(dim_addr + 4 * t18, 4) if (dim_addr and t18 is not None) else None
    tint = at(tint_addr, 4) if tint_addr else None
    print(f"{path.rsplit('/',1)[-1]:>8} race={race} T18={t18} "
          f"norm_ink=0x{0x13 + 4*t18:x}" if t18 is not None else "T18 n/a",
          f"dim[T18]={hex(dim) if dim is not None else None} "
          f"grey_ink=0x{0x13+dim:x}" if dim is not None else "",
          f"tint[0x48c33]={hex(tint) if tint is not None else None} "
          f"grey_tint={hex(tint + 0x700)}" if tint is not None else "")
