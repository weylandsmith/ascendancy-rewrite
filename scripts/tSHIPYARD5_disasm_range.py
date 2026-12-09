import sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
d = open('/home/hrethric/projects/ascendancy/work/ascend_restored.bin', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
for i in md.disasm(d[lo:hi], lo):
    print(f'{i.address:x}  {i.bytes.hex():18s} {i.mnemonic} {i.op_str}')
