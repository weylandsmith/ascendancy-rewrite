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
updated: 2026-12-16T14:40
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
NEXT t631-SYSARTFLICKER SYSTEM-VIEW PLANET ART INTERMITTENTLY STOPS DRAWING
    (user playtest note System-1, scratchpad/t631-build-notes.txt): the planet
    art is present at game start, vanishes mid-game, and returns later.
    ORDERING: t631-RSHOVER LANDED 2026-12-16 (LANDED block below) CLOSED the
    research right-pane pair — ledger OQ-RESPANE — with NO port change, so the
    next actionable t631 user row is this one. It outranks t631-SYSZOOM and
    t631-PLANETCOUNT because it is a DEFECT (art that disappears) rather than a
    fidelity gap, and because the system-view draw gate family is already
    mapped: the frame painter is fn 0x1d85d (display list A nebulae 0x1d893
    BEFORE the star pass 0x1e698) and the object pass gates on the viewer mask
    rec+0x20 & ds:0x6774 (0x2914e; reads 0x00 in 56.sav, writer 0x247f7) —
    docs/re/_wip_tSYS2SUN.md F1-F6, _wip_tSYS2BG2.md F8. A visibility/fog gate
    is the prime suspect (OQ-026 closed fogged lane/star gating with a pin, so
    the port has a comparable mask to diff against). DO NOT re-derive the camera
    law (that is t631-SYSZOOM) and do NOT touch mapgen planet counts
    (t631-PLANETCOUNT). FIRST PROBE: enumerate every branch in the object pass
    that can SKIP a kind-1/kind-3 draw, rank them by which game state flips
    them, and reproduce the flicker on the port in a fresh game BEFORE porting
    anything — the symptom is INTERMITTENT, so a static-only close is not
    enough; if no port-side reproduction is reachable, name the seam and put it
    on the ruling page rather than guessing a gate.
    AFTER THIS the t631 batch order is: t631-SYSZOOM, t631-PLANETCOUNT,
    t631-SHIPBUILD2 (largest row, likely splits), then t631-SHIPINPROG-A2
    (OQ-019-owned). t631-ADVSPD and t631-RSSCROLL stay blocked on a vendor
    capture or a user ruling; t631-SHIPLISTALIGN stays blocked-on-capture
    (LANDED t631-SHIPLISTALIGN-C).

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
(t631-SYSARTFLICKER) SYSTEM VIEW planet art intermittently stops drawing
    (notes System-1: present at game start, vanished mid-game, returned
    later). Smells like a state-dependent draw gate (visibility? zoom?
    selected-system flag?). Bisect the system-view planet draw gate against
    game state; add a pin that art draws in every state combination reachable
    in a fresh game.
(t631-SYSZOOM) SYSTEM VIEW camera law (notes System-2): the GRID rotates with
    the system; zoom-in focal point = THE SUN at max zoom (currently wrong
    focal point); max zoom-out limited to just larger than all objects in the
    system (currently unbounded). Derive from tSYS2FOCAL* landed work +
    vendor zoom handler if disasm available.
(t631-PLANETCOUNT) SYSTEMS ALL HAVE ONE PLANET (notes System-3): the original
    has 1-5 planets per system. Seed law lead: cosmos.txt header `STARS 50
    RACES 5 SEED -1` + row `18 4 5 8 9` (values per race? per region?) —
    RE the vendor star/planet seeding from the cosmos consumer in the payload
    before changing mapgen. Pin: generated systems span 1..5 planets with a
    deterministic seed law.
(t631-SHIPBUILD2) SHIPBUILDER SCREEN "still just mostly wrong" (notes
    Shipbuilder-1 + t631-shipbuilder-screen-rewrite-vs-original.png). Known
    deltas from the comparison: hull-grid cell rendering (original draws the
    hull silhouette as a connected shape with beveled cells; rewrite draws
    flat dark tiles), left/right rail button styling, the stat bars
    (original: yellow/green bars top-right with tick segments), name field
    framing, and the bottom button row (original: LOAD SCHEME / SAVE SCHEME /
    BUILD DISH / CLEAR GRID / DONE with icon+label frames). Break into RE
    subtasks from SHIPYARD/ship-designer window records in windows.txt before
    painting. Largest row in this batch — likely splits.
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
and the ledger row, git history holds the old prose): tEVENTBTN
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

LANDED t631-RUINART 2026-12-16 (XENO-ARCHAEOLOGICAL RUINS NOW DRAW THEIR ART
ON THE PLANET SURFACE — the surface structure pass became ONE ascending
per-cell loop, which is also the vendor's z-order law). t631 Planet note #3
("No art shown for xenoarcheological ruins structure on planet",
scratchpad/t631-build-notes.txt:24) CLOSED AT MEASUREMENT + PORTED. THE
ASSIGNMENT'S PREMISE WAS WRONG: planitem.shp record 39 IS the ruins sprite
(68x50, signed bbox L=-34 T=-16 R=33 B=33 — the 33x33 an early read reported
was the (R,B) half of the bbox quad, same misread class as tFLEETROW-1's
"49x15"), and record 38 is the Xeno Dig STRUCTURE that REPLACES 39 once built.
THE PAINT PREDICATE READ AT BYTES (D46 roles: TRIGGER = the per-frame repaint
loop 0x3bb85 — ruins are pure terrain state, no order/item/research input
edge; PREDICATE = 0x3bed1 byte1!=0xff else 0x3bee4 `and al,0x8` on byte0,
0x3beeb `je 0x3c148` skips art for empty non-ruins; RESOLVER = none;
PRESENTATION = the 0x3c11d blit): selector FUN_0003c8b0 answers byte1 (the
ORDER-time occupancy byte, 0x38b1b) at 0x3c903, else RECORD 39 (0x3c910 `mov
WORD[ecx],0x27`) when the class byte carries bit 3 — the same ruins bit
world-gen sets at 0x37f4d, rule D 0x38519 refuses builds on, popup getter 88
titles "Xenoarcheological Ruins". Z-ORDER FORCED THE FIX SHAPE: sprites span
the full 68 px diamond width, so neighbours overlap in CELL order — the vendor
loop is ascending cell index (+4 per slot, 0x3bb85) — hence the port's
item-list loop was replaced, not patched: ui.cpp's surface pass is now
`for cell in [0,surfaceCells) { rec = surfaceArtRecord(cellItemOccupied,
cellClasses[cell]); if (rec>=0) paintStructureArt(cell,rec); }` with the new
selector ascend::ui::surfaceArtRecord in planetview.{h,cpp} (verbatim 0x3c8b0
arms; -1 = no art). The t631-GHOSTOUTLINE queued-cell pass is SUBSUMED (the
byte1 view includes the pending pair; build gate 0x3bf34 keys on the CELL) and
its P6 liveness pin was retargeted to the loop shape. The ghost-path selectors
0x3c409/0x3d06d resolve the PICKED item byte (0x3c87c) and never reach the
ruins leg, so the ruins bit does NOT veto the ghost (rule D vetoes BUILDING
there, not painting it). ORBITAL RING CANNOT SHOW RUINS: 0x3c614 shares the
selector but ring classes are forced to 1, bit3 CLEAR, at world-gen
(campaign.cpp cls.assign(cells+10,1); tPLN2-6 census 5790/5790). HOVER
CORRECTION: an earlier draft claimed hover did not draw on ruins cells — the
vendor falls through hover->art (0x3be53/0x3c308), so hover DOES draw there.
PINS test_ruinart_t631.cpp x7 (selector arms incl. the -1 leg, byte1-wins
precedence over the ruins leg, kRuinsRecord==39, record-39 68x50 shape law,
ascending-loop source pin, P7 DIFFERENTIAL PIXEL WITNESS: rec-39 ink where the
pre-fix code painted nothing, source-ink non-vacuity); MUTATION
scripts/t631RUINART_mutate.py M1..M6 6/6 KILLED (M6 = descending cell loop
survives nothing: z-order is pinned); SUITE 993/0. HONEST NEGATIVE: no live
vendor capture of a ruins tile — the law rests on the byte predicate chain +
the port-side pixel witness. Law doc docs/re/_wip_t631RUINART.md F1..F8;
ledger OQ-PLNSCR updated (row stays OPEN on its prior named residues).
task: t631-RUINART

LANDED t631-GHOSTOUTLINE 2026-12-15 (A STRUCTURE UNDER CONSTRUCTION NOW
SHOWS ITS GREYED OUTLINE ON THE PLANET GRID — the user's t631 Planet note #2
("a greyed-out structure outline isn't always displayed when a project has
been queued. (Might be related to project cancellation...)", scratchpad/
t631-build-notes.txt:22) is CLOSED AT MEASUREMENT + PORTED. docs/re/
_wip_t631GHOSTOUTLINE.md F1..F5. CAUSE: A MISSING ARM, NOT THE CANCEL PATH THE
USER SUSPECTED. t631-SHIPINPROG-B2 ported the ORBITAL ring's build arm and its
LANDED block claimed note #2 closed, but the vendor's SURFACE tile loop
(FUN_0003b96c loop 1, 0x3bb85..0x3c1e2) has its OWN build arm the port never
had, so a queued surface structure painted NOTHING for its whole construction
window — before AND after a cancel, which is exactly why the cancel path looked
guilty (the player only looks at the cell again after cancelling).
THE VENDOR LAW, ROLES TAGGED (all addresses work/r331_disasm.txt):
  PREDICATE 0x3bf34 `mov ax,WORD[ds:0x43508+0x52]; cmp eax,edx` — ONLY the
    QUEUE CELL takes the arm (the port's pendingCell).
  RESOLVER-feeding SELECTOR 0x3c8b0/0x3c8f6 reads the cell's BYTE1, the
    ORDER-TIME occupancy byte (written 0x38b1b, tORBIT-CELL-B F6b), so a queued
    build resolves its own shape record while it builds; 0x3c910 returns 0x27
    for an unbuildable empty cell.
  ARITHMETIC 0x3bf67 imul 0x22 + 0x3bf89 signed idiv: p = acc*34/cost, cost
    from the 0x394d8 picker on THE CELL'S byte1 — 0x22 = 34 = THE SURFACE CELL
    HEIGHT, NOT the orbital pitch 0x46 = 70 (the two loops differ ONLY here).
  PRESENTATION 0x3bf9b..0x3bfba flat pen 242 / 150 when hovered, 0x76e30 table
    + 0x5cf77 install; 0x3bff7 blit #1 = the GHOST (the item's own shape record
    through the flat pen) at the cell's TOP VERTEX ([esp+0x260]/[esp+0x264], the
    same anchor the placed-art blit 0x3c13e uses); 0x3c019 add 0x22 / 0x3c021
    sub p patch the blit #2 descriptor COPY+8 (clip TOP) to y_top+0x22-p, and
    0x3c09e pushes y-param y_top-clipTop, so the anchor CANCELS (dest_abs =
    y_top + s*(L,T)) and only rows >= bottom-p survive: THE STRUCTURE FILLS
    UPWARD FROM THE CELL FLOOR while the outline shows the rest. Same anchor
    cancellation t631-SHIPINPROG proved for the orbital arm (S14/S15).
THE "ISN'T ALWAYS" HALF IS LAWFUL, AND THE FLAG IS NOW MEASURED (this corrected
an earlier draft of the note, which guessed Tractor Beam): the cell-less bit is
VALUE 0x2 (0x38af5 clears +0x52; 0x38b05 `and al,0x2` / 0x38b0c `jne 0x38b1e`
skips the 0x38b12 cell store), NOT flag POSITION 2. CENSUS of
extracted/ascend00/planitem.txt through economy.cpp packFlags:101 — EXACTLY FIVE
items carry value bit 0x2: 31 Alien Hospitality, 32 Interstellar Trucking,
33 Endless Party, 34 Scientist Takeover (the four ability items, MPOP 0/UPOP 0/
COST 1) and 37 Lush Growth Bomb. NO surface structure (records 0..21) carries
it; items 17/24/25/28/29/30 carry value 4 = POSITION 2 and are NOT cell-less.
So an ordinary Factory/Agriplot/Laboratory queue ALWAYS ghosts in the vendor
and NEVER ghosted in the port — the defect, not the exception.
NAMED SEAM CLOSED BY CENSUS, NOT ASSUMPTION: the arm also calls 0x61770 with
the cell's 4-corner diamond (0x3bf5b). It does NOT clip the shape blits — all
177 references to the polygon-clip globals 0x8468/0x846c/0x8470/0x8474/0x848c/
0x8490/0x8b0c0/0x8b040/0x8b050 land ONLY in the 0x61770..0x647c0 polygon-fill
family, ZERO inside the shape blitters 0x5cf96..0x5d5a0 (0x5cf96 reads only its
param_1 descriptor's own rect clip, work/combat_decomp/5cf96.c:39-56), and blit
#1 uses the AMBIENT descriptor 0x4850c UNPATCHED (no progress clip at all). So
the port clips ONLY blit #2, to the progress half-plane, and leaves the ghost
unclipped. The hover-grey table-21 install (0x3c03e/0x3c0e7) stays the named
seam it already is on the orbital arm.
THE CANCEL LEG IS CLEAN (the user's suspicion, exercised not argued):
abandonCell cancels the queue when pendingCell == the abandoned cell (0x38a13
-> +0x52 := 0xffff, +0x54 := 0xff) and orderProject re-arms on re-queue
(0x38b12), so both vendor and port go ghostless on cancel and back to a ghost
on re-queue — pinned on the port (P4).
PORT: rewrite/src/ui/planetview.{h,cpp} surfaceBuildProgressPx (the 0x3bf34
gate + p = acc*34/cost truncated, clamped [0,34], cost via pendingCostFor ==
the 0x394d8 byte1 picker) and surfaceBuildClip (top-only half-plane
cellTop+34-p, the surface twin of orbitalBuildClip); ui.cpp's surface
structure-art pass factored into paintStructureArt(cell, item) which runs
ghost-then-clipped-real when the gate admits the cell, PLUS a queued-cell pass
painting cellItemOccupied's record (the byte1 view) because ps.items is the
ACTIVE set the income law 0x38ca4 requires. Automation (35) never enters the
queued-cell pass: 0x38b16 je-skips its byte1 write, so automating an OCCUPIED
cell keeps the ACTIVE structure's byte and the ACTIVE pass already carries the
fill (the gate keys on the CELL, not the item).
MEASURED: rewrite/tests/test_ghostoutline_t631.cpp x7 — P1 gate (p==0 fresh
queue at its cell, -1 elsewhere/cell-less/bad star); P2 arithmetic + the 34-vs-
70 discriminator (orbitalBuildProgressPx returns -1 for a surface cell); P3 the
FLAG census pinned on the LOADED table (cell-less == {31,32,33,34,37}, no
surface item carries bit 0x2) + Lush Growth Bomb orders with pendingCell -1 and
ghosts nowhere, while a Factory on the same seed ghosts at its cell; P4
cancel/re-queue; P5 clip law + the anchor-cancellation identity; P6 source
liveness of the ui.cpp pass; P7 A DIFFERENTIAL PIXEL WITNESS (software
renderer, planitem.shp record 0 Colony Base bbox -34,-9 H=43, anchor (300,200),
p=17, fillTop 217): real-blit-only measures ZERO ink above fillTop (the clip
cuts) and ghost+real measures ink > 0 there — that ink can only be the ghost,
which is precisely the pixels the port used to omit; non-vacuity checked against
the source record's own written-pixel mask. MUTATION-KILLED 2/2: `false &&` on
the ghost blit kills the P6 liveness pin; swapping 34->70 in
surfaceBuildProgressPx fails 4 tests. Suite 986/0.
HONEST LIMITS: no live vendor capture this iteration (static disassembly +
port-side pins only); the ghost's exact PEN COLOUR is the same unmeasured
table-21/0xf2 question the orbital arm already carries; automating an EMPTY
cell leaves byte1 0xff -> selector record 39, which the port's ACTIVE pass never
paints (pre-existing named seam, untouched here).
LANDED t631-PRODBOXPOPUP 2026-12-15 (THE PLANET PRODUCTION-BOX POPUP NOW
MATCHES THE ORIGINAL -- centred, always with an OK button, and it swallows
clicks instead of selecting through. User report Planet-1; all three defects
CLOSED AT MEASUREMENT and ported. THE FINDING THAT UNBLOCKED IT: the popup is
NOT A WINDOW. Its builder 0x3db7c is the +4 PAINT SLOT of class descriptor file
0x88a00 (msg slot 0x3d2fc), which is why a disp32 census finds zero call sites
(a paint slot is dispatched, never called) and why the prologue hunt at 0x3db80
found nothing (0x3db80 is mid-function; the prologue is push ebx/ecx/esi/edi at
0x3db7c). Chain with roles: TRIGGER the TYPE-29 panel child's windows.txt
SENDMESSAGE 50 (PLRES/PLIND/PLPRO/PLPOP, SENDPARAM1 = key 0/1/2/4) ->
PREDICATE+RESOLVER parent PLANETALLOC msg-50 arm 0x3b6a4 (edx=[PLSQUARE+0x41])
then 0x3b6d3 posts msg 1 -> PRESENTATION PLSQUARE paint slot 0x3db7c, jump table
imm 0x28fb8 = 0x3db68 - 0x14bb0, cases 0x3dc61/0x3dd17/0x3ddc0/0x3de5a.
(a) OK BUTTON: msg-1 leg 0x3d3ae takes 0x3d6c1 for EVERY key != 3 and arms
exactly ONE button with NO predicate -- rect 160..479 x 337..367
(0x3d6c9/0x3d6d0/0x3d6da/0x3d6e4), label getter(30) "OK" (0x3d6eb), send-id 51
(0x3d71a). The port's "no buttons here" for indicator popups was an invention.
(b) MODALITY: msg 4/5 at 0x3d800 return eax=-1 unconditionally and msg 6/7 at
0x3d7e0/0x3d7b5 repaint + eax=-1 while the popup-up flags
[win+0x35]/[win+0x39]/[win+0x3d] are set (msg 1 sets 0x3d3a1/0x3d3a7, msg 2
clears 0x3d75e/0x3d765); the parent's click arm 0x3ac02 early-returns while set;
a click OUTSIDE the frame reaches PLANETALLOC 0x3af0c, which posts the msg-2
teardown and jumps to the SHARED TAIL 0x3b36a (hover refresh) instead of the
cell-select leg 0x3af60 -- so click-outside closes and selects NOTHING. The port
fell through to tile-select in every case: that WAS the reported select-through.
(c) RECT: the builder reads its rect from the record of the window it PAINTS
(0x3dbe5 [win+8]+0xa, 0x3dbf9 [win+0xc]+0xa, 0x3dc10 [win+8]+0x145, 0x3dc2a
[win+0xc]+0xcf) and that window is PLSQUARE, so the popup CANNOT track the
clicked panel. PLSQUARE 152,120..487,375 (windows.txt:1523) == help.shp k0
extents 336x256. THE USER'S "SHOULD BE CENTERED" PREMISE IS SATISFIED BY THE
ANCHOR ITSELF (152 left margin == 152 right margin on 640), so the fix is the
anchor and no centring rule was wanted -- the NEXT ACTION's stated premise
conflict resolves this way. PIXEL PROOF INDEPENDENT OF THE DISASSEMBLY: decoding
help.shp rec0 with the project's own codec law gives 336x256 whose row profile is
fully opaque EXCEPT rows 217..247 (16 opaque px vs 336) -- the button-band
cut-out; origin y0+217 = band top, so PLSQUARE y0=120 -> 337..367, EXACTLY the
band the vendor writes (rec+8 0x151 / rec+0x10 0x16f at 0x3d623/0x3d62c), while
the panel origins the port used give 224..254 / 240..270 / 356..386 / 372..402,
none of which lands on 337..367. PORT: planetPopupRect =
indicatorPopupRect(kPlSquareRect) for every panel; planetPopupIds = {kPbCancel}
on the msg-50 arm (popupButtonText already renders a 1-element array as "OK");
a new click arm ahead of tile-select consumes inside-frame clicks and tears down
outside-frame clicks without selecting; flag renamed planetSquarePopup ->
planetPopupOpen (the port analog of [win+0x35]/[win+0x39]). Pins
rewrite/tests/test_prodboxpopup_t631.cpp x4, MUTATION-CAUGHT 3/3 (rect->panel
rect, drop the OK id, frame gate -> button-band-only), suite 979/0. HONEST
NEGATIVES, NAMED: the WM msg-ids for 2/4/5/6/7 are still unidentified (no
dispatcher calling 0x56ca4 with ebx in 4..7 found); [win+0x3d]'s writer unfound;
and (b) is CODE-VERIFIED ONLY -- no vendor capture shows a click outside the
frame, so the consume-vs-teardown split rests on the disassembly, not a witness.
Law docs/re/_wip_t631PRODBOXPOPUP.md W1..W11; probes scripts/tPRODBOX_*.py.


LANDED t631-ABILCHARGE 2026-12-15 (THE CHARGING ABILITY DIALOG OPENS ALREADY
COLLAPSED — the vendor computes the collapse at OPEN via the window-realize
path, and the press-latching law tABIL-USE-2 wrote is REFUTED; law
docs/re/_wip_t631ABILCHARGE.md W1..W11, dead routes
docs/REFUTED-ROUTES.md 2026-12-15; OQ-ABILUI item 1 re-corrected).
  THE USER DEFECT (t631 notes General-3, scratchpad screenshot
chamachies-special-ability-charging.png): the rewrite showed USE ABILITY and
CANCEL with a countdown line while the ability charged, and pressing USE on a
charging ability latched a collapse. The vendor shows ONE bar labelled "OK"
spanning the button area plus the countdown line, from the moment the dialog
opens.
  THE MEASURED CHAIN (work/ascend_restored.bin; roles per D46):
  TRIGGER: 0x5526c, the window show/realize routine (eax = WM base 0x7a35c,
edx = window record), SYNCHRONOUSLY sends window msg id 1 to the window being
opened. PREDICATE: ABILITYWIN's msg handler 0x37b6c dispatches dx<1 -> generic
0x37ca1, dx==1 -> the readiness leg, which calls 0x43b50 (predicate: cmp
cadence,charge at 0x43b7c, jg = not ready). RESOLVER: the not-ready leg
0x37c13..0x37c48 sprintfs the countdown into window+0xcd0 and collapses the
button bar to the single OK face. PRESENTATION: paint slot 0x37cf8 draws the
collapse state. Generic msg-1 semantics elsewhere: 0x33ff8 dx==1 leg = set
dirty + repaint (refresh), so ABILITYWIN OVERLOADS the refresh message with
the readiness probe — the dialog re-evaluates readiness every time the WM
refreshes it, which is how the bar comes back when the charge completes while
the dialog is open.
  DEAD ROUTES (full citations in docs/REFUTED-ROUTES.md): (1) press-latched
collapse (tABIL-USE-2's W4/W6b) — refuted: the collapse is present before any
press because realize sends msg 1 at open; the press path in the vendor only
dismisses. (2) msg id 1 senders 0x3b6d3/0x3b7ed as the ability trigger —
refuted: they live in function 0x3aa0a, which looks up PLANLIST/PLSQUARE by
name (pool strings 0x84a40/0x84a49) — that is the PLANET screen's handler, not
the ability dialog's. Census pitfall recorded there too: masking disp32 modrm
with (b1 & 0xC7) == 0x80 misses [ebp+disp32] and yields false zeros.
  THE PORT (rewrite/src/ui): abilitylaw.h gains
abilityCollapsedAtOpen(charge, cadenceTurns) = !abilityIsReady(...) — the
open-time collapse predicate, citing 0x5526c -> 0x37b6c(dx==1) -> 0x43b50;
ui.cpp's open site now SETS abilityCollapsed from it instead of
unconditionally clearing it, and the press path no longer latches (an unready
dialog has no USE face to press). Paint law comment corrected in place.
  TESTS: rewrite/tests/test_abilitygate_tabiluse.cpp — test 2 re-anchored
(collapse is computed at open, visibility stays a function of the flag), test
7's wiring pins rewritten for the open-site call, NEW test 8
tabilcharge_collapse_computed_at_open pins the predicate table (charging ->
collapsed, ready -> not, charge==cadence boundary both ways) AND greps ui.cpp
for the open-site call with the right arguments. Suite: 975 tests, 0 failed
(rewrite/build/run_tests). MUTATION-TESTED three ways, all caught: predicate
always-ready -> 18 failures; open site reverted to hard-clear -> wiring pin
fails; open site fed a constant -> argument pins fail. Restored clean after
each.
  WINDOW MACHINERY BANKED FOR t631-PRODBOXPOPUP (next task) in
docs/re/_wip_t631ABILCHARGE.md W3/W4/W11: msg delivery 0x56ca4 (eax=WM base,
edx=window index, ebx=msg id) -> vtable+8; queue poster 0x56ad4 (stride-10
entries at WM+0x422c); pump 0x55df0 ids 0..8 via jump table 0x41220; child
click loop 0x26fb0..0x27008; handler 0x3aa0a = the PLANET/PLANLIST popup
handler with the only two direct msg-1 senders. Probe scripts
scripts/tABILCHARGE_*.py (26 of them) are the retargetable census tooling.
  HONEST LIMITS: the collapse geometry (single OK face spanning the bar) is
read from the not-ready leg's child-hiding + label store, not from a pixel
capture; a playcap witness of the vendor dialog opening mid-charge would
upgrade W8 from disassembly-only to screenshot-confirmed. The msg-1 overload is
proven for ABILITYWIN only — other windows' dx==1 legs were not each audited.

LANDED t631-POPUPQUEUE 2026-12-15 (EVENT POPUPS NOW WAIT THEIR TURN — when
several things happen the same day you get ONE popup, and the next one does
not appear until you are back on the galaxy map. User-reported (t631 notes
General batch): the planet-project popup's "Go to Planet" took the player to
the planet and the research popup painted ON TOP of the planet screen.
Evidence docs/re/_wip_t631popupqueue.md W0..W4 + the surface's first flow map
docs/re/flowmap-eventpopup.md (EP-1..EP-8) + ledger row OQ-EVQ.)
THE VENDOR HAS NO POPUP SCHEDULER — IT POLLS THREE PREDICATES, AND THE POPUP
RUNS INSIDE THE POLL (all addresses payload-relative in
work/ascend_restored.bin base-0, capstone via scripts/t399_disasm.py under
/home/hrethric/tools/revenv/bin/python; the system python3 has no capstone).
FUN_00055ae8 (ring-B event pump) has EXACTLY ONE rel32 caller, 0x54b74 inside
the core-state pump FUN_00054650, guarded by 0x54b51 ring-B non-empty
(word [core+0x475a]), 0x54b64 [core+0x4226]>>16 == 1 and 0x54b69
[core+0x489e] == 0. THE HIGH u16 OF core+0x4226 IS THE CURRENT STATE ID
(core+0x4228; t337 S56 ships.md — low u16 = distinct-group count, only
0x56f66 SET-STATE / 0x570c2 clear touch the high half; MEASURED histogram
{0:122, 1:236, 16:5, 17:174} over 537 saves), so planet 17 / system 16 /
research 20 FAIL the ==1 test and the pump is never called: the queued record
WAITS, and is handed out on the first pass back on the map. [core+0x489e] is
the NESTED-MODAL-PUMP flag — exhaustive disp32 census (18 occurrences): the
ARMING store is UNIQUE at 0x555ac (=-1, first instruction of the nested pump
loop 0x5558c behind the assert 0x55592 that it was clear); disarming stores
0x5450a / 0x54a26 / 0x54ecb / 0x56324 (all =0). THE POPUP RUNS INSIDE THE
PUMP CALL: 0x55b80 calls the modal runner 0x5526c (asserts 0x489e clear at
0x5527d; its 0x553f3 calls 0x5558c, the nested loop's sole caller), so while a
dialog is up 0x54b69 refuses the next record — ONE POPUP AT A TIME AND THE
WAIT-FOR-THE-MAP-GATE ARE THE SAME TEST, not two rules. The ABILITYWIN runner
reaches the same 0x5526c (0x56010 -> 0x56029), so one-modal-at-a-time is a
property of the runner, not of the event popup. ONE RECORD PER PASS: one read
(cursor [core+0x475a]>>16 -> +0x475e+rdc*10 at 0x55b46), one advance at
0x55d6f, no inner drain loop. NO RE-QUEUE, NO REPLACE (the task's question):
the cursor advances at 0x55d6f BEFORE the goto posts at 0x55da3..0x55dac
(0x56ad4 ring-A CODE 1, param = the arm edi) and the resolver's code-1 arm
0x55e8e..0x55ea3 calls SET-STATE 0x56e10 with that param (t337 law, t338 live
witness) — a popup opened from a popup button consumes its record and switches
state; the rest of the queue then fails the state gate. THE BUTTON DECIDES
WHETHER TO GO (refines tRES2-1, which read the type tree alone): the runner's
return value IS the dispatch argument (0x55b8a call -> 0x55b8f [esp+8] := eax)
and the pump tests it at 0x55ba1 test eax,eax/je null-arm and again at
0x55c44/0x55c46/0x55d25 — help.txt labels the buttons msg 1 goto / msg 0 OK,
so OK dismisses with NO state switch; type chooses WHERE, the button chooses
WHETHER. RING CAP 32: the post fn 0x55a60 refuses at 0x55a7f cmp edx,0x20
(write cursor hi word) by RETURNING WITHOUT STORING (0x55a84..0x55a8a), and
0x55a66 refuses when ds:0x10ba4 == -1. THE CONT-ADVANCE HALT IS THIS GATE
MINUS THE STATE TERM (0x54b79..0x54ba3 posts msg 7 on ring-empty 0x54b82 AND
no-modal 0x54b8f, with NO state term) — which is exactly why the user saw the
halt working and the popup misplaced: the port had one of the three legs
(tHALT-1 already matched, and needed NO change).
PORT: layout.h gains the pure law eventPumpOpen(stateId, ringNonEmpty,
modalPumpArmed) = P1 & P2 & P3 and kEventRingCap = 32; ui.cpp's
`const bool noticeUp = !noticeQueue.empty()` becomes a lambda calling the law
with the live screen + abilityOpen, called at all four use sites (3 input legs
+ the paint), and the notice drain admits at most 32. SECOND DEFECT FIXED BY
THE SAME CHANGE (latent UB found while reading, no witness needed to state
it): the old value was computed BEFORE the SDL drain, so dismissing the LAST
notice with a click left noticeUp true and the paint at ui.cpp:6941
dereferenced noticeQueue.front() on an EMPTY vector. Witness line
`ui notice held t<d> pending=<n> screen=<state>` logs the hold edge once per
hold (change-only; the vendor's hold is silent). Pins
rewrite/tests/test_popupqueue_t631.cpp x4 (the gate over all eight Screen ids
+ 0 + -1; the modal/empty legs; cap 32; statement-anchored wiring incl. the
NEGATIVE pin that the old snapshot shape is gone and >= 4 noticeUp() call
sites). SUITE 973/0 (969 baseline + 4). MUTATION 4/4 CAUGHT (state term
dropped = 13 failures; modal term dropped = 2; drain cap removed = 1; the old
snapshot-before-drain shape restored = 1 by the wiring pin's shape check —
HONEST LIMIT: no headless driver clicks mid-drain, so the same-pass-hide
behaviour is pinned by SOURCE SHAPE, not behaviourally). md5-verified restore
layout.h 577587121e2301e4b6ae75f3ddbb428f, ui.cpp
8bbc6ae9bac8e9d0485697bc2ef69f31. Gate green.
NOT CLAIMED: NO LIVE WITNESS OF A HELD POPUP — what is measured is the GATE
and the state-identity half; "the vendor visibly waits" is INFERRED from the
gate plus the user's report, so row OQ-EVQ STAYS OPEN on that capture, plus
EP-6's Escape input edge (the disarm store 0x54ecb is cited, the msg id that
reaches it is not traced) and the semantics of ds:0x10ba4 at 0x55b80 (its two
store sites 0x21aa0/0x52cc6 are aicode.md S7.3; "run the dialog only for the
local race" is an ANALOGY to the SPLIT LAW, not measured here). D46 note: the
port had the pump's RESOLVER and PRESENTATION but not its PREDICATE — the
same failure shape as d665f08f.

