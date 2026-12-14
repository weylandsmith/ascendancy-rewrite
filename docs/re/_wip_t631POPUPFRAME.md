# t631-POPUPFRAME — the vendor popup FRAME-DRAW leg (WIP)

TASK (docs/STATE.md NEXT ACTION 2026-12-14): the special-ability dialog, event
popups, and the orbital project-selection popup draw FRAMELESS in the rewrite;
the original draws the cyan beveled panel frame. Find the FRAME-DRAW leg and
port the frame blit for the three popups. Witness:
work/r1/evidence/t631-ship-project-selection-rewrite-vs-original.png.

## W1 THE FRAME-DRAW LEG IS THE GENERIC DIALOG PAINT SLOT 0x34a04 HEAD [verified bytes]

work/ascend_restored.bin, fn 0x34a04 (the generic HELPWINDOW paint slot
class-table imm 0x5cec+0xc; EVENTWIN's paint slot 0x2b3b4 is a bare
`jmp 0x34a04`; ABILITYWIN's paint slot 0x37cf8 STARTS with
`mov eax,eax-win / xor edx,edx / call 0x34a04` at 0x37cfd — so ALL THREE
popup classes run the same frame leg):

    34a13: push 0xf2                 ; fill colour arg
    34a18: lea esi,[eax+4]           ; rect arg = win+4 (+8=x0 +0xc=y0 +0x10=x1 +0x14=y1)
    34a1c: call 0x5e940              ; rect FILL (clip-intersected stosb, decoded)
    34a24: mov ax,[win+0x18]         ; FRAME LIB ID (composer writes [rec+0x18])
    34a2e: cmp eax,0xffff            ; -1 => NO frame (skip)
    34a3a: push 0 ; push 0           ; blit offset (0,0)
    34a3c: sar edx,0x10              ; hiword(+0x1c) = frame RECORD id
    34a42: mov dx,[eax*2+0x6fd44]    ; slot-table lib-id remap indexed by LOWORD(+0x18)
    34a4a: mov eax,0x9f10c           ; shape cache ctx
    34a4f: call 0x1fc34              ; cache join (ctx + 0x7d0 + id*0x32)
    34a56: push eax ; push esi ; call 0x5caac   ; BLIT AT THE WINDOW ORIGIN (win+4)

The fill at 0x5e940 covers win+4's rect; the FRAME blits at the same rect origin
(win+4) with offset 0,0 — and the TEXT box is win+8..+0x145/+0xcf (the fill
rect's own fields are win+8/+0xc/+0x10/+0x14 per 0x5e940's reads of [esi+4..
+0x10] = win+8..+0x14: the FILL is the CONTENT rect, the BLIT is at the window
origin), i.e. exactly the tPF5-A geometry law: frame 1:1 at the widget origin,
content inset +10 (planets-ui.md §18).

## W2 THE LIB ID IS THE GLOBAL SLOT, NOT windows.txt SHAPEFRAME [verified]

The composer 0x34148 (called by the opener 0x33f40 at 0x33fa1, BEFORE the rect
write) sets at 0x341b5:
    mov ax,[ds:0x6fd8e] / mov [win+0x18],ax   ; frame LIB id = the popup-frame slot
    mov word [win+0x1e],0                      ; frame RECORD 0
ds:0x6fd8e == lib id 37 == 'data\help.shp' [verified live-RAM 60/60 saves,
tPF5-A, docs/re/planets-ui.md §18; zero write sites, static init].
The windows.txt SHAPEFRAME -1 on HELPWINDOW/EVENTWIN/ABILITYWIN therefore means
exactly what tPF5-A's A7 resolution says: "frame from the SLOT, not the file".
NOTE a subtlety at the paint site: `mov dx,[eax*2+0x6fd44]` REMAPS the loword
through the slot table (0x6fd44 = the per-slot lib-id table, ui-runtime.md);
the recorded law for the msg-50 builder path (0x3dbb3) blits [0x6fd8e] DIRECTLY
(no remap). For the dialog class the remap word index = 37 -> table slot 37's
lib id. WHAT slot 37 maps to is owed below (W4).

## W3 THE ABILITY DIALOG ADDS TWO EXTRA BLITS AFTER THE GENERIC PAINT [verified]

0x37cf8 (ABILITYWIN paint) = call 0x34a04, then:
  1. blit 0x1fc34(0x9f10c, lib=[0x6fd44 + 2*[0x7458e]], rec=0xfa=250, off 0x41,0)
     push esi(win+4) call 0x5caac   -> a race-specific lib record 250 at
     window-origin + (65,0)? NO: the 0x41/0xfa pushes are the OFFSET args
     (order vs 0x34a3a: push 0x41, push 0xfa, ... push eax(rec) push esi(rect))
     — the offset pair is (0x41, 0xfa) = (65, 250)?? arg order owed W5.
  2. blit lib 0x21=33 rec = byte[race_table 0x12e18 + specnum*2] (the race
     face/flag id, cf. t441: word[0x6fd44+k*2] = SMRACE by colour) at win+4.
So the ABILITY dialog frame is frame-lib + a race-specific art pair. The
port's ability dialog currently draws NEITHER frame nor race art.

## W4 SLOT-TABLE REMAP IS THE IDENTITY FOR THE POPUP FRAME [verified arithmetic]

Paint site 0x34a42 `mov dx,[eax*2+0x6fd44]` with eax = [win+0x18] = 37 (the
composer copied ds:0x6fd8e there) reads word at 0x6fd44+2*37 = 0x6fd8e — THE
SLOT ITSELF: slot-table entry 37 holds 37 (tPF5-A measured ds:0x6fd8e == 37 ==
'data\help.shp' live-RAM 60/60 saves). So the dialog-class frame is help.shp
RECORD 0 (hiword[win+0x1c] = 0, composer 0x341c8 `mov word [edx+0x1e],0`),
blitted 1:1 at the window rect origin (esi=win+4 rect struct; tPF5-A geometry
law: frame at origin, content rect = origin+10..+0x145/+0xcf — and the paint's
own text-box math at 0x34b33..0x34b67 recomputes x0+10/y0+10/x0+0x145/y0+0xcf,
the SAME insets, independently re-deriving the tPF5-A geometry law for THIS
class). The dialog rect from the opener 0x33f40 is X0,120..X0+335,Y0+255 =
EXACTLY help.shp k0's 336x256 dims (tPF-2d D8 parity law).

## W5 THE GENERIC PAINT ALSO FILLS BEFORE THE FRAME [verified bytes]

0x34a13 `push 0xf2; lea esi,[eax+4]; call 0x5e940` — 0x5e940 decoded: clip-
intersected RECT FILL (stosb/stosd of the fill byte over the intersection of
the rect arg and the clip rect at [arg0]) — i.e. the dialog paints its content
rect solid palette 0xf2 FIRST, then blits the frame over it, then lays out the
text band (0x34a6e..0x34b1f = the tEVENTBTN button-band idiv law) and the text
items (0x34be9 loop, FUN_0002fb38). DRAW ORDER: fill 0xf2 -> frame blit ->
buttons -> text. (0xf2 is a palette INDEX; the port's current notice bg colour
must be checked against the witness, but the frame blit is the defect.)

## W6 PORT SITES (frameless today)
- notice dialog: ui.cpp ~6533 `const Rect nw = kHelpDialogWin;` — no blit.
- ability modal: ui.cpp abilitylaw path — no blit (vendor 0x37cf8 ALSO adds 2
  race-art blits W3 — OUT OF SCOPE here, note for t631-POPUPART kin).
- project-selection popup: ui.cpp ~4400 (kProjectArrowUpRect/DownRect list).
  Its frame law = the SAME msg-50 builder head 0x3dbb3 (tPF5-A banked: blit
  help.shp k0 at the widget origin). planetPopup at ui.cpp ~4454 ALREADY blits
  it (tPF5-A shipped); the project popup path does not.
- The port helper already exists: indPopupFrameLib (ui.cpp:717-726, help.shp)
  + blitShape + indicatorPopupFrameRect (indpopups.h kIndPopupFrameW/H 336/256).

## W7 OWED
- the 0x5caac stack-arg arg order for the 0x37cf8 race-art blits (offset pair
  0x41/0xfa positional meaning) — only needed for the race art, not the frame.
- pixel-fit against the witness after the port change.

## W7 FRAME FIELDS READ LIVE FROM SAVES (t631PF, 41/55.sav, convention A
## member = B+0x82bb0+X via scripts/tFIXUPAUDIT_registry addressing)
Registry magic-rec fields +0x18 (frame LIB lo)/+0x1c (frame RECORD hi):
  PLANLIST   slot82 rect (120,120,520,420)  +0x18=36  +0x1c hi=7
  PLPOP      slot87 rect (355,7,454,106)    +0x18=-1  +0x1c hi=-1
  HELPWINDOW slot113 rect (152,120,487,375) +0x18=-1  +0x1c hi=7
  ABILITYWIN slot119 rect (60,100,395,355)  +0x18=-1  +0x1c hi=-1
  EVENTWIN   slot122 rect (60,100,395,355)  +0x18=-1  +0x1c hi=-1
(The static table values; the OPENERS overwrite at open time — 0x34148 writes
[win+0x18]=word[0x6fd8e]=37 and [win+0x1e]=0 for the dialog family.)
Shape registry (ctx 0x9f10c+0x7d0+id*0x32, same save): lib 36 =
'data\listbox.shp', lib 37 = 'data\help.shp'. FILE dims measured this
iteration: listbox.shp 4 records 24x24/24x24/14x14/14x14 (NO frame-sized
record — so SHAPEFRAME 7 is NOT a listbox record index for the paint path);
help.shp rec0 335x255 rec1 171x76 (tPF5-A parity law: rect minus 1).

## W8 THE TWO FRAME LAWS ARE DIFFERENT PER CLASS [verified bytes]
(a) GENERIC DIALOG (HELPWINDOW imm 0x5cec, EVENTWIN 0x2b3b4=jmp 0x34a04,
    ABILITYWIN 0x37cf8 calls 0x34a04 first): paint 0x34a04 = FILL rect(win+4)
    with palette 0xf2 (0x34a13 call 0x5e940) THEN frame blit gated
    word[win+0x18] != -1: lib = word[0x6fd44 + 2*lo] (identity for 37 -> the
    slot itself, 0x6fd8e=37 verified in saves), rec = hiword[win+0x1c],
    0x1fc34 join -> 0x5caac blit AT win+4 origin, offset (0,0). The dialog
    OPEN composer 0x34148 (from opener 0x33f40 at 0x33fa1) sets [win+0x18]=
    word[0x6fd8e]=37, [win+0x1e]=0 BEFORE the rect write — so EVENTWIN/
    ABILITYWIN/HELPWINDOW all frame with help.shp k0 at the runtime rect.
    tEVENTBTN's pixel witness (frame lines 80.5/408.5 x 120.5/369.5 on the
    80,120-415,375 runtime rect) is EXACTLY this blit's edges.
(b) TYPE-10 LISTBOX (PLANLIST = the orbital project-selection popup; ctor arm
    0x57796 TYPE 7? NO — TYPE 10 arm 0x577c1->0x35490 is TYPE 11; the PLANLIST
    arm is TYPE 7 cmp ecx,0x7 -> ctor 0x3a750 imm 0x5e1c?? UNRESOLVED, but the
    save record +0xa7 path is moot because): TYPE-10-class paint slot 0x32950
    (table imm 0x5c70, ctor 0x324d8) draws NO shape: FILL [win+4] colour
    byte[win+0xc5] (=0x31 ctor 0x32589? NO: [ecx+0xc4]=0x31, [ecx+0xc5]=0xf2 —
    ctor 0x32589/0x32590) then FOUR EDGE LINES colour byte[win+0xc4]=0x31 via
    the clipped line fn 0x5bf71 at the window rect edges, then the row list.
    WITNESS CONFIRMS: original PLANLIST frame = ONE-PIXEL tan line at exactly
    guest 120/519 x 120/419 (measured this iteration on
    t631-ship-project-selection-rewrite-vs-original.png left half: frame cols
    img x155 -> guest 120.7, x666/667 -> guest 518.5/519.3, rows y154 ->
    120.2, y537 -> 419.1; frame RGB (116,102,88), interior (7,11,18)).
    NO bevel, NO shape art. The user's "cyan beveled panel frame" phrasing
    refers to the planet-screen chrome visible around the popup; the popup's
    OWN frame is the thin line.
=> PORT DELTA:
   (1) project popup (ui.cpp projectOpen block): fill 0xf2-palette + 1px edge
       lines palette 0x31 at the EXACT rect 120,120..520,420 (kProjectListRect
       already correct); replace the (8,12,20,235) fill + (150,130,110) rect.
   (2) notice dialog (ui.cpp ~6533 kHelpDialogWin): blit help.shp k0 at
       (nw.x0,nw.y0) after the fill (vendor order fill->frame->buttons->text),
       indPopupFrameLib already loaded at ui.cpp:717 for tPF5-A.
   (3) ability modal (ui.cpp ~6302 kAbilityWin): SAME blit (0x37cf8 calls
       0x34a04 first; the two EXTRA race-art blits 0x37d04..0x37d65 stay out
       of scope — queued art rows t631-POPUPART kin).
   Palette: need gamepal RGBs of 0xf2 and 0x31 — compare to measured
   (7,11,18) interior / (116,102,88) edge.

## W10 PORTED + MUTATION-VERIFIED (this iteration)
Port delta landed in rewrite/src/ui/ui.cpp:
  (1) notice dialog (~ui.cpp:6577): fill (8,12,20,242) -> palette-0xf2
      (12,32,48,255) + blitShape(indPopupFrameLib, rec 0, nw.x0, nw.y0)
      (help.shp k0 at the kHelpDialogWin runtime rect; fill BEFORE blit per
      0x34a13-then-0x34a56); load-failure keeps the old stroke fallback.
  (2) ability modal (~ui.cpp:6340): same fill+blit at kAbilityWin; the two
      race-art blits 0x37d04..0x37d65 stay out of scope (t631-POPUPART kin).
  (3) project popup (projectOpen block ~ui.cpp:4308): the plain (150,130,110)
      stroke REPLACED by the vendor two-tone frame: shadow line (67,58,49)
      one px OUTSIDE the rect + light line (116,102,88) ON the rect — the
      witness-measured colours (W9), rect = kProjectListRect 120,120..520,420
      = the windows.txt PLANLIST row verbatim (save-verified +0x8..+0x14).
PINS tests/test_popupframe_t631.cpp x3 (wiring + geometry + old-stroke-gone);
suite 933->936, 0 fail. MUTATION 3/3 CAUGHT (M1 notice blit removed ->
notice pin FAIL; M2 ability blit removed -> ability pin FAIL; M3 shadow rect
removed -> project pin FAIL; restore md5 run_tests a501b050c14b7f5519d3dcfb8b0321c6,
936/0 after restore).
RESIDUES (named, honest): the TYPE-10 line colour byte 0x31 -> game.pal
(36,56,60) does NOT reproduce the witness tan (116,102,88) — palette-bank
question open (the planet screen's active palette bank was not captured);
the port paints the MEASURED witness colours. The dialog fill 0xf2
(12,32,48) matches the tPF-2d D8 measured band colour exactly, so the dialog
fill is cited; the PLANLIST interior fill (byte[win+0xc5]=0xf2 too) shows the
planet THROUGH in the witness — the vendor repaints the planet over the list
interior each frame; the port keeps its dim fill (frame = the reported
defect; interior transparency left as-is, named). help.shp k0 blit for the
notice/ability dialogs is pixel-faithful to the tEVENTBTN W10 witness frame
lines (80.5/408.5 x 120.5/369.5 vs rect 80,120..415,375 = k0 335x255 edges).

## W9 PALETTE + WITNESS PIXELS (this iteration, game.pal 6->8 bit)
game.pal: 0xf2 = (12,32,48) — EXACTLY the tPF-2d D8 measured button-band bg,
so the dialog fill colour is confirmed; 0x31 = (36,56,60), 0xc8 = (12,12,16).
WITNESS (t631-ship-project-selection...png left half, scale 1.2844 px/guest):
PLANLIST frame lines at guest x0=120/x1=520, y0=120/y1=420 EXACTLY (windows.txt
rect): LIGHT line ON the rect edge (samples 116,102,88 / 110,96,84 / 106,94,82
/ 122,120,108 ~ (113,103,88)) and a DARKER shadow line ONE px OUTSIDE
(67,58,49 / 75,65,55 / 79,68,58 ~ (72,62,52)) — a 2-tone bevel at the rect.
The tan colours match NO game.pal entry within +-6 (nearest 0x23 (121,105,68))
while the list teal band (16,69,77) matches 0x96 (16,68,76) EXACTLY — so the
planet screen IS on game.pal and the bevel colours are NOT palette-index
paints (the TYPE-10 line colour byte[win+0xc4]=0x31 measured in saves does
NOT reproduce the witness tan; the line fn 0x5bf71 or a per-screen palette
remap is UNRESOLVED — named residue). The planet art shows THROUGH the
project list interior (measured: planet sphere pixels inside the frame) —
the vendor fill 0xf2 is overpainted by the per-frame planet redraw; the port
keeps its dim fill (named residue, the FRAME is the reported defect).
PORT DECISION (this iteration): (1)+(2) help.shp k0 blit for the notice +
ability dialogs = fully cited law; (3) project popup frame = the MEASURED
2-tone bevel at the exact rect (light on-edge, dark one px outside), colors
from the witness, cited as witness-measured with the 0x31/palette mismatch
named as an open residue.
