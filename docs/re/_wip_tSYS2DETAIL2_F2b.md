## F2b — THE FOUR PAINTER IMMEDIATES ARE UNAPPLIED LE FIXUPS (BREAKTHROUGH)

The BATCTRL msg-handler 0x16741 jump-table arms each do
`mov word [list+0x8c9],0x54 ; mov edx,IMM ; mov eax,[win+0xb5] ; call 0x33458`
(installer = `mov [eax+0x8fa],edx; ret`, the sole writer of the row-painter
slot, 20 call sites — tSHIPYARD4b F2). The four immediates read as 0x10 /
0x668 / 0x878 / 0x10 in ascend_restored.bin — which looked like junk because
work/fixup_sites.tsv classes these four slots `heap/other`, so
scripts/r1_restore_sites.py never rewrote them (contrast the CONTROL site
0x4df80, class image-payload: file 0x38b14 -> restored 0x4d6c4 = the gizlist
painter, tSHIPYARD4b's measured value).

THE DECODE (same arithmetic the control proves): runtime_value = 0x1d4000 +
raw_object_offset, and file-offset = runtime - P0 (P0 = 0x1bf450, OQ-011). So
a RAW unapplied slot inside obj0 holds the OBJ0 RELATIVE offset directly:
  0x16799 imm 0x010 -> obj0 0x10  -> FILE 0x14bc0 = fn 0x14bc0, THE OBJECT-ROW
                                   PAINTER (tSYS2A / tSYSSCR8 F46 family)
  0x16909 imm 0x668 -> obj0 0x668 -> FILE 0x15218 (prologue push esi/edi/ebp;
                                   sub esp,0x60; refs lib table 0x9f10c)
  0x16ac9 imm 0x878 -> obj0 0x878 -> FILE 0x15428 (same prologue shape, same
                                   0x9f10c lib-table reference)
  0x16c26 imm 0x010 -> fn 0x14bc0 again
VALIDATION (static, zero capture): all three decoded targets begin with a
Watcom prologue at a real function boundary in the disassembly (0x14bc0
`push esi/edi/ebp; sub esp,0x60`; 0x15218 and 0x15428 identical prologue
shape), each opens with `xor edx,edx; mov eax,0x9f10c` (the shape-cache
registry, the same lib-table base every row painter uses). A random 3-byte
immediate could not land on three prologue-starts. The 0x10 target IS the
already-cited 0x14bc0, whose 16-byte prologue + lib-table preamble was
independently documented in tSYS2A/tSYSSCR8 — the decode is corroborated by an
independent measurement, not just by the prologue heuristic.

=> THE SYSTEM-VIEW LIST HAS FOUR ROW PAINTERS, ONE PER [win+0xb9] ARM, all
   installed with pitch [list+0x8c9] = 0x54 = **84 px** (0x16790/0x16900/
   0x16ac0/0x16c1d):
     arm@0x1678a painter 0x14bc0  — own-SHIPS list (loops [0x43504] records
        with [rec+0x58]==4 && ([rec+0x54]>>16)==race 0x7458e)
     arm@0x168fa painter 0x15218  — requires [win+0xac] (selected record) != 0
     arm@0x16aba painter 0x15428  — THE BUILD-SLOT DETAIL LIST (the arm whose
        loop 0x16b2b inserts occupied slots with planitem flag&4 and sets the
        grey mode via 0x39b6c; gate [win+0xab]==2 && selected-record owner
        [rec+0x57] == current race [0x7458e])
     arm@0x16c17 painter 0x14bc0  — the object list over [0x43504]
   THE DETAIL-LIST ROW PITCH IS THEREFORE 84 px MEASURED FROM CODE (0x16ac0),
   which the parent doc had only guessed from a one-row witness (F13 "pitch 84
   DEFAULT, named seam"). SEAM CLOSED.
