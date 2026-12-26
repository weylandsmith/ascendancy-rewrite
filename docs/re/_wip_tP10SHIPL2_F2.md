## F2 — THE SHIP-CONTEXT PANE IS THE SHIP'S GIZMO LIST, FILTERED BY A CATEGORY
## TAB BYTE [win+0xba] (MEASURED from save 49.sav runtime bytes; instrument
## scripts/tP10SHIPL2_decode.py — the restored image is garbage here, so every
## address below is a runtime-byte decode, NOT an image read).

### THE PANE MODE MACHINE (BatControlWnd fn 0x156d4 = msg handler, class table
### 0x247850 per _wip_tP10SYSROW F5; repaint fn 0x16754 dispatched on [win+0xb9])
TWO bytes drive the pane, and BOTH have exactly-measured writers (raw-byte
write census over the whole code span 0x14bb0..0x82bb0, instrument
scripts/tP10SHIPL2_writers.py — a disasm-filtered census returns NOTHING here
because a linear walk desyncs across this family; the census matches ModR/M
mod=10 disp32 store opcodes then disassembles each hit in isolation):
  [win+0xb9] PANE MODE  (17 writers; the BatControlWnd ones are 156a0=0,
    15842=1, 1584b=4, 158cb=1, 158fe=4, 15b1e=2, 15b48=3, 15b51=1, 15e7e=1,
    15f35=2)
  [win+0xba] ROW FILTER  (exactly FIVE writers, ALL inside fn 0x156d4:
    0x15852 =0, 0x15931 =1, 0x15957 =4, 0x1597d =5, 0x16291 =0)
So the ship pane has FOUR filter states, set by FOUR messages. THE MESSAGE
DISPATCH TREE (fn 0x156d4 0x156ec..0x15735, measured):
  cmp dx,0x327 jb 0x162ac / jbe 0x15998      ; 0x327 -> 0x15998
  cmp dx,0x32b jb 0x16275 / jbe 0x15926      ; 0x32b -> 0x15926 -> ba=1
  cmp dx,0x32d jb 0x1594c / jbe 0x15972      ; 0x32c -> 0x1594c -> ba=4
                                            ; 0x32d -> 0x15972 -> ba=5
  cmp dx,0x1c01 -> 0x15ebf (the row-click arm, tP10SYSROW F4)
  cmp dx,0x1c02 -> 0x1625c
  0x15852 (ba=0) sits on the 0x15820 arm which ALSO sets [win+0xb9] = 1 or 4
  (0x15842/0x1584b) by `test (1<<[DS 0x7458e current race]) & eax` — i.e. a
  RACE-DEPENDENT pane mode, then filter 0.
Each of 0x15926/0x1594c/0x15972 is the SAME shape: `cmp [win+0xba],K; je skip;
[win+0xba]=K; call 0x16754` (the repaint) — so these four messages ARE THE
CATEGORY TABS of the ship-context pane, and TRIGGER->PREDICATE->RESOLVER is
COMPLETE: message -> filter byte -> repaint 0x16754 -> mode-2 arm 0x168c6
rebuilds the row list. NO UNKNOWN TRIGGER for L2.

### THE MODE-2 ARM 0x168c6 = THE SHIP'S SYSTEM ROWS (row list SOURCE)
Gates (PREDICATE): 0x168c6 `cmp byte [esi+0xab],3` (selection kind must be 3 =
SHIP; assert 0x4d8 if not) and 0x168e0 `cmp dword [esi+0xac],0` (a record must
be selected; assert 0x4d9). Then 0x16900 installs painter 0x15218 with pitch
0x54=84 (0x16914 call 0x33458) — the SAME installer/pitch as the other three
arms (F1).
ROW SOURCE (0x16919..0x16a2d): iterate the SELECTED SHIP RECORD's gizmo ring
  entry ptr = [rec+0xab]  (0x1696a `add edi,0xab`; stride 7 — 0x16a00 `add
  edi,7`), count = [rec+0x15a] (0x16a1c), skip cidx == 0xff (0x16a2a).
  (The ring law matches docs/re/pership-spec.md A1/+0xab: 25 slots stride 7,
  {cidx u8 0xFF=empty, ...}.)
INCLUDE LAW (0x16a32..0x16a6d), design record = cidx*0x6a + DS 0x7650c:
  ch = [win+0xba] (the filter byte); al = design[+0x32] (CATEGORY byte)
  0x16a47 cmp al,ch; jne 0x16a58          ; category must EQUAL the filter
  0x16a4b test design[+0x33], 0x80; je INCLUDE (0x16a6e)
  0x16a58 cmp byte [win+0xba],4; jne SKIP ; only filter 4 admits bit-0x80 items
  0x16a61 test design[+0x33],0x80; je SKIP
  => INCLUDE iff (design[+0x32]==filter AND bit 0x80 CLEAR)
             OR (bit 0x80 SET AND filter==4)
  (CORRECTED reading, F5 cross-validation: the category-mismatch `jne 0x16a58`
  jumps INTO the passive-admit branch, not to SKIP — filter 4 admits ALL
  bit-0x80 items REGARDLESS of category. The four tabs then partition all 76
  gizmos exactly once, 10+6+23+37, which is the closure check.)
MEASURED CATEGORY TABLE (scripts/tP10SHIPL2_census.py gizmo, 76 design records
read from save 49.sav RUNTIME RAM at DS 0x7650c, stride 0x6a):
  byte[+0x32] histogram {0:10, 1:6, 2:5, 3:6, 4:5, 5:44}; byte[+0x33] bit 0x80
  is set for ALL of cat 2/3/4 and 7 of the 44 cat-5 items.
  filter 0 -> cat 0 (bit80 clear) = THE TEN WEAPONS: Mass Barrage Gun, Fourier
    Missiles, Quantum Singularity Launcher, Molecular Disassociator,
    Electromagnetic Pulser, Plasmatron, Ueberlaser, Fergnatz Lens,
    Hypersphere Driver, Nanomanipulator
  filter 1 -> cat 1 = THE SIX SHIELDS: Ion Wrap, Concussion Shield, Wave
    Scatterer, Deactotron, Hyperwave Nullifier, Nanoshell
  filter 4 -> cat 4 (all five carry bit 0x80): Proton Shaver, Subatomic Scoop,
    Quark Express, Van Creeg Hypersplicer, Nanotwirler
  filter 5 -> cat 5 with bit 0x80 CLEAR = the 37 SPECIALS (Lane Blocker,
    Recaller, Smart Bomb, Gravity Distorter, Cloaker-class utility items...)
  NOT reachable by any of the four filters: cat 2 (the 5 drives) and cat 3
  (the 6 scanners) — both are bit-0x80 sets with no filter value that admits
  them. HONEST READING: the vendor ship pane shows WEAPONS / SHIELDS / (cat-4
  items) / SPECIALS, and drive+scanner categories are not pane rows. (The
  filter writers are only those five sites, so this is a closed set, not a
  sampling gap.)
ROW MODE WORD (0x32ee0 arg ebx, 0x16968..0x16ab5 — feeds the painter's grey
  legs; the same 0x32ee0 row-mode store tSYS2DETAIL2 F2 measured as
  {data@+0xc7+8i, mode@+0xcb+8i}):
  0x1697d design[+0x33] bit 0x20 CLEAR ->
        if design[+0x42] != 0 AND slot-word [edi+1] == 0 -> mode 2
        else if [rec+0x88] < design[+0x36]              -> mode 3
  0x169b0 design[+0x33] bit 0x80 SET   -> mode = 500 + cidx
  0x169c6 design[+0x32] == 2           -> mode = 600 + cidx
  0x169d9 design[+0x32] == 4           -> mode = 700 + cidx
  0x16aa1 the enemy variant: if [rec+0x54]>>16 != current race [DS 0x7458e]
        mode = 1 else 0 (so an ENEMY ship's rows are mode 1).

## F3 — THE ROW PAINTER fn 0x15218 (what a ship-system row DRAWS), read
## verbatim from runtime bytes 0x15218..0x15424.
ABI (the 0x33058 paint-loop convention, same as painter 0x15428 per
tSYS2DETAIL2 F3): eax = row rect struct (ebp), edx = row entry ptr (esi),
ebx = the row MODE word, ecx = the selected-row flag.
1. SELECTION BAR 0x15250: `if (ecx != 0 && mode == 0)` -> 0x5e940 SOLID FILL
   0x96 of the row rect. So a SELECTED row paints a solid 0x96 bar, and a
   GREY row (mode 2/3) NEVER gets the bar — the same law as 0x15428's F3 item 1.
2. SPRITE 0x1522a: lib = WORD [DS 0x6fd7c] = THE GIZMOS LIB (gizmos.shp — the
   same slot tSHIPYARD-4c cites for the hull-grid ghost), RECORD = BYTE[entry]
   = THE GIZMO CIDX ITSELF (0x152a4 `movsx ebx,[esi]` as the 0x2fed0 recidx
   arg, 0x152dc/0x152f3 re-pushed as the blit record arg). CENTRED by the
   0x2fed0 rect-centre helper (cx=((R-L)-W)/2, cy=((B-T)-H)/2), then blitted
   PLAIN via 0x5caac, or TINTED via 0x5cf96 with tint [DS 0x48c33]+0x700
   pushed through 0x5cf77 WHEN mode==2 or mode==3 (0x152b2/0x152b7).
3. ACTIVE-OUTLINE + NAME TEXT 0x152fe..0x153d0 (CORRECTED reading, second
   pass 0x152fb..0x153d5): 0x152fe gates the whole block on `dword [esi+3] !=
   0` (the ring slot's ACTIVE/charges dword); inside, 0x15313 tests design
   [+0x33] bit 0x20 (TOGGLEABLE) and `je 0x15364` JUMPS OVER ONLY THE OUTLINE:
   0x1535f call 0x2fe04 (edx=1) draws the ROW-RECT OUTLINE in ink 0x13+4*
   T18[race] (0x1532d/0x15337) — THE ACTIVE-SHIELD OUTLINE of help batls
   ("ACTIVE SHIELDS ARE INDICATED BY AN OUTLINE"), drawn iff the slot is
   ACTIVE and the item is TOGGLEABLE. THE NAME THEN DRAWS UNCONDITIONALLY at
   0x15364..0x153d0: string = design record START (0x15367 imul 0x6a +
   0x2b850c — record byte 0 IS the name), clipped to width 0x5b=91 by 0x76c79,
   ink = 0x13 + 4*T18[current race] (0x15395 byte[0x254e18 + 494*race]),
   LEFT-aligned ebx=2 via 0x2fb38.
4. GREY ROW STATUS TEXT 0x153d5: mode==2 -> string-table index 0, mode==3 ->
   index 1, via 0x21a20 (the GLOBAL STRING TABLE — tSYS2DETAIL2 F5 read it
   from save RAM: [0]="(depleted)" [1]="(insufficient power)"), drawn at
   ebx=0xc with INK 0xf (0x15409 `push 0xf` — WHITE ink, NOT the team green;
   the "grayed" look of help batlw is the TINTED SPRITE blit 0x5cf96 with
   block [DS 0x48c33]+0x700, item 2, not the text). So the two grey modes are LABELLED: a
   depleted system reads "(depleted)", an under-powered one "(insufficient
   power)". That CLOSES the tSYS2DETAIL2 F5 "grey row look is a NAMED SEAM"
   for the ship-system rows (the build-slot painter 0x15428 only ever produced
   mode 0/1, so its grey look stays unmeasured; 0x15218's modes 2/3 are the
   ones with string-table labels).
SELECTION STATE: the row-selection flag is the paint-loop's ecx (the 0x33058
loop writes the selected row at 0x3326a per tSYS2DETAIL2 F3) and the row CLICK
is msg 0x1c01 -> 0x15ebf, whose mode-2 arm 0x15fed (tP10SYSROW F4, already
measured) resolves the row record via 0x32fa4 and stores it at [win+0xac].

## F4 — THE SHIP-SELECTION TRIGGER AND THE SYSTEM-ROW CLICK RESOLVER, MEASURED
## (fn 0x156d4 msg 0x1c01, mode-2 arm 0x15fed; runtime bytes 0x15ebf..0x16130).
### TRIGGER (input edge) — the row click sets the PANE MODE
0x15ebf (msg 0x1c01) dispatches on [win+0xb9]-1 through table guest 0x1d4b04
(read at blob index +H, entries minus P0 — the tP10SYSROW F4 bias law):
  mode1->0x15ef9  mode2->0x15fed  mode3->0x16181  mode0->0x15ef9
ARM 0x15ef9 (the OBJECT-LIST mode, b9==1, esi==4):
  0x15f12 call 0x32f34(list=[win+0xb5], edx=row) ; TEST eax bit31 (NOT the
  `jne` invalid-row test the STATUSWND arm uses — here the HIGH BIT SELECTS)
  bit31 SET   -> 0x15f1e [win+0xab]=2 ; 0x15f25 [win+0xb9]=3  (PLANET detail)
  bit31 CLEAR -> 0x15f2e [win+0xab]=3 ; 0x15f35 [win+0xb9]=2  (SHIP detail)
  then 0x15f3c ebx=0x53, edx=0, call 0x16cf0 (the repaint/post helper),
  0x15f4a..0x15f5a 0x32fa4(list,row) -> 0x15f67 [win+0xac] = ROW RECORD,
  0x15f6d..0x15f75 0x56ca4 posts msg 0x53 to [win+0xbb]'s slot id, then
  0x15f84 class-table repaint [win+0xa7]+8.
=> THE SHIP-CONTEXT PANE HAS A MEASURED TRIGGER: clicking a row whose
0x32f34 high bit is CLEAR (a SHIP row) sets kind=3 + mode=2 and stores the row
record. NO "TRIGGER: UNKNOWN" CAVEAT IS NEEDED for L2 — the STATE.md
assignment's fallback clause does not apply.
### THE SYSTEM-ROW CLICK (mode-2 arm 0x15fed) — L6's prerequisite, measured
  0x15fef bx = row index; 0x15fff 0x32f34 validity (jne -> ret -1);
  0x16014 0x32fa4 -> esi = ROW RECORD (the gizmo-ring slot entry ptr);
  0x16019 cl = BYTE[entry] = the gizmo CIDX (0xff asserts 0x39c);
  0x16033 design = cidx*0x6a + DS 0x7650c;
  0x1603e PREDICATE: design[+0x33] bit 0x80 (vendor PASSIVE) SET -> ret -1
            (a PASSIVE system row is NOT selectable — the flag table in
            docs/re/gizmos.md §1 names bit 0x80 PASSIVE; the runtime word
            +0x33 IS that flag VALUE: weapons read 0x0007/0x000f =
            TARGETSHIP|TARGETLANE|TARGETORBIT, shields 0x0020 TOGGLEABLE,
            drives/scanners/generators 0x0080 PASSIVE — census F2 above).
  0x16058 design[+0x33] bit 0x20 (TOGGLEABLE) SET -> call 0x49e78([win+0xac],
            rowrec) then 0x16162 self-relay msg 0x1c01. TOGGLING THE SYSTEM.
  0x16076 ELSE: [win+0xb0]=1 and [win+0xb1]=rowrec — THE SELECTED-SYSTEM STORE.
  0x16083 design[+0x33] bit 0x40 (NOTARGET) CLEAR -> 0x16094..0x1611b builds a
            TARGET-REQUEST BLOCK at [ship+0x62]: byte[+0x62]=1 (armed),
            dword[+0x63]=rowrec, byte[+0x67]=5 (the kind), then copies the
            0x28-byte stack struct (+0x68..). ARMED-AWAITING-TARGET STATE =
            THE L6 ATTACK-ORDER PRECONDITION, measured, not inferred.
  0x1611b clears [win+0xb0]/[win+0xb1] after arming.

## F5 — THE FOUR FILTER TABS ARE THE VENDOR'S OWN RAIL BUTTONS, AND THE
## VENDOR'S OWN HELP TEXT NAMES THEM (windows.txt + help.txt, independent of
## the disassembly). THE INCLUDE LAW'S bit-0x80 BRANCH IS THE PASSIVE FLAG.
THE DISPATCH TREE (fn 0x156d4 0x156ec..0x15735, read instruction-exact) maps
the BatModeWnd child buttons' SENDMESSAGE values (windows.txt, verbatim) onto
the five [win+0xba] writers:
  Pass   807 = 0x327 -> 0x15998          (battle Pass; not a filter)
  Auto   808 = 0x328 -> 0x15a0a          (battle Auto)
  Repeat 809 = 0x329 -> 0x15a8f          (battle Repeat)
  W      810 = 0x32A -> falls through 0x16275 to 0x16286: [win+0xba] = 0
  S      811 = 0x32B -> 0x15926: [win+0xba] = 1
  I      812 = 0x32C -> 0x1594c: [win+0xba] = 4
  Z      813 = 0x32D -> 0x15972: [win+0xba] = 5
  My^Items 804 / Other^Items 805 (< 0x327) -> 0x162ac
  0x1c01 row click -> 0x15ebf ; 0x1c02 -> 0x1625c (re-dispatch on [win+0xb9])
Button RECTS (windows.txt BatModeWnd children, verbatim): W (479,103)-(509,133),
S (518,103)-(548,133), Z (557,103)-(587,133), I (596,103)-(626,133) — the
RAIL ROW-2 BAND y103..133 that tSYS2DETAIL F11 measured as "k19 chrome EXACT
5394/5394, NO faces painted over it" (the two witnesses were PLANET-detail
mode 3, where My^Items/Other^Items occupy the SAME rects and neither set drew;
the W/S/Z/I set belongs to the SHIP-detail pane this task is about).
VENDOR help.txt TEXTS (help batlw / batls / batspec / batelse): W = "Weapons",
S = "Shields", Z = "Special Components", I = "Additional Components".
CROSS-VALIDATION AGAINST THE MEASURED CATEGORY TABLE (F2): filter 0 -> cat 0 =
the ten WEAPONS; filter 1 -> cat 1 = the six SHIELDS; filter 5 -> cat 5 with
bit 0x80 CLEAR = the 37 ACTIVE specials. THE INCLUDE LAW'S SECOND BRANCH
(filter==4 admits bit-0x80 items REGARDLESS of category) IS THE PASSIVE FLAG:
gizmos.md §1's vendor flag table says bit 0x80 = PASSIVE, and the census shows
bit 0x80 set for ALL 5 drives + ALL 6 scanners + ALL 5 generators + 7 cat-5
items (X Ray Megaglasses, Cloaker, Star Lane Drive, Star Lane Hyperdrive,
Gyro-Inductor, Colonizer, Invasion Module) = 23 items = EXACTLY what
"Additional Components" means. So:
  INCLUDE(row) = (!PASSIVE && cat == filter) || (filter == 4 && PASSIVE)
with filter 0/1/4/5 from the W/S/I/Z buttons. The drives and scanners are NOT
omitted from the UI (F2's first reading) — they are the I tab. The four tabs
partition all 76 gizmos exactly once: 10 + 6 + 23 + 37 = 76. NO GIZMO IS
UNREACHABLE, which is the closure check that turns the reading around.

## F6 — THE VENDOR'S OWN HELP TEXT CORROBORATES EVERY LEG (extracted/ascend00/
## help.txt, HELPINDEX names from windows.txt — independent of the disasm).
  help batlw (W, msg 810, filter 0): "Press this button to fill the list with
    weapons that can be used to attack enemy ships or planets in this system.
    Weapons that appear grayed are depleted and cannot be used until the
    following day. TO USE A WEAPON ON AN OBJECT, CLICK ON IT AND THEN CLICK ON
    THE OBJECT IT SHOULD BE USED ON." + newpage: "The line pointing at the
    target you have selected will be WHITE if you are IN RANGE, or DARK if you
    are OUT of range."
  help batls (S, msg 811, filter 1): "shields ... can be TOGGLED ON OR OFF BY
    CLICKING ON THEM. ACTIVE SHIELDS ARE INDICATED BY AN OUTLINE."
  help batspec (Z, msg 813, filter 5): "usable special components. Some
    special components require a target. Others are activated by a single click."
  help batelse (I, msg 812, filter 4): "the PASSIVE items on your ship -- items
    you do not use directly but whose use is implicit."
MAPPINGS THAT THIS CONFIRMS MEASUREMENT ALREADY ESTABLISHED:
  (a) the filter byte partitions the gizmo table by CATEGORY and the I tab is
      the PASSIVE class (bit 0x80 of design word +0x33 = the gizmos.md §1
      PASSIVE flag) — "passive items ... use is implicit";
  (b) the GREY row law (mode 2 = "(depleted)", string-table index 0) is the
      help text's "Weapons that appear grayed are depleted and cannot be used
      until the following day" — the mode-2 predicate design[+0x42] != 0 &&
      slot-word[+1] == 0 reads as (item has a per-day use budget) && (this
      day's charge is 0). Mode 3 = "(insufficient power)" predicate
      [rec+0x88] < design[+0x36] = ship power < the gizmo's POWER column
      (gizmos.md §1: "Power: operating cost"). BOTH GREY MODES NOW HAVE A
      NAMED SEMANTIC FROM A SECOND SOURCE.
  (c) the TOGGLEABLE (bit 0x20) branch at 0x16058 -> 0x49e78 is "shields can be
      toggled on or off by clicking"; the selected-row SOLID 0x96 BAR the
      painter 0x15218 draws when ecx!=0 && mode==0 is "active shields are
      indicated by an outline".
  (d) the 0x16083 NOTARGET(bit 0x40)-clear branch arming [ship+0x62]=1 +
      [ship+0x63]=rowrec + kind 5 is "click on it and then click on the object
      it should be used on" = D48 L6's precondition, MEASURED.
PORT SCOPE DECISION: L2 = the pane (frame k11 + ship header art + the four
filter tabs + the category-filtered row list with the measured row law and the
selection bar) + the SELECTED-WEAPON STATE that L6 consumes. The L6 attack
ORDER itself stays its own row (D48 order), but the state the pane must
expose — selected row + armed-awaiting-target — is ported here because the
painter's selection bar needs it anyway.

## F7 — PAINT ORDER AND THE SHIP-FRAME RECORD (fn 0x16420, runtime bytes
## 0x16420..0x164fa). The detail repaint helper: msg 0x1c01 skips the 0x16754
## list rebuild (0x1642a cmp/jne), then 0x5e940 BLACK-FILL of rect
## (0x1d2=466, 0..0x27f=639) — the WHOLE rail column, then:
##   mode 2 (SHIP): frame record 0xb = k11, body call 0x14bc0 with ebx=0
##     (0x164c3..0x164d6) ; mode 3 (PLANET): frame 0x13 = k19, body 0x14bc0
##     ebx=-1 (0x164d8..0x164e9) — the tSYS2DETAIL planet arm ported already.
##   mode 2 body arg ebx=0 (NOT -1): the ship arm of fn 0x14bc0 draws the
##   SELECTED SHIP's art for [win+0xac] into rect x474.. y7..(7+pitch+8).
##   Row-list rect height = [list+0x8c9] (row pitch 0x54) + 8 (0x164b3).
## BUTTON VISIBILITY: the row-click arm posts msg 0x53 to child slot
## [win+0xbb] via 0x56ca4 (0x15f6d..0x15f75) and calls 0x16cf0(ebx=0x53,
## edx=0) — the child show/hide leg for the tab buttons was NOT decoded this
## session (NAMED SEAM: which of {My^Items,Other^Items} vs {W,S,Z,I} is
## SHOWN per pane mode). windows.txt STATE '1 16' lists BOTH sets as
## BatControlWnd children; the planet-detail witness (tSYS2DETAIL F11) shows
## row-2 bare chrome there, so the tabs show only in the ship pane —
## PORT ASSUMPTION, named as such.
