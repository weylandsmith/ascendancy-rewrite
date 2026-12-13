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
updated: 2026-12-13T04:15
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
NEXT tRIGASK (PUT THE CAPTURE-RIG DECISION AND THE TWO OPEN RULINGS IN FRONT
OF THE USER ON ONE RULING PAGE — THE RIG-FREE LEDGER IS NOW EMPTY). tEVENTBTN
closed the last offline-measurable seam it knew of, and everything still open
needs a WORKING DOSBOX-X CAPTURE RIG or a USER RULING, not another offline
probe:
  (1) RIG (D41, DECISIONS.md:1175, asked 2026-11-30, still unanswered): the
      production playcap session died 2026-11-26 and nothing has banked a
      sitting since, so the loop's "new play sitting" wake-check cannot fire.
      THREE named witnesses wait on exactly one sitting (see the
      BLOCKED-ON-RIG row below): an absolute-scale vendor grab of the ability
      modal with both bars up (upgrades the tEVENTBTN ability-dialog anchor
      from code-verified to pixel-verified, docs/re/_wip_tEVENTBTN.md W11); a
      vendor dialog opened on a NON-MAP screen, the only way to witness the
      X0=152 branch of the 0x33f40 mode switch ([0x7e582] has 28 readers and
      ZERO writers in the payload); and the fleet-row y-clip BITE (species
      3/9/16/18/20 in vendor row >= 1, tFLEETROW-2 F11). Ask: restart the rig,
      OR declare these witnesses permanently unwitnessed and the seams closed
      code-verified-only — a ruling the loop must not make for the user.
  (2) RULINGS ALREADY ASKED AND UNANSWERED: D40 (save writer: accept-refusal
      vs commission, DECISIONS.md:1163) and the readout race-name-prefix
      roster-model choice (queue row below).
HOW TO RUN THE ASK: the user does not answer text prompts (time-poor); the
same choices answered fast on the visual ruling page (images + radio buttons
on a local URL — scripts/t413_grading_page.py + work/r1/d1page/server.py is
the existing pattern). Put the three rig witnesses and the two rulings on ONE
page, land the page URL in STATE.md, and stop.
DO NOT spend an iteration on another offline probe: every offline route has
been walked to a dead end this month (save-scan route closed by
tSYSVIEWBANK-1; the last rig-free geometry seam closed by tEVENTBTN).
Ordering rationale: an iteration that asks is worth more than an iteration
that re-probes a closed ledger.


## QUEUE (flat — one row per task; the row under NEXT ACTION is the assignment)
## Standing rule: user-reported defects outrank offline census work. Superseded
## queue rows are DELETED, never nested below the live one — git history is the
## archive (nesting is what grew STATE.md to 925 KB). Finished-work history:
## docs/LANDED-ARCHIVE.md — grep it there, not in STATE.md.
(BLOCKED-ON-RIG, do not spend an iteration on it) the THREE witnesses
    tEVENTBTN named 2026-12-13 (docs/re/_wip_tEVENTBTN.md W11 + the
    OQ-RESEARCH seam): (a) an ABSOLUTE-SCALE vendor grab of the ABILITY modal
    with both bars up; (b) a vendor dialog opened on a NON-MAP screen (the
    only witness for the X0=152 branch of the 0x33f40 mode switch — [0x7e582]
    has 28 readers and ZERO writers inside 0x14bb0..0x82bb0); (c) the
    vendor-side y-clip BITE on the fleet rows (species 3/9/16/18/20 in vendor
    row >= 1, tFLEETROW-2 F11). All three are one dosbox-x sitting.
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
(BLOCKED-ON-CAPTURE, do not spend an iteration on save scans) BG2-B/C
    residues (named seams on the nebula ring, no user report). tSYSVIEWBANK-1
    2026-12-11 CLOSED THE SAVE-SCAN ROUTE FOR GOOD (docs/re/
    _wip_tSYSVIEWBANK1.md F9, docs/REFUTED-ROUTES.md 2026-12-11): the projected
    kind-4 item array is resident in ZERO of the 786 readable save blobs over
    403 dirs — no save bank can yield the per-capture camera yaw (BG2-B), and
    the kind-4 draw gate is 0xffffffff in 786/786 saves so OFF has never been
    witnessed (BG2-C, needs a live capture with the option toggled). BG2-A and
    its seed-source residue are CLOSED (tNEBRNG-1/tNEBRNG-2, LANDED 2026-12-11
    — the seed is cosmos.txt's SEED field with a clock fallback, not saved).
(BLOCKED-ON-CAPTURE, do not spend an iteration on save scans) PER-PLANET
    FIELD-POSITION LAW (D44 named seam): the orbit pair orbits the galactic
    origin (r1-savestate law), the system-view planet placement is unresolved
    (orbit-pair hypothesis REFUTED, _wip_tSYS2SUN probe6). Same blocker: the
    projected item state is in no save, so this needs a LIVE capture of the
    system view, not another save scan.
CLOSED — DO NOT RE-RUN (flat index; detail lives in the named docs/re file
and the ledger row, git history holds the old prose): tEVENTBTN
(_wip_tEVENTBTN.md), tABILS1 (_wip_tABILS1.md), tSYS2LANES-10
(_wip_tSYS2LANES10.md), tSYS2LANES-9 (_wip_tSYS2LANES9.md), tSYS2LANES-8
(_wip_tSYS2LANES8.md), tSHIPYARD-4c (_wip_tSHIPYARD4c.md), tORBIT-CELL-C
(_wip_tORBITCELLC.md), tORBIT-CELL-B / tORBIT-CELL (_wip_tORBITCELL.md),
tNEBRNG-2 / tNEBRNG-1 (_wip_tNEBRNG2.md / _wip_tNEBRNG1.md), tSYS2FOCAL-1..5
(_wip_tSYS2FOCAL*.md), tSYSVIEWBANK-1 (_wip_tSYSVIEWBANK1.md), tSYS2LANES-11
(_wip_tSYS2LANES11.md), tSYS2-SHIPART (_wip_tSYS2SHIPART.md), tFLEETROW-1
(_wip_tFLEETROW1.md), tFLEETROW-2-CLIP / tFLEETROW-2-WITNESS / tFLEETROW-2-ROW2
(_wip_tFLEETROW2.md F1-F11), plus every older task in docs/LANDED-ARCHIVE.md.


# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

LANDED tEVENTBTN 2026-12-13 (THE EVENT-NOTICE AND ABILITY DIALOGS SHARE ONE
PAINT-TIME BUTTON LAW, AND THE WINDOW RECT BOTH OF THEM USE IS ONE THE CODE
WRITES AT OPEN TIME, NOT THE ONE windows.txt PRINTS)
WHAT WAS ASKED: does the EVENTWIN notice dialog lay its buttons by the
tABILS1 paint-time band law, and are the port's static windows.txt rects
(EVENTBUTTON0 70,320-180,345 / EVENTBUTTON1 275,320-385,345) wrong?
VERDICT: YES the band law, and YES the static rects are wrong, and a THIRD
defect was found underneath both — the window RECT itself is a placeholder.
(a) EVENTWIN's paint slot is a bare `jmp 0x34a04`, the same layout pass
    tABILS1 measured for ABILITYWIN, reached via EVENTWIN's paint proc; the
    help-block loader 0x34148 arms each `button` record's child with msg 14
    (0x34489 -> 0x56ca4 -> 0x33ff8 -> 0x336b4 `cmp dx,0xe / jbe 0x30dbb`), and
    the pass gives every ARMED child an EQUAL COLUMN of the band
    (0x34aad..0x34b1d: cursor [win+8]+8, stop [win+8]+0x147, top [win+0xc]+0xd9,
    bottom [win+0xc]+0xf7, split by the signed idiv at 0x34b02).
(b) THE RECT IS WRITTEN, NOT READ: the generic help-dialog opener 0x33f40 —
    which the EVENTWIN notifier 0x2ab04 calls at 0x2ab4f AND the ABILITYWIN
    opener 0x37b14 calls at 0x37b5e — OVERWRITES [win+8/+0xc/+0x10/+0x14]
    UNCONDITIONALLY at 0x33fa6..0x33fef from a switch on [0x7e582]>>16:
    X0 = 0x50 for modes {0,1,7,8,0x10,0x14} else 0x98, Y0 = 0x78,
    X1 = X0+0x14f, Y1 = Y0+0xff, i.e. the map-screen dialog is 80,120-415,375,
    NOT the windows.txt row 60,100-395,355. Nothing rewrites those four fields
    before either dialog paints (measured 0 writes in 0x37b5e..0x37cf8).
(c) PIXEL PROOF on the scale-1.0 vendor EVENTWIN grab
    work/r1/t298-run2-swallowed-popup/_raw_11_popup.png (content box img
    80..719 x 100..579 = guest 640x480 1:1; scripts/tEVENTBTN_pixlaw.py +
    tEVENTBTN_pixbar.py + tEVENTBTN_pixtext.py): frame lines at guest x
    80.5/408.5 y 120.5/369.5 (runtime rect 0.5 px out, table row 20 px out);
    button bar ONE continuous dark run guest x 87..407 on rows 337..367
    (predicted band 88..407 / 337..367 — the static rects' predicted 95-px
    gap at x 180..275 is ABSENT from the witness); label ink centroids 167.0
    and 327.0 vs the predicted equal-half centres 167.5 / 327.0 (the static
    rects predict 125 / 330, 42 px out on button 1); body-text left ink at
    guest x 101 = win.x0+0xf (95) + the 6 px glyph inset, while the table row
    would put the draw box at 75 and nothing measures left of 101.
(d) WHY tABILS1 COULD NOT SEE THIS, stated as algebra so nobody re-derives it:
    fitting a scaled witness's frame lines to an assumed X0=H gives
    ox = fL - H*sx, so a feature at guest x lands at img ox + (H+x)*sx =
    fL + x*sx — H CANCELS. The scaled witnesses can prove the SPLIT (and do:
    predicted img 245.7/474.0 vs measured 245.0/477.0) and can NEVER prove the
    ANCHOR. Only an absolute-scale grab can. An earlier draft of this finding
    quoted 1.25/1.15 px deltas from a bad row detector; WITHDRAWN, the honest
    numbers are the ones in (c). scripts/tEVENTBTN_pixabil.py is kept as the
    demonstration of the trap, not as evidence.
(e) THE ONE-BUTTON CASE the task asked for: one `button` record arms one child,
    the idiv divisor is 1, so the OK takes the WHOLE band 88..407 (centre
    247.5). The port's static OK rect centred at 330 — ~83 px right of where
    the vendor draws it, and its hit rect was wrong the same way.
PORTED (suite 926/0): layout.h gains kHelpDialogWin {80,120,415,375} +
bandX0/X1/Y0/Y1(Rect) + buttonBandEdges(Rect,armed) (the idiv split, trunc
toward 0) and noticeButtons(topic) now returns BAND COLUMNS (2-button 88..247 /
247..407 at y 337..367; 1-button the whole 88..407); abilitylaw.h/.cpp move
kAbilityWin to the runtime rect 80,120-415,375 and the band helpers delegate to
layout.h so both dialogs share ONE law in ONE place; ui.cpp's notice hit rects
now come from the SAME noticeButtons() call the painter uses (paint and hit can
no longer disagree — the old code drew band columns and hit-tested the dead
static rects) and the notice body anchor is window-relative `nw.y0 + 120`
(was the hard-coded 220 = 100+120 off the dead row). Pins retargeted in
test_speciesmenu_t409, test_researchnotice_tres21, test_abilityfire_tres23,
test_abilitygate_tabiluse. CHANGELOG line added.
STILL OPEN, HONESTLY: ABILITYWIN's own ANCHOR is code-verified only — no
absolute-scale vendor grab of that modal exists (the 640x480 ability PNGs in
work/r1 are OUR port's renders: work/r1/loop/ability-open.png and its
t413_grading_page.py:95 copy t414-ability-full.png, which is why they read
60,100-395,355 — the PORT's rect, not evidence about the vendor's), and the
non-map-screen X0=152 branch is unwitnessed because [0x7e582] has 28 readers
and ZERO writers inside 0x14bb0..0x82bb0. Both are named in the queue as
one-sitting rig asks. docs/re/_wip_tEVENTBTN.md W1..W12 holds the full chain.


LANDED tABILS1 2026-12-13 (THE ABILITY DIALOG'S BUTTON SPLIT IS A PAINT-TIME
LAYOUT PASS, MEASURED END TO END AND PIXEL-CONFIRMED; THE PORT NOW SPLITS
EQUAL COLUMNS AND A HIDDEN BUTTON TAKES NO COLUMN)
The seam (OQ-RESEARCH residue S1): windows.txt gives ABILBUTTON0/1 the SAME
rect 60,100-395,355 + SENDMESSAGE 50, so the TABLE cannot split the two faces;
tMSGPARAM1 W8 concluded "must be PAINTER-side". HALF RIGHT — it is a CHILD-RECT
property written AT PAINT TIME. THE SITE: layout pass 0x34a04 (loop
0x34a7d..0x34b1d, equal-column idiv 0x34b02), sole caller image-wide 0x37cff =
the FIRST call of ABILITYWIN's paint proc 0x37cf8 = class vtable +0xc at
restored 0x88940 (u32 scan of work/ascend_restored.bin; the generic dialog
vtable 0x888a4/0x888a8 pairs msg proc 0x33ff8 with this same paint proc, so
ABILITYWIN paint CHAINS into generic dialog paint). THE CHAIN (W9): each help
`button` record becomes a child window (loader 0x3443a) armed with msg 14 at
0x34489 -> generic msg proc arm 0x336b4 -> 0x30dbb `mov [child+0x35],-1` (the
"no column yet" marker the layout filters at 0x34a95) -> 0x34a04 writes the
child's X0/Y0/X1/Y1 (+8/+0xc/+0x10/+0x14, audio.md S6.9 field order) as an
EQUAL COLUMN of band x [X0+8, X0+327] y [Y0+217, Y0+247] -> the click router
0x30e0e hit-tests THOSE EXACT FIELDS and posts that record's own SENDMESSAGE
+0x45 / SENDPARAM1 +0x47. HIDING A CHILD (WM 0x56ca4 mode 2 -> 0x30d63 `mov
[w+0x35],0`) DISARMS ITS SLOT: the survivor takes the WHOLE BAND — this
CORRECTS tABIL-USE-2's "slot reserved, survivor does not slide". BPOS/BL/BR
loader positioning is REFUTED for this dialog (help.txt uses BPOS zero times).
PIXEL-CONFIRMED on both user witnesses (scripts/tABILS1_pixlaw.py; sx/ox fit
from the dialog's own frame lines so label centres are PURE predictions):
READY label centres measure guest 147.0 / 309.1 vs predicted equal-column
147.5 / 307.0 (-0.52 / +2.07 px); CHARGING (child[0] hidden) measures 228.3 vs
the whole-band prediction 227.5 (+0.80) — refuting the reserved-slot reading by
~80 image px and the port's old text-width left-packing by ~50. PORT: ability
law.h abilityButtonBandX0/X1/Y0/Y1 + equal-column splitter (hidden children
consume no column), ui.cpp draw loop uses the same band; pins updated in
test_abilitygate_tabiluse.cpp + test_abilityfire_tres23.cpp; MUTATION 2/2
CAUGHT (scripts/tABILS1_mutate.py: M1 band inset +1, M2 reserved-slot
regression), suite 926/0 zero warnings. CHANGELOG line added 2026-12-13.
LAW docs/re/_wip_tABILS1.md W1..W10. NEXT: tEVENTBTN (does the EVENTWIN notice
modal lay its buttons by this same band — the port hits static rects on the
SAME 60,100-395,355 window, and one-button notices would sit ~100 px off).

LANDED tMSGPARAM1 2026-12-13 (THE WINDOW LIBRARY'S MSG->PARAM1 FORWARDING
SITE IS MEASURED END TO END, AND THE RECORD FIELD MAP IT IMPLIES CORRECTS A
ONE-SLOT ERROR IN docs/re/audio.md)
docs/re/_wip_tMSGPARAM1.md W1..W8; scripts/tMSGPARAM1_dis.py (file-offset
capstone disasm), tMSGPARAM1_scan.py (RESYNCING scan — TOOLING LAW: capstone's
disasm() generator STOPS at the first undecodable byte, so a naive
whole-segment scan silently covers only the first KB and returned ZERO hits for
disp 0x45 while `mov word [eax+0x45],0` at 0x30bc7 is in range; scan() resumes
one byte past each failure and any whole-segment census MUST use it),
tMSGPARAM1_parserstores.py, tMSGPARAM1_posters.py. All static, zero capture.
THE FORWARDING SITE (the named residue): the generic router's msg 4/5 arm
0x30e0e rect-tests then loads the widget record's SENDMESSAGE WORD [w+0x45]
(0x30e35), SENDPARAM1 DWORD [w+0x47] (0x30e32) and SENDPARAM2 DWORD [w+0x4b]
(0x30e3f), applies the 999 (0x3e7) "substitute the live click coordinate"
sentinel per field (0x30e42/0x30e4b/0x30e5a), then either posts to the PARENT
window NOW at 0x30ecb (0x56ca4: edx=[w+0x63] parent slot, ebx=msg, ecx=param1,
stack param2) or queues it at 0x30e8d (0x56ad4: edx=msg, ebx=param1, ecx=param2
-> 10-byte queue record msg WORD [reg+0x422c+i*10] / param1 DWORD +0x422e /
param2 +0x4232, head [reg+0x44aa], count word [reg+0x44ac], drained by the
drainer 0x55e02..0x55e5a which memcpy's 0x140 bytes and zeroes the count).
DELIVERY CONVENTION, measured at BOTH legs: the window proc is vtable
[w+0xa7] slot +8 called as eax=window, edx=MSG, ebx=PARAM1, ecx=param2 (direct
0x56cd7 `movsx edx,di; call [esi+8]`; queue drain 0x56c60..0x56c74
`mov edx,[esp+6]; sar edx,0x10 / mov ecx,[esp+4] / mov ebx,[esp]`). That ebx is
what ABILITYWIN's 0x37c9c `cmp ebx,1` FIRE test reads, and what PLANETALLOC
spills to [ebp-0x14] at 0x3aa1a and tests `cmp dword [ebp-0x14],1` at 0x3b707
-> `mov word [eax+0xae],0xffff` (the tPF6-b PLBUILD-opens-UNARMED law, now
re-derived from the register side).
FIELD MAP (the assignment's answer): SENDMESSAGE WORD +0x45 / SENDPARAM1 DWORD
+0x47 / SENDPARAM2 DWORD +0x4b / HELPINDEX +0x4f / WINITEMS +0x6d, pinned by
the windows.txt parser's OWN scan order (fn 0x575e4: 0x57e7e -> +0x45, 0x57e98
-> +0x47, 0x57eb2 -> +0x4b, 0x57ecc -> +0x4f, 0x57f06 -> +0x6d, anchored on
t437's SOUNDCHANNEL store 0x57e7a -> +0x59) and CORROBORATED BY FORMAT STRINGS:
the four numeric fields scan with pool '%s %d' (0x30e9/0x30ef/0x30f5/0x3101 ->
file 0x85c99/9f/a5/cb1) while HELPINDEX alone scans '%s %s' (0x30fb -> 0x85cab)
because it takes a NAME ("plbuild"). Ctor initialises exactly this trio+HELPINDEX
at 0x30bc7/0x30bcd/0x30bd4/0x30bdb. NEGATIVE (do not re-hunt): the keyword
strings SENDMESSAGE/SENDPARAM1/HELPINDEX are NOT in the payload at all
(case-insensitive count 0) — the parser matches POSITIONALLY, so windows.txt
field ORDER is the mapping.
CORRECTION LANDED: docs/re/audio.md S6.9 step 1 listed the order as
SENDMESSAGE (+0x45) -> SENDPARAM1 (+0x4b) -> SENDPARAM2 (+0x4f) — it skipped
+0x47 and shifted both fields one slot high. Corrected in place with the cited
sites; t437's own SOUNDCHANNEL +0x59 conclusion is UNAFFECTED (store 0x57e7a
and read 0x30e65 re-confirmed verbatim). Third independent corroboration of
+0x47: the paint-key selector 0x3cc15 `mov eax,[eax+0x47]` + the 4->3 and
msg==51->4 remaps (planets-ui.md S2, pinned by test_planetwin_t276), and the
second poster pair 0x2f320/0x2f4ed (ecx=[w+0x4b], edx=[w+0x43]>>16,
ebx=[w+0x47] -> the same 0x56ad4).
HELP-BLOCK CHILD SIDE: the loader's `MSG` arm (tag 0x1a13 = file 0x845c3)
stores the block's `msg N` at 0x3450f `mov [edx+0x47],eax` — the ONLY store to
+0x47 in the code segment outside the ctor, and the loader NEVER touches +0x45,
so a help-block button's param1 comes ONLY from its `msg` line and its dispatch
msg ONLY from windows.txt. That closes tRES23's "msg 50 with SENDPARAM1 = the
button's declared msg" end-to-end instead of by table agreement.
HONEST NEGATIVE (S1 stays open): the help-block-geometry explanation for the
ABILBUTTON0/1 shared-rect split is REFUTED — `help abil19` (help.txt
2421-2444 verbatim) gives `pos` lines to its three text blocks only, both
`button` records have none, and the loader zeroes the child rect words
(0x343ac..0x343c1) before the SHAPE arm (0x343d7 `'%s %d %d %d %d'` ->
[child+1]/[+3]/[+0x13]/[+0x15]). With both ABILBUTTONs also sharing windows.txt
rect 60,100-395,355 and SENDMESSAGE 50, the split cannot be a child-rect
property: it is PAINTER-side. NEXT = tABILS1.
NO PORT DELTA: rewrite/src already reads SENDPARAM1 as the widget command id
(ui/boot.h `int param1`, ui/planetwin.h paintKey from +0x47 with the two
remaps), so no rewrite/src change and no CHANGELOG line this iteration.

LANDED tFLEETROW-2-ROW2 2026-12-13 (THE FLEET ROW'S CLIP RECT IS PROVEN A
PER-ROW RECT ON TWO LIVE PLAYER-BUILT ROWS, AND THE VENDOR'S OWN MULTI-ROW
GEOMETRY IS MEASURED RIG-FREE FROM THE BANKED USER GRABS)
docs/re/_wip_tFLEETROW2.md F9/F10/F11; scripts/tFLEETROW2_fleet_witness.py
(--rows 2), scripts/tFLEETROW2_fleet_census.py (--row N), scripts/
tFLEETROW2_vendor_rowcensus.py (new, offline vendor-grab census).
PORT SIDE (run /tmp/tfr2row2, exit 0, seed 5 species 20, ~260 s): a SECOND
player-built Ship lands in fleet row 1 (fleetRows(): transit rows then
orbiters, array order) and the species-20 class-3 art — composed box row-0
x 2..145 y 41..151, i.e. overhanging BOTH the x=8 and y=47 clip edges —
renders on row 1 at guest y 153..257, x 8..145: top edge EXACTLY the row-1
band top 47+106=153 (6 px of real ink cut), left edge EXACTLY 8. Row 0's band
is PIXEL-IDENTICAL between the one-row and two-row shots (0 changed pixels in
y 47..152 x 8..603), and the inter-row straddle zone y 147..152 gained ZERO
pixels when row 1 appeared — the clip rect is RE-DERIVED per row, rows do not
bleed. The row-1 ink mask equals the row-0 mask shifted by exactly +106 px
(pixel-identical after shift, symmetric text-line exclusion). THE PER-ROW
+106 TRANSLATION IN fleetlist.h IS NOW MEASURED, NOT INFERRED.
VENDOR SIDE (rig-free, scripts/tFLEETROW2_vendor_rowcensus.py on the banked
user grabs scratchpad/tFLEETROW-Shot-A.png / -Large-Shot-B.png, 4 fleet rows
each, species 19): calibration DERIVED (sx=936/640=1.4625 verified against the
FLEETWND frame edge; sy=(685-17)/480=1.3917 from the DOSBox menu bar,
corroborated by the bottom frame at guest 472) — a first attempt using sx for
y gave a spurious pitch 101.2; the grab is NOT isotropic. MEASURED: art-band
top deltas 148/148/148 and 146/149/148 image px = 106.3/106.1 guest px — the
FIRST vendor-side confirmation of kFleetRowPitch=106 (was port-side only);
per-row art-top offsets uniform across rows 0..3 (+22.7..+23.7 / +6.5..+7.9,
drift = the 0.3% sy error); and the x=8 clip cut holds on EVERY row (Shot B
class-3 art flush at guest x 8.2 on rows 0-3, Shot A class-1 starts 27.4
unclipped — the cut appears exactly when the art overhangs). HONEST NEGATIVE:
the vendor-side Y-BITE (band top cutting art) is still unwitnessed — every row
in the banked grabs is species 19 whose art top sits BELOW its band top; a
bite witness needs species 3/9/16/18/20 in vendor row >= 1 (R1 rig, queued).
TOOLING LAWS LEARNED (banked in _wip_tFLEETROW2.md): (1) screenshot grabs in
the witness driver MUST pass env=ENV (DISPLAY=:97) to `import` — a silent
empty-DISPLAY failure made the pixel modal detector blind and cascaded inert
clicks (two failed runs); (2) pixel modal detection is the AUTHORITATIVE
modal counter — one halt can queue TWO notices while logging ONE halt line
(run A: 5 halts / 6 dismissals), so log-count-driven dismissal undercounts;
(3) row-N census must apply the empty-list text-line exclusion to row 0 ONLY
(it masks row-1 art at y 158..173 otherwise). Row status: OQ fleet-row row
updated in OPEN-QUESTIONS.md; fleet-row clip law CLOSED on the port side,
vendor pitch + per-row x-clip measured, vendor y-bite named+queued.

LANDED tFLEETROW-2-WITNESS 2026-12-12 (THE FLEET-ROW CLIP IS MEASURED ON A
FLEET ROW THE PLAYER ACTUALLY BUILT — and the reason a passive witness could
never have worked is a MEASURED INCOME LAW)
docs/re/_wip_tFLEETROW2.md F5/F6/F7/F8; scripts/tFLEETROW2_fleet_witness.py
(replaces the dead scripts/t407_fleetlist_witness.sh), scripts/
tFLEETROW2_fleet_census.py, scripts/tFLEETROW2_census_smoke.py.
THE LIVE WITNESS PASSES (exit 0, seed 5 species 19, ~818 turns, 244 s wall,
run dir /tmp/tfr2wA): Laboratory -> tech row 0 -> Shipyard -> tech row 1 ->
Ship -> Ships rail, logged as "build complete star 13 item 2 cell 24 owner 0",
"... item 22 cell 45 owner 0", "... item 23 cell 46 owner 0", then "ui fleet
select row 0". THE CENSUS ON THAT ROW (fleet-empty.png taken BEFORE the ship
existed vs fleet-open.png after, so every differing pixel is something the row
drew; 7920 changed px, bbox x 8..481): row-0 ART ink left 8, top 57, right 140,
bottom 119, against the composed class-3 box x -4..140 y 55..119 (vendor
smship19 bbox + the 73/97 origin law) — 12 px TRIMMED FLUSH AT x=8 with 41 px
sitting EXACTLY ON x=8, nothing above band top 47 or below 152, right/bottom
landing exactly on the composed edges (no over-clip). NEGATIVE CONTROL: species
18, the one class-3 lib of 21 whose art does NOT overhang x, reports left 18
with ZERO px at x=8 while its composed top 42 IS trimmed flush at 47 — so the
census can fail in both directions and the y-clip is witnessed on its own.
THE NUMBERS MATCH THE INSTRUMENTED ROW EXACTLY (F5, --dbg-fleet-home) AND THE
USER's ORIGINAL-Game SCREENSHOTS (flush at guest x 8.2).
WHY NO PASSIVE WITNESS COULD EVER DO THIS (F6, the finding that mattered more
than the witness): the player's HOME WORLD EARNS ZERO RES. colonyChannel
(campaign.cpp:93-104) grants kColonyIncomeGrant 1.0 on the COMPRESSED IND
channel ONLY — "the uncompressed RES channel has NO grant: home worlds have acc
0 and +0x46 == 0 on 157/157 homes" — MEASURED over 89 UI turns: owner 0 bucket
0 add 0 EVERY turn while owners 1..6 accrued 15..29 (owner 1's first non-zero
bucket t62). So tech row 0 (cost 50 RES) can NEVER complete from a cold start
and the W1 plan (research first, then Shipyard) was UNREACHABLE, which is what
killed the 385-turn run last iteration. Laboratory (planitem idx 2, IND 0
RES 1 COST 50 REQ 255) is the ONLY tech-free RES producer, is offered at turn 0
("ui planlist opts n=5 [0,1,2,20,21]"), and completes in EXACTLY 50 turns at
the compressed IND grant of 1/turn; owner 0's bucket then reads 2/turn and prog
climbs 2/turn to cost 50. TWO DIAGNOSTICS THAT LOOK ALIKE: NO "dbg-res ...
owner 0" line at all = the study topic is UNSET (the idle leg `continue`s
BEFORE the print, campaign.cpp:2581-2586, mayPick = (o != kPlayer) ||
autoResearch_, autoResearch_ default false at campaign.h:1543 with NO setter
call anywhere in src — the vendor's self-managed toggle DAT_0x764ae is still a
NAMED UNWIRED SEAM); owner-0 lines present with bucket 0 = topic set, NO RES
PRODUCER BUILT. --dbg-res DOES fire on the UI path (108 lines / 18 turns), so
"no dbg-res in a UI log" is never a flag-wiring problem.
SIX REUSABLE UI-DRIVER LAWS, each bought with a failed run (F8 D1-D6): (1)
NEXTTURNCONT 594,67 lies INSIDE the planet screen's PLBUILD panel rect
463,8-632,106, so pumping turns with the planet view up TOGGLES THE PROJECT
LIST forever and advances ZERO turns — always return to the map first; (2)
Escape at the MAP screen QUITS THE CAMPAIGN TO THE TITLE
("ui quit cause=escape-key-at-bottom" -> "ui to title") and killed two runs, so
to_map() Escapes ONE press at a time re-reading the app's own "ui screen A -> B"
line — and a screen cache that is not re-read from the log is as bad as blind
(the first version did exactly that and quit anyway); (3) PLBUILD is a TOGGLE
(ui.cpp:2286) whose state is cleared SILENTLY on screen change
(ui.cpp:1175/1714/2538 log NOTHING), so no count of the open/close log lines
can know it — ensure_list_open() PROBES (click, require a NEW open line, retry
if it closed instead); (4) a PLANLIST row click only PICKS (ui.cpp:1980 closes
the list, no order lands) and the ORDER lands on the next CELL click, onto a
cell touching an ACTIVE one (planetview.cpp:381-387 four-way test -> "rejected,
cell refuses: no active neighbour"), so a campaign's FIRST order must target a
neighbour of "ui planet home-cb cell N size S surf F"; rejection CLEARS the
pick, so every attempt must re-pick; (5) the tile-centre law is
x = 410+col*34-ROW*34, y = 127+col*17+row*17 — dropping the row term makes
EVERY click land on one cell (96 sweep clicks, "ui planet tile 32" on nearly
all, ids=51 Cancel-only, the BUILD popup ids=54 never appearing); (6) a census
needs a TRUE baseline: two post-row shots differ only by the selection
highlight (270 px at x 160..481, the NAME column, zero art px) and the empty-
list line "No ships in transit ..." draws at interior.x0+8 = 15, y0+8 = 54 and
DISAPPEARS when a row appears, so its pixels land in the diff and FORGED a left
edge of 15/16 until the text rect was excluded — caught only because species 18
(art composing at x=18) reported left 16.
NOT PORTED, NOT A DEFECT: nothing in rewrite/src changed this iteration; the
clip law shipped in tFLEETROW-2-CLIP and this iteration only MEASURED it on the
live path. The one named residue stays open: the per-row y-shift 47+106i is
still INFERRED for rows > 0 (row 1 is next, port-side; the vendor's own second
row needs the R1 dosbox rig).


LANDED tFLEETROW-2-CLIP 2026-12-12 (THE FLEET ROW'S SHIP ART IS CLIPPED TO
ITS 596x106 BAND; THE t434b "MYSTERY" DEST STRUCT WAS THE CLIP RECT — THE
USER'S OWN SCREENSHOTS OF THE ORIGINAL CONFIRMED IT INDEPENDENTLY; OQ-PLNSCR
RESIDUE R1b CLOSED AT MEASUREMENT + PORTED).
docs/re/_wip_tFLEETROW2.md F1/F2/F3; scripts/tFLEETROW2_clipbite.py,
scripts/tFLEETROW2CLIP_mutate.sh (5/5 CAUGHT), pins
rewrite/tests/test_fleetrowclip_tfleetrow2clip.cpp x4; suite 926/0.
THE LAW. The t434b live-stop dump MEM_ARTSSHIPS#1_002E8974.BIN (24 bytes,
re-read verbatim this iteration: [pixptr 0x28a4f8, 8, 47, 603, 152, 625]) is
FUN_0005caac's CLIP RECT, not dimensions: the prologue (5caac.c:33-49) reads
[1]/[2] as x0/y0 (clamped >=0) and [3]/[4] as x1/y1 (clamped to the surface
dims; the empty-intersection return -2 is a RECT test), and the row walk
stops at clipY1 (5caac.c:105) -> INCLUSIVE bounds: band 8..603 x 47..152 =
596 x 106 px, height == the t253-measured row pitch kFleetRowPitch EXACTLY,
so row bands tile with no seam; row i clips to y [47+106i,152+106i] (the
per-row shift is INFERRED from pitch == inclusive height; the one live
witness is row 0 — named residue, not a port defect). SECOND INDEPENDENT
WITNESS (the user's own screenshots of the ORIGINAL game, day-1254 save,
scratchpad/tFLEETROW-{Large,Enormous}-Shot-B/C.png, measured
work/r1/fleetrow_verdict.py): Large + Enormous hulls sit FLUSH at guest
x 8.2 with a straight vertical cut down the full art height (a silhouette
narrows; a constant edge is a clip signature), zero art px left of the frame
inner edge (calibrated 7.5 from the pale band end / scale 1.4625 vs
windows.txt FLEETWND X0 7), class-1 rows start 31..45 unclipped. Two routes,
agree to a pixel. BITE TABLE (scripts/tFLEETROW2_clipbite.py, all 21 smship
libs, composed origin = anchor 73 + record L): x-clipped at 8 in class 0:0/21,
1:3/21, 2:9/21, 3:20/21 libs (race 19: class 2 at x=7, class 3 at x=-4 — the
tFLEETROW-1 prediction); y-clipped at 47 in 0/1/2/5 of 21 (worst tops y 41).
THE PORT FIX: ui.cpp fleet draw site wraps the row blit in
SDL_RenderSetClipRect(fleetRowArtClip(row)) — fleetlist.h kFleetArtClip
X0/X1/Y0/Y1 = 8/603/47/152 + fleetRowArtClip(row) (SDL rect (x,y,w,h) with
inclusive extent: 596x106) — origin math UNCHANGED (anchor 73 + record L/T;
clamping/shifting the origin is the fix shape F2 forbids, mutation M5 pins it
dead). SDL software-renderer clip semantics verified INCLUSIVE by a scratch
probe first (clip {8,20,40,10} paints x 8..47 y 20..29) — the vendor walk and
SDL agree, so the port clip is the vendor band verbatim.
THE PIXEL TEST (first in the suite): SDL_CreateSoftwareRenderer over a
640x480 surface, smship19 class 3 blitted at the composed origin x=-4 through
the row clip -> zero ink x<8 across the band, ink AT x=8 (the user's flush
cut), nothing above y47/below y152, right edge <=140; plus a NON-VACUITY
check that the class-3 record really carries ink in the source columns that
land at x<8 (decode-twice written mask, same law as blitShape). LESSON BANKED
(F3d): the first P3 read its expected band BACK FROM fleetRowArtClip and
mutant M1 (widen the helper to the full window) SURVIVED; the pixel test only
bites when the expected bounds are absolute literals the helper cannot move.
Second lesson: source pins must FORWARD-search (M4 survived an `npos > clip`
rfind comparison when the set-call was deleted — npos compares greater).
LEDGER: OQ-PLNSCR residue R1b CLOSED (the "resolve by capture" instruction
was satisfied WITHOUT a rig — the banked struct + prologue + user screenshots
were already in hand). The t407 witness-rebuild goal survives as
tFLEETROW-2-WITNESS (next action) — the live port-side confirmation + the
player-build click path, not the law.

LANDED tFLEETROW-1 2026-12-12 (THE FLEET-WINDOW ROW ART INDEX IS THE HULL
CLASS, AND ITS ORIGIN IS ANCHOR + THE RECORD'S OWN SIGNED BBOX — THE
"drawer NOT LOCATED" PREMISE WAS STALE, THE REAL DEFECT WAS BIGGER THAN THE
CONSTANT; OQ-PLNSCR RESIDUE R1 CLOSED AT MEASUREMENT + PORTED).
docs/re/_wip_tFLEETROW1.md F0-F7; scripts/tFLEETROW1_dims.py /
tFLEETROW1_rows.py / tFLEETROW1_row3.py / tFLEETROW1_mutate.sh.
F0 THE PREMISE WAS WRONG AND THE WORK WAS HALF-DONE ALREADY: t434/t434b
(2026-11-20) had ALREADY located and LIVE-WITNESSED the fleet-row painter
(fn 0x50d12, identity pinned by static #143's only arg-0x8f site at 0x50dc5;
blit stop 0x50d49, run dbg-t434b2-a1) — the STATE.md residue text was written
off t434 F5's misreading that t434b F4 had already corrected in the same
document. Re-read of 0x50d39..0x50d49 settles it: `push 0x32 (y) / mov
edx,[esi+0xa7] / push 0x41 (x) / sar edx,0x18 / push edx (RECORD INDEX) / push
payload / push struct / call 0x5caac` — THE PUSHED RECORD INDEX IS
BYTE3([rec+0xa7]) == THE HULL CLASS, i.e. the same quantity tORBIT-CELL-C C1
measured as +0xaa on 21626/21626 live records. The 0x41 is the X ORIGIN (the
cdecl first-pushed is the LAST param; 5caac.c:58 indexes the payload direction
table with param_3, it is not a record count). So the fixed kFleetArtRecord=1
was wrong on exactly the human's 6072 class-2/3 records of 11815, as R1 said.
THE LIB IS THE VIEWER'S OWN RACE LIB FOR EVERY ROW (slot global WORD
ds:0x895c2 carries NO owner index — the fleet window is a per-race list,
census fn 0x40ec0 takes the race byte; payload byte-identical to smship19.shp,
t434b F6), so UNLIKE the orbital arm 0x3c936 WORD[ds:0x6fd60+2*OWNER]
(tSYS2-SHIPART) there is no owner keying here. All 21 smship libs hold EXACTLY
4 records (scripts/tFLEETROW1_dims.py), so the class domain 0..3 IS the record
domain.
F2 THE DEFECT THE CONSTANT FRAMING HID: 0x5caac composes the origin as
arg + dest_struct + THE RECORD'S OWN SIGNED BBOX CORNER (5caac.c:58-64, live
struct[+4]=8 / struct[+8]=47 from the t434b stop), so t434b's banked constants
kFleetArtX=27 / kFleetArtDy=19 were the CLASS-1 composition folded shut
(65+8-46, 50+47-26). The per-record L/T differ by class in EVERY lib (all 21:
L -25..-78, T -6..-55 over the 84 records), so even a per-class record index
drawn at 27/19 would still have put classes 0/2/3 at the class-1 corner.
Composed origins for race 19: class0 (46, rowTop+28), class1 (27,+19),
class2 (7,+4), class3 (-4,+3).
WITNESS (scripts/tFLEETROW1_rows.py, work/screens/t253/fleet_open_game.png
640x480 native, art column x8..157, row band clipped rowTop+14..+70): ALL FOUR
ROWS measure ink x27..121 (95 px) at y rowTop+19..+60 (42 px) with IDENTICAL
counts 2414/2414/2414/2414 — the class-1 record's bbox-diff extent (96x42, one
transparent edge column) at the class-1 composed origin. THIS ALSO CLOSES
t434b's honest SIZE RESIDUAL: its "record dims 49x15 != ink 95x42" was the
(R,B) HALF of the signed bbox quad read as a u16 pair; the dims law is the
bbox DIFF (R-L+1, B-T+1) which the port's shp.cpp:176-179 already implements.
An UNCLIPPED row-3 band reads 150x87 only because the window footer ink
(y472..475, x8..157) falls inside the 106-px row band (tFLEETROW1_row3.py
separates them). All four witnessed rows are CLASS 1, so no banked screenshot
witnesses class-2/3 art — that origin is COMPOSED from the cited law +
measured L/T, not witnessed (residue R1b).
PORT: fleetlist.h kFleetArtRecord (fixed 1) REPLACED by
fleetRowArtRecord(hullClass) clamp 0..3, and the origin constants become the
ANCHOR pair kFleetArtAnchorX=73 / kFleetArtAnchorDy=45 with the per-record
L/T added at the draw site (ui.cpp fleet rows); kFleetArtX/kFleetArtDy remain
as the derived class-1 witness (anchor + rec1 L/T == 27 / rowTop+19) so the
t434b pin keeps its teeth. Draw site guards rowRec < lib.count() (record() is
unchecked; a refused lib load holds zero records).
TESTS: rewrite/tests/test_fleetrowart_tfleetrow1.cpp x3 (index law incl. the
clamp; the anchor+L/T composition checked AGAINST THE VENDOR LIBS incl. the
class-1 witness 27/19 and the class-3 x=-4; a source pin on the draw site).
SUITE 922/0 (was 919/0). MUTATION scripts/tFLEETROW1_mutate.sh 5/5 CAUGHT,
md5 restore verified: M1 constant-1 (8 checks), M2 clamp dropped (2), M3 folded
class-1 origin (2), M4 anchor x back to raw 0x41 (4), M5 anchor dy back to raw
0x32 (4).
INCIDENT (banked, NOT fixed): scripts/t407_fleetlist_witness.sh has been DEAD
since tHUMANBUILD-1 — see the NEXT row.

LANDED tORBIT-CELL-C 2026-12-12 (HULL CLASS BYTE [ship+0xaa] CLOSED AT
MEASUREMENT FOR NON-HUMAN HULLS + PORTED — AI SHIPS ARE CLASS 1 "Medium",
NEVER 0; THE "CONSTANT 0 ON AI RECORDS" ALTERNATIVE IS REFUTED; OQ-PLNSCR
RESIDUE (b) CLOSED). docs/re/_wip_tORBITCELLC.md C1..C5+F3; scripts/
tORBITCELLC_hullclass.py over 667 saves / 21626 live ship records / 3 rosters:
+0xaa IS the hull class for EVERY owner (+0xaa == byte3(u32[rec+0xa7]) 0
mismatches; cap[rec+0x15a] == u16[0x6844+2*class] 0 mismatches, cap table live
(5,10,15,25) 667/667 — the ships.md cap law re-verified on the SHIP POOL;
rec+0x34 class NAME corroborates, copied by 0x49534 from DAT_00078484+class*
0x14, skipped only for player designs by 0x4956f). CLASS 0 OCCURS ON ZERO
RECORDS of any owner (domain {1,2,3}). AI-owned: class 1 in 9811/9811 (owners
1..4, species 2/9/10/11/13/20, kinds 1/4/5; name "Medium" 9811/9811); human
span {1,2,3} = 5643/627/5445. Owner attribution measured: BYTE ds:0x7458e==0
in 667/667, writer compares [rec+0x54]>>16 against it at 0x4957b. CAUSE
STATIC: production builder 0x40358 (sole caller 0x3f86d) counts which of
BYTE3[ds:0x747d6/0x74d1c/0x750a0] carry bit BYTE[type+0] (0x40388..0x403c3),
refuses 0 (0x403cb) / >=4 (0x403e4), hands the count to writer 0x49534 (`mov
BYTE[eax+0xaa],dl`, assert dl<4 @0x49540); mask triples (15,3,1)x627 ->
t0=3,t1=2,t2=1,t3=1; (31,0,0)/(7,0,0) map every type to 1 and their banks hold
ONLY class-1 records (300/60). PORT: both creation sites left hullClass at
default 3 for every owner, so AI ships painted Enormous where the vendor
paints Medium; campaign.h ShipInTransit::kVendorAiHullClass=1 set at BOTH
creation sites (completion tail ~:1893, aggregate launch ~:2760) plus the
class NAME for non-player owners; mid-build paint arm (ui.cpp ~4189 literal 3)
UNCHANGED — the port AI never queues item 23 (scorer id<22) so a pending cell
is always the human's and human kind-1 records are class 3 in 534/554. Pins
test_hullclass_torbitcellc.cpp x3, suite 919/0 (was 916/0), mutation scripts/
tORBITCELLC_mutate.sh 4/4 CAUGHT (M3 caught by SOURCE pin only — completion-
tail leg unreachable until seam W2(a) gives the AI a ship order; named).
RESIDUES OPEN: R1 fleet-row art fixed kFleetArtRecord=1 (fleetlist.h:172,
ui.cpp ~4605) — correct for AI rows by this measurement, WRONG for the
human's class-2/3 ships (6072/11815) -> NEXT tFLEETROW-1; R2 tier-mask law
needs ship-TYPE model (W2(a)); R3 class 0 unwitnessed on live records (in cap
table + art libs only).

LANDED tORBIT-CELL-B 2026-12-12 (ORDER-TIME SLOT OCCUPANCY PORTED — THE
MID-BUILD BUILD OCCUPIES AND PAINTS ITS CELL, PAYS NO INCOME, IS ABANDONABLE,
AND COMPLETION HONOURS THE ORDERED RING CELL; OQ-PLNSCR TIMING HALF CLOSED).
docs/re/_wip_tORBITCELL.md F6/F6b/F7; suite 916/0 (was 913/0); pins
queued_ship_occupies_its_ring_cell_but_is_inactive_torbitcellb,
ordered_ring_cell_survives_to_completion_torbitcellb,
writer_vetoes_active_cell_and_abandon_cancels_mid_build_torbitcellb.
F6/F6b THE SLOT'S byte1 IS WRITTEN AT ORDER TIME, word2 bit0 ONLY AT
COMPLETION. Fn 0x38840 cmd-2 leg: 0x38b1b `mov BYTE[edi+1],dl` writes the item
byte into the cell slot at the MOMENT OF THE ORDER (0x38b16 `cmp dl,0x23 je`
skips item 35 AUTOMATION ONLY — 0x23 is decimal 35, NOT ship 0x17; the earlier
"order writer skips ships" reading was a hex/decimal mixup, corrected in F6b);
0x38b12 stores the ordered cell into +0x52 (flag bit 0x2 clear items); the
ACTIVE bit is set at completion 0x3917a `or BYTE[eax+2],1`. INCOME gates on
bit0 (recalc 0x38ba4, gates 0x38ca4/0x38cb8 `and ..,1; je 0x38c07`) and the
inactive leg skips item 0x17 outright (0x38c07) — a mid-build build pays
NOTHING. THE PAINT ARM 0x3c8f6 reads byte1 ONLY — that is why the vendor
paints the hull mid-build while paying nothing. WRITER VETO 0x38a72: an order
naming an ACTIVE cell (bit0 set) is REFUSED (0x38b92) unless item==35 and the
cell is not yet automated (0x38a81/0x38a99); the CHECKER 0x3830c rule G
0x385ee exits LEGAL on own-active cells, so the UI offers Build there and the
WRITER silently refuses (placementBlock models the checker, orderProject now
models the writer). ABANDON 0x389be reads byte1: a QUEUED cell (byte1 set,
bit0 clear) takes the inactive leg — 0x38a05 frees byte1, 0x38a13 cancels the
queue keyed at +0x52, the MPOP refusal 0x389f2 fires only when bit0 is SET —
so the vendor CAN abandon a mid-build cell. POPUP 0x3df4c/0x3d506 read byte1
too: a queued cell names itself and offers Abandon.
PORT (option (b)-sharpened: ps.items stays the ACTIVE set — pushing item 23
into it at order time would credit income 0x38cb8 withholds, REFUTED): NEW
cellItemOccupied = byte1 view = ACTIVE UNION (pendingItem,pendingCell) pair,
item 35 excluded per 0x38b16 (campaign.cpp); cellItemAt stays the ACTIVE view.
orderProject gained the 0x38a72 writer veto. Completion's ring branch takes
pendingCell VERBATIM (0x3913d/0x3917a) — the lowest-free picker is the
cell-less (AI/selector) fallback only; witness: pin prints `build complete
star 42 item 23 cell 15` for the ordered surf+4. abandonCell cancels a
mid-build cell (inactive leg). Paint: orbitalSlotItem returns the OCCUPANCY
view (arm 0x3c8f6 reads byte1), orbitalPendingShip marks the mid-build hull
arm, ui.cpp draws the owner's default-class hull for a pending-ship cell
(seam W2(a): no ShipInTransit until completion); popup + planet-window name
paths read the occupancy view; the builder-arm "cell empty" gate reads
OCCUPANCY BEFORE orderProject runs.
FIXTURE RE-KEYS the veto forced (the old port ACCEPTED orders onto own-ACTIVE
cells — vendor-ILLEGAL states three terrain legs and one abandon test had
staged): tplace1 terrain seeds red 33->6 {0@30,2@36,0@40}, green 33->26
{0@2,3@7,0@12}, blue 2024->2 {0@5,4@8} (writer-legal frontier = placementBlock
None AND cellItemAt<0, sweep tests/probe_torbitcellb_seeds.cpp 1..2100);
test_abandon queue-cancel test re-staged to a cell holding ONLY the queued
item (the vendor-legal queue-cancel shape; the old staging queued agri ON an
active factory cell, which 0x38a72 refuses). Wiring pins test_rowart_tpf4 /
test_orbitalship_tpln23 kept their exact-expression pins (orbiterOwner
verbatim; the mid-build arm is a separate shipOwner variable).
STILL OPEN: (b) hull-class BYTE[ship+0xaa] for non-human hulls (NEXT); named
residues NOT ported: queue-REPLACE 0x38a9f (port refuses at 0x388e2 first), AI
selector arms pendingCell -1 (vendor 0x3f7dd allocates at order time), kind-1
record kill on mid-build abandon 0x38ab7->0x49d2c (no mid-build record exists,
seam W2(a)).

LANDED tORBIT-CELL 2026-12-11 (THE CELL<->SHIP BINDING IS THE PLANET SLOT'S
OWN FIELD AND EVERY RELEASE IS CELL-KEYED — OQ-PLNSCR's orbitCell KEYING
RESIDUE CLOSED AT MEASUREMENT + PORTED; THE SEAM AS HYPOTHESISED IS REFUTED).
docs/re/_wip_tORBITCELL.md F1..F5, scripts/tORBITCELL1_vendor_binding.py,
scripts/tORBITCELL_mutate.sh, pins test_orbitcell_torbitcell.cpp P1/P2/P3,
suite 913/0 (was 910).
F1 THE BINDING IS NOT A SHIP FIELD. Slot u32 = {byte0 class, byte1 item id,
word2}; for an item-23 (Ship) slot word2 = (ship record index << 8) | active
bits. GETTER 0x396cc (0x396f2 `mov ax,WORD[esi+eax*4+0x2]; sar 8; and 0x7f` ->
idx, asserts idx < 0x6b, returns 0x3a095 + idx*0x162). SETTER 0x39760 (0x397fa/
0x39806 `word2 = (word2 & 0xff) | (idx << 8)`), asserted ORBITAL-ONLY at 0x39780
(`cmp si,[ecx+0x18]` jae -> reporter 0x40f). THREE writers, the only call sites:
0x3987c LAND (fn 0x39810: free-ring scan 0x39834..0x39857, then 0x39859 kind:=3,
0x3985d parent:=planet, 0x39863 byte1:=0x17, 0x3986b word2:=1, 0x3987c stamp);
0x3b860 UI assign; 0x3f87b BUILD-ALLOCATE (after 0x38818 allocates the cell).
The ship record itself stores only kind +0x58 and parent +0x59 — the port's
orbitCell is a MIRROR of the slot field, stored on the wrong side and late.
F2 MEASURED (240 saves, banks bank-play-20261111 / t1086-preplay / t1096 /
t1253-preresolve / t1254 / playcap save + save-bank-20261207): kind-3 back-link
(ship -> parent planet -> the item-23 slot whose marker == its pool index)
1360 FOUND / 0 MISSING; kind-1 (UNDER CONSTRUCTION) 440 / 0 — so the marker
exists FROM ORDER TIME, not completion; marker!=0 AND word2 bit0 set == 1280 ==
the kind-3 count, bit0 clear == 440 == the kind-1 count; ZERO of 1720 item-23
slots lack a marker. The parent pointer +0x59 maps to a member offset with the
SAME +0x88 heap constant r1_income_law.find_records uses for [planet+0x10] —
confirmed 1360/1360. PITFALL (cost one false run): D_BASE + H (0x242000 + H)
already IS obj1's base (= B + 0x82bb0); adding r1_slot.OFF again double-counts
it and reads kind as 128..140 and turn as 0.
F1b THE COMPLETION BLOCK NEVER CLOBBERS A SHIP MARKER: item 23's runtime FLAGS
word is 0x0000 (measured, runtime item table member 0x2b5ec8 stride 0x28 FLAGS
u16 @+6), so 0x39245 `and al,0x8` / 0x3924c `je 0x39290` skips the constant-
marker write 0x3927a/0x3928b; item 23's completion writes ONLY bit1 (0x3920d
`or BYTE[slot*4+2],0x2`). Closes t345's open "completion writes constant 15"
question for the ship case.
F3 THE DRAW ARM NEVER CONSULTS THE ACTIVE BIT: fn 0x3c8b0 reads the slot's ITEM
byte alone (0x3c8f6 `mov dl,BYTE[eax+1]`), and for item 0x17 resolves the ship
through 0x396cc (0x3c929) then lib WORD[ds:0x6fd60 + 2*(record+0x54 >> 16)]
(OWNER — tSYS2-SHIPART) and record BYTE[record+0xaa] hull class (assert < 4,
0x3c94e). So the vendor paints the ORDERED SHIP'S HULL WHILE IT IS STILL BEING
BUILT. The port has no item-23 cell entry until completion (campaign.cpp
appends items/itemCells at the completion tail ~:1696/:1785), so mid-build it
paints NOTHING. That timing half is LEFT OPEN as tORBIT-CELL-B.
F4 EVERY RELEASE IS CELL-KEYED, AND THE PORT FREED THE WRONG CELL. Leave-orbit
0x49d30 kind-3 leg: 0x49d6a reads the CELL, 0x49d8d resolves it back through
0x396cc, 0x49d92 ASSERTS it is this ship (reporter msg 0x297 @0x8517f), then
0x49de0 frees THAT cell's item byte; abandon takes the same route (0x3d856
hovered cell -> 0x3d862 0x396cc -> 0x3d867 death handler 0x49d2c). The port
freed the FIRST item-23 entry (shipLeaveOrbit) and erased the FIRST orbiter at
the star (abandonCell). MULTI-ORBITER PLANETS ARE REAL — work/r1/playcap/save/
41.sav (the user's own turn-1086 game) planet member 0x26f095 hosts orbiters at
cells 73/75/76 (markers 25/3/31), and bank-play-20261111/41.sav planet 0x270d69
at 73/74/75 (markers 32/33/5) — so the port was wrong ON THE USER'S OWN SAVE:
abandoning one orbital slot erased a DIFFERENT ship and left the abandoned
cell's orbiter alive. FIXED cell-keyed (campaign.cpp shipLeaveOrbit ~:2437,
abandonCell ~:2386); abandonCell has a UI caller (ui.cpp:1893) so that half is
PLAYER-VISIBLE (CHANGELOG 2026-12-11); shipLeaveOrbit has NO ui/ caller today,
so that half is correctness-for-the-record and is NOT claimed as shipped.
REFUTED (do not re-try): "an orbiter arriving by a route OTHER than build
completion has orbitCell == -1 and falls through to planitem 23". The port's
orbiters_ has EXACTLY ONE producer (campaign.cpp:1893, grep
orbiters_.push_back = 1 hit in src) — there IS no arrival route, so the
predicted fall-through cannot occur. The real defect was the release DIRECTION,
not the stamp. Also refuted by the census: a markerless item-23 slot (the state
the hypothesis assumed the vendor never had) does not occur in 1720 samples.
PIN PITFALL (banked): the first pin draft returned `ag::Campaign*` into a local
std::optional — use-after-free, segfault at test ~910 with an otherwise green
suite. A fixture must RETURN the optional (the owner), never a pointer into it.
