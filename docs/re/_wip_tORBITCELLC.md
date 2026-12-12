# tORBIT-CELL-C — HULL-CLASS BYTE [ship_record + 0xaa] FOR NON-HUMAN HULLS
# (STATE.md NEXT tORBIT-CELL-C 2026-12-12; OQ-PLNSCR residue (b); first named
#  in docs/re/_wip_tSYS2SHIPART.md S6 "ALSO NOT MEASURED", carried into
#  docs/re/_wip_tORBITCELL.md F2 open list and F7 "STILL OPEN".)

QUESTION: the orbital paint arm draws the hull ART RECORD index as
BYTE[ship_record + 0xaa] out of the OWNER-keyed shape lib. The port's
ShipInTransit::hullClass defaults to 3 and was verified only on human hulls
(the tPLN2-3 corpus was single-lineage player ships). Does the vendor's byte
vary for AI-owned (non-human) ships, and is it the same quantity the port calls
hullClass?

## F1 — STATIC: +0xaa IS THE 0..3 HULL CLASS, AND THE PAINT ARM ASSERTS IT.

work/r331_disasm.txt (restored image work/ascend_restored.bin), verbatim:

PAINT ARM fn 0x3c8b0 (the orbital-slot selector, already banked as
_wip_tORBITCELL F3), item-23 leg:
  0x3c929  call 0x396cc(planet=ds:0x43508, cell=si) -> esi = ship record
  0x3c930  eax = [esi+0x54] >> 16                      (OWNER)
  0x3c936  ax  = WORD[ds:0x6fd60 + 2*owner]            (owner-keyed shape lib)
  0x3c941  eax = [esi+0xa7]; sar 0x18; test/jl 0x3c957  (design ptr byte3)
  0x3c94e  cmp BYTE[esi+0xaa], 4 ; jl 0x3c968           (assert class < 4)
  0x3c968  record = BYTE[esi+0xaa]                      <-- THE DRAWN RECORD
So the arm reads the design pointer's byte3 FIRST (asserting it is non-negative)
and then takes the drawn record index from +0xaa. Two fields, one class.

WRITER fn 0x49534 (build/init; 5 callers 0x40441, 0x40492, 0x49059, 0x4982a,
0x49d06 — ships.md "BUILD/INIT FUN_00049534"):
  0x4953a  mov BYTE[eax+0xaa], dl          ; the class argument
  0x49540  cmp dl,4 / 0x49543 jl 0x49556   ; assert 0x2577 -> CLASS IS 0..3
  0x49556  eax = [ecx+0xa7] >> 24          ; design pointer byte3
  0x4955f  eax = DWORD[eax*2 + 0x6842]     ; per-class cap entry
  0x49566  sar eax,16 ; 0x49569 [ecx+0x15a] = eax     ; rec cap
  0x4956f.. 0x4958b hull NAME = DAT_00078484 + class*0x14 (stride-2 copy),
            SKIPPED when byte3[rec+0x31] != 0 && owner(hi16 of +0x54) == the
            player race ds:0x7458e  (the player-designed-ship exemption)
=> +0xaa is written from the class argument, while the CAP comes from byte3 of
   the design pointer. The writer does NOT assert the two agree, so
   "+0xaa == byte3(u32[rec+0xa7])" is an EMPIRICAL law to be measured, not a
   static one — that is exactly the census below.
   One caller writes them together by construction: 0x49d06 passes
   edx = [esi+0xa7] >> 24 (the design pointer's own byte3) as dl, so on that
   path +0xaa := byte3(+0xa7) identically. The redesign caller 0x4982a passes
   edx = ([esp-0x3] >> 24) — the NEW design's byte3 (ships.md: REDESIGN
   FUN_000497a8 refuses when new_cap < filled, then re-inits via 0x49534 and
   copies the hull name unconditionally).

HUMAN/HULL SEMANTICS ALREADY BANKED (ships.md ~:649, MEASURED 20/20 playcap
saves / 1234 owned DESIGN rows, scripts/r1_t184_inv_law.py): cap ==
dword_live(0x6842 + 2*hull) >> 16 with hull = byte3 dword[rec+0xa7], caps
observed {10:956, 15:20, 25:258}. ships.md ~:706 additionally banks that the
same class byte is the SYSTEM-VIEW ship-row art record index (arm 0x14d7a
`mov ebx,[rec+0xa7]` + 0x14d84 `sar 0x18`). So the class is already known to be
a 0..3 index with a 4-entry cap table; what was never measured is its VALUE
DISTRIBUTION across owners/species in the SHIP POOL (as opposed to the design
table), which is what the paint arm reads.

## F2 — CENSUS (scripts/tORBITCELLC_hullclass.py)
Save scan over the banked corpus (no capture; scratch reads only). Per save:
H via the 639/479/640/480+"DATA" signature; ship pool member
0x242000+H+0x3a095 stride 0x162 cap 0x6b, live slots = owner(+0x54>>16) !=
0xffff; reads BYTE+0x58 kind, BYTE+0xaa hull, u32+0xa7 design ptr (byte3),
u32+0x15a cap, u32@ds:0x43489>>16 count field, cap table ds:0x6842 (4 dwords
>>16), and the roster rows ds:0x12e16 stride 0x1ee ([row+0]==owner,
[row+1]==specnum) so hull values group by SPECIES as well as by owner.
RESULT (scripts/tORBITCELLC_hullclass.py, RC=0, 667 saves decoded of 668 paths,
647 of them holding at least one non-owner-0 ship; three lineages: roster
(19,2,11,0,9) x627, (19,9,10,13,11) x20, (20,4,18,0,9) x20):

C1 — BYTE[+0xaa] IS THE HULL CLASS FOR EVERY OWNER, NOT JUST THE PLAYER.
     The two static identities hold over every live record in every save:
       +0xaa == byte3(u32[rec+0xa7])            0 mismatches / 21626 records
       rec+0x15a == CAP_TABLE[+0xaa]            0 mismatches / 21626 records
     with the live cap table read as the u16 PAIRS u16[0x6844+2*h] =
     (5, 10, 15, 25) in 667/667 saves — the ships.md ~:649 law re-verified on
     the SHIP POOL (it was previously verified on the DESIGN table only).
     (Harness note: reading 4-byte dwords at 0x6842 gives (5,15,0,1027) and
     20 false cap mismatches — the table is 2-byte strided. First run hit it.)
     THIRD, INDEPENDENT corroboration: rec+0x34 (the hull NAME 0x49534 copies
     from DAT_00078484 + class*0x14) reads "Medium" on 9811 class-1 rows,
     "Eregion B"/"Ignatz B" on the 627 class-2 rows and the player-designed
     B-variant names on the class-3 rows — the name is a witness of the class
     the writer was handed, not a restatement of +0xaa.

C2 — THE CLASS IS NEVER 0. Byte 0 ("Small", cap 5) appears on ZERO of the
     21626 live records. The observed domain is {1,2,3}.

C3 — THE ANSWER TO RESIDUE (b): NON-HUMAN SHIPS ARE CLASS 1, ALWAYS.
     Human attribution is MEASURED not assumed: BYTE ds:0x7458e is an OWNER
     index, pinned by the writer itself (0x4957b compares it against
     [rec+0x54]>>16, the owner hi-16), and it reads 0 in 667/667 saves — so
     owner 0 is the human in this corpus. Splitting the paint-arm view
     (kind 1 = mid-build, kind 3 = orbiting, i.e. exactly the records 0x3c968
     draws):
        kind 1  class 1: human 20     ai 715
        kind 1  class 3: human 534    ai   0
        kind 3  class 1: human 1994   ai   0
        kind 3  class 2: human  487   ai   0
        kind 3  class 3: human 1068   ai   0
     AI totals: 9811 records, 9811 of them class 1, ZERO class 0/2/3 — across
     owners 1..4 and species 2, 9, 10, 11, 13, 20.
     => the STATE.md alternative ("constant 0 on all AI records too, so the
        vendor always draws hull record 0 mid-build") is REFUTED: the vendor
        draws AI hulls at record 1, and the human's mid-build (kind-1) records
        carry their REAL class too (534 of 554 are class 3, i.e. the human's
        queued hulls paint as Enormous, not as record 0).

C4 — WHY THE AI IS ALWAYS CLASS 1: the production builder derives the class
     from the SCENARIO TIER MASKS, not from a per-ship choice. fn 0x40358
     (sole caller 0x3f86d, the AI ship-order path 0x3f865..0x3f86d that calls
     the record builder 0x40de0 then 0x49534):
       0x40381  cl = BYTE[type+0]                 (the ship type index t)
       0x40388  edx = DWORD ds:0x747d6 >> 24      (mask byte 3 of tier table 1)
       0x4038e  eax = 1 << cl ; 0x40393 test     -> class += 1 if bit t set
       0x403a5  [esp+4] := 1 ; 0x40397 edx = DWORD ds:0x74d1c >> 24, same test
       0x403bb  [esp+4] := 2 ; 0x403ad edx = DWORD ds:0x750a0 >> 24, same test
       0x403c3  [esp+4] := 3                      (all three bits set)
     i.e. CLASS(t) = the count of the three tier masks that have bit t set
     (0..3), then 0x403cb refuses 0 and 0x403e4 refuses >= 4 (asserts 0x5c3 /
     0x5ca), and 0x40441 passes it as dl to 0x49534 — the writer of +0xaa.
     MEASURED against the census: the mask triple is (15,3,1) in 627 saves
     (class map t0->3, t1->2, t2->1, t3->1 — classes 1,2,3 all reachable) and
     (31,0,0) / (7,0,0) in the two 20-save lineages (every t maps to class 1).
     Those two lineages contain ONLY class-1 records (300 and 60 records),
     exactly as the law predicts, and in the (15,3,1) lineage the AI's 9551
     records are all class 1 while the human's span 1/2/3 (5643/627/5445) —
     the AI builds the cheapest tier, the human chooses.

C5 — CONSEQUENCE FOR THE PORT (the delta this iteration makes). The port's
     ShipInTransit::hullClass defaults to 3 (campaign.h:185, witnessed for a
     PLAYER ship by tSYSSCR-9k's 'Escutcheon B' rec3) and BOTH record-creation
     sites leave it at that default for every owner: the build-completion tail
     (campaign.cpp:1890) and the aggregate launch (campaign.cpp:2739, aggregate
     init {o,s,nb,turn_}). So the port gives AI-owned ships Enormous (class 3)
     art where the vendor gives them Medium (class 1) in 9811/9811 records.
     Fix: creation sets the class by owner — kVendorAiHullClass = 1 for
     non-player owners, the witnessed 3 stays the human default. The mid-build
     paint arm (ui.cpp ~4189 `hull = shipIdx >= 0 ? orbs[..].hullClass : 3`)
     keeps 3: the port never queues item 23 for an AI owner (the AI scorer
     loops id < 22 and aiOrbitalBuildPick returns only orbital structures), so
     a pending-ship cell is always the human's, and the human's kind-1 records
     are class 3 in 534/554 — the default is the measured majority, not a
     guess.

NAMED RESIDUES THIS MEASUREMENT OPENS (not this task's scope):
  R1 fleet-window ROW art is the fixed kFleetArtRecord = 1
     (fleetlist.h:172 "witnessed sel (port default)", drawn at ui.cpp:4605)
     while the orbital arm draws BYTE[+0xaa]. C3 makes record 1 CORRECT for
     every AI row and wrong for the human's class-2/3 ships (627+5445 records
     of 11815 human records). Whether the fleet-row arm indexes by class too
     is a separate static question (fn 0x50d12 LOCATION arm vs its art arm) —
     the t434b witness only pinned record 1 for the witness's own ship.
  R2 the tier-mask CLASS(t) law (C4) is the vendor's DESIGN-TIER law and the
     port has no ship-type model; wiring it needs the type index of the port's
     single ship item, i.e. the design-at-order state already named as seam
     W2(a) in _wip_tORBITCELL.md F6b.
  R3 class 0 ("Small", cap 5) exists in the cap table and in the art libs but
     on NO live record in 667 saves — either unreachable in normal play or
     reachable only via a design choice the corpus never contains. Not
     refuted, just unwitnessed.

## F3 — WHAT THE PORT DID, AND THE DELTA (tORBIT-CELL-C).

BEFORE: ShipInTransit::hullClass defaulted to 3 (campaign.h, the tSYSSCR-9k
'Escutcheon B' witness — a PLAYER ship) and BOTH creation sites left it there
for every owner: the build-completion tail (campaign.cpp ~:1890) and the
aggregate launch (campaign.cpp ~:2739 aggregate init {o, s, nb, turn_}). So
for the 9811/9811 AI records the vendor paints class 1, the port painted class
3 — the AI's orbital/fleet hull art was the Enormous record.

AFTER (this iteration):
  campaign.h  ShipInTransit::kVendorAiHullClass = 1 (measured constant, C3/C4
              citations inline); the human default 3 is untouched.
  campaign.cpp build-completion tail: `if (o != kPlayer)` -> hullClass =
              kVendorAiHullClass AND designName = kHullClassNames[hullClass]
              (0x49534 copies the class name into rec+0x34 and 0x4956f SKIPS
              that copy only when the owner == the player race DAT_0x7458e —
              so the AI row carries "Medium", measured 9811/9811).
  campaign.cpp aggregate launch: same two assignments (previously aggregate
              init, which left BOTH owners at 3).
  The mid-build paint arm (ui.cpp ~4189 `hull = shipIdx >= 0 ? orbs[].hullClass
  : 3`) KEEPS 3 and needs no change: the port's AI never queues item 23 (the
  scorer loops `id < 22` at campaign.cpp ~:2214 and aiOrbitalBuildPick returns
  orbital STRUCTURES only), so a pending-ship cell is always the human's, and
  the human's kind-1 records are class 3 in 534 of 554 (C3) — the default is
  the measured majority for exactly the records the arm draws.

TESTS: rewrite/tests/test_hullclass_torbitcellc.cpp (3 pins: the measured
constants; a 400-turn run asserting every AI record the campaign creates is
class 1 + "Medium" and every human record stays class 3/Enormous; a
statement-anchored source pin requiring the assignment at BOTH creation
sites). Suite 919/0 (was 916/0). Mutation scripts/tORBITCELLC_mutate.sh 4/4
CAUGHT, md5 restore verified: M1 launch site drops the AI leg (22 checks),
M2 the constant -> 3 (13), M3 completion tail drops the AI leg (2), M4 drops
the class-name copy (11).
HONEST LIMIT of M3: it is caught ONLY by the source pin, not behaviourally —
the port's AI never queues item 23 (see above), so no AI orbiter record is ever
created and the completion-tail leg is unreachable in the current port. It is
kept because the vendor's path is real (0x3f86d creates AI ship records) and
the leg becomes live the moment the port gives the AI a ship order; a
behavioural pin for it needs seam W2(a) (R2), not more measurement.

VERDICT ON RESIDUE (b): CLOSED AT MEASUREMENT. The question "does BYTE[+0xaa]
ever exceed 0 for AI-owned ships, and does it correlate with the owner's
researched design" answers: it NEVER exceeds 1 for an AI-owned record and is
exactly 1 on 9811/9811 of them, across 4 AI owners / 6 species / 3 rosters;
the STATE.md alternative ("constant 0 on all AI records too") is REFUTED — 0
appears on NO record of ANY owner. The correlation with researched designs is
NOT per-ship: it is the scenario tier-mask law C4, which for the AI's chosen
type yields 1 in every banked scenario. No code change was needed for the
"always 0" hypothesis; the change this iteration makes is the OPPOSITE error
the port had (AI at class 3 instead of the measured 1).
