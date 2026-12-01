#!/usr/bin/env python3
"""tSTARCLICK: word/dword stores to [reg+0x58] (status-row item kind byte)."""
data = open("work/ascend_restored.bin", "rb").read()

hits = []
for i in range(0x10000, 0x78000):
    b = data[i]
    # mov dword [r+disp8=0x58], imm32 : c7 /0 mod=01 rm!=100 disp8=58
    if b == 0xC7 and (data[i + 1] >> 6) == 1 and (data[i + 1] & 7) != 4 and data[i + 2] == 0x58:
        hits.append((hex(i), "mov dword [r+0x58],imm"))
    # mov dword [r+disp8=0x58], r32 : 89 /r
    if b == 0x89 and (data[i + 1] >> 6) == 1 and (data[i + 1] & 7) != 4 and data[i + 2] == 0x58:
        hits.append((hex(i), "mov dword [r+0x58],r32"))
    # mov word [r+0x58], imm16 : 66 c7 /0
    if b == 0x66 and data[i + 1] == 0xC7 and (data[i + 2] >> 6) == 1 and data[i + 3] == 0x58:
        hits.append((hex(i), "mov word [r+0x58],imm16"))
    # mov word [r+0x58], r16 : 66 89 /r
    if b == 0x66 and data[i + 1] == 0x89 and (data[i + 2] >> 6) == 1 and data[i + 3] == 0x58:
        hits.append((hex(i), "mov word [r+0x58],r16"))
for h in hits:
    print(h)
print("count", len(hits))
