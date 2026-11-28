"""tFIRSTCONTACT: whole-code scan for every instruction touching the diplo-row
ability bytes (+0x19a/+0x19d) and the contact matrix base 0x12fd6, so the
SA_KnowRaces leg can be found (or its absence stated as a measured negative).

Linear sweep with capstone over the code image work/ascend_restored.bin,
reporting sites by mnemonic + operands.
"""
import sys, re
from capstone import *

data = open('work/ascend_restored.bin', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

lo = int(sys.argv[1], 16) if len(sys.argv) > 1 else 0
hi = int(sys.argv[2], 16) if len(sys.argv) > 2 else len(data)

hits = []
for a in range(lo, hi):
    pass  # placeholder (sweep below is the real loop)

# single linear decode, skipping bytes that fail to decode
a = lo
while a < hi:
    chunk = data[a:min(hi, a + 16)]
    ins = list(md.disasm(chunk, a))
    if not ins:
        a += 1
        continue
    i = ins[0]
    txt = f"{i.mnemonic} {i.op_str}"
    # disp32 forms of the diplo-row fields (row base is a register; offset is disp)
    for pat, tag in ((r'\b0x19a\b', 'ROW+0x19a'), (r'\b0x19d\b', 'ROW+0x19d'),
                     (r'\b0x12fd6\b', 'CONTACT12FD6'), (r'\b0x12fc8\b', 'ATT12FC8'),
                     (r'\b0x12feb\b', 'START12FEB')):
        if re.search(pat, txt):
            hits.append((hex(i.address), tag, txt))
    a = i.address + i.size

for h in hits:
    print(f"{h[0]:>10}  {h[1]:<14} {h[2]}")
print("TOTAL", len(hits))
