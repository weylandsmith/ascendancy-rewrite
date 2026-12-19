# tSHIPYARD-5-SAVE (2026-12-19) — the campaign save writer (D40 ruling)

D40 (docs/DECISIONS.md, USER RULING 2026-12-19 11:03:45): "ADJ D40 save writer =
commission-save-writer". The save screen's row-click must do what the vendor's
own help text says it does. (The earlier file `_wip_tSHIPYARD5.md` is the
2026-12-09 design-record task; its F4 "THE PORT SIDE: THERE IS NO CAMPAIGN
WRITER AT ALL (the real blocker)" is exactly what this iteration closes.)

## F1 TRIGGER -> PREDICATE -> RESOLVER chain for the save-screen pick (cited)
- TRIGGER: windows.txt SAVE button `SENDMESSAGE 1 / SENDPARAM1 2` -> state 2
  (docs/re/boot.md LAW 1, windows.txt L104-152; help id "savescr" payload
  0x846da, adjacent to the slot template "%02d.sav" at 0x846f5). LOADLIST
  (TYPE 10, PARENT LOADSCREEN, STATE "3 2 4 15", rect (7,46)-(632,472)) is ONE
  window serving save (state 2) and load (state 4) — same cite.
- PREDICATE + RESOLVER: `help savescr` (extracted/ascend00/help.txt L732-734,
  read verbatim 2026-12-19): "The Save Game Screen allows you to load
  previously saved games. Clicking on an entry will save the current game in
  that slot, and take you to the Galactic Display." => the pick WRITES the
  slot and TRANSITIONS to the map. The vendor's byte-level save FORMAT is NOT
  ported (F2).
- The t382 refusal posture is kept ONLY where no writer is installed (a caller
  with no live campaign): the pick prints the reason, never silently eaten.

## F2 FORMAT — the PORT's own format, not the vendor's RESUME.GAM
docs/REFUTED-ROUTES.md / docs/re/savegame.md: the vendor resume store was never
written by us; native .SAV reading is Observer-side only. So the writer
serialises the PORT's Campaign ("CSAV" magic, version 1). NOT vendor-compatible
and says so in its own header. The one vendor-shaped field: the FIRST u32 at
offset 0 is the campaign turn ("day"), because the port's own slot lister reads
u32@0 as the day (ui/menulaw.h SaveSlot / Observer::rawDay law) — the save
screen's "Day N" row becomes real. Atomic write: path+".tmp" then rename, so a
reader can never observe a half-written slot (the read-side counterpart is the
t366/t369 <4-bytes-TORN law already in listSaveSlots).
UNMEASURED, NAMED (new open row OQ-SAVESLOTS): the vendor SAVE-screen SLOT
COUNT. The row-pitch law (30 tall, pitch 39 — the RACE_1..RACE_7 census,
ui/menulaw.h kLoadRowH/kLoadRowPitch) inside LOADLIST (7,46)-(632,472) fits
(472-46+1)/39 = 10 rows; the port caps the save-mode list at 10 (frame
capacity, NOT a measurement) and shows the virtual slot "01.sav" (the vendor's
own "%02d.sav" slot template, payload 0x846f5) when the dir holds no files, so
the help text "clicking on an entry will save" is never a lie. The DOSBox
autosave ring 41..60 (docs/re/r1-savestate.md) is the EMULATOR's ring, not the
game's, and is NOT evidence for the in-game count.

## F3 STATE INVENTORY (campaign.h private set, enumerated 2026-12-19)
cfg_ (incl. TerrainTables), galaxy_ (stars incl. planet names + lanes incl.
connector flag — NOT regenerated from the seed: a save must restore the EXACT
galaxy even if mapgen changes), rng_ (std::mt19937 via its stream operators),
the five LCG streams (worldLcg_, homeLcg_, colonLcg_, orbitArtLcg_, visLcg_),
specOf_, owner_, planets_ (every PlanetState field incl. the pending build pair
pendingItem/pendingCell/pendingHullClass/pendingDesignSlots/pendingDesignFilled,
buildAcc, cellClasses/cellAutomated, governor), ownedTech/seenTech, res/ind_/
queuedTech/techProgress/techRate_, dbgRes_, autoResearch_, fleet_/orbiters_
(incl. designSlots/designFilled/designName/orderTarget/orbitStar/orbitCell),
dipState_ (+ a fingerprint of the aiDip_ values so a restore with DIFFERENT
.dip tables refuses instead of guessing), homeStar_/homeOrbit_, colonOrbit_/
colonOrbitSet_/colonTerrain_, orbitArt_, war_, attacked_, fortify_,
invModules_, ability_/charge_/doublePower_/sapActive_/invincible_/laneBlock_/
fleetDamage_, laneVis_/starLaneVis_/starSelVis_, noticeStar_, labNoticeSeen_,
firstShipNoticeDone_, Nowner_, turn_, victory_, events_, and the t365 bridge
blob (ShipSim ship records + LCG state + draw count + turn + driveAddend + the
engagement census).
NOT serialized, by law:
  * scoreStars_ — DERIVED, recomputed at the end of every advance() (t284 law);
    a restored campaign carries 0 exactly like a fresh one (pin P4).
  * tree_/items_/gizmos_ — table POINTERS; a restore borrows the caller's
    tables and the header's (techCount,itemCount,gizmoCount,dipCount) guard
    REFUSES a mismatch by name instead of misreading.
  * the bridge's designs_/slotMap_ — re-derived from the caller's gizmo table
    at the next engagement (resetShipRecord wipes BOTH records at every
    resolveEngagement, campaign_fleet_bridge.cpp), so they are engagement-
    scoped, not save-scoped.
ABI guard: the header carries sizeof(Ship)/sizeof(SimLane)/sizeof(BridgeEngFact)
and the reader refuses a mismatch by name; static_assert(is_trivially_copyable)
on every raw-imaged struct.

## F4 WIRING
- game/camsave.{h,cpp}: writeCampaignSave(camp, path, err) /
  loadCampaignSave(path, tables, err) (returns unique_ptr<Campaign>; the LOAD
  SCREEN's import leg stays the next queue row — D40 commissions the writer).
  Campaign gains three friends (writeCampaignStateInto, readCampaignStateFrom,
  campaignStateEqualForTest) — the only writers of Campaign state outside the
  class. CampaignFleetBridge gains SaveBlob saveBlob()/restoreBlob(); ShipSim
  gains restoreShips/setSimState/driveAddend()/starCount()/laneCount() (the
  blob refuses non-empty stars/lanes — the campaign bridge creates none).
- ui_internal.h runLoadScreen gains a writer callback
  `bool(slotName, std::string* why)`; saveMode + writer: a row pick WRITES and
  returns the index; saveMode + NO writer: the t382 refusal with the reason.
- ui/menulaw.{h,cpp}: saveSlotList (the F2 slot-list law) + saveSlotPath
  (empty dir -> empty path -> the writer refuses with the named reason
  "no saves dir (pass --saves DIR)"; tLAUNCH-0ARGS owns the default dir).
- title.cpp BootState::Save: writer installed from previewCamp + savesDir;
  pick >= 0 -> BootState::Campaign (help savescr's "take you to the Galactic
  Display"); Esc -> Title; SDL_QUIT -> Quit. Never routes through Quit on a
  successful save.
- ui.cpp Alt-S: same writer over the live campaign; closing the screen returns
  to the map (the Galactic Display leg is where the player already is).
- gate.sh 4c-c: the SAVE pick must now WRITE ('ui save wrote 01.sav' + the
  0x43534156 'CSAV' magic at offset 4) and land the player in the campaign;
  the RESUME tail still reaches "ui ok: turn 1".

## F5 PINS (tests/test_savewriter_tshipyard5.cpp, REQUIRE_DATA)
P1 round-trip equality on a scripted 30-turn FFA campaign: every serialized
   field equal after save->bytes->load (campaignStateEqualForTest walks the
   SAME inventory as the writer; includes the six RNG streams, the pending
   build pair, the orbiters' design fields, and the bridge blob — combat has
   run by turn 30 so the blob is non-empty).
P2 ADVANCE PARITY: A advances N+1; B advances N, saves, reloads, advances 1 ->
   the two campaigns are state-equal afterwards. This is the pin that would
   catch a DROPPED stream or a dropped counter (a missing LCG stream diverges
   the post-advance state; the equality helper compares the streams directly
   too).
P3 refusal law: truncated file / bad magic / wrong version / foreign first-u32
   -> refused with a named reason; nothing written to disk on a failed write
   (tmp cleaned); a save from campaign A refused by campaign B's table guard
   only on a REAL mismatch (same tables -> accepted).
P4 derived-state law: scoreStars_ is NOT restored (0 after load; equals the
   straight-run campaign's value after one more advance, which recomputes it).
P5 the save-slot list law: empty dir -> the single virtual "01.sav"; >10
   on-disk slots cap at the 10-row frame capacity; saveSlotPath refuses an
   empty dir with the empty path.

## F5 RESULT 2026-12-19 — the writer SHIPPED (game layer), pins green
Implemented as rewrite/src/game/camsave.{h,cpp} (+ ShipSim/CampaignFleetBridge
SaveBlob accessors, + campaign.h friend decls). Test file shipped as
tests/test_camsave_tshipyard5.cpp (P1 round-trip equality after 12 advances,
P2 advance-parity save->reload->advance == straight-run, P3 day-at-offset-0 +
CSAV magic, P4 refusals named (foreign magic / truncated body / torn <4 B),
P5 atomic write leaves no .tmp sibling). Suite 1063 tests, 0 failed
(5 new, zero regressions); gate ALL CHECKS PASS (milestone=6).
DEVIATIONS FROM THE PLAN ABOVE, MEASURED:
- P5 as first drafted (slot-list law) was NOT implemented this iteration;
  the shipped P5 is the atomic tmp+rename law. The slot-list law (empty dir
  -> virtual "01.sav", 10-row cap) remains with the UI wiring.
- std::pair<int,uint32_t> is NOT trivially_copyable in libstdc++ 14
  (conditional copy-assign; measured with a 4-line probe, g++ 14.2.0) — the
  ShipSim focus blob uses a POD FocusPair{int,uint32_t} instead. static_assert
  in camsave.cpp keeps every memcpy-leg type honest.
- THE PIN THAT EARNED ITS KEEP (P2): the first writer DROPPED contacted_
  (the owner×owner receive-leg ledger, campaign.h:1971). Round-trip equality
  (P1) PASSED anyway — contacted_ only changes behaviour through the
  visibility phase's `continue` at campaign.cpp:3489, which SKIPS
  shareLaneVision/shareStarVision visNext() draws; after 6 more advances the
  restored campaign's visLcg_ had diverged. Lesson banked: an equality pin on
  the save instant is blind to RNG-state fields that only change DRAW COUNTS;
  the advance-parity pin is what catches them. The inventory audit that found
  it: parse campaign.h's private members, diff against the names camsave.cpp
  mentions — one real miss (contacted_), 13 local-variable false positives.
- Reader shadowing bug caught by the P1 crash (SIGSEGV seedVisibility): the
  per-star planet-count read reused the outer `u`, so the lane count read the
  LAST star's planet count. Fixed with a distinct `pu` in both the body reader
  and the ctor peek (camsave.cpp).
- The ctor's `abilities` argument only seeds ability_[i+1] (campaign.cpp:339-
  344, the sole use), so the restore passes an EMPTY vector and readBody
  overwrites ability_ from the file — no prefix-scan peek needed (a first
  draft that scanned for it was reverted).
- Writer/reader are ONE file (camsave.cpp) walking the SAME inventory; the
  equality helper walks it a third time — a field dropped by the writer fails
  P1 by name. scoreStars_ is the one DELIBERATE omission (t284 derived-state
  law): P2's extra advance recomputes it.
NOT WIRED YET (next task): the title-screen SAVE pick still prints the t382
refusal (title.cpp BootState::Save; gate.sh:690 asserts that very string).
The title loop has no live Campaign — the wiring needs the in-game save path
(Galactic Display -> save screen) or hand the title loop a live campaign, and
gate 4c-c must then be updated to expect 'ui save wrote' + CSAV magic. The
LOAD pick can already restore via loadCampaignSave (the reader is shipped).
