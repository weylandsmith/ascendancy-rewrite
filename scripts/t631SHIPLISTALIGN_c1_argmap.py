"""Mechanical cdecl arg-slot resolver for the row painter's blit.

Two independent frame analyses must agree before I state the blit's argument
roles. Analysis A walks the CALLER from its prologue with explicit esp.
Analysis B walks the CALLEE from its prologue with explicit ebp. They must
map the same physical stack slot to the same argument number.
"""
import sys, zipfile, re
sys.path.insert(0, "/home/hrethric/projects/ascendancy/scripts")
import r1_sav_scan as SS
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = "/home/hrethric/projects/ascendancy"
pay = open(ROOT + "/work/ascend_restored.bin", "rb").read()
anch = SS.build_anchors(pay)
mem = zipfile.ZipFile(ROOT + "/work/r1/playcap/save/46.sav").read("Memory")
v, _ = SS.find_base(mem, anch)
B, nv = v.most_common(1)[0]
md = Cs(CS_ARCH_X86, CS_MODE_32)


def esp_off(s):
    m = re.search(r"\besp\s*\+\s*(0x[0-9a-f]+|\d+)", s)
    if m:
        return int(m.group(1), 0)
    m = re.search(r"\besp\s*-\s*(0x[0-9a-f]+|\d+)", s)
    if m:
        return -int(m.group(1), 0)
    if re.search(r"\besp\s*\]", s):
        return 0
    return None


print("=== ANALYSIS A: caller 0x3a98b..0x3a9bd, esp tracked from 0 after prologue")
# The caller's esp at 0x3a986 (the 0x2fed0 call) is +8 per F13's frame; we only
# need RELATIVE deltas between the pushes and the 0x5d5a1 call.
esp = 0
pushes = []
for ins in md.disasm(mem[B + 0x3a98b:B + 0x3a9bd], 0x3a98b):
    m, o = ins.mnemonic, ins.op_str
    if m == "push":
        esp -= 4
        pushes.append((ins.address, esp, o))
        print("  %#x push %-22s -> slot %+d" % (ins.address, o, esp))
    elif m == "call":
        # cdecl: `call` pushes the return address AT esp, so during the call
        # arg_k == [esp + 4*k] with esp ALREADY decremented by the pushes, and
        # a plain `ret` restores esp to its pre-call value (esp UNCHANGED
        # here), `ret N` adds N. An earlier revision of this script did
        # `esp += 4` after the call, which shifted every later slot by one and
        # mis-numbered the 0x5d5a1 args -- see docs/re/_wip_t631SHIPLISTALIGN.md
        # F19 before trusting any output from this file.
        # `esp` here is the value AT the call instruction (pushes already
        # applied, retaddr not yet pushed), so arg_k == [esp + 4*(k-1)]:
        # arg1 is the LAST push. A plain `ret` restores esp to this same value;
        # `ret N` restores it to this value + N (0x2fed0 does the latter, which
        # is why its pushed out-param needs no caller cleanup).
        print("  %#x CALL %s  retaddr at %+d (esp unchanged after a plain ret)"
              % (ins.address, o, esp - 4))
        print("  ARGUMENT MAP (arg_k at [esp+4(k-1)]; arg1 == last push):")
        for k in range(1, 11):
            want = esp + 4 * (k - 1)
            who = [d for (a, s, d) in pushes if s == want]
            print("     arg%-2d  slot %+4d  = %s" % (k, want, who[0] if who else "--"))
    elif m == "add" and o.startswith("esp, "):
        n = int(o.split(", ")[1], 0)
        print("  %#x add esp,%#x  (cleans %d bytes = %d args)" % (ins.address, n, n, n // 4))
        esp += n

print()
print("=== ANALYSIS B: callee 0x5d5a1 prologue, ebp frame; label [ebp+o] uses")
print("    arg_k == [ebp + 4 + 4*(k-1)] == [ebp + 4k]")
for ins in md.disasm(mem[B + 0x5d5a1:B + 0x5d620], 0x5d5a1):
    o = ins.op_str
    m = re.search(r"\[ebp \+ (0x[0-9a-f]+)\]", o)
    tag = ""
    if m:
        off = int(m.group(1), 16)
        if off >= 8:
            k = (off - 4) // 4
            tag = "   <== arg%d" % k
    print("  %#07x  %-8s %s%s" % (ins.address, ins.mnemonic, o, tag))
