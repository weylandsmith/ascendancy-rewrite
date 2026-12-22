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

## S5f — OFFLINE FORENSICS ON THE "DEAD LEGS" (2026-12-22 tSHIPGONE-2, no rig)
The S5d claim "0x1d85d/0x1a6d8 are NOT per-paint entries" is RETRACTED — two
instrument facts explain the zero-stop windows without any wrong address:

1. LEG ADDRESSES ARE CORRECT (byte-proved). The harness dumps a 16-byte code
   control at each armed linear address (MEM_CTL_CENSUS_*.BIN in run
   20261222-133728). Live bytes == work/ascend_payload.bin bytes at the
   documented file offset (doc+0x3549) modulo the +0x242000 DS relocation on
   the embedded immediates:
     sg_blit   0x1a6d8 live push 0x28ac44 == payload push 0x48c44 (+0x242000)
     sg_census 0x1d714 live 0x285502     == payload 0x43502     (+0x242000)
     sg_paint  0x1d85d live 0x24c0e0     == payload 0xa000      (+0x242000)
     sg_kind   0x51f52 live 0x244b6b     == payload 0x2b6b      (+0x242000)
     sg_lst    0x32664 byte-identical (no immediate in the first 16 bytes)
   So the legs were armed at the right code; the zero-stop windows were NOT
   an addressing failure. (Static caller scan: 0x1d85d/0x1a4f8/0x1a6d8/
   0x1bfa4/0x1d39c have NO direct E8/E9 callers in the payload — they are
   reached via window/vtable dispatch, consistent with a message-driven
   painter.)

2. THE VIEW NEVER REPAINTED DURING THE SILENT WINDOWS. In run 133728 the
   screenshots _raw_18/19/20 (after-click, after-90s-paint-window, final) are
   BYTE-IDENTICAL (md5 bcd5785f...) while the autosave ring advanced
   13:42:27 -> 13:45:37 (slot rotation 44..57) — guest alive, screen frozen.
   The W3/W5 windows had NO input pulses; W1 (hover warps) and W2 (clicks)
   fired their legs within seconds of pulsing. => the vendor repaints the
   system view on INPUT (mouse/click), not on a timer, and DOSBox only blits
   VRAM — an X expose cannot force the DOS app to repaint. A paint-leg window
   with no input pulses is a guaranteed zero by construction.
   FIX (applied to scripts/tP9SHIPGONE_session.py): pulse hover warps across
   the field viewport during W3_paint and W5_blit; escalate to a right-rail
   planet-row click if 45s of warps produce nothing.

3. THE msg_or_ecx FIX RAN NEVER. The fix landed in the script at 14:06; the
   relaunch loop's last attempt ended 13:45 (attempt-M1/M3/M4 logs all show
   PARSE ERR KeyError('msg')). The W2 row-click MSG ID is still UNMEASURED.

## S5g — tP9-SHIPGONE-2 MEASUREMENTS (run work/r1/tP9SHIPGONE-20261222-145312,
## the PULSE-FIXED rig; msg-id fix + input-pulsed paint windows)

### THE PAINT LEG IS 0x1d85d — S5d's RETRACTION IS ITSELF RETRACTED
With the field-viewport hover pulses in place (warp x150..420 y180..380 every
~1.2 s), leg sg_paint P0+0x1DCCAD (documented 0x1d85d) FIRES within 4 s of the
first pulse: `STOP W3_paint#0 PAINT win=0xfdc89c count=30 kinds={6:1,255:1,
0:1,1:3,3:2,2:13,4:9}`. The S5f diagnosis is CONFIRMED as the whole story:
the leg address was always right (byte-identical live-vs-payload control,
S5f-1); a silent window is a guaranteed zero because the vendor repaints the
field on INPUT and DOSBox only blits VRAM. THE SYSTEM-VIEW DRAW LEG IS THE
FRAME PAINTER 0x1d85d (eax = window 0xfdc89c at entry), exactly as S1/S2 read
it statically.

### THE ITEM ARRAY AT THE PAINTER ENTRY (win 0xfdc89c, count [win+0x1d32]=30)
kind census: 6:1 (sun, slot 0xffff spriteless per 0x1d3e1 — frame/pos garbage
as expected for a slotless item), 255:1 (slot garbage — the producer's
clear-first slot, [win+0x1d32]=30 of cap 0x80, item 1 kind 255 = the cleared
tail record; NOT a drawn object), 0:1 (the STAR, slot 52, parent = the Atropos
star record 0x255c85, frame 4), 1:3 (the three planets, slot 29, frames
29/0/42 = 5*terrain+size per 0x1d4cf), 3:2 (lanes, slot 53, frames 2/1 = the
lane +0x23 bits0/1), 2:13 (SHIPS), 4:9 (the nebula ring, slot 54 = nebulae.shp
cache slot per tSYS2BG2, frames 0..8 = records 0..8 — the tSYS2BG2 kind-4 law
re-confirmed live). Kind numbering: 0 star, 1 planet, 2 SHIP, 3 lane, 4 nebula,
6 sun-spriteless.

### THE SHIP-OBJECT LAW, MEASURED LIVE (the task's headline)
13 kind-2 items for the 14 Atropos ships. Cross-checked parent (item+1)
against the live ship records:
  item#8..#20 parent = the 13 STATE-4 ships (slots 1,2,3,4,6,9,11,12,14,15,
  19,21,23 — owners {0:3, 1:3, 2:7}); the ONE state-3 (orbited) ship slot 25
  'Ipshitz' has NO kind-2 item.
=> THE PRODUCER'S STATE-4 RE-CHECK 0x1d6bb (`cmp byte [ebp+0x58],4; jne skip`)
   IS LIVE-CONFIRMED: the system field draws IN-SYSTEM (state 4) ships as
   objects; ORBITED (state 1/2/3) ships are NOT in the object pass (fn 0x22304
   admits them to the pointer array; the producer's ship loop skips them).
SHAPE SELECTOR (per item): slot = OWNER'S SHAPE LIB, measured owner->slot
0->14, 1->15, 2->16 (all 13 items consistent; the ds:0x6fd60 TABLE values
themselves were not dumped this run — the item slots ARE the measured law);
frame = HULL CLASS byte3 of [ship+0xa7]: the twelve hull-1 ships carry frame 1,
the hull-3 'Stainer' carries frame 3 (item#16). Owner colour = per-owner
library, NOT a runtime tint (f33=0 on every kind-2 item; f1f = -1 on 12 items,
0 on item#13 — the dropline-colour selector, colour direction unmeasured).
POSITIONS: item+0x25/+0x27 >>16 are SCREEN PIXELS (kind-2 xs 141..343,
ys 46..315 — the sprite cluster in the _raw_18 pixel witness spans the same
box); no further projection needed downstream of the updater.

### BLIT LEG (0x1a6d8) — FIRES, WALKS THE ITEM ARRAY AT STRIDE 0x35
One blit stop banked before the harness timeout: esi=0xfe1d49 = item-array
base 0xfe18f0 + 0x35*21 = item#21, kind 4 frame 0 (a nebula item). So the blit
arm is the SHARED renderer leg (all kinds, not ship-specific) over the stride-
0x35 array — consistent with S2. A kind-2 blit stop was NOT banked (keep-
filter kind==2 kept 0 before the loop timeout; the window died at the 420 s
harness foreground cap, W5 partial). RESIDUE: per-kind blit census.

### ROW-CLICK MSG ID (the S5e residue) MEASURED
W2 stop at fn 0x51F52 (eip_file_off 0x51f52 verified): EAX = ESI = 0x27c4bb
(the Adirondack ship record, owner 0 state 4 star=0x255c85=Atropos),
ECX = 0x4 = THE MSG ID, EBX = EDX = 7 = THE ROW INDEX (W1 measured the target
at row index 7). Per the msg taxonomy (_wip_tMSG45GESTURE F1..F7: msg 4 = LEFT
HELD repeating) the fleet-row order intake is msg 4 with the row index in
ebx/edx, and the kind-4 arm 0x51ff6 (state-4 ship) posts SET-STATE 16 with
ds:0x43504 := the ship's star — the click NAVIGATES the system view to the
clicked ship's system. (The click that fired it was a plain xsend click; msg 5
= right-press edge routes to SHIPDESSCREEN per S3, unexercised here.)

### W3/W4 SELECTION STATE
win+0xb3 = 0, win+0xb7 = 0x200 at the W4 bare-BREAK after the row click (no
object selection was attempted in this run; the row click selects the ROW, not
an object). win+0x504a = 0xffffffff (the BG2-C draw gate ON, as in 786/786
banked saves).

RUN NOTES: attempt 144832 lost the BREAK lottery; the relaunch loop's M1
(145312) landed everything above before the 420 s foreground wrapper killed the
loop process mid-W5 (the loop script itself must run background=true, not
foreground-with-timeout — recorded in run notes, not a rig bug).

## S5h — ITEM-DUMP FORENSICS ON THE PAINT FIRE (2026-12-22 tSHIPGONE-3, no rig)
The W3_paint stop in run 20261222-145312 banked the WHOLE 30-item array
(MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN, 30 x stride 0x35, identical bytes in
the W4_PROJECTED dump). Decoding every item (struct at +0 kind, +1 parent,
+5 shape slot u16, +7 frame u16, +0xb scale_float, +0xf scale16, +0x1f drop
colour, +0x25/+0x27 projected px, +0x29/+0x2b PLANE foot px, +0x2f depth):

1. THE DROPLINE IS EVERY ITEM'S PLANE FOOT, NOT GARBAGE. +0x29/+0x2b are the
   item's PLANE-POINT screen px (the renderer 0x1a54d..0x1a56d draws
   (+0x25>>16,+0x27>>16) -> (+0x29>>16,+0x2b>>16)). For the STAR item the foot
   (229,315) is EXACTLY the plane-point of the world origin through the
   t631-SYSZOOM affine (foot of (0,0) = 321.86-row family; the star sits at
   camera height, foot = plane 0). Every kind-2 foot inverts through the
   camera to a sane plane point (radius 4.9..13.4 CELLS around the star foot).
2. DROP COLOUR GATE CONFIRMED LIVE: 0x1a525 reads [item+0x1f] (0x72=pal114 if
   ZERO, 0x90=pal144 otherwise). MEASURED 13/13 kind-2 items: f1f != 0 iff the
   sprite sits ABOVE its plane foot (foot.y - pos.y > 0). The one ship at the
   plane (foot.y - pos.y = -3) carries f1f = 0 -> pal114 (121,0,0); the twelve
   lifted ships carry f1f = -1 -> pal144 (211,255,8). Same gate the lane
   droplines use (0x1c9a7), now confirmed for ships.
3. SHIP SPRITE SCALE IS FLAT 0.25 AT THE RECORD CAMERA: scale16 = 16384 on
   ALL 13 kind-2 items (13/13, depths 7817.8..8323.8 span). Planet items at
   the SAME camera carry 16384/18155/16505 = 16384*zoom/z (zoom = star-item
   depth 7453.5, reproduces 2 of 3 exactly) — so the KIND-2 SCALE ARM does NOT
   divide by item depth the way the planet arm does; one camera cannot split
   0.25-constant from 0.25*zoom, and the port's sysFieldSpriteScale(zs) is
   0.25 at zs=1 = the measured value. Named residue: ship scale vs ZOOM
   (single-camera witness).
4. SHIP LIFT: solving foot.y - pos.y = F*cosTilt*lift*W/czm per item gives
   lift 0..18.6 CELLS above the plane; the ratio lift/plane-radius is
   1.09..1.61 (mean 1.407) on the 12 LIFTED items, and the 13th sits ON the
   plane (ratio -0.03, f1f=0). Plane radii 4.9..13.4 cells; azimuths CLUSTER
   (52-87 deg for 11 of 13) toward one bearing, with outliers 120.1 and 166.3.
   No float triple at ANY offset 0..0x15a of any ship record projects to its
   item foot through the camera (exhaustive scan) — the per-ship world
   position is runtime state outside the port's GAP-ROW-16 ship model, so a
   per-ship exact position is NOT portable from the save. PORT LAW (labelled,
   NOT vendor law): deterministic per-ship azimuth/radius inside the measured
   band (r 4.9..13.4 cells) with lift 1.4 x radius, the lift ratio being the
   measured 12/13 band. The azimuth cluster is NOT ported (one system, one
   camera, cause unverified).
5. DEPTHS: ship item+0x2f spans 7817.8..8323.8 and INTERLEAVES with the
   planets (6726.4..8012.6) and the star (7453.5) — ships join the ONE sorted
   display list (the tP9SYSDEPTH-1 sort), they are not a separate pass.
6. OWNER/FRAME re-confirmed on all 13 items: slot 14/15/16 = owner 0/1/2's
   ship lib (tSYS2-SHIPART owner-index law), frame = hull byte3 (twelve 1s,
   the 'Stainer' hull-3 item frame 3), f33 = 0 on all (no tint flags).

## S5i — THE ITEM TABLE FULLY INVERTED THROUGH THE CAMERA (same dump)
Inverting every item's foot (+0x29/+0x2b) and sprite (+0x25/+0x27) through the
t631-SYSZOOM affine (focal 726.2952271, tilt sin 0.3162278, plane 0.125*zoom;
zoom = star item's own +0x2f = 7453.49) gives world cells + height:

  kind 0 STAR     r 1.20  h 5.94   (h = the camera plane P/W = 5.823 +- 2% —
                                    the 0x1c404 "items project at camera
                                    height" law re-confirmed)
  kind 1 x3       r 5.21/5.40/8.97  h 5.88/5.95/5.91  (planets AT the plane)
  kind 3 x2       r 9.41/12.23      h -3.95/+15.86    (lane stubs both sides)
  kind 2 x13      r 4.89..13.43     h -0.23..+17.12   (SHIPS SCATTER IN 3D)

(1) SHIPS ARE NOT ON THE PLANE. Ship heights above the plane span -0.2..+17.1
    cells; the dropline (renderer 0x1a54d, ALWAYS drawn before the sprite gate
    0x1a575) is the sprite's HEIGHT shown: length px = F*cosTilt*160*h/czm.
    The port's model has no per-ship 3-D position (GAP ROW 16) — no float
    triple at ANY record offset 0..0x15a projects to the item foot (exhaustive
    scan), so the per-ship scatter is runtime state the port cannot carry.
    PORT LAW (labelled): deterministic golden-angle azimuth ladder, radius
    4.9..13.4 cells (the MEASURED band), lift = 1.4 x radius cells (measured
    lift/r mean 1.407 over the 12 lifted ships, band 1.09..1.61), the one
    plane-level ship (-0.03 ratio) being the law's floor case h = max(0, ...).
(2) THE SPRITE-SCALE FLOOR IS 16384 (0.25) — MEASURED. scale16 =
    round(16384*zoom/czm) reproduces the three PLANET items exactly where the
    formula is ABOVE 16384 (18155 @czm 6726.4, 16505 @ 7398.7) and the item
    whose formula value 15241 is BELOW it reads exactly 16384; ALL 13 ships
    and both lanes have czm > zoom (formula < 16384) and ALL read exactly
    16384. 18/18 items consistent with floor [0x4a2] = 16384.0 in this run —
    the tSYS2PLANETART F11b unreadable float-pool slot now has a measured
    value (single-run witness; named residue: run-variance untested).
(3) DROPLINE COLOUR GATE 0x1a525 CONFIRMED 13/13 on ships: [item+0x1f] != 0
    (pal144 211,255,8) iff the sprite sits ABOVE its plane foot; the one
    plane-level ship carries f1f = 0 -> pal114 (121,0,0).

## S5j — PORT LANDED (2026-12-22 tP9-SHIPGONE-3)
rewrite/src/ui/sysview.h/.cpp: `sysShipFieldAdmit` (state-4 analog: fleet_
record, orbitStar<0, orderTarget<0, target==star), `sysShipLayout` (labelled
golden-angle scatter inside the measured band 4.9..13.4 cells),
`systemShipObjects` (project + drop-foot + depth sort DESCENDING + abovePlane
gate + artRec = sysShipArtRec(hullClass)), struct SysShipObj.
rewrite/src/ui/ui.cpp: the system-field painter builds shipObjs and MERGES
them into the existing depth-sorted planet pass (one sorted walk, ships
interleaved by depth >= dot.depth; flush after the loop; sun slot unchanged),
draw order per item: dropline (pal144 211,255,8 if abovePlane else pal114
121,0,0) then sprite (smshipLibs[owner] frame artRec, scale
clamp(16384..2.0) * zoom/czm per S5i-2).
Test rewrite/tests/test_shipfield_tp9shipgone.cpp (4 tests): admission
(orbiter/lane-transit/other-star excluded), all-owners + hull-class frames +
abovePlane gate, layout band + lift ratio constants, depth-descending order +
fleetRowKindAction==SystemView for every admitted ship (the row-click
navigation half, already ported by tFLEETROWCLICK, re-pinned end-to-end).
MUTATION VERDICTS (full suite each): M1 admit-orbiter KILLED (2 failed),
M2 admit-transit KILLED (2), M3 sort-ascending KILLED (8), M4 radius off-band
KILLED (13), M5 artRec-const KILLED (2), M6 dropline-polarity KILLED (6) —
M6 initially SURVIVED because the tests checked the geometry predicate but not
the abovePlane FIELD; the CHECK(o.abovePlane == (foot.y > pos.y)) pin was
added, then M6 died. Suite 1100 tests 0 failed clean.
