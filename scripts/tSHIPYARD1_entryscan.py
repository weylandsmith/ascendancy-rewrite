#!/usr/bin/env python3
"""tSHIPYARD-1 W3: find the enclosing function start of each SHIPDESSCREEN
string site in work/r331_disasm.txt by scanning backwards to the previous
function boundary (a `ret`/`retf`/`jmp` followed by the next line starting a
new instruction after >=1 int3/nop pad, OR the `^XXXX:` label form objdump
emits for section starts). Prints the preceding-boundary address, the site's
surrounding instructions, and the call targets made with the SHIPDESSCREEN
string loaded in edx.
"""
import re
import sys

PATH = "/home/hrethric/projects/ascendancy/work/r331_disasm.txt"
SITES = [0x27bb9, 0x3b878, 0x3c980, 0x51f5d]

lines = open(PATH, errors="replace").read().splitlines()
# index: addr -> line number
addr_of = {}
insns = []  # (addr, text)
pat = re.compile(r"^\s+([0-9a-f]+):\t(.*)$")
for i, ln in enumerate(lines):
    m = pat.match(ln)
    if m:
        a = int(m.group(1), 16)
        addr_of[a] = i
        insns.append((a, m.group(2).strip()))

addrs = [a for a, _ in insns]
import bisect


def enclosing(start_addr, back=400):
    """Scan backwards for a plausible function start: the instruction after a
    run that begins with push regs / sub esp (classic gcc prologue) preceded by
    a ret/jmp boundary."""
    i = bisect.bisect_left(addrs, start_addr)
    best = None
    for j in range(i, max(0, i - back), -1):
        a, t = insns[j]
        nxt = insns[j - 1][1] if j > 0 else ""
        if (t.startswith("push") or t.startswith("sub    esp")) and \
           (nxt.startswith("ret") or nxt.startswith("jmp") or nxt.startswith("int3")
            or nxt.startswith("nop") or "endbr" in nxt):
            best = a
            # keep scanning for an even earlier prologue start (push sequence)
            k = j
            while k > 0 and insns[k - 1][1].startswith("push"):
                k -= 1
            best = insns[k][0]
            break
    return best


for s in SITES:
    i = bisect.bisect_left(addrs, s)
    enc = enclosing(s)
    print(f"\n=== SITE 0x{s:x} === enclosing-function-start(approx) = "
          f"{hex(enc) if enc is not None else 'NOT FOUND in 400 insns'}")
    for a, t in insns[max(0, i - 3):i + 26]:
        mark = ">>" if a == s else "  "
        print(f"  {mark} {a:x}: {t}")
