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
updated: 2026-12-09T01:40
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
NEXT tSHIPYARD-1 (D44 "Ship builder screen", the PHASE row) — the FIRST
iteration of the ship-design-screen series: the window-class + shape-family
CENSUS, no porting. The user's words (scratchpad/t575-build-notes.txt, the
"Ship builder screen" group): "this needs all the work. Let's kick off a loop
series to map this one out - UI, framing, art, buttons, etc." Known broken
today: NO hull-type selection at all; module placement likely absent; some
upper-right buttons have correct art but their dropdowns offer UNRESEARCHED
modules (the option lists need research-gating).
  ORDERING RATIONALE: every other D44 user-reported defect is now CLOSED AT
MEASUREMENT + PORTED (General 1/2 = tABIL-USE-2/tABILEVENT; system-screen 1
planet art tSYS2-PLANETART, 2 hover tSYS2-HOVER-PORT, 3 lane art tSYS2LANES-4,
4 row-click tSYS2-ROWCLICK, 5 background galaxy/nebula art tSYS2-BG2 LANDED
below, 6 orbital ship art tSYS2-SHIPART). The standing rule is user-reported
defects outrank offline census work, and this is the ONLY user-reported item
left — it is also the largest, which is why it must start with a census rather
than a patch.
  CENSUS FACTS ALREADY MEASURED THIS ITERATION (do NOT re-derive; verify only
if a later step contradicts them) — extracted/ascend00/windows.txt:
    :860  TYPE 100 / STATENUMBER 8 / SHAPEFILE DATA\8SHIPDES.SHP   <- the state-8
          frame record (same pattern as the system screen's state-16/16battle)
    :867  TYPE 8 NAME SHIPDESSCREEN PARENT NONE STATE "1 8"
          rect X0 7 Y0 114 X1 476 Y1 472, SENDMESSAGE 1 (params 1,1),
          HELPINDEX "shipdes"
    :882  TYPE 10 NAME GIZLIST PARENT SHIPDESSCREEN rect 485,86..632,471
          SHAPEFRAME 7   <- the module/gizmo list rail
    :898+ TYPE 0 children WEAPONS (485,7..515,37) and 7 more siblings, all
          PARENT SHIPDESSCREEN — enumerate them all with their rects first.
    Shape families to census: 8SHIPDES.SHP (frame), plus whatever the children's
    SHAPEFILE/SHAPEFRAME keys name. Use the shape-cache registry law (ctx
    ds:0x9f10c + 0x7d0 + id*0x32, cp437 NUL-terminated name) — a WORKING reader
    is in scripts/tSYS2BG2_registry.py (also scripts/tSYS2SHIPART_owner_arbiter.py);
    scripts/tPF4_jt_and_registry.py is BROKEN (`base` undefined ~line 112), do
    not run it as-is. HELPINDEX "shipdes" means the vendor's own help text
    describes the screen — check the help table for it before inventing layout.
  DO FIRST (one deliverable): a census doc docs/re/_wip_tSHIPYARD1.md listing
  every windows.txt record whose PARENT is SHIPDESSCREEN with its TYPE, rect,
  SHAPEFILE/SHAPEFRAME, SENDMESSAGE/params and HELPINDEX; the state-8 entry
  point in the disassembly; and which shape libs hold the hull/module art. NO
  rewrite/src changes this iteration unless a law is closed at measurement.
  RELATED LEDGER ROWS: OQ-019 (per-ship design model, hull+gizmo inventory)
  owns the DATA side and is OPEN with named residues — read it before touching
  module placement, and do not re-derive the hull art index (CLOSED: the
  ship-row art index is the HULL CLASS, byte3 of [rec+0xa7], 780/780 + 360/360
  corpus, tSYSSCR-9k) or the race ship-lib key (CLOSED: indexed by OWNER, not
  species, 642 saves, tSYS2-SHIPART).
DO NOT: re-derive the background nebula law or the nebulae.shp identity (tSYS2-
BG2 closed it at measurement 2026-12-09, docs/re/_wip_tSYS2BG2.md F1..F16 — the
art is nebulae.shp = batfx.txt line 3 = shape-cache slot 54, kind-4 producer
0x1d716, 9-record world table ds:0x4348d stride 13, r=1000 exact, integer
azimuth, DESCENDING order, world-anchored, scale 1.0, behind the star field);
re-derive the orbital ship art lib key (OWNER index, tSYS2-SHIPART); re-derive
the detail-mode button suppression (tSYS2-ROWCLICK, discriminator = windows.txt
PARENT); sweep for lane sprites a fourth time (FORBIDDEN,
docs/re/_wip_tSYS2LANES-F21.md F22..F25); or re-derive the hover text law
(docs/re/_wip_tSYS2HOVER.md F10).
CONCURRENT-WRITER HAZARD (measured 2026-12-08, still live): a second hermes
session clobbered this block at 14:47:59. Write STATE.md and COMMIT IN THE
SAME BREATH, then verify with
`git show HEAD:docs/STATE.md | grep tSHIPYARD-1` — if gone, re-apply and commit
again. See docs/BLOCKED.md.

## QUEUE (flat — one row per task; the row under NEXT ACTION is the assignment)
## Standing rule: user-reported defects outrank offline census work. Superseded
## queue rows are DELETED, never nested below the live one — git history is the
## archive (nesting is what grew STATE.md to 925 KB). Finished-work history:
## docs/LANDED-ARCHIVE.md — grep it there, not in STATE.md.
(1) tSHIPYARD-2 — hull-type SELECTOR (the user's headline complaint: "NO
    hull-type selection at all"). Blocked on tSHIPYARD-1's census. Data side =
    OQ-019.
(2) tSHIPYARD-3 — module placement on the hull grid (needs the gizmo/giz-list
    law from GIZLIST TYPE 10 SHAPEFRAME 7 and the planitem REQUIRES law, already
    CLOSED: avail iff req==0xFF || (req<66 && owned), OQ-014).
(3) tSHIPYARD-4 — research-GATE the upper-right option lists (they offer
    UNRESEARCHED modules; the gate input is the owned-tech set, OQ-013/OQ-014).
(4) tSYS2-DETAIL residue set (named seams only, no user report attached): the
    detail-panel item ART + grey-state 0x39b6c + row pitch, and the ship-detail
    k11 frame witness. Lower priority than the shipyard series.
(5) BG2-A/B/C residues (named seams on the nebula ring, no user report attached):
    the vendor's per-scenario ring RNG is unpinnable from two observed tables
    (BG2-A), the per-capture yaw is in no banked save (BG2-F14 negative), and the
    saved draw gate [win+0x504a] has no port analogue. Only worth a row if a
    future save bank happens to contain a system-view-open state.
CLOSED — DO NOT RE-RUN: tSYS2-BG2 (D44 item 5 CLOSED AT MEASUREMENT + PORTED
2026-12-09 — background galaxies/nebulae = nebulae.shp, kind-4 item producer
0x1d716..0x1d759 over the 9-record world table ds:0x4348d stride 13 (count WORD
ds:0x43502 == 9 in 702/702 saves), world-anchored raw triple into 0x530b4 with
NO star subtract, same pinhole+focal as the star pass, appended to display list
A which the frame painter 0x1d85d draws BEFORE the star pass, scale 0x10000=1.0
every frame; ring shape law r=1000 exact + integer-degree azimuth + DESCENDING
order, height axis resolved by the ring's own geometry (slot1 = depth-below-
plane, the reading that puts all 9 inside the pinned visible band); pins
test_nebring_tsys2bg2.cpp mutation-caught 4/4, live witness 105 exact-palette px
at the predicted anchor vs 0 in the control band, suite 865/0,
docs/re/_wip_tSYS2BG2.md F1..F16); tSYS2-ROWCLICK (D44 item 6 CLOSED AT
MEASUREMENT + PORTED 2026-12-09 — detail-mode button suppression is
PARENT-BOUNDED, not whole-rail: the 8 BatModeWnd console records (y>=403) sit in
the window fn 0x16420's detail repaint never touches, the 9 BatControlWnd
records (y<=133) in the window whose frame k19 replaces; vendor row-click diff
0 px in both console bands, port now 0 px too, live witness PASS incl.
rotate-still-live, pins test_rowclick_tsys2rowclick x4 mutation 2/2,
docs/re/_wip_tSYS2ROWCLICK.md F1..F8; the detail-header/list being SARSER than
the vendor after a row click is the PRE-EXISTING tSYS2-DETAIL named-seam set,
still open there, not this defect); tSYS2LANES-4 (D44 item 5 ART HALF CLOSED AT
MEASUREMENT + PORTED 2026-12-08 — the system-view lane marker IS lanes.shp rec 0
at scale16 16100 anchored on the projected stub: 100.0% exact-index match,
664/664 painted px, both streaks, docs/re/_wip_tSYS2LANES-F21.md F22..F25; the
EARLIER "no sprite exists" refutations in REFUTED-ROUTES were made with three
wrong parameters and are AMENDED VOID — a fourth lane-sprite sweep is forbidden);
tSYS2-HOVER-PORT (D44 item 4 CLOSED AT MEASUREMENT + PORTED 2026-12-08 — hover
text + hit-test + fixed (265,442) anchor shipped, docs/re/_wip_tSYS2HOVER.md
F10); tSYS2-PLANETART (D44 system item 1 closed at measurement + PORTED
2026-12-08 — field planet art = planets.shp rec 5*TYPE+SIZE at scale 0.25,
witness fit 39.8% vs 21.3% runner-up, docs/re/_wip_tSYS2PLANETART.md F10..F13);
tADJ-AI-ONSET (closed-as-NEGATIVE in the LANDED history: full-corpus profile
232 dirs / 68 turn-transitions, the 134 arm-item adds are scenario RELOADS not
builds, arm-A threshold 18 stays on disasm 0x3fa58/0x3fa66 + W3 pins,
docs/re/_wip_tADJAI.md W5.0/W5.1); tABIL-EVENT (D44 item 2, closed at
measurement 2026-12-07 — the vendor's FreeResearch body 0x4414e writes ONLY
progress := cost and the completion + event00 notice run on the next research
tick; the port now defers identically, docs/re/_wip_tABILEVENT.md W1..W7);
tWARN-PUSH5 (the five compile warnings, commit a67bb6aa, zero-warning build
verified).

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

LANDED tSYS2-BG2 2026-12-09 (D44 ITEM 5 SYSTEM-SCREEN "THE ART IN THE
BACKGROUND ISN'T ALL THERE - THERE SHOULD BE PICTURES OF GALAXIES, NEBULAE":
CLOSED AT MEASUREMENT + PORTED. THE ART IS nebulae.shp AND NOTHING IN
rewrite/src LOADED IT. Identity chain: batfx.txt LINE 3 "data\nebulae.shp" ->
loader 0x1ad96..0x1ae4c stores one shape-cache slot per line -> runtime cache
slot 54 measured 20/20 live saves (registry law ctx ds:0x9f10c+0x7d0+id*0x32,
scripts/tSYS2BG2_registry.py) -> kind-4 item producer 0x1d716..0x1d759 selects
CLASS 3 (`mov ebx,3` @0x1d74a), one item per record of the 9-record world table
ds:0x4348d stride 13 (count WORD ds:0x43502 == 9 in 702/702 banked saves),
record byte 0 = the nebulae.shp RECORD index (0x1d754 movsx ecx,[edx]) = the
table ROW index in both observed tables. PLACEMENT SHAPE LAW (702 saves, 2
distinct tables): sqrt(slot0^2+slot2^2) == 1000.0 EXACT all 18 records ->
slot0/slot2 are the IN-PLANE pair and SLOT 1 IS THE HEIGHT;
atan2(slot2,slot0) an exact INTEGER DEGREE (18/18 within 0.01 deg); slot1 an
exact positive INTEGER (band 52..588); record order DESCENDING azimuth in both
tables (1/9! each, so the sort is the law). PROJECTION 0x1c299..0x1c350: the
triple goes RAW into camera rotation 0x530b4 with NO current-star subtract
(vs the object path's 0x1c43d) -> the ring is WORLD-ANCHORED, rotates with yaw,
does NOT translate between systems; same pinhole 0x53374 + same single focal
[win+0x4e6e] as the star pass so the pinned star gauge (f = B*s0 = 766.7,
Hc = H + f*tan30 = 438.2, _wip_tSYS2BG.md F16) applies unchanged; culled at
rotated-depth <= 0 (0x1c2da); APPENDED TO DISPLAY LIST A (win+0x2d3e) which
frame painter 0x1d85d draws FIRST (0x1d893) BEFORE the star pass 0x1e698
(0x1d89a) -> BEHIND the star dots; scale written 0x10000 = 1.0 EVERY frame
(0x1c349) -> never depth-scales, drawn at record size centre-anchored (hotspot
(-29,-35) of a 72x63 box, library metadata). HEIGHT SIGN settled by the ring's
own geometry (the seam-BG-3 tie-breaker the near-isotropic star triple could
not break): slot1 as DEPRESSED below the plane level puts all 9 records inside
the pinned visible elevation band (-5.09..-23.22 deg for the playcap table);
the opposite reading puts all 9 above the horizon row H = -4.5, off-window
forever — contradicted by the vendor capture which shows one. NEGATIVES BANKED
so nobody re-tries: (N1) the vendor's projected kind-4 item array is NOT
resident in the turn-1086 playcap bank (producer-signature scan zero hits,
wider signature scan finds one block with count 0 and focal 0.0) so the
vendor's own screen positions and per-capture yaw are unreadable from saves
(F14); (N2) record IDENTITY is NOT settled by pixel correlation on the t338
capture (best fit not unique, F12) — record choice rests on the byte-0==row
producer law; (N3) the earlier "26x34 + eight 72x63" record-size reading was
the WRONG dims law and is WITHDRAWN (bbox-diff gives 44..64 px across, the size
of the painted pictures). PORT: systemNebulae(seed,fc) in ui/sysview.h/.cpp +
ui.cpp loads nebulae.shp and draws immediately after the BatModeWnd black fill
BEFORE the star field (the measured layer order), scale 1.0 centre-anchored,
no art invented when the library is missing; Campaign::scenarioSeed() added
(display-only, no engine state, no RNG stream consumed). NAMED SEAMS SHIPPED
WITH, NOT STUBBED: BG2-A the vendor's per-scenario ring RNG is UNPINNABLE from
two tables, so the port draws its OWN ring from the scenario seed under the
measured shape law — absolute azimuths differ from a vendor game's (radius,
elevation band, rotation, layer order, scale, record choice do not); BG2-B the
port uses the view's own yaw control (the control the user already confirmed
correct for stars); BG2-C the vendor's saved draw gate [win+0x504a] init
0xffffffff = ON has no port analogue, the port draws unconditionally. PINS
rewrite/tests/test_nebring_tsys2bg2.cpp (nebring_law_tsys2bg2 +
nebring_elevation_band_tsys2bg2, 25 CHECKs incl. golden anchors) — MUTATION
CAUGHT 4/4 (flipping z = -h to +h at sysview.cpp:541 -> 865 tests / 4 FAILED;
restored 865/0). LIVE WITNESS scripts/tSYS2BG2_witness.sh PASS: rec 7 az 81
anchor (359,236) 105 px EXACT-palette-match of 1321 written vs CONTROL (same
record shifted +140 px off the predicted anchor) 0 of 1042 — positional, not
colour-paleness; a visual read of the same frame shows the spiral-galaxy
picture where none was drawn before. Suite 865/0, gate green.
docs/re/_wip_tSYS2BG2.md F1..F16.


LANDED tSYS2-SHIPART 2026-12-09 (D44 ITEM 8 REPEAT REPORT CLOSED AT MEASUREMENT
+ PORTED: THE RACE SHIP-LIB TABLE WORD[ds:0x6fd60] IS INDEXED BY OWNER, NOT BY
SPECIES — THE PORT HAD ONE INDIRECTION TOO MANY, WHICH IS WHY THE tPLN2-3 FIX
SHIPPED AND THE USER CORRECTLY REPORTED THE MISSILE-BASE ICON STILL THERE).
  SITTING CHECK FIRST: live-timeline.jsonl is 11.2 GB and its mtime moves every
  ~10 s (the rig re-banks 41..60.sav at turn 1086 continuously); watch.log shows
  t=1086 SYSTEMS mine_any=26 unchanged across 02:03..02:05 = the SAME turn-1086
  sitting every recent iteration has recorded, NOT new play. r1_t85g_sitting.py
  correctly NOT run; the assignment stood.
  STEP (1) OF THE ASSIGNMENT (did the fix ship?) = NEGATIVE, banked: git status
  clean, `git merge-base --is-ancestor df35762e HEAD` TRUE (tPLN2-3 landed
  2026-12-06 with a CHANGELOG line), and publish_public.sh builds from a fresh
  clone of this repo, so the fix IS in what the user runs. The user was right
  and our record ("CLOSED tPLN2-3") was wrong in a specific way.
  STEP (2) FOUND IT, AND IT WAS THE KEY NOT THE LAW. The three ship-art sites
  disagreed with each other about the index into the SAME vendor table:
  ui.cpp:5367 (system-view ship row) indexed smshipLibs[OWNER] while ui.cpp:3845
  (orbital slot) and ui.cpp:4032 (planet build-list row) indexed
  smshipLibs[SPECNUM]. THE ARBITRATION (scripts/tSYS2SHIPART_owner_arbiter.py,
  642 banked saves across TWO game lineages, joining the slot table to the
  shape-cache registry names ctx ds:0x9f10c+0x7d0+id*0x32 and to the roster rows
  ds:0x12e16=STATE+6 stride 0x1ee [row+0]=owner [row+1]=specnum):
    lineage A roster owner->spec [19, 2, 11, 0, 9] (622 saves) slots =
      smship19/02/11/00/09; lineage B roster [20, 4, 18, 0, 9] (20 saves) slots
      = smship20/04/18/00/09. THE SLOT CONTENT FOLLOWS THE ROSTER.
    TEST-A owner law name(slot[r]) == smship{roster[r]}: yes 10 no 0.
    TEST-B specnum law name(slot[s]) == smship{s}: yes 0 no 10.
  => OWNER-INDEX CONFIRMED, SPECNUM REFUTED. kShipShapeFile (19,2,11,0,9,5,6)
  is NOT a vendor permutation — it is lineage A's roster baked into the port as
  a constant, and the port then indexed that constant by SPECIES: a double
  indirection. THE USER'S OWN GAME IS THE WITNESS: work/r1/playcap/save (39
  saves, turn 1086) has roster [19,2,11,0,9], so the player is owner 0 with
  SPECIES 19, the orbital arm computed smshipLibs[19] on a 7-ELEMENT array, the
  `spec < 7` guard (ui.cpp shipLibOk) failed, the ship arm was skipped and the
  slot fell through to the ITEM arm = planitem record 23 = the Orbital Missile
  Base icon. 14 of 21 species have specnum >= 7, so most new games hit it.
  WHY tPLN2-3 COULD NOT SEE THIS (the general lesson, banked): its 169/169
  corpus is ONE lineage whose player is owner 0 AND species 19, where owner- and
  species-indexed lookups resolve to the same file (smship19) — a
  single-lineage witness cannot arbitrate an index law whose two candidate keys
  coincide in that lineage. Arbitration needed saves from >=2 rosters; two exist
  under work/r1/bank-*.
  PORT: the lib array is now LOADED owner-keyed (ui.cpp ~:578 smshipLibs[i] =
  smship{roster[i]}.shp from Campaign::speciesRoster(), kShipShapeFile demoted to
  the no-roster fallback and re-documented as the corpus roster), and all three
  sites index by OWNER (orbital arm shipOwner = orbs[i].owner directly ~:3850;
  ghost arm planetOwner = camp.starOwner(planetStar) ~:3893; build-list row
  rowOwner ~:4040; the dead specnumOfRow local is gone). planetview
  shipShapeFileNum(item, OWNER, const Campaign*) returns roster[owner].
  PINS: rewrite/tests/test_rowart_tpf4.cpp REWRITTEN (the old pin PINNED THE
  REFUTED specnum law — leaving it green would have pinned the bug) + a
  BEHAVIOURAL pin ship_shape_uses_the_live_roster_tsys2shipart that builds real
  campaigns and asserts shipShapeFileNum(owner) == that campaign's own
  roster[owner] with a non-vacuity check (discriminating > 0). SUITE 863/0
  (was 857/0). MUTATION 3/3 CAUGHT (scripts/tSYS2SHIPART_mutate.sh, md5-verified
  restore): M1 orbital arm re-keyed to specnum -> wiring pin fails; M2 load back
  to the baked constant -> wiring pin fails; M3 shipShapeFileNum ignores the
  roster -> 30 behavioural failures.
  MUTATION-HARNESS PITFALLS BANKED (both cost a false "SURVIVED" on the first
  run): (a) grep -q "0 failed" matches INSIDE "30 failed" — the harness must
  anchor the summary line ('^[0-9]+ tests, [0-9]+ skipped, 0 failed$'); (b) a
  pin that greps an ANCHOR STRING survives any mutation that keeps the string
  and changes the expression around it — pin the exact expression
  ("shipIdx >= 0 ? orbs[size_t(shipIdx)].owner : -1") or go behavioural.
  MEASUREMENT PITFALLS BANKED: (1) the shape-cache registry names are WINDOWS
  paths ("data\smship19.shp") and os.path.basename does NOT split backslashes on
  Linux — the first arbiter run scored the CORRECT law 0/10; split on both
  separators. (2) The roster row base is ds:0x12e16 (STATE+6), NOT STATE+7;
  reading STATE+0x1ee*r+7 gives the ability byte and produced an impossible
  duplicate-species "roster" [4,14,14,14] (the roster law forbids duplicates —
  that impossibility should have been the tell). (3) scripts/tPF4_jt_and_registry.py
  is BROKEN as committed (NameError: `base` undefined at line 112) — its 60/60
  numbers came from an earlier working copy; do not cite it as runnable, use
  scripts/tSYS2SHIPART_owner_arbiter.py for registry joins.
  LEFT OPEN (honest residue, recorded in OQ-PLNSCR item 3): (a) the orbitCell
  KEY seam the assignment also hypothesised is REAL in code but was NOT the
  cause of this report — orbitalShipForCell keys on ShipInTransit::orbitCell,
  stamped ONLY at build completion (campaign.cpp:1879 is the sole orbiters_
  producer), so an orbiter arriving by capture/refit/scenario-start would have
  orbitCell -1 and still fall through to planitem 23; unmeasured, and the user's
  roster already explains their symptom. (b) BYTE[ship+0xaa] hull-class record
  index is unverified for NON-HUMAN hulls (the tPLN2-3 corpus was single-lineage
  player ships). (c) docs/re/_wip_tPF4.md P6 and _wip_tPLN2-3.md T1/T2 still
  carry the superseded "specnum"/"PERMUTATION" wording — annotated as corrected
  in place, not rewritten.

LANDED tSYS2-ROWCLICK 2026-12-09 (D44 ITEM 6 CLOSED AT MEASUREMENT + PORTED:
DETAIL-MODE BUTTON SUPPRESSION IS PARENT-BOUNDED, NOT WHOLE-RAIL — THE
windows.txt PARENT FIELD IS THE LAW AND THE y BOUNDARY IS ONLY ITS CONSEQUENCE;
THE VENDOR'S ROW CLICK CHANGES ZERO PIXELS BELOW y=395).
  SITTING CHECK FIRST: live-timeline.jsonl mtime 01:13 with tail turn 1086 — the
  same turn-1086 sitting every recent iteration has already recorded (STATE's
  tSYS2LANES-4 block: "8439 rows, ALL turn 1086, ZERO USER: lines"). The rig is
  idle re-banking, not new play; r1_t85g_sitting.py correctly NOT run and the
  assignment stood. NOTE the timeline is now 11.2 GB (it was 200 MB when that
  block was written) — read tails with `tail -c`, never whole.
  ADOPTED PRIOR SESSION'S UNCOMMITTED WORK: rewrite/src/ui/ui.cpp carried an
  uncommitted gate `if (sysDetail && kSysCtl[i].rect.y1 < 200) continue;` plus
  a half-written docs/re/_wip_tSYS2ROWCLICK.md (F1..F6, F6 an empty plan). Both
  adopted and finished: the y<200 threshold was RIGHT BY COINCIDENCE and is
  replaced by the measured cause (below); F6 was executed, not just planned.
  (1) DEFECT REPRODUCED LIVE (scripts/tSYS2ROWCLICK_witness.sh, /tmp/trowclick):
  RESUME -> home star Amoroso -> system view -> row-0 click (543,180). The port
  LOGS the selection ("ui sysview row 0 select planet (marker)") so the click
  landed, but the rail before->after diff spans y1..472: y403..433 loses 3844 px
  and y442..472 loses 3131 px, all to the (16,16,24) backdrop.
  (2) THE VENDOR DOES NOT BLANK THEM (banked witness pair
  work/r1/dbg-tSYSSCR9gA-a1-20261203-021902/79_crell_after.png ->
  81_row_after.png, a real vendor row click on Crell II; per-band changed px
  over x466..639, re-measured this iteration): hdr 0-49 6146 | row1 55-85 5194 |
  row2 103-133 4885 | list 142-394 16286 | gap 395-402 0 | row4 403-433 0 |
  row5 442-472 0. Non-bg px over y395..473: 13746 BEFORE == 13746 AFTER (the
  port's was 13746 -> 6771). STRUCTURAL CAUSE: fn 0x16420's mode!=0 detail
  repaint covers body rect {466,0,639,94} + the k19 frame record 174x141 at
  (466,0) (docs/re/_wip_tSYS2DETAIL.md F6/F13) — it cannot reach y>=403.
  (3) THE LAW IS THE PARENT WINDOW, NOT A y THRESHOLD (the strongest result of
  the iteration). Re-reading extracted/ascend00/windows.txt ln 1193..1420
  record-by-record, the 17 state-16 console records split EXACTLY along the
  measured boundary by PARENT: PARENT BatModeWnd (the FIELD window, rect
  7,7-465,472) owns TOGGRID 557,403-587,433 / BATROTLEFT 479,403-493,433 /
  BATROTRIGHT 494,403-509,433 / BATZOOMIN 518,403-548,418 / BATZOOMOUT
  518,419-548,433 / TOGELEV 596,403-626,433 / RECENTER 596,442-626,472 /
  ABANDON 479,442-548,472 (8 records, every one y0>=403); PARENT BatControlWnd
  (the rail window whose FRAME the detail repaint replaces, its own rect
  0,0-0,0 parent-only) owns Pass 479,55-522,85 / Repeat 531,55-574,85 / Auto
  583,55-626,85 / My^Items 479,103-548,133 / Other^Items 557,103-626,133 /
  W 479,103-509,133 / S 518,103-548,133 / Z 557,103-587,133 / I 596,103-626,133
  (9 records, every one y1<=133). A y cut works numerically but encodes the
  symptom; the parent encodes the cause, so the port now carries the parent.
  (4) PORT: ui/sysview.h gains SysCtlParent + a verbatim `parent` field on
  SysCtlControl + sysCtlSuppressedInDetail() carrying the law and its numbers;
  ui/sysview.cpp kSysCtl[] carries the 17 windows.txt PARENT values; ui.cpp's
  button-face loop gates on the PARENT predicate instead of the whole-rail
  `!sysDetail` loop condition that caused the defect. PINS
  rewrite/tests/test_rowclick_tsys2rowclick.cpp x4 (table-vs-hand parent table;
  the partition law incl. the 8/9 census and the y-band corollary; a
  windows.txt-PARSING pin that for each of the 17 records requires a record
  with that NAME + that PARENT + that rect, recurrence-tolerant since NAME W
  also exists under WMGRDEBUG; a wiring pin that the parent predicate is in
  ui.cpp AND the whole-rail gate is gone). MUTATION PROOF 2/2 CAUGHT with
  md5-verified restore: predicate -> `return true` (the defect) = 17 failed
  checks over 3 tests; the original `for (i = 0; !sysDetail && ...)` gate
  restored = the wiring pin fails BOTH arms. Suite 861/0 (was 857/0), zero
  warnings. LIVE WITNESS PASS (/tmp/trowclick4): console bands 0 changed px and
  5394->5394 face px each = the vendor's numbers; the upper-rail detail laws
  STILL fire (row1 5220 vs vendor 5194, row2 4881 vs 4885 — the fix did not
  re-expose the faces it should suppress); and clicking BATROTLEFT after the
  row click moves the camera ("ui sysview cam yaw 0.00" -> "0.03"), which is
  the user's "navigates nowhere" made to work again.
  (5) THE OTHER HALF OF THE USER'S REPORT IS EXPLAINED, NOT SEPARATE: the
  row-click SELECT law was already ported at tSYS2-A and is witnessed firing
  (the log line above). "Navigates nowhere" was the console going invisible
  under the user's cursor, not a dead hit target. sysCtlFor is evaluated before
  sysRowHit and is not gated by sysSelRow, so the buttons were live but unseen.
  (6) HONEST RESIDUE, LEFT OPEN (docs/re/_wip_tSYS2ROWCLICK.md F8): the port's
  detail-mode HEADER and LIST are SPARSER than the vendor's after a row click —
  non-black px y0..49 port 2912 vs vendor 5654, y55..85 port 835 vs 3071 (same
  bboxes x466..639), list changed px 1605 vs 16286. Both sides remove the
  faces; what the vendor PAINTS BACK (detail body disc + emblem + object name,
  and build-slot row ART) is what the port lacks. That is the PRE-EXISTING
  tSYS2-DETAIL named-seam set (detail-row item art, the 0x39b6c grey state, the
  emblem-box owner ramp, detail row pitch) — not a regression from this fix and
  not part of item 6. OQ-SYSSCR stays OPEN on it.
  (7) HARNESS NOTES FOR THE NEXT SESSION: (a) the prior session's witness
  script lived only in /tmp (rowclick_repro.sh) — it is now
  scripts/tSYS2ROWCLICK_witness.sh with the three assertions IN it, so the next
  rail change is re-witnessable; keep witness scripts in scripts/, not /tmp.
  (b) the witness compares a live port screenshot against a BANKED vendor
  screenshot by per-band changed-pixel counts over x466..639 — that method
  transfers to any rail change and needs no Ghidra. (c) a second hermes session
  is still live on this repo (it ran the gate at 01:09-01:11 while this session
  was mid-edit); STATE.md + commit in the same breath, then verify with
  `git show HEAD:docs/STATE.md`. (d) STATE.md held 10 blocks before this
  landing -> 11 -> rotate_landed.py --keep 10 + verify_rotation.py against
  /tmp/STATE.pre-tSYS2ROWCLICK.md; the 6 duplicated pointer-banner lines in the
  pre-region (a prior rotation artifact) were collapsed to one.

LANDED tSYS2LANES-4 2026-12-08 (D44 ITEM 5 ART HALF CLOSED AT MEASUREMENT AND
PORTED: THE SYSTEM-VIEW LANE MARKER IS lanes.shp REC 0 AT scale16 16100 ON THE
PROJECTED STUB — 100.0% EXACT-INDEX MATCH, 664/664 PAINTED PIXELS, BOTH
STREAKS; THE TWO EARLIER "NO LANE SPRITE EXISTS" REFUTATIONS ARE VOID BECAUSE
ALL THREE OF THEIR PARAMETERS WERE WRONG).
  SITTING CHECK FIRST: live-timeline.jsonl 200 MB tail = 8439 rows, ALL turn
  1086, ZERO USER: lines — the idle rig re-banking, not new play.
  r1_t85g_sitting.py correctly NOT run; the assignment stood.
  WHY THE PRIOR NEGATIVES WERE WRONG (docs/re/_wip_tSYS2LANES-F21.md F22..F24). All
  three parameters tSYS2LANES-3 named were wrong at once, and F19 had never
  even tested the record the save selects:
    F22 F18's rec0 measurement was WRONG. rec0's bbox quad lives at rec-0x08
      (the last directory slot doubles as rec0 metadata — the port's own law,
      rewrite/src/formats/shp.cpp). Under that law rec0 decodes EXACT-SPAN at
      118x118 and its top palette indices are the disc's top indices. scripts/
      tSYS2LANES4_rec0.py, reading lane+0x23 from the live t338 save so the
      record is CHOSEN not guessed (lane+0x23 & 3 == 0 -> rec0).
    F23 probe5's solved streak top (141,170) was 15 px TOO LOW. The visible
      marker is a SOLID 30x30 disc at x125..154 y125..154 in work/r1/
      dbg-t338-20261107-224027/10_state16_screen.png and the pal144 dropline
      starts at y=155, i.e. the disc's bottom row ABUTS the line's first pixel.
      Position was the dominant error: a 15 px offset sinks any template match.
    F24 witness8 (scripts/tSYS2LANES4_witness8.py) exact-index match at the
      true disc position, fine scale sweep: scale16 16104/65536 (0.2457),
      anchored at the DISC CENTRE, 100.0% exact palette-index match on 664 of
      664 painted pixels. Verified non-coincidental: the SECOND streak matches
      too, same scale band, same phase, 664/664. witness6's TEST 1 had already
      shown rec0 covers every disc index except pal144 (the dropline colour),
      and the rec2/rec3 red-overlay family (pal218) appears ZERO times on
      screen — record 0 is selected by the data, not by preference.
  PORTED (rewrite/src): lanes.shp loads as its own ShapeLibrary; the lane draw
  site blits rec kLaneShapeRecord at kLaneSpriteScale16 anchored on the
  projected stub (same anchor the dropline law already used); sysHoverHit gains
  a sprite-rect arm implementing the vendor RECT hit law 0x1a44c..0x1a4e3
  (scaled bbox + item position) and KEEPS the +-4 px dropline band only as the
  no-art fallback. So D44 item 5's complaint "there's nothing at the end of the
  lines for me to click on" is answered on both halves: art and hit target.
  LIVE PORT WITNESS (scripts/tSYS2LANES4_port_witness.sh, F25): Xvfb run of the
  built port, RESUME -> star click -> system view, screenshot is 99.7% exactly
  on game.pal so index provenance works on the port as it does on the capture.
  rec-0-family px 8157, pal144 493, pal218 ZERO. Marker cluster above the
  x=128 dropline: 29x27 px at x112..140 y119..145 (vendor measure 29x29), and
  the disc's bottom row abuts the line's first pixel exactly as in the vendor
  frame (1 px gap both sides). Before this change that region held ONLY
  background.
  PINS: rewrite/tests/test_lanesprite_tsys2lanes4.cpp pins rec0's header law
  (bbox at rec-0x08, 118x118), the two-pass transparency law, the scale, the
  anchor, the sprite-rect hover arm, and that ui.cpp loads lanes.shp. Suite
  857/857 green, zero-warning build preserved (ShapeLibrary::count() is int —
  do not cast the comparison to size_t).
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
