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
updated: 2026-12-21T02:40
policy: strict-close  # FINAL-DEFAULT never closes an OQ; only cited measurement does (docs/GOAL.txt)
## LEDGER (statuses mirror docs/OPEN-QUESTIONS.md — that file is the record;
## this is the fast index. RE-DERIVE via scripts/ledger_index_check.py, never
## hand-edit; gate 3t runs both audits every gate.)
ledger:
  closed:
    - "OQ-021 end-ctrl threshold CLOSED 2026-11-03 t292 (live presenter
      witness): comparator V >= floor(2T/3)+1 MEASURED — scratch poke session
      work/r1/t290-poke-a40-20261103-165405 (scripts/r290_poke_session.py
      --mode poke 40, freeze-free): sentinel BPLM 0028A2FB mid-pass stop file
      0x24274, drain 0x243b3/0x243f4/0x24372 V 40->56, evaluator FUN_00024a34
      fired: ring t1087 20/20 sel 0->5 (DAT_00043510 @0x24d9f) + rank
      65535->42 (DAT_0004350c @0x24dab) + end-ctrl.txt text verbatim on screen
      ('Your score is 42%', 'Interstellar Subjugator'); law distilled
      docs/re/score.md S20; rewrite arm campaign.cpp:2157 upgraded t291 to the
      cited law (pins test_control_t291.cpp x4 mutation-verified)."
    - "OQ-027 intro TUNEID index base + per-button vendor SFX id CLOSED
      2026-11-20 t440 ((b) t437 + (a) t440). (a) MEASURED ZERO-BASE: DIGITALMUSIC
      dispatch 0x2ee3b calls FUN_0004f86c on static audio obj (save fixup
      runtime linear 0x2ba638); index law 0x4f929..0x4f945 obj+0x37a+tuneid*28
      NO bias, bound WORD[+0x6fa]==29; table 29/29 music.txt order in 20/20
      banked saves (scripts/t440_music_table.py PASS) -> TUNEID 6=intro00,
      7=intro01; 'heap-relative/not statically decidable' REFUTED (audio.md
      S6.1/S6.3a); port outcome already correct, comments cited, pin
      audio_tuneid_zero_based_t440 mutation-verified. (b) windows.txt
      SOUNDCHANNEL -> record +0x59 == 0 on 2400/2400 x 20 saves: vendor plays
      manifest[0] 'button' on file-declared presses, nothing on map
      (audio.md S6.9); sfxForPress upgraded + pin sfx_press_buttons_button_t437"
    - "OQ-026 visibility layer CLOSED 2026-10-29 t195 (implement+pin, the
      row's own closure bar set t194): rewrite campaign.{h,cpp} models
      laneVis_ (rec+0x20) + starLaneVis_/starSelVis_ (obj +0x16/+0x17 twins,
      kept separate per differing t193 censuses); viewerMaskFor == FUN_00021a84
      verbatim; filter == 0x2914e AND; stars unconditional (L9 honest negative);
      shareLaneVision == FUN_00046354 shape (N=rand%(3|6)+1, OR-only; BIDIR at
      alliance formation 0x45778 wired, RECEIVE-only first-contact one-shot
      per cited shape 0x55f6e); SA_KnowStarLanes/SA_KnowHomeWorlds wired at
      scenario init, LEFT the FILED NO-OP set (kNotes 4->2). Pin
      campaign_visibility_law_oq026_t195, 111 tests 0 fail; ships.md S23 L10;
      residues documented in the ledger row."
    - "OQ-001 .cob offsets = N not N+1"
    - "OQ-002 FLIC codec (both vendor videos, golden-pinned)"
    - "OQ-023 relation-state enum semantics CLOSED 2026-10-29 t189b — state-3
      ALLIANCE event OBSERVED (cell0i=celli0=3 @t1335 wall 23:47:43, att
      +10/+10, 68 sustained raw rows, scripts/r1_t188_state3_arbiter.py RC=0
      re-run); flip comparator atti0=631 > Orfa ACCEPT_ALLIANCE 570 = the t180
      static law (0x4562f/0x45641) corroborated end-to-end; identity
      2=WAR(t85b)/1=PEACE(t187)/3=ALLIANCE(this); docs/re/diplomacy.md §13+§16;
      rewrite unchanged diplomacy.cpp:227/:244; engine-build residual ->
      docs/PLAN.md A7"
    - "OQ-022 music span-vs-check contradiction CLOSED 2026-10-07 t8 — player
      FUN_00059c70's 0x1d4d0 span check never sees theme00 (guard @0x59984
      precedes the checked call; DS:0xa200c all-zeros 10/10 saves,
      DAT_00010ba0==0); engine INACTIVE in captured states, audio.md §3.4,
      no rewrite dependency; menu-music server explicitly unmapped (non-claim
      banked)"
    - "OQ-024 planet GOVERNOR assignment law CLOSED t45 — @0x38df0 branch of
      FUN_00038ba4 pinned verbatim (item 33 -> PROS+=IND>>2, item 34 ->
      RES+=IND>>2); [0x743b9]>>0x18 == item-table UPOP(35), 32/32 saves;
      writer census r1_0x54_writer_sweep.py, activator @0x38b26 sole trigger,
      0/2810 corpus records hold 33/34/35; rewrite PlanetState::governor +
      storedProsFor/storedResFor (campaign.cpp/.h), pin
      campaign_governor_law_t45"
    - "OQ-007 text encodings CP437"
    - "OQ-008 loader model usable for control flow (imagebase 0)"
    - "OQ-009 AI data side (21 raceNN.dip parameter sets)"
    - "OQ-011 POINTER LAW: runtime_u32 = P0 + payload_file_offset(target); P0 = B - H per-run; guest linear == physical; obj0 code [0x14bb0,0x82bb0)@0x1d4000, obj1 data [0x82bb0,0x8cc83)@0x242000 (battery scripts/r1_pointer_law.py 12/12 slots, gate 3q)"
    - "OQ-017 vendor .fnt codec + wired into UI"
    - "OQ-013 RESTREE LIVE TABLE LAW: in play = 66 main rows only (loader
      FUN_00046870 row loop bounded by count line 66; variants 0/40 in 27 slots
      x 13 captures); record = stride 75 (count u16@+0, name 60B@+2 ^->space,
      runtime cost u16@+62, prereq bytes@+64 (0FF term, <=5), child slots@+69..72
      (second pass, 66/66 exact), field0 u8@+76); MEASURED COST LAW runtime =
      file_cost x (2row-20) for row>10 clamp 65000 (instructions 0x4691d..0x46a15,
      reproduced 66/66; row65 300->33000); resume.gam block byte-identical to
      fresh RAM (static data); rewrite upgraded (Tech::runtimeCost,
      includeVariants default false) + 2 pinned tests; docs/re/research.md 6"
    - "OQ-014 PLANITEM LAWS: loader FUN_00037fc0 + checker FUN_0003830c +
      init FUN_00037d80 (restored image; strings verified payload
      0x8488d..0x848d6); record stride 0x28 IND@0 RES@+1 PROS@+2 MPOP@+3
      UPOP@+4 REQUIRES@+5 FLAGS u16@+6 COST u16@+8 name30@+10, 39/39
      byte-exact vs file (2 captures, table phys 0x2b5f50). REQUIRES law:
      avail iff req==0xFF || (req<66 && owned) -> 254 DEAD (rewrite
      requiresAvailable, gatedBy deleted). Count triple: 22=SURFACE
      (RAM 0x73e3c==22 4/4) XOR placement law idx<=30 specials-exempt;
      9=ORBITAL rows 22..30. Grid C row sums = size-class surface cells
      {7,11,23,45,73}: live +0x18 2650/2650 x 17 captures, cap==cells+10
      zero violations. MPOP=upkeep-demolition, UPOP=start-gate. FLAG bits
      consumer-mapped (bit4 set by no shipped row, bit7 no consumer); RAM
      census == file 39/39. Spec docs/re/economy.md §4; 3 pin tests (89
      tests 0 fail); gate green incl seed-2024 Control t145. Per-cell
      terrain/nuke laws documented, rewrite wiring PARKED (no cell model)"
    - "OQ-004 TABLE LOADING + .COB GRAMMAR: pool-relative immediate law (imm =
      str_off-0x82BB0 -> relocated P0+str_off; 337 RAM-verified sites; census
      docs/re/datafiles.md — every pool name has a referrer, refuting 06r .shp
      false-zero); ascend02 .bin/.tsv opened via RAM name table @0x250c1c
      (3/3 captures) from .cob TOC, zero exe literals; .cob = u32 N + N x 50B
      names + N x u32 blob offsets, ascend00 54/54 md5 round-trip; gate
      scripts/cob_probe.py (3i2); NO rewrite delta — rewrite reads the
      extracted dir directly, nothing TOC-side to upgrade (datafiles.md S5)"
    - "OQ-018 soundfx.txt header pairs, VOC u16@25, theme selection mapping
      — CLOSED 2026-10-07 (STATE index was stale, moved 2026-10-08 t28):
      header pairs = voices/size-band law (voiceBand() +
      test_audio_voice_band_law_oq018, 327/328 spans == disk sizes); VOC
      field map 15/15 (u16@25==0x0911 constant, audio.md §2.1, voc.cpp
      pins); race->theme map REFUTED (DAT_00010ba0 single writer 0x21309)"
    - "OQ-010 combat application law CLOSED t89 (static law S2d..S2h
      instruction-verified t85g..t88a + rewrite UPGRADE S2j): firing order =
      stored gizmo-slot order every cat-0 engages (0x4a5c1); damage =
      design[+0x52] guns / [+0x4a] specials, NO hit roll (measured-negative);
      two-layer clamped absorb shield-then-hull + death 0x49d2c; commit law
      mode==1 only 0x25560/0x25570. Code sites: rewrite/src/game/
      campaign.cpp attackScore (volley = SUM researched cat-0 Levels,
      replaces MAX), defenseScore (hull layer only), combatPhase (noise draws
      REMOVED per cited determinism; capture iff volley - MIN(volley,
      shieldChargesFor) > hull), shieldChargesFor/setAllTechs + campaign.h
      absorbSplit; pin TEST(campaign_combat_law_oq010) (file sums 49/16,
      volley delta 49 full-vs-none tech, split edges, determinism). 109 tests
      0 failed; timelines regenerated: 2024 Control t777 / 42 Extinct t581 /
      13 Extinct t503 / 1 Control t842 / 2 Control t677, all FINITE <1200;
      PLAYTHROUGH.md regenerated. AGGREGATE model caveats S2i (no per-ship
      slots/same-system/range gates; per-ship = OQ-019)"
    - "OQ-006 headerless sample rate CLOSED 2026-10-07: DEVICE rate = 22050
      MEASURED — open chain PUSH 0x5622 @0x4f690/@0x4f90b -> CALL 0x68816 ->
      unique edge 0x68882 -> rate setter 0x6e000 stores [obj+0x3c]; constructor
      default 11025 @0x6df3e always overwritten; audio.md 3.1; pin
      audio_open_rate_measured_oq006 (channels: no vendor field, mono by
      convention)"
    - "OQ-012 mapgen CLOSED t78: (a) size options measured 2026-10-12 (density
      cycle 50/75/100/15/25, wraps; rewrite --stars knob), (b) closed 06o (pps
      U{1..5}), (c) closed 06p/06q (shell position law; rewrite upgraded +
      tested), (d) closed 06k (sphere extent, refined by (c))"
    - "OQ-015 DA_ template selection order + full %token table CLOSED
      2026-10-08 (t12-t14): chooser FUN_00044a44 return == ACTIONS pool idx;
      DIPVALUES field map via FUN_00044290; trade gates/cadence rekeyed into
      OQ-023 as BUILD work (law in hand, engine unwired); %token census 22/22
      files == {%m,%y,%s,%t}; pins dip_action_chooser_law_oq015_t12 +
      dip_strict_threshold_oq015_t13 + dip_trade_predicate_bytes_oq015_t14"
    - "OQ-020 ability charge days CLOSED t100: cadence word
      WORD[0x6780+2*ability] (live 60.sav == FILE 0x89330, zero writers;
      5:60 6:100 7:62 8:77 9:90 10:150 11:70 12:63 13:66 14:72 16:92 17:100
      19:89 20:68, zeros == passive set) wired as kCad[21] in species.cpp
      abilityChargeTurns + abilityPhase COUNT-UP law; pins + verify tool
      r1_t100_cad_verify.py both legs"
    - "OQ-025 mapgen non-default-density POSITION law CLOSED t79: shell radii
      fixed at every size, populations = halving law (T//2+1 then halve);
      reproduces the T=50 battery table exactly; rewrite shellRadiiFor()
      replaces the wrong i%50 wrap; ladder test extended"
    - "OQ-003 .gam packed-entropy residue CLOSED t181 by MEASURED DISCLAIM
      (the row's own decision option): three-class diff
      scripts/r1_t181_banddiff.py at located RAM addresses — band boot-vs-
      played 432/2048 (21.1%) vs header/S-table/pool/block11200 87-100%;
      baseline member 0x2e7a0e = 0/16 nonzero; not compressed (0/2316 blocks
      >=6.8 b/B); game runs without it x3 (golden resume.gam band span 133
      nonzero bytes boots; RESUME-014 EOF 0x12753). Writer-side copied
      session memory, not a format field set; scratch identity stays
      UNNAMED non-claim. docs/re/savegame.md §t181; rewrite unchanged
      (fresh-start-only)"
    - "OQ-005 .shp pixel codec CLOSED 2026-11-09 t367 (D1 USER RULING, the
      row's own named closer; docs/DECISIONS.md USER block 2026-11-09 12:45
      verbatim: mouse k5/k6/k7 keep, batch-41 accepted, A6-A8 keep, no B-row
      misID). t367 code+pin: corner-anchor gate fallback in
      rewrite/src/formats/shp.cpp decode() decodes k5/k6/k7 at signed-bbox
      78x47 (planes byte-identical md5 b2d049bbf5b5..., census 543287,
      TEST shp_corner_anchor_fallback_t367 admits EXACTLY these 3 corpus-
      wide; cos_star/1starmap/sg50expl stay vendor-gate-rejected); Python
      validator unchanged by design (two-consumer law); docs/re/shp.md S28."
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
NEXT tP9-SHIPBUILD-B3 (queue Q6 remainder, the last open half of the
playtest-9 shipbuilder trio): the design screen's TOP-LEFT box and the
hull-cell box should have BLACK backgrounds and the TOP-LEFT box should carry
the RACE ART; the rewrite shows neither. Measure the vendor band BEFORE
building anything (t631SHIPBUILD2R3's phantom-button lesson — the same screen's
"missing bottom button row" turned out not to exist).
WHERE TO START (already-mapped anchors, do not re-derive): the SHIPDESSCREEN
paint fn spans 0x4e400..0x4eb00 — the hull-grid loop 0x4e7cd..0x4e93b, the
selected-device box leg 0x4e940..0x4ea3c (tP9-SHIPBUILD-B2, landed
2026-12-21: fill 0x5e940 with pal 0xf2, icon 0x5caac(struct,payload,sel,80,
0x3a), name 0x2fb38 flags 0x42 y=3), drydock viewport 0x4ea3f onward. The
top-left box is the leg the B2 sweep did NOT open: find it by walking the
paint fn BACKWARD from 0x4e7cd and forward from 0x4ea3f for fill calls to
0x5e940 (the fill helper's 2nd arg is the palette index — a black box is a
palette index, NOT rgb 0, so name the index from game.pal before painting)
and for a shape blit whose lib is a RACE lib (smshipNN/race art), keyed the
way the orbital arm keys owner (tSYS2-SHIPART: the lib array is OWNER-keyed
from speciesRoster(), not species-id-keyed — that exact confusion caused the
t575 repeat report). EVIDENCE-ROLE: this surface is PRESENTATION-only for both
halves (B2 proved the selection trigger already exists port-side as
designSelGizmo); do NOT port a state mutation without a TRIGGER->PREDICATE
chain. Witness scratchpad/t688-shipbuilder-rewrite-vs-original.png (right half
= original, gutter measured x≈783, NOT the naive 770 — measure the gutter
before cropping halves).
ORDER RATIONALE: B2 landed 2026-12-21 (selected-device box measured and
ported, suite 1082/0, mutation-caught both ways; ledger P9-SHIPBUILD B2
CLOSED). B3 is the same screen, the same paint fn, and the same witness, so
its RE cost is lowest while that context is fresh; every other queue row (Q7
save-from-title, Q8 music cycling, Q9 hover-ETA repro) is a different screen
and would pay the context cost again. Q10/Q12 are CAPTURE-READY and stay
parked until a live session exists.

## QUEUE (flat — one row per task; superseded rows DELETED, git history is
## the archive. Playtest-9 defect queue order = the ruling's own grouping;
## full per-row triage docs/re/_wip_tP9RULING1.md + ledger OQ-P9RULING.)
Q7 tP9-SAVETITLE: save-from-title plumbing (campaign ALIVE in RAM across
   eject — main.cpp:~818 already hands camp.get() to runTitleScreen; title.
   cpp:1500 refuses only because the save path isn't wired); + SAVECHROME
   (vendor LOADSCREEN/SAVE frame art per windows.txt records).
Q8 tP9-MUSICCYCLE: vendor in-game tune-cycling driver RE (port plays theme00
   only, audio.h:77; OQ-022 closed only the span-vs-check engine).
Q9 tP9-RSHOVERETA: port-run repro of "no research time on hover"
   (researchDaysLine exists, ui.cpp:6276) before assigning a fix.
Q10 (CAPTURE-READY, needs live session) FLEET-LIST capture wish: tMSG45GESTURE
   legs (0x54b36 edx==5 hold-right on selected row; msg-0xc SHIFT+left) + one
   LIVE read of ds:0x9f100 (0x1c01-vs-0x1c02 selector 0x33356, zero writers —
   nonzero => name its writer, else 0x1c02 leg is dead code, flowmap-fleetlist
   F5) + tFLEETROWCLICK msg-4/5/0xc intake. Rides P9-SHIPGONE's click half.
Q11 (LOW, user 2026-12-19) tDATA-COB-OPTIONAL then tSETUP-SCRIPT (queue text
   unchanged from git history of this block).
Q12 (CAPTURE-READY since tRIGREVIVE-2 2026-12-19; needs a live option-toggle
   capture, NOT save scans — tSYSVIEWBANK-1 closed the save-scan route for
   good, 786/786 saves gate==0xffffffff) BG2-B/C nebula-ring residues: the
   per-capture camera yaw is in no save (BG2-B) and the kind-4 draw gate OFF
   state has never been witnessed (BG2-C). PER-PLANET FIELD-POSITION LAW
   (D44 named seam) rides the same live-capture blocker.

CLOSED — DO NOT RE-RUN (flat index; detail lives in the named docs/re file
and the ledger row, git history holds the old prose): t631-ADVSPD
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

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

LANDED tP9-SHIPBUILD-B2 2026-12-21 (THE DESIGN SCREEN'S MIDDLE-TOP BOX SHOWS
THE SELECTED DEVICE — ART AND NAME. THE LEG WAS NEVER PORTED; THE TRIGGER
ALREADY WAS.)
- WHAT RAN: static RE of the SHIPDESSCREEN paint leg 0x4e940..0x4ea3c + pixel
  witness on the banked original screenshot + port + mutation pins.
  docs/re/_wip_tP9SHIPB2.md W1-W8. No live capture needed.
- THE LEG (PRESENTATION-only, so D46 needs no new TRIGGER): sits BETWEEN the
  hull-grid loop (ends 0x4e93b) and the drydock viewport (0x4ea3f), bracketed
  by clip-set 0x55208 / clip-restore 0x55240. PREDICATE 0x4e94b
  `cmp BYTE [win+0xbb],-1 / je`. TRIGGER reused from tSHIPYARD-3 F8/F9 (not
  re-derived): SELECT-CHANGE msg 0x1c01 -> handler 0x4ddaf writes
  byte[win+0xbb] = gizlist[idx].byte 0xcb. The port ALREADY had this edge
  (designSelGizmo, ui.cpp:290, written by the ported 0x4e5e4 auto-select-
  first-row law and by the rail row click ui.cpp:1948) — B2 was a missing
  DRAW, not a missing input edge, which is why no affordance audit moved.
- THREE EFFECTS, all measured: (1) FILL rect {315,7}-{476,105} with palette
  index 0xf2 (0x4e983 push 0xf2 -> 0x5e940); game.pal[0xf2] raw (3,8,12) ->
  (12,32,48), and the witness box fill measures EXACTLY (12,32,48).
  (2) ICON blit 0x5caac(struct, gizmos payload, [win+0xbb], 80, 0x3a) ->
  composed origin (x0+80+bbox.left, y0+58+bbox.top) per the 5caac.c anchor+
  signed-bbox law. (3) NAME text 0x2fb38 flags 0x42 y-param 3 = horizontally
  CENTRED in the rect at y0+3 (flag census of 0x2fb38: 0x80/0x10/0x1/0x4/0x8/
  2/0x20 — bit 0x40 is tested NOWHERE in the function, so the placement legs
  this call exercises are the same ones the already-calibrated tSTYLEBLOCK
  readout call exercises at flags 0x2; the placement law BORROWS that
  calibration rather than deriving 0x40 — NAMED, NOT CLOSED).
- WITNESS, measured not eyeballed (scratchpad/t688-shipbuilder-rewrite-vs-
  original.png, 1540x583, gutter x≈783 — NOT the naive 770 half-split; right
  half = the original). Icon ink bbox maps to guest x 358.5..427.1
  y 34.5..83.1 against the composed origin 362/32 for gizmo 28 (bbox L-33
  T-33 R34 B15). HONEST LIMIT, pinned in the test: gizmo 28's bbox is
  near-symmetric, so the vendor anchor (x0+80,y0+58)+bbox and a naive "centre
  the sprite in the box" COINCIDE on this witness — the static immediates 80 /
  0x3a are the primary evidence and only a gizmo asymmetric in y would
  discriminate. Do not cite this witness as proof of the anchor form.
- CLIP: 0x55208 is a VALIDATED clip setter (loads [eax+0x3006]/[eax+0x300a],
  calls 0x5b732, asserts via 0x2a428 file 0x4ab line 0x2cf0 on an EMPTY
  intersection) — which rect it installs is NOT derived (caller arg registers
  at 0x4e940 untraced). The port clips icon+name to the BOX: a conservative
  reading, observationally identical for all 76 gizmos.shp records (max bbox
  70x52 at record 20, L=-34 T=-36, lands 361..430 x 29..80 inside). NAMED,
  NOT CLOSED.
- COORDINATE-SPACE FACT worth keeping: the box rect's y 7..105 lies ABOVE the
  SHIPDESSCREEN windows.txt rect (7,114..476,472) yet the witness shows it
  drawn — so this paint's coordinates are SCREEN-absolute and the window's
  windows.txt Y0 is NOT the paint clip. The category buttons (y 7..76) and the
  GIZLIST (y 86..471) are in the same space; every SHIPDESSCREEN child sits
  above the parent's stated Y0. Saves the next session on this screen from
  rejecting a correct rect.
- PORT: shipdesign.h gains kSelDeviceBox/kSelDeviceIconDx 80/kSelDeviceIconDy
  0x3a/selDeviceNameX/kSelDeviceNameY/kSelDeviceFillPal 0xf2; ui.cpp paints
  the leg between the grid loop and the drydock leg IN THE VENDOR'S ORDER,
  gated on designSelGizmo >= 0, clipped to the box. Suite 1082/0; pins
  tests/test_seldevice_tp9shipb2.cpp x2 (law + source-anchor wiring);
  MUTATION-CAUGHT both ways (kSelDeviceIconDy 0x3a->0x50 -> 4 failures;
  disabling the whole leg -> the wiring pin fails; both restored 1082/0).
- TWO SELF-CORRECTIONS worth keeping, both caught before landing: (a) I first
  wrote a pin claiming the witness DISCRIMINATED the anchor law from naive
  centring — the arithmetic says the two COINCIDE; the pin now states the
  coincidence. (b) I first wrote selDeviceNameX with an invented `-2` padding
  term read off 0x2fc42; the shipped tSTYLEBLOCK-calibrated centring is the
  one that matches, so the invented term was dropped. Lesson: a flag bit the
  function never tests cannot license new arithmetic.
- LEDGER: P9-SHIPBUILD B2 CLOSED AT MEASUREMENT + PORTED; B3 is the only
  remaining sub-row of the shipbuilder trio and is the next NEXT ACTION.

LANDED tP9-SHIPBUILD-B1 2026-12-20 (THE VENDOR'S FRESH SHIP DESIGN IS SEEDED
CLASS 0 "SMALL" — THE CREATION CHAIN MEASURED END-TO-END, PORTED; THE OLD
DEFAULT 3 WAS AN OUTCOME MODE MISTAKEN FOR A SEED.)
- WHAT RAN: static RE of the fresh-record class seed (STATE NEXT ACTION Q6
  B1) + port + mutation pins. docs/re/_wip_tP9SHIPB1.md W1-W6.
- THE SEED CHAIN (TRIGGER->PREDICATE->RESOLVER complete, scripts/
  tP9SHIPB1_dis.py linear sweep of work/ascend_restored.bin): design-window
  open msg 0x34 (0x3b8c8 je 0x3b80d) with predicate [ebp-0x1c]==0, or the
  order path 0x3f84b, -> 0x40de0 get/create -> 0x24918 allocator: the
  free-slot scan CLOBBERS edx (0x24965 xor edx,edx loop index; 0x24985
  xor edx,edx immediately before the init call 0x24987) -> 0x4904c (0x4904f
  0x4929c zero: stat block, filled 0x15e, slots 0xff via the 0x49340 loop
  which covers +0xab stride 7 and does NOT touch +0xaa; 0x49054 movsx
  edx,dl -> 0x49059 call 0x49534) -> 0x49534 RESOLVER 0x4953a mov
  [rec+0xaa],dl = CLASS 0, cap [rec+0x15a] := cap_table[0] = 5 (0x49556),
  and the class-NAME copy 0x4956f..0x4958b RUNS on a fresh record for EVERY
  owner (the player-skip at 0x49577 tests name byte [rec+0x34], which
  0x4929c just zeroed) stamping DAT 0x78484+class*20 = "Small".
  PRESENTATION witness: the user's own vendor screenshot half reads
  'Chamachies "Small"' with exactly the five class-0 cell diamonds
  (_wip_t631SHIPBUILD2 F1) — corroborating (the redesign copy 0x49838 makes
  a cycled-to-0 design look identical; the static chain is primary).
- THE W2 CONTRADICTION RESOLVED WITHOUT CONTRADICTING C2: tORBITCELLC C2's
  zero class-0 records in 21626 is an OUTCOME census (every corpus ship was
  HULL-cycled; C3's 534x3/20x1 human kind-1 distribution); the SEED is a
  different quantity. C2's own R3 note ("class 0 unwitnessed, maybe just
  never in the corpus") is exactly the fresh untouched design. The AI
  re-stamp chooser 0x40358 (sole caller 0x3f86d, inside the AI builder
  0x3f758 — verified sole-caller census this iteration) derives class from
  the scenario tier masks (byte3 ds:0x747d6/0x74d1c/0x750a0 at bit 1<<
  BYTE[planet+0], class = highest tier held, asserts 0x5c3 class!=0 / 0x5ca
  <4, affordability walk-down 0x40435..0x4048b floor 1) — explains C3's
  (31,0,0)/(7,0,0) lineages being ALL class 1 and the (15,3,1) lineage's
  t0=3,t1=2,t2=1,t3=1. NO PORT SURFACE (the port AI never queues Ship).
  0x49534's five callers now fully census-tagged: 0x40441/0x40492 (AI
  chooser trials/final), 0x49059 (creation seed), 0x4982a (redesign inner,
  sole caller 0x4e6d2 = the HULL button), 0x49d06 (completion idempotent
  re-stamp of [rec+0xa7]>>24).
- PORT: campaign.cpp orderProject seeds pendingHullClass = 0 (was 3);
  campaign.h PlanetState::pendingHullClass default 0 + comment rewritten to
  the seed law. The design screen, grid cap (kCap[0]=5 via the existing
  0x4969b gate), and designNameView ("Small" via kHullClassNames[0]) all
  follow the field — zero UI changes needed. ShipInTransit::hullClass
  default 3 STAYS (aggregate-init fleets are not designs; tSYSSCR-9k
  witness). Pins updated: test_pendinghull P1 + re-order pin 3->0,
  test_projbox rec==3 -> rec==0, test_buildpaint truncation pin re-targeted
  to class 1 (class 0's cost 70 divides 70 so every quotient is exact —
  the test's own comment anticipated the case). SUITE 1080/0; MUTATION:
  seed back to 3 -> 3 tests fail, restored 1080/0. CHANGELOG line added.
- LEDGER: OQ-P9RULING P9-SHIPBUILD B1 CLOSED AT MEASUREMENT (B2/B3 stay
  open). RESIDUES NAMED (W6): B1-R1 the 0x40358 affordability walk-down is
  AI-chooser-only — there is NO human-side walk-down, so the 20/554
  class-1 human kind-1 records are HULL-cycled, not seeded; B1-R2
  [planet+0x1ae]>>24 patience field vs tADJAI's SHIP_PATIENCE +0x1b0
  adjacency unresolved (AI-side only).
LANDED tP9-POPUPCHROME 2026-12-20 (THE NOTICE POPUP'S BUTTON WELLS WERE
INVENTED CHROME: THE VENDOR DRAWS NO WELL OUTLINE AT ALL — THE BUTTON FACE IS
THE DIALOG FACE COLOUR AND THE BEVEL LINES ARE GATED OFF FOR windows.txt
BUTTONS; THE LABEL IS PURE WHITE AT BAND-TOP+8; PORTED + PINNED + MUTATED
3/3; LEDGER P9-POPUPCHROME CLOSED.)
- WHAT RAN: static RE of the EVENTWIN button paint path + the banked
  scale-1.0 witness pixel census + port + pins. Findings
  docs/re/_wip_tP9POPUPCHROME.md W1..W5.
- THE VENDOR FACT (W1/W2): after the band pass, paint pass 0x34a04 calls the
  CHILD PAINTER 0x314a8 (0x34d08; paints children with [child+0x39]==-1 via
  their class paint slot), so EVENTBUTTON0/1 (TYPE 0 -> table 0x5cb8 slot
  0x30fb4) paint THEMSELVES. 0x30fb4: SHAPEFRAME arm skipped (-1 in
  windows.txt ln 2204/2221); WELL FACE = fill 0xf2 (0x31053 call 0x5e940) =
  the SAME palette entry as the dialog face (0x34a13) -> the well is
  INVISIBLE; the four 0xf3 bevel lines (0x310d0/0x31112/0x3113d/0x31170) are
  gated on dword[win+0x5f]==-1 (0x310c6) — field-init 0x30bc0 writes 0 and
  the resyncing census finds the SOLE -1 writer at 0x558c3 (the dynamic
  0x557xx bottom-right button family, NOT EVENTBUTTON0/1). LABEL (0x31096):
  0x2fb38, button's own rect (copy at 0x7d3a2), default pen 0xf3 (0x2fb8f),
  flags bit0|bit1 from field-init -1/-1 (0x30bae/0x30bb4); bit0 centre-X
  (0x2fc71). WITNESS (_raw_11_popup.png, game.pal x4): band y337..367
  x88..406 uniformly 0xf2 (rows 319/319, edge columns 31/31 pure) — ZERO
  outline px; label ink (255,255,255) rows 345..354 -> INK TOP = band y0+8
  (the 0x2fb38 vertical-leg choice for flags=3 is NAMED RESIDUE W5a; the
  witness arbitrates). 0xf3 = game.pal (63,63,63)x4 = pure white EXACT.
- PORT: ui.cpp notice painter — invented well fill (8,32,49) + outline
  (150,130,110) DELETED (well draws nothing; the face fill covers it), label
  pen kText(235) -> white, y br.y0+6 -> br.y0+8; x-centring unchanged
  (tEVENTBTN W7 law). EVIDENCE-ROLE: PRESENTATION only, no state mutation.
- PINS: test_noticechrome_tp9popupchrome.cpp x3 (no-well-chrome source scan,
  white-at-y0+8 + kText-absent source scan, band geometry 88/337/247/407/367
  unchanged). MUTATION-CAUGHT 3/3 (y0+8->y0+6 kills 1; white->235 kills 1;
  re-adding RenderDrawRect kills 1). Suite 1080 tests 0 failed. CHANGELOG
  line added (player terms).
- DO NOT RE-DERIVE: the 0x30fb4 well law, the 0x5f bevel gate + its sole -1
  writer census, the label pen/ink-top witness, and the palette x4
  conversion (game.pal raw 6-bit -> RGB888 x4; 0xf2=(12,32,48),
  0xf3=(255,255,255)) — all in _wip_tP9POPUPCHROME.md. RESIDUES NAMED there:
  the 0x2fb38 vertical-leg chain for flags=3 (0x2fcd6 capstone desync); the
  10-row .shp popup face vs the port's 8-row smfont (ui-runtime.md seam);
  the 0x5bf71 bevel endpoint mapping (unreachable here); dialog BODY ink at
  win.y0+130 vs the port's +120 (same face-inset seam — a future row if the
  user reports it).

LANDED tP9-EVQREPLAY 2026-12-20 (THE TITLE-RETURN POPUP REPLAY IS FIXED: THE
VENDOR'S NOTICE RING SURVIVES AN EJECT AND A SAVE CARRIES AN EMPTY ONE; THE
PORT'S RING MOVED FROM UI-LOOP STATE TO CAMPAIGN STATE; PINS + MUTATIONS +
EJECT WITNESS; LEDGER P9-EVQ-REPLAY CLOSED.)
- WHAT RAN: static census of the vendor notice-ring lifetime + a 100-save
  measurement + the port fix + pins. Findings docs/re/_wip_tP9EVQREPLAY.md
  F1-F6; flow-map row added to docs/re/flowmap-eventpopup.md.
- THE VENDOR FACT (the task's open question, F2): the ring SURVIVES a title
  return. Ring = game object 0x7a35c, write cursor WORD +0x475a, read cursor
  WORD +0x475c, records 10 B at +0x475e (post fn 0x55a60 refuses at 32
  0x55a7f, stores 0x55a92/0x55aac/0x55ac5, INCs write-only 0x55acc/0x55ad9;
  pump 0x55ae8 reads via 0x55cbc..0x55cdf, advances 0x55d6f, and the ONLY
  zeroing sites in the payload are the consume-path pair 0x55d8a/0x55d93 when
  read catches write). Exhaustive aligned-disp census
  (scripts/tEVQESCAPE_xref3.py, anchors 1949, range 0x14bb0..0x82bb0): +0x475a
  7 refs / +0x475c 4 refs, every store inside the post fn or the consume
  tail; the memset-like helper 0x304b4's 9 call sites never touch 0x7a35c;
  the +0x4758 stores (0x56f27/0x56f32/0x56f56/0x5705b) belong to the SEPARATE
  screen-history ring +0x4736 (depth +0x4756) in SET-STATE 0x56e10 / POP-STATE
  0x57020. EVIDENCE-ROLE: no eject edge clears the ring, so NO drain-on-eject
  was ported (the task's other branch, correctly rejected).
- THE SAVE CONTRACT (F5, measured): ring cursors +0x475a/+0x475c == 0/0 and
  the screen-ring canary all-0xffff in 100/100 banked vendor saves
  (save-bank-20261219 + live ring, convention-A member B+0x82bb0+0x7a35c per
  scripts/tFIXUPAUDIT_registry.py) — a LOAD starts with nothing queued.
- PORT: noticeQueue/noticeSeen moved from runCampaignUi locals (the defect,
  ui.cpp:331) to Campaign state (campaign.h noticeQueue_/noticeSeen_,
  mutable-ref accessors; ui.cpp binds references); readCampaignStateInto
  resets the ring EMPTY + watermark = events_.size() (camsave.cpp). EVIDENCE-
  ROLE: PRESENTATION-queue lifetime, no sim mutation. NOT serialised (the
  vendor's saves carry none).
- PINS: test_noticering_tp9evqreplay.cpp x4 (second drain queues nothing +
  same-ring identity; fresh campaign cold; save->load empty ring +
  watermark==events_.size() + post-load drain queues nothing +
  campaignStateEqual clean; ui/camsave wiring scan with anti-comment trap).
  MUTATION-CAUGHT 3/3 (drop load clear -> 1 fail; drop watermark reset -> 3
  fails; drop reference binding -> 1 fail). Suite 1077/0. Runtime witness:
  scripts/tESC1_eject_witness.sh ALL LEGS PASS on the changed build (eject,
  RESUME re-entry, advance, EXITTODOS).
- DO NOT RE-DERIVE: the ring field layout, the census, or the save-side
  zero-census — all in _wip_tP9EVQREPLAY.md. The +0x4758 dword is the SCREEN
  ring's top-after-pop word, not part of the notice ring (F3).

LANDED tP9-SHOPART 2026-12-20 (THE PROJECT BOX'S SHIP ROW SWAP IS PORTED:
THE BOX PAINTS THE OWNER'S HULL LIB AT 0.5, NOT PLANITEM RECORD 23; PINS +
MUTATION-VERIFIED; LEDGER P9-SHOPART CLOSED.)
- WHAT RAN: static read of the project-box body 0x3cbb1..0x3d120
  (work/ascend_restored.bin, capstone) + port + pins. Findings
  docs/re/_wip_t631SHIPLISTCAP3.md C10; law docs/re/projbox.h header block.
- THE LAW (all cited this iteration): [esp+0x68]=item stored 0x3cfcb (or the
  ARMED item 0x3cf73); bx=WORD[PL+0x52] 0x3d041 (item 35 skips the load
  0x3d03b; the ARMED arm leaves bx=0xffff from 0x3cf51 — the armed arm is
  FULLY DERIVED, it dispatches the item helper); 0x3d055 dispatch: cell
  0xffff -> helper 0x3c84c (item branch: lib := WORD[ds:0x6fd60+2*[PL+0x57]],
  rec FORCED 0 at 0x3c8a6), else helper 0x3c8b0 (cell branch: cell byte1 ==
  0x17 -> 0x396cc resolves the kind-1 record, lib WORD[[ship+0x54]>>16 *2 +
  0x6fd60], rec = BYTE[ship+0xaa] hull class, assert <4 0x3c94e); scale pair
  0x3d087 mov edi,0x10000 / 0x3d08c cmp bl,0x17 / 0x3d091 mov edi,0x8000
  pushed TWICE at 0x3d0e7/0x3d0e8 as the 0x5d5a1 SX/SY words (shp.md S29).
  The CAP3 live witness (scr15#0: swapped lib magic "1.10" count 4, rec 0,
  scale word 0x8000, anchor dest 147.5/228.5 vs ink 147..177/228..241)
  covers the swap+scale+anchor law end-to-end at the row site.
- PORT: new pure law fn projectBoxArt(camp, star, armedItem) in ui/projbox.{h,
  cpp}; ui.cpp box paint site blits smshipLibs[owner] rec at 0.5 via
  blitShapeScaleF for item 23 (rec = pendingHullClassFor when ordered with a
  cell, 0 when cell-less/armed), planitem record item otherwise, NOTHING
  idle. EVIDENCE-ROLE: PRESENTATION only (box paint pass), no state mutation.
  NAMED RESIDUAL: the box blit's own x/y push words (0x3d0fc/0x3d107) are
  NOT statically resolved — the centred placement stays a labelled port
  choice; only swap/rec/scale are claimed.
- PINS: projbox_ship_art_swaps_hull_lib_tshopart (idle no-art, non-ship
  default rec=item, ordered Ship rec=hull class incl. HULL-button restamp
  flow-through, armed Ship rec 0, armed non-ship default) +
  projbox_ship_art_wiring_tshopart (statement anchors). Mutation-verified:
  a.hull=true -> false kills 4 checks; rec-law -> const 0 kills 3. Suite
  1073 tests 0 failed. CHANGELOG line added (player terms).
- LEDGER: OQ-P9RULING row P9-SHOPART CLOSED (the row's own bar was "read the
  item-23 branch out of draw1 0x3cbb1..0x3d120" — met with cited disasm +
  the CAP3 live witness). OQ-SHIPLISTALIGN untouched (its label-column half
  stays open; the box's own x/y anchors are named as this port's residual).

LANDED tSHIPLIST-CAP3 2026-12-20 (THE BUILD LIST'S SHIP ROW PAINTS LIVE: THE
SWAPPED HULL LIB + HALF-SCALE LAW WITNESSED END TO END; OQ-SHIPLISTALIGN'S
ART HALF MEASURED, LABEL HALF OPEN.)
Runs dbg-tSHIPLISTCAP3a1-20261220-092258..-112517 (6 runs; harness
scripts/tSHIPLISTCAP3_session.py; findings docs/re/_wip_t631SHIPLISTCAP3.md
C1..C9). Route: the scratch campaign can never RESEARCH Ship (item 23's gate
FUN_0003830c needs a BUILT Shipyard sub-predicate at P0+0x38422 — CAP2's
ladder walked 21,22,24 with no 23), so the harness NOPed exactly those 14
bytes (80fa17..89c5 -> 90x14, pre-bytes verified, SMV write read-back
verified) and let the vendor's OWN paint path admit item 23.
WITNESSED (run -112517 stop scr15#0, reads.json + frozen frame
29_stop_scr15#0.png): item 23 paints with lib 0x3be78c — the SWAPPED race
HULL lib (magic "1.10", count 4), NOT the structure lib 0x48a998 — record 0
(the 0x3c8a6 law), scale ebp = esp+0x20 u16 = 0x8000 (the 0x3a954 half-scale
exception fired live), geo slot 0x3be794 -> L=-27 T=-17 R=32 B=9. Anchor law
holds at 0.5 scale: predicted dest 147.5/228.5 vs measured art ink x
147..177 y 228..241. THE SWAPPED GEOMETRY IS RACE-SPECIFIC (scratch hull
rec 0 w60 lands art RIGHT of the structure column; the user's t631
screenshot hull lands LEFT) — the port must read WORD[2*owner+0x6fd60]
rec-0 geo through the same anchor law, never hardcode an offset.
LADDER WITH PATCH: 1,2,3,4,6,7,8,11,12,15,16,18,20,21,22,23 — 23 enters
right after 22 exactly like the vendor screenshot order.
HARNESS LAWS BANKED (C9): DATA-segment disasm addresses map to linear
DATA_BASE = P0+0x82BB0 (0x242000), NOT P0+offset; arm at most 2 bp legs (3
legs -> 2 fires/row -> resume_and_rearm recursion cap -> fire with no
poller -> silent freeze); wrap arm_all so re-arm cannot rebuild the lossy
token patterns (t305 FirePat undercount: same-EIP repaints render as
2-char cell-diff tokens); drain_frozen() watchdog (BREAK + EV eip, bank if
stopped AT a leg) catches any missed fire; runs must be launched as tracked
background processes (a 420 s foreground tool timeout killed run 5
mid-ladder).
STILL OPEN (OQ-SHIPLISTALIGN label half): the 0x2fb38 label-call args
(label column is NOT constant — CAP3 same-frame pixel left edges
202/202/190/186) and the USER race's hull-lib record geometry.

LANDED tP9SYSDEPTH-1 2026-12-20 (THE VENDOR DOES DEPTH-SORT THE SYSTEM-FIELD
DISPLAY LIST — W9'S "NO SORT" NEGATIVE WITHDRAWN: THE SORT CALL SITS IN THE
CALLER OF BOTH RANGES IT SCANNED; PORTED, MUTATION-PINNED, P9-SYSWITE CLOSED.)
- WHAT RAN: static RE of the frame pre-pass + port + mutation test + witness
  shot, per STATE NEXT ACTION (playtest-9 cluster-1 occlusion half).
- THE FINDING (docs/re/_wip_tP9SYSWITE1.md W11/W12): W9 call-scanned the
  producer 0x1bfa4..0x1d360 and renderer 0x1a4f8..0x1a900 and found no sort —
  correct but incomplete: the sort calls live in their CALLER, the frame
  pre-pass 0x1d7dc: clear lists (0x1a338 x3, which is a CLEAR not an append —
  W9 mis-read), producer 0x1bfa4 at 0x1d815, then SORT list OBJ win+0x1d36
  at 0x1d81c and list B win+0x253a at 0x1d823 via generic sort 0x76ec6
  (elem 4, median-of-3 quicksort, ascending under ITS comparator 0x770fd).
  Comparator 0x1a364: float [item+0x2f], A>B -> -1 (0x1a386) = DESCENDING by
  depth. item+0x2f = the perspective divisor: 0x530b4 out[2], the slot
  0x53374 divides by (fld1; fdiv [eax+0x8] 0x53389), stored 0x1c33f/0x1c587
  after the >0 cull 0x1c2da — LARGER = FARTHER. Renderer 0x1a4f8 walks
  FORWARD (0x1a850 ebx++, bound [win+0x800] 0x1a868) = FARTHEST PAINTED
  FIRST; hover hit-test 0x1a3b8 walks BACKWARD (0x1a3da) = nearest wins.
  EVIDENCE-ROLE: presentation law (TRIGGER = window paint path -> 0x1d7dc,
  unconditional), no input-affordance claim.
- PORT: fieldDepth() extracted as the czm single source (sysview.cpp:196 =
  0x530b4 out[2]); OrbitDot.depth (sysview.h); systemOrbits stable_sorts
  DESCENDING (named deviation: vendor quicksort is unstable, float ties are
  measure-zero); ui.cpp sun now draws AT ITS SORTED SLOT (sun key == zoom
  exactly via 0x1c404 camera-plane law) with tail-draw for the all-farther
  case; sysHoverHit needed NO change (already backward = 0x1a3da law).
- TESTS: new test_sysdepth_tp9sysdepth1.cpp 2 pins (fieldDepth == hand-
  computed czm + monotone-in-Y; orbits descending at yaw 0.7 + deterministic).
  MUTATION: comparator flipped ascending -> 8 CHECK fails; revert -> SUITE
  1071/0 (was 1069). test_sysview_t410 orbit-dots test updated to find the
  colonised body BY planetIndex (vector no longer record-ordered).
- WITNESS: scripts/tP9SYSWITE1_shot.sh --dbg-pending-build seed 5: white
  census 13 px = sun-core glow only, green markers intact; bodies do not
  overlap at that yaw so the sort itself is a LAW port, not a screenshot fit.
- LEDGER: OQ-P9RULING P9-SYSWITE row CLOSED AT MEASUREMENT (both halves).
- RESIDUES (named, not shipped, W12): lane droplines still a separate
  pre-pass (vendor interleaves above-plane stubs into the sorted list,
  0x1c9a7 arm); kind-7 -1.0 key nudge unmodelled; list A unsorted-first
  (port matches by painting nebulae first anyway).
- METHOD LESSON: a call-scan negative must name the CALL CHAIN it scanned —
  "no sort in fn X" is only as strong as X's callers being included. W9
  scanned callee ranges, missed the caller.

LANDED tP9SYSWITE-1 2026-12-20 (THE WHITE SYSTEM-VIEW DISCS ARE THE BUILD-MARKER
ARM DRAWN IN THE WRONG INK AND RADIUS — REPRODUCED ON HEAD, FIXED TO THE CITED
VENDOR LAW, PINNED; THE OCCLUSION HALF'S FIRST FACT: THE VENDOR RENDERER HAS NO
DEPTH SORT AT ALL.)
- WHAT RAN: playtest-9 cluster-1 white-disc repro per STATE NEXT ACTION.
  Witness scan (scripts/tP9SYSWITE1_scan.py, NEW): the 3 screenshots carry 4
  pure-white clusters (82px/11x11 + 3x 22-26px/5x6 at the 0.8 playtest scale =
  the r7/r4 filledCircle family downscaled), each ON TOP of drawn planet art.
  planets.shp decoded 55/55 via tools/shp_pngdump: ZERO white pixels in any
  record -> the sprite-core hypothesis is REFUTED; the discs are a draw arm.
  REPRO: scripts/tP9SYSWITE1_shot.sh (NEW) + main.cpp --dbg-pending-build hook
  (the --dbg-fleet-home precedent, rides the real orderProject gates): seed 5
  with NO build -> 1 white cluster (the 13px sun-core glow, faithful); WITH a
  build -> pixel-diff adds EXACTLY two discs, pure white r7 149px + r4 49px,
  over the planet art = the ui.cpp build-marker arm (pendingItemFor gate,
  kOwnerRgb[0]={255,255,255}, fixed radius colonised?7:4). The big-sphere-
  without-disc witness detail resolves: it is a background NEBULA record, not
  a dot (no stalk, no disc in the repro; the "stalk" beside it is a lane
  dropline).
- THE LAW (re-read from work/r331_disasm.txt): marker ink = game.pal[0x13 +
  4*T18[owner]] (0x1a756..0x1a778; census T18[race0]=0 622/622 t9M -> pal 0x13
  dark green), NOT the CVD UI palette; marker radius = WORD[item+0x17] (bbox
  RIGHT extent, third 0x5e14d word 0x1a308) x the SAME 16.16 art scale
  (fmul 0x1a719) + rounding const ds:0x82f69 (loader-patched, static image
  0.0 — named residue; lround models it) + fistp 0x1a749; rx==ry (0x1a77d
  sar16 twice) so 0x5efb8 draws a circle (r==0 -> point branch 0x5efd1).
- FIX (ui.cpp marker arm): ink chromePaletteArgb(owner>=0?0x13:0xf3) +
  radius lround((mrec.left+mrec.width-1)*artScale). WITNESS POST-FIX: discs
  (0,170,81)=pal 0x13 6->8-bit, small body r4->r5 (radius now tracks the
  record bbox), white census 3->1 (sun core only). Pin
  planetart_build_marker_ink_radius_tp9syswite1 (P5,
  tests/test_planetart_tsys2pa.cpp), MUTATION-CAUGHT 2/2 (ink 0x13->0x14,
  radius term +99), suite 1069/0. CHANGELOG entry added.
- W9 NEGATIVE (the occlusion half's first fact): renderer fn 0x1a4f8 walks its
  list SEQUENTIALLY (ebx++ vs count [win+0x800] inc 0x1a35a; call-scan
  0x1a4f8..0x1a900 shows NO sort routine; producer range 0x1bfa4..0x1d360
  likewise) — draw order is APPEND ORDER into lists A/B (0x1d893/0x1d8a7).
  Whether the PRODUCER walk 0x1d36 inserts depth-keyed is the open half ->
  NEXT tP9SYSDEPTH-1. Do NOT invent a z-sort.
- LEDGER: OQ-P9RULING P9-SYSWITE white-disc half CLOSED AT MEASUREMENT;
  P9-SYSDEPTH half OPEN (this block's W9 is its first entry). Full detail
  docs/re/_wip_tP9SYSWITE1.md W1-W10 (W10: P9-SHIPGONE untouched, rides Q10).

LANDED tP9RULING 2026-12-20 (THE PLAYTEST-9 DEFECT RULING IS TRIAGED INTO 9
NAMED LEDGER ROWS WITH CODE SITES; TWO CAUSES FOUND STATICALLY: THE POPUP
REPLAY IS A WATERMARK-SCOPE BUG AND THE WHITE SYSTEM DISCS ARE THE PORT'S OWN
PLAYER-WHITE FALLBACK/MARKER ARCS. NO FIXES SHIPPED — TRIAGE ITERATION.)
- WHAT RAN: ruling read (docs/DECISIONS.md:1698, 16 numbered defects +
  OQ-019/016 fund-capture re-confirmed); every defect mapped to an existing
  ledger row or a new named row in docs/re/_wip_tP9RULING1.md + ledger
  OQ-P9RULING appended to docs/OPEN-QUESTIONS.md. Sitting check: timeline
  last 400 KB = turn 1086 only (idle rig), r1_t85g_sitting.py not owed.
- P9-EVQ-REPLAY ROOT CAUSE (static, cited): the notice watermark `noticeSeen`
  is a runCampaignUi LOCAL (ui.cpp:331) while camp.events_ is a Campaign
  member (campaign.h:1992) that SURVIVES the title eject (main.cpp:790-800 —
  same live Campaign re-enters) and round-trips through saves
  (camsave.cpp:317/537); the drain loop ui.cpp:1244 therefore re-queues the
  ENTIRE event history on every title return — exactly the user's complaint.
  The fix needs ONE vendor fact first: does the ring (post fn 0x55a60)
  survive a vendor title return or is it drained on eject (Q3).
- P9-SYSWITE MECHANISM (static + pixel): the white discs are the PORT's own
  discs — owner marker colour kOwnerRgb[0]={255,255,255} (layout.cpp:61) and
  the no-art fallback filledCircle whenever orbitArtRecord<0 (campaign.h:719)
  — ui.cpp ~6595-6710. PIL cluster scan of the user's screenshot 1: 4
  near-white clusters (255,255,255 n=89 bbox ~11px at img 227,227; 3x ~5px)
  on field bodies while a body with real art draws fine. The occlusion half
  is UNMEASURED vendor law: the port paints bodies in `dots` order with no
  depth sort; the vendor display-list order (0x1d85d/0x1d893/0x1e698) is
  cited in OQ-SYSSCR only for nebula-vs-stars. NEXT = tP9SYSWITE-1.
- P9-NOBUILDPOPUP CAUSE KNOWN: the port ports the vendor's 0x39117 SKIP of
  event01 for item 23 (campaign.cpp:1858) but never ported the REPLACEMENT
  new-ship notice 0x49c9d/0x49cc2 (notices 0x11/0x12 via 0x55a60, ships.md:
  3547 seam W2(b)) — static RE closes it, no capture.
- P9-SHOPART SITE: project-box thumb blits planitemLib.record(projectItem)
  INDEX==ITEM (ui.cpp:4741); record 23 is not ship art — the item-23 art
  branch of draw1 0x3cbb1..0x3d120 is the RE (same item-23 family as the
  OQ-SHIPLISTALIGN swapped-lib path 0x3c88e..0x3c8a6, different site).
- P9-SAVETITLE: refusal at title.cpp:1500-1520 is plumbing-only — the eject
  law keeps the Campaign alive and main.cpp already hands camp.get() to
  runTitleScreen for the New Game preview; the save pick just isn't wired to
  camsave. help savescr law already cited there.
- P9-SHIPBUILD-B1 mechanism located: design hullClass default 3=Enormous
  (campaign.h:250/:323); vendor fresh-design INITIAL class UNMEASURED
  (0x4da32 bind path).
- QUEUE REWRITTEN FLAT to the ruling's own priority order (Q2 tSHIPLIST-CAP3
  unchanged; Q3-Q9 the defect rows; Q10 fleet-list capture wish incl the
  P9-SHIPGONE click half; Q11 low-priority data UX; Q12 capture-ready BG2
  residues kept). Superseded NEXT block (tP9RULING triage) deleted per the
  rotation law.

LANDED tSHIPLIST-CAP2 2026-12-20 (THE BUILD LIST'S FULL ITEM LADDER PAINTS
LIVE WITH NON-BLACK FRAMES: 22 OPEN-LIST FRAMES, SCROLL LAW MEASURED, ITEM 23
PROVEN FILTERED OUT OF THE SCRATCH PLANET'S LIST — THE SHIP ROW'S SWAPPED-LIB
WITNESS NEEDS A SHIP-RESEARCHED STATE. OQ-SHIPLISTALIGN STAYS OPEN.)
- WHAT RAN: scripts/tSHIPLISTCAP2_session.py (copy of the CAP1 harness +
  frozen-grab-at-stop + scroll loop), 3 runs; the good one is
  work/r1/dbg-tSHIPLISTCAP2a1-20261220-010100 (EXIT=0, 23 paint stops, clean
  teardown, no strays). Docs: docs/re/_wip_t631SHIPLISTCAP2.md C0..C8.
- W2' CLOSED (the CAP1 named negative): CAP1's "86% black" frames had TWO
  measured causes — (1) the FIRST-FILL paint stops fire BEFORE the window
  manager maps the list (frozen frame ink 4,411 = globe only, tan frame px 0),
  and (2) CAP1's in-list row clicks (300,157/232) land inside PLSQUARE
  (152,120..487,375) -> placement mode, list closed before its post-disarm
  grab. FIX: grab at SCROLL stops (guest frozen at the BREAK): ink
  29,601..29,896 px inside the PLANLIST rect, vision-confirmed rows+scrollbar.
- SCROLL LAW: bottom-arrow click at guest (498,401) (measured off the t631
  vendor witness; OUTSIDE PLSQUARE so it cannot enter placement mode) advances
  the list exactly ONE row; the repaint always paints the top row rect
  (y 121..195, x0=121).
- ITEM LADDER WITNESSED LIVE (item id = [EDI] byte0 at the 0x3a9b8 stop,
  cross-checked at esp+0x38, both agree on every stop): 1,2,3,4,6,7,8,11,12,
  15,16,18,20,21,22,24,25,26,28,29,31,34 — scroll exhausted at 34. ITEM 23
  (Ship) NEVER PAINTS: the ladder walks 21,22,24. FUN_0003830c research gate
  filters it out on the scratch campaign; the 0x3a954..0x3a95e scale-0x8000
  exception and the F4 swapped-lib path 0x3c88e..0x3c8a6 are UNREACHED (not
  refuted). Every stop ebp=0x10000 as predicted for non-23 rows.
- GEOMETRY: EVERY ladder row resolves through the SAME heap lib 0x48a998,
  geo L=-34/-35 R=32..34 EXCEPT item 29 L=-27 R=24 (w52 h50, geo 0x4991c2).
  Row-rect x0=121 (panel-rel 1) constant; dest_x pred 127 = panel-rel 7.
- CAP1 ARG CORRECTION: the "arg5 yoff 22/25" reading was WRONG — those words
  are the 0x1fc34 resolver OUT (record-index); the real y push is 0x3a991
  `push 0` (esp+0x20 u16 = 0 measured). arg3 == item id CONFIRMED (rows 0/1 =
  Factory/Agriplot). Item id at the stop = [EDI] byte0 (0x3a91e/0x3a9d0 prove
  EDI live; stride-5 row records, raw dump 01|02|03|04|06|07|08 = this
  planet's filtered list head).
- STATIC BANKED (capstone, aligned 0x3a8f0): item-23 exception = `mov
  ebp,0x10000; cmp dl,0x17; mov ebp,0x8000` (0x3a954..0x3a95e); label leg
  0x3a9c0..0x3a9fb pushes name ptr 0x73e40+id*0x28+0xa, width 0x50, rect copy
  at P0+0x7d3aa -> call 0x2fb38; fill handler 0x3aa0a msg-0x1c01 branch
  0x3b6f3 loops items 0..38 skip 5 through FUN_0003830c (the list-content
  law, confirmed live by the ladder).
- HARNESS LAWS LEARNED: s.grab() returns a PIL Image not a path (CAP2 a1
  crashed on op.basename); foreground tool timeout KILLS a mid-run capture
  (run 3 died at click #12 with harness fine, hits.json intact) — background
  + notify is the only safe launch; item-name table order confirmed from
  planitem.txt (22 Shipyard, 23 Ship, 24 Orbital Docks, 25 Orbital Cloaker).
- NEXT: tSHIPLIST-CAP3 (research-poke route to item 23 — see NEXT ACTION).
