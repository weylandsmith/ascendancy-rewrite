# tSYSSCR-4 — S2b HEADER SUN DISC: GLOW-ROUTINE TRACE (working log)
Task: docs/STATE.md NEXT ACTION (2026-12-01). Acceptance = cited glow-routine
call law reproducing the 14x14 header disc at x482..495 y15..28 (t338), OR an
honest negative (the named call pair provably draws elsewhere) keeping S2b
open with a narrowed census.

## F0 — THE NAMED LEAD IS REFUTED AT THE FIRST BYTE (disasm 0x283e4..0x28422)
tSYSSCR-3 F7.3 named the S2b lead as "the sun-lift call pair 0x2840f/0x28419
(into FUN_00053374 family)". Ghidra disassembly (ascend_restored.bin) shows
0x2840f/0x28419 are NOT in the state-16 paint fn and are NOT a sun lift:
  000283e4 PUSH EBX / SUB ESP,4 / MOV EBX,EAX / ADD EAX,0x172 / CALL 0x29740
  000283f4 FLD float [ESP+0xc] ; FMUL float [0x0009f108]   <- RADIAN FACTOR
  000283fe LEA EAX,[EBX+0x14e]                             <- VIEW MATRIX
  00028407 CMP EDX,-1 / JNZ 0x28416
  0002840f CALL 0x00053584   (edx==-1: mixes x,z = WORLD-Y rotation)
  00028419 CALL 0x00053554   (else:      mixes y,z = WORLD-X rotation)
  0002841e ADD ESP,4 / POP EBX / RET 0x4
This is EXACTLY the already-NAMED ORIENTATION WRITER banked at
docs/re/_wip_tNGS.md:221-222 ("fmul [0x9f108] (radian factor) -> edx==-1 ?
FUN_00053584 : FUN_00053554 on MATRIX lea eax,[win+0x14e]. THE ORIENTATION
WRITER, NAMED") — the camera DIAL rotation writer (L/R = world Y, U/D = world
X), a separate function ending RET 0x4, not part of the paint path and with no
drawing side effect (it mutates the view matrix only). The pair calls the
ROTATION helpers 0x53554/0x53584, not the pinhole 0x53374.
CONCLUSION: the "sun-lift" reading was a mislabel; S2b's glow-routine lead as
stated is DEAD. S2b must be re-derived from the child-widget paint tree, not
from this call pair. (Ghidra decompile of FUN_000284bc, the real item
projector, confirms it projects item kinds 0/1/2/5 only — no sun-disc blit,
no radius/ramp argument anywhere in it.)

## F1 — HEADER DISC PIXEL MAP MEASURED (t338 capture, palette law (v<<2)|(v>>4)
exact, 0 unmapped px in the box). Disc = 14 px diameter disc centred
(x=489.5, y=21.5), bbox x482..496 y15..28. RADIAL RAMP (core->rim), dithered
in adjacent-index PAIRS: core 15 (white, 3px row y20/22) -> 87/228/85 -> 230/
84 -> 231/119 -> 232 -> 233/83 -> 82 -> 117/118 -> 115/65/113 rim on bg 200/
196. Row y21 through the centre (x484..497): 82 232 232 231 85 87 87 87 87 228
230 119 232 82 — a SYMMETRIC profile. Row y16 (top): 113 82 83 232 119 233 233
83 117 113. This is a procedurally-shaded radial ramp with a 2-level dither,
NOT a sprite (no shp record matched it, tSYSSCR-3 F5 census; a sprite could not
have per-pair dithering of ADJACENT ramp indices). Ramp index families
{15,87,86,228,85,230,84,231,119,232,233,83,82,117,118,115,65,113,81,215,216,
114,122,126,128,79,40} — core white 15, mid 82..87+228..233, rim 113..118.

## F2 — MEASURED DISC PIXEL MAP + SYMMETRY (t338, exact palette law)
Index grid x480..499 y13..30 measured with the CITED law live=(v<<2)|(v>>4)
(0 unmapped px in the box — the earlier tSYSSCR3 "unmapped" scare was MY x4
floor law in an ad-hoc script, not the capture). Disc = radius ~7 px centred
(489.5, 21.5). Radial profile (r -> index set): r0 15/87; r1 15/87; r1.5
79/122/228/15; r2 79/85/86/87/126/228; r2.5 85/122/229/230; r3 84/85/122/230/
231; r3.5 84/119/128/230/231/232; r4 84/119/229/231/232; r4.5 118/119/231/232/
233; r5 83/118/119/232/233; r5.5 82/83/117/118/119/215/232/233; r6 40/83/117/
118/119/232/233; r6.5 65/81/82/83/113..118/233; r7 40/82/113/114/115/117/215/
216; r7.5 65/115/116/117. Monotone radial ramp in ADJACENT-INDEX PAIRS
(82/232, 83/233, 84/230/231, 85/87/228, core 15) — a dithered ramp, not a
noise field.

## F3 — THE SCALED BLITTER CAN BLIT THROUGH A COLOUR TABLE (tSYSSCR-3's
ramp-map model is EXPRESSIBLE, so the S2b census negative is NOT decisive
against a sprite). FUN_0005d5a1 decompile (ascend_restored.bin): the scaled
path begins with FUN_0005e940(&local_2c,0xff) (fill) and, when flag bit0 is
SET, blits via FUN_0005cf96 (the TABLE-MAPPED blit — FUN_0005cf77 installs the
table, 6 callers); when bit0 is CLEAR it blits RAW via FUN_0005caac. The
state-16 emblem blit at 0x2837d pushes 0x48c44 as the table argument and, in
the slot==-1 branch (0x28324..0x28344), FIRST installs a table
0x48c33+0x1600 = 0x4a233 via 0x5cf77. THE EMBLEM PATH IS A TABLE-MAPPED,
PER-RACE-COLOURED BLIT — the same mechanism that could paint a source sprite's
indices onto the MEASURED GLOW RAMP {82..87,113..119,228..233,15}.

## F4 — THE 0x28264 "EMBLEM PAINTER" IS RICHER THAN tSYSSCR-3 READ IT
Full disasm 0x28262..0x283e2: per-race loop over the race table stride 0x1ee
from 0x12e16 (byte +2 = record, byte +0x1e-ish = colour), slot WORD read is
[word 0x6fd44 + EDI] where EDI = 4 + 4*race (0x282bd MOV EAX,[EDI+0x4846a]) —
i.e. a PER-RACE SLOT TABLE, not the single [0x6fd86] tSYSSCR-3 cited (0x6fd86 =
0x6fd44+0x42 = race 16's entry — the LAST race, which is why it looked like one
slot). Two blits per race: 0x2837d FUN_0005d5a1 scale 0x10000 with table
0x48c44 (or the installed 0x4a233 variant when slot==-1) and 0x283cd
FUN_0005caac raw. Static slot words at 0x6fd44..0x6fd86+ are ZERO in the
restored image (runtime lib-table fixups), so WHICH LIB the header disc's slot
resolves to is RUNTIME-RESOLVED — the static census over .shp files could not
have seen it. THE STANDING HYPOTHESIS NARROWS TO: the header disc = a sprite
from the runtime-resolved slot lib, blitted through the race-colour table.
NOTE the slot family at 0x6fd44 is the SAME table the S3 list-sphere painter
uses ([0x6fd44+2*state], tSYSSCR-3 F6) — one lib slot table, several screens.

## F5 — NO windows.txt WINDOW COVERS THE DISC (census of all 133 window
blocks: only SHIPDESSCREEN/WEAPONS 485,7-515,37 (state 1 8) covers (489,21)).
State-16 windows: BatModeWnd 7,7-465,472 (left field) + BatControlWnd rect
0,0-0,0 (runtime-sized) + buttons y>=55. The disc at x482..496 y15..28 is
CODE-DRAWN by the state-16 paint fn, not a child-window shape. Backdrop
rec0 paints ZERO px in the header band (tSYSSCR1 F4) — consistent.

## F6 — STATE-16 PAINT-FN CALL CENSUS (all E8 rel32 targets in
0x26b8f..0x28e6e, script output): the only DRAW calls are 0x5caac (x2:
backdrop 0x26f10 slot [0x6fd52+2*batmode] rec0 @(0,0x150); emblem-raw 0x283cd),
0x5d5a1 (0x2837d emblem scaled+table), 0x5cf77 (0x2833c table install),
0x53dd8 x2 (0x26f2f mode edx=8 colour byte [0x6775] = divider ramp; 0x27f14
edx=3 colour [0x7458e] = raceflag — t417 laws), 0x2fb38 x7 (text), plus
0x56374/0x56434/0x5669c/0x56730/0x56ad4/0x56ca4/0x56d1c/0x56d8c/0x5a1e4/
0x5bf71/0x55208/0x55240/0x5526c/0x5eedc (window-mgr/text/box helpers — 0x55208
= FUN_0005b732 popup-slot allocator, NOT a draw). NO other shape/glow blit
exists in the paint fn: S2b's source is EITHER the emblem blit 0x2837d (F4,
runtime slot + colour table) OR a child-window paint outside this fn.

## F7 — PAIR-DITHER RESCORE: THE tSYSSCR-3 S2b CENSUS WAS NOT DECISIVE AGAINST
A SPRITE (scripts/tSYSSCR4_sundither.py). The measured disc alternates index
PAIRS from three families {82..87}, {113..119}, {228..233} + core 15/87 (F2).
tSYSSCR-3's ramp-map model = per-source-index MAJORITY (single value per
source index), which caps any dithered-sprite fit near ~50% — its reported
best WAS 49.7%. Re-scored suns.shp with a top-2-pair model (source idx -> set
of <=2 measured values, nsrc complexity reported): BEST suns k12 s=0.18
(13x13) top-2 0.808 / top-1 0.541 at nsrc=28; k10 s=0.18 (14x13) 0.796/0.526
nsrc 45. NOT CLOSURE (28 source indices for 146 px is over-flexible; no exact
match), but the census negative must be restated: what tSYSSCR-3 refuted is a
SINGLE-MAP sprite, not a dithered sprite through a translation table. And
FUN_0005d5a1 CAN blit through a translation table: flag bit0 set ->
FUN_0005cf96 (table blit), bit0 clear -> FUN_0005caac raw (decompile cited
F3); the state-16 emblem blit pushes table 0x48c44 and installs 0x48c33+0x1600
= 0x4a233 when the slot word is -1.

## F8 — EMBLEM PAINTER ARGUMENTS FULLY READ (0x28262..0x283e2 disasm,
superseding tSYSSCR-3 F4(b) where thin): per-race loop, race stride 0x1ee from
0x12e18 base (race byte +2 = record, +8 = colour family), SLOT WORD =
word[[lib] + 0x6fd44 + EDI] with EDI = 4*(race+1) and lib ptr = [0x4846a +
4*race] (0x282bd/0x282ca read a 2-word pair per race, SAR 0x10 halves) — a
PER-RACE SLOT TABLE, not the single slot tSYSSCR-3 cited (0x6fd86 =
0x6fd44+0x42 = race 16's entry). Blit 0x2837d 0x5d5a1 scale 0x10000 table
0x48c44; second raw blit 0x283cd 0x5caac record byte[race*0x1ee+2] from
[0x6fd86]. ALL slot/table globals (0x6fd44.., 0x48c33, 0x48c44) read ZERO in
the restored image = RUNTIME FIXUP TABLES (lib-table law, tTITLE): the slot
record and the colour table are only knowable from LIVE RAM. S2b closure
therefore needs a runtime witness of (slot word, table bytes, blit rect) at
0x2837d during a state-16 paint — the t299-style debugger leg is the rig.

## F9 — CALL-CENSUS FALSE-POSITIVE CORRECTION (F6): the linear E8 scan listed
a call at 0x27eef -> 0x5eedc; the byte stream shows 0x27ee5 is
`cmp dword [ebp+0xd4], -1` (83 bd d4000000 ff) — the 0xE8 at 0x27eef is the
imm8's low byte, NOT a call. The real call is 0x27ef0 -> 0x28264 (emblem
painter, gated [ebp+0xd4]==-1). The bogus Ghidra function auto-created at
0x5eedc during this probe was DELETED (delete_function confirmed); 0x5eedc is
NOT a function.
F6's remaining census stands: the paint fn's only table-capable blits are the
emblem pair (F8) + raceflag ramp 0x53dd8@0x27f14 (4-byte DESCENDING ramp
pal[race*0x1ee+8]*4+0x13-k, FUN_00053e58 — CANNOT produce the measured
3-family pattern {82..87}/{113..119}/{228..233}, so the disc is NOT the
raceflag ramp draw).

## F10 — WHERE THAT LEAVES S2b (honest negative, narrowed):
(1) the named glow-routine lead is DEAD (F0); (2) the disc is a dithered
radial ramp, 14x14 at x482..496 y15..28 (F2); (3) no windows.txt window covers
it (F5) and the .tmp backdrop paints nothing there (tSYSSCR1 F4); (4) the only
table-mapped blit in the header paint path is the emblem path, whose record
and colour table are RUNTIME globals (F8) — a static census can never close
it; (5) suns.shp pair-dither tops 0.808/nsrc28 (F7) — suggestive (k12/k10 at
s~0.18-0.2 -> 13-15 px = the measured 14 px), NOT closure. NEXT LEAD (named,
runtime): debugger leg on 0x2837d (args: lib=[0x4846a+4*race], slot word
[lib+0x6fd44+4*(race+1)], table 0x48c44/0x4a233, rect [ebp+0x10]-0x82,
[ebp+0x14]-0xc) during a live state-16 paint of a star with the Icarus-class
header — dump the slot word + 256B table + blit rect, then reproduce the disc
offline. If the blit rect is NOT the disc rect, S2b's source is outside the
paint fn and the child-widget vtable paint (0x26ec1..0x26ee1) is the next
trace. S3 unchanged (blit law cited, selection/translation open; the SAME
runtime-slot-table finding F8 applies to its [0x6fd44+2*state] slot too).
