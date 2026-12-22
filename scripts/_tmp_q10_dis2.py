import sys
from capstone import *
pay = open('work/ascend_payload.bin', 'rb').read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
for spec in sys.argv[1:]:
    a, n = spec.split(':')
    a, n = int(a, 16), int(n, 16)
    print(f"== 0x{a:x} len 0x{n:x} ==")
    for i in md.disasm(pay[a:a+n], a):
        print(f"  {i.address:x}  {i.bytes.hex():<12} {i.mnemonic} {i.op_str}")
