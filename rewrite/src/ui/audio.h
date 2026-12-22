// SPDX-License-Identifier: GPL-3.0-or-later
// t388b SOUND FIDELITY (D9). Formats + rate law: docs/re/audio.md §1-§5.
// Music-track law (which tune plays where) + volume law: docs/re/audio.md §6.
#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#include "formats/voc.h"

// Mix_Chunk/Mix_Music come from the vendor header directly. Do NOT
// forward-declare them: the struct TAGS drifted between SDL2_mixer
// versions (2.8.0 declares `struct _Mix_Music`, 2.8.1 declares `struct
// Mix_Music`), so a hand-written tag compiles on one and conflicts on the
// other — measured on a user build, 2026-11-14.
#include <SDL_mixer.h>

namespace ascend::ui {

// t437 CLICK-SFX LAW (supersedes t404's port choice; docs/re/audio.md §6.9,
// trail docs/re/_wip_t437.md). MEASURED: the windows.txt parser stores each
// window's SOUNDCHANNEL value at record +0x59 (0x57e7a), and the strategic
// press handler plays HIWORD(dword record+0x57) (-1 = silent, site 0x30e75).
// SOUNDCHANNEL == 0 on all 119 file lines => file-declared buttons play
// soundfx manifest[0] "button"; the runtime windows COSMOSWnd/BatModeWnd/
// INTROFLIC/WMGRDEBUG (no file block) carry -1 => silent. Every press sound
// must live in ONE pure lookup (headless-pinnable), never inline guesses.
// Map clicks are SILENT: the map surface is COSMOSWnd (+0x59 == -1, 20/20
// saves); laser01 is a combat sample (soundfx.txt index 2) with no fire-order
// interaction in the port — playing it on every click was the t400-era bug.
enum class UiPressSite { MapClick, RailButton, NextTurn, TitleButton };
const char* sfxForPress(UiPressSite site);  // nullptr -> play nothing

// Event sounds (not presses): the turn-advance "captured" call-out. Kept in
// the same lookup so EVERY sound choice in the UI is one cited line and the
// sweep pin (no play("<literal>") anywhere in ui/) can be total.
const char* sfxForEvent(const std::string& eventText);

// t388b VOLUME LAW (docs/re/audio.md §6, MEASURED): the vendor music-volume
// setter FUN_0004feec @0x4feec stores the byte ONLY when -1 < v <= 0x7f
// (out-of-range silently dropped — no clamp), then pokes the device via
// 0x6888c. Scale 0..127.
constexpr int kVendorVolMax = 127;
inline bool vendorVolumeOk(int v) { return v > -1 && v <= kVendorVolMax; }

// SDL2_mixer over the vendor samples (docs/re/audio.md §5,§6). One instance
// per process; dtor frees chunks + music + closes the device.
class AudioEngine {
  public:
    // Opens the device at 22050 Hz (MEASURED OQ-006: original open chain
    // 0x4f690/0x4f90b PUSH 22050 -> 0x68816 -> 0x6e000 stores [obj+0x3c];
    // constructor default 11025 at 0x6df3e is always overwritten), loads
    // every SFX from dataDir (ascend01/data) plus the CITED music tunes
    // (trackNames()). `mute` loads everything but sets master volume 0.
    // Returns false with *err if the device or ANY referenced sample fails
    // (no fakery, §5). Callers must treat false as silent-degrade, NEVER
    // abort the app (CI has no sound card; main.cpp owns that law).
    // t395: triedPaths() lists every file path init() opened or probed, so
    // a failure line can name what was actually looked for (Athens: was
    // --data missing extracted/, or was the device dead?).
    bool init(const std::string& dataDir, bool mute, std::string* err);
    const std::vector<std::string>& triedPaths() const { return triedPaths_; }
    void play(const std::string& sfxName);   // unknown name -> no-op

    // The loaded tune table in playTune() index order (music.txt basenames,
    // lowercase, no extension). Members are cited law only — see the .cpp.
    static const std::vector<std::string>& trackNames();
    // Plays tune #t. SWITCH law: the intro script fires DIGITALMUSIC twice
    // (subtitle.txt TUNEID 6 at FRAMENUMBER 20, TUNEID 7 at 988), so a
    // request for a different tune stops the current one first;
    // re-requesting the current tune is a no-op (never restarts). t == -1
    // stops music (vendor TUNEID -1 -> FUN_00067b85 stop path, audio.md §6).
    // Index law is STATIC (trackNames): the state machine is identical with
    // or without a device — headless-testable.
    void playTune(int t);

    // ---- tP9-MUSICCYCLE-PORT: the in-game music CYCLE (audio.md S9) -------
    // The vendor's campaign music is NOT a looping theme. Measured end-to-end
    // (docs/re/audio.md S9.1-S9.3, witness run work/r1/tP9M3-20261221-172031):
    //   TRIGGER  stream EOF — read() returns 0 bytes (0x4faee not-taken) ->
    //            close (0x20a7c) -> stop helper 0x4f9bc -> 0x4f9d2 stores
    //            obj+0x227 = 0 ("armed"). WITNESSED 4/4 stops, always this leg.
    //   PREDICATE pump gate 0x54bc3: obj+0x227 == 0.
    //   RESOLVER auto-pick 0x54c33..0x54c74 -> play 0x54c7c -> store last
    //            0x54c81. NO player input anywhere in the chain (D46 clean).
    // The vendor plays a tune ONCE: the measured re-arm interval equals the
    // tune's own byte length at 22050 B/s (theme04 3232595 B = 146.6 s vs
    // 14423 ticks; theme03 3445912 B = 156.3 s vs 15353 ticks -> 98.3 +-0.1
    // ticks/s on both), so EOF can only be the end of a single pass
    // (audio.md S9.3, _wip_tP9MUSICPORT.md F5). playTune() keeps looping for
    // the title/intro path (cited law §6.6, whose loop behaviour is unmapped);
    // playTuneOnce() is the vendor-faithful single pass the cycle uses.
    void playTuneOnce(int t);

    // Vendor tick clock: DS 0xa2044 advanced ~954 ticks per 10 s save-ring
    // interval, and the two measured tune durations above pin it at 98.3/s
    // (14423/146.6 and 15353/156.3). Only the PHASE of the mod-5 pick depends
    // on this scale, which is unobservable per pick; the law's SHAPE (wall
    // time + mouse X, uniform over 0..4, never repeating the previous tune)
    // is what is cited. Integer ratio so the port is exact and testable.
    static constexpr unsigned kTickHzNum = 98, kTickHzDen = 1;
    static unsigned vendorTick(unsigned sdlMs) {
        return sdlMs * kTickHzNum / kTickHzDen / 1000u;
    }

    // THE CADENCE LAW, measured 4/4 at the play edge 0x54c7c (audio.md S9.2;
    // instruction stream re-decoded from the SAVE's runtime bytes in
    // scripts/tP9MUSICPORT_decode.py): 0x54c44 tick = [DS 0xa2044], 0x54c49
    // mouseX = [DS 0x484ec], 0x54c54 add, 0x54c56 xor edx,edx, 0x54c58 div 5
    // -> THE REMAINDER (edx) is the candidate; the quotient in eax is dead
    // (overwritten at 0x54c5a), so the law is (tick+mouseX) MOD 5, NOT
    // "/5 mod 5" (_wip_tP9MUSICPORT.md F1 settles that doc disagreement).
    // 0x54c62 cmp dx,ax against word [DS 0x6a54] (last played): equal ->
    // 0x54c67..0x54c72 plays (last+1) mod 5. The repeat branch is STATIC-CITED
    // only (0/4 direct witnesses: mouseX parked at 320 == 0 mod 5 gives a
    // collision chance of ~1/5 per pick); kept because the static chain is
    // complete. The compare is 16-bit, so last == -1 (no tune yet) can never
    // collide with cand in 0..4.
    // Domain: the pick indexes theme00..theme04 == vendor TUNEIDs 0..4 ==
    // trackNames() indices 0..4 (vendor-aligned table, see trackNames()).
    static constexpr int kMusicCycleCount = 5;
    static int musicCyclePick(unsigned tick, int mouseX, int last) {
        const int cand =
            int((uint32_t(tick) + uint32_t(int32_t(mouseX))) %
                uint32_t(kMusicCycleCount));
        if (cand != last) return cand;
        int rep = (last + 1) % kMusicCycleCount;  // idiv remainder, last >= -1
        if (rep < 0) rep += kMusicCycleCount;
        return rep;
    }

    // Campaign-ENTRY edge (the vendor's re-arm store 0x4f9d2 has NO
    // campaign-entry caller in any capture — mid-campaign saves all read
    // obj+0x227 == -1, tune OPEN — and the witness run shows the title's
    // tune running UNBROKEN across the transition into the campaign, EOFing
    // at its full length at tick 36872 ~= theme00's 371.5 s; audio.md S9.3,
    // _wip_tP9MUSICPORT.md F5/F6). If a tune is playing, re-issue it as a
    // SINGLE play (SDL2_mixer cannot de-loop a playing tune; one audible
    // restart at the boundary — named residue). If nothing plays, arm the
    // cycle directly so a tune still starts.
    void beginCampaignMusic();
    // The pump pass (vendor 0x54bc3 predicate + 0x54c33 pick + 0x54c7c play).
    // EOF in the port == Mix_PlayingMusic() == 0 after a loops=0 play
    // (verified against SDL2_mixer 2.8.1 under the dummy driver: loops=0
    // plays once and stops; loops=-1 keeps going). Headless (no device) the
    // state machine advances identically, so this stays unit-testable.
    void pumpMusicCycle(unsigned tick, int mouseX);
    bool musicCycleArmed() const { return musicCycleArmed_; }

    int currentTune() const { return currentTune_; }

    // Vendor-scale music volume (0..127). Out-of-range values are DROPPED
    // exactly like FUN_0004feec — no clamp.
    void setMusicVolume(int vendorScale);
    int musicVolume() const { return musicVol_; }

    // Headless-safe instrument: prints one "sfx <name>" / "music N <name>"
    // line per played sound (--audio-trace). Wiring is machine-verified;
    // hearing stays the USER's grade (R13).
    void setTrace(bool on) { trace_ = on; }

    ~AudioEngine();

    int chunksLoaded() const { return int(chunks_.size()); }
    unsigned long musicBytes() const { return musicBytes_; }  // tune 0 bytes
    int tunesLoaded() const { return int(music_.size()); }

  private:
    bool inited_ = false;
    bool trace_ = false;
    int currentTune_ = -1;
    // tP9-MUSICCYCLE-PORT: the vendor obj+0x227 analogue. true == "armed"
    // (vendor 0 = re-armed at EOF by 0x4f9d2, pump may pick); false == a tune
    // is open (vendor play fn stores -1 at 0x4f99b). See audio.h cycle docs.
    bool musicCycleArmed_ = false;
    int musicVol_ = kVendorVolMax;  // vendor constructor state: full scale
    std::unordered_map<std::string, Mix_Chunk*> chunks_;
    std::vector<Mix_Music*> music_;
    unsigned long musicBytes_ = 0;
    // Mix_LoadMUS_RW STREAMS from the RWops, so EVERY wrapped WAV buffer
    // must outlive its music handle (an init()-local vector caused a
    // use-after-free segfault under the dummy driver; gate 4d caught it).
    std::vector<std::vector<uint8_t>> musicWavs_;
    // t395 DIAGNOSTIC: every path init() opened or probed, in order.
    std::vector<std::string> triedPaths_;
};
}  // namespace ascend::ui
