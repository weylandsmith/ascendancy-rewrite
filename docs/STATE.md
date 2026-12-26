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
updated: 2026-12-26T09:30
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
NEXT tP10-SHIPCMD-L4 (USER LAW D48 item L4, docs/DECISIONS.md:1705): after a
ship is selected, a LEFT-CLICK ON EMPTY SPACE sets the x/y of a move order
and draws a LINE FOLLOWING THE CURSOR for Z; the second click commits the
3-D move order. L2 LANDED 2026-12-26 (LANDED block below) so the user's
fixed order L2,L4,L5,L6 puts L4 next. THE MEASUREMENT TASK: the vendor
mouse-5 handler family in BatModeWnd is already located from L1/L3
(0x1b93d no-clip arm, 0x1b9f6..0x1ba39 selectable-clip arm, 0x1ba5e mode
clear, 0x1bab3 issue-clears-selection — docs/re/_wip_tP10SHIPCMD.md) but the
EMPTY-SPACE two-click arm and the rubber-band PAINTER are UNMAPPED (TRIGGER:
UNKNOWN — D46 says measure, and the user law governs the port if the arm
stays unrecovered). Decode from SAVE RUNTIME BYTES (tP10SHIPL2_decode.py
pattern; restored image corrupted — tNOTATION-1): walk the msg-5 handler
arms for the no-clip branch, find the first-click store (candidate: the
[ship+0x62] target-request block family armed by 0x16094..0x1611b for
weapon targeting — the SAME block may serve move-to-point) and the
cursor-line painter (batfx/line drawer 0x5bf71 caller survey is banked in
_wip_tSYS2SUN/_wip_tSYS2LANES6). L5 (right-click cancel SCOPE) and L6
(attack orders — the L2 port ALREADY ships the armed-awaiting-target state
sysArmedGiz + the 0x16094 arming law) queue behind in the user's order.
Playtest-13 should re-test selection+orders+the new systems pane on a LOADED
save.

- tP10-SHIPCMD-L5 right-click cancel SCOPE (D48 L5): order-only vs also
  de-select — MEASURE on the dbg rig (BP msg-5 arm 0x1b93d -> 0x1ca38) or
  by save-delta; user recall uncertain, do NOT guess. Witness S6 showed no
  observable change because issuing an order already clears the selection
  (0x1bab3 law).
- tP10-SHIPCMD-L6 weapon-system attack orders (D48 L6: click a targetable —
  enemy ship, planet with orbiters, lane blocker — after selecting a WEAPON
  SYSTEM row in the L2 pane). L2 LANDED the precondition: the armed
  awaiting-target state sysArmedGiz ([ship+0x62]=1 kind 5, 0x16094..0x1611b
  measured, docs/re/_wip_tP10SHIPL2_F2.md F4) + the row-click flag law; the
  TARGET-CLICK leg (what the armed click resolves to and the order it
  issues) is the remaining measurement.
- tP10-SHIPCMD-L2 named seams (cheap follow-ups, fold into L6 or a paint
  pass): the child show/hide leg msg 0x53 via 0x56ca4 at 0x15f6d (which
  button-set is visible per pane mode — port assumption: tabs ship-detail
  only); the slot ACTIVE/charges dword (grey rows never paint yet — OQ-019
  owns per-slot state); the ship-mode header rect pixel witness.
- tP10-SYSVIEW(b) DEFERRED (cosmetic): a planet still occludes a connecting
  line that is in front of it; full spec lives in git history at the
  reprioritization commit (renderer 0x1a4f8 single sorted list, line+sprite
  per entry; port paints lanes as a separate first pass).
- tQ11-YAWRATE (DEFERRED — capture-only, not playability; UNBLOCKED by
  tQ11-YAWTRIG, recipe in docs/re/_wip_tQ11YAWTRIG.md F8): enter galaxy view
  on the dbg rig so the bat group is ACTIVE (msg-0xe activation broadcast
  0x5548c fires at group open), ONE press inside (479,403)-(493,433) arms
  win+0x4f2f bit0 (TOGGLE — second press disarms), then bank win+0x4e46 per
  pump pass at rotator 0x1ca00 for the rate. scripts/tQ11NEB4_rig.py is the
  instrument.
- tP10-SHIPORDER ISSUE-leg seam F5.2 (REFUTED-BY-CAPTURE for a live witness;
  waits on playtest acceptance or a new capture).
- OPEN ledger rows OQ-SHIPLISTALIGN label-column arithmetic; OQ-ALTCHORD port
  deltas.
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

LANDED tP10-SHIPCMD-L2 2026-12-26 (D48 L2: THE SHIP-CONTEXT RIGHT PANE —
selecting your ship in the system view now switches the pane to its SYSTEMS,
the W/S/I/Z rail buttons filter Weapons/Shields/Additional(passive)/Special,
clicking a weapon row selects it (solid bar) and arms it for the future L6
attack order; My^Items returns to the object list. MEASURED END-TO-END
(D46-clean: TRIGGER->PREDICATE->RESOLVER all cited; the STATE fallback
"TRIGGER: UNKNOWN" did NOT apply): docs/re/_wip_tP10SHIPL2_F2.md F2..F7,
runtime-byte decodes of save 49.sav (scripts/tP10SHIPL2_decode.py,
tP10SHIPL2_writers.py — linear disasm desyncs across this family, the
raw-byte writer census is the working method). F2: pane mode [win+0xb9] +
filter byte [win+0xba] with EXACTLY 5 writers all in msg handler 0x156d4;
mode-2 arm 0x168c6 builds the row list from the ship's GIZMO RING (rec+0xab
stride 7, skip 0xff) filtered by the include law 0x16a32..0x16a6d
(INCLUDE iff (cat==filter AND !PASSIVE) OR (PASSIVE AND filter==4)); row
mode word 0x1697d..0x169e7 SEQUENTIAL stores (grey 2/3 overwritten by
500/600/700 for passive/drive/generator). F3 painter 0x15218: gizmos.shp
rec=cidx centred, selection bar pal 0x96 mode-0-only, TOGGLEABLE+active rows
get the team-ink row outline (help batls "ACTIVE SHIELDS ARE INDICATED BY AN
OUTLINE"), name clip 91 ink 0x13+4*T18, grey rows label "(depleted)"/
"(insufficient power)" ink 0xf. F4 TRIGGER: msg 0x1c01 arm 0x15f2e/0x15f35
(ship row -> kind=3, mode:=2); row-click arm 0x15fed: PASSIVE ret -1,
TOGGLEABLE -> 0x49e78 toggle, else select [win+0xb0/b1] + NOTARGET-clear
ARMS [ship+0x62]=1 kind 5 (THE L6 PRECONDITION, ported as sysArmedGiz).
F5 CLOSURE CHECK: the four tabs partition all 76 gizmos EXACTLY ONCE
(10+6+23+37) — verified against the shipped gizmos.txt census in pins
test_shipctx_tp10l2.cpp (6 tests, suite 1153/0); the vendor help.txt
batlw/batls/batelse/batspec texts independently corroborate every leg.
F7: fn 0x16420 mode-2 arm frame k11 + body ebx=0 (ship header art, hull-
class rec, team-block blit — header rect NOT pixel-witnessed, named seam).
PORT: ui/sysview.h sysPaneMode/sysGizFilter/sysShipPaneIncludes/
sysShipRowMode/sysShipRowClickOf/sysGizFilterForCtl + ui.cpp pane paint,
tab handlers (W/S/I/Z msg 810/811/813/812), My^Items exit (0x158c0 mode:=1,
does NOT clear the field selection — separate vendor bytes 0xac vs 0xaf),
ship header art, row-click arm. NAMED SEAMS (row stays open on them,
folded into the queue): child show/hide leg msg 0x53@0x56ca4 which
button-set per pane mode (port assumption: tabs ship-detail only,
corroborated by the planet-detail bare-chrome witness); slot ACTIVE/charges
dword (grey rows never paint yet; OQ-019 owns per-slot state); the ship
header rect pixel witness. Wiring-pin widening in
test_sysview_tsys2a's sibling test_sysview_t410 (the row-click branch now
branches on pane mode first; window 1600->5200, My^Items exit is the ONE
legal unpaired sysSelRow reset, pin updated with the reason).)

LANDED tP10-SHIPCMD 2026-12-26 (D48 L1+L3: SHIPS SELECT IN A LOADED GAME,
AND A LANE CLICK MOVES THEM — THE PLAYTEST-12 "UNABLE TO SELECT OR ORDER"
DEFECT IS REPRODUCED, ROOT-CAUSED AND FIXED ON THE REPORTER'S OWN SAVE).
REPRODUCTION FIRST (docs/re/_wip_tP10SHIPCMD.md F0/F1): the reporter's save
work/r1/evidence/tp10shipcmd_repro_03.sav (CSAV v4, day 391, Enterprise at
Crell) loads via the title LOAD route (--resume NEVER loads a save —
main.cpp:902 pre-selects Campaign and builds a fresh one, F0) and the probe
(probe_tp10shipcmd.cpp) measured the ship AND both planet dots projecting to
the SAME pixel (236,239) — the pinhole. ROOT CAUSE (F2/F3): Planet::fx/fz —
the system-field position — is DERIVED state the save never writes (index +
name only) and the reader never re-derived, so EVERY planet of EVERY loaded
system sat on the sun; the field click's dot-vs-ship tie was SCREEN
DISTANCE with <= (dot always won at the same pixel) and the dot arm CLEARS
the ship selection (F4) — no ship was selectable in ANY loaded game, while
fresh games (generation fills fx/fz) never showed it. FIX: the reader
re-derives positions via applyPlanetFieldPositions(planets, seed, slot) —
EXACT, not approximate: regeneration reproduces the fixture 100/100 star
slots, 313/313 planet names, Crell p0 at the 672-family radius the
tP10-SHIPORDERG F4a census measures; golden checksums
a926d020cd65e494/3cd286c0881cfdfb/29ef77ea05d9b026 identical pre/post the
mapgen refactor (generation is a no-op). NOT serialised: kSaveVersion bump
would refuse every existing save including the reporter's. Tie-break now
DEPTH (vendor one-list backward hit-walk 0x1d7dc sort DESC [item+0x2f],
0x1a3b8/0x1a3da; tie->ship is a NAMED choice, equal-depth clip order
TRIGGER: UNKNOWN t296 S6) via sysFieldPickPrefersDot, and the dot arm's
planetIndex-vs-vector-index mixup fixed (sysDotVectorIndex — the colonised
flag was read off the WRONG dot). L3 LANDED: ship selected + click a LANE
MARKER in the system view issues issueShipOrder to the lane's far endpoint
(LaneDrop::farStar, hover law 0x1dd66..0x1dd84) — TRIGGER UNKNOWN vendor
(t323/t332 arming chain unreachable), user law governs (tP10-ESCPLANET
precedence); lane hit = the hover's own sprite-bbox test, MEASURED hittable
at the stub end (34,393 kind 2), NOT the dropline midpoint (31,369 kind -1)
— the marker is the target, the line is chrome. WITNESSED on the reporter's
save (scripts/tP10SHIPCMD_witness.sh): field click (236,239) -> "ui system
select ship 0" + marker 94/96 white px; lane click (34,393) -> "ui sysview
lane order ship 0 -> Terpsichore"; row click -> "ui sysview row 0 select
ship" (s5probe, app alive throughout — the witness S5 xsend segfault is
xsend-vs-Xvfb, not the game). PINS test_planetpos_tp10shipcmd.cpp P1-P3
(fx/fz survive save/load exact, none zero) + P4 (fixture load -> order ->
save -> reload -> orderTarget survives; fixture read-only), suite 1147/0.
L5 MEASURED PARTIALLY: right-click after an order shows no observable change
(the issue clears selection at the 0x1bab3 law) — the cancel SCOPE stays
open for the dbg-rig measurement. CHANGELOG: two player-visible lines.
NEXT: tP10-SHIPCMD-L2 (ship-context right pane).

LANDED tP10-SHIPORDER-G 2026-12-26 (A SHIP LEAVES ORBIT NEAR THE PLANET IT
LEFT — THE ORBIT-SLOT TRIPLE IS MEASURED AND PORTED; playtest-10 item 5;
docs/re/_wip_tP10SHIPORDERG.md F1-F5; instruments scripts/
tP10SHIPORDERG_census.py / _sig.py / _orbit.py / _wide.py over the banked-save
corpus). THE MEASURED LAW (420/420 + 309/309 kind-3 rows, 120 save dirs):
EVERY ORBITING ship's record triple rec+0x9e/+0xa2/+0xa6 is y == 0 EXACT (the
PLANET plane, NOT the arrival seed's y = -192 plane), x/z 32-aligned (S68
quantiser), at a RADIUS FROM THE STAR EQUAL TO ITS PARENT PLANET'S FIELD
RADIUS (relative residual min 0.0000 / median 0.0086 / max 0.0229 = the 32-grid
quantiser; 309/309 within 5%), at a PER-SHIP azimuth (F5: deltas vs the parent
planet's own azimuth span the full circle, -140..+135 — NOT a fixed offset,
NOT a shared slot with the planet). The triple is STABLE ACROSS TURNS (0 of
128 (game,slot,planet) keys drift) — a creation-time stamp, the ship does not
animate along its orbit. REFUTED FIRST: the triple is NOT the parent planet's
position (0/420 exact, F1) and NOT the star origin. STATIC, role-tagged (D46):
leave-orbit 0x22127 is a RESOLVER writing kind := 4 (0x22127) + parent := star
(0x22130) ONLY, and the leave-orbit fn 0x49d30 case-3 writes kind+parent+slot-
free with NO triple write; a disp32 scan of the whole code span for
+0x9e/+0xa2/+0xa6 finds NO float store on the build-completion or leave-orbit
paths (the 0x4be86/0x4ce82/0x4bbfe-0x4c137 f-family sites are the 0x4b/0x4c
record family, not the ship triple). SO THE STAMPING WRITE SITE IS TRIGGER:
UNKNOWN, and what the port implements is the MEASURED INVARIANT (every kind-3
row carries an orbit-slot triple), not a claimed call site. PORT
(Campaign::seedOrbitSlotPos, campaign.cpp after shipPosNext): radius = the
parent planet's Planet::fx/fz hypot (the tQ11-PLANETPOS measured table),
azimuth = ONE draw per orbit entry on the ISOLATED orbitPosLcg_ stream (salt
cfg.seed ^ 0x0b71, a named non-port per the colonLcg_ precedent — shipPosLcg_,
rng_ and worldLcg_ are untouched so gate 3l byte-identity holds), x/z through
shipPosQuantize, y = 0 EXACT. Called at BOTH orbit-entry points: the build-
completion tail (campaign.cpp orbiters_.push_back site) AND the lane-arrival
4->3 drop (campaign.cpp ~3245), because the census shows NO kind-3 row keeping
the arrival seed's -192 height, so landing RE-STAMPS. Leave-orbit PRESERVES
the triple (0x22127 writes kind+parent only) — the port already preserved; THE
BUG WAS THE MISSING ENTRY SEED: the port's orbiter carried the (0,0,0) struct
default so a just-built ship drew ON THE SUN, which is exactly playtest-10
item 5 AND the likely mechanical cause of D48's "still unable to select a
ship" witness (a sprite at the sun's centre sits under the sun's own hover
arm, sysHoverHit priority PLANETS > SUN > LANES). Pins
tests/test_orbitslot_tp10shiporderg.cpp P1 (born ship: y == 0, 32-aligned,
radius == the parent planet's radius within the quantiser bound, r > 100 =
not-the-sun) / P2 (leave-orbit preserves the stamp byte-exact) / P3 (a staged
4->3 landing re-stamps: no -192 survives into orbiters_); MUTATION-CAUGHT 3/3
(M1 build-completion stamp removed -> 2 failures; M2 landing re-stamp removed
-> P3 fails on o.posY == 0.0f; M3 radius hardcoded 300 -> 1 failure); suite
1143/0, gate green. NAMED NON-PORTS: the azimuth generator (vendor generator
TRIGGER: UNKNOWN, same status as the planet azimuth pool tQ11PLANETPOS W7) and
the port's one-PlanetState-per-star model (t406) standing in for the vendor's
parent planet record. do NOT re-derive the orbit-slot law.

LANDED tP10-SUNSIZE 2026-12-26 (THE SYSTEM-VIEW FIELD SUN NOW DRAWS THE
STAR'S suns.shp RECORD AT THE FIELD SPRITE SCALE — THE 12-PX FLAT GLOW DISC IS
GONE; docs/re/_wip_tP10SUNSIZE.md F1-F7). MEASURED ON THE t338 CAPTURE
(work/r1/dbg-t338-20261107-224027/10_state16_screen.png, palette-exact index
map vs game.pal): the sun's warm component is an 18x19 px dithered disc of ~50
distinct palette colours, NOT the 195x50 bbox quoted in _wip_tSYSSCR2 F8 (that
bbox is a region, not the disc — the disc sits inside it). suns.shp record dims
law CONFIRMED EXACT (probe5: slack 0 all 13 records); rec 12 (Icarus, star
type 12) content 76x77 -> x0.25 = 19x19 vs measured 18x19. OFFLINE BLIT MODELS
ARE NOT A TRUSTWORTHY INSTRUMENT HERE (F5): the vendor blitter iterates SOURCE
pixels (dest steps fractional deltas, downscale overwrites), and even the
byte-verified HEADER disc — whose record and scale are known exactly — fits
only 26.4% under any offline nearest/phase model (probe11/probe12), so the
dither PHASE question was closed as unresolvable offline rather than fitted.
PORT (ui.cpp drawSun): blitShapeScaleF(suns.shp, statusSunSelector(star.type),
projected sun point, sysFieldSpriteScale) — same record selector as the header
disc (tSYSSCR7 F15/F16), same scale law as planet/ship field sprites; stalk
still drawn UNDER the disc (tSYS2-SUN law kept); flat glow survives ONLY as
the no-suns.shp fallback, resized to the measured 18x19 (r9). HOVER follows
the DRAWN shape: sysHoverHit gained sunArt/sunScale args (the RECT arm
0x1a44c..0x1a4e3 the planets use); no lib -> r9 box. WITNESS
(scripts/tP10SUNSIZE_witness.sh + tP10SUNSIZE_measure2.py, seed 5 --ui
--resume, star Amoroso rec 8 content 107x107): sun neighbourhood holds 50
DISTINCT colours (fallback drew 3) — the sprite draws; warm bbox 23x23 vs the
26.8 px scaled frame (content sparser than bbox, same relation as the vendor's
18x19-inside-76x77). Suite 1140/0 incl. new pin
sysview_sunart_wiring_tp10sunsz + updated tsys2sun stalk-order and
tsys2lanes4 call-tail pins. NAMED RESIDUALS: vendor dither phase unrecovered
(size/record/placement cited, pixel identity NOT claimed); witness star is
Amoroso rec 8 while the size law was measured on Icarus rec 12. 12 probe
scripts scripts/tP10SUNSIZE_probe1..12.py bank the negative results.)

LANDED tPUSH11 2026-12-26 (PLAYTEST-12 BUILD PUSHED TO PUBLIC main
3bfeb53..5535b4c FAST-FORWARD; EXPORT + FRESH-CLONE RELEASE BUILDS CLEAN, ZERO
WARNINGS; THE ESCAPE FIX AND THE LANE-MOUTH ARRIVAL ARE NOW ON GITHUB).
USER-QUEUED ("queue another github push after the escape fix"). TOKEN PROBE
FIRST (tPUSH6 P4b law): api.github.com/rate_limit HTTP 200, core 5000/5000 —
token live. Gate green BEFORE export (ALL CHECKS PASS, GATE_EXIT=0, suite
1139/0, input-surface DEAD AFFORDANCES 0). CHANGELOG AUDIT: the two
rewrite/src commits since the tPUSH10 source tip 2f11b71f (b6907a96 escape,
27aaac6b lane-mouth arrival) both carry player-facing lines under the
2026-12-25 heading; the other three in-range commits are docs-only — no line
required. EXPORT (scripts/publish_public.sh, fresh /tmp/pubpush-tpush11):
"vendor-free history, 14249 objects, 18M .git"; anchored vendor ls-files 0
(the unanchored '(^|/)game/' grep hits 26 rewrite/src/game/ files — known
trap, re-confirmed); rev-list --objects --all anchored 0; identity census
1202 commits ONE identity Weyland Smith <weylandsmith@users.noreply.github.
com>; keep-list 9/9 present. FAST-FORWARD PROVEN BEFORE PUSH in the export
(merge-base --is-ancestor 3bfeb53 HEAD true, delta 6 commits — measured
EXPORT-side per the tPUSH6 P1 law, the working repo has no merge-base with the
public tip). Release build IN THE EXPORT: MAKE_EXIT=0, ZERO warnings;
run_tests data-less 1139 tests / 562 skipped / 0 FAILED. PUSH: lease re-read
LIVE at push time (git ls-remote = 3bfeb53...), throwaway GIT_ASKPASS mode 700
deleted immediately after; "3bfeb53..5535b4c main -> main". FRESH-CLONE
VERIFY at the pushed tip: tip matches, vendor 0, single identity, Release
MAKE_EXIT=0 0 warnings, 1139/562/0. RULING PAGE: scripts/tPUSH11_ruling_page.py
(NEW, committed) regenerated work/r1/d1page/index.html (previous kept as
index-d19r.html); live on http://192.168.8.11:8613/ GET-verified with
--noproxy; HEADLINE ASK planet-screen Escape BOTH WAYS (idle Escape leaves the
planet screen; Escape with list/popup open closes only the popup), second row
lane-mouth arrival position, third playtest-12 free-text; NOTHING pre-checked;
POST round-trip verified against a SCRATCH DECISIONS on port 8619
(D11_PAGE_ROOT/D11_DECISIONS_FILE/D11_PAGE_PORT env — port from ENV not argv),
scratch killed BY PID, port verified closed (HTTP 000), real docs/DECISIONS.md
git-clean throughout. LEDGER: no OQ row closed (publish + handoff iteration —
honest negative); the pushed ports' rows were closed by their own landings.
Full record: docs/re/_wip_tPUSH11.md F1-F7. NEXT: tP10-SUNSIZE (sun-disc size
seam S2b, static-analysis; check docs/DECISIONS.md for playtest-12 rulings
first — they outrank it).

LANDED tP10-ESCPLANET 2026-12-25 (THE MISSING ESCAPE-EXIT LEG WAS FOUND: THE
VENDOR DEFERS THE PLANET-SCREEN POP ONE PUMP STEP AND TAKES IT WHEN NOTHING IS
OPEN; THE 2026-12-24 "INERT" READING WAS A JUMP TABLE READ ONE SLOT OFF).
USER GAME-BREAKER REPRODUCED FIRST (witness L4 printed "ui escape inert on
planet screen" with zero screen transitions), then located, then fixed the same
day. THE ROOT CAUSE (docs/re/_wip_tP10PLANETESC.md F12/F13, tool
scripts/tP10ESCPLANET_table.py): the queue runner's dispatch
`0x55e86 jmp dword cs:[eax*4+0x215220]` (cmp dx,8 -> 9 cases) has its table at
payload 0x55dd0 = disp32 - P0; F10 read 0x55dd4, shifting every case one slot
LEFT, so its "case 3" (0x55fcb, a message-string builder, no pop) was really
case 4. ARBITRATION (save-runtime bytes, 49.sav): the correct base puts 9/9
entries on instruction boundaries of a linear walk of 0x55df0..0x56380; the
wrong base 4/9 with its 9th entry outside the code span. THE REAL case 3 =
0x55ead = `mov edx,-1 / mov eax,ebp / call 0x57020` — the SAME screen pop the
hotkey arm 0x54ebe runs for every non-17 state, unguarded; runtime-bytes caller
census finds exactly 3 callers of 0x57020 (0x54a1c, 0x54ebe, 0x55eb4) where the
restored-image census had missed 0x55eb4. THE LAW (D46-complete): TRIGGER ESC
-> hotkey arm 0x54e96 gates state 17 out of the IMMEDIATE pop (F1 stands);
PREDICATE PLANETALLOC ESC arm 0x3ad05: list open -> hide list DONE, popup open
-> hide popup DONE, neither -> QUEUE msg type 3 (0x3ad4c); RESOLVER runner case
3 0x55ead pops one level. Queue type 3 is the GENERIC deferred screen-pop
request (0x35715/0x36bbf/0x52045 post it identically; the arm reads none of the
record params — the zeroed scan code F10 flagged is an unused parameter). The
old t410 "Esc 17->16" note is VINDICATED; F9's retraction of it was wrong.
GENERAL LAWS: (1) a jump-table disp32 converts as payload = guest - P0, NOT
- P0-H (tNOTATION-1's off-by-H class reaching table TARGETS;
tP10SYSROW_decode.py's guest_to_file is wrong for such tables); (2) any "no X
anywhere" negative over a dispatch table must carry boundary-arbitration
evidence — F7's restored-image caller census + F10's unarbitrated table read
were both weak legs of the same false negative. PORT: doEscape's idle planet
arm pops one guarded level (`if (stack.escape())`, the guard mirroring the
pop's own depth-0 no-op 0x5702f — nothing pops and nothing quits at the bottom);
list/popup legs UNCHANGED. PINS test_planetescape_tp10.cpp rewritten (inert
line ABSENT, guarded single pop, list<popup<pop order, ScreenStack 17->16->map
->false behaviour pin); MUTATION scripts/tP10ESCPLANET_mutate.py 4/4 KILLED
(inert restored / pop ignores precedence / depth guard dropped / over-pop);
md5 restore verified. Suite 1139/0. LIVE WITNESS scripts/tP10PLANETESC_witness.sh
rewritten to the user law, VERDICT PASS 4/4: list-open ESC closes only the
list, popup-open ESC closes only the popup, idle ESC logs "ui screen Planet
Display -> Planets (esc)" (ONE level) and the inert line is gone. CHANGELOG
line added. NEXT: tPUSH11 (the user's queued public push now carries this fix).

LANDED tP10-SHIPORDER-F 2026-12-25 (THE ARRIVAL SEED NOW LANDS AT THE MEASURED
LANE MOUTH; THE MID-LANE SHIP DRAW QUESTION ANSWERED: THE VENDOR DRAWS NOTHING
MID-LANE, SO NOTHING EXISTED TO PORT). W4(a) FRAME RESOLVED AT MEASUREMENT:
the state-5 lane-march triple and the arrival-seed endpoint triple
[lane+0x08]/[lane+0x14] are the SYSTEM-VIEW STUB VECTORS — |cached| ==
25/22*|starB-starA| + 2000 FIELD UNITS (160/cell), parallel to the strategic
delta within 0.5 units, 20/20 endpoints on bank-t261-t1255
(scripts/tP10SHIPORDERF_frame2.py; F2b in docs/re/_wip_tP10SHIPORDERF.md).
ENDPOINT SELECTION PROVEN STATICALLY at 0x2203a (`cmp ah,4 / mov [esi+0x59],
edi` — the placement tail 0x21f58 stores the CHOSEN endpoint pointer AS the
state-4 parent handle, and the state-4 parent IS the star the ship is in,
predicate 0x2237a/tP9SHIPGONE S1): chosen endpoint == arrival star, so the
seed vector in the arrival star's frame is unit(src-dst)*(25/22|d|+2000) plus
the 0x21fdd -200.0 height offset (exact, [0x242aee]) and the two %200
one-quadrant jitters (0x21feb Z-leg before 0x2200c X-leg), S68 32-grid snap at
0x2202a. Caller census: 0x43e98 is the arrival leg (y-flag selects the exit
end); the stale-bank numeric witness was NOT needed (the t261 flips are
163-turn ring-wrapped, honest limit banked). F0 (draw question): predicate
0x22304 admits states 1/2/3/4 ONLY — a state-5 ship is ABSENT from the system
view by the vendor's own admission law (tP9SHIPGONE 13/13 census); drawing one
would be an invented affordance (D46), and the port's hop model already
matches. PORT: Campaign::seedShipFieldPos(src,dst) seeds the mouth vector
(port star (x,y)=field plane, star z=height axis; vendor y=height=star .z,
vendor z=star .y) instead of the star origin; degenerate no-lane keeps the old
origin+jitter band. PIN shipfield_arrival_seed_lane_mouth_tp10shiporderf
(30-lane census x 25 seeds: per-axis jitter bound 215 = 199+16 snap,
dot(pos,src-dst)>0 kills the star-origin placeholder, exact y=snap(mouth-200),
32-grid stamps, degenerate band re-pinned) MUTATION-CAUGHT (mouth scale zeroed
-> 3299 failures). Suite 1138/0. CHANGELOG line added. Scripts this iteration:
tP10SHIPORDERF_{laneframe,scan,frame,frame2,seed,flipstream}.py (frame2 is the
decisive one; flipstream found 0 fresh flips in 744923 state-5 timeline rows —
the ring never caught an arrival turn, which is WHY the static 0x2203a proof
carries the endpoint claim). Ledger: tP10-SHIPORDER item 3 CLOSED AT
MEASUREMENT; the ISSUE-leg F5.2 seam stays open (REFUTED-BY-CAPTURE pair,
user-playtest-only closure).

LANDED tPUSH10 2026-12-25 (PLAYTEST-11 BUILD PUSHED TO PUBLIC main
c941259..3bfeb53 FAST-FORWARD; EXPORT + FRESH-CLONE RELEASE BUILDS CLEAN
0-WARNING 1137 TESTS 0 FAILED; THE RULING PAGE CARRIES THE PLAYTEST-11 READY
NOTE WITH THE FONTS QUESTION AS ITS HEADLINE). USER QUEUED THIS VERBATIM
"queue up a push to github after tP10-FONTS"; tP10-FONTS landed same day, so
this iteration IS the push (procedure = tPUSH9 legs; full detail
docs/re/_wip_tPUSH10.md F1-F8). F1 token probe HTTP 200 (core 5000/5000). F2
gate green on local main 2f11b71f before exporting. F3 CHANGELOG audit: all
8 player-visible rewrite/src commits since tPUSH9 tip 88640e2b already carry
player-facing lines (9th = 5dd6aabf, --dbg witness hooks only, no line
required); pushed CHANGELOG diff +57 lines. F4 export vendor-free (anchored
^ ls-files pattern 0 hits — the unanchored game/ grep trap re-confirmed:
26 false hits from rewrite/src/game/), identity census 1196 commits ONE
Weyland Smith, fast-forward proven via merge-base --is-ancestor vs the LIVE
lease BEFORE building, Release build in-export MAKE_EXIT=0 zero warnings,
run_tests 1137/561skipped/0 FAILED, push --force-with-lease with the lease
re-read live at push time, mode-700 askpass deleted after. F5 FRESH-CLONE at
the pushed tip 3bfeb53fa2397488f563d2d3ec8f78e185d9bcc8: vendor 0, single
identity, Release 0 warnings, 1137/0 FAILED. F6 ruling sheet rebuilt
(scripts/tPUSH10_ruling_page.py -> work/r1/d1page/index.html, old sheet kept
as index-d19r.html, live on :8613 GET-verified via curl --noproxy): headline
row asks whether popup text size now matches the original and NAMES the
unwitnessed sites (system-view header, status detail pane, ability buttons)
in the free-text hint; second row = playtest-11 feedback; nothing pre-checked;
POST round-trip verified on a SCRATCH DECISIONS at port 8619 (scratch killed,
port verified closed 000, real DECISIONS.md git-clean). BANKED TRAPS: server.py
takes its port from the D11_PAGE_PORT ENV, NOT argv (argv arg -> binds default
port, scratch POST connection-refused); NEVER pkill -f server.py from a shell
whose own command line contains 'server.py' — it self-matches and SIGTERMS
the shell (hit once; kill scratch servers by recorded PID). F7 LEDGER: no OQ
row closed (publish+handoff iteration — honest negative); P10-FONTS stays open
for the unwitnessed small-face sites, now with a live user-facing witness ask.
NEXT: tP10-SHIPORDER-F (the queue's only playability row).

LANDED tP10-FONTS 2026-12-25 (THE PORT DREW ITS POPUPS/DIALOGS/PROJECT BOX IN
THE SMALL FONT; THE VENDOR DRAWS THEM IN THE BIG FONT — MEASURED PIXEL-EXACT
AND FIXED; LEDGER P10-FONTS CAUSE CLOSED + PORTED, ROW STAYS OPEN FOR THE
UNWITNESSED SITES). CAUSE (playtest-10 General-1 "Fonts are too small."):
FACE SELECTION, not scale. The t728 rewrite-vs-original composite is 1:1 in
BOTH halves (interior px census identical 7803/4879/3582/615 vs
7785/4892/3583/615, bevels same rows) — refuting the WM-scale hypothesis
(t394's logical-size fix stands) — and a .fnt TEMPLATE IoU fit of four
independent strings fits the port's ink to smfont at 1.000 (w60/20/30/51) and
the vendor's ink to BIGFONT at 1.000 (w67/23/33/33->33/57; body line 56 glyphs
inter 563/563 and 712/712); near-miss offsets <=0.44 (docs/re/_wip_tP10FONTS.md
F6). SECOND scale-1.0 witness (banked t298 _raw_11_popup.png, guest=img-
(80,100)): notice body ink tops guest 250/263/289 = PITCH 13 (paragraph gap
26=2x13), bands 10-11 rows = bigfont caps 0..9/descenders 3..10 (sm caps 0..6,
max band 8); button-label ink 345..354 = band y0 337+8, 10 rows. THE PITCH
LAW 0x2fc42 pitch=faceH+2 with faceH=11 computes 13 — the old kPopupLinePitch
=12 came from the 512x398 refcap (10 rows/0.829=12.06), a scale-converted
reading that cannot separate 12 from 13; the scale-1.0 witness wins (F10).
PORT (PRESENTATION-only, D46: no state mutation; faces flipped false->true
ONLY at witnessed sites): planet-square popup title/body+wrap lambda; popup
button labels + ink-top law b.y0+11->+8 (vendor ink 345=337+8; the +11 sm draw
sat 3px low AND 3 rows short); notice (EVENTWIN) body + anchor y0+120->+130
(the scale-1.0 ink-top witness CLOSES the tP9-POPUPCHROME named seam); notice
button label (+8 stays, face flips); ability dialog title/body/charge (same
0x2fb38 family, NAMED RESIDUE: no direct pixel witness); project-box lines
1+2 (witness "No Project" ink 18..28 = PLBUILD y0 8+10, anchor unchanged);
research-pane centred() lambda (the vendor pane was ALREADY witnessed bigfont
0.00 mismatch/char tP9RSHOVERETA-Q12 W2 — that residual CLOSED);
kPopupLinePitch 12->13 (layout.h). Caps of BOTH faces start at cell row 0
(fnt.md S1) so every cited anchor is face-invariant. PINS:
popup_face_big_tP10fonts (statement anchors + retired-defect absences),
kPopupLinePitch pin 12->13 cited, projbox ln2 anchor updated;
MUTATION-CAUGHT (one flip reverted -> 2 CHECKs fail); suite 1137/0. LIVE PORT
WITNESS scripts/tP10FONTS_witness.sh + tP10FONTS_portmeasure.py VERDICT PASS
(title band 11 rows, button band 10 rows, "Research" big IoU 1.000 / sm 0.279
on the rebuilt binary). CHANGELOG line added in player terms. STILL OPEN on
this row: the remaining txt.draw(...,false,...) sites (sys header 515/10 +
493/12 — tsysscr10 PINS the false, sys hover, cosmos readout, status detail,
ability buttons br.y+5, ship-name edit, load list, intro wells) need
per-surface vendor witnesses; typography.md S2 says TEXTITEM fields all render
BIG, which makes big the prior, but strict-close wants a witness per surface.
NEXT: tPUSH10 (queued by the user directly behind this one).

LANDED tP10-SYSROW-DCLICK-B 2026-12-25 (THE STATUS-SCREEN ROW PRESS IS
PORTED: A PRESS ON THE LEFT HALF OF A PLANETS-LIST ROW OPENS THAT STAR'S
SYSTEM VIEW, A PRESS ON THE RIGHT HALF OPENS THAT PLANET, AND A PRESS WITH NO
ROW UNDER THE CURSOR DOES NOTHING; LEDGER OQ-P10-SYSROW CLOSED AT MEASUREMENT).
Law doc docs/re/_wip_tP10SYSROW.md F19 (+F13/F15/F18 for the vendor chain);
ledger clause (8). PORT (rewrite/src): statuslist.h/.cpp gain
StatusRowBranch + kStatusBranchSplitX = 150 + statusRowBranch(p) (vendor
0x51a78 `cmp dword [DS 0x484ec],0x96` / 0x51a82 `jle` — STRICT, x == 150 is
the STAR side) and statusHoveredRow(p,topY,rows) (the fn 0x33320 hover gate
0x33344..0x33350 `[[list+0x8cd]>>16 == -1 -> je 0x3344f` = NO POST; the posted
param IS the hover row, 0x3337c/0x33386); ui.cpp's status-row branch gates on
the hover row FIRST, then splits — STAR leg sets the selected-star datum (DAT
0x43504 analog) and pushes kScreenSystemView (screen 16 = the msg-0x10 target,
F18.3 screenshot), PLANET leg keeps the t406 planet route (screen 17 = the
msg-0x11 target). PINS rewrite/tests/test_starclick_tstarclick.cpp
(sysrow_branch_split_tp10 incl. the strict x==150 side, sysrow_hover_gate_tp10
incl. the short-window/outside-table/scroll-column inert legs,
sysrow_wiring_tp10 pins gate-before-branch order + both legs + that the
superseded sun-bbox split is GONE from ui.cpp); suite 1136/0. PORT WITNESS
scripts/tSTARCLICK_witness.sh VERDICT PASS: (80,121) -> "ui status star
Amoroso -> system view (state 16)", (300,100) -> "ui status select Amoroso II
-> planet view (state 17)", the divider-strip press (300,50, nothing hovered)
opens NOTHING, Escape from the star-opened system view returns to the status
screen, zero laser01.
THE SUPERSESSION IS THE FINDING (measured, save 49.sav runtime bytes,
scripts/tP10SYSROW2_lin.py + a whole-image dword census): the tSTARCLICK port
split the row at the MEASURED SUN-ART BBOX (x16..145) because it was fitted to
the fn 0x51cc7 KIND-jump-table reading (arms 0x51fb5/0x51ff6 = planet/star).
A whole-image dword scan finds EXACTLY ONE pointer to fn 0x51cc4 — class-table
msg slot DS 0x247fb8 (entry {0x51b20,0x30d08,MSG 0x51cc4,0x51b64}) — while the
STATUS list's parent class carries fn 0x51834 at DS 0x247fc8 (entry
{0x51630,0x30d08,MSG 0x51834,0x51680}), and the live witness's return
addresses 0x51a9f/0x51ad6 sit inside 0x51834's 0x1c01 arm. So the STATUS list
runs the X-SPLIT handler, not the kind-table handler: the boundary is the
measured 150, not the art edge 145, and the WHOLE RIGHT HALF of a row is the
planet half (tSTARCLICK's strict "only the sun bbox routes to the system" rule
starved the star branch of every click except the art itself). statusSunHit
stays as measured ART GEOMETRY (its geometry pin stands); routing no longer
uses it. The sun centre x=80 sits inside the star half, so planet.txt info12
("click on either the planet or the star to go directly to them") still holds.
SECOND FINDING (the class-table census, reusable): a class table is a stride-8
{?, msgfn, ?, ?} slot list at DS ~0x247f..; msg fn 0x32664 (the TYPE-10 list
class) sits at DS 0x247c78, fn 0x51834 at 0x247fc8, fn 0x156d4 at 0x247858 —
found by scanning the save for dwords == P0+addr (the POINTER-VALUE LAW: a
stored code pointer is P0+code_addr, NOT P0+H+code_addr; the +H form finds
nothing, which is why an earlier window-record scan keyed on
[rec+0xa7] == P0+H+table found ZERO records and was wrong).
NAMED RESIDUE (NOT closed): the vendor's hover word is written by the list's
MOUSE-MOVE message (fn 0x32f6c stores the row into [list+0x8cd]; 0x33033
clears it on list reset; the 0x191/0x192 pager arms step it at 0x3280a/
0x328a9), so a press AFTER a move that left the row band posts the LAST
hovered row, not the row under the click. The port resolves the hover row from
the press point (SDL re-reads the pointer for a press, so a human click cannot
disagree); no vendor witness of the move-then-off-band-click sequence exists,
so the residue is named, not closed. Also named: the gate's 0x33356
[DS 0x9f100] != 0 leg posts msg 0x1c02 instead of 0x1c01 (a modal/keyboard
mode the port does not model — treated as always 0).
NEXT: tP10-FONTS (playtest-10 General note 1), then tPUSH10.

