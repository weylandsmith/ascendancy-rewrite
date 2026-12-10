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
updated: 2026-12-10T15:40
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
NEXT tSYS2LANES-6 — THE EIGHT STRUCTURALLY-FLAGGED TAIL LANES: WHAT ARE THEY
(seam G3b/G3c, D43-4 thread; the only UNBLOCKED measurement work left — every
other queue row below is blocked on a user decision D40/D41, a rig capture, or
a future save bank; OQ-SYSSCR row stays open on those + S1 device faces +
My^Items glyph + ship-detail k11 witness + grey-row RENDERED appearance +
seam G4 msg-0x326 terminal handler, which needs a live system-view RAM
capture). tSYS2LANES-5 CLOSED seam G3 AS NONEXISTENT and REFUTED the
activity-flag semantic: bit0 of lane+0x23 is set on EXACTLY the lanes with
index >= star count (WORD ds:0x16145 = 50) in every save of 33 campaign banks
(turns 1086..1255, zero transitions) and in the tutorial bank (56 lanes,
flagged 50..55) — see docs/re/_wip_tSYS2LANES5.md F1-F5.
  DO THIS, IN ORDER (banked saves + static disasm only; no capture, no rig):
  (1) G3c FIRST (cheap): resolve the 5 lane endpoints that do NOT resolve to
      the 50-star stride-96 grid in t338 56.sav (scripts/tSYS2LANES5_census2.py
      + the keying star-base = name_addr + H - 0x1c resolves 53/58; print the
      5 raw pointers, dump 0x40 bytes at each, read the ASCII name at ptr+0x1c
      — decide: unnamed extra star-pool records, a different record class, or
      a keying artifact of find_star_names' 50-name window). Report which
      lanes carry them (F5 says the 8 flagged lanes ALL resolved, so G3c is
      about the UNFLAGGED lanes 32..38-ish — verify, don't assume).
  (2) G3b hypotheses to test against the bank (scripts/tSYS2LANES5_census2.py
      is the harness; 34 banks, bank/save symlink shims auto-created):
      (a) directed-vs-undirected duplicates: test (A,B) vs (B,A) ORDERED pairs
          between tail lanes 50..57 and lanes 0..49 (tSYS2LANES-5 tested
          SORTED pairs only — zero dupes; ordered is untested);
      (b) the +0x20 visibility-mask byte: flagged lanes carry {1,15,11,1,6,7,
          11,15} (56.sav) — same value family as unflagged; census across
          banks whether flagged-lane mask values relate to the viewer-race
          mask 0x89324 (writer 0x21aa6 dl=1<<(race|0xff));
      (c) scenario provenance: BOTH lane counts (ds:0x177d3) and star counts
          (ds:0x16145) have ZERO disp32 writers in the image (11 and 21
          absolute sites, all reads) — find the BULK LOAD that fills the lane
          pool ds:0x16147 (search lea 0x16147 + indexed writes, and the loader
          near 0x250f9/0x22304 which walks star records from 0x13bc5); if the
          tail lanes arrive from scenario/map data, identify the file and the
          record that marks them (Ascendancy map files have extra per-star
          lane lists — check extracted/ascend02/galactic.bin structure).
  (3) IF (1)+(2) identify the tail-lane class, name the law with citations and
      decide whether the port needs it (seam L1: port Lane has no flag word;
      the red-lane colour 0x29c81 `mode 0 && bit0 -> RED 0x70+(c>>1)` is NOT
      ported at all today — if the flag is structural, the port must draw
      those lanes red PERMANENTLY, a visible fidelity gap worth a pin).
      If not identified, write the honest negative, keep the row open, stop.
  DO NOT: build a campaign save writer (D40, DECISIONS.md:1163); re-derive
  tSYS2LANES-5 (its sweep + census scripts are the tooling — REUSE them, do
  not re-sweep); fund a capture; chase the grey-row RENDERED appearance (law
  closed, no witness in the 60-save bank).
CONCURRENT-WRITER HAZARD (measured 2026-12-08, still live): a second hermes
session clobbered STATE.md at 14:47:59. Write STATE.md and COMMIT IN THE
SAME BREATH, then verify with
`git show HEAD:docs/STATE.md | grep tSYS2LANES-6` — if gone, re-apply and commit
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
(1) BG2-A/B/C residues (named seams on the nebula ring, no user report): the
    per-scenario ring RNG is unpinnable from two observed tables, the
    per-capture yaw is in no banked save, the saved draw gate [win+0x504a] has
    no port analogue. Only worth a row if a future save bank contains a
    system-view-open state.
CLOSED — DO NOT RE-RUN: tSHIPYARD-4c (hull-grid per-slot icon + ghost — LANDED
block at TOP + docs/re/_wip_tSHIPYARD4c.md F1..F8: four legs one blit, ghost =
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
tSYS2-BG2 / tSYS2-SHIPART / tSYS2-ROWCLICK / tSYS2-PLANETART / tSYS2LANES-4 /
tSYS2LANES-3 / tADJ-AI-ONSET / tABIL-EVENT / tWARN-PUSH5 (see the LANDED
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

LANDED tSHIPYARD-4c 2026-12-10 (D44 item 9's hull-grid PER-SLOT ICON + the
hover GHOST — CLOSED AT MEASUREMENT AND PORTED. Zero capture; recursive-
descent walk of the SHIPDESSCREEN paint 0x4e6f8 cell loop 0x4e7cd..0x4e93b
(scripts/tSHIPYARD2_disasm.py RANGE 0x4e6f0..0x4ebc0; linear objdump desyncs
here) + the t253 witness; docs/re/_wip_tSHIPYARD4c.md F1..F8.
(1) THE CELL LOOP: columns c=0..13 (0x4e7c4 cmp 0xe), n=WIDTH[c]=byte
[0x685c+c] cells, ordinal e=7c+k (0x4e818 imul 7), mask bit
byte[0x764cc+c+4k]>>(e&7) gate (0x4e823/0x4e82e) — the SAME LEFT/WIDTH/MASK
tables tSHIPYARD-3 closed; per-cell anchor advance edi+=0x12 esi+=0x24
(0x4e872/0x4e876) re-confirmed inside the paint.
(2) FOUR LEGS INTO ONE BLIT (fetch 0x1fc34(cache 0x9f10c, slot dx) + blit
0x5caac(struct 0x4850c, lib, record, x=esi, y=edi) at 0x4e913/0x4e923;
0x5caac adds struct x0/y0 (0x5cb44/0x5cb4a) then the record bbox rec+8/c/
10/14 (0x5cb61..0x5cb82); NO translucency/remap arg EXISTS in the call shape
— the GHOST IS THE PLAIN FULL-OPACITY SPRITE, not a blend):
  A GHOST (0x4e841) gate [0x89524]>=0 && ==e && byte[win+0xbb]!=0xff ->
    record [win+0xbb] (selected gizmo, dword [win+0xb8] sar 24 — same field
    tSHIPYARD-3 F9 pinned), lib gizmos.shp slot WORD[0x6fd7c]; REPLACES the
    occupant (A/C are the two branches of cmp 0x4e83c).
  B HOVER-NO-SELECTION (0x4e886) -> record 1 of lib WORD[win+0x18] = the
    window's own SHAPEFILE (writer 0x57cdc: mov ax,[manifest+0x30ea]; mov
    [win+0x18],ax; SHIPDESSCREEN SHAPEFILE = DATA\8SHIPDES.SHP windows.txt
    #52, residency slot 49 tSHIPYARD-1 F7; the loader table [ebx+0x6fd42]
    is IDENTITY slot==index — verified live-RAM save 41.sav: registry names
    slot 28 gizmos.shp / 35 shipicon / 36 listbox / 49 8SHIPDES). 8shipdes
    rec1 bbox (-36,-18)..(37,18) = 74x37 centred = THE HOVER FRAME.
  C OCCUPIED (0x4e8b2): slot=[[win+0xab]+0xab]+7e, gate byte [slot+3] (the
    tSHIPYARD-5 slot byte), >=0x4c asserts 0x27fd then draws anyway; record
    = the gizmo id, lib gizmos.shp — SAME lib+record law as the rail icon
    (tSHIPYARD-4b), count 76 == ids 0..75.
  D EMPTY (0x4e903, byte==0xff): record 0 of [win+0x18] (8shipdes rec0) —
    rec0's FILE header has no bbox quad (shp.md k==0 dims law puts (37,18)
    where 0x5caac reads bbox L/T; loader-synthesised runtime header, NAMED
    SEAM unported); t253 WITNESS: empty cells PURE BLACK (design2_defenses
    hull-0 cells 1/2: 0/289 non-black px in 17x17 patches at the measured
    centres) -> port draws NOTHING.
WITNESS CROSS-CHECK: occupied cell 0 (403,166) ink x 363..437 y 133..206
CONTAINS the predicted gizmo-icon span x 369..437 y 132..181 (gizmos rec1
bbox (-34,-34,34,15) at the centre) — consistent, not pixel-clean (hull
backdrop overlaps the patch); the anchor law rests on tSHIPYARD-3's 55/55
pick-vs-paint cross-check. HONEST NEGATIVE: NO positive witness of the GHOST
exists in the t253 corpus (all fresh-open captures, hover -1; needs the rig,
D41) — the ghost leg is static-law only.
PORT: ui.cpp hull-grid block replaces the grey 5x5 box + "gNN" text stand-ins
with the four measured legs (occupied = gizmoLib rec gid at centre+bbox;
ghost = gizmoLib rec designSelGizmo full opacity; hover-no-selection =
shipdesLib rec 1 frame; empty = nothing); pure-law helper ui/shipdesign.h
hullCellSprite + kHullHoverFrameRec; pins test_hullgrid_spritelaw_tshipyard4c
(3 tests; mutation Ghost->HoverFrame CAUGHT 4 CHECKs), suite 893/0.
docs/OPEN-QUESTIONS.md shipyard row gains the tSHIPYARD-4c note; the row
STAYS OPEN (arg1 roster, readout draw position D41, slot bytes 1..6,
designSlots serialisation, rec0 runtime header, campaign writer).

LANDED tSHIPYARD-6b 2026-12-10 (D44 item 9's five STAT BARS — CLOSED AT
MEASUREMENT AND PORTED. Zero capture; disassembly + save census + the t253
screenshot witness; docs/re/_wip_tSHIPYARD6b.md F1..F3). THE CALLER-LOCALS
THEORY IS REFUTED: the bar blit's clip rect is a STACK rect built at
0x4eaf3..0x4eb1c inside the SHIPDESSCREEN paint 0x4e6f8 itself, whose d1/d2
are the CONSTANT 7 — [ebp+0xe] is that constant (the "caller frame local with
no writer" reading came from mis-attributing the rect copy). THE LOOP
0x4ed04..0x4ed78 byte-exact: bar i=0..4 (stat dword index [ebp+0x5e] over
sums [ebp+0x1e]); frame 7+i advances ONCE PER BAR (0x4ed15); Y=20+14i; X
resets to 40 (0x4ed34) and advances +14 PER CELL (0x4ed6a), 15 cells per bar
(0x4ed75 cmp esi,0xf); per-bar clip x1 = 46+(stat*14)>>2 (0x4ed24/0x4ed3d
imul-14 sar-2). Blit 0x5caac indexes [lib+8*frame+8] (0x5cb4d) — frame IS the
.shp RECORD index (tSHIPYARD-4b idiom); lib slot WORD [0x6fd8a] = gwshare
line 35 = data\shipicon.shp (census 35 in 4141/4141 anchored saves,
scripts/tSHIPYARD6b_statcensus.py anchor method); records 7..11 five 12x12
sprites (bbox 0,0..11,11). => VISIBLE LAW: bar i row y=27+14i, cell j at
x=47+14j SCREEN-ABSOLUTE, cell j visible iff stat >= 4j+1, boundary cell
clips mid-sprite (0x5cba0 partial path), stat 0 paints nothing. WITNESS
(work/screens/t253/design2_defenses_game.png colour-cluster scan): weapons 3
cells x 47..81 y 26..38; shields 1 cell x 47..59 y 40..52; drives cell 0 +
SEVEN clipped px of cell 1 (clip cut at x=67 => stat 6 exactly by the clip
law — a direct witness of the arithmetic); sensors row EMPTY (stat 0); power
3 cells y 82..94. NOTE the t253 right rail is the CHOOSER list, not the
loadout — the witness pins geometry/clip, not the sums. STAT SUMS (save
census exact 5-6 rows/category): Level col +0x52/56/5e/62 over
weapon/shield/drive/scanner cats, POWER col +0x66 (OQ-019's column) over
generators; hull drive base [rec+0x14] = 0 in 70791/70791 ship-table rows
(the heap design record is not in the Memory member; the ship-table mirror at
row+0x14 is the measurable copy); +0x5a NEVER summed. PORTED: ui/shipdesign.h
designStatBarCells + ui.cpp design-screen paint (shipiconLib recs 7..11 at
(47+14j, 27+14i), sums from orb.designSlots via Gizmo cat/level/power); pins
test_statbars_tshipyard6b (2 tests), suite 890/0, full build green. Also
banked: the class table obj1 0x88ac4 = [ctor 0x4d9a8, 0x30d08, msg 0x4dd50,
paint 0x4e6f8, ...] installed at [win+0xa7] (paint slot +0xc; the naive
`ff 0c` byte-scan misses mod=01 `ff 53 0c` sites — scripts/
tSHIPYARD6b_paintcallers.py decodes modrm, 224 real slot-0xc sites). THE
RACE-NAME-PREFIX half of the old queue row stays open (species-roster model
decision, not a measurement).

LANDED tSHIPYARD-4b 2026-12-10 (D44 item 9's module-chooser CHROME — the rail
row art/selection law — CLOSED AT MEASUREMENT AND PORTED. Zero capture; static
walk + the t253 screenshot witness. docs/re/_wip_tSHIPYARD4b.md F0..F4.)
  F0 THE WINDOW CLASS IS FOUND BY A LINEAR TABLE, not a hash: obj1 0x88400
stride 0x18 ctor/msg/paint triples; SHIPDESIGN at 0x88ac4; the TYPE-10 list
class 0x88820 ctor 0x324f4 discriminates on windows.txt TYPE bit2. The GIZLIST
row painter is 0x4d6c4, installed OVER the generic 0x1d8e8 by design init
0x4df8a on the rail handle [win+0xc5]. LINEAR objdump DESYNCS in this family —
use scripts/tSHIPYARD2_disasm.py recursive descent.
  F1 ROW GEOMETRY: pitch 64 (init 0x4df95), first row RECT top = Y0+1 = 87
(paint loop 0x32a48..0x32aa8). The earlier "bands start 89/153/..." reading was
TEXT tops (rowTop+2), not row tops.
  F2 THE ROW ICON RECORD IS THE GIZMO ID ITSELF: 0x4d708 `push edi` into the
shape fetch, library = cache slot [0x6fd7c] = gizmos.shp (slot 28, count 76 ==
gizmo rows, no remap), anchor (struct.x0+0x3f, rowTop+0x2d) PLUS the record's
signed bbox (blitShape takes a TOP-LEFT; add rec.left/top). Witness fit EXACT:
predicted icon ink x 515..583 / rowTop+9..+60 vs measured 516..583 / +9..+60.
  F3 THE NAME IS CENTRED ON THE ANCHOR COLUMN x=549, pen 0xf3 (NOT 0xff — the
0x2fb8f straddle leg overwrites the pushed byte), NO background fill (flags 8
fails `and al,0x80` at 0x2fb52). The left-aligned-at-anchor reading from the
WIP draft is REFUTED by the witness: six DEFENSES-tab names, ink widths
41/83/75/53/90/43 px, centres 549.0/549.0/549.0/549.0/549.5/549.0; predicted
lefts 529/508/512/523/504/528 vs measured 529/508/512/523/505/528. The 0x2fb38
alignment branch reads HIGH halves of words written at 0x2fce4/0x2fcef, so it
is NOT statically decidable — the witness IS the measurement there.
  F4 THE 0x96 ROW BAR IS A LIST-CURSOR PAINT, NOT A SELECTION PAINT: the paint
loop hands the row painter ecx = (row != [win+0x8cf]) - 1 (0x32a81..0x32a97)
and 0x4d6cc `test ecx,ecx/je` skips the 0x5e940(0x96) fill unless ecx==0. The
cursor [win+0x8cf] is DISTINCT from the selected gizmo [win+0xbb]: it inits
0xffff (0x325d5/0x326fd/0x33135), is CLEARED to 0xffff by every rail refill
(0x4dcb4 -> 0x32fdc tail 0x33027), and has exactly ONE writer of a real index
in the whole image — the list click 0x3326a. That is WHY all twenty t253
screens show zero 0x96 px in the rail (all fresh-open; the corpus's only 0x96
region is the map RACES window 474,286-632,316 in baseline_game.png). HONEST
NEGATIVE: no POSITIVE witness of the bar exists (needs a post-click capture;
rig down pending D41) — the bar is ported from the static law only.
  PORT: ui.cpp rail paint = 0x96 bar only while designRailCursor (new field,
the [win+0x8cf] analogue: -1 at open, set by row click, cleared by every tab
switch) marks the row; icon blit (gizmos.shp rec = gizmo id at anchor+bbox)
THEN centred white-0xf3 name at rowTop+2; row hit-rect top moved 89 -> 87.
Pure geometry in shipdesign.h gizRowGeom(). Pins
test_shipdesignrail_tshipyard4b 3/3, suite 888 tests 0 failed, mutations
rowTop 87->89 and left-align both CAUGHT (9 and 7 failures). CHANGELOG 2026-12-10.
  NAMED RESIDUES (stay open): hull-grid PER-SLOT icon + ghost sprite law
(same fetch idiom 0x4e84e — start there), the bar's positive witness, arg1's
race-name roster, the campaign writer (D40).

LANDED tSHIPYARD-6 2026-12-09 (D44 "SHIP BUILDER SCREEN" SERIES ITERATION 6:
THE DESIGN SCREEN'S COST/STAT READOUT — the last unread half of the paint block
tSHIPYARD-5 landed. The COST and the BUILD-TIME are CLOSED AT MEASUREMENT and
PORTED with pins; the five STAT BARS are measured but NOT ported (named below);
the bar X-origin is NAMED as a caller-locals seam. Zero capture.
docs/re/_wip_tSHIPYARD6.md F1..F6.)
  F1 THE STATIC STRING POOL IS extracted/ascend00/static.txt, CONFIRMING
aicode.md 2h by measurement instead of by getter-address inference.
scripts/tSHIPYARD6_pool.py replays the loader 0x218b4 (opened via resource
0xa1f) and reproduces 190/190 of the save-bank's 0x10ba8 POINTER DELTAS
(ptr[i+1]-ptr[i] == len(entry_i)+1), 116/116 of static.txt's own "// N" index
comments, and count [0x12e0c]==191 exact. THE LOADER QUIRK THAT MATTERS: a
record is QUOTED and MAY SPAN MULTIPLE FILE LINES (0x340e8 hands back one line
and the loader keeps scanning to the closing quote), so a line-per-record parse
disagrees on exactly the 4 multi-line strings — that was my parser's bug, not a
pool mismatch. tSHIPYARD-5's "the readout's index space is not the one the
0x21a20 table resolves" was WRONG: pool[0x1c]/[0x1d]/[0x87] are ordinary
entries and DO compose.
  F2 COST IS FULLY MEASURED (query 0x4a41c): cost = hull cost + SUM of the
gizmo Industry column. Hull table {70,170,240,410} by class, ONE distinct value
in all 4141 saves (scripts/tSHIPYARD6_cost.py); the gizmo term is row +0x46,
which equals the Industry column of extracted/ascend00/gizmos.txt in 76/76 rows.
The slot loop's bound 0x4a3ec `i < [rec+0x15a]` is EXCLUSIVE, so the phantom
slot at index == cap contributes nothing.
  F3 BUILD-TIME IS 0x47010(cost, IND, acc) — and the port ALREADY implemented
it verbatim as statusDays, so the readout's day count was a WIRING gap, not a
missing law. SUFFIX pool[0x87] " (%d Day%s)" pluralised by pool[0x1c] "" /
pool[0x1d] "s" (cmp days,1 at 0x4ebb6). CORRECTION TO tSHIPYARD-5 F3/F5:
0x4ebaf `cmp eax,0xffff / je 0x4ebe5` jumps to the NAME sprintf, so the 0xffff
sentinel suppresses ONLY the suffix — the name line always paints.
  F4 THE FIVE STAT BARS ARE SUMS, WRITTEN BY THE DESIGN RECALC 0x49acc: design
record dwords +0/+4/+0x10/+0x20/+0x18 <- sums over the design's gizmos of gizmo
row fields +0x52/+0x56/+0x5e/+0x62/+0x66 (gizmo base 0x7650c, stride 0x6a,
OBJ1 0x82bb0). The paint block only READS the five dwords. NOT PORTED: the bar
X-origin is unresolved (F6), so drawing them now would guess their position.
  F5 THE READOUT'S FIRST %s IS THE PLAYER'S RACE NAME, indexed by the PLAYER'S
OWN DIPLOMACY-ROW byte byte[0x12e17 + 0x1ee*r] into the 20-name DAT 0x74590 —
tSHIPYARD-5's "that 494-per-race table is not a race permutation (values
255/254/205)" was reading the WRONG TABLE. scripts/tSHIPYARD6_readout.py: 4141
saves, 79 distinct (race,index) rows, ZERO indices outside 0..19. NOT PORTED:
Campaign carries no species roster (campaign.cpp:2809), so the port has nothing
to index; the readout draws name+suffix without the race prefix.
  F6 THE BAR X-ORIGIN IS A CALLER LOCAL, NOT A DAT SCRATCH — CORRECTS
tSHIPYARD-5 F5, which conflated two things. In repaint 0x4e6f8 the ONLY
reference to [ebp+0xe] is 0x4ed24 `mov eax,[ebp+0xe]; add eax,0x27`; the frame
base is `mov ebp,esp` + `sub esp,0xf4` + `sub ebp,0x82` (0x4e6fd/0x4e705), so
[ebp+0xe] is the CALLER'S LOCALS and no save could ever have carried it. The
DAT 0x6978 block tSHIPYARD-5 blamed is a different thing: 0x4eb46 `mov esi,
0x6978; mov ecx,0xc; rep movsd` copies 50 bytes of TEXT-STYLE state to
[ebp-0x3e], feeding the 0x2fb38 text drawer via 0x4ec51, and reads all-zero in
saves because it is runtime state. SEAM TO WALK NEXT: repaint 0x4e6f8's CALLERS.
  PORTED: kHullBuildCost/designBuildCost/designBuildSuffix in
rewrite/src/ui/shipdesign.h, wired at the tSHIPYARD-5 seam in
rewrite/src/ui/ui.cpp (the design line now reads `"Name" (N Days)`); CHANGELOG
entry added. Pins rewrite/tests/test_designdays_tshipyard6.cpp, 4 tests;
scripts/tSHIPYARD6_mutation.py MUTATION-CAUGHT 4/4 (corrupt a hull cost, force
the plural, drop the module sum, make the 0xffff sentinel emit text — each
fails the suite). Suite 885/0.
  MUTATION-CHECK PITFALL WORTH KEEPING: my first mutation script reported a
FALSE "SURVIVED" because the pattern "240, 410}" also occurs in the COMMENT
above the table, so replace(...,1) edited prose and changed no behaviour. Pin
mutation patterns must be the FULL declaration and must assert exactly one hit
(baked into scripts/tSHIPYARD6_mutation.py's docstring).
  NOVELTY LEDGER (so the next session does not re-tread): the pool GETTER law
and 0x4a41c's STRUCTURE were already documented (aicode.md 2h, ships.md 18).
NEW here: the pointer-delta + comment confirmation of the pool identity, the
hull cost TABLE, the gizmo-Industry equivalence at 76/76, recalc 0x49acc as the
writer of the five stat dwords, the race-name index resolution, and the F3/F6
corrections to tSHIPYARD-5.

LANDED tSHIPYARD-5 2026-12-09 (D44 "SHIP BUILDER SCREEN" SERIES ITERATION 5:
THE DESIGN RECORD — what the vendor PERSISTS per slot, what the design NAME
is, and what the HULL-tab readout actually draws. CLOSED AT MEASUREMENT for the
measurable half, PORTED, and the unmeasurable half NAMED as seams. Zero
capture; recursive-descent disassembly + a 4141-save / 70,810-owned-row
runtime witness + a 702,104-slot field census. docs/re/_wip_tSHIPYARD5.md
F1..F6; scripts/tSHIPYARD5_slots.py, _slotfields.py, _hullname.py, _readout.py,
_disasm_range.py.)

PROVED F1 (STRIDE, CORRECTED SAME DAY BY F7). The ring slot stride is 7, NOT 9:
the filled invariant holds at 7*idx on 70,810/70,810 owned rows across 4141
banked saves IN ITS CAP-INCLUSIVE FORM ONLY, and the writers compute 7*idx by
`lea edx,[ebx*8]; sub edx,ebx` (0x496a3/0x496c3/0x496e7). 0xab + 7*25 == 0x15a,
exactly the cap field — the ring is boxed in by construction. F1's original
wording ("holds on 70,810/70,810") did not say WHICH form; the strict
0..cap-1 form FAILS on 230 rows and F7 below is that finding.
PROVED F2 (THE SLOT'S OTHER SIX BYTES). Exactly ONE reader of the stride bytes
+1..+6 exists in the whole 16-function design-record walk: the upkeep pass
FUN_0004a658 0x4a6b6..0x4a727 walks the ring (`add ebx,7` 0x4a6cf) and gates
each occupied slot's power draw on `cmp dword [ebx+3], -1` (0x4a6f9, jne to the
next slot). So +3..+6 is a CHARGE dword and a live READER INPUT; the u16 at
+1..+2 has ZERO readers and is per-gizmo constant for 27 of 30 gizmo ids
({0:580281, 1:109208, 2:543, 3:12072}) — left UNMODELLED per the cited-only
patch law. The corpus proves the charge is state, not padding: 10,922 of
702,104 occupied slots hold -1 and it is gizmo-SELECTIVE (cidx 0x0c 66.4%,
0x0f 6.2%, 0x09 0.4%, every other id 0.0%).
PROVED F3 (THE DESIGN NAME). [design+0x34] is a 20-byte stride-2 name field
that DEFAULTS TO THE HULL-CLASS NAME: DAT 0x78484 + hull*0x14 = {Small, Medium,
Large, Enormous}, ONE distinct value in 4141/4141 saves (the static image at
0x78484 is CODE — 0x49370..0x493a8 builds it at scenario load from pool indices
0x83..0x86 through 0x21a20, so only the save witness counts, t43 stale-DAT law).
40,608 live rows carry the class name verbatim while a 2,696-row bank carries
player names (Adirondack, Excelsior B, Erebor, Escutcheon, Ipshitz). Redesign
0x49838..0x49867 re-copies the class name UNCONDITIONALLY — past the
player-name gate that build/init 0x49534 honours (byte3[rec+0x31] && owner ==
DAT_0007458e) — so CHANGING THE HULL RENAMES THE DESIGN even over a player
name; a REFUSED redesign (0x497da new_cap < filled) returns before the copy and
keeps the old name.
PROVED F4 (THE READOUT). Design-screen repaint 0x4ebe5..0x4ec30 sprintfs
pool[0x281e] == `%s "%s"%s` (raw pool-offset immediate push 0x281e at 0x4ec25,
payload 0x853ce — the OQ-011 immediate=payload-file-offset law holds for string
immediates) and draws it via 0x2fb38. arg2 = `[[win+0xab]+0x34]` = the record
being edited, NOT the static working copy (0x4eb62 `cmp ebx,0x784d4; je
0x4ebe5` skips the whole block for it). Gates: skipped when the 0x4a41c cost
query returns -1 (0x4ebaf) or the dirty stamp [win+0x22f] != -1 (0x4eb74). NOT
tab-gated — it draws for every tab.
NAMED SEAMS (measured to the point of knowing what is unknown; NOT ported, NOT
guessed). arg1: DAT 0x74590 stride 20 = the 20 race names (Minions..Chamachies)
indexed 20*dl where dl = byte[0x12e17 + 494*race] (0x4ebf7..0x4ec1f, 247r then
*2) — but the 494-per-race table is NOT a race permutation (first 20 entries
[19,2,11,0,9,255,255,0,0,38,255,254,0,0,37,1,205,0,0,0]), so the index's
meaning is unresolved. arg3: the pool entries that table resolves for the
candidate indices ('s you the title of %s' at 0x1c/0x1d, 'y%s)' at 0x87) DO NOT
COMPOSE into English, so the readout's index space is not that table's; the
0x10ba8 table's body overlaps its own lowest entries (0x252c30+191*4 = 0x252f2c
vs entry[0] = 0x252ec8, count [0x12e0c] = 191) which is why naive indexing
reads mid-string. The DRAW POSITION: the style structs are built on the stack
(0x4ec51..0x4ec75) and the stat rows anchor off [ebp+0xe], a runtime scratch
that reads ALL-ZERO in every banked save (block @0x6978) — position needs a
static walk of the writer or live RAM, not a save census. The port draws the
name at the panel's top-left and says so in the code comment.
PORTED. (a) ShipInTransit::designName, defaulting to the hull-class name for
hullClass, re-stamped by setOrbiterHullClass on ACCEPTED changes only (0x49838
law) — a refused redesign keeps its name; the design screen now draws
"<designName>" above the grid (the readout's measured second %s). (b)
ShipSave::Record::ringCharge, parsed from +0xab+7i+3 and WRITTEN by
serializeRecord, so a parse->mutate->write cycle can no longer silently drop a
dword the vendor's own upkeep pass consumes; the pre-existing
write-back-into-existing-member idempotence pin
(shipsave_writeback_idempotent_t366, real saved bytes) still passes, which is
the independent proof the write is byte-correct. kHullClassName{kHullClassCount}
now lives in the game layer next to the struct it names.
pins rewrite/tests/test_shipname_tshipyard5.cpp (4 tests, 22 CHECKs: the name
table is the measured DAT, redesign renames / refusal keeps the name, the charge
dword round-trips and stride 7 is respected at slot 24 == 0x15a, and the
phantom slot survives a serialize->parse cycle). SUITE
881 tests 0 FAILED (was 877/0; +4). t366's patch-law test was UPDATED, not
weakened: it asserted +3..+6 stay patterned, which was only true while the
field was unmodelled — it now asserts the charge is written AND +1..+2 still
isn't. MUTATION-CAUGHT 1/1: clipping serializeRecord's ring loop to `i <
rec.invCap` (the natural cap-as-count misreading) fails 4 assertions across the
two round-trip pins; restored and re-run green.
PROVED F7 (SAME-DAY CORRECTION TO F1, from the census output I had not read
when F1 was written): CAP IS AN INCLUSIVE MAX INDEX, NOT A COUNT.
scripts/tSHIPYARD5b_phantomslot.py (RC=0, same locator + ownership filter as
tSHIPYARD5_slots.py, 70,810 owned rows / 4141 saves) measures the invariant in
BOTH forms: `filled == count(occupied over 0..cap-1)` FAILS on 230 rows while
`... over 0..cap INCLUSIVE` holds 70,810/70,810. All 230 are cap=10, filled=11,
hull class 1 (Medium), gizmo 43 (0x2b) at slot index == cap with charge 0, and
NOTHING is occupied beyond index cap in ANY row of the corpus (past-cap census
empty). They cluster in 6 banks (t261-drive 100, t288-probe-rel-a0 65,
tTITLE-w-061828 55, t260-loadstate 5, t288-probe-dbg-a0 5); 214 banks have
zero. The 5 affected rows in t261-drive/save/41.sav (rows 2/4/11/12/15) all
carry the DEFAULT name "Medium" and an IDENTICAL slot pattern
(29,29,17,43,6,71,71,73,36,73,43 at indices 0..10). So the vendor's own saves
carry ships with cap+1 modules: cap is the max legal INDEX, which is exactly
what the PLACE writer admits (0x4969b is a SIGNED `jg` on `cell >
[design+0x15a]`, tSHIPYARD-3 F2) — the phantom slot is LIVE STATE, not a
theoretical off-by-one. WHO WRITES IT IS UNMEASURED (named seam): the grid pick
cannot, since its ordinal counts DRAWN cells and the Medium mask popcount is
10, so a click yields 0..9 only; the AI's designer is the obvious candidate and
was NOT measured. PORT CONSEQUENCE CHECKED, no bug: placeDesignGizmo already
refuses `cell > kCap[hullClass]` (campaign.h:774, 0x4969b verbatim) so it
admits cell==cap like the vendor, and serializeRecord's ring loop runs the FULL
25 slots (comment added at shipsave.cpp:241 — clipping it to cap would silently
drop the phantom slot; that is exactly the caught mutation). The vendor's own
overflow this law implies (a cap-25 hull placing at index 25 would write
0xab+175 == 0x15a, over the cap dword) is unreachable from the UI (max ordinal
24) and produced by NO observed save; the port guards it with the array bound
and does NOT reproduce it.
NOT DONE, honestly: the player-facing SAVE/LOAD of designSlots is still absent.
Measured cause: the port has NO campaign-state writer at all (the only ofstream
in rewrite/src is formats/cob.cpp; ui.cpp:1191 prints the t382 seam notice; the
Observer is read-only by contract), and D40 (docs/DECISIONS.md:1163) routes
exactly that decision to the USER with no answer on file. Building it would
override a standing ask, so OQ-019 STAYS OPEN on strict-close.

LANDED tSHIPYARD-3 2026-12-09 (D44 "SHIP BUILDER SCREEN" SERIES ITERATION 3:
THE HULL GRID — PLACE MODULES ON THE SHIP. CLOSED AT MEASUREMENT AND PORTED,
including the axis-assignment correction and the open-on-ENERGY refutation.
Zero capture; recursive-descent disassembly + a 4141-save runtime witness + a
55/55 pick-vs-paint cross-check. docs/re/_wip_tSHIPYARD3.md F1..F11.)
MEASURED (all addresses in work/ascend_restored.bin via
scripts/tSHIPYARD2_disasm.py): THE LATTICE — pick 0x4d748 (msg 8 hover, arm
0x4deb8) and paint 0x4e6f8 are EXACT INVERSES: 14 rows (0x4d7e2 cmp 0xe),
LEFT {0,0,1,2,3,4,5,5,4,3,2,1,2,3} / WIDTH {2,3,3,3,3,3,3,4,5,5,5,5,3,1} at
obj1 intra 0x684c/0x685c (file 0x893fc/0x8940c; identical in RAM in
4141/4141 saves — scripts/tSHIPYARD3_grid.py), silhouette MASK[class+4*row]
at obj1 BSS intra 0x764cc (ONE distinct 56-byte value across the whole save
corpus; popcounts {5,10,15,25} == the ships.md S18 cap law INDEPENDENTLY —
the silhouette itself IS the capacity). Cell centre = paint origin =
0x193+36*(L+c-row) X, 0xa6+18*(L+c+row) Y (F6/F7; the AXIS ASSIGNMENT was the
one trap — settled by the msg-4 rect clip 0x4e3c6 bounding the click against
the manifest x0/x1 7/476 x 114/472: all 55 cells land inside under THIS
pairing (X 43..439, Y 166..454), the swapped pairing puts cells at Y 130
OUTSIDE the window). Cell INDEX = row-major ordinal among VALID cells (pick
popcount seed -1 0x4d83a..0x4d8bf == the paint's slot counter 0x4e934,
55/55 — scripts/tSHIPYARD3_picklaw.py). THE WRITERS: place 0x49698 slot =
design+0xab+7*idx (STRIDE 7, `lea edx,[ebx*8]; sub edx,ebx` — not 9), refuse
iff idx > cap (0x4969b jg — idx==cap ADMITTED, the S18 phantom slot), refuse
same-id-same-slot (0x496b4; duplicates ACROSS slots legal — live saves carry
1d 1d / 47 47), filled[+0x15e]++ only empty->occupied (0x496b8); remove
0x496e4 inverse; REDESIGN 0x497a8 refuse iff new_cap < filled (0x497da jl —
EQUAL ADMITS) else order-preserving COMPACTION of occupied slots to
0..filled-1 (0x497ec sweep, remove-then-place pairs keep filled invariant),
then 0x49534 re-init + hull-name re-copy DAT 0x78484+hull*20. THE GATES: the
rail (0x4dcb4 from category selector 0x4e5e4) lists category rows gated by
resReq==0xff OR owned restree row (OQ-013 byte+3 owner bit) — availability is
enforced at the RAIL ONLY, placement has NO research gate. THE CLICK FLOW:
msg 8 hover CACHES the pick in ds:0x6974; msg 4 (0x4e3bb) place and msg 5
(0x4e485) remove READ THE CACHE, they do NOT re-pick; the selected gizmo is
byte 3 of [win+0xb8] ([win+0xbb]) written by the rail's msg-0x1c01 arm 0x4ddaf
via accessor 0x32f34 ([gizlist+idx*8+0xcb]). OPEN STATE 0x4dfb8: the window
opens on CATEGORY 4 = ENERGY tab (msg 55) when nothing is selected, and
0x4e5e4 then auto-selects the rail's FIRST row when non-empty — REFUTES the
tPLN2-5 "default WEAPONS 51, opened-tab unrecovered" named seam.
PORTED: shipdesign.{h,cpp} kHullGridLeft/Width/Mask + hullGridPick (the two
signed idiv pairs verbatim) + hullGridCellCentre + shipDesignRailRows (the
0x4dcb4 gate over the t264 category list); campaign.h ShipInTransit
designSlots[25]+designFilled + placeDesignGizmo/removeDesignGizmo verbatim +
setOrbiterHullClass NOW RUNS THE 0x497a8 SWEEP (refuse + compaction; the
hull-cycle call passes the REAL filled count, replacing tSHIPYARD-2's
filled=0 placeholder); ui.cpp opens the screen on ENERGY, rail click selects
([win+0xbb] analogue), MOUSEMOTION caches the pick (ds:0x6974 analogue),
left-click PLACE / right-click REMOVE read the cache like the vendor's arms,
the paint draws every silhouette cell at its measured centre + occupied-slot
gizmo ids + hover/selection boxes. pins
rewrite/tests/test_hullgrid_tshipyard3.cpp (5 tests: 55/55 pick inverse +
off-grid rejects + place laws incl. phantom-slot admit + redesign refuse/
compaction + rail gate), suite 877/0 (test_tpln25_wiring_t5 pin updated: the
rail draws via shipDesignRailRows, a superset of shipDesignGizmoRows).
SEAMS KEPT HONEST (OQ-019 residue, NOT closed): slot stride bytes 1..6
(per-slot stats) unmodelled; designSlots NOT serialised (save/load of the
design model — the NEXT ACTION's subject); the per-slot gizmo ICON art record
and the ghost-paint sprite law unmapped (text/box stand-ins ported); the
HULL-tile class READOUT unmeasured.

LANDED tSHIPYARD-2 2026-12-09 (D44 "SHIP BUILDER SCREEN" SERIES ITERATION 2:
THE HULL SELECTOR — CLOSED AT MEASUREMENT AND PORTED, with a REFUTATION of
tSHIPYARD-1 F10 and a LATENT VENDOR DEFECT found by simulation. Zero capture;
recursive-descent disassembly of work/ascend_restored.bin + a 640-state
instruction-exact simulation + a 4141-save runtime witness.)

REFUTATION FIRST (binding, corrects tSHIPYARD-1 F10/F11): window class 0x885fc
(handler 0x26b34) is COSMOSWnd, NOT the ship-design screen. Proof: its error
path 0x27d7f raises 0x2a428 with pool string 0xef0 = file 0x83aa0
"..\coswnd.cpp" (VERIFIED bytes) and its msg map is COSMOSWnd's windows.txt
children EXACTLY (ROTLEFT 50 / ROTRIGHT 51 / ROTUP 52 / ROTDOWN 53 / ZOOMIN 54
/ ZOOMOUT 55 / CENTERHOLO 56 / TOGLANES 57 / TOGSHIPS 58). So the [win+0xc0]
mutually-exclusive bit-PAIR toggle tSHIPYARD-1 measured is COSMOS ROTATE/ZOOM
VELOCITY state (msg 0x3c 0x27a18 converts the pairs to floats -> 0x283e4 rotate
vector [win+0x172] and 0x28428 zoom float [win+0x57a]; CENTERHOLO 56 -> 0x26a9c
resets it to 34.0f), NOT a design-mode field, and the [win+0x39]==-1 gate is
COSMOS's "cannot now" guard, not a HULL gate. tSHIPYARD-1's inference ("the only
u32 pointing into [0x26b00,0x27e80)") was true but not exclusive. DO NOT
re-derive the ship-design handler from 0x26b34.

METHOD (F0, the reason this took two sittings): LINEAR objdump DESYNCS in this
code family. A linear decode of the msg-50 chain produced a wrong control flow
(a `jbe 0x27b02` read as a fallthrough) and that wrong read is what produced
the F10 class misattribution. Use scripts/tSHIPYARD2_disasm.py (recursive
descent from a seed address, RANGE= env to bound it); Capstone is NOT installed
in /home/hrethric/tools/revenv. Any claim sourced from work/r331_disasm.txt in
this region must be re-verified recursively.

THE SHIP-DESIGN WINDOW (F6): class table 0x88ac4 (source "..\shipwin.cpp",
pool 0x27b2 -> file 0x85362 VERIFIED), message handler slot2 = 0x4dd50, ctor
installer 0x4d8e4 `mov [edx+0xa7],0x5f14` / 0x4d956 `mov [esi+0xa7],0x88ac4`,
sole ctor caller 0x59585 inside the winmgr.cpp manifest-create loop. Slots:
0x4d9a8 / 0x30d08 / 0x4dd50 / 0x4e6f8. FIELDS: +0xab design-object pointer
(init-if-null to the STATIC object ds:0x784d4 at 0x4df1e — so [win+0xab] is
NOT a per-window allocation, correcting the tSHIPYARD-1 F-reading of it as a
heap handle), +0xbb selected gizmo index (ctor 0xff), +0xbc selected gizmo
CATEGORY 0..5, +0xbd dirty stamp (ctor -1, set -1 by a SUCCESSFUL hull cycle),
+c1 ctor -1 set -1 on hull change, +0xc5 the GIZLIST window pointer (0x56d1c
lookup of pool 0x27aa = "GIZLIST" VERIFIED file 0x8535a; missing -> error
0x2a428 code 0x153 "..\shipwin.cpp"), +0x233 the HULL-cycle guard (0x4de21
==-1 -> HULL is a no-op). MSG MAP 0x4dd66..0x4e574 matches windows.txt's
SHIPDESSCREEN children EXACTLY: 50 HULL -> 0x4de1a (the cycle); 51 WEAPONS ->
0x4de52 / 52 DEFENSES -> 0x4de64 / 53 SENSORS -> 0x4e560 / 54 ENGINES ->
0x4de79 / 55 ENERGY -> 0x4de8e / 57 SPECIAL -> 0x4dea3, all six calling the
CATEGORY SELECTOR 0x4e5e4 with edx = the category; msg 56 has no button
(default 0x4e5b9, matching tSHIPYARD-1 F2's live finding); low msgs 0x1 ->
0x4df15 init, 0x2/0x3 -> 0x4e019, 0x4 -> 0x4e3bb, 0x5 -> 0x4e485, 0x6 ->
0x4e34b, 0x7 -> 0x4e2f1 (repaint-all gate [ebp+0x39]&[0x35]&[0x3d]==-1), 0x8 ->
0x4deb8. THE CATEGORY SELECTOR 0x4e5e4: reject dl<0 or dl>=6; no-op if dl ==
[win+0xbc]; else [win+0xbc]=dl, call 0x4dcb4, [win+0xbb]=0xff, then if WORD
[[win+0xc5]+0x8c7] != 0 copy [win+0xbb] = 0x32f34([win+0xc5],0), repaint via
class slot [+0xc]. Categories == gizmos.txt's Cat enum Weapon0 Shield1 Drive2
Scanner3 Generator4 Special5 EXACTLY. THIS CLOSES tSHIPYARD-4's named seam
"[win+0xc0] pair -> gizmo-list mapping": THERE IS NO PAIR — the category is a
byte [win+0xbc] written directly by the button arm — and it explains t264's
live observation "pressing HULL left the GIZLIST unchanged": HULL is not a
category tab at all, 0x4e5e4 is never called from the msg-50 arm.

THE HULL CYCLE 0x4e63c (F6, THE ITERATION'S ANSWER TO "NO hull-type selection
at all"): ebx = hull class = byte 3 of [design+0xa7]; walk 0->1->2->3->0
(0x4e66d inc / 0x4e66e cmp ebx,4 / 0x4e673 xor); SKIP class 2 unless bit
(race ds:0x7458e) is set in ds:0x74d1c>>24 (0x4e675) and class 3 unless set in
ds:0x750a0>>24 (0x4e694); CLASS 1 IS NEVER GATED (only ebx==2 and ebx==3 are
tested). Candidate == current -> 0x4e6c6 esi=-1, ebp=0 -> STOP WITHOUT
CHANGING. Else call redesign 0x497a8, which REFUSES (eax=0, 0x497da) when
cap[new] < filled ([design+0x15e]) and a refusal `jmp 0x4e665` KEEPS CYCLING;
success sets esi=ebp=-1 and [win+0xbd]=-1 and returns -1. THE TWO GATE DATUMS
ARE RESEARCH ROWS: 0x74d1c-0x7478b = 0x591 = 75*19 and 0x750a0-0x7478b = 0x915
= 75*31 under the OQ-013 RESTREE live-table law (row base 0x7478b + 0x4b*k,
ownership mask at byte +3), i.e. LARGE needs row 19 'Advanced^Exploration' and
ENORMOUS needs row 31 'Large^Scale^Construction' — the SAME three datums the
build-side gate 0x4047d uses (tSYSSCR-23 W3), so the UI cycle and the AI build
gate share one research gate. Cap table u16@0x6842+2*hull = {5,10,15,25}
(ships.md S18, 1234/1234 against runtime), hull domain 0..3 with the hull-name
table DAT_00078484 + hull*0x14 = Small/Medium/Large/Enormous (tSYSSCR-9k).

RUNTIME WITNESS (F7, scripts/tSHIPYARD2_hullgate.py RC=0 +
tSHIPYARD2_hullgate2.py RC=0): across 4141 saves the owned-row hull histogram
is {1:64912, 2:46, 3:5852} with ZERO values outside 0..3; across 397 saves /
2809 PLAYER-owned rows the gate bits are (0,0) -> {1:4} and (1,1) ->
{1:2259, 2:4, 3:542} with ZERO gate violations (no player ever owns a hull
whose gate bit is clear). HONEST RESIDUE: no save in the corpus has a
half-unlocked gate ((1,0) or (0,1)), so the two gates are corroborated as a
PAIR, not independently.

LATENT VENDOR DEFECT (F8, scripts/tSHIPYARD2_hulllaw.py RC=0 — an
instruction-by-instruction simulation of 0x4e63c..0x4e6f5 over all 4*2*2*40 =
640 input states): the loop's ONLY exits are the same-class stop and a redesign
SUCCESS. Gate-skips and capacity refusals set NO stop flag, they just `jmp
0x4e665`. So when the design's CURRENT class is itself gated off AND no
admissible class can hold its gizmo count, NEITHER exit is reachable and the
loop spins forever: 96 of 640 states hang, and the predicate (current gated
off) AND (filled > max cap over admissible classes) matches all 640 states with
ZERO mismatches. All 96 violate invariants the game itself maintains (a design
never exceeds its own hull's cap; an owner's hull gate is always set — F7),
which is why the spin is unreachable in play. It is the hole left by adding
research gates to a cycle written before the gates existed.

PORT (F10): rewrite/src/ui/shipdesign.{h,cpp} `hullCycleNext(current,
largeUnlocked, enormousUnlocked, filled=0)` + constants kHullClassCount /
kHullCapTable / kHullGateRowLarge=19 / kHullGateRowEnormous=31; the scan is
bounded to ONE turn of the domain (a PORT decision, documented in the .cpp as
such, agreeing with the vendor loop on all 152 legal states with 0 mismatches —
it returns `current` where the vendor would spin). ui.cpp msg-50 arm: the HULL
press now runs the CYCLE (reading the player's research rows 19/31 via
techRowOwnedFor) and mutates the bound star's orbiter hullClass through the new
narrow Campaign::setOrbiterHullClass, instead of selecting a blank category
tab. CHANGELOG line added (player terms). Pins
rewrite/tests/test_hullcycle_tshipyard2.cpp (7 tests; EVERY expectation was
generated from the F8 simulation, not hand-written — the hand-written first
draft was wrong on 4 cases and the simulation caught it): plain walk, the two
gates + class-1-never-gated, the same-class no-op, the capacity-refuse
keeps-cycling table, the port's bound-vs-vendor-spin, the gate datum arithmetic
(0x74d1c-0x7478b == 75*19, 0x750a0-0x7478b == 75*31) plus the restree.txt names,
and the ui.cpp wiring order. SUITE 872 tests / 0 failed / 0 skipped.
NEW TEST-SIDE FACT (F9): restree.txt row k is FILE LINE 3+k (line 1 = the count
"66", line 2 blank; row 19 = line 22, row 31 = line 34) — an off-by-two that
bit the pin test on its first run.
NOT PORTED, named seams (tSHIPYARD-5): the redesign's RECORD-side effects (re-
init at the new class, the hull-name re-copy, the [win+0xbd]/[win+0xc1] dirty
stamps and their consumers) and any HULL-tile class READOUT — no measurement of
the tile's text/paint exists, so nothing was invented. OQ-019 STAYS OPEN
(strict-close): the gizmo inventory [design+0x15e] the capacity refuse reads is
still unmodelled, so the port passes filled=0 and the refuse edge cannot fire
in the port yet. Files: docs/re/_wip_tSHIPYARD2.md F0..F10; scripts
tSHIPYARD2_disasm.py (recursive descent), tSHIPYARD2_hullgate.py,
tSHIPYARD2_hullgate2.py, tSHIPYARD2_hulllaw.py; OQ-019 row annotated.

LANDED tSHIPYARD-1 2026-12-09 (D44 "SHIP BUILDER SCREEN" SERIES ITERATION 1:
THE WINDOW-CLASS + SHAPE-FAMILY CENSUS — CENSUS ONLY, NO PORT, NOTHING CLOSED.
Every prior user-reported D44 defect is closed+ported; this is the only one
left and the largest, so it opened with a census, not a patch. Deliverable
docs/re/_wip_tSHIPYARD1.md F1..F12 + scripts/tSHIPYARD1_windows.py /
_SHAPES.py / _entryscan.py. SITTING CHECK FIRST: live-timeline tail 40 MB =
1687 obs rows ALL turn 1086, ZERO USER: lines = the rig re-banking, not new
play; r1_t85g_sitting.py correctly NOT run, the assignment stood.
  F1 WINDOW TREE (windows.txt, complete): SHIPDESSCREEN TYPE 8 rect
7,114..476,472 STATE "1 8" SENDMESSAGE 1(1,1) HELPINDEX shipdes, EXACTLY 8
children and ZERO grandchildren (measured: no record parents a child) — the
GIZLIST rail TYPE 10 rect 485,86..632,471 SHAPEFRAME 7, plus the 7-button 2x4
pad MINUS one cell (x in {485,524,563,602} pitch 39, HULL 69 wide = 2 cells;
y in {7,46}): WEAPONS 51/HULL 50/DEFENSES 52/ENGINES 54/SENSORS 53/ENERGY
55/SPECIAL 57, SHAPEFRAME 2..8, HELPINDEX weapon/hull/defense/engine/scanner/
energy/special. Everything else on screen (hull grid, gizmo rows, cost readout)
is CODE-drawn, not manifest. Frame record TYPE 100 STATENUMBER 8 =
DATA\8SHIPDES.SHP. help.txt:807 `help shipdes` transcribed; `help hull`
confirms HULL is a hull-SIZE selector.
  F10 THE BUTTON HANDLER (the census' paydirt, static): the window class is at
class-table FILE 0x885fc (installer imm 0x5a4c `mov [eax+0xa7],0x5a4c` @0x2683f
— the table is the ONLY data u32 in the whole image pointing into
[0x26b00,0x27e80), found by a whole-image u32 scan) and its slot2 MESSAGE
HANDLER IS 0x26b34. Dispatch is on msg id in dx; the msg-50..55 arms TOGGLE
THREE MUTUALLY-EXCLUSIVE BIT PAIRS in design-mode BYTE [win+0xc0]: {bit0,bit1}
msgs 50 HULL / 51 WEAPONS, {bit2,bit3} msgs 52 DEFENSES / 53 SENSORS,
{bit4,bit5} msgs 54 ENGINES / 55 ENERGY; msg 57 = separate arm 0x27b58; msg 56
has no button (matches t253's live finding that tab order != message order).
HULL(50) is GATED `cmp [win+0x39],-1` else error 0x2a428 code 0x2ec = the
vendor's own "cannot change hull now" guard. After each toggle: repaint 0x284bc
then parent repaint [ebx+0xc]; gate `test [win+0xc0],0x15`; the pair state
feeds fild/fstp float args into 0x283e4/0x28428 (the cost/space recompute —
the gizmos.txt JJTTODO cost-hack hunt enters HERE). Window layout learned:
[win+0x39] hull gate, [win+0xa7] class table, [win+0xc0] design-mode bitfield,
[win+0xab] the DESIGN-OBJECT POINTER (consumed as a pointer at +0x34 ->
ds:0x74520 by 0x3c980, and +0x8cd -> [win+0xaf] by 0x51f92), [win+0xbb] a
rect-derived extent.
  F7/F8 ART FAMILY (RAM registry, 20/20 turn-1086 saves, scripts/
tSHIPYARD1_shapes.py): 8shipdes.shp slot 49, gizmos.shp slot 28, shipicon.shp
slot 35, dkshipNN slots 21..27 / smshipNN slots 14..20 PER OWNER (consistent
with tSYS2-SHIPART's OWNER-index law, not re-derived). gizmos.shp has EXACTLY
76 records == the 76 gizmos.txt rows, so the icon lib is indexed BY GIZMO
INDEX. 8shipdes.shp container: 9 records, the ONLY non-30-wide record is rec3
at 69 wide == the 69-wide HULL button rect (the only non-30 rect) => SHAPEFRAME
indexes the record DIRECTLY (SHAPEFRAME 3 -> rec3), which CORRECTS
_wip_tPLN2-5 T10's "SHAPEFRAME n -> record n-1"; rec0 is the S16 garbage-dims
frame class so NO full-window backdrop blit (tPLN2-5's conclusion stands).
  HONEST NEGATIVES, nothing closed (strict-close): (a) NONE of the four
SHIPDESSCREEN string sites (0x27bb9, 0x3b878, 0x3c980, 0x51f5d — located via
the pool-relative immediate law imm = str_off-0x82bb0, since Ghidra
get_xrefs_to returns ZERO xrefs on this raw binary) OPENS the window: 0x27bb9
and 0x51f5d post msg 8 (CLOSE), 0x3b878 reads state then closes, 0x3c980 reads
the design object. The CREATE site is unmapped. (b) the [win+0xc0] pair ->
gizmo-list mapping is unmapped. (c) GIZLIST's SHAPEFRAME 7 collides with
ENERGY's SHAPEFRAME 7, so SHAPEFRAME is NOT a universal record index across
window classes — the TYPE-10 rail's 7 means something else. (d) Ghidra has
only 1164 functions defined in this raw image; decompiling at a raw address
returns "No function found" — work from work/r331_disasm.txt + targeted
decompile of KNOWN functions (0x56d1c = window-lookup-by-name over ctx
0x7a35c, 0x56ad4 = the msg poster) instead.
  NEXT = tSHIPYARD-2 (hull selector): read forward from the msg-50 arm 0x27d99
through 0x283e4/0x28428 and [win+0xab] to name the hull field + the available
hull CLASSES, then port with a pin or bank an honest negative. OQ-019 row
NOTES APPENDED, row STAYS OPEN. No rewrite/src change this iteration (census
only, per the assignment).

