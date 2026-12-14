#!/usr/bin/env python3
"""t631-POPUPFRAME: find the FRAME-DRAW leg.

windows.txt carries a per-window SHAPEFRAME field. The parser stores it
somewhere in the window record; the paint path blits that shape as the bevel.
This script:
  (a) disassembles the windows.txt parser's SHAPEFRAME keyword arm to find the
      record offset where SHAPEFRAME is stored;
  (b) scans the code segment for reads of that offset and reports the enclosing
      function start + the calls made nearby (shape blit candidates).
Base: work/ascend_restored.bin (base applied, image-relative addresses).
"""
import sys
from capstone import *

DATA = open('/home/hrethric/projects/ascendancy/work/ascend_restored.bin', 'rb').read()
CODE_LO, CODE_HI = 0x14bb0, 0x82bb3
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

# strings region base for payload strings (restored file): strings referenced
# by immediates like 0x845a8 (docs/re/_wip_tPOPUPLAYOUT.md P2).
def cstr(off):
    end = DATA.index(b'\x00', off)
    return DATA[off:end]

# ---- (a) locate the literal 'SHAPEFRAME' and the parser arm referencing it
import re
lit = DATA.find(b'SHAPEFRAME')
print('SHAPEFRAME literal at file off', hex(lit) if lit >= 0 else 'NOT FOUND')
if lit < 0:
    sys.exit(1)

# scan code for immediate == lit (little-endian)
imm = lit.to_bytes(4, 'little')
sites = []
start = CODE_LO
while True:
    i = DATA.find(imm, start, CODE_HI)
    if i < 0:
        break
    sites.append(i)
    start = i + 1
print('code refs to SHAPEFRAME literal:', [hex(s) for s in sites])

# disassemble a window around each ref to find the store offset
for s in sites:
    lo = max(CODE_LO, s - 0x60)
    print(f'--- disasm around {hex(s)} ---')
    for ins in md.disasm(DATA[lo:s + 0x60], lo):
        mark = ' <<<' if ins.address <= s < ins.address + ins.size else ''
        print(f'{ins.address:x}: {ins.mnemonic} {ins.op_str}{mark}')
