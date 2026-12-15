#!/usr/bin/env python3
"""t631-ABILCHARGE probe 20 (decisive pair):

(a) Does ANY generic path format the countdown template? The msg-1 not-ready leg
    (0x37c13..0x37c48) sprintf's window+0xcd0 (the record's own text buffer,
    holding help.txt's raw "It will take %d day%s ..." template) into a stack
    buffer and strcpy's it BACK. If neither the block loader 0x34148 nor the
    painter 0x34a04 formats text records, then the vendor's FIRST paint of a
    charging ABILITYWIN shows the literal "%d day%s" template -- a falsifiable
    prediction: a screenshot showing a FORMATTED countdown ("23 days") is
    necessarily a POST-msg-1 state, not an open state.

(b) Function boundaries + callers for the only two direct msg id 1 senders
    (0x3b6d3, 0x3b7ed) via work/functions_full.tsv.
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)

def calls_in(lo, hi):
    out = []
    for o in range(lo, hi-5):
        if data[o] == 0xe8:
            import struct
            rel = struct.unpack("<i", data[o+1:o+5])[0]
            out.append((hex(o), hex(o+5+rel)))
    return out

print("== calls inside the generic painter 0x34a04..0x34c00 ==")
for a, b in calls_in(0x34a04, 0x34c00):
    print("  ", a, "->", b)
print("== calls inside the block loader 0x34148..0x34700 ==")
for a, b in calls_in(0x34148, 0x34700):
    print("  ", a, "->", b)

print("\n== functions_full.tsv rows covering the msg-1 senders ==")
import csv, os
p = "work/functions_full.tsv"
if os.path.exists(p):
    with open(p, newline="", errors="replace") as f:
        rdr = csv.reader(f, delimiter="\t")
        hdr = next(rdr)
        print("  header:", hdr)
        for row in rdr:
            try:
                addr = int(row[0], 16) if row[0].startswith("0x") else int(row[0])
            except Exception:
                continue
            for tgt in (0x3b6d3, 0x3b7ed, 0x3b28f, 0x37b6c):
                if addr <= tgt:
                    size = 0
                    try: size = int(row[1], 16) if row[1].startswith("0x") else int(row[1])
                    except Exception: pass
                    if size and addr <= tgt < addr+size:
                        print(f"  {hex(tgt)} in {row[:4]}")
