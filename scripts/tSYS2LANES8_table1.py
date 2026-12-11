#!/usr/bin/env python3
"""tSYS2LANES8 probe 1: is the WORD table at image 0x88f76 / DS 0x63c6 present
in the restored exe image, and what does it look like?

Static facts to test:
  0x88f76 - 0x82bb0 == 0x63c6  -> the two disasm displacements are the SAME
  table, one expressed in payload-file/image offsets (obj0 code site 0x21b2c
  uses the image offset 0x88f76) and one in data-segment offsets (obj1 code
  sites 0x21b45/0x23e96/0x23f1b/0x24590 use DS offset 0x63c6).
"""
import struct

d = open('/home/hrethric/projects/ascendancy/work/ascend_restored.bin', 'rb').read()
print('image size', hex(len(d)))
print('0x88f76 - 0x82bb0 =', hex(0x88f76 - 0x82bb0))

OFF = 0x88f76
print('raw bytes @0x88f76:', d[OFF:OFF+96].hex())
print()
print('as WORDs from 0x88f76 (index: value) 40 entries:')
w = [struct.unpack_from('<H', d, OFF + 2*i)[0] for i in range(40)]
print(w)
print()
print('as WORDs from 0x88f00 (wider context, idx rel 0x88f76):')
base = 0x88f00
ctx = [struct.unpack_from('<H', d, base + 2*i)[0] for i in range(96)]
print(ctx)
print()
# neighbours context: what is around it
print('bytes @0x88f40..0x88f76:', d[0x88f40:OFF].hex())
print('bytes @0x89000..0x89080:', d[0x89000:0x89080].hex())
