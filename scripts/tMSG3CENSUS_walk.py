#!/home/hrethric/tools/revenv/bin/python3
"""tMSG3CENSUS step 6 — DETERMINISTIC msg-3 walk per handler.

Fixes vs deep2.py: (a) msg-id comparisons are DETERMINISTIC (id is fixed at 3)
— follow only the taken edge; (b) jump tables with segment prefix
`jmp dword ptr cs:[eax*4 + disp]` are followed (index tracked as linear fn of
edx); (c) prints the terminal block disassembly so the msg-3 effect is readable.
"""
import re, struct, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

DATA = open("work/ascend_restored.bin", "rb").read()
LO, HI = 0x14BB0, 0x82BB0
OBJ1 = 0x82BB0
md = Cs(CS_ARCH_X86, CS_MODE_32)
_c = {}
def decode(a):
    if a in _c: return _c[a]
    r = None
    if LO <= a < HI - 15:
        for ins in md.disasm(DATA[a:a+15], a):
            r = (ins.mnemonic, ins.op_str, ins.size); break
    _c[a] = r
    return r
def u32(a): return struct.unpack_from("<I", DATA, a)[0]

CMP = re.compile(r"^(?P<reg>[a-z]+),\s*(?P<val>0x[0-9a-f]+|\d+)$")
R32 = {"ax":"eax","dx":"edx","bx":"ebx","cx":"ecx","si":"esi","di":"edi","bp":"ebp",
       "eax":"eax","ebx":"ebx","ecx":"ecx","edx":"edx","esi":"esi","edi":"edi","ebp":"ebp"}
JCOND = {
    "je": lambda c,v: c==v, "jz": lambda c,v: c==v, "jne": lambda c,v: c!=v, "jnz": lambda c,v: c!=v,
    "jb": lambda c,v: c<v, "jnae": lambda c,v: c<v, "jbe": lambda c,v: c<=v, "jna": lambda c,v: c<=v,
    "jae": lambda c,v: c>=v, "jnb": lambda c,v: c>=v, "ja": lambda c,v: c>v, "jnbe": lambda c,v: c>v,
    "jl": lambda c,v: c<v, "jnge": lambda c,v: c<v, "jle": lambda c,v: c<=v, "jng": lambda c,v: c<=v,
    "jge": lambda c,v: c>=v, "jnl": lambda c,v: c>=v, "jg": lambda c,v: c>v, "jnle": lambda c,v: c>v,
}

def walk(entry, msg_id=3, max_steps=400):
    """deterministic walk while the compared reg is linear in edx; unknown-reg
    comparisons fork (rare). Returns list of (path, terminal, term_addr)."""
    results = []
    # state (addr, path, visited, lin: reg->(coef,konst) wrt msg id)
    stack = [(entry, [], frozenset(), {"edx": (1, 0)})]
    steps = 0
    while stack and steps < max_steps:
        a, path, vis, lin = stack.pop()
        steps += 1
        while True:
            d = decode(a)
            if a in vis or d is None:
                results.append((path, "LOOP/UNRESOLVED", a)); break
            vis = vis | {a}
            mn, ops, sz = d
            low = ops.lower()
            if a == 0x336b4:
                results.append((path + [f"{a:#x}->generic"], "GENERIC-DROP", a)); break
            if mn == "cmp":
                m = CMP.match(ops.replace("dword ptr ", "").replace("word ptr ", ""))
                if m and m.group("reg") in R32 and R32[m.group("reg")] in lin:
                    c0, k0 = lin[R32[m.group("reg")]]
                    val = int(m.group("val"), 0)
                    nxt, dn = a + sz, decode(a + sz)
                    if dn and dn[0] in JCOND and dn[1].split()[0].startswith("0x"):
                        tgt = int(dn[1].split()[0], 16)
                        if (c0, k0) == (1, 0):        # deterministic on msg id
                            t = JCOND[dn[0]](msg_id, val)
                            path = path + [f"{a:#x} cmp {m.group('reg')},{val:#x} {dn[0]}{'T' if t else 'F'}"]
                            a = tgt if t else nxt + dn[2]
                            continue
                        # unknown linear value: fork both, marked
                        stack.append((tgt, path + [f"{a:#x} cmp{m.group('reg')},{val:#x}({c0}*id{k0:+d}) {dn[0]}T?"], vis, dict(lin)))
                        path = path + [f"{a:#x} cmp{m.group('reg')},{val:#x}({c0}*id{k0:+d}) {dn[0]}F?"]
                        a = nxt + dn[2]; continue
            if mn == "mov":
                parts = [t.strip() for t in low.split(",", 1)]
                if len(parts) == 2:
                    d0, s0 = parts
                    msl = re.match(r"dword ptr \[(?:ebp|esp) - (0x[0-9a-f]+|\d+)\]", d0)
                    msl2 = re.match(r"word ptr \[(?:ebp|esp) - (0x[0-9a-f]+|\d+)\]", d0)
                    msr = re.match(r"dword ptr \[(?:ebp|esp) - (0x[0-9a-f]+|\d+)\]", s0)
                    msr2 = re.match(r"word ptr \[(?:ebp|esp) - (0x[0-9a-f]+|\d+)\]", s0)
                    if (msl or msl2) and s0 in R32 and R32[s0] in lin:
                        lin[("slot", (msl or msl2).group(1))] = lin[R32[s0]]
                    elif (msl or msl2) and s0 in ("edx", "dx"):
                        lin[("slot", (msl or msl2).group(1))] = (1, 0)
                    elif msr or msr2:
                        v = lin.get(("slot", (msr or msr2).group(1)))
                        if v is not None and d0 in R32:
                            lin[R32[d0]] = v
                        elif d0 in R32:
                            lin.pop(R32[d0], None)
                    elif (msl or msl2):
                        # slot overwritten from a non-lineage source -> kill it
                        lin.pop(("slot", (msl or msl2).group(1)), None)
                    elif d0 in R32:
                        d32 = R32[d0]
                        if s0 in ("edx", "dx"): lin[d32] = (1, 0)
                        elif s0 in R32 and R32[s0] in lin: lin[d32] = lin[R32[s0]]
                        elif re.fullmatch(r"0x[0-9a-f]+|\d+", s0): lin[d32] = (0, int(s0, 0))
                        else: lin.pop(d32, None)
                a += sz; continue
            if mn in ("inc", "dec", "add", "sub") and low.split(",")[0].strip() in R32:
                d32 = R32[low.split(",")[0].strip()]
                parts = [t.strip() for t in low.split(",", 1)]
                if d32 in lin and len(parts) == 2 and re.fullmatch(r"0x[0-9a-f]+|\d+", parts[1]):
                    c0, k0 = lin[d32]; k1 = int(parts[1], 0)
                    lin[d32] = (c0, k0 + (k1 if mn == "add" else -k1)) if mn in ("add","sub") else (c0, k0 + (1 if mn == "inc" else -1))
                else:
                    lin.pop(d32, None)
                a += sz; continue
            if mn == "call":
                if ops.startswith("0x"):
                    t = int(ops.split()[0], 16)
                    if t == 0x336b4:
                        results.append((path + [f"{a:#x}->generic"], "GENERIC-DROP", a)); break
                    # record the callee as a leaf, and RESUME after the call
                    # with caller-clobbered registers dropped from `lin`
                    # (spill slots [ebp-x] survive calls and keep their msg-id
                    #  lineage — that is how handlers re-load the msg id after
                    #  prologue helper calls, e.g. 0x3aa47 mov edx,[ebp-4]).
                    results.append((path + [f"{a:#x} call {t:#x}"], "CALL-LEAF", a))
                    lin2 = {k: v for k, v in lin.items() if isinstance(k, tuple)}
                    path = path + [f"{a:#x} call {t:#x}..ret"]
                    stack.append((a + sz, path, vis, lin2))
                    continue
                results.append((path + [f"{a:#x} call {ops}"], "INDIRECT-CALL", a)); break
            if mn == "jmp":
                if ops.startswith("0x"):
                    a = int(ops.split()[0], 16); continue
                m = re.match(r"dword ptr (?:cs:)?\[(e?[a-z]+) \* 4 \+ (0x[0-9a-f]+)\]", ops)
                if m:
                    ireg, disp = R32.get(m.group(1)), int(m.group(2), 16)
                    if ireg in lin:
                        c0, k0 = lin[ireg]
                        idxv = c0 * msg_id + k0
                        if 0 <= idxv <= 0x60:
                            tgt = u32(disp + idxv * 4)
                            path = path + [f"{a:#x} jt[{disp:#x}][{idxv}]->{tgt:#x}"]
                            a = tgt; continue
                    results.append((path + [f"{a:#x} jmp {ops}"], "JT-UNRESOLVED", a)); break
            if mn == "ret":
                results.append((path, "RET", a)); break
            a += sz
    return results

HANDLERS = {
    0x88400: 0x156d4, 0x88498: 0x1aef8, 0x885cc: 0x2a290, 0x885fc: 0x26b34,
    0x88688: 0x2bee0, 0x886a0: 0x2b414, 0x886b8: 0x2b384, 0x887f0: 0x33940,
    0x88808: 0x33708, 0x88820: 0x32664, 0x88838: 0x320f8, 0x88850: 0x31760,
    0x8889c: 0x33ff8, 0x888d0: 0x354f8, 0x88934: 0x37b6c, 0x8894c: 0x37894,
    0x88964: 0x36348, 0x889b4: 0x3cb00, 0x889cc: 0x3aa08, 0x88a00: 0x3d2fc,
    0x88a60: 0x47614, 0x88ac4: 0x4dd50, 0x88b40: 0x528ec, 0x88b58: 0x51cc4,
    0x88b70: 0x51834, 0x88bf4: 0x5a580,
}
only = [int(x, 16) for x in sys.argv[1:]] if len(sys.argv) > 1 else sorted(HANDLERS)
for v in only:
    h = HANDLERS[v]
    res = walk(h)
    print(f"\n### table {v:#x} handler {h:#x}")
    for path, term, ta in res:
        print(f"  [{term}@{ta:#x}]  " + " > ".join(path[-10:]))
        if term in ("CALL", "RET", "JT-UNRESOLVED", "INDIRECT-CALL", "LOOP/UNRESOLVED"):
            print("    TERMINAL BLOCK:")
            a = ta - 0
            # print terminal block: from terminal backwards is messy; print forward 12 insns
            for _ in range(14):
                d = decode(a)
                if not d: break
                print(f"      {a:#07x}  {d[0]} {d[1]}")
                a += d[2]
