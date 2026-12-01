#!/usr/bin/env python3
"""tSYSSCR-3: map every FUN_0001fe20 (name->slot resolver) call site: the
pushed name-string pointer + where the returned slot index is STORED (which
global). This maps the slot table 0x6fd44.. to .shp filenames."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
LO, HI = 0x14BB0, 0x82BB0


def cstr(off):
    end = data.find(b"\0", off)
    s = data[off:end]
    try:
        return s.decode("cp437")
    except Exception:
        return s.hex()


i = LO
sites = []
while True:
    i = data.find(b"\xe8", i + 1, HI)
    if i < 0:
        break
    rel = int.from_bytes(data[i + 1:i + 5], "little", signed=True)
    if (i + 5 + rel) & 0xFFFFFFFF != 0x1FE20:
        continue
    sites.append(i)
print("resolver call sites:", len(sites))
for s in sites:
    start = max(s - 40, LO)
    name = None
    store = None
    ins_list = list(md.disasm(data[start:s + 20], start))
    for j, ins in enumerate(ins_list):
        if ins.mnemonic == "push" and ins.op_str.startswith("0x"):
            v = int(ins.op_str, 16)
            if 0x80000 < v < 0xA0000:
                s2 = cstr(v)
                if s2 and all(32 <= ord(c) < 127 for c in s2) and len(s2) > 3:
                    name = s2
        if ins.address > s and ins.mnemonic.startswith("mov") and "[0x" in ins.op_str:
            store = ins.op_str
            break
    print(f"  {s:05x} name={name!r} store={store}")
