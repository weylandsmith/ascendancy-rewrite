#!/usr/bin/env python3
"""tALTCHORDG-PORT helper: re-reads the two facts the GIF writer must copy
byte-for-byte, straight from SAVE runtime bytes (tNOTATION-1 law: decode from a
save's Memory member; H from the BDA scan; DS segment == payload 0x82bb0).

  1. The name template at DS+0x1b8f and the header literals at DS+0x1b88 that
     fn 0x35ea8 memcpy/emit (docs/re/_wip_tALTCHORDG.md F2/F8).
  2. The dump predicate constant and the counter word DS+0x2b21e0 in a LIVE
     save (proves the predicate passes in a real game and shows what the
     counter holds after N presses).

Usage: tALTCHORDG_PORT_probe.py
"""
import glob
import os
import struct
import zipfile

ROOT = "/home/hrethric/projects/ascendancy"


def load():
    fs = sorted(glob.glob(f"{ROOT}/work/r1/playcap/save/*.sav"),
                key=os.path.getmtime)
    mem = zipfile.ZipFile(fs[-1]).read("Memory")
    hs = [h for h in range(0, 0x2000)
          if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
          and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]
    assert len(hs) == 1, hs
    return os.path.basename(fs[-1]), mem, hs[0]


DS_RT = 0x242000  # DS segment runtime == payload 0x82bb0 (tNOTATION-1)


def rd(mem, H, linear, n):
    """POINTER LAW: member index = guest-LINEAR + H (not linear-P0+H)."""
    return mem[linear + H: linear + H + n]


def main():
    name, mem, H = load()
    print(f"save={name} H={hex(H)}  (member == guest-linear + H)")

    # 1. The literal block the writer emits: the immediate pushed at 0x36059 is
    #    0x243b8f (= DS+0x1b8f), and 0x243b88 = DS+0x1b88 is the "GIF87a"
    #    literal the header memcpy reads. Both read at LINEAR+H.
    blob = rd(mem, H, DS_RT + 0x1b80, 0x40)
    print("DS+0x1b80..0x1bbf     :", blob.hex())
    print("  DS+0x1b88 (7 bytes) :", rd(mem, H, DS_RT + 0x1b88, 8).hex(),
          repr(rd(mem, H, DS_RT + 0x1b88, 7).decode("latin1")))
    tmpl = rd(mem, H, DS_RT + 0x1b8f, 16).split(b"\0")[0]
    print("  DS+0x1b8f template  :", repr(tmpl.decode("latin1")),
          "bytes", tmpl.hex())
    # Self-test from the disasm tool's own law: DS+0x1ca1 must read abres%02d.
    print("  self-test DS+0x1ca1 :",
          repr(rd(mem, H, DS_RT + 0x1ca1, 12).split(b"\0")[0].decode("latin1")))

    # 2. The predicate constant and the counter, read out of a live save.
    pred = 0x9A6E8
    surface = struct.unpack("<I", rd(mem, H, 0x2e3ff0, 4))[0]
    size = struct.unpack("<I", rd(mem, H, 0x2e3ff4, 4))[0]
    flag = struct.unpack("<i", rd(mem, H, 0x2e3ff8, 4))[0]
    print(f"predicate const        : {pred} ({hex(pred)})")
    print(f"obj+0x2ee4 surface     : {hex(surface)}")
    print(f"obj+0x2ee8 size        : {size} ({hex(size)})  "
          f">= pred: {size >= pred}")
    print(f"obj+0x2eec assert flag : {flag}")
    # The counter: the wip doc writes it "DS+0x2b21e0". Both readings are
    # printed so the notation is unambiguous (DS-paragraph vs guest-linear).
    for label, lin in (("linear 0x2b21e0", 0x2b21e0),
                       ("DS_RT+0x2b21e0", DS_RT + 0x2b21e0)):
        try:
            v = struct.unpack("<I", rd(mem, H, lin, 4))[0]
        except Exception as e:  # out-of-range member
            v = f"unreadable ({e})"
        print(f"counter {label:18s}: {v}")


if __name__ == "__main__":
    main()
