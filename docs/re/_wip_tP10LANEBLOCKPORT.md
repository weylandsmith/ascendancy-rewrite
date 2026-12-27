# tP10-LANEBLOCK-PORT — porting the [lane+0x23] bit1 SET/CLEAR spend legs
# Parent law: docs/re/_wip_tT377POLARITY.md F6/F7 (SET 0x4cd7c->0x4cc0e on
# cidx 0x20; CLEAR 0x4cbe9/0x4cbf3->0x4cbfd on cat0 && [design+0x52]>1;
# parent-or 0x4cc1f). TRIGGER already mapped: mode-1 LANE clip -> msg 0x322
# action 4 -> 0x4ca50 (tP10-SHIPCMD-L6). D46-compliant.

## F1 (MEASURED, live design table, saves 59.sav + 53.sav, instruments
## scripts/tP10LANEBLOCK_probe.py / _probe2.py / _probe3.py) — THE +0x3e vs
## +0x52 QUESTION THE NEXT-ACTION NAMED IS RESOLVED.
Live design table (DS 0x7650c+H, stride 0x6a, 76 rows, name-aligned 76/76 to
gizmos.txt):
  cat 0 (10 rows): +0x3e == gizmos Level 10/10 AND +0x52 == Level 10/10
  cat 1 (6 rows):  +0x3e == Level 6/6,  +0x52 == 0 6/6 (Level lives +0x56)
  cat 2 (5 rows):  +0x3e == Level 5/5,  +0x52 == 0 5/5
  cat 3 (6 rows):  +0x3e == Level 6/6,  +0x52 == 0 6/6
  cat 4 (5 rows):  +0x3e == Level 5/5,  +0x52 == 0 5/5
  cat 5 (44 rows): +0x3e == Level 44/44, +0x52 non-zero on 5 rows only
  (cross-check save 53.sav reproduces the census identically.)
VERDICT: +0x3e is the FILE Level column for every category; +0x52 is the
recalc ACCUMULATOR slot that the zero-wipe 0x49ad5..0x49b19 clears and the
cat-0 store 0x49b57 `mov [edx],edi` fills ONLY for weapons (probe2 (B) dump:
stores at [edx+0/+4/+0x10/+0x20/+0x18] per category — the same slot map
shipsim.h:110 already banks). The CLEAR leg's predicate `cat==0 AND
[design+0x52]>1` therefore equals `cat==0 AND level>1` on every row where the
leg can fire (the leg is gated on cat==0 first, 0x4cbe9). PORT DECISION: read
the EXISTING SimDesign::level (shipsim.h:119) — no new field needed; the two
offsets provably coincide on the cat-0 population.

## F2 (MEASURED, BYTES, save 55.sav via scripts/tT377POL_decode.py dumps) —
## THE FULL COMMIT TAIL 0x4cbd4..0x4cd8e, verbatim, with the accumulator math.
  0x4cbcb  cmp ebx,1 / jne 0x4cd82      ; ebx=[esp+0x4c]=the edx ARG: the tail
                                        ; runs ONLY on the edx==1 SPEND call
  0x4cbd4  test byte [esp+0x5c],1 / je 0x4cd82   ; accept-AND word
  0x4cbdf  mov eax,[esp+0x50] / 0x4cbe3 sub [edi+0x88],eax   ; POWER SPEND
  0x4cbe9  cmp byte [ebp+0x32],0        ; design cat
  0x4cbed  jne 0x4cd51                  ; cat!=0 -> CASE TREE (SET lives there)
  0x4cbf3  cmp dword [ebp+0x52],1 / 0x4cbf7 jle 0x4cd51      ; level<=1 -> tree
  0x4cbfd  and byte [esi+0x23],0xfd     ; *** CLEAR bit1 (cat0 && level>1) ***
  0x4cc0e  or  byte [esi+0x23],2        ; *** SET bit1 (case tree, cidx==0x20)
  0x4cc1f  parent-or leg (cidx==0x3e): far-end star +0x17 |= 1<<[ship+0x56]
  0x4cd51  case tree on cl (slot cidx byte, loaded 0x4ca61):
           <0x33 -> 0x4cd79 `cmp cl,0x20; je 0x4cc0e` (SET); ==0x33 -> 0x4cc40
           destabilizer walk; 0x34..0x3b -> plain return; ==0x3c -> 0x4ccfe
           magnetron; ==0x3e -> 0x4cc1f; else plain return.
esi = [edi+0x68] the LANE RECORD (0x4caa0); edi = ship; ebp = design row
(base 0x2b850c + cidx*0x6a, 0x4ca70/0x4ca7d).

## F3 (MEASURED, BYTE-PATTERN CENSUS, /tmp/lane23_scan3+7.py over the whole
## code span 0x14bb0..0x82bb0, saves 48/55.sav) — EVERY WRITER AND READER OF
## THE LANE-BYTE [lane+0x23] IN THE EXE:
  WRITERS: 0x247f7 `or [esi+0x23],1` (map-gen CONNECTOR bit0, known
           tSYS2LANES-7); 0x4cbfd `and [esi+0x23],0xfd` (CLEAR bit1);
           0x4cc0e `or [esi+0x23],2` (SET bit1). NO OTHER WRITER EXISTS.
  READERS of bit1: 0x41b42 `test byte [eax+0x23],2` in the ORDER ISSUER (the
           gradient-hop chooser region 0x41b20..0x41b69): bit1 CLEAR (je) ->
           0x41b69 `mov byte [esi+0x62],0` (disarm the armed byte); bit1 SET
           -> call 0x4a55c(ship) and on nonzero write order kind 3 + the lane
           pointer at [esp+0x394/0x395] (0x4a55c's body NOT yet read — named
           seam, do not interpret); 0x49a21 (arrival admission FUN_000499f8,
           already ported as starArrivalComplete's `l->closed` deny — bit1 SET
           = DENIED there, t363R polarity adjudication). Readers of bit0 (connector): 0x1dd33, 0x29c81
           (already ported). The three f6 hits at 0x4edbd/0x572cf/0x7b7a8 are
           stack-frame disp8 coincidences ([esp+0x23]/[ebp+0x23] imm 0x89/0x8b/
           0xe9 = instruction bytes, NOT lane records).
  NOTE: the linear capstone sweep MISSES 0x4cbfd/0x4cc0e/0x49a21 (mid-
  instruction desync); the byte-pattern census is the sound form (same lesson
  as F12's dec-census).

## F4 (MEASURED, /tmp/row32.py, save 51.sav + gizmos.txt) — THE cidx DISPATCH
## RESTS ON INDEX IDENTITY, NOT VALUE UNIQUENESS (upgrades F7's caveat).
Live design index == gizmos.txt file index on 76/76 rows (name-compared).
Row 32 = "Lane Blocker" (cat 5, power 3, range 40, level 0, flags 0x2
TARGETLANE) AND the file tuple (5,3,40,0) is unique across all 76 rows — the
SET-leg cidx 0x20 identification is now DOUBLY pinned. The CLEAR-leg census
re-measured 8/76: rows 1,2,3,5,6,7,8,9 (Fourier Missiles(2), Quantum
Singularity Launcher(4), Molecular Disassociator(4), Plasmatron(4),
Ueberlaser(6), Fergnatz Lens(4), Hypersphere Driver(10), Nanomanipulator(13))
— every one carries flags bit 0x2, so each can pass the TARGETLANE validator
0x4cba7 and reach the CLEAR leg. Row 0 Mass Barrage Gun (level 1) CANNOT
(level<=1 -> 0x4cbf7 jle -> tree -> no marker).

## F5 (PORT DECISIONS, from F1-F4 + the port's architecture) —
- The +0x3e-vs-+0x52 question (F1): SimDesign::level (+0x3e) is the field to
  read; +0x52 is the recalc weapon accumulator and provably equals +0x3e on
  the entire cat-0 population, which is the only population the CLEAR leg
  reaches (0x4cbe9 gates cat==0 first). NO new SimDesign field needed.
- Commit shape: the vendor tail runs only when accept-AND holds AND edx==1
  (the spend call). The port's requestAttackLane is already the merged
  validate+commit (tP10-SHIPL6-FIRE F12/F13: the vendor spends at
  order-commit time, once per order, never per turn), so the marker legs ride
  the accept path immediately after the request-block write. The POWER SPEND
  0x4cbe3 stays the named ShipInTransit-has-no-power-word seam (queue row).
- WRITER: the marker is a LANE-record property (esi = [ship+0x68]); the
  port's production lane records are Campaign::galaxy_.lanes, so the state
  lands as Campaign::laneClosed_ (one byte per galaxy lane, the [lane+0x23]
  bit1 analog). SimLane.closed (shipsim.h:68) stays the SIM-side mirror of
  the same vendor byte (test-written; the bridge sim never carries lanes —
  camsave refuses lane-carrying blobs, camsave.h:54 — so a campaign->sim
  writer would write nothing in production).
- CONSUMER: laneHopFrom's neighbour filter (the campaign's hop-granularity
  analog of the vendor's 0x49a21 arrival admission + 0x41b42 issuer consult —
  both read the SAME byte; the port marches one hop/turn so admission and
  issuance coincide at the hop pick). A closed lane makes laneHopFrom return
  -1 -> the order stands and the ship holds position, the vendor's deny shape.

## F6 (MEASURED, BYTES, save 56.sav dump 0x4a55c..0x4a5c5 + 0x41b00..0x41b70)
## — THE BLOCKED-LANE ISSUER LEG 0x41b42, FULLY DECODED (NAMED, NOT PORTED).
0x4a55c is the REQUEST-ARM helper: `cmp [ship+0x88],0; jne` (power==0 ->
return 0, no arm), `mov byte [ship+0x62],1` (armed), then a dx switch writes
[ship+0x67] sub-action (dx 0 -> 2, dx 1/2 -> 1, dx 3 -> 0 — the KIND enum
inverted to the sub-action) and [ship+0x68] := ebx (the target RECORD). At
0x41b48 the caller passes ebx = the BLOCKED lane record (the one whose
+0x23 bit1 was just tested SET), edx=0. So the vendor's response to "the next
hop's lane is blocked" is NOT a denied hop: the ship is ARMED with a LANE-
target order (sub 2) on that lane and the order record gets kind 3 + the ship
ptr (0x41b5e/0x41b61); the NOT-blocked path disarms (`mov byte [esi+0x62],0`,
0x41b69). The gizmo slot [ship+0x63] is NOT touched here — the arm reuses the
ship's SELECTED gizmo. THE TRANSIT DENY is 0x49a21 (arrival admission,
already ported as ShipSim::starArrivalComplete's `l->closed` return-false).
PORT SCOPE DECISION (D46): the writer legs (SET/CLEAR/parent-or) + the
arrival-admission deny are ported; the 0x41b42 AUTO-ARM leg is a NAMED UNPORTED
SEAM (its TRIGGER is the AI/issuer sweep 0x41aab.., no player trigger mapped —
porting it would invent an affordance).

## F7 (PORTED, this iteration) — WHAT SHIPPED.
- campaign.h requestAttackLane COMMIT TAIL (after the request-block write,
  the merged validate+commit edge = the vendor's accept-AND + edx==1 spend,
  F2/F5): cat-0 && level>1 -> laneClosed_[lane]=0 (0x4cbfd); gizmoIdx==0x20
  -> laneClosed_[lane]=1 (0x4cc0e); gizmoIdx==0x3e -> starSelVis_[far end] |=
  1<<owner (0x4cc1f, end-select = the same rule as the 0x4cad1 aim leg).
  gizmoIdx IS the cidx (F4 index identity 76/76).
- campaign.h new member laneClosed_ (the [lane+0x23] bit1 analog, per galaxy
  lane, zeroed at construction like pool-create 0x248ab); accessors
  laneMarkerClosed()/laneBetween().
- campaign.cpp laneHopFrom: a closed lane is not offered as the next hop
  (0x49a21 deny at hop granularity — labelled seam; gradient BFS
  deliberately unfiltered, the vendor distance grid never consults the byte).
- camsave: laneClosed_ rides the save TAIL after the bridge blob, NO
  kSaveVersion bump (F2 lesson); a pre-port file (remaining()==0) loads with
  all lanes open; campaignStateEqual compares it.
- shipsim.h: kCidxLaneBlocker 0x20 / kCidxLaneDestabilizer 0x33 /
  kCidxLaneEndoscope 0x3e named into the cidx enum with their leg addresses.
- PINS tests/test_laneblock_tp10lane.cpp (4 tests, suite 1169/0): row
  identity (0/1/32/60/62 tuples + TARGETLANE flag), SET+DENY (marker set,
  laneHopFrom -1, march holds position with the order standing, magnetron and
  level-1 weapon do NOT set, level-2 weapon clears, refused request touches
  nothing), parent-or (far-end reveal both directions, endoscope does NOT
  block), save round-trip + truncated-tail old-file tolerance. MUTATION:
  SET-leg removal killed by 6 assertions, CLEAR level-gate removal killed by
  1, consumer-gate removal killed by 3.
- NAMED UNPORTED (unchanged seams): power spend 0x4cbe3 (no power word on
  ShipInTransit), Destabilizer walk 0x4cc40, magnetron leg 0x4ccfe, the
  0x41b42 arm-instead-of-hop issuer leg (D46: no player trigger mapped), the
  [ship+0x9c] bit-4 doubler. SimLane::closed stays the sim-side mirror with
  its own test_shipsim_t363 deny pin; the campaign bridge never carries lanes
  (camsave refuses topology), so no campaign->sim writer exists by design.
