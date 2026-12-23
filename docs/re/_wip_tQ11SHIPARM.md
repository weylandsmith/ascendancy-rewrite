# tQ11-SHIPARM WIP — is ship rec+0x9e the AUTHORITATIVE field position or a
# projection CACHE the painter writes? (W1), and only if authoritative: port.
#
# Origin: docs/re/_wip_tQ11BODYLIFT.md W2 (measured 2026-12-23): the kind-2
# (SHIP) paint arm fits 13/13 banked ships EXACTLY (max |dx|=|dy|=1 px, depth
# exact) from FLOAT[rec+0x9e]/+0xa2/+0xa6 through the SAME camera affine the
# planet arm uses, identity permutation, Yw NOT negated. That measurement is
# NOT re-derived here.
#
# W1 PLAN (this iteration, decided before measuring):
#  A. CROSS-YAW TEST (the test the task names): find a banked capture whose
#     camera tilt basis (win+0x4e46) is NOT the yaw-0 identity form, that also
#     has ship paint items + a save. If the +0x9e triple still fits through the
#     affine at that yaw, +0x9e is world-frame (AUTHORITATIVE, the affine does
#     the rotating). If it only fits at yaw 0, it is a view cache.
#  B. FRAME TEST (save-side, no rig): the vendor's own travel law T1
#     (docs/re/ships.md S17, 0x4a034..0x4a23d, guard [ship+0x58]==4) computes
#     delta = target3 - [ship+0x9e] against STAR-table world positions and
#     commits the result back to +0x9e. If a state-4 (walking) ship's +0x9e
#     lies on the segment between two star-table positions, +0x9e lives in the
#     same world frame the painter projects from.
#  C. CHURN TEST: if the painter wrote +0x9e each paint, it would churn while
#     the view moves. Re-measure same-turn churn of +0x9e..+0xa6 on the live
#     517k-row playcap timeline (extends ships.md S? churn census, 19 pairs ->
#     whole run).
#  D. 32-LATTICE TEST: S68 (ships.md, FUN_000533e0 quantizer, 4020 live rest
#     rows, kinds 1/3/4 zero exceptions) says every COMMITTED galactic position
#     is 32-aligned. A projection cache cannot be 32-aligned in WORLD units.
#     Census the live timeline's xyz by ship state.
#
# TRIGGER STATUS (D46): TRIGGER for what writes rec+0x9e is the WALK/COMMIT
# path FUN_00049f28 -> FUN_00049f54 -> quantized store 0x4a2d9..0x4a2ed plus
# placement 0x2202a and scatter 0x399df (docs/re/ships.md S68). That is a
# TRIGGER->PREDICATE->RESOLVER chain that ALREADY exists in the port
# (shipsim.cpp walkLaw snapGrid). This task does not need a new trigger.

## W1 RESULT (MEASURED 2026-12-23, scripts/tQ11SHIPARM_cache.py leg S,
## scripts/tQ11SHIPARM_savelegs.py legs A+D) — rec+0x9e is AUTHORITATIVE
## WORLD-FRAME POSITION, not a projection cache. Three independent legs:
##
## LEG S (static, runtime-decoded save bytes, tNOTATION-1 discipline):
##   census of every instruction in obj0 code [0x14bb0,0x82bb0) touching
##   [reg+0x9e]/[+0xa2]/[+0xa6] (save 49.sav, P0=0x1bf450, 140190 insns):
##   36 record WRITES, ZERO of them inside the system-view paint region
##   [0x1a000,0x1f000); 107 reads, SEVEN inside the paint region:
##     0x1a00f/0x1a017/0x1a020 mov ecx,[ebx+0x9e/+0xa2/+0xa6] -> stores the
##       triple into window scratch [edi+0x4f8c] (item-record base ebx, the
##       12-byte copy at 0x1a00f..0x1a026, then 0x1a039 `add ebx,0x9e` feeds
##       callee 0x17694 which walks the item array at stride 0x35 via
##       [win+0x1d2a] and matches [eax+1] == record ptr — the ship-item arm);
##     0x1c6a9/0x1c6b6/0x1c6c3 mov eax,[edx+0x9e/+0xa2/+0xa6] with
##       edx=[[esi+1]] (the item record pointer) -> scratch [esp+0xb8/c0]
##       (the projection input staging; 0x1c6d3 reads rec+0x54 owner>>16 in
##       the same arm — the same item shape as the kind-2 paint items);
##     0x1ca77 fld dword [ecx+0x9e].
##   ALL 36 writers are in the sim/combat region (0x267a8, 0x39ea7, 0x48fc3..
##   0x49aab the S68 quantizer wrapper family, 0x4a89c/0x4a8af walk commit,
##   0x4ab3e.., 0x4bbd5.., 0x4bedd, 0x4c128, 0x4c37f, 0x4c858.., 0x4ccea,
##   0x4cecf, 0x4d4d3 gravito-gizmo negations per combat.md 0x4ce4c family,
##   0x50fce ETA fsub). A cache must have a writer in the paint path; there is
##   none. The painter READS the triple into scratch and projects it.
##
## LEG A (cross-yaw, save-side): the scratch capture tQ11NEB2-20261223-013650
##   entered the system view and its ENTER#1 CAM dump (q11_summary.json
##   mat_4e46) shows the camera basis at yaw ~32 deg
##   [0.848048,-0,0.529919 | 0.167575,0.948683,-0.268176 | -0.502726,0.316228,
##   0.804529] while the tP9SHIPGONE-20261222-145312 WIN basis is the yaw-0
##   identity form. Its last save (54.sav, mtime 01:43:55, AFTER the system-
##   view paint at 01:38, md5 28a919ff..., turn 1086) vs the live playcap
##   54.sav (mtime 16:49:19, md5 6576328f..., turn 1086, a DIFFERENT session
##   that never painted a system view at that yaw): ALL 26 live ship slots
##   byte-identical in (state, +0x9e triple), 0 differing. If the painter
##   rewrote +0x9e per paint at the view yaw, the yaw-32 session's save could
##   not match the never-painted one. CAVEAT (honest): the live session's own
##   camera yaw is not dumped; the test's force is that ONE session painted
##   the field at yaw~32 and its post-paint save is bit-identical to a save
##   of the same game state from a session that painted nothing.
##
## LEG D (32-lattice, camera-independent): ships.md S68 says every COMMITTED
##   galactic position is 32-aligned in WORLD units (quantizer FUN_000533e0,
##   g=32). Census over the live playcap ring (20 saves, 520 ship-samples):
##   state 3: 60/60 x/z 32-aligned; state 4: 40/40 aligned; state 5: 400
##   off-grid — and every off-grid row carries the KNOWN lane-local signature
##   (y exactly 0 or 1, x fractional like 163.3333) per S68/S22-L4. A
##   view-space projection cache cannot be 32-aligned in world units at every
##   yaw; state-3/4 positions are.
##
## VERDICT: +0x9e/+0xa2/+0xa6 = the AUTHORITATIVE galactic field position
## (world units, 160/cell; lane-local x during state-5 lane march per the
## already-closed S22-L4/S68 law). The painter consumes it (0x1a00f/0x1c6a9
## read arms); the sim owns it (walk commit 0x4a89c/0x4a8af, placement
## 0x2202a, scatter 0x399df, gizmo negations 0x4cecf/0x4d4d3 family). W2 (port
## the ship field position to the record triple) is therefore IN SCOPE.

## W1b (MEASURED 2026-12-23, scripts/tQ11SHIPARM_place.py) — THE 13 BANKED
## SHIP TRIPLES ARE 32-ALIGNED ON ALL THREE AXES, and the vendor's ARRIVAL
## PLACEMENT LAW is read off the runtime code bytes.
Witness = the 13 kind-2 item parents of MEM_W3_PAINT#0_ITEMS_000000_00FE18F0.BIN
(item+0x01 record pointer + 0x88 = blob offset), resolved in capture save
44.sav (turn 1253; all 13 item parents land on state-4 ship records — the
predicate 0x1d6bb re-check holds on this capture too).
  triples (x,y,z world units): (1152,-1536,1280) (1280,-1760,1504)
  (224,-128,768) (256,-640,864) (-320,64,480) (-960,960,64) (192,-416,736)
  (1280,-1760,1344) (352,-672,800) (128,-352,768) (448,-800,992)
  (896,-1312,1248) (1280,-1760,1344).
  ALL 13 are exact multiples of 32 on x, y AND z. That is the S68 quantizer
  (FUN_000533e0, g = DAT_000895dc = 32) stamped on the live painted records,
  and it is a camera-independent proof: a projection cache cannot be a
  multiple of 32 in WORLD units for all three axes on 13/13 ships.
  NOTE the y axis is quantised too, so the y component is NOT a painter
  elevation term — it is part of the quantised world triple.

THE PLACEMENT LAW (runtime-decoded FUN_00021f58 tail 0x21f77..0x2203f, the
state 5 -> 4 arrival transition; the S68 caller census already named 0x2202a):
  0x21f77 mov ah,[esi+0x58]; cmp ah,5; jne 0x22035   ; ONLY lane-transit -> in-system
  0x21f85 eax = [esi+0x59]                            ; the LANE record
  0x21f93 cmp edi,[eax]   -> source triple = [lane+0x08]  (endpoint A pos)
  0x21faf cmp edi,[eax+4] -> source triple = [lane+0x14]  (endpoint B pos)
  0x21fdd Y += [0x242aee]   ; MEASURED CONSTANT = -200.0 world units (-1.25 cells)
  0x21feb call 0x7824f (LCG); idiv 200 -> remainder; Z += rem
  0x2200c call 0x7824f (LCG); idiv 200 -> remainder; X += rem
  0x2202a call 0x49aa8      ; the QUANTIZING STORE -> [ship+0x9e..+0xa6]
  0x2202f mov byte [esi+0x58],4
So a ship LEAVING A LANE is placed at its destination star's position plus
(jitterX in [0,200), -200, jitterZ in [0,200)) then snapped to the 32 lattice
=> post-quantise jitter band [0,208] on x and z, y = -200 snapped -> -192 or
-224. The 13 witness ships' deltas to their parent star's +0x00 triple are
NOT in that band (dx up to 1280, dy up to -1760) because these ships have been
WALKING since arrival (the walk commit 0x4a89c/0x4a8af moves +0x9e every turn
per ships.md T1). The placement law therefore explains the ARRIVAL position
only; the walk law owns every later position. Both are sim-side writers, which
is the point this iteration needed: the writers are the sim, the painter only
reads.

## W1 VERDICT, RESTATED FOR THE PORT TASK
rec+0x9e/+0xa2/+0xa6 = the AUTHORITATIVE galactic field position (world units,
160 per cell), owned by the sim (placement 0x21f58 tail, walk commit 0x4a89c/
0x4a8af, gizmo negation 0x4cecf/0x4d4d3 family, zeroing 0x49a78/0x48fc3), read
by the painter at 0x1a00f..0x1a026 and 0x1c6a9..0x1c6c3 into scratch and fed to
the camera. W2 (port the system-view ship position to the record triple) is IN
SCOPE and is NOT a small edit: the port's campaign-side ship struct
ShipInTransit (rewrite/src/game/campaign.h:221) is the GAP-ROW-16 boundary and
carries NO position field, while rewrite/src/game/shipsim.h:186 `Ship::pos[3]`
IS the +0x9e analog and already exists inside ShipSim. The port work is to
surface ShipSim positions to ui/sysview.cpp's systemShipObjects so it can drop
the labelled golden-angle scatter (sysview.h:1010 sysShipLayout,
kSysShipRadiusMin/Max/LiftRatio) and project the real triple, with the
arrival-placement law above as the initial condition for ships that spawn
in-system rather than walking in.
