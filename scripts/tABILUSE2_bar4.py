#!/usr/bin/env python3
"""tABIL-USE-2 step 4: settle the ONE-BAR-vs-SUPPRESSED-CANCEL seam.

Established so far (disasm, base-0 restored image):
  * [window+0x67] = child-pointer ARRAY (alloc 0x30c5a `mov [ecx+0x67],eax`
    after call 0x2a51c with ebx=0x50; append 0x30c8a `mov [eax+edx*4],esi`).
    Iteration idiom 0x26fb0..0x26fc7 walks it stride 4 to 0x50 = 20 slots.
  * block loader 0x344aa: `mov eax,[ebp+0x76]; mov edx,[ebp+0x72];
    mov eax,[eax+0x67]; add eax,edx; mov eax,[eax]; add eax,0x20` then strcpy
    from a local buffer -> THE LOADER COPIES A RECORD'S TEXT INTO
    parent->child[idx]->+0x20.
  * ABILITYWIN not-ready leg 0x37c53: `mov edx,[ebp+0x67]; mov edi,[edx+4];
    add edi,0x20` -> strcpy(child[1]+0x20, static 0x1e "OK").
  * the same leg FIRST calls 0x56ca4 with eax=0x7a35c, ebx=2, ecx=0, edx =
    child[0]->+0x41, stack arg 0.

Questions this script answers:
  A. In the loader, WHICH record kinds reach the 0x344aa child-label write,
     and how does [ebp+0x72] (the child index) advance?
  B. What does 0x56ca4 do with ebx=2 (hide? enable? z-order?)
  C. Who DRAWS child+0x20 (the label) -> is the child array the visible bar?
"""
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

data = open("work/ascend_restored.bin", "rb").read()
md = Cs(CS_ARCH_X86, CS_MODE_32)


def disasm(lo, hi, note, limit=1000, stop_ret=False):
    print(f"\n== {note}  [{hex(lo)}..{hex(hi)}] ==")
    n = 0
    for ins in md.disasm(data[lo:hi], lo):
        print(f"{ins.address:08x}  {ins.mnemonic:7s} {ins.op_str}")
        n += 1
        if n > limit:
            print("  ... truncated")
            break
        if stop_ret and ins.mnemonic.startswith("ret"):
            break


disasm(0x34440, 0x345e0, "A. loader child-label region (button branch?)")
disasm(0x56CA4, 0x56D60, "B. callee 0x56ca4 (ebx=2 from the not-ready leg)")
