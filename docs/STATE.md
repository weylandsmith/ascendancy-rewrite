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
updated: 2026-12-09T16:40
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
NEXT tSHIPYARD-4b — THE DESIGN SCREEN'S MODULE CHOOSER CHROME (D44 item 9's
last open sub-item with a USER REPORT attached: "some upper-right buttons have
correct art but their dropdowns offer UNRESEARCHED modules"). The research GATE
shipped (shipDesignRailRows, tSHIPYARD-3 F9); what is still unrecreated is the
CHOOSER's chrome: dropdown-vs-list presentation and the rail's SELECTED-ROW ART.
  ORDERING RATIONALE: it is the only remaining queue row with a user report
(D44 item 9), so it outranks the named-seam rows below, which have none. It
outranks design persistence, which is BLOCKED ON A USER RULING not on
measurement: D40 docs/DECISIONS.md:1163 asks accept-refusal vs
commission-the-writer and no USER: line answers it — the port has NO campaign
state writer at all (measured tSHIPYARD-5: the only ofstream in rewrite/src is
formats/cob.cpp). Do NOT build a save writer unilaterally.
  DO FIRST (measured anchors — do not re-derive):
  (1) THE WINDOW IS BatShipDesignWnd-family painted by the repaint whose frame
      base is 0x4e6f8 (`mov ebp,esp` at 0x4e6fd, `sub esp,0xf4` +
      `sub ebp,0x82` at 0x4e705). tSHIPYARD-6 landed its COST/STAT readout half
      (docs/re/_wip_tSHIPYARD6.md F1..F6) — start from that file, not from a
      fresh walk. tSHIPYARD-2 landed the hull selector; tSHIPYARD-3 F1..F11 the
      grid lattice/pick/paint/place/remove/redesign/rail-gate.
  (2) The chooser's records are the same record-array family as the rail:
      start at the repaint's record loop and identify which record TYPE renders
      the dropdown vs the list, the way tABIL-USE-2 did for ABILITYWIN
      (record TYPE byte selects the painter branch — docs/re/_wip_tABILUSE2.md
      W1..W6 is the method that worked there).
  (3) METHOD WARNING (re-proven twice): LINEAR objdump DESYNCS in this code
      family — use scripts/tSHIPYARD2_disasm.py (recursive descent,
      RANGE="0xLO 0xHI") or scripts/tSHIPYARD5_disasm_range.py for single sites.
      PY=/home/hrethric/tools/revenv/bin/python (plain python3 lacks capstone).
  (4) If a seam needs LIVE RAM, DO NOT fund a capture: the rig is down pending
      D41 (docs/DECISIONS.md:1175, no USER answer) and the scripted-mouse
      capture class is budget-spent (REFUTED-ROUTES.md:465-467). Bank the
      static law + name the seam.
CONCURRENT-WRITER HAZARD (measured 2026-12-08, still live): a second hermes
session clobbered STATE.md at 14:47:59. Write STATE.md and COMMIT IN THE
SAME BREATH, then verify with
`git show HEAD:docs/STATE.md | grep tSHIPYARD-4b` — if gone, re-apply and commit
again. See docs/BLOCKED.md.

## QUEUE (flat — one row per task; the row under NEXT ACTION is the assignment)
## Standing rule: user-reported defects outrank offline census work. Superseded
## queue rows are DELETED, never nested below the live one — git history is the
## archive (nesting is what grew STATE.md to 925 KB). Finished-work history:
## docs/LANDED-ARCHIVE.md — grep it there, not in STATE.md.
(BLOCKED-ON-USER, do not spend an iteration on it) design persistence / the
    campaign save writer: D40 asks accept-refusal vs commission (DECISIONS.md
    :1163); tSHIPYARD-5 closed everything MEASURABLE about design persistence
    (name field law, slot charge dword round-trip) and the rest needs the
    writer, which needs that ruling.
(1) tSHIPYARD-6 RESIDUES (measured, deliberately NOT ported, no user report
    beyond the readout that shipped): the five STAT BARS (sums of gizmo
    +0x52/+0x56/+0x5e/+0x62/+0x66 via recalc 0x49acc — port-ready EXCEPT their X
    origin, which is the F6 caller-locals seam: walk repaint 0x4e6f8's CALLERS),
    and the readout's race-name prefix (index law measured, but Campaign has no
    species roster, campaign.cpp:2809). docs/re/_wip_tSHIPYARD6.md F4/F5/F6.
(2) tSYS2-DETAIL residue set (named seams only, no user report attached): the
    detail-panel item ART + grey-state 0x39b6c + row pitch, and the
    ship-detail k11 frame witness.
(3) BG2-A/B/C residues (named seams on the nebula ring, no user report): the
    per-scenario ring RNG is unpinnable from two observed tables, the
    per-capture yaw is in no banked save, the saved draw gate [win+0x504a] has
    no port analogue. Only worth a row if a future save bank contains a
    system-view-open state.
CLOSED — DO NOT RE-RUN: tSHIPYARD-6 (the design screen's COST/STAT readout —
see the LANDED block at the TOP of the block region and
docs/re/_wip_tSHIPYARD6.md F1..F6: COST = hull table {70,170,240,410} + the
gizmo Industry column, 76/76 gizmos x 4141 saves; BUILD-TIME = 0x47010 already
ported as statusDays; the five STAT bars are sums of gizmo +0x52/+0x56/+0x5e/
+0x62/+0x66 written by recalc 0x49acc; the readout's race-name arg is the
PLAYER'S OWN diplomacy-row byte, valid in 4141/4141 saves; the static string
pool is static.txt, CONFIRMING aicode.md 2h with 190/190 pointer deltas and
116/116 of the file's own `// N` comments — records are QUOTED AND MAY SPAN
LINES, which is why an earlier line-per-record parse disagreed 4 times. Its
MEASURED BUT DELIBERATELY NOT PORTED: the five stat bars (their X origin is
unresolved, F6) and the race-name prefix (Campaign has no species roster). The
one seam: the stat-row X origin [ebp+0xe] is a CALLER-LOCALS value with no
writer in repaint 0x4e6f8 — walk repaint CALLERS, not saves);
tSHIPYARD-5 (the design record's persistence + the
HULL-tile readout — see the LANDED block below and docs/re/_wip_tSHIPYARD5.md
F1..F6: slot stride is 7 not 9, slot +3..+6 is a CHARGE dword with exactly one
reader 0x4a6f9, +1..+2 has ZERO readers, the design name defaults to the
hull-class name DAT 0x78484+hull*0x14 and redesign 0x49838 re-copies it
unconditionally, the readout format is pool[0x281e] `%s "%s"%s`);
tSHIPYARD-2 (the hull selector — see the LANDED history and
docs/re/_wip_tSHIPYARD2.md F0..F10; it REFUTES tSHIPYARD-1's window-class
attribution, so do not re-walk 0x26b34 as the design window);
tSYS2-BG2 (D44 item 5 CLOSED AT MEASUREMENT + PORTED 2026-12-09 — background
galaxies/nebulae = nebulae.shp, kind-4 item producer 0x1d716..0x1d759 over the
9-record world table ds:0x4348d stride 13 (count WORD ds:0x43502 == 9 in
702/702 saves), world-anchored raw triple into 0x530b4 with NO star subtract,
same pinhole+focal as the star pass, appended to display list A which the frame
painter 0x1d85d draws BEFORE the star pass, scale 0x10000=1.0 every frame; ring
shape law r=1000 exact + integer-degree azimuth + DESCENDING order, height axis
resolved by the ring's own geometry (slot1 = depth-below-plane); pins
test_nebring_tsys2bg2.cpp mutation-caught 4/4, live witness 105
exact-palette px at the predicted anchor vs 0 in the control band, suite
865/0, docs/re/_wip_tSYS2BG2.md F1..F16); tSYS2-ROWCLICK (D44 item 6 CLOSED AT
MEASUREMENT + PORTED 2026-12-09 — detail-mode button suppression is
PARENT-BOUNDED, not whole-rail: the 8 BatModeWnd console records (y>=403) sit
in the window fn 0x16420's detail repaint never touches, the 9 BatControlWnd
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