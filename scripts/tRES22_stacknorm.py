#!/usr/bin/env python3
"""tRES22: normalise [esp+K] in a capstone linear dump to a frame-relative
slot [F+K'] where F = esp immediately after the function's `sub esp, N`.
Tracks push/pop/add-esp/sub-esp deltas. Prints lines whose normalised slot is
in the requested set (or all, with --all).
usage: tRES22_stacknorm.py <dump.asm> [slot1,slot2,... hex] """
import re, sys

path = sys.argv[1]
want = None
if len(sys.argv) > 2:
    want = {int(x, 16) for x in sys.argv[2].split(",")}

lines = open(path).read().splitlines()
# find the sub esp, N line after entry
delta = 0
out = []
for ln in lines:
    m = re.match(r"\s*([0-9a-f]+):\s+(.*)", ln)
    if not m:
        continue
    addr, body = m.group(1), m.group(2).strip()
    norm = body
    ms = re.match(r"sub esp, 0x([0-9a-f]+)$", body)
    if ms and delta == 0:
        delta = 0  # F is after this
        out.append(f"{addr}: ; F = esp after this   | {body}")
        continue
    if body.startswith("push "):
        out.append(f"{addr}: ; F+{-delta:#x} esp | {body}") if want is None else None
        delta -= 4
        continue
    if body.startswith("pop "):
        delta += 4
        out.append(f"{addr}: ; F+{-delta:#x} esp | {body}") if want is None else None
        continue
    ms = re.match(r"add esp, 0x([0-9a-f]+)$", body)
    if ms:
        delta += int(ms.group(1), 16)
        out.append(f"{addr}: ; F+{-delta:#x} esp | {body}") if want is None else None
        continue
    ms = re.match(r"sub esp, 0x([0-9a-f]+)$", body)
    if ms:
        delta -= int(ms.group(1), 16)
        out.append(f"{addr}: ; F+{-delta:#x} esp | {body}") if want is None else None
        continue
    def sub(m2):
        k = int(m2.group(1), 16) + delta
        return f"[F+{k:#x}]"
    norm = re.sub(r"\[esp \+ (0x[0-9a-f]+)\]", sub, body)
    if want is None:
        out.append(f"{addr}: ; F+{-delta:#x} | {norm}")
    else:
        ks = {int(g, 16) for g in re.findall(r"\[esp \+ (0x[0-9a-f]+)\]", body)}
        ks = {k + delta for k in ks}
        if ks & want:
            out.append(f"{addr}: ; F+{-delta:#x} | {norm}")
print("\n".join(out))
