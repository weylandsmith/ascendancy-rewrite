# tSYSSCR-9L WIP — S3b R4: THE PER-SHIP NAME LAW (0x2fb38 desc 0x7d382)

## F0 [measured capstone] — CALLER SITE, ship-row arm of fn 0x14bc0 (work/ascend_restored.bin)
0x14f51..0x14f7c (ship-row name paint, byte-exact):
  push 0            ; arg7 = 0
  eax = 0x7d382     ; arg1 = TEXT DESCRIPTOR (ds data seg)
  push 0xf          ; arg5 = 15  (the 0x2fb38 [desc+0x1c] fallback width arg — see F1)
  ebx = 7           ; arg4 = LINE HEIGHT 7
  edx = 0x12        ; arg3 = 18 (x-offset form, same value pip x0 uses — role TBD F1)
  ecx = [esp+0x60]+0x34 = REC+0x34  ; STRING ADDRESS = the ship record NAME
  push ecx          ; arg6 = y = caller-param+0x34
  esi = [esp+0x88]  ; = caller's ARG0 stack slot (prologue 0x14bc9 [esp+0x78]=eax
                    ;   => [esp+0x88] = return-address slot = fn arg0 (surface-ish));
                    ;   repurposed as the movsd SOURCE at 0x14f77..0x14f7b
  movsd x5 [esi] -> [0x7d38a]   ; copies 20 BYTES of arg0 into desc+8
  call 0x2fb38
KEY: NO conditional on byte[rec+0x31] (designed flag) and NO hull-name table
reference in this arm — the ship-row painter draws rec+0x34 UNCONDITIONALLY.
Planet-row arm 0x14cc3..0x14cf8 is the SAME shape (same desc 0x7d382, same
0xf/7/0x12/0 args, y=param+0x24, source = planet record, [esi+0x57]!=0xff
gates ONLY the raceflag pip at 0x14c97, not the name).

## F1a [measured capstone] — STACK MAP CORRECTION (the t9J "y=[esp+0x60]+0x34"
reading was an ARG-SLOT MISREAD, same failure mode as t9J's 'rec 0x11').
fn 0x14bc0 frame: 3 pushes + sub esp,0x80; argA(=eax) stored [esp+0x78]; the
return-address slot IS [esp+0x80], so [esp+0x88] = fn ARG2 and [esp+0x8c] =
fn ARG3. At the name call (0x14f51, 5 pushes live):
  [esp+0x60] == [frame+0x5c] == esi == THE SHIP RECORD POINTER (stored
  0x14d1c); ecx = rec+0x34 = THE NAME STRING (record name field, 20 B copied
  by the 5x movsd into desc 0x7d382+8); the "+0x34" is the name FIELD OFFSET,
  not a y. The real y = arg3 = [esp+0x8c] (3rd arg of fn 0x14bc0) — the ROW
  BASE Y passed by the list driver (sole caller 0x164ee).
  [esp+0x88] (fn arg2) is repurposed as the movsd SOURCE at 0x14f77 — see F1b.
  0x2fb38 ABI: eax=desc(0x7d382), edx=FLAGS(0x12), ebx=LINEH(7), ecx=STRING,
  [esp+0x44]=arg4 desc-override (0), [+0x48]=arg5=0xf, [+0x4c]=arg6=y(arg3),
  [+0x50]=arg7=0. FLAGS 0x12 = bit1+bit4 (bit4 -> centre-x at 0x2fc95:
  x := x - (wid-desc.w)/2 using desc+0x10/+0x18; bit1 read at 0x2fce2).
PLANET ARM 0x14cc3: same callee+desc, ecx=[rec]+0x24 (planet name field),
y=arg2; the [rec+0x57]!=0xff gate at 0x14c81 gates ONLY the raceflag pip,
NOT the name. SHIP ARM: NO conditional anywhere on byte[rec+0x31] or the
hull-name table — THE NAME PAINT IS UNCONDITIONAL FROM rec+0x34 IN BOTH ARMS.
=> The hull-name table DAT_00078484+hull*0x14 (t9K) is a BUILD-TIME NAMING
   law (AI hulls named 'Small/Medium/...'), NOT a paint-time law: the painter
   reads rec+0x34 for AI and player ships alike. Witness 'Escutcheon B' = the
   player custom string stored AT rec+0x34 (t9K saw AI hull names there).

## F2 [MEASURED FINAL — esp-tracked disasm scripts/tSYSSCR9l_esp.py +
## 0x2fb38 stack-map + witness pixels. THE NAME LAW. Supersedes F1/F1b/F1d/F1e.]
CALLER fn 0x14bc0 ARG MAP (esp-traced from prologue; recptr stored [F-0x5c]
at 0x14d1c ship / 0x14c67 planet; arg1 surface-desc stored [F-0x14] 0x14bc9):
  SHIP-ARM NAME CALL 0x14f51..0x14f7c: eax=W=0x7d382, edx=0x12, ebx=7,
    ecx=RECPTR+0x34 (NAME STRING, 20 B NUL field, UNCONDITIONAL — no
    designed-flag branch, no hull-name-table read at paint time), pushes
    pushes (1st->4th) 0, 0xff, 0xf, 0.
    PLANET-ARM NAME CALL 0x14ccb..0x14cf8: SAME W/edx/ebx, ecx=RECPTR+0x24
      (planet name field), pushes 0, 0xff, eax, 0 where eax = the ink slot
      (written 0x14c7d/0x14cbf) >>16 = 0xf3 default OR 0x13 + 4*T18[race]
      (T18 = byte[0x12e18+494r]; save 60.sav T18=[0,1,6,2,1,...]; race0 ->
      0x13 = palette 19 = (0,170,81) GREEN).
    THE ONLY PUSH THAT DIFFERS BETWEEN THE ARMS IS THE THIRD (0xf vs the
    ink-slot value) -> THE NAME INK ARGUMENT. Slot names of the other three
    pushes (flags/bound/screen per the tPOPUPLAYOUT banked convention) were
    NOT re-derived this session — the esp trace mishandles call/ret balance
    and the port law does not depend on them (left-anchor + box-width wrap
    are the banked convention AND match the witness). INK -> pixel law: F3.
  ANCHORS (tPROJNONE-calibrated convention ebx=Y, edx=X — CONFIRMED here by
  witness fit): X = box.x0 + edx(18), Y = box.y0 + ebx(7); LINE PITCH =
  face-height+2 (0x2fc42 add eax,2); wrap = greedy word-wrap at last space
  (0x2fc2b). BOX = the 5-movsd copy of the ROW SURFACE DESCRIPTOR desc+8..
  +0x1c into W+8..+0x1c (ship arm 0x14f77, planet arm 0x14cf3, esi=[F-0x14])
  — the STATIC bytes at 0x7d382 are overwritten at runtime every row (save
  60.sav read: W+0=0x19d560 heap font ptr, W+0xc=0x19d124... LIVE DATA).
*** INK LAW (THE R4 FINDING, WITNESS-CONFIRMED): SHIP names draw in INK
  0xf = PALETTE 15 = WHITE (game.pal[15] = 255,255,255, 6-bit scaled);
  PLANET names draw in the RACE-RAMP ink 0x13+4*T18[race] (race0 = 19 =
  (0,170,81)). WITNESS 79_crell_after.png MEASURED: row2 SHIP name WHITE
  (255,255,255) y318..324 x494..557 (94 white px x>=494, ZERO green px in
  the band); rows 0/1 PLANET names GREEN (0,170,81) y150..156 / 234..240
  x494.. — EXACT ship-white/planet-green SPLIT. THE SHIP ROW HAS ALWAYS
  DRAWN A NAME — WHITE. The t9h witness 'row-0 name band EMPTY' assertion
  tests green<5 only -> white name PASSES it (no witness contradiction).
GEOMETRY (witness, rows at 147+84r): BOTH arms name first-ink column x494
  (x-law: box.x0 476 + 18), y band rowbase+3..+9 (ship row2 318..324 base
  315; planet row0 150..156 base 147) -> y = box.y0(=rowbase-4, the t9J clip
  origin) + 7. SAME x AND y LAW BOTH ARMS — the +0x34/+0x24 ecx delta is the
  NAME FIELD OFFSET (ship rec+0x34 vs planet rec+0x24), NOT a y offset (the
  t9J 'y=[esp+0x60]+0x34' reading was an arg-slot misread: [esp+0x60] at the
  call = RECPTR slot [F-0x5c], ecx is the STRING ARG of 0x2fb38).
NAME SOURCE CENSUS (17 banks, all *.sav, kind x owner): rec+0x34 NEVER
  EMPTY (player kind4 3025 rows custom names 'Escutcheon B','Stradivarian';
  AI kind4 2397 rows ALL 'Medium' = t9K hull-name build law; kind5 cargo
  named too). THE PAINTER READS rec+0x34 FOR EVERY ROW KIND — the hull-name
  table is a BUILD-TIME naming law, NOT a paint-time law. => 'hull name
  always drawn' REFUTED (player ships show custom names) — the port CANNOT
  draw hullClass->hull-name for player ships without contradicting the
  corpus; the port name seam stays until OQ-019 carries a per-ship name.
PAINT ORDER unchanged (t9J F13): art -> flag -> NAME -> pips.

## F1e [superseded by F2]
Frame math (prologue 3 push + sub esp,0x34; caller 4 pushes): callee
[esp+0x44]=LAST push, +0x48=3rd, +0x4c=2nd, +0x50=1st. SHIP-ARM CALL 0x14f51
pushes (1st..4th) = (0, 0xff, 0xf, 0) => flags=0, INK=0xf (GREEN, palette
index 15 — matches the witness green name), screen=0xff, bound=0 (-> wrap
width = W+0x14 - W+0xc, the desc box width, at 0x2fba3). Registers:
eax=W=0x7d382, edx=0x12, ebx=7, ecx=rec+0x34 (NAME STRING, unconditional).
PUSH ORDER MATCHES THE tPOPUPLAYOUT BANKED CONVENTION (pushes flags, ink,
screen, bound; ui-runtime.md POPUP TEXT LAYOUT LAW) — ship row = (0, 0xf,
0xff, 0): LEFT-anchored, ink 15, default screen, box-width wrap. ebx=7 =
Y ANCHOR ADDED TO RECT y0 (tPROJNONE-proved: per-line draw 0x2f8a0 adds dy
to rect y0 at 0x2f94b; 0x2fb38 passes ebx as the y-delta constant).
THE NAME RECT: the call-site movsd x5 copies SURFACE DESC+8..+0x1c into
W+8..+0x1c (0x14f77 esi=[frame+0x78]=surface desc) — the text box comes from
THE ROW'S SURFACE DESCRIPTOR, NOT a static. Text rect fields +0xc/+0x10
(x0,y0 per tPROJNONE S23 clip cmps 0x2f973/0x2f98c) vs blit clip +0x4/+0x8
(t9J F1) are DIFFERENT FIELDS of the same 20-byte block: name x =
desc[+0xc]+edx(18), name y = desc[+0x10]+ebx(7). [inferred] desc[+0x10] =
rowbase-7 (308 at row2) vs clip desc[+8] = rowbase-4 (311, t9J flag fit) —
the 3-px split between box y0 and clip y0 reconciles the witness band
315..322 = rowbase exactly (flag top rowbase = clipy0+4; name top rowbase =
boxy0+7). x: flag x=477=clipx0+2 (t9J) -> clipx0=475; name first ink 494 =
boxx0+18+bearing -> boxx0 in 474..476, consistent. WITNESS FIT REQUIRED.
INK LAW: 0x2fb99 byte[[W+4]+0xf3] = ink byte = 0xf for ship rows (green);
planet arm passes ink 0xff (hi16 -1 -> 0xf3 DEFAULT path 0x2fb8f) — SHIP
NAMES ARE GREEN, PLANET NAMES DEFAULT-INK. [t9h witness: row-1 planet band
asserted GREEN (green>20) — CONTRADICTION pending: check whether 0xff ->
0xf3 default renders green anyway (0xf3 = the fnt.md default ink, which IS
the green text ink) — 0xf and 0xf3 both resolve green in the palette.]

## F1d [superseded by F1e]
(supersedes F1b; frame math: callee esp = caller-esp-at-call - 0x37).
0x2fb38(eax=draw-struct W, edx, ebx, ecx, pushes p1,p2,p3,p4):
  p1=[+0x44] SCREEN (0 in ship arm; bit7 of ITS BYTE gates the FILL leg
     0x2fb4c..0x2fb80: fill 20B desc+8 buffer via 0x5e940 to width p2.lo16
     (p2.hi16==-1 -> width [W+0x1c]));
  p2=[+0x48] INK (0xf here; INK==0xf3 DEFAULTS to [W+0x1c] at 0x2fb83..0x8f;
     p2.hi16==-1 -> ink 0xf3);
  p3=[+0x4c] TEXT STRING POINTER (ecx->[esp+8]->0x788ab strlen+heap clone);
  p4=[+0x50] WRAP-WIDTH override (>=1 wins; <1 -> W+0x14 - W+0xc; the 0 in
     the ship arm is OVERWRITTEN by the callee's own local edx=0x12 at
     0x2fb40 — THE WRAP WIDTH IS edx=0x12=18 px (!!) for the ship-arm call).
  edx=0x12: low byte = X-ANCHOR 18 (desc-relative); bit1 (2) set -> CENTRE
     x := x + (W+0x18 - W+0x10 - w)/2 (0x2fc71/0x2fc7c); bit4 (0x10) clear
     (block-right NOT taken); bit0 clear.
  ebx=7 = LINE PITCH delta per wrapped line (per-line draw 0x2f8a0 gets
     dx=[esp+0x18]=0, dy=[esp+0x24]=ebx=7; 0x2f941 add ecx,x / 0x2f94b add
     esi,7). NOTE: pitch 7 here, NOT the popup face-height+2 law (that is
     computed by the CALLER there; here the caller hardcodes 7).
  INK 0xf -> byte[font-lib-handle+0xf3] palette-index write at 0x2f914
     (font object +4 handle deref) — ink 0xf = PALETTE INDEX 15, the t9h
     witness green. 0xf3 is the DEFAULT ink (0x2f904 cx==-1 path).
SHIP-ARM CALL 0x14f51 decoded (5 pushes, frame math verified):
  eax=0x7d382 W | edx=0x12 X=18+CENTRE | ebx=7 pitch | ecx=rec+0x34 NAME PTR
  | p1=0 screen | p2=0xf INK15 | p3=y=[frame+0x8c]+0x34 (ROW-BASE Y + 0x34)
  | p4=0 (wrap-width local-overwritten to 18).
  THE FILL LEG FIRES (W+0 byte is ramp byte 0x46, bit7 clear?? -> 0x46&0x80=0
  -> FILL SKIPPED — recheck below) ...
  *** CRITICAL: 0x7d382 SITS INSIDE THE 256-B RAMP TEMPLATE 0x7d37e (t9J):
  the pip/flag helper 0x53e58 INSTALLS template[0x7d37e..] and CLOBBERS
  W+0x10..+0x1d with ramp bytes (0x7d38e..0x7d395 = 00 00 3c 00 / 00 38 07 00
  in the static image). PAINT ORDER SAVES THE PIP (name call 0x14f7c runs
  BEFORE the pip install 0x14fba+), BUT THE STATIC BYTES AT W+0x0/+0x4/+0xc
  (0x46, 0x300000, 0x38) CANNOT BE THE RUNTIME FONT HANDLE => THE ROW PAINTER
  PATCHES W = 0x7d382 (font handle + box) AT RUNTIME. PATCH SITE = THE OPEN
  PROBE. The t9J 'template IDENTITY' finding is CONSISTENT (its box fields
  were ramp bytes too; identity map held on the USED band 16..19 only).
Y-LAW ALREADY SOLID: name y = rowbase + 0x34 (52) for SHIP rows, +0x24 (36)
for PLANET rows — WITNESS-CONSISTENT: row2 base 263 -> 315 = the 'Escutcheon
B' band y315..322 (7 rows = pitch 7, 8-px font); row1 planet 195+36=231 =
the t9h green-name band assertion y231..243. row pitch 84.
NAME SOURCE LAW (the R4 keystone): ecx = rec+0x34 UNCONDITIONAL — the painter
NEVER consults the hull-name table DAT_00078484+hull*0x14 nor byte[rec+0x31];
AI ships' rec+0x34 ALREADY HOLDS the hull name (t9K: 360/360), player ships
hold the CUSTOM string ('Escutcheon B' in the witness). The hull-name table
is a BUILD-TIME naming law, not a paint-time law.

## F1b [superseded by F1d — kept for the misread trail]
0x2fb38(eax = ARG4 = X | flags<<16 (low byte = x, bit7/1/4 flags),
        edx = ARG5, ebx = LINEH, ecx = STRING,
        push1 = Y, push2 = A7, push3 = WIDTH-ARG, push4 = A8(->desc+0xf3)).
Ship arm call 0x14f51 pushes (0, 0xf, y, 0) with eax=0x7d382 edx=0x12 ebx=7
ecx=rec+0x34:
  ARG4 = 0x7d382  -> x = 0x82 = 130? NO — read the branches: bit7 test at
  0x2fb52 reads byte[ARG4] (desc+0 flags byte) ... ARG4 IS THE DESCRIPTOR for
  the flag/width tests AND ITS LOW HALF IS NOT USED AS X; X comes from
  ARG5 LOW BYTE (0x12=18) at 0x2fcb1->esp+0x4 (x path: bit1/bit4 of ARG5's
  HIGH byte? NO — 0x2fc71 al=ARG5&1 centre-left, 0x2fc95 ARG5&4 centre-right,
  else x=ARG5 low = 18). [VERIFY against 0x2fcb1 semantics below]
  LINEH = 7 ( ebx; ARG6==-1 fallback 0xf3 NOT taken since ARG6=y != -1)
  width: 0x2fb59 taken iff byte[desc+0] bit7 set: ARG5-hi==0xff? (0x12 hi=0 ->
    no) -> width = ARG5?? else ARG5-hi==-1 -> [desc+0x1c]; else width=ARG5.
    ** the WIDTH-ARG (0xf) sits at callee [esp+0x4c] = ARG6 — re-read below.
  [desc+0xf3] = byte ARG8 (0 here; the 0xf3 write at 0x2fb8f is DEAD —
    overwritten at 0x2fb9d unless ARG6-hi==-1).
STRING HANDLING: 0x788ab(ecx) = strlen+1 heap copy (0x786a4 alloc); wrap loop
0x2fbba..0x2fc35: newline -> forced break (+1 line); width cap -> break at
LAST SPACE (0x2fc2b tracks last ' ' — word wrap, not truncation); per-line
draw via 0x2f8a0(desc, x, y?, line, xoff?, -2, ink?) at 0x2fd30 with the
-2 sentinel -> ink = [desc+0xf3]-default path.
X-FORM: ARG5 low 18 -> x = 18 desc-relative (NEITHER centring flag set for
the ship arm; bit1/bit4 branches at 0x2fc71/0x2fc95 use desc+0x10/+0x18 and
desc+0xc/+0x14 for centring — NOT taken with 0x12).
WITNESS CROSS-CHECK: pip0 x492 = desc-origin + 18 (t9J F4) => name x should
be desc-origin + 18 + glyph-left-bearing = 494 (name first INK column t9J)
=> CONSISTENT (2-px bearing inside the 8-wide pip cell vs name glyph box).
OPEN: exact desc 0x7d382 field values (font ptr [0], [4], [0xc]/[0x10],
[0x14]/[0x18], [0x1c], [0xf3]) from a banked save; y-form ([esp+0x4c] = y,
per-line advance = LINEH 7).

## F1c [measured capstone] — CALLER OF fn 0x14bc0 (0x164ee, list driver):
arg2 = [ebp+0xac] (surface), arg3 (ecx) = 0 (y base 0 for this driver),
arg4 (esi) = 0xb (planet arm, type 2/3 rows at [ebp+0xb9]==2) or 0x13 (ship
arm); row record ptr = [ebp+0xb5] copied to [esp+0x28]?? -> NOTE the driver
copies 20 B from [ebp+0xb5]+4 to [esp+0x28] (0x16491 movsd x5) — THE SAME
20-BLOB COPY the fn-0x14bc0 name path makes from [esp+0x88] (=fn arg4, the
ROW RECORD COPY at [esp+0x28]): the movsd x5 source IS the row-record copy,
so the name painted = rec[0x34..0x47] (20 B) FROM THE LIVE ROW RECORD, and
the movsd copy into desc+8 is a SECONDARY buffer write (desc buffer field
0x8..0x13 gets the same 20 B; the callee then draws from ecx = rec+0x34
directly via the 0x788ab heap copy — the desc+8 copy feeds 0x2fb7b's
0x5e940 path which is SKIPPED here (ARG5-hi != 0xff)).

## F1 (superseded) — callee 0x2fb38 ABI/frame
push esi/edi/ebp + sub esp,0x34: eax=desc->esi; [esp+0x1c]=edx; [esp+0x10]=ebx;
[esp+8]=ecx. Params (post-push esp): [0x44]=arg1 desc, [0x48]=arg2, [0x4c]=arg3,
[0x50]=arg4 lineh, [0x54]=arg5, [0x58]=arg6 y, [0x5c]=arg7.
Flag byte = byte[desc+0]: bit7 set (0xff here) -> if arg5(=[0x54]) hi16 != 0xff
call 0x5e940(desc+8, arg5) [0x54=0 -> SKIPPED]; [0x54] hi16 == -1 -> width =
[desc+0x1c] else width = arg5 low16 (0xf=15 here). [0x48] hi16 == -1 ->
[0x48]=0xf3. [desc+0xf3] = byte arg3 (0x12). If arg4 < 1: arg4 = [desc+0x14]-[desc+0xc].
String buffer = call 0x788ab(arg2). Word-wrap loop (space/newline break, width
cap) -> then 0x2f824(desc) + 2 * lines. BODY CONTINUES past 0x2fc5e — TBD.


## F3 [MEASURED — INK LAW, value-level proof] — The two name calls push
## (1st->4th) (0, 0xff, X, 0) where X is THE ONLY DIFFERING PUSH: ship arm
## X=0xf CONSTANT (0x14f6b); planet arm X = [frame+0x4c] lo = 0xf3 default
## OR 0x13+4*T18[race] (0x14c7d/0x14cbf, T18=byte[0x12e18+494r], save 60.sav
## T18=[0,1,6,2,1,0,0]). THE CALLER 0x2fb38 WRITES THE INK BYTE at
## 0x2fb96..0x2fb9d: byte[[W+4]+0xf3] = dl from the INK slot, DEFAULT 0xf3
## when the ink word == -1 (0x2fb83..0x2fb8f) — the tPOPUPLAYOUT-banked
## 'ink -1 -> 0xf3' law. VALUE-LEVEL IDENTITY PROOF (decisive): ship X=0xf =
## palette 15 = WHITE (game.pal[15] 6-bit (63,63,63) -> (255,255,255)) =
## witness row-2 name colour EXACT (94 px (255,255,255) x>=494, ZERO green);
## planet race-0 X=0x13 = palette 19 = (0,170,81) = witness rows 0/1 name
## colour EXACT (61/72 px). The exact callee stack-slot NAMES of the other
## three pushes (flags/bound/screen) were NOT fully re-derived this session
## (tPOPUPLAYOUT + tPROJNONE bank the convention: flags push with
## justification bits 0x2fc53..0x2fcb5, bound<1 -> box width W+0x14-W+0xc at
## 0x2fba3, both consistent with the observed left-anchor + box-width wrap);
## irrelevant to the port law — geometry is witness-anchored (F5).
GEOMETRY: name first-ink x494 BOTH arms (box.x0 476 + X anchor 18; t9J x-law
494 CONFIRMED as the name column, not a mis-attribution); name y band
rowbase+3..+9 (ship row2 318..324 base 315; planet row0 150..156 base 147,
row1 234..240 base 231) = box.y0(rowbase-4, t9J clip origin) + ebx 7. Glyph
band 7 rows tall (8-px face, first ink row +3). THE +0x34/+0x24 ecx delta is
PURELY THE NAME FIELD OFFSET (ship rec+0x34, planet rec+0x24) — BOTH ARMS
COPY THE SAME 20-B DESC BLOCK (surface desc+8..+0x1c -> W+8..+0x1c, 0x14f77/
0x14cf3 esi=[F-0x14]) so box.x0/y0 are ROW-IDENTICAL: the witness x494/y+3
identity across arms IS the confirmation. WRAP = box width (W+0x14-W+0xc via
bound arg 0), greedy word-wrap at last space, line pitch face-height+2
(0x2fc42). PAINT ORDER art -> flag -> NAME -> pips (t9J F13).

## F6 [CLOSED] — R4 VERDICT: THE PER-SHIP NAME LAW IS FULLY MEASURED:
  name string = rec+0x34 (ship rows; rec+0x24 planet rows), UNCONDITIONAL;
  ink ship 0xf WHITE / planet 0x13+4*T18[race] (race0 green 0x13);
  x = 494 (row-anchored 476+18), y = rowbase+3, wrap box-width, pitch fh+2.
PORT DECISION = MODEL-BLOCKED (the assignment's named honest-negative
branch): the port's ShipInTransit carries NO name datum (GAP ROW 16,
t256c) and the corpus REFUTES any name-less default (F4: player ships are
never unnamed, never hull-named — custom strings the aggregate model has no
source for). Drawing hullClass->'Enormous' on player rows would CONTRADICT
the witness ('Escutcheon B'), so the port keeps drawing NOTHING on ship
rows — now with a CITED reason (the law needs per-ship custom-name state =
OQ-019 territory), not an RE gap. S3b -> fully closed at the RE level;
R4 ledger status = CLOSED-MODEL-BLOCKED (law banked, port seam named,
OQ-019 owns the name datum). Planet-row ink refinement (race ramp 0x13+
4*T18 vs the port's constant kSysNameGreen) is a REAL port delta but T18
is RUN-VARIABLE (t9J census: varies at races 4/11) -> porting it needs the
save-read T18 path; logged as the S3c candidate, NOT done this iteration
(port currently green = race-0-correct, the witnessed case).

## F7 [CITATION FIXES] — t9J F0 'y=[esp+0x60]+0x34' was an arg-slot misread
([esp+0x60] = RECPTR slot; +0x34 = name FIELD offset on the STRING arg ecx);
t9J band y315..322 measured 3 rows low (true name band 318..324, 315..317 =
flag rows). tools: scripts/tSYSSCR9l_esp.py (esp-tracked disassembler,
reusable for every arg-slot-misread re-audit).
