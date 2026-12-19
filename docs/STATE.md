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
updated: 2026-12-19T12:45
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
NEXT tSHIPYARD-5 (D40 RULING LANDED — USER 2026-12-19 "ADJ D40 save writer =
commission-save-writer"; the playtest push the SAME ruling queued FIRST ran
this iteration, tPUSH7: public main 16f5fdab..83771cab, fresh clone builds
0-warning, suite 1058/532-skip/0-fail — docs/re/_wip_tPUSH7.md F4). BUILD
THE CAMPAIGN SAVE WRITER so the save screen's row-click does what help
savescr says: "Clicking on an entry will save the current game in that
slot, and take you to the Galactic Display" (D40). Ordering rationale: the
user's own order was push-then-writer-then-launch; the push is DONE, so the
writer is next, and tLAUNCH-0ARGS (D47 zero-switch launch, ruling recorded
9e4d363a) waits on it because the default saves-dir must be tested against
a working writer, not a stub.
SCOPE:
  * TODAY THE PORT CANNOT SAVE: the save screen's saveMode pick is refused
    with the named reason (vendortext.cpp runLoadScreen saveMode branch;
    title.cpp BootState::Save; the in-campaign Alt-S seam prints "ui save
    seam: no campaign writer (t382)" ui.cpp ~:1481). The reader side
    exists (Observer shapes A/B, formats/shipsave.h write-back for the
    savestate ring) but NOTHING serialises the port's own Campaign.
  * TARGET FORMAT = the PORT's own save format, NOT the vendor RESUME.GAM
    (REFUTED-ROUTES: the vendor resume store was never written by us;
    native .SAV reading is Observer-side only). Field inventory for the
    ship/planet rows may cite docs/re/savegame.md + shipsave.h laws.
  * STATE TO PERSIST (campaign.h private set): cfg_, galaxy seed +
    starCount (MapGenerator reproduces the galaxy from the seed — store
    the seed, NOT the galaxy), owner_, planets_ (all PlanetState fields
    incl. pendingItem/pendingCell/pendingHullClass/pendingDesignSlots/
    pendingDesignFilled/buildAcc/cellClasses/cellAutomated), ownedTech +
    seenTech, res/ind_/queuedTech/techProgress/techRate_, fleet_ +
    orbiters_ (incl. designSlots/designFilled/designName/orderTarget),
    dipState_/war_/contacted_, homeStar_/homeOrbit_, colonOrbit_/
    colonTerrain_/orbitArt_, laneVis_/starLaneVis_/starSelVis_, attacked_/
    fortify_/invModules_, ability_/charge_/doublePower_/sapActive_/
    invincible_/laneBlock_/fleetDamage_, noticeStar_, labNoticeSeen_,
    firstShipNoticeDone_, turn_, victory_, events_. scoreStars_ is DERIVED
    — never restore it (t284 law: recomputed at the end of every advance).
    THE FIVE LCG STREAMS (worldLcg_/homeLcg_/colonLcg_/orbitArtLcg_/
    visLcg_) ARE STATE: a resumed campaign must draw the same next values,
    so serialize each uint32.
  * WIRING: title Save-screen pick -> write <savesDir>/<slot>.sav (slot
    naming: the vendor ring is N.sav 1..N, docs/re/r1-savestate.md), then
    return to the campaign per help savescr; refuse ONLY on I/O error,
    never silently. The in-campaign Alt-S seam (ui.cpp) uses the same
    writer. Torn-file law applies on the READ side (t366/t369: <4 bytes
    TORN, listed + marked, never clamped).
  * PINS: round-trip equality on a scripted campaign (every state vector
    equal after save->load, incl. the five LCG streams and the pending
    build pair), an advance-parity pin (save at turn N, load, advance one
    == straight advance to N+1), and the save-screen pick leg writes the
    file + returns Campaign. CHANGELOG line: saving from the title SAVE
    screen now actually saves.
  * If the writer + round-trip pins fill the iteration, leave the LOAD
    screen's import wiring as the next queue row with the format doc'd in
    docs/re/savegame.md — half-landed with a documented format is fine.
USER-BLOCK HOUSEKEEPING DONE tPUSH7 (do not redo): D39 KEEP recorded (the
user's prosperity note matches planitem.txt's PROS column exactly — Colony
Base 1 / Agriplot 2 / Hydroponifer 3; no code change; D39 CLOSED as ruled);
D3 keep-looping; OQ-019+OQ-016 fund-capture standing WITH the new standing
rule (future ruling pages describe those two rows in plain language —
wording recorded in DECISIONS.md APPLIED 2026-12-19); playtest-8 push
landed. NEXT RULING PAGE (when assembled): rows for playtest-8 feedback,
OQ-019/OQ-016 described plainly, D47 zero-switch-launch confirmation.
## QUEUE (flat — one row per task; the row under NEXT ACTION is the assignment)
## Standing rule: user-reported defects outrank offline census work. Superseded
## queue rows are DELETED, never nested below the live one — git history is the
## archive (nesting is what grew STATE.md to 925 KB). Finished-work history:
## docs/LANDED-ARCHIVE.md — grep it there, not in STATE.md.
(BLOCKED-ON-USER, do not spend an iteration on it) the ruling page at
    http://192.168.8.11:8613/ — the 2026-12-19 batch (D40/D39/D3/
    OQ-019+016/playtest-8) is ANSWERED and APPLIED (DECISIONS.md APPLIED
    block 2026-12-19; the push ran, tPUSH7). The page needs NEW rows before
    it can collect anything: playtest-8 FEEDBACK (the build is public at
    weylandsmith/ascendancy-rewrite @ 83771ca — ask what broke), OQ-019 and
    OQ-016 described IN PLAIN LANGUAGE (standing user instruction; wording
    drafted in DECISIONS.md APPLIED), and a D47 zero-switch-launch
    confirmation row. Answers arrive as USER: blocks in docs/DECISIONS.md —
    process them the iteration they land.
(BLOCKED-ON-tSHIPYARD-5, run AFTER the D40 save-writer lands) tLAUNCH-0ARGS
    ZERO-SWITCH LAUNCH (USER 2026-12-18, verbatim): "I want to be able to
    launch it with no command-line switches and have it just work - pick up
    the data files (it's OK if we say the data files have to go in a
    particular location), it should launch with the UI by default, and I
    shouldn't have to specify any command-line options in order to be able to
    save a game. We can still have command-line switches to override defaults
    if you want, but I should be able to launch the game with no switches and
    have it work."
    CURRENT STATE (measured 2026-12-18, rewrite/src/main.cpp): a bare
    `ascendancy` does NOT satisfy this. (a) dataRoot defaults to
    ASCENDANCY_SOURCE_DIR = the repo root (main.cpp:47, set in
    rewrite/CMakeLists.txt:28 `add_compile_definitions
    ASCENDANCY_SOURCE_DIR="${CMAKE_SOURCE_DIR}/.."`) so it only finds
    extracted/ when run from a checkout that has the vendor data next to it;
    the user's real invocation is
    `./build/ascendancy --data /home/hrethric/Games/ascendancy/ascendancy-rewrite/ --ui`.
    (b) ui defaults FALSE (main.cpp:54) so a bare launch is NOT the UI.
    (c) saves dir = <data>/saves when it exists (main.cpp:719-723, the
    supply-your-own law: NEVER game/), else empty -> no save slots, so saving
    needs --saves DIR.
    REQUIREMENTS: (1) `./ascendancy` with ZERO args opens the UI (default
    ui=true; an explicit --headless still forces headless for the gate/tests).
    (2) Data discovery with no flag (USER 2026-12-19 refinement, verbatim:
    "let's have the executable first search ./data/ off of the folder that
    the game was launched from"): precedence = LAUNCH DIR ./data/ FIRST
    (the dir the process was launched from; also accept the executable's own
    directory as a second chance so a desktop-launcher double-click works),
    then $ASCENDANCY_DATA if set, then the compiled-in repo root. The data
    dir keeps the existing --data contract: ONE directory holding the .cob
    files AND extracted/ as siblings. First existing wins; if none has
    extracted/, exit with a clear error NAMING every path searched. --data
    still overrides everything.
    (3) Saves work with no flag (USER 2026-12-19, verbatim: "Saves should be
    saved to either the folder that the game was launched from, or to
    ./savegames/ off of the folder that the game was launched from"): default
    saves dir = LAUNCH DIR ./savegames/ (CREATE it on first save); if the
    launch dir is not writable, fall back to the launch dir itself. --saves
    DIR still overrides. Keep the supply-your-own law: never write into the
    data dir's game/ vendor subtree.
    (4) ALL existing switches keep working as overrides -- the gate runs
    `ascendancy --turns 2` headless (gate.sh:166) and scripts pass --data,
    --ui, --seed, --campaign, --resume, --species, --intro; do NOT break those
    (grep uses in scripts/*.sh before changing defaults).
    DONE = a bare `./build/ascendancy` (no args) from a build dir opens the
    title screen, loads data from the documented default location, and can
    save to the default saves dir; a pin test asserts the arg-precedence order
    and that bare-launch ui==true; gate stays green. CHANGELOG line
    (player-facing): the game now launches with no command-line options.
    SEQUENCING: land AFTER tSHIPYARD-5 (D40 save writer) so the default
    saves-dir wiring is tested against a real working writer, not a stub.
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
    _wip_t631SHIPLISTALIGN.md F15..F19, ledger OQ-SHIPLISTALIGN. tFLEETROWCLICK
    2026-12-18 ADDS to the same capture's wish list: watch fn_0x33320's msg-4/
    5/0xc intake and DAT_00043508/DAT_00043504 to witness the FLEET-row click
    delivery live and to name msg 5 (OQ-019 residue; watchpoint-on-0x600058 is
    DEAD — see REFUTED-ROUTES R-tGATEOWNER). tMSG45GESTURE 2026-12-18 UPDATE:
    msg 5 IS NAMED (right-button press edge, _wip_tMSG45GESTURE F3) and the
    leg is PORTED — the capture wish shrinks to CONFIRMATION: leg at 0x54b36
    bank edx (expect 5) while holding RIGHT BUTTON on a SELECTED fleet row,
    plus fn_0x33320 entry; and the msg-0xc leg needs SHIFT HELD + left press
    (REFUTED-ROUTES tMSG45GESTURE: shift, not hold-duration). tFLEETMAP
    2026-12-18 ADDS one item to the same wish: a LIVE READ of ds:0x9f100 (the
    fn_0x33320 0x1c01-vs-0x1c02 selector at 0x33356 — exactly one referrer,
    ZERO writers in the code image; if it reads nonzero at runtime, name its
    writer, else the 0x1c02 leg is dead code and needs no port,
    docs/re/flowmap-fleetlist.md F5).
(t631 batch — user playtest notes 2026-12-13, scratchpad/
    t631-build-notes.txt + 3 comparison screenshots; screenshots copied to
    work/r1/evidence/. USER-REPORTED DEFECTS OUTRANK everything below them.
    Every row: derive the fix from RE (windows.txt/help.txt/shape records/
    payload disasm), not approximation — popup-law standing order.)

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

LANDED tPUSH7 2026-12-19 (THE PUBLIC REPO IS LIVE AGAIN: PLAYTEST-8'S PUSH
RAN — 16f5fdab..83771cab, 73 COMMITS, FAST-FORWARD, LEASE READ LIVE — AND THE
tPUSH6 TOKEN BLOCKER IS DEAD AS MEASURED FACT; THE USER'S 2026-12-19 RULING
BATCH IS FULLY APPLIED). docs/re/_wip_tPUSH7.md F1..F5.
  F1 TOKEN: api.github.com/rate_limit with ~/.config/gh-pub-token returns 200
core/5000 (tPUSH6 measured 401 Bad credentials; the file mtime Dec 13 13:33
post-dates that measurement — the user replaced it). ls-remote answers; the
ASKPASS helper's USERNAME answer must be the literal x-access-token (the
token-as-username shape reproduces the dead-token 401 — tPUSH6 P4b pitfall,
re-confirmed mechanically).
  F2 PUSH MECHANICS: export via scripts/publish_public.sh (GITHUB_USER=
weylandsmith) -> /tmp/pubpush-tpush7b tip 83771ca; ALL script gates pass
(vendor-path objects 0; blob scan non-vacuous >1MB with positive control;
identity ONE line Weyland Smith <weylandsmith@users.noreply.github.com>).
merge-base --is-ancestor 16f5fda HEAD TRUE IN THE EXPORT (the tPUSH6 P1 law:
measure push deltas in the export, never the working repo — no merge-base
exists there). Push --force-with-lease=refs/heads/main:<live 16f5fda>;
result "16f5fdab..83771cab HEAD -> main" exit 0; helper deleted after.
  F3 POST-PUSH FRESH-CLONE VERIFICATION (the playtester's exact entry point):
clone tip == 83771cabfce943d5834caff31394dc48a3f94006; vendor paths 0; ISP/
identity scrub pattern hits OUTSIDE .git: ZERO; cmake configure + full build
EXIT 0 with ZERO warnings; ./build/run_tests exit 0 "1058 tests, 532 skipped,
0 failed" with NO vendor data present.
  F4 TWO EXPORT-ONLY DEFECTS CAUGHT + FIXED BEFORE PUSHING (both classes
tPUSH6 banked, both invisible to the working gate): (a) DATA-LESS ABORTER
(8th occurrence of the class) — create_colony_popup_id_set_t631
(test_create_colony_t631.cpp:401) reaches fixture()/itemIdFor() -> tables()
-> std::abort() on a data-less clone; its seven sibling TESTs all carry
REQUIRE_DATA() as first statement, this one (added with the t631 colonize
pins) did not; fixed with the first-statement guard, census re-run
"ran 1058 tests individually; 0 non-skip non-pass". (b) FRESH-BUILD WARNING —
planetPopupShipFleet (ui.cpp:262, writes :2977/:2981 from 98567218)
-Wunused-but-set-variable: both write sites store -1, NOTHING reads it; the
gate's INCREMENTAL per-file build never recompiles ui.cpp, so only the
export's from-scratch build sees it — THE EXPORT BUILD IS THE ONLY
WARNING-CLEAN ORACLE, run it before every push, not just the suite. Dead
variable removed, notes kept at both sites; working suite 1058/0 unchanged.
Commit 1a131c48 (CHANGELOG line added per the 2026-12-08 duty: rewrite/src
change shipped).
  F5 RULING BATCH APPLIED (docs/DECISIONS.md "APPLIED — USER RULING
2026-12-19"): D39 growth cadence KEEP — no code change, the user's note
matches the vendor table EXACTLY (planitem.txt PROS column: Colony^Base 1
line 73, Agriplot 2 line 60, Artificial^Hydroponifer 3 line 78 — prosperity
structures ARE the growth driver; D39 closed as ruled, never re-asked);
D3 keep-looping; D40 commission-save-writer = NEXT ACTION (tSHIPYARD-5);
OQ-019+OQ-016 fund-capture STANDING with the new standing rule that future
ruling pages describe those two rows in PLAIN LANGUAGE (drafted wording in
the DECISIONS.md APPLIED block); playtest-8 = will-playtest + "queue a push"
— this iteration. PLAYTESTER NOTE: the save writer and the zero-switch
launch are NOT in this push (queued behind it), so the public build still
runs --data DIR --ui and the save screen still refuses with its named reason.
  HONEST NEGATIVES: no RE measurement was made this iteration (the push IS
the assigned task); the ledger is UNCHANGED (OQ-016/OQ-019 stay open per the
fund-capture ruling — no closure claimed); the ruling page at :8613 still
serves the ANSWERED 2026-12-13 batch and needs new rows (playtest-8
feedback, OQ-019/OQ-016 plainly worded, D47 confirm) before it can collect
anything; a CONCURRENT SESSION (pid 307796, same repo) committed 9e4d363a
mid-iteration — this iteration committed with explicit pathspecs only
(1a131c48), no shared-index sweep.

LANDED tALTGATE-1 2026-12-18 (THE GLOBAL HOTKEY DISPATCHER IS AN ALT-CHORD
TABLE, NOT A PLAIN-LETTER ONE — THIRTEEN ARMS NAMED, THREE OF THEM THE VENDOR's
OWN Alt-S / Alt-L / Alt-X, AND THE PORT'S Alt-L IS VENDOR LAW RATHER THAN THE
CONVENIENCE ITS OWN COMMENT CLAIMS). NO CODE SHIPPED; the iteration's product is
the corrected input-surface law plus a new ledger row OQ-ALTCHORD. Docs:
docs/re/_wip_tALTGATE1.md F1..F7 + docs/re/flowmap-keyboard.md F0 (corrected)
and F2 (rewritten with one row per chord).
W1 GATE B IS AN ALT-HELD GATE, AND I PROVED IT WRONG TWICE BEFORE PROVING IT
RIGHT. `[0x484a4]` is -1 WHILE ALT IS HELD, 0 when released: 0x2a658 `mov
edx,eax` RELOADS DX from AX, 0x2a5f6 has pre-set DH=AH so 0x2a65a `xor dh,ah`
zeroes DH, `and dl,8` isolates BIOS shift bit 3, ZF comes from the 32-bit `and
edx,0xffff` (NOT from `and dl,8`), so `sete dl; dec edx` gives HELD -> -1 and
RELEASED -> 0. My first draft asserted the inverse and my two check-emulations
disagreed with each other because each botched DH handling in a different way;
the byte trace above is the one that survives. THREE INDEPENDENT CONFIRMATIONS:
(1) the instruction-exact trace; (2) MEASURED `ds484a4 = 0x0` in 20/20 idle
banked saves (scripts/r319_gate_read.py addressing law) — idle holds no
modifier, so 0 == released; (3) THE VENDOR'S OWN BUTTON LABELS — the title
buttons are `Alt-L` (LOAD, windows.txt:129, `SENDPARAM1 4`), `Alt-S` (SAVE,
:149, `SENDPARAM1 2`), `Alt-X` (EXITTODOS, :170), and the dispatcher's arms are
sc 0x26/0x1f/0x2d with SET-STATE params 4/2. A chord table is the ONLY reading
under which the vendor's own labels mean anything. CONSEQUENCE (corrects
flowmap-keyboard.md F0's "every key goes to the dispatcher", which was FALSE):
without ALT, ONLY Escape reaches fn_00054d18 (the 0x54943/0x5494a exemption);
every other key falls straight to the msg-3 broadcast, and a CLAIMED chord
returns 0 and SUPPRESSES that broadcast (0x54956). The _wip_tEVQESCAPE P4
`[inferred]` ALT note was RIGHT and is now confirmed, not inferred.
W2 THE TREE IS 13 ARMS, NOT 11, AND THE BOUNDS MAKE THE SET EXACT.
0x54d18..0x5501d walked edge by edge: {1, 0x11, 0x12, 0x13, 0x19, 0x1f, 0x20,
0x21, 0x22, 0x26, 0x2d, 0x31, 0x32}; everything else (0x14-0x18, 0x1a-0x1e,
0x23-0x25, 0x27-0x2c, 0x2e-0x30, >=0x33) falls to 0x54ead = unclaimed -> msg 3.
This closes tEVQ-ESCAPE P4's open "0x26..0x2d?" — 0x26 and 0x2d only.
W3 THE SHIPPED ARMS, NAMED. Alt-S sc 0x1f -> 0x54d74 -> SET-STATE `0x56e10
(core, edx=2)` = THE SAVE SCREEN; Alt-L sc 0x26 -> 0x54d9c -> SET-STATE edx=4 =
THE LOAD SCREEN (windows.txt state-2 and state-4 members are both
LOADLIST+LOADSCREEN, and the title buttons route the SAME params — the button
and the chord drive one state id, which is what pins 2=SAVE / 4=LOAD; SET-STATE
law ships.md S56 t337, live-witnessed edx=0x10 in _wip_t338). Both share the
predicate `([core+0x4226]>>16) != 8`, so BOTH CHORDS ARE SUPPRESSED WHILE THE
SHIP-DESIGN SCREEN IS UP (state 8 = SHIPDESSCREEN + its 8 panels). Alt-X sc
0x2d -> 0x54dc7 `mov [0x660c],0` clears the pump loop guard (readers 0x217d5,
0x5561b both `cmp -1`) = EXIT, matching the EXITTODOS `Alt-X` label. Alt-M sc
0x32 -> 0x54e16 `not [0x78863]` = AUDIO_OBJ(0x78638)+0x22b — the pump's music
selector 0x54cd9 branches on this word between start 0x4fa54 (whose own 0x4fa5c
REFUSES once the word is -1) and stop 0x4f9bc: **Alt-M IS THE MUSIC TOGGLE**,
measured 0 (=on) in 20/20 saves. SIX ARMS ARE DEBUG-ONLY: 0x11 W, 0x12 E, 0x20
D, 0x21 F and the R/P WINEVENT.BIN record/playback pair 0x54ee7/0x54f41 all sit
behind `[0x10ba0]==-1` = the `nougat.lf` debug file (measured 0 in 266/277
ordinary saves) — dead in shipped play, do not port.
W4 WHAT STAYS OPEN (ledger OQ-ALTCHORD, strict-close): Alt-G 0x54e69's effect
(core+0x24db0 with the +0x2eec 0/-1 pair, reader 0x1fc43) is UNNAMED; Alt-N
0x54e24 toggles AUDIO_OBJ+0x213 which has NO in-payload reader outside the
toggle and the save/restore pair 0x597cc/0x59838, so its effect is UNNAMED (the
"sound-effects toggle" guess is NOT cited and was NOT ported); Alt-X's teardown
past the loop exit is untraced; the PORT HAS NEITHER Alt-M NOR Alt-X; the port's
RETURN/SPACE next-turn (ui.cpp:1372) has NO vendor basis on the map screen
(ENTER 0x1c / SPACE 0x39 fall through the tree at 0x55001 -> 0x54ead, and the
ONLY vendor ENTER/SPACE arm is K5 BatModeWnd's msg-3 tree 0x1afe1 -> 0x1af65
with an UNNAMED effect on state 16), so the vendor's map-screen next-turn is the
NEXTTURN BUTTON — removing a shipped convenience key is a USER call, filed in
docs/DECISIONS.md; and the port gates its '-'/=' pump-scale keys on `!KMOD_ALT`
(ui.cpp:1398-1401/1433-1435) where the vendor's msg-3 road is not ALT-gated at
all, i.e. the port is STRICTER than the vendor. CORRECTED: the port comment at
ui.cpp:1462-1467 calls Alt-L/Alt-S "convenience, not vendor law" — WRONG; they
are vendor law (comment left in place: a comment-only edit would buy a
CHANGELOG line for something that did not ship).
METHOD NOTE: three of my own emulations of the same 8-instruction idiom
disagreed; the failure mode was DH. `xor dh,ah` only zeroes DH because 0x2a5f6
earlier did `mov dh,ah`, and `mov edx,eax` at 0x2a658 RELOADS DX — emulate the
whole block from the INT-call prologue, never the fragment, and check ZF at the
instruction that actually sets it (the 32-bit `and edx,0xffff`, not `and dl,8`).
Corroborate any modifier-polarity claim against a vendor-authored label before
banking it — windows.txt's own Alt-L/Alt-S/Alt-X is what turned a 2-of-3
emulation disagreement into a settled fact.

LANDED tEVQ-ESCAPE 2026-12-18 (THE EVENT-POPUP ESCAPE LEG HAS A TRACED INPUT
EDGE, AND ESCAPE ON A POPUP IS THE OK BUTTON — THE PORT ALREADY MATCHES IT, SO
NO CODE SHIPPED). Flow-map row EP-6 (docs/re/flowmap-eventpopup.md) was the
ledger's named UNKNOWN; derivation docs/re/_wip_tEVQESCAPE.md P1..P8. TRIGGER
(verified at bytes): BIOS set-1 SCAN CODE 1 — not ASCII 0x1b, the image's only
`cmp reg,0x1b` is 0x576d8, a windows.txt record bound — written to ds:0x484c4 by
the INT16h reader FUN_0002a5f0 (0x2a721 `sar eax,8` -> 0x2a72a store, pending
flag [0x484a0]=-1 at 0x2a724) or the DOSBox record path FUN_0002a838 kind 3
(0x2a91d store, flag 0x2a92d). PREDICATE CHAIN: the core pump FUN_00054650
consumes it at Gate A 0x54823 (`[0x484a0] == -1`) and Gate B 0x54939/0x54943/
0x5494a — Gate B requires `[0x484a4] == -1` and EXPLICITLY EXEMPTS scan code 1,
so ESCAPE IS THE ONE KEY THAT DISPATCHES EVEN WHEN HOTKEYS ARE SUPPRESSED (that
word comes off the INT16h AH=02 shift byte bit 3 at 0x2a658..0x2a66f, i.e. ALT
[inferred, BIOS semantics, not vendor-named]) — then the dispatcher's SOLE call
site 0x54951 -> FUN_00054d18 (head 0x54d1f) -> tree 0x54faf/0x54ff1 -> ESC arm
0x54e96, which tests `[core+0x489e]`: nonzero -> DISARM, zero -> screen pop
0x54eb7 -> FUN_00057020 (tESC1 P3/P4), state 0x11 inert (0x54ea8). EFFECT:
0x54ecb/0x54ed5 zero [core+0x489e]/[core+0x48a2], so the nested pump's own guard
B 0x555d1 `cmp edi,-1` fails, FUN_0005558c exits at 0x55624, and the modal
runner FUN_0005526c RETURNS [ebp+0x48a2] = 0 (tail 0x554b2/0x554c5) — the OK
button's value — so the event pump 0x55b8a -> 0x55ba1 `test eax,eax / je 0x55d6f`
takes the NULL-ARM path: record consumed, no goto, same screen, and P3 passes
again so the queue resumes next pass. ONE EDGE SERVES EVERY RUNNER-HOSTED MODAL
(the arm tests only the generic flag whose sole arming store is 0x555ac): the
runner's 9 call sites are 0x1bf32, 0x27c1e + 0x59a8d (HELPWINDOW / "help.txt"
0x83abc / 0x86128), 0x548f7 (info%02d 0x8586a), 0x54e09, 0x5573b, 0x55a0c,
0x55b8a EVENTWIN, 0x56029 ABILITYWIN (whose opener 0x56015 refuses when a modal
is already armed). Escape does NOT clear the separate latch [core+0x48aa] (20
refs, armed 0x54911/0x59990/0x59a96, gates the help/info arm 0x54ee7). PORT:
NO CHANGE SHIPS — ui.cpp:1306 claims Escape only while `noticeUp()` (the
eventPumpOpen lambda = P1&P2&P3 = the vendor's [core+0x489e] test), ui.cpp:1375
-> doEscape is the pop leg, and doEscape tests `abilityOpen` first, matching
0x54e96's test order; a HELD notice is not noticeUp() so Escape pops the screen,
which is also the vendor's behaviour since a held record arms nothing. The
selfplay close_eventwin law the port inherited is therefore CORROBORATED, not
merely un-contradicted. HONEST RESIDUES: the EP-6 chain is STATIC-ONLY (a
playcap with an EVENTWIN up would witness it, same capture that would upgrade
EP-2), and Gate B's word being ALT is inferred from BIOS semantics. NEW TOOL
scripts/tEVQESCAPE_xref3.py — byte-scan a disp32 then decode from the nearest
aligned anchor (Ghidra fn starts union rel32 targets = 1949 anchors), reporting
uncovered hits instead of dropping them: a naive linear capstone sweep of
[0x14bb0,0x82bb0) SILENTLY MISSES refs, measured 0 hits for [ecx+0x489e] vs 18
anchored, and it also missed `call 0x5526c` at 0x54e09; the v2 sweep-from-every-
anchor form timed out at >300 s, anchor-then-walk-to-hit runs in 0.26 s. NEW
QUEUE CANDIDATE tALTGATE-1 (the 11 global hotkey arms behind Gate B vs the
port's map keys — RETURN 0x1c / SPACE 0x39 are NOT in the vendor's global tree,
they fall through to 0x54ead, so the port's next-turn hotkey needs a vendor home
or a named divergence). OQ-EVQ STAYS OPEN on its one remaining residue (no live
witness of a held popup) plus the ds:0x10ba4 semantics; no row closed this
iteration.


LANDED tCOSFOV-1 2026-12-18 (THE COSMOS ZOOM LEG IS AN ADDITIVE FOV
ACCUMULATOR, NOT A MULTIPLICATIVE FOCAL STEP; THE PUMP-SCALE LAW IS NOW FULLY
PORTED; THE "[1.0,100000] FOCAL CLAMP" NOTE IS REFUTED). (1) FOCAL LAW
MEASURED — 0x203b8/0x203e4 read verbatim: focal = halfWidth/tan(fov_deg x
0.0174532924 x 0.5) (f32@ds:0x5900 deg2rad, fptan 0x77567); the default fov
35.0 (0x420c0000 stored at [win+0x57a] by all four window init/resize paths
0x2716c etc.) gives 229/tan(17.5deg) = 726.2952271 — the SAME focal the
system view already ships (tSYS2FOCAL4), independent corroboration. (2) THE
t416 NOTE'S "hard clamp [1.0,100000.0]" IS REFUTED: the pushes at
0x2848f/0x28494 (0x3f800000/0x47c35000) are the camera NEAR/FAR plane args of
0x203b8 (stored [cam+0x2c]/[cam+0x30]) — the vendor has NO focal clamp
anywhere. (3) THE 20/60 BOUND IS A DIRECTIONAL PRE-STEP GUARD WITH LATCH
RELEASE, not a clamp (0x28428 verbatim): refuse iff (fov < 20.0 (ds:0xfb0 =
0x41a00000, MEASURED) && edx < 0) || (fov > 60.0 (ds:0xfb4 = 0x42700000) &&
edx > 0); a refuse CLEARS latch bit 4 (0x2845f `and [win+0xc0],0xef`) — the
bound-stop releases the zoom latch itself; an accepted step is fov +=
edx x pumpScale (0x28477) with NO post-clamp, so the boundary value itself
steps (20.0 -> 19.0) and pump scale > 1 OVERSHOOTS to 20-scale / 60+scale,
the latch stopping only the NEXT pass. (4) SIGN: msg 54 ZOOMIN sets bit4/
clears bit5 -> pump leg 0x27a85 edx = -1 -> fov SHRINKS (focal grows);
msg 55 ZOOMOUT edx = +1. (5) CALLER CENSUS of 0x203b8
(scripts/tCOSFOV1_callers.py, rel32 sweep, 9 sites): 8 pass [win+0x57a] with
near/far (1.0, 1e5); the init/resize paths STORE 35.0 first — resize RESETS
the zoom; only the zoom leg 0x284a5 preserves it. PORT: Camera3d gains the
fovDeg accumulator (default 35.0), focal() DERIVED via the 0x203e4 law,
zoom(dir) = the 0x28428 leg verbatim incl. latch-release and pumpScale
coupling (tCOSPUMPSCALE's last unported [0x9f108] reader — its residue note
in pumpscale.h retired); kZoomStep/kFocalMin/kFocalMax DELETED; reset()
restores fov 35 (CENTERHOLO). kStandoff 1760 -> 1836: the vendor's 1500 is
self-consistent with its SPHERICAL field (fR/sqrt(d^2-R^2) = 222.9 <= 229)
but the port's documented field is a CYLINDER (mapgen.md OQ-025, independent
z-marginal) whose worst case fR/(d-R) clips at 1760 (242.1 > 229); 1836 =
ceil(R x (1 + f/229)) is the smallest standoff keeping the t399 D11 bounds
pin true under the MEASURED focal (worst case 228.92 <= 229). Named seam:
the FOV/focal law ports exactly; the standoff is the port's field-model
compensation. PINS test_fov_tcosfov1.cpp x5 (derived focal incl. the
726.2952271 witness + band endpoints; guard edges 20.0-steps/19.0-refuses +
latch release + unwind-from-outside; scale coupling incl. the 2.0 overshoot
to 19.0 and 0.1 fine step; reset-to-35; no-clamp monotonicity);
test_cam3d_t399 + test_axis_t416 re-pinned to focal 726.2952 / standoff 1836
(east-star 170 -> 174 px); test_pumpscale wiring pin flipped to the scaled
leg. SUITE 1058/0. MUTATIONS 4/4 CAUGHT (sign flip 23 fails, latch-release
removed 9, pumpScale removed 7, guard < -> <= 7, half-angle removed 15),
md5s restored (cam3d.cpp ca8cbc368ba4a9387cc7e1811a4144e8). NO OPEN RESIDUE
in the pump-scale law: all six delta readers now ported. Law doc
docs/re/_wip_tCOSFOV1.md F1..F8; ledger tCOSFOV-1 CLOSED AT MEASUREMENT.

LANDED tCOSPUMPSCALE-1 2026-12-18 (THE PUMP-SPEED SCALE IS ONE GLOBAL THREE
WINDOWS ARM; '-/=' NOW WORKS ON THE MAP AND SYSTEM VIEW; THE 'GAME-SPEED
SCALAR' LABEL IS REFUTED). (1) EXHAUSTIVE CENSUS of f32 ds:0x9f108
(scripts/tCOSPUMPSCALE_census.py, disp32 sweep of ALL obj0 code
[0x14bb0,0x82bb0)): 26 sites = init 0x3580f (stores 1.0) + SIX '-/=' arms
(reswin 0x479e1/0x47a1c; COSMOSWnd msg-3 tree 0x27614 -> 0x275b0/0x275e4;
BatModeWnd msg-3 tree 0x1afe1 -> 0x1af85/0x1afb5 — the SYSTEM-VIEW arms were
unnamed until now; flowmap-keyboard F1 K5 row CORRECTED: msg 3 goes to the
key tree 0x1afe1, the char-as-x hit-test 0x1b085 is the MSG-4 body — the
quirk stands for msg 4 only) + SIX delta readers (0x47cac/0x47cf4 reswin
rot/scroll; 0x1ca0b system-view spin, 0x1ceae system-view zoom factor;
0x283f8 cosmos orient angle, 0x28477 cosmos FOV step). NO game-speed writer
exists — the tSYS2ROTATE '30. game-speed scalar' reading is REFUTED; it is a
player-set pump-speed scale. (2) CONSTANTS MEASURED IDENTICAL in all three
pools, 40/40 saves (scripts/tCOSPUMPSCALE_f4.py, fixup-RESOLVED: HI 10.0 /
MULT_UP 1.25 / LO 0.1 / MULT_DOWN 0.8, scale 1.0 EXACT; six of the operands
are FIXUP-PATCHED — reading the file immediates raw yields 0.0/garbage, the
tRESWINKEY F1 trap re-caught the hard way: fixup_sites.tsv runtime_linear
ALREADY INCLUDES the 0x242000 pool base, read member at runtime_linear+H).
Cosmos FOV-writer bounds ds:0xfb0/0xfb4 = 20.0/60.0 measured. (3) PORT: new
rewrite/src/ui/pumpscale.h — pumpScale() ONE process-wide global (the vendor
shape) + pumpScaleStep (guard-before-multiply verbatim) + measured constants;
ResCam::pumpScale MEMBER REMOVED (member-ness was the modelling error — one
variable, three windows); ui.cpp '-/=' arms on kScreenMap/kScreenSystemView
(new; Kp-/Kp+ AT 0x4e/0x55 fall to the vendor DEFAULT arms in both trees,
not bound); readers wired: ResCam::tick both legs, Camera3d::tick spin+tilt
(0x283f8 scales the angle arg both axes), system-view spin delta (0x1ca0b) +
zoom factor sysHoldZoomFactor(sysHold, sysPumpScale) (0x1ceae) — the sysview.h
'game-speed scalar NOT modelled' seam CLOSED. NOT ported (named residue,
NEXT tCOSFOV-1): the cosmos FOV leg 0x28477 ([win+0x57a] += +-1 x scale,
bounds 20/60, init 35.0 at 0x2716c) — the port models that leg as the
documented multiplicative focal step; stacking the scale on a modelled law
compounds two approximations. Suite 1053/0; pin
test_pumpscale_tcospumpscale (3 tests: shared-global across all three pumps,
guard-before-multiply + reachable extremes 0.8^11/1.25^11, wiring census incl.
the deliberate UNSCALED cosmos zoom leg); mutations MULT_UP 1.25->1.5, guard
< -> <=, cosmos-spin-leg scale removed, zoom-factor scale pinned 1.0,
spin-delta scale removed — ALL caught, md5s restored clean. Three existing
pins updated to the new call shapes (test_reswinkey global-ised;
sysviewhold/syszoomclamp needle windows widened 2400/2000 -> 3400 for the
citation block — same lesson as t631-SYSARTFLICKER: comment growth breaks
grep-window pins, widen the window, never trim the citation).


LANDED tRESWINKEY-1 2026-12-18 (BOTH RESEARCH-WINDOW KEY FLOATS NAMED AT
MEASUREMENT; THE SCROLL-TO-END AND PUMP-SPEED KEY ARMS ARE PORTED).
(1) [w+0xe3] = camera POSITION Y (tRS-SC P3) with the per-paint frontier
clamp 0x47ef1..0x47fbd re-read verbatim: min/max over the 0x46d3c draw-scope
rows, clamped every paint — so the key sentinels -100.0f (0x47a5b) and
+1.0e6 (0x47a82; 0x49742400 = 1000000.0f, the old "994684.0" prose was a
decode slip) saturate to TOP/BOTTOM of the frontier: a keyboard scroll-to-
end pair. (2) [0x9f108] = the PUMP DELTA SCALE: 0x47cac multiplies the
+-3.0 rot delta by it, 0x47cf4 the +-1.0 scroll delta; MEASURED 1.0 EXACT
40/40 saves (scripts/tRESWINKEY_f4.py; matches tPF7_zoomscale 4233/4233 —
the stepping keys were never pressed in any capture). The stepping arms
0x479e1/0x47a1c: '-' v*=0.8 while v>0.1, '=' v*=1.25 while v<10.0 — the
four displacement immediates are FIXUP-PATCHED to the ds pool (scripts/
tRESWINKEY_f4b.py reads the RUNTIME code bytes: file 0x24f0/0x24f4/0x24fc/
0x2504 -> runtime 0x2444f0/4/0x2444fc/0x244504 holding f32 10.0 / f64 1.25 /
f64 0.1 / f64 0.8, unanimous 40/40; the cosmos copies ds:0xf29/0xf2d/0xf35/
0xf3d carry identical values). THE RESTORED IMAGE SHOWS GARBAGE AT THOSE
POOL ADDRESSES — any future read of a data-pool immediate must go through
the runtime bytes (fixup_sites.tsv / f4b), never the restored bin.
(3) SCANNODE CORRECTIONS to flowmap-keyboard F1/F2 (raw-byte tree
re-derivation 0x47aa1..0x47b40; an in-session simulated pass mis-solved the
first jb target and was VOIDED the same way — re-disasm, do not trust
memory of the tree): the scale keys are AT set-1 0x0c/0x0d MINUS/EQUALS,
NOT Z/X (Z=0x2c/X=0x2d fall into the 0x20..0x2d DEBUG-GATED arm);
bottom-scroll is {Kp1/END 0x4f, Kp3/PGDN 0x51} only (0x4a..0x4e Kp4/5/6/
Kp+/Kp- -> DEFAULT arm via cmp 0x4f/jb 0x47b31 — the old "0x4a..0x4f" range
was wrong); TOP = {Kp7/HOME 0x47, Kp9/PGUP 0x49}; 0x47929 CLEAR-all is DEAD
CODE (the 0x20..0x2d jbe shadows sc 0x21); the M/J/K/L arm 0x479a5 clears
the pump-dead word [0x764c0] (0x47d18 gate) — a pump/latch reset whose
effect stays UNNAMED (D46 BLOCKED, not ported).
(4) PORT: ResCam::pumpScale (default 1.0 measured) applied to BOTH tick()
legs; resPumpScaleStep(v, coarser) = guard-before-multiply law (reachable
extremes 0.8^11=0.08590 / 1.25^11=11.640625 — the last press crosses the
bound, pinned); kScrollToTop=-100.0/kScrollToBottom=1e6; ui.cpp research-
screen arms HOME/Kp7/PGUP/Kp9 -> clamp(top)+hover re-hit, END/Kp1/PAGEDOWN/
Kp3 -> clamp(bottom) (the vendor msg-3 arms tail-call paint THEN 0x47478,
0x47a6c/0x47a93 — clamp before re-hit since the clamp lives IN the paint),
'-'/=' -> resPumpScaleStep. Suite 1050/0; pin test_reswinkey_treswinkey
(4 tests); mutations MULT_UP 1.25->1.5 (2 fail), coarse guard < -> <= (1),
scroll-leg scale removed (2), rot-leg scale removed (2), MULT_DOWN 0.8->0.5
(2) — ALL CAUGHT, restore md5 researchview.cpp
7cba5d4c9343610d5c839bc90b322551. hoverpane_writer_census hv 2->3 (the key
arm is a legitimate third resSel writer — vendor re-hits 0x47478 at the
tail of EVERY msg-3 arm). CHANGELOG 2026-12-18 line added. Ledger: the
tMSG3CENSUS NAMED-RESIDUE block in OPEN-QUESTIONS.md is CLOSED AT
MEASUREMENT (tRESWINKEY-1 block appended). OPEN RESIDUES (named, not this
iteration): the cosmos [0x9f108] arms 0x275b0/0x275e4 share the ONE global
scale — NEXT tCOSPUMPSCALE-1; the M/J/K/L [0x764ae] reset stays BLOCKED
(effect unnamed); a live keypress capture witnessing K1/K3 delivery stays
on the capture wish.

LANDED tMSG3CENSUS 2026-12-18 (THE VENDOR'S ENTIRE KEYBOARD SURFACE BEYOND
THE KEY DISPATCHER IS MAPPED: 31 HANDLER TABLES, 26 DROP MSG 3, 5 CONSUME IT,
AND THE BROADCAST REGISTER LAW IS CORRECTED — EBX=CHAR, ECX=SCANCODE).
Flow map docs/re/flowmap-keyboard.md F0..F3; ledger block appended; the raw per-table
census regenerates via the walk script; tracers scripts/tMSG3CENSUS_{sweep,dispatch,tables,trace,
deep,deep2,walk}.py. REGISTER LAW (verified byte-for-byte at the INT 16h reader
0x2a6e3..0x2a730: char->[0x484c6] 0x2a70e, scancode->[0x484c4] 0x2a72a; pump
0x54968/0x5496f loads cx=sc bx=char; fn_0x56b5c 0x56b69/0x56b6c parks
ebx->[esp] ecx->[esp+4]) — the R9 assignment line's "ebx=scancode ecx=char"
was TRANSPOSED; the text field's charset test on BL (0x33964..0x3398a) is the
dispositive proof. CONSUMERS: K1 text field 0x887f0/0x33940 (the typing
surface: accept 0-9A-Za-z space-hyphen, length-cap [w+0xaf], append 0x2f784,
ink [w+0xb3]) — the port has no text-entry screen yet, K1 is its spec;
K2 0x889cc/0x3aa08 (UNNAMED window; sc-ESC posts msg 2 to child [w+0x35]->
[w+0x41]; 8 other scancode arms ALL gated on debug flag [0x10ba0]);
K3 RESEARCH WINDOW 0x88a60/0x47614 (UNGATED sc arms Kp7/Kp9 -> [w+0xe3]=
-100.0f, Kp4-6/Kp+/Kp-/KpPgDn -> +994684.0f, sc-M toggles [0x764ae], sc-Z/X
scale [0x9f108] x2/x0.5; debug arms 0x20..0x2e walk the known-tech mask
0x7478e+0x4b*i; default = hover re-hit 0x47478 — THIS CLOSES OQ-RSHOVER
RESIDUE R1, the 12 msg-3 sites whose ECX role was un-banked); K4 COSMOSWnd
0x885fc/0x26b34 (sc-Z/X scale the same [0x9f108]; rest debug/silent);
K5 BATMODE 0x88498/0x1aef8 (msg 3 falls into the MOUSE hit-test with
char-as-x — vendor quirk, NOT ported). NON-CONSUMERS include FLEETWND and
STATSHIPLST — tFLEETLIST-R9's mouse-only close confirmed from the consumer
side; 0x88838/0x320f8 re-layouts its list on any key but reads no key
register. PORT DECISION: no change (flowmap F3: K1 has no screen yet; K3/K4
float effects unnamed -> D46 blocks the port; K5 quirk). NEXT: tRESWINKEY-1
names [w+0xe3]/[0x9f108]. METHOD LAWS: [w+0xa7] installs come obj1-RELATIVE
(0x1ac21) AND payload-ABSOLUTE (0x1abe6) — normalise via the 0x82bb0 pointer
law before dedupe (34 installs -> 31 tables); linear sweeps misalign at
entries swallowed by longer preceding insns (0x51cc4, 0x320f8) — decode from
each handler's own entry.

LANDED tFLEETLIST-R9 2026-12-18 (THE FLEET LIST HAS NO KEYBOARD SCROLL IN
THE VENDOR — R10 CLOSED MOUSE-ONLY — AND THE ROW BAND TOP IS 47, NOT 52).
Full derivation docs/re/_wip_tFLEETLISTR9.md F1..F6; flowmap-fleetlist.md R10
rewritten in place; REFUTED-ROUTES.md tFLEETLIST-R9 block; ledger block
appended. KEY ROAD CLOSED (honest negative): the full 0x191/0x192 immediate
census over code [0x14bb0,0x82bb0) (scripts/tFLEETLISTR9_keys.py, 140,149
insns, linear sweep) shows the ONLY posters are the mouse gutter self-sends
0x333de/0x333fb; the key road is pump fn_0x53d46 0x54823 (BIOS key state
[0x484a0], INT 16h AH=1/AH=0 reader 0x2a6e3..0x2a737 stores scancode
[0x484c4]/char [0x484c6]) -> game dispatcher fn_0x54d18 (scancode range tree:
ESC 1 -> fn_0x57020, sc 0x1f/0x26 -> msg-2 broadcast via fn_0x56e10, macro
0x13/0x19 -> fn_0x5987c/0x598a8/0x598fc, debug toggles gated on [0x10ba0]) ->
UNCLAIMED keys broadcast MSG 3 at 0x54976 (edx=3, ecx=char, ebx=scancode);
STATSHIPLST drops msg 3 in the generic handler (0x328da -> 0x3292b ->
fn_0x336b4 -> 0x30fa9 ret, no scancode compare anywhere) and FLEETWND
fn_0x51cc4 likewise. fn_0x56374 has NO caller on any key road (repeat is BIOS
typematic). CALLING-CONVENTION CORRECTION banked (F2, matters for every future
msg census): fn_0x56b5c takes the msg id in EDX, fn_0x56ca4 in EBX (65-site
census, scripts/tFLEETLISTR9_probe4.py). The port shipping no fleet keyboard
scroll is FAITHFUL; the only key-road residue is a msg-3 CONSUMER census over
OTHER windows (NEXT ACTION tMSG3CENSUS). ROW-BAND TOP CLOSED (the R8 NAMED
DISCREPANCY): vendor band top [w+0x8d9]=[w+0xc]+1=47 (fn_0x33058
0x3319c/0x331ad/0x331b0), bands tile [47,152][153,258][259,364][365,470]
(0x3321a bottom=top+pitch-1, pitch tag [w+0x8c9]=0x6a at 0x51d72, clamp
[w+0x14]-1=471 0x33227..0x33242); pixel-confirmed t253 fleet_open_game.png:
black field exactly y[47,471], NAME ink 52/158/264/370 = bandTop+5, art ink
71/177/283/389 = bandTop+24. PORT: kFleetRowBandTop=47 for
fleetHitFor/fleetHoverRow (5 ui.cpp call sites retargeted; the old 52 as hit
top made y 47..51 dead and shifted every row boundary by 5 — vendor y=153 is
row 1, the port said row 0); kFleetRowsTop=52 stays the paint/text origin
(art anchor unchanged, tFLEETROW-1 math folds to the same absolute 97). Pins
test_fleetbandtop_tfleetlistr9.cpp P1..P3 + retargeted
fleetlist_geometry_measured_t407; suite 1046/0; scripts/tFLEETLISTR9_mutate.sh
3/3 killed (47->52, 47->46, 52->47). CHANGELOG line added (fleet-list rows
register 5 px higher).

LANDED tFLEETLIST-R8 2026-12-18 (THE FLEET-LIST GUTTER IS ONE SPLIT STEP
COLUMN WITH AN ACCELERATING HOLD-REPEAT; THE PAGE-JUMP AND THE
RATE-BY-BUTTON READING ARE DEAD). Full derivation docs/re/_wip_tFLEETLISTR8.md
F1..F10; flowmap-fleetlist.md R7/R8 corrected in place; REFUTED-ROUTES.md
tFLEETLIST-R8 block. MEASURED (all addresses re-disassembled first-hand):
press gutter x >= [w+0x10]-[w+0xbf] = 604 (0x3333e; [w+0xbf]=28 live, ships.md
S43), split at trough midpoint y 259 (0x333c1..0x333da) — the arrow glyphs
x 606..635 are painter decoration (fn_0x32af8 0x32b86/0x32bb5), NOT hit
boxes; rows own x <= 603 (0x32cd4/0x32cdf). HOLD-REPEAT: both buttons arm
period 0x1e = 30 ticks (push at 0x333f2 AND 0x3340f, BEFORE the button test —
the ebx=2/1 at 0x3342f is fn_0x5669c's RELEASE-SUBSCRIPTION mask, not a rate);
each fire rewrites its slot to max(floor(2p/3)-1,0) (0x327ca/0x327dd/0x327e0,
store 0x327f5) and the pump re-arms by ADDING the current period (0x5663b) —
ramp 30,19,11,6,3,1,0,0... ticks (94.7 t/s TICK LAW), period 0 fires EVERY
pass (0x5666c jb never taken); stop = release via the mask (0x32786 arm:
fn_0x56730 + fn_0x56434 cx=-1) or mouse-leave (0x326d6). Period gate 0x563a5
zeroes the period only if [core+0x48a6]==-1 or [core+0x48aa]==-1 — MEASURED
0/0 in 20/20 saves (core object at guest linear 0x242000+0x7a35c, mapping
validated by the [core+0x4736] -1 ring-fill canary vs init 0x544d8): normal
play keeps 30. TRACK latch [w+0x8e5] feeds ONLY the painter (thumb-edge
shading 0x32b94..0x32bb5) — no page-jump exists. SHIPPED: gutter split +
hold-repeat + per-button release cancel + leave-cancel (fleetlist.h/.cpp,
ui.cpp pump on the ~16 ms paint grid — cadence floor named as a seam; single
repeat slot named as a seam), pins test_fleetgutter_tfleetlistr8.cpp P1..P5,
suite 1043/0, mutants scripts/tFLEETLISTR8_mutate.sh 7/7 killed (incl. the
refuted-R7 double-period mutant). LESSON (script lesson, not a law): the
first version of that script restored mutants with `git checkout --` and
WIPED the uncommitted feature edits — mutate scripts must restore from cp
copies. tFLEETMAP open items (2) page-jump and (3) rate-by-button CLOSED at
measurement (refuted-as-stated) in the ledger; item (1) [0x9f100] stays open.
Next: tFLEETLIST-R9 (keyboard pager road R10).

LANDED t631-PLANETNAME 2026-12-18 ("AFTER ADVANCED CHEMISTRY THE BUILD LIST
SHOWS FERTILIZATION PLANT" IS NOT REPRODUCIBLE AND NO CODE PATH CAN PRODUCE
IT; THE NAME-INDEX OFFSET HYPOTHESIS CLASS IS DEAD). The vendor LIVE item
table (save-bank-20261213/41.sav, item0 base 0x2b5ec8, stride 0x28, name
+0x0a, REQUIRES +0x05) holds item 7 "Artificial Hydroponifer" req=10 and
item 13 "Fertilization Plant" req=52; the port's loadPlanItems reproduces
ALL 39 rows byte-for-byte. The vendor LIVE research table (same save,
stride 0x4b) has row 10 = "Advanced Chemistry" and row 52 = "Ecosphere
Phase Control" — so req 52 gates on Ecosphere Phase Control, NEVER on
Advanced Chemistry, in vendor AND port (the user's "should be" IS the
vendor law). Checker REQUIRES leg 0x3834d..0x383ad (PREDICATE, called from
the list-fill loop 0x3b6f3..0x3b7c2 at 0x3b786; the fill loop skips item 5
at 0x3b76a): req = byte[0x73e45+item*0x28]; 255 passes; else
count-word[0x74744] > req AND the seen-bit at research record
0x7478b+req*0x4b offset +0x18 tested against (1 left-shift race) — item
index (stride 0x28) and req index (stride 0x4b) never share a variable, so
no conflation seam exists. Port membership with row 10 granted
(dbgSetSeenTech = the 0x46c4d+0x46c5d owned+seen pair) gains item 7 and NOT
item 13 — pinned rewrite/tests/test_planame_t631.cpp x3, mutation-checked
(renaming item 7 in the parse kills P1/P2, revert verified). BISECTION
DEAD-END: zero diff in loadPlanItems or the projectOptionsFor name source
between the played build 084b6dc4 (2026-12-13) and HEAD, so not a
post-report regression either; the remaining explanations are a stale build
or a misread of item 13 appearing legitimately later (Ecosphere Phase
Control is auto-researchable). CLOSING WITNESS: a live recurrence with the
ui.cpp "ui planlist opts" paint line (zero such logs exist in
work/r1/playcap). Full derivation docs/re/_wip_t631PLANETNAME.md; ledger:
no OQ row owned the note, honest negative, open=[OQ-016, OQ-019] unchanged.
