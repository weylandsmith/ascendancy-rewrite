# tSTARCLICK WIP — D38 item 6: known-system click routing (working notes, streamed)

Assignment: docs/STATE.md NEXT ACTION tSTARCLICK (2026-12-01). User-law D38
item 6: "clicking a known star in the rewrite jumps straight to the PLANET;
original opens the PLANETARY SYSTEM screen." DERIVE the vendor dispatch, then
fix the port's routing. Precondition: playcap byte-exact baseline
10,512,108,087 B / 2026-11-26 00:30:25 => no new sitting, r1_t85g_sitting.py
NOT run.

## F0 — orientation (what the port does TODAY at HEAD; e090de4 has the same sites)
- MAP star click (ui.cpp 1663-1676): hitStarCam -> if selected>=0 pushes
  kScreenSystemView (state 16) UNCONDITIONALLY — no known/unknown test.
- STATUS/PLANETS-LIST row click (ui.cpp ~1036-1067): pushes kScreenPlanet
  (state 17) for ANY row hit, citing planet.txt info12 "click on either the
  planet or the star to go directly to them" — but the port never distinguishes
  WHICH half of the row was clicked.
- SYSTEM-view orbital dot click (ui.cpp ~1728): colonised dot -> kScreenPlanet.
- => The user's symptom (star click -> planet) = the status-row STAR icon leg
  (and possibly the map leg on unknown stars). Derivation below settles both.

## F1 — THE VENDOR MAP-CLICK DISPATCH: fn 0x28e70 (static, work/ascend_restored.bin
## base-0, ~/tools/revenv capstone; t337 S56 §4 named it "star-select", t307/308
## witnessed it LIVE firing on the galaxy-map pip click that ENTERED state 16)
Verbatim disasm 0x28e70..0x28fbd (eax=esi=COSMOS window obj, [eax]=star record):
  0x28e76  eax := [esi+0xbb]; cmp byte [eax+4],0; jne 0x28fb9   ; busy-guard
  0x28e86  cmp DWORD [esi+0x582],0; jne 0x28f33                  ; branch A/B
  --- BRANCH A ([esi+0x582]==0, EMPTY clip list = t307 law):
  0x28e93  edx := [0x7e582]; sar edx,0x10                        ; CURRENT STATE
  0x28e9c  cmp edx,1; jne 0x28ee2        ; ONLY state 1 (galaxy map) falls thru
  0x28ea7  dl := [0x6774]                ; VIEWER mask byte (t192c paired mask:
                                        ; == 1<<[0x7458e] player race in 20/20
                                        ; saves, ships.md 1106; spectator=0xff)
  0x28ead  bl := [[eax]+0x17]            ; the STAR RECORD's +0x17 KNOWN mask
  0x28eb0  test ebx,edx; je 0x28fb9      ; NOT KNOWN TO VIEWER -> RET, NOTHING
  0x28eb8  ecx=1  ebx=0x10               ; RING-A code 1, PARAM = STATE 16
  0x28ec2  [0x43504] := [[eax]]          ; selected-star datum (t308 witnessed)
  0x28ec7  eax=0x7a35c (core); [esi+0xbb] := 0
  0x28ed8  call 0x56ad4                   ; RING-A POST -> SET-STATE 16 (SYSTEM)
  => MAP STAR CLICK IN STATE 1: KNOWN-star mask test, then SYSTEM SCREEN (16).
     UNKNOWN star: silent no-op. THE D38-6 MAP LAW.
  --- state==13 (0x28ee2): NEG-screen branch (find-by-name 0xfd8/0xfe2, 0x36cac)
     — NOT our row.  --- other states: RET.
  --- BRANCH B ([esi+0x582]!=0, 0x28f33..): mask test on record +0x16, walks a
     clip list [esi+0x42] (count = high word), repaint via 0x28fc0/0x284bc +
     vtable invalidate. NO state switch — list-select repaint, not a screen op.

## F2 — THE STATUS/PLANETS-SCREEN ROW DISPATCH: fn 0x51cc7 (message handler;
## window name strings in the arms are payload data 0x82bb0+X law, t308):
Dispatch head 0x51cc7: msg dx: <2 -> 0x5206f (dx==1 -> 0x51d29 arm builds the
STATSHIPLST window (strings 0x856c6 'STATSHIPLST' 0x856d2 status.cpp); dx==2 ->
0x51f0c; dx==0x1c01 -> 0x51f3b; else generic 0x51d00). The ROW-CLICK arm
0x51f52 reads the clicked row item's KIND BYTE [obj+0x58], `dec al; cmp al,4;
ja ret; jmp dword cs:[eax*4+0x3d100]` — a 5-way jump table on kind-1:
  kind 1 -> 0x51f5d: 0x56d1c 'SHIPDESSCREEN' (0x8571b) then ring-A post CODE 8
  kind 2 -> 0x51fb5: DAT_43508 := [obj+0x59]; RING-A POST STATE 0x11=17 (PLANET)
  kind 3 -> 0x51ff6: DAT_43504 := [obj+0x59]; RING-A POST STATE 0x10=16 (SYSTEM)
  kind 4 -> 0x52037: RING-A POST CODE 3 (state 3)
  kind>5 -> ret.
=> THE PLANETS-SCREEN LAW (help planet.txt info12 "click on either the planet or
the star to go directly to them" — planet.txt ln 288-292 verbatim): the row is
KIND-TYPED; a PLANET row opens 17, a STAR row opens 16. The status screen row
list can hold ship rows (kind 1 -> ship design screen) too — the STATUS screen
is the SHIPS/PLANETS/... summary (STATSHIPLST window). [inferred] kind 4 = the
fleet/transport row (state 3). The jump-table cs:0x3d100 bytes are NOT readable
in the restored image (cs-override table, offset unknown) — arm ORDER is
[inferred] from block order + the kind-5 default; the kind->state PAIRINGS are
[verified] from the immediate ring posts inside each arm (0x51fbd ebx=0x11,
0x51ffe ebx=0x10, 0x52041 code 3, 0x51f81 ebx=8).
NOTE: the state-17 arm posts DAT_43508 (the t308 "order destination" datum) and
the state-16 arm posts DAT_43504 (the t308 SELECTED-STAR datum) — same pair of
datums the map-click writer uses for 43504.

## F3 — OTHER STATE-16 POSTERS (t337 §4 list, disasm-confirmed this iteration):
0x28ed8 (map star-select, above), 0x51ad1 (fn 0x51674 caller chain — a
different window's row select: computes edx = [eax+0xa] high word *28*32 +
0x13bc5 = a TABLE ENTRY address, posts it as DAT_43504 + state 16 — a
star-TABLE row, not a pixel click), 0x5200f (status row kind-3, above),
0x36b0b (fn 0x36a90 — not yet dissected; t337 lists it).
The map-pip route is the ONLY one gated on the KNOWN mask; the others post
unconditionally because the row/item only EXISTS in a list the player can see.

## F4 — PORT GAPS vs THE LAW (to fix this iteration):
G1 MAP LEG: port opens state 16 for ANY star hit (ui.cpp 1667-1676). Vendor
   requires KNOWN (record+0x17 & viewer mask). Port analog: the port's
   visibility layer (campaign.h OQ-026 contacted_/laneVisibleTo). A star the
   player has never seen (no contact, no colony, no lane visibility) must NOT
   open the system view.
G2 STATUS-ROW LEG: port pushes state 17 for every row click. Vendor: PLANET
   item -> 17, STAR item -> 16. The port's status rows ARE drawn with BOTH a
   sun sprite (t427 suns.shp row sun, selector=star type) and a planet sphere
   (t402 planets.shp) — the hit-map (statusHitFor) must split the row into the
   sun rect and the planet rect: sun -> system view (state 16), planet ->
   planet view (state 17). Rect geometry: t417b measured row pitch 141, rows
   top 57; sun/planet art rects need measuring from the row painter
   (statuslist.cpp) — derive from the DRAW code, not guessed.
G3 The orbital-dot leg (state 16 -> 17 on colonised dot) already matches
   planet.txt info00/info01 ("entering the System Display, then selecting the
   planet by clicking on it"; "Once the planet is selected, clicking on it
   again will take us to the Planetary Display"). NOTE info01 nuance: first
   click SELECTS, click AGAIN opens the planet — the port opens on the first
   colonised-dot click. NAMED SEAM, not in D38-6 scope.

## F5 — THE STATUS-SCREEN CLICK DISPATCH IS fn 0x51cc7 (STATUSWND handler;
## dx==1 arm 0x51d29 builds "STATSHIPLST" window 0x856c6 — the status screen's
## list; the click arm 0x51f3b reads the clicked ROW ITEM via 0x32fa4
## ([win+idx*8+0xc7] slot list) then dispatches (0x52059):
##   al := [item+0x58] (kind byte); dec al; cmp al,4; ja RET (inert);
##   jmp cs:[(kind-1)*4 + 0x3d100] — the jump table is the 5 dwords stored
##   INLINE before the handler prologue at file 0x51cb0..0x51cc0 (CS-relative
##   table; values verified by byte scan, NOT guessed):
##     kind 1,2,3 -> 0x51fb5: DAT_43508 := [item+0x59]; RING-A POST STATE 17
##                   (PLANET screen)   [verified immediates ebx=0x11]
##     kind 4     -> 0x51ff6: DAT_43504 := [item+0+59]; RING-A POST STATE 16
##                   (SYSTEM screen)   [verified ebx=0x10]
##     kind 5     -> 0x52037: RING-A POST STATE 3 (3CFGNEW/NEWGAMEWND state)
##   and the ecx==5 arm 0x51f5d: fetch "SHIPDESSCREEN" (string 0x8571b) then
##   ring-A POST CODE 8 (ship design screen) — the SHIP-row sub-part.
## => VENDOR LAW (status/planets screen): the clicked sub-item's KIND decides:
##    STAR item -> SYSTEM SCREEN 16; PLANET item -> PLANET SCREEN 17. This is
##    help planet.txt info12 ln 288-292 "the ability to click on either the
##    planet or the star to go directly to them" MECHANIZED. DAT_43504 = the
##    selected-STAR datum (t308 law) set on the kind-4 arm; DAT_43508 the
##    order/planet datum (t308) set on the planet arms.
## [inferred] kind 1/2/3 = planet size classes (all -> 17); kind 4 = the sun
## icon; kind 5 = other row -> state 3. Row-item RECTS (the vendor hit-test
## fn 0x56890 item rects) are runtime-built; the exact sun-vs-planet hit split
## is NOT in static bytes I could read — the port split uses the MEASURED art
## rects (t427 sun 130x126 at (80,rowTop+64); t402 planet ladder at
## (215,rowTop+53)) — NAMED SEAM.

## F6 — PORT-SIDE LAW ANALS ALREADY EXIST (campaign.h OQ-026 layer,
## ships.md S23 L9 law text quoted IN the header): "stars are ALWAYS listed,
## but star-click FUN_00028e70 gates select on star+0x17 & mask" —
## Campaign::starSelectableBy(star, viewer) IS the +0x17 analog. THE UI NEVER
## CALLS IT ON THE MAP CLICK. Two gaps to fix (F4 G1/G2):
##  G1 map click: wrap the kScreenSystemView push in starSelectableBy(sel,
##     kPlayer); unknown star = silent no-op (vendor je 0x28fb9 returns with
##     NO sound, NO state change — t404 silent-map-click law already holds).
##  G2 status row: split the row hit — SUN rect (measured art bounds) pushes
##     kScreenSystemView (sets `selected` too — the system view draws orbits
##     from `selected`), planet rect keeps kScreenPlanet.

## F7 — THE KIND TABLE LOCATED + KIND->STATE MAPPING (VERIFIED BYTE READ).
The jmp-table operand cs:0x3d100 is a RELOCATED data-segment address (the
restored-image file offset 0x3d100 holds code — the t308 self-relocation
law); the TABLE ITSELF is the 5 inline dwords immediately before the
handler prologue, found by byte-scan for the arm addresses (file
0x51cb0..0x51cc4):
    [0]=0x51fb5  [1]=0x51fb5  [2]=0x51fb5  [3]=0x51ff6  [4]=0x52037
Index = kind-1 (0x5205c `dec al`), kinds 1..5 valid (`cmp al,4 / ja ret`).
=> KIND LAW (fn 0x51cc7 STATUS-list click, msg 0x1c01 arm 0x51f3b; the row
   ITEM pointer comes from fn 0x32fa4 = [win+idx*8+0xc7] slot list):
   kind 1,2,3  -> 0x51fb5: DAT_43508 := [item+0x59]; RING-A STATE 17 (PLANET)
   kind 4      -> 0x51ff6: DAT_43504 := [item+0x59]; RING-A STATE 16 (SYSTEM)
   kind 5      -> 0x52037: RING-A STATE 3
   plus the separate msg-param ecx==5 arm 0x51f5d: resolves "SHIPDESSCREEN"
   (payload string 0x8571b) then RING-A CODE 8 (ship design).
KIND-4 == THE STAR/SUN ITEM — PROOF: it stores DAT_43504, the SAME
selected-STAR datum fn 0x28e70 stores on the MAP star click (t308 witnessed
Icarus->Vega delta in DAT_43504), then posts the SAME state 16. Kinds 1-3
store DAT_43508 (t308's order-destination/planet datum) -> planet screen.
help planet.txt info12 ln 288-292 is the TEXT of this law: "the ability to
click on either the planet or the star to go directly to them."
Sub-rect geometry: the vendor hit-test (fn 0x56890) uses RUNTIME item rects
([win+0x67]/count+0x69) — not statically readable; port splits the row at the
MEASURED art bboxes (tA1/t427: sun drawn bbox x16..145 y row+2..row+127;
planet sphere art starts x~174) and routes ONLY the measured sun bbox to the
SYSTEM screen; everything else in the row keeps the planet route (strict:
new routing requires positive evidence of the sub-rect).

## F8 — THE MAP-CLICK KNOWN GATE (fn 0x28e70, re-verified this iteration):
0x28e9c state==1 gate, 0x28ea7..0x28eb2 `dl:=[0x6774] (viewer mask byte,
== 1<<player-race in 20/20 saves, ships.md L1106); bl:=[[clip]+0x17]; test;
je 0x28fb9` — UNKNOWN star: SILENT NO-OP (no DAT_43504 store, no ring post,
no sound). Port gap G1: ui.cpp pushes kScreenSystemView for ANY hitStarCam
hit. Port analog EXISTS: Campaign::starSelectableBy (campaign.cpp:562, the
+0x17 mask model; grant sources modelled: seedVisibility owner-stars +
KnowHomeWorlds, colonisation 1826-27, shareStarVision on contact/alliance —
the t284 corpus replay validated this mask model 295/409 EXACT vs vendor
CONTROLLED counts, all misses pre-first-turn). [star+0x17] WRITE sites
(0x88 stores only): 0x22051/0x22058, 0x224ff, 0x22f0e/0x22f15, 0x22f31/37
(scenario-init seeder FUN_00022ce4 chain, tHANS-1 S3), 0x231f9/0x23205,
0x2430d, 0x27f37, 0x28d79, 0x298fb, 0x29a02, 0x29b02, 0x29dcc, 0x2b075,
0x4466f, 0x460eb, 0x46482, 0x46496, 0x51024 — full grant-source census is a
NAMED SEAM for a later iteration; the model already reproduces the vendor
mask in replay.

## F9 — PORT DEFECT CONFIRMED (the D38-6 symptom's actual code path):
At e090de4 (the PLAYTEST-5 build, git show fa18af23 ui.cpp 1614-1625) the MAP
click already pushes kScreenSystemView. The user's "star click goes to the
planet" therefore comes from the PLANETS/STATUS row click (ui.cpp ~1032-1067:
the WHOLE row pushes kScreenPlanet) — exactly the vendor kind-4 arm the port
never implemented. FIX = F7 split on the row + F8 gate on the map.

## F10 — SHIP DECISION (this iteration) + honest seams.
SHIP (the D38-6 defect proper): the STATUS-row click splits SUN vs PLANET.
Hit-map law: the vendor per-item hit rects are RUNTIME-built (fn 0x56890
reads [win+0x67] item rects — not statically readable; full item-rect law is
tSYSSCR-1 scope). The port splits at the MEASURED sun-art bbox (t427 F5/F6:
row-0 warm-pixel bbox x16..145, y rowTop+2..rowTop+127 — kStatusSunCx=80
centre, k1 bbox 130x127): inside -> kind-4 leg (system view 16 + DAT_43504
analog `selected` := row's star, print "ui status sun ... system view (state
16)"); everything else in the row keeps the PLANET route (the pre-D38-6
behaviour — text/pip-zone items are NOT measured, so no new routing there:
strict rule, new routing requires positive evidence of the sub-rect).
The map-click leg ALREADY matches the vendor for KNOWN stars (t410 law,
e090de4 ui.cpp pushes kScreenSystemView unconditionally).

NAMED SEAM 1 (tSTARVIS, follow-up): the vendor map click ADDITIONALLY gates
on KNOWN (star+0x17 & viewer mask; je 0x28fb9 silent no-op — F8). The port's
starSelVis_ model (campaign.cpp:562) has NO exploration-discovery grant —
grants are owner-seed + KnowHomeWorlds + colonisation + shareStarVision only
(shipsim visibility bookkeeping is a documented non-goal, shipsim.cpp:873).
Gating the click on starSelVis_ NOW would lock the player out of stars the
vendor opens after scout discovery — a BIGGER deviation than today's. The
+0x17 GRANT-SITE census is banked (F8 list: 0x231f9, 0x2430d, 0x27f37,
0x28d79, 0x298fb/0x29a02/0x29b02/0x29dcc, 0x2b075, 0x4466f, 0x460eb,
0x46482/0x46496, 0x51024 — the 0x46xxx pair sits next to the research
completion fn 0x46aec, the astronomy-reveals-stars hypothesis) — derive the
grant model FIRST, then gate. NOT shipped this iteration.
NAMED SEAM 2 (tSYSSCR-1 input): the vendor row-item kind table 1..5 with
kind 5 -> RING-A STATE 3 (0x52037) and the separate msg-ecx==5 arm ->
SHIPDESSCREEN + RING-A CODE 8 (0x51f5d) — the STATUS list carries SHIP rows
too (STATSHIPLST window name, string 0x856c6, loaded by the same handler
arm 0x51d29). The port's status list is PLANETS-tab only (t249 membership
law); the ship-row kinds are out of scope until the Ships tab exists.
NAMED SEAM 3 (tSYSSCR-1 input): planet.txt info01 "Once the planet is
SELECTED, clicking it AGAIN will take us to the Planetary Display" — the
vendor system-view dot click SELECTS first, opens on the second click; the
port opens on the first colonised-dot click (t410 shipped law). Leave for
tSYSSCR-1 (the whole-screen phase the user queued as D38 item 7).

## F11 — SHIPPED + WITNESSED (this iteration).
CODE: ui.cpp status-row branch splits on statusSunHit(p, rowTop) BEFORE the
t406 planet route — sun bbox -> selected=key.star + push kScreenSystemView
(state 16) + print "ui status sun <star> -> system view (state 16)"; every
other row point keeps the t406 planet route verbatim. statuslist.h gains
kStatusSunX0/X1/Y0/Y1 + statusSunHit (the measured bbox, law-cited).
TESTS: test_starclick_tstarclick.cpp x3 (bbox law incl. row-1 translation +
planet-centre exclusion + the t405/t427 witness clicks stay planet-side;
hit-map precedence intact; ui.cpp wiring pins). Suite 699/0 (3 new).
WITNESS scripts/tSTARCLICK_witness.sh VERDICT PASS (live app, seed 5):
  "ui status sun Amoroso -> system view (state 16)" then Escape pops to the
  status screen ("ui screen System Display -> Planets (esc)"), then the
  planet-zone click at (300,100) still prints
  "ui status select Amoroso I -> planet view (state 17)"; zero laser01.
WITNESS FIX (pre-existing rot, NOT caused by this change): t405_statusnav
was RED at HEAD (baseline run /tmp/t405_base VERDICT FAIL identical to the
post-change run before the fix) — since t406 the row click OPENS state 17,
so the script's arrow probes after the row click landed on the planet
screen; the script never Escaped back. Fixed: Escape after the row click;
now VERDICT PASS (9/9 checks, trough-inert count exact 4).
CROSS-CHECK t427_statusrow (re-run PASS): its measured sun warm-pixel bbox
x16..145 and planet-art band x150..245 bracket the split boundary — the sun
hit-rect ends at 145, the planet art starts at 150, no overlap, and the
witness's own row click (300,100) stays planet-side by construction.

## F12 — LEDGER + FOLLOW-UPS.
D38 item 6 CLOSED at cited law (dispatch table read + witness). Follow-ups
banked (NOT started): tSTARVIS (the map-click +0x17 KNOWN gate needs the
grant-site census first — F8/NAMED SEAM 1; gating on starSelVis_ today would
be a bigger deviation than shipping nothing, since the port has no
scout-discovery grant); tSYSSCR-1 (D38 item 7, the full system-screen phase)
inherits F7's kind table, the SHIPDESSCREEN arm (0x51f5d -> RING-A code 8),
kind-5 STATE 3, and the info01 select-then-open dot law (F10 seam 3).
