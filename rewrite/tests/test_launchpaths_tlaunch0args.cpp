// SPDX-License-Identifier: GPL-3.0-or-later
// tLAUNCH-0ARGS pins (D47 user ruling 2026-12-18/19, docs/DECISIONS.md;
// law + measurement docs/re/_wip_tLAUNCH0ARGS.md). The zero-switch launch
// contract: data precedence launch-dir ./data -> exe-dir ./data ->
// $ASCENDANCY_DATA -> compiled-in repo root (first USABLE wins; usable =
// extracted/ascend00 + ascend00.cob at root or under game/), saves default
// <launch>/savegames created lazily, and a ZERO-switch launch opens the UI
// while every existing harness switch keeps the old non-UI path.
// USER-RULING evidence role: this pins the PORT's placement law, not vendor
// behaviour.
#include <filesystem>
#include <fstream>
#include <string>
#include <unistd.h>  // geteuid (the unwritable-dir check skips root honestly)

#include "harness.h"
#include "game/launchpaths.h"
#include "ui/menulaw.h"

namespace ag = ascend::game;
namespace fs = std::filesystem;

namespace {

// Scratch tree builder: makes a candidate dir that satisfies the usable rule
// (extracted/ascend00 + ascend00.cob) when `usable`, or just the directory.
void makeCandidate(const fs::path& p, bool usable) {
    std::error_code ec;
    fs::create_directories(p, ec);
    if (!usable) return;
    fs::create_directories(p / "extracted" / "ascend00", ec);
    std::ofstream(p / "ascend00.cob", std::ios::binary) << "stub";
}

// create_directories with a local error_code (the API takes a non-const ref;
// an rvalue std::error_code{} does not bind).
void mk(const fs::path& p) {
    std::error_code ec;
    fs::create_directories(p, ec);
}

struct Scratch {
    fs::path root;
    Scratch() {
        std::error_code ec;
        root = fs::temp_directory_path(ec) / "tlaunch0args_pins";
        fs::remove_all(root, ec);
        fs::create_directories(root, ec);
    }
    ~Scratch() {
        std::error_code ec;
        fs::remove_all(root, ec);
    }
};

}  // namespace

TEST(launchpaths_precedence_order_tlaunch0args) {
    Scratch s;
    // All four candidates usable: precedence order decides, not usability.
    makeCandidate(s.root / "launch" / "data", true);
    makeCandidate(s.root / "exe" / "data", true);
    makeCandidate(s.root / "envdata", true);
    makeCandidate(s.root / "repo", true);
    const auto lp = ag::resolveLaunchPaths((s.root / "launch").string(),
                                           (s.root / "exe").string(),
                                           (s.root / "envdata").string(),
                                           (s.root / "repo").string(), "", "");
    CHECK(lp.dataRoot == (s.root / "launch" / "data").string());
    // The searched trace names every candidate in order (the D47 "name every
    // path searched" requirement applies to the failure message; the trace
    // exists in the success case too so the order is inspectable).
    CHECK(lp.searched.size() == 1);  // first usable wins, search stops
    // Launch-dir candidate ABSENT -> exe-dir wins (the double-click case).
    auto lp2 = ag::resolveLaunchPaths((s.root / "nowhere").string(),
                                      (s.root / "exe").string(),
                                      (s.root / "envdata").string(),
                                      (s.root / "repo").string(), "", "");
    CHECK(lp2.dataRoot == (s.root / "exe" / "data").string());
    // Both ./data absent -> $ASCENDANCY_DATA wins.
    auto lp3 = ag::resolveLaunchPaths((s.root / "nowhere").string(),
                                      (s.root / "nowhere").string(),
                                      (s.root / "envdata").string(),
                                      (s.root / "repo").string(), "", "");
    CHECK(lp3.dataRoot == (s.root / "envdata").string());
    // Env absent too -> compiled-in repo root (dev checkout case).
    auto lp4 = ag::resolveLaunchPaths((s.root / "nowhere").string(),
                                      (s.root / "nowhere").string(), "",
                                      (s.root / "repo").string(), "", "");
    CHECK(lp4.dataRoot == (s.root / "repo").string());
    // --data overrides the WHOLE search even when better candidates exist.
    makeCandidate(s.root / "override", true);
    auto lp5 = ag::resolveLaunchPaths((s.root / "launch").string(),
                                      (s.root / "exe").string(),
                                      (s.root / "envdata").string(),
                                      (s.root / "repo").string(),
                                      (s.root / "override").string(), "");
    CHECK(lp5.dataRoot == (s.root / "override").string());
}

TEST(launchpaths_unusable_candidate_skipped_and_named_tlaunch0args) {
    Scratch s;
    // A ./data dir that exists but is NOT a data root (no extracted/, no
    // .cob) must be SKIPPED, and named in the searched trace with a reason
    // (D47: "if none has extracted/, exit with a clear error NAMING every
    // path searched").
    mk(s.root / "launch" / "data");
    makeCandidate(s.root / "exe" / "data", true);
    const auto lp = ag::resolveLaunchPaths((s.root / "launch").string(),
                                           (s.root / "exe").string(), "", "",
                                           "", "");
    CHECK(lp.dataRoot == (s.root / "exe" / "data").string());
    CHECK(lp.searched.size() == 2);
    CHECK(lp.searched[0].find("needs extracted/ascend00") != std::string::npos);
    // tDATA-COB-OPTIONAL INVERSION (2026-12-21, queue row Q11): this pin used
    // to assert the OPPOSITE ("extracted/ present but the .cob pair missing is
    // ALSO unusable — loadGameData needs the archives"). That premise is
    // refuted: the archives' only post-boot reader is loadGameData's .bin
    // cross-check (census docs/re/_wip_tDATACOB1.md F1 — GameData::archives is
    // read by the boot report line and nothing else), so extracted/ascend00
    // ALONE is a complete data dir and the containers are optional.
    mk(s.root / "mid" / "extracted" / "ascend00");
    CHECK(ag::dataRootUsable((s.root / "mid").string()));
    // The degrade is NOT symmetric: containers without the extracted tree are
    // still refused (nothing at play time reads a bare container).
    mk(s.root / "conasonly");
    std::ofstream(s.root / "conasonly" / "ascend00.cob", std::ios::binary)
        << "stub";
    CHECK(!ag::dataRootUsable((s.root / "conasonly").string()));
    // game/ subdir form counts (the dev-checkout layout loadGameData takes).
    mk(s.root / "gamedir" / "game");
    std::ofstream(s.root / "gamedir" / "game" / "ascend00.cob", std::ios::binary)
        << "stub";
    mk(s.root / "gamedir" / "extracted" / "ascend00");
    CHECK(ag::dataRootUsable((s.root / "gamedir").string()));
    // Nothing usable at all: dataRoot empty, EVERY searched candidate named.
    // (tDATA-COB-OPTIONAL: "mid" above is now usable, so this case uses a dir
    // with neither the extracted tree nor a container.)
    const auto none = ag::resolveLaunchPaths((s.root / "launch").string(),
                                             (s.root / "conasonly").string(),
                                             "", "", "", "");
    CHECK(none.dataRoot.empty());
    CHECK(none.searched.size() == 2);
}

TEST(launchpaths_saves_default_and_fallback_tlaunch0args) {
    Scratch s;
    // Default: <launch>/savegames even when it does not exist yet (the save
    // WRITER creates it lazily — the zero-switch promise).
    mk(s.root / "launch");
    auto lp = ag::resolveLaunchPaths((s.root / "launch").string(), "", "", "",
                                     "", "");
    CHECK(lp.savesDir == (s.root / "launch" / "savegames").string());
    CHECK(!fs::exists(s.root / "launch" / "savegames"));  // lazy, not at boot
    // An existing savegames dir is picked as-is.
    mk(s.root / "launch" / "savegames");
    lp = ag::resolveLaunchPaths((s.root / "launch").string(), "", "", "", "", "");
    CHECK(lp.savesDir == (s.root / "launch" / "savegames").string());
    // --saves DIR overrides everything (t387 supply-your-own law preserved).
    lp = ag::resolveLaunchPaths((s.root / "launch").string(), "", "", "",
                                "", "/tmp/other-saves");
    CHECK(lp.savesDir == "/tmp/other-saves");
    // Unwritable launch dir -> the launch dir ITSELF (the ruling's other
    // named option). chmod 0500 is honoured for a non-root process; if this
    // runs as root the fallback branch is untestable and the check is
    // skipped honestly rather than faked.
    if (::geteuid() != 0) {
        mk(s.root / "ro");
        fs::permissions(s.root / "ro", fs::perms::owner_read | fs::perms::owner_exec,
                        fs::perm_options::replace);
        lp = ag::resolveLaunchPaths((s.root / "ro").string(), "", "", "", "", "");
        CHECK(lp.savesDir == (s.root / "ro").string());
        fs::permissions(s.root / "ro", fs::perms::all, fs::perm_options::replace);
    }
}

TEST(launchpaths_ui_default_rule_tlaunch0args) {
    // THE D47 headline: zero switches opens the UI.
    CHECK(ag::uiDefaultFor(false, false, 0, 0, false, false, false, false));
    CHECK(ag::uiDefaultFor(true, false, 0, 0, false, false, false, false));
    // Every existing harness switch keeps the old non-UI path (F1 census:
    // gate.sh 4b runs --headless --turns 3 and --turns 2 under xvfb; 3l runs
    // --headless --campaign N; none may flip to the UI).
    CHECK(!ag::uiDefaultFor(false, true, 3, 0, false, false, false, false));
    CHECK(!ag::uiDefaultFor(false, false, 2, 0, false, false, false, false));
    CHECK(!ag::uiDefaultFor(false, false, 0, 65, false, false, false, false));
    CHECK(!ag::uiDefaultFor(false, false, 0, 0, true, false, false, false));
    CHECK(!ag::uiDefaultFor(false, false, 0, 0, false, true, false, false));
    CHECK(!ag::uiDefaultFor(false, false, 0, 0, false, false, true, false));
    CHECK(!ag::uiDefaultFor(false, false, 0, 0, false, false, false, true));
    // --ui EXPLICIT beats every switch (existing --ui --campaign N harness
    // invocations keep the UI path).
    CHECK(ag::uiDefaultFor(true, false, 0, 3, false, false, false, false));
}

TEST(save_slots_for_pads_virtual_rows_tlaunch0args) {
    // tLAUNCH-0ARGS: the save screen against a MISSING dir still offers the
    // vendor "%02d.sav" template rows (payload 0x846f5) up to the LOADLIST
    // frame capacity — a zero-switch first save has a clickable row. The cap
    // is kLoadRowCap = 5, the MEASURED visible-row count at the pitch-86 law
    // (tP9-SAVETITLE W5/W7; the earlier 10 came from the [inferred] pitch-39
    // reading). NOT a measured vendor slot count (OQ-SAVESLOTS stays open;
    // _wip_tSHIPYARD5SAVE F2).
    Scratch s;
    const std::string missing = (s.root / "nope").string();
    auto slots = ascend::ui::saveSlotsFor(missing);
    CHECK(slots.size() == 5);
    CHECK(slots[0].name == "01.sav" && slots[0].emptySlot);
    CHECK(slots[4].name == "05.sav" && slots[4].emptySlot);
    // A real file keeps its real row (day from the u32@0 law) and its name;
    // the virtual padding skips taken names.
    mk(s.root / "saves");
    {
        std::ofstream f(s.root / "saves" / "01.sav", std::ios::binary);
        const uint32_t day = 1066;
        f.write(reinterpret_cast<const char*>(&day), 4);
    }
    slots = ascend::ui::saveSlotsFor((s.root / "saves").string());
    CHECK(slots.size() == 5);
    CHECK(slots[0].name == "01.sav" && !slots[0].emptySlot &&
          slots[0].day == 1066);
    CHECK(slots[1].name == "02.sav" && slots[1].emptySlot);
    // listSaveSlots (the LOAD-mode list) is UNCHANGED: no virtual rows —
    // nothing to load that does not exist.
    CHECK(ascend::ui::listSaveSlots(missing).empty());
}
