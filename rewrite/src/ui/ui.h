// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include <cstdio>  // tALTCHORDG-PORT: altChordShotName's snprintf
#include <string>
#include <vector>

#include "game/species.h"  // SpeciesInfo (t393 New Game roster param)
#include "ui/audio.h"
#include "ui/boot.h"
#include "ui/menulaw.h"  // NewGameSettings (tNG-B B4 Begin-handoff out-param)

namespace ascend::formats { class Flic; }

namespace ascend::game { class Campaign; struct CampaignEvent; }

namespace ascend::ui {
// t385: the title screen (D8 user ruling 2026-11-14: boot goes to the title
// screen, all menu options present). Runs the boot state machine
// (ui/boot.h law, docs/re/boot.md) until it exits to Campaign or Quit.
// `initial` pre-selects a state (BootState::Campaign = the Resume-equivalent
// autoplay path, so gates need no synthetic title click). `maxIntroFrames`
// caps the intro movie (gate smoke: small N; 0 = play all). Returns the
// exit state; sets `err` and returns Quit if the window/fonts cannot be
// built. Prints one line per accepted click (`ui title click NAME -> state`)
// — automation verifies routing WITHOUT reading pixels.
// `windowOut` (t385b): on a Campaign exit, the SDL_Window (as void* — no
// SDL type in this header) is handed over UNDESTROYED and *windowOut set.
// Reuse is a measured requirement, not cosmetics: SDL2/X11 under WM-less
// Xvfb DISCARDS the first synthetic Button event delivered to a freshly
// created window (no focus model to credit it), so destroying the title
// window and creating a campaign window eats the gate's injected click.
// Measured 2026-11-14: click #1 after the swap lost, click #2 landed
// (scripts/_wip_t385_debug3.sh log); single-window boots never lose it.
BootState runTitleScreen(const std::string& dataRoot, BootState initial,
                         int maxIntroFrames, std::string* err,
                         void** windowOut = nullptr,
                         const std::string& savesDir = std::string(),
                         AudioEngine* audio = nullptr,
                         const ascend::game::Campaign* previewCamp = nullptr,
                         const std::vector<ascend::game::SpeciesInfo>* roster =
                             nullptr,
                         const std::vector<std::string>* lore = nullptr,
                         // tNG-B B4 SETTINGS-APPLY out-param: the Begin press
                         // fills it with the wheel triple (law ui/menulaw.h
                         // newGameSettings — state-identity: the vendor arms
                         // already write the play state at click time; Begin
                         // adds the world layer + the atmosphere global).
                         // nullptr / no-Begin = untouched (Resume path).
                         NewGameSettings* newGameOut = nullptr,
                         // tESC-1: REUSE an existing SDL_Window (as void*)
                         // instead of creating one — the campaign's
                         // to-title eject hands its live window back, and
                         // swapping windows would eat the title's first
                         // synthetic click (t385 law). nullptr = create.
                         void* windowIn = nullptr,
                         // tP9-SAVETITLE: live campaign the title SAVE screen
                         // may serialise (non-null ONLY on the tESC-1 eject
                         // leg; a cold title keeps the honest refusal). The
                         // save pick writes via game/camsave.h and returns
                         // Campaign (help savescr: "save the current game in
                         // that slot, and take you to the Galactic Display").
                         const ascend::game::Campaign* liveCampaign = nullptr,
                         // tP10-LOAD (user ruling 2026-12-24 "when I load a
                         // save, it should go to the galaxy screen"): on an
                         // ACCEPTED load-screen pick (and on a cold-title
                         // RESUME with a loadable save present) the title
                         // writes the chosen slot's full path here and exits
                         // Campaign; main() restores it via
                         // game/camsave.h loadCampaignSaveWithTablesFor and
                         // enters play on the RESTORED campaign. nullptr /
                         // untouched = enter with the caller's live campaign
                         // (the eject leg / --resume / Begin paths unchanged).
                         std::string* loadPathOut = nullptr);

// Opens the P5a window over a LIVE campaign (docs/re/ui-runtime.md §5).
// Blocks until quit or `turns` turns elapsed (0 = until quit). Returns 0 on
// clean exit and prints "ui ok: turn N". `autoplay` advances every 250 ms.
// `audio` (optional, docs/re/audio.md §5) plays click/laser/bang on the
// matching interactions. `dataRoot` is the repo root holding extracted/;
// text is rendered with the VENDOR .fnt faces (smfont/bigfont, docs/re/fnt.md
// + ui-runtime.md §3 — OQ-017 CLOSED, substitute removed 2026-10-05f).
// `savesDir` (t388): the supply-your-own dir the Alt-L load screen lists
// (empty = no dir; the screen still opens and says so — honest zero).
int runCampaignUi(ascend::game::Campaign& camp, int turns, bool autoplay,
                  const std::string& dataRoot, AudioEngine* audio = nullptr,
                  void* window = nullptr,
                  const std::string& savesDir = std::string(),
                  const std::vector<ascend::game::SpeciesInfo>* roster =
                      nullptr,
                  // tESC-1 (D31): Escape at the screen-stack bottom ejects
                  // to the TITLE menu with the campaign ALIVE in RAM
                  // (vendor law: ESC arm fn 0x54d18@0x54e96 pops via
                  // FUN_00057020, no exit path; t285 live ejection
                  // witness). Set true on that leg ONLY; main() re-enters
                  // the title loop when it comes back true.
                  bool* outToTitle = nullptr,
                  // tESC-1: same handoff law as runTitleScreen's
                  // windowOut — on the eject leg the window is handed
                  // back ALIVE (the t385 single-window law holds across
                  // the eject; a swap would eat the title's first click).
                  void** windowOut = nullptr,
                  // tP10-LOAD (user ruling 2026-12-24): mid-game Alt-L an
                  // ACCEPTED load pick names the slot file here, sets
                  // outToTitle (the window handoff rides the eject leg) and
                  // unwinds the loop; main() restores the named slot and
                  // re-enters play on the RESTORED campaign. nullptr = the
                  // pick is inert (pre-tP10-LOAD behaviour).
                  std::string* outLoadPath = nullptr);

// tHALT-1 (D37 item 2, supersedes the TPF1-A seam) — the continuous-advance
// HALT predicate. VENDOR LAW MEASURED (docs/re/_wip_tHALT1.md H4): the frame
// pump FUN_00054650 posts ring-A command 7 (advance one turn) each pass IFF
// the continuance latch [core+0x24d9c]==-1 AND the NOTICE ring count
// ([core+0x4758]>>16, u16 +0x475a) is ZERO AND no modal is up (0x54b79..
// 0x54ba3 verbatim). So the halt test is NOT a text heuristic: EVERY notice
// queued halts motion, and every fire gate in the vendor (tEVENTS S3: owner==
// player etc.) already filters relevance upstream. The port's ring-B analogue
// is the star-bearing event line (tEVENTS-1: star>=0 is set exactly where the
// vendor calls FUN_00055a60); VICTORY halts because the campaign is over.
bool contAdvanceHalts(const ascend::game::CampaignEvent& ev);

// t631-ADVSPD (user notes General-5: "CONTINUOUS ADVANCE too slow") — the
// NEXTTURNCONT pump period. The vendor has NO pace constant: the frame pump
// posts one ring-A advance per pass whenever the latch is armed and the
// notice ring is empty (0x54b79..0x54ba3, no timer term anywhere in the leg),
// so the vendor's turns/second IS its main-loop pass rate. That rate is
// MEASURED two independent ways (docs/re/_wip_t631ADVSPD.md W4):
//   (a) 29.25 +-0.5 passes/s — cosmos azimuth integration 58.5 deg/s against
//       the pump's verbatim 2.0 deg step (tNG-S S30-X5, run
//       dbg-tngh-20261123-130254; the fire loop 0x56608 and the CONT post
//       0x54b98 sit in the SAME pump pass, sole caller 0x5481e);
//   (b) 34.8 turns/s PEAK — the vendor's own save ring
//       (work/r1/playcap/live-timeline.jsonl, watcher cadence constant 10 s
//       per the BLOCKED.md cadence law, so every 10 s window is a LOWER
//       bound on the rate inside it): 19 burst windows, top ones 346 turns
//       in 9.9 s (t692->1038), 324 in 9.9 s (t692->1016), 322 in 10.0 s
//       (t692->1014), 169 in 7.2 s (t1086->1255); manual NEXTTURN play never
//       exceeds 5 turns per 10 s window outside a burst. The long tail down
//       to ~3 turns/s is bursts straddling a window edge, NOT a proven
//       slowdown with game size — so no decay law is ported.
// The port's pump runs on the 16 ms paint grid, so the threshold is the
// nearest grid slot: 32 ms = 31.25 turns/s, between (a) and the (b) peak.
// The previous 250 ms was the autoplay HARNESS cadence inherited with no
// vendor citation (7.8x slow — the reported defect). Autoplay keeps 250 ms
// (harness instrument, not game law). Like the vendor, the leg is CPU-bound:
// a turn that costs more than the period simply runs slower, for free.
inline constexpr int kContAdvanceTickMs = 32;

// tALTCHORD-X (2026-12-29, docs/re/_wip_tALTCHORDX.md F1-F5): which ALT chord
// ENDS THE PROCESS. Vendor chain, every link measured:
//   TRIGGER   Gate B 0x54939 `cmp eax,[0x28a4a4]` (ALT held) is UPSTREAM of
//             the whole chord tree, so the chord is live on EVERY screen.
//             Dispatcher fn 0x54d18 reads the scancode word [0x28a4c4];
//             `cmp ax,0x31 / jb 0x2143cb` falls to the second-level dispatcher
//             at payload 0x54f7b, whose FIRST test is `cmp ax,0x2d / je
//             0x214217` -- scancode 0x2d is 'X'. A whole-code-span branch
//             census finds EXACTLY ONE branch into that arm (the `je` at
//             0x54f7f), so it is reached only through this scancode dispatch.
//   PREDICATE NONE. 0x54dc7 is `xor ecx,ecx; mov [0x24860c],ecx; mov eax,0;
//             ret` -- unconditional. SIX other arms in that tree test
//             `cmp [0x252ba0],-1` (0x54d5c, 0x54dd7, 0x54df2, 0x54e32, 0x54ef4,
//             0x54f4f -- whole-span disp census), and that word is DS+0x10ba0,
//             the `nougat.lf` DEBUG flag (0 = off in 266/277 ordinary saves):
//             those six ARE the debug arm set W/E/D/F/R/P, dead in shipped
//             play. So the guard marks DEBUG arms, not modals, and Alt-X being
//             ungated is the normal shape for a shipped chord (Alt-M 0x54e16,
//             Alt-N 0x54e24, Alt-G 0x54e69 carry no predicate at all; Alt-S
//             0x54d74 and Alt-L 0x54d9c carry only a screen predicate
//             `[core+0x4226]>>16 != 8`).
//   RESOLVER  [0x24860c] = 0 clears the pump loop guard: 0x217d5
//             `cmp dword [0x24860c],-1 / je <back to the pump>` stops looping
//             and the pump FALLS THROUGH to its exit tail -- ascend.cfg save
//             (0x59810 @0x217e3), resume.gam write (0x53fe8 @0x217ef), file-blob
//             close (0x20778 @0x217fb), ret.
//   TERMINUS  caller 0x7b817 -> 0x780ba -> two indirect calls through the
//             fn-pointer table at DS+0x9724/+0x9728 -> tail-jump 0x785d8 ->
//             `mov ah,0x4c / int 0x21` at 0x785eb: DOS TERMINATE. Whole-code
//             census (scripts/tALTCHORDX_exitscan.py): 74 `int 0x21` sites,
//             EXACTLY ONE whose nearest preceding AX/AH loader is 0x4C -- this
//             one. The pump's return IS the process exit; no second route.
// So Alt-X is save-then-quit, NOT an eject: Escape stays the eject-to-title leg
// (tESC-1, vendor ESC arm 0x54e96 calls only the pop FUN_00057020, no exit
// syscall anywhere in its chain). The two exits differ in exactly one bit:
// whether the process survives. NAMED DELTAS, deliberately not copied:
//   (1) MODAL GUARD. The vendor's Alt-X arm carries NO predicate. The six arms
//       in that tree that do gate on `[0x252ba0]==-1` are the DEBUG arms (that
//       word is DS+0x10ba0, the `nougat.lf` debug flag — 0 = off in 266/277
//       ordinary saves), so the guard marks dead-in-shipped-play arms, not
//       modals. The port's whole ALT chain sits behind `!abilityOpen` (the
//       t409 modal model), so Alt-X is inert while the ability modal is open
//       where the vendor's would fire. Kept as-is: carving a chord-level
//       exception to the port's own modal model is a bigger invention than the
//       delta, and no witness shows the vendor firing Alt-X under a modal.
//   (2) no resume snapshot -- the vendor also writes resume.gam on this path
//       (fn 0x53fe8 with the filename immediate 0x2429ea == "resume.gam", the
//       ONLY reference to that string in the code). The port has no cited
//       writer for that format (title.cpp: the vendor RESUME.GAM is NOT faked)
//       and does not invent one. ascend.cfg IS written: AudioCfgGuard in
//       main.cpp covers every return, this one included.
enum class AltChordExit { kNone, kQuitProcess };

// The law as data: 'x' ends the process, every other chord letter does not.
// The title screen's Alt-X (boot.cpp `letter == 'x'` -> BootState::Quit) is the
// same vendor chord on the other side of the Gate-B boundary.
inline AltChordExit altChordExit(char letter) {
    return letter == 'x' ? AltChordExit::kQuitProcess : AltChordExit::kNone;
}

// tALTCHORDG-PORT — Alt-G AS THE SCREENSHOT KEY (docs/re/_wip_tALTCHORDG.md
// F1-F13; flowmap-keyboard.md Alt-G row). Vendor chain, every link measured:
//   TRIGGER   Gate B 0x54939 (ALT held) is UPSTREAM of the whole chord tree, so
//             the chord is live on EVERY screen; dispatcher fn 0x54d18 -> the
//             second-level dispatcher 0x54f90 `cmp ax,0x22 / je 0x2142b9`
//             (scancode 0x22 = 'G'). The arm 0x54e69 makes three calls and
//             carries NO predicate, like Alt-M (0x54e16) and Alt-X (0x54dc7).
//   PREDICATE `cmp edx,0x9a6e8 / jl 0x1f552a` at 0x35eb6 — the dump runs only
//             when the surface's allocation size >= 632552 bytes, i.e. whenever
//             a real mode's frame buffer is allocated (measured 0xc2f2c0 in
//             save 51.sav, so it PASSES in a live game).
//   RESOLVER  fn 0x35ea8 WRITES `scr%03d.gif`: header bytes at
//             0x35fb7..0x36038, the LZW writer fn 0x1f51e8 called at 0x36043,
//             the name formatted from the template DS+0x1b8f == "scr%03d.gif"
//             (pushed at 0x36059, measured byte-for-byte), written by 0x236ba2
//             and closed by 0x236e31 (DOS int 21 family). Fn 0x35ea8 has
//             EXACTLY ONE caller in the whole code span (0x54e82, this arm) and
//             its header writer 0x1f51e8 has ZERO E8 callers otherwise, so
//             Alt-G is the vendor's ONLY screenshot facility.
// D46 IS SATISFIED: a TRIGGER -> PREDICATE chain terminates in the file write,
// so the behaviour is portable. The two SIBLING calls in the arm (0x20080 clear,
// 0x1f898 restore) only bracket the obj+0x2eec assert-suppression flag, whose
// sole reader in the entire image is a shipgiz.cpp:162 assertion (F5/F10) — the
// port has no such assert, so NOTHING is ported there.
//
// THE COUNTER LAW, verbatim from the arm's tail: `mov esi,[0x2b21e0]` at
// 0x36048 READS the counter BEFORE the write, and `inc esi` /
// `mov [0x2b21e0],esi` at 0x360cd/0x360d4 increments it AFTER the write and the
// close. So the first press of a session writes scr000.gif, and a FAILED write
// burns no number — which is why the increment is a function of "did the write
// succeed" rather than a counter bump at press time.
// `%03u` and NOT a modulo: the vendor pushes the raw dword (0x3604e) into
// "scr%03d.gif", so its 1000th press names scr1000.gif (the field is a
// MINIMUM width, not a wrap). Matching that keeps the file name a legal,
// sortable name past 999 presses instead of silently recycling numbers.
inline std::string altChordShotName(unsigned counter) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "scr%03u.gif", counter);
    return std::string(buf);
}
// The increment is GATED ON SUCCESS (0x360cd is after the write+close pair):
// a refused or failed write leaves the counter where it stands, so the next
// press reuses the number instead of leaving a hole in the sequence.
inline unsigned altChordShotAdvance(bool wrote, unsigned counter) {
    return wrote ? counter + 1u : counter;
}

// t631-RSSCROLL (user notes Research-3 "up/down scroll too slow"): the
// pump-period CATCH-UP helper. MEASURED defect (docs/re/_wip_t631RSSCROLL.md
// W4): the pump blocks live inside the paint block (ui.cpp `if (!paintNow)
// continue` at the tPF6-CPU gate), so a `now-last >= 34` threshold is only
// TESTED on paint passes — at the research screen's ~25 ms pass period it
// fires on every SECOND pass (2*25=50 >= 34), delivering 19.8 pumps/s against
// the pinned 34.19 ms law (tPF7 P6: 1000/29.25 from the measured 58.5 deg/s
// cosmos azimuth / 2 deg step). The vendor has no such grid: fire loop
// 0x56608 runs once per main-loop pass and the interval-0 msg fires EVERY
// pass (t631-ADVSPD W4), so its rate IS the pinned period.
// CONTRACT (call only when now-*last >= period): advances *last by n*period
// (REMAINDER CARRIED, so the average rate equals the period whatever the
// paint-grid phase) and returns the tick count n = floor(elapsed/period),
// CAPPED AT 2. Carry can never overshoot `now` (n = floor(elapsed/period)
// => *last + n*period <= now), so the unsigned stamp never wraps. CAP: the
// vendor never catches up after a stall (its pass rate IS the rate — a
// stalled vendor simply loses that motion), so elapsed beyond 2 periods is
// a STALL (window drag, debugger): run 2 ticks and reset the stamp to now,
// dropping the backlog instead of fast-forwarding for seconds.
inline int pumpTicks(unsigned int now, unsigned int* last, int period) {
    if (period <= 0) return 0;
    const unsigned int elapsed = now - *last;
    int n = int(elapsed / unsigned(period));
    if (n < 1) n = 1;  // the gate already proved n >= 1
    if (n > 2) { *last = now; return 2; }
    *last += unsigned(n) * unsigned(period);
    return n;
}

// Plays an FLC video 1:1 into a 640x480 window (docs/re/flc.md): palette +
// indices converted on the CPU to ARGB, uploaded per frame via a streaming
// texture, paced by the file's per-frame delay / header speed. Any key or
// quit event stops playback (decode continues harmlessly to EOF). Returns 0
// on clean finish/interrupt, 1 on load failure.
// `audio` (t388b, docs/re/audio.md §6): when set, the cited SUBTITLE.TXT
// cue table fires by frame number — DIGITALMUSIC TUNEID 6 at frame 20 and
// TUNEID 7 at 988 (intro00/intro01; TUNEID is 0-based into the vendor's
// 29-entry music.txt table, measured t440 audio.md §6.3a),
// FADEMUSIC VOLUME 100/80/60/30 at frames 966/971/976/981 (dip) and 127 at
// 988 (restore; file order puts the 127 line before the TUNEID-7 block, so
// volume is restored before the tune switch). The ±1 base of FRAMENUMBER is
// not statically pinned; cues fire at index == N-1 (one 71 ms frame of
// possible slack, named not guessed). Null audio = silent.
int playIntro(const std::string& flicPath, int maxFrames,
              AudioEngine* audio = nullptr);
}  // namespace ascend::ui
