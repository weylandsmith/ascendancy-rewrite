# FLOW MAP — the EVENT POPUP surface (EVENTWIN ring-B queue)

Created t631-POPUPQUEUE 2026-12-15. The EVIDENCE-ROLE LAW (D46, 2026-12-14)
makes the FLOW the porting unit for an interactive surface, not the address:
input event -> handler fn @addr -> predicate chain -> effect fn ->
presentation, one row per player action, every cell an address or explicitly
UNKNOWN. Cite a row id (EP-<n>) in any commit that touches this surface.

All addresses are payload-relative in `work/ascend_restored.bin` (base-0: file
offset == address; pointer law P0 = B - 0x14bb0 per OQ-011), disassembled with
capstone 5.0.7 through `scripts/t399_disasm.py START END` under
`/home/hrethric/tools/revenv/bin/python` (the system python3 has no capstone).

## THE MACHINERY IN ONE PARAGRAPH

The vendor does not fire a popup when an event happens. Producers POST a
10-byte record to a 32-deep ring on the campaign object (`FUN_00055a60`, 19
call sites, censused in `planets-ui.md` S2-S3), and a POLL inside the core
state pump hands out ONE record per pass when three predicates hold. The popup
then RUNS INSIDE that pump call through a modal runner, which arms a flag that
itself fails one of the three predicates — so "only one popup at a time" and
"the next popup waits until the player is back on the galaxy map" are the same
test, not two rules. Full derivation: `_wip_t631popupqueue.md` W0..W4.

## THE PREDICATE CHAIN (shared by every row)

| # | predicate | addr | meaning |
|---|---|---|---|
| P1 | ring-B non-empty | 0x54b51 `cmp word [core+0x475a],0` | a record is queued |
| P2 | current state == 1 | 0x54b5b/0x54b61 `sar 16` / 0x54b64 `cmp eax,1` | `[core+0x4226]>>16` IS the current state id (`core+0x4228`; ships.md S56 t337, measured histogram {0:122, 1:236, 16:5, 17:174} over 537 saves). 1 = galaxy map. Planet 17, system 16, research 20 all FAIL. |
| P3 | no modal pump armed | 0x54b69 `cmp dword [core+0x489e],0` | armed to -1 only at 0x555ac (inside the nested pump loop 0x5558c); disarmed at 0x5450a / 0x54a26 / 0x54ecb / 0x56324 |
| P4 | pump re-entrancy | 0x55af3 `cmp dword [0x7a358],-1` | bail if already pumping |
| P5 | ring-B count | 0x55b00 `[core+0x4758]>>16 != 0` | bail if empty |

Call site 0x54b74 (sole rel32 caller of the pump 0x55ae8). Poll entry:
`FUN_00054650` reached once per main-loop pass from 0x217b3 (inside 0x20fd4,
whose own caller 0x7b817 sits in the program-entry trampoline 0x7b7d7) and once
per nested-pump pass from 0x555f9 (inside 0x5558c).

## ROWS — one per player action

| row | player action | trigger | handler @addr | predicate chain | effect fn | presentation |
|---|---|---|---|---|---|---|
| EP-1 | (nothing — an event arrived while on the galaxy map) | the main-loop poll, NOT an input event | pump `FUN_00055ae8` @0x55ae8 | P1 0x54b51, P2 0x54b64, P3 0x54b69, P4 0x55af3, P5 0x55b00 | `FUN_0005526c` @0x5526c via 0x55b88 (only when `ds:0x10ba4 == 0`, 0x55b80) | the modal runner paints the EVENTWIN dialog; 0x34a04 lays the button band (tEVENTBTN) |
| EP-2 | (an event arrived while on the planet / system / research screen) | the poll runs and P2 FAILS at 0x54b64 -> `jne 0x54b79`, the pump is never called | — (no handler runs) | P2 fails; the record stays in the ring | none | none — the popup simply does not appear; it appears on the first pass after the state returns to 1 |
| EP-3 | (a second event is queued while a popup is on screen) | the poll runs and P3 FAILS at 0x54b69 (the runner armed `[core+0x489e] = -1` at 0x555ac) | — | P3 fails | none | one popup at a time; the second record waits |
| EP-4 | click "Go to Planet" / "Go to Research" on the popup | the modal runner returns the button's msg id (`0x5526c` -> eax -> `[esp+8]`, 0x55b8f) | pump type tree 0x55cbc..0x55d69 | the record's TYPE word selects the arm; the button value discriminates at 0x55c46 / 0x55c44 / 0x55d25 (`cmp [esp+8],1` / `2`) | cursor advance 0x55d6f happens FIRST, then the ring-A post 0x55da3..0x55dac (`FUN_00056ad4` code 1, param = the arm `edi`) | the resolver's code-1 arm 0x55e8e..0x55ea3 calls SET-STATE `FUN_00056e10` with that param -> the screen changes; the rest of the queue now fails P2 |
| EP-5 | click "OK" (msg 0) | same runner return | 0x55ba1 `test eax,eax` / `je 0x55d6f` null arm | the button value IS the test | cursor advance only | no state switch at all (edi stays 0, so 0x55d9c `test ebx,ebx / je 0x55db1` skips the post) |
| EP-6 | press Escape on the popup | **CLOSED tEVQ-ESCAPE 2026-12-18.** TRIGGER = BIOS scan code 1 written to `ds:0x484c4` by the INT-16h reader `FUN_0002a5f0` (0x2a721 `sar eax,8` / 0x2a72a store, pending flag `[0x484a0]=-1` at 0x2a724) or by the DOSBox record path `FUN_0002a838` kind 3 (0x2a91d store, flag at 0x2a92d); consumed by the core pump `FUN_00054650` at Gate A 0x54823 (`[0x484a0]==-1`) + Gate B 0x54939/0x54943/0x5494a (`[0x484a4]==-1` OR key==1 — ESC is the ONE exempted key), then the sole call 0x54951 -> hotkey dispatcher `FUN_00054d18` tree 0x54faf -> 0x54ff1 `cmp ax,1 / jbe 0x54e96` | arm 0x54e96 (see predicate) | `[core+0x489e] != 0` (0x54e96) selects the DISARM leg; `== 0` selects the screen-pop leg 0x54eb7->`FUN_00057020` (tESC1 P3/P4), and state 0x11 makes ESC inert (0x54ea8) | disarm 0x54ecb `[core+0x489e]=0` + 0x54ed5 `[core+0x48a2]=0` -> nested-pump guard B 0x555d1 `cmp edi,-1` fails -> `FUN_0005558c` exits at 0x55624 -> runner `FUN_0005526c` returns `[ebp+0x48a2]` = **0** (tail 0x554b2) -> pump 0x55ba1 `test eax,eax / je 0x55d6f` = the NULL-ARM path | result 0 is the OK-button value, so Escape is **indistinguishable from clicking OK**: record consumed (cursor advance 0x55d6f), no goto posted, same screen; P3 passes again so the queue resumes next pass. Full derivation `docs/re/_wip_tEVQESCAPE.md` P1..P8 |
| EP-7 | (continuous advance / NEXTTURN while a popup is pending) | the same poll, the site just after the pump | 0x54b79..0x54ba3 | ring-B EMPTY (0x54b82 `[core+0x4758]>>16`) AND no modal pump (0x54b8f) — NOTE: no state term here | `FUN_00056ad4(0x56ad4)` posting msg 7 | the turn advances |
| EP-8 | (a producer posts while the ring is full) | any of the 19 `call 0x55a60` sites | post fn `FUN_00055a60` @0x55a60 | 0x55a66 `ds:0x10ba4 == -1` -> refuse; 0x55a7f `cmp edx,0x20` (write cursor hi word) -> refuse | none (returns 0 without storing, 0x55a84..0x55a8a) | the 33rd pending event is silently dropped |

## WHAT THE PORT DOES (t631-POPUPQUEUE)

`rewrite/src/ui/layout.h` `eventPumpOpen(stateId, ringNonEmpty,
modalPumpArmed)` = P1 & P2 & P3; `kEventRingCap = 32` = EP-8.
`rewrite/src/ui/ui.cpp` gates the notice modal through that lambda at all four
use sites (three input legs + the paint), re-evaluated per use rather than
snapshotted, and caps the drain at 32. The cont-advance halt already matched
EP-7 (tHALT-1: `contMode && !noticeQueue.empty()`), so it needed no change —
which is exactly why the user saw the halt working and the popup misplaced:
the port had one of the three legs.

## RESIDUES ON THIS SURFACE (honest negatives)

- RING LIFETIME ACROSS A TITLE RETURN — CLOSED tP9-EVQREPLAY 2026-12-20
  (`docs/re/_wip_tP9EVQREPLAY.md` F1-F6): the ring is GAME-OBJECT state
  (0x7a35c +0x475a write / +0x475c read cursor, records +0x475e stride 10);
  the ONLY stores to either cursor in the whole payload are the post-fn INC
  (0x55acc/0x55ad9) and the consume-path reset pair 0x55d8a/0x55d93 (read
  cursor catches write cursor) — no eject-side, title-side or mode-side
  clear exists (exhaustive aligned-disp census, scripts/tEVQESCAPE_xref3.py;
  the +0x4758 stores near the ring belong to the SEPARATE screen-history
  ring +0x4736/depth +0x4756 in SET-STATE 0x56e10 / POP-STATE 0x57020).
  Saves carry the ring EMPTY (cursors 0/0 + all-0xffff screen-ring canary
  100/100 banked saves, convention-A addressing). So: NO drain-on-eject may
  be ported (no TRIGGER calls one), and a LOAD starts with nothing queued.
  The port's stand-in moved from runCampaignUi locals to Campaign state
  (campaign.h noticeQueue_/noticeSeen_; load reset in readCampaignStateInto)
  — pins test_noticering_tp9evqreplay.cpp.

- ~~EP-6's input edge is UNKNOWN~~ **CLOSED tEVQ-ESCAPE 2026-12-18** —
  `docs/re/_wip_tEVQESCAPE.md` P1..P8 traces TRIGGER -> PREDICATE -> EFFECT at
  bytes, and P7 shows the port's Escape legs (ui.cpp:1306 notice-escape,
  ui.cpp:1375 -> `doEscape` pop leg) already match it, so the selfplay
  close_eventwin inheritance is now CORROBORATED by the vendor's own edge rather
  than merely un-contradicted. Two residues remain from that work: (i) Gate B's
  modifier word `[0x484a4]` being ALT is [inferred] from BIOS INT 16h AH=02
  bit-3 semantics, not vendor-named — settle by pressing ESC with/without Alt in
  a capture; (ii) the whole EP-6 chain is static-only, so it wants the same live
  witness as EP-2 (one playcap sitting with an EVENTWIN up). See also the new
  queue candidate **tALTGATE-1** (the 11 global hotkey arms behind Gate B, and
  whether the port's RETURN/SPACE next-turn has any vendor basis at all) in
  `_wip_tEVQESCAPE.md`.
- No LIVE witness of a held popup. The gate is static disassembly plus t337's
  537-save state-id histogram; "the vendor visibly waits" is INFERRED from the
  gate plus the user's own report of the original. A capture witness would
  upgrade EP-2 from [verified gate] + [inferred behaviour] to witnessed.
- `ds:0x10ba4` (the 0x55b80 guard on running the modal runner, and the same
  test the SPLIT LAW uses at 0x3eb22 for AI-vs-local ability dispatch) is read
  here as "run the dialog only for the local race" BY ANALOGY to aicode.md
  S7.2; its two store sites are 0x21aa0 and 0x52cc6 (aicode.md S7.3) and no
  popup-specific writer was found. Not claimed as measured for this surface.
- The `0x5526c` runner's own internals (vtable calls at 0x552d3 / 0x553cb, the
  child-window teardown loop 0x5540b..0x55438) are NOT mapped. This map covers
  why a popup appears or waits, not how the dialog paints.
