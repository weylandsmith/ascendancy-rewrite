# tSYSSCR-7 — OUT-OF-BLOB PRIMITIVE WITNESS (working log)
Task: docs/STATE.md NEXT ACTION (2026-12-01). Acceptance: name the draw call
covering the header disc rect x482..496 y15..28, or a cited negative that the
disc pixels do NOT come from the 0x28bd8 call chain.

## F0 — STATIC READ OF THE msg-8 TAIL CALLEES (disasm restored.bin,
scripts/t442_disasm.py; banked BEFORE any session)
**THE tSYSSCR-6 PREMISE IS STATICALLY FALSE: NEITHER 0x5a1e4 NOR 0x2fb38 IS A
BLIT, AND THE 0x2773e/0x28bd8 CHAIN IS THE HOVER-TOOLTIP PAINTER.**
1. 0x5a1e4 (0x5a1e4..0x5a205, 7 instrs): esi=eax(win); edi=[esi+0x24da4];
   if edi==0 OR ecx==-1 -> eax=0x484f8, call 0x30a60; else plain ret. 0x30a60
   with ebx=0 loads ecx=[eax+0x733], returns 0 if NULL, else tail-calls
   0x64ea9. BOTH tail-0x28bd8 call sites (0x28c6d, 0x28d44) pass eax=0x7a35c
   ebx=0 ecx=0 edx=0/edx=[ebp+0x57e(+1)] — a guarded side-effect call, NOT a
   draw (no rect, no colour, no record pointer in the arg map).
2. 0x2fb38 = THE TEXT PRIMITIVE (tPROJ-NONE F2: ecx=TEXT, ebx=Y-anchor added
   to rect y0 via widget-rect template copy, eax=widget; 0x788ab strlen,
   0x2f784 glyph draw — same fn). The tail's two calls (0x28e12, 0x28e62):
   (a) HOVERED STAR NAME: 16-byte word-string copied from [rec+0x1c] where
   rec = [[win+0xbb]] (hover record), rect template 0x4850c->0x7d3aa, rect x =
   [win+0x10]-0x82, y = [win+0x14]-0x1b; (b) RACE/CLASS NAME: text = 0x48368 +
   60*idx where idx = 5*dword[[[win+0xbb]]... chain at 0x28e23..0x28e56
   (edx=[[win+0xbb]] then [edx] then *4*5 stride) — THE 60-BYTE STRIDE IS THE
   tSYSSCR-3 CLASS NAME BUFFER LAW (0x48368+type*60) EXACT. Rect y =
   [win+0x14]-0xc, template 0x7d382. Both draws gated on the known-mask test
   [[win+0xbb]+0x17] & [0x6774] (0x28d81..0x28dd2).
3. 0x55208 (msg-8 sub-block's other callee): forwards (eax+0x3006, eax+0x300a)
   window hit-list to 0x5b732; on -1 pushes draw-list id 0x4ab via 0x2a428.
   Not a pixel blit.
4. msg-8 SUB-BLOCK 0x2773e FULL READ: gates [esi+0xc0]&0x15==0 and
   [0x9f0f8]==0; ebp=[0x484ec]-[win+8], edi=[0x484f0]-[win+0xc] = MOUSE POS
   RELATIVE TO WINDOW; if [win+0x582]==-1 (no hover child): vtable+0xc call
   (= class slot3 0x27e80!), THEN line primitive 0x5bf71 pen 0xf1 using
   [[win+0x586]+3]/[+5] sar 16 (hover-node coords), then 0x55208, then tail
   0x28bd8. THE msg-8 ARM IS THE HOVER/TOOLTIP HANDLER.
5. TAIL 0x28bd8 FULL READ: gate [win+0xd4]==-1 -> RET (the SAME gate as the
   emblem loop 0x28264 — and tSYSSCR-6 F4 MEASURED [win+0xd4]==0 on the map
   window... which means on the MAP this fn returns immediately; in the SYSTEM
   VIEW the value at the msg-8 stop decides). ebx=[win+0xbb] hover-node list
   head; loop stride 0x15=21B nodes (base [ebp+0xb3], count word [ebp+0xb7]):
   dx = [node+3]sar16 - mousex, dy = [node+5]sar16 - mousey, mode [node+4]==2
   adds screen-origin deltas ([0x648d],[0x6495] sar 0x18) and tightens the
   radius 0x28 -> 0x14; dx*dx+dy*dy UNDER the radius -> [win+0xbb]=node (hit).
   THE HIT RADIUS IS sqrt(40)=6.3 px (mode!=2) — THE HEADER DISC IS 14x14
   (tSYSSCR-4 F2), TOO BIG FOR THIS HIT-TEST, and the loop runs per-msg
   regardless of the disc. Post-loop: 0x5a1e4 x2, known-mask test, star-name +
   class-name TEXT draws via 0x2fb38 x2.
=> CONCLUSION (static, pre-session): the view-entry msg-8 chain CANNOT paint
   the header disc — it is the pip-hover/tooltip painter (hit-test + name +
   class text). tSYSSCR-6's "only callee chain the paint msg reaches" stands,
   but the chain is a TOOLTIP, so the HEADER DISC comes from elsewhere:
   (i) the vtable+0xc slot3 call at 0x27787 — INSIDE the [win+0x582]==-1 gate
   (fires only when no child holds hover; tSYSSCR-6 armed 0x27e80 and got zero
   fires, consistent with hover-held OR slot3 not painting the header);
   (ii) the GIF layer (tSYSSCR-5: data-seg 0x48c44 GIF87a pixels at the disc
   rect are {248,251,252,253}, NOT the ramp — the GIF is painted but its disc
   pixels are NOT the measured ramp, so GIF-alone is refuted for the RAMP);
   (iii) a msg that tSYSSCR-6 never saw fire (arm1a 0x1a never fires on entry;
   maybe the header paints once at window-open via a DIFFERENT window proc —
   the header may belong to a CHILD WINDOW, cf. [win+0xbb] child ptr and the
   tSYSSCR-4 F5 finding that NO windows.txt window covers the disc rect).
SESSION PLAN: witness at the msg-8 stop (sub8 0x2773e) + tail 0x28bd8 ENTER +
   EXIT + 0x5a1e4 + 0x2fb38, banking eax/ebx/ecx/edx + [win+0xbb] struct dump
   + [win+0x582]/[win+0xd4] + mouse words [0x484ec]/[0x484f0] + win rect
   [win+0x8/0xc/0x10/0x14]; verdict = does ANY call in the chain carry a rect
   covering x482..496 y15..28 (screen coords), and what 0x2fb38's text+rect
   args actually are at view entry.

## F1 — GIF HYPOTHESIS REFUTED STATICALLY (scripts/tSYSSCR7_gifscan.py, run
bank-t1086-preplay/41.sav, H=136): the 640x480 GIF87a at live 0x28accc has
disc-rect indices {248,251,252,253} whose PALETTE RGBs are (247,239,206)/
(255,239,222)/(239,239,239)/(255,247,231) — cream/white. The MEASURED screen
disc (tSYSSCR-4 F2) uses indices 15/82..87/113..119/228..233 = RGB (24,66,99)
blue core, (123,107,107), (214,214,173) warm — a DIFFERENT colour family.
Exhaustive 14x14 scan of the whole GIF: ZERO windows containing the ramp
signature (max 38/49 sampled px of ramp family, scattered). THE GIF IS NOT THE
DISC SOURCE, and the acceptance alternative ("disc comes from the GIF/overlay
layer") is REFUTED STATICALLY. Combined with F0 (no blit in the msg-8 chain)
and tSYSSCR-3 (no sprite-record fit, single-value AND pair models) + tSYSSCR-
4/5/6 (no blit site fires), THE DISC IS A PROCEDURAL PRIMITIVE DRAW — the
0x29740/0x2974c DRAW-LIST + 0x53324/0x53374 PROJECTOR family inside painter
0x284bc remains the only mechanism that fits (dithered radial ramp = primitive
+ translation table), but 0x284bc NEVER FIRES on the witnessed msgs.

## F2 — THE MSG-8 CHAIN IS THE HOVER/TOOLTIP HANDLER, NOT A PAINTER (F0 detail
confirmed by the sub-dispatch map 0x27dca: dx<6->0x27e05, 6->0x27ca0, 7->
0x27c2c, 8->0x2773e, 0xc->0x271ed, 0xd->0x27684, else 0x26b8f). msg 7 (0x27c2c)
= 0x5a1e4 side-effect + 0x5669c + mouse-relative ([0x484ec]-[win+8]) hover-reset
[win+0xbb]=0 + tail 0x28bd8 = MOUSE-MOVE. msg 8 adds the line primitive + the
two TEXT draws = hover tooltip. tSYSSCR-6's msg 0x8 = mouse-move/tooltip, so
THE PAINT MSG WAS NEVER WITNESSED: t6 armed entry 0x26b34 (class-table SLOT 2)
only; the generic ROUTER 0x30d08 (class slot 1, t301 law: every class dispatch
goes through it, zero E8 callers) was NEVER ARMED, and arms 0x1a/0x3f (the
painter-calling arms) never fired because paint may route through the router's
OTHER slots, a CHILD window, or the class-entry 0x26818 (slot 0, create/destroy
handler — installer 0x2683f sets [win+0xa7]=0x5a4c -> live 0x247a4c = the t6
class record base 0x489a54-8).

## F3 — CALLEE SHAPES (static, disasm): ALL THREE msg-8 tail callees are
NON-BLITS, and the msg-8 chain's rects are TOOLTIP rects:
- 0x5bf71 (line prim): arg struct [ebp+8] = {ptr->[w+1,h+1] dims, x0,y0,x1,y1
  clipped to dims} + colour push 0xf1 at 0x277b1 — a LINE between the hover
  node coords [[win+0x586]+3]/[+5] sar16 (pip connector line).
- 0x5caac (raw blit, same arg-struct shape) is NOT called by msg-8 at all.
- 0x55208 -> 0x5b732 (hit-list win+0x3006/+0x300a, mouse coords) — on miss
  (-1) pushes draw-list id 0x4ab (0x2a428). Lookup, not a draw.
- TAIL RECT ARITHMETIC (0x28e05/0x28e3c): text rects x=[win+0x10]-0x82,
  y=[win+0x14]-0x1b and -0xc — HEADER-relative coordinates, and the two texts
  are THE HOVERED STAR NAME ([rec+0x1c]) and CLASS NAME (0x48368+60*idx, the
  tSYSSCR-3 class-name buffer). THE msg-8 CHAIN IS THE HEADER TOOLTIP: hover a
  pip -> hit-test radius 6.3px -> draw name+class into the header strip. THE
  DISC AT x482..496 y15..28 SITS IN THAT HEADER STRIP — it is the header panel
  art that the tooltip texts sit beside, and NOTHING in the msg-8 chain draws
  it. msg 7 (0x27c2c) is the mouse-MOVE leg (resets [win+0xbb]=0 + tail).
- 0x56ad4 (ctrl callee) = push msg into window queue [win+0x422c+10*i] — a
  MESSAGE POST, not a draw.
## F3b — GIF/overlay alternative ACCEPTANCE-BRANCH ALREADY REFUTED STATICALLY
(scripts/tSYSSCR7_gifscan.py): GIF disc-rect indices {248,251,252,253} = cream/
white RGBs; measured disc ramp = blue-core family; ZERO 14x14 ramp windows in
the whole GIF. The disc is NOT in the GIF layer.
=> ACCEPTANCE STRATEGY PIVOT: "name the draw call that covers x482..496
y15..28" must come from the FRAMEBUFFER SIDE: BPLM (linear memory-change BP,
dosbox-debugger.md MEASURED working, granularity 1 byte, core=normal) on the
mode-X LINEAR FRAMEBUFFER byte at the disc CORE PIXEL (489,21) -> linear
0xA0000+21*640+489 = 0xA3669 (guest linear==physical, OQ-011 law). Arm AFTER
view entry is confirmed (screen diff), catch the writer EIP + stack on the
next repaint of the header, attribute to a function. FB address VERIFIED at
the first stop by MEMDUMPBIN of the rect band (ramp byte pattern 82..87/
113..119/228..233/15 must appear at the predicted offset; if not, scan the
dump for the pattern). This bypasses the whole refuted msg-routing rabbit
hole: whoever writes those pixels IS the disc painter, no routing argument
needed.

## F4 — *** THE MSG-1 PAINT HANDLER 0x26bac: BACKDROP BLIT + PAINTER ***
(disasm 0x26bac..0x26fdd; entry route: arm_lo sub-dispatch dx<2 -> 0x27e71 ->
`cmp dx,1 / je 0x26bac`). msg 0x1 = THE WINDOW REPAINT. Body:
  1. CHILD BROADCAST loop 0x26c27..0x26c5e: for each child in [win+0x67..
     +0x69] call [child+0xa7]+0x8 with msg 9 (slot-2 msg handler, edx=9).
  2. 0x56374(0x7a35c, ecx=0, edx=[win+0x41], ebx=0x3b, edi=0, ebp=0x168) then
     a per-entity loop writing [edi+0x4846c]/[+0x4846e] words (screen coords
     per entity? [win+0x576]/[+0x578] fild pair + 0x77556/0x76e08 float math).
  3. THE BACKDROP BLIT 0x26f10: push 0 / push 0x4850c / push eax where
     eax = 0x1fc34(0x9f10c lib, 0x150 frame index, ecx=0) — lib handle
     0x9f10c, RECORD INDEX 0x150 (=336), translation table 0x4850c, target
     rect 0x4850c-family, blitter 0x5caac RAW (record-size, no scale).
     THEN 0x53dd8(0x4850c, 0, edx=0x89325 race?, ecx=[0x6775]) — the raceflag
     ramp writer (tSYSSCR-4 F8 family).
  4. 0x4f86c(0x78638, edx=music id from [eax*2+0x12e17]+8) — AUDIO (tuneid).
  5. 0x28fc0 then **CALL PAINTER 0x284bc at 0x26f79** then vtable+0xc (slot3).
CONSEQUENCE: tSYSSCR-5 armed blit 0x26f10 and it NEVER fired, and t6 armed the
painter 0x284bc and it NEVER fired — YET t6's ctrl 0x28ec2 (state-writer,
mode==1 leg, msg edx==1) FIRED EVERY VIEW ENTRY with ret0=0x885fc = THE DATA-
SEG CLASS RECORD (0x885fc holds 0x26818, the class slot-0 ENTRY; sibling
0x88604=0x26b34 msg handler, 0x88608=0x27e80 slot3 — t6 F1 record). THE CTRL
FIRE PROVES THE MSG-1 WINDOW-REPAINT DISPATCH RAN (slot-0 entry 0x26818 ->
msg==1 -> 0x26bac), so either 0x26f10/0x284bc are gated OFF behind the 0x26c93
loop/0x26d3b mode word [0x7e582]>>16 legs between the broadcast and the blit,
OR the t5/t5b/t6 arms sat on addresses the msg-1 path skips (t5 armed 0x26f10
at the CALL SITE; if the fire condition at 0x26d3b+ (mode word) routed around
it, zero fires follow). THE MSG-1 PATH 0x26bac..0x26f79 IS THE UNARMED GAP —
t6 armed arms of the MSG TABLE (0x26b34 slot-2 arms) but msg 1 goes through
SLOT 0 (0x26818) which was NEVER ARMED in any session (t6 F1 knew slot 0 =
0x26818 but the leg list never included it).
NEXT: session legs = entry0 0x26818 (msg slot 0), msg1 0x26bac, blit 0x26f10
(bank eax=rec ptr, [0x4850c] table dump, rect), painter 0x284bc, and the
0x26d3b mode-word branch decision; plus 0x28e70 ctrl as the known-fire control.
IF blit 0x26f10 fires with a record whose pixels match the disc ramp -> S2b
CLOSED at the blit + record id 0x150 + lib 0x9f10c. STATIC CHECK FIRST: which
lib is 0x9f10c, and does its record 336 contain the disc? (tSYSSCR-3/4 census
covered .shp FILES; if 0x9f10c is a runtime lib handle, resolve handle->lib via
the handle table law [0x4846a+4*race]>>16 family / 0x1fc34 internals.)

## F5 — msg DISPATCH TREE FULLY READ (arm_lo 0x27dca sub-map + the 0x27e05
block) — TWO PAINTER-CALLING REGIONS NEVER ARMED BY t6:
arm_lo 0x27dca: dx<6 -> 0x27e05; 6->0x27ca0; 7->0x27c2c; 8->0x2773e (hover
tooltip, F0); 0xc->0x271ed; 0xd->0x27684?? NO — 0x27df0 jbe 0x271ed covers
0xc..0xd? RE-READ (disasm 0x27de6): cmp dx,0xc; jb 0x26b8f; jbe 0x271ed (dx==
0xc); cmp dx,0xd; je 0x27684 — so dx==0xd -> 0x27684.
THE 0x27e05 BLOCK (dx 0..5): dx==1 -> 0x26bac; dx==2 -> 0x2700a; dx==3 ->
0x27614 (ecx-keyed SUB-dispatch: 2..9->0x27513, 10..11->0x27684, 0xc-0xd ->
0x275b0, 0x13->0x27476, 0x1f->0x27401, 0x24-0x26->0x273a0, 0x2e->0x2736f);
dx 4/5 -> bounds-check vs window rect [win+8..0x14] -> 0x4fb30(0x78638) then
gate [win+0xd4]!=-1 -> 0x27316 -> ctrl fn 0x28e70 (THE t5/t6 ctrl fire,
ret0=0x885fc = the class-record data ptr, consistent with [esp+0x10] arg frame).
0x27684 (msg 3, ecx 10..11): builds race+ALLY MASK into [win+0xd9] (bit
1<<[0x7458e] plus allies from the 0x1ee-stride race table 0x12fd6), mode
[0x7e582]>>16==1 -> 0x56d8c(msg 0xedc) + slot3 on result, then **0x28fc0; CALL
PAINTER 0x284bc @0x27723; slot3 vtable @0x27732**. THE PAINTER IS REACHED VIA
msg-3 ecx=10/11 — t6 armed sub8/subc but NEVER 0x27614/0x27684; its dial-keys
produced msg 0x3 at arm_lo and VANISHED into the unarmed ecx dispatch.
0x26bac (msg 1 PAINT, 0x26bac..0x26fdd): child broadcast msg 9 to [win+0x67]
children; 0x56374(0x7a35c,0,[win+0x41],ebx=0x3b,ebp=0x168) + per-entity coord
loop writing [edi+0x4846c]/[+0x4846e]; *** BACKDROP BLIT 0x26f10: rec =
0x1fc34(lib [0x9f10c], frame = WORD [0x6fd52 + 2*[0x89325]]) pushed with rect
block 0x4850c and flag 0 -> 0x5caac RAW blit; THEN raceflag ramp 0x53dd8
(0x4850c, edx=[0x89325]); tune 0x4f86c; 0x28fc0; drawlist reset 0x29740(win
+0x172); CALL PAINTER 0x284bc @0x26f79; slot3 vtable. *** t5 armed 0x26f10 and
it NEVER FIRED — but t5/t6 never armed the msg-1 PATH (arm_lo dx<6 sub-block
0x26bac); t6 armed only arms of the msg TABLE + sub8/subc/sub6.
LIVE RAM (41.sav): [0x4850c] = {ptr 0x28a4f8, 0,0, 639,479,640,480, 'DATA\ve
sa480.dll'} — THE BLIT TARGET RECT IS FULL SCREEN 640x480 (surface ptr +
0xc/x1=639 y1=479 x2=640 y2=480). 0x1fc34 = lib frame fetch: frame NAME at
lib+0x7d0+18*idx, loaded-flag byte3 at [lib+18*idx+0x7cd], returns record ptr
[lib+4*idx]. 0x5caac arg map: [ebp+8]=rect block (surface=[0x4850c], clip
0,0..639,479), [ebp+0xc]=record handle (rec*9+8 table walk, stride-9 dwords).
=> NEW S2b CANDIDATE (STATIC, LIVE): the COSMOS msg-1 backdrop = per-RACE
frame [0x6fd52+2*race] of lib [0x9f10c] (the winmgr lib family — payload
0x863a2 table lists 1starmap.tmp etc.), blitted RAW at record size to the
full screen EVERY msg-1 paint, then the raceflag ramp tint 0x53dd8 over rect
0x4850c. The header disc could be IN that backdrop frame; tSYSSCR-4's census
looked for 14-px RECORDS in the .shp libs — it never checked 640x480-class
frames in the winmgr .tmp libs, and the GIF at 0x48c44 is a DIFFERENT 640x480
image (F3b refuted it by palette).

## F6 — .TMP BACKDROP-FRAME HYPOTHESIS REFUTED FOR THE DISC
(scripts/tSYSSCR7_tmpscan.py, full-file exact-length decode: 1starmap.tmp
consumed 0xbc2d/0xbc2d ok=True — the '1.10' magic + u16(w-1,h-1)@0x10 + row-RLE
grammar from 0x28 is the shp row grammar, golden walk_rows law). 1starmap.tmp
640x480: disc rect x482..496 y15..28 ENTIRELY TRANSPARENT (-1 skips), whole-
image best 14x14 ramp-density window = 0/225; 10status.tmp: rect = chrome
dither {0,1,196,200}, ramp 0/225. [0x6fd52+2i] slots i=0..7 = [7..14] in live
saves 41/42 ([0x89325]=0) and lib [0x9f10c]=0 UNLOADED in those saves (loaded
on demand, 0x1fc34 loads on [lib+4*idx]==0). THE msg-1 BACKDROP BLIT 0x26f10
TARGETS THE FULLSCREEN SURFACE BLOCK 0x4850c (LIVE DUMP 41.sav: {pixels ptr
0x2f2af8, 0,0, 639,479,640,480, 'DATA\\VESA480.DLL'}) — a SURFACE, and the
frame at slot 7 is transparent where the disc is, so even if msg-1 fires the
disc is NOT its art. COMBINED NEGATIVES SO FAR FOR THE DISC SOURCE: msg-8
chain = tooltip (F0/F3); GIF 0x48c44 = wrong palette {248,251,252,253} cream
(F3b); .tmp winmgr frames = transparent at the disc rect (F6); painter
0x284bc/slot3/emblem/sprite-blit sites = runtime-dead on view entry
(tSYSSCR-4/5/6); RAW 14x14 ramp+core sprite NOWHERE in save RAM (F5b
scripts/tSYSSCR7_ramscan.py TOTAL 0 candidates, strides 14..32) => the disc is
either drawn PROCEDURALLY per-frame or blitted from a compressed record that
decompresses at draw time (0x5cf96 table blit / 0x5d5a1 scaled blit decode
on the fly — consistent with every static fit failure t3/t4).

## F7 — SURFACE-PIXEL WATCHPOINT IS THE DECISIVE PROBE (design, pre-session)
LIVE SURFACE RESOLVED (bank 41.sav, pointer law): data-seg 0x4850c struct =
{pixels 0x2f2af8, 0, 0, 639, 479, 640, 480, 'DATA\\VESA480.DLL'} — the game
draws into THIS RAM surface (the 0x5caac/0x5cf96/0x5d5a1 blitters take rect
structs whose [0] = a surface struct of this shape; the VGA flip READS it).
MAP STATE the disc rect x478..501 y13..28 is UNIFORM 128 (bank 41 dump, every
row identical); VIEW STATE (t338 capture) the same rect is the dithered disc
{15,87 core, 82..87/113..119/228..233 ramp}. THEREFORE: BPLM (linear write
watchpoint, dosbox-x heavy debug, proven working t283/t286) on pixel (489,21)
= surface_px + 21*640 + 489, ARMED IN MAP STATE (value 128), then ENTER THE
VIEW: the disc paint CHANGES the byte 128->87/15 -> value-change fire
guaranteed (BPLM fires iff value != baseline; same-value repaints do NOT
fire — the map->view transition guarantees a change). The fire stops the CPU;
EIP = instruction AFTER the store (core_normal.cpp:181 law, r1_wp_session);
ret0 = the caller. Attribution buckets: blob 0x26b34..0x28e6e (in-blob — would
CONTRADICT t6 and pin the painter inside it); blitter family 0x5caac/0x5cf96/
0x5d5a1; text 0x2f784..; VGA-flip/memcpy (writer = full-surface copy -> the
disc is painted OFF-SCREEN into a cache, chase the cache writer next); or a
NEW address outside all known families = THE DISC PAINTER, name it.
ARTIFACT LAW: nonzero byte at arm fires once spuriously on next ACCESS (read
counts — the VGA flip reads the surface every frame, so the artifact fire is
consumed within one frame; reject exactly one, then value==baseline).
SESSION tSYSSCR7 (scripts/tSYSSCR7_session.py, rig = tSYSSCR6 DbgSession base):
phases mapwatch (arm in map, 30 s idle, count background writers) -> viewentry
(star click + pulses, fires = THE PAINT) -> viewidle (30 s, animation?).
Bank per fire: regs, 64B stack (ret0/ret1), 48B of the pixel ROW (confirm the
ramp pattern is landing), EIP-P0 classification. BPDEL * after the viewentry
window ends. BREAK lottery ~50%/attempt (t6 law), budget 4 attempts.

## F7b — SURFACE PIXEL LINEAR RESOLVED + POINTER LAW CORRECTION (scripts/
tSYSSCR7_pixcheck.py, banks t1086-preplay + t438-ring-2200, identical):
the F5/F7 pointer arithmetic was OFF BY 0x88. CORRECT LAW (verified two ways
this session): a data-seg var at offset X lives at SAVE-MEMBER offset
0x242000+X+0x88 and at GUEST LINEAR 0x242000+X (member = linear+0x88 — the
r1_wp_session.py header law "linear = member - 0x88"). Rect block data:0x4850c
-> member 0x28a594 -> header LINEAR 0x28a4f8; header+0x88 (member 0x28a580) =
pixels ptr 0x2f2af8 = LINEAR pixel base (header dump: +0x80 0x140/0xf0 dims
block, +0x88 ptr, +0x8c 0x27f, +0x90 0x1df, +0x98 0x27f, +0x9c 0x1df, +0xa0
0x280, +0xa4 0x1e0 = 640x480, tag 'DATA\VESA480.DLL' at +0xb0). DISC-RECT
STRIP y13..28 x478..501 UNDER base 0x2f2af8+0x88-law: UNIFORM 128 IN BOTH
BANKS = map-state fill, the disc absent — CONSISTENT with banks saved on the
STRATEGIC MAP (disc only exists in the system view). WATCHPOINT TARGET:
BPLM linear 0x2f2af8 + 21*640 + 489 = 0x2F6161 (core pixel (489,21), t338
centre (489.5,21.5)); arm in map state (value 128, NO artifact-fire risk from
nonzero baseline since BPLM baseline=arm-time value 128); map->view entry
transition 128->ramp guarantees a value-change fire. BPLM semantics verified
in source (debug.cpp:850-880): fires when mem_readb != stored value, ANY
access incl READ, then stores new value (re-arms); BPLM cmd debug.cpp:2835
BKPNT_MEMORY_LINEAR address=GetOffset()=raw linear. Fire line "DEBUG: Memory
breakpoint :0000:002FA409 - 80 -> 57" (seg printed 0). EIP at fire = insn
AFTER the store (core_normal heavy-check law, r1_wp_session header).

## F8 — SESSION BUILT + LAUNCHED (scripts/tSYSSCR7_session.py, run
dbg-tSYSSCR7-a1/a2, disp 96 port 55991): Wp7(DbgSession) subclass of the
tSYSSCR6 rig (r299 Sess: launch/connect/wait_title/enter_campaign/
ring_mem_rows/dump_mem/do_break all inherited). resolve_pix VERIFIED against
bank t1086-preplay BEFORE launch: rect block member 0x28a594 -> surface LINEAR
0x28a4f8; pixels ptr dword AT MEMBER hdr+0x88 (NOT hdr+0x88-linear — the
member=linear+0x88 law applies to the SURFACE OBJECT base, the pixels dword
is its first member) = 0x2f2af8; pixel (489,21) linear 0x2F6161, map-state
value 128 CONFIRMED from the bank. Phases: mapidle 40 s (background-writer
census; any fire here = the VGA flip READS the surface = artifact-class
'80->80' impossible, fires are value-CHANGE only) -> viewentry star click +
4 pulses 150 s -> LIVE SURFACE DUMP (rect blk + header + disc strip y13..28
x478..501 from live pixel base — decisive either way: strip shows the disc =>
something painted it and the fire EIP names who; strip uniform 128 after
view-entry => the surface at 0x2f2af8 is NOT the visible backbuffer and the
chase moves to the flip target). Fire line 'Memory breakpoint :0000:... -
old -> new' parsed (ANSI-stripped); artifact = old==0x00 (arm-time baseline
law debug.cpp:1048); classify(eip): BLOB 0x26b34..0x28e6e / blitter-family
0x5c000..0x5e000 / text 0x2f784..0x30a60 / payload-other / outside-payload.
Storm cap 10 fires then BPDEL * + RUN (t302 freeze law).

## F9 — BPLM SESSION a1 RUN (dbg-tSYSSCR7-a1-20261202-035127, rc=0): THE
SURFACE IS CONFIRMED + HEADER-BAND WRITERS NAMED; WATCH PIXEL WAS 7 ROWS HIGH.
Arm 0x2F6161 (surface 0x2f2af8 + 21*640+489) in MAP state (live value 0 —
bank said 128, live ring 0; BPLM baseline took the live 0, first fire 00->01
REAL not artifact), mapidle 40 s ZERO fires (background never touches the
surface pixel — VGA flip reads only). VIEW ENTRY (star click 182,284 + 4
pulses, screen diff 94712 = entered): 5 FIRES:
  eip 0x5cf5c x2 — rep movsd at 0x5cf5a inside FN 0x5ceb0 (size 199,
    functions_full.tsv): RLE sprite copy — struct [ebp+8]: ebx=[src],width
    [ebx+4]+1 rows, dest [ebx]+(src+8..)*rows; per-row control byte: fill
    (rep stos) or COPY (rep movsb/movsd). NOT in the t5 caller census
    (0x5d5a1=25, 0x5cf96=18) — NEW blitter.
  eip 0x5dde9 x2 — 'mov byte [edi+3],bl' at 0x5dde6 inside FN 0x5d5a1 (the
    SCALED TABLE BLITTER, t5 census 25 callers): 4-byte transparent blit,
    translation tables [ebx*4+0x8b008] / [ebx*4+0x8458] (data-seg), 0xff =
    skip. THE disc-sprite-class writer.
  eip 0x5ea0d x1 — rep stos group inside FN 0x5e940 (solid fill, colour
    byte [ebp+0xc]).
FIRE-LINE FORMAT (measured): 'LOG: DEBUG: Memory breakpoint : 0000:2F6161 -
00 -> 01' (space after colon — first regex missed old/new, raw lines banked
in wp_fires.json). ret0 from [esp] is MID-FUNCTION JUNK (0x168) — EIP is the
insn AFTER the store, esp has no return addr at top; v2 must SCAN esp+0x40
for code-range dwords.
LIVE STRIP AFTER VIEW ENTRY (live_surface.json, x478..501 y13..28, surface
0x2f2af8+0x88-member law): y13..18 map gradient {48..56,176,157}; y19..27
CHROME DITHER {0,1,196,200} (= the 10status.tmp chrome pattern, F6); ROW 28:
x485..491 = 7,11,87,15,238,9,176 — THE DISC CORE {87,15} IS ON THIS SURFACE
AT (487..488, 28), i.e. surface coords = t338 SCREEN coords + ~(-1.5,+6.5)
offset (the flip crops the surface with an offset; t338 measured the Xvfb
screenshot). CONCLUSION: 0x2f2af8 IS the visible surface and the disc IS
composited into it at view-entry by these blitters; the watched pixel (489,21)
was 7 rows ABOVE the core = header chrome, so the 5 fires name the HEADER-BAND
writers (fill 0x5e940 + RLE copy 0x5ceb0 + table blit 0x5d5a1@0x5dde9) but
NOT yet the disc core writer specifically. mapidle-0 + viewentry-5 = the
writes ARE the view-entry paint.
NEXT (tSYSSCR-7b, same session script patched): watch PIXEL (487,28) =
core-87; fix FIRE_RE space-after-colon; bank esp+0x40 CODE-RANGE SCAN (first
code dwords = real return chain) + [ebp+8..0x28] BLIT-STRUCT DUMP (src record
ptr = sprite identity); live strip rows y24..36 to confirm disc shape + final
core value 87. If the core pixel fires at 0x5dde9/0x5cf5c with new=87, the
disc writer IS NAMED (blitter + caller via stack scan); if it fires ONLY from
the chrome trio with the final value written last, attribution = last writer.


## F10 — a1 VERDICT + a2 READY-TO-RUN STATE (iteration 2026-12-02 close)
a1 (dbg-tSYSSCR7-a1-20261202-035127, rc=0) PROVED: (1) surface 0x2f2af8 IS
the visible backbuffer — live strip AFTER view entry shows the disc core
{87,15} AT SURFACE (487..488, 28) (row 28 x485..491 = 7,11,87,15,238,9,176);
screen->surface offset = (+?,-7): t338 screen (489.5,21.5) = surface (487.5,
28.5) — the flip crops 7 rows + ~2 cols; (2) the watched header-band pixel
(489,21) is written ONLY during view entry (mapidle 0 fires / viewentry 5
fires, diff 94712) by THREE writer classes: 0x5cf5c (rep movsd tail of FN
0x5ceb0 RLE sprite copy — NEW blitter, not in the t5 caller census), 0x5dde9
(inside FN 0x5d5a1 THE SCALED TABLE BLITTER, transparent-4-byte path with
translation tables [ebx*4+0x8b008]/[ebx*4+0x8458], 0xff=skip), 0x5ea0d (FN
0x5e940 solid fill). THE DISC ITSELF WAS NOT WATCHED: pixel (489,21) sits 7
rows ABOVE the core (chrome dither {0,1,196,200} band). S2b therefore stays
OPEN but NARROWED to: which of {0x5ceb0-RLE, 0x5d5a1-table-scaled, 0x5e940-
fill} writes core pixel (487,28) and with what source record — the t5-static
translation-table lead (F7 census) points at 0x5d5a1.
a2 PREPPED, NOT YET RUN (budget): scripts/tSYSSCR7_session.py IS PATCHED —
PX,PY = 487,28 (core); FIRE_RE fixed (measured line 'LOG: DEBUG: Memory
breakpoint : 0000:ADDR - 00 -> 01', space after colon); bank_fire now also
dumps esp+0x40 CODE-RANGE SCAN (real return chain — [esp] mid-function is
junk, a1 law) + [ebp+8] BLIT-STRUCT DUMP (src record ptr = sprite identity);
live strip widened y13..44 x478..509. RUN: ~/tools/revenv/bin/python
scripts/tSYSSCR7_session.py --tag tSYSSCR7b --disp 96 --port 55991
--attempts 2 (a1 full run ~5 min/attempt). ACCEPTANCE: core-pixel fire EIP +
blit_struct src -> identify sprite record -> close S2b draw law, or cited
negative (core written by fill/copy of a value-only source = procedural).
ARTIFACT NOTE: live map-state pixel value was 0 (bank said 128 — bank is a
different game state); BPLM baseline took live 0 so a1 fire '00 -> 01' was a
REAL change, n_artifact=0. If a2 arms at value 0 again, first fire old==00 is
still real (value genuinely changes 0->chrome); artifact rejection stays
armed but expect 0 artifacts.

## F11 — b1 RUN + FULL FIRE DECODE: THE DISC DRAW LAW IS STATICALLY NAMED
(run dbg-tSYSSCR7b-a1-20261202-043109 rc=0; core pixel armed at surface
(487,28) — SEE F12 BUG: that is NOT the core, but the fires still decode the
whole draw path). mapidle 0 fires; view-entry 5 fires alternating
0x5ddb3 (FN 0x5d5a1 scaled-table blitter, 2nd sub-pixel store 'mov [edi+3],bl'
-> blitted byte bl=0xb=11 == final surface value) and 0x5ea0d (FN 0x5e940
fill, writes 0). NOTE artifact filter old==0 mislabels the 0->11 blit fires
(arm-time live value was 0): REAL sequence per repaint = blit writes 11, fill
overwrites 0, blit rewrites 11.

FIRE DECODE (registers + esp-frame dump; blitter prologue pushes es => frame
args sit at [ebp+0x20..], NOT [ebp+8] — the rig's blit_struct dump read the
callee-saved block, which is why blit_struct looked bogus):
  0x5ddb3 fires: ebp=0 (frame trashed), esp frame = [0x168, SURF 0x2f2af8,
    0xb, 0x278, 0x7, 0x1da, 0x280, SURF 0x2f2af8] => args (ebp+0x20)=0xb,
    (+0x24)=0x278=632, (+0x28)=7, (+0x2c)=0x1da=474, (+0x30)=0x280=640,
    (+0x34)=surface. edi=0x2f72de = surface+28*640+486 -> the 4-px group
    486..489 row 28; armed pixel hit by the +3 store, value 11.
  0x5ea0d fire: full frame [ebp+0x20]=0x8d=141, (+0x24)=0x27f=639,
    (+0x28)=0, (+0x2c)=0x1d2=466; color reg ebx=0xae; code_stack holds the
    REAL return address 0x1d58bf (file 0x1646f) — the ONLY code-range dword
    in either stack dump; the rest of 'code_stack' entries (0x129xxx) were
    DATA dwords (0x1d4000 code-range test in the rig was against P0+rel,
    but the dwords are already linear — rig bug, harmless: the real addr
    0x1d58bf-0x1d4000=0x1646f still surfaced via the ret0-file_off path...
    NO: ret0 was None; the 0x1646f came from esp+0x34 raw = linear, file =
    linear-P0? NO: file = 0x1646f DIRECTLY (code segment linear base
    0x1d4000). Rig code-stack law must be: linear in [0x1d4000,0x242000) ->
    file = v-0x1d4000.)

CALLER IDENTIFIED (static, work/ascend_restored.bin): 0x1646f is 5 bytes
after 'call 0x5e940' inside fn 0x16420 = WINDOW PROC msg 0x1c01 handler
(cmp edx,0x1c01 @0x1642a; else call 0x16754). Window record = [ebp+4] (the
0x1c01 handler copies [ebp+0xb5]->rect at 0x16487..; window+0x18 = msg word).
THE PAINT SEQUENCE (disasm 0x16420..0x165b8):
  0x16437 build rect[5] from [ebp+4] (window rect)
  0x1646a call 0x5e940 FILL (surface, y?, 0, 0x1d2=466, w 0x27f/0x280,
        color 0xae... args partially resolved) = header-band clear
  0x164ee call 0x14bc0 (frame/box draw, sprite id 0xb or 0x13 by [win+0xb9]
        ==2/else; rect from [win+0xb5]+4; lib 0x9f10c slot via 0x1fc34 with
        idx [win+0x18])
  0x1650e call 0x5caac (RECORD-SIZE blit, args from [esp+0x50] rect +
        lib-slot record eax = 0x1fc34(0x9f10c, [win+0x18]))
  0x165b3 call 0x5d5a1 SCALED TABLE BLIT: sprite id 0xf (=15) from lib
        table [0x9f10c] via 0x1fc34 idx [win+0x18]; SCALE ARG = WORD
        [win+0x19c8] (and edx,0xffff); dest rect rect+{0x3333,0x3333,0x3333,0}
        (+0x50=0x1da=474, +0x54=7, +0x58=0x278=632); table arg = 0x48c44;
        surface [ebp+0xbb]->[0] (same 0x2f2af8).
  => THE HEADER SUN-DISC DRAW CALL SITE IS 0x165b3: SPRITE ID 15 FROM THE
     LIB TABLE [0x9f10c] (runtime fixup — static image zeros), SCALED BY
     WORD [win+0x19c8], COMPOSITED THROUGH TABLE 0x48c44. The t5 'table
     0x48c44 = GIF' finding stands STATICALLY: at runtime 0x5d5a1 indexes
     TRANSLATION tables ds+0x8458/ds+0x8b008 by carry bits (disasm
     0x5dda2/0x5ddbd) — the GIF bytes at static 0x48c44 are NOT what the
     blitter reads as its table; the 0x48c44 arg is a DIFFERENT table slot
     consumed elsewhere in the fn (t5's 'GIF refutation' stays valid).
  Window proc 0x16420 registration: data dword 0x8840c == 0x16420 RAW
  (unrelocated) in the class-table region (neighbours 0x15630/0x156d4/
  0x311b8/0x316f0 + router 0x30d08 — same shape as the COSMOS record
  {0x26818,0x30d08,0x26b34,0x27e80}); the window class of THE SYSTEM-VIEW
  HEADER (msg 0x1c01 = same msg family as the STATSHIPLST handler 0x51f3b).
OPEN FOR b2/a3: (1) THE CORE PIXEL IS SURFACE (487,15) NOT (487,28) — F12;
(2) dump [ebp+0x20..0x38] (blitter args, es-pushed frame) + sprite record
    [ [lib]+8 ] + id*8 -> record [ptr,w,h] + lib table [0x4846a] family —
    sprite id 15 record = THE SUN SPRITE IDENTITY; (3) code-range scan fix
    [0x1d4000,0x242000).

## F12 — b1 STRIP READING + ARM-PIXEL STATUS (correction to F11's F12 ref)
b1 live strip (rows y13..44, x478..509, base 0x2f4d4e = pix+13*640+470 —
indexing verified against the code, NO label shift): the header band rows
13..29 carry a DITHERED DISC BLOB: ramp family {5..15,87,173,176,238} spans
surface rows ~13..29 x cols ~482..496 with TWO hot clusters {87,15} at
(487,15) and (491,24); rows 30+ are chrome {196,200}, rows 38..44 the map
gradient {55,56,62,59,7}. The armed pixel (487,28) fired with blitted value
0xb=11 = a RAMP value, NOT chrome — F10's '(487,28) = chrome' reading was
wrong; (487,28) is on the disc blob's lower edge. a1's strip showed 87 at
the same coordinate: the disc PULSES (values cycle 87/15/11/0 across repaints
— matches the alternating blit-11/fill-0 fire sequence). Screen->surface
offset law stands from F9: screen = surface + (2,7) (t338 disc centre screen
(489.5,21.5) <-> surface ~(487.5,14.5) = the b1 (487,15) hot cluster).
a3 ARM: TWO BPLMs — (487,15) hot core + (491,24) second cluster — plus
frame-args dump (blitter prologue pushes es+ds => caller args at [ebp+0x18],
dump esp-0x18 0x40 bytes), code-range scan FIXED to linear
[0x1d4000,0x242000) -> file = v-0x1d4000, source-pointer dump esi-0x20..
+0x40, and the lib-table [0x9f10c]+8*15 sprite-record pointer dump (the
0x165b3 call site reads sprite id 0xf through it). Artifact rule: old==00 is
an artifact ONLY for the FIRST fire (arm-time stored value).

## F13 — b1 FIRE DECODE: THE HEADER PAINTER IS WINDOW PROC 0x16420 MSG 0x1c01
(caller chain resolved statically from the b1 fire stacks; run
dbg-tSYSSCR7b-a1):
1. THE FILL FIRE (0x5ea0d, FN 0x5e940) stack carries the ONLY code-range
   dword LINEAR 0x1d58bf = FILE 0x1646f = RET AFTER 'call 0x5e940' in FN
   0x16420 (functions_full.tsv gap covers 0x156d4..0x16754; 0x16420 prologue
   'cmp edx,0x1c01' at 0x1642a, else call 0x16754 — MSG 0x1c01 WINDOW PROC,
   the SAME msg family as the STATSHIPLST item handler 0x51f3b tSTARCLICK).
   Registration: data dword 0x8840c == 0x16420 RAW (unrelocated), inside the
   class-table region next to {0x15630,0x30d08 router,0x156d4,0x311b8,0x316f0}
   — same 6-dword shape as the COSMOS record {0x26818,0x30d08,0x26b34,0x27e80}
   (t6 F1). Window record = [ebp+4] (msg-handler convention: 5-dword rect
   copied at 0x16437/0x16491 from [ebp+4]/[ebp+0xb5]+4).
2. THE PAINT SEQUENCE (disasm 0x16420..0x165b8, restored.bin):
   a. 0x1646a call 0x5e940 FILL rect = window rect + fields {0x1d2,0,0x27f,
      0x8d} = x466..639 y0..141 — THE HEADER BAND IN SURFACE COORDS
      (screen = surface+(2,7) => screen x468..641 y7..148 — matches the
      header band the b1 strip shows). THE FILL FIRE'S DEST edi=0x2f72ec =
      surface row 28 x500 IS INSIDE THAT RECT. Color arg reg ebx=0xae at
      fire (0x5e940 reads colour [ebp+0xc]; ebx set inside).
   b. 0x164ee call 0x14bc0 frame/box draw, sprite id esi=0xb if [win+0xb9]
      ==2 else 0x13, rect from [win+0xb5]+4, lib slot via 0x1fc34(eax=lib
      global 0x9f10c, edx=[win+0x18]).
   c. 0x1650e call 0x5caac RECORD-SIZE blit: rect [esp+0x50] + record
      eax=0x1fc34(lib 0x9f10c, [win+0x18]), edx=ecx=0 (unscaled, top-left).
   d. 0x165b3 call 0x5d5a1 SCALED TABLE BLIT behind [win+0xb9] in {1,4}:
      pushes scale pair 0x3333/0x3333 (=0.2 in 16.16!), 0, TABLE 0x48c44,
      0xf/0xf, esi (0xb or 0x13 by the [win+0xb9]==2 leg at 0x164d1),
      record = 0x1fc34(lib 0x9f10c, [win+0x18]), dest rect {x0=0x1da=474,
      y0=7, x1=0x278=632, ...}, scale WORD [win+0x19c8] ANDed 0xffff as edx.
      THE DISC = THIS BLIT: scale 0.2 of a ~70px record = the 14px disc
      (t3 measured 14x14; t3's '0.2-scale suns.shp fit' family: suns k12
      s=0.18 0.808 pair-fit — RESURRECTED, see F14).
3. THE BLIT FIRE (0x5ddb3 inside 0x5d5a1) STACK CARRIES THE CALLER ARGS:
   [esp+0x20..0x3c] = {0x168, 0x2e8af8, 0xb, 0x278, 7, 0x1da, 0x280,
   0x2f2af8} — 0xb, 0x278=632, 7, 0x1da=474, 0x280=640, SURFACE PTR: the
   0x165b3 call args verbatim (0xb = esi sprite-id arg from the ==2 leg =>
   [win+0xb9]==2 at view entry, and the 0x164ee frame-draw leg ALSO ran
   with id 0xb). edi=0x2f72de = surface row 28 col 486: the 4-byte
   transparent store [edi..edi+3] covers cols 486..489 row 28 — THE DISC.
   esi=0x28c69d = SOURCE PIXEL POINTER inside the sprite record (heap).
4. b1 ARTIFACT-FILTER BUG FIXED IN RIG: old==00 is an artifact ONLY if the
   arm-time live value was non-zero (b1 armed at value 0 => 0->11 fires REAL;
   n_real was undercounted 2/5 — all 5 fires are real: blit 11, fill 0, blit
   11, fill 0, blit 11 = repaint loop per pulse-click, each paint = FILL then
   BLIT, the blit writes the LAST value => the DISC IS THE LAST WRITER AT THE
   PIXEL (blit 11 final; live strip row 28 x487=11 CONFIRMS)).
5. THE LIB MANAGER 0x9f10c: static image dword at 0x9f10c+P0 = 0xff0000
   (fixup), runtime dword at linear 0x9f10c = 0 in the b1 save bank, at
   0x242000+0x9f10c = 0 — THE MANAGER POINTER IS RUNTIME-ALLOCATED and NOT
   REACHABLE from the save bank at the static global (fixup target unknown;
   the a3 run must dump [0x9f10c] LIVE). 0x1fc34 = lib slot getter: entry
   stride 13 dwords at mgr+0x7d0, validity byte (entry+0x7cd)>>24, record
   offset field per entry; mgr+0x2eec = load-count check.
6. a2/a3 RIG PATCHES (scripts/tSYSSCR7_session.py): arm CORE (487,15) hot
   cluster (F12); code_stack scan widened to 0x140 bytes + CODE range fixed
   to LINEAR [0x1d4000,0x242000) file=v-P0; esi-relative source-header dump
   (esi-0x40, 24 dwords + rec_ptr candidates); artifact rule per (4).

## F14 — b2 RUN (dbg-tSYSSCR7b2-a1-20261202-075539, rc=0): THE DISC CORE WRITER
IS THE SCALED BLIT AT 0x165b3 — THE 0x16420 WINDOW-PROC PAINT SEQUENCE IS
MEASURED END-TO-END AT PIXEL (487,15).
ARMED (487,15) live value 200 (map state had been repainted once — one
mapidle fire 0->200 by eip 0x4fa7d, an AUDIO-side writer (esi=0x2ba638 = the
static audio object, OQ-027) — mapidle noise, not the disc; n_artifact rule
kept it REAL but it is pre-entry background). VIEW ENTRY (diff 94712) 6 fires,
PER-PULSE CYCLE (2 full cycles, 3 pulses, cap not hit):
  (1) 0x5ea0d FILL writes 0   — ret chain 0x1646f = RET AFTER 'call 0x5e940'
      at 0x1646a in WINDOW PROC 0x16420 (msg 0x1c01). [second cycle chain
      0x551e6/0x56fc5/0x55ea8 = the generic invalidate path — same fill fn
      called from the window-manager repaint too]
  (2) 0x5cf30 (inner copy loop shared by FN 0x5ceb0/0x5caac) writes 200 —
      ret chain 0x5cc24 + 0x16513 = RET AFTER 'call 0x5caac' at 0x1650e:
      the RECORD-SIZE BACKDROP blit (lib slot [ebp+0x18] = window msg word,
      rect = window rect + {0x1d2,0x27f,0x8d} fields) paints the header
      backdrop (value 200 = chrome grey at the core pixel).
  (3) 0x5ddb3 (FN 0x5d5a1 SCALED BLIT) writes 87 — code_stack [0x165b8] =
      RET AFTER 'call 0x5d5a1' AT 0x165b3 — THE STATICALLY-PREDICTED DISC
      CALL SITE (F13 2d) CONFIRMED AS THE CORE'S FINAL WRITER, twice
      (ve#2, ve#5 identical regs: esi=0x28afc5, ebx=0x57=87=blitted byte).
PAINT ORDER AT THE CORE PIXEL: fill(0) -> backdrop record blit(200) ->
SCALED DISC BLIT(87 = FINAL). Live strip row15 x485..491 = 7,11,87,15,238,9,
176 CONFIRMS final 87 at (487,15).
THE 0x5d5a1 ARGS (from the 0x165b3 call site, disasm 0x16541..0x165b3):
  dest rect {x0=0x1da=474, y0=7, x1=0x278=632, y1=0x25=37} (surface coords —
  the header band sub-rect); scale pair 0x3333/0x3333 = 0.2/0.2 pushed at
  0x16556/0x16563; args 0xf,0xf; TABLE ARG 0x48c44; record = 0x1fc34(lib mgr
  0x9f10c, WORD [win+0x19c8]) — A PER-WINDOW LIB SLOT INDEX, and esi=[0x43504]
  (the SELECTED STAR pointer) is live into the call; second scale arg WORD
  [win+0x19c8] AND 0xffff (0x16595) is passed in edx to 0x1fc34 — SAME word:
  the slot index IS [win+0x19c8].
** THE "TRANSLATION TABLE" READING IS WRONG (disasm 0x5dd8f..0x5dde9, re-read
  with the fire context): [ebx*4+0x8458]/[ebx*4+0x8b008] are ADDED TO esi (the
  SOURCE POINTER) — they are SUB-PIXEL STEP-DELTA TABLES (0..4 byte steps from
  the fractional accumulators edx/ecx+adc), NOT palette maps. dest byte =
  SOURCE BYTE RAW. t3/t4's "sprite behind a translation table" caveat is DEAD:
  the disc IS a raw indexed sprite at scale 0.2. t3's best fit suns k12 @
  s=0.18 (pair-fit 0.808) RESURRECTS — re-score at EXACTLY s=0.2.
SOURCE PIXELS (src_hdr dump esi-0x40, ve#2/ve#5 identical — stable heap
sprite): bytes around esi (esi at the core, [esi]=0x57=87 the written byte):
  ... ff ff c0 04 | 05 06 07 09 | 09 0a 0b 0b | 0c 0b 0c ee | 57 57 [57=esi]
  0f 0f | 0f 0f 0f 0f | 0f 0f 57 ee | 0c 0b 0b 0a | 09 08 ad ad | 06 b0 04 ff
  | ff ff ff ff | ff ff 9d c0 ...
  = a RADIAL RAMP {5,6,7,9,a,b,c,ee(238),57(87),0f(15)} with 0xff
  transparent padding — EXACTLY the t3-measured disc palette family. The
  sprite is a decoded .shp record in the heap (b1 esi 0x28c69d vs b2 0x28afc5
  = per-run heap address; CONTENT identical).
LIB MANAGER 0x9f10c: RAW LINEAR 0x9f10c and P0+0x9f10c AND DS+0x9f10c all
read 0/0xff0000/garbage in the save banks — the manager struct is heap
(runtime-allocated; mgr@0xff0000 = fd-filled in the map-state bank). Slot
identity must come from the SPRITE BYTES vs the corpus (offline) or a live
dump DURING the fire (next iteration option).
MAPIDLE NOISE LAW (b2): pixel (487,15) gets ONE map-state write per session
(0->200) from eip 0x4fa7d (audio-object housekeeping path, esi=0x2ba638) —
not the disc; arm-value-0 artifact rule now keyed on arm_val (rig patched).

## F15 — S2b CLOSED (MEASURED): THE HEADER DISC IS suns.shp RECORD [star+0],
### SCALED 0.2, DRAWN RAW — b2 run dbg-tSYSSCR7b2-a1-20261202-075539 +
### offline record match.
THE FIRE CHAIN AT THE CORE PIXEL (487,15) surface, per repaint (2/2 cycles
identical, regs bit-identical ve#2 vs ve#5):
  1. FILL 0   0x5ea0d (FN 0x5e940) ret 0x1646f  (header-band clear)
  2. BACKDROP 200 0x5cf30 (inside FN 0x5ceb0 RLE copier, 0x5ceb0..0x5cf77)
     CALLED FROM FN 0x5caac (ret 0x5cc24 inside 0x5caac) CALLED FROM ret
     0x16513 = AFTER 'call 0x5caac' at 0x1650e; chain also shows 0x15b39
     (inside window-proc fn 0x156d4..0x160cb — the msg dispatcher that
     entered 0x16420) + wm path 0x55226/0x3119e/0x551e6/0x56fc5/0x55ea8
  3. DISC 87  0x5ddb3 (FN 0x5d5a1 SCALED BLITTER) ret 0x165b8 = RET AFTER
     'call 0x5d5a1' AT 0x165b3 — THE PREDICTED SITE (F13). FINAL WRITER.
CALL SITE 0x16541..0x165b3 ARGS — ARG MAP DERIVED FROM THE CALL-SITE PUSH
SEQUENCE (disasm), CONFIRMED AS A VALUE PATTERN in the fire stack: the fire
dump holds [0x1d5a08, 0x2e8ae4, 0x3bbb24, 0xb, 0xf, 0xf, 0x28ac44] =
[ret, rect*, table, recidx, 0xf, 0xf, scratch0x48c44] (the unique value pair
0xf,0xf,0x28ac44 in call-site order; the stack offset esp+0x124 vs the
prologue-math esp+0x110 means the inner loop has UNACCOUNTED pushes between
0x5d5b1 and 0x5ddb3 — the map is call-site-derived + pattern-matched, NOT
prologue-derived).
  rect {x0=0x1da=474, y0=7, x1=0x278=632, y1=0x25=37} SURFACE coords (header
  band); scale pair 0x3333/0x3333 = 0.2/0.2 (16.16, 0x5d5b1 cmp 0x10000);
  flag 0; TABLE arg 0x48c44 (DS) = RUNTIME SCRATCH (below); record INDEX esi
  = [DAT_43504 + 0x0] = THE STAR RECORD WORD +0 — LIVE MEASURED: DAT_43504 ->
  star record with [star+0]=0xb and name 'Vega' at +0x1c (b2 bank 50.sav);
  table ptr eax = 0x1fc34(mgr@0x9f10c, edx=WORD [win+0x19c8]) = 0x3bbb24.
THE RECORD TABLE IS suns.shp IN RAM (b2 bank 59.sav, byte-verified):
  0x3bbb24 magic '1.10' count 13, entry table 8+idx*8, record 11 offset
  0x19c35 = THE FILE OFFSET IN extracted/ascend01/data/suns.shp; FIRST 4096
  BYTES OF RAM REC11 == FILE REC11 (4096/4096 byte-equal); header canvas
  149x149 anchor(75,75) subrect (-45,-45)..(40,43) = 86x89 -> x0.2 = 17.2x17.8
  px. THE SUN LIB = suns.shp, SELECTED PER-WINDOW via slot [win+0x19c8]; THE
  RECORD = [WORD star+0x0] (MEASURED Vega=11; census 15 named stars spans
  0..12 = suns.shp's 13-record range — an INDEX into the sun lib is measured,
  "sun type" is the reading label; t3's best-fit rec 12 may have been the
  t338 capture's own star — UNVERIFIED).
SOURCE PIXELS RAW (fire esi=0x28afc5, src_hdr dump): the bytes AT/around the
core are the DECODED suns.shp rec11 ROW — captured esi-16..esi+15 =
[ff ff c0 04 05 06 07 09|09 0a 0b 0b 0c 0b 0c ee 57 57 0f0f0f0f0f0f0f0f 57 ee
0c 0b 0b 0a ...] == walk_rows_FIX(suns.shp rec11) ROW 10 COLS 29..56 EXACT
(9,10,11,11,12,11,12,238,87,87,15x8,87,238,12,11,11,10,9,8,173,173,6,176,4,
-1=transparent). THE BLIT COPIES RAW INDEX BYTES — 0x8458/0x8b008 ARE
SUB-PIXEL STEP-DELTA TABLES (they ADD to esi, disasm 0x5dda2/0x5ddbd), NOT
palette maps: THE t3/t4 "sprite behind a translation table" HYPOTHESIS IS
DEAD; the corpus gains its FIRST TRUE SPRITE MATCH (no ramp-map needed).
SCRATCH LAW: the blitter decompresses the RLE record INTO the DS:0x48c44
scratch (esi=0x28afc5 = DS+0x48c44+0x381, inside the region t5 called a
'GIF87a' — the STATIC image bytes there are OVERWRITTEN AT RUNTIME by the
decompressed sprite; t5's GIF reading was of the static image, still valid
AS STATIC CONTENT, but the 0x48c44 ARGUMENT TO 0x5d5a1 IS THIS SCRATCH, and
the runtime content is the sun record — no contradiction, both true).
DRAW ORDER LAW (per msg-0x1c01 repaint): fill(0) -> backdrop-record blit
(0x5caac @0x1650e, record = 0x1fc34(mgr,[win+0x18]), paints chrome 200 over
the band) -> SUN BLIT (0x165b3, last writer, raw suns pixels). The map-state
200 write at the core pixel (mapidle fire 0x4fa7d) = the map paint covering
the header — not disc-related.
MAPIDLE NOISE: one map-state write at (487,15) per session by eip 0x4fa7d
(FN 0x4fa54; esi=0x2ba638 = the static audio object of OQ-027 — ROLE NOT
ESTABLISHED, some paint-family writer active in MAP state) — ignore for disc
attribution (paint-order law above; fires once in mapidle, pre-entry).
PORT LAW (S2b closure text for the ledger): header sun disc = suns.shp
record [star.sunType] (13 records, canvas 149x149 anchor 75,75, per-record
signed subrect), drawn RAW (no palette translation) at scale 0.2 into rect
x474..632 y7..37 SURFACE coords (= screen +2,+7 per F12), after the band
fill + backdrop record; disc centre lands at rect origin + anchor*0.2
(474+15=489, 7+15=22 surface) — measured core cluster (487..489, 13..29)
consistent within the dither+scale rounding.

## F16 — RECORD-SELECTION LAW MEASURED + GEOMETRY RECONCILIATION
STAR RECORD WORD +0 = SUN-TYPE INDEX (suns.shp record number). CENSUS (b2
bank 50.sav, star table stride 96 name-anchored at +0x1c around the selected
star Vega 0x255bc5): 15 named stars, [star+0] in 0..12 (Vega 11, Ephemera 9,
Atropos 4, Smorgasbord 0, Delphinius 1, Phoebe 8, Gasball 5, Corncob 0, Hope
6, Mukwonago 5, Buntrusol 6, Gravitus 12, Vernunft 0, Zilker 5, Pindentry 11)
— ALL < 13 = suns.shp record count. The header disc ART IS PER-STAR from the
star record; t3's "suns k12 best" was Gravitus-type (12), the b2 star Vega is
record 11 — the census explains the earlier near-miss.
GEOMETRY (store-offset corrected): the fire EIP 0x5ddb3 FOLLOWS 'mov byte
[edi+1],bl' at 0x5ddb0 (disasm: 0x5ddae je 0x5ddb3 / 0x5ddb0 mov [edi+1],bl),
so the written pixel is EDI+1 = 0x2f525f = SURFACE (487,15) = THE ARMED CORE;
the 4-subpixel group stores [edi..edi+3] = cols 486..489, each skipped when
its source byte == 0xff. Screen (489,22) under the F12 (2,7) offset vs t338
(489.5,21.5) — CONSISTENT. Disc row span surface 13..29 = 17 rows = 86*0.2 =
17.2 (rec-11 subrect 86x89 scaled) — t3's "14x14" was the solid-core measure,
the dither skirt adds rows each side.
DEST-ORIGIN RESIDUAL (honest, NOT derived): the call site passes dest rect
{474,7,632,37} + scale 0.2; 0x5d5a1 computes the sprite origin from rect +
record subrect/anchor (helpers 0x61058/0x6108c read record +8..+0x14), and
the measured landing (core (487,15) = rect.x0+13, rect.y0+8) does NOT match
a naive rect-corner or rect-centre formula — the origin arithmetic inside
0x5d5a1 (0x5d5cd..0x5dd00) is UNREAD and stays a NAMED RESIDUAL (non-gating:
sprite identity + scale + raw-copy law are measured; only placement is open). NAMED RESIDUAL for S2b-port:
derive the dest-origin arithmetic from 0x5d5a1 prologue (0x5d5cd..0x5d659 +
the 0x5dd00 inner-loop setup read partially at F13) if centring must be exact.
DITHER MECHANISM (explains t3's adjacent-index PAIRS with NO palette map):
0x5d5a1 is a 4-pixel-group blitter (0x5dd8f..0x5dde9: 4 source bytes at
esi..esi+3, each skipped if 0xff, each dest advanced by a STEP-DELTA TABLE
[ebx*4+0x8458]/[ebx*4+0x8b008] built from the fractional scale accumulators
edx/ecx via add/adc) — at scale 0.2 only ~1 of every 5 source columns lands;
ADJACENT DEST PIXELS SAMPLE DIFFERENT SOURCE PIXELS whose palette indices
differ by 1-2 — the "dither" IS SUBSAMPLE PHASE, not a palette map. The
t4 top-2-pair score 0.808 was fitting this subsample with a map model.

## F17 — tSYSSCR-7c PORT ITERATION: DEST-ORIGIN RESIDUAL RESOLVED (offline,
### file-verified), LAW READY TO SHIP
The F16 "dest-origin arithmetic unread" residual RESOLVES by the CANVAS-ANCHOR
LAW, verified against the suns.shp FILE (extracted/ascend01/data/suns.shp,
record table re-walked with the shp.h directory law starts[0]=0x10+tsz,
starts[k]=entry k-1): EVERY record k>=1 carries a canvas header u16 quad
(149,149,75,75) = canvas 149x149, ANCHOR (75,75), and the signed bbox
(L,T,R,B) at rec+0x08..0x14 is CANVAS-RELATIVE ANCHOR COORDS (rec11
L=-45,T=-45,R=40,B=43 -> content 86x89 — the F15 header numbers verbatim).
LAW (fit, labelled honestly): the vendor places the CANVAS ANCHOR at
P = dest-rect.origin + scale*anchor (surface coords), then the content at
P + scale*(L,T) — i.e. EXACTLY the port's existing blitShapeScaleF anchor
convention (vendortext.cpp: dest = anchor + round(scale*bbox corner)).
FIT CHECK (rec11, rect {474,7,..} surface, scale 0.2):
  P = (474+round(0.2*75), 7+round(0.2*75)) = (489,22) surface
  content topleft = (489-9, 22-9) = (480,13) surface = screen (482,20)
  blob extent surface x480..496 y13..30 vs MEASURED blob cols 482..496
    rows 13..29 (left cols 480/481 sample source cols 0..9 = transparent
    padding, never painted — consistent)
  CORE: src (col 37, row 10) value 87 -> dest surface
    (480+round(37*0.2), 13+round(10*0.2)) = (487,15) == THE BPLM-ARMED CORE
    PIXEL EXACTLY; screen (489,22) vs t338 (489.5,21.5). The F16 note
    "rect.x0+13, rect.y0+8" IS this law (13 = round(0.2*(75-45))).
  NEAREST-SAMPLE CHECK: SDL nearest downscale src=floor((d+0.5)/0.2): dest
    col 7 -> src 37, dest row 2 -> src 12; rec11 row10 core col 37 -> dest
    col 7 EXACT (round(37*0.2)=7). Core row: src row 10 -> dest row 2.
FILE-VERIFIED RECORD FACTS (this iteration, python walk_rows per shp.md S9):
  count 13; rec11 start 0x19c35 (== F15 RAM rec offset law); row10 cols
  29..52 = [9,10,11,11,12,11,12,238,87,87,15x8,87,238,12,11,11,10,9,8,173,
  173,6,176] == THE CAPTURED FIRE esi ROW (F15) EXACT; rec11 opaque bbox
  = full content 86x89, hot {15,87} px span rows 8..78 cols 12..76 (the
  glow is a DIAMOND BAND, two hot clusters upper-left + lower-right — the
  b1 strip's two hot clusters {87,15} at surface (487,15)+(491,24) map to
  src cols ~35/55 rows ~10/55: consistent with the band, no contradiction).
  RECORD 0 IS DIFFERENT (dims 61x68 u32@+0 law, hot px centroid OFF-CENTRE
  (27,66) vs centre (34,30)) — the anchor law is the k>=1 canvas-header
  family; rec0 is the library canvas master, NOT a header disc candidate
  (the header selector is star-type 0..12 = records k1..k12? NO — census
  values 0..12 index records DIRECTLY (rec0 included); rec0's off-centre
  hot band is a port-side UNKNOWN for type-0 stars, honest seam: the
  MEASURED star Vega=11 pins rec11 only).
PORT PLAN (this iteration): sysview.h sysSunDiscAnchor() = (491,29) SCREEN
(surface rect origin (474,7) + round(0.2*75) each, + (2,7) surface->screen);
ui.cpp header paints blitShapeScaleF(suns lib idx 7, record
statusSunSelector(star.type), anchor, 0.2) AFTER the backdrop, BEFORE the
name/class text (vendor order fill->backdrop->SUN last; text order vs sun
unread, sun-before-text chosen: text is at x515+, disc ends x498 — no
overlap, order unobservable). Log line 'ui sysview sun rec N' once for the
witness. Pins: record-11 captured row byte-exact via ShapeLibrary::decode;
canvas-anchor law recs 1..12; anchor/dest geometry (491,29)->(482,20);
wiring statement pin. Witness: seed 5 header disc hot-pixel cluster at the
predicted cell, expected idx decoded from suns.shp at the sampled src coord.

## F18 — PORT LANDED + LIVE WITNESS PASS (tSYSSCR-7c close-out)
PORT: sysview.h kSysSun* constants + sysSunDiscAnchor() (= (491,29) screen);
ui.cpp system-view header paints blitShapeScaleF(suns lib 7, sun-type
record, anchor, 0.2) after the backdrop, before the name/class text, with
the change-only log 'ui sysview sun rec N anchor 491,29 scale 0.2'.
PINS test_sundisc_tsysscr7.cpp x4 SUITE 709/0; MUTATION 4/4 CAUGHT
(scripts/tSYSSCR7c_mutate.sh; M4 first attempt was a NO-OP — patched
sysview.cpp for a constant living in sysview.h (tPF-10 trap repeat)).
WITNESS scripts/tSYSSCR7c_witness.sh VERDICT PASS (seed 5, Xvfb :98,
nav RESUME->STATUS->row0-sun per tSYSSCR1 law): log line rec=8 anchor
(491,29) scale 0.2 (home star Amoroso type 8 = suns rec 8 — dimsCheck
row0-sun 107x107 corroborates); dest box (480,18) 21x21 (bbox -53,-54
107x107 x 0.2); 349/349 OPAQUE dest pixels == decoded-rec8 SDL-nearest
downsample through game.pal bit-replication EXACT (the exact-match rate is
possible because the port IS the law — the witness grades the RENDER against
the record, not against the vendor); 42 distinct colours in the box (not a
flat fill); header name green (0,170,81) at (515,10) intact (regression).
WITNESS HARNESS NOTE: 'window died before release' xsend notes at startup
are benign here (the app was still booting; the shots + log lines landed —
the PASS assertions are log+pixel, not xsend acks).
