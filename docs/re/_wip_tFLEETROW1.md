# tFLEETROW-1 — FLEET-WINDOW ROW ART RECORD INDEX LAW

Assignment: STATE.md NEXT tFLEETROW-1 (residue R1 of tORBIT-CELL-C).
Control plane read first: GOAL.txt, REFUTED-ROUTES.md (fleet entries t298/
t314/t315/t317/t332 are all CLICK/FOCUS routing routes — none binds a static
read of the row painter), OPEN-QUESTIONS OQ-PLNSCR residue R1.
No new sitting: work/r1/playcap/live-timeline.jsonl mtime 2026-12-09 12:10,
older than the last iteration -> the assignment stands.

## F0 PREMISE CORRECTION (measured this iteration, before any new work)

The assignment states "the fleet-window drawer has NOT been located or read"
and tells the next session to go find it from fn 0x50d12. **That is stale.**
t434/t434b (2026-11-20) already located AND LIVE-WITNESSED the art arm:
docs/re/_wip_t434b.md F3/F5/F6, run work/r1/dbg-t434b2-a1-20261120-035003,
blit stop 0x50d49. The STATE.md residue text (written by tORBIT-CELL-C the
next day) was written off the t434 F5 misreading, which t434b had already
corrected in the same document. Re-reading the disassembly costs 60 lines and
settles it, so it is re-cited here rather than trusted:

work/r331_disasm.txt, fn 0x50d12 (the FLEET row painter — identity pinned by
static #143's only arg-0x8f site at 0x50dc5), art arm verbatim:
  0x50d28  eax = 0x9f10c                    (shape-cache singleton)
  0x50d2d  dx  = WORD ds:0x895c2            (lib slot global)
  0x50d34  call 0x1fc34                     -> eax = shape struct/payload
  0x50d39  push 0x32                        (p5 = y = 50)
  0x50d3b  edx = [esi+0xa7]                 (esi = the SHIP RECORD)
  0x50d41  push 0x41                        (p4 = x = 65)
  0x50d43  sar edx, 0x18                    (byte 3 = the hull class)
  0x50d46  push edx                         (p3 = RECORD INDEX)
  0x50d47  push eax ; 0x50d48 push ebp ; 0x50d49 call 0x5caac
So the pushed record index IS BYTE3([ship_rec+0xa7]) — the hull class. The
0x41 is the X ORIGIN, not a record index (t434 F5 read it as a record index
and concluded "0x41=65 cannot exist in a 4-record lib"; t434b F4 re-derived
the cdecl push order and corrected it. FUN_0005caac's decompile
work/combat_decomp/5caac.c:58-64 confirms: `param_2 = *(param_3*8 + 8 +
param_2) + param_2` — param_3 indexes the payload direction table.)

CONSEQUENCE FOR THE TASK: R1 is NOT an open static question. The index law is
CITED ALREADY, and it is the SAME quantity tORBIT-CELL-C measured at +0xaa:
tORBIT-CELL-C C1 measured `+0xaa == byte3(u32[rec+0xa7])` on 21626/21626 live
records (0 mismatches). So the fleet-row art record == the hull class, and the
port's fixed `kFleetArtRecord = 1` is a real defect for the human's class-2/3
rows — exactly the 6072-of-11815 figure R1 quoted. The remaining work is the
PORT plus one thing the port got wrong that the constant framing hid: the
ANCHOR. See F2.

## F1 THE LIB IS THE PLAYER'S OWN RACE LIB (no owner keying on this arm)

Contrast with the orbital arm (0x3c936: `WORD[ds:0x6fd60 + 2*owner]` — OWNER
keyed, the tSYS2-SHIPART fix). The fleet arm reads a SINGLE global slot
`WORD ds:0x895c2` with no owner index (tNOTATION-1-AUDIT 2026-12-21: that label
is payload-file notation for DS 0x6a12, whose writer is 0x51db7 — see
docs/re/_wip_t434.md; the no-owner-index reading is unaffected). That is not a contradiction: the fleet
window is a per-race list (census fn 0x40ec0 takes the race byte), so every
row in the window shares ONE lib — the viewer's own race lib. Witnessed
32/32 fleet-open saves: slot 14 name = 'DATA\SMSHIP19.SHP' (t434 F3), and the
16 KB payload dump at the 0x50d49 stop is BYTE-IDENTICAL to
extracted/ascend01/data/smship19.shp (unique match over all 208 libs, t434b
F6). The port already loads `smship<playerSpecies>.shp` for this screen
(ui.cpp ~:367) — CORRECT as-is. Only the record index varies per row.

## F2 THE REAL DEFECT: THE PORT BAKED THE CLASS-1 ANCHOR (new finding)

The vendor origin law (t434b F5 "E6 origin law", 5caac.c:58-64 with the live
operands struct[+4]=8, struct[+8]=47):
    x = arg_x(0x41=65) + struct[+4](8) + s32[rec+0x08]   (record bbox LEFT)
    y = arg_y(0x32=50) + struct[+8](47) + s32[rec+0x0c]  (record bbox TOP)
The port baked the class-1 RESULT as constants: kFleetArtX = 27, kFleetArtDy =
19 (fleetlist.h:171-172, ui.cpp:4614). Those are 65+8+(-46) and 50+47+(-26) —
i.e. the class-1 record's own L,T folded into the origin. Every other class
has a DIFFERENT L,T, so a per-class record index dropped onto the baked
constants draws every hull size at the class-1 top-left.

MEASURED (scripts/tFLEETROW1_dims.py, the port's own shp.cpp bbox-diff law
over all 21 smship libs — every lib N=4, so the class domain 0..3 is exactly
the record domain):
  smship19: r0 L-27 T-17 60x27 | r1 L-46 T-26 96x42 | r2 L-66 T-41 116x59
            | r3 L-77 T-42 145x65
  (all 21 libs: L ranges -25..-78, T -6..-55, w 60..157, h 25..111 — the
   anchor offset is NEVER constant across classes in ANY race lib, so this is
   a law of the container, not a quirk of race 19.)
Composed vendor origins for race 19 (anchor 73, rowTop+45):
  class0 (46, rowTop+28)  class1 (27, rowTop+19)  class2 (7, rowTop+4)
  class3 (-4, rowTop+3)
WITNESS (scripts/tFLEETROW1_rows.py over work/screens/t253/fleet_open_game.png,
640x480 native, art column x8..157 so the chrome rule and the name column are
excluded; row band clipped to rowTop+14..+70 to keep the window footer out):
ALL FOUR ROWS measure ink x27..121 (95 px) at y rowTop+19..+60 (42 px) with
IDENTICAL ink counts 2414/2414/2414/2414 — the class-1 record's bbox-diff
extent (96x42, one transparent edge column) at the class-1 composed origin,
drawn identically four times. That is the t434b live witness (SEL=1)
reproduced from a screenshot, and it RESOLVES t434b's honest residual "record
dims (49,15) do not equal the t253 ink extent (95x42)": the 49x15 was a
u16-pair read at rec+0x10 (the R,B HALF of the signed bbox quad); the dims law
is the bbox DIFF (R-L+1, B-T+1 = 96x42, the tA1 law the port's shp.cpp:176-179
already implements). The ink extent and the record extent agree to 1 px. (An
UNCLIPPED row-3 band reads 150x87 because the window footer ink at y472..475
x8..157 falls inside the 106-px row band — scripts/tFLEETROW1_row3.py
separates the two.) CONSEQUENCE FOR R1b: all four witnessed rows are CLASS 1,
so no banked screenshot witnesses a class-2/3 row art — the class-2/3 origin
is COMPOSED from the cited law + measured L/T, not witnessed.

## F3 PORT (what changed)

1. fleetlist.h: kFleetArtRecord (fixed 1) REPLACED by
   `fleetRowArtRecord(int hullClass)` = clamp(hullClass, 0, 3), citing
   0x50d3b/0x50d43 (the class IS the pushed record index) + tORBIT-CELL-C C1
   (+0xaa == byte3(+0xa7), 21626/21626) + the smship N=4 domain. The clamp is
   defensive, not a claim: class 0 is unwitnessed on live records
   (tORBIT-CELL-C R3) but IS a real record in every lib, so clamping rather
   than refusing keeps a bad record index from drawing the wrong hull.
2. fleetlist.h: the origin constants become the ANCHOR pair
   kFleetArtAnchorX = 73 (= 0x41 + struct[+4]), kFleetArtAnchorDy = 45
   (= 0x32 + struct[+8] - kFleetRowsTop), and the per-record L/T are added at
   the draw site. kFleetArtX/kFleetArtDy stay as the DERIVED class-1 witness
   (anchor + rec1.L/T == 27 / rowTop+19) so the t434b pin keeps its teeth.
3. ui.cpp fleet rows: `const int rec = fleetRowArtRecord(sh.hullClass)` and
   the blit origin becomes anchor + record.left / anchor + record.top (the
   port's blitShape takes a content top-left, so the record's L,T must be
   added by the caller — verified in vendortext.cpp blitShapeCircular: dst =
   {x, y, cr.width, cr.height}, no L/T term).
4. Class 3 composes to x = -4: the vendor's own composition puts the Enormous
   hull 4 px off the window's left edge and lets its clip take it. The port
   draws the same composed origin and lets SDL clip. NAMED, not "fixed" —
   inventing a clamp would be inventing a law the vendor does not have.

## F4 HONEST LIMITS
- The per-class origin is COMPOSED from the cited law + the measured record
  L/T, and WITNESSED only at class 1 (the t253 shot's rows are all class 1,
  and the t434b live stop witnessed SEL=1). No banked screenshot or stop holds
  a class-2/3 fleet row. Closing the class-2/3 origin witness needs a live
  capture of the fleet window with a class-2/3 ship — named as residue R1b,
  BLOCKED-ON-CAPTURE, same blocker class as the BG2 rows.
- struct[+4]=8 / struct[+8]=47 are ONE live witness (t434b, one row). Rows
  0/1/2 measuring identical ink in the t253 shot shows the composed origin is
  ROW-INVARIANT (arg_x/arg_y are immediates in the code), so the struct terms
  do not vary per row; whether they vary per RUN is unwitnessed.
- The gizmo-icon rows under the name (t434 F2(iii), 0x51415..0x515a3) are
  still not ported — unchanged named seam, and it is why the vendor's art
  column can carry ink below the hull record's bbox on rows with gizmos.

## F4b MUTATION BATTERY (scripts/tFLEETROW1_mutate.sh) — 5/5 CAUGHT, md5 restore
M1 fleetRowArtRecord -> constant 1 (the pre-fix kFleetArtRecord): CAUGHT 8
checks. M2 high-side clamp dropped: CAUGHT 2. M3 draw site back to the folded
class-1 origin (kFleetArtX/kFleetArtDy, no per-record L/T): CAUGHT 2.
M4 anchor x -> raw 0x41 (drops dest_struct[+4]=8): CAUGHT 4 (the class-1
witness 27 stops composing). M5 anchor dy -> raw 0x32 (drops struct[+8]=47):
CAUGHT 4. Suite after restore: 922/0 (was 919/0; +3 pins), md5 verified.

## F5 THE BBOX-DIFF RESIDUAL OF t434b IS CLOSED (measurement, this iteration)
t434b F6's honest residual was "record dims (49,15) do not equal the t253 ink
extent (95x42)". The 49x15 was the (R,B) HALF of the signed bbox quad read as
a u16 pair. scripts/tFLEETROW1_dims.py reads the quad the port's shp.cpp law
reads (L,T,R,B signed at rec+0x08, dims = R-L+1 / B-T+1):
  smship19 rec1 quad (-46,-26,49,15) -> 96x42, and the t253 ink measures
  x27..121 (95 px) y rowTop+19..+60 (42 px) on rows 0/1/2 — the record extent
  at the composed class-1 origin, one transparent edge column short. The
  drawn extent and the RECORD extent agree; there is no extra art in the
  column beyond the gizmo-icon rows (t434 F2(iii), still a named seam).
ALL-21-LIB CENSUS (scripts/tFLEETROW1_dims.py): every smshipNN.shp holds
EXACTLY 4 records, and L/T differ per class in EVERY lib (L -25..-78,
T -6..-55 across the 84 records) — so no constant origin can serve four
classes; the anchor+L/T composition is forced by the container, not fitted.

## F6 INCIDENT: THE t407 FLEET WITNESS HAS BEEN DEAD SINCE tHUMANBUILD-1
Running scripts/t407_fleetlist_witness.sh (the witness t434b recorded VERDICT
PASS on 2026-11-20) now ends "FAIL no row select (census never non-empty)".
VERIFIED PRE-EXISTING, not this change: the same script at HEAD with this
iteration's ui.cpp/fleetlist.h stashed fails IDENTICALLY (also at t278..287
and on an extended t120..540 probe run). CAUSE [attributed from git, not
inferred]: the witness premise is "NEXTTURN 277 times and the player has a
ship in transit" (its own header cites the t407 timing law, Shipyard t198 /
transit t278-279 on seed 5). tHUMANBUILD-1 (commit d533a104, LANDED
2026-11-29, docs/LANDED-ARCHIVE:11637) DELETED the human auto-build stand-in
— campaign.cpp:2127 `if (!aiPick) continue;` with aiPick = (o != kPlayer)
(:1934) — so a PASSIVE bot never queues anything and the fleet census is
permanently empty. The extended run confirms it: over 382 turns owners 1..6
complete 21-27 builds each and owner 0 completes ZERO
(grep 'build complete' | grep -oE 'owner [0-9]+' on /tmp/tfr1_long2/app.log).
The witness is NOT silently wrong (it prints FAIL), so no false pass was ever
recorded from it after tHUMANBUILD-1, but it means THERE IS CURRENTLY NO
WORKING FLEET-WINDOW WITNESS: any future fleet-window witness must drive the
player's build clicks first (the tests already have the click policy —
tests/human_clicks.h from tHUMANBUILD-1). NAMED as the next-action candidate
(R1b below); NOT fixed this iteration (out of scope, and a witness rebuild is
its own task).

## F7 STATUS OF RESIDUE R1
CLOSED AT MEASUREMENT + PORTED: the fleet-row art record index IS the hull
class (0x50d3b/0x50d43 cited above; +0xaa == byte3(+0xa7) 21626/21626 per
tORBIT-CELL-C C1), the lib is the viewer's own race lib for every row (slot
0x895c2, no owner keying — the fleet window is a per-race list), and the
origin is anchor + per-record L/T (the part the folded constant hid).
REMAINS OPEN (R1b, named, NOT refuted): the class-2/3 ORIGIN is composed from
the cited law + the measured per-record L/T but WITNESSED only at class 1 (the
t434b live stop read SEL=1; the t253 shot's rows are class 1; no banked
screenshot or stop holds a class-2/3 fleet row). Closing it needs a live
capture of the fleet window with a class-2/3 human ship — BLOCKED-ON-CAPTURE
(same blocker class as the BG2 rows), AND it additionally needs the witness of
F6 rebuilt first. struct[+4]=8/struct[+8]=47 are ONE live witness (t434b);
rows 0/1/2 of the t253 shot measuring identical ink shows the composed origin
is ROW-INVARIANT, but per-RUN invariance of the struct terms is unwitnessed.
