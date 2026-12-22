// SPDX-License-Identifier: GPL-3.0-or-later
// tLAUNCH-0ARGS (D47) — see launchpaths.h for the law. Pure std::filesystem,
// no SDL, so the precedence order is unit-pinnable (test_launchpaths_tlaunch0args).
#include "game/launchpaths.h"

#include <filesystem>

namespace fs = std::filesystem;

namespace ascend {
namespace game {

bool dataRootUsable(const std::string& dir) {
    if (dir.empty()) return false;
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) return false;
    // tDATA-COB-OPTIONAL: extracted/ascend00 is the ONLY hard requirement.
    // Census (docs/re/_wip_tDATACOB1.md F1): every play-time reader in the
    // port opens dataRoot/extracted/... — the .cob containers are read once at
    // boot by loadGameData's .bin cross-check and by nothing else, so a dir
    // the user unpacked themselves is a complete data dir. The container
    // location is resolved separately (dataArchiveDir) and reported, never
    // required.
    return fs::is_directory(fs::path(dir) / "extracted" / "ascend00", ec);
}

std::string dataArchiveDir(const std::string& dir) {
    if (dir.empty()) return std::string();
    std::error_code ec;
    // The D47 layout keeps the containers at the data root; the dev-checkout
    // layout keeps them under game/ (loadGameData has accepted both since
    // before tDATA-COB-OPTIONAL). Any one of the three containers counts here
    // — loadGameData probes each archive on its own and reports the ones it
    // cannot find, so a partial set is named per-archive rather than hidden.
    // Probing all three (not just ascend00.cob) matters for the cross-check:
    // the 7 .bin tables live ONLY in ascend02.cob (scripts/cob.py list,
    // 2026-12-21), so a tree holding just that one archive still has work for
    // the cross-check to do.
    for (const char* name : {"ascend00.cob", "ascend01.cob", "ascend02.cob"}) {
        if (fs::exists(fs::path(dir) / name, ec)) return dir;
    }
    if (fs::is_directory(fs::path(dir) / "game", ec))
        for (const char* name : {"ascend00.cob", "ascend01.cob", "ascend02.cob"})
            if (fs::exists(fs::path(dir) / "game" / name, ec))
                return (fs::path(dir) / "game").string();
    return std::string();
}

LaunchPaths resolveLaunchPaths(const std::string& launchDir,
                               const std::string& exeDir,
                               const std::string& envData,
                               const std::string& compiledIn,
                               const std::string& dataOverride,
                               const std::string& savesOverride) {
    LaunchPaths out;

    // ---- data: --data overrides the whole search (D47 requirement (2))
    if (!dataOverride.empty()) {
        out.searched.push_back(dataOverride + ": --data override");
        if (dataRootUsable(dataOverride)) {
            out.dataRoot = dataOverride;
            out.archives = dataArchiveDir(dataOverride);
        }
    } else {
        const std::vector<std::pair<std::string, std::string>> candidates = {
            {launchDir.empty() ? std::string()
                               : (fs::path(launchDir) / "data").string(),
             "launch-dir ./data (D47)"},
            {exeDir.empty() ? std::string() : (fs::path(exeDir) / "data").string(),
             "exe-dir ./data (double-click)"},
            {envData, "$ASCENDANCY_DATA"},
            {compiledIn, "compiled-in repo root"},
        };
        for (const auto& c : candidates) {
            if (c.first.empty()) continue;
            std::error_code ec;
            if (!fs::is_directory(c.first, ec)) {
                out.searched.push_back(c.first + ": absent (" + c.second + ")");
                continue;
            }
            if (dataRootUsable(c.first)) {
                out.dataRoot = c.first;
                out.archives = dataArchiveDir(c.first);
                out.searched.push_back(c.first + ": usable (" + c.second + ")");
                break;
            }
            // tDATA-COB-OPTIONAL: the ONLY reason a directory is refused is a
            // missing extracted/ascend00 — the .cob containers no longer take
            // part in this decision (they are optional; see dataRootUsable).
            out.searched.push_back(c.first + ": needs extracted/ascend00 (" +
                                   c.second + ")");
        }
    }

    // ---- saves: --saves overrides; else <launch>/savegames (lazy-created
    // by the save writer); if the launch dir cannot take a new subdir, fall
    // back to the launch dir itself (the ruling's other named option). The
    // writer NEVER targets a data dir's game/ subtree (supply-your-own law).
    if (!savesOverride.empty()) {
        out.savesDir = savesOverride;
    } else if (!launchDir.empty()) {
        const fs::path sg = fs::path(launchDir) / "savegames";
        std::error_code ec;
        if (fs::is_directory(sg, ec)) {
            out.savesDir = sg.string();
        } else if (fs::is_directory(launchDir, ec) &&
                   (fs::status(launchDir, ec).permissions() &
                    fs::perms::owner_write) != fs::perms::none) {
            out.savesDir = sg.string();  // created at first save, not at boot
        } else {
            out.savesDir = launchDir;
        }
    }
    return out;
}

bool uiDefaultFor(bool uiExplicit, bool headless, int turns, int campaign,
                  bool flic, bool fonts, bool introRequested, bool saveBoot) {
    if (uiExplicit) return true;
    // Any explicit mode switch keeps the pre-tLAUNCH-0ARGS non-UI path so
    // every existing harness invocation behaves identically (F1 census:
    // gate.sh --headless --turns 3 / --turns 2 / --headless --campaign N).
    if (headless || turns > 0 || campaign > 0 || flic || fonts ||
        introRequested || saveBoot)
        return false;
    return true;  // zero switches: the UI is the default (D47)
}

}  // namespace game
}  // namespace ascend
