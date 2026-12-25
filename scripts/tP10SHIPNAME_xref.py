import sys
data = open("work/ascend_restored.bin", "rb").read()
LO, HI = 0x14BB0, 0x82BB0
targets = [int(a, 16) for a in sys.argv[1:]]
for t in targets:
    found = []
    i = LO
    while True:
        i = data.find(b"\xe8", i + 1, HI)
        if i < 0:
            break
        r = int.from_bytes(data[i + 1:i + 5], "little", signed=True)
        if (i + 5 + r) & 0xFFFFFFFF == t:
            found.append(hex(i))
    imm = []
    i = LO
    tb = t.to_bytes(4, "little", signed=True)
    while True:
        i = data.find(tb, i + 1, HI)
        if i < 0:
            break
        imm.append(hex(i))
    print(f"target {t:#x}: rel32-calls {found}  raw-imm {imm[:20]} ({len(imm)})")
