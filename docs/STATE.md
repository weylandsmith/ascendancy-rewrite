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
updated: 2026-12-07T14:30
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
NEXT tSYS2-LANES-4 (D44 item 5 CONTINUES — tSYS2-LANES-3 2026-12-08 closed
NOTHING but REFUTED the previous iteration's premise; see the LANDED block).
Read (A) is ANSWERED: the kind-3 lane item DOES carry a sprite — class 2 =
lanes.shp, record = lane+0x23 & 3 (builder 0x1ce1c slot table WORD[obj+0x19c6+
2*class], call site 0x1d638; docs/re/_wip_tSYS2LANES-F20.md). Read (B) is
BOUNDED: msg 0x326 is a VIRTUAL dispatch (vtable slot 2 of a runtime-registered
target at [0x7a35c+edx*12+4]) so its EFFECT cannot be read statically.
DO THE ONE CHEAP MEASUREMENT THAT DECIDES THE ART: re-run the lane-sprite
witness with the three parameters tSYS2LANES-3 found WRONG, all three at once
(docs/re/_wip_tSYS2LANES-F21.md S4):
  P1 RECORD: test lanes.shp rec0 (the 58x58 canvas) — F19 tested only recs 1-3,
     and lane+0x23 & 3 == 0 selects rec0. Read lane+0x23 from a live save
     (56.sav / the ring) so the record is CHOSEN, not guessed.
  P2 SCALE: F19 fixed scale at a guessed 0.25. The real scale is
     clamp(dist)*[item+0xb] rounded to 16.16 (0x1c743..0x1c77d, else-branch
     clamp 32768.0; the kind-3 updater arm 0x1c607 flows into it) — derive the
     expected scale from the stub distance (F15: |T| 2022.8..2371.9) and sweep
     around it instead of assuming 0.25.
  P3 POSITION: the blit anchors at WORD[item+0x25]>>16 / WORD[item+0x27]>>16 =
     the PROJECTED STUB POINT (F14 dropline source), which may be the streak's
     BOTTOM end, not the top end probe5 solved for. Test BOTH ends.
     Witness base: work/r1/dbg-t338-20261107-224027/10_state16_screen.png with
     scripts/tSYS2LANES2_witness5.py's palette-index method (that method is
     SOUND; only its parameters were wrong).
  DECISION RULE: match found -> port the sprite (record+scale+anchor) and close
  D44 item 5's art half. NO match at any record x derived scale x either end ->
  the lane SPRITE route is CLOSED honestly (a fourth sweep is then forbidden the
  way the 7th .shp sweep is) and the row reduces to PORTING THE HIT TARGET ONLY,
  which is portable today: hit-rect law 0x1a3b8/0x1a44c (scale = float(int
  DWORD[item+0xf]) * [0x3a9], inclusive bbox vs WORD[item+0x27]/[+0x29],
  backward iteration so the last-drawn item wins) on top of the dropline law
  tSYS2-LANES-P already ships; start from sysHoverHit in ui/sysview.cpp (D44
  item 4 shipped lane hover text + a +-4px band) — do NOT rebuild the hit-test.
DO NOT: re-assert "lane items are spriteless by design" (measured negative,
REFUTED-ROUTES tSYS2LANES-2 entry amended); re-run footprint/mask matching
(useless on near-black, witness4 scored 0.86 AND 0.75 on the same disc); or try
to read msg 0x326's handler statically (queue row (1) owns that, and it needs
live RAM).
  ORDERING RATIONALE: D44 item 5 is a live user-reported defect and outranks
offline census work; this is ONE witness script over an existing capture,
whereas the msg-0x326 handler needs a live-RAM capture against the running ring
(queued next). The alternative queue rows are larger features.
CONCURRENT-WRITER HAZARD (measured 2026-12-08): a second hermes session
(resumed 20261022_024226) clobbered this block at 14:47:59. Default: write
STATE.md and COMMIT IN THE SAME BREATH, then verify with
`git show HEAD:docs/STATE.md | grep tSYS2LANES` — if gone, re-apply and
commit again. See docs/BLOCKED.md.

## QUEUE (flat — one row per task; the row under NEXT ACTION is the assignment)
## Standing rule: user-reported defects outrank offline census work. Superseded
## queue rows are DELETED, never nested below the live one — git history is the
## archive (nesting is what grew STATE.md to 925 KB). Finished-work history:
## docs/LANDED-ARCHIVE.md — grep it there, not in STATE.md.
(1) tSYS2-ROWCLICK (D44 item 6) — clicking a planet ROW navigates nowhere AND
    blanks ALL right-hand button art. Reproduce first; the blanking is the
    clue (button-layer state corruption). The row-click SELECT law + 84-px
    row-band hit law + detail-mode repaint are already measured
    (tSYS2-A/tSYS2-DETAIL), so compare port behaviour against those rather
    than starting cold.
(2) tSYS2-BG2 (D44 item 7) — background art incomplete: galaxies/nebulae
    pictures missing (star behaviour under camera confirmed correct by the
    user). The background-star work tSYS2-BG BG-2/BG-3 residues are the base.
(3) tSYS2-SHIPART (D44 item 8, REPEAT DEFECT — prior fix it568 did not take in
    the shipped build) — orbital-square "ship" project STILL shows Orbital
    Missile Base art. Reproduce from the PUSHED build first; if it568 fixed a
    different surface, find the one the user sees.
(4) tSHIPYARD-PHASE (PHASE, the biggest item; user: "this needs all the work.
    Let's kick off a loop series to map this one out - UI, framing, art,
    buttons, etc"). Known broken: NO hull-type selection at all; module
    placement likely absent; some upper-right buttons have correct art but
    their dropdowns offer UNRESEARCHED modules (research-gate the option
    lists). Derive the whole screen from RE the way tSYSSCR did the system
    screen: window-class + shape-family census FIRST (windows.txt + the shape
    libs), then framing, the hull selector, the module grid + placement law,
    the research-gated option lists, buttons, cost/stat readout. Break it
    into tSHIPYARD-1..N, one law per row. OQ-019 (per-ship design model)
    owns the data side.
CLOSED — DO NOT RE-RUN: tSYS2-HOVER-PORT (D44 item 4 CLOSED AT MEASUREMENT
+ PORTED 2026-12-08 — hover text + hit-test + fixed (265,442) anchor shipped,
docs/re/_wip_tSYS2HOVER.md F10; the remaining hover seams H1/H2/H4 are named
IN the OQ-SYSSCR row, re-deriving the law is re-treading); tSYS2-PLANETART
(D44 system item 1 closed at measurement + PORTED 2026-12-08 — field planet
art = planets.shp rec 5*TYPE+SIZE at scale 0.25, witness fit 39.8% vs 21.3%
runner-up, docs/re/_wip_tSYS2PLANETART.md F10..F13; re-deriving the
record/scale law is re-treading); tADJ-AI-ONSET (closed-as-NEGATIVE in the
LANDED history: full-corpus profile 232 dirs / 68 turn-transitions, the 134
arm-item adds are scenario RELOADS not builds, arm-A threshold 18 stays on
disasm 0x3fa58/0x3fa66 + W3 pins, docs/re/_wip_tADJAI.md W5.0/W5.1);
tABIL-EVENT (D44 item 2, closed at measurement 2026-12-07 — the vendor's
FreeResearch body 0x4414e writes ONLY progress := cost and the completion +
event00 notice run on the next research tick; the port now defers
identically, docs/re/_wip_tABILEVENT.md W1..W7); tWARN-PUSH5 (the five
compile warnings, commit a67bb6aa, zero-warning build verified).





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

LANDED tSYS2LANES-3 2026-12-08 (D44 ITEM 5: THE LANE ITEM IS NOT SPRITELESS —
THE PREVIOUS ITERATION'S PREMISE IS REFUTED BY ITS OWN CALL SITES; msg 0x326 IS A
VIRTUAL DISPATCH; NOTHING CLOSED, ROW STAYS OPEN).
  SITTING CHECK FIRST: live-timeline.jsonl tail (last 8 MB) = turn 1086 only,
  ZERO USER: lines — the idle rig re-banking, not new play. r1_t85g_sitting.py
  correctly NOT run; the assignment stood.
  READ (A) ANSWERED, AND IT REVERSES THE PREMISE (docs/re/_wip_tSYS2LANES-F20.md).
  The builder 0x1ce1c is an ACCESSOR: class in EBX, record in CX, and
  0x1ce4d `mov dx,[edi+edx*2+0x19c6]` resolves slot = WORD[obj+0x19c6+2*class];
  0x1a270 then stores WORD[item+5]=slot (0x1a318) and DWORD[item+7]=record
  (0x1a321). The LANE call site 0x1d638 passes CLASS 2 with record = lane+0x23&3
  (0x1d612..0x1d627: bit0 -> +1, bit1 -> +2), and the class->library map is
  batfx.txt's line order via config key 1000 (loader 0x1ae05..0x1ae5f — 982
  parses the COUNT, 1000 each NAME, correcting F12): line 2 = data\lanes.shp,
  which has EXACTLY 4 records = the selector's domain. SO THE LANE ITEM CARRIES
  A lanes.shp SPRITE. F19's "deliberately spriteless" lead was an INDEXING ERROR
  of mine: the forced WORD[item+5]=0xffff at 0x1d3e1 is item[0] (kind 6), which
  never reaches the builder — esi advances +0x35 at 0x1d3f0 and again 0x1d406, so
  the 0x1d434 builder call acts on item[2] (kind 0 = THE STAR, class 1 = suns.shp,
  record WORD[system+0]). INDEPENDENT CROSS-CHECK that pins the whole class map:
  the planet call site 0x1d460 passes class 0 with record 5*TYPE+SIZE
  (0x1d4cf/0x1d4d4, bound <0x37) — the builder side re-derives the CLOSED
  tSYS2-PLANETART record law from a different direction.
  AND NOTHING IN THE PRODUCER/UPDATER SKIPS THE BLIT
  (docs/re/_wip_tSYS2LANES-F21.md S1/S2): the gate is item+0x33 bit3, then bit2,
  then slot==0xffff (0x1a575/0x1a585/0x1a5a7), and writes to [reg+0x33] inside
  0x1a000..0x1e000 are ONLY 0x1d3b8 (clear all), 0x1d52f (clear bit0), 0x1d662
  (set bit0) and the producer tail &= 0xfb. SCOPE HONESTLY BOUNDED: 23 further
  `or BYTE [reg+0x33],N` sites live at 0x178c7..0x19f1f (t429 attributes those to
  the batmode.cpp battle-control window — same offset, different class) and
  whether any touches a system-view item is UNMEASURED, so this is a
  producer/updater-scope law, not a whole-image law. Scale is not an excuse
  either: the only item+0xf writers in range are 0x1c349 (=0x10000) and 0x1c77d
  (clamp(dist)*[item+0xb], else-branch clamp 32768.0) and the kind-3 arm 0x1c607
  flows into the latter.
  WHAT THIS DOES TO F19: its PIXEL MEASUREMENT STANDS (no record of
  lanes/suns/nebulae/planets.shp covers the disc's 27 fg indices at the ASSUMED
  scale 0.250) — what falls is its INTERPRETATION. Three named holes carry the
  row: P1 lanes.shp rec0 (58x58 canvas) was never tested though lane+0x23&3==0
  selects it; P2 the witness guessed scale 0.25 instead of deriving it from the
  stub distance (F15 |T| 2022.8..2371.9); P3 the blit anchors at the PROJECTED
  STUB POINT WORD[item+0x25/0x27]>>16, which per F14's dropline geometry may be
  the streak's BOTTOM end, not the top end probe5 solved for.
  READ (B) BOUNDED, NOT SOLVED: msg 0x326 is a VIRTUAL dispatch — 0x56ca4
  resolves [0x7a35c + edx*12 + 4] (edx = the caller's [[win+0xab]+0x41], NOT the
  ecx arity — an earlier reading of ecx as the index is corrected) and calls
  vtable slot 2 ([target+0xa7]+8). The target table is RUNTIME-REGISTERED BY
  NAME (0x3aaf9..0x3ab1f loop -> 0x56ce4, name-compare helper 0x7892a, 0x400-entry
  bound; the 5 template dwords at 0x66e8 are packed call args, not pointers), and
  the 4-byte literal 0x326 occurs at exactly 7 sites with ZERO dense 4-stride
  runs = no jump table anywhere. So the EFFECT needs a live-RAM read; NO
  lane-click behaviour may be guessed. The click CONTRACT is portable: gate on
  click-mode [win+0xb7] in {2,3} (0x1bae1/0x1bae6), clear it (0x1bafb), send
  msg 0x326 arity 4 with the lane record, then rebuild 0x1d39c + repaint 0x1d7dc.
  The sibling planet leg 0x1ba71 sends the SAME msg with arity 2 => 0x326 is a
  generic map-object message discriminated by arity, not a lane message.
  LEDGER: honest negative, NO row closed (strict-close). REFUTED-ROUTES
  tSYS2LANES-2 entry AMENDED in place — the footprint/mask-match ban STANDS, the
  "spriteless by design" inference is withdrawn so a later session cannot re-
  derive it from the archive. NEXT tSYS2-LANES-4 = the one witness re-run with
  P1+P2+P3 corrected, plus a decision rule that ends the sprite route either way.
LANDED tSYS2LANES-2 2026-12-08 (D44 ITEM 5 LANE SPRITE: THE "DRAW lanes.shp AT
THE DROPLINE'S FAR END" ROUTE IS REFUTED BY PIXEL EVIDENCE; THE CLICK MESSAGE
IS MEASURED; NOTHING CLOSED, ROW STAYS OPEN).
  SITTING CHECK FIRST: live-timeline tail = 13 rows, ZERO USER: lines, all turn
  [1086] — no new sitting, r1_t85g_sitting.py not owed, assignment stood.
  WHAT WAS PROVEN (all cited, docs/re/_wip_tSYS2LANES.md F17/F18/F19):
  1. lanes.shp IS batfx table index 2 (extracted/ascend00/batfx.txt line 7 =
     "data\lanes.shp") and holds 4 records: rec0 58x58 canvas, recs 1..3
     118x119 CONTENT by the bbox-difference dims law, whose row-RLE walk
     consumes the directory span EXACTLY (11151/11151, 9149/9149, 9951/9951)
     while the u32 pair at rec+0x10 overruns (that pair is the R/B corner, not
     dims — my first matching attempt read it as dims and produced a false
     negative). scripts/tSYS2LANES2_lanesshp.py.
  2. THE RENDERER DOES HAVE A LANE SHAPE ARM: fn 0x1a4f8 kind-3 arm 0x1a6d8,
     gated on WORD[item+5] != 0xffff, shape slot item+7, scale dword item+0xf.
     HIT RECT 0x1a3b8/0x1a44c: scale = float(int DWORD[item+0xf]) * [0x3a9],
     four inclusive inequalities scale*bbox.left/right + WORD[item+0x27] (x) and
     [item+0x29] (y), iterated BACKWARD (0x1a3da) so the last-drawn item wins.
     Same scale law as planets (tSYS2PLANETART F2/F5).
  3. THE CLICK: BatModeWnd mouse handler 0x1b91c re-hit-tests the painted list
     (0x1bdb4 -> 0x1a3b8, result -> [win+0xaf]) and dispatches BY KIND: ship 2
     at 0x1b9f6, planet 1 at 0x1ba45, LANE 3 at 0x1bad3 -> 0x1baea sends
     msg 0x326 with ecx=4 and push [item+1] = the lane record, to
     [win+0xab]+0x41 (0x56ca4). The handler's BODY is unread = the named seam.
  4. THE REFUTATION (F19, the iteration's real result). The t338 capture
     work/r1/dbg-t338-20261107-224027/10_state16_screen.png is a TRUE
     PALETTISED frame: 203 distinct screen colours, 203/203 EXACTLY present in
     game.pal under (v<<2)|(v>>4) (L1 distance 0 for all 203). A vendor blit
     copies palette indices, so a sprite's indices must be a SUBSET of its
     source record's. The 28x29 disc at probe5's solved streak top (141,170)
     carries 27 foreground indices over pal-0; NO record of lanes.shp (best
     rec2 26/27), suns.shp (14/27), nebulae.shp (24/27) or planets.shp (26/27)
     covers them, and the size-matched lanes.shp rec2 template reaches only
     21.6% exact-index agreement at scale 0.250 over 686 painted px (rec1 2.1%,
     rec3 0.5%). So the 118x119 @0.25 = 29.75 px size coincidence is a
     coincidence: NO system-view sprite library paints that disc.
     scripts/tSYS2LANES2_witness{,2,3,4,5}.py.
  5. METHOD NEGATIVE worth keeping: footprint/mask matching CANNOT identify a
     sprite on this background — witness4 scores lanes.shp 0.86 AND nebulae.shp
     0.75 on the same disc because a near-black background makes a sparse mask
     agree with anything. Palette-index provenance (witness5) is the test.
  6. THE LEAD THAT REPLACES IT: the item-array initialiser 0x1d39c..0x1d482
     clears BYTE[lane+0x33] for EVERY lane each pass (stride 0x35, count
     [edi+0x1d2e]) so lane+0x33 is PER-FRAME state, and builds the array's
     FIRST item as kind 6 with WORD[+5] FORCED to 0xffff (0x1d3d8/0x1d3e1) =
     deliberately spriteless. Builder call sites 0x1d434 / 0x1d460.
  NO PORT SHIPPED this iteration (no measured behaviour to ship); no rewrite/
  src change, so no CHANGELOG line. Ledger: OQ-SYSSCR carries the tSYS2-LANES-2
  negative; docs/REFUTED-ROUTES.md gains the lane-sprite-at-the-stub negative.

LANDED tABIL-USE-2 2026-12-08 (D44 ITEM 1 ABILITY-DIALOG CORRECTION SHIPPED:
THE VENDOR'S CHARGING DIALOG IS A STATE MACHINE — OPEN SHOWS BOTH BARS, THE
NOT-READY USE PRESS COLLAPSES IT TO ONE "OK" BAR; THE PORT NOW MATCHES; SUITE
852/0, MUTATION 3/3, GATE GREEN).
  SITTING CHECK FIRST: live-timeline tail 40 MB = 1687 obs rows ALL turn 1086,
ZERO USER: lines — no new sitting, r1_t85g_sitting.py not owed, assignment
stood.
  THE SEAM THE PREDECESSOR LEFT ("is [win+0x67]+4+0x20 the drawn bar? is
Cancel suppressed or relabelled?") CLOSED OFFLINE, NO CAPTURE RIG NEEDED
(scripts/tABILUSE2_bar{,2..13}.py, law docs/re/_wip_tABILUSE2.md W1..W6):
[obj+0x67] is the CHILD-WINDOW POINTER ARRAY (alloc 0x30c5a after MOV EBX,0x50
= 20 slots; append 0x30c8a; stride-4 walk to 0x50 at 0x26fb0). The helpwin
child loader (helpwin.cpp strings 0x845a8) builds ONE CHILD PER `button`
RECORD: keyword 'BUTTON' 0x845a1 advances the child index (0x3443a ADD
[EBP+0x72],4 / INC [EBP+0x66]), 'TITLE' 0x845b7 sprintf's child+0x20 (0x344a4
— THE LABEL SLOT THE HANDLER OVERWRITES; slot identity now MEASURED, the WIP's
[inferred] step closed), 'MSG' 0x845c3 writes child+0x47 (0x3450f), 'PANE'
0x845cd sscanf's the rect into child+8/c/10/14. So help abil19's
`Use^Ability msg 1`/`Cancel msg 0` ARE children [0]/[1]. THE NOT-READY LEG
0x37bc5 DOES THREE THINGS: WM call 0x56ca4(child[0]+0x41, mode 2) HIDES
child[0] (vtable+8 state call; mode-2=hide inferred, corroborated by the
witness showing ONE bar), strcpy static id 0x1e "OK" into child[1]+0x20 (the
survivor's title), rebuilds the countdown into records[2] text, repaints
0x37c78. THE OPEN PATH 0x37b14 NEVER PROBES READINESS (full disasm: sprintf
abil%02d + loader 0x33f40, no 0x43b50 call, no child hiding) — so the dialog
OPENS WITH BOTH BARS and the collapsed OK state is REACHED BY PRESSING Use
while not ready. THE USER AND THE tABIL-USE CLOSE WERE EACH RIGHT ABOUT A
DIFFERENT INSTANT; the screenshot is the post-press state. RESIDUAL SEAM
(recorded, not guessed): the msg-50-param1-1 FIRE sender is unmapped
(windows.txt gives BOTH ABILBUTTONs SENDMESSAGE 50 SENDPARAM1 0; the helpwin
msg keyword writes child+0x47 with no param keyword) — the port keeps the Use
face as the ready-fire control (the D43-shipped, playtest-confirmed surface).
  PORT (rewrite/src/ui/abilitylaw.h + ui/ui.cpp): abilityCollapsed session
flag — SET by a not-ready Use press (the msg-1 leg probes first, exactly like
0x37bab), CLEARED on every open (0x37b14 rebuilds children); while collapsed
the msg==1 face is not drawn (slot reserved — hiding a child does not slide
the survivor) and the survivor's LABEL becomes "OK" via abilityFaceLabel (a
LABEL change, msg stays 0); every press while collapsed dismisses without
firing and without the abresNN panel; a READY press still fires (0x37cad path,
tRES23 unchanged). abilityFaceVisible relabelled from DEVIATION to VENDOR LAW
keyed on the collapse state, NOT raw readiness; hit law renamed
abilityButtonHitGated. THE OLD PORT WAS WRONG IN THE OPPOSITE DIRECTION AT
OPEN TIME (it hid the Use face on every charging open — the vendor shows it
until pressed).
  PINS: test_abilitygate_tabiluse.cpp rewritten to the state machine
(visibility = collapse NOT readiness; survivor label "OK", msg unchanged;
collapsed fire-slot hit == dismiss never msg 1; slot positions unmoved; table
untouched 14 charged blocks; wiring pins: draw AND hit both run
abilityCollapsed, the msg-1 press probes readiness before deciding). MUTATION
3/3 CAUGHT: abilityFaceVisible->always-visible (2 fail), abilityFaceLabel->
never-relabel (2 fail), hit-call arg hardcoded true (1 fail). Suite 852/0,
zero warnings.
  LEDGER: OQ-ABILUI row corrected IN PLACE (the REFUTED tABIL-USE close is
kept below the correction marked SUPERSEDED — its record-array/painter
findings W1..W4 stand; only the "vendor exposes Use while charging" scope is
narrowed to the open state). DECISIONS.md D44 ITEM 1 correction block updated:
the OPEN SEAM ("Cancel suppressed or one relabelled bar?") is CLOSED — answer:
child[0] hidden, child[1] relabelled, no capture-rig screenshot was needed.
CHANGELOG: one player-terms line under 2026-12-08. NEXT: tSYS2-LANES (queue
row 1 — the remaining user-defect rows above it all landed this cycle).

LANDED tSYS2HOVERPORT 2026-12-08 (D44 SYSTEM ITEM 4 HOVER POPUP SHIPPED: THE
SYSTEM SCREEN NOW SPEAKS THE VENDOR'S OWN HOVER TEXT — LAW CLOSED AT
MEASUREMENT tSYS2HOVER THE SAME DAY; THIS ITERATION PORTED IT; SUITE
848->851, MUTATION 3/3, GATE GREEN).
  SITTING CHECK FIRST: live-timeline.jsonl tail 120 MB = 5063 obs rows ALL
turn 1086 (wall 01:48..15:31), ZERO USER: lines, zero turn transitions — NO
new sitting, r1_t85g_sitting.py not owed, assignment stood.
  PORT (rewrite/src/ui/sysview.{h,cpp} + ui.cpp): sysHoverHit = the vendor
0x1a3b8 backward-iteration law mapped onto the port paint order (reverse
paint = planets > sun > lanes, 0x1a3da topmost-wins); PLANET hit = the DRAWN
sprite bbox (blitShapeScaleF dst law, scale sysFieldSpriteScale(zs),
INCLUSIVE ends per 0x1a44c..0x1a4e3), no-sprite fallback = the DECLARED
radius-9 circle (kind-5 arm of the OTHER hover lists, F7 — declared, never
cited); SUN = the drawn 12-px glow disc as a 25x25 box; LANE = +-4 px band on
the dropline SEGMENT (SEAM H1: the vendor bbox scale constant sits at image
offset 0x3a5, BELOW the restored obj0 base 0x14bb0 — unreadable offline, the
4 px is NAMED not measured). sysHoverText = static.txt ids 3/4/5/8/9/10
verbatim: 'Sun <star>' ink 0xf3 / 'Planet <name>' + line2 'Owned by <race>'
ONLY when owned (0x1db76 je-tail = the Highbeam II witness) ink 0x13 (the
census race-0 value of 0x13+4*T18, t9M) / 'Star Lane' + ' to <far star>'
ONLY when starSelectableBy(far, player) — the 0x1dd9a gate reads the
ENDPOINT STAR's +0x17 twin = the OQ-026 starSelVis_ map, NOT the lane mask
(this mapping is the one [inferred] step in the law; the gate FIELD is cited,
its port twin is inferred) / no hover = NO text (0x1d984 jmp). SEAM H4
honoured: 'Red Link' NEVER emitted (no port lane-red field). SEAM H2
honoured: ships draw nothing (OQ-019 name gap). WIRING: SDL_MOUSEMOTION in
kBatModeWnd re-hits EVERY event (vendor 0x1bb1a re-runs the builder per msg),
change-only printf 'ui sysview hover <kind>'; drawn at kSysHoverTextAnchor =
(kBatModeWnd.x1-200, y1-30) = (265,442) FIXED, line 2 +kPopupLinePitch,
left-aligned, NO frame (F8); ink via chromePaletteArgb (0xf3 white / 0x13
green). The invented '[yours]/[other]/[neutral]' star line at (x0+6,y1-34) is
REMOVED (F8: no vendor counterpart at that anchor). LaneDrop gained lane/
farStar fields for the appendage. RESET to None on every entry into state 16.
  PINS: sysview_hover_text/_hit/_wiring_tsys2hover (string law incl the
unowned no-line2 case + never-'Red Link', visibility gate both arms, ink law,
inclusive bbox corners, topmost-wins overlap, segment-not-line lane band,
anchor constants, wiring order + the removed line's absence). MUTATION 3/3
CAUGHT: lane-gate->true kills the bare-'Star Lane' arm; owned-always kills
the 2 unowned checks; forward iteration kills topmost-wins. Suite 851/0,
zero warnings, gate green (GATE_EXIT=0), ledger audits OK.
  WIRING-PIN COLLATERAL (a LESSON worth keeping): two EXISTING substring-
window wiring pins broke on the new ui.cpp insertions — starclick_wiring's
700-char window (the entry-reset line pushed its `else` to offset 753;
widened to 800, reason noted in the test) and rowclick_wiring's
FIRST-OCCURRENCE anchor 'const auto dots = systemOrbits(camp, selected,'
(my motion-leg copy shadowed it; renamed the local hdots). RULE: before
adding a ui.cpp call site whose text could match a pinned anchor string,
grep the tests for the anchor, or name the local differently.
  LEDGER: the OQ-SYSSCR hover paragraph updated from 'PORT NOT SHIPPED' to
PORTED with the seams that REMAIN open (H1 band width, H2 ship text, H4 lane
red flag, lane CLICK targets -> queue row tSYS2-LANES). CHANGELOG: two
player-terms lines under 2026-12-08. NEXT: tABIL-USE-2 (the ability charging
correction — a user defect AND a wrong close standing in the ledger).

LANDED tSYS2HOVER-LAW 2026-12-08 (D44 SYSTEM ITEM 4 HOVER POPUP: THE VENDOR
LAW IS CLOSED AT MEASUREMENT; THE PORT IS THE REMAINING HALF — ROW STAYS OPEN).
  SITTING CHECK FIRST: live-timeline tail 60 MB = 2531 obs rows ALL turn 1086,
  wall-clock autosaves 09:31..09:44, ZERO USER: lines, zero turn transitions
  since t1086 began — NO new sitting, r1_t85g_sitting.py not owed, assignment
  stood.
  THE TEXT LAW IS NOT NEW STRINGS — it is static.txt ids 3..10 (getter law
  aicode.md S2h CLOSED: getter(n) = nth quoted string of
  extracted/ascend00/static.txt; a raw grep of the restored image for
  'Star Lane'/'Red Link'/'Owned by' returns ZERO hits, which is why the first
  probe of this task looked like a dead end). All five user witnesses are the
  same five strings: 'Sun %s'(:22) 'Planet %s'(:25) '\nOwned by %s'(:28)
  'Star Lane'(:37) 'Red Link'(:40) + ' to '(:43).
  BUILDER fn 0x1d7dc (20 rel32 callers in the system-window family), kind
  table at IMAGE 0x1d840 = {0x1d989 sun, 0x1db4f planet, 0x1dc1b ship,
  0x1dcfd lane, 0x1d9ab tail, 0x1d9ab tail} — the cs:0x8c90 jmp at 0x1de4f is
  the SAME table (cs base = code-obj start 0x14bb0, aicode.md S2g-correction).
  PLANET arm 0x1db76 `cmp BYTE[planetRec+0x57],0xff / je tail` = AN UNOWNED
  PLANET DRAWS NO SECOND LINE (the 'Planet Highbeam II' witness); owned ->
  '\nOwned by ' + race name from the stride-57 table 0x74590 indexed by
  BYTE[0x12e17+494*idx], INK 0x13+4*T18[owner] (0x1dbf5..0x1dc13 — same
  arithmetic as the CLOSED tSYSSCR-9L list-row ink law). LANE arm 0x1dd33
  `test BYTE[lane+0x23],1` OVERWRITES 'Star Lane' with 'Red Link', then the
  endpoint-visibility gate 0x1dd9a (`test BYTE[endpoint+0x17], 1<<ds:0x7458e;
  je tail`) skips ONLY the ' to <star>' appendage — the lane name still
  draws, which is exactly the user's bare 'Star Lane'/'Red Link' witness.
  DRAW 0x1d9ab stages through the text drawer 0x2fb38 (newline split 0x2fbf8,
  ink byte -> stub+0xf3 at 0x2f914 with the -1 -> 0xf3 default 0x2f904) at
  FIXED (win.x1-200, win.y1-30) = (265,442) for BatModeWnd 7,7,465,472, flags
  0 = LEFT-aligned, NO FRAME STAGED ANYWHERE IN THE PATH; no hover -> 0x1d984
  `jmp 0x1d9e8` skips the staging entirely = NO TEXT.
  HOVER HIT-TEST fn 0x1bdb4 (window-msg handler 0x1b91c, u32 refs 0x6d5e9 /
  0x6f663) -> 0x1a3b8 on the PAINTED display list (win+0x1d36 — the SAME base
  the renderer 0x1a4f8 paints at 0x1d893/0x1d8a7/0x1d92d: what is drawn IS
  what is hoverable, one list, no separate table), iterated BACKWARD (0x1a3da
  dec edi / sub esi,4 = topmost/last-drawn wins), RECT arm inclusive
  scale*bbox + projected point (0x1a44c..0x1d4e3), kind 4 NEVER hoverable
  (0x1a447), kind>=9 asserts; the kind-5 circle arm d2<=0x50 belongs to the
  OTHER two lists, NOT the system field (the system-field builder 0x1d39c
  emits kinds 6/0xff/0/1/3/2/4 only — so the port's radius-9 circle is NOT
  this law, it stays a DECLARED no-sprite fallback). HOVER STATE [win+0xaf]
  item / [win+0xb7] mode / [win+b3] previous; every hover msg re-runs the
  cursor setter 0x1be10 THEN ALWAYS the text builder 0x1d7dc (0x1bb1a) — the
  text is redrawn per event, anchored. windows.txt state 16 has NO
  tooltip/popup window class (full STATENUMBER 16 window list read:
  BatControlWnd/BatListWnd/BatModeWnd + 8 console buttons) — the 'popup' is
  bare text on the field.
  SEAMS LEFT OPEN (named, not invented): H1 the hit-bbox scale constant lives
  at IMAGE OFFSET 0x3a5, BELOW the restored obj0 base 0x14bb0, unreadable
  from work/ascend_restored.bin; H2 ship hover text (kind-2 arm builds the
  '<name> POWER/MOVES/INTEGRITY' line at (250,10) — OQ-019 per-ship name
  gap); H4 the lane RED flag (lane+0x23 bit0, ship-in-lane state) has NO port
  model field — the port shows 'Star Lane' only until a lane-red model
  exists.
  NOTHING IN rewrite/ CHANGED (measurement-only, budget stop) so no CHANGELOG
  line and no pin; OQ-SYSSCR STAYS OPEN per strict-close — its closure bar is
  the SHIPPED popup, and the law half is banked docs/re/_wip_tSYS2HOVER.md
  F1..F9 for the port session (NEXT ACTION above).
  HOUSEKEEPING: this session's FIRST rewrite of NEXT ACTION + this block was
  CLOBBERED at 14:47:59 by a concurrent hermes session that committed
  0177b322/07cc2fdb over it (measured: file mtime 14:47:59 vs this session's
  14:42-14:44 writes; git showed STATE.md unmodified vs HEAD while the
  working archive held this session's rotation). Re-applied and committed in
  one breath; docs/BLOCKED.md records the hazard and the default.
LANDED tSYS2-PLANETART-PORT 2026-12-08 (D44 SYSTEM ITEM 1 "THE PLANETS HAVE NO
ART" CLOSED AT MEASUREMENT + PORTED: THE FIELD PLANETS ARE NOW SPRITES, AND THE
OLD 3.7% PIXEL-FIT NEGATIVE WAS A SCALE-RANGE ARTEFACT).
  THE FIT WAS NEVER ABOUT THE RECORD. The tSYS2PLANETART F8 negative probed
  scale [0.45,2.05]; the EFFECTIVE field scale is 0.25, outside it. Three
  measurements (docs/re/_wip_tSYS2PLANETART.md F10..F12): (F10) the 55-record
  size ladder is content 24/38/52/71/95 period-5 (all 55 bboxes decoded with
  the tA1 bbox-diff law, rewrite/src/formats/shp.cpp:165-183; the naive header
  read's 11/18/25/35/47 was WRONG); (F11) the updater clamp [0.5,2.0] at
  0x1c5a3 is real, but the renderer multiplies a PER-ITEM factor AFTER the
  clamp — FMUL [ESI+0xb] at 0x1c767 — so sub-0.5 effective scale is legal
  (16384 = 0.25 in 16.16 fixed); (F12) refitting the witness blob
  (work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png, palette
  extracted/ascend01/data/game.pal) at scale 0.20..0.40 makes planets.shp rec
  39 a STANDOUT: 39.8% exact-RGB vs 21.3% runner-up, and 39 = 5*7+4 = Crell
  II's (terrain 7, size 4) — the SAME record the tSYS2-DETAIL panel fit
  independently from save RAM. scripts/tSYS2PA_scale.py / _scale2.py / _fit.py.
  RECORD LAW (ported): rec = 5*WORD[planet+0x16] + WORD[planet+0x14], bounds
  <55 (assert 0x1d4db); the per-orbit (row,size) pair is drawn PER RECORD at
  world-gen, rng%5 size then rng%11 row (0x23a86/0x23a97), home planet's pair
  overridden from its own record WITHOUT consuming draws (0x23ab4..0x23af1).
  PORT: campaign orbitArtRecord(star,orbit) + seedOrbitArt() on a NEW isolated
  orbitArtLcg_ stream (display-only; the tSYSSCR-18 colonTerrain_ table cannot
  serve — it skips home stars; no existing stream advances so gate 3l
  byte-identity holds by construction); ui.cpp field painter blits
  blitShapeScaleF(planets.shp, orbitArtRecord, pos, sysFieldSpriteScale(zs))
  INSTEAD of the owner-colour filledCircle; paint order kept (selection box
  under body, stalk under body); the disc survives ONLY as the active-build
  marker (renderer 0x1a732 gates it on active-build fn 0x39a00) and the no-art
  fallback (vendor 0xffff skip 0x1a5a3); sysview.h kFieldSpriteUnitScale 0.25,
  ceiling 2.0, NO FLOOR. SUITE 844->848 (test_planetart_tsys2pa.cpp P1..P4),
  0 failed, zero warnings; MUTATION: scale 0.25->0.5 kills 7 checks, selector
  +1 kills 284; both reverted, gate green. RESIDUES KEPT OPEN (named in F13):
  R1 fit is 39.8% not exact (vendor sub-1.0 resampler / unread fn 0x5bf71;
  port uses nearest); R3 the SUN gets art by the same law one loop earlier
  (kind-0 item, F4) — NOT ported, queue candidate; R4 fn 0x5bf71 unread.
  SITTING RE-RUN (live-timeline.jsonl re-adjudicated before starting): no new
  events — tail is 84 lines all turn 1086 wall-clock saves (docs/re/raw/
  sitting-20261208-live-timeline.txt); the assignment stood.

LANDED tSYS2PLANETART 2026-12-07 (D44 SYSTEM ITEM 1 "THE PLANETS HAVE NO ART":
THE FIELD-PLANET ART LAW IS NOW MEASURED END TO END, AND THE OLD LEAD WAS THE
WRONG FUNCTION — MEASURED, docs/re/_wip_tSYS2PLANETART.md F0..F9).
  REFUTED THE INHERITED LEAD (F0): fn 0x2c150..0x2ceb0 (tSYSSCR-8 "loop B", the
  1/3-scale scaled-blit loop the previous assignment named as the field-painter
  candidate) has NO ENTRY POINT. Ghidra has no function there; a whole-image
  scan of work/ascend_restored.bin (scripts/tSYS2PLANET_xref.py,
  tSYS2PLANET_xref2.py) found ZERO E8 rel32 calls and ZERO u32 pointers (raw or
  P0=0x1bf450-relative) to 0x2c150/0x2c156/0x2c385. The pointers that do land in
  that range are mid-function or relocation noise in the object-header region
  below code start 0x14bb0. THE FIELD PAINTER IS NOT THERE.
  THE FIELD PAINTER IS fn 0x1a4f8 (F2), the display-list renderer tSYS2LANES
  F8/F10 already names (list win+0x1d36, called 0x1d92f). Its shape arm
  0x1a6d8..0x1a707 blits a per-item SCALED .SHP record; branch read CORRECTED
  here: 0x1a5b3 cmp BYTE[item],8 / JNZ 0x1a6d8 means kind 8 FALLS THROUGH to the
  leader lines and 0x1a6d8 is the NON-kind-8 shape arm (tSYS2LANES F8 had this
  backwards). WORD[item+5]==0xffff skips the blit (0x1a5a3) = "no art".
  THE ART LAW, four cited legs (F4/F6/F7/F9 + F5 + tA1 F2):
    slotfile = batfx.txt NAME-TABLE index; entry 0 = "data\planets.shp". The
      sysview window loads all 81 names at 0x1ad37..0x1aef6 (open 0x1ad96,
      count -> [wnd+0x1a8e] 0x1ade9 bounds <100 assert 0x3d9, resolve 0x7739d,
      WORD[ESI+0x19c6] <- slot 0x1ae4c, ESI = obj + 2*i).
    slot     = WORD[wnd + 0x19c6 + 2*slotfile], helper 0x1ce1c read 0x1ce4d,
      bounds-checked against the NAME COUNT at 0x1ce2a (assert 0x62b) — so the
      index is the FILE index, NOT a planet index (F9 corrects F4's phrasing;
      every planet shares the one planets.shp slot and differs only by record).
    record   = 5*WORD[planet+0x16](TYPE) + WORD[planet+0x14](SIZE), assert < 55
      at 0x1d4db. planets.shp IS the matching 11 TYPE x 5 SIZE grid: decoded all
      55 records, content px cycle 24/38/52/71/95 with period 5 (F7) — selector
      and asset layout agree exactly, which is independent confirmation of the
      t427 selector law at a fourth site.
    scale    = clamp(round(16384.0*zoom/z), 32768.0, 131072.0) -> 16.16 in
      [0.5, 2.0], updater fn 0x1bfa4 0x1c5a3..0x1c77d -> DWORD[item+0xf];
      FLOAT[item+0xb]=1.0 per-item multiplier set at 0x1a281.
    blit     = 0x5d5a1(surface, 0x1fc34(mgr 0x9f10c, slot), rec, x, y, 0,
      0x48c44, 0, SX=SY, flags); 0x48c44 CONFIRMED the GIF87a surface descriptor
      (reading it as data yields code bytes 00 50 89 f2 8d 84 24 cc — it is NOT
      a palette table, re-confirming t5's refutation).
    The SUN/star item is built by the SAME helper one loop earlier (kind 0,
    parent [0x43504], same slot table) — one seam covers body and star art.
  NEGATIVE, BANKED NOT PAPERED OVER (F8): the offline pixel fit does NOT confirm
  which (type,size) the witness body is. Against
  work/r1/dbg-tSYSSCR9gB-a1-20261203-024148/79_crell_after.png (blob chroma bbox
  (280,205)-(301,225), 175 px, all 175 exact 6-bit game.pal colours under the
  (v<<2)|(v>>4) law): best exact-RGB over all 55 records x scale 0.20..2.04 is
  3.7% (rec11 @0.52) = noise; best palette-INDEX match >90% miss. Two caveats
  that keep this from refuting the law: the chroma mask kept 175 of a ~360-px
  disc (the dark half falls under the threshold) so the compare was PARTIAL, and
  SILHOUETTE IoU CANNOT discriminate here — all 11 types are the same disc
  outline at 5 sizes (every size-matched candidate scored ~0.48 IoU / 0.92
  coverage). Also NEGATIVE: the measured 25x24 field selection box is NOT
  rec20/rec50 (which are 25x24 but SOLID; the box is hollow, fill 94/600).
  NO PORT CHANGE THIS ITERATION; the law is cited and the port is unblocked —
  NEXT ACTION is the ui.cpp field-painter swap plus pins. Nothing in game/
  touched; no capture run (offline witnesses only).

LANDED tABILEVENT 2026-12-07 (D44 ITEM 2 "NO EVENT POPUP THE NEXT DAY AFTER
USING THE CHAMACHIES ABILITY": THE VENDOR'S ABILITY BODY WRITES ONE WORD AND
THE COMPLETION + NOTICE RUN ON THE RESEARCH TICK — MEASURED; THE PORT NOW
DEFERS THE SAME WAY; OQ-ABILUI CLOSED BOTH ITEMS; SUITE 844/0, MUTATION 4/4).
(1) THE MEASUREMENT (docs/re/_wip_tABILEVENT.md W1..W7, Ghidra on
work/ascend_restored.bin). SA_FreeResearch 0x4414e..0x44189 IS EIGHT
INSTRUCTIONS AND WRITES EXACTLY ONE WORD: read the target WORD[0x76492+2r],
`cmp edx,0xffff / jz 0x4400a` (no target -> exit, charge STILL consumed by the
0x441c9 pre-store + 0x4400a store), compute 75*t, read the restree RUNTIME cost
WORD[0x74744+75t+0x3e] (the same word the tick compares at 0x46c2c), and
0x44182 `mov [ebx+0x764a0],ax` = PROGRESS := COST. NO owned byte, NO seen byte,
NO target clear, NO event post. (2) THE COMPLETION IS THE ORDINARY RESEARCH
TICK FUN_00046aec (SOLE CALLER 0x2502f in the turn resolver FUN_00024f24 —
get_function_callers count 1): tail 0x46c4d owned |= 1<<race, 0x46c5d seen |=
1<<race, 0x46c67 target := 0xffff, 0x46c75 progress := 0, PLAYER GATE 0x46c7e
`cmp al,[0x7458e] / jnz next`, then 0x46c8f `eax=0x7a35c, ecx=0, edx=0, call
0x55a60` = RING TOPIC 0 = help.txt event00 "%s Science Report: Our researchers
have discovered %s." (Go^to^Research msg 1 + OK msg 0), then 0x46c96 ->
0x46cac = the topic-0x15 first-ship one-shot (gate [esi+0x1d6e]==0, four-flag
test FUN_00046cf0, stores -1). THE NOTICE HAS ONE POSTER IMAGE-WIDE AND IT IS
ON THE TICK — an ability that completes inline can NEVER show it, which IS the
user's defect. THE POPUP IS "THE NEXT DAY" BECAUSE THE TICK DELIVERS IT.
(3) ORDERING MEASURED, NOT ASSUMED: in FUN_00024f24 the research tick call
0x2502f precedes the per-race ability leg (0x25083 AI loop / 0x250a5 own race ->
0x3e6e0 -> 0x3ea54 -> 0x3eb3c), and the human fires from the dialog BETWEEN
turns, so fire -> next tick -> completion + notice == one day later. The port's
ui.cpp calls fireAbilityFor between advance() calls, so deferring the completion
to researchPhase reproduces the vendor ORDER for the human path for free.
(4) THE PORT CHANGE (fidelity, not a deviation): campaign.cpp case
FreeResearch is now what 0x4414e is — `techProgress[o] = runtimeCost(t)` and
NOTHING ELSE (no owned/seen write, no queuedTech clear, no inline completion
event; the empty-target leg writes nothing at all, per 0x44165). The existing
researchPhase completion leg (0x46c4d/4b/67/75 analog + the tRESEARCH-EVENT
topic-0 event00 post behind the player gate) completes it on the NEXT tick, and
the abres19 "Done. Your research will be complete in one day." panel the confirm
leg already swaps in (tABIL-USE) stays the fire-time feedback — nothing new is
said at the fire site. PINS: tres23_ready_fire_defers_completion_and_the_notice_
arrives_next_turn (fire: NOT owned, NOT seen, target intact, progress == cost,
ZERO topic-0 notices; one advance later: owned + seen + exactly ONE topic-0
notice naming the tech at turn fire+1, star==-1 per 0x46c8f ecx=0); t256 species
pin now expects the tick's "owner 1 researched X" line; test_seenbadge_tsysscr12
seenTech-writer census 3 -> 2. SUITE 844/0 ZERO WARNINGS; MUTATION 4/4 CAUGHT
scripts/tABILEVENT_mutate.py (M1 inline completion restored, M2 progress write
dropped, M3 target cleared at the fire site, M4 notice leg dropped -> exactly
the D44 regression pin), md5-verified restore 25f281543dd1a47c7e5349b258d0f5b6.
(5) A DOC CLAIM IS REFUTED AND CORRECTED IN PLACE: the tSYSSCR-12 S6 note
("FreeResearch tail sets BOTH bytes / 0x4414e-tail pair law") is WRONG — 0x4414e
writes one word, so rec+0x4b SEEN has exactly TWO port writers (completion
0x46c5d + grant 0x46f64), matching the vendor census. research.md S19 and
ships.md S75 corrected. VISIBLE UPSHOT: the research-tree NEW badge (frame 3,
sole reader 0x4843d) now arrives for an ability-completed tech on the SAME tick
as a normal completion instead of at the fire instant.
(6) LEDGER: OQ-ABILUI CLOSED on BOTH D44 items (item 1 tABIL-USE as a CITED
DEVIATION, item 2 tABILEVENT as fidelity); the OQ-RESEARCH residue F11 is
CLOSED by (1)-(4) and seam S5 by tABIL-USE. ledger_audit + ledger_index_check
both OK (rows=20 closed=18 open=[OQ-016,OQ-019]; OQ-ABILUI is a D-group row the
numeric auditor does not index). docs/DECISIONS.md carries the user-facing
write-up under D44 (no decision needed — this one matches the vendor).
(7) RESIDUE (named, player-invisible): the port runs abilityPhase BEFORE
researchPhase inside one advance(), so an AI-row FreeResearch completes one
tick earlier than the vendor's tick-then-ability order; notices are
player-gated (0x46c7e) so nothing observable differs. DO NOT reorder the phases
without re-measuring the ForcePeace/BlockStarLanes-vs-combat order documented
in docs/re/abilities.md "Turn order".
(8) HARNESS: the Ghidra MCP is live on 127.0.0.1:8089 with ascend_restored.bin
(decompile_function / disassemble_bytes / get_function_by_address /
get_function_callers all worked); tool_call accepts ONE local tool per call, so
parallel Ghidra reads must be separate tool_call entries. get_function_by_
address(0x46c4d) returns the ENCLOSING FUN_00046aec — the completion tail is
not its own function, so read raw ranges with disassemble_bytes. run_tests
takes a substring filter arg (tests/main.cpp t295).

LANDED tABIL-USE 2026-12-07 (D44 ITEM 1 "DON'T SHOW THE USE BUTTON WHILE
CHARGING": THE VENDOR DOES SHOW IT — MEASURED; THE FIX SHIPS AS A CITED
DEVIATION BUILT FROM THE VENDOR'S OWN SUPPRESSION MECHANISM; SEAM S5 CLOSED;
NEW LEDGER ROW OQ-ABILUI OPEN ON D44 ITEM 2; SUITE 838->844/0 ZERO WARNINGS).
(1) THE MEASUREMENT (docs/re/_wip_tABILUSE.md W1..W6, work/ascend_restored.bin
via Ghidra + raw disasm). THE DIALOG IS A PARSED RECORD ARRAY: loader
FUN_00034148 builds 10 records of stride 0x1b at window-record+0xc95 (zero-init
loop 0x34155..0x34168 zeroes [obj+0xcac+0x1b*k] k=0..9 = field +0x17;
0x10e/0x1b == 10 exactly). Record layout from the loader's own writes: +0 TYPE
(0 text / 1 button), +1/+3 shorts, +5 text ptr, +9 short, +0xb style ptr, +0xf
flag word (|=1/2/0x10/0x20), +0x13/+0x15 position shorts, +0x17 next-link
(0x349ce writes -1, bumps obj+0xdab). THE PAINTER FUN_00034a04 walks it (ADD
EBP,0xc95 @0x34bcd; advance ADD EBP,0x1b @0x34cec; bound obj+0xda3) and
DISPATCHES ON THE TYPE BYTE: 0x34bfb MOV AH,[EBP]; AH==0 text draw
0x34c02..0x34c43 (x=WORD[rec+0x13] y=WORD[rec+0x15], text [rec+5], font table
0x6fd44, CALL 0x5caac); AH==1 button draw 0x34c48..0x34ccc (flag [rec+0xf]
bit1 = centring branch, CALL 0x2fb38 — NO state/disabled operand ANYWHERE in
the button path, so A GREYED BUTTON DOES NOT EXIST in this engine); AH==2 ->
0x34cce CMP AH,2 / JZ 0x34ce4 = DRAW NOTHING, falling into the loop tail so the
suppressed record STILL CONSUMES ITS SLOT (records carry absolute coords ->
nothing slides); any other type -> 0x34cd3 CALL 0x2a438 EDX=0x1afd parse trap,
so 2 is first-class and intended.
(2) THE ONLY TYPE-BYTE WRITE IN THE IMAGE LANDS ON THE CHARGE-LINE RECORD, ON
THE READY LEG. 0x37bb9 `MOV byte ptr [EBP+0xccb],2`. scripts/tABILUSE_recscan.py
proves uniqueness two ways: disp32 `cb 0c 00 00` has EXACTLY ONE hit image-wide
(0x37bbb), and only THREE stride-0x1b walks exist near the array (0x34176
loader, 0x34ba1/0x34cec painter), none writing a type byte. 0xccb == 0xc95 +
2*27 == records[2].TYPE, and the same handler sprintf's the countdown into
obj+0xcd0 == records[2]+5 == THAT RECORD'S TEXT POINTER (0x37c15/0x37c2b) —
vendor-attested record identity. For a charged block records[2] IS the third
text block, help.txt "It will take %d day%s to amass the energy needed to use
your ability." (abil19 = extracted/ascend00/help.txt 2434..2437; census 14 of
21 abil blocks carry it == exactly the 14 with a msg-1 Use^Ability button; the
7 passives carry neither). The write sits on the READY leg of the 0x43b50 probe
(0x37bb4 CMP EAX,-1 / JNZ 0x37bc5: not-ready rebuilds the line from static.txt
0x1c ""/0x1d "s" with the day count WORD[0x6780+2*ab] - [rec+0x19e]). SO THE
VENDOR HIDES THE COUNTDOWN WHEN READY AND SHOWS IT WHILE CHARGING — THE
OPPOSITE OF HIDING THE BUTTON. SEAM S5 (abilitylaw.h "what +0xccb=2 paints is
unmapped") IS CLOSED BY THIS.
(3) NO READINESS GATE EXISTS ON EITHER PATH. Rail press 0x55ffb -> 0x56d1c
"ABILITYWIN" (0x85975) -> opener 0x37b14, no readiness test anywhere on it
(0x55fcb/0x55fd8 gate [EBP+0x48a6]/[EBP+0x48aa], a different branch). Fire arm
0x37c9c CMP EBX,1 / JZ 0x37cad -> `edx=1, call 0x43b50`, return IGNORED
(0x37cb6..0x37cef goes straight to sprintf("abres%02d")+0x33f40), so an unready
press consumes nothing (0x43b82 returns before any write) yet STILL swaps in the
abres19 "Done. Your research will be complete in one day." panel. THAT LIE TO
THE PLAYER is what D44 item 1 reported, now reproduced from code. The help-block
button msg fields ARE msg 50's param1 (abil19 2439..2445 Use^Ability msg 1 /
Cancel msg 0; dispatch 0x37b90/0x37b9c/0x37c9c), which means the bare msg==1
arm at 0x37b9a is the PANEL-PRIME leg (builds the charge line / hides record 2
when already ready), not the button — that is why the countdown is on screen the
moment the dialog opens.
(4) THE PORT CHANGE (a CITED DEVIATION using the vendor's own mechanism, NOT an
invented grey-out): ui/abilitylaw.h gains abilityIsReady(charge,cadence) ==
!(cadence > charge) (the 0x43b7c gate inverted) and abilityFaceVisible(b,ready)
== ready || b.msg != 1, plus abilityButtonHitReady() = the existing hit law with
the predicate INSIDE the walk so a hidden face still consumes its slot (0x34ce4
semantics) and a click on it returns -1 = the vendor's ABILBUTTON0/1
msg-50-param1-0 full-rect dismiss (windows.txt ln2152-2185) — no new click
semantics. ui.cpp draw loop skips an invisible face but still advances
bx += w + 10 (Cancel does NOT slide left); the click path calls
abilityButtonHitReady so draw and hit cannot drift. The parsed table is
UNTOUCHED (panelForIndex still returns Use+Cancel verbatim) and the vendor's own
charge-line cue is UNTOUCHED (draws only while not ready). Net player-visible
effect: while charging the dialog shows the countdown and Cancel only, and the
misleading "Done." panel can no longer appear from an ungated click; when ready,
Use draws and fires exactly as tRES23 pinned. PINS
tests/test_abilitygate_tabiluse.cpp x6 (predicate = the gate inverted incl. the
cadence-0 passive case which satisfies it harmlessly because the 7 passive
blocks carry only OK msg 0; fire face hidden while charging / Cancel never /
result-panel OK never; hit-on-hidden-face -> -1 dismiss while Cancel holds its
own slot in BOTH states; parsed table still carries both buttons + the
14-charged/14-charge-line census; unready fireAbilityFor consumes nothing
0x43b82; wiring pins that BOTH draw and hit consult the predicate). SUITE
844/0, zero compiler warnings.
(5) THE DISAGREEMENT IS ON THE RECORD, NOT BURIED: D44 asked "RE the vendor
button state (gated draw vs disabled draw — derive which)". THE ANSWER IS
NEITHER. Recorded in docs/DECISIONS.md under D44 with the one-line revert
(ui/abilitylaw.h::abilityFaceVisible) if the user prefers vendor-exact
behaviour. This is the first D44 item where vendor fidelity and the user's
request point in opposite directions — expect the same shape again and record
it the same way.
(6) LEDGER: new row OQ-ABILUI opened in docs/OPEN-QUESTIONS.md with item 1
CLOSED AT MEASUREMENT + PORTED, and the row STAYS OPEN on D44 ITEM 2 (no
research-completion popup the day after a Chamachi fire — almost certainly the
OQ-RESEARCH F11 residue: the vendor's FreeResearch sets progress:=cost and runs
the completion (owned/seen bytes + target clear + event00 notice) on the NEXT
research tick 0x46c4d/0x46c5d/0x46c67/0x46c8f, while the port completes inline
at the fire site, so the notice leg never runs). ledger_audit +
ledger_index_check both OK (rows=20 closed=18 open=[OQ-016,OQ-019] — OQ-ABILUI
is a D-group row like OQ-SYSSCR/OQ-PLNSCR/OQ-RESEARCH, which the numeric-row
auditor does not index).
(7) HARNESS NOTES FOR THE NEXT SESSION: (a) the Ghidra MCP is LIVE on
127.0.0.1:8089 with ascend_restored.bin loaded — decompile_function /
disassemble_bytes / get_function_by_address all worked this iteration, so
prefer them over raw capstone and use raw byte-scans only for uniqueness proofs
(capstone 5.0.7 lives in /home/hrethric/tools/revenv/bin/python, NOT the
project .venv); (b) scripts/tABILUSE_recscan.py is reusable for any
"who touches this window-record field" question (disp32 sweep over a field
range + stride-walk finder + string-pool dump) — NOTE its string-pool dump
printed garbage for the 0x1a0d/0x1acd pool addresses: those are POOL INDICES,
not file offsets (the pool->file delta 0x82bb0 from tRES23 applies; do not read
pool indices as file offsets); (c) the sitting check was run and NO new sitting
is owed — live-timeline.jsonl mtime 2026-12-06 21:04 predates the last commit;
(d) STATE.md is at 11 blocks after this landing -> rotate --keep 10 + verify.
(8) MUTATION PROOF 3/3 CAUGHT, md5-verified restore (the first wiring pin MISSED
mutant 3 and was tightened for it — see docs/re/_wip_tABILUSE.md W7: pin the
ARGUMENT `shown->buttons, abilReady,`, not the callee name, and count both live
abilityIsReady call sites). (9) ROTATION HARNESS FIX: rotate_landed.py refused
to run because docs/LANDED-ARCHIVE.md had LOST its "Rotations performed (newest
first):" header line (the tROTATE-1 write dropped it) — restored, and the
script's marker insert moved from the BOTTOM of the marker list to the TOP so
the header keeps the newest-first order it promises. Markers live only in the
header, so this cannot touch block bytes; verify_rotation.py against
/tmp/STATE.pre-tABILUSE.md prints VERIFIED ROTATION OK (10 kept + 1 moved,
archive 181 -> 182 blocks, zero deleted lines in the archive diff).

LANDED tROTATE-1 2026-12-07 (STATE.md CONTROL-FILE ROTATION: 925,029 BYTES ->
56 KB, 191 LANDED BLOCKS -> 10 IN PLACE + 181 IN docs/LANDED-ARCHIVE.md,
MULTISET CONSERVATION PROVEN BLOCK-BY-BYTE; THE D43 PUSH VERIFIED
ALREADY-LANDED (THE STEERING ALARM WAS A FALSE POSITIVE); NO OQ ROW MOVED —
strict-close, open=[OQ-016,OQ-019] unchanged; law docs/re/_wip_tROTATE1.md).
(1) STEP 0 PUSH VERIFICATION — THE STEER'S ALARM WAS A FALSE POSITIVE AND NO
PUSH WAS OWED. `git ls-remote ... refs/heads/main` = 84af3ef vs local HEAD
17ad2c70 looks like a dead mid-flight push, but the two CAN NEVER BE EQUAL BY
CONSTRUCTION: scripts/publish_public.sh runs filter-branch three times (vendor
index strip, ISP-token tree scrub, commit-message scrub) and rewrites
author/committer to Weyland Smith <weylandsmith@users.noreply.github.com>, so
every public SHA is a different history from the private repo. MEASURED THE
RIGHT WAY: fetched FETCH_HEAD tree f92f0620788bd5d6a68df03bb476ad3e94c8ab49 ==
export /tmp/pubpush-tpush5c tip tree f92f0620..., both 954 commits, remote tip
subject == local ad7e3c42 subject. Local HEAD is one DOCS-ONLY commit ahead
(17ad2c70 = the push row's own STATE.md + _wip bookkeeping, written after the
export was cut — same shape as tPUSH4). LAW BANKED: for this repo compare
TREE + commit count + subject, never ls-remote SHA vs local HEAD; a future
"the push died" alarm must re-run this test before pushing.
(2) THE MEASURED SHAPE (why the file was 925 KB): 190 block starts, not the
109 the steer counted — the dominant form is a BARE `LANDED ` line (88) not
`## LANDED` (109), and 8 lines that merely BEGIN with the word LANDED are
wrapped paragraph continuations, excluded only by requiring a 2026-MM-DD date
in the first 110 chars (counting by heading level is wrong BOTH ways). Bytes
295..EOF = 904,183 of the 925,029 were LANDED blocks; the superseded
NEXT-ACTION pile the steer blamed was only 4,203 bytes (tPUSH5 had already
collapsed it to one nesting level). File order is NEWEST-FIRST (8 of 189
date-order violations, all in the tail from out-of-order appends), which is why
the rotation keeps the TOP 10 and refuses to sort — sorting would reorder those
stragglers, and this is a move, not a rewrite.
(3) TOOLING + SAFETY PROOF. scripts/rotate_landed.py enforces, in code: a
lossless partition check BEFORE writing (pre + all blocks == original bytes); a
verbatim check after assembly; a newest-first guard that REFUSES to rotate if
the newest block by date is not inside the kept top-N (catches the write-side
failure mode of appending a LANDED block at the BOTTOM, which would archive
fresh work). IT CAUGHT ITS OWN BUG, TWICE, IN THIS ORDER, AND BOTH ARE FIXED:
  (3a) keep-side inversion — the first draft moved blocks[:N] and kept the
       TAIL, i.e. it archived the 10 NEWEST and kept the 10 OLDEST. Caught by a
       --dry-run printout before any write (STATE.md would have gone to 42 KB
       by discarding current work). STATE.md's own order is NEWEST-FIRST, so
       the kept set is the TOP N; the script now refuses to sort (sorting would
       reorder the 8 date-order stragglers in the tail — this is a move).
  (3b) MARKER ABSORPTION, found by the verifier on the SECOND rotation: the
       first archive layout put each rotation's marker line between block
       groups, but block splitting starts a block at a LANDED line, so
       rotation #1's marker was absorbed into the TAIL of rotation #0's last
       moved block — content preserved, byte-identity broken (verify reported
       "block 10 differs", a TRUE positive, not a false alarm). Fixed by keeping
       ALL marker lines in the archive HEADER, never between blocks
       (scripts/rebuild_archive.py rebuilt the archive byte-verbatim from
       /tmp/STATE.md.pre-rotate; 0 blocks now contain marker text).
  (3c) the verifier itself was wrong first: it assumed ONE rotation
       ("re-assemble the pre-copy by concatenating STATE.md then archive
       blocks"), which is meaningless after rotation #2 (reported 191 vs 11).
       Rewritten to the rotation-count-independent invariant: MULTISET
       CONSERVATION — every pre-copy block survives byte-identically in
       exactly one of the two files, nothing in both, nothing duplicated.
(4) STATE.md NOW: NEXT ACTION carries ONE task (tWARN-PUSH5, unchanged — a
user-reported public-build defect outranks census work), the nested "---
preserved queue (do not lose" pile is DELETED and replaced by a FLAT
`## QUEUE` section (SEAM G3, tSYS2-BG BG-2/BG-3, OQ-PLNSCR seams) plus a
CLOSED-DO-NOT-RE-RUN line for tADJ-AI-ONSET (confirmed ABSENT from
docs/REFUTED-ROUTES.md — grep count 0 — so it stays a queue warning, not a
refuted route). Scheduler extractor re-verified after the edit: `awk '/^#+
*NEXT ACTION/{f=1;next} f&&NF{print;exit}'` -> "NEXT tWARN-PUSH5 ...", field 2
= tWARN-PUSH5, so trigger-C queue-drain detection is unaffected. Ledger
untouched: ledger_audit.py rows=20 open=['OQ-016','OQ-019'] closed=18, LEDGER
AUDIT OK.
(5) REGRESSION GUARD (the October slim grew straight back, so the rule is now
enforced): scripts/gate.sh section 3b FAILS the gate if docs/STATE.md exceeds
256,000 bytes (message names rotate_landed.py) and FAILS if
docs/LANDED-ARCHIVE.md is missing or empty — deleting instead of moving is the
rotation's one unrecoverable failure mode. docs/TASK_CONTRACT.txt step (c) now
carries the rotation law: LANDED blocks go at the TOP of the block region,
everything past the 10 most recent goes to the archive, the queue stays FLAT,
superseded queue text is deleted (git history is the archive) — the "preserved
next row (do not lose)" habit is retired by name.
