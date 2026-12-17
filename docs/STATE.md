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
updated: 2026-12-17T13:30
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
NEXT t631-SHIPBUILD2-R1 THE 3D DRYDOCK VIEWPORT (notes Shipbuilder-1 last
    remaining named residue: the top-centre box in the original screenshot
    holds a live 3D render of the designed hull — gold hull + scaffolding +
    the ship-name line above it; the rewrite draws an EMPTY box there).
    ORDERING: R3 (bottom button row) CLOSED AS REFUTED 2026-12-17 (LANDED
    block above + docs/REFUTED-ROUTES.md R-SHIPBUILD-R3 — the original has NO
    bottom button row: zero text px in the band, no windows.txt record, zero
    label strings; do NOT implement it). R1 is NEXT because it is the largest
    visible delta left on the screen the user called "mostly wrong" (the
    viewport box is the screen's centre) and is RE-resolvable offline: the
    dkshipNN libs exist (ships.md:108 shipicon + 21 smshipNN + dkship shps;
    dkship20 rec3 renders a coherent ship-like assembly, shp.md:737; dkship
    dims 314x222 _wip_t434.md:126; N=4-record libs _wip_t434b.md:83; the
    dkship walk desync is a KNOWN open codec item shp.md:581/625). R2
    (icon-pad face dim/grey) is small — fold into R1's iteration if context
    allows. Then t631-SHIPINPROG-A2 (OQ-019-owned mid-build design grid).
    t631-ADVSPD / t631-RSSCROLL stay blocked on a vendor capture or a user
    ruling; t631-SHIPLISTALIGN stays blocked-on-capture.
    THE TASK: (a) resolve the dkship codec desync (shp.md:581 — dkship00 rec1
    walk desyncs mid-record; dkship-style variant per shp.md:625) so the
    31 hull libs decode; (b) find the TRIGGER->PREDICATE->PRESENTATION chain
    that blits the drydock view in state 8 (start: paint 0x4e6f8 tail, the
    COSMOSWnd class 'COSMOSWnd'@0x8478b t423c2, dkshipNN string 0x83740);
    EVIDENCE-ROLE LAW applies — a renderer with no found TRIGGER is BLOCKED,
    not approximated; (c) the viewport box geometry IS known from
    8shipdes.tmp rec0 (the top-centre viewport box, sub-A F3) and the user
    screenshot (guest x ~230-480 y ~110-340 band, calibration 1.283 via
    scripts/t631SHIPBUILD2_diamonds.py).
    WITNESS RIDE-ALONG: when the viewport lands (or in the same session if it
    blocks), screenshot the CURRENT build's design screen and re-run
    scripts/t631SHIPBUILD2R3_bandbmp.py to confirm the bottom band is now
    backdrop-only (the R3b vector-rect strip is already removed in code,
    _wip_t631SHIPBUILD2R3.md F6 — the witness just confirms it on screen).
    Build on: _wip_t631SHIPBUILD2.md F1-F6, _wip_t631SHIPBUILD2R3.md F1-F7,
    tSHIPYARD-3 msg-5 arm 0x4e485 (TRIGGER), tSHIPYARD-4c (grid sprite law),
    t631-SHIPINPROG S4/S9.

## QUEUE (flat — one row per task; the row under NEXT ACTION is the assignment)
## Standing rule: user-reported defects outrank offline census work. Superseded
## queue rows are DELETED, never nested below the live one — git history is the
## archive (nesting is what grew STATE.md to 925 KB). Finished-work history:
## docs/LANDED-ARCHIVE.md — grep it there, not in STATE.md.
(BLOCKED-ON-USER, do not spend an iteration on it) the ruling page at
    http://192.168.8.11:8613/ (tRIGASK 2026-12-13): D40 save writer
    accept-refusal vs commission; D39 growth cadence KEEP/SOFTEN; D3 loop
    lifetime; OQ-019/OQ-016 disposition; Playtest-8. Answers arrive as USER:
    blocks in docs/DECISIONS.md — process them the iteration they land.
(BLOCKED-ON-USER, do not spend an iteration on it) design persistence: the
    rest of tSHIPYARD-5 needs the D40 writer ruling above.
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

(BLOCKED-ON-CAPTURE, do not spend an iteration on save scans)
    t631-SHIPLISTALIGN (Ship-row art/label x): law nearly closed — dest =
    rect.x0 + 40 + geo.L, but geo.L (the LOADED shape-lib geometry entry) is
    runtime state: the loaded-lib pointer table reads 0 for every library in
    all banked saves. ONE live capture with the planet build list OPEN settles
    geo.L + R2 pitch + the msg-51 install at once. Full state: docs/re/
    _wip_t631SHIPLISTALIGN.md F15..F19, ledger OQ-SHIPLISTALIGN.
(t631 batch — user playtest notes 2026-12-13, scratchpad/
    t631-build-notes.txt + 3 comparison screenshots; screenshots copied to
    work/r1/evidence/. USER-REPORTED DEFECTS OUTRANK everything below them.
    Every row: derive the fix from RE (windows.txt/help.txt/shape records/
    payload disasm), not approximation — popup-law standing order.)
(t631-ADVSPD) CONTINUOUS ADVANCE too slow (notes General-5). Tune the
    turn-advance cadence toward the original's pace; witness = side-by-side
    original capture or user ruling on the ruling page if RE can't pin the
    tick rate.
(t631-RSSCROLL) RESEARCH LIST SCROLL too slow (notes Research-3). Match
    vendor scroll rate if RE-pinnable; else user-ruling candidate.
(t631-SHIPINPROG-A2) THE MID-BUILD DESIGN GRID (sub-bug (a)'s named residue,
    OQ-019-owned): the HULL button now sets the hull a queued ship is born
    with, but the design GRID still cannot be filled while a ship is under
    construction — designHullClass() (ui.cpp ~1054) resolves through the
    STAR'S ORBITER, which does not exist until completion, so it returns -1
    and hullGridPick is inert. The vendor binds the design window to the
    ORDER-TIME kind-1 record (0x3b837 get/create -> 0x3b860 0x39760(planet,
    cell) -> 0x4da32 stores it at [win+0xab]), so its grid is always live.
    Needs the per-ship design record OQ-019 owns (designSlots + gizmo
    inventory on the queue), not just the class byte. Cited chain: docs/re/
    _wip_t631SHIPINPROG.md S4/S9; docs/OPEN-QUESTIONS.md OQ-019
    t631-SHIPINPROG 2026-12-15 entry.
(t631-SHIPBUILD2-R2, small — fold into the R1 iteration if context allows)
    icon-pad FACE dim/grey of unavailable categories (unverified; the backdrop
    draws the pad FRAME, faces are the ported shipdesLib rec 1..7 tiles).
    R3 is CLOSED AS REFUTED 2026-12-17 (see CLOSED index); R1 is the live NEXT
    ACTION above.
(tGATEOWNER) (was NEXT 2026-12-14; DEFERRED behind the t631 user batch, not
    superseded) RE-DERIVE THE OWNER OF THE FLEETWND GATE BYTE 0x600058:
    tFIXUPAUDIT proved the t315 gate-chain derivation broken (FLEETWND rec+0xab
    = registry slot 96 STATSHIPLST, not a FLEETWND instance) while the gate
    byte reads 0 in 120/120 saves under BOTH addressings. Full prior text:
    `git show HEAD~1:docs/STATE.md` NEXT block of 2026-12-14 (fn 0x51cc4
    0x1c01 path, fn 0x32fa4 [win+0xc7+idx*8], gate read 0x52059 rec[+0x58],
    re-census at member = guest + 0x88, use scripts/tFIXUPAUDIT_registry.py
    addressing; r316_registry_dump/probe and r339_rec_census DEPRECATED).

CLOSED — DO NOT RE-RUN (flat index; detail lives in the named docs/re file
and the ledger row, git history holds the old prose): t631-SHIPBUILD2-R3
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
ring cap 32, and the port's eventPumpOpen() are all MEASURED; the only
open residue is a live capture of the vendor holding a popup on a planet
screen, and EP-6's Escape input edge — do NOT re-derive the gate), tSYS2LANES-10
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

LANDED t631-SHIPBUILD2-R3 2026-12-17 (THE SHIP-DESIGN SCREEN'S "MISSING
BOTTOM BUTTON ROW" IS A PHANTOM — THE ORIGINAL HAS NO SUCH ROW, AND THE STRIP
OUR SCREENSHOT SHOWED THERE WAS OUR OWN RETIRED VECTOR RECT. Ledger: OQ-
SHIPBUILD2 R3 CLOSED AS REFUTED AT MEASUREMENT; evidence docs/re/
_wip_t631SHIPBUILD2R3.md F1-F7; route recorded DEAD docs/REFUTED-ROUTES.md
R-SHIPBUILD-R3. NOTHING SHIPPED (no code change — the honest negative IS the
result; strict-close forbids building a row the vendor does not have).
THREE INDEPENDENT NEGATIVES, all measured this iteration:
(1) PIXELS (scripts/t631SHIPBUILD2R3_bandcensus.py row profile + _bandbmp.py
bitmap + _bandcmp.py colour census, on the user's own comparison screenshot,
calibration 821 img px / 640 guest = 1.284375 — the same calibration sub-A
fixed with the SHIPDESSCREEN manifest rect): the assignment's band guest y
445..470 in the ORIGINAL half holds ZERO TEXT PIXELS. The only marks in y434..
470 are the class-0 diamond at (43,453) (already identified by sub-A F1/F2)
and the backdrop FRAME band, which starts at guest y471 (93% of the band's
non-black px are the backdrop fill RGB(12,32,48); rows 472..478 are 640/640
non-black = the solid frame band sub-A decoded from 8shipdes.tmp rec0).
(2) WINDOW MANIFEST (scripts/t631SHIPBUILD2R3_wincensus.py, full 135-record
windows.txt parse): the STATE '1 8' tree is exactly 9 records — SHIPDESSCREEN
7,114..476,472 + GIZLIST 485,86..632,471 + the six rail buttons (WEAPONS/HULL/
DEFENSES/ENGINES/SENSORS/ENERGY/SPECIAL, all y7..76 or x>=485). NO design-
screen record falls below y430, and NO design record carries a TEXTITEM — the
file's 16 TEXTITEM buttons are title/rail/newgame/battle buttons, so the
design rail buttons are SHAPEFRAME art (frames 2..8), never text labels. The
sub-A hypothesis "the census keyed them under another STATE" is dead too: the
whole-file census lists every bottom-band record (SAVE/EXITTODOS STATE '1 0',
COSMOSWnd toggles '3 1 7 13', BatModeWnd '1 16', RESWIN '1 20') and none is in
the design tree.
(3) STRINGS (scripts/t631SHIPBUILD2R3_labelstrings.py + _coblabels.py +
_control_strings.py): SCHEME / DISH / CLEAR / 'LOAD ' / 'SAVE ' / DONE-label
have ZERO hits in game/ascend.exe (587,475 B), work/ascend_payload.bin and
work/ascend_restored.bin (576,643 B each), ascend01.cob (12,385,306 B),
ascend02.cob (60,787,718 B) and extracted/ascend00/static.txt (the vendor's
own 524-line static string table). CONTROL TEST proves the search is not
blind: SHIPDESSCREEN 4 hits (payload 0x83aae/0x84aa8/0x84afb/0x8571b), 'gizmo'
2 (0x850e8/0x859ba), 'load' 10, 'save' 1 — plaintext is readable in the image,
so the zeros are true negatives. ascend00.cob's 15 'Done' hits are all
special-ability confirmation prose in help.txt ("Done.  You have repaired all
your ships."), and its one 'BUILD' is the PLBUILD window NAME.
THE REWRITE-SIDE STRIP, EXPLAINED (scripts/t631SHIPBUILD2R3_rewritestrip.py):
the LEFT half's light strip is ONE contiguous RGB(112,112,113) run at img row
603 = guest x 7.0..474.2 at y ~469.5 — exactly the bottom edge of the tPLN2-5
vector stand-in rect 7,114..476,472 (ui.cpp SDL_RenderDrawRect bottom edge =
y1). The screenshot predates sub-A (png mtime Dec 14, commit 76a62e2e Dec 17),
so it captured the OLD build; current ui.cpp blits 8shipdes.tmp rec0 first and
draws the vector rect only in the count()==0 fallback, and decoded rec0 rows
465..472 are black across x0..470 with the frame band at 473..478 — matching
the original. So the only real defect in that band was already removed by
sub-A; a fresh screenshot under the current build is the remaining witness and
should ride along with R1's screenshot pass, not an iteration of its own.
EVIDENCE-ROLE LAW: no TRIGGER, no PREDICATE, no RESOLVER exists anywhere for
LOAD SCHEME / SAVE SCHEME / BUILD DISH / CLEAR GRID / DONE, so the seam may not
be filled with invented semantics. If the user re-reports a missing button
row, the answer is this measurement, not an implementation.

LANDED t631-SHIPBUILD2-A 2026-12-17 (THE SHIP-DESIGN SCREEN NOW WEARS THE
VENDOR'S FRAME AND EMPTY HULL CELLS DRAW THE DIAMOND — THE "STILL JUST MOSTLY
WRONG" SCREEN'S TWO BIGGEST DELTAS, MEASURED AND PORTED. Ledger: NEW row
OQ-SHIPBUILD2 opened and sub-A closed at measurement; evidence file docs/re/
_wip_t631SHIPBUILD2.md F1-F6).
MEASURED on the user's own screenshot (work/r1/evidence/t631-shipbuilder-
screen-rewrite-vs-original.png, calibration 821 img px / 640 guest = 1.283
fixed by the SHIPDESSCREEN manifest rect; scripts/t631SHIPBUILD2_diamonds.py):
F1 the class-0 cell-centre law X=0x193+36*(L+c-row) Y=0xa6+18*(L+c+row)
(tSHIPYARD-3 F6/F7) is CONFIRMED at pixel level on the ORIGINAL — the design
readout says Chamachies "Small" with ZERO modules, so all five class-0 cells
are EMPTY, and four diamonds measure at guest centres (404,165) (368,291)
(153,399) plus the fifth (439,436) by exact fill-colour census, against
predicted (403,166) (367,292) (151,400) (439,436) (43,454 — under the backdrop
frame line); negative controls (class-1-valid cell (367,220), control point
(300,250)) hold ZERO fill px — diamonds appear on VALID cells only, exactly
the paint loop's mask gate. EVIDENCE-ROLE: paint arms 0x4e832..0x4e928
PRESENTATION.
F2 tSHIPYARD-4c F8-D ("empty cells PURE BLACK, draw nothing") IS REFUTED: its
17x17 centre patch cannot touch a 74x37 diamond outline (bbox (-36,-18)..
(37,18) — the patch sampled the interior only), and the t253 witness's R1/
dosbox palette renders the sprite's palette indices at (33,56,57)/(49,77,82)/
(57,93,99) where 20-23 outline px/cell DO exist. The empty cell is 8shipdes.
shp REC 0 (leg D 0x4e903): decodes CLEAN at 74x37 consuming the span exactly
(419 bytes walked), interior palette idx 242 = RGB(12,32,48) and edge idx 107
= RGB(68,108,160) — EXACTLY the screenshot's colours (9201 fill px / 122 edge
px in the design panel). The earlier "rec0 dims garbage, loader-synthesised
header, UNPORTED" call (tPLN2-5 T10) was the k==0 dims words read as dims
instead of the bbox quad's (R,B) half — the port's own bbox-diff ShapeLibrary
law already decodes rec0 correctly (same correction class as tFLEETROW-1's
49x15-vs-96x42).
F3 THE SCREEN CHROME IS 8shipdes.tmp REC 0 (magic '1.10', N=1, dims 639x479 =
640x480 content by the slot-N bbox law; loader.md:87 lists it among the loaded
libs, datafiles.md:67 pool referrer 0x5a305; the 16battle.tmp tSYSSCR-1
precedent): a full-screen frame — outer border rows 0..3/473..478 cols 0..3/
636..638, panel divider rows 106..110, rail divider col 480, top-left status
box, top-centre viewport box, 2x4 icon-pad grid; NO drydock scene (that is a
separate live render, residue R1). 5/5 long frame lines match the user
screenshot within +-2 img px (+-1.5 guest px). The port NEVER loaded it and
drew the vector stand-in rect 7,114..476,472 instead.
PORT: ui.cpp loads 8shipdes.tmp next to shipdesLib and blits rec 0 at (0,0)
under all design-screen content (vector rect survives only as the
lib-refused fallback); HullCellSprite::Empty blits shipdesLib rec 0 at the
cell centre through the same bbox-anchor idiom as the other legs; shipdesign.
h's EMPTY comment corrected (F8-D marked REFUTED). Pins test_shipdeschrome_
t631shipbuild2a.cpp x3 (rec0 dims/bbox via the port decoder, palette identity
of interior/edge indices against the screenshot colours, tmp chrome dims +
source liveness of both blit sites); suite 1012/0; MUTATION-CAUGHT: backdrop
record 0->1 kills the wiring pin.
NAMED RESIDUES (F6, ledger OQ-SHIPBUILD2): R1 the top-centre 3D drydock
viewport (live 3D hull render, dkship/COSMOSWnd pipeline, not in any .tmp —
own subtask); R2 icon-pad face dim/grey of unavailable categories (unverified);
R3 the bottom button row LOAD SCHEME/SAVE SCHEME/BUILD DISH/CLEAR GRID/DONE —
NO windows.txt SHIPDESSCREEN child names them (tSHIPYARD-1 F1: exactly 8
children, none a bottom button), NEXT ACTION resolves it from the state-8
frame lib + paint code under the EVIDENCE-ROLE LAW, NOT by approximation.

LANDED t631-PLANETCOUNT 2026-12-17 (SYSTEMS DO NOT ALL HAVE ONE PLANET — THE
System-3 REPORT'S PREMISE IS FALSE AT BOTH LAYERS, MEASURED, PINS ADDED, NO
PORT CHANGE OWED. Ledger OQ-PLANETCOUNT CLOSED; docs/re/_wip_t631PLANETCOUNT.md
F1-F6 is the evidence file).
MEASURED (probes rewrite/tests/probe_planetcount.cpp + probe_planetcount2.cpp,
linked against the shipped libs): (F1) the generator ALREADY spans 1..5 planets
per star — mapgen.cpp nplan(1, cfg_.maxPlanets=5) is the CLOSED OQ-012(b)
uniform law (docs/re/mapgen.md 4.3), in-tree since 3b13baf9 (2026-10-04);
seeded histograms seeds 1/2/42/2024 x 50 stars: counts 1..5 occur
8..15/6..12/9..14/8..9/8..13 times, none dominates. (F2) systemOrbits draws
ONE DOT PER PLANET with NO colonisation gate (colonised only picks the
fallback disc radius): dots.size()==planets.size() for ALL 50 stars of seed
42, distinct screen positions inside BatModeWnd. (F5) LIVE WITNESS scripts/
t631PLANETCOUNT_witness.sh (--ui --seed 2024 --resume, home star Highbeam):
FIVE planet sprites + sun in the field (7 stalk clusters, 16246 ink px,
native-vision read 5 bodies). THE USER'S SYMPTOM EXPLAINED (F4): pre-2026-12-17
ANY held zoom ran the old screen-space gauge off the BatModeWnd clip rect and
emptied the field to the centred sun (t631-SYSARTFLICKER F6 census: stalk px
135->0 at 18 zoom-in pumps) — fixed the day before by LANDED t631-SYSZOOM; the
note-era build (notes 2026-12-13) predates the fix. PINS (no src change):
tests/test_planetcount_t631planetcount.cpp x3 (span 1..5 four seeds +
no-dominant-count; dots==planets + distinct in-panel positions every 3+-star;
witness-seed home >=3 bodies), suite 1009/0, MUTATION 2/2 KILLED (M1
colonised-dot-only draw -> 52 fails; M2 mapgen n=1 -> 34 fails). The
cosmos.txt seed lead in the queue row was MOOT — no cosmos-consumer RE spent;
EVIDENCE-ROLE note: the seeding TRIGGER (worldgen 0x238e8 rng%5+1 at 0x23da4,
_wip_t295 S1) was already cited and implemented, so the assignment's premise
that the port lacked the law was REFUTED before any RE cost. Honest negative
kept in the ledger row: if a fresh build still shows one-planet systems on the
user's machine, that is a stale-binary/new defect, not this law.

LANDED t631-SYSZOOM 2026-12-17 (THE SYSTEM VIEW NOW ZOOMS IN DEPTH LIKE THE
VENDOR, NOT AS A SCREEN-SPACE SCALE — THE VENDOR FIELD AFFINE REPRODUCES THE
PINNED 27-ROW LADDER 27/27 WITH ZERO FREE PARAMETERS, AND THE SYSTEM-1 ART
LOSS AT DEEP ZOOM-IN IS CURED. Ledger OQ-SYSARTFLICKER CLOSED; docs/re/
_wip_tSYSZOOM.md F1-F8 is the full evidence file).
THE VENDOR LAW (MEASURED, disasm work/r331_disasm.txt): the camera transform
is an AFFINE whose zoom enters the DEPTH term, not the screen scale:
czm = sin30*P + cos30*160*Yw + zoom with plane height P = 0.125*zoom
(0x1c780 item arm, 0x1e068 grid arm — both writers); screen x = 236 +
f*Xw/czm, y = 239 + f*(cos30*P - 160*Zw)/czm, f = [win+0x4e6e] = 726.2952271,
world cell = 160/zoom units. Grid radius R = 2*zoom*cos(half-angle) at
0x1cda0 — the visible ring SHRINKS in world cells as zoom grows (13.9 cells
at rest, 1.43 at max zoom-in), so far planets genuinely leave the frame at
max zoom: vendor-faithful. Items are projected at CAMERA HEIGHT (0x1c404
forces y=0 for bit-0x10 items; the sun core row 237.4 ~ camera-height row
239.0 is the corroborating witness), so the sun sits at the principal point
(236,239) at EVERY zoom. THE FIT GAUGE (y = H + zs*B/(DC+Y), H = -4.50
fixed) is RETIRED: it scaled every row off a pivot above the window top, so
zs 6.59 pushed the far rim to row 489.6 (window bottom 472) and emptied the
field — the System-1 residual.
FIT EVIDENCE: the affine applied to the grid lattice (lattice anchored +16
world units off-axis, j-depth 1 cell) reproduces the t338 pinned 27-row
ladder 253..435 EXACTLY (27/27 floor+0.5, rms 0.306 px, ZERO fitted
parameters); the old gauge fit the same ladder with 3 fitted constants and
broke under zoom. Zoom-word census (scripts/tSYSZOOM_zoomwords.py, 20/20
saves): [win+0x4f1a] = 7300.0806 constant (sprite numerator + upper clamp,
ratio 1.0352 over live zoom 7051.6289 — NOT the live zoom); [win+0x4f26] =
35 (0x23, the 0x1cbb5 init) in 20/20 — corrects the FOCAL-4a note that had
it 0.
PORT: fieldProject/fieldRowY/fieldChord/fieldDepthY/fieldCellPx rewritten to
the affine (rewrite/src/ui/sysview.cpp/.h); sun height = camera height
sysSunHeightCells (0.125*zoom world units, law (b)) replaces kSunLiftCells;
bodies keep fixed world cells (law (c), 0x1c607/0x1c396 arms are zoom-free);
sprite scale unchanged (0.25*zs, clamp 2.0 — the 0x1c5a3/0x1c755 law already
matched). Pins: NEW tests/test_syszoomlaw_t631syszoom.cpp (plane-centre row
zoom-INVARIANT 321.86 at every zs; sun pinned to principal point; grid
ladder 27 rows; sprite clamp); re-pinned test_sysfield_tsysscr2 (x-column
principal point 238->236 = the measured sun-stalk column; chord pins now the
affine's cell-px law) and the t410 sun-call text pin. Suite 1006/1006.
VERIFY witness (scripts/tSYSARTFLICKER_repro.sh re-run): sun-stalk px
(97,36,24) = 391 default / 390 zoom-out-12 / 387 zoom-IN-18 / 387 zoom-IN-43
/ 391 recenter (was 0 at s2/s3 pre-fix); s4 byte-equal s0. Script fix: the
PIL census silently no-oped under system python3 — now uses the RE venv.
NOT PORTED (D46): 0x1d37e window-init re-derive of the zoom scalar from a
vector length — TRIGGER: UNKNOWN, blocked; the clamp [726.295, 7300.08]
(t631-SYSARTFLICKER) stays as the measured band.

LANDED t631-SYSARTFLICKER 2026-12-16 (SYSTEM-VIEW PLANET ART THAT "STOPS
DRAWING" IS THE CAMERA LEAVING THE CLIP RECT — REPRODUCED ON THE PORT, THE
VENDOR'S ZOOM BAND PORTED, THE RESIDUAL NAMED FOR t631-SYSZOOM. Ledger row
OQ-SYSARTFLICKER opened, kept OPEN; docs/re/_wip_tSYSARTFLICKER.md F1-F6).
USER SYMPTOM REPRODUCED (scripts/tSYSARTFLICKER_repro.sh, fresh --ui --seed 5,
hold-zoom the console buttons, field-interior colour census): stalk px 135 ->
0 over 18 zoom-in pumps and sun px 100 -> 0; 12 zoom-OUT pumps also empties it
(stalk 37); RECENTER restores it byte-identically (135/100, app log focal 722
both frames) — i.e. the art is PROJECTED OUTSIDE the BatModeWnd clip rect
(ui.cpp:5803), never un-drawn: camera state, not data state. Every static
skip-branch enumerated and REFUTED as the cause (systemOrbits has no gate;
sysFieldSpriteScale = clamp(0.25*zs, .., 2.0) can never be <=0 so
blitShapeScaleF never refuses; the blit cache re-verifies its renderer at
vendortext.cpp blitCacheGet + releaseBlitCache at all 4 SDL_DestroyRenderer
sites) — the assignment's fog/mask-gate hypothesis is DEAD.
MEASURED (scripts/tSYSARTFLICKER_zoomclamp.py, 20/20 readable banked saves):
the vendor's zoom handler 0x1ce68 (TRIGGER msgs 54/55, pump 0x1b513) clamps
the distance scalar EVERY pump at 0x1ced2..0x1cef6 between [win+0x4e6e] =
726.295227 and [win+0x4f1a] = 7300.080566 (live saved zoom 7051.628906). The
port's pump had NO bound at all (systemCam.zs was multiplied unclamped — the
sole zs writer), so a held zoom button ran the scalar away: app log focal
climbed 722 -> 6700+ (zs ~8.4+) where the vendor saturates at 7051.
PORTED: au::kSysZoomZsMin/Max + sysZoomClampZs (rewrite/src/ui/sysview.h;
zs = focal/726.295 mapping) applied at the pump (ui.cpp, was `zs *= 1.0/f`);
pins syszoom_clamp_bounds/behaviour/pump_cannot_escape_the_band/clamp_wiring
_tsysartflicker (4 new, suite 1002/0); re-run witness: focal saturates at
7010 = 722*kSysZoomZsMax and zoom-OUT art is RESTORED (stalk 37 -> 132).
HONEST NEGATIVE (F6, measured on the FIXED build): deep zoom-IN STILL empties
the field at zs = 0.9^-18 = 6.59, INSIDE the vendor band — the clamp is
necessary, NOT sufficient, and a first-draft claim that it explained the
symptom was FALSIFIED by its own pin (0.9^-18 < zs_max 9.709; the runaway it
kills is the 60-pump one, zs 580). RESIDUAL = THE ZOOM PIVOT LAW, handed to
t631-SYSZOOM with all measurements already cited in _wip F5: the vendor's
plane row is zoom-INVARIANT (sy 321.86 at every zoom; zoom enters the DEPTH
term czm = 1.0395284*zoom, plane height itself 0.125*zoom ds:0x83206; sprite
scale 16384*[win+0x4f1a]/depth 0x1c5a3, ceiling 2.0 at 0x1c755) while the
port scales row offsets off H = -4.50 (zs 1.111 -> far rim 489.6 > window
bottom 472). Second vendor zoom writer 0x1d37e (window-init, from a vector
length) NOT ported — TRIGGER: UNKNOWN per D46, named BLOCKED. A second writer
of the pin window (test_sysviewhold_tsys2rotate window 1600 -> 2400 chars,
comment-length fragility, semantics unchanged) was needed to keep the suite
green; CHANGELOG line added.
LANDED t631-RSHOVER 2026-12-16 (THE RESEARCH PANE'S HOVER PREVIEW NOW HAS A
TRIGGER CHAIN AND A REGRESSION GUARD — user note Research-1 "hovering over a
circle should momentarily display information about that technology in the
right-hand frame (without selecting it)" is CLOSED with NO PORT CHANGE; ledger
row OQ-RESPANE opened and CLOSED, docs/re/_wip_t631RSHOVER.md F1/F1b/F2/F4).
THE TRIGGER, measured from LIVE save bytes (handler 0x47614..0x47e00 of save 46,
base 0x1bf4d8, scripts/t631RSHOVER_disasm.py — the restored image work/
tRS_reswin_fn.asm DIFFERS BY 186 BYTES in this range, so it is NOT citable for
this law; scripts/t631RSHOVER_posters.py finds the posters). TRIGGER: the reswin
msg dispatch takes its hover arms from the WM MOUSE ROUTER's per-routing-pass
delivery (0x56890.., msg ids 7/6/8) plus the button msg 4/5 and the msg-3 arms;
the MAIN LOOP re-delivers every pass through its msg-4/5 broadcast
(0x5470e..0x547f8, 0x54ac5..0x54b60) — F1b CORRECTS this iteration's first draft,
which attributed per-pass delivery to the window router. The preview is
"momentary" with NO timer because the router re-asks every pass. PREDICATE:
hit-test helper 0x47478 (±25 px disc box) behind legality gate 0x46d3c.
RESOLVER: on-change store 0x47548, miss leg stores 0xffff at 0x47533, init clear
0x476f2. The COMMIT arm 0x47d99 re-hits 0x47478 and READS the word — hover-then-
commit, never hover-AS-commit — which is the "(without selecting it)" half at the
state level, and the port's setStudy-on-click-only already matches it. A linear
sweep for jumpers into the dispatch arms finds NOTHING (all six targets return
empty) — the arms are reached through the msg table, so jumper-scanning this
handler is a DEAD ROUTE, trace from the dispatch head instead. F2 PORT WIRING
AUDIT: every vendor hover edge has a port edge with equal-or-superset delivery
and identical inputs (resSel writers: init, hover set from researchHit, click
re-hit, screen-exit clear, camera pump clear), so nothing ships and the close
rests on the cited chain plus RSART's F9 witness, NOT on a plausible default.
THE GUARD this iteration actually ships: tests/test_hoverpane_t631rshover.cpp,
5 tests, suite 998/0 (993 + 5) — pane-row precedence (resSel >= 0 ? resSel :
queued, vendor 0x4862b..0x4865f), the header/days gate on paneRow == queued
(vendor cmp/jne 0x486ab) with the ART leg deliberately OUTSIDE it, a WRITER
CENSUS of every `resSel =` store in ui.cpp (5 assignments: init, 2 hover legs,
click re-hit, clear — a 6th writer of any other shape FAILS THE BUILD, which is
what turns a future "latch the hover on click" regression into a compile-time
failure instead of a silent behaviour change; D46's point, made mechanical), the
click-order law, and a no-latch assertion. MUTATION-CAUGHT 3/3: M1 click-arm
latch (the real tPF-10 regression shape) -> 3 checks; M2 precedence inverted ->
2 checks; M3 art leg moved inside the header gate (kills the preview) -> fails;
ui.cpp md5-verified restored acc4cc70b1815e1ed937fb174f8797fa. TWO WEAK MUTANTS
recorded rather than counted: `resSelLatch = resSel;` is invisible to the
`resSel =` census pattern, and the census's FIRST implementation mis-classified
EVERY plain assignment as a comparison because the needle "resSel =" already
ends in '=' so src[pos+7]=='=' was true for `resSel = x` too — the '==' test
must look at pos+8, and matches inside // comments must be skipped (ui.cpp:18659
is prose "resSel = the HOVER row", reported as a writer by v1). NAMED RESIDUES,
neither able to change a hover VALUE: R1 the msg-3 (0x47aa1) sub-dispatch arms
that also re-hit were not individually attributed (12 sites, ECX role un-banked)
— all refresh paths calling the same 0x47478 with the same inputs; R2 the
router's msg-8 item-level target semantics are read from the router body only
and the reswin has no item array ([win+0x69]==0 path 0x568f2), so they cannot
alter this law.

LANDED t631-RSART 2026-12-16 (THE RESEARCH RIGHT PANE NOW PAINTS ART — the
tech disc + status ring over it, and a picture under every Allows entry;
user note Research-2). THE VENDOR'S INFO-PANE PAINTER IS INSIDE THE RESWIN
DRAW FN at 0x486c0..0x48dc1 (LIVE bytes, save 46 B=0x1bf4d8; the restored
image differs at 116 bytes in 0x48380..0x48d00 — F11 applies; dump
work/t631RSART_reswin_draw.asm). PANE ROW = hover row word[win+0x9db] if set
else studied row (0x4862b..0x4865f); header 'Current Project:' + the days
line draw ONLY when pane-row == studied (cmp/jne 0x486ab); the ART draws in
BOTH cases — the hover-preview half of user note Research-1 falls out of the
same paint (PRESENTATION only; the hover trigger was already ported tPF-10).
PAINT ORDER (F4): blank pane rect (7,432)-(632,426) col 0x1e5 when
dword[0x2b84bc]==-1; header (string 0x7a); TECH ART restree.shp
(WORD[0x2b1d82]=slot 31, slot table MEASURED live 0x6fd60+2i member=+0x88)
rec[pane-row] blitted UNSCALED 0x5caac; RING resring.shp (0x1fe20 by name
0x24451d) frame per the SAME resNodeFrame law as the tree (1 default/0
studied-unowned/3 owned/2 hover-override, 0x487bb..0x48840); TECH NAME
0x2b6746+row*75; DAYS (studied only, ids 0x7b/0x7c); ALLOWS planitems
(0x2b5e40 stride 0x28 match REQUIRES@+5 == pane-row; item 23 -> race smship
lib + 0.5 scale + static 0x7e name — the tPF-4 swap again) THEN gizmos
(0x2b850c stride 0x6a match @+0x35; gizmos.shp WORD[0x2b1d7c]); rows 19/31
append static 0x7f/0x80 hull note + race hull rec 2/3 at 0.5
(0x48c84..0x48dc1). ANCHOR LAW MEASURED (the F15/F5 residue CLOSED): both
art slots CENTRE in the pane rect — witness work/screens/t252/research_open.
png (800x600, viewport letterbox (80,60); scripts/t631RSART_witness2.py):
ring ink 60 wide at x 528 = 485+(147-60)/2, item ink 68 wide at 524 =
485+(147-68)/2 — the 0x2fed0 out = (rect_w-ink_w)/2-ink_min law with rect =
the PANE rect (the SHIPLIST centring refutation F15 was a different rect +
different blit arm; NOT contradicted). Y from seeds/measurement, not
centring: header 57, disc anchor (558,104), name 142 (+13), days 168,
Allows 189, entry name 212 + art top +17; every text band centres on
x 558 = (485+632)/2. PORT (ui.cpp research panel block): same order at the
measured y's; restree kLibs[9] rec[row] + resring frame over it at anchor
+(L,T); allows entries rebuilt from camp.planetItem/gizmoAt reqByte/resReq
(= the vendor match bytes) in VENDOR CODE ORDER (planitems then gizmos —
ui-runtime 6d's gizmo-first witness was the DRAW order of a different loop
order; both orders agree within-table); entry pitch 72 = NAMED PORT CHOICE
(single-entry witness, F7/F8). WITNESS (port capture, scripts flow of
t408_research_witness.sh): every pane band lands within 1 px of the vendor
witness (disc 74..133 vs 74..132, item art 229..281 vs 229..280, COLOURED
ink census); hover row 2 while row 0 studied -> header+days bands GONE,
art+name+Allows show row 2 (F9 — Research-1's user-visible half satisfied;
its D46 TRIGGER edge word[win+0x9db] stays UNKNOWN -> t631-RSHOVER keeps
the row). BLANK PANE with no project/no hover matches t268. suite 993/0;
residues (multi-entry pitch, y-seed arithmetic) named in docs/re/
_wip_t631RSART.md F7/F8/F9. D46: all PRESENTATION, no trigger imported.

LANDED t631-SHIPLISTALIGN-C 2026-12-16 (THE BUILD-LIST ROW'S ART-X LAW IS A
CONSTANT 40 OFF THE ROW RECT, NOT A CENTRING; no code shipped — the one free
parameter is a runtime quantity no save holds). THE BLITTER'S DESTINATION LAW,
read from both blitters' bodies (0x5caac 0x5cb41/0x5cb44 unscaled, 0x5cf96
0x5d02e/0x5d031 scaled, both `add [ebp+0x14], rect.x0` / `add [ebp+0x18],
rect.y0` then add the geometry entry's L,T,R,B): dest = (rect.x0 + 40 + geo.L,
rect.y0 + out_y + geo.T). The 40 is the `push 0x28` at the row painter's
0x3a99d; it lands in arg4 under BOTH surviving readings of the call frame, so
the x law is independent of the frame walk; the full arg map
(rect, lib, shapeIdx, 40, out_y, surface, 0, scale, scale, 0) was finally
settled by re-walking the pushes one at a time and cross-checking all three
callee bodies (F19 — an interim "ambiguity" note was my own off-by-4 in
evaluating the 0x3a996 load, corrected in place).
REFUTED THIS ITERATION: (1) F13's "stride-40 table at obj 0x48c44, prime
suspect for the per-row art column" — live bytes at 0x28ac44 are `47 49 46 38
37 61 80 02 e0 01 d7` = "GIF87a" 640x480, an IMAGE SURFACE the blit stores
into its rect's surface slot (0x5d5f9); no per-row column table exists.
(2) Centring: 0x2fed0's out_x = ((rect.w - ink.w)/2 - ink.minx) cannot fit the
witness for ANY single rect width (needs W=92.2 for structure rows AND 25.0
for the Ship row), and 0x5e14d's "bbox" is a TRUE INK bbox walked out of the
shape's draw-command stream (0x5e1e2..0x5e26c), not a header read.
CONFIRMED (not a new defect): 0x3c84c's item==0x17 branch swaps the Ship row's
shape LIBRARY to word[[0x285508]+0x57 *2 + 0x2b1d60] (live 0x26fe77, byte
+0x57=0, table 14..33 = smship/dkship libraries) and forces shape INDEX 0 at
scale 0x8000 — exactly the port's existing tPF-4 smshipLibs arm, so the Ship
row's defect stays POSITION-only and F3's planitem bbox table never described
it.
THE BLOCKER, named precisely (R3): geo.L, the LOADED library's geometry entry
(built at load by 0x1fc34 -> 0x207ac/0x209d8, not the file's declared bbox).
With rect.x0 = 121 (generic painter 0x32a0b: widget[+8]+1; PLANLIST live rect
120,120,520,420 in 41/46/60.sav) and the FILE's planitem L (-35/-35/-34) the
law predicts ink-left 6.0/6.0/7.0 vs the witness's 12.5/14.8/11.7 — a PER-SHAPE
residual (6.5/8.8/4.7 px), which identifies geo.L rather than the law as the
free parameter. Shape libraries are NOT resident in any banked save
(shapeMgr+idx*4 reads 0 for indices 14/21/22/29/30/31/35 in all three saves),
so geo.L is unreadable offline: ONE live capture with the planet build list
OPEN settles geo.L, R2 (pitch 75 vs the 71.9-px band) and F12's un-witnessed
msg-51 install together. DO NOT PORT `lr.x0+40+file.L` — it lands 6.5 px LEFT
of the witness, worse than the port's current lr.x0+12 (matches structure rows
to 0.2 px). HARNESS PITFALL FOUND: scripts/t631SHIPLISTALIGN_c1_argmap.py had
`esp += 4` AFTER a call, double-counting the ret-popped return address, and
produced a wrong arg map mid-iteration; fixed, trap documented in the file and
in F19 — a linear push-count misnumbers args whenever a callee mixes `ret` and
`ret N`. Docs: docs/re/_wip_t631SHIPLISTALIGN.md F15..F19; ledger row
OQ-SHIPLISTALIGN updated. NO CODE SHIPPED, NO OQ CLOSED (strict-close).

LANDED t631-SHIPLISTALIGN-B 2026-12-16 (THE BUILD-LIST ROW PAINTER IS FOUND AT
0x3a8fc — AND THE RESTORED IMAGE TURNS OUT TO LIE AT UNALIGNED IMMEDIATES; no
code shipped, honest negative). THE HEADLINE IS A HARNESS BUG, not a UI fix.
The previous iteration's honest negative ("0x25d4c is a data-refresh callback,
not the row painter — 23 record-reader calls and no blitter") was an ARTIFACT
of work/ascend_restored.bin: scripts/r1_restore_sites.py replaces only
ALIGNED differing u32s, so a link-time code pointer stored at an offset with
offset%4 != 0 keeps its PRE-RELOCATION value in the image. MEASURED (scripts/
t631SHIPLISTALIGN_b2_delta.py, identical in 41/46/60.sav over payload
0x1000..0x62000): 348 aligned differing u32s decode live-P0 == file value
(true by construction), and 71 sites decode live-P0 == file value + 0x14bb0,
EVERY ONE of them at offset%4 != 0 (mod4 histogram 28@2, 27@3, 16@1); 58
distinct targets, 20 of them `mov r32,imm` code-pointer immediates.
DISCRIMINATOR: target = live-P0 begins with a function prologue in 20/71
sites, target = the stale file value in 0/71. So the pointer law holds and the
RESTORE is incomplete. RULE NOW IN docs/re/r1-savestate.md (ADDENDUM
2026-12-16) and docs/REFUTED-ROUTES.md (2026-12-16): for an immediate at
offset%4 != 0, read the LIVE dword at B+offset and decode d = live - P0.
Symptom: the cited target disassembles as `and byte [eax],al` padding.
COROLLARY CORRECTION TO LANDED WORK: _wip_tSHIPYARD4b F2's "TYPE-10 generic
painter 0x1d8e8" is the unrelocated value — the live ctor default is 0x32498
(the install site 0x32613 is in the +0x14bb0 class, live edx 0x1f18e8), and a
live TYPE-10 widget's +0x8fa reads exactly 0x32498 (scripts/
t631SHIPLISTALIGN_b4_widgets.py: 10 ctor-signature widgets in 46.sav, all
0x32498, pitch 14). GIZLIST 0x4d6c4 and FLEET 0x50d10 installs sit at
4-ALIGNED sites and are UNAFFECTED (the fleet immediate reads live P0+0x50d10
exactly), so F2's conclusions stand except that one constant.
THE ROW PAINTER (F11..F13, read from LIVE bytes with scripts/
t631SHIPLISTALIGN_b3_livepaint.py; the restored image disagrees with the live
image at 16 byte offsets inside this 122-byte function, 12 of them unaligned):
0x3a8fc, called by the generic TYPE-10 list painter 0x32950 at 0x32a9c with
eax = the row rect {surface, x0, y0, x1, row-bottom}, edx = the row record,
ecx = selected. PREDICATE 0x3a90b selects the band colour (0x96 selected /
0xf2 not), painted by 0x3a916 -> 0x5e940 over the row rect; PREDICATE 0x3a924
skips art when the item byte is 0xff; RESOLVER 0x3a94b -> 0x3c84c is the SAME
item->shape resolver the PLBUILD strip uses (so F4's resolver finding stands);
PREDICATE 0x3a954..0x3a95e sets scale 1.0 with the single item-23 exception
0x8000, pushed to BOTH scale slots so the Ship's half-scale is uniform — which
is why the measured Ship art WIDTH already agrees (26.6 vs 26.8); ANCHOR
0x3a986 -> 0x2fed0; BLIT 0x3a9b8 -> 0x5d5a1 with an EXTRA stride-40 table arg
(live 0x28ac44, obj 0x48c44) the strip painter does not pass; LABEL 0x3a9fb ->
0x2fb38 with a CONSTANT x offset 0x50 = 80 off a copy of the row rect plus a
width-dependent alignment leg inside 0x2fb38 (0x2fc53 `and al,0x10` / 0x2fc71
`and al,1`) — the vendor has NO per-row-type label column, which is exactly
why its label x varies 96.9/94.5/95.3 vs 56.2 while the port's sits at one x.
STILL OPEN (R3): 0x2fed0's arithmetic centres the bbox in the rect it is
handed, which with the full 398-px row rect would place a 68-px structure bbox
near x=167 against a measured 12.5 — so the rect passed in is narrower than
the row, or 0x5e14d's slot indirection supplies the subtracted clip left; that
is the ONE quantity between here and the fix. HONEST NEGATIVE (F12): the msg-51
install at 0x3b743 is UNWITNESSED in all 20 banked saves — the PLANLIST record
(member 0xfe689c, magic 0x12345678, name at +0x20, windows.txt rect
120,120..520,420 at +8) holds the ctor default 0x32498 and pitch 14, not
0x3a8fc/75, so the install law rests on the code plus the live immediate at
0x3b71d, and R2 (pitch 0x4b=75 vs the 71.9-px measured band) stays open.
R2 ALSO MOVED: the band is painted by this painter's own 0x3a916 call over the
loop's row rect, whose bottom is `row_top + pitch - 1` clamped (0x32a57 /
0x32a69 `dec eax`) — so pitch 75 implies a 74-px band, which the witness
contradicts at 71.9 px; settle R2 against the live widget, not the installer.
LEDGER: OQ-SHIPLISTALIGN touched, CLOSES NONE (strict-close) — the row now
carries R1 (art-x law unmeasured, painter identified), R1b (the +0x14bb0
harness pitfall) and R2 (pitch vs band, with the band's paint site now cited).
Scripts added: t631SHIPLISTALIGN_a2_conv.py, _a3_livecb.py, _a3b_widget.py,
_a3c_scan.py, _a3d_widgets.py, _b2_delta.py, _b3_livepaint.py, _b4_widgets.py.

LANDED t631-SHIPLISTALIGN 2026-12-16 (THE ORBITAL BUILD-LIST SHIP-ROW DEFECT
IS MEASURED AND NARROWED TO ONE VENDOR ADDRESS — no code shipped, honest
negative). The user's report (t631 note, witness work/r1/evidence/
t631-ship-project-selection-rewrite-vs-original.png) is REAL and now
QUANTIFIED in guest px from each panel's own left edge (calibration: the
vendor half's PLANLIST tan frame line spans img x155..667 == windows.txt rect
120,120..520,420, so 1.2800 img px per guest px; scripts/
t631SHIPLISTALIGN_measure2/10/11/12.py): Shipyard art 12.5..79.7 label 96.9;
Ship art -0.8..25.8 label 56.2; Orbital Shield 14.8..75.0 label 94.5;
Orbital Missile Base 11.7..78.9 label 95.3. THE PORT MATCHES THE VENDOR ON
THE THREE STRUCTURE ROWS within ~2 px and on the Ship row's art WIDTH
(26.8 vs 26.6 — so the item-23 0.5 scale is right), and differs ONLY in the
Ship row's POSITION: art 35 px too far right, label 30 px too far right. The
vendor's LABEL COLUMN IS NOT A CONSTANT (96.9/94.5/95.3 vs 56.2) while the
port puts every label at one x (ui.cpp nameX = lr.x0+12+width+14) — so the
fix is not a constant shift, it needs the vendor's own row arithmetic.
THE OBVIOUS LAW IS REFUTED (F4): the PLBUILD strip painter 0x3cf00..0x3d22b
is the "Ship / N days until completion" panel, NOT the 4-row list; its only
per-item branch is item 23's lib/rec swap (0x3c88e..0x3c8a6 -> WORD
[2*owner+0x6fd60], recIdx 0) plus scale 0x8000 vs 0x10000 (0x3d08c cmp bl,0x17
/ 0x3d091), and its label x arrives as TWO INDEPENDENT WORDs off the row
record (0x3d0fc/0x3d107 -> push -> blit 0x3d11b), i.e. no per-item label
column exists there to copy. Feeding the shape-record bboxes through
blitShapeScaleF's anchor law (dest.x = anchor + round(scale*rec.left),
ui_internal.h:66 / vendortext.cpp:226; planitem rec L=-34 W=68, smship19 rec0
L=-27 W=60) reproduces the PORT's measured numbers almost exactly (32.5..62.5
vs measured 34.5..61.3) and STILL disagrees with the vendor — which is how the
strip painter was ruled out rather than assumed.
THE VENDOR'S LIST PAINTER IS NOW NARROWED TO ONE ADDRESS (F6): FUN_00033458
(0x33456 mov eax,eax; 0x33458 mov [eax+0x8fa],edx; ret) is the SOLE writer of
widget+0x8fa, the per-row callback the generic TYPE-10 list painter 0x32950
invokes per row at 0x32a9c with EAX=esp (the tFLEETROW-BITE law). Of its 20
call sites (scripts/t631SHIPLISTALIGN_rowcb.py) THE PLANLIST'S OWN IS 0x3b743,
inside fn 0x3aa0a — the msg-51 fill handler already documented at planets-ui.md
S15, recognised by skip-item-5 (0x3b76a/0x3b76e) and the checker call 0x3830c
(0x3b786). The install block also sets 0x3b731 `mov word [eax+0x8c9],0x4b` =
ROW PITCH 75 (4x75 = 300 = the panel height exactly; the port uses
kProjectRowPitch 72, planetview.h:192, and the witness's teal band measures
71.9 guest px — pitch-vs-band unresolved, R2, and deliberately NOT changed
before the painter law settles both together).
HONEST NEGATIVE (R1, why no row closes): a linear sweep of 0x25d4c opens with
a struct-validation prologue (cmp [esp+0x1a0],0x1d72 + the 0x2a428 reporter)
then table loads via 0x20b44 at strides 0x60/0x7b/0x162/0x1ee, and across
0x25d52..0x26400 there is NO call to a shape blitter (0x5caac/0x5cf96/0x5d5a1)
nor to the text fn 0x2fb38 — so either 0x25d4c is a data-refresh callback and
the painting is the widget CLASS default behind descriptor 0x5c70 (a PACKED
descriptor, not a vtable: 0x5c70+0x8fa reads 0x70100700), or the painter is
reached through a dispatch not yet decoded. The art/label x law is therefore
UNMEASURED and no constant was invented to force the pixels (D46). Next
iteration: dump the live PLANLIST widget's +0x8fa from a save, or walk 0x25d4c
from its real entry under the loop's EAX=esp row-rect convention.
Also banked: the witness is STALE-FREE for this defect — HEAD's Ship arm is
byte-identical to the build at the witness timestamp (git rev-list -1 --before
2026-12-14T01:20 = 74661274), so the measured deltas describe CURRENT code.
Docs: docs/re/_wip_t631SHIPLISTALIGN.md F1..F9; ledger row OQ-SHIPLISTALIGN
opened with R1/R2 named. No rewrite/src change, no CHANGELOG line. Gate green.
