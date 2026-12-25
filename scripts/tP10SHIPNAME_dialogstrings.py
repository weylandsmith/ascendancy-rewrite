"""Decode payload string-pool offsets used by the name dialog fn 0x55748.

Mapping (verified this session against four known strings): a payload offset P
= 0x82bb0 + off appears in work/ascend_raw.bin at P + 0x2a50, confirmed by
SHIPDESSCREEN (raw 0x864fe == payload 0x83aae + 0x2a50) and by the getter index
0x1ef8 == payload 0x84aa8 (tPLN2-5).  The earlier tP10SHIPNAME_strings.py
applied the shift to the OFFSET instead of the PAYLOAD address and printed
garbage; this is the correction.
"""
raw = open("work/ascend_raw.bin", "rb").read()
PAYLOAD_POOL = 0x82bb0
SHIFT = 0x2a50


def s(off):
    ro = PAYLOAD_POOL + off + SHIFT
    end = raw.find(b"\0", ro)
    return raw[ro:end].decode("latin-1", "replace")


print("dialog fn 0x55748 immediates:")
for off in (0x2d57, 0x2d62, 0x2d6f, 0x2d77):
    print(f"  pool {off:#06x} (payload {PAYLOAD_POOL+off:#x}) = {s(off)!r}")
print("controls:")
for off, want in ((0x1ef8, "SHIPDESSCREEN"), (0x1f4b, "SHIPDESSCREEN"),
                  (0x1f7d, "PLANETALLOC"), (0xefe, "SHIPDESSCREEN")):
    print(f"  pool {off:#06x} = {s(off)!r} (expect {want})")
print("getter slots (0x21a20 index -> pool): checked via static.txt separately")
