// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// tSHIPYARD-5-SAVE (D40 ruling 2026-12-19 "commission-save-writer"): THE
// CAMPAIGN SAVE WRITER. docs/re/_wip_tSHIPYARD5SAVE.md is the law doc.
//
// WHY A PORT FORMAT AND NOT THE VENDOR'S (F2): docs/REFUTED-ROUTES.md and
// docs/re/savegame.md establish that the vendor RESUME.GAM store was never
// written by this codebase and that native .SAV reading is Observer-side only
// (formats/shipsave.h is "READ SIDE ONLY"). So a slot written here is the
// PORT's own state image, magic 'CSAV', versioned, and is NOT loadable by the
// original game — an honest file, not an imitation of one.
//
// THE ONE VENDOR-SHAPED FIELD: the FIRST u32 at offset 0 is the campaign turn
// ("day"). ui/menulaw.h's slot lister reads u32@0 as the slot's day
// (Observer::rawDay law, docs/re/boot.md tTITLE-witness: the vendor's save
// rows carry "Day N"), so the save screen's day column becomes real data
// instead of the first four bytes of a header. A foreign file (a vendor ZIP
// starts "PK\x03\x04") therefore reads a meaningless day but is REFUSED by the
// magic check at offset 4, by name.
//
// FORMAT (little-endian; every read bounds-checked against the remaining byte
// budget; a short read fails with a NAMED reason and the campaign is NOT
// touched — the reader builds a fresh Campaign and only hands it over on a
// clean read):
//
//   offset  field
//   0       u32 day = the saved campaign's turn (the slot-list u32@0 law)
//   4       4 bytes magic 'CSAV'
//   8       u32 format version (kSaveVersion)
//   12      u32 sizeof(ShipSim::Ship)          \ ABI guard: a rebuilt binary
//   16      u32 sizeof(SimLane)                 | whose POD layout changed
//   20      u32 sizeof(CampaignFleetBridge::EngFact) / REFUSES old files
//   24      u32 tech count (tree rows)          \ table-identity guard: the
//   28      u32 planitem count                  | reader must supply the SAME
//   32      u32 gizmo count                     | table set the save was made
//   36      u32 dip-file count                  / with (the pointers are not
//   40      u64 dip fingerprint (values+names)   savable, so they are CHECKED)
//   48      u32 flags: bit0 = carries the t365 per-ship bridge blob
//   52      body: the Campaign inventory, field by field, in the order
//           writeCampaignStateInto() writes it (that function IS the format
//           spec — one source of truth, no second format doc to drift).
//
// WHAT IS DELIBERATELY NOT SAVED (F3 of the law doc):
//   * scoreStars_ — DERIVED state, recomputed at the end of every advance()
//     (t284 law, campaign.h). A restored campaign carries 0 exactly like a
//     fresh one; pin P4 asserts it.
//   * tree_/items_/gizmos_ — table POINTERS (guarded by the header counts).
//   * the bridge's designs_/slotMap_ — engagement-scoped, re-derived from the
//     caller's gizmos.txt by ensureDesigns, and resetShipRecord wipes both
//     engagement records at EVERY resolveEngagement
//     (campaign_fleet_bridge.cpp), so saving them would be stale by
//     construction.
//   * the bridge's star/lane topology — the campaign bridge creates none
//     (campaign_fleet_bridge.cpp never calls addStar/addLane); a blob that
//     carried any would make the write FAIL with a named reason rather than
//     silently drop topology.
// THE SIX RNG STREAMS (rng_ + worldLcg_/homeLcg_/colonLcg_/orbitArtLcg_/
// visLcg_) ARE STATE: a resumed campaign must draw the same next values, so
// all six are serialized, and pin P2 (advance parity) fails if any is dropped.
#include <cstdint>
#include <cstring>  // std::memcpy in pod() (tSHIPYARD-5-SAVE build fix)
#include <memory>
#include <string>
#include <vector>

#include "game/campaign.h"
#include "game/campaign_fleet_bridge.h"
#include "game/shipsim.h"

namespace ascend::game {

inline constexpr uint32_t kSaveVersion = 4;  // v4 (tP10-SHIPNAME): the typed
// ship name (pendingDesignNamed + pendingDesignName) joins writePlanet/
// readPlanet and the planet equality check; a v3 file cannot carry it, so the
// reader refuses it by name (the v2 -> v3 bump precedent below).
// v3 (tQ11-SHIPARM-PORT): the
// ShipInTransit field triple posX/posY/posZ (vendor +0x9e/+0xa2/+0xa6) joins
// writeShip/readShip AND the shipPosLcg_ stream joins the LCG block; a v2
// file cannot carry them, so the reader refuses it by name (the v1 -> v2
// bump precedent: the tP9-NOBUILDPOPUP topic-17 field, camsave.cpp:189).
inline constexpr uint32_t kSaveMagic = 0x56415343u;  // 'CSAV' little-endian

// The caller's table set. A save names the table SIZES it was written against
// and a fingerprint of the dip files (values + display names + ability
// tokens); the restore REFUSES a mismatch instead of guessing — a campaign's
// state indexes into these tables (item ids, tech row ids, gizmo cidx), so a
// mismatched table set would silently misread the save.
struct CampaignSaveTables {
    const ResearchTree* tree = nullptr;
    const std::vector<PlanetItem>* items = nullptr;
    const std::vector<Gizmo>* gizmos = nullptr;
    std::vector<DipFile> aiDip;  // moved in (Campaign ctor takes them by value)
};

// Serialise a live campaign to the save image (in memory; the file layer is
// writeCampaignSave). Always succeeds for a well-formed campaign; returns the
// bytes.
std::vector<uint8_t> serializeCampaign(const Campaign& camp);

// Write path atomically: bytes -> <path>.tmp, then rename over <path>, so a
// reader (listSaveSlots' <4-byte TORN law, t366/t369) can never observe a
// half-written slot. False + named reason on any I/O failure (and the .tmp is
// removed, so a failed save leaves no partial slot).
bool writeCampaignSave(const Campaign& camp, const std::string& path,
                       std::string* err);

// Bounds-checked reader over a save image. Every accessor advances only on
// success and latches a named reason on the first short read; ok() is false
// from then on. Exposed (and a friend of Campaign) so the field-by-field
// reader lives next to the writer in camsave.cpp.
class CampaignSaveReader {
  public:
    CampaignSaveReader(const uint8_t* data, size_t len)
        : p_(data), n_(len) {}
    bool ok() const { return ok_; }
    const std::string& why() const { return why_; }
    size_t remaining() const { return n_ - pos_; }

    bool u8(uint8_t& v);
    bool u32(uint32_t& v);
    bool u64(uint64_t& v);
    bool i32(int& v);
    bool dbl(double& v);
    bool f32(float& v);  // tQ11-SHIPARM-PORT: the ship field triple
    bool boolean(bool& v);
    bool str(std::string& s);
    // Raw POD image (the file carries the writer's sizeof, checked against
    // this build's sizeof before any of these are read).
    template <class T>
    bool pod(T& v) {
        static_assert(std::is_trivially_copyable<T>::value,
                      "campaign save POD fields must be trivially copyable");
        if (!take(sizeof(T))) return false;
        std::memcpy(&v, p_ + pos_, sizeof(T));
        pos_ += sizeof(T);
        return true;
    }
    template <class T>
    bool podVec(std::vector<T>& v) {
        uint32_t count = 0;
        if (!u32(count)) return false;
        if (count > remaining() / sizeof(T)) return fail("short POD vector");
        v.assign(count, T{});
        for (uint32_t i = 0; i < count; i++)
            if (!pod(v[i])) return false;
        return true;
    }
    bool i32Vec(std::vector<int>& v);
    bool u8Vec(std::vector<uint8_t>& v);
    bool charVec(std::vector<char>& v);
    bool boolVec(std::vector<bool>& v);
    bool dblVec(std::vector<double>& v);
    // Named-failure latch (public: the friend reader readCampaignStateInto
    // latches domain failures the byte reader cannot see, e.g. a corrupt
    // mt19937 text image).
    bool fail(const char* reason) {
        if (ok_) { ok_ = false; why_ = reason; }
        return false;
    }

  private:
    bool take(size_t k) {
        if (pos_ + k > n_) { fail("short read"); return false; }
        return true;
    }
    const uint8_t* p_ = nullptr;
    size_t n_ = 0, pos_ = 0;
    bool ok_ = true;
    std::string why_;
};

// Read the header only (day/magic/version/guards) — the save screen's slot
// summary can use the day without parsing the body. Returns false with a named
// reason when the file is not a port save.
bool readCampaignSaveHeader(const std::vector<uint8_t>& bytes, uint32_t* day,
                            std::string* err);

// tP10-LOAD (user ruling 2026-12-24): the CONFIG PEEK — header + the first
// six body fields (the cfg block writeCampaignState writes first, in that
// exact order: seed, freeForAll, aiCount, starCount, initialPop,
// playerSpecies). A loader needs seed/aiCount/playerSpecies BEFORE
// deserializeCampaign because the dip-fingerprint guard demands the SAME dip
// set the save was written with, and that set is a pure function of the
// save's own config (buildCampaign loads raceNN.dip for owners 1..aiCount in
// speciesRosterDraw(cfg.seed, aiCount+1, cfg.playerSpecies) order — the
// tSYSSCR-21 roster law). Header-invalid files refuse with the header's own
// named reason.
struct SaveCfgPeek {
    uint32_t seed = 0;
    int aiCount = 0;
    int playerSpecies = -1;
    uint32_t day = 0;
};
bool peekSaveConfig(const std::vector<uint8_t>& bytes, SaveCfgPeek* out,
                    std::string* err);

// Full restore. Builds a Campaign against the caller's tables and reads every
// field into it; returns nullptr with a NAMED reason on any refusal (bad
// magic, bad version, ABI size change, table-count or dip fingerprint
// mismatch, short read, or a bridge blob carrying topology).
std::unique_ptr<Campaign> deserializeCampaign(
    const std::vector<uint8_t>& bytes, const CampaignSaveTables& tables,
    std::string* err);
std::unique_ptr<Campaign> loadCampaignSave(const std::string& path,
                                           const CampaignSaveTables& tables,
                                           std::string* err);

// tP10-LOAD (user ruling 2026-12-24 "when I load a save, it should go to
// the galaxy screen"): the ONE-CALL loader for a UI that knows only the
// dataRoot and a file path. Peeks the save's cfg (seed/aiCount/
// playerSpecies), rebuilds CampaignSaveTables from
// <dataRoot>/extracted/ascend00 exactly the way buildCampaign assembles
// them (restree.txt / planitem.txt / gizmos.txt + raceNN.dip files in
// speciesRosterDraw(seed, aiCount+1, playerSpecies) order — the tSYSSCR-21
// roster law, the ONLY order whose dip fingerprint passes the guard above),
// then runs loadCampaignSave. Refuses with a NAMED reason at the first
// missing table or header mismatch; never guesses a dip set.
std::unique_ptr<Campaign> loadCampaignSaveWithTablesFor(
    const std::string& path, const std::string& dataRoot, std::string* err);

// Full-field equality over the SAME inventory the writer serialises, MINUS
// scoreStars_ (derived state, never serialized — t284 law; pin P4 asserts it
// is 0 after a load and agrees after the next advance). Mismatch -> false and,
// when `what` is non-null, the first differing field's name. This is the
// mechanism behind pins P1/P2: if the writer drops a field, the loaded
// campaign differs from the saved one HERE.
bool campaignStateEqual(const Campaign& a, const Campaign& b,
                        std::string* what = nullptr);

}  // namespace ascend::game
