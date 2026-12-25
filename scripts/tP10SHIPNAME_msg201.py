"""Find the generic widget message handler that receives msg 201 (0xc9) — the
input field's send-message id set at 0x557ed (`mov word [ecx+0x5b],0xffff` /
0x557f3 `mov word [ecx+0x5d],5`).  A widget's SENDMESSAGE id is stored at
widget+0x45 (windows.txt SENDMESSAGE field; 0x558ca does the same for the OK
button with id 0).  So the generic dispatch that posts [w+0x45] is the input
handler's consumer.  Find `cmp ...0xc9` / `cmp word...,0xc9` sites and the
generic dispatcher (0x56ca4 posts targeted msgs per _wip_tYAWTRIG)."""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)
LO, HI = 0x14BB0, 0x82BB0
hits = []
pos = LO
while pos < HI:
    n = 0
    for ins in md.disasm(data[pos:pos + 0x4000], pos):
        n += 1
        pos = ins.address + ins.size
        o = ins.op_str
        if ins.mnemonic == "cmp" and (o.endswith("0xc9") or o.endswith("0xc9]")):
            hits.append((ins.address, f"{ins.mnemonic} {o}"))
    if n == 0:
        pos += 1
print("cmp-against-0xc9 sites:")
for a, t in hits:
    print(f"  {a:05x}  {t}")
for a, _ in hits:
    s = max(LO, a - 40)
    print(f"\n--- context {a:#x} ---")
    for x in md.disasm(data[s:a + 60], s):
        print(f"  {x.address:05x}  {x.mnemonic} {x.op_str}")
