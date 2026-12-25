"""Decode a disasm range, annotating every immediate that lands inside the
static string pool (payload base 0x82bb0) with the static.txt string it points
at.  Pool strings live in the RAW image at payload_offset + 0x2a50."""
import re
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
raw = open("work/ascend_raw.bin", "rb").read()
POOL = 0x82bb0
SHIFT = 0x2a50

# static.txt slot table: parse "// N" then the following quoted string(s)
txt = open("extracted/ascend00/static.txt", encoding="latin-1").read().replace("\r", "")
slots = {}
m = list(re.finditer(r'//\s*(\d+)(?:\s*-\s*(\d+))?\s*\n((?:"[^"]*"\s*\n?)+)', txt))
for mm in m:
    a = int(mm.group(1))
    b = int(mm.group(2) or a)
    strs = re.findall(r'"((?:[^"\\]|\\.)*)"', mm.group(3))
    for k, s in enumerate(strs):
        slots[a + k] = s
# index by string content -> slot
by_text = {s: n for n, s in slots.items()}

lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
md = Cs(CS_ARCH_X86, CS_MODE_32)
for ins in md.disasm(data[lo:hi], lo):
    note = ""
    for tok in re.findall(r"0x[0-9a-f]+", ins.op_str):
        v = int(tok, 16)
        if POOL <= v < POOL + 0x9000:
            ro = v - POOL + SHIFT
            end = raw.find(b"\0", ro)
            s = raw[ro:end].decode("latin-1") if 0 <= ro < len(raw) else ""
            if s and all(32 <= ord(c) < 127 for c in s):
                note += f'   ;STR[{v - POOL:#x}]="{s[:60]}"'
    print(f"{ins.address:05x}  {ins.mnemonic} {ins.op_str}{note}")
