// SPDX-License-Identifier: GPL-3.0-or-later
// tALTCHORD-M pins — the vendor's Alt-M MUSIC MUTE and its ascend.cfg
// persistence. Law + every address citation: docs/re/_wip_tALTCHORDM.md F1-F9.
//
// WHAT IS MEASURED (static disassembly of work/ascend_restored.bin):
//  TRIGGER   ALT-held dispatcher 0x54d18, arm 0x54d51 `cmp ax,0x32 / je
//            0x54e16`; 0x54e16 is `not dword [0x78863]` — a bare toggle of
//            AUDIO_OBJ(0x78638)+0x22b. Gate B 0x54939 is UPSTREAM of the whole
//            tree, so the arm is live in every game state.
//  READER    pump 0x54cd9 `cmp ebp,[0x78863]`: equal -> STOP fn 0x4f9bc,
//            unequal -> service fn 0x4fa54; plus the pick-leg gate 0x54bb5
//            `test ecx,ecx / jne` and the play-fn guard 0x4f87a
//            `cmp [eax+0x22b],-1 / je -> ret`.
//  PERSIST   LOAD fn 0x5979c (three 4-byte DOS READs, int 21 AH=0x3f via
//            0x20b44 -> 0x77a03) and SAVE fn 0x59810 (three 4-byte DOS WRITEs,
//            int 21 AH=0x40 via 0x20c48 -> 0x77b1b) of the file named by the
//            literal "ascend.cfg" at image offsets 0x860e1 / 0x860ec. Field 1
//            (byte offset +4) is the +0x22b music flag.
//  ARTIFACT  the shipped game/ascend.cfg is exactly 12 bytes:
//            00 00 00 00 | 00 00 00 00 | 00 00 80 3f.
#include <cstdio>
#include <filesystem>
#include <string>

#include "harness.h"
#include "ui/audio.h"

namespace au = ascend::ui;
namespace fs = std::filesystem;

TEST(altchordm_cfg_layout_matches_the_shipped_file) {
    // The codec's field order/endianness is pinned against the SHIPPED vendor
    // file, not against the port. game/ascend.cfg is gate-checksummed
    // (docs/BASELINE.sha256) and is read here read-only.
    REQUIRE_DATA();
    const fs::path p = fs::path(ASCENDANCY_SOURCE_DIR) / "game" / "ascend.cfg";
    if (!fs::exists(p)) {  // public clone without vendor data
        ++ascend::test::skipped();
        std::printf("SKIP altchordm_cfg_layout_matches_the_shipped_file\n");
        return;
    }
    std::FILE* f = std::fopen(p.string().c_str(), "rb");
    CHECK(f != nullptr);
    if (!f) return;
    unsigned char buf[64] = {0};
    const size_t n = std::fread(buf, 1, sizeof buf, f);
    std::fclose(f);
    // MEASURED: exactly 12 bytes = three little-endian dwords, no header.
    CHECK(n == au::VendorAudioCfg::kBytes);
    au::VendorAudioCfg c = au::VendorAudioCfg::fromBytes(buf);
    CHECK(c.altNFlag == 0u);      // dword 0 -> AUDIO_OBJ+0x213 (Alt-N, UNNAMED)
    CHECK(c.musicFlag == 0u);     // dword 1 -> +0x22b: 0 == MUSIC ON
    CHECK(!c.musicMuted());       // the shipped file means NOT muted
    // dword 2 -> core+0x24dac == IEEE-754 1.0f. Its MEANING is unnamed (no
    // cited reader); the pin is that the codec round-trips it exactly.
    CHECK(c.scaleWord == 0x3f800000u);
    unsigned char out[12] = {0};
    c.toBytes(out);
    for (int i = 0; i < 12; i++) CHECK(out[i] == buf[i]);
}

TEST(altchordm_toggle_is_the_vendors_not_semantics) {
    // 0x54e16 is `not dword [0x78863]`: the flag alternates 0 <-> 0xffffffff
    // and NOTHING else, so "muted" is exactly the all-ones dword. Two toggles
    // return to the shipped value.
    au::VendorAudioCfg c;
    CHECK(c.musicFlag == 0u && !c.musicMuted());
    c.toggleMusic();
    CHECK(c.musicFlag == 0xffffffffu);
    CHECK(c.musicMuted());
    c.toggleMusic();
    CHECK(c.musicFlag == 0u && !c.musicMuted());
    // The toggle touches ONLY dword 1: the two unnamed fields round-trip.
    au::VendorAudioCfg d;
    d.altNFlag = 0x11223344u;
    d.scaleWord = 0x40000000u;
    d.toggleMusic();
    CHECK(d.altNFlag == 0x11223344u && d.scaleWord == 0x40000000u);
    CHECK(d.musicMuted());
}

TEST(altchordm_pump_step_law) {
    // The vendor pump runs TWO BLOCKS per pass in sequence (0x54ba8 pick block,
    // then 0x54cbb service block), each with its own gate. Measured at
    // 0x54bb5 / 0x54bc3 / 0x54cd5 / 0x54cd9 (docs F7):
    //   PICK block     runs iff armed (0x227==0) AND the mute flag is 0
    //   SERVICE block  runs iff the tune is OPEN (0x223 == 0x227 == -1);
    //                  inside it, flag == 0x227 (i.e. muted) -> STOP fn 0x4f9bc,
    //                  otherwise -> service fn 0x4fa54
    using S = au::AudioEngine::MusicPumpStep;
    // PICK gate: the mute skips the whole pick block (0x54bb5 jne 0x54cbb).
    CHECK(au::AudioEngine::musicPickLeg(true, false) == true);
    CHECK(au::AudioEngine::musicPickLeg(true, true) == false);
    CHECK(au::AudioEngine::musicPickLeg(false, false) == false);
    CHECK(au::AudioEngine::musicPickLeg(false, true) == false);
    // SERVICE block: armed (0x227 == 0) fails the 0x54cd5 compare, so the
    // block is skipped entirely — muted or not.
    CHECK(au::AudioEngine::musicServiceStep(true, false) == S::kIdle);
    CHECK(au::AudioEngine::musicServiceStep(true, true) == S::kIdle);
    // Tune OPEN + unmuted -> the service fn (EOF detect + re-arm).
    CHECK(au::AudioEngine::musicServiceStep(false, false) == S::kService);
    // THE MUTE EDGE is what makes Alt-M audible while a tune is open: the same
    // state that would service the stream instead calls the STOP fn.
    CHECK(au::AudioEngine::musicServiceStep(false, true) == S::kStop);
}

TEST(altchordm_mute_stops_music_and_unmute_resumes_the_cycle) {
    au::AudioEngine a;  // no device: headless state machine
    CHECK(!a.musicMuted());
    a.beginCampaignMusic();          // nothing playing -> arms the cycle
    CHECK(a.musicCycleArmed());
    // Unmuted: the pick leg runs and a tune is chosen.
    a.pumpMusicCycle(36874, 320);
    CHECK(a.currentTune() == au::AudioEngine::musicCyclePick(36874, 320, -1));
    CHECK(a.currentTune() >= 0);
    // MUTE: the stop leg (0x4f9bc) halts the tune AND stores 0 to obj+0x227,
    // i.e. re-ARMS, so an unmute resumes picking without waiting for an EOF.
    a.setMusicMuted(true);
    CHECK(a.musicMuted());
    CHECK(a.currentTune() == -1);
    CHECK(a.musicCycleArmed());
    // While muted the pump picks NOTHING (gate 0x54bb5 skips the pick leg), so
    // the tune stays stopped no matter how many passes run.
    for (int i = 0; i < 50; i++) a.pumpMusicCycle(40000 + i, 320);
    CHECK(a.currentTune() == -1);
    // The play path itself refuses while muted (vendor 0x4f87a, the FIRST
    // guard of play fn 0x4f86c, before the tune-index bounds check).
    a.playTuneOnce(2);
    CHECK(a.currentTune() == -1);
    // UNMUTE: the pick leg runs again on the next pass.
    a.setMusicMuted(false);
    CHECK(!a.musicMuted());
    a.pumpMusicCycle(51298, 320);
    CHECK(a.currentTune() == au::AudioEngine::musicCyclePick(51298, 320, -1));
    CHECK(a.currentTune() >= 0);
}

TEST(altchordm_cfg_roundtrip_and_missing_file_is_the_default) {
    const fs::path dir = fs::temp_directory_path() / "ascendancy_altchordm_cfg";
    std::error_code ec;
    fs::create_directories(dir, ec);
    const fs::path p = dir / "ascend.cfg";
    fs::remove(p, ec);

    // A MISSING FILE IS THE VENDOR DEFAULT, not an error: LOAD fn 0x5979c
    // branches around its three reads when the open fails (0x597c2 `test
    // eax,eax / jne 0x597fa`), leaving the in-RAM defaults. The port must not
    // create the file on a read, and must leave *out at the shipped defaults.
    au::VendorAudioCfg c;
    std::string why;
    CHECK(!au::loadVendorAudioCfg(p.string(), &c, &why));
    CHECK(!fs::exists(p));  // reading must never create the file
    CHECK(c.musicFlag == 0u && c.altNFlag == 0u && c.scaleWord == 0x3f800000u);

    // Round-trip, including the two fields whose MEANING is unnamed: they must
    // survive byte-for-byte rather than being re-derived.
    c.toggleMusic();
    c.altNFlag = 0xdeadbeefu;
    c.scaleWord = 0x40800000u;
    CHECK(au::writeVendorAudioCfg(p.string(), c, &why));
    CHECK(fs::file_size(p) == 12);  // the vendor's exact size
    au::VendorAudioCfg d;
    CHECK(au::loadVendorAudioCfg(p.string(), &d, &why));
    CHECK(d.musicFlag == 0xffffffffu && d.musicMuted());
    CHECK(d.altNFlag == 0xdeadbeefu);
    CHECK(d.scaleWord == 0x40800000u);

    // A SHORT FILE is a read failure (the vendor asserts the transfer count:
    // error 0x244 @0x833dd "chunksize==byteswritten"), and must not half-load.
    { std::FILE* f = std::fopen(p.string().c_str(), "wb");
      CHECK(f != nullptr);
      if (f) { std::fwrite("\xff\xff\xff\xff\x00", 1, 5, f); std::fclose(f); } }
    au::VendorAudioCfg e;
    CHECK(!au::loadVendorAudioCfg(p.string(), &e, &why));
    CHECK(e.musicFlag == 0u);  // untouched: still the shipped default
    fs::remove(p, ec);
}

TEST(altchordm_engine_cfg_load_keeps_mute_across_a_session_boundary) {
    // The persistence half is the point of the task: a session that ENDED
    // muted must START muted. Modelled as save-then-load onto a fresh engine
    // (main.cpp does exactly this: load at boot, save from the exit guard).
    const fs::path dir =
        fs::temp_directory_path() / "ascendancy_altchordm_engine";
    std::error_code ec;
    fs::create_directories(dir / "nope", ec);  // the cfg's dir must exist
    // No saves dir -> no persistence, and the toggle still works for the
    // session (the vendor's own missing-file behaviour).
    {
        au::AudioEngine a;
        a.loadVendorCfg("");
        CHECK(a.vendorCfgPath().empty());
        a.toggleMusicMuted();
        CHECK(a.musicMuted());
        CHECK(!a.saveVendorCfg());  // nowhere to write
    }
    {
        au::AudioEngine a;
        a.loadVendorCfg((dir / "nope").string());
        a.toggleMusicMuted();
        CHECK(a.musicMuted());
        CHECK(a.saveVendorCfg());  // dir exists (created above)
    }
    {
        au::AudioEngine reloaded;
        reloaded.loadVendorCfg((dir / "nope").string());
        CHECK(reloaded.musicMuted());  // the mute survived the restart
        // And a muted boot must not start a tune (play-fn guard 0x4f87a).
        reloaded.playTuneOnce(0);
        CHECK(reloaded.currentTune() == -1);
    }
    // A second clean engine is NOT muted: the flag lives in the file, not in
    // process statics.
    {
        au::AudioEngine fresh;
        fresh.loadVendorCfg((dir / "absent-dir-deleted").string());
        CHECK(!fresh.musicMuted());
    }
    fs::remove_all(dir / "nope", ec);
}
