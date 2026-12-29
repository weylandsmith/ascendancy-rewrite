// SPDX-License-Identifier: GPL-3.0-or-later

// ascendancy — reimplementation entry point.
//
// Current scope (docs/PLAN.md P3): boot SDL2 headless-able, locate and load
// the original extracted data through the verified readers, print an
// inventory, and run a stub turn loop. Game systems arrive in P4 in the PLAN
// order; each one cites docs/ for its constants (PLAN rule 1).
#include <SDL.h>
#include <SDL_mixer.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "formats/bin_table.h"
#include "formats/cob.h"
#include "formats/flic.h"
#include "formats/fnt.h"
#include "game/campaign.h"
#include "game/camsave.h"  // tP10-LOAD: loadCampaignSaveWithTablesFor
#include "game/diplomacy.h"
#include "game/economy.h"
#include "game/launchpaths.h"  // tLAUNCH-0ARGS: zero-switch data/saves law (D47)
#include "game/mapgen.h"
#include "game/observer.h"
#include "game/research.h"
#include "game/species.h"
#include "game/starstat.h"
#include "ui/menulaw.h"  // t393: loadNewgameLore for the New Game screen
#include "ui/ui.h"

#ifndef ASCENDANCY_SOURCE_DIR
#define ASCENDANCY_SOURCE_DIR "."
#endif

namespace fs = std::filesystem;
using ascend::formats::BinTable;
using ascend::formats::CobArchive;

namespace {

struct Options {
    // tLAUNCH-0ARGS (D47): dataRoot is RESOLVED after parseArgs by
    // ascend::game::resolveLaunchPaths (launch-dir ./data, exe-dir ./data,
    // $ASCENDANCY_DATA, compiled-in repo root). The compiled-in default
    // remains the last candidate, so a dev checkout still just works.
    fs::path dataRoot = ASCENDANCY_SOURCE_DIR;
    bool dataExplicit = false;  // --data seen: overrides the whole search
    int turns = 0;                              // 0 = interactive
    bool headless = false;                      // SDL dummy driver, no audio
    int campaign = 0;                           // N turns of seeded campaign
    unsigned seed = 1;
    bool seedExplicit = false;  // tNAME-1: --seed seen (vendor record-seed leg
                                // 0x21489 cmp -1: only an explicit seed wins)
    bool ui = false;                            // P5a window (docs/re/ui-runtime.md)
    bool uiExplicit = false;  // tLAUNCH-0ARGS: --ui seen (bare launch also
                              // defaults ui=true via uiDefaultFor)
    bool autoplay = false;
    bool resume = false;                        // t385: boot straight to Campaign
    bool audio = false;                         // SDL2_mixer (docs/re/audio.md §5)
    bool noAudio = false;                       // t395: explicit opt-out (UI default is ON)
    bool mute = false;                          // load everything, volume 0
    bool audioTrace = false;                    // t388b: print per played sound
    bool dbgRes = false;                        // tRS-V2w: dbg-res lines per turn
    bool dbgFleetHome = false;                  // tSYSSCR-9h: witness hook —
                                                // inject one player ship AT
                                                // the home star (the port's
                                                // fleet_ is transit-only and
                                                // the player never launches
                                                // one, so the system-view
                                                // ship row (F46 LOOP A) has
                                                // no live data path until
                                                // OQ-019; witness-only)
    bool dbgPendingBuild = false;               // tP9SYSWITE-1 witness hook:
                                                // order a project on the home
                                                // star at boot so the system-
                                                // view build-marker arm
                                                // (pendingItemFor>=0) has a
                                                // live data path; witness-only
    int dbgSeenTech = -1;                       // tSYSSCR-12: mark this row
                                                // KNOWN+SEEN at boot (the
                                                // vendor completion pair
                                                // 0x46c4d+0x46c5d) so the
                                                // research tree shows the
                                                // frame-3 NEW badge; -1 off;
                                                // witness-only
    int dbgResItems = 0;                        // tP9-Q12b: witness hook —
                                                // add N Laboratories (planitem
                                                // row 2, res field 1) to the
                                                // home star so the research
                                                // pane's rate>0 "(N days)" arm
                                                // (FUN_00046de0 sum) has a
                                                // live data path; 0 off;
                                                // witness-only
    bool dbgAttackDemo = false;                 // tP13-PLAYTEST witness hook:
                                                // player ship WITH a fitted
                                                // weapon + one enemy ship in
                                                // the SAME star, the whole
                                                // state the L6 attack chain
                                                // (0x4b8e4 both-kind-4 +
                                                // same-star + TARGETSHIP
                                                // gizmo) needs and no boot
                                                // path produces; witness-only
    int playerSpecies = -1;                     // specnum 0..20 (docs/re/species.md)
    int stars = 50;                             // galaxy density (t78 ladder
                                                // 15/25/50/75/100; mapgen.md
                                                // OQ-012(a))
    bool flic = false;                          // decode both vendor FLCs (docs/re/flc.md)
    bool fonts = false;                         // load all vendor .fnt faces (docs/re/fnt.md)
    int introFrames = -1;                       // -1 off; >=0: play intro, cap N frames (0=all)
    std::string saveFile;                       // t382: --save OBSERVER boot
    std::string savesDir;                       // t387: --saves DIR (load list)
    int playerWarAt = -1;                       // tAI-DIPFIX-R2: scripted
                                                // player-hostility prefix —
                                                // declare war on every AI at
                                                // turn N (headless victory
                                                // shape, see runCampaign)
};

bool parseArgs(int argc, char** argv, Options* o) {
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        if (a == "--data" && i + 1 < argc) {
            o->dataRoot = argv[++i];
            o->dataExplicit = true;  // tLAUNCH-0ARGS: skip the search
        }
        else if (a == "--turns" && i + 1 < argc)
            o->turns = std::atoi(argv[++i]);
        else if (a == "--headless")
            o->headless = true;
        else if (a == "--campaign" && i + 1 < argc)
            o->campaign = std::atoi(argv[++i]);
        else if (a == "--player-war-at" && i + 1 < argc)
            o->playerWarAt = std::atoi(argv[++i]);
        else if (a == "--seed" && i + 1 < argc) {
            o->seed = static_cast<unsigned>(std::atol(argv[++i]));
            o->seedExplicit = true;  // tNAME-1
        }
        else if (a == "--ui") {
            o->ui = true;
            o->uiExplicit = true;  // tLAUNCH-0ARGS
        }
        else if (a == "--autoplay")
            o->autoplay = true;
        else if (a == "--resume")
            o->resume = true;  // t385: Resume-equivalent boot (skip title click)
        else if (a == "--audio")
            o->audio = true;
        else if (a == "--no-audio")
            o->noAudio = true;  // t395: UI audio is default-ON; this opts out
        else if (a == "--mute")
            o->mute = true;
        else if (a == "--audio-trace")
            o->audioTrace = true;  // t388b headless SFX wiring instrument
        else if (a == "--dbg-res")
            o->dbgRes = true;  // tRS-V2w per-turn research-channel instrument
        else if (a == "--dbg-fleet-home")
            o->dbgFleetHome = true;  // tSYSSCR-9h witness hook (see Options)
        else if (a == "--dbg-pending-build")
            o->dbgPendingBuild = true;  // tP9SYSWITE-1 witness hook (see Options)
        else if (a == "--dbg-seen-tech" && i + 1 < argc)
            o->dbgSeenTech = std::atoi(argv[++i]);  // tSYSSCR-12 witness hook
        else if (a == "--dbg-res-items" && i + 1 < argc)
            o->dbgResItems = std::atoi(argv[++i]);  // tP9-Q12b witness hook
        else if (a == "--dbg-attack-demo")
            o->dbgAttackDemo = true;  // tP13-PLAYTEST witness hook (see Options)
        else if (a == "--species" && i + 1 < argc)
            o->playerSpecies = std::atoi(argv[++i]);
        else if (a == "--stars" && i + 1 < argc)
            o->stars = std::atoi(argv[++i]);
        else if (a == "--flic")
            o->flic = true;
        else if (a == "--fonts")
            o->fonts = true;
        else if (a == "--intro" && i + 1 < argc)
            o->introFrames = std::atoi(argv[++i]);
        else if (a == "--save" && i + 1 < argc)
            o->saveFile = argv[++i];
        else if (a == "--saves" && i + 1 < argc)
            o->savesDir = argv[++i];  // t387: supply-your-own saves dir
        else if (a == "--help")
            return false;
        else {
            std::printf("unknown argument: %s\n", a.c_str());
            return false;
        }
    }
    return true;
}

void usage() {
    std::printf(
        "usage: ascendancy                       # zero switches: UI + auto\n"
        "            data (./data, exe-dir data, $ASCENDANCY_DATA, repo\n"
        "            root) + saves to ./savegames (tLAUNCH-0ARGS, D47)\n"
        "  --data ROOT   directory containing extracted/ (default: repo root).\n"
        "                The .cob archives are OPTIONAL — next to ROOT (or in\n"
        "                ROOT/game) they add the .bin container cross-check;\n"
        "                without them boot names each skipped archive and runs\n"
        "                (tDATA-COB-OPTIONAL; README §Supply your own data)\n"
        "  --saves DIR   save-slot dir (default: ./savegames off the launch\n"
        "                dir, created on first save; tLAUNCH-0ARGS)\n"
        "  --turns N     run N turns of the turn loop then exit\n"
        "  --headless    SDL dummy video driver, no audio device\n"
        "  --audio       SDL2_mixer: all 86 soundfx + cited tunes (docs/re/audio.md)\n"
        "  --no-audio    never open an audio device (t395: --ui audio is ON by\n"
        "                default; a silent-degrade line always prints)\n"
        "  --mute        load audio but master volume 0\n"
        "  --audio-trace print one line per played sound (wiring instrument)\n"
        "  --dbg-res     print 'dbg-res t<turn> owner <o> bucket <b> add <a>\n"
        "                prog <p> cost <c>' per owner per turn (tRS-V2w)\n"
        "  --dbg-attack-demo tP13 witness hook: player ship WITH a fitted\n"
        "                Mass Barrage Gun + one enemy ship in the home star\n"
        "                (the L6 attack-chain witness state; witness-only)\n"
        "  --campaign N  play N turns of a seeded campaign (docs/re/turnloop.md)\n"
        "  --seed S      seed for --campaign (default 1)\n"
        "  --ui          boot to the TITLE SCREEN (t385, docs/re/boot.md);\n"
        "                campaign is one transition away (RESUME button)\n"
        "  --resume      with --ui: pre-select Campaign (Resume-equivalent\n"
        "                boot — what the autoplay gates use)\n"
        "  --autoplay    with --ui: advance a turn every 250 ms\n"
        "  --species N   play as species specnum N (0..20, docs/re/species.md);\n"
        "                default -1 = human, no special ability\n"
        "  --stars N     galaxy size; original density ladder measured\n"
        "                15/25/50/75/100 stars (mapgen.md OQ-012(a); default 50)\n"
        "  --flic        decode both vendor FLC videos end-to-end (docs/re/flc.md)\n"
        "  --fonts       load all vendor .fnt faces + ink census (docs/re/fnt.md)\n"
        "  --intro N     play the vendor intro (intro65a.flc), N frames cap (0=all)\n"
        "  --save FILE   READ-ONLY OBSERVER boot: print the day, star map and\n"
        "                ship field of a save file, then exit. Accepts a\n"
        "                dosbox-x savestate ZIP (ring .sav) or a native raw\n"
        "                .SAV. This is NOT gameplay: no orders, no writes,\n"
        "                no simulation advance (order UI awaits a selection\n"
        "                widget; right-click deselect law banked, selfplay.md)\n"
        "  --saves DIR   t387: directory the title LOAD screen lists\n"
        "                (supply-your-own .SAV slots only — NEVER game/).\n"
        "                Default: <data>/saves when it exists; an absent\n"
        "                dir is an honest empty list.\n");
}

// Loads the three archives from the ORIGINAL game/ directory, because the
// verified container spec is the archive itself (docs/FINDINGS.md P1a). The
// extracted/ tree is used as the cross-check corpus.
//
// tDATA-COB-OPTIONAL (2026-12-21, queue row Q11): the archives are OPTIONAL.
// A MISSING archive is recorded in `skipped` and the boot continues; a
// present archive that fails to PARSE is still reported per-archive (corrupt
// supplied data is worth naming, but no longer aborts the run either — the
// cross-check is a cross-check, not a dependency). Rationale, measured
// (docs/re/_wip_tDATACOB1.md F1): nothing reads these archives after boot —
// `archives` is consumed only by the boot report line below, and every
// play-time reader opens dataRoot/extracted/... . The .bin parse therefore
// stays exactly what it always was, a CONTAINER cross-check, and it runs over
// whatever archives did load (all 7 .bin tables live in ascend02.cob).
struct GameData {
    std::vector<CobArchive> archives;
    int bin_tables = 0;
    // tDATA-COB-OPTIONAL: one line per archive NOT loaded ("ascend01.cob:
    // not found under <dir>", "ascend02.cob: <parse error>"). Printed at boot
    // so the degrade is visible, never silent.
    std::vector<std::string> skipped;
    bool ok = false;
};

bool loadGameData(const Options& o, GameData* g, std::string* err) {
    // game/ sits next to the repo root; allow --data to point at either.
    fs::path game = o.dataRoot / "game";
    if (!fs::exists(game)) game = o.dataRoot;
    for (const char* name : {"ascend00.cob", "ascend01.cob", "ascend02.cob"}) {
        const fs::path p = game / name;
        if (!fs::exists(p)) {
            // tDATA-COB-OPTIONAL: absent containers are a NAMED SKIP. The
            // extracted/ tree (the only thing gameplay reads) is complete
            // without them; dataRootUsable already refused the dir if THAT
            // were missing.
            g->skipped.push_back(std::string(name) + ": not found under " +
                                 game.string());
            continue;
        }
        std::string aerr;
        auto a = CobArchive::load(p, &aerr);
        if (!a) {
            // Present but unparseable: name it and carry on. The cross-check
            // is the only consumer, so a bad container degrades the cross-check
            // rather than the game (docs/re/_wip_tDATACOB1.md F2 item 3).
            g->skipped.push_back(std::string(name) + ": " + aerr);
            continue;
        }
        g->archives.push_back(std::move(*a));
    }
    for (const auto& a : g->archives) {
        for (const auto& e : a.entries()) {
            const size_t dot = e.name.rfind('.');
            if (dot == std::string::npos || e.name.compare(dot, 4, ".bin") != 0) continue;
            const uint8_t* p = nullptr;
            uint32_t n = 0;
            if (!a.find(e.name, &p, &n)) continue;
            std::string e2;
            if (BinTable::parse(p, n, &e2)) ++g->bin_tables;
        }
    }
    // ok stays true even when every container was skipped: the caller's real
    // requirement is the extracted tree, which dataRootUsable already checked.
    // `err` names the skips so a caller that cares can print one line; it is
    // no longer a refusal signal.
    g->ok = true;
    return true;
}

}  // namespace


// Shared campaign builder for --campaign and --ui (docs/re/turnloop.md).
// The tables are function-local statics because Campaign stores pointers into
// them (research tree, item/gizmo tables).
// tNG-B B4: `apply` (optional) is the New Game wheel triple the Begin press
// produced (ui::NewGameSettings). Vendor law [verified begin block
// 0x52a44..0x52b75 + arms 0x52dfe/0x52e8d pass eax=0x12e10 == THE play
// state base]: the wheel state IS the play state (state-identity), so a
// Begin-built campaign takes starCount from the density rung, TOTAL owners
// from the species word (owners-1 AIs; NUMCONTROLS 7 caps at Seven) and the
// byte[0x13bc4] value from the atmosphere wheel (0x52b44). Null apply =
// pre-B4 behaviour (the built defaults / --resume path).
std::unique_ptr<ascend::game::Campaign> buildCampaign(
    const Options& o, std::string* err,
    const ascend::ui::NewGameSettings* apply = nullptr) {
    namespace ag = ascend::game;
    static const ag::ResearchTree tree =
        ag::ResearchTree::loadFromFile(
            (o.dataRoot / "extracted/ascend00/restree.txt").string(), *err);
    static const std::vector<ag::PlanetItem> items =
        ag::loadPlanItems((o.dataRoot / "extracted/ascend00/planitem.txt").string(), *err);
    static const std::vector<ag::Gizmo> gizmos =
        ag::loadGizmos((o.dataRoot / "extracted/ascend00/gizmos.txt").string(), *err);
    const fs::path d0 = o.dataRoot / "extracted" / "ascend00";
    // t294 (OQ-016 residue 3 CLOSED): the original loads the terrain weight
    // rows / surface grid / pop-growth scalar from planitem.txt at scenario
    // init (FUN_00037fc0, income-law.md S10 t294). Load them here so a modded
    // planitem.txt drives world-gen exactly like the vendor exe; on load
    // failure fall back to the MEASURED vendor table (identical values) and
    // keep the error visible only if the item table also failed.
    ag::TerrainTables terrain = ag::vendorTerrainTables();
    {
        std::string terrErr;
        if (!ag::loadTerrainTables((d0 / "planitem.txt").string(), terrain, terrErr))
            terrain = ag::vendorTerrainTables();
    }
    auto stats = ag::StarStats::load(d0 / "starstat.txt", err);
    if (!stats) return nullptr;
    auto names = ag::loadStarNames(d0 / "names.txt", err);
    if (names.empty()) return nullptr;
    if (items.size() != 39 || gizmos.size() != 76) {
        *err = "table counts wrong: items " + std::to_string(items.size()) +
               " gizmos " + std::to_string(gizmos.size());
        return nullptr;
    }
    // Species roster cross-checked against help.txt (race02's tokenless
    // header resolves via its help-abil02 title; docs/re/abilities.md §1).
    static std::vector<ag::SpeciesInfo> roster;
    if (roster.empty() && !ag::loadAbilities(d0.string(), &roster, err))
        return nullptr;
    // tSPEC-1: on the Begin handoff the RACELIST pick IS the player species
    // (vendor: word[win+0xb3] -> race-row+7 at click time -> worldgen home
    // TABLES; docs/re/_wip_tSPEC1.md S1/S2). The CLI --species stays the
    // authority on every non-Begin build (headless matrix, --campaign).
    const int playerSpecies =
        (apply && apply->set) ? apply->species : o.playerSpecies;
    if (playerSpecies < -1 || playerSpecies >= static_cast<int>(roster.size())) {
        *err = "player species " + std::to_string(playerSpecies) +
               " out of range 0.." + std::to_string(roster.size() - 1);
        return nullptr;
    }
    // Six AI races = first six specnums that are not the player's [documented
    // default policy; the original's slot assignment is runtime-blocked].
    // tNG-B B4: a Begin-built campaign loads owners-1 AI races instead (the
    // species wheel is TOTAL races incl. the player — word[state+0xd88] ==
    // the race-count global 0x13b98, B2/t295 S1), capped by NUMCONTROLS 7.
    const int aiWant =
        apply && apply->set ? std::max(0, std::min(7, apply->owners) - 1) : 6;
    // tSYSSCR-21 ROSTER LAW (docs/re/income-law.md S-TSYSSCR21): the
    // owner->specnum map is the vendor rejection sample (fn 0x22ce4 tail
    // 0x22f6c), NOT ascending order. The dip files + abilities must follow
    // the roster (owner i+1 takes ai[i]) the way the vendor's 0x44290
    // parameter-load hook keys off row+1 (specnum). The roster draw consumes
    // its OWN isolated LCG (speciesRosterDraw, salted cfg.seed) — mapgen and
    // world-gen streams untouched. Seed must be final here: the Begin
    // handoff seed (tNAME-1) is the game seed on the apply path.
    const unsigned gameSeed = (apply && apply->set) ? apply->seed : o.seed;
    const std::vector<int> rosterSpecs =
        ag::speciesRosterDraw(gameSeed, aiWant + 1, playerSpecies);
    std::vector<ag::DipFile> ai;
    std::vector<ag::SpeciesAbility> abilities;
    for (int ri = 1; ri < int(rosterSpecs.size()); ++ri) {
        const int specnum = rosterSpecs[size_t(ri)];
        char name[32];
        std::snprintf(name, sizeof(name), "/race%02d.dip", specnum);
        ag::DipFile df;
        if (!df.loadFromFile(d0.string() + name, err)) return nullptr;
        abilities.push_back(roster[std::clamp(specnum, 0, int(roster.size()) - 1)].ability);
        ai.push_back(std::move(df));
    }
    ag::CampaignConfig cfg;
    cfg.seed = o.seed;
    cfg.playerSpecies = playerSpecies;
    cfg.terrain = terrain;  // t294: planitem.txt-sourced world-gen tables
    ag::MapConfig mc;
    mc.seed = o.seed;
    mc.starCount = o.stars;   // t78 density ladder (mapgen.md OQ-012(a))
    if (apply && apply->set) {
        // tNG-B B4 state-identity apply: the wheel triple IS the play
        // scenario (see buildCampaign header comment).
        cfg.aiCount = aiWant;
        cfg.starCount = apply->stars;
        cfg.govByte = apply->gov;
        mc.starCount = apply->stars;
        // tNAME-1 (D33-L3): the handoff seed is the per-game world seed
        // (vendor fresh-run srand 0x213fc feeds worldgen 0x238e8's one LCG
        // stream — the star-name draw IS the seed draw). CLI --seed stays
        // authority on every non-Begin leg (headless matrix untouched).
        cfg.seed = apply->seed;
        mc.seed = apply->seed;
    }
    ag::Galaxy g = ag::MapGenerator(mc, *stats, names).generate();
    return std::make_unique<ag::Campaign>(cfg, g, &tree, items, gizmos, ai,
                                          abilities, err);
}

// t393: New Game screen inputs for runTitleScreen. Both are process-lifetime
// statics (the title loop keeps the pointers; --ui runs one title session per
// process). rosterForUi reuses the SAME load law as buildCampaign (21 specnum
// entries, race02 via help.txt); loreForUi reads newgame.txt supply-your-own
// style — a refusal yields an empty vector (screen draws without lore, honest
// degrade, no fake text).
const std::vector<ascend::game::SpeciesInfo>& rosterForUi(const Options& o) {
    static std::vector<ascend::game::SpeciesInfo> v;
    if (v.empty()) {
        std::string err;
        const fs::path d0 = o.dataRoot / "extracted" / "ascend00";
        if (!ascend::game::loadAbilities(d0.string(), &v, &err)) {
            std::printf("ui roster refused: %s\n", err.c_str());
            v.clear();
        }
    }
    return v;
}

const std::vector<std::string>& loreForUi(const Options& o) {
    static std::vector<std::string> v;
    static bool tried = false;
    if (!tried) {
        tried = true;
        std::string err;
        if (!ascend::ui::loadNewgameLore(
                (o.dataRoot / "extracted" / "ascend00" / "newgame.txt").string(),
                &v, &err)) {
            std::printf("ui lore refused: %s\n", err.c_str());
            v.clear();
        }
    }
    return v;
}

// Seeded campaign to victory: docs/re/turnloop.md. Returns process exit code
// (0 when a victory was reached within --campaign turns).
int runCampaign(const Options& o) {
    namespace ag = ascend::game;
    std::string err;
    auto c = buildCampaign(o, &err);
    if (!c) { std::printf("campaign: %s\n", err.c_str()); return 1; }
    c->setDbgRes(o.dbgRes);  // tRS-V2w instrument
    std::printf("campaign seed=%u stars=%zu lanes=%zu ai=6\n", o.seed,
                c->galaxy().stars.size(), c->galaxy().lanes.size());
    // tAI-DIPFIX-R2 SCRIPTED-HOSTILITY PREFIX (§23.4 adjudication, doctrine in
    // docs/re/_wip_tAI-dipfix.md): under the CITED drift law at the measured
    // gov byte the AI drifts UP and NEVER declares war — matching the vendor
    // corpus (16/16 player-party wars, ZERO AI-initiated in trusted rows; the
    // corpus sessions all have a human provoking). So a headless run that must
    // RESOLVE needs the same thing every corpus session has: player
    // hostility. --player-war-at N opens war on every AI at turn N (the
    // human's first strike; the AI then answers through the cited channels
    // applyAttackDipCost 0x43a4c / guaranteeWarOnInvasion 0x3a25a / chooser).
    // This is scenario input, NOT a law change: without the flag the galaxy
    // idles peacefully exactly like the vendor's unattended game.
    for (int t = 0; t < o.campaign && !c->over(); ++t) {
        if (o.playerWarAt >= 0 && c->turn() >= o.playerWarAt) {
            for (int e = 1; e < c->ownerCount(); ++e)
                if (c->starsOwned(e) > 0) c->setWarForTest(ascend::game::kPlayer, e, true);
        }
        c->advance();
        std::printf("%s\n", c->traceLine().c_str());
    }
    for (const auto& ev : c->events())
        std::printf("  [t%d] %s\n", ev.turn, ev.text.c_str());
    if (c->over()) {
        std::printf("VICTORY %s via %s.txt on turn %d (score %d%%)\n",
                    ag::victoryName(c->victory()), ag::victoryConditionFile(c->victory()),
                    c->turn(), c->playerScorePct());
        return 0;
    }
    std::printf("no victory after %d turns\n", o.campaign);
    return 1;
}

// t382 OBSERVER boot (--save FILE): read-only report of day + star map +
// ship field. Returns exit code (0 on a successful read; 1 with the honest
// refusal reason otherwise — never a clamp). NO writes, NO SDL, NO archives:
// runs before loadGameData like the other media smokes.
int runObserver(const Options& o) {
    namespace ag = ascend::game;
    std::error_code ec;
    const fs::path p = o.saveFile;
    if (!fs::exists(p, ec)) {
        std::printf("observer: no such file: %s\n", p.string().c_str());
        return 1;
    }
    std::vector<uint8_t> file;
    {
        std::ifstream f(p, std::ios::binary);
        file.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    }
    if (file.empty()) { std::printf("observer: empty file\n"); return 1; }

    std::vector<ag::Observer::StarRow> stars;
    std::vector<ag::Observer::ShipRow> ships;
    uint32_t day = 0;
    std::string err;
    const bool isZip = file.size() > 4 && file[0] == 'P' && file[1] == 'K';
    if (isZip) {
        // Anchor-vote payload (same corpus file the t360 parser pins use).
        std::vector<uint8_t> payload;
        {
            std::ifstream g(fs::path(ASCENDANCY_SOURCE_DIR) / "work/ascend_payload.bin",
                            std::ios::binary);
            payload.assign(std::istreambuf_iterator<char>(g), std::istreambuf_iterator<char>());
        }
        if (!ag::Observer::importSavestate(p.string(), payload, &day, &stars, &ships, &err)) {
            std::printf("observer: REFUSED (%s)\n", err.c_str());
            return 1;
        }
        std::printf("observer: savestate %s  day %u (u32@0 law via turn counter)\n",
                    p.filename().string().c_str(), day);
    } else {
        day = ag::Observer::rawDay(file);
        std::printf("observer: native save %s  day %u (u32@0 law)\n",
                    p.filename().string().c_str(), day);
        const bool okStars = ag::Observer::parseRawStarBlock(file, &stars, &err);
        if (!okStars) std::printf("observer: star table REFUSED (%s)\n", err.c_str());
        const bool okShips = ag::Observer::parseRawShipBlock(file, &ships, &err);
        if (!okShips) std::printf("observer: ship block REFUSED (%s)\n", err.c_str());
        if (!okStars && !okShips) return 1;  // not a save file at all
    }

    // Fleet roster (imported into a ShipSim via the t361 fromRecord law; the
    // sim is BUILT, never advanced — observer scope).
    auto sim = ag::Observer::buildSim(day, stars, ships);
    std::printf("fleet: %zu live records, sim census %d\n", ships.size(), sim.liveCount());
    for (const auto& row : ships) {
        std::printf("  s%-3d own=%u kind=%d pos=(%.0f,%.0f,%.0f)", row.rec.slot,
                    row.rec.ownerRace, row.rec.orderKind, row.rec.pos[0],
                    row.rec.pos[1], row.rec.pos[2]);
        if (row.targetStar >= 0 && row.targetStar < int(stars.size()))
            std::printf(" -> %s", stars[size_t(row.targetStar)].name.c_str());
        if (!row.name.empty()) std::printf("  %s", row.name.c_str());
        std::printf("\n");
    }

    // TWO separate frames, no claimed projection (frame residue named in
    // docs/re/_wip_t382.md S3): star table span ~±430, ship field on the
    // 32-aligned world grid span ~±2300.
    if (!stars.empty()) {
        std::vector<float> xs, zs;
        std::vector<char> gl;
        for (const auto& s : stars) {
            xs.push_back(s.pos[0]); zs.push_back(s.pos[2]);
            gl.push_back(s.owner ? 'O' : 'o');  // shape, not colour
        }
        std::printf("\nSTAR TABLE (star-record frame; 'o' unowned, 'O' owned):\n");
        std::printf("%s", ag::Observer::renderMap(xs, zs, gl, 72, 24).c_str());
    }
    if (!ships.empty()) {
        std::vector<float> xs, zs;
        std::vector<char> gl;
        for (const auto& r : ships) {
            xs.push_back(r.rec.pos[0]); zs.push_back(r.rec.pos[2]);
            gl.push_back(char('0' + (r.rec.orderKind > 5 ? 0 : r.rec.orderKind)));
        }
        std::printf("\nSHIP FIELD (32-aligned world frame; digit = order kind):\n");
        std::printf("%s", ag::Observer::renderMap(xs, zs, gl, 72, 24).c_str());
    }
    return 0;
}

int main(int argc, char** argv) {
    Options o;
    if (!parseArgs(argc, argv, &o)) {
        usage();
        return 2;
    }
    // tLAUNCH-0ARGS (D47 user ruling 2026-12-18/19): a launch with ZERO
    // switches opens the UI. Any explicit mode switch (--headless/--turns/
    // --campaign-without---ui/--flic/--fonts/--intro/--save) keeps the old
    // non-UI path so every existing harness invocation is untouched
    // (census docs/re/_wip_tLAUNCH0ARGS.md F1: gate.sh runs --headless
    // --turns 3, --turns 2 under xvfb, --headless --campaign N — none
    // relies on the bare launch being headless).
    o.ui = ascend::game::uiDefaultFor(o.uiExplicit, o.headless, o.turns,
                                      o.campaign, o.flic, o.fonts,
                                      o.introFrames >= 0,
                                      !o.saveFile.empty());
    if (!o.saveFile.empty()) return runObserver(o);  // observer needs no data
    // tLAUNCH-0ARGS DATA SEARCH (docs/re/_wip_tLAUNCH0ARGS.md F2): launch-dir
    // ./data first (the D47 documented layout), then the executable's own
    // dir/data (double-click), then $ASCENDANCY_DATA, then the compiled-in
    // repo root; --data overrides the whole search. A candidate is usable
    // iff it holds extracted/ascend00 AND ascend00.cob (root or game/).
    // exeDir via /proc/self/exe (Linux; the port's only shipped platform).
    {
        std::error_code ec;
        const fs::path exe = fs::read_symlink("/proc/self/exe", ec);
        const std::string exeDir =
            ec ? std::string(".") : exe.parent_path().string();
        const char* envData = std::getenv("ASCENDANCY_DATA");
        const auto lp = ascend::game::resolveLaunchPaths(
            fs::current_path(ec).string(), exeDir, envData ? envData : "",
            ASCENDANCY_SOURCE_DIR,
            o.dataExplicit ? o.dataRoot.string() : std::string(), o.savesDir);
        if (lp.dataRoot.empty()) {
            std::printf("ascendancy: no game data found. Searched:\n");
            for (const auto& s : lp.searched)
                std::printf("  %s\n", s.c_str());
            std::printf("Expected a directory holding extracted/ascend00 "
                        "(the .cob archives are OPTIONAL — unpack them with "
                        "scripts/cob.py; README §Supply your own data), "
                        "placed as ./data off the launch folder, or pass "
                        "--data DIR.\n");
            return 1;
        }
        o.dataRoot = lp.dataRoot;
        o.savesDir = lp.savesDir;  // --saves already folded in by the resolver
        // tDATA-COB-OPTIONAL: the launch line now names the container state
        // too, so "the cross-check did not run because no .cob is here" is
        // visible at boot rather than inferred from a missing line.
        std::printf("launch: data %s  saves %s  archives %s  ui %s\n",
                    o.dataRoot.string().c_str(),
                    o.savesDir.empty() ? "(none)" : o.savesDir.c_str(),
                    lp.archives.empty() ? "none (optional, cross-check skipped)"
                                        : lp.archives.c_str(),
                    o.ui ? "default-on" : "off (explicit mode switch)");
        std::fflush(stdout);
    }
    // tNAME-1 (D33-L3) FRESH-RUN SEED LAW [verified disasm FUN_00020fd4 —
    // the game's own main(), sole call site 0x7b817]: 0x213f7 call 0x7821c
    // (clock accumulator via 0x7b5c0/0x7b683) then 0x213fc call 0x78273 =
    // srand() on the single Borland LCG 0x7824f BEFORE any worldgen; the
    // record/scenario leg (0x21480 mov ebx,[esp+0x550]; 0x21489 cmp ebx,-1;
    // je keeps the clock seed, else 0x21490 srand(stored seed)) overrides
    // ONLY with an explicit seed. Worldgen 0x238e8 draws every per-star/
    // per-planet parameter (0x23da4 %5+1, 0x23a86 %5, 0x23a97 %11) from
    // that one stream, so a fresh game re-draws the whole name/position/
    // type layout — the star-name variation D33-L3 is the seed draw (the
    // names.txt POOL is fixed, mapgen.md S2; corpus: 25 fresh vendor
    // lineages, 25 distinct home star bases, home CELLS constant per spec
    // — scripts/tname1_homename_census.py). PORT: only the INTERACTIVE UI
    // boot draws the clock seed (headless default stays 1 — every gate /
    // matrix / playthrough run passes --seed explicitly, so the seed-
    // identity contracts are untouched); --seed is authority everywhere,
    // exactly the vendor's cmp -1 leg.
    if (o.ui && !o.seedExplicit) {
        const auto ns = std::chrono::system_clock::now().time_since_epoch()
                            .count();
        o.seed = static_cast<unsigned>(ns) ^
                 static_cast<unsigned>(static_cast<uint64_t>(ns) >> 32);
        std::printf("main: fresh-run seed %u (clock; --seed overrides)\n",
                    o.seed);
    }
    if (o.headless) SDL_SetHint(SDL_HINT_VIDEODRIVER, "dummy");

    // FLC decode report (docs/re/flc.md): replay both vendor videos through
    // the port and print the headline facts. Deliberately BEFORE the archive
    // load so a --flic run is a codec-only smoke.
    if (o.flic) {
        int rc = 0;
        for (const std::string& p : {(o.dataRoot / "game/logic.flc").string(),
                                     (o.dataRoot / "extracted/ascend02/data/intro65a.flc").string()}) {
            ascend::formats::Flic f;
            std::string err;
            if (!f.load(p, &err)) {
                std::printf("flic load FAILED %s: %s\n", p.c_str(), err.c_str());
                rc = 1;
                continue;
            }
            int frames = 0, repaired = 0;
            const bool ok = f.replay([&](int, const uint8_t*, const uint8_t*) { ++frames; },
                                     &err, &repaired);
            if (!ok) {
                std::printf("flic replay FAILED %s: %s\n", p.c_str(), err.c_str());
                rc = 1;
                continue;
            }
            std::printf("flic ok: %s %dx%d speed %ums frames %d (repaired FLI_COPY %d)\n",
                        fs::path(p).filename().c_str(), f.width(), f.height(),
                        f.speedMs(), frames, repaired);
        }
        return rc;
    }

    // Vendor .fnt faces (docs/re/fnt.md, OQ-017): load all three, render a
    // probe string, print per-font facts. Codec-only smoke (before archives).
    if (o.fonts) {
        int rc = 0;
        for (const std::string& p : {(o.dataRoot / "extracted/ascend01/data/smfont.fnt").string(),
                                     (o.dataRoot / "extracted/ascend01/data/bigfont.fnt").string(),
                                     (o.dataRoot / "extracted/ascend02/data/intro.fnt").string()}) {
            ascend::formats::Font f;
            std::string err;
            if (!f.load(p, &err)) {
                std::printf("font load FAILED %s: %s\n", p.c_str(), err.c_str());
                rc = 1;
                continue;
            }
            // Render "Ascendancy 1995" to a scanline strip to prove glyph
            // iteration works on the real bytes (sum of ink, like the test).
            std::string probe = "Ascendancy 1995";
            uint64_t ink = 0;
            for (char c : probe) {
                const auto& g = f.glyph(uint8_t(c));
                for (uint32_t i = 0; i < g.width * uint32_t(f.height()); i++)
                    ink += g.px[i] != 0xFF;
            }
            std::printf("font ok: %s h=%d ink('%s')=%llu census=%llu\n",
                        fs::path(p).filename().c_str(), f.height(), probe.c_str(),
                        (unsigned long long)ink, (unsigned long long)f.inkCensus());
        }
        return rc;
    }

    // Vendor intro playback (docs/re/flc.md; intro = docs/re/media.md §1).
    // Runs BEFORE the archive load so it is a self-contained media smoke.
    if (o.introFrames >= 0) {
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
            std::printf("SDL_Init failed: %s\n", SDL_GetError());
            return 1;
        }
        const int rc = ascend::ui::playIntro(
            (o.dataRoot / "extracted/ascend02/data/intro65a.flc").string(),
            o.introFrames);
        SDL_Quit();
        return rc;
    }

    GameData g;
    std::string err;
    // tDATA-COB-OPTIONAL: loadGameData no longer fails on a missing container
    // (nothing reads the archives after boot — docs/re/_wip_tDATACOB1.md F1),
    // so there is no refusal leg here any more. A container that WILL NOT
    // parse is still named on its own line below.
    loadGameData(o, &g, &err);
    // tDATA-COB-OPTIONAL: name what was skipped. The wording is deliberately
    // "SKIPPED ... (optional)" so a reader who expected the container check
    // knows it did not run, rather than hunting for a silent failure. gate.sh
    // 4b asserts '(.bin tables parsed: 7)' on the FULL-data tree, where every
    // container is present and this line is the old one verbatim.
    if (!g.skipped.empty()) {
        std::printf("archives: SKIPPED %zu of 3 (.cob containers are optional — "
                    "everything playable reads extracted/):\n",
                    g.skipped.size());
        for (const auto& s : g.skipped) std::printf("  skipped %s\n", s.c_str());
    }
    std::printf("archives: %zu", g.archives.size());
    for (const auto& a : g.archives) std::printf(" %zu", a.count());
    std::printf("  (.bin tables parsed: %d)\n", g.bin_tables);

    if (SDL_Init(o.headless ? SDL_INIT_EVENTS : (SDL_INIT_VIDEO | SDL_INIT_EVENTS)) != 0) {
        std::printf("SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    std::printf("SDL %d.%d.%d initialised (video driver: %s)\n", SDL_MAJOR_VERSION,
                SDL_MINOR_VERSION, SDL_PATCHLEVEL, SDL_GetCurrentVideoDriver());

    if (o.campaign > 0 && !o.ui) {
        const int rc = runCampaign(o);
        SDL_Quit();
        return rc;
    }
    if (o.ui) {
        std::string cerr;
        auto camp = buildCampaign(o, &cerr);
        if (!camp) {
            std::printf("campaign: %s\n", cerr.c_str());
            SDL_Quit();
            return 1;
        }
        camp->setDbgRes(o.dbgRes);  // tRS-V2w instrument (witness leg)
        // tSYSSCR-9h WITNESS HOOK: one player ship AT the home star so the
        // system-view ship row (F46 LOOP A, sysview.h systemRowList) has a
        // data path on screen. The port's ShipInTransit is transit-only and
        // expansionPhase clears fleet_ every turn (campaign.h GAP ROW 16),
        // so this is witness-only instrumentation (the --dbg-res precedent),
        // NOT a game-law change.
        if (o.dbgSeenTech >= 0)  // tSYSSCR-12 witness hook (S6 NEW badge):
            camp->dbgSetSeenTech(ascend::game::kPlayer, o.dbgSeenTech);
        if (o.dbgFleetHome) {
            for (int s = 0; s < int(camp->galaxy().stars.size()); ++s)
                if (camp->starOwner(s) == ascend::game::kPlayer) {
                    camp->setFleetForTest({{ascend::game::kPlayer, s, s}});
                    break;
                }
        }
        // tP13-PLAYTEST WITNESS HOOK: the L6 attack chain (Campaign::
        // requestAttack = vendor 0x4b8e4) needs BOTH a player ship WITH a
        // fitted weapon row AND an enemy ship in the SAME star system —
        // no boot path produces either (fleet_ starts empty; no enemy ever
        // parks in the home star; designSlots stay 0xff without a design
        // step, OQ-019). Inject the minimal state the cited validator
        // reads: player ship (fleet 0) with designSlots[0] = gizmo row 0
        // Mass^Barrage^Gun (gizmos.txt: cat 0, power 1, RANGE 25, flags
        // {0,1,2} -> GZ_TARGETSHIP bit 0; range limit 25<<5 = 800 world
        // units), and one enemy (fleet 1, owner 1, hull class 1 Medium) at
        // posZ 640 — inside the 800-unit range, and it projects ~19 px
        // ABOVE the player ship at the default system cam (the fieldProject
        // affine at yaw 0, zs 1.0: (0,0,0) -> (236,239), (0,0,640) ->
        // (236,220)), so both sprites are separately clickable inside the
        // 9 px sysShipHit radius. REPLACES fleet_ wholesale (setFleetForTest
        // precedent) — on a loaded save the restored fleet is swapped for
        // the demo pair; the flag is opt-in, the untouched paths stay
        // bit-identical. Witness-only, NOT a game-law change.
        if (o.dbgAttackDemo) {
            int hs = camp->homeStarFor(ascend::game::kPlayer);
            if (hs < 0)
                for (int s = 0; s < int(camp->galaxy().stars.size()); ++s)
                    if (camp->starOwner(s) == ascend::game::kPlayer) {
                        hs = s;
                        break;
                    }
            if (hs >= 0) {
                ascend::game::ShipInTransit me;
                me.owner = ascend::game::kPlayer;
                me.from = hs;
                me.target = hs;
                me.designSlots[0] = 0;  // Mass^Barrage^Gun (gizmos row 0)
                me.designFilled = 1;
                ascend::game::ShipInTransit foe;
                foe.owner = 1;
                foe.from = hs;
                foe.target = hs;
                foe.hullClass = 1;  // Medium (kVendorAiHullClass law)
                foe.posZ = 640.f;   // 640 <= 25<<5: inside gun range
                camp->setFleetForTest({me, foe});
                std::printf("dbg-attack-demo home=%d player=fleet0(giz0) "
                            "enemy=fleet1 posZ=640\n", hs);
                std::fflush(stdout);
            }
        }
        // tP9SYSWITE-1 WITNESS HOOK: order a project on the player's home star
        // so the system-view BUILD-MARKER arm (ui.cpp pendingItemFor(selected)
        // >= 0) has a live data path, exactly the state the playtest-9 witness
        // was shot in (the player had a build in progress — General-1 "no
        // popup when my first ship build completed"). Witness-only: the order
        // rides the REAL orderProject gates (0x38840 cmd2); if they refuse,
        // the hook says so and the run proceeds marker-less.
        if (o.dbgPendingBuild) {
            const int hs = camp->homeStarFor(ascend::game::kPlayer);
            bool ok = false;
            for (int item : {0, 1, 2, 35}) {
                if (camp->orderProject(hs, item)) { ok = true; break; }
            }
            std::printf("dbg-pending-build star=%d pending=%d\n", hs,
                        ok ? camp->pendingItemFor(hs) : -1);
            std::fflush(stdout);
        }
        // tP9-Q12b WITNESS HOOK: give the player's home star N RESEARCH-RES
        // items so the research pane's rate>0 arm has a live data path. The
        // vendor rate law FUN_00046de0 (campaign.h researchRateForDisplay)
        // sums the owner's stored RES words word[rec+0x46]; a FRESH campaign
        // has none (the home star carries only Colony Base, planitem row 5
        // RES field 0), so RESsum == 0 -> rate 0 -> the pane can only ever
        // draw static #123 "(No Progress)" and the "(N days)" branch
        // (0x47010 else-arm) has no port-side screen witness. Item 8
        // "Research Campus" (planitem row 8: IND 0 RES 3 PROS 0 UPOP 1) is
        // the purest RES producer. The order gate (orderProject == 0x38840
        // cmd2) CANNOT be used here: a pending order is not an ACTIVE item,
        // so it adds nothing to the RES sum (the vendor word is the active
        // item channel), and at turn 0 it refuses anyway (home pop 2 -
        // Colony Base MPOP 2 = 0 free pop < UPOP 1). addItemForTest is the
        // ACTIVE-item seam the channel law reads. Witness-only: flag-gated,
        // so the seeded campaign is bit-identical without the flag.
        if (o.dbgResItems > 0) {
            const int hs = camp->homeStarFor(ascend::game::kPlayer);
            const int lab = 8;  // "Research Campus" (planitem row 8, res 3)
            for (int i = 0; i < o.dbgResItems; ++i)
                camp->addItemForTest(hs, lab);
            int ressum = 0;
            const int nstars = int(camp->galaxy().stars.size());
            for (int s = 0; s < nstars; ++s)
                if (camp->starOwner(s) == ascend::game::kPlayer)
                    ressum += camp->storedResForTest(s);
            const int qrow = camp->queuedTechFor(ascend::game::kPlayer);
            const ascend::game::ResearchTree* tr = camp->researchTree();
            std::printf(
                "dbg-res-items home=%d items=%d "
                "RESSUM=%d RATE=%d queued_row=%d prog=%.0f cost=%d\n",
                hs, o.dbgResItems, ressum,
                camp->researchRateForDisplay(ascend::game::kPlayer), qrow,
                camp->techProgressFor(ascend::game::kPlayer),
                (tr && qrow >= 0 && qrow < tr->mainCount())
                    ? tr->all()[qrow].runtimeCost() : -1);
            std::fflush(stdout);
        }
        // t385 (D8 user ruling 2026-11-14): --ui boots to the TITLE SCREEN;
        // the campaign is reached through ONE transition (vendor RESUME
        // button, msg 1/1), not the constructor path. --resume pre-selects
        // Campaign (the Resume-equivalent path the autoplay gates use, so
        // t382/--autoplay flows do not regress); --intro N caps the title's
        // intro movie for the gate smoke.
        std::unique_ptr<ascend::ui::AudioEngine> audio;
        // t395 AUDIO DEFAULT (D10 "not hearing any sound on Athens"): on the
        // --ui path audio is ON unless --no-audio. The old opt-in flag meant
        // a plain `--ui` boot NEVER opened a device and NEVER printed even
        // the degrade line — indistinguishable from a dead sound card.
        // Non-UI paths keep the old opt-in semantics (headless sim runs
        // never touch a device).
        const bool wantAudio = o.noAudio ? false : (o.audio || o.ui);
        if (wantAudio) {
            audio = std::make_unique<ascend::ui::AudioEngine>();
            audio->setTrace(o.audioTrace);
            std::string aerr;
            if (!audio->init(o.dataRoot.string(), o.mute, &aerr)) {
                // SILENT-DEGRADE LAW (t388b; CI has no sound card): audio is
                // presentation, never a boot precondition. Report and run on
                // without the engine — a missing device must not abort the
                // app or the gate. (The old code returned 1 here.)
                // t395: name the last path init() probed, so "--data points
                // at the wrong dir" reads differently from "device dead".
                const auto& tried = audio->triedPaths();
                std::printf("audio: %s (degraded: silent%s%s)\n", aerr.c_str(),
                            tried.empty() ? "" : "; last path tried: ",
                            tried.empty() ? "" : tried.back().c_str());
                // tALTCHORD-M: the engine is KEPT ALIVE (was `audio.reset()`).
                // The vendor reads ascend.cfg from fn 0x20fd4's BOOT path
                // (caller 0x216c4) with NO dependency on the sound device being
                // up — the cfg is a settings file, not a device resource. Nulling
                // the engine here made the Alt-M preference evaporate on exactly
                // the machines that print this line (no sound card), so a session
                // that ended muted restarted unmuted. Every mixer call in the
                // engine is `inited_`-guarded, so a live-but-uninited engine is a
                // request-recorder only: playTune records currentTune_ and calls
                // no mixer function, and play() finds an empty chunk table (a
                // device-open failure returns before any sample loads, so the
                // trace stays as silent as it was under reset()).
            } else {
                // t395 DIAGNOSTIC LINE (unmissable, printed on EVERY healthy
                // boot now that audio is default-on): device + counts. The
                // user pasting this line decides device-failure vs code gap.
                std::printf("audio: driver=%s sfx=%d tunes=%d vol=%d\n",
                            SDL_GetCurrentAudioDriver(), audio->chunksLoaded(),
                            audio->tunesLoaded(), audio->musicVolume());
                std::printf("audio ok: %d sfx chunks, music %lu B\n",
                            audio->chunksLoaded(), audio->musicBytes());
            }
            // tALTCHORD-M PERSISTENCE (docs/re/_wip_tALTCHORDM.md F1-F3, F9):
            // the vendor reads ascend.cfg ONCE on fn 0x20fd4's BOOT path
            // (caller 0x216c4) and writes it ONCE on that fn's LOOP-EXIT path
            // (caller 0x217e3, reached when `cmp dword [0x660c],-1` at 0x217d5
            // stops looping) — NEVER on the Alt-M keypress, whose arm 0x54e16 is
            // a bare RAM `not dword [0x78863]`. The read happens BEFORE any tune
            // is requested, so a session that ended muted starts muted (the
            // vendor's play fn 0x4f86c refuses every tune while the flag is set,
            // 0x4f87a). It sits OUTSIDE the device-init outcome above because the
            // vendor's load has no dependency on the sound device: ascend.cfg is
            // a settings file, not a device resource.
            // LOCATION DELTA: the vendor opens the BARE relative name
            // `ascend.cfg` (string at 0x860e1), landing beside ascend.exe in the
            // install dir. The port must never write into game/ (the gate
            // P0-checksums that tree bidirectionally) and --saves DIR is its only
            // writable location, so the port uses <savesDir>/ascend.cfg and does
            // nothing when no saves dir is known — an in-session toggle only,
            // which is also the vendor's own missing-file behaviour (0x597c2
            // branches around its three reads when the open fails).
            audio->loadVendorCfg(o.savesDir);
        }
        // Writes ascend.cfg ONCE when it leaves scope — the vendor's exit-path
        // timing (0x59810 @0x217e3), not a write per keypress. Declared AFTER
        // `audio` so it is destroyed FIRST, while the engine is still alive, and
        // it covers every return below (title exit, campaign exit, errors).
        struct AudioCfgGuard {
            ascend::ui::AudioEngine* a;
            ~AudioCfgGuard() {
                if (!a) return;
                a->saveVendorCfg();  // prints its own outcome line
            }
        };
        AudioCfgGuard audioCfgGuard{audio.get()};
        using ascend::ui::BootState;
        const BootState entry =
            o.resume ? BootState::Campaign : BootState::Title;
        std::string terr;
        void* handedWindow = nullptr;  // t385: title loop reuses it for campaign
        // tLAUNCH-0ARGS (D47): the resolver in main() already chose the saves
        // dir — --saves DIR override, else <launch dir>/savegames (lazily
        // CREATED BY THE SAVE WRITER at the first save, never at boot), else
        // the launch dir itself when it cannot take a new subdir. It may
        // not exist yet, which is NOT a refusal: saveSlotsFor synthesises
        // the vendor "%02d.sav" virtual slots so the save screen always has
        // a clickable row (tSHIPYARD5SAVE F2). NEVER inside a data dir's
        // game/ subtree (supply-your-own law, t387).
        const std::string savesDir = o.savesDir;
        ascend::ui::NewGameSettings newGame;  // tNG-B B4 Begin handoff
        // tESC-1 TITLE<->CAMPAIGN LOOP (D31; law + byte citations in
        // docs/re/_wip_tESC1.md). Vendor Escape at the screen-stack bottom
        // does NOT end the process (fn 0x54d18 ESC arm 0x54e96 -> pop
        // FUN_00057020(obj,-1); no exit syscall anywhere in the chain) — it
        // ejects to the TITLE menu with the campaign ALIVE in RAM (t285
        // live witness + state-0 census). The port models exactly that:
        // when runCampaignUi comes back on the eject leg it hands the same
        // live Campaign and the same SDL_Window (t385 single-window law)
        // back here, and the title loop re-enters. EXITTODOS / window-close
        // / cap / victory legs never set the flag and fall through as
        // before. newGame is reset PER ENTRY: a stale set from the first
        // title visit would rebuild (i.e. destroy) the live mid-game
        // campaign on re-entry.
        int rc = 0;
        BootState entryState = entry;  // tESC-1: re-entries land on Title
        // tP9-SAVETITLE: the title SAVE screen may serialise the campaign ONLY
        // once a game has actually been IN PLAY (the tESC-1 eject keeps camp
        // alive in RAM — t285 witness). A cold title (never entered play)
        // passes nullptr: the pre-built default scenario is not "the current
        // game" (the vendor had no scenario at a cold title — its SAVE screen
        // listed existing saves), so saving it would invent state the player
        // never chose. camp is stable across the eject legs: the newGame
        // rebuild (if any) happens AFTER runTitleScreen returns and BEFORE
        // runCampaignUi, never while the title holds the pointer.
        ascend::game::Campaign* liveForTitle = nullptr;
        // tP10-LOAD (user ruling 2026-12-24): the slot the title's Load
        // screen (or mid-game Alt-L) picked, awaiting restore. The restore
        // happens HERE — main owns the Campaign unique_ptr, the UI only
        // names the file. On a failed restore the named reason prints and
        // the loop re-enters the title (never enter play on a half-read
        // game; the reader itself is all-or-nothing, camsave.h).
        std::string pendingLoad;
        // tP10-LOAD: the dbg witness hooks are per-Campaign; a restore
        // replaces camp, so re-apply them the same way the newGame rebuild
        // does below. Witness-only flags, no game-law effect.
        auto applyDbgHooks = [&](ascend::game::Campaign* c) {
            if (!c) return;
            c->setDbgRes(o.dbgRes);
            if (o.dbgSeenTech >= 0)
                c->dbgSetSeenTech(ascend::game::kPlayer, o.dbgSeenTech);
            if (o.dbgFleetHome) {
                for (int s = 0; s < int(c->galaxy().stars.size()); ++s)
                    if (c->starOwner(s) == ascend::game::kPlayer) {
                        c->setFleetForTest({{ascend::game::kPlayer, s, s}});
                        break;
                    }
            }
            // tP13-PLAYTEST WITNESS HOOK (same body as the fresh-campaign
            // site above — the load path REPLACES the restored fleet; the
            // flag is opt-in, so a plain load stays bit-identical).
            if (o.dbgAttackDemo) {
                int hs = c->homeStarFor(ascend::game::kPlayer);
                if (hs < 0)
                    for (int s = 0; s < int(c->galaxy().stars.size()); ++s)
                        if (c->starOwner(s) == ascend::game::kPlayer) {
                            hs = s;
                            break;
                        }
                if (hs >= 0) {
                    ascend::game::ShipInTransit me;
                    me.owner = ascend::game::kPlayer;
                    me.from = hs;
                    me.target = hs;
                    me.designSlots[0] = 0;  // Mass^Barrage^Gun row 0
                    me.designFilled = 1;
                    ascend::game::ShipInTransit foe;
                    foe.owner = 1;
                    foe.from = hs;
                    foe.target = hs;
                    foe.hullClass = 1;
                    foe.posZ = 640.f;
                    c->setFleetForTest({me, foe});
                    std::printf("dbg-attack-demo home=%d player=fleet0(giz0) "
                                "enemy=fleet1 posZ=640\n", hs);
                    std::fflush(stdout);
                }
            }
            if (o.dbgPendingBuild) {
                const int hs = c->homeStarFor(ascend::game::kPlayer);
                for (int item : {0, 1, 2, 35})
                    if (c->orderProject(hs, item)) break;
            }
        };
        for (;;) {
        newGame = ascend::ui::NewGameSettings{};
        // tP10-LOAD: a pending load (mid-game Alt-L pick, or a title Load
        // pick folded in below) SKIPS the title screen — the player asked to
        // enter a saved game, not to see the menu again. Cleared up-front so
        // a failed restore falls through to the title instead of looping.
        std::string loadReq = pendingLoad;
        pendingLoad.clear();
        if (loadReq.empty()) {
        const BootState exit = ascend::ui::runTitleScreen(
            o.dataRoot.string(), entryState,
            o.introFrames >= 0 ? o.introFrames : 0,  // 0 = all frames
            &terr, &handedWindow, savesDir, audio.get(),
            // t393 New Game screen inputs: preview backdrop = the SAME
            // galaxy the campaign plays (buildCampaign already ran), roster
            // names from raceNN.dip headers, lore from newgame.txt (read,
            // never embedded; a missing file = no lore, screen still draws).
            camp.get(), &rosterForUi(o), &loreForUi(o), &newGame,
            // tWIN-1 (D32): feed the handed-back window into the windowIn
            // slot. Without this arg the eject re-entry CREATED A SECOND
            // SDL window (measured scripts/tWIN1_window_witness.sh: 2
            // "Ascendancy*" windows after the first Escape) and left the
            // campaign's window alive-but-renderer-less as a zombie —
            // exactly the user's "opens a new window / things get buggy".
            // The vendor has ONE window for the whole session (t385 law).
            handedWindow,
            liveForTitle,  // tP9-SAVETITLE: null until a game was in play
            &loadReq);     // tP10-LOAD: an accepted Load pick names its slot
        if (exit == BootState::Quit && entry != BootState::Quit &&
            !terr.empty()) {
            std::printf("title: %s\n", terr.c_str());
            SDL_Quit();
            return 1;
        }
        if (exit != BootState::Campaign) {
            std::printf("ui title exit: %s\n", bootStateName(exit));
            SDL_Quit();
            return 0;
        }
        // tNG-B B4 SETTINGS-APPLY: a Begin press means play MUST run the
        // wheel scenario (state-identity law — the vendor's wheel arms
        // wrote the play state base 0x12e10 at click time; Begin adds the
        // world layer + the atmosphere global 0x52b44). Rebuild from the
        // handoff triple; on build failure keep the pre-built campaign and
        // print the honest degrade (play still enters, settings unapplied).
        // A Load pick and a Begin press are mutually exclusive title exits
        // (the Load branch breaks out before RaceIntro can run), so the
        // loadReq guard below never races this rebuild.
        if (newGame.set && loadReq.empty()) {
            std::string aerr;
            auto applied = buildCampaign(o, &aerr, &newGame);
            if (applied) {
                std::printf("newgame applied stars %d owners %d gov %d\n",
                            newGame.stars, newGame.owners, newGame.gov);
                camp = std::move(applied);
                // tRS-V2w (rebuild replaces the instrumented campaign).
                // tP10-SHIPBGR fix: re-apply ALL dbg witness hooks, not just
                // dbgRes — the rebuild dropped --dbg-fleet-home and
                // --dbg-pending-build, so a Begin-New-Game run showed an
                // empty fleet screen despite the hook (measured
                // scripts/tP10SHIPBGR_fleetshot.sh run /tmp/pbn: "No ships
                // in transit" with the flag on).
                applyDbgHooks(camp.get());
                // LIVE terms: the rebuild actually took — ownerCount() ==
                // owners (cfg.aiCount+1) and the play galaxy carries the
                // rung count (witness reads this line, not the intent line).
                // tSPEC-1: species = the LIVE cfg.playerSpecies (the play
                // campaign's species, not the intent) + the HOME planet's
                // table size/row — the user-visible consequence.
                std::printf("newgame live stars %zu owners %d gov %d species %d seed %u\n",
                            camp->galaxy().stars.size(),
                            camp->ownerCount(), camp->govByte(),
                            camp->playerSpecies(), camp->galaxy().seed);
                {
                    const int hs = camp->homeStarFor(0);
                    if (hs >= 0) {
                        const auto& hp = camp->planetAt(hs);
                        std::printf("newgame home %s cells %d row %d\n",
                                    camp->galaxy().stars[size_t(hs)].name.c_str(),
                                    hp.surfaceCells, hp.terrainRow);
                    }
                }
            } else {
                std::printf("newgame apply FAILED (play on built campaign): "
                            "%s\n",
                            aerr.c_str());
            }
            std::fflush(stdout);
        }
        }  // if (loadReq.empty()) — the title-screen leg ends here
        // tP10-LOAD (user ruling 2026-12-24, the playtest-10 defect): a Load
        // pick (title Load screen, or mid-game Alt-L folded in at the top of
        // this loop) RESTORES the named slot and plays THAT game. Before
        // this, the pick printed and the loop entered the PRE-BUILT default
        // campaign — the user's "it drops back to the title screen, and I
        // can't actually access the saved game / Return to Current Game
        // returns a different game that's at day 0 [with] no species
        // selected". The restore is all-or-nothing (camsave.h reader: magic/
        // version/ABI/table-count/dip-fingerprint guards, named reason on
        // refusal); on failure the reason prints and the loop re-enters the
        // TITLE — never play on a half-read game, never a silent fallback.
        if (!loadReq.empty()) {
            std::string lerr;
            auto loaded = ascend::game::loadCampaignSaveWithTablesFor(
                loadReq, o.dataRoot.string(), &lerr);
            if (!loaded) {
                std::printf("load restore FAILED %s: %s (back to title)\n",
                            loadReq.c_str(), lerr.c_str());
                std::fflush(stdout);
                entryState = BootState::Title;
                continue;  // the slot stays on disk; the title lists it again
            }
            std::printf("load restore %s turn %d species %d seed %u\n",
                        loadReq.c_str(), loaded->turn(),
                        loaded->playerSpecies(), loaded->galaxy().seed);
            std::fflush(stdout);
            camp = std::move(loaded);
            applyDbgHooks(camp.get());  // witness hooks are per-Campaign
            // The restored game becomes the live game: liveForTitle is armed
            // below (after runCampaignUi returns, the tP9-SAVETITLE ordering
            // law — the title never holds the pointer while it is being
            // (re)built/restored), so from the first eject leg on the title
            // SAVE screen writes THIS game and RESUME resumes it in RAM.
        }
        bool toTitle = false;
        rc = ascend::ui::runCampaignUi(*camp, o.campaign, o.autoplay,
                                       o.dataRoot.string(), audio.get(),
                                       handedWindow, savesDir, &rosterForUi(o),
                                       &toTitle, &handedWindow, &pendingLoad);
        if (!toTitle) break;
        // tESC-1 eject leg: same law as the vendor — campaign ALIVE in RAM
        // (t285: autosave kept writing after ejection), window handed back
        // for the title loop's reuse. The turn counter in the witness line
        // proves re-entry resumed the SAME campaign, not a rebuilt one.
        // Re-entry ALWAYS lands on the Title menu (vendor: the ejection
        // draws the title overlay); on --resume the player picks RESUME
        // (msg 1/1, the same transition t440 models) to go back in.
        // tP10-LOAD EXCEPTION: a mid-game Alt-L LOAD PICK sets pendingLoad
        // and skips the title — the player named the game to play, so the
        // loop restores it straight away (the window still hands back and is
        // reused, t385 single-window law).
        entryState = BootState::Title;
        // tP9-SAVETITLE: from the FIRST eject leg on, the title's SAVE screen
        // writes THIS live campaign (set AFTER runCampaignUi returns so a
        // cold title never hands out a writer; a title-save -> Campaign ->
        // eject round-trip keeps it set, and camp only ever changes via the
        // newGame rebuild, which happens before the next title entry).
        liveForTitle = camp.get();
        std::printf("main: campaign -> title (campaign alive turn %d)\n",
                    camp->turn());
        std::fflush(stdout);
        }
        SDL_Quit();  // also tears down the handed-over window
        return rc;
    }

    // Audio on the non-campaign paths: t388b removed the dead P3-era
    // Mix_OpenAudio(22050, AUDIO_S16SYS, 1, 1024) block that used to sit
    // here — the rate law it called "provisional (OQ-006)" has been CLOSED
    // since 2026-10-07 (audio.md §3.1), the device was opened and never
    // played anything, and a second mixer device next to AudioEngine's is
    // exactly the shape that made --audio confusing. Turn playback on the
    // stub loop stays silent by design (no cited cue exists for it).

    // Stub turn loop: real turn resolution is P4 (economy -> research ->
    // production -> movement -> combat -> AI -> diplomacy -> victory).
    const int turns = o.turns > 0 ? o.turns : 1;
    for (int t = 1; t <= turns; ++t) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                SDL_Quit();
                return 0;
            }
        }
        if (turns > 1) std::printf("turn %d\n", t);
    }

    // No Mix_CloseAudio here: since t388b removed the dead P3-era opener
    // above, this path never opens a mixer device (AudioEngine owns the
    // device on --audio paths and closes it in its dtor).
    SDL_Quit();
    std::printf("ok\n");
    return 0;
}
