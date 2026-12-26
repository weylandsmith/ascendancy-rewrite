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
updated: 2026-12-26T00:40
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
NEXT tP10-SHIPORDER-G (LEAVE-ORBIT SEED): a ship that just left orbit sits at
the arrival seed near the STAR, not near the planet it left — playtest-10 item
5 ("After leaving orbit, it should be near the planet that it left orbit
from"). The arrival law is already ported and witnessed (tP10-SHIPORDER-F:
0x21f58 tail seeds lane-endpoint + LCG%200 jitter at state 5->4,
docs/re/_wip_tP10SHIPORDERF.md). The LEAVE-ORBIT leg is the unread half:
0x22127 re-points the parent only, NO seed was found there — measure what the
vendor actually writes into rec+0x9e/+0xa2/+0xa6 when a ship transitions
in-system -> in-transit-from-orbit (banked-save census across a campaign bank
where a ship leaves orbit: find the turn it departs and diff the triple; the
tSYS2LANES6 lane-pool lesson applies: resolve lane records via each star's
name+0x10 sub-struct, NOT a flat stride walk at ds:0x16147 which miscounts).
Then port the departure seed into the port's leaveOrbit path (ShipInTransit
carries posX/posY/posZ since tQ11-SHIPARM-PORT) and pin it.
ORDERING RATIONALE: tP10-SUNSIZE LANDED 2026-12-26 (field sun now draws its
suns.shp record; see LANDED below). No new ruling in docs/DECISIONS.md since
playtest-10 (checked 2026-12-26) — if a playtest-12 ruling arrives it
outranks this row. This item is user-reported (playtest-10 item 5), is
save-census work (no capture rig needed), and its sibling leg already landed,
so the remaining seam is narrow. The ISSUE-leg seam F5.2 (vendor binds the
order destination to a same-view clip) stays queued below: it is
REFUTED-BY-CAPTURE for a live witness (t306/t322) and waits on user
acceptance or a new capture, not on analysis.

- tP10-SHIPCMD is the NEXT ACTION (user law D48 — ship select + order
  interaction; steer delivered 2026-12-26). If its session lands only part
  of the law, queue the remainder HERE in this order, one row each, citing
  D48: (a) L2 ship-context right pane with selectable weapon systems;
  (b) L4 empty-space two-click move with the z rubber-band line; (c) L5
  right-click cancel (MEASURE whether it cancels the pending order or also
  de-selects — the user's recall is uncertain); (d) L6 weapon-system attack
  orders onto enemy ships / planets with orbiters / lane blockers; (e) L3
  planet and star-lane move targets if not landed with the NEXT row. Do NOT
  re-implement L1 selection if a LANDED tP10-SHIPCMD block covers it —
  reproduce against the built game instead and fix what fails.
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
