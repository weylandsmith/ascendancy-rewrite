# tP9-SHIPGONE-1 — the vendor's ship-as-system-object law (steer 2026-12-22)

USER WITNESS (verbatim, steer): "look at the Atropos system in my day-1253
save to see a number of ships drawn in the system, belonging to me and two
other races." — This SETTLES the open half of OQ-P9-SHIPGONE ("whether kind-4
ships draw as system-field OBJECTS is UNMEASURED"): the vendor DOES draw ships
as objects, for multiple owners. The capture job is HOW.

WITNESS SAVE: /home/hrethric/ascendancy-saves-protected/02.SAV (day 1253,
r--r--r--; md5 35b29d9c8fa8aff7b903796eb37cd349, identical to
work/r1/game/02.SAV). RESUME.GAM FORMAT EQUIVALENCE MEASURED THIS ITERATION:
md5(protected RESUME.GAM) == md5(protected 01.SAV) == 5b382afb... ==
work/r1/game/RESUME.GAM.user-oct29 — RESUME.GAM IS a plain save-slot copy, so
the day-1253 save reaches the dbg rig via the game's own "Return to Current
Game" (tRIG1 runbook A route): copy 02.SAV -> scratch RESUME.GAM. The
protected dir is NEVER written.

## S1 — THE SHIP-ITEM PRODUCER, MEASURED STATIC (capstone on
## work/ascend_payload.bin, this iteration; every address a file offset,
## linear = P0+off)

fn 0x1d39c (eax = system-view window obj; the item-array producer; callers
0x172c0/0x17654/0x1b155/0x1b394/0x1bb11/0x1bf87/0x1d270) builds the item
array [win+0x1d2a] stride 0x35, count [win+0x1d32], cap 0x80, clearing +0x33
per slot first (0x1d3ae..0x1d3c6):
  item0  kind 6 (sun), shape slot FORCED 0xffff (0x1d3e1 = deliberately
         spriteless), [win+0x1d16] = item0.
  item1  kind 0 (the STAR), parent = ds:0x43504 (the current-system star
         record datum, 0x1d41a), shape via 0x1ce1c ebx=1 (batfx idx 1 =
         suns.shp), frame = word[star+0].
  items  kind 1 (planets) from [star+0x2c + i*4], count word[star+0x5a]
         (0x1d482..0x1d492), frame = 5*[planet+0x16]+[planet+0x14]
         (0x1d4cf), table ebx=0 (planets.shp).
  items  kind 3 (LANES) from [star+0x2c...] count word[star+0x44]
         (0x1d5c1..0x1d5d1), frame = bits0/1 of [lane+0x23] (0x1d612..0x1d627),
         table ebx=2 (lanes.shp) — the F17/F20/F21 law re-confirmed at the
         producer itself.
  items  kind 2 (SHIPS) — THE SHIP LOOP 0x1d6a9..0x1d712:
    0x1d69b call 0x22304  (eax = star record [ds:0x43504], edx = esp =
        output pointer array; returns count in eax -> [esp+0x1bc])
    0x1d6b8 ebp = [esp+eax*4]          ; the ship record
    0x1d6bb cmp byte [ebp+0x58],4; jne skip   ; state-4 re-check
    0x1d6e0 add esi,0x35               ; next item slot
    0x1d6e3 mov [esi+1],ebp            ; parent = SHIP RECORD
    0x1d6e6 mov byte [esi],2           ; *** ITEM KIND 2 = SHIP ***
    0x1d6e9 mov eax,[ebp+0x54]; sar eax,0x10      ; OWNER (species slot)
    0x1d6f1 mov ebx,[ebp+0xa7]; sar ebx,0x18      ; FRAME = hull class byte3
    0x1d6f7 mov ax,[eax*2+0x6fd60]                ; SHAPE LIB = TABLE[owner]
    0x1d707 call 0x1a270                            ; the shape builder
    0x1d70c inc [edi+0x1d32]
  (0x1d714 = post-ship-loop: edi=win, edx=[esp+0x1bc]=ship count,
   ship-pointer array at esp+0 — the ONE-STOP census stop.)

fn 0x22304 THE SHIP-IN-SYSTEM PREDICATE (the steer's "which ships enter"):
iterates the ship array (0x3a095 stride 0x162, count [0x43489]>>16, cap 0x6b),
skips owner 0xffff, then TWO match arms:
  state 1/2/3 (0x22352..0x22361): ecx=[ship+0x59] (a PLANET record),
     ecx = ([ecx+0xa]>>16)*0x60 + star-table-base (live imm 0x255bc5; the
     restored image shows the unrelocated 0x13bc5 at 0x22370 — tNOTATION-1
     class, the live immediate carries +0x242000) == the star record.
  state 4   (0x2237a..0x22386): DIRECT pointer equality [ship+0x59] == star.
  state 5 (in transit on a lane) matches NEITHER arm -> NOT in the system
  field. => the vendor draws ORBITED (1/2/3) and IN-SYSTEM (4) ships at the
  star; lane-transit (5) ships are absent from the object pass. (The steer's
  parenthetical "in-transit (state 4)" maps to kind-4 = in-system per ships.md
  S78; state 5 = in transit and is EXCLUDED by this predicate.)
No owner gate at all — every owner's qualifying ships enter, matching the
user's three-race witness. Owner-colour treatment = the per-owner shape LIB
(TABLE[owner] 0x6fd60+2*owner = the smship{specnum} family, tSYS2-SHIPART
S1/S2 owner-index law), not a runtime tint; frame = hull class (ship+0xa7
byte3), the tFLEETROW-1 hull-class law re-used in the field.

## S2 — THE RENDERER PATH kind-2 TAKES (0x1a4f8 item loop)
Loop head 0x1a85d: iterates a POINTER ARRAY at [win+0x1d36] (stride 4,
count [win+0x800]) — NOT the stride array directly; item = *[win+0x1d36+4i].
Every item draws a drop line first (0x1a54d: from (+0x25>>16,+0x27>>16) to
(+0x29>>16,+0x2b>>16), colour 0x72/pal114 or 0x90/pal144 by [item+0x1f]).
Gate to the SPRITE arm: 0x1a575 +0x33 bit3 skip; 0x1a585 bit2 -> 0x18590
other path; 0x1a5a3 [item+5]==0xffff skip; 0x1a5b3 kind==8 only takes the
leader-line path — KIND 2 REACHES THE BLIT 0x1a6d8: push scale [item+0xf]
twice, push 0x48c44, y=[item+0x27]>>16, x=[item+0x25]>>16, shape =
0x1fc34(cache 0x9f10c, slot [item+5]), frame [item+7] -> 0x5d5a1 add to
drawlist. Producer clears +0x33 for every slot (0x1d3b8) and the ship arm
never sets bit2/3, and [item+5] = TABLE[owner] (never 0xffff for a valid
owner) => KIND-2 ITEMS BLIT UNCONDITIONALLY once built. (The tSYS2LANES F21
lane-sprite gate analysis, re-read at the ship arm.)
POSITION: item+0x25/+0x27 = the 16.16 PROJECTED point written by the updater
fn 0x1bfa4 (0x1c248 kind dispatch; kind-4 items project the parent triple via
0x530b4/0x53374 at 0x1c290..0x1c33d; kinds != 4 take the 0x1c37a branch:
[+0x33] bit 0x10 selects a 12-byte source table [win+0x4f80] indexed
([item+0x31]>>24)*12, else the 0x1c730 kind jump table (0x7414, data-table
read pending). WHICH branch kind 2 takes live is a CAPTURE datum (dump
item+0x31/+0x33).

## S3 — ENTRY + SELECTION ROADS (for the capture choreography)
- FLEET row click (flowmap-fleetlist R4/F3): fn_0x51cc4 0x51f3b resolves the
  row item, `cmp ecx,5` (right press -> SHIPDESSCREEN), else 5-way kind jump
  table at 0x3d100 on [item+0x58]-1: kind 4 -> 0x51ff6: ds:0x43504 :=
  [ship+0x59] (THE STAR) + ring-A POST code 1 param 16 = SET-STATE 16
  (SYSTEM VIEW). kind 3 -> 0x51fb5 SET-STATE 17 (planet, datum [ship+0x59] =
  the planet). => clicking a fleet row of a state-4 ship ENTERS ITS SYSTEM —
  the deterministic route to Atropos.
- MAP star pip click: fn 0x28e70 branch A (known-mask [star+0x17] test) ->
  0x28ec2 ds:0x43504 := star rec + SET-STATE 16 (tSTARCLICK F1).
- SELECTION in the system view: static legs 0x1aef8/0x1b91c/0x1ba39 are
  REFUTED for system-view clicks (t299 cited negative — clicks executed NONE
  of the eight armed addresses; the handler attribution is unresolved).
  Selection STATE is still readable: [win+0xb7] mode byte, [win+0xb3]
  selected clip (ships.md S24 G1-G4 predicate). Capture = click the ship
  object's projected pixel, then read win+0xb3/+0xb7 + item +0x33 at the
  next census stop; the INTAKE handler stays named-residue (do NOT re-arm
  the refuted legs).

## S4 — SAVE-SIDE ATROPOS CENSUS LAW (autosave member, L1/L2 addressing)
Star record k LINEAR = 0x242000+0x13bc5+96k (name at +0x1c; grid name base
0x255be1 = r1_star_table NAME_ANCHOR_HINT, now RE-DERIVED from 0x22304's
relocated immediate); ship array member = B+0x82bb0+0x3a095 stride 0x162,
count u32@B+0x82bb0+0x43489>>16; member-of-pointer = ptr+0x88 (L2). At Atropos
membership = the 0x22304 predicate evaluated in MEMBER space (state 4: ptr ==
star linear; states 1/2/3: [ptr+0x88+0xa]>>16 == k). The raw .SAV +0x59
rewrite caveat (_wip_t382 F3) applies to RAW saves only — ring-zip Memory
members are true RAM images, so the autosave census IS trustworthy (the steer's
caveat correctly killed the RAW 02.SAV attribution; the live/autosave read is
the authority).

## S5 — CAPTURE DESIGN (scripts/tP9SHIPGONE_session.py, clone of the proven
## tP9Q10_session.py skeleton; dbg rig tRIG1 runbook A, cold-leg protocol)
RESUME.GAM := copy of the protected 02.SAV (scratch work/r1/game-wp only).
EXPECT_BASE 0x1BF4D8 asserted after load (same exe/memsize; abort if not).
Legs (file offsets): sg_lst 0x32664 (STATSHIPLST entry, eax=win; dumps the
row array [w+0xc7+8i] + owner/state/star per row -> pick the target row whose
ship is a state-4 Atropos ship; ALSO rides the tP9Q10 Y-word residue: msg
4/5/0xc ebx/ecx per fire); sg_census 0x1d714 (post-ship-loop; edi=win, edx=
ship count, esp+0 = ship ptr array — dumps win header (+0xb3/+0xb7/+0x800/
+0x1d2a/+0x1d32/+0x1d36/+0x4e6e/+0x4f1e/+0x4f20/+0x504a), ds:0x43504 ->
star record + NAME, the ship-pointer array, per-ship records (+0x30..0xbf:
name/owner/state/star/pos/hull), the item pointer array [win+0x1d36] and the
contiguous item array [win+0x1d2a] 0x35*count); sg_blit 0x1a6d8 (conditional
bank: dump item, keep only kind==2 — the blit witness, tight cap, storm risk
named). Windows: W0 entry+map leg-free; W1 FLEET open + row-array stop (+msg
4/5 Y-word pulses); W2 click target row (kind-4 -> system view) + census
window; W3 screenshot; W4 blit window; W5 click the ship object's projected
pixel (item+0x25>>16,+0x27>>16) + census re-stop (selection-state read).
If no state-4 Atropos row is on-screen: gutter scroll per R7 law; fallback =
any system with >=1 player state-4 ship (the draw law is the headline; the
Atropos name at the census leg is the witness-match bonus).

STATUS: S1-S4 banked from static + offline; S5 capture RUNNING.

## S5b — CAPTURE INSTRUMENT AS BUILT (scripts/tP9SHIPGONE_session.py,
## relaunch scripts/tP9SHIPGONE_relaunch.sh, disp :96 port 55997 tl 1800)
- RESUME swap: launch() copies R293.OCT29 -> scratch RESUME.GAM; the script
  rebinds R293.OCT29 to an md5-verified copy of work/r1/game/02.SAV BEFORE
  launch (protected dir opened read-only, never written). Ring base assert
  via live ship-count sanity (1..0x6b at 0x242000+0x43489>>16).
- Legs: sg_lst 0x32664 (fleet rows [w+0xc7+8i], scroll [w+0x8cd]), sg_kind
  0x51F52 (row-click kind dispatch; eax=ship rec), sg_paint 0x1D85D (the
  system-view PAINTER entry — fires every paint pass; the guaranteed census
  leg; eax=win at entry per 0x1d863), sg_census 0x1D714 (producer
  post-ship-loop: edi=win, ship-ptr array at [esp+0], count [esp+0x1bc] —
  NOT edx), sg_blit 0x1A6D8 (per-item blit arm, esi=item; keep-filter
  kind==2). Storm control: bank_window keep() only counts kind-matching
  stops.
- Item-array read law (S5 correction): [win+0x1d2a] is a POINTER to the
  stride-0x35 item array (producer 0x1d39c 0x1d3c8 `mov esi,[edi+0x1d2a]`),
  count [win+0x1d32]; the renderer iterates the pointer-list [win+0x1d36]
  with count [win+0x800]. Star grid: star k name at STAR0+0x1c+96k, xyz at
  STAR0+96k (STAR0 = 0x242000+0x13bc5 = the 0x22304 relocated immediate
  0x255bc5, name grid base 0x255be1 = NAME_ANCHOR_HINT — the two agree).
- Windows: W0 bare-BREAK star/ship census (Atropos attribution via the
  0x22304 predicate in member space; entry target = a STATE-4 ship, owner 0
  preferred; fallback = the state-4-richest star) + live updater jump table
  dump at P0+0x7414 (the restored image is stale there — tNOTATION-1 class);
  W1 fleet rows via hover-warps (msg 8 flows fn_0x56890->0x56ca4->0x32664),
  scroll gutter clicks to bring the target row visible; W2 ONE-SHOT row click
  at sg_kind (click NAVIGATES kind 4 -> system view per 0x51ff6); W3 paint
  census; W4 bare-BREAK projected positions after frames ran; W5 blit-arm
  kind census; W6 click the projected kind-2 pixel then bare-BREAK read of
  win+0xb3/+0xb7 (selection state; the intake HANDLER is t299-refuted-static,
  this reads the STATE EFFECT only).
- HONEST LIMITS: the click point is the item's projected word (screen-space
  per tSYSZOOM affine); if selection state doesn't move, that is itself the
  datum (intake handler = named residue, NOT claimable from this rig).
  State 1/2/3 ship->star attribution uses [planet+0xa]>>16 per 0x22304
  0x22361 (live 4-byte dumps); state-4 uses direct star-pointer equality.

## S5c — LIVE RIG MEASUREMENTS, attempt run 2026-12-22 13:37 (work/r1/tP9SHIPGONE-20261222-133728/session.log)
Linear law CONFIRMED: legs armed at linear P0+off (P0=0x1BF450) hit their fns
(sg_lst P0+0x32664 fired as STATSHIPLST handler, win=0xfe7ac0 rows=16). The
payload-FILE offset of documented off X is X+0x3549 (measured: live bytes at
P0+0x7414 are byte-identical to payload file 0xa95d; code VA = file+0x1BBF07).

W0 LIVE MEASURED (day-1253 save, live ship array):
- Atropos = star idx 2, xyz [155.0, 18.1, -411.4].
- 14 ships attributed to Atropos by live +0x59 pointer: owners {0:3,1:4,2:7}
  (three races — MATCHES the user witness), states {4:13 in-transit, 3:1
  orbited (slot 25 'Ipshitz', resolved via the planet->star leg)}.
- updater kind-jump table LIVE at 0x1DB414 (disp32 at P0+0x1c73f is RELOCATED
  linear; restored-image value 0x7414 is a VA under a different base —
  t631-SHIPLISTALIGN class confirmed again). Arms kinds 0..6, documented-file
  offsets: [0x1C665,0x1C681,0x1C6A6,0x1C607,0x1C71A,0x1C71A,0x1C6EB].
  KIND 4 AND 5 SHARE THE OUT-OF-RANGE DEFAULT ARM 0x1C71A (the `ja` target at
  0x1c734) — the updater's kind-4 arm IS the do-nothing/default arm.

W1 MEASURED: fleet pane window 0xfe7ac0, rows=16, scroll=0->5 works, hover
field [win+?] updates 1 on warp onto row, 65535 off-list. Target Atropos ship
idx 7 visible at ivis 2 after scroll 5, click y=309.

W2 PARTIAL: fleet row click FIRES fn 0x51F52 (linear 0x2113A2) — the row-click
TRIGGER address is confirmed live. The kind value was LOST to a harness bug
(rec['msg'] KeyError after a rename); fix pending, next attempt reads it.

W3/W5 NEGATIVE (so far): sg_paint P0+0x1d85d and sg_blit P0+0x1a6d8 fired
ZERO stops in 90s windows after the row click. Diagnosis pending on
_raw_18/19 screenshots: either the view never entered the Atropos system
field, or 0x1d85d is not the per-paint entry of the system view.

## S5d — PIXEL WITNESS + LOOP STATE (end of iteration 2026-12-22)
SCREENSHOT _raw_18_system_view_after_click.png (run 133728) SHOWS THE ATROPOS
SYSTEM VIEW ("Atropos / Blue Medium" header, Atropos I/II/III planet pane)
WITH SHIP SPRITES AND YELLOW TRANSIT LINES DRAWN IN THE FIELD, FOR MULTIPLE
OWNERS. The user's witness is now PIXEL-CONFIRMED on the original: ships ARE
system-field objects, drawn in-transit with leader-lines to their targets.
The click on the fleet row navigated the view to Atropos (W2 click leg also
fired fn 0x51F52 live — TRIGGER confirmed).

W3/W5 NEGATIVE STANDING: legs sg_paint (P0+0x1d85d) and sg_blit (P0+0x1a6d8)
armed fine (BPLIST confirmed) but produced ZERO stops in 90s/60s/45s windows
while the view was on screen (screenshot proves the view was up and drawing).
=> 0x1d85d/0x1a6d8 are NOT per-paint entries of this system view; the paint
path of the Atropos field does not pass them. The object-draw leg hunt must
re-target (candidates: the fn-0x1c73b updater arms themselves — kind arms
0x1C665/0x1C681/0x1C6A6/0x1C607 measured live at table 0x1DB414 — and/or a
fresh BP sweep over the view's paint slot discovered from the window proc).

REMAINING OPEN (next iteration):
 1. W2 kind value: the KeyError('msg') lost the ecx value on the one real
    sg_kind stop; FIXED in scripts (rec['msg_or_ecx']) after that run — the
    relaunch loop (scripts/tP9SHIPGONE_relaunch.sh, disp 92 port 55997) may
    still be running attempts that pick up the fix; read the newest
    work/r1/tP9SHIPGONE-*/session.log for a "STOP W2_rowclick KIND msg=..."
    line.
 2. Object-draw leg re-target per above.
 3. W0 census is DONE and matches the witness (14 Atropos ships, owners
    {0:3,1:4,2:7}, states {4:13,3:1}).
LINEAR-SPACE LAW (measured this run, bank it): documented offsets ARE
live-linear-minus-P0 (legs armed at P0+off fire correctly); the payload FILE
offset of documented X is X+0x3549 (live bytes at P0+0x7414 == file 0xa95d);
link-time disp32s like the 0x7414 jump-table operand live at LIVE-linear
0x1DB414, NOT at P0+0x7414.

## S5e — W2 RECOVERED FROM THE BANKED DUMP (no re-run needed)
The W2 KeyError crashed only the LOG line; the 192-byte ship dump had already
been written: MEM_W2_ROWCLICK#0_SHIP_000000_0027C4BB.BIN decodes to
owner=0 state=4 (in-transit) starptr=0x255c85 hull=1 name='Adirondack'.
0x255c85 - STAR0_LIN(0x255bc5) = 0xC0 = 2*96 -> STAR INDEX 2 = ATROPOS
(matches the W0 census slot 3 tuple (3,0,4,1,'Adirondack')).
=> TRIGGER MEASURED: clicking a fleet-pane row of an in-transit Atropos ship
   fires fn 0x51F52 with EAX = that ship's live record (0x27c4bb), and the
   view then shows Atropos with ship objects (S5d screenshot).
   The ecx msg-id value is still unrecorded (fix in place for the next run).
A relaunch loop (scripts/tP9SHIPGONE_relaunch.sh, disp 92) was left running
at end of iteration with the msg_or_ecx fix + W3/W5 legs; check newest
work/r1/tP9SHIPGONE-*/session.log for "STOP W2_rowclick KIND msg=" lines.
