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
    if (!fs::is_directory(fs::path(dir) / "extracted" / "ascend00", ec))
        return false;
    // The .cob archives live at the data root (the D47 layout) or under
    // game/ (the dev-checkout layout loadGameData already accepts).
    return fs::exists(fs::path(dir) / "ascend00.cob", ec) ||
           fs::exists(fs::path(dir) / "game" / "ascend00.cob", ec);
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
        if (dataRootUsable(dataOverride)) out.dataRoot = dataOverride;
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
                out.searched.push_back(c.first + ": usable (" + c.second + ")");
                break;
            }
            out.searched.push_back(c.first + ": needs extracted/ascend00 + "
                                          "ascend00.cob (" + c.second + ")");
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
