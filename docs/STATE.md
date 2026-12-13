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
updated: 2026-12-13T13:30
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
NEXT tROSTERREADOUT (UNBLOCKED PORT WORK, no ruling and no capture needed):
ship the readout race-name PREFIX. Campaign::speciesRoster() exists
(campaign.h:481, tSYS2SHIPART/tSYSSCR-21), and tSHIPYARD6 F5 resolved arg1 =
speciesName(speciesRoster()[0]) (79/79 combos resolve; modal row slot 0 =
"Chamachies"). Wire the prefix at the readout site (ui.cpp ~6089 — the comment
there still says "Campaign carries no species roster", STALE, fix it with the
work). arg3's suffix fragments stay unresolved, so ship the PREFIX ONLY:
sprintf('%s "%s"%s') cannot ship whole. Add a pin naming the resolved slot-0
name per roster.
Ordering rationale: the push (a user ask) outranks everything the moment its
token is alive; otherwise this is the ONLY queue row needing neither a user
ruling nor a capture. The rig's last named witness (fleet-row y-clip bite)
CLOSED THIS ITERATION BY CODE READING (LANDED tFLEETROW-BITE) — no rig run is
owed for it, so the 2026-12-15 TL expiry no longer drives the queue. Every
other open row is BLOCKED-ON-USER (the ruling page at
http://192.168.8.11:8613/ asks them: D40 save writer, D39 cadence, D3 loop
lifetime, OQ-019/OQ-016, Playtest-8) or BLOCKED-ON-CAPTURE of a type no rig
run yields (BG2-B/C, per-planet field positions — save-scan route REFUTED
2026-12-11). Ruling-page answers arriving as USER: blocks in DECISIONS.md
OUTRANK this task.

PUSH LANDED 2026-12-13 (tPUSH7, DONE BY THE ORCHESTRATOR NOT A LOOP ITERATION:
the token that expired after tPUSH5 was refreshed by the user, and the push was
executed by hand under the tPUSH6 handoff procedure). PUBLIC main
84af3ef -> 16f5fda, 89 commits, 34 touching rewrite/src. VERIFIED per the push
procedure: export built by scripts/publish_public.sh from a fresh clone;
merge-base --is-ancestor 84af3ef HEAD true IN THE EXPORT (fast-forward, no
history rewrite of published commits); zero vendor paths in git ls-files (no
game/, extracted/, work/, scratchpad/, docs/assets/, archive/user-saves/, no
ascend_restored.bin / functions_full.tsv, no save files); author identity
uniform Weyland Smith <weylandsmith@users.noreply.github.com>; FRESH CLONE of
the pushed tip builds rc=0 and its data-less suite is 926 tests / 471 skipped /
0 failed. Lease read LIVE via ls-remote and passed as
--force-with-lease=refs/heads/main:<live-sha>. askpass helper answered the
Username prompt with the USERNAME and only the Password prompt with the token
(the tPUSH6 P4b pitfall), then was deleted. 12 -Wmaybe-uninitialized warnings
appear in a -DCMAKE_BUILD_TYPE=Release build of test_hoverselect_tpf10.cpp and
are absent at the default build type: pre-existing, not introduced by the
export. CHANGELOG.md ships current through 2026-12-13 so the repo landing page
shows the player-visible changes. NOTHING NEW IS UNPUSHED as of this block.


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
(UNBLOCKED PORT WORK, no ruling needed, take it when the queue allows) the
    readout race-name PREFIX: the queue's "Campaign has no species roster"
    blocker is STALE — Campaign::speciesRoster() exists (campaign.h:481,
    tSYS2SHIPART); arg1 = speciesName(speciesRoster()[0]) per tSHIPYARD6 F5
    (79/79 combos resolve; modal row slot 0 = "Chamachies"). arg3's suffix
    fragments stay unresolved, so ship the prefix only. ui.cpp:6089 comment
    still says "no species roster" — stale, fix with the work.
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

LANDED tFLEETROW-BITE 2026-12-13 (THE VENDOR'S PER-ROW FLEET CLIP BAND IS
CLOSED BY CODE READING — THE LAST RIG-ONLY WITNESS IS NO LONGER OWED).
ASSIGNMENT was to capture the vendor fleet-row y-clip BITE (species 3/9/16/18/
20 art in vendor row >= 1) on a scratch rig session. PREMISE DEFECT FOUND
BEFORE SPENDING THE RUN (docs/re/_wip_tFLEETROW2.md F12): the named driver
scripts/tFLEETROW2_fleet_witness.py drives THE PORT (rewrite/build/
ascendancy --ui --species N), not dosbox-x — running it as species 3 would
re-measure the port's row-1 clip (already measured F10), never the vendor's.
ROUTE CHANGE: GOAL.txt accepts a cited Ghidra address as closure evidence, so
the vendor's per-row clip ARITHMETIC was read from the code that writes it.
MEASURED (ascend_restored.bin, Ghidra; FUN_00050d10 + FUN_00032a00 created
this session): the fleet widget writes its OWN row pitch 106 at widget+0x8c9
(0x51d72 mov word [widget+0x8c9],0x6a) and registers the t434b-live-witnessed
row-art blit 0x50d10 as its row callback (0x51d86 -> FUN_00033458, sole writer
of slot +0x8fa); the generic list row-loop FUN_00032a00 builds the blit clip
rect ON THE STACK per row (0x32a1b pixptr=[w+4], 0x32a0b x0=[w+8]+1=8,
0x32a13 y0=[w+0xc]+1=47, 0x32a21 x1=[w+0x10]-1=603), clamps y1 to
widget bottom-1 (0x32a6e), passes it via EAX=ESP at 0x32a9a/CALL [ESI+0x8fa]
0x32a9c, and AFTER each row advances y0 = y1+1 (0x32aa2) i.e. y0 += pitch.
THE BANKED t434b LIVE DUMP MEM_ARTSSHIPS#1_002E8974.BIN [0x28a4f8,8,47,603,
152,625] IS ROW 0 OF EXACTLY THIS STACK FRAME (0x2e8974-base 0x1bf4d8 =
0x12949c > payload size — never file-backed; that is why F1 read it as a
constant). LAW (vendor, cited): row i art clip = x [8,603] y [47+106i,
min(152+106i, widgetBottom-1)] INCLUSIVE; the band top DOES cut art on rows
>= 1, so the assignment's falsifier ("vendor row-1 top lands at the art top")
resolves the OTHER WAY: the port's fleetRowArtClip (fleetlist.h:237) IS the
vendor law — NO PORT CHANGE. Dynamic-pitch escape shut: widget+0x8f6 has one
writer in the payload, a store of ZERO (0x32620); its setter FUN_00033460 has
ZERO call sites — the pitch is always the static word. NAMED NON-DEFECT: the
vendor's last-row bottom clamp never bites in a 4-row page (max y1 470 < 471 =
STATSHIPLST Y1 472-1, windows.txt 1740-1747). LEDGER: the OQ-PLNSCR R1b
residue "vendor y-clip BITE unwitnessed, needs an R1 dosbox capture" is
CLOSED AT MEASUREMENT; the rig capture is DROPPED (a pixel witness would only
re-measure one species' outcome of a law now pinned by cited addresses).
SESSION NOTES: t85g_sitting re-run first (assignment rule) — latest trusted
turn 1086, no new sitting (the live-timeline growth is the production watcher
stream, not a sitting); push token re-checked 401 (D45 stands); the queue's
next task tROSTERREADOUT is the only row needing neither ruling nor capture.
NEXT: tROSTERREADOUT (or the push if the token lives).

LANDED tPUSH6 2026-12-13 (THE PUBLIC PUSH IS STAGED AND GATE-GREEN; THE
GITHUB TOKEN IS DEAD — D45). THE USER ASKED FOR THE PUSH (2026-12-13).
PRE-FLIGHT: gate ALL CHECK PASS at head; with-data suite 926/0; ledger_audit
OK (rows=20 closed=18 open=[OQ-016, OQ-019]); CHANGELOG current through
2026-12-13. SITTING CHECK: live-timeline.jsonl advances continuously from the
tRIGASK W2 watcher (turn 1086 at 10:59) — a live recording stream is NOT a
sitting; assignment stood.
LINEAGE LAW LEARNED (MEASURED, bank _wip_tPUSH6 P1): the working repo has NO
merge-base with public tip 84af3ef (filter-branch rewrote every sha; 84af3ef
survives only as an unfetched-by-ref object) — measure push deltas INSIDE the
export clone, where the filter re-derives 84af3ef byte-identically and
merge-base --is-ancestor says FAST-FORWARD (87 commits ahead at export tip
2fd4392b; rev-list 84af3ef..HEAD in the WORKING repo counts all 1039 and is
MEANINGLESS).
THE DATA-LESS CENSUS EARNED ITS KEEP AGAIN (6th occurrence of the class):
first pass on the fresh export caught SEVEN new tests added since tPUSH5 that
die without extracted/ — 3 SIGABRT via makeCampaignSized
(hullgrid_place_laws/hullgrid_redesign_compacts_tshipyard3,
redesign_renames_the_design_tshipyard5) and 4 fail-not-skip where CHECK(ok)
fires BEFORE the `if (!ok) return` early-out (detailart_tsys2detail2 x2,
lanesprite_tsys2lanes4 x2). Fixed with REQUIRE_DATA() first-statement
(commit d0c256af); census re-run: 0 non-skip non-pass; data-less suite 926
tests / 471 skipped / 0 FAILED exit 0 == with-data total 926. Census NAMES-
FILE PITFALL: grep 'TEST(\s*\K[A-Za-z0-9_]+' over tests/ also matches the
harness '#define TEST(name)' line and the substring filter then matches every
test containing "name" — exclude harness.h.
TWO COMPILE WARNINGS AT HEAD FIXED (commit 8de20606): ui.cpp:5243 compared
count() (int, shp.h:95) against unsigned(laneRec) — the CAST created the
-Wsign-compare; faceX() dead since the tEVENTBTN rewrite — deleted. Export
build now ZERO warnings. CHANGELOG DUTY AUDIT over the whole push range
(33 rewrite/src commits vs changelog word-coverage): only 2c60b690 (hull slot
count inclusive of capacity) and 79fb19ac (planets draw planets.shp sprites)
shipped without a changelog line — backfilled under their commit dates; the
other 3 flagged commits' effects were covered by later entries (verified).
THE BLOCKER (D45): push auth fails — the fine-grained PAT at
~/.config/gh-pub-token (file Nov 12) returns HTTP 401 "Bad credentials" from
api.github.com/rate_limit while the unauthenticated control returns 200: the
token EXPIRED (same file pushed 2026-12-07). SSH dead from this box (22 and
ssh.github.com:443 both time out). ASKPASS PITFALL: a helper answering the
Username prompt WITH THE TOKEN produces the same 401 as a dead token —
disambiguate via the rate_limit probe. The askpass plumbing itself was
PROVEN good (dbg probe logged both prompts served).
STAGED STATE: export /tmp/pubpush-tpush6c tip 2fd4392b (1041 commits,
vendor-free 0 paths, identity uniform, 0-warning build, data-less suite
green) fast-forwards 84af3ef by 87; the one-command completion + live-lease
law is in _wip_tPUSH6.md P4b + BLOCKED.md 2026-12-13 + DECISIONS.md D45.
Askpass helpers deleted, verified absent; token never in argv/URL/config.
NO OQ ROW MOVED (strict-close: a push ships code, it measures nothing);
open=[OQ-016, OQ-019] unchanged.

LANDED tRIGASK 2026-12-13 (THE RIG IS REVIVED UNDER THE D42 STANDING ORDER,
AND TWO OF ITS THREE NAMED WITNESSES WERE SITTING IN scratchpad/ ALL ALONG)
WHAT WAS ASKED: put the capture-rig decision (D41) and two open rulings on
one ruling page. PREMISE CHECK FIRST: D41 is ANSWERED (DECISIONS.md D42,
USER 2026-12-04: revive-rig, standing, no fresh ask needed), so the rig was
REVIVED instead of re-asked — runbook executed in order: ring banked
(save-bank-20261213, 20 slots), zero human VNC clients, recorded pid 3394411
already dead (TL expiry Dec 9 12:10 = Dec 7 start + 172800 s, the documented
t277 signature), r1_playcap_vnc.sh start, health HEALTHY pid 3906220, TL
expiry 2026-12-15 08:55:39, ring banking live.
WITNESS (a) CLOSED OFFLINE: scratchpad/Chamachies-special-ability-ready.png
(user-supplied 2026-12-12, DOSBox chrome = vendor absolute scale; tEVENTBTN
W11's census searched work/r1 ONLY and missed it). Ability modal frame guest
77.9..412.6 x 120.7..374.3 == kHelpDialogWin 80,120-415,375 within ~2 px;
band label centroids 167.5/330 vs predicted 167.75/327.25 — the band law is
pixel-confirmed on ABILITYWIN, windows.txt row refuted by pixel.
WITNESS (b) CLOSED OFFLINE: scratchpad/original-planet-screen-popup-after-
clicking-non-adjacent-square.png measures the X0=152 branch frame at guest
150.7..486.1 (width 335.4 == X0+0x14f law) — the non-map class of the
0x33f40 mode switch is WITNESSED, and the port ALREADY passes
Rect{152,120,487,375} on the planet path (ui.cpp:2274), so NO port defect
(an earlier reading this iteration claimed one and was corrected in-place,
_wip_tRIGASK.md W7). Scan pitfall banked: rel32 is at s+1 not s+5 — a
call-census unpacking at s+5 finds ZERO callers of ANY address; correct
census of 0x33f40 callers: 0x1beeb 0x27c10 0x2ab4f 0x37b5e 0x37cdd 0x3b196
0x3d9a5 0x548ea 0x560a6 0x560cf 0x56112 0x561fd 0x56305 0x59a82.
WITNESS (c) fleet-row y-clip BITE stays open and is LOOP-DRIVABLE on the
live rig (species 3/9/16/18/20 at new game; Shot-C pair re-measured: species
19 shows no bite, ink tops 49/162/271/379 vs band tops 47/153/259/365) —
it is the new NEXT ACTION.
ROSTER ROW UNBLOCKED: ui.cpp:6089's "Campaign carries no species roster"
comment is STALE — Campaign::speciesRoster() exists (campaign.h:481, added
tSYS2SHIPART); the readout race-name prefix needs no user ruling (arg1 =
speciesName(speciesRoster()[0]) per tSHIPYARD6 F5); arg3 suffix fragments
keep the full readout open.
DELIVERED: ruling page REBUILT (scripts/tRIGASK_ruling_page.py ->
work/r1/d1page/index.html, served at http://192.168.8.11:8613/, prior page
kept as index-prev-20261212.html) asking ONLY live questions: D40 save
writer, D39 cadence KEEP/SOFTEN, D3 loop lifetime, OQ-019/OQ-016
disposition, Playtest-8 nudge. Ledger: the OQ-RESEARCH [0x7e582] named seam
CLOSED AT MEASUREMENT (witnesses a+b); docs/re/_wip_tRIGASK.md W0..W9.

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
