# tNOTATION-1-AUDIT (2026-12-21) — how far the restored-image notation bug reaches

Task: STATE.md NEXT ACTION tNOTATION-1-AUDIT. Audit the five census scripts
named in docs/BLOCKED.md pitfall tNOTATION-1, and triage ledger rows whose
evidence carries the signature "field X reads 0 in N/N saves AND no
absolute-address writer for X exists".

TOOLS BUILT (all read the SAVE's runtime code bytes as ground truth):
  scripts/tNOTATION1_map.py      whole-span notation census + per-target audit
                                 (`--reloc-list` = the false-zero hazard set)
  scripts/tNOTATION1_sitetab.py  writes work/tNOTATION1_sites.tsv (every
                                 absolute-disp site: addr, true DS, the u32 the
                                 restored image carries, KEPT/RELOCATED, kind)
  scripts/tNOTATION1_writes.py   runtime-byte [base+disp] WRITE census — the
                                 replacement for the hand-enumerated tools
  scripts/tNOTATION1_field.py    per-DS-field "does any writer exist at all?"
                                 + the field's value across every save
Run under /home/hrethric/tools/revenv/bin/python (capstone).

## F1 THE SPLIT, MEASURED (save 55.sav, H=0x88, P0=0x1bf450)

Whole code span [0x14bb0,0x82bb0), absolute-form memory operands only, decoded
from runtime bytes (4726 sites):

    image KEPT (link-time DS offset)   4224   (89.4%)
    image RELOCATED (DS + 0x82bb0)      449   ( 9.6%)  -> 214 distinct DS fields
    ANOMALY (neither notation)           53   ( 1.1%)  -> see F2

Proof pair reproduced exactly as BLOCKED.md records it: 0x54c1e KEPT
(image 0x6a54), 0x54c5a and 0x54c81 RELOCATED (image 0x89604), and the payload
u32 differs from the restored u32 at exactly the two RELOCATED sites — so a
link-time-notation scan for "stores to 0x6a54" finds none.

MEASURED NEGATIVE that bounds the blast radius: **every relocated site has a
true DS < 0x82bb0** (relocated DS range 0x17f..0x9c54, 214 fields, zero at or
above 0x82bb0). So the spurious-match direction (a census of a HIGH DS field
picking up a low field's relocated sites) does NOT occur anywhere in this
binary. The bug is one-directional: it HIDES sites, it never invents them.
That is why the high-DS fields the queue worried about (0x9f100, 0xa200c,
0xa2044) are safe from false positives.

## F2 A SECOND, INDEPENDENT DEFECT: the restored image cannot be disassembled

A LINEAR capstone walk of work/ascend_restored.bin over the code span lands on
4592 absolute-form sites and MISSES known-real ones — 0x47dcd `mov cl,[0x7458e]`
and 0x54c1e `mov si,[0x6a54]` are never visited — because r1_restore_sites.py
replaces every differing ALIGNED u32, including ones inside instruction bodies
(the 53 ANOMALY sites above are exactly that: image bytes != payload bytes
mid-instruction, e.g. 0x2aaa9, 0x5f6ae). CONSEQUENCE, stronger than the pitfall
as written: any census that DISASSEMBLES the restored image is unreliable for
any absolute-displacement question, not only for relocated immediates. The
sound method is decode-from-the-save, then read the image u32 at the site the
runtime decode names. r1_t108_disp32_audit.py's SCAN 1 (raw u32 token scan) is
immune; its SCAN 2/3 objdump-boundary legs are not.

## F3 A THIRD DEFECT, FOUND WHILE AUDITING: the hand-enumerated [reg+disp]
writer censuses have a SIB base+index blind spot (this one is NOT the notation
bug — a [base+disp] displacement is a record FIELD offset, which the loader
never relocates, so tNOTATION-1 cannot touch it).

r1_t106_writers.py / r1_t107_writers_full.py generate SIB forms with
`(scale 00, index=100)` only, i.e. `[base+disp]`, never `[base+index+disp]`.
Measured on disp +0x1c0 (the relation-state cell, OQ-023's field):

    r1_t107_writers_full.py (restored image, re-run this iteration)  18 writes
    objdump of the same image (diplomacy.md's cross-check leg)       37 writes
    scripts/tNOTATION1_writes.py (runtime bytes, no enumeration)     26 record
                                                                      writes
                                                                      + 9 esp
                                                                      stack slots

The 9 sites the enumerator misses are ALL base+index — and they are the
relation-matrix cell writes themselves, because a matrix cell IS base+index:
0x274f8, 0x45572, 0x45584, 0x455d6, 0x455e8, **0x4562f**, **0x45641**, 0x4570c,
0x45722 (`mov BYTE PTR [edi+eax*1+0x1c0],3` and its mirror `[edx+esi*1+0x1c0],al`).
diplomacy.md §13 claims "Both methods return the SAME site set" — that claim is
FALSE as written: the enumerator missed the very sites §13's law cites
(0x4562f/0x45641 are the state:=3 ALLIANCE writes). THE CONCLUSION SURVIVES
ANYWAY because the objdump leg did find them and OQ-023 was closed on a live
state-3 observation, not on the enumerator. Corrected in diplomacy.md.
The other objdump-vs-tool difference is benign: the objdump extra 10 sites are
`[esp+0x1c0]` STACK SLOTS (0x18bf2, 0x19a74, 0x19eef, 0x1d71d, 0x1d77a,
0x25b06, 0x4552e, 0x4ace4, 0x4ad10, + the fld at 0x4ad47 which is a read), which
the runtime census separates out by design.

RULE ADDED: for "[reg+DISP] has no writer" claims, the authority is
scripts/tNOTATION1_writes.py (runtime decode, no opcode enumeration, esp-slot
writes reported separately), NOT r1_t86/t106/t107.

## F4 VERDICTS ON THE FIVE SUSPECT SCRIPTS

  r1_t86_write_census.py / r1_t106_writers.py / r1_t107_writers_full.py /
  r1_0x54_writer_sweep.py — NOT exposed to tNOTATION-1 (all four enumerate
  [reg+disp8]/[reg+disp32] with disp = a record field offset). Exposed to F2
  (boundary verification by disassembling the image) and to F3 (SIB base+index
  blind spot). Re-verified against runtime bytes for every offset their banked
  claims rest on:
    +0x54  (OQ-024 governor)  23 record writes + 29 esp-slot writes. All SIX
            0xFF clearers the doc names (0x21f3e, 0x37f93, 0x38a1f, 0x39296,
            0x3a159, 0x49dd2) plus the activator 0x38b26 are present; the extra
            writers are the 0x6xxxx-0x70xxx "different structure" cluster the
            doc already names plus the record-construct copy 0x3a65d (already
            named in _wip_t341.md). OQ-024's closure STANDS.
    +0x1c0 (OQ-023 relation cell) — see F3: law stands, cross-check claim wrong.
    +0x67  (income-law 6d(a) "no FPU touches [reg+0x67]") — runtime census: 30
            record writes, ALL mov, ZERO FPU operands touching +0x67. HOLDS.
    +0xccb (aicode S8.2 "one store, zero readers") — runtime census: exactly 1
            record write (0x37bb9 `mov byte ptr [ebp+0xccb],2`) and 0 reads.
            HOLDS, and holds against a non-enumerating method.
  r1_t108_disp32_audit.py — EXPOSED by construction (absolute disp32). Its two
            surviving claims re-derived from runtime bytes: "ds:0x7458e has
            EXACTLY two store sites" — CONFIRMED, exactly 0x21aa0 and 0x52cc6,
            and all 277 sites for that field are KEPT-notation so the scan
            could not have missed one. The +0xccb claim above. HOLDS.

## F5 LEDGER TRIAGE OF THE FAILURE SIGNATURE (the actual assignment)

Signature greps over docs/re/*.md ("no absolute", "zero writers", "no writer",
"never written", "reads 0 in") -> 84 lines; of those only 3 name a data address
>= 0x82bb0. Verdict each, measured with scripts/tNOTATION1_field.py:

  DS 0x9f100 (queue Q10's "selector has no writer", flowmap-fleetlist F5)
    NOTATION-SAFE, claim SURVIVES. Runtime ground truth: exactly ONE absolute
    site in the whole code span — 0x33356 `cmp dword ptr [0x2e1100], 0` — image
    value 0x9f100 KEPT (never rewritten by the restore script), and it is a
    READ, not a store. Zero relocated sites, so hiding is impossible. Value
    0x0 in 20/20 saves. Q10's CAUTION is discharged: the live read of ds:0x9f100
    during play remains the only open question and needs no re-derivation first.

  DS 0xa200c (OQ-022 music engine, "all-zeros 10/10 saves")
    STRENGTHENED, not weakened. Runtime bytes contain ZERO absolute references
    to 0x2e400c anywhere in the code span (the 3 raw u32 occurrences of that
    byte pattern in code are inside instruction immediates/operands, not disp
    fields — checked against the decoded site table). Value 0x0 in 20/20 saves.
    The zero-reading leg no longer needs the "no writer" argument at all: there
    is no reader either. OQ-022's closure (guard @0x59984 precedes the checked
    call) is untouched.

  DS 0x895c2 (fleet-row art lib slot, "Writer of 0x895c2: ZERO direct writers",
  _wip_t434.md:94, echoed ships.md:3336 and _wip_tFLEETROW1.md:52)
    THIS ONE WAS WRONG, and the notation bug is exactly why. 0x895c2 is not a DS
    offset at all — it is PAYLOAD-FILE notation for DS 0x6a12 (0x895c2 -
    0x82bb0). The real field HAS a writer:
        0x51db7  mov word ptr [0x248a12], ax        (image shows 0x6a12, KEPT)
      inside function 0x51b68, with ax = WORD[race*2 + 0x2b1d60] loaded at
      0x51daf from the race byte BYTE [0x2b658e] (0x51daa).
    MEASURED (100 saves across 5 banks): DS 0x6fd60 table = [14,15,16,17,18,19,
    20] for indices 0..6 in 100/100 saves; race byte DS 0x7458e == 0 in
    100/100 -> slot = 14, which is exactly the value t434 witnessed and the
    slot whose cached name is 'DATA\SMSHIP19.SHP'. So the per-race lib-slot
    mapping t434 marked "[INFERRED] from the preload string law" now has a
    CITED WRITER and a CITED TABLE, and the "zero writers" claim is retracted.
    The doc's VALUE (slot 14) was always right — it read the right bytes; only
    the address label was in the wrong notation, and the writer census that
    reported "zero" scanned the wrong address space.
    NOTE the sibling fields follow the same law and none is a "dead global":
    DS 0x6a14 (image 0x895c4) writer 0x51e20, DS 0x6a16 (image 0x895c6) writers
    0x51dbf/0x51ddd, each guarded by a `cmp ax, 0xffff` then a name lookup at
    0x244b30 'DATA\planets.shp' / 0x244b4f 'DATA\suns.shp' — i.e. 0x6a12/14/16
    are a TRIPLE of lib-slot globals (smship / planets / suns) initialised
    lazily from the same table path. 0xffff = "not yet loaded".

  The other 33 high-DS citations in docs/re (0x82f69, 0x83052, 0x8305a, 0x83202,
  0x85312, 0x88b88, 0x895dc, ...) are FLOAT/STRING CONSTANTS cited in payload
  notation, and every one sampled reads the SAME VALUE at both addresses
  (0x88b88 -> 0.017453292 = pi/180 at both payload 0x88b88 and runtime DS
  0x5fd8; likewise -1.0, 16384.0, 960.0, 2.0). Their VALUES are right because
  the value was read from the payload file, which is where payload notation
  points. Only the LABEL is in the wrong space, and only for readers who go
  looking at runtime DS. One exception worth naming: 0x895dc is cited as "g = 32"
  and the runtime DS 0x6a2c value IS 0x20 = 32, while payload 0x895dc holds 5 —
  so that doc's value came from runtime, and its label is the wrong space. No
  conclusion in those docs changes.

## F6 BOTTOM LINE

NO closed ledger row is invalidated by tNOTATION-1. The two rows the pitfall
nominated are, on runtime-byte re-derivation, safe (0x9f100) or strengthened
(0xa200c). One claim IS wrong and is retracted here: the fleet-row slot global
"zero writers" (F5, DS 0x895c2 -> DS 0x6a12, writer 0x51db7, table DS 0x6fd60).
Two TOOL defects are new and are the durable product of this audit: the restored
image is not disassemblable (F2), and the enumerated [reg+disp] censuses miss
base+index forms (F3) — the latter silently missed 9 of 27 writers to the very
relation cell OQ-023 was closed on.
