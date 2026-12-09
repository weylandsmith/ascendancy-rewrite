# WIP tSHIPYARD-1 — ship-design screen: window-class + shape-family CENSUS

Task: D44 "Ship builder screen" series iteration 1. Census only, no port.
Sources this iteration: `extracted/ascend00/windows.txt` (record-per-blank-line
KEY VALUE dump, CRLF, 136 records — reader `scripts/tSHIPYARD1_windows.py`),
`extracted/ascend00/gizmos.txt`, `extracted/ascend00/ship.txt`.

## F1 — the SHIPDESSCREEN window class and its complete child set (MEASURED)

`windows.txt` record #52 (`:867`) is the window; there are EXACTLY 8 children
(records #53..#60, `:882..:1001`) and ZERO grandchildren (measured: no record in
the file has a PARENT naming one of the 8 children). So the whole static window
tree for state 8 is 1 window + 8 children, and everything else on screen (the
hull grid, the gizmo list contents, the cost readout) is drawn by CODE, not by
manifest records.

Frame record (TYPE 100 = per-state full-screen frame shape, one per game state;
the 8 measured in the file are states 0/1/3/7/8/13/16/20):
```
:862  TYPE 100 / STATENUMBER 8 / SHAPEFILE DATA\8SHIPDES.SHP
```

Window (TYPE 8 — the same class the system screen uses; `STATE "1 8"` = visible
in states 1 and 8):
```
:867  TYPE 8  NAME SHIPDESSCREEN  PARENT NONE  STATE "1 8"  MOUSEFOCUS 0
      rect 7,114 .. 476,472   SENDMESSAGE 1 params (1,1)   HELPINDEX shipdes
```

Children (all `STATE "1 8"`, all `SOUNDCHANNEL 0`, all `WINITEMS 0`; the 7
TYPE 0 ones all `MOUSEFOCUS 1`):
```
rec  TYPE  NAME        rect              SHAPEFRAME  SM  params  HELPINDEX
 53   10    GIZLIST     485,86 .. 632,471      7       0  (0,0)   0
 54    0    WEAPONS     485,7  .. 515,37       2      51  (0,0)   weapon
 55    0    HULL        524,7  .. 593,37       3      50  (0,0)   hull
 56    0    DEFENSES    602,7  .. 632,37       4      52  (0,0)   defense
 57    0    ENGINES     485,46 .. 515,76       5      54  (0,0)   engine
 58    0    SENSORS     524,46 .. 554,76       6      53  (0,0)   scanner
 59    0    ENERGY      563,46 .. 593,76       7      55  (0,0)   energy
 60    0    SPECIAL     602,46 .. 632,76       8      57  (0,0)   special
```
Geometry read off the rects: the 7 TYPE 0 children are the UPPER-RIGHT 2x4
button pad minus one cell — a grid at x in {485,524,563,602} (pitch 39, cell 30
wide except HULL which is 69 wide = 2 cells) and y in {7,46} (pitch 39). Row 1 =
WEAPONS, HULL(2 cells), DEFENSES; row 2 = ENGINES, SENSORS, ENERGY, SPECIAL.
Cell (485..632, 7..76) is therefore the category pad; GIZLIST is the rail below
it at 485,86..632,471 (148x386). The window body (7,114..476,472 = 470x359) sits
to the LEFT of and BELOW the pad and carries no manifest children at all.

## F2 — the SENDMESSAGE id map is NOT sequential with the category order (MEASURED)

The 7 category buttons dispatch SENDMESSAGE 50..57 with a gap at 56, and the id
order does not match the pad order:

| id | button | SHAPEFRAME |
|----|--------|-----------|
| 50 | HULL | 3 |
| 51 | WEAPONS | 2 |
| 52 | DEFENSES | 4 |
| 53 | SENSORS | 6 |
| 54 | ENGINES | 5 |
| 55 | ENERGY | 7 |
| 57 | SPECIAL | 8 |

id 56 is unused by any SHIPDESSCREEN child. The SHAPEFRAME values are the
button-art frame index in the state-8 frame lib and they agree with the
gizmo-category enum order documented in `gizmos.txt` (Weapon 0, Shield 1, Drive
2, Scanner 3, Generator 4, Special 5) offset by 2 — i.e. frame 2=Weapon,
3=Hull(!), 4=Shield/Defense, 5=Drive/Engine, 6=Scanner, 7=Generator/Energy,
8=Special. [inferred: the +2 offset and the Hull insertion need the code-side
dispatch to confirm; the button->id map itself is measured.]

## F3 — gizmo table: the vendor data file carries original developer commentary

`extracted/ascend00/gizmos.txt` is not just a table — its header is a
vendor-authored format document, including a source-level TODO:

```
The gizmos are listed in order (as seen in gizmos.flc), with the
following format:
Name
Cat Power Range Level NumUses Industry Special1 Special2 ResReq {flag_list}
Cat can be: Weapon 0, Shield 1, Drive 2, Scanner 3, Generator 4, Special 5
...
Industry: The cost in industry points added to the cost of building a ship.
JJTTODO: check the code when correcting these values, since there is now a
hack in Ship::init_global_gizmos() that alters their cost as read in.
```
That names a vendor symbol (`Ship::init_global_gizmos`) and warns that the
Industry column in the FILE is not the runtime cost — the same shape as the
measured RESTREE cost law (runtime = file_cost x (2row-20), OQ-013). Any gizmo
cost port MUST be measured from RAM, not read from gizmos.txt.

## F4 — ship.txt is the tutorial script, not the ship data
`extracted/ascend00/ship.txt` (654 lines) = "help info00/info01/..." tutorial
text blocks (Tutorial #6 Building Ships and Exploring). Not the ship-design
data. The ship-design HELP text is the `HELPINDEX shipdes` entry in the help
table — still to be located (F5 pending).

## F5 — the vendor's own help text for the screen (MEASURED, help.txt)

`extracted/ascend00/help.txt:807` `help shipdes` (verbatim):
```
Ship Design Screen
The Ship Design Screen is used to design ships for construction at
planetary Shipyards.
The number of ships you can maintain at any time is proportional to the
number of star systems you control.  A species controls a system by having
the only colonies there.
```
Per-button help (same file, `help weapon` :828, `help hull` :847, `help
defense` :866 ...): `help hull` = "Use this button to select a different hull
size for the ship you are designing. Larger hulls provide more space and are
more durable in combat, but take longer to build." — i.e. the vendor's own text
confirms HULL is a SIZE selector, consistent with the t253 live measurement
(pressing HULL repaints only the tab-grid bbox, GIZLIST unchanged).
`help shipdesx` exists at :3182 (the extended/variant entry) — not yet read.

## F6 — string-side entry leads (MEASURED, Ghidra string census + pool law)

Ghidra `search_strings (?i)shipdes` on work/ascend_restored.bin returns EXACTLY
6 hits (total=6): `SHIPDESIGN` @0x83a69, `SHIPDESSCREEN` @0x83aae, @0x84aa8,
@0x84afb, @0x8571b, `DATA\8shipdes.tmp` @0x863d7. (No `8SHIPDES.SHP` literal —
the .shp is reached through the name-table index, matching the ships.md name-
table law: name-table idx 61 = `data\8shipdes.tmp`, 74 = `data\8shipdes.shp`.)
Ghidra `get_xrefs_to` returns ZERO xrefs for all of them: the image is a raw
binary with only 1164 functions defined and no auto xrefs into data strings, so
the string leads must be followed through the pool-relative IMMEDIATE law, not
xrefs. Applying the law (imm = str_off - 0x82bb0) lands all five name refs on
real immediates in the disassembly (`work/r331_disasm.txt`, objdump of the same
image, imagebase 0):
```
0x26fca  mov edx,0xeb9    -> 0xeb9+0x82bb0 = 0x83a69  SHIPDESIGN
0x27bb9  mov edx,0xefe    -> 0x83aae  SHIPDESSCREEN
0x3b878  mov edx,0x1ef8   -> 0x84aa8  SHIPDESSCREEN
0x3c980  mov edx,0x1f4b   -> 0x84afb  SHIPDESSCREEN
0x51f5d  mov edx,0x2b6b   -> 0x8571b  SHIPDESSCREEN
```
(ships.md §6 already banked refs 0x26fcb/0x31da4/0x52630 for SHIPDESIGN — the
disasm shows the imm is at 0x26fca/0x31da4/0x52630, one byte earlier: the
`ba` opcode starts at 0x26fca. Both are the same site.)

The 0x26fca site's surrounding code is a window-child walk: loop over
`[esi+0x67]` (the 20-slot child pointer array, ships.md S58 parent-slot law)
with `cmp edi,0x50` bound (=80 = 20 slots x 4), `lea eax,[edx+0x20]` (child
name at rec+0x20, RAW ASCII per S50) then the string compare `call 0x76ce0`
against "SHIPDESIGN", and on match `mov eax,0x7a35c; mov edx,[edx+0x41];
call 0x56ca4` (post message to window slot [w+0x41]). So SHIPDESIGN is the
NAME THE CODE uses to look the window up by name, while windows.txt's NAME is
SHIPDESSCREEN — two different strings for the same window (the code's lookup
string is a PREFIX of the manifest name; the compare at 0x76ce0 is the one to
characterise — prefix vs exact decides whether the lookup can ever hit).
[unverified: which of the 4 SHIPDESSCREEN sites is the state-8 entry.]

## F7 — RAM shape-cache residency of the ship-design art family (MEASURED)

`scripts/tSHIPYARD1_shapes.py` over the 20 banked turn-1086 saves
(`work/r1/playcap/save/*.sav`, all H=0x88, 145 registered slots each) — the
ship-design family is RESIDENT IN EVERY SAVE (20/20):
```
  8shipdes.shp   slot 49      (the state-8 frame lib)
  gizmos.shp     slot 28      (the gizmo icon lib)
  shipicon.shp   slot 35
  dkship00/02/05/06/09/11/19  slots 24,22,26,27,25,23,21   (one per OWNER, 7 owners)
  smship00/02/05/06/09/11/19  slots 17,15,19,20,18,16,14   (one per OWNER, 7 owners)
```
The dkship/smship slot sets follow the roster owners [19,2,11,0,9] of this
lineage exactly as tSYS2-SHIPART's OWNER-index law predicts (slot order is
allocation order; the name->owner join is the tSYS2SHIPART_owner_arbiter
result, not re-derived here). NOTE `gizmos.shp` count=76 == the gizmos.txt
record count 76, so the icon lib is indexed BY GIZMO INDEX.

## F8 — 8shipdes.shp container census: 9 records; the wide one is HULL (MEASURED)

`extracted/ascend01/data/8shipdes.shp`: magic 1.10, count 9, tsz 80, table_end
96, slots [427,774,1487,2399,3150,3720,4495,5339,(2 metadata)]. Record header
u16 pairs (rec+0 and rec+0x10 — shp.md S16 dims law; my first pass mis-read the
quad as signed and got garbage, corrected here):
```
  rec0 off96   hdr+0=(37,0)    hdr+0x10=(1131,1266)  <- frame/backdrop class
  rec1 off427  hdr+0=(36,73)   hdr+0x10=(37,0)       <- tall (36x73): a rail
  rec2 off774  hdr+0=(30,30)   hdr+0x10=(30,0)           element, not a tile
  rec3 off1487 hdr+0=(30,69)   hdr+0x10=(69,0)       <- THE ONLY WIDE RECORD
  rec4 off2399 hdr+0=(30,30)   hdr+0x10=(30,0)
  rec5 off3150 hdr+0=(30,30)   hdr+0x10=(30,0)
  rec6 off3720 hdr+0=(30,30)   hdr+0x10=(30,0)
  rec7 off4495 hdr+0=(30,30)   hdr+0x10=(30,0)
  rec8 off5339 hdr+0=(30,30)   hdr+0x10=(30,0)
```
THE WIDTH MATCH (MEASURED): the seven tab rects (windows.txt, exclusive-width)
are WEAPONS 30, HULL 69, DEFENSES 30, ENGINES 30, SENSORS 30, ENERGY 30,
SPECIAL 30 — the ONLY non-30 rect is HULL at 69, and the ONLY non-30 record is
rec3 at 69. HULL carries SHAPEFRAME 3. So the tile records rec2..rec8 are the
seven tiles and the wide one (rec3) is HULL. This is a DIRECT SHAPEFRAME->record
index reading (SHAPEFRAME 3 -> rec3), which CONTRADICTS _wip_tPLN2-5 T10's
"SHAPEFRAME n -> record n-1" (that reading would put HULL at rec2, a 30x30
record — impossible given the 69-px width). The width evidence is decisive:
SHAPEFRAME n indexes record n for n=2..8. rec0 (frame class) and rec1 (36x73
tall) are NOT button tiles — rec1 is the natural GIZLIST-rail element candidate
but its SHAPEFRAME is 7 (shared with ENERGY), so SHAPEFRAME is NOT a universal
record index across window classes: the TYPE-0 buttons index tiles directly
while the TYPE-10 GIZLIST rail's SHAPEFRAME 7 means something else. NAMED SEAM
for tSHIPYARD-3 (needs the window-class-2 slot-2 paint fn to resolve).
rec0 dims (37,0)/(1131,1266) is the S16 residual/garbage class — NOT a 470x359
backdrop, so the port must NOT blit a full-window background (tPLN2-5 stands).
gizmos.shp: count=76 records (== gizmos.txt record count 76), icons ~34x15 /
35x15 — one icon per gizmo, indexed BY GIZMO INDEX (the icon lib is 1:1 with
the 76-row gizmo table).

## F9 — the code-side window ops at the four SHIPDESSCREEN string sites (MEASURED)

All four sites call FUN_00056d1c = the window lookup-by-name (decompiled: walks
the registry at ctx 0x7a35c, <=0x400 slots, stride 0xc, count [ctx+0x3000],
compares via FUN_0007892a, writes the found slot into *ebx when ebx!=0, returns
the window pointer). The window manager ctx singleton is 0x7a35c.
FUN_00056ad4 = the message poster: writes param_2 (msg) as u16 at
0x422c + slot*10 + win, and param_3/pushed at +0x422e/+0x4232, increments a
u16 counter at 0x44ac+win — i.e. a per-slot 10-byte message ring. msg 8 is the
CLOSE message (already-pinned law: msg 7/8 arms are close/open, msg 4/5 and
0xc are mouse; ships.md S58).

Site semantics (each measured from the disasm, `scripts/tSHIPYARD1_entryscan.py`):
```
0x27bb9  edx=0xefe "SHIPDESSCREEN" ecx=1 ebx=0 -> lookup; [win+0xab]=0 (STATE=0);
         FUN_00056ad4(msg=8) -> CLOSE the design screen.
0x27bf3  (the je-target when the SHIPDESSCREEN lookup FAILS) edx=0x83abc
         "HELPWINDOW" -> lookup; then edx=0xf20 ("shipdesx", pool 0x82bb0+0xf20
         = 0x83acc VERIFIED in the image bytes) ebx=0xf17 ecx=lookup-result
         -> call 0x33f40 = OPEN THE EXTENDED HELP with topic "shipdesx".
0x3b878  lookup SHIPDESSCREEN; copies [win+0xab] -> [ebp+0xb0]; FUN_000396cc
         (ds:0x43508 = the player/gate arg); FUN_0004da1c(win, result);
         then FUN_00056ad4(msg=8) -> also CLOSES it after reading state.
0x3c980  lookup SHIPDESSCREEN; reads [win+0xab] +0x34 -> stores ds:0x74520
         (a design-state pointer!); if NULL falls back to [win+0xc9]; calls
         FUN_00021a20(0x22); FUN_000396cc + FUN_00049d2c. THIS IS A
         DESIGN-STATE CONSUMER, not a close — the [win+0xab]+0x34 pointer is
         the ship-design object handle the screen carries.
0x51f5d  (guarded by cmp ecx,5 -> 0x52059) lookup SHIPDESSCREEN ecx=-1;
         FUN_0004da1c(win, esi); msg=8 CLOSE; then reads
         [[edi+0xab]+0x8cd] -> [edi+0xaf].
```
So: SHIPDESSCREEN is opened elsewhere (not at these four sites — all four are
close/consumer paths); the design object hangs off the window record at
[win+0xab] as a POINTER whose +0x34 and +0x8cd fields are read by consumers.
That is the first measured handle for OQ-019's per-ship design model: the
window's STATE-pointer field +0xab doubles as the design-object pointer while
the screen is live (0x3c980 dereferences [win+0xab]+0x34).

## F10 — THE SHIPDESIGN WINDOW'S MESSAGE HANDLER + [win+0xc0] TOGGLE BITFIELD (MEASURED, THE CENSUS PAYDIRT)

The window-class table that owns the SHIPDESSCREEN message handler is found by
scanning the image for a u32 pointing into the code region that contains the
four SHIPDESSCREEN string sites. Exactly ONE data u32 points into
[0x26b00,0x27e80): file 0x88604 = 0x26b34. Class tables live at file 0x88xxx and
the installer writes the pool-relative base (file-0x82bb0) into [win+0xa7]
(ships.md S50 law). The constructor at 0x2683f does
`mov DWORD PTR [eax+0xa7],0x5a4c` (0x5a4c+0x82bb0 = file 0x885fc), so the class
table base is 0x885fc and its slots are:
```
  slot0 (ctor)    file 0x885fc -> 0x26818   (the window constructor)
  slot1           file 0x88600 -> 0x30d08
  slot2 (message) file 0x88604 -> 0x26b34   <- THE SHIPDESIGN MESSAGE HANDLER
```
That handler (0x26b34..0x27ccf, contains the SHIPDESSCREEN close at 0x27bb9 and
the shipdesx-help open at 0x27bf3 — F9) is the msg 50..57 dispatcher the census
was hunting. Dispatch is on the MESSAGE ID in `dx` (outer tree 0x27cce dx<=0x3c,
0x27d2a dx=0x38/0x39, 0x27d6f dx>=0x32), and within the 50..55 arm it re-reads a
value `edx = [esp+0x36]>>16` and re-compares 0x32..0x37 (the message id is passed
twice — as `dx` and as the high half of a stack arg). The button arms TOGGLE
BITS IN PAIRS in a bitfield at `[esi+0xc0]` (esi = the window object). MEASURED
pairing (blocks 0x27d99..0x279e6, read instruction-by-instruction):
```
  msg 50 (HULL)    0x27d99: gate cmp [esi+0x39],-1 else error 0x2a428(0x2ec);
                          then pair {bit0,bit1} (0x27da2..0x27dc5: set bit0
                          clear bit1 / clear bit0 / clear bit1 — a 2-state toggle)
  msg 51 (WEAPONS) 0x27887: pair {bit0,bit1} (0x27893: set both / set bit1 /
                          clear bit0) — SAME pair as msg 50
  msg 52 (DEFENSES)0x278cb: pair {bit2,bit3} (0x278d7)
  msg 53 (SENSORS) 0x27916: pair {bit2,bit3} (0x27922) — SAME pair as msg 52
  msg 54 (ENGINES) 0x2795c: pair {bit4,bit5} (0x27968)
  msg 55 (ENERGY)  0x279a5: pair {bit4,bit5} (0x279b1) — SAME pair as msg 54
  msg 56           0x27d2a arm -> 0x27b02 (calls 0x26a9c + repaint; no button)
  msg 57 (SPECIAL) 0x27d36 -> 0x27b58
```
So the SIX category buttons are THREE mutually-exclusive bit PAIRS in one
design-mode byte [win+0xc0]: pair A {0,1} = HULL/WEAPONS, pair B {2,3} =
DEFENSES/SENSORS, pair C {4,5} = ENGINES/ENERGY; msg 57 SPECIAL is separate.
This is the FIRST measurement of the design-mode state representation and it
REFINES t253's "tab->category map is not the message order": the message does
not select a category directly, it toggles one bit of a pair, and a SEPARATE
consumer maps the 3-pair state to the gizmo list + hull selector. After each
toggle the handler calls repaint 0x284bc then parent-repaint [ebx+0xc]
(0x27ab5..0x27ac6), and 0x27aa8 tests `[win+0xc0] & 0x15` (bits 0,2,4 — the low
bit of each pair) to gate the repaint. 0x27a18..0x27aa8 reads the pairs to build
float args (fild/fstp) to 0x283e4 and 0x28428 — the bit state feeds a numeric
recompute (cost/space). WHAT EACH BIT MEANS for the gizmo list = named seam
(needs the 0x283e4/0x28428 callees or a live witness), but the STATE MODEL is
now measured.

The window object layout gained from this handler (all MEASURED at 0x26b34..):
```
  [win+0x39]  a design gate word; must be -1 to accept a HULL(50) press else
              error 0x2a428 with code 0x2ec (a "cannot change hull now" guard)
  [win+0xa7]  class-table pointer (= 0x885fc+0x82bb0-relative 0x5a4c)
  [win+0xc0]  design-mode toggle bitfield (3 exclusive pairs + SPECIAL), byte
  [win+0xab]  the design-object pointer (F9: 0x3c980 reads [win+0xab]+0x34)
  [win+0xbb]  a value written 0 then recomputed from ds:0x484ec/0x484f0 minus
              the window rect (0x27c85) — a scroll/extent field
  [win+0x58a] touched by the msg<=0x3c arm (0x27b29)
```

## F11 — the open site is NOT a string site (honest negative)

None of the four SHIPDESSCREEN string sites (0x27bb9/0x3b878/0x3c980/0x51f5d)
OPENS the window: 0x27bb9 and 0x51f5d post msg 8 (close), 0x3b878 reads state
then closes, 0x3c980 reads the design object. The OPEN must be a create-window
call (FUN_00056xxx create family) keyed by the manifest NAME string "SHIPDES-
SCREEN" during the state-8 window build, which does not carry a distinct
SHIPDESSCREEN string immediate (the builder walks windows.txt records generically
via FUN_00056d1c by name). NOT located this iteration — named seam for
tSHIPYARD-2 (the hull selector needs the open path anyway). Honest negative:
the open site is still unmapped; the census mapped the CLOSE/consumer/handler
side only.

## F12 — help shipdesx is a distinct extended-help topic (MEASURED)

0x27bf3 (the SHIPDESSCREEN-lookup-FAILED arm of 0x27bb9) opens HELPWINDOW with
edx=0xf20 = pool offset of the string "shipdesx" (VERIFIED at file 0x83acc, the
bytes `shipdesx\0help.txt\0`). help.txt:3182 `help shipdesx` is therefore the
EXTENDED ship-design help shown when the design window is NOT already open.
help.txt:3182 content not yet transcribed (named seam), but the topic's
existence + trigger (open help while SHIPDESSCREEN is absent) is measured.

## PENDING (handed to tSHIPYARD-2)
- the OPEN/create site for SHIPDESSCREEN (F11 negative);
- what the [win+0xc0] bit PAIRS mean semantically (which pair = which gizmo
  category the GIZLIST shows) — needs either the 0x283e4/0x28428 callees or a
  live witness; and the [win+0xab]+0x34 design-object fields = OQ-019;
- GIZLIST SHAPEFRAME 7 semantics (F8 seam: SHAPEFRAME is not a universal record
  index — TYPE-0 buttons index tiles directly, the TYPE-10 rail's 7 means else);
- help shipdesx transcription (help.txt:3182).
