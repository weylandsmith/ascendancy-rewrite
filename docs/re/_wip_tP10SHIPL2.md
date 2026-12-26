# tP10-SHIPCMD-L2 WIP — SHIP-CONTEXT RIGHT PANE (D48 item L2)

Task (docs/STATE.md NEXT tP10-SHIPCMD-L2, USER LAW D48 item L2): on ship
selection the right pane switches to a SHIP CONTEXT showing the ship's
systems, with WEAPON SYSTEMS SELECTABLE there. L1 (select) + L3 (lane click =
move) landed 2026-12-26 (LANDED tP10-SHIPCMD). L2 is the prerequisite for L6
(attack orders need a selected weapon system).

D46 evidence discipline: the vendor pane is the BatModeWnd object-DETAIL
repaint. TRIGGER known (the select itself). The PREDICATE chain for WHICH
system rows are listed/clickable is the unknown — decode from SAVE RUNTIME
BYTES (tNOTATION-1: the restored image is corrupted in this region).

## F0 — SITTING CHECK (mandatory pre-task)
work/r1/playcap/live-timeline.jsonl mtime 2026-12-24 01:25:34 (521,342 lines,
12,609,433,278 bytes). Last commit 18f32416 (2026-12-26). The timeline
predates the last iteration's commit — NO new sitting. r1_t85g_sitting.py NOT
owed; the STATE.md assignment stands.

## F1 — THE PANEL-MODE DISPATCH AND ITS FOUR PAINTERS, RE-READ FROM SAVE
## RUNTIME BYTES (save 49.sav, H=0x88, P0=0x1bf450; NOT the restored image).
Re-derived the two tables the banked F2b/F3 docs asserted from the CORRUPTED
restored image. Both are now MEASURED from runtime code bytes
(scripts/tP10SYSROW2_lin.py + a direct struct read of the save Memory member):

fn 0x16754 (the "0x16741" fn; real prologue 0x16754) is the BatModeWnd
panel-MODE REPAINT dispatcher. Body 0x1676d `mov al,[esi+0xb9]; dec al; cmp
al,3; ja 0x168a8; jmp dword cs:[eax*4 + 0x1d5b94]` (guest table 0x1d5b94, read
at blob index 0x1d5b94+H, entries minus P0):
  mode byte [win+0xb9] = 1 -> file 0x1678a   painter imm 0x1d4010 -> 0x14bc0
  mode byte [win+0xb9] = 2 -> file 0x168c6   painter imm 0x1d4668 -> 0x15218
  mode byte [win+0xb9] = 3 -> file 0x16aba   painter imm 0x1d4878 -> 0x15428
  mode byte [win+0xb9] = 4 -> file 0x16c17   painter imm 0x1d4010 -> 0x14bc0
(measured: imm@0x16799=ba 10401d00; 0x16909=ba 68461d00; 0x16ac9=ba 78481d00;
0x16c26=ba 10401d00. runtime imm - P0 = the file offset. This CONFIRMS the
F2b restored-image decode 0x14bc0/0x15218/0x15428/0x14bc0 — the F2b "arm 3's
0x15218 is the least certain" seam is now CLOSED: the runtime immediate at
0x16909 IS 0x1d4668 = file 0x15218, read off save bytes, immune to the
restored-image corruption that made F2b hedge.)

MODE SEMANTICS (from the banked F2b/F3 + tSYS2DETAIL, cross-checked):
  mode 1 = own-SHIPS list (painter 0x14bc0, loops [0x43504] records
           [rec+0x58]==4 && owner==race)  <-- the FLEET list, not the detail
  mode 2 = painter 0x15218, needs [win+0xac] (selected record) != 0
  mode 3 = the BUILD-SLOT detail list (painter 0x15428) — ported already
           (tSYS2-DETAIL: occupied cell-slots with planitem flag&4)
  mode 4 = object list over [0x43504] (painter 0x14bc0)
[win+0xb9]=2 is the SHIP-detail mode (tSYS2DETAIL F4: b9==2 -> ebx=0 ->
0x14d07 SHIP art arm in the header painter 0x14bc0; frame k11). So the SHIP
context pane = b9=2, header painter 0x14bc0 ship arm (already banked) + ROW
painter 0x15218 (THIS task's decode target).

## F2 — NEXT: decode the mode-2 arm 0x168c6 (the row-list SOURCE: which
## records become rows) and the row painter 0x15218 (what each row draws:
## the ship's systems, and whether a row is a selectable WEAPON system).
