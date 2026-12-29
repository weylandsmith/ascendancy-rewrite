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

// tALTCHORD-M — THE VENDOR'S ascend.cfg (docs/re/_wip_tALTCHORDM.md F1-F6).
// MEASURED, not modelled: the vendor persists THREE little-endian dwords, no
// header and no key names, in a bare relative path `ascend.cfg` (string
// verbatim at image offset 0x860e1 / 0x860ec, in the winmgr.cpp string block).
//   LOAD  fn 0x5979c — three 4-byte READS via 0x20b44 (-> 0x779e6 lseek,
//         0x77a03 int 21 AH=0x3f READ into the caller's buffer):
//         dword0 -> AUDIO_OBJ(0x78638)+0x213, dword1 -> +0x22b, dword2 ->
//         core+0x24dac. Sole caller 0x216c4, on the boot path of fn 0x20fd4.
//   SAVE  fn 0x59810 — three 4-byte WRITES via 0x20c48 (-> 0x77b40 -> 0x77b1b
//         int 21 AH=0x40 WRITE from ebx). Sole caller 0x217e3, on the
//         LOOP-EXIT path of the same fn 0x20fd4 (reached once `cmp [0x660c],-1`
//         at 0x217d5 stops looping — the same word Alt-X clears at 0x54dc9).
// Direction is proven by the transfer SYSCALLS (AH=0x3f read vs AH=0x40 write),
// not by open-mode-bit decoding (which this iteration did not fully resolve —
// see F6). So the file is READ ONCE AT BOOT and WRITTEN ONCE AT EXIT, never on
// the keypress. A MISSING FILE ON THE LOAD SIDE IS THE DEFAULT: the load
// branches around its three reads when the open fails (0x597c2 `test eax,eax
// / jne 0x597fa`), leaving the in-RAM defaults — which are the shipped file's
// bytes.
// Shipped artifact (read-only, gate-checksummed game/ascend.cfg, 12 bytes):
//   00 00 00 00 | 00 00 00 00 | 00 00 80 3f  = 0, 0, IEEE-754 float 1.0.
// Only dword 1 has a MEASURED meaning (the Alt-M music flag, +0x22b). Dword 0
// is the Alt-N flag (+0x213, persisted but its EFFECT has no cited reader —
// OQ-ALTCHORD leg (b), still open) and dword 2 is core+0x24dac (no cited
// reader). The port therefore round-trips dwords 0 and 2 VERBATIM instead of
// inventing semantics for them.
struct VendorAudioCfg {
    uint32_t altNFlag = 0;              // dword 0 -> AUDIO_OBJ+0x213 (UNNAMED)
    uint32_t musicFlag = 0;             // dword 1 -> +0x22b: 0 = ON, -1 = MUTED
    uint32_t scaleWord = 0x3f800000u;   // dword 2 -> core+0x24dac, float 1.0
    static constexpr size_t kBytes = 12;  // 3 dwords, measured file size
    bool musicMuted() const { return musicFlag == 0xffffffffu; }
    // The vendor's flag is a `not`-toggled dword: 0 <-> 0xffffffff (0x54e16
    // `not dword [0x78863]`), so only those two values are ever stored.
    void toggleMusic() { musicFlag = ~musicFlag; }
    static VendorAudioCfg fromBytes(const uint8_t* p);
    void toBytes(uint8_t* out) const;
};
// Read/write the 12-byte file. Missing/short/oversized file -> false with a
// named reason and *out untouched (the vendor's own "open failed, keep the
// in-RAM defaults" behaviour). No create-on-read, no truncation surprises.
bool loadVendorAudioCfg(const std::string& path, VendorAudioCfg* out,
                        std::string* why);
bool writeVendorAudioCfg(const std::string& path, const VendorAudioCfg& cfg,
                         std::string* why);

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

    // ---- tALTCHORD-M: the Alt-M MUSIC MUTE (docs/re/_wip_tALTCHORDM.md) ----
    // THE VENDOR'S FLAG is AUDIO_OBJ(0x78638)+0x22b (runtime 0x78863), a dword
    // toggled by `not dword [0x78863]` at 0x54e16 (Alt-M, scancode 0x32, inside
    // the ALT-HELD dispatcher 0x54d18 — Gate B 0x54939, OQ-ALTCHORD F1). It
    // alternates 0 <-> -1, so "muted" is exactly `flag == -1`. THREE guards
    // read it, all with that polarity:
    //   0x54bb5 (pump PICK leg)  test ecx,ecx / jne 0x54cbb  -> a nonzero flag
    //                             skips the auto-pick leg ENTIRELY;
    //   0x54cd9 (pump SERVICE)   cmp [0x78863],obj+0x227 / jne -> when the flag
    //                             EQUALS the tune-open word (-1) the pump calls
    //                             the STOP fn 0x4f9bc (which stores 0 to +0x227
    //                             at 0x4f9d2 = re-arm) instead of the service fn
    //                             0x4fa54;
    //   0x4f87a (play fn 0x4f86c) cmp [eax+0x22b],-1 / je -> refuses to play
    //                             ANY tune while muted, BEFORE the tune-index
    //                             bounds check.
    // NOT gated (measured negative): the subtitle-script music fn 0x67b85 (the
    // DIGITALMUSIC path) contains NO reference to +0x22b — it reaches the mixer
    // via 0x74a34 with no audio-object guard. The vendor therefore has TWO music
    // paths and only the AUDIO_OBJ one (eax = 0x78638 at all seven 0x4f86c
    // callers) is mute-gated. The port's mapping: playTuneOnce + the pump are
    // the AUDIO_OBJ path (GATED, cited); the intro subtitle cue (ui.cpp
    // playIntro -> playTune) is the 0x67b85 path and stays UNGATED, matching
    // the measurement. The title screen's per-frame theme request is the port's
    // stand-in for a 0x4f86c caller, so its call site is gated too — NAMED
    // SEAM: which vendor fn plays the TITLE theme is UNMEASURED (the seven
    // 0x4f86c callers are window handlers). What IS measured: the pump fn
    // 0x54650 (whose pick leg 0x54bb5 is mute-gated and whose pick range is
    // theme00..04) has exactly two callers, 0x217b3 and 0x555f9, and 0x217b3
    // sits in the same main pump loop that loads ascend.cfg at boot (0x216c4)
    // and saves it at exit (0x217e3); and Gate B is UPSTREAM of the whole ALT
    // dispatcher (OQ-ALTCHORD F1), so Alt-M is accepted in every game state.
    // Without that call-site gate Alt-M would look broken on the title
    // screen: the next frame's idempotent request would restart what the mute
    // had just stopped.
    enum class MusicPumpStep { kIdle, kStop, kService };
    // The vendor's pump runs TWO BLOCKS in one pass, in this order
    // (0x54ba8 pick block, then 0x54cbb service block), and the pick block's
    // play mutates obj+0x227 before the service block tests it — which is the
    // measured 1-pass re-arm -> re-play cadence (audio.md S9.1). So these are
    // TWO predicates evaluated in sequence, NOT one switch: collapsing them
    // halves the pick rate (pinned by music_cycle_state_machine_tp9musicport).
    //   PICK leg    runs iff armed (obj+0x227 == 0, gate 0x54bc3) AND the mute
    //               flag is 0 (0x54bb5 `test ecx,ecx / jne 0x54cbb` skips the
    //               whole pick block while muted).
    static bool musicPickLeg(bool armed, bool muted) {
        return armed && !muted;
    }
    //   SERVICE block runs iff the tune is open (obj+0x227 == -1). Inside it,
    //               0x54cd9 compares the mute flag against obj+0x227: EQUAL
    //               (flag == -1, muted) -> STOP fn 0x4f9bc; otherwise -> the
    //               service fn 0x4fa54, whose EOF leg closes and re-arms.
    static MusicPumpStep musicServiceStep(bool armed, bool muted) {
        if (armed) return MusicPumpStep::kIdle;
        return muted ? MusicPumpStep::kStop : MusicPumpStep::kService;
    }
    // The toggle itself (0x54e16). Stopping on the mute edge mirrors the
    // vendor's 0x54cd9 -> 0x4f9bc leg, which the pump takes on the NEXT pass;
    // the port does it on the edge so the mute is audible immediately, and
    // disarms so the pick leg fires the pass after an unmute (measured: after
    // 0x4f9d2 stores 0 the pick leg runs as soon as the flag is 0 again).
    void setMusicMuted(bool muted);
    void toggleMusicMuted() { setMusicMuted(!vendorCfg_.musicMuted()); }
    bool musicMuted() const { return vendorCfg_.musicMuted(); }

    // PERSISTENCE (F1-F6): read once at boot, write once at exit — NEVER on
    // the keypress (the vendor's transfer sites are the boot path 0x216c4 and
    // the loop-exit path 0x217e3 of fn 0x20fd4, not the Alt-M arm). NAMED
    // LOCATION DELTA: the vendor opens the BARE relative name `ascend.cfg`, so
    // it lands in the install dir next to ascend.exe; the port must never write
    // into game/ (the gate P0-checksums it bidirectionally) and its only
    // writable location is --saves DIR, so the port uses <savesDir>/ascend.cfg
    // and does NOTHING when no saves dir is known (in-session toggle only).
    // Format, field order and boot-read/exit-write timing are the vendor's.
    void loadVendorCfg(const std::string& savesDir);
    bool saveVendorCfg() const;
    const VendorAudioCfg& vendorCfg() const { return vendorCfg_; }
    const std::string& vendorCfgPath() const { return vendorCfgPath_; }

    // Headless-safe instrument: prints one "sfx <name>"/"music N <name>"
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
    // tALTCHORD-M: the vendor's AUDIO_OBJ+0x213 / +0x22b / core+0x24dac trio as
    // it round-trips through ascend.cfg. Defaults are the SHIPPED file's bytes
    // (0, 0, float 1.0) — measured, and identical to what a missing file leaves
    // in RAM (the vendor branches around both transfers on open failure).
    VendorAudioCfg vendorCfg_;
    std::string vendorCfgPath_;  // empty = no writable location -> no persistence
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
