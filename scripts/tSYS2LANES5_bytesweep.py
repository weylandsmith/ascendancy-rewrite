#!/usr/bin/env python3
"""tSYS2LANES5 bytesweep v2: EVERY instruction that can WRITE lane+0x23 (bit0
red-link flag) in the restored image (VA == file offset, code [0x14bb0,0x82bb0)).

Why a raw byte scan and not a grep of work/r331_disasm.txt: linear objdump
DESYNCS in this image (banked pitfall, tSHIPYARD-4c method note), so a grep of
one linear disasm can miss a real writer. 32-bit addressing:
  (32-bit addressing) mod=11 -> register-direct, NO displacement [the v1 bug];
  mod=01 -> disp8:  [esi+0x23] = modrm 0x46  (verified: file bytes at 0x247f7
            are 80 4e 23 01 = `or BYTE [esi+0x23],1`)
  mod=01 rm=100 -> SIB: sib byte, no-index = (sib>>3)&3==4, disp8 follows.
  mod=00 disp32 forms with disp==0x23 are also swept (segment-base style).

Writes considered:
  0x80 /1 or, /4 and, /0 add, /5 sub, /7 cmp(byte, read-only: skip cmp /7)
  0x88 mov Eb,Gb ; 0xc6 /0 mov Eb,Ib
  16/32-bit overlapping writes: 0x81/0x83 /1|/4, 0x89, 0xc7 /0 with disp8 in
  {0x20,0x21,0x22,0x23} (a word at +0x22 covers byte 0x23; a dword at +0x20/21
  covers it too — operand size is ambiguous from bytes alone, so all are
  reported for triage, not silently filtered).
"""
import sys

BIN = "work/ascend_restored.bin"
img = open(BIN, "rb").read()
LO, HI = 0x14bb0, 0x82bb0 - 8

hits = {}

def add(va, kind):
    hits.setdefault(kind, []).append(va)

GRP_W = {0, 1, 2, 3, 4, 5}  # add adc sbb and sub sub; /6 xor /7 cmp read-only-ish
                           # (xor /6 writes too, but zeroes only; keep it)
GRP_W.add(6)

for p in range(LO, HI):
    b = img[p]
    if b in (0x80, 0x81, 0x83):          # ALU grp, [reg+disp8]
        m = img[p + 1]
        mod, rm, reg = m >> 6, m & 7, (m >> 3) & 7
        if reg not in GRP_W:
            continue
        if mod == 1:
            if rm != 4 and img[p + 2] in (0x20, 0x21, 0x22, 0x23):
                add(p, f"{b:#04x} grp/{reg} [r{rm}+{img[p+2]:#04x}]")
            elif rm == 4 and (img[p + 2] >> 3) & 3 == 4 and img[p + 3] in (0x20, 0x21, 0x22, 0x23):
                add(p, f"{b:#04x} grp/{reg} [r{img[p+2]&7}+{img[p+3]:#04x}] SIB")
        elif mod == 0:  # disp32 [reg+0x23]
            if rm != 4 and int.from_bytes(img[p+2:p+6], "little") == 0x23:
                add(p, f"{b:#04x} grp/{reg} [r{rm}+0x23] disp32")
            elif rm == 4 and (img[p + 2] >> 3) & 3 == 4 and int.from_bytes(img[p+3:p+7], "little") == 0x23:
                add(p, f"{b:#04x} grp/{reg} [r{img[p+2]&7}+0x23] SIB disp32")
    elif b in (0x88, 0x89):              # mov [rm], reg
        m = img[p + 1]
        mod, rm = m >> 6, m & 7
        if mod == 1:
            if rm != 4 and img[p + 2] in (0x20, 0x21, 0x22, 0x23):
                add(p, f"{b:#04x} mov [r{rm}+{img[p+2]:#04x}], r{((m>>3)&7)}")
            elif rm == 4 and (img[p + 2] >> 3) & 3 == 4 and img[p + 3] in (0x20, 0x21, 0x22, 0x23):
                add(p, f"{b:#04x} mov [r{img[p+3]&7}+{img[p+4]:#04x}] SIB r{((m>>3)&7)}")
        elif mod == 0:
            if rm != 4 and int.from_bytes(img[p+2:p+6], "little") == 0x23:
                add(p, f"{b:#04x} mov [r{rm}+0x23] disp32 r{((m>>3)&7)}")
            elif rm == 4 and (img[p + 2] >> 3) & 3 == 4 and int.from_bytes(img[p+3:p+7], "little") == 0x23:
                add(p, f"{b:#04x} mov [r{img[p+2]&7}+0x23] SIB disp32")
    elif b in (0xc6, 0xc7):              # mov [rm], imm
        m = img[p + 1]
        mod, rm, reg = m >> 6, m & 7, (m >> 3) & 7
        if mod == 1 and reg == 0:
            if rm != 4 and img[p + 2] in (0x20, 0x21, 0x22, 0x23):
                add(p, f"{b:#04x} mov imm [r{rm}+{img[p+2]:#04x}]")
            elif rm == 4 and (img[p + 2] >> 3) & 3 == 4 and img[p + 3] in (0x20, 0x21, 0x22, 0x23):
                add(p, f"{b:#04x} mov imm [r{img[p+3]&7}+{img[p+4]:#04x}] SIB")

# indexed forms [reg + idx*scale + 0x23] (lane-array walks like 0x1d3ae's
# imul 0x35 then [edx+eax+0x33]) — SIB with index, disp8 == 0x23
for p in range(LO, HI):
    b = img[p]
    if b not in (0x80, 0x81, 0x83, 0x88, 0x89, 0xc6, 0xc7):
        continue
    m = img[p + 1]
    if (m >> 6) != 1 or (m & 7) != 4:
        continue
    sib = img[p + 2]
    if (sib >> 3) & 3 == 4:
        continue  # already covered as base-only
    if img[p + 3] == 0x23:
        hits.setdefault("IDX disp8=0x23", []).append(p)

for kind in sorted(hits):
    print(f"== {kind}  ({len(hits[kind])})")
    for va in sorted(hits[kind]):
        print(f"  {va:#x}")
