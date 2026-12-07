# tPLN2-5 — D43 planet item 5: picking SHIP in the planet build list

Task: user defect "choosing Ship from the planet build list must open the
SHIPBUILDER screen". RE the vendor ship-pick path, then port.
Baseline: suite 808/0 (tPLN2-4 landing). Disasm source: work/r331_disasm.txt
and scripts/t442_disasm.py (capstone, work/ascend_restored.bin, imagebase 0).
Ghidra IS up (8089) but its decompiler TRUNCATES these functions
("bad instruction data" — the flat binary has no function boundaries), so
flat disasm is the source of truth this task.

## T1 — the build-list ROW-PICK handler leg 0x3b3b6 (FULL read)

work/r331_disasm.txt 46560.. (0x3b3b6..0x3b50c). Widget fields:
+0xae armed cell (WORD), +0xab pending item (BYTE), +0xb0 ship-arm cell
(WORD), +0xb2 picked list row (BYTE).

    0x3b3b6  al = BYTE[w+0xb2]            ; picked item
    0x3b3c1  bx = WORD[w+0xae]            ; armed cell
    0x3b3c8  BYTE[w+0xab] = al
    0x3b3ce  cmp bx,0xffff
    0x3b3d4  jne 0x3b425                  ; CELL-ARMED leg (banked tPLN2-1)
    ---- NO-CELL LEG ----
    0x3b3d6  cmp al,0xff -> je 0x3b4ab    ; nothing picked -> done
    0x3b3e9  ax = WORD[item*0x28 + 0x73e46]  ; PLANITEM FLAGS u16 (table base
                                          ; 0x73e40, stride 0x28, FLAGS@+6 —
                                          ; same table as 0x389d6's
                                          ; DWORD[item*0x28+0x73e40]>>0x18 ==
                                          ; MPOP, the OQ-024 law)
    0x3b3f5  and al,0x2                   ; FLAGS BIT1
    0x3b3fc  je  0x3b4ab                  ; bit1 CLEAR -> pick does NOTHING
    0x3b402  ecx=2 edx=0xffff eax=ds:0x43508 (planet rec)
    0x3b411  call 0x38840                 ; *** cmd 2, CELL = 0xffff ***
    0x3b419  BYTE[w+0xab] = 0xff
    ---- CELL-ARMED leg (0x3b425, banked) ----
    checker 0x3830c(planet,item,cell) must return -1 (fail) to fall through;
    0x3b44a item==0x17 -> WORD[w+0xb0] = WORD[w+0xae]; 0x3b482 cmd 2 with cell.
    0x3b4ab tail: 0x56ca4(0x7a35c, [w+0x41], 2, 0) = close popup; then if
    WORD[w+0xb0] >= 0 -> vtable[+8](w, 0x34) else vtable[+0xc](w, 0).

CONCLUSION T1: the vendor's no-cell pick is NOT an explicit "open shipbuilder"
instruction here — it is 0x38840(cmd=2, cell=0xffff), gated SOLELY on
PLANITEM FLAGS bit1 (NOT on item==23).

## T2 — 0x38840 cmd dispatch (eax=planet, edx=cell, bl=item, ecx=cmd)

    0x38857 cell==0xffff -> REQUIRES FLAGS bit1 AND cmd==2, else exit 0x38b92
    0x3888b edi = [esi+0x10] (+cell*4 unless cell==0xffff)  ; slot array
    0x388ba cmd<1 -> 0x38b8a ; cmd==1 -> 0x389be (CANCEL leg);
            cmd 2|3 -> 0x38a38 ; cmd>=4 -> tail 0x38ba4
    cmd==2 (0x38a3a):
      0x38a5a FLAGS bit1 SET -> jne 0x38a9f  (SKIPS checker 0x3830c entirely)
      else checker must pass; WORD[edi+2]&1 (slot busy) -> refuse unless
            item==0x23 Automation (0x38a81) and WORD[edi+2]&2==0
    0x38a9f  dx = WORD[esi+0x52]            ; planet pending-build cell
             if dx < 0xffff:
               if BYTE[[esi+0x10]+dx*4+1] == 0x17:      ; pending is a Ship
                   eax = 0x396cc(planet, dx)             ; cell -> ship record
                   call 0x49d2c(eax)                     ; *** SHIP-WINDOW OPEN
                                             (see T4) — fires on the REPLACED
                                             ship, not the new order
             WORD[esi+0x52] = 0xffff
             FLAGS bit1 clear AND item != 0x23 -> BYTE[edi+1] = item (stamp)
             (bit1 items NEVER stamp a slot byte)
    0x38b1e  BYTE[esi+0x54] = item
             FLAGS bit2 (0x4) -> 0x39b6c cost probe; if nonzero:
               BYTE[edi+3]=0 ; WORD[edi+2] |= cost<<8
    tail     call 0x38ba4 (OQ-024 governor activator); return -1.

## T3 — popup message dispatch 0x3d2fe (planet popup), msg map

entry 0x3d314: cl = 0xff ; if WORD[w+0xab] != 0xffff:
   cl = BYTE[[ds:0x43508+0x10] + w+0xab*4 + 1]   ; the CELL's item byte
dispatch on dx (msg):
   0x33(51) -> 0x3daae  close popup (0x56ca4, ecx=0xa)
   0x34(52) -> 0x3d828  close popup (ecx=0xc)
   0x35(53) -> 0x3d84c  *** if cl==0x17: eax=0x396cc(planet, WORD[w+0xab]);
                          call 0x49d2c(eax)  -> opens the SHIP window for the
                          cell's existing ship; then 0x38840(cmd=1, cell,
                          item=0xff) = CANCEL, then close popup (ecx=0xa)
   0x37(55) -> 0x3d8b0  0x396cc + 0x39894(ecx=0xa) + close  <- cancel leg
   0x38(56) -> 0x3d8f9  close + send msg 0x34 with WORD[w+0xab]
   0x39(57) -> 0x3d93d  0x3a174(planet, cell, out) -> string 0x1fba/0x1fc5/
                          0x1fd3 + name -> 0x76c79 format (describe leg)
   0x3a(58) -> 0x3da8e  0x38840(cmd=2, cell=WORD[w+0xab], item=0x23) =
                          AUTOMATE (the tPLN2-1 automates follow-up seam)
   msg 1    -> 0x3d397  sets w+0x39/w+0x35 = -1; DAT_00074528==3 ->
                          cl==0xff -> 0x3d550 ; cl==0x17 -> 0x3d3c5 (reads the
                          cell's WORD+2 bit0)
   msg 5    -> 0x3d800 ; msg 6 -> 0x3d7e0 ; msg 7 -> 0x3d7b5 (vtable +0xc/+0x10)
   msg 2    -> 0x3d747  0x314e8 + resets 0x39/0x35 + 0x56730/0x56434 close
   msg 50   -> 0x3d80b  sets DAT_00074528 = ebx (popup mode)

## T4 — 0x49d2c = the SHIP WINDOW opener (NOT the builder)

0x49d2c(eax = ship record): if BYTE[obj+0x58]==0 -> FUN_0002a438 (assert);
switch BYTE[obj+0x58]: case 1/4 -> jumptable 0x35168:
  case@0x49d67: esi = [obj+0x59]; assert WORD[esi+0x52] < WORD[esi+0x1a];
    0x396cc(esi, WORD[esi+0x52]) must == obj;
    [obj+0x58]=4; [obj+0x59] = 0x13bc5 + (race>>0x10)*0x60;
    call 0x220a8(obj, obj)   ; 0x220a8 scans a 32768-entry window list for a
                              ; window whose WORD+0x56 == this obj's WORD+0x56
                              ; (find-or-open a ship window)
  case@0x49ded: 0x39894 then 0x220a8
  default: 0x249b4(0x12e10, obj)
Callers: 0x1bf49, 0x21f0e, 0x38abe (0x38840 replace-pending), 0x3c9e9 (the
tPLN2-3 orbital ship draw), 0x3d867 (popup msg 0x35), 0x3e721, 0x4b8a6,
0x4c198, 0x4c4ac, 0x4c568, 0x4d210.

## T5 OPEN — what opens when Ship is picked with NO cell armed?

T1 says 0x38840(cmd2, cell=0xffff) is the ONLY effect of the vendor's
no-cell pick, and T2 shows that path never calls a window opener for the
NEW item (only for a REPLACED pending ship at 0x38a9f). Two live hypotheses:
  (H1) the SHIPBUILDER/design screen opens from 0x38ba4 (the cmd tail) when
       BYTE[esi+0x54] (pending item) == 0x17 — NOT yet read.
  (H2) the vendor never opens a builder from the planet list; the user's
       memory is the SHIPDES window opened from the ship list / F2-style
       screen, and the vendor behaviour to port is "pick Ship with no cell
       armed arms nothing and does nothing" — i.e. the port must instead make
       the pick land on the ring slot / open the design screen per the
       vendor's REAL path.
MUST RESOLVE before porting: read 0x38ba4 for a ship-window/design call, and
read 0x220a8's open path + the SHIPDESSCREEN window name (windows.txt:867
NAME SHIPDESSCREEN, SHAPEFILE DATA\8SHIPDES.SHP, PARENT chain at 883-1001).

## T6 FLAGS census — PENDING (measured from saves, not the file)
planitem.txt FLAG field per record (file text, ambiguous token count for
items 31-34 — MUST be measured from the runtime table): bit1 set for
FLAG in {2,3,255,...}, clear for FLAG in {0}. Items with FLAG=0 per the file
text: Colony Base(5), Automation(35), Terraforming(36), Xeno(38).

## T6 THE CHAIN IS CLOSED — the vendor DOES open SHIPDESSCREEN after a Ship
## order from the build list, ONE HOP LATER via window message 52.

PLANET WINDOW MESSAGE HANDLER fn 0x3aa08 (windows.txt PLANETALLOC family;
windows.txt:1604 PLBUILD TYPE 0 PARENT PLANETALLOC SENDMESSAGE 51 param1=1):
  dispatch 0x3aa4c on msg dx: <7 -> 0x3b8f0 sub-dispatch (msg1 0x3aaea open,
  msg3/4 0x3af0c, msg5 0x3aabf clear-pending, msg6 0x3b906 close);
  7 -> 0x3abb2; 8 -> 0x3ac02; 50 -> 0x3b540; 51 -> 0x3b6f3 (BUILD-LIST OPEN:
  param1==1 -> w+0xae := 0xffff (no cell armed) at 0x3b70d, then list fill
  loop 0..0x26 skip item 5 gated on checker 0x3830c(planet,item,w+0xae));
  52 -> 0x3b80d SHIPDESSCREEN OPEN; 0x1c01 -> 0x3b3b6 (LIST ROW PICK);
  0x1c02 -> 0x3b50e (row highlight: w+0xb2 = row, sends msg 5).

MSG-52 HANDLER 0x3b80d (THE SHIPBUILDER OPEN — windows.txt:867 NAME
SHIPDESSCREEN; string pool 0x84aa8 imm 0x1ef8 xref 0x3b879, planwin.cpp):
    p2 ([ebp-0x1c]) == 0 -> race rec = 0x12e16 + specnum(planet+0x57)*40 ->
      0x40de0; then 0x39760(planet, 0, raceobj) = GET/CREATE the ship record
      for the cell; p2 != 0 -> widget field w+0xb0 := w+0xab (no create);
    0x56d1c(0x7a35c, "SHIPDESSCREEN", 0) find/open window (0x3b878);
    0x396cc(planet, cell=p1 [ebp-0x14], 0) -> ship record (tPLN2-3 law);
    0x4da1c(window, ship) BIND; 0x56ad4(1, 8, 1) SHOW.

ROW-PICK TAIL 0x3b4ab..0x3b4d5 IS THE TRIGGER: after ANY row pick the popup
closes, then `if WORD[w+0xb0] != 0xffff -> vtable+8(w, msg=0x34, p1=w+0xb0)`
= SEND MSG 52 WITH THE SHIP-ARM CELL -> the handler above opens SHIPDESSCREEN
bound to the ship at that cell. w+0xb0 is set ONLY by the two item==0x17 legs:
  (a) msg-0x1c01 list pick, CELL ARMED: 0x3b447 checker 0x3830c must return -1
      (BUILDABLE; 0 = veto — the list-fill at 0x3b786 tests `test eax,eax; je
      skip`, so -1 = available) then 0x3b44a item==0x17 -> w+0xb0 := armed
      cell; 0x3b482 0x38840(cmd2, item, cell); tail -> MSG 52 -> BUILDER OPENS.
  (b) msg-4 cell-click leg 0x3b2f0: dh==0x17 && cell byte EMPTY (0xff) ->
      w+0xb0 := w+0xae, then 0x38840(cmd2), then the SAME tail -> BUILDER.
  For every other item w+0xb0 stays 0xffff -> tail sends nothing -> no builder.

## T7 NO-CELL PICK (w+0xae == 0xffff) IS GATED ON PLANITEM FLAGS BIT1 — NOT on
## item == 23, and it does NOT open the builder.
0x3b3d6: flags = WORD[item*0x28 + 0x73e46]; `and al,2`; CLEAR -> the pick does
NOTHING (popup closes, no order). SET -> 0x38840(cmd2, item, cell=0xffff).
0x38840 cell==0xffff guard 0x38857 RE-REQUIRES flags bit1 && cmd==2.
FLAGS bit1 census from extracted/ascend00/planitem.txt FLAG column (loader
0x37fc0 stores it verbatim at record+6, OQ-014 byte-exact): bit1 CLEAR for
items 5 Colony Base, 31-34 specials (FLAG=5), 35 Automation, 36 Terraforming,
38 Xeno Dig (FLAG=0); SET for everything else incl. Ship (FLAG=255) — i.e.
bit1 = "orderable without an armed cell" and bit1 items NEVER stamp the cell
item byte (0x38ae6 guard `bit1 clear AND item != 0x23`).
Inside 0x38840 for cmd2 + bit1: checker SKIPPED (0x38a5a jne 0x38a9f);
0x38a9f opens 0x49d2c (ship STATUS window, NOT the designer) only if the
planet's PENDING cell WORD[rec+0x52] already holds item 0x17; WORD[rec+0x52]
:= 0xffff (ship order queued WITHOUT a cell); BYTE[rec+0x54] := item; flags
bit2 (0x4) -> cost/ship-index probe 0x39b6c, and when it returns nonzero
WORD[slot+2] |= returned<<8 (the cell word+2 ship-index high byte, tPLN2-3
law) + BYTE[slot+3] = 0 (progress).
CONCLUSION: the user's remembered behaviour = leg (a)/(b). THE PORT MUST, after
placing a Ship order from the build list on an armed cell, OPEN THE SHIP
DESIGNER for the ship at that cell (vendor msg 52 == 0x3b80d semantics).

## T8 THE FULL VENDOR LAW (CLOSED, this iteration) — msg-52 IS the shipbuilder

PLANET WINDOW HANDLER fn 0x3aa08 msg map (dx = message): 51 -> 0x3b6f3 build
list open (param1==1 -> w+0xae := 0xffff at 0x3b70d; fill loop 0..0x26 skip 5,
checker 0x3830c, `test eax,eax; je skip` => CHECKER -1 = AVAILABLE, 0 = veto);
52 -> 0x3b80d SHIPDESSCREEN OPEN; 0x1c01 -> 0x3b3b6 row pick; 0x1c02 -> 0x3b50e
row highlight; 4 -> 0x3b614/0x3b2f0 cell-click leg.

ROW-PICK TAIL 0x3b4ab IS THE ONLY TRIGGER: after closing the popup,
`if WORD[w+0xb0] != 0xffff -> [vtable+8](w, msg 0x34, p1 = w+0xb0)`, else
`[vtable+0xc](w,0)`. w+0xb0 (the SHIP-ARM CELL) is written by EXACTLY TWO
sites in this window (0x3b324 and 0x3b453) plus 0x3b871 (msg-52 p2!=0):
  (a) 0x3b44a list pick, ARMED cell, checker 0x3830c == -1 (available),
      item == 0x17 -> w+0xb0 := w+0xae; then 0x38840(cmd2,item,cell);
      then tail -> MSG 52 -> BUILDER OPENS for that cell.
  (b) 0x3b2f0 msg-4 cell click: dh == 0x17 AND cell byte == 0xff (EMPTY cell)
      -> w+0xb0 := w+0xae; 0x38840(cmd2); same tail -> BUILDER OPENS.
  Every other item leaves w+0xb0 == 0xffff -> NO builder, popup only.
  NO-CELL pick (w+0xae == 0xffff, 0x3b3d6): FLAGS bit1 gate -> 0x38840(cmd2,
  item, 0xffff) order only; w+0xb0 untouched -> THE VENDOR DOES NOT OPEN THE
  BUILDER FOR A CELL-LESS ORDER. (0x3b419 then clears the pending item.)

MSG-52 HANDLER 0x3b80d VERBATIM: p2==0 -> race obj 0x12e16 + specnum*40
(planet+0x57) -> 0x40de0; 0x39760(planet, cell=p1, raceobj) GET/CREATE the
ship record (0x39760 indexes the ship pool 0x3a095 stride 0x162, asserts
rec+0x18 <= cell < rec+0x1a i.e. the cell must be an ORBITAL slot);
then 0x56d1c(0x7a35c, "SHIPDESSCREEN", 0) window-by-name,
0x396cc(planet, p1, ebx) -> ship, 0x4da1c(window, ship) BIND,
0x56ad4(1, 8, 1) SHOW (state 8 == windows.txt SHIPDESSCREEN `STATE 1 8` ln 871).

WRITER SIDE (0x38840 cmd2, item 23, armed cell): FLAGS bit1 SET for Ship
(planitem.txt FLAG 255) so 0x38ae6 keeps rec+0x52 = 0xffff and does NOT stamp
the cell item byte; the FLAGS bit2 (0x4) leg 0x38b3c runs 0x39b6c and writes
WORD[cell+2] |= shipIndex<<8 — the tPLN2-3 cell->ship word+2 law, written AT
ORDER TIME. rec+0x54 = item.

PORT GAP: rewrite/src/ui has NO ship-design screen at all (grep design:
only hudlayout tab tables + fleetlist comments; ships.md:80 "NOT modelled:
ship design screen"). The port's row-pick leg ui.cpp:1384ff orders and prints;
the vendor additionally fires the msg-52 open. Port scope decided below.

## T9 THE EXACT ARM LAW AT THE ROW PICK (verbatim 0x3b425..0x3b4ab)

    checker eax = 0x3830c(planet, item, cell)     ; -1 = AVAILABLE, 0 = veto
                                                  ; (list fill 0x3b786 `test
                                                  ; eax,eax; je skip`)
    cmp eax,-1 / jne 0x3b487                      ; arm ONLY when AVAILABLE
    cmp BYTE[w+0xab],0x17 / jne 0x3b464           ; arm ONLY for item 23 Ship
    WORD[w+0xb0] := WORD[w+0xae]                  ; SHIP-ARM the cell
    0x3b464: 0x38840(cmd 2, item, cell)           ; order runs EITHER way
    0x3b487: w+0xab := 0xff ; w+0xac := w+0xae := 0xffff (w+0xb0 SURVIVES)
    0x3b4ab: close popup; WORD[w+0xb0] != 0xffff -> [vtable+8](w, 0x34,
             p1 = w+0xb0) = MSG 52 -> 0x3b80d SHIPDESSCREEN OPEN (bound to
             the ship of cell w+0xb0 via 0x39760 get/create, race = planet
             +0x57 specnum; 0x56ad4(1,8,1) SHOW state 8 == windows.txt
             SHIPDESSCREEN `STATE 1 8` ln 871); else [vtable+0xc](w,0).

THE MIRROR LEG (msg 4 cell click, 0x3b2f0, inside the msg-3/4 handler
0x3af0c): pending item dh == 0x17 AND clicked cell byte == 0xff (EMPTY) ->
w+0xb0 := w+0xae, then 0x38840(cmd2, item, cell), then the SAME tail ->
builder. So BOTH order paths for Ship arm the builder; the CELL-LESS leg
(0x3b3d6) NEVER does. w+0xb0 is written at EXACTLY 0x3b324, 0x3b453, 0x3b871
(grep WORD PTR [x+0xb0] over the planet-window code range: 3a7d6 is a
different object (ecx base, msg-1 open resets it via 0x3ab55 READ), 3b324,
3b453, 3b871 are the three ship-arm sites).

## PORT PLAN (tPLN2-5)
VENDOR LAW TO PORT (user defect D43 item 5):
  L1 shipBuilderArm(item, checkerAvailable) = (item == 23 && checkerAvailable)
     -- arm BEFORE the order; the order runs either way; the open fires on the
     ARM, not on the order's success (0x3b487 runs unconditionally, the tail
     only tests w+0xb0).
  L2 the open = switch to the SHIP DESIGN screen (windows.txt SHIPDESSCREEN
     TYPE 8 STATE 1 8, rect 7,114-476,472 ln 867-877; GIZLIST 485,86-632,471
     SHAPEFRAME 7; 7 tab buttons ln 897..1002) bound to the planet's ship.
  L3 Escape unwinds ONE level back to the planet screen (ui-runtime.md 6b/6c
     "fleet list <- design screen" precedent, t252 live).
  L4 tab press -> category via the ALREADY-PINNED hudlayout law
     gizmoCatForShipTab (t264: WEAPONS 51=cat0 DEFENSES 52=1 ENGINES 54=2
     SENSORS 53=3 ENERGY 55=4 SPECIAL 57=5, HULL 50 not a category); GIZLIST
     rows = gizmoListForTab (pinned t264).
  NO-CELL SHIP ORDER NEVER OPENS THE BUILDER (T7) — the port's
  ordersWithoutCell leg must NOT transition.
PORT GAP: rewrite/src has NO design screen (ships.md:80 "NOT modelled: ship
design screen"); the screen shell + tab strip + gizmo rows is the honest
minimal content (vendor 8SHIPDES.SHP art is OQ-005-scoped, honestly-vector
chrome precedent t391/t407). Per-ship gizmo OWNERSHIP stays a named seam.

## T10 8SHIPDES.SHP ART MAPPING MEASURED (tPLN2-5, container law shp.md S1)

extracted/ascend01/data/8shipdes.shp: magic '1.10', count 9, tsz 80.
rec spans/dims (dims at rec+0 for k0, rec+0x10 for k>=1 per shp.md S16):
  rec0 427..774  dims words garbage (4784164x2359314) = the shp.md S16
       residual class (V/A orientation unknown) -> NOT a full-screen panel
       backdrop; rec0 is NOT a 470x359 backdrop, so the port must NOT blit a
       full-window background from this lib (honest-vector frame stays).
  rec1 30x30, rec2 69x30, rec3 30x30, rec4 30x30, rec5 30x30, rec6 30x30,
  rec7 30x30  (spans 774..6033).
MEASURED MAPPING: the seven windows.txt tab rects ln 897..1002 in FILE ORDER
  WEAPONS 485,7-515,37 (31x31) | HULL 524,7-593,37 (70x31) | DEFENSES
  602,7-632,37 (31x31) | ENGINES/SENSORS/ENERGY/SPECIAL row 2 all 31x31
match records 1..7 by WIDTH EXACTLY (69 = the HULL rect's exclusive width,
the only wide one), i.e. tab i (file order, i=0..6) -> record i+1, which is
also SHAPEFRAME n -> record n-1 (tabs carry SHAPEFRAME 2..8). t253 already
saw the seven tab glyphs in grid order (ui-runtime.md 6c line ~324: "GIZLIST
frame 7, SHIPDESSCREEN frame 0" for SPECIAL — same off-by-one family).
GIZLIST row geometry MEASURED on work/screens/t253/design2_defenses_game.png
(640x480 native, DEFENSES tab active): text/icon bands start y89 with pitch
64 (starts 89/153/217/281/345/409), inside windows.txt GIZLIST rect
485,86-632,471; DEFENSES category count = 6 (t264) == SIX bands.

## T11 PORT LANDED (tPLN2-5, 2026-12-06)

Port surface (all cited law from T1..T10):
- rewrite/src/ui/shipdesign.h/.cpp (NEW): kShipDesignPanel 7,114-476,472
  (windows.txt ln871-874); shipBuilderArm(item, avail) = item==23 && avail
  (0x3b43d..0x3b45d arm law); kShipDesignTabs[7] = windows.txt ln897..1002
  rects+SENDMESSAGE verbatim (WEAPONS 51 HULL 50 DEFENSES 52 ENGINES 54
  SENSORS 53 ENERGY 55 SPECIAL 57); shipDesignTabHit (inclusive edges);
  shipDesignGizmoRows DELEGATES to the t264-pinned gizmoListForTab (one
  category table, 53/54 swap preserved); kGizListTop 89 / pitch 64 / X 485
  (T10 witness measurement).
- statuslaw: kScreenShipDesign = 8 (SHIPDESSCREEN STATE "1 8"); screenKnown
  accepts 8; screenName "Ship Design Screen" (help.txt ln809, no TEXTITEM).
- ui.cpp: openShipDesign lambda (arms designShipStar, tab resets WEAPONS,
  stack.push(kScreenShipDesign)); called from BOTH order legs — the
  armed-popup leg (arm probed BEFORE orderProject, the vendor arms before
  0x38840 and opens on the ARM not the order result) and the tile-click
  CELL-SELECTED leg; the CELL-LESS leg (0x3b3d6 twin) NEVER opens. Escape
  closes the window and clears the binding. The design screen draws the
  panel frame vector (rec0 dims garbage T10 — no backdrop blit), the seven
  tab tiles from 8shipdes.shp recs 1..7, selection box on the active tab,
  and the GIZLIST names at the measured rows. Tab press re-fills the list
  (t253 live repaint evidence).
- Named seams (documented in-code): per-row gizmo ICON art record indices
  unmeasured (names drawn); equipped-slot column and cargo band geometric
  id only; per-ship design STATE = OQ-019 (port has no design model — the
  panel shows the tab's category list).
- Tests: tests/test_shipbuilder_t5.cpp (arm law, tab table vs windows.txt,
  gizmo rows vs shipped gizmos.txt incl. 53/54 swap + HULL empty, screen
  known/no-rail/name) + tests/test_tpln25_wiring_t5.cpp (static pins: open
  at exactly 2 order-leg sites, cell-less leg clean, escape clears, draw
  path uses cited constants). Suite 813/0 (808 baseline + 5 new; the
  tpf11 chrome pin updated for the kScreenShipDesign decline-list entry).
