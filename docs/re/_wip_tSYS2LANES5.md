
## F1 (tSYS2LANES-5) — SEAM G3: THE lane+0x23 bit0 CLEAR SITE IS FOUND (static).
Method note: the byte-level sweep scripts/tSYS2LANES5_bytesweep.py (32-bit
mod=01 disp8 + SIB + disp32 forms of every write opcode 0x80/0x81/0x83 grp
{add,and,sub,xor}, 0x88/0x89 mov, 0xc6/0xc7 mov-imm, displacements 0x20..0x23
so overlapping word/dword writes are caught) over code [0x14bb0,0x82bb0) is
the RIGHT tool, not a grep of r331_disasm.txt: linear objdump desyncs here
(banked pitfall) and indeed had NO line at 0x2525e (see below).

COMPLETE WRITE SET touching lane+0x23 (verified hit-by-hit; the sweep's other
hits are all non-lane contexts — item-array +0x23 dword at 0x1c505 (kind-3
draw flag, banked F14), race-row byte at 0x440a6 (banked), string-table junk
at 0x7f9b6 (data island, disassembles as garbage around it)):
  SET   0x247f7 `or BYTE [esi+0x23],0x1`   fn 0x2446c ship-in-lane (closed prior)
  BIT1  0x4cbfd `and BYTE [esi+0x23],~2` / 0x4cc0e `or BYTE [esi+0x23],2` (bit-1 only)
  CLEAR 0x2525e `66 c7 42 21 00 00` `mov WORD [edx+0x21],0` in a loop
        edx = ebp+0x3337 base, stride 0x27 = LANE RECORD STRIDE, bound WORD
        ds:0x177d3 = lane count — CLEARS lane+0x21 AND lane+0x22 (the whole
        word at +0x21), so it clears bit0 of +0x23 as the HIGH BYTE of a WORD
        write at +0x21. THIS is why the earlier byte-grep for `and BYTE
        [r+0x23],~1` found nothing: the clear is not a bit-op on +0x23 at all.

CONTEXT (recursive-descent 0x25056..0x252fa, scripts/tSHIPYARD2_disasm.py
RANGE="0x25056 0x25300"): the enclosing function is the TURN-ADVANCE pass:
  0x25056 call 0x252fc  (per-turn sub, reads WORD ds:0x13b98)
  0x25062..0x25088 loop over diplomacy rows [ebp+6] stride 0x1ee, count
          [ebp+0xd86]>>16, skipping the local race [0x7458e], calling 0x3e6e0
          per foreign race row
  0x2508a call 0x3e6e0 on the LOCAL race row [0x12e16 + 494*r]
  0x250aa gate [0x10ba0] != -1 -> 0x2524a (the non-sim path)
  0x2524a: THE CLEAR LOOP (above), then tests BYTE [[0x12e16+494*r]+0x14] bit
          (1<<local-race) -> sets [ebp+0x354eb] = 1/0 and calls 0x24274 when set.
  0x252cd: turn counter [ebp+0] += 1; when [ebp+0x30700]==0 && [0x10ba4]==0
          call 0x24a34 (the end-ctrl evaluator, OQ-021).
So the vendor clears EVERY lane's +0x21/+0x22 word once per turn-advance,
immediately before the end-of-turn evaluator — bit0 is NOT sticky state; it is
RECOMPUTED each turn by whoever sets it after the clear.
  SET-side caller: 0x2446c (ship-in-lane nearest-star search) has ONE caller
  0x23513 (single callsite; enclosing fn = the ship-move/arrival pass — to be
  named next). Order question (does the set run BEFORE the clear in the same
  turn, i.e. what a save at end-of-turn shows) -> save census F2.

## F1 CORRECTION (same session — the F1 claim above is WRONG, keep both for the
## trail): `mov WORD [edx+0x21],0` covers bytes +0x21 and +0x22 ONLY (little-
## endian word), NOT +0x23. The 0x2525e turn-advance loop clears the lane's
## +0x21/+0x22 word (the +0x21 visibility flag the loader 0x24397 re-sets via
## 0x24274 — that IS its clear site), but it does NOT touch bit0 of +0x23.
## The 0x2525f `mov DWORD [edx+0x21],0x66400000` sweep hit is a LINEAR-DESINC
## ARTIFACT of the same bytes (recursive descent at 0x2525e gives the WORD
## write; the 0x66 is the operand-size prefix) — a live demonstration of why
## the byte sweep needs recursive-descent triage.
## CONSEQUENCE: seam G3 is NOT closed by 0x2525e. Full sweep write-set for
## byte +0x23 (lane stride 0x27, base ebp+0x3337 == DS+0x16147 proven: the
## clear loop's lea edx,[ebp+0x3337] + stride 0x27 + count 0x177d3 = exactly
## the lane pool): SET 0x247f7 (|1), bit-1 pair 0x4cbfd/0x4cc0e, race-row
## context 0x440a6 (NOT a lane), + the overlapping-displacement candidates
## triaged in F2.

## F2 — SEAM G3 MEASURED: bit0 is STRUCTURAL, NOT AN ACTIVITY FLAG (F4's
## semantic REFUTED), and NO CLEAR SITE EXISTS (exhaustive sweep, not a gap).
CENSUS (scripts/tSYS2LANES5_census2.py over ALL 34 save banks, 20 saves each,
turns 1086..1255 read from [ebp+0]=DS+0x12e10):
  - campaign game (33 banks, endpoint-signature identical): count WORD
    ds:0x177d3 = 58 lanes, bit0 of lane+0x23 set on EXACTLY lanes 50..57 in
    EVERY save of EVERY bank — 170 turn steps, ZERO transitions (v1 census
    output: `+23 cleared [] set []` on every consecutive pair).
  - tutorial game (bank-t273-tutorial645, t645): count = 56, bit0 set on
    EXACTLY lanes 50..55.
  - BOTH games have star count WORD ds:0x16145 = 50 (the stride-0x60 star
    table count — 0x28fc0's loop bound, NOT a lane count). So the invariant
    in two independent games is: bit0 SET iff lane index >= (star count), i.e.
    on the TAIL ENTRIES of the lane array (58-50=8 campaign, 56-50=6 tutorial).
  - lane+0x22 is 0 in every lane of every save (the bit-1 pair 0x4cbfd/0x4cc0e
    never fires in these saves); lane+0x21 (visibility, loader 0x24397) varies
    per-lane 0/1 and is what the 0x2525e turn-advance WORD clear actually
    covers (see F1 CORRECTION: `mov WORD [edx+0x21],0` covers +0x21/+0x22 only).
SWEEP COMPLETENESS (scripts/tSYS2LANES5_bytesweep.py, 32-bit mod=01 disp8 +
SIB + disp32, opcodes 0x80/81/83 grp{add,adc,sbb,and,sub,xor} 0x88/0x89 mov
0xc6/0xc7 mov-imm, displacements 0x20..0x23 to catch overlapping word/dword
writes, over code [0x14bb0,0x82bb0)): the ONLY writers touching byte lane+0x23
are 0x247f7 (or |=1, fn 0x2446c), 0x4cbfd/0x4cc0e (bit-1 pair), 0x440a6 (race
row, not a lane), plus overlapping-displacement hits triaged as non-lane
(item-array +0x23 dword 0x1c505/0x1c336; data-island garbage 0x7f9b6). NO
instruction clears bit0 of lane+0x23 anywhere in the image.
CONSEQUENCE: the F4 semantic "bit0 SET while a ship transits the lane" is
REFUTED — a transit flag cannot be invariant across 170 turns and identical
in two different games with the same index rule. The colour law at 0x29c81
(mode 0 && bit0 -> RED ramp 0x70+(c>>1)) therefore makes the 8 tail lanes
PERMANENTLY red-flagged, and the t338 capture corroborates: red ramp
0x70..0x73 = 16 px in EIGHT tiny clusters (F4 pixel census) == eight flagged
lanes, while the 50 non-tail lanes give the 385-px blue-ramp family.
SET SITE of the tail flags is NOT 0x247f7 per-transit (that site would make
the flag move); it is whatever fills lane entries >= star-count — the tail is
written at table-build time. UNRESOLVED (named seam G3b): WHAT the tail
entries ARE (duplicate/reverse edges? wormholes? per-race overlays?) — the
8 tails' endpoint pairs are distinct from the first 50 (no reversed dupes in
the 56.sav dump) and the lane-count writer is not yet read. Seam G3 (the
CLEAR site) is CLOSED AS NONEXISTENT: no clear exists because the flag is
never transient.

## F3 — WHAT SETS THE TAIL FLAG (G3b, partially narrowed) + msg-0x326 shape.
- COUNT ROLES MEASURED: ds:0x16145 = STAR count (loop bound at 0x28fc0 walks
  stride 0x60 star records, `imul esi,0x60` at 0x2901f) = 50 in BOTH the
  campaign bank AND the tutorial bank; ds:0x177d3 = LANE count (stride 0x27,
  base 0x16147: 0x273b6 `mov eax,0x16147` + 0x273d5 `add eax,0x27` bounded by
  0x177d3) = 58 campaign / 56 tutorial. So tail lanes are REAL lanes, not an
  overlapping next array.
- INVARIANCE (all 34 banks, every save, ~600 saves, turns 1086..1255 plus the
  tutorial at t645): bit0 set on EVERY lane with index >= 50 and CLEAR on every
  lane with index < 50 — zero exceptions, zero transitions. A per-transit
  sticky flag cannot produce that; the flag is a FUNCTION OF LANE INDEX.
  Two candidate explanations remain open (G3b): (a) the flag is authored in
  the map/scenario data and copied in at table build (no code writes the
  count ds:0x177d3 or the count ds:0x16145 by absolute address — a whole-image
  disp32 scan of 0x177d3 finds 11 sites, ALL reads; ditto 0x16145, 21 sites all
  reads — so both counts and the table arrive via a bulk load, consistent with
  (a)); (b) a build-time pass flags lanes with index >= star count. The only
  code that sets bit0 is 0x247f7 (fn 0x2446c, single caller 0x23513), whose
  lane lookup 0x21ad8 returns the lane between two stars and writes the +0x2c
  per-star lane slots — a per-turn ship/nearest-star pass; it cannot be the
  source of an index-only invariant unless it fires once at setup.
  NOT RESOLVABLE from the banked saves (every bank is the SAME 50-star map;
  a second map with a different star count would discriminate). NAMED SEAM.
- msg-0x326 (from tSYS2LANES-4: clicking a kind-3 lane item sends 0x326 with
  ecx=4 + push [item+1] at 0x1baea): the receiver helper 0x56ca4 is NOT a
  handler of 0x326, it is a FORWARDER — eax=[obj+0x4226] sar 16 = a count
  (guard: <0 -> ret 4 doing nothing), index = edx*3 (`lea eax,[edx*4]; sub
  eax,edx`) into [esi+eax*4+4] = a CHILD OBJECT POINTER ARRAY, then
  `mov esi,[eax+0xa7]; call [esi+8]` = VTABLE SLOT 2 of that child, args
  (edi=msg arg2, edx=index, ecx=4 = the arity tag, stack arg). Same vtable-
  dispatch idiom tSYS2-DETAIL-2 closed for BatListWnd ([obj+0x8fa] painter
  slots). So msg-0x326's EFFECT = dispatch to the lane child object's vtable
  slot +8 with the lane record pointer — the concrete slot handler still needs
  the child object's vtable base, which lives in runtime RAM (named seam, as
  tSYS2LANES-4 recorded; no banked save holds the system-view window object,
  F14 NEGATIVE in _wip_tSYS2LANES.md).

## F4 — G3b GEOMETRY CHECK (t338 56.sav, 53/58 lanes resolved to star xyz):
the 8 flagged tail lanes are NOT the 8 longest (flagged dists 477..776 vs
unflagged range 85..864) and NOT the 8 shortest — the tail set is not a
distance class. Endpoints resolve to real star records (5 unresolved = stars
outside find_star_names' 50-name window? NO — all 50 stars resolve; the 5
unresolved lane endpoints point at name-0x1c bases NOT in the star stride-96
grid: lanes 32..34/36..38-ish endpoint pointers land off the star grid =
SECOND CLASS of endpoint, UNRESOLVED, logged as G3c). Tail endpoints DO
resolve (50..57 all resolved). The tail lanes' endpoint pairs are distinct
from the first 50 (no duplicate/reverse pair, Counter census). WHAT the tail
lanes ARE remains named seam G3b; candidate sources are exhausted from
banked data (both observed games: flag == (index >= star count), counts
0x177d3 and 0x16145 have NO disp32 writer in the image — 11 and 21 absolute
sites respectively, ALL reads — so both counts and the table arrive by bulk
load/copy, i.e. scenario-data provenance; discriminating needs a second
distinct map or the scenario-file lane table, neither in the bank).

## F5 — msg-0x326 EFFECT (assignment item 2): HELPER MEASURED, EFFECT STILL
NAMED. 0x1baea sends msg 0x326 (ecx=4 arity tag, push [item+1]=lane record);
the helper 0x56ca4 (eax=window obj, ebx=arg, ecx=4, stack arg=edx index):
guard [obj+0x4226] sar 16 < 0 -> ret 4 no-op; else index = edx*3 into
[obj + idx*4 + 4] child-pointer array, then call [[child]+0xa7 vtable +8] —
the SAME vtable-slot-2 dispatch idiom tSYS2-DETAIL-2 closed for BatListWnd.
The concrete handler is a vtable slot of the lane CHILD OBJECT whose vtable
lives only in runtime RAM of the system-view window object — NOT resident in
any banked save (tSYS2LANES F14 NEGATIVE re-confirmed: producer-signature
scan finds zero window-object hits in the t338 bank). NAMED SEAM G4: msg-0x326
terminal handler needs a live-RAM capture of the open system view (rig work,
D41 class). NOT closed.

## CONCLUSION (this iteration):
- SEAM G3 CLOSED AS NONEXISTENT: no instruction anywhere in code
  [0x14bb0,0x82bb0) clears bit0 of lane+0x23 (exhaustive 32-bit byte sweep
  incl. overlapping word/dword displacement forms; the only +0x23 writers are
  0x247f7 SET-or-1, 0x4cbfd/0x4cc0e bit-1 pair, 0x440a6 race-row context).
  The tSYS2LANES F4 SEMANTIC ("bit0 set while a ship transits") is REFUTED by
  census: bit0 set on EXACTLY lanes >= star-count (50) in EVERY save of 33
  campaign banks (turns 1086..1255, zero transitions) AND in the tutorial
  (56 lanes, flagged 50..55) — an index-structural flag, not activity.
  Corroboration: t338 pixel census F4 found red-ramp px in EIGHT clusters =
  the eight flagged lanes, permanently red under the 0x29c81 colour law.
- The turn-advance loop 0x2525e clears the WORD at lane+0x21 (= bytes +0x21
  and +0x22 ONLY, little-endian; NOT +0x23) for every lane each turn — that
  is the CLEAR SITE for the +0x21 visibility byte the loader 0x24397 sets
  (0x273c0 `or byte [eax+0x20], dl` sets the MASK not the byte; the byte
  re-set path is fn 0x24274 called at 0x252bc). F1 correction above.
- SEAM L1 (port Lane flag word): NOT modelled — modelling "red lane" would
  model an unexplained structural property (G3b open); port behaviour for
  lane colour unaffected this iteration.
- SEAM G4 (msg-0x326 terminal handler): needs live-RAM rig capture; helper
  shape now measured (vtable slot 2 dispatch), NOT closed.
Scripts: scripts/tSYS2LANES5_bytesweep.py (writer sweep, reusable),
scripts/tSYS2LANES5_census.py + _census2.py (bank-wide flag census; census2
auto-creates bank/save symlink shims).
