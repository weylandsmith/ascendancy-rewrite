# STATE — machine-readable working memory for the closeout loop (v2)
# A fresh session must be able to resume from THIS file alone.
# Patch discipline: ONE patch per region, read_file verify after. t347
# specifics: the patch tool DROPS the trailing newline of old_string when
# old_string ends with one — never end old_string at a bare newline; for
# multi-line insertions use execute_code's patch() with explicit \n.
# HISTORY (ROTATED 2026-12-07): every LANDED block older than the 10 most
# recent lives in docs/LANDED-ARCHIVE.md (append-only, newest-first, verbatim —
# rotate with scripts/rotate_landed.py --keep 10, verify with
# scripts/verify_rotation.py; gate FAILS if this file exceeds 250 KB so it
# cannot silently re-grow). Earlier archives: every LANDED block t1..t292, the
# full per-iteration narrative, and the pre-slim copy of this file live in
# archive/state-v2-full/2026-11-03/STATE.md (md5 a2faccfb648418045b2647be66364f10);
# v1: archive/ralph-v1/STATE.md. A LANDED block is written once per iteration and
# is working memory only AFTER its task closes — the durable laws were distilled
# into docs/re/*.md at landing time, which is why the archive copy costs nothing.
# USER-FACING asks live in docs/DECISIONS.md (read it; do not answer FOR the user).

phase: P7-closeout
milestone: 6  # keep 6: gate.sh keys build/test/boot stages off milestone >= 3; lowering it silently guts the gate
updated: 2026-12-28T04:45
policy: strict-close  # FINAL-DEFAULT never closes an OQ; only cited measurement does (docs/GOAL.txt)
## LEDGER (statuses mirror docs/OPEN-QUESTIONS.md — that file is the record;
## this is the fast index. RE-DERIVE via scripts/ledger_index_check.py, never
## hand-edit; gate 3t runs both audits every gate.)
ledger:
  closed:
    - "OQ-021 end-ctrl threshold CLOSED 2026-11-03 t292 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-027 intro TUNEID index base per-button (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-026 visibility layer CLOSED 2026-10-29 t195 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-001 cob offsets N not N (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-002 FLIC codec both vendor videos (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-023 relation-state enum semantics CLOSED 2026-10-29 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-022 music span-vs-check contradiction CLOSED 2026-10-07 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-024 planet GOVERNOR assignment law CLOSED (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-007 text encodings CP437 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-008 loader model usable for control (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-009 AI data side 21 raceNN (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-011 POINTER LAW runtime u32 P0 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-017 vendor fnt codec wired into (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-013 RESTREE LIVE TABLE LAW in (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-014 PLANITEM LAWS loader FUN 00037fc0 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-004 TABLE LOADING COB GRAMMAR pool-relative (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-018 soundfx txt header pairs VOC (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-010 combat application law CLOSED t89 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-006 headerless sample rate CLOSED 2026-10-07 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-012 mapgen CLOSED t78 a size (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-015 DA template selection order full (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-020 ability charge days CLOSED t100 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-025 mapgen non-default-density POSITION law CLOSED (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-003 gam packed-entropy residue CLOSED t181 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
    - "OQ-005 shp pixel codec CLOSED 2026-11-09 (evidence: grep this id in docs/OPEN-QUESTIONS.md)"
  open:
    - "OQ-016 campaign per-turn constants — scope NARROWED t29: income,
      growth, cadence, build order, AI SELECTOR LAW (S9) and POP-CAP SEED LAW
      (S10) closed (income-law.md S6..S10). STILL OPEN: per-cell
      terrain/nuke wiring, home-placement verification, +2 residual minutiae
      (0.4% samples). (scenario-template preset source CLOSED t294 — file
      table planitem.txt, income-law t294 block) (t326 preflight census
      2026-11-07: known-tech mask field LOCATED ds:0x7478e+0x4b*i; Phase
      Bomb tech ALREADY owned by races 0+2; launch-msg post hunt narrowed to
      the fn(0x17c54)/fn(0x16147) walk — income-law.md S-T326.)"
    - "OQ-019 ship design model (hull+gizmo inventory, cost hack, Orbital
      Docks); per-ship combat application = OQ-010 aggregate caveats S2i"

## WHAT IS IN HAND (tools + laws — start here, not from scratch)
Full pre-slim text + all measurement provenance: archive copy above + docs/re/.
- DEBUGGER LIVE: master-built dosbox-x with C_DEBUG+C_HEAVY_DEBUG (BPLM/BPPM/
  RUNWATCH/mcp_server verified in binary; source work/r1/dbx-build/dosbox-x-master,
  autotools env work/r1/localprefix/autotools.env.sh). Operating rules + build
  recipe: docs/re/dosbox-debugger.md. It CLOSED OQ-021 (t290/t292). NEVER
  replaces /usr/bin/dosbox-x; scratch sessions only.
- POINTER LAW (OQ-011 CLOSED): runtime_u32 = P0 + payload_file_offset; P0 = B - H;
  guest linear == physical. Save-ZIP member index for Ghidra address X of
  runtime data = B + 0x82BB0 + X; member byte -> physical = member - 0x88.
  H=136 for dfsg 2025.02.01 (re-derive per build). OFF-BY-H DISCIPLINE (t286b):
  anything found BY A MEMBER SCAN is a member index — convert before BPLM or any
  linear consumer. B via scripts/r1_sav_scan.py, NEVER hard-coded. POINTER-VALUE
  LAW (t298, ships.md S26 c.1, BINDING): u32 values STORED in RAM are guest-
  PHYSICAL — read the target at member index value+0x88; scan patterns must be
  (member-0x88), never the member value (t297-B false zero-refuted by this).
- V LAW (OQ-021 CLOSED): V = DAT_000482fb controlled-systems count, producer
  FUN_00024274 replayable via scripts/r284_vreplay.py [dir...]; victory
  comparator V >= floor(2T/3)+1 (FUN_00024a34; docs/re/score.md S18-S20).
- CAPTURE: scripts/r1_savestate.sh + r1_deepcapture.sh + r1_playcap_vnc.sh
  (production session, TL default 172800) + r1_playcap_watch.py (ring writer) +
  r1_game_health.py (self-heal) + r1_t261_drive.py (drive class, t289/t285 laws
  implemented) + r287_title_nav/r287_vncinput (title recovery) + r290_poke_session.py
  (debugger poke skeleton) + r1_wp_session.py (watchpoint sessions).
- TURN COUNTER u16 guest-phys 0x254e10; day == turn (t249b). STAR TABLE stride 96
  name-anchored (battery r1_star_table.py, gate 3s); planet records NAME+0x33 ==
  owner race, star+0x14&0x7f == OR(1<<owner) (t248), star+0x5a = colonized count;
  PLANETALLOC header = screen-open snapshot u16[list+0x8c7] (t249) — ring
  planets_mine counts STARS, header counts PLANETS (t247 law: 102 = 100 sole + 2
  co-owned). Full tables: docs/re/r1-savestate.md + docs/re/selfplay.md.
- RESTORED IMAGE for Ghidra: work/ascend_restored.bin (r1_restore_sites.py);
  ghp5 1,144 functions (work/functions_full.tsv); module attribution
  scripts/attribution_scan.py + gate 3r. Static trust boundary: rel32 edges +
  rewritten-site immediates ONLY; t212/t213 verdict: offline static EXHAUSTED.
- Gate: bash scripts/gate.sh is the single verification command (~2-3 min); R1
  attempts are NEVER gate stages. Ledger: python3 scripts/ledger_audit.py AND
  scripts/ledger_index_check.py must print OK (both in gate 3t).
## NEXT ACTION (exactly one)
NEXT tP15-HOTFACE-MAP (THE STRATEGIC-MAP TOGGLE ROW HAS NO HOT FACE — the
law tP14-HOTFACE just measured is a GENERIC WIDGET law, and one more painted
button surface in the port still ignores it). ORDERING: tP14-HOTFACE LANDED
this iteration and established the law for the SYSTEM console (the button
under the pointer repaints its SHAPEFRAME through the palette-translation
blitter: well idx 242 -> 150 teal, and for a TYPE-25 toggle that is ON, 242 ->
202 (77,60,85); docs/re/_wip_tP14PANEPIC.md F7..F12). The vendor's paint pair
FUN_000317bc (cold, plain blit FUN_0005caac) / FUN_00031a30 (hot, remap blit
FUN_0005cf77+0x5cf96 through slot [pal_base+0xf2], 0x96 normal / 0xca when
[win+0xab] == -1) is the GENERIC widget vtable pair, dispatched by the
mouse-over test at 0x317d4 (DAT_0007d35e == [win+0x41]) — so it governs EVERY
windows.txt button, not just the system console. The strategic-map toggle row
(TOGLANES/TOGEMPIRE/TOGSHIPS/TOGCOLONIES, TYPE 25, PARENT COSMOSWnd, msg
57/60/58/61, STATE "3 1 7 13") is the next surface: the port paints it at
rewrite/src/ui/ui.cpp ~5637 (kMapCtl, 1starmap k15..k18) with the t425c ON swap
242->80 and NO hover arm at all, so hovering a map toggle does nothing while
the original turns it purple (ON) / teal (OFF). DO: (1) port the hover arm on
that leg using the SAME kSysCtlWellHotIdx/kSysCtlWellOnHotIdx pair (the
widget-class evidence transfers: TOGGRID is TYPE 25 too and its ON+hover
purple idx 202 is WITNESSED at t338 frames 27/28 — say plainly in the law doc
that the MAP row's own ON+hover is a class transfer, not a direct witness, and
that OFF+hover has NO witness anywhere: F12 swept all 8316 PNGs under work/r1/
and the only two hits were a different screen, the galaxy-size chooser). (2)
CENSUS the remaining painted button surfaces for the same gap and NAME them in
docs/re/_wip_tP14PANEPIC.md (F13) without porting them: the ship-design tabs
ALREADY have it (t631-SHIPBUILD2-R2, kTabWellHoverIdx 150), so the census is
for what is left (fleet-list rows use a different law — the 0xf3 hover-ink law
in docs/re/flowmap-fleetlist.md R1 — do NOT re-port that as a well swap). (3)
WITNESS on the port's own map screen (scripts/tP14HOTFACE_witness.sh is the
template: WARP-only steps, then scripts/tP14HOTFACE_census.py-style rect
census; the map screen is state 1 and needs no save navigation beyond loading
a game). Pin in rewrite/tests/ mirroring test_hotface_tp14hotface.cpp P1/P3.
DO NOT: invent a hover face for any widget whose TYPE is not 0/25 without a
witness; port Pass/Auto round-advance (D46 BLOCKED — TRIGGER UNKNOWN, writer
0x21a82 has zero call edges); re-derive the system-console law (F7..F12 are
the record); touch the targeting presentation (_wip_tGIZMOTARGET.md); start
the push (P13 push-now answer UNANSWERED as of this iteration — grep
docs/DECISIONS.md for 'P13 ' first; a push-now answer JUMPS the queue,
procedure docs/re/_wip_tPUSH11.md).

FLAT QUEUE (one row each; superseded text deleted — git history is the
archive):
- PLAYTEST-13 ANSWER PICKUP: grep docs/DECISIONS.md for "P13 " lines (page
  scripts/tP13_ruling_page.py, live 2026-12-26; Question 6 OTHER^ITEMS LIST
  ADDED 2026-12-28 — field 'P13 other-items list =', answers uncolonised-ok /
  only-foreign / look-wrong / not-yet; UNANSWERED as of 2026-12-28). Any "no"
  on P13 select/attack/orders -> that leg becomes the next measure task WITH
  the user's witness attached. 'only-foreign' REOPENS the LOOP-B uncolonised
  content law (F1/26-vs-25-row census would be the counter-evidence — argue
  with it); 'look-wrong' on the button faces is now MOOT — tP14-HOTFACE
  measured the face as the POINTER's hover face (not a pressed/mode face) and
  ported it (_wip_tP14PANEPIC F9); a 'look-wrong' answer on a build after this
  one means re-census the port against F9's per-rect well counts, not a new law.
- tP10-OTHERITEMS RESIDUAL (small, do after the playtest verdict): the
  per-planet-owner model gap (F9/F11: a foreign colony inside a PLAYER star
  is unrepresentable — 17/18 agreement on the live ring, Fomalhaut the sole
  disagreement; unreachable in the port today). Only live if the user's
  witness shows a row-content mismatch; otherwise stays a named seam in
  _wip_tP10OTHERITEMS.md F11.
- tP10-SHIPL6-TARGETS remaining named seams (docs/re/_wip_tP10SHIPL6TARGETS.md
  PORT section): power-afford gate (ShipInTransit has no power word — same
  seam as requestAttack (b); also blocks the gizmo power spend 0x4cbe3);
  [ship+0x9c] bit-4 budget doubler (no status word); design[+0x3a]
  name-vs-gizmos.txt mapping (match on value triples, report ambiguity; do
  NOT conflate with the cidx->file-index identity 76/76 of
  tP10-LANEBLOCK-PORT F4).
- tP10-SHIPCMD-L2 named seams (paint pass): child show/hide msg 0x53 via
  0x56ca4@0x15f6d; slot ACTIVE/charges dword (OQ-019); ship header rect
  pixel witness.
- tP10-SHIPCMD-L4 named residues (witness pass): march STEP RATE (vendor
  queue-consumer math undecoded; port steps one lane-mouth |T|/turn);
  [win+0x1d22] plane-base reading (labelled inference F12); ghost-clip sort
  slot.
- tP10-SYSVIEW(b) DEFERRED (cosmetic): a planet occludes a lane in front of
  it; full spec in git history at the reprioritization commit.
- tQ11-YAWRATE (DEFERRED — capture-only; recipe docs/re/_wip_tQ11YAWTRIG.md
  F8; rig scripts/tQ11NEB4_rig.py).
- tP10-SHIPORDER ISSUE-leg seam F5.2 (REFUTED-BY-CAPTURE for a live witness;
  waits on playtest acceptance).
- OPEN ledger rows OQ-SHIPLISTALIGN label-column arithmetic; OQ-ALTCHORD
  port deltas.

GUARDRAILS: RE tools run under /home/hrethric/tools/revenv/bin/python (capstone
lives there, not in the project .venv; the execute_code sandbox has NO
capstone). Derive H per save from the BDA scan and P0 from the window-class
vtable anchor (DS 0x5af0 entry0 == P0 + 0x2b3cc, entry1 == P0 + 0x30d08
selftest) — never hard-code. Do NOT mount the pristine game dir; scratch copies
only. No new affordances without a TRIGGER (D46). Ghidra headless is up on
127.0.0.1:8089. NOTATION LAW (docs/BLOCKED.md pitfall tNOTATION-1): never read
a data immediate out of work/ascend_restored.bin — decode from the SAVE's
runtime code bytes with scripts/tNOTATION1_field.py / tNOTATION1_writes.py /
tNOTATION1_sitetab.py (tP9MUSICCYCLE-PORT adds scripts/tP9MUSICPORT_decode.py
as the canonical pattern: BDA H + vtable-anchor P0 + capstone over the runtime
span). NEW NOTATION TRAP (tQ11-YAWTRIG, ships.md S78(5)): a ctor store
[w+0xa7]=0x5c40 is a CLASS INDEX into the DS class table, not a file-offset
vtable — read live vtables from save runtime bytes (scripts/tQ11YAWTRIG_vtbl.py).
DEBUGGER LAW (docs/re/_wip_tP9MUSICCYCLE3.md F7): at a code-BP fire, READ
REGISTERS WHILE STOPPED (cold-leg protocol); the r299 hot-leg resume_and_rearm
chain races the CPU and banks live-EIP garbage.

CLOSED — DO NOT RE-RUN (flat index; detail lives in the named docs/re file
and the ledger row, git history holds the old prose): tP9-RSHOVERETA
(port SHIPPED 2026-12-21, OQ-P9RSHOVERETA CLOSED: hovering any UNOWNED
research circle draws its time-to-research (vendor gate 0x488ec = the row's
OWNED bit, NOT pane==studied — 0x486ab gates only the 'Current Project:'
header), days = FUN_00047010 verbatim (rate<=0 -> static #123 "(No Progress)";
else max(1,(rem-1)/rate+1) — the vendor NEVER renders "(0 days)"), rate =
FUN_00046de0 TRUNC((RESsum+1)^0.85) over the owner's planet RES words (the
fn's eax arg is ignored; the same shape as the tRS-V2w apply law, so the rate
shown IS the per-turn add); law doc docs/re/_wip_tP9RSHOVERETA.md F1-F12,
instrument scripts/tP9RSHOVERETA_decode.py + tP9RSHOVERETA_shot.sh (the
hover-true input is xsend `warp`, NOT the legacy click form); do NOT
re-derive); tP9-MUSICCYCLE-PORT
(port SHIPPED 2026-12-21, OQ-P9MUSICCYCLE CLOSED: the cycle law is
(tick+mouseX) MOD 5 — the "/5 mod 5" phrasing in older prose is a
mis-transcription of div-ecx remainder edx (audio.md S10, _wip_tP9MUSICPORT.md,
instrument scripts/tP9MUSICPORT_decode.py); port = musicCyclePick/pumpMusicCycle
in audio.{h,cpp} + campaign pump in ui.cpp, tune table vendor-index-aligned;
do NOT re-derive the law); tP9-MUSICCYCLE-3 capture (_wip_tP9MUSICCYCLE3.md + audio.md S9 — the music re-arm trigger is the stream-EOF leg 0x4fafd (4/4 stops, [esp+0x14]=P0+0x4fb02) and the mod-5 cadence law measured 4/4 at the play edge 0x54c7c; instrument scripts/tP9M3_music_session.py; do NOT re-run the capture); t631-ADVSPD
(_wip_t631ADVSPD.md — the vendor's continuous-advance pump 0x54b79..0x54ba3
has NO pace constant (zero wait instructions in main loop 0x20fd4..0x230d8);
its rate IS the main-loop pass rate, measured 29.25 +-0.5 passes/s (azimuth
integration, dbg-tngh-20261123-130254) and 34.8 turns/s peak (save-ring burst
windows, live-timeline.jsonl); port now pumps at kContAdvanceTickMs=32 ->
live witness 31.96 turns/s vs the old 4.0; do NOT re-derive the pump);
t631-SHIPINPROG-A2 (_wip_t631SHIPINPROG.md — design screen live while
building, ship costs its design); t631-SHIPBUILD2-R3
"missing bottom button row" (_wip_t631SHIPBUILD2R3.md F1-F7 + REFUTED-ROUTES
R-SHIPBUILD-R3 — the original's design-screen bottom band has NO buttons: zero
text px guest y445-470, no windows.txt record below y430 in the STATE '1 8'
tree, zero SCHEME/DISH/CLEAR/DONE label strings anywhere under a control-tested
search; the rewrite's grey strip there was its own retired vector rect, already
removed by sub-A); t631-SYSZOOM +
t631-SYSARTFLICKER half-2 (_wip_tSYSZOOM.md F1-F8 — the vendor field affine is
MEASURED and ported: czm = sin(30)*0.125*zoom + cos(30)*160*Yw + zoom, screen
x = 236 + f*Xw/czm, y = 239 + f*(cos(30)*0.125*zoom - 160*Zw)/czm, world unit
160/zoom, f = 726.2952271; the affine reproduces the t338 27-row ladder 27/27
with ZERO free parameters; items project at camera height (0x1c404 forces y=0),
plane height 0.125*zoom (0x1c780/0x1e068); do NOT re-derive), tEVENTBTN
(_wip_tEVENTBTN.md), tABILS1 (_wip_tABILS1.md), t631-POPUPQUEUE
(_wip_t631popupqueue.md + the surface's flow map
docs/re/flowmap-eventpopup.md rows EP-1..EP-8 — the three-predicate pump
gate 0x54b51/0x54b64/0x54b69, one-record-per-pass, consume-before-post,
ring cap 32, the port's eventPumpOpen(), AND EP-6's Escape input edge
(tEVQ-ESCAPE 2026-12-18, _wip_tEVQESCAPE.md P1..P8 — scan code 1 -> 0x484c4
-> Gate A 0x54823 + Gate B 0x54943 ESC-exempt -> dispatcher 0x54d18 -> arm
0x54e96 -> disarm 0x54ecb -> runner 0x5526c returns [core+0x48a2]=0 = the OK
value; the port already matches, no code shipped; do NOT re-derive the gate
or the Escape edge), tSYS2LANES-10
(_wip_tSYS2LANES10.md), tSYS2LANES-9 (_wip_tSYS2LANES9.md), tSYS2LANES-8
(_wip_tSYS2LANES8.md), tSHIPYARD-4c (_wip_tSHIPYARD4c.md), tORBIT-CELL-C
(_wip_tORBITCELLC.md), tORBIT-CELL-B / tORBIT-CELL (_wip_tORBITCELL.md),
tNEBRNG-2 / tNEBRNG-1 (_wip_tNEBRNG2.md / _wip_tNEBRNG1.md), tSYS2FOCAL-1..5
(_wip_tSYS2FOCAL*.md), tSYSVIEWBANK-1 (_wip_tSYSVIEWBANK1.md), tSYS2LANES-11
(_wip_tSYS2LANES11.md), tSYS2-SHIPART (_wip_tSYS2SHIPART.md), tFLEETROW-1
(_wip_tFLEETROW1.md), tFLEETROW-2-CLIP / tFLEETROW-2-WITNESS / tFLEETROW-2-ROW2
(_wip_tFLEETROW2.md F1-F11), tROSTERREADOUT (_wip_tROSTERREADOUT.md), plus
t631-GHOSTOUTLINE (_wip_t631GHOSTOUTLINE.md F1-F5 — the
surface loop's build arm 0x3bf34/0x3bf4c..0x3c08b, the value-bit-0x2 cell-less
census, and the 0x61770 clip census; do NOT re-derive), plus
every older task in docs/LANDED-ARCHIVE.md.

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

LANDED tP14-HOTFACE 2026-12-28 (THE SYSTEM-CONSOLE BUTTONS' HOT FACE IS THE
POINTER, NOT THE PANE MODE — THE ASSIGNED "PRESSED FACE" PREMISE IS REFUTED BY
A 40-FRAME CENSUS AND THE MEASURED LAW IS PORTED AND WITNESSED).
- THE ASSIGNED TASK WAS WRONG AND THE CENSUS SAID SO (docs/re/_wip_tP14PANEPIC
  F7..F9). tP14-PRESSEDFACE asked for a PRESSED face keyed to the pane mode
  (mode 1 -> My^Items warm, mode 4 -> Other^Items warm). A full census of
  work/r1/dbg-t338-20261107-224027 (40 state-16 frames x EVERY console rect,
  palette-indexed against game.pal) shows the teal face tracks the POINTER:
  exactly one rect is warm per frame and it is always the rect holding the
  parked pointer — 13 (513,118) My^Items, 15 (591,118) Other^Items, 29
  (486,418) BATROTLEFT, 31 (533,410) BATZOOMIN, 45/47/49 Pass/Auto/Repeat in
  turn, 27/28 (572,418) TOGGRID. THREE independent refutations of the mode
  model: (a) frames 25-32/39-40/43-44 hold pane mode 4 (list EMPTY at
  fully-owned Icarus; mode 1 there paints 912 green list px) with the pointer
  OFF the pane and BOTH pane buttons COLD; (b) BATROTLEFT/BATZOOMIN (msg
  50/54) are momentary hold-axis buttons with NO displayable state and they go
  warm too; (c) xsend leaves no button held, and the face is still warm ~60 s
  after the click. F4's 2026-12-27 "the original repaints the pressed button
  fill" was a MISREAD — the t338 driver parks the pointer exactly where it
  clicks, so the two frames it sampled could not separate hover from press.
  D46 again vindicated: the fill is PRESENTATION whose TRIGGER is the pointer.
- THE LAW (F9.2, ported): the button under the pointer repaints its SHAPEFRAME
  through the palette-TRANSLATION blitter so well idx 242 renders as palette
  150 (12,32,48 -> 16,69,77); every OTHER index in the face is byte-identical
  hot-vs-cold (12_precheck -> 13_ewc0 with the list content identical: 1127 of
  2170 px change, ALL of it 242->150 plus the 102-px mouse arrow; hot->hot
  across an intervening mode switch 13->33 = 0 px changed). TRIGGER 0x317d4
  (DAT_0007d35e == [win+0x41], the window-under-mouse global — every console
  button is its own windows.txt record, so exactly one is under the pointer);
  PRESENTATION FUN_00031a30 remap blit FUN_0005cf77/0x5cf96, cold arm
  FUN_000317bc plain blit FUN_0005caac (_wip_t631SHIPBUILD2R2 F5 — same widget
  family as the ship-design tab hover). NEW LIVE WITNESS FOR AN ARM THAT WAS
  ONLY INFERRED: a TYPE-25 toggle that is ON takes the OTHER hot arm — TOGGRID
  (BUTTONSTATE 1) is maroon idx 80 (89,24,56) 730 px cold in every frame whose
  pointer is elsewhere and idx 202 (77,60,85) 660 px in the only two frames
  whose pointer is inside its rect = 0x31a30's [win+0xab] == -1 arm, slot
  [pal_base+0xf2] = 0xca. F11 corroborates the OFF side from the strategic-map
  refcap (TOGEMPIRE BUTTONSTATE 0 = navy 242 705 px, zero teal/purple, while
  the three ON toggles read maroon 707/708/638).
- PORT: ui/sysview.h kSysCtlWellHotIdx=150 / kSysCtlWellOnHotIdx=202; ui.cpp
  blitFace() picks the well from SDL_GetMouseState at paint time and always
  calls blitShapePalSwap (from == to IS blitShape, so the cold path is
  byte-unchanged by construction); the wide-row composite's k9 FRAME blit takes
  the same swap (F9.3: cold navy 1476 -> hot 0 over the Other rect, the
  residual ~200 navy px sit inside the k7 content bbox = the dynamic emblem,
  seam S1). sysPaneMode appears NOWHERE in the hot-face path (pin P3 asserts
  its absence so the refuted premise cannot creep back).
- LIVE WITNESS scripts/tP14HOTFACE_witness.sh + tP14HOTFACE_census.py (scratch
  save copy, Xvfb :97, WARP-ONLY steps so the pane mode never leaves 1 — that
  is what makes it a clean hover witness): exactly one hot rect per frame,
  always the hovered one, ALL cold with the pointer parked at (300,300),
  CENSUS_EXIT=0. Port-vs-vendor well counts: cold EXACT on three rects (Other
  1476 navy, TogGrid 730 maroon, RotLeft 293 navy); hot differs by exactly the
  vendor's mouse-arrow box (Other delta 93 px inside bbox 590,117..601,132 at
  the (591,118) click — the same arrow residual t631SHIPBUILD2R2 F4 measured;
  the port draws a real hardware cursor so the arrow is not composited into
  the face). MUTATION-TESTED: deleting the hot-arm selection fails 2 unit pins
  AND the live witness (7 of 9 hover frames lose the face), then restores
  clean. Suite 1184/0, gate green, input-surface audit 0/0.
- LESSON FOR THE LOOP (worth re-reading before any future "the button should
  show state" task): a capture corpus whose pointer always parks on the last
  click point CANNOT distinguish hover from press. Census EVERY rect across
  ALL frames and look for a frame where the state-holder is OFF and some
  stateless button is warm — that single frame decides it. Here one frame
  (29/31, the rotate/zoom buttons warm with no state to hold) refuted the
  assignment, and F9.1(c) (xsend never holds a button) closed the alternative.
- NAMED SEAMS LEFT OPEN (no row closed — strict-close): (a) TYPE-25 toggle
  OFF+hover has NO witness anywhere (both system toggles were ON all session;
  F12 swept all 8316 PNGs under work/r1/ for teal in the strategic-map toggle
  rects — the only two hits are the GALAXY-SIZE screen, a different screen at
  the same x/y, logged as a false positive so nobody re-uses it); the port's
  242->150 for OFF+hover is an [inferred] reading of 0x31a30's else-arm.
  (b) ABANDON / RECENTER / BATROTRIGHT / BATZOOMOUT / TOGELEV were never
  hovered in any corpus — ported on the generic vtable mechanism, not on a
  per-button witness. (c) the My^Items cold delta (port 1167 vs vendor 1317
  navy) is the pre-existing tSYSSCR-1 emblem seam S1, not a hot-face delta.
  (d) the list-repaint LAG stays NOT ported (timing-only, no state effect).


LANDED tP14-PANEPIC 2026-12-28 (THE OTHER^ITEMS PANE IS PIXEL-WITNESSED ON
BOTH SIDES AND THE RULING-PAGE QUESTION IS POSTED; THE PORT'S BUTTON PRESSED
FACE IS MEASURED MISSING).
- PORT PIXELS (docs/re/_wip_tP14PANEPIC.md F1, /tmp/p14 shots, build HEAD
  78ffafff, Crell day-391 save, Xvfb :96 + xsend): mode 1 = own ship row
  (team block, flag, pips) + own colony row (sphere, flag, green (0,170,81)
  name); Other^Items press logs 'ui sysview pane -> other-items list' and the
  list becomes the ONE uncolonised orbit, name pure (255,255,255) 61 px, ZERO
  flag pixels in the flag column — F7/F10 arms hold in shipped pixels.
- ORIGINAL-SIDE PIXELS FOUND IN THE t338 CORPUS (F4, no new capture needed):
  dbg-t338-20261107-224027 frames + t338_run.out click log pin each frame to
  its click. Icarus (all 3 orbits owned): before the 805 press the list shows
  3 green flag rows; frames 15/16 (+59 s) and 21/22 (+67 s) show OTHER button
  PRESSED (fill (16,69,77), lum 64.1 vs unpressed (12,32,48) 44.2) with the
  list PIXEL-IDENTICAL to mode 1 (diff 0 over 158x252); the NEXT repaint
  (frame 23) shows the list EMPTY. LOOP-B-excludes-owned-orbits CONFIRMED
  from the original side; button pressed face MEASURED; the list-repaint LAG
  (>=1 repaint after the press, flusher unidentified) is presentation-timing
  and explicitly NOT ported. A list-body click clears BOTH pane buttons
  (frames 25-32, lum 50.4/44.2, list empty).
- EVIDENCE-QUALITY CORRECTION (F4): t338 ROWS_A w/s/z/i_btn at (494/533/572/
  611, y=118) land INSIDE the My^Items (479-548) / Other^Items (557-626)
  rects — those A-phase "gizmo button" clicks were pane-button clicks (button
  luminance flips exactly with them). Re-read any t338 conclusion built on
  A_w_btn..A_i_btn.
- NEW MEASURED GAP (F5, becomes NEXT tP14-PRESSEDFACE): the port paints NO
  pressed face on 804/805 — button-rect luminance identical before/after the
  mode switch (MY 53.4 / OTHER 44.2 in BOTH modes); the vendor moves the
  (16,69,77) fill with the mode. PRESENTATION-role gap at the 0x1590a repaint;
  TRIGGER/PREDICATE/RESOLVER already ported, paint-only fix.
- RULING PAGE (F6): scripts/tP13_ruling_page.py Question 6 posted (port Crell
  My/Other pair vs ORIGINAL Icarus My/Other-empty pair; images banked under
  work/r1/d1page/img/p14/), served live :8613 (HTTP 200, img 200s), POST
  round-trip self-tested on scratch port 8699 with a scratch DECISIONS file,
  scratch server killed by PID and port verified closed, real DECISIONS.md
  untouched. The uncolonised-worlds content law now awaits the user's memory
  ('P13 other-items list =' field).
- HONEST NEGATIVES: no original-side mode-4 frame with a FOREIGN SHIP or
  FOREIGN COLONY row exists (t338's Icarus is fully owned; a foreign-owned
  star capture would need a new dosbox session on a scratch ring — not run,
  the live playcap dosbox is untouched); the port-side Crell witness has no
  foreign ship either (none in Crell at day 391). OQ-PANECTRL stays OPEN
  (Pass/Auto D46-blocked as before; content law awaits the user ruling).
- HARNESS NOTE: scratch-copy originals for a pixel witness are NOT needed
  when a capture corpus already exists — grep the dbg-* corpora frame mtimes
  against the session's xsend click log FIRST (this iteration found the
  original-side mode-4 witness in 4 tool calls that way).

LANDED tP10-OTHERITEMS 2026-12-27 (THE OTHER^ITEMS BUTTON 805 WORKS: THE
MODE-4 LIST PAINTER IS READ AND PORTED — FOREIGN SHIPS AND EVERY WORLD YOU
DO NOT OWN, UNCOLONISED ONES INCLUDED — AND THE PANE SEEDS ITS MODE FROM THE
STAR'S COLONY MASK).
- MEASURED (docs/re/_wip_tP10OTHERITEMS.md F1-F11, runtime bytes saves
  42..60.sav via scripts/tP10PANECTRL_span.py + tP10OI_*.py): the button arm
  0x158f3 is a mode switch ([win+0xb9]:=4, F1); the LIST PAINTER is fn
  0x16754 jump-table slot 4 = 0x16c17 (F3; the assignment's premise that
  0x16cf0 paints the list is REFUTED — 0x16cf0 is child-button enable, and
  modes 1/4 share its default pattern, F2). Mode 4 = mode 1's two-loop list
  with BOTH owner predicates INVERTED (F4): LOOP A keeps ships with
  [ship+0x54]>>16 != actor, LOOP B keeps planets with [pl+0x57] != actor —
  and the LOOP-B source array [[core]+0x46] is the star's FULL planet array,
  so UNCOLONISED worlds (owner 0xFF) are ROWS (F9 measured on the live ring:
  Highbeam [FF,FF,FF,2,FF] -> 5 rows; ring totals mode-1 25 rows vs mode-4
  26; the per-planet owner mapping agrees with a star-level port model
  17/18, Fomalhaut the sole disagreement).
- THE CTOR SEED CLOSED (F8, scripts/tP10OI_maskprobe.py, 72/72 star-reads
  across 4 saves): [star+0x14] low7 == OR(1<<owner) over the star's COLONISED
  planets (reconfirms t248), so the pane OPENS in My^Items iff the viewer
  colonises the viewed star, else Other^Items. This also re-reads the Pass
  button's predicate 0x159bd as "you have a colony here" — Pass/Auto stay
  D46-BLOCKED on the round-actor TRIGGER (unchanged).
- ROW PAINT (F7/F10): foreign ship rows blit WITHOUT the team-colour block
  (0x14f07 -> 0x5caac raw), draw the race flag and white name, and get NO
  pips (0x14fa9 gates on the own-row sentinel); the 0x4aa84 upgrade clause
  is a NAMED SEAM (meaning undecoded, not ported). Planet rows: flag iff
  owner != 0xFF (0x14c81), name ink 0x13+4*T18[owner] with T18 measured
  unanimous {0,1,6,2,2,...} across saves (own -> pal19 green as before,
  foreign -> race ramp), UNCOLONISED rows WHITE (0xf3) with no flag — the
  vendor never indexes T18 with 0xFF.
- ROW CLICK SHARED (F6): jump table 0x1d4b04 maps modes 1 AND 4 to the same
  arm 0x15ef9 — a foreign row click opens the same detail pane; no mode-4
  click handling exists. Port: sysSelRow resolves through the CURRENT mode's
  list; order-issue owner guards (issueShipOrder/attackShipPredicate) refuse
  foreign ships, so selection cannot leak an order.
- PORTED: sysPaneMode (seeded per F8 at all three state-16 entry sites; the
  805/804 arms set 4/1), systemRowListOther + sysPlanetNameInk (ui/sysview.h/
  .cpp), the paint arms (raw blit / no pips / per-orbit art orbitArtRecord /
  F10 ink+flag), the detail-header + click + paint paths all mode-aware.
  input_surface_audit --bump: dead_table 3 -> 2 (Auto/Pass remain, D46).
  Suite 1181/0 after 5 wiring-pin updates (test_sysview_t410 window+reset
  count, test_rowplanet_tsysscr8 selector text, starclick window).
- PLAYTEST PENDING (the queue's NEXT): pixels unseen — ruling-page witness
  ask over a foreign/uncolonised star (see NEXT).

LANDED tP10-REPEAT-PORT 2026-12-27 (THE REPEAT BUTTON 809 WORKS: IT REPLAYS
THE LAST COMMITTED ORDER; THREE WIP-DOC CLAIMS CORRECTED FROM RAW BYTES).
MEASURED (docs/re/_wip_tP10PANECTRLS.md F15/F16/F17, save runtime bytes via
scripts/tP10PANECTRL_span.py): CORRECTION 1 — the F4/OQ-PANECTRL paraphrase
"predicate 4 = owner==actor" is WRONG: 0x15ac6 compares [ship+0x59] against
[DS 0x43504] = the CURRENT-SYSTEM STAR record (ships.md S297-A witness);
the Repeat arm has NO owner gate (ownership is inherited — only local
commits ever write the memo). CORRECTION 2 — the F13c slot map: [win+0xc3]
IS byte 3 of [win+0xc0] (one dword, full register-scoped census); writers
are ONLY the commit tail 0x15e08/0x15e0e/0x15e1b (gate 0x15dfb test
[ship+0x84],8 — bit-8 producer undecoded inside 0x49f54, named seam); the
memo is WIPED at the ctor 0x157fd, at the HEAD of the 0x322 target-click
handler 0x15bb2 (every target-mode click AND hover posts 0x322 — hovering a
target ERASES the repeat memory), and at the OtherItems arm 0x162ce.
CORRECTION 3 — the 0x326 arm is 0x1632f INSIDE fn 0x156d4 (guard 0x16320
[win+0xab]==3): it clears [ship+0x5d] at 0x1636a FIRST, then dispatches the
stored action — 5 -> point order re-issued from the stored triple (0x16397;
the stored target ptr IS the point block), 4 -> lane march to the lane end
AWAY from the viewed star (0x15d59 + far-star law 0x15d6f..0x15d8c), 2 ->
engage order routed through MOVEMENT bookkeeping 0x49f54 (armed byte 0 on
this path — a planet replay MOVES, NEVER re-fires), 3 -> STOP. The 0x322
accept path never reaches the refill (its tail returns at 0x15d33; the
follow-on 0x326 post takes the dh!=0 skip 0x15e23 with a rail row selected)
=> THE VENDOR'S OWN WRITE PATH PARKS ONLY ACTION 5 IN THE MEMO (help.txt
batrep corroborates: Repeat continues MOVEMENT). PORT: Campaign::RepeatMemo
+ repeatLastOrder (campaign.h, every leg cited), the ui.cpp SysCtl::Repeat
arm, the memo refill at the point-order commit (the port's only dh==0
commit) + the ctor wipe + the 0x322-head hover wipe; the vendor's pointer
identity is guarded by a birthTurn stamp (fleet_ compacts on erase —
labelled stricter-than-vendor divergence). Pins tests/test_repeat_tp10rep.cpp
x6 (point replay idempotence; the 0x1636a clear + kind-5 reject negative;
far-star law both directions; planet replay moves and never re-fires; every
predicate rejects WITHOUT mutating incl. the NO-owner-gate line; the march
teeth through advance()). test_sysview_t410 row-reset pin 4->5 (the Repeat
tail 0x15e7c is the fifth legal unpaired sysSelRow reset). AUDITOR
dead_table 4 -> 3 (Repeat off the dead list; baseline bumped). Suite
1181/0; gate green. OQ-PANECTRL STAYS OPEN (Pass/Auto D46-blocked;
OtherItems painter unread — now the NEXT task).
LANDED tP10-PANECTRLS 2026-12-27 (THE FOUR DEAD SYSTEM-PANE BUTTONS ARE ALL
READ; REPEAT'S CHAIN IS THE ONLY ONE THE PORT CAN SHIP YET; THE AUDITOR
BLIND SPOT IS FIXED). MEASURED (docs/re/_wip_tP10PANECTRLS.md F1-F14, runtime
bytes from saves 41..60.sav via new instruments scripts/tP10PANECTRL_span.py
+ tP10PANECTRL_abs.py): CORRECTION — t339 clause "807..813 have NO branch" is
WRONG; dispatcher fn 0x156d4 (tree 0x156ec..0x15735) branches 0x327->0x15998
Pass, 0x328->0x15a0a Auto, 0x329->0x15a8f Repeat, 0x325->0x158f3 OtherItems.
Pass/Auto share PREDICATES (mode!=4; actor bit in [core+0x14]; [win+0x104]==0;
hi([win+0xd2])==0) and the RESOLVER fn 0x16e4c (walk system ship list
[win+0xd8]/[win+0xd6], ask issuer fn 0x41260, commit first pending order,
edx=-1 tail fn 0x17224 -> mode 4 + msg 0x52 whose consumer fn 0x172a8 is the
weapon-class animation step = PRESENTATION); Auto adds [win+0xd4]:=-1 +
[win+0x104]:=-1 — the continuous-flag, cleared by refill fn 0x16f18 when no
slot holds -1. THE ROUND-ACTOR ADVANCE IS THE BLOCK: [DS 0x7458e] has exactly
2 writers in 140,190 decoded insns (0x21aa0 in fn 0x21a82 — ZERO direct call
edges, table/thunk caller UNRESOLVED — and 0x52cc6), and the port has no
per-system round, so TRIGGER: UNKNOWN and Pass/Auto are BLOCKED per D46
despite full resolvers. REPEAT IS CLOSED END-TO-END: arm 0x15a8f predicates
(ship kind [obj+0x58]==4, owner==actor), then posts msg 0x326 to itself with
the STORED last commit — writer measured in the 0x326 commit tail: 0x15e08
[win+0xbf]=ship, 0x15e0e [win+0xc4]=target, 0x15e1b [win+0xc3]=action, gated
by test byte [ship+0x84],8 at 0x15dfb; replay dispatches on the stored action
(5 point/2 planet/4 lane/3 zero) through the dh==0 movement path 0x16378.
OtherItems 0x158f3 = [win+0xb9]:=4 list-mode switch + redraw 0x16cf0 + self-
post msg 0 (presentation; the mode-4 painter is unread). NEW LEDGER ROW
OQ-PANECTRL (OPEN — Pass/Auto blocked on the round trigger; Repeat ported to
NEXT tP10-REPEAT-PORT). AUDITOR: scripts/input_surface_audit.py gains
dead_table_controls() — table-dispatched enum rows whose only non-table,
non-paint appearance is a catch-all default were invisible to the kPb*-style
detector (it reported DEAD AFFORDANCES: 0 while four painted buttons did
nothing); baseline key dead_table seeded at 4 (Auto/Other^Items/Pass/Repeat),
ratchet now counts these DOWN. Two detector bugs fixed en route: a row-count
enum fallback mispaired NewgameControl[3] with an unrelated enum (false
positives — fallback removed, enum name must prefix-match the table struct
type), and wrapped paint calls needed a 3-line window. NEXT: tP10-REPEAT-PORT
(port map F13c in the WIP doc).

LANDED tGIZMO-TARGETMODE 2026-12-27 (THE RETICLE CURSOR AND THE HOVER
LEADER LINE ARE LIVE — the D48a targeting presentation half). MEASURED
(docs/re/_wip_tGIZMOTARGET.md F1..F4): F1 THE CURSOR LAW fn 0x1be10
(PRESENTATION) id = [win+0xb8 CURSORSHAPE lib base — windows.txt attaches
CURSORSHAPE 2 to exactly 2 windows, BatModeWnd L1186 the system view + L216]
+ mode offset (map-mode 1 -> +8, modes 2/3 -> +6, else +0) + ([win+0xaf]
hovered-clip != 0); mouse.shp via the validated r1_shp_unifiedlaw parser +
the C++ ShapeLibrary bbox-DIFF dims law: rec 10 = 17x17 light-blue RING
(palette ramp 105-107/109-111/151) hotspot centre, rec 11 = SAME ring PLUS
red 82/83 cross pixels — the D48a witness exactly; hover a clip -> the cross
appears. F2 THE LEADER LINE hover leg 0x1b2d9..0x1b384: the hover pass posts
the SAME msg 0x322 validator the click posts and keeps ONLY its accept bit ->
line colour 0xf3 white accepted / 0x6b dark refused (help.txt batlw p2
corroborates WHITE-in-range / DARK-out). F3 the armed clip [win+0xaf] is the
click arm's own hit set (ship>dot>lane, depth tie-break); F4 out-of-bounds
clears it (0x1b25b) -> no clip no line, cursor base 10. PORT: sysview.h pure
sysCursorShape/sysTargetLineColor/SysTargetHover; campaign.h
requestAttack/requestAttackPlanet/requestAttackLane SPLIT into const
predicate halves (attackShipPredicate/attackPlanetPredicate/
attackLanePredicate — hover asks the click's own question, NEVER commits; the
marker legs 0x4cbe9..0x4cc1f stay mutating per D46; click behaviour
unchanged); ui.cpp hover leg resolves the clip with the click chain's OWN hit
helpers (sysShipHit/hitOrbitDot+sysDotVectorIndex/sysHoverHit +
sysFieldPickPrefersDot — one hit law, cannot diverge), paints the
ship->clip-tip line in the verdict colour, and swaps the OS cursor to
mouse.shp rec 10/11 via SDL_CreateColorCursor while armed, restored every
non-armed frame. WITNESS scripts/tGTM_witness.sh PASS: xsend warp-only motion
(NO click) hover-on-enemy -> 27 white corridor px, hover-off -> 0 new px,
re-hover -> the SAME 27 px (w3==w1 set-equal); zero attack log lines = hover
painted without committing. Pins test_gizmotarget_tp10tm.cpp x6 (cursor id
law, colour law, predicate-agrees-and-never-mutates x3, no-hover-no-line),
suite 1175/0, full ctest green. NOT PORTED (named): the target-mode cursor
hotspot-vs-pointer anchor offset (vendor clip-hotspot semantics for shape
cursors unmeasured — hotspot = ring centre measured from the record bbox);
the cursor per-frame create/destroy churn (a cache is a perf task, not a law
task); the armed-click REFUSE feedback beyond keeping the crosshair (0x1b9ab)
and the msg-0x323 caller stay as previously named on the OQ-P9RULING row.

LANDED tP10-LANEBLOCK-PORT 2026-12-27 (THE LANE BLOCKER NOW CLOSES THE LANE;
THE TRANSIT-DENY PATH HAS ITS FIRST LIVE WRITER. docs/re/
_wip_tP10LANEBLOCKPORT.md F1-F7. MEASURED: the [lane+0x23] bit1 marker has
exactly THREE byte-RMW sites in the whole code span (byte-pattern census,
saves 48/51/55/56.sav): SET 0x4cc0e `or 2` reached from the cidx case tree at
0x4cd7c `cmp cl,0x20` (row 32 = Lane Blocker, value-unique, F4 cidx->file
index identity 76/76); CLEAR 0x4cbfd `and 0xfd` gated by cat-0 (0x4cbe9
[design+0x32]==0) AND Level>1 (0x4cbf3 [design+0x52]>1 — live census: +0x52 IS
the gizmos.txt Level column 10/10 cat-0 rows, +0x3e is NOT, probe3; the 8
clearing gizmos listed F2); plus 0x247f7 `or 1` = bit0, pool-create, NOT the
blocker. Reader: 0x41b42 test in the order issuer (0x41b69 clear-path hop
store; the arm-instead-of-hop leg stays UNPORTED — no player trigger mapped,
D46). PORTED: requestAttackLane commit tail sets/clears laneClosed_ per those
gates (0x3e parent-or sets starSelVis_ at the far end via the 0x4cad1
end-select rule); laneHopFrom refuses a closed lane (0x49a21 deny at hop
granularity; gradient BFS deliberately unfiltered); camsave carries
laneClosed_ as a post-blob TAIL with NO version bump (old files load all-open,
pinned). PINS tests/test_laneblock_tp10lane.cpp 4 tests, suite 1169/0;
MUTATION: SET-leg removal killed by 6 assertions, CLEAR level-gate by 1,
consumer-gate by 3. NOTE: a concurrent session's commit 2d47f6ff swept this
iteration's src edits mid-flight; this session's follow-up commit adds the
test file + docs so HEAD builds from clean. NAMED UNPORTED: power spend
0x4cbe3 (no power word), Destabilizer walk 0x4cc40, magnetron leg 0x4ccfe,
0x41b42 arm leg, [ship+0x9c] bit-4 doubler. SimLane::closed stays the
sim-side mirror (campaign bridge never carries lanes — by design).
---

LANDED tT377-MAGNETRON-POLARITY 2026-12-27 (THE ORDER-TYPE-2 RANGE GATE IS
MAX-RANGE; THE PORT'S INVERTED PREDICATE IS FIXED. docs/re/
_wip_tT377POLARITY.md F1..F7, instrument scripts/tT377POL_decode.py (runtime
code bytes from save 54.sav H=0x88 P0=0x1bf450 + an EXECUTED x87 transcription
of the five-instruction leg; `-m32` needs gcc-multilib, absent here — native
64-bit is valid for fild/fcomp/fnstsw/sahf/jae). MEASURED: 0x4cb88 `fild
budget` / 0x4cb8c `fcomp dist` / 0x4cb90 fnstsw / 0x4cb92 sahf / 0x4cb93 `jae
PASS` -> PASS iff budget(design[+0x3a]<<5) >= dist, EQUAL PASSES; the fail leg
0x4cb95 stores ebx AFTER `xor ebx,ebx` (0x4cb01) so it writes FALSE into the
accumulator 0x4ca79 initialised -1/TRUE, and 0x4cb7f `je 0x4cb99` skips the
maths for range 0 = UNLIMITED. Executed proof: budget 1600 -> dist 800 PASS,
1600 PASS, 1600.01 REFUSE, 4517.2 REFUSE. CROSS-CHECK F3: the gun gate
0x4ba9d..0x4baae is the same predicate with operands swapped (`fld dist; fcomp
limit; jbe pass`), already ported correctly at shipsim.cpp gunEngageFlag. WHY
t377 C1 got it backwards (F4): it read the fail leg as storing -1/TRUE AND
corroborated with the WRONG DISTANCE — the gate subtracts the AIM triple the
handler stores at [ship+0x78] (0x4caed, the lane MOUTH stub), not the star, so
M1's gate distance is 257.2 (pass), not the ~4571 to the star; the too-close
reading would have REFUSED a witnessed commit. PORT FIX: shipsim.cpp
useMagnetron `rangeOK = dist <= d.range*32` (was `!(dist < range*32)`); pins
test_shipsim_t377 rebuilt on the MEASURED aim triple (near mouth 257.27 PASS /
far mouth [lane+14] 4517.2 REFUSE / 800-1600-1601 boundary trio / range-0
unlimited) — 14 pins green, and installing the OLD predicate as a mutant is
killed by 8 of them (commit-burn-exact, slot-consumed, placement-form,
no-second-use, gate-fail-DECs, the new polarity pin, mode-0 probe,
TARGETLANE-not-a-gate). The fixtures previously set targetPos := the STAR
(4571 away), which is why the inverted gate survived its own suite. NO PLAYER-VISIBLE
CHANGE: no UI/campaign path calls useMagnetron (the gizmo-use TRIGGER is still
unmapped, D46) — latent-defect fix. F6/F7 FREE BY-PRODUCTS (feeds the queued
lane-blocked seam): the 0x4cd51 case tree dispatches on the slot cidx byte —
cidx<0x33 -> 0x4cd79 `cmp cl,0x20; je 0x4cc0e` SETS [lane+0x23] bit1 (live row
32 = (5,3,40,0) = Lane Blocker, value-unique); cidx==0x33 -> 0x4cc40 measures
the lane's END-triple distance then rewrites [rec+0x9e] for every kind-5 record
whose [+0x59]==this lane (live row 51 = (5,7,40,0) = Lane Destabilizer);
cidx==0x3c -> 0x4ccfe the magnetron leg; cidx==0x3e -> 0x4cc1f parent-or (sets
bit [ship+0x56] in the FAR star's +0x17, same end-select as the 0x4cad1 aim
rule); the bit-1 CLEAR leg 0x4cbfd needs design[+0x32]==0 AND design[+0x52]>1
(census 8/76 rows, all TARGETLANE cat-0 weapons; +0x52 is the cat-0 Level word
per shipsim.h:110, verified 10/10). THE PORT HAS NO WRITER FOR SimLane.closed
(shipsim.h:68, read by starArrivalComplete) — the lane-blocked DENY path is
dead code until those two spend legs are ported: that is now the next task.
HONEST NEGATIVE: the live-design-index -> gizmos.txt name map is only 29/76
unique on (cat,power,range,level) and 23/74 index-aligned — the two names above
rest on VALUE uniqueness, not index order. Docs corrected in place: ships.md
S19-era GATE-1 note (was labelled "CORRECTED" while inverted), _wip_t377.md C1
(annotated refuted, text kept as the audit trail), OQ-019 row note. Ledger:
NOTHING CLOSED this iteration (OQ-016, OQ-019 stay open — strict-close). Gate
green, suite 1165/0, ledger_audit + ledger_index_check OK.

LANDED tP10-SHIPL6-TARGETS 2026-12-27 (THE PLANET AND LANE WEAPON-TARGET
VALIDATORS 0x4c794/0x4ca50 ARE DECODED AND PORTED. docs/re/
_wip_tP10SHIPL6TARGETS.md F10/F11/F13/F14/F16/F17, runtime bytes saves
42-51.sav via scripts/tP10SHIPL2_decode.py. MEASURED: the planet validator
gate = AFFORD(design[+0x36] vs [ship+0x88]) AND range-0-unlimited (0x4c831)
AND MAX-RANGE dist <= range<<5 EQUAL-PASSES (0x4c8f4 `fld dist; fcomp
budget; jbe`) AND design[+0x33]&0xC TARGETORBIT|TARGETSURFACE (0x4c928); NO
same-star gate (0x4b997 is ship-validator only). The lane validator gate =
AFFORD AND range-0-unlimited AND MAX-RANGE to the lane MOUTH (0x4cb88
`fild budget; fcomp dist; jae` — SAME max-range polarity; t377 C1's
too-close reading REFUTED by the executed x87 proof
work/tP10SHIPL6TARGETS_x87gate.c AND the M1 magnetron witness
re-adjudication 257.2<=1600 COMMITTED) AND design[+0x33]&0x2 (0x4cba7).
THE MOUTH LAW measured 58/58 lanes in saves 44/52/59: [lane+0x14] ==
unit(starA-starB)*(25/22*d+2000), [lane+8] == -[lane+0x14]; the 0x4cad1
end-select aims [lane+8] iff [lane+0]==[ship+0x59] else [lane+14]. +0x33 IS
the gizmos.txt target-flag mask (live-table census 76/76). PORT:
Campaign::requestAttackPlanet/requestAttackLane (campaign.h) + the ui.cpp
mode-1 PLANET/LANE arms (sub-actions 1/2, order-clear 0x1636a); pins
test_attackreq_tp10l6 P4/P5 (flag refusals, EQUAL-pass/beyond-refuse
boundaries, range-0 unlimited, the 0x4cad1 aim reversal); test_sysview_t410
wiring pin rowReset==dotReset+4. NAMED SEAMS LEFT OPEN: power-afford (no
power word on ShipInTransit), [ship+0x9c] bit-4 doubler, [lane+0x23]
blocked-marker spend legs 0x4cbe9..0x4cc33, design[+0x3a] name mapping.
NEW DEFECT FOUND: shipsim.cpp useMagnetron carries t377 C1's INVERTED
too-close polarity — fix is the NEXT task tT377-MAGNETRON-POLARITY.
PROCESS NOTE: a mid-iteration cleanup patch truncated this doc's F1..F16
sections; every fact above was RE-DERIVED from re-dumped bytes before
landing — trust only re-verified numbers in that file.)

LANDED tP13-PLAYTEST 2026-12-26 (PLAYTEST-13: THE SHIP-COMMAND LEG IS
DRIVEN END-TO-END ON SCREEN; THE RULING PAGE IS LIVE. docs/re/
_wip_tP13PLAYTEST.md F0-F5. WITNESS (scripts/tP13_playtest13_witness.sh, run
/tmp/p13a, 9/9 assertions on the playtest-12 repro save 03.sav via the title
LOAD route): L1 field-click select (white marker 79/100 border px, 0 before
the click) + rail row select; L2 ship-context pane + weapon-row selection
(the Mass Barrage Gun row paints the solid bar, 3705 px fill vs 0 before);
L6 ATTACK ACCEPT live for the first time — "ui sysview attack: ship 0 fires
giz 0 at ship 1 (0x4b8e4 accepted)", pane drops to the object list, the ship
stays selected and does NOT move; the F2 REFUSE-PATH live too (empty click
keeps the crosshair armed, the next enemy click accepts WITHOUT re-arming);
L4 two-click point order (arm then commit, x/z froze and y tracked the click
row exactly as the 0x1bd80 y-slot-only law says); L3 lane order. THE NEW
WITNESS HOOK --dbg-attack-demo (main.cpp, both boot paths): player ship with
designSlots[0]=gizmo 0 + one owner-1 enemy same-star at posZ +640 (projects
18.5 px away at the default cam, outside the 9 px sysShipHit radius) — no
boot path produces an armed weapon or an in-system enemy, so the legs had
NEVER been drivable before. Suite 1161/0, gate green. THE PAGE:
scripts/tP13_ruling_page.py regenerated :8613 index (imgs img/p13/*, POST
round-trip verified on a scratch DECISIONS/port, real DECISIONS untouched);
Q1 asks the PUSH (the build is local-only; public tip 7d36a095 is the USER's
own README edit, cherry-picked into local main as 69ceefbe so the next export
carries it), Q2-Q5 are the five acceptance items + faithfulness, with the
honest gap stated (planet/lane weapon targets stay unarmed — 0x4c794/0x4ca50
unread). RIG: revived per D42 (banked save-bank-20261226, HEALTHY, TL expiry
2026-12-28 20:53; no new sitting since 12-24, so the sitting re-check was a
no-op and this assignment stood). LEDGER: nothing closed (strict-close — the
witness is rewrite-side acceptance, not vendor measurement); the OQ-019 L6
paragraph gained the LIVE-ACCEPTANCE note. NEXT: tP10-SHIPL6-TARGETS (the two
unread validators) unless a P13 answer jumps the push or a defect witness.
