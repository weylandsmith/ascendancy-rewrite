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
updated: 2026-12-25T05:35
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
NEXT tP10-SYSROW-DCLICK-B — PORT THE STATUS-SCREEN ROW PRESS (the witness
landed tP10-SYSROW-WITNESS 2026-12-25: D46's withhold on the TRANSITION is
LIFTED; the full flow is now TRIGGER->PREDICATE->RESOLVER witnessed end to
end, so the port is unblocked and this is the last playability row between
the build and "fully playable" per the 2026-12-24 user directive).
FLOW TO PORT (vendor, all legs witnessed — docs/re/_wip_tP10SYSROW.md
F13/F15/F16/F18 + ledger OQ-P10-SYSROW clauses (6)/(7); DO NOT RE-DERIVE):
  TRIGGER   STATPLANLST (TYPE 10 child of STATUSWND) row press. The list
            handler fn 0x33320 gates on the HOVER row [list+0x8cd]>>16 != -1
            (0x33340) — a click with no preceding motion event fails the gate
            (measured: xsend click alone does nothing; warp+click works).
            Handler posts msg 0x1c01 + row index to STATUSWND.
  PREDICATE STATUSWND handler fn 0x51834 arm 0x51a67; the branch at 0x51a78
            tests mouse X [DS 0x484ec] > 150: >150 = PLANET branch (sets DAT
            0x43508 = row's planet record, posts {code 1, id 0x11} via fn
            0x56ad4, ret site 0x51a9f); <=150 = STAR branch (DAT 0x43504 =
            star record, posts {code 1, id 0x10}, ret site 0x51ad6). NOT a
            click count — no timer on the path (clause (5)).
  RESOLVER  the code-1 FIFO arm is fn 0x56e10 = THE SCREEN CHANGE: early-out
            if already on that screen ([mgr+0x4228]), leave-handler, screen-
            stack push, STORE [mgr+0x4228] = id (0x56f66), enter-handler
            fn 0x5a294 template switch (id 17 = PLANETALLOC family loads NO
            template — per-state visibility shows it; id 16 = 16battle.tmp
            family, which IS the star-system view in campaign play — t332's
            "battle map" label was a naming error, F18.3).
  WITNESSED planet: press (300,105/150/200) -> 0x56ad4 ebx=0x11 ret0 0x51a9f
            -> drain fn 0x55df1 (ret0 0x55ea8) -> 0x56e10 edx=0x11 -> save
            axis 10->17, screen = planet allocation ("Oslo II Prosperity: 6
            per day", run dbg-tP10SYSROWW2-20261225-094157/29_C0_after.png).
            star: press (100,105/150) -> ebx=0x10 ret0 0x51ad6, DAT 0x43504
            changed -> 0x56e10 edx=0x10 -> axis 10->16, screen = star-system
            view (run dbg-tP10SYSROWW4-20261225-101636/12_C0_after.png).
            control: STATUS rail (553,145) -> edx=0xa, axis 1->10.
PORT SHAPE (rewrite/src): on the status-list row press, resolve the hovered
row, pick planet-vs-star by the same x>150 split the port already draws the
list with, set the selected planet/star, and push the corresponding screen
(planet allocation / system view) with the vendor's leave/enter semantics
(already modelled for other screens — reuse the existing screen-stack path;
Escape from screen 17 already returns, tP10-PLANET-ESCAPE landed). Add pins
for BOTH branches (x>150 and x<=150) and for the hover-gate (a press with no
row hovered must do nothing). CHANGELOG line required (player terms:
"clicking a planet row on the status screen opens that planet; clicking the
star opens its system"). Cite flow-map row STATPLANLST-row-press in the
commit body; task: tP10-SYSROW-DCLICK-B.
ORDERING RATIONALE: the RE half closed this session with a live two-branch
witness; the port is now the only thing between the build and the
playtest-10 complaint ("unable to double-click other planets in the system
and view them") being fixed. Everything else in the queue is cosmetic or
capture-only.

## QUEUE (flat — one row per task; superseded rows DELETED, git history is
## the archive.) ORDER = playability-first per the 2026-12-24 user directive
## ("fully playable by tomorrow"); cosmetics last.
- tP10-SYSVIEW-remnant (2026-12-24 ruling) residue after (d): sun-disc SIZE
  seam S2b stays open (port 12-px glow vs measured 195x50 bbox,
  _wip_tSYSSCR2 F8 — the texture-fit history is REFUTED, _wip_tSYSSCR3 F5).
- tP10-SHIPORDER REMNANTS (do NOT re-do the select/order port, LANDED
  2026-12-24): lane-transit ships draw NOWHERE (item (f); W4(a) residue =
  the arrival-seed lane-endpoint triple's FRAME — resolve via each star's
  name+0x10 sub-struct, NOT the ds:0x16147 flat walk which gave count 641
  != 58); a ship that just left orbit sits at the seed near the star, not
  hugging the planet it left (rides W4(a)); ISSUE-leg seam F5.2 (vendor
  binds the order destination to a same-view clip; port binds the map-star
  click — a live witness of the vendor click-pair is REFUTED-BY-CAPTURE
  t306/t322, so this seam closes only by user playtest acceptance or a new
  capture).
- tP10-FONTS: "fonts are too small" — compare port font metrics vs vendor
  .fnt (OQ-017 codec already closed; this is a scale/selection bug).
- tPUSH10 (USER-REQUESTED 2026-12-25, verbatim: "queue up a push to github
  after tP10-FONTS") — PUBLIC PUSH immediately after tP10-FONTS lands, before
  every row below it. Procedure = the proven tPUSH9 one (LANDED tPUSH9 block
  + docs/re/_wip_tPUSH6.md P4): (1) TOKEN PROBE FIRST — curl with
  Authorization Bearer ~/.config/gh-pub-token against api.github.com/
  rate_limit; 401 = DEAD, then SKIP the push, file USER ACTION REQUIRED in
  the LANDED block (mint fine-grained PAT, contents:write, replace the file
  mode 600) and continue to the next queue row. (2) gate green on local main.
  (3) CHANGELOG.md completeness: every rewrite/src commit since the tPUSH9
  tip 88640e2b gets a player-facing line (ship select+move orders, planet-
  popup Escape, ship naming dialog, component rail, status-row screen open,
  fonts). (4) export GITHUB_USER=weylandsmith bash scripts/publish_public.sh
  /tmp/pubpush-tpush10; verify 0 vendor paths in ls-files, uniform Weyland
  Smith identity. (5) verify FAST-FORWARD vs the LIVE lease sha before
  building; Release build + run_tests 0 failed IN the export. (6) push with
  the lease read LIVE at push time (git ls-remote), throwaway GIT_ASKPASS
  helper mode 700 (Username->weylandsmith, Password->token file, delete
  after), --force-with-lease=refs/heads/main:"$LEASE" against
  https://github.com/weylandsmith/ascendancy-rewrite.git
  refs/heads/main:refs/heads/main. NEVER push on a failed lease read. (7)
  FRESH-CLONE verify (tip sha, vendor-free, build, tests) + LANDED block +
  ruling-page READY note naming what to playtest.
- tP10-SYSVIEW(b) DEFERRED (cosmetic, was NEXT): a planet still occludes a
  connecting line that is in front of it; full spec lives in git history at
  the reprioritization commit (renderer 0x1a4f8 single sorted list,
  line+sprite per entry; port paints lanes as a separate first pass).
- tQ11-YAWRATE (DEFERRED — capture-only, not playability; UNBLOCKED by
  tQ11-YAWTRIG, recipe in docs/re/_wip_tQ11YAWTRIG.md F8): enter galaxy view
  on the dbg rig so the bat group is ACTIVE (msg-0xe activation broadcast
  0x5548c fires at group open), ONE press inside (479,403)-(493,433) arms
  win+0x4f2f bit0 (TOGGLE — second press disarms), then bank win+0x4e46 per
  pump pass at rotator 0x1ca00 for the rate. scripts/tQ11NEB4_rig.py is the
  instrument.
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

LANDED tP10-SYSROW-WITNESS 2026-12-25 (THE STATUS-SCREEN ROW PRESS IS
WITNESSED LIVE ON BOTH BRANCHES — PRESS -> ENQUEUE -> DRAIN -> SCREEN CHANGE,
PLANET ROW OPENS SCREEN 17, STAR ROW OPENS SCREEN 16 = THE SYSTEM VIEW; RE
ONLY, NO CODE SHIPPED).
Law doc docs/re/_wip_tP10SYSROW.md F16-F18; ledger OQ-P10-SYSROW clause (7).
Rig scripts/tP10SYSROWW_session.py (cold-leg protocol: fire-detect -> BREAK
-> read stopped -> BPDEL -> RUN -> re-arm; --star-only mode). Runs
work/r1/dbg-tP10SYSROWW2-20261225-094157 (planet), -W4-20261225-101636 (star
screen), -W5-20261225-102615 (star enqueue).
PROVED: (1) L1 enqueue — STATPLANLST row press fires fn 0x56ad4 with
ebx=0x11/edx=1/ecx=1 ret0=0x51a9f (planet, mouse x=300) and ebx=0x10
ret0=0x51ad6 (star, x=100, DAT 0x43504 star record mutated); the x>150 split
at 0x51a78 is the planet/star selector, confirmed live. (2) L2 screen change —
fn 0x56e10 fires edx=0x11 / edx=0x10 with [mgr+0x4228]=10 before the store and
ret0=0x55ea8 INSIDE the fn 0x55df1 drain body (the F12 "who pumps the FIFO"
static question is MOOT — the drainer runs at play time); save axis moves
10->17 (planet allocation screen, vision-verified screenshot) and 10->16
(star-system view: grid floor, star orbs with lanes, "Oslo" header + spectral
key, planet list — vision-verified). (3) SCREEN-16 NAMING CLOSED: the
windows.txt state-16 BatControlWnd/BatModeWnd family (16battle.tmp) DOUBLES
as the star-system view in campaign play; t332's "battle map" label was a
naming error; the W/S/Z/I+Auto/Pass/Repeat chrome is inert-until-combat on
the same family. (4) CONTROL: STATUS rail button (553,145) fires fn 0x56e10
edx=0xa axis 1->10 — same function, known-good screen, rig calibrated.
RIG LAWS LEARNED (F18.5): argparse flags must be plumbed to the session
OBJECT (run 3 ran the wrong phase — caught by log, killed); the STATUS rail
is x>150 so it can never exercise the star branch; the list hover gate
(fn 0x33320 @0x33340, [list+0x8cd]>>16 != -1) fails a click with no motion
event — warp then click; hot-leg resume_and_rearm banks RUNNING-guest garbage
(eip 0x20eea4) — cold-leg only.
NEXT: tP10-SYSROW-DCLICK-B (the port; D46 withhold lifted).

LANDED tP10-SYSROW-CONSUMER 2026-12-25 (THE SCREEN-CHANGE MECHANISM IS FOUND
STATICALLY — THE CONSUMER THE LAST SIX ITERATIONS CALLED UNMEASURED IS THE
WINDOW MANAGER'S SCREEN CHANGER, AND THE MSG IDS ARE SCREEN IDS; RE ONLY, NO
CODE SHIPPED).
Law doc docs/re/_wip_tP10SYSROW.md F13/F15 (F10/F11 SUPERSEDED — read F13/F15);
ledger OQ-P10-SYSROW clause (6) rewritten. Instruments
scripts/tP10SYSROW3_slots.py + tP10SYSROW3_route.py (whole-code-span capstone
sweeps + route-table reads over save-runtime bytes).
MEASURED: (1) fn 0x56e10 read WHOLE (0x56e10..0x5701f) is the SCREEN CHANGE,
not a dispatcher — the screen-change store is 0x56f66 `mov word [mgr+0x4228],
di`; boot calls it with edx=0 at 0x21733 = "show screen 0" (windows.txt state-0
top-levels = INTRO/FRESHGAME/RESUME/LOAD/SAVE/EXITTODOS). (2) The enter handler
fn 0x5a294 is a screen-id -> .tmp-template switch (table 0x219694, loader
0x1fe20/0x1f95c): 1->1starmap, 3->3cfgnew, 7->7racesel, 8->8shipdes,
9->9ENDGAME, 12->12start, 13->13negot, 16->16battle, 20->20res; 2/4/10/14/15/18
share 10status.tmp; 5/6/11/17/19 have NO ARM. (3) So the row press's msg 0x11 =
SCREEN 17 (PLANETALLOC family) and 0x10 = SCREEN 16 (BatControlWnd family);
id 17's missing registration is the ANSWER (a no-template screen switch), not a
gap. (4) Independent cross-check: of the 44 call sites of the enqueue fn
0x56ad4, the ones posting 0x11 write DAT 0x43508 (planet record) first
(0x1b5f2, 0x1bab9) and the one posting 0x10 writes DAT 0x43504 (star record)
first (0x28ed8) — same pairing as the STATUSWND arm, from code that path never
touches.
STILL OPEN (why the row does NOT close): L1 (the FIFO is actually drained on a
row press — fn 0x55df1's pump is off-image) and L2 ([mgr+0x4228] becomes
0x10/0x17 at play time) are static-only, and D46 forbids porting a RESOLVER on
static evidence. One-leg witness specified in NEXT ACTION.
LESSON WORTH KEEPING (banked in docs/re/dosbox-debugger.md): an immediate in a
disassembly is EITHER a data address (DS-relative, +H to index the save) OR a
code pointer (P0-relative, NO +H) — annotating every immediate the first way
silently shifts handler addresses by 0x88 and can turn a solved problem into a
"seam". Check which one an immediate is before believing the annotation.

LANDED tP10-SYSROW-DCLICK-A 2026-12-25 (THE SYSTEM-VIEW PLANET ROW'S REAL
OWNER AND ITS PRESS HANDLER ARE MEASURED — THE SURFACE WE WERE LOOKING AT WAS
THE WRONG WINDOW FOR SIX ITERATIONS; RE ONLY, NO CODE SHIPPED).
Law doc docs/re/_wip_tP10SYSROW.md F0-F12; instruments scripts/tP10SYSROW2_lin.py
(bounded linear disasm of save-runtime code bytes), tP10SYSROW2_xref.py,
tP10SYSROW2_dispx.py. MEASURED (save 49.sav runtime bytes, H=0x88 P0=0x1bf450):
(1) THE SURFACE IS STATPLANLST, NOT BatListWnd. windows.txt:1034 gives
STATPLANLST TYPE 10 PARENT STATUSWND STATE `1 10` rect 7,46-632,472; the
BatControlWnd/BatListWnd/BatModeWnd family is STATE `1 16` (the battle map,
never active in campaign play per t332 clause (2)) — so every earlier
"planet-row" conclusion built on BatControlWnd fn 0x156d4 was about the battle
map. The F2/F3 chain in the wip doc is kept as battle-map documentation.
(2) WINDOW-RECORD CLASS LAW: [rec+0xa7] IS the class-table pointer, readable
straight from the save (no bias). Measured on six records (magic 0x12345678 at
rec+0, slot id at rec+0x41): STATUSWND 0xfd9fbc slot 54 -> table 0x247fc0 (msg
fn 0x51834); STATPLANLST 0xfda074 slot 55 / STATSHIPLST slot 96 / PLANLIST slot
82 / BatListWnd slot 62 -> ALL table 0x247c70 (msg fn 0x32664); BatControlWnd
slot 61 -> 0x247850 (msg fn 0x156d4). Installed by `mov dword [reg+0xa7],imm32`
at ctor time (59 sites; 0x324e0/0x32513 -> 0x247c70). CORRECTS t339 clause (3)
for this corpus: window records ARE resident in playcap saves.
(3) POST ABI CORRECTION THAT REOPENS A REFUTED ROUTE: fn 0x56ca4 takes the
MESSAGE ID IN EBX (0x56ca8 mov edi,ebx), the param in ECX, and EDX is only the
target slot id. REFUTED-ROUTES t321 clause (2)'s "no msg-0x50 sender exists —
whole-image `mov edx,0x50` census" therefore censused the wrong register and is
NOT a negative about posts. Correct-register census: 9 sites, of which
0x16147/0x161b8/0x51a9a/0x51ad1/0x5200f are window posts.
(4) TRIGGER -> PREDICATE CLOSED: STATPLANLST row press -> fn 0x32664 in-rect
test 0x32730..0x3274e -> fn 0x33320 posts msg 0x1c01 + hover row to slot
[w+0x63]=54 -> STATUSWND fn 0x51834 dispatches 0x1c01 to arm 0x51a67 (msg 4/0xc
fall through to fn 0x336b4) -> child bound BY NAME via fn 0x56d1c("STATPLANLST",
string at member 0x244abe, assert 0x1cb) -> rowrec = fn 0x32fa4(list,row) ->
PREDICATE `cmp dword [DS 0x484ec],0x96` at 0x51a78 -> TAKEN: DAT 0x43508=rowrec
+ post msg 0x11 (0x51a8e/0x51a9a); NOT TAKEN: DAT 0x43504 = star table DS
0x13bc5 + (rowrec[+0xa]>>16)*96 + post msg 0x10 (0x51ac9/0x51ad1); tail 0x51ad6
mirrors [STATPLANLST+0x8cd] into [STATUSWND+0xaf]. DAT_43504 thus HAS a
campaign-reachable writer (0x51ac9) the whole t306..t322 hunt never credited —
its writer set is now 0x28ec2/0x28ef6/0x36b01/0x51ac9/0x52003/0x55c52/0x55d35.
(5) "DOUBLE-CLICK" IS NOT A CLICK COUNT: no tick/timer compare exists in fn
0x32664, fn 0x33320, fn 0x51834 or arm 0x51a67; the two outcomes come from the
0x51a78 split. [DS 0x484ec] reads (320,240) = the resolution constant in 20/20
playcap saves, so its identity as a live cursor position is UNVERIFIED — do not
port "mouse X > 150" as measured fact.
(6) THE ONE HOP STILL UNKNOWN (D46: TRIGGER: UNKNOWN, row stays OPEN): fn 0x56ad4
enqueues {code 1, msg id, param} into the 32-deep FIFO at [mgr+0x422c]; fn
0x55df1 drains it through the 9-arm code table at guest 0x215220 (code 1 ->
0x55e8e -> fn 0x56e10, route table [mgr+id*142+0x3064], handler slot +0x30f0);
boot registration (fn 0x2157a..0x216ba; fn 0x57464 has EXACTLY 16 callers, fn
0x57484 exactly 1) installs 0x5a20c at slot +0x30ec for ids {1,2,3,4,7,8,9,0xa,
0xc,0xd,0xe,0xf,0x10,0x12,0x14} and 0x26670 at +0x30f0 for id 1 ONLY — msg 0x11
is registered nowhere and 0x10 only in the slot the code-1 dispatcher does not
read. Static search is exhausted: zero address-taken references to fn
0x55df1/0x56e10/0x56fdb/0x56ad4/0x56ca4 anywhere in the save blob or below
CODE_LO (checked under BOTH pointer biases after catching an off-by-H error),
and the FIFO reads empty in quiescent saves 49..60 while mgr+0x4226 = 0x12 in
55..60. NEXT ROW tP10-SYSROW-CONSUMER is a dbg-rig live capture of that hop.
LEDGER: OQ-P10-SYSROW opened (OPEN — strict-close respected, the transition is
unmeasured). Gate green; no rewrite/src change this iteration.

LANDED tP10-SHIPBUILDER-REST 2026-12-25 (THE SHIP-DESIGN COMPONENT RAIL IS
NOW THE VENDOR'S FRAMED NAVY PANEL — GIZLIST window-class background + frame
ported; law doc docs/re/_wip_tP10SHIPBGR.md F1-F7).
MEASURED (work/ascend_restored.bin + work/screens/t253/design2_defenses_game.
png vs extracted/ascend01/data/game.pal): the vendor GIZLIST rail rect
(windows.txt X0=485 Y0=86 X1=632 Y1=471) is 76.6% palette 0xf2 (12,32,49)
interior with ZERO 0x96 px; perimeter 100% pal 0x31 (36,56,60) (second-window
cross-check: map RACES window 474,286-632,316 perimeter 364/370 px same teal).
STATIC (PRESENTATION role): TYPE-10 list-window paint prologue 0x32950 fills
the whole window rect with [win+0xc5] (=0xf2 for GIZLIST) at 0x32967, then the
frame primitives 0x5bf71 border [win+0xc4] at 0x32983..; the port painted the
tmp-chrome blit + row loop but NEVER the window-class background/frame, so the
app backdrop (16,16,24) showed through (the reported defect).
PORTED: ui.cpp kScreenDesign paints kGizListRect 485,86-632,471 fill
kGizListBgPal=0xf2 then 1-px frame kGizListBorderPal=0x31 BEFORE chrome rows
(ui/shipdesign.h constants); pins rewrite/tests/test_shipbgr_tp10shipbgr.cpp,
MUTATION-CAUGHT 2/2 (bg 0xf2->0x96 caught; rect inset caught), suite 1134/0.
LIVE WITNESS PASS (scripts/tP10SHIPBGR_fleetshot.sh + tP10SHIPBGR_census.py,
seed 5, /tmp/pbo/02-design.png): interior pal-0xf2 56064/56064 = 100%,
perimeter pal-0x31 1064/1064 = 100% (port list empty at turn 0 so interior is
all background; vendor 76.6% is the row-art-occupied case). Design screen
reached by the FLEET-ROW route: rail FLEET -> RIGHT-press row 0 (TRIGGER
0x51f5d, port FleetRightPress::OpenDesign) — log "ui ship-design open (fleet
row msg-5 right press (0x51f5d))".
COLLATERAL FIX (witness-hook defect, main.cpp ~1027): the Begin-New-Game
campaign rebuild re-applied ONLY setDbgRes, silently dropping
--dbg-fleet-home/--dbg-pending-build (measured: fleet screen "No ships in
transit" with the hook ON). The rebuild site now calls applyDbgHooks(). This
unblocks the fleet-row witness route for every future fresh-game run.
DRIVER TRAPS (for witness authors, also in the law doc): (1) the t631
research-route driver wedges since 583ccdc9 (Escape on the planet screen
closes only popups now) — use the fleet right-press route; (2) a concurrent
pkill -x ascendancy kills a running witness app mid-run ("window died before
release" in xsend.log) — one witness at a time.

LANDED tP10-SHIPNAME 2026-12-24 (THE SHIP DESIGNER NOW ASKS YOU TO NAME THE
SHIP ON EXIT — full vendor chain measured + ported; law doc
docs/re/_wip_tP10SHIPNAME.md F1-F7 + PORT LANDED section).
MEASURED (work/ascend_restored.bin, scripts/tP10SHIPNAME_*.py): TRIGGER =
PLANETALLOC msg-1 tail 0x3ab55 gated on the ship-arm cell WORD[w+0xb0] !=
0xffff (armed by the planet row-pick/tile-arm 0x3b36f/0x3b4c9 which then send
msg 0x34 -> handler 0x3b80d opens SHIPDESSCREEN; the fleet-row msg-5 route
0x51f5d opens WITHOUT arming, so that route never asks — the assignment's
"exit button msg id" phrasing is REFUTED: the stager 0x3c978 has exactly ONE
caller 0x3ab63, inside the PLANETALLOC msg-1 handler). PREDICATE =
[SHIPDESSCREEN+0xab] != 0 (design bound; unbound -> suppressed 0x3c9c0 AND
the armed order cancelled 0x3c9ce..0x3c9fc — "with components placed" is NOT
the gate). RESOLVER = modal 0x55748 (title getter 34 "Name Your Ship"
0x3c9a1; buffer = design record +0x34 bound IN PLACE via 0x33c34, prefilled;
maxlen ecx=0x14; ONE OK button getter 30 msg-0 0x5596d, NO cancel; Escape
returns the same OK value per tEVQESCAPE EP-6; geometry 0x557c2..0x558ac;
ONE-SHOT 0x3ca6d/0x3aba0). The "Rename Your Ship?" title (getter 35) needs
[+0xc9]==-1; both UI-reachable binders pass 0 (0x3b8a3/0x51f75) — binder
0x4d99c UNTRACED, rename leg NOT ported (named seam N2). PORT: ui/shipdesign.h
law block + measured geometry helpers; campaign pendingDesignNamed/
pendingDesignName on the queue pair + setPendingDesignName/
setOrbiterDesignName + hull-change clears the name (0x49838 unconditional
re-copy, ships.md S18 4141/4141) + the completion hand-off carries it (named
residue S16 closed); camsave v4 (the two fields join writePlanet/readPlanet/
equality); ui.cpp arm on the planet routes ONLY, ask captured at design-screen
exit, fires on the planet-screen reopen frame, modal input leg (the port's
FIRST SDL_TEXTINPUT; the time pump suspends while up — nested pump
0x541a8/0x5526c), paint at the measured rects. Named seams N1 (widget
keystroke filter — port default printable ASCII cap 20) and N3 (widget-class
0xab chrome paint) stand. TESTS: tests/test_shipname_tp10shipname.cpp 7 pins
(geometry arithmetic, predicate table, keystroke cap, hull-clears-name,
completion hand-off, save round-trip v4, wiring source-scan incl.
fleet-route-no-arm); suite 1131/0 (was 1124). FOLLOW-UP CANDIDATE: the port
has NO rename path for FINISHED ships — the vendor's rename binder 0x4d99c is
untraced (N2); do NOT invent one (D46).

LANDED tP10-PLANET-ESCAPE 2026-12-24 (ESCAPE ON THE PLANET SCREEN NOW CLOSES
ONLY THE PROJECT LIST OR THE SQUARE POPUP — IT NEVER LEAVES THE SCREEN)
Vendor law FULLY CITED (docs/re/_wip_tP10PLANETESC.md F1..F11): the hotkey ESC
arm 0x54e96 gates state 17 OUT of the pop (cmp [core+0x4226]>>16, 0x11 / mov
eax,-1 / jmp epilogue — raw differs from the pop leg's xor eax,eax epilogue),
so ESC is broadcast to the state's windows as msg 3 and PLANETALLOC's key tree
0x3aea0 (dispatches the SAVED scan code [ebp-0x1c]) arm scan==1 (0x3ad05)
hides PLANLIST first (msg 2 targeted post, 0x3ad0e), else PLSQUARE (0x3ad32,
the OK-button teardown), else queues msg 3 with the scan code ZEROED (0x3ad4c)
whose runner arm 0x55fcb has NO pop call — idle planet screen: ESC does
NOTHING. The keyboard has NO exit from state 17 (no set-state call in handler
0x3aa0a..0x3c200; exits are mouse-only). The _wip_t410 "Esc 17->16" claim was
the PORT's default, not the vendor (F9). CORRECTION TRAIL kept in the doc: an
intermediate draft read the ESC arm's mov eax,ecx as the scan code and called
the tree dead — refuted by the handler head (ecx := PLANLIST record at
0x3aa36; the key tree reads [ebp-0x1c]) and by DS:0x36 being assert-string
bytes in 662/662 banked saves (scripts/tP10PLANETESC_leg1.py).
PORT: doEscape gains three state-17 arms in the measured precedence (close
project list / dismiss square popup+content / inert print), NO stack.escape
and NO screen assignment inside them; the corner "Exit <ESC>" click inherits
the same law through doEscape. Pins rewrite/tests/test_planetescape_tp10.cpp
x4 (arm order list-before-popup pinned to 0x3ad0c; no-stack/no-screen/
no-quit inside arms; generic chain still pops for other states), suite
1124/0. LIVE WITNESS scripts/tP10PLANETESC_witness.sh VERDICT PASS 4/4
(seed 5: list open -> ESC closes list; popup open -> ESC closes popup; idle
-> inert; ZERO ui-screen transitions across all three presses; after-esc
screenshots byte-identical in size to the planet-view baseline).
Ledger: P10-PLANET-ESCAPE row CLOSED in docs/OPEN-QUESTIONS.md. NOTE for the
next sessions: doEscape planet arms must NOT introduce a literal
`if (projectOpen) {` inside doEscape — the popup-frame pin
test_popupframe_t631.cpp anchors find("if (projectOpen) {") on the PAINT
block and a shadow copy breaks it (measured this iteration, fixed by making
the arms `screen == kScreenPlanet && projectOpen` chain legs).

LANDED tP10-SHIPORDER 2026-12-24 (SYSTEM-VIEW SHIPS ARE SELECTABLE AND TAKE
MOVE ORDERS; THE VENDOR SELECT->ORDER CHAIN IS READ OFF THE PAYLOAD AND THE
D46 ROLE GAP IS CLOSED HONESTLY). THE VENDOR LAW (docs/re/_wip_tP10SHIPORDER.md
F1..F6, all static from work/ascend_payload.bin): TRIGGER msg-4 click router
0x1b070 -> dispatcher 0x1b91c (entered when [win+0xaf] != 0); PREDICATE
0x1b9f6..0x1ba39 (clicked clip kind==2 SHIP, mode [win+0xb7]==0, owner gate,
MOVES gate); RESOLVER 0x1ba08 [win+0xb7]:=2 (SELECTED) + [win+0xb3]:=clip;
ONE selected object (0x1bdb4 clears on kind-1/3, 0x1b93d -> deselect 0x1ca38
on empty-space click); highlight 0x1d662 is KIND-AGNOSTIC (marks any clip
whose record is the selected object). THE ORDER ISSUE HAS TWO VENDOR ARMS,
neither a plain ship->planet click pair: kind-1 mode-0 same-clip publish
0x1baa7 ([0x43508]:=[clip+1], command 0x11 -> executor 0x3ca60
[ship+0x58]:=2/[ship+0x59]:=target), and the mode-1 msg-0x322 relay
(0x1b96a..0x1b99e -> COSMOSWnd 0x162ac action-3 arm [ship+0x5d]:=0) whose ARM
MSG 0x51 is UNREACHABLE-BY-CAPTURE (REFUTED-ROUTES t321(2)/t322 binding — the
batcon buttons that post it are unreachable; windows.txt SENDMESSAGE census
has no 77..81). PORT (D46-honest): sysSelShip state (the [win+0xaf] analog) +
sysShipHit/sysShipSelectable (sysview.h/.cpp, nearest-sprite hit within
kSysHoverFallbackRadius, hit set = admitted set like clip rebuild 0x1d6bb) +
the S5 white hollow-rect marker on the selected sprite (painted after the
dropline, before the body) + row/dot/ship mutual exclusion + empty-space
deselect; the ISSUE fires the ALREADY-CITED S11 issuer (0x41adf..0x41b60,
Campaign::issueShipOrder) on a strategic-map star click while a ship is
selected — LABELLED PORT CHOICE F5.2 (the vendor binds the destination to a
same-view clip; no live witness of the vendor click-pair exists, so the seam
stays named, not closed). Row-click on a SHIP row now sets sysSelShip too
(systemRowList carries shipFleetIndex). PINS
tests/test_shipselect_tp10shiporder.cpp (owner gate, orbit/in-transit kind
gates, nearest-within-radius + tie-break, mutual-exclusion wiring),
MUTATION-CAUGHT 4/4 (drop owner gate 4 fail / drop kind gates 7 fail /
unbounded radius 3 fail / farthest-wins 9 fail), suite 1120/0, gate green.
Pinned-string incident: a comment insertion between sysSelRow and sysSelDot
overflowed test_sysview_t410's 1600-char grep window — comments in that
click-chain block must stay terse (t410 pins grep windows, not semantics).

LANDED tP10-LANE-FRAME 2026-12-24 (THE SYSTEM-VIEW HEIGHT AXIS IS THE
TRIPLE'S y; THE STAR FIELD MOVES FROM THE CYLINDER TO THE MEASURED SHELL
SPHERE; THE PLAYTEST-10 'SUN ART OVER RED LINK ART' FAULT IS A PORT DATA
ARTIFACT, FIXED AT THE DATA LAYER — CLOSED AT MEASUREMENT). USER RULING
playtest-10 system items (a)+(c) (sun overlaid by red link art; a lane drawn
mid-system on the axes above the sun). MEASURED (docs/re/_wip_tP10LANEFRAME.md
F1-F5, scripts/tP10LANE_stubframe.py on t338 56.sav): (F1) the system-view
HEIGHT AXIS is the triple's y — the 58/58 lane stubs' plane fraction under
the y-height reading is min 0.322 median 0.909 (NEVER near the sun axis),
and the probe5/F15 solved streaks 0.871/0.952 match the Icarus lanes' hf_y
(1.000/0.947) but have NO candidate under hf_z (max 0.835); consistent with
planet rec y==0-on-plane (tQ11-PLANETPOS) and ship y-as-Yw depth-exact 3/3
(tQ11-SHIPARM-1) — seam G2's AXIS half closes (the SCALE half stays open).
(F2) THE VENDOR STAR TRIPLE LIES EXACTLY ON THE SHELL SPHERE: |v| == shell
radius 50/50 stars of 56.sav, max deviation 4.87e-05 — while the port placed
xy at full shell radius with an INDEPENDENT uniform z (the t399 cylinder), so
9.49% of cylinder-law lanes have plane fraction < the vendor's measured 0.322
floor and 3.09% < 0.11 (stub within ~1 cell of the sun column -> the drawn
dropline crosses the sun: the exact t728 screenshot fault, pal114 px x227
y207..215 under the disc, measured from the PNG). (F3 PREDICATE, disasm
0x1c4f2/0x1c79c + ds:0x49e MEASURED 0.5 in 56.sav): the vendor draws NO
dropline when the stub is beyond R/2 = win+0x4f2a*0.5 = 2223.37 units = 13.9
cells — INERT in the port at kLaneStubCells=13 (2080 units), documented, not
ported. PORT: mapgen.cpp star placement = r*unit-vector (z keeps the SAME
splitmix64 draw per seed, xy radius = sqrt(r^2-z^2); rng_ stream untouched,
gate 3l byte-identity intact); pins updated to the 3D-radius shell law
(test_mapgen shell + density-ladder classification, cam3d_t399 |z| bound);
control_end_to_end_flood_wins_t291 re-swept under the new topology (seed 1 V
60->23 below the bar; pin moved to seed 7 V=60; sweep
rewrite/tests/probe_t291seed_tP10.cpp). SUITE 1115/0, gate GATE_EXIT=0,
ledger audit OK. LIVE WITNESS scripts/tP10LANE_witness.sh (seed 5): sun stalk
x236 rows 252..322 (the vendor's own stalk law x236 y248..322) with ZERO row
overlap with the disc rows 141..241; lane droplines off-axis at x181/x266.
HONEST LIMITS: (i) EXISTING saves keep their cylinder star triples (camsave
stores st.z) — the playtester's day-1254 save keeps its fault until a new
game; (ii) the fix is STATISTICAL (sphere-law residual 5.2% lanes below the
vendor floor 0.322 vs vendor 0/58 sampled — the vendor sample is one map, the
residual class cannot be excluded from the vendor law by n=58); (iii) the sun
disc's own size stays seam S2b (port 12-px glow vs measured 195x50 bbox,
_wip_tSYSSCR2 F8) — the small disc is WHY a crossing line reads as
'superimposed'; (iv) ruling item (a) is closed for the red-link overlay, the
glow-texture half stays S2b.

LANDED tP10-LOAD 2026-12-24 (LOADING A SAVE NOW ENTERS THE GAME AT THE
SAVED DAY; COLD RESUME RESTORES THE NEWEST SAVE; THE DAY-0/NO-SPECIES
SYMPTOM IS THE FRESH-BOOT PATH LEAKING THROUGH — CLOSED AT MEASUREMENT,
PORT-SIDE). USER RULING playtest-10 General-2 (docs/DECISIONS.md:1703):
"When I load a save, it should go to the galaxy screen. In this build, it
drops back to the title screen, and I can't actually access the saved game.
When I click return to current game ... it returns to a different game
that's at day 0 ... no species selected". ROOT CAUSES (source-level,
@0ddc70ae, docs/re/_wip_tP10LOAD.md F1-F2): (1) the title Load screen's
accepted pick was COMPUTED AND DISCARDED — title.cpp called runLoadScreen,
took the pick index, and fell through back to the title loop; nothing read
the slot. (2) cold RESUME always booted a FRESH scenario — main.cpp's title
loop entered the Campaign constructor unconditionally, so "Return to
Current Game" with a save on disk made a new day-0 game (playerSpecies -1
= the human default = the "no species selected" symptom). FIX (port-side;
no vendor-behaviour claim needed — the affordance already existed, D46
clean): title Load pick, mid-game Alt-L pick, and cold-title RESUME all
route through loadCampaignSaveWithTablesFor (the existing pinned
writer/reader machinery from tSHIPYARD-5-SAVE/tP9-SAVETITLE — dip set
rebuilt per load via deserializeCampaign, tree/items/gizmos cached per
dataRoot); main.cpp loop restores BEFORE the campaign entry and skips the
title on a pending mid-game load; runLoadScreen gained a loadDir validator
that refuses non-CSAV slots BY NAME at the pick (loadPickAccepts stays the
pure law; nothing loads on refuse). newestLoadableSave (menulaw) picks the
newest CSAV magic-valid .sav for cold RESUME. E2E WITNESS
scripts/tP10LOAD_witness.sh PASS (xvfb+xsend real binary): save at turn 1
-> Esc to title -> LOAD row click -> "load restore ... turn 1" enters the
campaign at the SAVED turn; cold restart + RESUME -> "ui title resume
restore" enters the saved game (not day 0). PINS test_loadentry_tp10load.cpp
(4 pins: save->load campaignStateEqual round-trip + turn/species/seed;
newest-loadable pick law incl. foreign/garbage refusal; title Load-branch
shape routes the pick to restore not back-to-title; main.cpp restore-before
-entry shape) — suite 1115/0, gate green. Pins updated for the arg-list
growth (tWIN1 tail, tP9SAVETITLE arg, tESC1 two-setter law, tPF1d
quit-count 7). HONEST NEGATIVES: the vendor load-screen row-click TRIGGER
stays unmapped (windows.txt LOADSCREEN msg ids exist; the ENTER-GAME effect
is the USER RULING on the port's own screen — no vendor flow claimed); a
foreign vendor .SAV still refuses by magic (import stays out of scope,
REFUTED route); a fresh machine with ZERO saves still shows the fresh
scenario (correct behaviour, not the defect). CHANGELOG 2026-12-24 line
ships.


LANDED tQ11-YAWTRIG-STATIC 2026-12-24 (THE MOUSE->MSG-50 YAW TRIGGER CHAIN
IS CLOSED STATICALLY + THE GATE STATE IS MEASURED IN A SAVE; THE YAW RATE
STAYS OPEN; THE NEBULA-4 RIG FAILURE IS EXPLAINED). Static pass over
work/r331_disasm.txt + one save-side runtime read (scripts/tQ11YAWTRIG_dump.py,
scripts/tQ11YAWTRIG_vtbl.py; law docs/re/_wip_tQ11YAWTRIG.md F1-F8, law
summary ships.md S78). PROVED: (1) TRIGGER CHAIN with roles (D46): INT33
fn_0x2a744 left-EDGE sets [ds:0x484dc]=-1 (press AND release edges; a HELD
button posts ONE msg 4 per edge, fn_0x2a7c4 clears the flag when the state is
unchanged) -> pump fn_0x54650 gate 0x54981 -> fn_0x56b5c msg-4 broadcast ->
PREDICATE gate 0x56c1a [w+0x35]!=0 -> generic widget msg-4 arm fn_0x30e0e
rect-test on the CHILD's OWN rect [w+8..0x14] -> 0x30ecb fn_0x56ca4 TARGETED
post of [w+0x45] (=50 BATROTLEFT, windows.txt) to parent slot [w+0x63] ->
BatModeWnd handler 0x1aef8 arm 0x1b3ab -> 0x1b3cc TOGGLES win+0x4f2f bit0 PER
PRESS (msg 51 bit1 at 0x1b417) — the vendor rotate is a TOGGLE per click, not
hold-to-spin ("hold byte" is a misnomer). Whole-image msg-50/51 literal
census: 4 sites, NONE is the mouse. (2) ships.md S58(3a) CORRECTED at the
byte level: the 0x56c34 child rule is msg<=2 SKIP / msg>2 DELIVER (0x56c3a
`cmp edx,2; jle 0x56c49`) — the OPPOSITE of the recorded "msg>2 child
skipped"; the universal gate is [w+0x35] at 0x56c1a (msg 1/0xe exempt). S58's
live zero-witness observations stand; its static justification (3a)/(3b) does
not (the rect test runs on the child's rect, not the parent's). (3)
ACTIVATION LAW closes the F2 residue: msg 0xe is the CHILD-REACHING activator
(gate exemption 0x56c2f + handler arm 0x30dbb sets [w+0x35]=-1,[w+0x39]=-1),
posted to the WHOLE new group at group-open 0x5548c (after the fn_0x57284
slot-table copy); msg 2 (arm 0x30d63) deactivates at close. A widget is live
IFF its group is the active group ([core+0x4226]>>16). (4) MEASURED save
49.sav (H=0x88, P0=0x1bf450): live BATROTLEFT record at linear 0xfe5b80
(rect 479,403-493,433, unique hit): [rec+0x45]=50, [rec+0x63]=0x3f parent
slot, [rec+0xa7]=0x247cb8 with slot2 == fn_0x336b4 (generic-widget handler
CONFIRMED live), [rec+0x35]=0 INACTIVE — 49.sav is a SYSTEMS sitting, so the
bat group is not active. THIS IS THE RUNTIME EXPLANATION of the NEBULA-4 rig
failure F7: synthetic clicks landed while the bat group was inactive, so msg
4 hit the 0x56c1a skip and never reached the rect test. NOTATION TRAP
(ships.md S78(5)): the ctor store [w+0xa7]=0x5c40 (0x33724) is a CLASS INDEX
into the DS class table (live vptr 0x247cb8 = DS+0x5cb8 region), NOT a
file-offset vtable — reading "vtable at file offset 0x5c40" from the restored
image yields code-byte garbage; read vtables from SAVE runtime bytes.
HONEST NEGATIVE: the yaw RATE is still UNMEASURED (no rig run this iteration;
D46 bars porting a rate without the rig witness) — tQ11-YAWRATE row STAYS
OPEN, but the route is now stated (queue): active bat group + ONE press in
the rect + bank win+0x4e46 per pump pass at 0x1ca00. The queued
tQ11-YAWTRIG-STATIC task is DONE; rig recipe handed to tQ11-YAWRATE.
COLLATERAL: playtest-10 ruling (2026-12-24 01:59, docs/DECISIONS.md) landed
mid-iteration — its items are now the flat queue head (tP10-LOAD first:
load-a-save drops to title / Return-to-game resumes a day-0 no-species game).
