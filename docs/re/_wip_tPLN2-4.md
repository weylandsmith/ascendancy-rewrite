# tPLN2-4 — D43 planet item 4: Xeno^Archeological^Dig offered ORBITAL

User defect: "Xeno Archeological Dig is offered ORBITAL but is a PLANET
project gated on Xenoarchaeological Ruins present."

SITTING CHECK (this iteration): live-timeline.jsonl tail 4 MB -> 168 rows,
max turn 1086 == banked ring max, zero USER: lines. Assignment stood.

## T1 — THE FILE ROW (extracted/ascend00/planitem.txt, record 38 of 39)
Line 117-118 of the file: `Xeno^Archeological^Dig` / `0 0 0 0 1 50 6 0 255`
= IND0 RES0 PROS0 MPOP0 UPOP1 COST50 RESEARCH-REQ 6 FLAG 0. Table header
line 55: `39 22 9` = 39 items, 22 = SURFACE count (ds:0x73e3c), 9 = ORBITAL
count (ds:0x73e3e). So by the count split dig (38) sits in the ORBITAL band
index-wise — the source of the user's defect.

## T2 — CHECKER FUN_0003830c FULL RULE CHAIN (work/r331_disasm.txt 42649..)
Signature EAX=planet rec, DL=item, BX=slot; EDI=-1 legal (returns -1 legal).
Rules in order (all SET-only, EDI starts -1):
 R0 0x3831c planet owner==0xff -> illegal unless item==5 (Colony Base).
 R1 0x38331 item>=0x27(39) -> jumps to 0x3843a (skips rules A..G): items 39+
    are out of the item table domain (39 items, 0..38, so nothing skips).
 R-prereq 0x3834d: req = BYTE[table+8*item + 5] (0x73e45 byte); if req!=0xff
    -> legal iff tech-owned-bit (1<<planet owner) at tech record
    (0x7478b + req*0x4b stride, byte sar 24) — THE RESEARCH GATE (dig req 6).
    ALSO: free-pop gate 0x383b3 (pop+0x42 - upkeep+0x4c - UPOP(item) >= 0).
    Item 23 (Ship) extra leg 0x38422 -> call 0x39a9c (shipyard leg).
    Item 5 always legal here (0x38430).
 R-slotcount 0x3843a: slot >= WORD[rec+0x1a] -> ILLEGAL (slot domain).
 RULE A 0x38446: item<39: flags = WORD[0x73e46 + 8*item]; if !(flags&1) and
    race-row(0x12fb3 + owner*0x1ee)+0x19d == 2 -> legal-forced (EDI=-1) —
    the SA_BuildOnBlack ability leg.
 RULE B 0x38493: cell byte0 != 0 -> ILLEGAL; byte0==0 (barren) falls through
    unless item==0xff or flags&2.
 RULE C 0x384db: **GUARD `cmp dl,0x1e / ja 0x38519` — ITEMS > 30 SKIP RULE C
    ENTIRELY.** For items <= 30: ILLEGAL iff (slot < WORD[rec+0x18]) !=
    (item < WORD ds:0x73e3c=22). THE SURFACE/ORBITAL SPLIT.
    => DIG (38) IS NOT FORCED ORBITAL BY THE CHECKER. The 22-boundary does
       not bind it; nothing in the checker forces it to slot >= 0x18 either.
 RULE D 0x38519: cell byte0 bit3 (RUINS bit) XOR (item==0x26=38) -> ILLEGAL.
    => DIG IS LEGAL ONLY ON A RUINS CELL; EVERY OTHER ITEM IS ILLEGAL ON A
       RUINS CELL. THE RUINS GATE IS RULE D, NOT A LIST FILTER.
 RULE E 0x38554: item==36 (Terraforming) -> illegal unless cell byte0==0 &&
    byte1==0xff (barren+empty).
 RULE F 0x38576: item==35 (Lush Growth Bomb) -> cell word+2 bit0 set ->
    illegal unless byte1==0x17 (Ship) ... (bit1 of word+2 checked at 0x385ac).
 RULE G 0x385b7: adjacency; skipped for item 5 (0x385f6) and item 35
    (0x385ff); also skipped when slot >= WORD[rec+0x18] (orbital, 0x385b7
    jae 0x386fe) or when the cell's word+2 bit0 (occupied) is set (0x385f0).
 RETURN 0x386fe: legal iff ebp==-1 && edi==-1 -> -1 else 0.
NOTE the port's placementBlock (rewrite/src/ui/planetview.cpp:318) ALREADY
implements rule D as "veto iff (byte0 bit3) != (item == 38)".

## T3 — NEXT: the OFFER list (the user's defect is an OFFER, not a placement)

## T3 — THE OFFER-LIST LAW (checker called with the ARMED CELL; no list filter)
Vendor build list = fn 0x3aa0a msg-0x33 fill 0x3b76a..0x3b7c2 (tPF-6b): loop
item 0..0x26, skip 5, append iff checker 0x3830c(planet, item, bx=widget+0xae
ARMED CELL) nonzero. NO dig-specific filter exists in the list. THE DECISIVE
LEG THE PORT MISREAD: the checker's SLOT-CAP EXIT 0x3843a
`cmp bx, WORD[rec+0x1a]; jae 0x386fe` fires for bx=0xffff (no cell armed,
PLBUILD param1==1 law) and SKIPS RULES A..G ENTIRELY — a cell-less list open
shows dig on tech+pop legs alone (that vendor behaviour the port mirrors).
WITH A CELL ARMED, rules A..G run for EVERY slot index below cap = surf+10,
RING SLOTS INCLUDED — the rules are NOT surface-only.

## T4 — RULE C DOES NOT FORCE DIG ORBITAL (0x384e0 guard, verbatim)
`cmp dl,0x1e / ja 0x38519`: items > 30 SKIP the surface/orbital XOR. Dig=38
skips rule C. ds:0x73e3c=22 / 0x73e3e=9 confirmed 48/48 saves (loader counts
only; rule C reads 22 for items <= 30 only).

## T5 — RULE D IS THE RUINS GATE AND IT RUNS ON RING SLOTS TOO (MEASURED)
0x38519..0x38552: veto iff (BYTE[slot-array + slot*4] & 8) != (item == 0x26).
The slot array [planet+0x10]+0x88 is stride-4 over ALL surf+10 slots (ring =
[surf, surf+10), r1_built_cell_law banked). MEASUREMENT
(scripts/tPLN24_dig_offer.py, 48 saves / 579 owned planets / 5790 ring slots):
  ring byte0 histogram == {1: 5790} — EVERY ring slot byte0 is class 1, bit3
  CLEAR, in every save. => rule D VETOES dig on EVERY ring slot and is a no-op
  for every other item there (bit3 clear == item!=38 -> equal -> pass).
  surface byte0 hist {0:7346, 1:12466, 2:2473, 3:2041, 4:2646, 8:3, 9:51,
  10:3, 12:4} — ruins cells = class|8; 61/579 owned planets carry one.
  DIRECT WITNESS: 3 item-38 records in the corpus (t340-shieldc run, slot 62)
  sit on byte0 == 9 (class 1 + RUINS bit) on a SURFACE slot (62 < surf=73) —
  a dig built on a ruins surface cell, exactly the rule-D law.
=> VENDOR LAW: dig is legal ONLY on a surface cell whose byte0 has bit3 (the
   ruins/rock bit set by the 1/7 planet draw at 0x37f4d); it is VETOED on
   every orbital-ring slot by rule D, not by rule C. Rule G adjacency also
   applies to dig (0x385f6/0x385ff exemptions are items 5/35 only).

## T6 — THE PORT DEFECT (localised)
rewrite/src/ui/planetview.cpp placementBlock: the rule-D block is guarded
`cell < surf` with the comment "Ring slots skip (T36 forces class 1 ==
dig-equal reading)". That reasoning is WRONG: with ring byte0 == 1 (bit3
clear, MEASURED T5), rule D on a ring slot gives (false != item==38) -> VETO
for dig, PASS for everything else. The vendor runs rule D for every slot
below cap (0x3843a bounds the rule block, ring included). Port consequence:
dig ghosts/orders on ORBITAL slots when a ring slot is armed — exactly the
user's D43-4 complaint. Fix = drop the `cell < surf` guard from the rule-D
block (cellClasses already carries the ring class bytes, campaign.cpp:264
assigns cells+10 with ring class 1 — the same byte0 the vendor reads).
Rule E (36) and F (35) already veto ring cells in the port by their own
conditions (class-0 requirement / word bit0), matching the vendor reads of
the same bytes. Picker (drawItemCell) and completion tail already restrict
dig to ruins SURFACE cells (campaign.cpp:1014, :1562) — no change needed.
