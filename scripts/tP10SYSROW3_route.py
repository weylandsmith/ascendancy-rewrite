#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tP10-SYSROW-CONSUMER: read the MSG-ROUTE TABLE out of the save's runtime
bytes and re-read the two dispatchers, to settle whether fn 0x56e10 indexes the
route table by MESSAGE ID (the F10/F11 reading) or by the registration count.

Object base: the window manager is the STATIC object at DS disp 0x7a35c
(guest-linear 0x2bc35c — the immediate the post sites load into eax, F4).
Entry i = base + i*142 + 0x3064; fields: id word (high half of +0x3064),
+0x30ea word, handler A +0x30ec, handler B +0x30f0.

BIAS LAWS (docs/re/dosbox-debugger.md IMMEDIATE-KIND LAW; F4/F13 correction):
  CODE address X      -> save bytes MEM[P0 + H + X]
  DATA address X      -> save bytes MEM[DS + H + X]   (DS = 0x242000; the
                         manager object is DS disp 0x7a35c -> guest 0x2bc35c)
  A stored POINTER value v points at MEM[P0 + H + (v - P0)] == MEM[H + v].
P0 + DS is NOT a valid base — it double-counts the image base and reads empty
space (that bug produced a bogus "mgr pointer = 0" during this iteration).

Run under /home/hrethric/tools/revenv/bin/python.
  tP10SYSROW3_route.py table      # the 32 route entries as stored in the save
  tP10SYSROW3_route.py counts     # mgr+0x4226 / +0x4228 / +0x44aa / +0x44ac
  tP10SYSROW3_route.py str DISP N # NUL-string at a DS displacement
"""
import struct
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import tP10SYSROW_decode as D  # noqa: E402

MGR_DS = 0x7a35c          # DS displacement of the window-manager object
MGR_GUEST = D.DS + MGR_DS  # 0x2bc35c


def bytes_at_guest(v, n):
    """Bytes of the object whose stored pointer value would be v."""
    return D.MEM[D.P0 + D.H + (v - D.P0): D.P0 + D.H + (v - D.P0) + n]


def u32_at(disp, off=0):
    """u32 at a DS displacement: DATA bias MEM[DS + H + disp]."""
    return struct.unpack_from("<I", D.MEM, D.DS + D.H + disp + off)[0]


def ds_str(disp, n=64):
    return D.MEM[D.DS + D.H + disp: D.DS + D.H + disp + n].split(b"\x00")[0]


def code_name(v):
    """Annotate a stored pointer as a code address if it lands in the span."""
    f = v - D.P0
    if D.CODE_LO <= f < D.CODE_HI:
        return f"code {f:#x}"
    return f"{v:#x}"


def table(n=34):
    base = bytes_at_guest(MGR_GUEST, 0x4800)
    print(f"# mgr guest {MGR_GUEST:#x} (DS {MGR_DS:#x}); route base = "
          f"mgr+0x3064 -> guest {MGR_GUEST + 0x3064:#x}")
    cnt = struct.unpack_from("<H", base, 0x4226)[0]
    hi = struct.unpack_from("<H", base, 0x4226 + 2)[0]
    print(f"# [mgr+0x4226] lo={cnt} hi(>>16 index used by 0x56e10)={hi}  "
          f"[mgr+0x4228]={struct.unpack_from('<H', base, 0x4228)[0]:#x}")
    print(f"# {'i':>3} {'id@+0x3064(hi)':>13} {'w@+0x30ea':>10} "
          f"{'handlerA@+0x30ec':>26} {'handlerB@+0x30f0':>26}")
    for i in range(n):
        e = 0x3064 + i * 142
        idlo = struct.unpack_from("<H", base, e)[0]
        idhi = struct.unpack_from("<H", base, e + 2)[0]
        w = struct.unpack_from("<H", base, e + 0x30ea - 0x3064)[0]
        ha = struct.unpack_from("<I", base, e + 0x30ec - 0x3064)[0]
        hb = struct.unpack_from("<I", base, e + 0x30f0 - 0x3064)[0]
        if idlo or idhi or w or ha or hb:
            print(f" {i:>3} {idlo:#06x}/{idhi:#06x} {w:#06x} "
                  f"{code_name(ha):>26} {code_name(hb):>26}")


def counts():
    base = bytes_at_guest(MGR_GUEST, 0x4800)
    for off in (0x3000, 0x3002, 0x4226, 0x4228, 0x422c, 0x44aa, 0x44ac):
        u16 = struct.unpack_from("<H", base, off)[0]
        u32 = struct.unpack_from("<I", base, off)[0]
        print(f"  mgr+{off:#06x}: u16={u16} ({u16:#x}) u32={u32:#x}")
    print("# FIFO at +0x422c (32 x 10 bytes), shadow copy at +0x436c:")
    for i in range(4):
        e = 0x422c + i * 10
        code = struct.unpack_from("<H", base, e)[0]
        mid = struct.unpack_from("<I", base, e + 2)[0]
        par = struct.unpack_from("<I", base, e + 4)[0]
        print(f"  entry[{i}] code={code} msgid={mid:#x} param={par:#x}")


def dis_unused():
    raise SystemExit("use tP10SYSROW2_lin.py dump for disassembly")
    data = D.MEM[D.P0 + D.H + lo: D.P0 + D.H + hi]
    n = 0
    for ins in m.disasm(data, lo):
        line = f"  {ins.address:05x}  {ins.mnemonic} {ins.op_str}"
        if pat is None or re.search(pat, line):
            print(line)
            n += 1
    print(f"# {n} lines {lo:#x}..{hi:#x} save={D.SAVE} H={D.H:#x} P0={D.P0:#x}")


if __name__ == "__main__":
    mode = sys.argv[1]
    if mode == "table":
        table()
    elif mode == "counts":
        counts()
    elif mode == "str":
        print(repr(ds_str(int(sys.argv[2], 16),
                          int(sys.argv[3]) if len(sys.argv) > 3 else 64)))
