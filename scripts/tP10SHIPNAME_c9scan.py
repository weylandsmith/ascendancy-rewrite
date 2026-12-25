
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
data=open("work/ascend_restored.bin","rb").read()
md=Cs(CS_ARCH_X86,CS_MODE_32)
LO,HI=0x14bb0,0x82bb0
seen={}
pos=LO; stops=0
while pos<HI:
    n=0
    for ins in md.disasm(data[pos:pos+0x4000],pos):
        n+=1
        o=ins.op_str
        if "+ 0xc9]" in o and not o.split("[")[0].strip().endswith("word") and not o.split("[")[0].strip().endswith("byte"):
            seen[ins.address]=f"{ins.mnemonic} {o}"
        pos=ins.address+ins.size
    if n==0:
        stops+=1; pos+=1
print("refs",len(seen),"stops",stops)
for a in sorted(seen): print(f"  {a:05x}  {seen[a]}")
