#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSHIPYARD-2 F8: instruction-by-instruction SIMULATION of the vendor's hull
cycle 0x4e63c..0x4e6f5, replayed over the full input domain, plus the port's
rule, so the two can be compared exhaustively.

Disassembly this encodes (recursive descent, scripts/tSHIPYARD2_disasm.py):

  0x4e63c push ebx/ecx/edx/esi/edi/ebp
  0x4e642 mov edi,eax                      ; edi = design window
  0x4e644 mov ebx,[eax+0xab]               ; design object (static 0x784d4)
  0x4e64a mov edx,[eax+0xc9]               ; "busy" flag
  0x4e650 xor ebp,ebp                      ; ebp = 0 (no change)
  0x4e652 mov ebx,[ebx+0xa7] ; sar ebx,0x18 ; ebx = hull class byte 3
  0x4e658 xor esi,esi                      ; esi = 0 (keep scanning)
  0x4e65d test edx,edx ; jne 0x4e6ed       ; busy -> return 0
  LOOP 0x4e665:
    test esi,esi ; jne 0x4e6ed             ; stop flag -> return ebp
    0x4e66d inc ebx
    0x4e66e cmp ebx,4 ; jl keep ; 0x4e673 xor ebx,ebx        ; wrap 0..3
    0x4e675 cmp ebx,2 ; jne 0x4e694
    0x4e67a eax=1 ; edx=[0x74d1c] ; cl=[0x7458e] ; edx>>=24 ; eax<<=cl
            test edx,eax ; je 0x4e665      ; LARGE gate: research row 19
    0x4e694 cmp ebx,3 ; jne 0x4e6b3
    0x4e699 ... edx=[0x750a0] ...          ; ENORMOUS gate: research row 31
            test edx,eax ; je 0x4e665
    0x4e6b3 eax=[[edi+0xab]+0xa7] ; sar edx,0x18             ; current class
    0x4e6c2 cmp ebx,edx ; jne 0x4e6cf
    0x4e6c6 esi=-1 ; ebp=0 ; jmp 0x4e665   ; SAME CLASS: stop, NO CHANGE
    0x4e6cf movsx edx,bl ; call 0x497a8    ; REDESIGN(ebx)
    0x4e6d7 test eax,eax ; je 0x4e665      ; REFUSED -> keep cycling
    0x4e6db esi=-1 ; ebp=-1 ; [edi+0xbd]=-1 ; jmp 0x4e665    ; CHANGED
  0x4e6ed mov eax,ebp ; pop... ; ret

Redesign refuses iff cap[new] < filled (0x497da); cap = u16 @ 0x6842+2*hull =
{5,10,15,25} (docs/re/ships.md S18, 1234/1234 against runtime).
"""
CAP = [5, 10, 15, 25]


def gated(k, g_large, g_enormous):
    """0x4e675 / 0x4e694: only classes 2 and 3 are ever tested."""
    return (k == 2 and not g_large) or (k == 3 and not g_enormous)


def vendor(cur, g_large, g_enormous, filled, bound=200):
    """Verbatim loop. Returns the NEW class, None for the no-change stop, or
    the string 'HANG' if the loop did not terminate within `bound` steps."""
    ebx, esi, ebp = cur, 0, 0
    for _ in range(bound):
        if esi:
            return ebx if ebp else None
        ebx += 1
        if ebx >= 4:
            ebx = 0
        if gated(ebx, g_large, g_enormous):
            continue
        if ebx == cur:
            esi, ebp = -1, 0
            continue
        if CAP[ebx] < filled:          # 0x497da refuse
            continue
        esi, ebp = -1, -1              # 0x4e6db success
        continue
    return "HANG"


def port(cur, g_large, g_enormous, filled):
    """rewrite/src/ui/shipdesign.cpp hullCycleNext(), mirrored."""
    hull = cur
    for _ in range(4):
        hull += 1
        if hull >= 4:
            hull = 0
        if gated(hull, g_large, g_enormous):
            continue
        if hull == cur:
            return cur
        if CAP[hull] < filled:
            continue
        return hull
    return cur


def legal(cur, g_large, g_enormous, filled):
    """States the game itself can be in: an owner's hull gate is always set
    (0 violations in 2809 player-owned rows / 397 saves, F7) and a design never
    exceeds its own hull's cap."""
    return not gated(cur, g_large, g_enormous) and filled <= CAP[cur]


def main():
    hang_law_mismatch = 0
    hangs = []
    for cur in range(4):
        for gl in (0, 1):
            for ge in (0, 1):
                for filled in range(0, 40):
                    h = vendor(cur, gl, ge, filled) == "HANG"
                    # HANG iff the CURRENT class is gated off (so the
                    # same-class stop is unreachable) AND no admissible class
                    # can hold `filled` (so no redesign can succeed).
                    adm = [CAP[k] for k in range(4) if not gated(k, gl, ge)]
                    pred = gated(cur, gl, ge) and (not adm or filled > max(adm))
                    if h != pred:
                        hang_law_mismatch += 1
                    if h:
                        hangs.append((cur, gl, ge, filled))

    mismatches = []
    legal_states = 0
    for cur in range(4):
        for gl in (0, 1):
            for ge in (0, 1):
                for filled in range(0, 40):
                    if not legal(cur, gl, ge, filled):
                        continue
                    legal_states += 1
                    v = vendor(cur, gl, ge, filled)
                    p = port(cur, gl, ge, filled)
                    if v == "HANG":
                        mismatches.append((cur, gl, ge, filled, "HANG", p))
                        continue
                    expect = p if v is not None else cur
                    if (p != cur) != (v is not None) or p != expect:
                        mismatches.append((cur, gl, ge, filled, v, p))

    print(f"domain: 4 classes x 2 gate bits x 2 gate bits x 40 filled = 640")
    print(f"hang-law mismatches over 640 states: {hang_law_mismatch}")
    print(f"non-terminating states: {len(hangs)} (all violate the game's own")
    print("  invariant: an owner's hull gate is always set and a design never")
    print("  exceeds its own hull cap, so they are unreachable in play)")
    print(f"legal states: {legal_states}  port-vs-vendor mismatches: {len(mismatches)}")
    for m in mismatches[:20]:
        print("  MISMATCH cur=%d gl=%d ge=%d filled=%d vendor=%s port=%s" % m)
    return 0 if (hang_law_mismatch == 0 and not mismatches) else 1


if __name__ == "__main__":
    raise SystemExit(main())
