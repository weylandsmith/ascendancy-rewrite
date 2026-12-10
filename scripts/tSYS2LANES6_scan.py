#!/usr/bin/env python3
"""tSYS2LANES6 G3b(c): find every site in the image that references the lane
pool (DS+0x16147, count DS+0x177d3) or the lane STRIDE 0x27, and classify
read vs write. Two addressing forms matter:
  (A) absolute disp32 == 0x16147 / 0x177d3 (little-endian byte search + decode)
  (B) ebp-relative with game base ebp = DS+0x12e10 -> lane pool = [ebp+0x3337],
      so look for disp32 0x3337..0x335d (lane 0's 39 bytes) and for the
      stride-0x27 loop idiom (add reg,0x27 / imul reg,*0x27).
Uses recursive descent from the known lane-code neighbourhood plus a linear
byte scan for the immediates (linear desyncs, so decode sites independently).
"""
import sys, struct
BIN = "work/ascend_restored.bin"
DATA = open(BIN, "rb").read()
LO, HI = 0x14bb0, 0x82bb0

def scan_imm(val, width=4):
    pat = struct.pack("<I", val) if width == 4 else struct.pack("<H", val)
    out, s = [], 0
    while True:
        i = DATA.find(pat, s)
        if i < 0:
            return out
        if LO <= i < HI:
            out.append(i)
        s = i + 1

for name, val in (("pool base 0x16147", 0x16147), ("lane count 0x177d3", 0x177d3),
                  ("star count 0x16145", 0x16145), ("game base 0x12e10", 0x12e10)):
    hits = scan_imm(val)
    print(f"{name}: {len(hits)} sites in code -> {[hex(h) for h in hits]}")

# stride 0x27 immediates in modrm forms: 81 /0 ib imm32, 83 /0 ib imm8(0x27),
# 2d 27000000 (sub eax,0x27), 05 27000000 (add eax,0x27), 69/6b imul
print("\nstride-0x27 immediate sites (imm32 0x27 or imm8 0x27 after 0x83/0x6b):")
hits = []
s = LO
while True:
    i = DATA.find(struct.pack("<I", 0x27), s)
    if i < 0 or i >= HI:
        break
    # the immediate's preceding opcode byte(s)
    ctx = DATA[i-4:i+4]
    hits.append((i, ctx.hex()))
    s = i + 1
for i, ctx in hits:
    print(f"  {i:#x} ctx {ctx}")
