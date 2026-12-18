#!/usr/bin/env python3
"""tFLEETROWCLICK W2 — every sender of window msg 0x1c01, and what it puts in
ecx (the value the FLEETWND handler's 0x51f54 `cmp ecx,5` tests).

Dispatch law (measured this iteration, fn_0x56ca4 disasm verbatim):
    0x56ca4: esi=eax(core), edi=ebx(msg id), ebx=ecx(arg), ecx=[esp+0xc] (pushed)
    0x56cd7: movsx edx, di        -> handler edx = msg id
    0x56cda: call [esi+8]         -> handler ecx = the arg ebx, handler [esp+0x1b0]
                                     = the pushed dword
So a sender's `mov ecx, X` before `call 0x56ca4` IS the value tested by
0x51f54 `cmp ecx,5`, and its `push Y` is the accessor index the handler reads
at 0x51f43 (`mov dx,[esp+0x1b0]`).

Method: over the full obj0 code disassembly (work/t91_code_disasm.txt), find
every `mov edx,0x1c01` / `mov dx,0x1c01` store of the message id, then scan the
following ~24 instructions for `call 0x56ca4` and report the ecx source and the
pushed value seen before the call.
"""
import collections
import re
import sys

SRC = sys.argv[1] if len(sys.argv) > 1 else "work/t91_code_disasm.txt"

MOVS = re.compile(r"^\s*([0-9a-f]+):\s+mov\s+(edx|dx),\s*0x1c01\b")
CALL = re.compile(r"^\s*([0-9a-f]+):\s+call\s+0x56ca4\b")
INDCALL = re.compile(r"^\s*([0-9a-f]+):\s+call\s+dword ptr \[(\w+)\s*\+\s*8\]")

lines = open(SRC, errors="replace").read().splitlines()
idx = {}
for i, ln in enumerate(lines):
    m = re.match(r"^\s*([0-9a-f]+):", ln)
    if m:
        idx[int(m.group(1), 16)] = i

starts = [i for i, ln in enumerate(lines) if MOVS.match(ln)]
print(f"msg-0x1c01 stores found: {len(starts)}")

senders = []
for i in starts:
    addr = int(MOVS.match(lines[i]).group(1), 16)
    ecx_src = None
    pushed = None
    callee = None
    for j in range(i, min(i + 26, len(lines))):
        ln = lines[j]
        mc = re.match(r"^\s*[0-9a-f]+:\s+mov\s+ecx,\s*(.+)$", ln)
        if mc and ecx_src is None:
            ecx_src = mc.group(2) if False else mc.group(1).strip()
        mp = re.match(r"^\s*[0-9a-f]+:\s+push\s+(.+)$", ln)
        if mp and pushed is None:
            pushed = mp.group(1).strip()
        if CALL.match(ln):
            callee = "0x56ca4"
            break
        if INDCALL.match(ln):
            callee = "indirect [" + INDCALL.match(ln).group(2) + "+8]"
            break
        if re.match(r"^\s*[0-9a-f]+:\s+(ret|jmp)\b", ln) and j > i:
            # a ret/jmp before any call = not a sender (msg stored, used elsewhere)
            break
    senders.append((hex(addr), ecx_src, pushed, callee))

by_callee = collections.Counter(s[3] for s in senders)
print("callee census:", dict(by_callee))
print()
print(f"{'store':>10}  {'ecx (cmp ecx,5 arg)':<34} {'pushed (accessor idx)':<26} callee")
for a, e, p, c in senders:
    print(f"{a:>10}  {str(e):<34} {str(p):<26} {c}")
