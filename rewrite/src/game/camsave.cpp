// SPDX-License-Identifier: GPL-3.0-or-later
// tSHIPYARD-5-SAVE (D40 ruling 2026-12-19, docs/re/_wip_tSHIPYARD5SAVE.md):
// the campaign save WRITER and its reader. The format is the PORT's own
// ('CSAV'); the vendor RESUME.GAM store is a REFUTED route (docs/REFUTED-
// ROUTES.md; docs/re/savegame.md — never written by us, read-only Observer
// side). Field order below IS the format; writer and reader are the two
// halves of this one file so they cannot drift apart silently, and the
// equality helper (campaignStateEqual) walks the SAME inventory — a field
// the writer drops makes the round-trip pin fail by name.
#include "game/camsave.h"

#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <type_traits>

#include "game/campaign_fleet_bridge.h"

namespace ascend::game {
namespace fs = std::filesystem;

// Raw-image fields must be trivially copyable for the memcpy pod() legs.
static_assert(std::is_trivially_copyable<Ship>::value,
              "ShipSim::Ship must stay trivially copyable for the save blob");
static_assert(std::is_trivially_copyable<SimLane>::value,
              "SimLane must stay trivially copyable for the save blob");
static_assert(std::is_trivially_copyable<CampaignFleetBridge::EngFact>::value,
              "EngFact must stay trivially copyable for the save blob");
static_assert(std::is_trivially_copyable<ShipSim::FocusPair>::value,
              "focus pair must stay trivially copyable for the save blob");

namespace {

// Little-endian writer mirroring CampaignSaveReader (which is in the header).
class Writer {
  public:
    void u8(uint8_t v) { b_.push_back(v); }
    void u32(uint32_t v) {
        for (int i = 0; i < 4; i++) b_.push_back(uint8_t((v >> (8 * i)) & 0xff));
    }
    void i32(int v) { u32(static_cast<uint32_t>(v)); }
    void u64(uint64_t v) {
        for (int i = 0; i < 8; i++) b_.push_back(uint8_t((v >> (8 * i)) & 0xff));
    }
    void dbl(double d) {
        uint64_t u;
        std::memcpy(&u, &d, 8);  // IEEE-754 bit image, exact round-trip
        u64(u);
    }
    void f32(float f) {
        uint32_t u;
        std::memcpy(&u, &f, 4);  // IEEE-754 bit image, exact round-trip
        u32(u);
    }
    void boolean(bool v) { u8(v ? 1 : 0); }
    void str(const std::string& s) {
        u32(static_cast<uint32_t>(s.size()));
        b_.insert(b_.end(), s.begin(), s.end());
    }
    template <class T>
    void pod(const T& v) {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&v);
        b_.insert(b_.end(), p, p + sizeof(T));
    }
    template <class T>
    void podVec(const std::vector<T>& v) {
        u32(static_cast<uint32_t>(v.size()));
        for (const T& e : v) pod(e);
    }
    void i32Vec(const std::vector<int>& v) {
        u32(static_cast<uint32_t>(v.size()));
        for (int e : v) i32(e);
    }
    void u8Vec(const std::vector<uint8_t>& v) {
        u32(static_cast<uint32_t>(v.size()));
        b_.insert(b_.end(), v.begin(), v.end());
    }
    void charVec(const std::vector<char>& v) {
        u32(static_cast<uint32_t>(v.size()));
        for (char c : v) u8(static_cast<uint8_t>(c));
    }
    void boolVec(const std::vector<bool>& v) {
        u32(static_cast<uint32_t>(v.size()));
        for (bool b : v) boolean(b);
    }
    void dblVec(const std::vector<double>& v) {
        u32(static_cast<uint32_t>(v.size()));
        for (double d : v) dbl(d);
    }
    // std::mt19937: [rand.req] guarantees operator<</>> round-trip of the full
    // state; the text form is stored verbatim as a length-prefixed blob.
    void rng(const std::mt19937& r) {
        std::ostringstream os;
        os << r;
        str(os.str());
    }
    std::vector<uint8_t> take() { return std::move(b_); }

  private:
    std::vector<uint8_t> b_;
};

// FNV-1a over the dip-file identity (values + display name + ability token):
// a campaign's AI behaviour indexes these, so a restore against a DIFFERENT
// dip set must refuse rather than misbehave silently.
uint64_t dipFingerprint(const std::vector<DipFile>& dip) {
    uint64_t h = 0xcbf29ce484222325ull;
    auto mix = [&h](uint64_t v) {
        for (int i = 0; i < 8; i++) {
            h ^= (v >> (i * 8)) & 0xffu;
            h *= 0x100000001b3ull;
        }
    };
    auto mixStr = [&mix](const std::string& s) {
        mix(static_cast<uint64_t>(s.size()));
        for (unsigned char c : s) mix(c);
    };
    mix(static_cast<uint64_t>(dip.size()));
    for (const DipFile& d : dip) {
        const DipValues& v = d.values;
        mix(static_cast<uint64_t>(v.acceptAlliance));
        mix(static_cast<uint64_t>(v.acceptPeace));
        mix(static_cast<uint64_t>(v.breakAlliance));
        mix(static_cast<uint64_t>(v.declareWar));
        mix(static_cast<uint64_t>(v.proposeAlliance));
        mix(static_cast<uint64_t>(v.proposePeace));
        mix(static_cast<uint64_t>(v.shipPatience));
        mix(static_cast<uint64_t>(v.startAttitude));
        mix(v.hasOscillation ? 1ull : 0ull);
        mix(static_cast<uint64_t>(v.bioMaxNegative));
        mix(static_cast<uint64_t>(v.bioMaxPositive));
        mix(static_cast<uint64_t>(v.bioPeriod));
        mix(static_cast<uint64_t>(v.bioSinX));
        mix(static_cast<uint64_t>(v.bioSinHalfX));
        mix(static_cast<uint64_t>(v.bioSinTwiceX));
        mix(static_cast<uint64_t>(v.negPlayerTurns));
        mixStr(d.displayName);
        mixStr(d.abilityToken);
    }
    return h;
}

// ---- field-by-field body (writer and reader read like each other) ---------
// THE FIELD ORDER IS THE FORMAT. scoreStars_ is deliberately ABSENT: derived
// state, recomputed at the end of every advance() (t284 law, campaign.h) — a
// restored campaign carries 0 exactly like a fresh one (pin P4).

void writePlanet(Writer& w, const PlanetState& p) {
    w.dbl(p.pop);
    w.i32(p.capBase);
    w.i32(p.surfaceCells);
    w.i32Vec(p.cellClasses);
    w.i32(p.growthBoom);
    w.i32(p.growthCounter);
    w.u8(static_cast<uint8_t>(p.freePopEdge));
    w.i32(p.emergencyStamp);
    w.i32(p.digQueuedOrDone);
    w.i32Vec(p.items);
    w.i32Vec(p.itemCells);
    w.charVec(p.cellAutomated);
    w.i32(p.pendingItem);
    w.i32(p.pendingCell);
    w.i32(p.pendingHullClass);
    for (uint8_t s : p.pendingDesignSlots) w.u8(s);
    w.i32(p.pendingDesignFilled);
    // tP10-SHIPNAME (kSaveVersion 4): the typed ship name rides the queue
    // pair mid-build (the vendor's record holds it at [rec+0x34] across the
    // kind 1->3 flip; the port's record is born at completion, so the queue
    // pair must carry it across a save).
    w.u8(p.pendingDesignNamed ? 1 : 0);
    w.str(p.pendingDesignName);
    w.i32(p.buildAcc);
    w.i32(p.terrainRow);
    w.i32(p.governor);
}

void writeShip(Writer& w, const ShipInTransit& s) {
    w.i32(s.owner);
    w.i32(s.from);
    w.i32(s.target);
    w.i32(s.birthTurn);
    w.i32(s.hullClass);
    w.i32(s.orbitStar);
    w.i32(s.orbitCell);
    // tQ11-SHIPARM-PORT: the field position triple (vendor +0x9e/+0xa2/+0xa6)
    // — the system view draws the ship from these, so a save that dropped
    // them would teleport every in-system ship to the star on restore.
    // Format version 2 -> 3 with this field (the reader refuses a mismatched
    // version, the tP9-NOBUILDPOPUP precedent).
    w.f32(s.posX);
    w.f32(s.posY);
    w.f32(s.posZ);
    for (uint8_t b : s.designSlots) w.u8(b);
    w.i32(s.designFilled);
    w.str(s.designName);
    w.i32(s.orderTarget);
}

void writeEvent(Writer& w, const CampaignEvent& e) {
    w.i32(e.turn);
    w.str(e.text);
    w.i32(e.star);
    w.i32(e.topic);
    w.i32(e.item);
    // tP9-NOBUILDPOPUP: the topic-17 new-ship notice carries the hull class
    // the vendor's handler 0x2ad76 reads off the ship record (+0xaa) for the
    // popup's ship-art shape slot. Format version bumped 1 -> 2 with this
    // field (the reader below refuses a mismatched version).
    w.i32(e.shipClass);
}

}  // namespace  (byte helpers above; the inventory walks below are
// Campaign FRIENDS (campaign.h) and must live at ascend::game scope —
// an anonymous-namespace definition would not match the friend decl.)

bool writeCampaignState(const Campaign& c, std::vector<uint8_t>* out) {
    Writer w;
    // ---- header (offsets documented in camsave.h) ----
    w.u32(static_cast<uint32_t>(c.turn_));  // u32@0 = the slot "day"
    w.u32(kSaveMagic);
    w.u32(kSaveVersion);
    w.u32(static_cast<uint32_t>(sizeof(Ship)));
    w.u32(static_cast<uint32_t>(sizeof(SimLane)));
    w.u32(static_cast<uint32_t>(sizeof(CampaignFleetBridge::EngFact)));
    w.u32(static_cast<uint32_t>(c.tree_ ? c.tree_->all().size() : 0));
    w.u32(static_cast<uint32_t>(c.items_ ? c.items_->size() : 0));
    w.u32(static_cast<uint32_t>(c.gizmos_ ? c.gizmos_->size() : 0));
    w.u32(static_cast<uint32_t>(c.aiDip_.size()));
    w.u64(dipFingerprint(c.aiDip_));
    w.u32(0);  // flags (bit0 reserved; topology refusal never reaches disk)
    // ---- config + galaxy ----
    w.u32(c.cfg_.seed);
    w.boolean(c.cfg_.freeForAll);
    w.i32(c.cfg_.aiCount);
    w.i32(c.cfg_.starCount);
    w.dbl(c.cfg_.initialPop);
    w.i32(c.cfg_.playerSpecies);
    w.i32(c.cfg_.govByte);
    for (int i = 0; i < 11; i++)
        for (int j = 0; j < 4; j++) w.i32(c.cfg_.terrain.weights[i][j]);
    for (int i = 0; i < 5; i++) w.i32(c.cfg_.terrain.surfaceBySize[i]);
    w.i32(c.cfg_.terrain.popGrowth);
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 15; j++) w.i32(c.cfg_.terrain.rowOffset[i][j]);
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 15; j++) w.i32(c.cfg_.terrain.rowWidth[i][j]);
    w.i32(c.galaxy_.seed);
    w.u32(static_cast<uint32_t>(c.galaxy_.stars.size()));
    for (const Star& st : c.galaxy_.stars) {
        w.i32(st.id); w.i32(st.x); w.i32(st.y); w.i32(st.z); w.i32(st.type);
        w.str(st.name);
        w.u32(static_cast<uint32_t>(st.planets.size()));
        for (const Planet& pl : st.planets) { w.i32(pl.index); w.str(pl.name); }
    }
    w.u32(static_cast<uint32_t>(c.galaxy_.lanes.size()));
    for (const Lane& l : c.galaxy_.lanes) {
        w.i32(l.a); w.i32(l.b); w.boolean(l.connector);
    }
    // ---- the SIX RNG streams (STATE: a resumed campaign must draw the same
    // next values — pin P2 (advance parity) fails if any is dropped) ----
    w.rng(c.rng_);
    w.u32(c.worldLcg_);
    w.u32(c.homeLcg_);
    w.u32(c.colonLcg_);
    w.u32(c.orbitArtLcg_);
    w.u32(c.shipPosLcg_);  // tQ11-SHIPARM-PORT arrival-placement stream (v3)
    w.u32(c.visLcg_);
    // ---- roster / ownership / planets ----
    w.i32Vec(c.specOf_);
    w.i32Vec(c.owner_);
    w.u32(static_cast<uint32_t>(c.planets_.size()));
    for (const PlanetState& p : c.planets_) writePlanet(w, p);
    // ---- research / economy ----
    w.u32(static_cast<uint32_t>(c.ownedTech.size()));
    for (const auto& v : c.ownedTech) w.boolVec(v);
    w.u32(static_cast<uint32_t>(c.seenTech.size()));
    for (const auto& v : c.seenTech) w.boolVec(v);
    w.dblVec(c.res);
    w.dblVec(c.ind_);
    w.i32Vec(c.queuedTech);
    w.dblVec(c.techProgress);
    w.dblVec(c.techRate_);
    w.boolean(c.dbgRes_);
    w.boolean(c.autoResearch_);
    // ---- fleets (kind-4/5 analogs and kind-3 orbiters stay SEPARATE: the
    // 0x1d6bb system-list filter law, campaign.h ShipInTransit note) ----
    w.u32(static_cast<uint32_t>(c.fleet_.size()));
    for (const ShipInTransit& s : c.fleet_) writeShip(w, s);
    w.u32(static_cast<uint32_t>(c.orbiters_.size()));
    for (const ShipInTransit& s : c.orbiters_) writeShip(w, s);
    // ---- diplomacy / abilities ----
    w.u32(static_cast<uint32_t>(c.dipState_.size()));
    for (const DipPolicyState& d : c.dipState_) {
        w.boolean(d.atWar); w.boolean(d.allied); w.i32(d.attitude);
    }    // contacted_ (owner x owner receive-leg ledger, campaign.h:1971) is NOT
    // decorative: visibilityPhase skips the shareLaneVision/shareStarVision
    // draw for already-contacted pairs (campaign.cpp:3489 `continue`), so a
    // save that dropped it restored a campaign that DREW DIFFERENTLY — the
    // P2 advance-parity pin caught exactly this (visLcg_ divergence).
    w.charVec(c.contacted_);

    w.u32(static_cast<uint32_t>(c.ability_.size()));
    for (SpeciesAbility a : c.ability_) w.i32(static_cast<int>(a));
    w.i32Vec(c.charge_);
    w.charVec(c.doublePower_);
    w.charVec(c.sapActive_);
    w.charVec(c.invincible_);
    w.charVec(c.laneBlock_);
    w.i32Vec(c.fleetDamage_);
    // ---- home / colonisation seeds ----
    w.i32Vec(c.homeStar_);
    w.i32Vec(c.homeOrbit_);
    w.i32Vec(c.colonOrbit_);
    w.charVec(c.colonOrbitSet_);
    w.u32(static_cast<uint32_t>(c.colonTerrain_.size()));
    for (const auto& v : c.colonTerrain_) {
        w.u32(static_cast<uint32_t>(v.size()));
        for (const Campaign::OrbitTerrain& t : v) {
            w.i32(t.rich); w.i32(t.temperate); w.i32(t.barren);
        }
    }
    w.u32(static_cast<uint32_t>(c.orbitArt_.size()));
    for (const auto& v : c.orbitArt_) w.i32Vec(v);
    // ---- war / per-star marks ----
    w.charVec(c.war_);
    w.u8Vec(c.attacked_);
    w.i32Vec(c.fortify_);
    w.i32Vec(c.invModules_);
    // ---- visibility (OQ-026) ----
    w.i32Vec(c.laneVis_);
    w.charVec(c.starLaneVis_);
    w.charVec(c.starSelVis_);
    // ---- latches / counters ----
    w.charVec(c.noticeStar_);
    w.u8(static_cast<uint8_t>(c.labNoticeSeen_));
    w.u8(static_cast<uint8_t>(c.firstShipNoticeDone_));
    w.i32(c.Nowner_);
    w.i32(c.turn_);
    // scoreStars_ DELIBERATELY ABSENT (derived state, t284 law — see header).
    w.i32(static_cast<int>(c.victory_));
    w.u32(static_cast<uint32_t>(c.events_.size()));
    for (const CampaignEvent& e : c.events_) writeEvent(w, e);
    // ---- t365 per-ship bridge blob (engagement-scoped state; designs_/
    // slotMap_ re-derive from the caller's gizmos.txt — see header) ----
    w.boolean(c.fleetSim_ != nullptr);
    if (c.fleetSim_) {
        const CampaignFleetBridge::SaveBlob b = c.fleetSim_->saveBlob();
        w.podVec(b.sim.ships);
        w.podVec(b.sim.focus);
        w.u32(b.sim.lcgState);
        w.i32(b.sim.turn);
        w.i32(b.sim.rngDraws);
        w.i32(b.sim.driveAddend);
        w.podVec(b.census);
        // Topology the format cannot carry must FAIL the write, never be
        // silently dropped: the campaign bridge creates no stars/lanes
        // (campaign_fleet_bridge.cpp never calls addStar/addLane), so a
        // non-empty blob here is a misuse, not a save.
        if (!b.sim.stars.empty() || !b.sim.lanes.empty()) return false;
    }
    // tP10-LANEBLOCK-PORT TAIL: the [lane+0x23] bit-1 blocked-lane marker,
    // appended AFTER the bridge blob with NO kSaveVersion bump (the F2
    // lesson: a bump refuses every existing save). Old readers ignore the
    // tail (they never assert trailing bytes); new readers treat a missing
    // tail as all-open (readCampaignStateInto's remaining()>0 read).
    w.charVec(c.laneClosed_);
    *out = w.take();
    return true;
}

// Reader-side twin of writeCampaignState. Every read goes through
// CampaignSaveReader, which latches a named reason on the first short read;
// the function returns false at the first failure and the caller discards the
// half-built campaign (in.ok() then carries the reason).
bool readCampaignStateInto(Campaign& c, CampaignSaveReader& in,
                           std::string* err) {
    // The read order mirrors writeCampaignState EXACTLY.
    uint32_t u; int i; double d; bool b; std::string s;
    if (!in.u32(u)) return false;
    c.cfg_.seed = u;
    if (!in.boolean(b)) return false;
    c.cfg_.freeForAll = b;
    if (!in.i32(i)) return false;
    c.cfg_.aiCount = i;
    if (!in.i32(i)) return false;
    c.cfg_.starCount = i;
    if (!in.dbl(d)) return false;
    c.cfg_.initialPop = d;
    if (!in.i32(i)) return false;
    c.cfg_.playerSpecies = i;
    if (!in.i32(i)) return false;
    c.cfg_.govByte = i;
    for (int r = 0; r < 11; r++)
        for (int j = 0; j < 4; j++) { if (!in.i32(i)) return false; c.cfg_.terrain.weights[r][j] = i; }
    for (int r = 0; r < 5; r++) { if (!in.i32(i)) return false; c.cfg_.terrain.surfaceBySize[r] = i; }
    if (!in.i32(i)) return false;
    c.cfg_.terrain.popGrowth = i;
    for (int r = 0; r < 5; r++)
        for (int j = 0; j < 15; j++) { if (!in.i32(i)) return false; c.cfg_.terrain.rowOffset[r][j] = i; }
    for (int r = 0; r < 5; r++)
        for (int j = 0; j < 15; j++) { if (!in.i32(i)) return false; c.cfg_.terrain.rowWidth[r][j] = i; }
    if (!in.i32(i)) return false;
    c.galaxy_.seed = i;
    if (!in.u32(u)) return false;
    c.galaxy_.stars.assign(u, Star{});
    for (uint32_t k = 0; k < u; k++) {
        Star& st = c.galaxy_.stars[k];
        if (!in.i32(st.id) || !in.i32(st.x) || !in.i32(st.y) || !in.i32(st.z) ||
            !in.i32(st.type) || !in.str(st.name)) return false;
        // NOTE the distinct count var (pu): reusing `u` here shadowed the
        // outer lane-count read and desynced the stream (found by P1's crash —
        // lanes read the LAST star's planet count).
        uint32_t pu = 0;
        if (!in.u32(pu)) return false;
        st.planets.assign(pu, Planet{});
        for (uint32_t pk = 0; pk < pu; pk++)
            if (!in.i32(st.planets[pk].index) || !in.str(st.planets[pk].name)) return false;
        // tP10-SHIPCMD (docs/re/_wip_tP10SHIPCMD.md F2/F3): RE-DERIVE THE
        // PLANET FIELD POSITIONS. The writer above stores a planet's index +
        // name ONLY, so Planet::fx/fz — the SYSTEM VIEW's field position, the
        // tQ11-PLANETPOS rec+0x00/+0x08 stand-in — came back 0/0 from EVERY
        // load. 0,0 projects to the field's PRINCIPAL POINT at every camera
        // (sysview.cpp systemOrbits), so a loaded game stacked EVERY planet of
        // EVERY system on the sun's own pixel; the field click's dot-vs-ship
        // tie then resolved to the dot every time (F4) and NO SHIP WAS
        // SELECTABLE IN A LOADED GAME — the measured mechanism of the D48
        // playtest-12 witness "I am still unable to select a ship in the
        // system view". A FRESH game never showed it because generation fills
        // fx/fz, which is why the tP10-SHIPORDER pins passed. mapgen.h's
        // "positions are stable across saves because they regenerate from the
        // seed" was always the intent; nothing ever called it on this path.
        // DERIVED STATE, NOT SERIALISED: the layout draw is splitmix64(seed)
        // for the layout set and splitmix64(seed, star slot) for the family
        // (mapgen.cpp tQ11-PLANETPOS W7) and consumes no other stream, so the
        // positions are a pure function of (seed, slot, count) — serialising
        // them instead would bump kSaveVersion and REFUSE every existing save,
        // the reporter's own included. Measured exact on the reporter's save
        // BEFORE the fix (scripts/tP10SHIPCMD_probe.sh ->
        // tests/probe_tp10shipcmd.cpp `regen` leg): regenerating from the
        // save's own seed reproduces 100/100 star slots, 100/100 per-star
        // planet counts and 313/313 planet NAMES, with Crell slot 6 planet 0
        // at fx=322.9 fz=589.3 = the 672-family radius the tP10-SHIPORDERG
        // F4a vendor-orbiter census measures. Pinned by
        // test_planetpos_tp10shipcmd.cpp P1/P2/P3.
        applyPlanetFieldPositions(st.planets, c.cfg_.seed, k);
    }
    if (!in.u32(u)) return false;
    c.galaxy_.lanes.assign(u, Lane{});
    for (uint32_t k = 0; k < u; k++)
        if (!in.i32(c.galaxy_.lanes[k].a) || !in.i32(c.galaxy_.lanes[k].b) ||
            !in.boolean(c.galaxy_.lanes[k].connector)) return false;
    // RNG streams (same order as writeBody).
    {
        if (!in.str(s)) return false;
        std::istringstream is(s);
        is >> c.rng_;
        if (!is) { in.fail("rng stream state corrupt"); return false; }
    }
    if (!in.u32(c.worldLcg_)) return false;
    if (!in.u32(c.homeLcg_)) return false;
    if (!in.u32(c.colonLcg_)) return false;
    if (!in.u32(c.orbitArtLcg_)) return false;
    if (!in.u32(c.shipPosLcg_)) return false;  // tQ11-SHIPARM-PORT (v3)
    if (!in.u32(c.visLcg_)) return false;
    if (!in.i32Vec(c.specOf_)) return false;
    if (!in.i32Vec(c.owner_)) return false;
    if (!in.u32(u)) return false;
    c.planets_.clear();
    for (uint32_t k = 0; k < u; k++) {
        PlanetState p;
        if (!in.dbl(p.pop) || !in.i32(p.capBase) || !in.i32(p.surfaceCells) ||
            !in.i32Vec(p.cellClasses) || !in.i32(p.growthBoom) ||
            !in.i32(p.growthCounter) || !in.u8(*(uint8_t*)&p.freePopEdge) ||
            !in.i32(p.emergencyStamp) || !in.i32(p.digQueuedOrDone) ||
            !in.i32Vec(p.items) || !in.i32Vec(p.itemCells) ||
            !in.charVec(p.cellAutomated) || !in.i32(p.pendingItem) ||
            !in.i32(p.pendingCell) || !in.i32(p.pendingHullClass)) return false;
        for (uint8_t& byte : p.pendingDesignSlots)
            if (!in.u8(byte)) return false;
        // tP10-SHIPNAME (kSaveVersion 4): the typed ship name rides the queue
        // pair mid-build; read order MIRRORS writePlanet (filled, named, name,
        // buildAcc, terrainRow, governor).
        uint8_t namedByte = 0;
        if (!in.i32(p.pendingDesignFilled) || !in.u8(namedByte) ||
            !in.str(p.pendingDesignName) || !in.i32(p.buildAcc) ||
            !in.i32(p.terrainRow) || !in.i32(p.governor))
            return false;
        p.pendingDesignNamed = namedByte != 0;
        c.planets_.push_back(std::move(p));
    }
    if (!in.u32(u)) return false;
    c.ownedTech.clear();
    for (uint32_t k = 0; k < u; k++) {
        std::vector<bool> v;
        if (!in.boolVec(v)) return false;
        c.ownedTech.push_back(std::move(v));
    }
    if (!in.u32(u)) return false;
    c.seenTech.clear();
    for (uint32_t k = 0; k < u; k++) {
        std::vector<bool> v;
        if (!in.boolVec(v)) return false;
        c.seenTech.push_back(std::move(v));
    }
    if (!in.dblVec(c.res)) return false;
    if (!in.dblVec(c.ind_)) return false;
    if (!in.i32Vec(c.queuedTech)) return false;
    if (!in.dblVec(c.techProgress)) return false;
    if (!in.dblVec(c.techRate_)) return false;
    if (!in.boolean(b)) return false;
    c.dbgRes_ = b;
    if (!in.boolean(b)) return false;
    c.autoResearch_ = b;
    if (!in.u32(u)) return false;
    c.fleet_.clear();
    for (uint32_t k = 0; k < u; k++) {
        ShipInTransit s;
        if (!in.i32(s.owner) || !in.i32(s.from) || !in.i32(s.target) ||
            !in.i32(s.birthTurn) || !in.i32(s.hullClass) ||
            !in.i32(s.orbitStar) || !in.i32(s.orbitCell)) return false;
        // tQ11-SHIPARM-PORT field triple (paired with writeShip; version 3).
        if (!in.f32(s.posX) || !in.f32(s.posY) || !in.f32(s.posZ)) return false;
        for (uint8_t& byte : s.designSlots)
            if (!in.u8(byte)) return false;
        if (!in.i32(s.designFilled) || !in.str(s.designName) ||
            !in.i32(s.orderTarget)) return false;
        c.fleet_.push_back(std::move(s));
    }
    if (!in.u32(u)) return false;
    c.orbiters_.clear();
    for (uint32_t k = 0; k < u; k++) {
        ShipInTransit s;
        if (!in.i32(s.owner) || !in.i32(s.from) || !in.i32(s.target) ||
            !in.i32(s.birthTurn) || !in.i32(s.hullClass) ||
            !in.i32(s.orbitStar) || !in.i32(s.orbitCell)) return false;
        if (!in.f32(s.posX) || !in.f32(s.posY) || !in.f32(s.posZ)) return false;
        for (uint8_t& byte : s.designSlots)
            if (!in.u8(byte)) return false;
        if (!in.i32(s.designFilled) || !in.str(s.designName) ||
            !in.i32(s.orderTarget)) return false;
        c.orbiters_.push_back(std::move(s));
    }
    if (!in.u32(u)) return false;
    c.dipState_.clear();
    for (uint32_t k = 0; k < u; k++) {
        DipPolicyState d2;
        if (!in.boolean(d2.atWar) || !in.boolean(d2.allied) ||
            !in.i32(d2.attitude)) return false;
        c.dipState_.push_back(d2);
    }
    if (!in.charVec(c.contacted_)) return false;
    if (!in.u32(u)) return false;
    c.ability_.clear();
    for (uint32_t k = 0; k < u; k++) {
        if (!in.i32(i)) return false;
        c.ability_.push_back(static_cast<SpeciesAbility>(i));
    }
    if (!in.i32Vec(c.charge_)) return false;
    if (!in.charVec(c.doublePower_)) return false;
    if (!in.charVec(c.sapActive_)) return false;
    if (!in.charVec(c.invincible_)) return false;
    if (!in.charVec(c.laneBlock_)) return false;
    if (!in.i32Vec(c.fleetDamage_)) return false;
    if (!in.i32Vec(c.homeStar_)) return false;
    if (!in.i32Vec(c.homeOrbit_)) return false;
    if (!in.i32Vec(c.colonOrbit_)) return false;
    if (!in.charVec(c.colonOrbitSet_)) return false;
    if (!in.u32(u)) return false;
    c.colonTerrain_.clear();
    for (uint32_t k = 0; k < u; k++) {
        uint32_t m;
        if (!in.u32(m)) return false;
        std::vector<Campaign::OrbitTerrain> v(m);
        for (uint32_t k2 = 0; k2 < m; k2++)
            if (!in.i32(v[k2].rich) || !in.i32(v[k2].temperate) ||
                !in.i32(v[k2].barren)) return false;
        c.colonTerrain_.push_back(std::move(v));
    }
    if (!in.u32(u)) return false;
    c.orbitArt_.clear();
    for (uint32_t k = 0; k < u; k++) {
        std::vector<int> v;
        if (!in.i32Vec(v)) return false;
        c.orbitArt_.push_back(std::move(v));
    }
    if (!in.charVec(c.war_)) return false;
    if (!in.u8Vec(c.attacked_)) return false;
    if (!in.i32Vec(c.fortify_)) return false;
    if (!in.i32Vec(c.invModules_)) return false;
    if (!in.i32Vec(c.laneVis_)) return false;
    if (!in.charVec(c.starLaneVis_)) return false;
    if (!in.charVec(c.starSelVis_)) return false;
    if (!in.charVec(c.noticeStar_)) return false;
    uint8_t b8;
    if (!in.u8(b8)) return false;
    c.labNoticeSeen_ = static_cast<char>(b8);
    if (!in.u8(b8)) return false;
    c.firstShipNoticeDone_ = static_cast<char>(b8);
    if (!in.i32(c.Nowner_)) return false;
    if (!in.i32(c.turn_)) return false;
    // scoreStars_ DELIBERATELY ABSENT (t284 derived-state law): the restored
    // campaign keeps the constructed 0 and recomputes at the next advance().
    if (!in.i32(i)) return false;
    c.victory_ = static_cast<Victory>(i);
    if (!in.u32(u)) return false;
    c.events_.clear();
    for (uint32_t k = 0; k < u; k++) {
        CampaignEvent e;
        if (!in.i32(e.turn) || !in.str(e.text) || !in.i32(e.star) ||
            !in.i32(e.topic) || !in.i32(e.item) || !in.i32(e.shipClass))
            return false;
        c.events_.push_back(std::move(e));
    }
    // tP9-EVQREPLAY (docs/re/_wip_tP9EVQREPLAY.md F5): a loaded campaign
    // starts with an EMPTY notice ring and the watermark PAST all restored
    // history. Measured: the vendor's ring cursors (obj 0x7a35c +0x475a/+0x475c)
    // are 0/0 in 100/100 banked saves (history canary all-0xffff), so after a
    // load NOTHING is queued — events restored from the save were already
    // shown in the saved game. Re-queueing them is the tP9-EVQREPLAY defect.
    c.noticeQueue_.clear();
    c.noticeSeen_ = c.events_.size();
    // Bridge blob (the writer's tail; see writeCampaignState).
    if (!in.boolean(b)) return false;
    if (b) {
        std::vector<Ship> ships;
        std::vector<ShipSim::FocusPair> focus;
        uint32_t lcg = 0;
        int turn = 0, draws = 0, addend = 0;
        std::vector<CampaignFleetBridge::EngFact> census;
        if (!in.podVec(ships) || !in.podVec(focus) || !in.u32(lcg) ||
            !in.i32(turn) || !in.i32(draws) || !in.i32(addend) ||
            !in.podVec(census)) return false;
        // The campaign bridge NEVER creates stars/lanes (the writer refuses
        // such a file, and the reader refuses one that slipped through).
        ShipSim::SaveBlob sb;
        sb.ships = std::move(ships);
        sb.focus = std::move(focus);
        sb.turn = turn;
        sb.lcgState = lcg;
        sb.rngDraws = draws;
        sb.driveAddend = addend;
        CampaignFleetBridge::SaveBlob b2;
        b2.sim = std::move(sb);
        b2.census = std::move(census);
        // The campaign owns a unique_ptr<CampaignFleetBridge>; rebuild it
        // exactly like the lazy ensureFleetSim path (campaign.cpp: constructed
        // with cfg_.seed), then restore the blob over it. Friend access keeps
        // the private member private from everyone else.
        if (!c.fleetSim_)
            c.fleetSim_ = std::make_unique<CampaignFleetBridge>(c.cfg_.seed);
        if (!c.fleetSim_->restoreBlob(b2)) {
            in.fail("bridge blob refused (foreign topology or shrinking ship set)");
            return false;
        }
    }
    // tP10-LANEBLOCK-PORT TAIL (no kSaveVersion bump — the F2 lesson: a bump
    // refuses every existing save incl. the user's): the [lane+0x23] bit-1
    // blocked-lane marker rides the TAIL after the bridge blob; old files
    // end here with remaining()==0 and keep the constructor's all-open
    // zeros (correct: no blocker had been fired when they were written...
    // and honestly: a pre-port save that HAD a blocked lane loses it —
    // named seam, the vendor byte predates the port).
    if (in.remaining() > 0 && !in.charVec(c.laneClosed_)) return false;
    if (err) err->clear();
    return true;
}

// ---- public API -----------------------------------------------------------

std::vector<uint8_t> serializeCampaign(const Campaign& camp) {
    // The header + body live in writeCampaignState (the Campaign friend);
    // this is the public convenience wrapper. A false return means the
    // bridge blob carried topology (a misuse, not a save) — out stays empty.
    std::vector<uint8_t> out;
    writeCampaignState(camp, &out);
    return out;
}

bool writeCampaignSave(const Campaign& camp, const std::string& path,
                       std::string* err) {
    std::vector<uint8_t> bytes = serializeCampaign(camp);
    // Atomic write: tmp + rename, so the t366/t369 <4-byte TORN law in
    // listSaveSlots can never fire on a slot this writer touched.
    const fs::path p(path);
    const fs::path tmp = p.string() + ".tmp";
    {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        if (!f) {
            if (err) *err = "cannot open " + tmp.string();
            return false;
        }
        f.write(reinterpret_cast<const char*>(bytes.data()),
                static_cast<std::streamsize>(bytes.size()));
        f.close();
        if (!f) {
            if (err) *err = "write failed on " + tmp.string();
            std::error_code ec;
            fs::remove(tmp, ec);
            return false;
        }
    }
    std::error_code ec;
    fs::rename(tmp, p, ec);
    if (ec) {
        fs::remove(tmp, ec);
        if (err) *err = "rename failed: " + ec.message();
        return false;
    }
    return true;
}

bool CampaignSaveReader::u8(uint8_t& v) {
    if (!take(1)) return false;
    v = p_[pos_++];
    return true;
}
bool CampaignSaveReader::u32(uint32_t& v) {
    if (!take(4)) return false;
    v = uint32_t(p_[pos_]) | (uint32_t(p_[pos_ + 1]) << 8) |
        (uint32_t(p_[pos_ + 2]) << 16) | (uint32_t(p_[pos_ + 3]) << 24);
    pos_ += 4;
    return true;
}
bool CampaignSaveReader::u64(uint64_t& v) {
    uint32_t lo, hi;
    if (!u32(lo) || !u32(hi)) return false;
    v = uint64_t(lo) | (uint64_t(hi) << 32);
    return true;
}
bool CampaignSaveReader::i32(int& v) {
    uint32_t u;
    if (!u32(u)) return false;
    v = static_cast<int>(u);
    return true;
}
bool CampaignSaveReader::dbl(double& v) {
    uint32_t lo, hi;
    if (!u32(lo) || !u32(hi)) return false;
    uint64_t u = (uint64_t(lo)) | (uint64_t(hi) << 32);
    std::memcpy(&v, &u, 8);
    return true;
}
bool CampaignSaveReader::f32(float& v) {
    uint32_t u;
    if (!u32(u)) return false;
    std::memcpy(&v, &u, 4);
    return true;
}
bool CampaignSaveReader::boolean(bool& v) {
    uint8_t b;
    if (!u8(b)) return false;
    v = b != 0;
    return true;
}
bool CampaignSaveReader::str(std::string& s) {
    uint32_t n;
    if (!u32(n)) return false;
    if (n > remaining()) return fail("short string");
    s.assign(reinterpret_cast<const char*>(p_ + pos_), n);
    pos_ += n;
    return true;
}
bool CampaignSaveReader::i32Vec(std::vector<int>& v) {
    uint32_t n;
    if (!u32(n)) return false;
    if (n > remaining() / 4) return fail("short int vector");
    v.resize(n);
    for (uint32_t i = 0; i < n; i++)
        if (!i32(v[i])) return false;
    return true;
}
bool CampaignSaveReader::u8Vec(std::vector<uint8_t>& v) {
    uint32_t n;
    if (!u32(n)) return false;
    if (n > remaining()) return fail("short byte vector");
    v.assign(p_ + pos_, p_ + pos_ + n);
    pos_ += n;
    return true;
}
bool CampaignSaveReader::charVec(std::vector<char>& v) {
    uint32_t n;
    if (!u32(n)) return false;
    if (n > remaining()) return fail("short char vector");
    v.clear();
    v.reserve(n);
    for (uint32_t i = 0; i < n; i++) {
        uint8_t b;
        if (!u8(b)) return false;
        v.push_back(static_cast<char>(b));
    }
    return true;
}
bool CampaignSaveReader::boolVec(std::vector<bool>& v) {
    uint32_t n;
    if (!u32(n)) return false;
    if (n > remaining()) return fail("short bool vector");
    v.clear();
    v.reserve(n);
    for (uint32_t i = 0; i < n; i++) {
        bool b;
        if (!boolean(b)) return false;
        v.push_back(b);
    }
    return true;
}
bool CampaignSaveReader::dblVec(std::vector<double>& v) {
    uint32_t n;
    if (!u32(n)) return false;
    if (n > remaining() / 8) return fail("short double vector");
    v.clear();
    v.reserve(n);
    for (uint32_t i = 0; i < n; i++) {
        double d;
        if (!dbl(d)) return false;
        v.push_back(d);
    }
    return true;
}

bool readCampaignSaveHeader(const std::vector<uint8_t>& bytes, uint32_t* day,
                            std::string* err) {
    CampaignSaveReader in(bytes.data(), bytes.size());
    uint32_t d, magic, version;
    if (!in.u32(d) || !in.u32(magic) || !in.u32(version)) {
        if (err) *err = "file shorter than the save header (torn?)";
        return false;
    }
    if (magic != kSaveMagic) {
        if (err) *err = "not a port campaign save (magic != CSAV)";
        return false;
    }
    if (version != kSaveVersion) {
        if (err) *err = "save format version " + std::to_string(version) +
                        " != supported " + std::to_string(kSaveVersion);
        return false;
    }
    if (day) *day = d;
    return true;
}

// tP10-LOAD: header + the six cfg-block fields writeCampaignState writes
// first (camsave.cpp writeCampaignState: seed, freeForAll, aiCount,
// starCount, initialPop, playerSpecies — that exact order). Header-invalid
// files refuse with readCampaignSaveHeader's named reason.
bool peekSaveConfig(const std::vector<uint8_t>& bytes, SaveCfgPeek* out,
                    std::string* err) {
    if (!out) return false;
    if (!readCampaignSaveHeader(bytes, &out->day, err)) return false;
    CampaignSaveReader in(bytes.data(), bytes.size());
    uint32_t d, magic, version, szShip, szLane, szFact, techN, itemN, gizmoN,
        dipN, flags;
    uint64_t dipFp;
    uint32_t seed = 0;
    int ai = 0, species = 0, stride = 0;
    bool b = false;
    double dd = 0.0;
    if (!in.u32(d) || !in.u32(magic) || !in.u32(version) ||
        !in.u32(szShip) || !in.u32(szLane) || !in.u32(szFact) ||
        !in.u32(techN) || !in.u32(itemN) || !in.u32(gizmoN) ||
        !in.u32(dipN) || !in.u64(dipFp) || !in.u32(flags) ||
        !in.u32(seed) || !in.boolean(b) || !in.i32(ai) || !in.i32(stride) ||
        !in.dbl(dd) || !in.i32(species)) {
        if (err) *err = "short header/cfg peek";
        return false;
    }
    out->seed = seed;
    out->aiCount = ai;
    out->playerSpecies = species;
    return true;
}

std::unique_ptr<Campaign> deserializeCampaign(
    const std::vector<uint8_t>& bytes, const CampaignSaveTables& tables,
    std::string* err) {
    uint32_t day = 0;
    if (!readCampaignSaveHeader(bytes, &day, err)) return nullptr;
    CampaignSaveReader in(bytes.data(), bytes.size());
    uint32_t d, magic, version, szShip, szLane, szFact, techN, itemN, gizmoN,
        dipN, flags;
    uint64_t dipFp;
    in.u32(d); in.u32(magic); in.u32(version);
    if (!in.u32(szShip) || !in.u32(szLane) || !in.u32(szFact) ||
        !in.u32(techN) || !in.u32(itemN) || !in.u32(gizmoN) ||
        !in.u32(dipN) || !in.u64(dipFp) || !in.u32(flags)) {
        if (err) *err = "short header";
        return nullptr;
    }
    // ABI guard: a rebuilt binary whose POD layout changed REFUSES old files
    // by name instead of misreading them (camsave.h header table).
    if (szShip != sizeof(Ship) || szLane != sizeof(SimLane) ||
        szFact != sizeof(CampaignFleetBridge::EngFact)) {
        if (err) *err = "save built by a different binary layout (POD sizes)";
        return nullptr;
    }
    // Table-identity guard: the save indexes the caller's tables.
    if (!tables.tree || !tables.items || !tables.gizmos) {
        if (err) *err = "restore needs the tree/items/gizmos tables";
        return nullptr;
    }
    if (techN != tables.tree->all().size() || itemN != tables.items->size() ||
        gizmoN != tables.gizmos->size() || dipN != tables.aiDip.size() ||
        dipFp != dipFingerprint(tables.aiDip)) {
        if (err) *err = "table set differs from the one the save was made with";
        return nullptr;
    }
    if (flags != 0) {
        if (err) *err = "save carries a flag this build cannot load";
        return nullptr;
    }
    // Construct a campaign with the SAVED config + galaxy (the constructor
    // seeds from them and draws per-stream seeds; every seeded field the
    // save carries is then overwritten by readBody below — scoreStars_ is
    // the one field that is NOT, per the t284 derived-state law).
    CampaignSaveReader head(bytes.data(), bytes.size());
    CampaignConfig cfg;
    Galaxy galaxy;
    // peek cfg+galaxy for the constructor (readBody reads them AGAIN into
    // the same values — one extra pass over a few KB, no second format).
    {
        uint32_t u;
        int i;
        double dd;
        bool bb;
        std::string s;
        if (!head.u32(u) || !head.u32(magic) || !head.u32(version)) return nullptr;
        if (!head.u32(szShip) || !head.u32(szLane) || !head.u32(szFact) ||
            !head.u32(techN) || !head.u32(itemN) || !head.u32(gizmoN) ||
            !head.u32(dipN) || !head.u64(dipFp) || !head.u32(flags))
            return nullptr;
        if (!head.u32(u)) return nullptr;
        cfg.seed = u;
        if (!head.boolean(bb)) return nullptr;
        cfg.freeForAll = bb;
        if (!head.i32(i)) return nullptr;
        cfg.aiCount = i;
        if (!head.i32(i)) return nullptr;
        cfg.starCount = i;
        if (!head.dbl(dd)) return nullptr;
        cfg.initialPop = dd;
        if (!head.i32(i)) return nullptr;
        cfg.playerSpecies = i;
        if (!head.i32(i)) return nullptr;
        cfg.govByte = i;
        for (int r = 0; r < 11; r++)
            for (int j = 0; j < 4; j++) { if (!head.i32(i)) return nullptr; cfg.terrain.weights[r][j] = i; }
        for (int r = 0; r < 5; r++) { if (!head.i32(i)) return nullptr; cfg.terrain.surfaceBySize[r] = i; }
        if (!head.i32(i)) return nullptr;
        cfg.terrain.popGrowth = i;
        for (int r = 0; r < 5; r++)
            for (int j = 0; j < 15; j++) { if (!head.i32(i)) return nullptr; cfg.terrain.rowOffset[r][j] = i; }
        for (int r = 0; r < 5; r++)
            for (int j = 0; j < 15; j++) { if (!head.i32(i)) return nullptr; cfg.terrain.rowWidth[r][j] = i; }
        if (!head.i32(i)) return nullptr;
        galaxy.seed = i;
        if (!head.u32(u)) return nullptr;
        galaxy.stars.assign(u, Star{});
        for (uint32_t k = 0; k < u; k++) {
            Star& st = galaxy.stars[k];
            if (!head.i32(st.id) || !head.i32(st.x) || !head.i32(st.y) ||
                !head.i32(st.z) || !head.i32(st.type) || !head.str(st.name))
                return nullptr;
            uint32_t pu = 0;  // distinct planet count (no shadow of u)
            if (!head.u32(pu)) return nullptr;
            st.planets.assign(pu, Planet{});
            for (uint32_t pk = 0; pk < pu; pk++)
                if (!head.i32(st.planets[pk].index) ||
                    !head.str(st.planets[pk].name)) return nullptr;
        }
        if (!head.u32(u)) return nullptr;
        galaxy.lanes.assign(u, Lane{});
        for (uint32_t k = 0; k < u; k++)
            if (!head.i32(galaxy.lanes[k].a) ||
                !head.i32(galaxy.lanes[k].b) ||
                !head.boolean(galaxy.lanes[k].connector)) return nullptr;
        // NOTE: the ctor's `abilities` argument only seeds ability_[i+1]
        // (campaign.cpp:339-344 — the sole use); readBody below overwrites
        // ability_ wholesale from the file, so the ctor gets an EMPTY vector
        // and no prefix-scan peek is needed. (Verified by reading the ctor.)
    }
    std::string cerr;
    auto camp = std::make_unique<Campaign>(cfg, galaxy, tables.tree,
                                           *tables.items, *tables.gizmos,
                                           tables.aiDip,
                                           std::vector<SpeciesAbility>{},
                                           &cerr);
    std::string rerr;
    if (!readCampaignStateInto(*camp, in, &rerr) || !in.ok()) {
        if (err) *err = "save body: " + (in.ok() ? rerr : in.why());
        return nullptr;
    }
    return camp;
}

std::unique_ptr<Campaign> loadCampaignSave(const std::string& path,
                                           const CampaignSaveTables& tables,
                                           std::string* err) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) {
        if (err) *err = "cannot open " + path;
        return nullptr;
    }
    const std::streamsize n = f.tellg();
    if (n < 4) {  // the t366/t369 torn-slot law: <4 bytes is torn
        if (err) *err = "torn save (< 4 bytes)";
        return nullptr;
    }
    std::vector<uint8_t> bytes(static_cast<size_t>(n));
    f.seekg(0);
    f.read(reinterpret_cast<char*>(bytes.data()), n);
    if (f.gcount() != n) {
        if (err) *err = "short read of " + path;
        return nullptr;
    }
    return deserializeCampaign(bytes, tables, err);
}

// tP10-LOAD: see camsave.h. The dip-set reconstruction is the ONLY part
// with a choice in it, and the choice is forced: deserializeCampaign
// refuses a dip fingerprint mismatch (camsave.h guard), and the fingerprint
// (this file, dipFingerprint) hashes dip.size() plus each file's values,
// display name and ability token IN ORDER. buildCampaign's dip order is
// roster entries 1..aiCount (main.cpp: `for (ri = 1; ri < rosterSpecs.size();
// ++ri) snprintf("/race%02d.dip", rosterSpecs[ri])`), and speciesRosterDraw's
// PREFIX PROPERTY (campaign.h tSYSSCR-21 law: "roster(k owners) is a prefix of
// roster(k' owners), k<k' — a caller may load per-owner parameters for a
// clamped owner count and owner i+1 keeps the same spec") means re-drawing
// with the SAVED seed + aiCount+1 + playerSpecies reproduces that order
// exactly. No other order can pass the guard, so there is nothing to guess.
std::unique_ptr<Campaign> loadCampaignSaveWithTablesFor(
    const std::string& path, const std::string& dataRoot, std::string* err) {
    std::vector<uint8_t> bytes;
    {
        std::ifstream f(path, std::ios::binary | std::ios::ate);
        if (!f) {
            if (err) *err = "cannot open " + path;
            return nullptr;
        }
        const std::streamsize n = f.tellg();
        if (n < 4) {
            if (err) *err = "torn save (< 4 bytes)";
            return nullptr;
        }
        bytes.resize(size_t(n));
        f.seekg(0);
        f.read(reinterpret_cast<char*>(bytes.data()), n);
        if (f.gcount() != n) {
            if (err) *err = "short read of " + path;
            return nullptr;
        }
    }
    SaveCfgPeek peek;
    if (!peekSaveConfig(bytes, &peek, err)) return nullptr;
    const fs::path d0 = fs::path(dataRoot) / "extracted" / "ascend00";
    CampaignSaveTables tables;
    std::string terr;
    static thread_local ResearchTree treeCache;
    static thread_local std::vector<PlanetItem> itemsCache;
    static thread_local std::vector<Gizmo> gizmosCache;
    static thread_local std::string cacheKey;
    const std::string key = d0.string();
    if (cacheKey != key) {  // reload only when the data root changes
        itemsCache = loadPlanItems((d0 / "planitem.txt").string(), terr);
        gizmosCache = loadGizmos((d0 / "gizmos.txt").string(), terr);
        treeCache = ResearchTree::loadFromFile((d0 / "restree.txt").string(),
                                               terr);
        cacheKey = key;
    }
    if (itemsCache.size() != 39 || gizmosCache.size() != 76) {
        if (err)
            *err = "tables at " + key +
                   " unusable (planitem " + std::to_string(itemsCache.size()) +
                   "/39 gizmos " + std::to_string(gizmosCache.size()) + "/76)";
        return nullptr;
    }
    tables.items = &itemsCache;
    tables.gizmos = &gizmosCache;
    tables.tree = &treeCache;
    // Dip set: roster order 1..aiCount (see the header note above).
    const std::vector<int> roster =
        speciesRosterDraw(peek.seed, peek.aiCount + 1, peek.playerSpecies);
    for (int ri = 1; ri < int(roster.size()); ++ri) {
        DipFile df;
        char name[32];
        std::snprintf(name, sizeof(name), "/race%02d.dip", roster[size_t(ri)]);
        std::string derr;
        if (!df.loadFromFile(d0.string() + name, &derr)) {
            if (err) *err = "dip table " + std::string(name) +
                            " refused for the saved roster: " + derr;
            return nullptr;
        }
        tables.aiDip.push_back(std::move(df));
    }
    return deserializeCampaign(bytes, tables, err);
}

// Equality over the FULL saved inventory (the same field list the writer
// walks), MINUS scoreStars_ (derived, never serialized — t284 law; pin P4
// asserts it stays 0 after a load and agrees after the next advance). The
// bridge compares by (record count, sim digest, LCG state, turn, census).
bool campaignStateEqual(const Campaign& a, const Campaign& b,
                        std::string* what) {
    auto neq = [&](const char* name) {
        if (what && what->empty()) *what = name;
        return false;
    };
    auto eqi = [&](const char* n, long long x, long long y) {
        return x == y ? true : neq(n);
    };
    auto eqv = [&](const char* n, const auto& x, const auto& y) {
        return x == y ? true : neq(n);
    };
    if (!eqi("cfg.seed", a.cfg_.seed, b.cfg_.seed)) return false;
    if (!eqi("cfg.freeForAll", a.cfg_.freeForAll, b.cfg_.freeForAll)) return false;
    if (!eqi("cfg.aiCount", a.cfg_.aiCount, b.cfg_.aiCount)) return false;
    if (!eqi("cfg.starCount", a.cfg_.starCount, b.cfg_.starCount)) return false;
    if (!eqv("cfg.initialPop", a.cfg_.initialPop, b.cfg_.initialPop)) return false;
    if (!eqi("cfg.playerSpecies", a.cfg_.playerSpecies, b.cfg_.playerSpecies)) return false;
    if (!eqi("cfg.govByte", a.cfg_.govByte, b.cfg_.govByte)) return false;
    for (int i = 0; i < 11; i++)
        for (int j = 0; j < 4; j++)
            if (!eqi("terrain.weights", a.cfg_.terrain.weights[i][j],
                     b.cfg_.terrain.weights[i][j])) return false;
    for (int i = 0; i < 5; i++)
        if (!eqi("terrain.surfaceBySize", a.cfg_.terrain.surfaceBySize[i],
                 b.cfg_.terrain.surfaceBySize[i])) return false;
    if (!eqi("terrain.popGrowth", a.cfg_.terrain.popGrowth, b.cfg_.terrain.popGrowth)) return false;
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 15; j++)
            if (!eqi("terrain.rowOffset", a.cfg_.terrain.rowOffset[i][j],
                     b.cfg_.terrain.rowOffset[i][j]) ||
                !eqi("terrain.rowWidth", a.cfg_.terrain.rowWidth[i][j],
                     b.cfg_.terrain.rowWidth[i][j])) return false;
    if (!eqi("galaxy.seed", a.galaxy_.seed, b.galaxy_.seed)) return false;
    if (!eqi("galaxy.stars.size", a.galaxy_.stars.size(), b.galaxy_.stars.size())) return false;
    for (size_t k = 0; k < a.galaxy_.stars.size(); k++) {
        const Star& x = a.galaxy_.stars[k];
        const Star& y = b.galaxy_.stars[k];
        if (!eqi("star.id", x.id, y.id) || !eqi("star.x", x.x, y.x) ||
            !eqi("star.y", x.y, y.y) || !eqi("star.z", x.z, y.z) ||
            !eqi("star.type", x.type, y.type) || !eqv("star.name", x.name, y.name)) return false;
        if (x.planets.size() != y.planets.size()) return neq("star.planets.size");
        for (size_t pk = 0; pk < x.planets.size(); pk++)
            if (x.planets[pk].index != y.planets[pk].index ||
                x.planets[pk].name != y.planets[pk].name)
                return neq("star.planets");
    }
    if (a.galaxy_.lanes.size() != b.galaxy_.lanes.size()) return neq("galaxy.lanes.size");
    for (size_t k = 0; k < a.galaxy_.lanes.size(); k++)
        if (a.galaxy_.lanes[k].a != b.galaxy_.lanes[k].a ||
            a.galaxy_.lanes[k].b != b.galaxy_.lanes[k].b ||
            a.galaxy_.lanes[k].connector != b.galaxy_.lanes[k].connector)
            return neq("galaxy.lanes");
    if (!eqi("rng_", a.rng_ == b.rng_, 1)) return false;
    if (!eqi("worldLcg_", a.worldLcg_, b.worldLcg_)) return false;
    if (!eqi("homeLcg_", a.homeLcg_, b.homeLcg_)) return false;
    if (!eqi("colonLcg_", a.colonLcg_, b.colonLcg_)) return false;
    if (!eqi("orbitArtLcg_", a.orbitArtLcg_, b.orbitArtLcg_)) return false;
    if (!eqi("shipPosLcg_", a.shipPosLcg_, b.shipPosLcg_)) return false;
    if (!eqi("visLcg_", a.visLcg_, b.visLcg_)) return false;
    if (!eqv("specOf_", a.specOf_, b.specOf_)) return false;
    if (!eqv("owner_", a.owner_, b.owner_)) return false;
    if (!eqi("planets.size", a.planets_.size(), b.planets_.size())) return false;
    for (size_t k = 0; k < a.planets_.size(); k++) {
        const PlanetState& x = a.planets_[k];
        const PlanetState& y = b.planets_[k];
        if (!eqv("planet.pop", x.pop, y.pop) ||
            !eqi("planet.capBase", x.capBase, y.capBase) ||
            !eqi("planet.surfaceCells", x.surfaceCells, y.surfaceCells) ||
            !eqv("planet.cellClasses", x.cellClasses, y.cellClasses) ||
            !eqi("planet.growthBoom", x.growthBoom, y.growthBoom) ||
            !eqi("planet.growthCounter", x.growthCounter, y.growthCounter) ||
            !eqi("planet.freePopEdge", x.freePopEdge, y.freePopEdge) ||
            !eqi("planet.emergencyStamp", x.emergencyStamp, y.emergencyStamp) ||
            !eqi("planet.digQueuedOrDone", x.digQueuedOrDone, y.digQueuedOrDone) ||
            !eqv("planet.items", x.items, y.items) ||
            !eqv("planet.itemCells", x.itemCells, y.itemCells) ||
            !eqv("planet.cellAutomated", x.cellAutomated, y.cellAutomated) ||
            !eqi("planet.pendingItem", x.pendingItem, y.pendingItem) ||
            !eqi("planet.pendingCell", x.pendingCell, y.pendingCell) ||
            !eqi("planet.pendingHullClass", x.pendingHullClass, y.pendingHullClass) ||
            !eqv("planet.pendingDesignSlots", x.pendingDesignSlots, y.pendingDesignSlots) ||
            !eqi("planet.pendingDesignFilled", x.pendingDesignFilled, y.pendingDesignFilled) ||
            x.pendingDesignNamed != y.pendingDesignNamed ||
            x.pendingDesignName != y.pendingDesignName ||
            !eqi("planet.buildAcc", x.buildAcc, y.buildAcc) ||
            !eqi("planet.terrainRow", x.terrainRow, y.terrainRow) ||
            !eqi("planet.governor", x.governor, y.governor)) return false;
    }
    if (!eqv("ownedTech", a.ownedTech, b.ownedTech)) return false;
    if (!eqv("seenTech", a.seenTech, b.seenTech)) return false;
    if (!eqv("res", a.res, b.res)) return false;
    if (!eqv("ind_", a.ind_, b.ind_)) return false;
    if (!eqv("queuedTech", a.queuedTech, b.queuedTech)) return false;
    if (!eqv("techProgress", a.techProgress, b.techProgress)) return false;
    if (!eqv("techRate_", a.techRate_, b.techRate_)) return false;
    if (!eqi("dbgRes_", a.dbgRes_, b.dbgRes_)) return false;
    if (!eqi("autoResearch_", a.autoResearch_, b.autoResearch_)) return false;
    auto shipEq = [&](const char* n, const std::vector<ShipInTransit>& x,
                      const std::vector<ShipInTransit>& y) {
        if (x.size() != y.size()) return neq(n);
        for (size_t k = 0; k < x.size(); k++) {
            const ShipInTransit& p = x[k];
            const ShipInTransit& q = y[k];
            if (p.owner != q.owner || p.from != q.from || p.target != q.target ||
                p.birthTurn != q.birthTurn || p.hullClass != q.hullClass ||
                p.orbitStar != q.orbitStar || p.orbitCell != q.orbitCell ||
                p.posX != q.posX || p.posY != q.posY || p.posZ != q.posZ ||
                p.designSlots != q.designSlots ||
                p.designFilled != q.designFilled ||
                p.designName != q.designName || p.orderTarget != q.orderTarget)
                return neq(n);
        }
        return true;
    };
    if (!shipEq("fleet_", a.fleet_, b.fleet_)) return false;
    if (!shipEq("orbiters_", a.orbiters_, b.orbiters_)) return false;
    if (a.dipState_.size() != b.dipState_.size()) return neq("dipState_.size");
    for (size_t k = 0; k < a.dipState_.size(); k++)
        if (a.dipState_[k].atWar != b.dipState_[k].atWar ||
            a.dipState_[k].allied != b.dipState_[k].allied ||
            a.dipState_[k].attitude != b.dipState_[k].attitude)
            return neq("dipState_");
    if (!eqv("contacted_", a.contacted_, b.contacted_)) return false;
    if (!eqv("ability_", a.ability_, b.ability_)) return false;
    if (!eqv("charge_", a.charge_, b.charge_)) return false;
    if (!eqv("doublePower_", a.doublePower_, b.doublePower_)) return false;
    if (!eqv("sapActive_", a.sapActive_, b.sapActive_)) return false;
    if (!eqv("invincible_", a.invincible_, b.invincible_)) return false;
    if (!eqv("laneBlock_", a.laneBlock_, b.laneBlock_)) return false;
    if (!eqv("fleetDamage_", a.fleetDamage_, b.fleetDamage_)) return false;
    if (!eqv("homeStar_", a.homeStar_, b.homeStar_)) return false;
    if (!eqv("homeOrbit_", a.homeOrbit_, b.homeOrbit_)) return false;
    if (!eqv("colonOrbit_", a.colonOrbit_, b.colonOrbit_)) return false;
    if (!eqv("colonOrbitSet_", a.colonOrbitSet_, b.colonOrbitSet_)) return false;
    if (a.colonTerrain_.size() != b.colonTerrain_.size()) return neq("colonTerrain_.size");
    for (size_t k = 0; k < a.colonTerrain_.size(); k++)
        for (size_t k2 = 0; k2 < a.colonTerrain_[k].size(); k2++)
            if (a.colonTerrain_[k][k2].rich != b.colonTerrain_[k][k2].rich ||
                a.colonTerrain_[k][k2].temperate != b.colonTerrain_[k][k2].temperate ||
                a.colonTerrain_[k][k2].barren != b.colonTerrain_[k][k2].barren)
                return neq("colonTerrain_");
    if (!eqv("orbitArt_", a.orbitArt_, b.orbitArt_)) return false;
    if (!eqv("war_", a.war_, b.war_)) return false;
    if (!eqv("attacked_", a.attacked_, b.attacked_)) return false;
    if (!eqv("fortify_", a.fortify_, b.fortify_)) return false;
    if (!eqv("invModules_", a.invModules_, b.invModules_)) return false;
    if (!eqv("laneVis_", a.laneVis_, b.laneVis_)) return false;
    // tP10-LANEBLOCK-PORT: the blocked-lane marker rides the save tail.
    if (!eqv("laneClosed_", a.laneClosed_, b.laneClosed_)) return false;
    if (!eqv("starLaneVis_", a.starLaneVis_, b.starLaneVis_)) return false;
    if (!eqv("starSelVis_", a.starSelVis_, b.starSelVis_)) return false;
    if (!eqv("noticeStar_", a.noticeStar_, b.noticeStar_)) return false;
    if (!eqi("labNoticeSeen_", a.labNoticeSeen_, b.labNoticeSeen_)) return false;
    if (!eqi("firstShipNoticeDone_", a.firstShipNoticeDone_,
             b.firstShipNoticeDone_)) return false;
    if (!eqi("Nowner_", a.Nowner_, b.Nowner_)) return false;
    if (!eqi("turn_", a.turn_, b.turn_)) return false;
    // scoreStars_ DELIBERATELY EXCLUDED (derived, t284) — pin P4 owns it.
    if (!eqi("victory_", static_cast<int>(a.victory_),
             static_cast<int>(b.victory_))) return false;
    if (a.events_.size() != b.events_.size()) return neq("events_.size");
    for (size_t k = 0; k < a.events_.size(); k++)
        if (a.events_[k].turn != b.events_[k].turn ||
            a.events_[k].text != b.events_[k].text ||
            a.events_[k].star != b.events_[k].star ||
            a.events_[k].topic != b.events_[k].topic ||
            a.events_[k].item != b.events_[k].item ||
            a.events_[k].shipClass != b.events_[k].shipClass)
            return neq("events_");
    // t365 bridge: record count + sim digest + LCG + turn + census size.
    const bool sa = a.fleetSim_ != nullptr, sb = b.fleetSim_ != nullptr;
    if (!eqi("fleetSim.present", sa, sb)) return false;
    if (sa && sb) {
        const ShipSim& xa = a.fleetSim_->sim();
        const ShipSim& xb = b.fleetSim_->sim();
        if (!eqi("bridge.ships", xa.ships().size(), xb.ships().size())) return false;
        if (!eqi("bridge.digest", static_cast<long long>(xa.digest()),
                 static_cast<long long>(xb.digest()))) return false;
        if (!eqi("bridge.lcg", xa.lcgState(), xb.lcgState())) return false;
        if (!eqi("bridge.turn", xa.turn(), xb.turn())) return false;
        if (!eqi("bridge.census", a.fleetSim_->census().size(),
                 b.fleetSim_->census().size())) return false;
    }
    return true;
}

}  // namespace ascend::game
