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
updated: 2026-12-27T05:55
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
NEXT tP10-LANEBLOCK-PORT (PORT THE LANE-BLOCKED MARKER SPEND LEGS SO THE
LANE-CLOSE DENY PATH STOPS BEING DEAD CODE). ORDERING: this iteration's F6/F7
(docs/re/_wip_tT377POLARITY.md) measured the WHOLE law inside the lane-target
handler the previous iteration ported, so the seam is now fully specified and
needs no new capture — and it is the one seam in the queue whose port-side
consequence is already PROVEN dead: SimLane.closed (shipsim.h:68,
byte[lane+0x23]&0x2) is READ by starArrivalComplete (shipsim.h:705 denies
transit) and has NO WRITER anywhere in rewrite/src (grep `closed =` -> the
declaration only). THE MEASURED LAW (all bytes dumped this iteration, saves
44/46/54/56.sav via scripts/tT377POL_decode.py — reuse it, do NOT re-derive):
  SET   0x4cd7c `cmp cl,0x20; je 0x4cc0e` -> `or byte [lane+0x23],2` — firing
        cidx 0x20 (live row 32 = cat5/pow3/rng40 = Lane Blocker, value-unique)
        at the lane blocks it.
  CLEAR 0x4cbe9 `cmp byte [design+0x32],0` / 0x4cbf3 `cmp dword
        [design+0x52],1` -> fall-through 0x4cbfd `and byte [lane+0x23],0xfd` —
        a cat-0 WEAPON whose +0x52 Level > 1 clears the block (live census
        8/76 rows: Fourier Missiles(2), Quantum Singularity Launcher(4),
        Molecular Disassociator(4), Plasmatron(4), Ueberlaser(6), Fergnatz
        Lens(4), Hypersphere Driver(10), Nanomanipulator(13) — all carry
        TARGETLANE in [+0x33], which is the AND-conjunct 0x4cba7 that lets the
        handler reach this tail at all).
  ALSO  0x4cc1f parent-or leg (cidx==0x3e): `mov eax,[lane+0]; cmp
        eax,[ship+0x59]; jne+3; mov eax,[lane+4]` then `mov dl,1; mov
        cl,[ship+0x56]; shl dl,cl; or byte [eax+0x17],dl` — sets bit
        [ship+0x56] in the FAR end's STAR record +0x17 bitset, reusing the
        0x4cad1 end-select rule already ported in requestAttackLane.
  NOTE  the tail runs ONLY on the commit path (0x4cbd4 tests accumulator
        bit0 first) and ONLY when the cidx case tree falls through, i.e. the
        SET leg is reached from the cidx<0x33 branch and the CLEAR leg from
        the design[+0x32]==0 branch — two different entries, one marker bit.
FIRST PROBE (one, before coding): which SimDesign field carries the cat-0
Level the CLEAR leg reads. shipsim.h:110 says "cat0 weapon +0x52=Level" and
this iteration measured live +0x52 == the gizmos.txt Level column on 10/10
cat-0 rows, but SimDesign::level is documented at +0x3e (shipsim.h:119) —
resolve which field the port must read (dump live +0x3e for the same 10 rows
and compare; if +0x3e is a different word, the port needs a new field, NOT a
reused one). Then port SET/CLEAR into the lane-attack commit tail
(Campaign::requestAttackLane, campaign.h ~1188..) with the TRIGGER already
mapped (mode-1 LANE clip -> msg 0x322 action 4 -> 0x4ca50, tP10-SHIPCMD-L6) —
D46-compliant, no new affordance. PINS: block-set on cidx 0x20, block-clear
on a Level>1 cat-0 weapon, NO marker change for a Level<=1 weapon or a
cat-5 non-blocker, and starArrivalComplete flipping from deny to allow once a
blocker has closed the lane (the deny path's first live witness). THEN the
0x4cc1f parent-or leg if budget allows; if not, name it and stop.
DO NOT: re-derive the mouth law (F17, 58/58), re-derive the range gate
(F1/F2/F3 this iteration), or start the push (push happens only on the page's
Q1 push-now answer or a queued user order).
FLAT QUEUE (one row each; superseded text deleted — git history is the
archive):
- PLAYTEST-13 ANSWER PICKUP: grep docs/DECISIONS.md for "P13 " lines
  (page scripts/tP13_ruling_page.py, live 2026-12-26; STILL UNANSWERED as of
  2026-12-27 — DECISIONS.md mtime 12-26 00:57). "P13 push build = push-now"
  -> the PUSH task jumps the queue (procedure docs/re/_wip_tPUSH11.md; export
  base local main 69ceefbe already carries the user's README edit 7d36a095).
  Any "no" on P13 select/attack/orders -> that leg becomes the next measure
  task WITH the user's witness attached.
- tP10-SHIPL6-TARGETS remaining named seams (docs/re/_wip_tP10SHIPL6TARGETS.md
  PORT section): power-afford gate (ShipInTransit has no power word — same
  seam as requestAttack (b)); [ship+0x9c] bit-4 budget doubler (no status
  word); design[+0x3a] name-vs-gizmos.txt mapping (this iteration measured the
  live<->file index map is only 29/76 UNIQUE on (cat,power,range,level) and
  23/74 index-aligned — do NOT assume index order, match on value triples and
  report the ambiguity).
- tP10-SHIPCMD-L2 named seams (paint pass): child show/hide msg 0x53 via
  0x56ca4@0x15f6d; slot ACTIVE/charges dword (OQ-019); ship header rect
  pixel witness.
- tP10-SHIPCMD-L4 named residues (witness pass): march STEP RATE (vendor
  queue-consumer math undecoded; port steps one lane-mouth |T|/turn);
  [win+0x1d22] plane-base reading (labelled inference F12); ghost-clip sort
  slot.
- GIZMO-USE TRIGGER (D46) — UNBLOCKED BY USER WITNESS 2026-12-27, was:
  useMagnetron and the orderType-2 handler had no player trigger in the port.
  EVIDENCE (read-only copies work/r1/evidence/gizmo-use-trigger-magnetron-
  example-{original,annotated}.png; originals scratchpad/, day-1253 save,
  ship "Guandagnini" selected in Vernunft, magnetron targeting the RED lane
  link "Red Link to Atropos", ship deliberately moved off the lane):
  TRIGGER CHAIN (annotated circles; CORRECTED 2026-12-27 by D48b — the four
  icons under the ship header are FOUR CATEGORY FILTERS, not one gizmo list):
  (1) the SPECIAL-COMPONENTS button = 3rd icon (msg 813, helpindex batspec,
  windows.txt BatControlWnd child Z) — magenta/torch icon ~x635 y140;
  siblings W=Weapons msg 810, S=Shields msg 811, I=Additional Components
  msg 812 (file order W,S,Z,I; msg order puts Z before I — do NOT assume
  left-to-right == ascending msg). Plus My^Items 804 / Other^Items 805 /
  Repeat 809 / Pass 807 / Auto 808 in the same pane. (2) the GIZMO LIST
  ENTRY — the pane shows one row per gizmo instance: green name label +
  item art (this ship lists Lane Magnetron / Accutron / Lane Magnetron),
  circle 2 encloses the first Lane Magnetron row; (3) TARGET ACQUISITION —
  with a gizmo selected, hovering the system view turns the cursor from its
  plain circle into a RETICULE (light-blue ring + red center cross, measured
  at the red lane's END NODE ~438,405, not on the planet disc) and a WHITE
  LINE draws from ship center to target center (the white run visible from
  the ship sprite ~470,392 toward the node; lane link itself is the red
  vertical segment with green tick tops at ~443,355-400). TARGETABLES
  include a lane link (this witness), per D48 L6 also enemy ships and
  planets with orbiters. RESOLVER after the target click: unknown yet —
  useMagnetron sim law already landed (t377 + tT377-MAGNETRON-POLARITY max-
  range gate, shipsim.cpp); what is missing is exactly this UI chain + the
  post-use feedback. PORT TASK: implement the 3-step chain in the ship-
  context pane (button -> gizmo list -> target mode with reticle cursor +
  ship->target leader line, cleared on right-click per D48 L5), wire the
  target click to useMagnetron's existing sim path, and pin the hover-state
  cursor swap (PRESENTATION role). Vendor RE to cite: the gizmo-list button
  msg id + list window in windows.txt ship-context tree; the target-mode
  cursor swap + leader line live in the BatModeWnd paint path (start
  0x1bdb4 hit-test / 0x1d662 clip-flag family). D48 L6 attack orders share
  this target-mode machinery — build it as ONE targeting mode with a
  payload kind (gizmo id / weapon system).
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

LANDED tP10-SHIPL6-FIRE 2026-12-26 (THE WEAPON-CHARGE SPEND AND CADENCE ARE
MEASURED; NO PORT CHANGE SHIPS. docs/re/_wip_tP10SHIPL6.md F12/F13, instruments
scripts/tP10SHIPL6FIRE_scan.py + tP10SHIPL6FIRE_tree.py, save 49.sav runtime
bytes. THE SPEND IS UNIQUE: a byte-exact census of every word-decrement
encoding over the whole code span finds exactly ONE `dec word [ecx+1]` —
0x4a390, the edx==1 leg of 0x4a360 (the naive capstone linear sweep MISSES it;
byte-pattern census is the sound form). THE edx==1 CALLER CENSUS OF THE KICK
0x49f28 IS TWO ROADS: the AI issues each order through 0x41260 inside the
once-per-turn race routine 0x249b4 and spends at 0x25560 AT ISSUE TIME (kind==3
arm 0x25560, inside the per-order loop, no re-fire leg for a standing order);
the player spends through fn 0x16de8 — reached from exactly 3 sites and ZERO
table entries (0x1b8e3 the BatModeWnd msg-1/2 arm gated [win+0xb7]==4 =
leaving the ship-DETAIL pane; 0x1764d the [win+0x4f37]-switch success arm after
posting msg 0x52; 0x16f09 the tail of the group-order commit fn 0x16e4c whose
callers are the msg 0x324/0x325 arms) — and 0x16de8 spends AND deselects
([win+0xab]:=0 at 0x16e22) as ONE event. THE PER-TURN WEAPON PASS 0x4a5c5..
0x4a5fc calls the kick with xor edx,edx at 0x4a5ec: IT NEVER SPENDS, it only
validates slots and banks the engage bit. CADENCE LAW: one charge per ISSUED
order, never per turn while an order stands — the assignment's "fire at the
turn edge" reading is REFUTED for the spend, D48's click=order ruling stands,
and the port's aggregate once-per-fire consumption (shipsim.cpp --slot.use) is
cadence-equivalent, so NOTHING SHIPS. RESIDUAL SEAM (named, OQ-019-owned): the
vendor's player-side spend EVENT (leave-detail/group-finish + deselect) has no
port analog — ShipInTransit has no per-slot charge word; same count, different
instant. LEDGER: the L6 row's "0x16de8 caller chain untraced / order
ordered-but-unfired" open item is CLOSED AT MEASUREMENT; the row stays open on
the 0x4c794/0x4ca50 validator bodies + the per-slot charge word (unchanged).
Named-residue kept honest: msg 8's reachability to the 0x1b8d2 mode-4 arm is
WALKER-AMBIGUOUS (two walk variants disagree at 0x1b87e) — msg 1..2 is the
sound floor. NEXT: PLAYTEST-13 (the queue's NEXT row).

LANDED tP10-SHIPCMD-L6-PORT 2026-12-26 (D48 L6 THE WEAPON-TARGET ATTACK IS
ORDERED IN THE PORT; docs/re/_wip_tP10SHIPL6.md F1..F11 — F10/F11 measured
THIS iteration: F10 the msg-0x326 commit tail 0x15e23 builds its block on
the STACK and jmps 0x15e7c SKIPPING the 0x15d8f ship-store tail (with a
system row selected the commit writes NOTHING to the ship record — byte-
level confirmation of F7's headline), and 0x15e7e/0x15e8a/0x15e9b clear the
pane mode + the selected-system store while KEEPING the selected object;
F11 0x1636a `mov byte [ship+0x5d],0` runs BEFORE the dh test on EVERY
ship-kind commit — AN ACCEPTED WEAPON COMMIT CANCELS THE SHIP'S MOVEMENT
ORDER (F11 also closes F3's al==3 line: mode 1 only ever exists with
[win+0xb0]=1, so the al==3-without-system-row path is DEAD). F10 also
CORRECTS F7's field labels: 0x4b94b's [design+0x36] is the POWER COST
(gizmos.txt col 2, same pair as handler-1's afford gate 0x4c7c9), the RANGE
is [design+0x3a] (0x4b9a3 je-skip, the leg shipsim.cpp gunEngageFlag cites
at 0x4baae). THE PORT (ship-target leg; planet 0x4c794 / lane 0x4ca50 stay
NAMED seams): Campaign::requestAttack (campaign.h) = the 0x4b8e4 validator
on ShipInTransit — both kind-4 (0x4b982), SAME STAR (0x4b997 via .target),
self excluded (0x4bae2), GZ_TARGETSHIP bit 0 (0x4bae6; all 10 cat-0 rows
carry it), range 0=unlimited else dist<=range<<5 (0x4b9a3/0x4baae); ACCEPT
writes the request block (attackGizmo/Target/Sub = [+0x63]/[+0x66]/[+0x67],
0x15c63 analog) + clears the movement order (F11), NEVER moves the ship
(F7); REFUSE writes nothing. UI (ui.cpp state-16 chain): a targetable
gizmo-row click arms TARGET MODE (sysArmedGiz = the [win+0xb0/b1]+map-mode-1
pair — the port keeps them consistent, the vendor's NOTARGET-null-rowrecord
skew is refused, not reproduced); while armed the map click resolves
through the 0x1b953 kind map (SHIP clip->requestAttack, PLANET/LANE->seam
printf crosshair stays armed, EMPTY->nothing per 0x1b160 test-ah-ret);
ACCEPT drops mode+gizmo selection+pane-to-object-list, KEEPS the ship
selected; REFUSE stays armed (0x1b9ab). The lane-order hover computation was
HOISTED so L3/L6 share one hit test. THE OWNER GATE IS THE CALLER'S
(0x1b9f6 MY-ship), NOT the validator's — pinned. THE REQUEST IS ORDERED,
NOT FIRED: nothing spends [ship+0x62] yet (0x16de8 caller chain untraced —
NEXT tP10-SHIPL6-FIRE). Pins tests/test_attackreq_tp10l6.cpp x3 (accept/
refusals/range both sides), suite 1161/0; test_sysview_t410 wiring pin
updated (the accepted-attack commit is the 2nd legal unpaired sysSelRow
reset). CHANGELOG line added.

LANDED tP10-SHIPCMD-L6-MEASURE 2026-12-26 (D48 L6 THE WEAPON-TARGET TRIGGER
CHAIN, MEASURED END-TO-END; docs/re/_wip_tP10SHIPL6.md F1..F9, save 49.sav
runtime bytes via scripts/tP10SHIPL2_decode.py — restored image corrupted,
tNOTATION-1). D46 TRIGGER RECOVERED, no UNKNOWN fallback needed: the rail
system-row click 0x16076 stores the selected system ([win+0xb0/b1]) and, for
a TARGETABLE gizmo (flags&0x40 CLEAR — _wip_tP10SHIPL2_F2 F4 had this branch
INVERTED, corrected at F1), posts msg 0x51 (0x16147) which the map's arm
0x1b7dd turns into TARGET MODE 1; the map click then runs dispatcher 0x1b91c
mode-1 arm 0x1b953 (kind2 SHIP->action 3, kind1 PLANET->2, kind3 LANE->4)
which POSTS msg 0x322; consumer 0x15baa gates on a rail-selected ship
([win+0xab]==3), writes the REQUEST BLOCK [ship+0x62]=1/+0x63=gizmo row/
+0x66=target/+0x67=sub-action, and the kick 0x49f28 (F5: dispatches on
[ship+0x62]==1 into 0x4a360, result -> [ship+0x84]) answers ACCEPT/-1 or
REFUSE — the map LEAVES mode 1 only on accept (0x1b9ab), so a refused shot
keeps the crosshair armed. THE HEADLINE CORRECTION (F7/F9): the attack order
is NOT the [ship+0x5d]:=3 write the old NEXT row named — 0x15d4a is the
MOVE-TO-TARGET order and its 0x326 consumer SKIPS the write whenever a system
row is selected (0x15e23, [win+0xb0]!=0): firing does NOT retarget movement.
The order-state-3 consumer 0x41bb3 confirms state 3 is movement (re-arms the
march at 0x41c2f..0x41c4e toward [ship+0x5e], clears+announces msg 0x10 on
arrival, and asserts the ship is the current player's, 0x9a6). THE SHIP
VALIDATOR 0x4b8e4 (F7): design range cap, target non-null, BOTH kind-4,
SAME STAR ([ship+0x59]==[target+0x59]), then range maths; the charge gate is
0x4a360's [rowrec+1]!=0 with the SPEND at the edx=1 caller 0x16de8 (F8
call-site census — NOT the turn engine). msg-0x323 has NO arm (falls to the
default — the F3 tree is re-read with correct condition codes). PORT NOT YET
BUILT — the next row is tP10-SHIPCMD-L6-PORT with the full port surface.

LANDED tP10-SHIPCMD-L4+L5 2026-12-26 (D48 L4 THE TWO-CLICK 3-D MOVE ORDER +
L5 THE RIGHT-CLICK CANCEL, MEASURED + PORTED; docs/re/_wip_tP10SHIPL4.md
F1..F12; instrument scripts/tP10SHIPL2_decode.py on save 49.sav + probes
scripts/tP10SHIPL4_probe*.py + scripts/tP10SHIPL4_unproj.cpp). THE TRIGGER
THE LEDGER CALLED UNKNOWN IS MEASURED END-TO-END: BatControlWnd msg-4 click
arm 0x1b0d6 (no clip, mode 2 -> 0x1b103 mode:=3 + 0x1bd80 z-from-row), the
mouse-move arm 0x1b29f drives the pending point [win+0x1d0a/0e/12] (mode 2:
full triple via the hover projection 0x1bb70; mode 3: the Y SLOT ONLY — x/z
freeze at the first click), the SECOND click 0x1b11d posts COSMOSWnd msg
0x326 action 5 with the point block, consumer 0x1638f writes [ship+0x5d]=7
(point order) + [ship+0x5e]=0 + the triple [ship+0x6a/6e/72] via the 0x15d8f
tail + kick 0x49f28, and the turn-engine case-7 arm 0x41c56 (jump table
0x200694 RUNTIME-constructed — the member-linear law member=linear+H applies
to cs: tables too, F8c) re-posts the march while [ship+0x62]==0 with the
0x41ca1 target-request interlock. THE RUBBER BAND IS THE KIND-6 GHOST CLIP:
stamped 0x1d3d8, projected by the 0x1c248 rebuild arm (mode 2/3, no clip
hovered, z != the 987654.375 sentinel 0x1b267), painted by the SHARED clip
painter 0x1a525 with the dropline palette gate 114/144 and the kind-6+mode-3
OVERRIDE to pal 0xf3 (0x1a536..0x1a548); the first-click gate [win+0xbc] is
the per-frame ghost-projected stamp (F8a). L5 ANSWERED STATICALLY (F10): the
msg-5 arm 0x1b89f->0x1b19a does BOTH — over a hovered clip ecx=0 -> 0x1b93d
-> 0x1ca38 DESELECT; over empty with the drag armed, 0x1b20f clears the mode
(cancel); an ISSUED order is never touched. PORT (ui.cpp + campaign.{h,cpp}
+ sysview.h): sysPointMode mirrors [win+0xb7] (0/2/3), the hover/click/
commit/cancel arms, the rubber-band paint (pal 114/144, 0xf3 armed),
issueShipPointOrder + the march leg (LABELLED step rate: one lane-mouth |T|
per turn — the vendor queue-consumer step math is the named residue F8c;
the 0x41ca1 interlock: a lane order clears a pending point order), the
fieldUnproject/fieldHoverPoint/sysPointHeightWorldYw inverse-affine trio
(F12 CORRECTION: the hover intersects the FIELD PLANE Yw=0.125*zoom, NOT
the camera's own plane — the naive reading failed its 1-px round-trip, the
field-plane reading passes 18576/18576 samples x 4 zooms x 3 yaws,
scripts/tP10SHIPL4_unproj.cpp). The order is TRANSIENT across saves (no
kSaveVersion bump, the F2 lesson; pinned by a REAL serialize round-trip).
Pins tests/test_pointorder_tp10l4.cpp x5 (issue trio, refusals incl. the
0x41c56 owner gate + 0x41c78 kind gate, march-and-arrive with the lane
interlock, transient save round-trip); suite 1158/0. Ledger rows L4+L5
CLOSED AT MEASUREMENT in docs/OPEN-QUESTIONS.md; L6 (weapon-target TRIGGER)
is the next D48 leg — its resolver 0x15d36 is already banked at F5b.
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
