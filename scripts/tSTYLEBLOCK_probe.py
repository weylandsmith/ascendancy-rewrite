#!/usr/bin/env python3
"""tSTYLEBLOCK: static probes for the readout style-block anchor question.

Probes over work/ascend_restored.bin obj0 code range [0x14bb0,0x82bb0) (OQ-011):
  callers <addr>  — BL (E8 rel32) call sites to <addr>
  refs    <addr>  — every reference to absolute displacement / immediate <addr>,
                    classified ABS ([disp]), [reg+disp], or IMM.
  range   <lo> <hi> — linear disasm (same as tSHIPYARD5_disasm_range.py)
"""
import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

BIN = '/home/hrethric/projects/ascendancy/work/ascend_restored.bin'
D = open(BIN, 'rb').read()
LO, HI = 0x14bb0, 0x8cc83


def new_md():
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    return md


def callers(target):
    hits = []
    for off in range(LO, HI - 5):
        if D[off] == 0xE8:
            rel = int.from_bytes(D[off + 1:off + 5], 'little', signed=True)
            if off + 5 + rel == target:
                hits.append(off)
    md = new_md()
    for h in hits:
        start = max(LO, h - 48)
        seq = list(md.disasm(D[start:h + 5], start))
        print(f'CALL at 0x{h:x}')
        for i in seq[-10:]:
            print(f'    {i.address:x}  {i.mnemonic} {i.op_str}')
    print(f'# {len(hits)} call site(s) to 0x{target:x}')


def refs(addr):
    md = new_md()
    hits = []
    pos = LO
    while pos < HI:
        decoded = None
        try:
            for i in md.disasm(D[pos:pos + 16], pos):
                decoded = i
                break
        except Exception:
            decoded = None
        if decoded is None:
            pos += 1
            continue
        for op in decoded.operands:
            if op.type == 3:  # MEM
                if op.mem.disp == addr:
                    if op.mem.base == 0 and op.mem.index == 0:
                        kind = 'ABS'
                    else:
                        kind = '[' + (decoded.reg_name(op.mem.base) or '?') + '+disp]'
                    hits.append((decoded.address, kind,
                                 f'{decoded.mnemonic} {decoded.op_str}'))
            elif op.type == 1 and op.imm == addr:
                hits.append((decoded.address, 'IMM',
                             f'{decoded.mnemonic} {decoded.op_str}'))
        pos += decoded.size
    for a, kind, txt in hits:
        print(f'0x{a:x}  {kind:14s}  {txt}')
    print(f'# {len(hits)} reference(s) to 0x{addr:x} in obj0 code '
          f'([0x{LO:x},0x{HI:x}), linear-sweep decode)')


if __name__ == '__main__':
    mode = sys.argv[1]
    if mode == 'callers':
        callers(int(sys.argv[2], 16))
    elif mode == 'refs':
        refs(int(sys.argv[2], 16))
    else:
        sys.exit('unknown mode')
