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
updated: 2026-12-11T06:30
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
 NEXT tSYS2FOCAL-2 — RECONCILE THE FITTED OBJECT-PASS GAUGE WITH THE NOW-MEASURED
 CAMERA RECORD (offline; the t338 capture is on disk; NO new capture). Ordering
 rationale: tSYS2FOCAL-1 (LANDED block at TOP) measured the vendor's own camera
 record out of every save AND out of ascend02.cob — focal 726.2952271 =
 float32(229/tan(17.5deg)), tilt atan(1/3) = 18.4349 deg, principal point = the
 BatModeWnd rect centre (236,239) — and ported it to the BACKGROUND pass. The
 OBJECT pass (fieldProject, sysview.cpp:118-133) still runs the tSYSSCR-2 F9
 FIT (H=-4.5, B=15831.7, DC=48.60, R=13.98, s0=0.04843, tilt 30 deg assumed as
 seam S7). FOCAL-1 proved B*s0 = f/cos(tilt) to 0.15%, so the fit and the
 record now make a FALSIFIABLE joint prediction; this iteration tests it and
 either ports the measured gauge to the object pass or records why the fit wins.
   DO THIS, IN ORDER:
   (1) RE-SOLVE THE OBJECT GAUGE FROM THE MEASURED TRIPLE. With f = 726.2952271,
       t = atan(1/3) (cos = 3/sqrt(10), sin = 1/sqrt(10)) and the principal row
       239 fixed by the rect centre: H = 239 - f*tan(t) = -3.10 (the F9 fit said
       -4.50); h = cos(t)/s0 = 19.589 cells (F9 said 17.882 at 30 deg);
       DC = h*tan(t) + 38.28 = 44.81 IF the camera standoff D = 38.28 survives
       (F9's D = DC - h*tan30); B = f*h/cos(t) = 15808.0 (F9 fit 15831.7,
       0.15% apart). scripts/tSYSSCR2_fidelity.py scores the DRAWN grid mask
       (27 ladder chords + 27 spines + rim ellipse, pal97) against
       work/r1/dbg-t338-20261107-224027/10_state16_screen.png; run it with the
       F9 constants (reproduce F1 = 0.8123 first — if you cannot reproduce the
       baseline you cannot claim an improvement) and then with the
       record-derived constants, varying ONLY R if needed. DECIDE: if the
       measured gauge scores >= the F9 fit, PORT IT (fieldProject +
       SysFieldCam defaults + the sun-lift re-solve below); if it scores worse,
       KEEP the fit and write the discrepancy into docs/re/_wip_tSYS2FOCAL2.md
       with both F1 numbers — an honest negative closes nothing and changes
       nothing, and that is a valid outcome.
   (2) SUN LIFT RE-SOLVE ONLY IF (1) PORTS: kSunLiftCells 5.4 at the measured
       tilt lands the sun core at row 240.53 against the witness pin "sun core
       near (238,237), +-2 px" (docs/re/_wip_tSYSSCR2.md F9) — 1.1 px OUTSIDE
       the pin. Re-solving lift = 5.601 reproduces 237.4 exactly (measured this
       iteration). Re-run scripts/tSYSSCR1_witness.sh (17 assertions incl. the
       27/27 ladder rows at x=238 and the 17px fan spacing at row 346) after
       ANY gauge change; a witness failure vetoes the port.
   (3) PIN THE MEASURED TRIPLE regardless of (1): a test asserting the
       background gauge constants equal the vendor record values (focal
       726.2952271, sin/cos = 1/sqrt(10) and 3/sqrt(10), principal (236,239))
       AND the identity B*s0*cos(tilt) = focal within 0.2% — so a future edit
       cannot silently re-introduce a 30-deg tilt or a B*s0 focal into the
       background pass.
   (4) BANK findings in docs/re/_wip_tSYS2FOCAL2.md; CHANGELOG line only if the
       object pass actually changes.
   DO NOT: re-scan the save tree for a system-view-OPEN save (tSYSVIEWBANK-1 F9
   measured that dead across 786 blobs); re-derive the nebula ring shape law
   (40 tables, closed); touch game/; run a second long-running capture; spend
   an iteration on the BLOCKED-ON-* queue rows below.
   MEASURED THIS ITERATION, DO NOT REDO: the focal and its bit-exact
   229/tan(17.5deg) form; the 7-pair COB distribution (one pair per TSV blob,
   all equal — no per-resolution law); the rect head words (7,7,465,472) and
   centre-adds (229,232); the camera vector [win+0x4f02/06/0a] =
   (0,0.3162277,0.9486833); the 0x53374 decode; scripts/tSYS2FOCAL1_cob.py /
   _win.py / _pitch.py run in seconds and reproduce all of it.
 CONCURRENT-WRITER HAZARD (measured 2026-12-08, still live): a second hermes
 session clobbered STATE.md at 14:47:59. Write STATE.md and COMMIT IN THE
 SAME BREATH, then verify with
 `git show HEAD:docs/STATE.md | grep tSYS2FOCAL-2` — if gone, re-apply and commit
 again. See docs/BLOCKED.md.
## QUEUE (flat — one row per task; the row under NEXT ACTION is the assignment)
## Standing rule: user-reported defects outrank offline census work. Superseded
## queue rows are DELETED, never nested below the live one — git history is the
## archive (nesting is what grew STATE.md to 925 KB). Finished-work history:
## docs/LANDED-ARCHIVE.md — grep it there, not in STATE.md.
(BLOCKED-ON-USER, do not spend an iteration on it) design persistence / the
    campaign save writer: D40 asks accept-refusal vs commission (DECISIONS.md
    :1163); tSHIPYARD-5 closed everything MEASURABLE about it and the rest
    needs the writer, which needs that ruling.
(BLOCKED-ON-RIG, do not spend an iteration on it) the rail selection bar's
    POSITIVE witness (0x96 + full-row extent are static-law only; needs a
    post-click capture), the hull-grid GHOST positive witness (same rig need),
    and the readout's DRAW POSITION (DAT 0x6978 is all-zero in every banked
    save) — all need D41 (DECISIONS.md:1175).
(BLOCKED-ON-DECISION, do not spend an iteration on it) the readout's race-name
    prefix: index law measured (byte +1 of the player's diplomacy row
    0x12e16+0x1ee*r+1 -> DAT 0x74590, 79/79 combos) but Campaign has no
    species roster (campaign.cpp:2809) — needs a roster-model decision.
(BLOCKED-ON-CAPTURE, do not spend an iteration on save scans) BG2-A/B/C
    residues (named seams on the nebula ring, no user report). tSYSVIEWBANK-1
    2026-12-11 CLOSED THE SAVE-SCAN ROUTE FOR GOOD (docs/re/
    _wip_tSYSVIEWBANK1.md F9, docs/REFUTED-ROUTES.md 2026-12-11): the projected
    kind-4 item array is resident in ZERO of the 786 readable save blobs over
    403 dirs, so no save bank — existing or future — can yield the per-capture
    camera yaw. BG2-A's RNG residue moved FORWARD instead: the ring table is in
    every save, so the census is now 40 distinct tables / 360 records (shape
    laws all confirmed; height band CORRECTED 52..588 -> 0..597 and ported; gap
    floor <= 12 deg so no spacing rule exists). What remains needs the
    generator (Ghidra on the ring producer 0x1d716..0x1d759) or a live capture
    with the option toggled (BG2-C: the draw gate is 0xffffffff in 786/786
    saves, so OFF has never been witnessed).
(BLOCKED-ON-CAPTURE, do not spend an iteration on save scans) PER-PLANET
    FIELD-POSITION LAW (D44 named seam): the orbit pair orbits the galactic
    origin (r1-savestate law), the system-view planet placement is unresolved
    (orbit-pair hypothesis REFUTED, _wip_tSYS2SUN probe6). Same blocker as (1):
    tSYSVIEWBANK-1 measured that the projected item state is in no save, so
    this needs a LIVE capture of the system view, not another save scan.
CLOSED — DO NOT RE-RUN: tSYS2LANES-10 (group/connector pass 0x2446c CLOSED AT
MEASUREMENT + PORTED — LANDED block at TOP + docs/re/_wip_tSYS2LANES10.md
F1-F7: the caller 0x234a4 re-runs the pass until ONE component and the loop
counter is the group-count WORD itself (0x30701+0x26d0==0x32dd1, memset by the
builder at 0x2402f; the caller's =2 at 0x234cd only forces entry — the
'0x32dcf>>16 pass counter' reading is REFUTED); ONE pass emits n_groups lanes
including i=0 so the tail MUST carry cycle-closers (adjacency matrix
game+0x32ddb is memset only by the head generator); source = max-slack member
0x24590, hub group = argmin trunc(sqrt(|pos(source)-centroid(j)|^2)) 0x245ff,
target = nearest non-adjacent non-zero-slack hub member in member order
0x246e4/0x2479c, [ecx+0x190] = the hub group's MEMBER COUNT (not a threshold);
scripts/tSYS2LANES10_sim.py reproduces BOTH vendor tails edge-for-edge AND in
creation order (campaign 8/8 over 2 passes, tutorial 6/6 over 1, K emergent);
mutation battery 5/10 variants break reproduction, 4 clauses UNWITNESSED on 14
edges -> tSYS2LANES-11; port replaces the merge-only Kruskal tail (tail mean
4.92->6.54, mean degree 2.187->2.252, 0 dup lanes, 0 disconnected, 200 seeds),
pins lane_connector_tail_carries_cycle_closers_tsys2lanes10 (mutation-verified:
skip cycle-closers -> 0 closers -> FAIL) +
lane_connector_pass_is_deterministic_tsys2lanes10, tsys2lanes7 check (2)
re-anchored off the refuted merge-only invariant, suite 904/0);
tSYS2LANES-9 (head generator CLOSED AT MEASUREMENT +
PORTED — LANDED block + docs/re/_wip_tSYS2LANES9.md F1-F4: 0x23e00 called once
from 0x234a4 = one global nearest-neighbour pass NOT a distance-sorted MST,
acceptance metric is TRUNCATED 3D distance (x87 cw 0x1f RC=11, helper 0x76e0a)
with lowest-index tie-break — 100/100 head edges on BOTH vendor maps; head law
is head <= n_stars not == n; the tSYS2LANES6 "tail is the merge set, 0/N
redundant" claim is REFUTED by direct flag-byte read (campaign tail 8 edges =
5 merges + 3 cycle-closers, tutorial 6 = 5 + 1); port head pass transcribed,
test_laneconn_tsys2lanes9.cpp pins it, mutation 4/4, suite 902/0);
tSYS2LANES-8 (per-star lane-cap table CLOSED AT
MEASUREMENT + PORTED — LANDED block at TOP + docs/re/_wip_tSYS2LANES8.md
F1-F6b: 0x88f76==0x63c6 ONE table {6,6,6,6,4x6,3,3,3}, index=star rec+0x00
domain 0..12, cap binds EVERYWHERE incl. the group pass (bypass premise
REFUTED), [star+0x44]==degree 0/32150 under corrected key record=endpoint+H
(tSYS2LANES6 phantom-slot story = key bug, RESOLVED), head law head==n_stars,
port laneClassCap + cap-gated passes, pins lane_class_cap_*_tsys2lanes8,
mutation 4/4, suite 900/0); tSHIPYARD-4c (hull-grid per-slot icon + ghost —
LANDED block + docs/re/_wip_tSHIPYARD4c.md F1..F8: four legs one blit, ghost =
selected gizmo full opacity, hover-no-selection = 8shipdes rec1 frame ([win+
0x18] = window SHAPEFILE slot, writer 0x57cdc), occupied = gizmos.shp rec ==
gizmo id, empty = 8shipdes rec0 with loader-synthesised header (NAMED seam,
witness says black so port draws nothing); suite 893/0);
tSHIPYARD-6b (five stat bars — LANDED block + docs/re/_wip_tSHIPYARD6b.md:
caller-locals theory REFUTED, clip d1/d2 = constant 7 so bars are
SCREEN-absolute (47+14j, 27+14i), 15 cells/bar, clip x1 = 46+(stat*14)>>2 =>
cell j visible iff stat >= 4j+1, art = shipicon.shp recs 7..11 (slot [0x6fd8a]
census 35 in 4141/4141 saves), stat sums Level cols +0x52/56/5e/62 per
category + Power +0x66 over generators, hull drive base [rec+0x14] = 0 in
70791/70791 rows, witness t253 fits incl. the clipped drives cell (x1=67 =>
stat 6); ported designStatBarCells + ui.cpp paint, suite 890/0);
tSHIPYARD-4b (module-chooser chrome — LANDED block + docs/re/
_wip_tSHIPYARD4b.md F0..F4: row painter 0x4d6c4, pitch 64, first row top 87,
icon gizmos.shp rec == gizmo id at anchor+bbox, name pen 0xf3 centred x=549,
0x96 bar is a LIST-CURSOR [win+0x8cf] paint);
tSHIPYARD-6 (cost/stat readout — LANDED block + _wip_tSHIPYARD6.md: cost
{70,170,240,410}+Industry col, days = statusDays, pool = static.txt quoted
records; race-name prefix stays open, no species roster);
tSHIPYARD-5 / tSHIPYARD-3 / tSHIPYARD-2 / tSHIPYARD-1 (design record, hull
grid, hull selector, window map — LANDED blocks + docs/re/
_wip_tSHIPYARD{1,2,3,5}.md; tSHIPYARD-2 REFUTES tSHIPYARD-1's window-class
attribution, do not re-walk 0x26b34);
tSYS2-BG2 / tSYS2-SHIPART / tSYS2-ROWCLICK / tSYS2-PLANETART /
tSYS2LANES-7 (seam L1 connector flag + lane colour law — LANDED block +
docs/re/_wip_tSYS2LANES7.md) / tSYS2LANES-4 / tSYS2LANES-3 / tADJ-AI-ONSET /
tABIL-EVENT / tWARN-PUSH5 (see the LANDED
blocks below and docs/LANDED-ARCHIVE.md).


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

LANDED tSYS2FOCAL-1 2026-12-11 (SEAM BG-2 CLOSED AT MEASUREMENT + PORTED —
THE VENDOR FOCAL IS A SHIPPED 35-DEGREE-FOV CONSTANT = float32(229/tan(17.5deg));
THE CAMERA TILT IS atan(1/3) = 18.4349 deg, NOT 30; THE PORT'S B*s0 = 766.73 IS
f/cos(tilt), NOT THE FOCAL — offline static + save reads, no capture; docs/re/
_wip_tSYS2FOCAL1.md F1-F9, scripts/tSYS2FOCAL1_cob.py + _win.py + _pitch.py):
F1 THE FOCAL IS A CONSTRUCTION, NOT A FIT: [win+0x4e6e] = 726.2952270507812 =
bits 0x443592e5 = EXACTLY float32(229/tan(35.0deg/2)); the float immediately
BEFORE it in the vendor record is 35.0 (the FOV), then 1.0 (aspect), 100000.0;
229 = half the BatModeWnd width (the window's own head words rect 7,7,465,472
read out of the saves: 465-7 = 458 = 2*229). F4 THE WRITER IS THE RECORD COPY:
14 copies in ascend02.cob, TWO PER TSV BLOB in all seven (battle/beginnew/
galactic/planet/ship/species/tutintro — beginnew and tutintro share offsets,
tutintro is a copy), ALL FOURTEEN the same value — the assignment's
per-resolution/per-view-class hypothesis is an honest NEGATIVE, no zoom-law
exists; the save's window block holds the record's float lattice at the SAME
relative offsets (rotation pair 0.948683/-0.316228 = (3,1)/sqrt(10) at
win+0x4e56..6a, FOV 35.0 at +0x4e6a, focal, 1.0, 1e5), which is why no
'mov [reg+0x4e6e]' literal exists anywhere (12 refs, all reads) — BG-2's
"no writer, live-save-only" premise is dead twice over. F7 THE PROJECTOR
0x53374 DECODED VERBATIM: out = round(f*coord/depth + 0.5) + centre, ONE f for
both axes, centre = sar16[win+0x4f20/0x4f22] = (229,232) = the RECT CENTRE ->
screen principal point (236,239); both passes (bg 0x1e947, object 0x1e283) push
the same focal and the same centres; the 16.16 pair is a PIXEL CENTRE, which
independently confirms tSYSVIEWBANK-1 F7's retraction of the yaw/elev reading
(232.0035 is a row, not an angle). F8 THE TILT: the window's own camera vector
[win+0x4f02/06/0a] = (0, 0.3162277, 0.9486833), |v| = 1.0000000, atan2 =
18.434948 deg = atan(1/3) EXACTLY (and 0x1cc62 computes the middle component as
focal x float32(1/3) — the save's +0x4ee2/+0x4ee6 ratio is 0.33333332); the
[win+0x4e7a] triple is the same 1:3 direction at the zoom length (|v| = 7048.6
vs zoom [win+0x4f16] = 7051.63 — zoom moves the CAMERA, corroborating F11).
F9 THE ANSWER: hypothesis (b) plus a third term — the port's f = B*s0 = 766.7293
is f/cos(tilt) (726.2952 x 1.0059 = 766.73, 0.15%) AND the port's tilt was
wrong; the plane row law y = H + B/(DC+Y) is TILT-INDEPENDENT (the -C and
+h*tan t terms cancel at z=0), so the tSYSSCR-2 grid fit never constrained the
tilt and the error hid in kSunLiftCells (5.4 -> 5.601 re-solves the same sun
row 237.4). DECISIVE CROSS-CHECK (independent of the record): the measured
triple puts the horizon at 239 - 726.2952*tan(atan(1/3)) = -3.10 vs the
capture-fitted H = -4.50 (_wip_tSYSSCR2 F9, 27/27 ladder rows) — 1.4 px, where
the old triple hit -4.5 only by CONSTRUCTION (Hc was DEFINED as H + f*tan30).
PORTED: systemBackground + systemNebulae use the measured triple (focal
726.2952271, principal point rect-origin+(229,232), sin/cos 1/sqrt(10),
3/sqrt(10)); pins bgstars_law/cull_law_tsys2bg + nebring_elevation_band
updated to the measured tilt/band (rows 7..472 -> elevations -0.72..-36.22,
all nine ring records still inside), nebring goldens re-anchored rec6
(44,83)->(64,68) rec7 (238,201)->(236,168) — the x-shift 238->236 IS the
measured principal column; suite 905/0, gate green. THE OBJECT PASS
(fieldProject, the F9 fit H/B/DC/R/s0) IS UNTOUCHED — reconciling it with the
measured record is tSYS2FOCAL-2 (the F9 fit remains its authority until re-
scored); the object path's own gauge, the sun-lift re-solve (5.4 -> 5.601 at
the measured tilt, witness-pinned +-2 px), and the per-planet field-position
law remain open on OQ-SYSSCR.

LANDED tSYSVIEWBANK-1 2026-12-11 (THE SYSTEM-VIEW WINDOW OBJECT IS IN EVERY
SAVE — F14'S ABSENCE CLAIM WAS A SCAN BUG; THE VENDOR FOCAL IS MEASURED AND IS
A GAME-FILE CONSTANT; THE NEBULA HEIGHT BAND CORRECTED 52..588 -> 0..597 AND
PORTED — offline save-tree scan + static COB read, no capture; docs/re/
_wip_tSYSVIEWBANK1.md F1-F10, scripts/tSYSVIEWBANK1_scan.py +
tSYSVIEWBANK1_pass2.py):
F1/F4 THE TASK'S OWN QUESTION ANSWERED NEGATIVELY BUT FOR A DIFFERENT REASON
THAN BELIEVED. tSYS2-BG2 F14 said the BatModeWnd system-view window object is
NOT resident in the banked saves. That was an ADDRESSING BUG in
scripts/tSYS2BG2_nebwin.py:124: the candidate scan indexes a u32 numpy VIEW
(offset=CAP_OFF), so element i sits at byte CAP_OFF+4i and the window base is
4*i; the script computed int(c) - CAP_OFF, wrong by CAP_OFF+3i, read an
unrelated site, got count 0 / focal 0.0, and concluded absence. Fixed in place
(with the bug documented at the site). Corrected: the window object is at
ds-relative 0xd9a89c in 786/786 readable saves across 403 save dirs (magic
0x12345678 at +0x00, class-name literal "BatModeWnd" at +0x20, capacity 0x80 at
+0x1d2e, nebula draw gate 0xffffffff at +0x504a in ALL 786 — the gate has NEVER
been toggled in any save, so BG2-C's OFF state can never be witnessed from
saves). Pass 2 locates blocks by CLASS NAME, not by a value signature.
F5 SEAM BG-2 CLOSED AS A VALUE: the focal [win+0x4e6e] = 726.2952270507812
(bits 0x443592e5) in 639 saves; 0.0 in the other 147, which all also carry the
round default yaw 0xe50000 = 229.0000 exactly (never-initialised views). The
value is NOT computed at runtime: it occurs 14x in game/ascend02.cob in SEVEN
PAIRS (intra-pair delta 6690 B: 0x529de/0x54400, 0x5fed1/0x618f3, 0x7c407/
0x7de29, 0x8ff0a/0x9192c, 0xa3e3f/0xa5861, 0xbb858/0xbd27a, 0xc8d4b/0xca76d),
each inside the float sextet 0.0, 1.0, 35.0, FOCAL, 1.0, 100000.0 — a record
signature, probably one pair per screen/view class. work/r331_disasm.txt has 11
READERS of [reg+0x4e6e] (0x1c307/0x1c55f/0x1c848/0x1c945/0x1cc39/0x1ced2/
0x1cedd/0x1e283/0x1e2cd/0x1e591/0x1e5db) and ZERO writes in the image, so the
fill is a struct copy or computed-offset store — that writer is the NEXT task.
F6 THE RATIO IS AN OPEN SEAM, NOT A CONTRADICTION RESOLVED: 726.2952/766.73 =
0.94726 against the port's pinned F16 gauge f = B*s0 = 15831.7*0.04843; the two
are different quantities and the factor between them is UNMEASURED, so the port
keeps f = B*s0 (the pinned visible band depends on it) and the reconciliation
is the next task, not this one.
F7 WITHDRAWN: [win+0x4f20]/[win+0x4f22] are NOT the camera yaw/elevation —
elev is the CONSTANT 15204581 (=232.0035 as 16.16 deg) in ALL 786 saves
including the 147 never-initialised ones, far outside the pinned visible band
-32.5..-0.65 deg, and yaw spans only 0.66 deg corpus-wide. Do not port them.
F9 THE SAVE-SCAN ROUTE IS DEAD FOR TWO QUEUED ROWS: the projected kind-4 item
ARRAY is resident in ZERO of the 786 blobs (F14's needle test: kind byte 4 at
p-1 with dword[p] == 0x4348d+13i, the producer's literal store at
0x1d740+0x1d748). The 54 dirs whose [win+0x1d32] count is non-zero (17..27) are
NOT hits: [win+0x1d36] holds u32 POINTERS whose deltas are multiples of the
0x35 item stride, and they dereference into shape-library NAME TEXT
("data\nebulae.shp" at linear 0xfe199a of playcap-20261014-214407/save/41.sav),
yielding zero plausible items. So BG2-B (per-capture camera yaw) and the
per-planet field-position law need a LIVE capture and can never come from a
save bank — both queue rows re-tagged BLOCKED-ON-CAPTURE.
F8 MEASURED + PORTED: the nebula ring table ds:0x4348d (count WORD ds:0x43502)
is resident in EVERY save, so the tree yields 40 DISTINCT vendor tables / 360
records instead of F3's two. CONFIRMED as laws: n==9 in 400/400 dirs, radius
hypot(slot0,slot2) == 1000.0000 in 360/360, azimuth an exact integer degree in
360/360, row byte == row index in 40/40, azimuths strictly DESCENDING with wrap
and no duplicates in 40/40. CORRECTED: the height (slot1) band is 0..597, not
the two-table 52..588 — 23 of 40 tables hold a height below 52 and 7 hold one
above 588, extremes 0 and 597 both observed, all 360 exact integers. REFUTED:
any azimuth-spacing rule (circular gap ranges 12..68 deg over 360 gaps, so no
>= 20 deg floor exists). PORTED kBgNebulaHeightMin/Max 52/588 -> 0/597
(rewrite/src/ui/sysview.h), golden anchors re-derived from the shipped code
(seed 202 rec6 (63,252)->(44,83), rec7 (238,269)->(238,201)), new pin
nebring_height_band_tsysviewbank1, MUTATION-VERIFIED (reverting the band to 52
fails the new pin at 3 CHECKs + the golden = 4 FAILED, restored 905/0), suite
905/0, and scripts/tSYS2BG2_witness.sh RE-RUN PASS after the constant change
(seed 5, rec 7 az 81 anchor (367,133): 105 exact-palette px of 1321 written vs
control band 0 of 1042). CHANGELOG line added (player terms).
HONEST NEGATIVES: no system-view-OPEN save exists in the corpus (the item array
is never resident); the per-capture yaw and the per-planet field positions stay
blocked, now on a measured-correct blocker; the 0.94726 focal ratio is
unexplained; the ring RNG is still unpinned (40 tables constrain it, they do
not determine it); [win+0x4f20]/[win+0x4f22] semantics unknown.
LANDED tSYS2LANES-11 2026-12-11 (CONNECTOR-PASS LAW WITNESSED ON 40
INDEPENDENT VENDOR MAPS; ALL FOUR UNWITNESSED CLAUSES MEASURED — offline
replay, no capture; docs/re/_wip_tSYS2LANES11.md F1-F6, scripts/
tSYS2LANES11_distinct.py + tSYS2LANES11_replay.py + tSYS2LANES11_dense.py):
the task's premise was FALSE and the honest gate was re-opened by measurement:
bank-*/r1sav-* holds exactly TWO distinct star layouts (623+20 saves of the
same two maps, F1) BUT the whole work/ tree holds 40+ distinct vendor maps
(F1b: sampled census 1169 saves/403 dirs; the r1deep/r1ad/r1size/r1dens series
each generated their OWN map at every OQ-012(a) size 15/25/50/75/100; the
61-name cap in r1_star_table.find_star_names had HIDDEN the dense maps —
raising it reads 100/100 valid records, idx==k & cls<13 & |xyz|<5000).
REPLAY (tSYS2LANES10_sim law reused verbatim, head/tail split by lane+0x23
bit0 per pool index): 40/40 distinct maps reproduce the vendor tail EXACTLY as
a SET AND IN CREATION ORDER (K=1 x22, K=2 x18, none >2; every map carries >=1
cycle-closer: 1x28, 3x10, 4x2 — the t10 cycle-closer law now holds on 40 maps,
not 2). MUTATION BATTERY closes ALL FOUR t10 residues: C1 target-tie
FIRST-WINS (last-wins breaks 50-star map de78386ca079 where the tie fires);
C2 hub-group-tie FIRST-WINS (tie fires once on the 75-star map
work/r1/RESCUE-sessionA-t478/41.sav; last-wins swaps Bob--Philadelphia ->
Bob--Rhovid, breaks set-equality); C3 adjacency skip 0x246e4 REAL (removing it
breaks 355749d0a941; fires 8x corpus-wide); C4 tail metric TRUNC not round
(round-half-up changes a mid-pass argmin on the same 75-star map,
Chippendale->Pendulon instead of Ribulon, breaks set-equality — tail metric
now matches the head metric's measured t9-F2 truncation). Provenance note:
the C2/C4 witness dir is a RESCUE session; lane graph intact (clean flag
split, 0 dropped lanes) and the law reproduces it edge-for-edge, which is
itself the mapgen-provenance evidence. NO rewrite delta (mapgen.cpp already
transcribes the law). RESIDUE: the group-builder assert paths
(0x245a4/0x2469d/0x247c0/0x2443c/0x2440c) fire on none of the 40 maps —
unwitnessed by construction, ported as continue-guards. OQ lane row stays
OPEN (assert paths + BG2/planet-field rows untouched). Ledger entry appended
to the tSYS2-LANES-10 block in docs/OPEN-QUESTIONS.md. No gate/suite change
(no code touched); next: tSYSVIEWBANK-1 (the 403-dir corpus re-scan for a
system-view-open save — the tSYS2-BG2 F14 negative only ever scanned the
turn-1086 bank, and TWO queue rows wait on that save).

LANDED tSYS2LANES-10 2026-12-11 (SEAM CLOSED + PORTED — THE VENDOR'S LANE
TAIL IS NOT A SPANNING TREE: THE GROUP/CONNECTOR PASS 0x2446c RUNS REPEATEDLY
AND EMITS ONE LANE PER GROUP, WHICH IS WHY REDUNDANT CYCLE-CLOSING LANES ARE
MEASURED IN THE ORIGINAL'S MAPS):
(1) THE LOOP COUNTER IS THE GROUP COUNT ITSELF, NOT A PARAMETER. Caller
0x234a4 re-runs the group pass until the lane graph is ONE component. The
builder's memset at 0x2402f zeroes the group-count WORD because
0x30701+0x26d0 == 0x32dd1, and 0x24070 increments it once per flood root; the
caller's `mov WORD [ecx+0x32dd1],2` at 0x234cd merely FORCES the first entry,
and the loop test at 0x234d6 re-reads the rebuilt count every iteration. The
tSYS2LANES-10 first reading of 0x32dcf>>16 as a fixed pass counter is REFUTED
(_wip F1b/F4a). K=2 on the campaign map and K=1 on the tutorial map are
EMERGENT, not parameters.
(2) ONE PASS EMITS EXACTLY n_groups LANES, INCLUDING i=0 (outer loop
0x244dc..0x247dd, the create at 0x247dd is unconditional), NOT n_groups-1.
Combined with the adjacency matrix game+0x32ddb being memset ONLY by the head
generator (0x23e1b) and never inside the loop, a later group in the SAME pass
can close a cycle an earlier group opened — the mechanical reason the vendor
tail carries the redundant edges tSYS2LANES-9 measured (campaign 8 = 5 merges
+ 3 closers, tutorial 6 = 5 + 1).
(3) PER-GROUP LAW. SOURCE = max-slack member (0x24590/0x24597, slack =
cap[class] - [member+0x44], best starts 0 so slack must be > 0, 0x2458a `jle`
=> FIRST member wins a tie). HUB GROUP = argmin over j != i of
TRUNC(sqrt(|pos(SOURCE) - centroid(j)|^2)) (0x245ff..0x24687) — the centroid
is a float32 sum in member order times (1/count) at 0x240e5..0x2419b, and the
hub distance uses the SOURCE MEMBER's position, not group i's centroid.
TARGET = argmin over the hub group's members in MEMBER ORDER of the same
truncated distance to the source, skipping already-adjacent (0x246e4) and
ZERO-SLACK (0x2479c `je`) members, first wins ties. Create via the capped
0x21ad8 (refuses at cap on either side; 148-lane pool cap at 0x2485f), then
flag lane+0x23 |= 1 (0x247f7). `[ecx+0x190]` is the hub group's MEMBER COUNT,
not a threshold — closes the _wip F1 open question. Groups = components of the
CURRENT graph, group index = flood discovery order over star-index order,
member order = DFS pre-order of 0x241fc over lane slots in CREATION order.
(4) MEASURED, NOT PLAUSIBLE (scripts/tSYS2LANES10_sim.py replays the law on
the vendor HEAD edges of both bank maps): campaign 49.sav tail 8/8 EXACT set
AND creation order (pass 1: 6 groups -> Oslo-Mukwonago, Vernunft-Buntrusol,
Smorgasbord-Zilker, Phoebe-Willy, Feculon-Sarsaparilla, Philadelphia-Shlupp,
two of which already close cycles; pass 2: 2 groups -> Corncob-Millitrin,
Vernunft-Atropos); tutorial 48.sav tail 6/6 EXACT set AND order (one pass of 6
groups, Sarsaparilla-Icarus the closer). MUTATION BATTERY (_wip F6): breaking
hub-by-centroid, max-slack source, source-position hub distance, the
zero-slack target skip, n-groups-per-pass, or the repeat loop breaks
reproduction on at least one map. UNWITNESSED on these 14 edges (kept as
transcription fidelity, NOT citable as measured): target tie direction, hub
tie direction, the 0x246e4 adjacency skip, trunc-vs-round on the tail metric —
handed to tSYS2LANES-11.
(5) PORTED. rewrite/src/game/mapgen.cpp's merge-only Kruskal completion is
GONE; the transcribed pass runs instead (groups in flood order, members in DFS
pre-order over creation-order slots, max-slack source, centroid hub, nearest
non-adjacent non-full hub member, capped create, repeat until one component;
distance = float32-difference truncated 3-D via the new distTrunc3f). Measured
over 200 seeds x 50 stars (scripts/probe_tsys2lanes10_port.cpp): tail mean
6.54 (was 4.92 merge-only; vendor maps 8 and 6), redundant tail edges mean
1.62 (vendor 3 and 1), mean degree 2.252 (was 2.187; vendor 2.32/2.24), head
mean 49.77 unchanged, 0 duplicate lanes, 0 disconnected galaxies. Pins:
tests/test_laneconn_tsys2lanes10.cpp —
lane_connector_tail_carries_cycle_closers_tsys2lanes10 (some seed's tail MUST
contain a cycle-closer; a merge-only implementation FAILS it — verified by
mutating the port to skip cycle-closing edges: closers drop to 0, test FAILS;
revert -> pass) and lane_connector_pass_is_deterministic_tsys2lanes10;
test_laneconn_tsys2lanes7 check (2) re-anchored from the refuted merge-only
invariant to nConn >= headComps-1. Suite 904/0.
RESIDUE (row stays OPEN): vendor exactness is TWO maps / 14 tail edges; the
four tie-break and rounding clauses above are unwitnessed; the group builder's
assert paths (no-slack group 0x245a4, no hub 0x2469d, no target 0x247c0,
100-member group 0x2443c, 24-group cap 0x2440c) are release-logged no-ops
never exercised on the two maps, ported as `continue` guards.

LANDED tSYS2LANES-9 2026-12-10 (SEAM CLOSED + PORTED — THE VENDOR HEAD
GENERATOR IS TRUNCATED-DISTANCE NEAREST-NEIGHBOUR, NOT A DISTANCE-SORTED MST,
AND THE "TAIL IS THE MERGE SET" CLAIM IS REFUTED):
(1) THE GENERATOR IS 0x23e00, CALLED ONCE FROM 0x234a4 AFTER THE LANE-POOL
MEMSET — a single global pass, not per-cluster. Static law (F1): every star A,
in index order, picks its NEAREST admissible partner B (admissible = not
already adjacent, both endpoints under cap[class]) and creates ONE head lane;
strict '<' so the earliest-scanned candidate wins a tie. The port's prior
distance-SORTED greedy was the wrong shape.
(2) THE ACCEPTANCE METRIC IS TRUNCATED 3D DISTANCE (F2). x87 control word high
byte 0x1f -> RC bits 11 = TRUNCATE TOWARD ZERO (helper 0x76e0a frndint), NOT
round-to-nearest. This is the whole difference on the campaign map: Oslo picks
Vega at 218.87 over Mukwonago at 218.41 because both TRUNCATE to 218 and Vega
scans first. With truncation the sim reproduces BOTH vendor head sets EXACTLY:
100/100 campaign (bank-play-20261111/49.sav), 100/100 tutorial
(bank-t273-tutorial645/48.sav), identical degree histograms. scripts/
tSYS2LANES9_sim.py + tSYS2LANES9_metric.py.
(3) THE HEAD LAW IS head <= n_stars, NOT head == n_stars (F4). A star already
at cap[class] at its own turn (0x23e96 skips it) or with every candidate
adjacent/capped (0x23fd5 best==-1) gets NO head lane. head==n on both vendor
maps was an observation, not the law; over 200 port seeds head==n in 157/200,
47..49 in the rest (mean 49.77). Mean degree follows 2*head/n + 2*conn/n.
(4) THE tSYS2LANES6 "TAIL IS THE MERGE SET, 0/N REDUNDANT" CLAIM IS REFUTED
(F3). Flag byte read directly at lane+0x23 bit0 on both maps: flagged indices
are exactly [index >= n_stars] (head/tail array split confirmed), but the tail
is NOT a spanning completion — 6 head components need 5 merges, yet the
campaign tail has 8 edges (5 merges + 3 cycle-closers Phoebe-Willy /
Philadelphia-Shlupp / Vernunft-Atropos) and the tutorial tail has 6 (5 merges
+ 1 Sarsaparilla-Icarus). An 8-edge tail on 6 components MUST hold 3 cycles;
the old 0/8 figure was never checked. The group/connector pass 0x2446c adds
(components-1) merges PLUS extra redundant links whose selection law is the
named seam -> tSYS2LANES-10.
(5) PORTED: mapgen.cpp head pass rewritten as the transcribed vendor loop with
the truncated-distance helper; tests re-anchored to head<=n and mean-degree
from actual counts; "no redundant connectors" relabelled a PORT-ONLY invariant
(the vendor tail has redundant links). test_laneconn_tsys2lanes9.cpp added,
pinning the truncated-NN law. 902/0 suite. MUTATION-VERIFIED: round-to-nearest
->6 fails, tie-break flipped ->10, cap gate removed ->36, 2D metric ->34 —
all four caught. The port head averages 5.92 components (vendor 6); the
connector-count gap (port ~4.92 vs vendor 8/6) is now precisely F3's
unmeasured redundant-link law, NOT a head-graph defect.
docs/re/_wip_tSYS2LANES9.md F1..F4.

LANDED tSYS2LANES-8 2026-12-10 (SEAM CLOSED + PORTED — THE VENDOR PER-STAR
LANE-CAP TABLE, AND THE tSYS2LANES6 ENDPOINT-KEY BUG THAT ATE IT):
(1) THE "TWO TABLES" ARE ONE: 0x88f76 - 0x82bb0 == 0x63c6 exactly — the obj0
site 0x21b2c uses the image displacement, the obj1 sites the DS displacement
(pointer-law windows on the same WORD table). VALUES MEASURED {6,6,6,6,4,4,4,
4,4,4,3,3,3} 13 entries (work/ascend_restored.bin 0x88f76; RAM WORDs at
DS+0x63c6 byte-identical in 643 banked saves, scripts/tSYS2LANES8_measure4.py;
the alternating zeros after entry 13 are the NEXT table). INDEX = star record
+0x00 (record base = name-0x1c), domain 0..12 measured over 32150 star samples
== the 13 starstat types; tier-aligned with the starstat mean-lanes column
(2.57-2.62->6, 2.05-2.20->4, 1.62-2.04->3) — index IDENTITY is tier
inference, the cap BINDING is measured: per-class max observed degree never
exceeds the table and saturates it (class 9 at 4 in 623 star-samples, class 11
at 3 in 2532). (2) THE CAP BINDS EVERYWHERE: find-or-create 0x21ad8 refuses
when EITHER endpoint's count [star+0x44] equals cap (0x21b36/0x21b45), the
generator 0x23e00 skips saturated candidates (0x23e96/0x23f1b), and the group
pass 0x2446c SELECTS bridge members by remaining slack cap-count
(0x24558/0x24590) before calling the same capped allocator — THE tSYS2LANES-7
"connectors bypass the cap" PREMISE IS REFUTED; a no-slack group hits vendor
assert 0x2a428(0x614,0xc4a) at 0x245a4. (3) KEY-LAW CORRECTION (feeds every
lane consumer): [star+0x44] == live pool degree 0 violations / 32150 stars
ONLY under the corrected endpoint key record = endpoint + H (pointer-value law
t298); the tSYS2LANES6 key name = endpoint - 0x1c was off by 0xC0 = two star
strides, and that bug IS its phantom-slot story (G3c RESOLVED: the "endpoints
at empty slots -1/-2" are the first stars' lanes; component/redundancy
conclusions survive — uniform relabelling is a graph isomorphism). Slot array
[rec+0x2c+4k] (+H) -> lane records, 0 bad entries / 32150. (4) HEAD LAW
MEASURED: head lanes == n_stars EXACTLY (census law flag==index>=n_stars +
50/50 both unique vendor maps), so vendor total mean degree = 2+2*conn/n =
2.32 campaign / 2.24 tutorial — the old 2.225 band was the starstat lanes-
COLUMN mean (heads only). (5) PORT: mapgen.h laneClassCap (the table), greedy
gate deg<cap both endpoints (replacing the mean gate), connector pass gets the
SAME cap + an assert-analogue fallback that must never fire (pinned), head
target == starCount. Port mean 2.36-2.72 / conn 9-18 over 40 seeds; NAMED
SEAM: the vendor head is per-CLUSTER (7 components, conn 8/6) vs the port's
distance-greedy head — the cluster generator law is tSYS2LANES-9. Pins
lane_class_cap_table_tsys2lanes8 + lane_class_cap_binds_generated_galaxies_
tsys2lanes8 + the head-law identity pins replacing the 2.225 band in
test_mapgen; MUTATION-CAUGHT 4/4 (gate off-by-one 81 fails, connector-bypass
44, table value 6->7 3, head target n-1 3); test_control_t291 flood seed 2->1
(new topology: seed 2 floods V=13, seed 1 V=60 >= thr 34, sweep documented in
the test comment); suite 900/0. docs/re/_wip_tSYS2LANES8.md F1-F6b.

LANDED tSYS2LANES-7 2026-12-10 (SEAM L1 CLOSED + PORTED — THE CONNECTOR-LANE
FLAG IS MODELLED IN THE PORT AND THE VENDOR LANE COLOUR LAW DRAWS IT; zero
capture, pure disasm+save-bank+port code). LAW (all cited in
docs/re/_wip_tSYS2LANES7.md F1-F4): lane depth = (zA+zB)*ds:0xfd4 with
ds:0xfd4 MEASURED f32 0.5 (u32 0x3f000000, banked saves 50-54.sav under the
pointer law; t399 left it [unverified]) so lane depth is the endpoint
MIDPOINT, camera-centring bias ds:0x105e = f32 -1500.0 (0xc4bb8000); the
0x29bd5 band ladder is cmp/jle pairs (d==220 -> band 1, d==0 -> band 4, ecx
pre-set 7 at 0x29bca so d<=-220 -> band 7); colour law mode 0: idx 0x68+band
(blue ramp, game.pal 0x68..0x6f = (0,5,20)..(37,53,63)) with the 0x29c81
connector override idx 0x70+(band>>1) (RED ramp 0x70..0x73 = (18,0,0)/
(24,0,0)/(30,0,0)/(35,0,0)); hover text 'Star Lane' is OVERWRITTEN by 'Red
Link' when lane+0x23 bit0 set (0x1dd33/0x1dd45); the system-view dropline
sprite record selector IS lane+0x23 & 3 (0x1d612, 56.sav census {0:50,1:8}).
WITNESS: scratchpad/galaxymap-original.png carries a PURE pal-0x70 lane line
x224..269 y70..74 (17 px) + one pal-0x68 px; grey (120,120,120) appears only
at chrome edges (5 px) — the old flat kLane lane colour was a port default
the vendor capture never showed. PORT: game::Lane::connector set by a
union-find merge pass built LAST (vendor order: generator first, group-pass
connectors last; connectors form the array TAIL like the 34-bank census;
head components == connectors+1, no duplicate edges, connected() every seed,
mean degree 2.000-2.520 across 40 seeds = the 2.225+-0.35 band); cosmos lane
draw uses the band ladder + ramp law (cam3d laneDepthBand/laneColourIndex);
LaneDrop carries connector -> hover 'Red Link' + lanes.shp rec 1 selector.
TESTS test_laneconn_tsys2lanes7.cpp x3 (merge-set/tail/no-dup/completion/
mean-degree 25 seeds; band ladder at every threshold + ramp index law; hover
arms + ui.cpp wiring pins), MUTATION-CAUGHT 4/4 (flag never set; ramp ignores
flag; hover always 'Star Lane'; ladder 220 off-by-one); suite 898/0, gate
green. COLLATERAL (honest negative): the vendor-shaped topology (clusters +
bridges) makes the control-victory flood branch-prunable again —
test_control_t291 seed 2026 floods V=11 behind a bridge-adjacent hostile
home (the old spanning-tree-first build had NO bridges so the flood was
seed-insensitive); 12-seed sweep V=11/33/51/50/56/55/58/52/16/54/52/48; test
moved to seed 2 (V=51), wiring pin unchanged (test_score_t284 pins the
producer). NAMED RESIDUE -> tSYS2LANES-8 (the NEXT row): the vendor per-star
lane-cap WORD tables 0x88f76/0x63c6 are not ported (port connectors bypass
the per-type degree cap; 0x24590 inside the group pass may mean the cap
binds connectors — unread); the -1500 bias vs kStandoff 1760 is a camera-
offset mapping, not a law; the mode -1 key-toggle race/neutral ramps
(0x10+4*T18 / 0x30+c) are not ported (no key-toggle analogue in the port).

LANDED tSYS2LANES-6 2026-12-10 (SEAM G3b + G3c CLOSED AT MEASUREMENT — THE
EIGHT FLAGGED TAIL LANES ARE THE INTER-CLUSTER CONNECTOR EDGES, APPENDED LAST
BY THE MAP-BUILD GROUP PASS; THE FLAG IS CREATION-PROVENANCE. Zero capture;
banked saves + static disasm; docs/re/_wip_tSYS2LANES6.md F1..F7; scripts
tSYS2LANES6_key.py / _g3c2.py / _g3b.py / _rawcmp.py / _conn.py / _scan.py.
(1) KEY LAW CORRECTED (F1): lane endpoint pointer == star NAME address + 0x1c
== record base + 0x38 (tSYS2LANES5_census2 keyed p+H-0x1c but looked up a-H —
a 2H mismatch that made every lane print RAW; 111/116 endpoints resolve with
the corrected key). The 5 unresolved endpoints are EMPTY star-array slots -1
and -2 (all-zero records below index 0; phantom set identical in ALL 34
banks: campaign lanes 0A/25B/41B -> slot -2, 1A/34B -> slot -1; tutorial 0A,
1A) — an artifact of the generator's neighbour scan stepping off the array
edge at 0x23ef4, NOT a second record class and NOT tail-related (all tail
endpoints resolve to named stars). G3c CLOSED.
(2) G3b CLOSED — provenance found statically: map build 0x234a4 (caller
0x22714) memsets the lane pool 0x168c = 148 x 0x27 bytes and zeroes count
DS+0x177d3 (0x234bf); generator 0x23e00 appends per-cluster lanes; the group-
connection pass 0x2446c (single caller 0x23513, same build loop) calls
find-or-create 0x21ad8 -> allocator 0x24834 (append at count*0x27, capacity
guard cmp 0x94=148, adjacency-matrix guard [game+0x32ddb+ia*100+ib] so no
duplicate edge can exist — matches 0 dupes in 34 banks ordered AND
unordered) and sets `or byte [lane+0x23],1` at 0x247f7 on every lane IT
creates. The tSYS2LANES-5 'no disp32 writer of ds:0x177d3' was an
absolute-scan artifact — the writers use [ebp+0x49c3] with ebp = game base
DS+0x12e10 (0x234bf zero, 0x248b4 append-inc, 0x26176 save-LOAD restores
count+records). MEASURED (tSYS2LANES6_conn.py): t338 56.sav head graph = 50
lanes / 7 components / 47 stars; tail = 8 lanes, 0/8 redundant (each joins
two DIFFERENT components), head+tail = exactly 1 component; tutorial bank-
t273 41.sav: 6 components + 6 tail edges 0/6 redundant -> 1 component. The
flag means 'edge added to merge star groups into one connected galaxy'.
(3) NEGATIVES: lane+0x20 mask NOT flag-related (same value families flagged
vs unflagged across 34 banks; allocator zeroes +0x20 at creation 0x248ab,
visibility writer 0x273b6 sets it per viewer); no byte other than +0x23 bit0
separates tail from head in the 39-byte record (tSYS2LANES6_rawcmp.py — the
+0x08/+0x12/+0x14 'separates' hits are float-coordinate value sets, not
fields). (4) SEAM L1 STAYS OPEN as a port decision, now decision-ready: the
port's Lane {a,b} has no flag and draws all lanes uniformly; the vendor draws
flagged lanes permanently RED (0x29c81 mode 0 && bit0 -> 0x70+(c>>1)) —
next task tSYS2LANES-7 ports it (union-find connector marking at generation
+ red ramp).

LANDED tSYS2LANES-5 2026-12-10 (SEAM G3 — THE LANE RED-FLAG "CLEAR SITE":
CLOSED AS NONEXISTENT, AND THE ACTIVITY SEMANTIC REFUTED. Zero capture;
exhaustive byte sweep + 34-bank save census; docs/re/_wip_tSYS2LANES5.md
F1..F5; scripts tSYS2LANES5_bytesweep.py / _census.py / _census2.py.
(1) G3 CLOSED AS NONEXISTENT: an exhaustive 32-bit write-sweep of code
[0x14bb0,0x82bb0) for every form that can touch byte lane+0x23 (opcodes
0x80/81/83 grp add/adc/sbb/and/sub/xor, 0x88/0x89 mov, 0xc6/0xc7 mov-imm;
mod=01 disp8 + SIB + disp32; displacements 0x20..0x23 so overlapping word/
dword writes are caught) finds NO CLEAR of bit0 anywhere. The only writers:
0x247f7 or|=1 (fn 0x2446c ship-in-lane), 0x4cbfd/0x4cc0e (bit-1 pair),
0x440a6 (race-row context, not a lane). The earlier "grep the linear r331
disasm" method was structurally unable to find an overlapping write; the
byte sweep is the reusable tool.
(2) THE F4 "SHIP-TRANSIT ACTIVITY" SEMANTIC IS REFUTED BY CENSUS: bit0 of
lane+0x23 (stride-0x27 pool ds:0x16147, count WORD ds:0x177d3) is set on
EXACTLY the lanes with index >= star count (WORD ds:0x16145) in EVERY save
of 33 campaign banks (turns 1086..1255 across bank-t261-final-1096/1150/
1236, t289-stall2, t438-ring-2200, the play banks — ZERO cleared/set
transitions between consecutive saves) AND in the tutorial bank
(bank-t273-tutorial645 t645: 56 lanes, flagged exactly 50..55). A transit
flag cannot be invariant across 170 turns and two games with the same
index rule: the flag is INDEX-STRUCTURAL (the tail entries of the lane
array, count-minus-star-count of them). Corroboration: the t338 pixel
census found the red ramp 0x70..0x73 in EIGHT clusters = the eight flagged
lanes under the 0x29c81 colour law (mode 0 && bit0 -> RED).
(3) THE 0x2525e TURN-ADVANCE LOOP CLEARS lane+0x21/+0x22, NOT +0x23:
`66 c7 42 21 00 00 mov WORD [edx+0x21],0` (little-endian word = bytes +0x21
+0x22) in the loop bounded by WORD ds:0x177d3 stride 0x27 base ebp+0x3337
(= DS+0x16147 lane pool, arithmetic identity proven via the campaign base
ebp=0x12e10 family); that IS the clear site for the +0x21 visibility byte
(the re-setter is the 0x24274 call at 0x252bc gated on the diplomacy row
byte [[0x12e16+494*r]+0x14] bit (1<<race)). The enclosing fn 0x25056..
0x252fa is a turn-advance pass (diplomacy loop over [ebp+6] stride 0x1ee,
turn counter inc [ebp+0], end-ctrl 0x24a34 call at 0x252e9). A LINEAR
objdump desync artifact at 0x2525f (misreads the 0x66 prefix as a dword
write covering +0x23) is EXPOSED and corrected — the exact failure mode
the sweep was built to avoid.
(4) OPENED G3b (named, next task): WHAT the tail lanes ARE. Not a distance
class (flagged dists 477..776 vs unflagged 85..864, 53/58 endpoints
resolved to star xyz); no sorted-pair duplicates; both counts have ZERO
disp32 writers in the image (ds:0x177d3 11 sites all reads, ds:0x16145 21
sites all reads) -> bulk-load provenance, discriminating needs a second
distinct map or the scenario lane table. OPENED G3c: 5 lane endpoints in
56.sav point off the 50-star stride-96 grid. OPENED G4: msg-0x326 helper
0x56ca4 MEASURED = vtable-slot-2 dispatch into a child-pointer array
([obj+0x4226]>>16 guard, index edx*3, call [[child]+0xa7 +8]) — same idiom
as BatListWnd tSYS2-DETAIL-2; the terminal handler lives in the system-view
window object's runtime vtable, not resident in any banked save (F14
negative re-confirmed) — needs a live capture, named not chased.
LEDGER: OQ-SYSSCR row annotated (G3 CLOSED AS NONEXISTENT, G3b/G3c/G4
named); row stays OPEN. No port change: the red-lane colour is not ported
today and modelling it waits on G3b (seam L1 unchanged). No rewrite/src
change, no CHANGELOG line (docs+scripts iteration).

LANDED tSYS2-DETAIL-2 2026-12-10 (the system-screen detail-panel ITEM ART +
GREY-STATE + ROW PITCH — CLOSED AT MEASUREMENT, ITEM ART PORTED. Zero
capture; recursive-descent disasm (scripts/tSHIPYARD2_disasm.py) + the Vega
II witness frame + banked-save RAM; docs/re/_wip_tSYS2DETAIL2{,_F2b,_F3,_F5}.md.
(1) THE ROW PAINTER IS FOUND: the BatListWnd msg-handler 0x16741 has FOUR
arms that each install a row painter through setter 0x33458 (writes
[obj+0x8fa]) AND set the row pitch `mov word [list+0x8c9],0x54` = 84 px; the
BUILD-SLOT arm 0x16aba installs fn 0x15428 and sets pitch 84 at 0x16ac0 —
THE PITCH IS CLOSED FROM THE INSTALLER, not from the one-row witness (F13's
seam). Dispatch 0x33293 `call [esi+0x8fa]` with ebx=row mode word
[list+0xcb+8i], edx=row entry [list+0xc7+8i], ecx=-1 (0x33058 loop).
(2) ITEM ART LAW (0x1543d..0x154d3): lib = cache slot WORD ds:0x6fd80 =
loader slot 30 = data\planitem.shp; RECORD INDEX == THE PLANITEM ITEM ID
(0x15484/0x154b4 `mov bl/al,[esi+1]` = entry byte 1 = the item id, straight
as the blit record arg); CENTRED in the row rect by helper 0x2fed0 (content
topleft = rect.xy + (rectWH-bboxWH)/2 sar-rounded, blit adds the record's
SIGNED bbox back); row rect = (BatListWnd.x0+1, y0+1+84i, x1-1-x0-1, 84).
WITNESS FIT: item 28 rec28 bbox(-34,-25,34,28) 69x54 -> content corner
(518,158) = the measured Vega II ink x518..586 y158..210, EXACT-COLOUR FIT
1.0000 vs runner-up 0.2175 (scripts/tSYS2D2_rowartfit.py, 39-record
discriminator). PORTED: ui.cpp detail-row loop blits planitemLib rec==item
at the centred anchor; pins test_detailart_tsys2detail2 (2 tests,
MUTATION-CAUGHT 2/2 — dropping the bbox correction fails both); suite 895/0;
CHANGELOG line added.
(3) GREY-STATE 0x39b6c IS A 4-CASE ITEM PARAMETER TABLE, NOT AN AVAILABILITY
TEST: 28->(45,7,1) 29->(45,7,3) 30->(90,8,3) 17->(200,0,2), others
unwritten (unreachable — include gate 0x16b7c admits flag-4 items only);
caller 0x16bd0 tests the SECOND out-param, so row mode 1 (grey) iff OUT_b !=
0 AND the slot progress-seed high byte == 0 (Tractor Beam 17, b=0, NEVER
grey; tPLN26 0x38b54 seeds WORD[cell+2] |= progress<<8).
(4) GREY-LEG RENDERING (fn 0x15428 grey leg 0x15495..0x154ba/0x15559..):
sprite via TINTED blit 0x5cf96 tint dword ds:0x48c33+0x700 (runtime value
0xf000ca60->0xf000d160 in 20/20 banked saves, an allocator pointer — the
tint STRUCTURE contents stay unread); selection bar 0x96 SKIPPED (0x15462
tests mode==0); text ink is the SAME 0x13+4*T18[race] green as the normal
leg; the grey leg ADDS string-table index 0 = "(depleted)". CORRECTION
TRAIL (F5 supersedes F3's first draft): 0x21a20 is the GLOBAL STRING TABLE
ACCESSOR (index in eax, table ptr [0x10ba8]+delta, bound [0x12e0c], assert
0x2a428 file 0xa53 line 0x1ea on out-of-range; table read from save 60.sav
runtime RAM: 0 '(depleted)' 1 '(insufficient power)' 2 'Unknown' 3 'Sun %s'
4 'Planet %s' 5 newline-Owned-by 8 'Star Lane' 9 'Red Link' 12 'Extinct'),
NOT a dim-ink mapper; 0x2fb38 is the TEXT DRAW ROUTINE (ecx=string,
ebx=x-offset, flags &0x10/&1/&4 = right/centre/left, ink byte -> struct+0xf3).
(5) NEGATIVE: no grey row exists in any banked save or capture (row
interiors pure black + text + sprite), so the grey row's RENDERED look
(strike-through? dim overlay? '(depleted)' placement) stays a NAMED SEAM —
the grey LAW is closed, the look is not witnessed.
NAMED SEAM (honest negative): the four installer painter immediates at file
0x16799/0x16909/0x16ac9/0x16c26 are UNAPPLIED LE fixups in
ascend_restored.bin (IMAGE-class fixups only, fixup_sites.tsv has no site
there; the runtime image is not resident in the .sav Memory members —
payload-code probe finds nothing), so the other three arms' painter
identities 0x14bc0/0x15218/0x14bc0 rest on the disasm of the arm code
around the dead immediates, and arm 3's 0x15218 is the least certain.
scripts tSYS2D2_rowartfit/paintptr/greyingk/settercallers/vslothunt.
