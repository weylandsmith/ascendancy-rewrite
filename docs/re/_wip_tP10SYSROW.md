# _wip_tP10SYSROW.md — SYSTEM-VIEW PLANET ROW -> PLANET SCREEN (TRIGGER hunt)

Task: STATE.md NEXT tP10-SYSVIEW-remnant (d) — "I'm unable to double-click
other planets in the system and view them (pull up the planet screen for
them)" (D-ADJ playtest-10 note 4, docs/DECISIONS.md:1703). D46 discipline:
establish the vendor TRIGGER -> PREDICATE chain before porting anything.

## F0 — SITTING CHECK
work/r1/playcap/live-timeline.jsonl mtime 2026-12-24 01:25:34, 521,342 lines,
12,609,433,278 bytes; last commit f4f14c8d 2026-12-25 01:23:32. The timeline
predates the last iteration's commit, so no new sitting happened: r1_t85g_sitting.py
is NOT owed and the assignment stands.

## F1 — TOOLING: the restored image CANNOT disassemble this region; the save's
## runtime bytes can, and jump-table displacements need the +H bias.
`work/ascend_restored.bin` at 0x16741 disassembles to garbage (`ficomp dword
[ebx+0x1d]`) while the SAVE's runtime bytes at the same file offset decode
cleanly (`push ebx / push ecx / ... sub esp,0x384`) — BLOCKED.md tNOTATION-1
defect (a) confirmed at a NEW site (140 differing bytes in 0x16000..0x17000;
21,258 across the whole code span 0x14bb0..0x82bb0, save 49.sav).
NEW PITFALL FOUND THIS ITERATION (extends tNOTATION-1, which only covered
DATA immediates): an indirect-jump TABLE DISPLACEMENT is a GUEST ADDRESS, and
the save blob index of guest address g is g + H (H = the BDA header shift),
NOT g. Reading the 0x16782 table blob-indexed-as-guest gives
{0xa5002bf3, 0xa5a5a5a5, ...} garbage; reading it at blob index 0x1d5b94+H
gives the four real arm addresses. Conversely a code address v found IN the
blob maps back to file offset v - P0 - H.
Instrument: scripts/tP10SYSROW_decode.py (modes disasm/words/bytes/callers;
resolves `jmp dword cs:[eax*4+disp]` tables automatically and prints each arm
as a file offset). H=0x88 P0=0x1bf450 for save 49.sav (derived, not hard-coded).

## F2 — THE SYSTEM-VIEW LIST WINDOW'S MESSAGE HANDLER IS THE SHARED TYPE-10
## CLASS HANDLER, SO THE ROW PRESS EMITS 0x1c01 TO ITS PARENT (inferred from
## class law + the fleet-list flow map; the BatControlWnd arm is F3).
docs/re/_wip_tSHIPYARD4b.md F1/F2: TYPE-10 windows install class table 0x88820
whose MSG slot is fn_0x32664. BatListWnd is TYPE 10 PARENT BatControlWnd
(docs/re/_wip_t296.md:58, rect 474,142-632,394) — the same class as
STATSHIPLST. docs/re/flowmap-fleetlist.md row R4: for STATSHIPLST, msg 4
(left press) inside the row rect -> fn_0x32664 0x328e0 arm -> in-rect test
0x32730..0x3274e -> 0x32754 (msg != 0xc) -> fn_0x33320, whose gates are
0x33340 (X < [w+0x10]-[w+0xbf]), 0x3334d (hover row != -1), 0x33356
([0x9f100]==0), and whose EFFECT is fn_0x56ca4 POSTING 0x1c01 to the window in
[w+0x63] (the PARENT's registry slot) carrying ecx = the hover row and the
pushed msg id. FLEETWND then kind-dispatches at 0x52059 (byte [rec+0x58]).
So the system view's planet row should already be emitting 0x1c01 at
BatControlWnd on a single press; what BatControlWnd DOES with it is F3.

## F3 — NEXT: BatControlWnd's message handler and its 0x1c01 arm.
Known shape (docs/re/_wip_tSYS2DETAIL.md F5/F3b): fn 0x16754 (the "0x16741"
fn — real prologue 0x16754, the docs' 0x16741 is the image's corrupted
disasm start) is a PANEL-MODE repaint dispatched on BYTE[esi+0xb9]-1 through
the 4-entry table at guest 0x1d5b94 = file arms {1:0x16702, 2:0x1683e,
3:0x16a32, 4:0x16b8f} (measured this iteration from save runtime bytes; the
image's table at file 0x1b94 reads 0x70001/0x980208c3 garbage). The MESSAGE
dispatcher is the 0x15xxx family (writers of [win+0xb9]: 0x15b1e=2,
0x15b48=3, 0x15b51=1, 0x15842=1, 0x1584b=4; "message-arg dispatcher at
0x15b72 maps arg2->mode3, arg3->mode2").
