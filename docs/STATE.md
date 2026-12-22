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
updated: 2026-12-21T23:59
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
NEXT tSETUP-SCRIPT (Q12 in the old numbering — the LAST capture-free row in the
queue now that tDATA-COB-OPTIONAL landed 2026-12-21: one scripts/setup_data.sh
that ASKS for the folder holding the original game files (prompt, or $1),
locates ascend00/01/02.cob there (also accept them under a game/ subdir), runs
the EXISTING scripts/cob.py extract per archive into
<launch dir>/data/extracted/ascend00/ (etc — the D47 launch layout the game now
accepts; the .cob themselves are NOT copied, extracted output only, vendor data
stays out of the repo), verifies the 54/328/89 file counts (README §Supply your
own data), prints where it put things plus the one-line bare-launch command,
is idempotent (re-run refreshes) and NEVER writes into the source folder.
Reuse scripts/cob.py — gate.sh --portable already scripts the same extraction
from $ASCENDANCY_DATA (gate.sh:26-38), so the importer needs no new decoder.
CLOSE BAR (strict-close: measurement, not intent): a run of the script against
a scratch copy of the vendor dir must produce a tree the REAL BINARY boots from
with zero switches — reuse scripts/tDATACOB1_witness.sh's scratch shape (its
extracted-only leg already proves the destination layout is sufficient, so this
row's new proof is the SCRIPT producing it: counts 54/328/89, source dir
byte-unchanged before/after (checksum manifest), re-run idempotent, and a
zero-arg launch from the produced dir reaching the title screen). Do NOT
re-derive the launch law (docs/re/_wip_tDATACOB1.md).
ORDER RATIONALE: Q10/Q11 (fleet-list capture wish; BG2-B/C nebula-ring
residues + the D44 per-planet field-position law) and Q13 (mid-game "(N days)"
port-screen witness) are ALL CAPTURE-BLOCKED — the Dec-19 rig's time-limit died
~19:06 EST 2026-12-21 (dfsg binary, debugger attach impossible) and the ring is
snapshotted to work/r1/playcap/save-bank-20261221; standing up a new
dosbox-x-dbg rig is a multi-iteration task (reference instrument
scripts/tP9M3_music_session.py: MCP out-dial, cold-leg register reads at BP
fires), so an iteration that wants a rig must be DELIBERATELY sized for rig
standup and should say so in its own NEXT row. OQ-016's residue list is
EXHAUSTED (ledger line 269) and OQ-019 (per-ship design model) is
multi-iteration RE, not a one-iteration task. tSETUP-SCRIPT is therefore the
only row this iteration class can close.
## QUEUE (flat — one row per task; superseded rows DELETED, git history is
## the archive. Playtest-9 defect queue order = the ruling's own grouping;
## full per-row triage docs/re/_wip_tP9RULING1.md + ledger OQ-P9RULING.)
Q10 (CAPTURE-BLOCKED until a new rig exists) FLEET-LIST capture wish:
   tMSG45GESTURE legs (0x54b36 edx==5 hold-right on selected row; msg-0xc
   SHIFT+left) + one LIVE read of ds:0x9f100 (0x1c01-vs-0x1c02 selector
   0x33356, zero writers — nonzero => name its writer, else the 0x1c02 leg is
   dead code, flowmap-fleetlist F5; tNOTATION-1-AUDIT discharged the notation
   caution 2026-12-21: single absolute site, a READ, value 0x0 in 20/20
   saves) + tFLEETROWCLICK msg-4/5/0xc intake. Rides P9-SHIPGONE's click half.
Q11 (CAPTURE-BLOCKED until a new rig exists; save-scan route closed for good
   by tSYSVIEWBANK-1, 786/786 saves gate==0xffffffff) BG2-B/C nebula-ring
   residues: the per-capture camera yaw is in no save (BG2-B) and the kind-4
   draw gate OFF state has never been witnessed (BG2-C). PER-PLANET
   FIELD-POSITION LAW (D44 named seam) rides the same live-capture blocker.
Q12 (rides Q10/Q11's blocker, cheap when a rig exists) the tP9-RSHOVERETA
   residual: a MID-GAME port screen witness of the "(N days)" branch (rate >
   0) — the fresh-game state the port repro reaches has RESsum 0 so it can
   only ever show "(No Progress)"; the law itself is pinned + live-RAM
   cross-checked (docs/re/_wip_tP9RSHOVERETA.md F10/F11).
GUARDRAILS: RE tools run under /home/hrethric/tools/revenv/bin/python (capstone
lives there, not in the project .venv; the execute_code sandbox has NO
capstone). Derive H per save from the BDA scan and P0 from the window-class
vtable anchor (DS 0x5af0 entry0 == P0 + 0x2b3cc, entry1 == P0 + 0x30d08
selftest) — never hard-code. Do NOT mount the pristine game dir; scratch copies
only. No new affordances without a TRIGGER (D46). Ghidra headless is up on
127.0.0.1:8089. NOTATION LAW (docs/BLOCKED.md pitfall tNOTATION-1): never read
a data immediate out of work/ascend_restored.bin — decode from the SAVE's
runtime code bytes with scripts/tNOTATION1_field.py / tNOTATION1_writes.py /
tNOTATION1_sitetab.py (tP9MUSICCYCLE-PORT adds scripts/tP9MUSICPORT_decode.py
as the canonical pattern: BDA H + vtable-anchor P0 + capstone over the runtime
span). DEBUGGER LAW (docs/re/_wip_tP9MUSICCYCLE3.md F7): at a code-BP fire,
READ REGISTERS WHILE STOPPED (cold-leg protocol); the r299 hot-leg
resume_and_rearm chain races the CPU and banks live-EIP garbage.

CLOSED — DO NOT RE-RUN (flat index; detail lives in the named docs/re file
and the ledger row, git history holds the old prose): tP9-RSHOVERETA
(port SHIPPED 2026-12-21, OQ-P9RSHOVERETA CLOSED: hovering any UNOWNED
research circle draws its time-to-research (vendor gate 0x488ec = the row's
OWNED bit, NOT pane==studied — 0x486ab gates only the 'Current Project:'
header), days = FUN_00047010 verbatim (rate<=0 -> static #123 "(No Progress)";
else max(1,(rem-1)/rate+1) — the vendor NEVER renders "(0 days)"), rate =
FUN_00046de0 TRUNC((RESsum+1)^0.85) over the owner's planet RES words (the
fn's eax arg is ignored; the same shape as the tRS-V2w apply law, so the rate
shown IS the per-turn add); law doc docs/re/_wip_tP9RSHOVERETA.md F1-F12,
instrument scripts/tP9RSHOVERETA_decode.py + tP9RSHOVERETA_shot.sh (the
hover-true input is xsend `warp`, NOT the legacy click form); do NOT
re-derive); tP9-MUSICCYCLE-PORT
(port SHIPPED 2026-12-21, OQ-P9MUSICCYCLE CLOSED: the cycle law is
(tick+mouseX) MOD 5 — the "/5 mod 5" phrasing in older prose is a
mis-transcription of div-ecx remainder edx (audio.md S10, _wip_tP9MUSICPORT.md,
instrument scripts/tP9MUSICPORT_decode.py); port = musicCyclePick/pumpMusicCycle
in audio.{h,cpp} + campaign pump in ui.cpp, tune table vendor-index-aligned;
do NOT re-derive the law); tP9-MUSICCYCLE-3 capture (_wip_tP9MUSICCYCLE3.md + audio.md S9 — the music re-arm trigger is the stream-EOF leg 0x4fafd (4/4 stops, [esp+0x14]=P0+0x4fb02) and the mod-5 cadence law measured 4/4 at the play edge 0x54c7c; instrument scripts/tP9M3_music_session.py; do NOT re-run the capture); t631-ADVSPD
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

LANDED tDATA-COB-OPTIONAL 2026-12-21 (THE GAME NOW BOOTS FROM AN UNPACKED DATA
FOLDER ALONE — THE .cob ARCHIVES ARE OPTIONAL, AND THE MEASUREMENT THAT DECIDED
IT IS A CONSUMER CENSUS, NOT A BOOT TEST: NOTHING READS THE CONTAINERS AFTER
BOOT, SO REQUIRING THEM AT LAUNCH GUARDED A DEAD PATH WHILE REFUSING A PERFECTLY
COMPLETE USER DATA DIR). Law doc docs/re/_wip_tDATACOB1.md F1-F3.
- F1 CENSUS (the premise, measured before touching code): CobArchive has NO
  consumer outside formats/cob.* — the only reader is main.cpp loadGameData,
  whose GameData::archives is read solely by the boot report line (:697-699
  pre-change). Every PLAY-TIME reader opens dataRoot/extracted/...:
  buildCampaign (restree/planitem/gizmos/starstat/names/help+raceNN.dip,
  main.cpp:274-341), title.cpp (ascend01 art, ascend02 intro65a.flc), ui.cpp
  (ascend01 shape libs + shipdesign.h kDrydockLibDir =
  "extracted/ascend02/data"), audio.cpp (ascend00 soundfx.txt, ascend01
  .voc/.raw, ascend02 .raw), and the --flic/--fonts/--intro smokes (which
  already ran BEFORE loadGameData and were never archive-gated). The .bin
  cross-check is ascend02-side ONLY: scripts/cob.py list 2026-12-21 ->
  battle 50032 / beginnew 18424 / galactic 24688 / planet 83128 / ship 52072 /
  species 28768 / tutintro 9232 = 7/7 members in ascend02.cob, ZERO .bin
  members in ascend00.cob and ascend01.cob (so gate 4b's
  '(.bin tables parsed: 7)' stays true whenever ascend02.cob is present, and
  dataArchiveDir probes all three names for exactly that reason).
- PORT (USER-RULING role, same class as D47 tLAUNCH-0ARGS — the vendor is a DOS
  game launched from its own folder and always had its archives; nothing here
  claims vendor law): dataRootUsable = extracted/ascend00 IS A DIRECTORY,
  nothing else (launchpaths.cpp); new dataArchiveDir() REPORTS the container dir
  (root, or game/) or "" — reported, never required; LaunchPaths gains
  LaunchPaths::archives; loadGameData records a missing OR unparseable container
  in GameData::skipped and returns ok (a corrupt container degrades the
  cross-check, not the game); boot prints "archives: SKIPPED n of 3 (.cob
  containers are optional — everything playable reads extracted/)" + one
  "skipped <name>: <reason>" line each, then the unchanged count line; the D47
  launch line gained "archives <dir>|none (optional, cross-check skipped)".
  THE DEGRADE IS DELIBERATELY NOT SYMMETRIC: a dir with containers and NO
  extracted/ascend00 is still REFUSED, and the refusal text now names
  extracted/ascend00 ONLY (the old text blamed "the ascend00.cob archives",
  sending users to unpack containers they already had).
- WITNESS scripts/tDATACOB1_witness.sh PASS 2026-12-21 (real binary under Xvfb,
  scratch dir holding ONLY copied extracted/ascend00+01+02 — no container, no
  game/): "launch: data /tmp/tdatacob1/launch/data  saves ...  archives none
  (optional, cross-check skipped)  ui default-on", then "archives: SKIPPED 3 of
  3" naming all three, "archives: 0  (.bin tables parsed: 0)", "ui window
  640x480", "ui title art ok", "ui title exit: quit", ZERO "data load FAILED".
  Leg d (the cross-check is preserved, per the queue row): same dir +
  ascend02.cob ONLY -> "archives /tmp/.../data", "SKIPPED 2 of 3", "archives: 1
  89", "(.bin tables parsed: 7)". Leg e (control): --data <dir with
  ascend00.cob and no extracted/> exits non-zero naming extracted/ascend00 and
  NOT the archives.
- PINS test_launchpaths_tdatacob1.cpp x4 (extracted-only usable + archives
  empty; container dir reported incl. ascend02-only; --data override carries the
  field; containers-alone refused with the extracted-only reason; precedence and
  the tLAUNCH-0ARGS saves law unchanged) + test_launchpaths_tlaunch0args.cpp
  INVERTED at its old pin "extracted/ present but the .cob pair missing is ALSO
  unusable — loadGameData needs the archives" (that premise is what this task
  refutes; the inversion is annotated in place). SUITE 1096/0. GATE_EXIT=0 full
  run, and gate 4b's own '(.bin tables parsed: 7)' on the full-data tree is
  unchanged. NEW GATE STAGE 4b-2: an extracted-only tree (symlinked, no
  container) must BOOT AND PLAY (--ui --resume --campaign 3 --autoplay -> "ui ok:
  turn 3") with the skip warning present and no "data load FAILED", AND a
  container-only dir must still be refused by name — the law is guarded in both
  directions. MUTATION CHECK: restoring the old conjunctive usability rule -> 10
  unit failures; silencing the skip warning -> the witness fails at leg (b).
- LEDGER: OQ-DATA-COB-OPTIONAL CLOSED AT MEASUREMENT (docs/OPEN-QUESTIONS.md
  row added this iteration; the ledger's OQ-016/OQ-019 open set is untouched,
  LEDGER AUDIT OK + LEDGER INDEX OK). README §Supply your own data + --help now
  state the optional-container law in user terms; CHANGELOG entry under
  2026-12-21. NO OPEN RESIDUE in this row: tSETUP-SCRIPT (the one-command
  unpacker that PRODUCES this layout) is the next queue row, not a residue.

LANDED tP9-RSHOVERETA 2026-12-21 (HOVERING A RESEARCH CIRCLE NOW SHOWS THAT
TECH'S TIME-TO-RESEARCH, AND A STALLED PROJECT READS "(No Progress)" INSTEAD
OF "(0 days)" — OQ-P9RSHOVERETA CLOSED AT MEASUREMENT, THE PORT SHIPPED, AND
THE RATE LAW'S FORM CORRECTED FROM THE INSTRUCTION STREAM: THE DISPLAY RATE IS
TRUNC((RESsum+1)^0.85) COMPUTED LIVE FROM THE PLANET TABLE, NOT THE LAST
TURN'S BUCKET). Code: rewrite/src/ui/researchview.{h,cpp} researchDaysLine ->
FUN_00047010 verbatim (int,int; rate<=0 -> "(No Progress)" = the 0xffff arm;
else max(1,(rem-1)/rate+1); the "(0 days)" port default is GONE — the vendor
never renders it); rewrite/src/game/campaign.{h,cpp} researchRateFromResSum +
Campaign::researchRateForDisplay (FUN_00046de0); rewrite/src/ui/ui.cpp pane
gate paneRow==queued -> !paneOwned; rewrite/src/ui/indpopups.cpp PlRes rate
operand switched off techRate_. CHANGELOG line added (player terms).
- PORT-RUN REPRO FIRST (the assignment's own order): scripts/
  tP9RSHOVERETA_shot.sh boots the built binary under Xvfb (FRESHGAME 318,295
  -> BEGIN 566,422 -> dismiss 320,450 -> rail RESEARCH 553,223) and hovers
  with tools/xsend's `warp` mode — POINTER-ONLY, the only hover-true input
  here, since SDL rejects synthetic MotionNotify and re-reads the pointer
  after XWarpPointer (xsend.c D13). HARNESS TRAP BANKED: the LEGACY
  positional form `xsend title x y` is a CLICK, and the bottom-left corner
  40,460 is the t419 "Exit <ESC>" popup — repro attempt 1 quit the app at its
  first park (ui quit cause=sdl-window-close) before ever reaching research.
  Repro 2 result: the hover WORD works (ui research hover 6/-1/2 log lines),
  so the "trace the hover predicate" branch was REFUTED before any code was
  touched; the defect was the days-line GATE and the rate READING.
- THE GATE (live save 49.sav, scripts/tP9RSHOVERETA_decode.py): the pane's
  days line is gated at 0x488ec on the row's OWNED BIT
  (dword[row*75+0x2b678b]>>24 & (1<<race) — the same dword/bit the study-commit
  arm 0x47dd3..0x47de5 uses to refuse studying an owned row), NOT on
  pane==studied. The pane==studied compare at 0x486ab skips ONLY the 'Current
  Project:' header (+its y ramp 0x486c0..0x486e6). Pane row = hover ?? studied
  confirmed at 0x4862b..0x4866e (word[esp+0x134] studied, overridden by
  word[ebp+0x9db] hover). D46 roles: TRIGGER = the msg 7/8 hover word
  (_wip_t631RSHOVER F1/F1b, already ported); PREDICATE = 0x488ec; effect =
  PRESENTATION only, no state mutation on this path.
- THE RATE + SENTINEL (0x488f4..0x489b5 call setup, 0x47010 body, 0x46de0
  body): cost = word[row*75+0x2b6782] (the OQ-013 runtime cost), progress =
  word[0x2b84a0+race*2], rate = 0x46de0(race) — the fn's eax arg is IGNORED
  (0x46de8 overwrites it). 0x46de0 sums word[rec+0x46] over planets whose
  owner byte rec+0x57 matches (stride 0x7b, base 0x26d057, count
  dword[0x27c091]>>16), returns 0 when the sum is 0 (0x46e4c je), else
  TRUNC((sum+1)^0.85) (lea+1, push 0x3feb3333:0x33333333 = double 0.85
  struct-verified, fild, 0x78a90 -> 0x78954 Borland pow, 0x76e08 FPU RC =
  toward-zero, fistp) — the SAME shape as the tRS-V2w apply law
  researchProgressAdd, i.e. the rate SHOWN is the per-turn ADD. 0x46de0 has NO
  freeloader leg (the gov==2 +1 lives only in the bucket builder 0x46aec
  0x46b5b..0x46b77, dead in the shipped scenario). 0x47010: rate<=0 -> eax
  0xffff -> caller prints static #123 "(No Progress)"; else (rem-1) idiv rate
  (sar-sext == C++ truncation) +1, clamped >=1 at 0x47029; plural pair static
  #28 ""/#29 "s" chosen at 0x4895f. static.txt ids verified by "// N" marker
  index (28/29/122/123/124/125). The same 0x47010 is already pinned for the
  planet project box (planets-ui.md:917-924) — cross-confirmed, and the same
  0x46de0 feeds the PlRes indicator popup (_wip_tPLB2.md:83), so indpopups.cpp
  got the same rate fix.
- LIVE-RAM CROSS-CHECK (honest scope stated): applying the chain to the ring
  saves (data-index law guest-linear A -> mem[A+H], verified by the race name
  "Minion" at 0x2b6590+H and nplanets=145) gives race 0, 80 of 145 planets,
  RESsum 520 -> rate TRUNC(521^0.85)=203, studied row 59, cost 11760, progress
  4279 -> 37 days. The 20 ring files are distinct (distinct DS md5) but ONE
  game turn (identical studied/progress words) — one state sampled 20x, not 20
  witnesses, and no vendor SCREEN witness of "37" exists (the Dec-19 rig is
  dead). Screen witnesses exist for the OTHER arm: /tmp/rshovereta3
  hit_1_row6_at_400_240.png (hover an unqueued row -> "(No Progress)" where
  the pre-fix pane showed NO line) and 02_queued.png (queued row 2 ->
  "(No Progress)", pre-fix "(0 days)").
- MUTATION TESTS: the FIRST pin set SURVIVED removing the 0x47029 clamp
  (honest negative — with rem >= -rate the expression never goes below 1, so
  the clamp arm was unpinned); the pin was strengthened with rem=-15/-10 at
  rate=10 (C++ truncation gives 0 pre-clamp) and the re-mutation then FAILS 2
  checks. The rate-law mutation (researchRateFromResSum -> resSum+1, i.e. the
  old raw-bucket reading) FAILS 5 checks. Restored: suite 1092 tests, 0
  failed; gate ALL CHECKS PASS (milestone 6); ledger_audit + ledger_index_check
  OK (open stays OQ-016/OQ-019 — P9-RSHOVERETA is a Playtest-9 ruling row, not
  an OQ-0xx row).
- QUEUE: Q11 (tDATA-COB-OPTIONAL + tSETUP-SCRIPT) is now the NEXT ACTION and
  was VERIFIED still accurate against the code before being handed on
  (rewrite/src/game/launchpaths.cpp:21-22 usable() requires ascend00.cob at
  the data root or under game/, and the searched-path error text names it at
  :60). Q10/Q12 stay CAPTURE-BLOCKED (Dec-19 rig dead). NEW Q13 queued: a
  mid-game PORT screen witness of the "(N days)" branch — a fresh campaign's
  RESsum is 0 so the repro can only ever exercise the "(No Progress)" arm; the
  rate>0 arm has unit pins + the live-RAM cross-check but no screen witness.
- LAW DOC: docs/re/_wip_tP9RSHOVERETA.md F1-F12 (F1 harness facts, F2 the
  hover word works, F3 the defect, F4 the gate, F5 the days leg, F6 0x47010,
  F7 0x46de0, F8 pre-fix witness, F9 integer shape, F10 live-RAM cross-check,
  F11 the shipped fix + witnesses, F12 mutation tests).

LANDED tP9-MUSICCYCLE-PORT 2026-12-21 (THE IN-GAME MUSIC NOW CYCLES TUNES LIKE
THE ORIGINAL — OQ-P9MUSICCYCLE CLOSED AT MEASUREMENT, THE PORT SHIPPED, AND
THE LAW'S FORM WAS CORRECTED FROM THE INSTRUCTION STREAM: THE PICK IS
(tick+mouseX) MOD 5, NOT "/5 mod 5"). Code: rewrite/src/ui/audio.{h,cpp}
(musicCyclePick law + playTuneOnce + beginCampaignMusic + pumpMusicCycle),
campaign pump call in ui.cpp, trackNames() vendor-index-aligned to 8 entries,
intro cue table now uses the vendor's own TUNEIDs 6/7; pins
test_musiccycle_tp9musicport.cpp; CHANGELOG line added.
- FORM SETTLEMENT (the two control docs disagreed; the bytes arbitrated):
  scripts/tP9MUSICPORT_decode.py decodes the pick leg from the SAVE's runtime
  bytes (save 47.sav, H=0x88, P0=0x1bf450, canonical BDA+vtable derivation):
  0x54c44 tick / 0x54c49 mouseX / 0x54c54 add / 0x54c56 xor edx,edx / 0x54c58
  div 5 — the CANDIDATE IS THE REMAINDER EDX (0x54c60 mov esi,edx); the
  quotient in eax is DEAD (overwritten at 0x54c5a). Law = (tick+mouseX) MOD 5;
  repeat branch 0x54c67..0x54c72 (last+1) sdiv 5. Witnesses agree: mod-5 4/4,
  /5-then-mod-5 3/4 (misses tick 51298 -> played 3). docs/re/audio.md S10.
- THREE-ARM PICK CHAIN (S10.1, decoded 0x54bf4..0x54c74): request==-1 -> tune
  0; request set + guard[req*28+obj+0x392]==0 -> MOD-5 LAW; guard!=0 -> replay
  last. MEASURED 120/120 saves: request==last always, guard 0x0 for all 29
  tune records — campaign play is ALWAYS on the mod-5 arm; other arms named
  residues. playTuneOnce has NO same-tune no-op (vendor 0x4f86c always
  re-opens: 0x4f8c2 close, 0x4f8ea stop helper, 0x4f99b store -1).
- PLAY-ONCE PROVEN (S10.2): re-arm intervals == tune byte length at 22050 B/s
  on two independent tunes (theme04 146.6 s vs 14423 ticks; theme03 156.3 vs
  15353; 98.3+-0.1 ticks/s both) -> the port's EOF edge is !Mix_PlayingMusic()
  after a loops-0 play (verified SDL2_mixer 2.8.1 dummy driver: loops=0 stops
  at the end, loops=-1 never does — /tmp probe banked in _wip F5). Port tick
  = SDL_GetTicks()*98/1000 (phase-only effect, named residue).
- PORT SHAPE: beginCampaignMusic re-issues the current tune as a SINGLE play
  (SDL2_mixer cannot de-loop a playing tune — one audible restart at the
  title->campaign boundary, NAMED residue; the witness shows theme00 ran
  UNBROKEN across the transition and EOFed at its full 371.5 s at tick 36872);
  pumpMusicCycle mirrors the vendor block ORDER (pick block 0x54ba8 BEFORE
  service block 0x54cbb — pick only when armed, service arms for the NEXT
  pass = the measured 1-pass re-arm->re-play latency); playMusic()=playTune(0)
  is GONE; title keeps looping theme00 (S6.6 unchanged); vendor state 6/7/13
  pick suppression (0x54bd0/0x54bdc/0x54be2/0x54bee) unmapped in the port,
  named residue.
- PINS: 4 banked witnesses verbatim; mouseX-sensitivity pins that FAIL under
  the /5 mis-transcription; repeat branch incl 4->0 wrap; domain +
  never-repeat sweep; headless state machine; campaign-entry law (armed flag +
  tune unchanged). MUTATION 5/5 KILLED (quotient-not-remainder 38 fails,
  repeat->cand 1506, modulus-4 39, service-never-arms 2, begin-arms-while-
  playing 2 — the last needed the entry-law pin added this iteration). Suite
  1091 tests 0 failed; gate green.
- TABLE CHANGE RIPPLE (all updated + green): trackNames 3->8 entries index-
  aligned to vendor TUNEIDs (theme00..04, victory [alignment only, no caller],
  intro00, intro01 — music.txt line i+1 == data\<name>.raw pinned line-by-line
  in audio_music_tune_table_law); audio_tuneid_zero_based_t440 legs 2/3 now
  check indices 6/7 and cues {20, 6, -1}/{988, 7, -1}; audio_tune_switch_law's
  out-of-range probe now tracks trackNames().size() (index 3 IS a tune now).
- SITTING CHECK (loop contract): live-timeline.jsonl grew after the last
  commit but r1_t85g_sitting re-run shows NO new sitting (45227 rows, nothing
  new after t=1335; tail is the same idle t=1086 game).
- NEXT: tP9-RSHOVERETA (Q9, the only capture-free row left; the Dec-19 rig's
  time-limit died ~19:06 EST 2026-12-21, dfsg binary no debugger, ring
  snapshotted to save-bank-20261221 — Q10/Q12 wait for a new scratch
  dosbox-x-dbg rig).

---
# Finished-work history lives in docs/LANDED-ARCHIVE.md; grep it there,
# not in STATE.md. This file keeps only the 10 most recent LANDED blocks (rotation law:
# docs/TASK_CONTRACT.txt step (c); guard: scripts/gate.sh size check).

LANDED tP9MUSICCYCLE-3 2026-12-21 (THE MUSIC RE-ARM TRIGGER AND THE MOD-5
CADENCE LAW ARE WITNESSED LIVE — OQ-P9MUSICCYCLE's two evidence gaps are
CLOSED; the only work left on that row is the port itself, now NEXT above).
Witness run work/r1/tP9M3-20261221-172031 (instrument
scripts/tP9M3_music_session.py on the r299 debugger harness, scratch dosbox-x-dbg
copy, production-parity nosound=false, 8 stops banked over ~25 min of idle
campaign play). DERIVATION docs/re/_wip_tP9MUSICCYCLE3.md (F1-F8); LAW
docs/re/audio.md S9. PROVED: (1) RE-ARM TRIGGER — code BP at 0x4f9d2 (the only
in-play writer of obj+0x227) fired 4x; at EVERY stop [esp+0x14] = 0x20ef52 =
P0+0x4fb02, the return address of the call at 0x4fafd = the stream-service EOF
leg (read 0x20b44 returns 0 -> close 0x20a7c -> stop helper 0x4f9bc), and
obj+0x227 == -1 immediately before each store. The other five legal callers of
0x4f9bc never fired in idle play. D46 chain complete: TRIGGER read()==0 edge
0x4faee -> PREDICATE pump gate 0x54bc3 -> RESOLVER 0x4f9d2 + auto-pick
0x54c7c/0x54c81. No player input. (2) CADENCE LAW measured 4/4 at the play edge
(BP 0x54c7c, edx = chosen tune before the 0x54c81 store): played ==
(tick+mouseX)/5 mod 5 whenever != last (0->4, 4->3, 3->4, 4->3; mouseX parked
320 == 0 mod 5), each play 1-2 ticks after its re-arm — EOF->re-arm->pick->play
end-to-end. Period = tune length (~14400 ticks), NOT a timer. HONEST RESIDUE:
the (last+1) mod 5 repeat branch 0/4 direct witnesses (static-cited only,
0x54c67..0x54c72). RIG DECISION (the early decision the assignment demanded):
the production rig (pid 832745) runs the dfsg dosbox with NO debugger — attach
was impossible, so the save ring was snapshotted to work/r1/playcap/
save-bank-20261221 (20 saves, newest 53.sav) and capture moved to a scratch
dosbox-x-dbg relaunch loop (scripts/tP9M3_relaunch.sh; BREAK entry is a
per-attempt lottery, attempt 4 won). TOOL LESSON (banked in
_wip_tP9MUSICCYCLE3.md F7): at a code-BP fire READ REGISTERS WHILE STOPPED
(cold-leg protocol) — the r299 hot-leg resume_and_rearm chain races the CPU and
banks live-EIP garbage. The production rig self-terminates tonight ~19:06 EST
(-time-limit 172800); any future capture must relaunch a scratch rig.
LANDED tNOTATION-1-AUDIT 2026-12-21 (THE RESTORED-IMAGE NOTATION BUG IS BOUNDED,
AND IT COST US ONE RETRACTED CLAIM: THE FLEET-ROW ART SLOT HAS A WRITER)

WHAT WAS ASKED: audit the five census scripts named in pitfall tNOTATION-1 and
triage every ledger claim with the signature "field X reads 0 in N/N saves AND
no absolute-address writer exists", because that signature is the bug's
fingerprint and could have invalidated CLOSED rows. Full evidence:
docs/re/_wip_tNOTATION1AUDIT.md (F1-F6); pitfall amended in docs/BLOCKED.md.

PROVED (all from the SAVE's runtime code bytes, never the restored image):
1. THE SPLIT, MEASURED (save 55.sav, H=0x88, P0=0x1bf450; 4726 absolute-form
   sites in [0x14bb0,0x82bb0)): 4224 KEPT (89.4%) / 449 RELOCATED (9.6%, 214
   distinct DS fields) / 53 anomaly. Proof pair reproduced exactly (0x54c1e
   KEPT vs 0x54c5a/0x54c81 RELOCATED at the same DS 0x6a54).
2. BLAST-RADIUS BOUND: every relocated site has a true DS < 0x82bb0 (range
   0x17f..0x9c54). The bug HIDES sites, never invents them — high-DS
   zero-readings cannot be false positives. This is what makes the triage safe.
3. SECOND DEFECT: the restored image cannot be linearly disassembled at all —
   a walk lands on 4592 sites and MISSES known-real ones (0x47dcd, 0x54c1e)
   because r1_restore_sites.py rewrites aligned u32s inside instruction bodies.
4. THIRD DEFECT (independent of notation): r1_t106/t107 enumerate SIB with
   scale=00/index=100 only, so they cannot emit [base+index+disp] — they missed
   9 of 27 writers to +0x1c0, and the 9 missed ARE the relation-matrix cell
   writes (0x4562f/0x45641 among them). diplomacy.md S13's "both methods return
   the SAME site set" is corrected in place; the S13 LAW STANDS (objdump leg
   found them; OQ-023 closed on a live observation, not on the enumerator).
5. VERDICTS: all five suspect scripts' banked claims SURVIVE. The four
   [reg+disp] censuses were never exposed to the notation bug (a [base+disp]
   disp is a record field offset, never relocated); r1_t108's absolute claims
   re-derived clean (ds:0x7458e: exactly 2 stores, 0x21aa0/0x52cc6; all 277
   sites KEPT-notation). Ledger triage: DS 0x9f100 NOTATION-SAFE (exactly one
   absolute site, 0x33356, a READ; zero writers is real — Q10's caution
   discharged); DS 0xa200c STRENGTHENED (zero absolute references at all,
   0x0 in 20/20 saves); OQ-023/OQ-024 closures STAND (re-derived: +0x54 has 23
   record writes, all six 0xFF clearers + activator 0x38b26 present).
6. THE RETRACTION: "Writer of 0x895c2: ZERO direct writers" (_wip_t434.md,
   echoed ships.md, _wip_tFLEETROW1.md) was the bug biting for real — 0x895c2
   is PAYLOAD notation for DS 0x6a12, which HAS a writer: 0x51db7 `mov word
   ptr [0x248a12], ax` in fn 0x51b68, ax = WORD[race*2 + 0x2b1d60] from race
   byte BYTE [0x2b658e]. Measured 100 saves / 5 banks: DS 0x6fd60 table =
   [14,15,16,17,18,19,20] for indices 0..6 in 100/100; race byte 0 in 100/100
   -> slot 14 = DATA\SMSHIP19.SHP, exactly the witnessed value. The fleet-row
   per-race mapping is now CITED, not inferred. Siblings 0x6a14/0x6a16
   (planets.shp/suns.shp slot globals, 0xffff = not-yet-loaded) closed too.
7. The other 33 high-DS citations in docs/re are float/string constants cited
   in payload notation; every sampled one reads the SAME VALUE at both
   addresses, so no conclusion changes. (Exception noted in the doc: 0x895dc's
   value came from runtime; label wrong, value right.)

TOOLS SHIPPED (the durable product; all decode from save runtime bytes):
scripts/tNOTATION1_map.py (whole-span notation census, --reloc-list hazard
set), tNOTATION1_sitetab.py (per-site KEPT/RELOCATED table ->
work/tNOTATION1_sites.tsv), tNOTATION1_writes.py (runtime [base+disp] write
census, no opcode enumeration, esp stack slots reported separately — NEW
AUTHORITY for "no writer" claims), tNOTATION1_field.py (per-DS-field writer
census + value across all saves).

LEDGER: no row closed or reopened. OQ-022/023/024 annotated with their audit
verdicts (all closures stand). Queue: Q10's tNOTATION-1 caution DISCHARGED.
Gate: see commit. Rig note: dosbox pid 832745 still one continuous sitting at
turn 1086, ~5 h left on its 48 h time-limit — NEXT ACTION is time-boxed to it.
LANDED tP9MUSICCYCLE-2 2026-12-21 (THE VENDOR'S MUSIC PUMP IS THE WRITER AFTER
ALL — THE EARLIER "DORMANT" VERDICT WAS A COORDINATE-NOTATION BUG IN OUR OWN
CENSUS SCRIPT, AND THE SAME BUG MIS-ATTRIBUTED THE RACE-THEME HANDLER.)

WHAT WAS PROVEN (no rewrite/src change shipped; law banked docs/re/audio.md S8,
derivation docs/re/_wip_tP9MUSICCYCLE.md F9-F12, witnesses
scripts/tP9MUSIC2_runtime_disasm.py / tP9MUSIC2_writer_census.py /
tP9MUSIC2_census_fixed.py / tP9MUSIC2_rearm_census.py; tP9MUSICCYCLE_census.py's
bad constant corrected in place.)
1. THE NOTATION BUG. work/ascend_restored.bin holds data immediates in TWO
   notations: scripts/r1_restore_sites.py rewrites a loader-RELOCATED one into
   payload-file-offset notation (rv - P0; payload 0x82bb0 <-> DS 0) and leaves an
   unrelocated one as its link-time DS offset, and magnitude cannot separate them
   because DS offsets legitimately exceed 0x82bb0 (the pump's tick counter is DS
   0xa2044). Proof pair from the SAVE's runtime code bytes (P0 0x1bf450, H 0x88,
   anchored on the DS 0x5af0 window-class vtable): 0x54c1f restored
   `mov si,[0x6a54]` (pristine disp 0x6a54, unchanged) vs 0x54c5a `mov ax,` and
   0x54c81 `mov [..],si` restored as `[0x89604]` (pristine disp 0x6a54 in both) —
   runtime reads
   [0x248a54] at ALL THREE sites. One address, two renderings. Mapping 0x89604
   through linear = 0x242000 + a lands on 0x2cb604, a BSS hole that is zero in
   every save. Filed as docs/BLOCKED.md pitfall tNOTATION-1 with its failure
   signature ("field is 0 in N/N saves AND no absolute writer exists" = one bug,
   not two) and five suspect scripts.
2. THE PUMP IS THE WRITER (1304 saves, bias selftest PASS in all). DS 0x6a54 —
   the pump's last-tune word, reported yesterday as "0x89604, reads 0 in
   1304/1304" — has EXACTLY ONE store in the whole runtime code image: 0x54c81,
   right after the pump's play call 0x54c7c (absolute AND base-relative sweep of
   DS 0x6a40..0x6a80 found zero other stores). It equals the current tune
   WORD[obj+0x6fc] in 1184/1304 saves; the 120 exceptions are EXACTLY the
   state-id-13 saves, the one state the pump's own gate 0x54bd0 excludes. The
   F5 "unfindable writer" seam is void. TRIGGER is attributed: the main-loop
   pump itself (unconditional call from 0x217b3), not a player input.
3. THE RACE-THEME HANDLER IS 0x26f60, 120/120. Its index byte is DS 0x6775
   (runtime 0x248775), NOT the DS 0x89325 the restored image shows — same bug.
   With the corrected byte: idx == 2 and BYTE[DS 0x12e17 + 2*494] + 8 == 19 ==
   race11.raw in 120/120 state-13 saves. Handlers 0x2b414/0x2bee0 key on DS
   0x7458e, 0 in every save (their law would ask for tune 27; no save holds 27)
   — they never fired. Handler 0x5a85b is unreachable in captured play (zero
   static AND zero runtime-RAM pointers into its 0x5a6df..0x5a8c0 cluster).
4. STILL OPEN, HONESTLY: the re-arm edge. Static chain is complete (pump 0x54cea
   -> stream service 0x4fa54, guards obj+0x22b == 0 and obj+0x20b == -1 measured
   NON-exiting in 1304/1304 -> zero-length read 0x4faee -> stop helper 0x4f9bc at
   0x4fafd -> 0x4f9d2 stores obj+0x227 = 0 -> pump gate 0x54bc3 re-arms), but a
   10 s save ring cannot witness a stop lasting one pump pass (~33 ms at 29.25
   passes/s): all 20 live saves read obj+0x227 == -1 on BOTH sides of a real
   3->2 tune change (tick 13698404 -> 13699358), and the stream position reads
   51200/51200 before and after. Candidate writer set is CLOSED (0x4f9d2 inside
   the stop helper; 0x4ee65 audio-object reset reachable only from 0x4ee05; the
   stop helper's six callers — no other rel32 caller or runtime pointer exists).
   The mod-5 ORDER law stays static-cited (33/83 transitions predicted when
   evaluated at save time, expected since tick/mouseX are sampled long after the
   play). Per EVIDENCE-ROLE LAW D46 the port KEEPS playMusic() = playTune(0) and
   OQ-P9MUSICCYCLE stays OPEN; witness needed = BPLM write-watch on guest-linear
   0x248a54 and 0x2ba85f (queue Q8c).
WHY IT MATTERS: the same notation bug can silently invalidate any past census
that read a data immediate off the restored image — the next action audits the
five suspect scripts, because a CLOSED row resting on a poisoned zero-reading is
not a closed row.
GATE: bash scripts/gate.sh exit 0 (milestone 6, all checks pass); no rewrite/src
change, no CHANGELOG line (docs + analysis scripts only).


LANDED tP9-MUSICCYCLE 2026-12-21 (THE VENDOR'S IN-GAME MUSIC CYCLING IS
MEASURED AND ITS PUMP IS MAPPED — AND THE PUMP IS PROVABLY NOT WHAT CHANGES THE
TUNE, SO THE PORT KEEPS theme00 AND THE ROW STAYS OPEN.)

WHAT WAS PROVEN (no rewrite/src change shipped; law banked docs/re/audio.md S7,
derivation docs/re/_wip_tP9MUSICCYCLE.md F1-F8, witness
scripts/tP9MUSICCYCLE_census.py):
1. THE LEDGER ROW'S PREMISE WAS WRONG IN A USEFUL WAY: "the 0x4f9bc mute word"
   is not a word, it is the STOP-TUNE function (`cmp [obj+0x227],-1 / jne ret /
   call 0x686cf(handle)`, stores 0 to obj+0x227). FIELD LAW: obj+0x227 == -1
   means a tune is OPEN (0x4f99b stores -1 on play, 0x4f9bc stores 0 on stop) —
   that is the pollable playing-flag the task asked for.
2. THE PUMP EXISTS AND IS FULLY MAPPED (static, cited): a music block inside
   FUN_00054650, the per-main-loop-pass core pump (reached from 0x217b3 —
   flowmap-eventpopup.md:36). Predicates 0x54ba8 obj+0x223==-1, 0x54bb5
   obj+0x22b==0, 0x54bc3 obj+0x227==0 (no tune open), 0x54bd0 state id
   [core+0x4226]>>16 not in {6,7,13}; then an explicit-request leg (0x54bf4,
   request word DS 0x6a56, guard [req*28+DS 0x789ca]) or the AUTO-PICK leg
   0x54c33..0x54c72: candidate = ([0xa2044]tick + [0x484ec]mouse-X)/5 mod 5,
   and if candidate == WORD[0x89604] then (last+1) mod 5; RESOLVER 0x54c7c
   `mov eax,0x78638; call 0x4f86c`; 0x54c81 stores the played tune. ORDER LAW:
   pool = indices 0..4 == music.txt theme00..theme04, modulo tick+mouse-X with a
   no-immediate-repeat fallback — NOT a rotation, NOT a timer.
3. THE CYCLING IS REAL, MEASURED (1304 banked saves, bias selftest PASS in
   every save): WORD[obj+0x6fc] decoded through each save's OWN table holds SIX
   tunes — theme00 584, theme01 72, theme02 149, theme03 302, theme04 802,
   race11.raw 120; the live ring moved 4 -> 3 -> 2 inside ~30 s of wall time.
4. THE PUMP DID NOT DO IT (the iteration's real result): WORD[DS 0x89604], the
   pump's own last-tune word whose SOLE writer in the image is 0x54c82 (disp32
   scan `04 96 08 00` = exactly two refs, the read at 0x54c5c and that write),
   reads 0 in 1304/1304 saves while 1216 saves hold a NON-ZERO tune. Because
   DS 0x89604 is BSS (0x82bb0+0x89604 > image size 0x8cc83, zero-init), this
   proves the pump never played a non-zero tune and never advanced the tune; it
   cannot distinguish "never ran" from "ran once and played tune 0" — stated
   that way on purpose. Its request leg is inert 1304/1304 ([DS 0x6a56]==0 and
   guard[0]==0; the pump reads [0x6a52]>>16, i.e. the word at 0x6a56, NOT
   0x6a52 — a width trap this iteration fell into and corrected). And NO
   song-end detector exists anywhere: all six callers of 0x4f9bc are
   subtitle/movie teardowns (0x2ee61, 0x2f342, 0x2f3ee after a 64-channel ramp),
   the play helper's own pre-stop 0x4f8ea, or the pump's legs 0x4fafd/0x54ce3.
   Measured corollary: obj+0x227 == 0 in ONLY the 120 race11 saves, all at
   state id 13 — the one state the pump's own 0x54bd0 gate EXCLUDES.
5. EVERY WRITER OF THE CURRENT-TUNE FIELD: WORD[obj+0x6fc] is written only at
   0x4f9ab (inside play helper FUN_0004f86c) and 0x4fa33 (inside FUN_0004fa10,
   ZERO callers = DEAD). FUN_0004f86c's callers (Ghidra xrefs and an independent
   rel32 scan agree on 7): 0x2ee4b subtitle DIGITALMUSIC verb, 0x26f60/0x2b459/
   0x2bf60 window msg handlers playing BYTE[DS:0x12e17+idx*494]+8 (the +8 ==
   music.txt race00 offset law), 0x5a85b window handler on class word
   [esi+0xbf]==4, 0x4fa49 (dead), 0x54c7c the pump. NONE is tied to a witnessed
   input edge. OPEN SEAM, named not guessed: WORD[DS 0x6a54] mirrors the current
   tune in 1240/1304 saves yet its byte pattern `54 6a 00 00` occurs EXACTLY
   ONCE in image bytes (the pump's own read at 0x54c1e) — so its writer was
   inferred to be base-relative or a block copy. REFUTED THE SAME DAY by
   tP9MUSICCYCLE-2 (block above): the other references are there, written in
   payload-offset notation 0x89604, so the byte-pattern scan could not see them.
   The pump at 0x54c81 is the sole writer among (a) every absolute-notation
   store to [0x6a54] in the PRISTINE payload — 22 any-form refs resolve into DS
   0x6a40..0x6a60 and 0x54c81 is the only store, and (b) immediate-destination
   rep block copies: 164 rep sites exist, exactly one loads edi from an imm in
   DS 0x6a00..0x6a80 (0x5bdb8, edi=0x6a78, ecx=0xd, forward => covers
   [0x6a78,0x6aac), which does NOT reach 0x6a54). RESIDUAL, not excluded:
   computed addressing whose base register is loaded elsewhere (needs
   value-set analysis or a watchpoint). _wip F13; NOTE the capstone-5 trap —
   the rep prefix is folded into the mnemonic, so `mnemonic == "rep"` matches
   nothing and a first pass reported a false "0 block sites".
6. EVIDENCE-ROLE LAW (D46) APPLIED HONESTLY: TRIGGER UNKNOWN => no port.
   rewrite/src/ui/audio.{h,cpp} keeps playMusic() = playTune(0), which IS the
   measured fresh-game tune (584 saves). Porting the S7.2 modulo law now would
   invent a trigger — the d665f08f failure mode. OQ-P9MUSICCYCLE stays OPEN.
TOOLING: scripts/tP9MUSICCYCLE_census.py reads the tune state out of any bank of
save states (coordinate law linear = 0x242000 + ds_off, member offset = linear +
H, with an OQ-014 item-table bias selftest that must pass in every save — it
does, 1304/1304). Exit 0 = census complete, 1 = a tune id left the 0..28 table
bound, 2 = harness error.
GUARD FOR THE NEXT SESSION: two traps were hit and are banked. (a) The disasm's
data-segment immediates map to linear 0x242000+ds_off — the same law t440 used;
reading them at raw ds_off reads the CODE image and returns garbage that looks
plausible. (b) A width trap: [0x6a52]>>16 is the word at 0x6a56. Verify a
DS-relative read against a known-value table (the OQ-014 item table at DS
0x73e40 decodes IND@0=1 / REQUIRES@+5=0xFF) before believing any census.
gate exit and ledger audits: see the commit body.

LANDED tP9-SAVETITLE 2026-12-21 (THE TITLE SCREEN'S SAVE BUTTON NOW SAVES THE
LIVE GAME, AND THE SAVE/LOAD SCREENS PAINT THE MEASURED VENDOR CHROME — THE
D34 "SAVE GAME BUTTON DOES NOTHING" DEFECT IS CLOSED, WITNESSED LIVE.)

WHAT SHIPPED (rewrite/src, suite 1087/0, gate exit 0, live witness
scripts/tP9SAVETITLE_witness.sh ALL LEGS PASS on the built binary):
1. TRIGGER->PREDICATE->RESOLVER chain complete for title SAVE. TRIGGER: the
   title SAVE button (windows.txt SAVE SENDMESSAGE 1 / SENDPARAM1 2, rect
   159,400-477,430) -> bootClick "save" -> runLoadScreen(saveMode=true).
   PREDICATE: a live campaign must exist — main.cpp arms liveForTitle ONLY
   after the eject break (mutation: arming before the break FAILS
   test main_arms_live_save_writer_only_on_eject). RESOLVER: the existing
   writeCampaignSave via a saveWriter std::function handed into
   runLoadScreen; a pick writes slot NN.sav (witnessed 01.sav 34712 bytes,
   CSAV magic, day = live turn) and returns BootState::Campaign — help
   savescr's "goes to the Galactic Display".
2. COLD-TITLE LAW: with no game entered, the SAVE screen LISTS the real
   .sav files (listSaveSlots, same list as the load screen) but carries no
   writer, so a pick refuses with the named reason "no game in progress to
   save (tP9-SAVETITLE cold-title refusal)" and writes NOTHING (witness:
   stub 01.sav still 4 bytes after the click). The cold-lists-real-files
   law is an ANALOGY from the load screen, NAMED as such — the vendor's
   cold-title SAVE screen was never witnessed; that ledger cell stays
   UNKNOWN even though the row closed on the port behaviour.
3. MEASURED CHROME (docs/re/_wip_tP9SAVETITLE.md W5-W8; the "mineral-frame
   SHAPEFRAME art" premise was REFUTED by tTITLE_w W4/W6 — there is no
   frame art on this screen). runLoadScreen paints, both modes: mode band
   LOADSCREEN rect (7,7)-(632,37) — SAVE red pal115 (142,0,0), LOAD green
   pal16 (0,85,40); body flat navy pal242 (12,32,48); margins the map
   Markov texture law at the SAME pixel columns; rows pitch 86 height 68
   cap 5, tops 46/132/218/304/390 (LOADLIST (7,46)-(632,472), last row ends
   458, no clipping). The +40 y-offset in the banked screenshots is a
   CAPTURE ARTIFACT, not a paint offset (W7). Rows 473..479 were never
   captured — the t426 bottom chrome band there is a NAMED extrapolation.
   Witness LEG1b asserts the pixels: (300,22)=(142,0,0) save / (0,85,40)
   load, (300,200)=(12,32,48) body, margin column x0..6 non-black.
4. The open line gained "backdrop=none" so the tTITLE-LOAD-ART gate pin
   (never paint 4loadgam.shp) keeps guarding BOTH modes; gate.sh's refusal
   grep follows the new named reason. runLoadScreen's chrome texture is
   built ONCE per open (t417b statusPerimTex pattern) and destroyed on
   every return path.

TESTS: rewrite/tests/test_savetitle_tp9savetitle.cpp (3 tests) — all three
mutation-caught (arm-before-break, missing-resume-return, pitch drift 86->39
fails 14 tests). Pins updated to the measured law: test_menulaw_t387 row
geometry (pitch 39 was the old INVENTED value), test_launchpaths_tlaunch0args
cap 10->kLoadRowCap=5, test_windowcount_tWIN1 arg-count (runTitleScreen
gained the liveCampaign param after windowIn).

LANDED tP9-SHIPBUILD-B3 2026-12-21 (THE DESIGN SCREEN'S PANELS GO BLACK AND
THE NAME BOX CARRIES THE RACE FLAG — THE THIRD PAINT LEG OF FUN_0004e6fc WAS
NEVER PORTED; ALL THREE B3 HALVES CLOSED, THE SHIPBUILDER TRIO IS DONE.)
- WHAT RAN: static RE of FUN_0004e6fc prologue fills + the [win+0xbd] leg
  (0x4eae3..0x4ec84) + pixel witnesses on the NATIVE t253 shot + port +
  mutation pins. docs/re/_wip_tP9SHIPB3.md W1-W9. No live capture needed
  (W0: the playcap dir is ONE continuous sitting since Dec 19, no new sitting
  began after the B1/B2 commits, so r1_t85g_sitting was not owed).
- THE THREE LEGS (all PRESENTATION; D46 satisfied — the [win+0xbd] writers
  0x4dfd6/0x4e458/0x4e517 are dirty-flag stores cleared by the paint leg
  itself, not player inputs; the port repaints wholesale): (1) PROLOGUE FILLS
  0x4e745/0x4e787 push 0 -> 0x5e940 = PALETTE INDEX 0 = black (the fill
  helper's stack arg is the palette index, disasm-confirmed: rect struct at
  [ebp+8], colour = pushed arg at [ebp+0xc]) over RIGHT COLUMN
  {330,114..476,472} and HULL-CELL BOX {7,345..329,472}, FIRST every pass,
  under everything; (2) NAME-BOX {7,7..304,102} black fill 0x4eb1f; (3) THE
  RACE FLAG 0x4eb39 -> 0x53dd8/0x53e58: raceflag.shp (slot [0x6fd84]=32,
  t427) record = player race byte ds:0x7458e, blitted at rect+(3,3)=(10,10);
  rec0 decodes (port shp.h law) 15x25 bbox(0,0) WITH its own pal-19 outline
  + 0xf2 interior + pal 10..13 glyph — witness native t253: pal-19 outline
  columns EXACTLY x10/24 y10/34. NO separate frame draw (t426's cosmos
  plaque frame is that screen's compositing, not this leg's).
- RAMP LAW CORRECTED vs t427 F4: 0x53e58 rewrites palette slots 15..19 :=
  B,B-1..B-4 with B=(4*BYTE[0x12e18+0x1ee*race]+0x13)&0xff (the shl 2 at
  0x53e89 t427 missed); rec0's glyph uses 10..13+f2+13, OUTSIDE the ramp
  window, so the witness is ramp-identity INDEPENDENT of the race byte;
  tinting for records that DO use 15..19 stays named seam T427-D.
- WITNESS LAW OF THE DAY: the t688 composite's original half is +-6 px off
  (its name-text ink centre measures 149.1 vs the tSTYLEBLOCK-pinned 155.5)
  — for PIXEL ANCHORS use the NATIVE work/screens/t253/design2_defenses_game
  .png (640x480, no scaling); the composite is fine for WHICH-box questions.
  My first flag-anchor read (+2,+0) came from the composite and was WRONG;
  the exact-palette census on the native shot settled it at (10,10) ==
  rect+(3,3) with bbox (0,0).
- PORT: shipdesign.h kDesignRightColBox/kDesignHullBox/kDesignNameBox/
  kDesignFlagX/Y; ui.cpp fills the two prologue rects black right after the
  8shipdes.tmp frame blit, and fills the name box + blits raceflagLib
  [playerSpecies] at (10,10) immediately before the readout text (vendor
  pass order W9). Suite 1084/0; pins tests/test_designblack_tp9shipb3.cpp x2
  (law + wiring/order); MUTATION-CAUGHT three ways (flag x 10->12 -> 3 fails;
  name-box block disabled -> 4 fails; rightcol y0 0x72->0x73 -> 2 fails;
  restored 1084/0). CHANGELOG line added.
- LEDGER: P9-SHIPBUILD B3 CLOSED AT MEASUREMENT + PORTED — the trio (B1/B2/
  B3) is now fully closed; the row's "B3 site ... vendor law unread" stale
  notes deleted. NEXT: Q7 tP9-SAVETITLE (the only remaining no-capture,
  no-fresh-RE row).
LANDED tP9-SHIPBUILD-B2 2026-12-21 (THE DESIGN SCREEN'S MIDDLE-TOP BOX SHOWS
THE SELECTED DEVICE — ART AND NAME. THE LEG WAS NEVER PORTED; THE TRIGGER
ALREADY WAS.)
- WHAT RAN: static RE of the SHIPDESSCREEN paint leg 0x4e940..0x4ea3c + pixel
  witness on the banked original screenshot + port + mutation pins.
  docs/re/_wip_tP9SHIPB2.md W1-W8. No live capture needed.
- THE LEG (PRESENTATION-only, so D46 needs no new TRIGGER): sits BETWEEN the
  hull-grid loop (ends 0x4e93b) and the drydock viewport (0x4ea3f), bracketed
  by clip-set 0x55208 / clip-restore 0x55240. PREDICATE 0x4e94b
  `cmp BYTE [win+0xbb],-1 / je`. TRIGGER reused from tSHIPYARD-3 F8/F9 (not
  re-derived): SELECT-CHANGE msg 0x1c01 -> handler 0x4ddaf writes
  byte[win+0xbb] = gizlist[idx].byte 0xcb. The port ALREADY had this edge
  (designSelGizmo, ui.cpp:290, written by the ported 0x4e5e4 auto-select-
  first-row law and by the rail row click ui.cpp:1948) — B2 was a missing
  DRAW, not a missing input edge, which is why no affordance audit moved.
- THREE EFFECTS, all measured: (1) FILL rect {315,7}-{476,105} with palette
  index 0xf2 (0x4e983 push 0xf2 -> 0x5e940); game.pal[0xf2] raw (3,8,12) ->
  (12,32,48), and the witness box fill measures EXACTLY (12,32,48).
  (2) ICON blit 0x5caac(struct, gizmos payload, [win+0xbb], 80, 0x3a) ->
  composed origin (x0+80+bbox.left, y0+58+bbox.top) per the 5caac.c anchor+
  signed-bbox law. (3) NAME text 0x2fb38 flags 0x42 y-param 3 = horizontally
  CENTRED in the rect at y0+3 (flag census of 0x2fb38: 0x80/0x10/0x1/0x4/0x8/
  2/0x20 — bit 0x40 is tested NOWHERE in the function, so the placement legs
  this call exercises are the same ones the already-calibrated tSTYLEBLOCK
  readout call exercises at flags 0x2; the placement law BORROWS that
  calibration rather than deriving 0x40 — NAMED, NOT CLOSED).
- WITNESS, measured not eyeballed (scratchpad/t688-shipbuilder-rewrite-vs-
  original.png, 1540x583, gutter x≈783 — NOT the naive 770 half-split; right
  half = the original). Icon ink bbox maps to guest x 358.5..427.1
  y 34.5..83.1 against the composed origin 362/32 for gizmo 28 (bbox L-33
  T-33 R34 B15). HONEST LIMIT, pinned in the test: gizmo 28's bbox is
  near-symmetric, so the vendor anchor (x0+80,y0+58)+bbox and a naive "centre
  the sprite in the box" COINCIDE on this witness — the static immediates 80 /
  0x3a are the primary evidence and only a gizmo asymmetric in y would
  discriminate. Do not cite this witness as proof of the anchor form.
- CLIP: 0x55208 is a VALIDATED clip setter (loads [eax+0x3006]/[eax+0x300a],
  calls 0x5b732, asserts via 0x2a428 file 0x4ab line 0x2cf0 on an EMPTY
  intersection) — which rect it installs is NOT derived (caller arg registers
  at 0x4e940 untraced). The port clips icon+name to the BOX: a conservative
  reading, observationally identical for all 76 gizmos.shp records (max bbox
  70x52 at record 20, L=-34 T=-36, lands 361..430 x 29..80 inside). NAMED,
  NOT CLOSED.
- COORDINATE-SPACE FACT worth keeping: the box rect's y 7..105 lies ABOVE the
  SHIPDESSCREEN windows.txt rect (7,114..476,472) yet the witness shows it
  drawn — so this paint's coordinates are SCREEN-absolute and the window's
  windows.txt Y0 is NOT the paint clip. The category buttons (y 7..76) and the
  GIZLIST (y 86..471) are in the same space; every SHIPDESSCREEN child sits
  above the parent's stated Y0. Saves the next session on this screen from
  rejecting a correct rect.
- PORT: shipdesign.h gains kSelDeviceBox/kSelDeviceIconDx 80/kSelDeviceIconDy
  0x3a/selDeviceNameX/kSelDeviceNameY/kSelDeviceFillPal 0xf2; ui.cpp paints
  the leg between the grid loop and the drydock leg IN THE VENDOR'S ORDER,
  gated on designSelGizmo >= 0, clipped to the box. Suite 1082/0; pins
  tests/test_seldevice_tp9shipb2.cpp x2 (law + source-anchor wiring);
  MUTATION-CAUGHT both ways (kSelDeviceIconDy 0x3a->0x50 -> 4 failures;
  disabling the whole leg -> the wiring pin fails; both restored 1082/0).
- TWO SELF-CORRECTIONS worth keeping, both caught before landing: (a) I first
  wrote a pin claiming the witness DISCRIMINATED the anchor law from naive
  centring — the arithmetic says the two COINCIDE; the pin now states the
  coincidence. (b) I first wrote selDeviceNameX with an invented `-2` padding
  term read off 0x2fc42; the shipped tSTYLEBLOCK-calibrated centring is the
  one that matches, so the invented term was dropped. Lesson: a flag bit the
  function never tests cannot license new arithmetic.
- LEDGER: P9-SHIPBUILD B2 CLOSED AT MEASUREMENT + PORTED; B3 is the only
  remaining sub-row of the shipbuilder trio and is the next NEXT ACTION.
