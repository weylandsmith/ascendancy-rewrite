#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later

"""tP19f: (A) which window CLASS owns a message-handler address, by dumping the
vtable that stores it and matching window records' +0xa7 class pointer;
(B) every send-message site that loads a given message id into dx/edx;
(C) dump a named window record's class pointer and that class's vtable.

Address forms (POINTER LAW, docs/re/r1-savestate.md): a guest-LINEAR address v
lives at member index v + H; a u32 VALUE stored in RAM is guest-PHYSICAL, i.e.
member - 0x88 (ships.md S26 c.1). Class vtables store guest-linear code
addresses (verified: the slot found for handler 0x26b34 holds P0+0x26b34).

usage:
  tP19f_class.py vtable 0x26b34
  tP19f_class.py senders 0x3e [sender-callee 0x56ca4]
  tP19f_class.py win COSMOSWnd
"""
import os
import struct
import sys
import zipfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
CODE_LO, CODE_HI = 0x14BB0, 0x82BB0
DS = 0x242000


def save_mem(path):
    mem = zipfile.ZipFile(path).read("Memory")
    H = [h for h in range(0, 0x2000)
         if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
         and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80][0]
    p0 = struct.unpack_from("<I", mem, DS + 0x5AF0 + H)[0] - 0x2B3CC
    return mem, H, p0


def default_sav():
    return sorted(
        [f"{ROOT}/work/r1/playcap/save/{f}" for f in
         os.listdir(f"{ROOT}/work/r1/playcap/save") if f.endswith(".sav")],
        key=os.path.getmtime)[-1]


def is_code(p0, v):
    return CODE_LO <= v - p0 < CODE_HI


def printable(b):
    return "".join(chr(c) if 32 <= c < 127 else "." for c in b).strip(".")


def window_records(mem, H, p0):
    """Yield (member, name, class_ptr) for records with magic 0x12345678 and a
    printable name at +0x20 (the window-record layout F21 verified)."""
    pat = struct.pack("<I", 0x12345678)
    start = 0
    while True:
        i = mem.find(pat, start)
        if i < 0:
            break
        start = i + 1
        name = printable(mem[i + 0x20:i + 0x40])
        if not name or len(name) < 3:
            continue
        cls = struct.unpack_from("<I", mem, i + 0xa7)[0]
        yield i, name, cls


def dump_vtable(mem, H, p0, vt_member, lin, n=24):
    lo = vt_member
    while lo - 4 >= 0 and is_code(p0, struct.unpack_from("<I", mem, lo - 4)[0]):
        lo -= 4
    hi = vt_member
    while is_code(p0, struct.unpack_from("<I", mem, hi + 4)[0]):
        hi += 4
    cnt = (hi - lo) // 4 + 1
    print(f"  vtable member {lo:#x}..{hi:#x} ({cnt} entries), guest-linear "
          f"{lo-H:#x}, stored form {lo-H+0x88:#x}")
    for k in range(min(cnt, n)):
        v = struct.unpack_from("<I", mem, lo + 4 * k)[0]
        mark = "   <== handler" if lin and v == lin else ""
        print(f"    slot +0x{4*k:02x}: {v:#x} = P0+{v-p0:#x}{mark}")


def main():
    mode = sys.argv[1]
    sav = default_sav()
    for a in sys.argv[2:]:
        if a.endswith(".sav"):
            sav = a
    mem, H, p0 = save_mem(sav)
    print(f"save={os.path.basename(sav)} P0={p0:#x} H={H:#x}")

    if mode == "vtable":
        target = int(sys.argv[2], 16)
        lin = p0 + target
        hit = mem.find(struct.pack("<I", lin))
        print(f"handler P0+{target:#x} = {lin:#x}: first data hit member {hit:#x} "
              f"(DS+{hit-H:#x})")
        dump_vtable(mem, H, p0, hit, lin)
        vt_lin = hit - H
        # walk back to the record start: a class table entry is a run of vtables;
        # find records whose +0xa7 equals any candidate class pointer near hit
        print("\nwindow records naming a class vtable in the same table:")
        byclass = {}
        for i, name, cls in window_records(mem, H, p0):
            byclass.setdefault(cls, []).append((i, name))
        for cls, recs in sorted(byclass.items()):
            # stored u32 = guest-physical = member - 0x88  =>  member = cls + 0x88
            cm = cls + 0x88
            if not (0 <= cm < len(mem) - 0x60):
                continue
            slots = []
            ok = True
            for k in range(16):
                v = struct.unpack_from("<I", mem, cm + 4 * k)[0]
                if not is_code(p0, v):
                    ok = False
                    break
                slots.append(v)
            if not ok:
                continue
            mark = "  <== CONTAINS THE HANDLER" if lin in slots else ""
            print(f"  class {cls:#x} ({len(recs)} rec(s), e.g. "
                  f"{[n for _, n in recs[:4]]}){mark}")
            if mark:
                dump_vtable(mem, H, p0, cm, lin, n=24)

    elif mode == "win":
        want = sys.argv[2]
        for i, name, cls in window_records(mem, H, p0):
            if want.lower() in name.lower():
                print(f"record member {i:#x} DS+{i-H:#x} name={name!r} "
                      f"+0xa7={cls:#x} +0xd8={struct.unpack_from('<I', mem, i+0xd8)[0]:#x}")
                dump_vtable(mem, H, p0, cls + 0x88, None, n=24)

    elif mode == "senders":
        msgid = int(sys.argv[2], 16)
        callee = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x56ca4
        code = bytes(mem[p0 + H + CODE_LO: p0 + H + CODE_HI])
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        a = CODE_LO
        sites = []
        while a < CODE_HI:
            got = False
            for ins in md.disasm(code[a - CODE_LO:a - CODE_LO + 16], a):
                got = True
                if ins.mnemonic == "call" and ins.op_str.strip() == hex(callee):
                    lo = max(CODE_LO, ins.address - 0x30)
                    back = list(md.disasm(code[lo - CODE_LO:ins.address - CODE_LO], lo))
                    loads = [b for b in back if b.mnemonic in ("mov", "movzx")
                             and b.op_str.startswith(("dx,", "edx,"))
                             and b.op_str.rstrip().endswith(hex(msgid))]
                    if loads:
                        sites.append((ins.address, loads[-1], back))
                a = ins.address + ins.size
            if not got:
                a += 1
        print(f"=== call {callee:#x} sites with dx/edx = {msgid:#x}: {len(sites)}")
        for addr, ld, back in sites:
            print(f"\n--- call@{addr:#x} (loader {ld.address:#x} {ld.mnemonic} {ld.op_str})")
            for b in back[-9:]:
                print(f"    {b.address:#07x}  {b.mnemonic} {b.op_str}")
    else:
        raise SystemExit("mode?")


if __name__ == "__main__":
    main()
