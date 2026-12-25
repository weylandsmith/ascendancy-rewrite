"""Read static string pool entries by POOL-RELATIVE offset (payload base
0x82bb0) and by static.txt slot index; used to identify the name-dialog's
prompt strings (0x55748 passes pool offsets 0x2d57/0x2d62/0x2d6f/0x2d77)."""
raw = open("work/ascend_raw.bin", "rb").read()
POOL, SHIFT = 0x82bb0, 0x2a50

for off in [0x2d57, 0x2d62, 0x2d6f, 0x2d77, 0x1f4b, 0x1f7d, 0x84a99 - POOL]:
    po = off + SHIFT
    end = raw.find(b"\0", po)
    s = raw[po:end].decode("latin-1", "replace")
    print(f"pool {off:#06x} (payload {POOL+off:#x}, raw {po:#x}) = {s!r}")

import re
txt = open("extracted/ascend00/static.txt", encoding="latin-1").read().replace("\r", "")
for slot in (28, 29, 30, 31, 34, 35):
    m = re.search(rf"//\s*{slot}\s*\n(\"[^\"]*\")", txt)
    print(f"static.txt slot {slot}: {m.group(1) if m else 'NOT FOUND'}")
