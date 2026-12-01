#!/usr/bin/env python3
"""tSYSSCR-4 S2b: hunt the header-disc GLOW RAMP in the payload image.

The measured header disc (t338 x482..496 y15..28, docs/re/_wip_tSYSSCR4.md F1)
is a radial ramp drawn in dithered ADJACENT-INDEX PAIRS:
  core 15 -> {87,228} -> 85 -> {84,230} -> {119,231} -> 232 -> {83,233} -> 82
  -> {117,118} -> {115,113,65} rim on bg 200/196.
Vendor ramp-draw idiom (docs/re/t423-newgame-law.md, FUN_00053e58): build a
small byte ramp buffer, install it with FUN_0005cf77(table), blit with
FUN_0005cf96. So the glow ramp is either (a) a static byte table in the data
region containing the 228..233 family, or (b) built at runtime by an immediate
store of 228..233 (0xe6..0xe9).

Scans (payload image artifacts/ascend_restored.bin, base 0 => addr == offset,
code window [0x14bb0,0x82bb0), data 0x82bb0+ per artifacts/README.md):
  S1  immediate stores of 0xe6/0xe7/0xe8/0xe9 (mov byte r/m,imm8 = C6 /0 ib)
  S2  data-region byte runs whose values lie in the glow family
      {15,82..87,113..119,215,216,228..233} and are >= 6 long
  S3  data-region runs of EXACTLY the measured radial order (either direction)
"""
import sys

data = open("artifacts/ascend_restored.bin", "rb").read()
LO, HI = 0x14BB0, 0x82BB0

FAMILY = {15, 215, 216} | set(range(82, 88)) | set(range(113, 120)) | set(range(228, 234))

def s1_immediate_stores():
    out = {}
    for i in range(LO, HI - 6):
        b = data[i]
        if b != 0xC6:
            continue
        imm = data[i + 2]
        if imm in (0xE6, 0xE7, 0xE8, 0xE9, 0x0F, 0x55, 0x57):
            out.setdefault(imm, []).append(i)
    return out

def s2_family_runs():
    runs = []
    data_region = data[HI:]
    i = 0
    n = len(data_region)
    while i < n:
        if data_region[i] in FAMILY:
            j = i
            while j < n and data_region[j] in FAMILY:
                j += 1
            if j - i >= 8:
                runs.append((HI + i, data_region[i:j]))
            i = j
        else:
            i += 1
    return runs

def s3_code_runs():
    runs = []
    i = LO
    while i < HI:
        if data[i] in FAMILY:
            j = i
            while j < HI and data[j] in FAMILY:
                j += 1
            if j - i >= 8:
                runs.append((i, data[i:j]))
            i = j
        else:
            i += 1
    return runs

def main():
    print("== S1: immediate byte stores of the glow-family immediates (code) ==")
    for imm, offs in sorted(s1_immediate_stores().items()):
        print("  imm 0x%02x (%3d): %d sites %s" % (imm, imm, len(offs),
              " ".join(hex(o) for o in offs[:24])))
    print("== S2: data-region family runs >= 8 ==")
    for off, run in s2_family_runs():
        print("  @0x%05x len %d: %s" % (off, len(run), " ".join(str(v) for v in run[:40])))
    print("== S3: code-region family runs >= 8 (immediate tables) ==")
    for off, run in s3_code_runs():
        print("  @0x%05x len %d: %s" % (off, len(run), " ".join(str(v) for v in run[:40])))

if __name__ == "__main__":
    main()
