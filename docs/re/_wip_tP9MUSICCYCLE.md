# tP9-MUSICCYCLE — does the vendor ADVANCE the music tune in-game? (WIP)

Task (STATE NEXT ACTION, queue Q8): the original cycled songs in-game; the port
plays theme00 only (`audio.h:77` `playMusic() = playTune(0)`, the sole in-game
music call; `ui.cpp:8180` cue table is movie-only). Find whether the vendor has
a tune-ADVANCE driver (timer / callback / poll of a playing-flag) and what the
tune ORDER is.

EVIDENCE-ROLE LAW (D46) applies: a tune-advance RESOLVER without a witnessed
TRIGGER does not license porting a cycle.

Prior banked facts this builds on (docs/re/audio.md §3.3, §3.4, §6.3a;
_wip_t440.md F1-F4; REFUTED-ROUTES R-t440):
* music.txt loader = FUN_00020fd4 (unique caller FUN_0007b7d7); 29 tracks;
  table order 0..4 theme00..04, 5 victory, 6/7 intro00/01, 8..28 race00..race20.
* Tune table: obj + 0x37a + tuneid*28, ZERO-based, bound WORD[obj+0x6fa]==29.
  Audio object runtime linear 0x2ba638 == DS 0x78638.
* Static selector DAT_00010ba0 has exactly ONE writer (0x21309) and reads 0 in
  every banked save; the "race->theme table" hypothesis is REFUTED (R-t440).
* OQ-022: the DIGITALMUSIC span-check engine (0x598fc/0x59c70) is INACTIVE in
  captured states. That verdict covers that ENGINE only, NOT a cycling driver.

MEASUREMENT VEHICLE: scripts/tP9MUSICCYCLE_census.py (new this iteration) reads
the tune state out of banked save states; its bias selftest (OQ-014 item table
at DS 0x73e40 decodes IND@0=1 / REQUIRES@+5=0xFF) passes in every save, so the
coordinate law linear = 0x242000 + ds_off, member offset = linear + H holds for
the words below — including high BSS offsets.

## F1 — the ledger row's "0x4f9bc mute word" is wrong: it is STOP-TUNE
0x4f9bc is a function, not data (scripts/t442_disasm.py):
```
4f9bc: push ebx/ecx/edx/esi ; mov esi,eax
4f9c2: cmp dword [eax+0x227], -1
4f9c9: jne 0x4fa0a                     ; nothing open -> return
4f9cb: mov ebx,[eax+0x358]             ; driver handle
4f9d2: mov dword [eax+0x227], 0
4f9dc: call 0x686cf                    ; stop playback(handle)
```
ROLE: RESOLVER (stop the playing tune). Field law: **[obj+0x227] == -1 means a
tune is open/playing** — 0x4f99b stores -1 when FUN_0004f86c starts a tune,
0x4f9bc stores 0 on stop. That field is the pollable "playing" flag the task
asked about. Callers of 0x4f9bc (rel32 scan, exhaustive): 0x2ee61 (subtitle
DIGITALMUSIC-family verb), 0x2f342, 0x2f3ee, 0x4f8ea (inside the play fn, before
starting a new tune), 0x4fafd (inside the stream service 0x4fa54), 0x54ce3 (the
pump's own stop leg, F2).

## F2 — the pump's music block, fully mapped (static, cited)
Block inside FUN_00054650, the per-main-loop-pass core pump (reached once per
pass from 0x217b3 — banked docs/re/flowmap-eventpopup.md:36, docs/re/ships.md
:1801 `mov eax,0x7a35c; call 0x54650`). Verified instruction-by-instruction via
Ghidra disassemble_bytes 0x54bf4..0x54c8f plus t442_disasm 0x54b30..0x54d20:

TRIGGER  0x54ba8, reached unconditionally every pump pass (the 0x54b79 block
         above falls through to it; no jump bypasses it).
PREDICATES (all must hold to start a tune):
  0x54ba8  cmp [DS 0x7885b],-1 ; jne 0x54cbb        obj+0x223 == -1
  0x54bb5  cmp [DS 0x78863],0  ; jne 0x54cbb        obj+0x22b == 0 (device ready;
                                                   same field 0x4f87a guards)
  0x54bc3  cmp [DS 0x7885f],0  ; jne 0x54c88        obj+0x227 == 0 == NO tune open
  0x54bd0  eax = [core+0x4226]>>16 (state id, ships.md S56); cmp 7 / 0xd / 6 ->
           je 0x54c88: NO tune starts in states 6, 7, 13
  0x54bf4  explicit-request leg: eax = [DS 0x6a52]>>16; if eax == -1 -> 0x54c2b;
           else guard [eax*28 + DS 0x789ca] != 0 then si = WORD [DS 0x6a54]
           and 0x54c25 [DS 0x6a58] = 0 (starts a volume ramp: 0x54c88..0x54cb1
           ramps [0x6a58] and kills the tune at 0x64 = 100 with 0x4f9bc)
  0x54c2b  si != -1 -> play si
RESOLVER 0x54c74/0x54c7c  mov eax,0x78638 ; movsx edx,si ; call 0x4f86c
         0x54c81  mov WORD [DS 0x89604], si
AUTO-PICK ORDER LAW (0x54c33..0x54c72, the leg the pump takes when no explicit
request is armed):
  0x54c33 eax = [DS 0x89602] >> 16      (== WORD [DS 0x89604], same dword)
  0x54c3b cmp eax,-1 ; jne 0x54c44
  0x54c40 esi = 0                        (never-played sentinel -> tune 0)
  0x54c44 eax = [DS 0xa2044]             tick counter (TICK LAW: fn 0x53d84
                                         `inc [0xa2044]` sole increment site,
                                         docs/re/research.md:711)
  0x54c49 edx = [DS 0x484ec]             last mouse X (MEASURED mouse-X, not a
                                         turn counter: _wip_t310.md:94)
  0x54c4f ecx = 5 ; (tick + mouseX) / 5 -> remainder
  0x54c5a ax  = WORD [DS 0x89604]        last tune
  0x54c60 esi = remainder                candidate
  0x54c62 cmp dx,ax ; jne 0x54c74        candidate != last -> play it
  0x54c67 esi = (last + 1) mod 5         candidate == last -> take the next
=> ORDER LAW (static): pool = indices 0..4 == music.txt theme00..theme04,
   candidate = (tick + mouse-X) / 5 mod 5 with a no-immediate-repeat fallback.
   NOT a rotation, NOT a timer: a modulo of the frame tick plus the mouse X.

## F3 — MEASURED: the vendor's in-game tune DOES change (1304 saves)
scripts/tP9MUSICCYCLE_census.py over 1304 banked saves (work/r1/bank-*/** +
work/r1/playcap/save), tune id WORD[obj+0x6fc] decoded through each save's OWN
loaded table (obj+0x37a + id*28):

    id 0 data\theme00.raw  saves 584   id 3 data\theme03.raw  saves 302
    id 1 data\theme01.raw  saves  72   id 4 data\theme04.raw  saves 802
    id 2 data\theme02.raw  saves 149   id 19 data\race11.raw  saves 120

Six distinct tunes, every id inside the 0..28 table bound; id 19 == race11.raw
sits exactly on the +8 race-offset law the window handlers use (F5). The user's
"the original cycled songs" premise is therefore MEASURED, not recollection.
Live-ring detail (work/r1/playcap/save, mtime order): 4 -> 3 -> 2 within ~30 s
of wall time, i.e. the tune changes far faster than any theme's length.

## F4 — MEASURED: the F2 pump is NOT what changed the tune
WORD[DS 0x89604] — the pump's own last-tune word, whose ONLY writer in the
whole image is 0x54c82 (byte-pattern scan for disp32 `04 96 08 00` over
work/ascend_restored.bin: exactly two refs, the read at 0x54c5c and that write)
— reads **0 in 1304 / 1304 saves**, including the 802 saves whose current tune
is 4 and the live-ring saves whose tune moved 4->3->2. The 16 bytes at
DS 0x89600..0x8960f read 0 in every save (BSS: DS 0x89604 is past the data
object's file part — payload offset 0x82bb0+0x89604 > image size 0x8cc83 — so it
zero-inits; this CORRECTS a mid-iteration draft claim of a 0xffff init, which
belongs to DS 0x6a50/0x6a54 instead).
READ THE EVIDENCE CAREFULLY: because the BSS init of 0x89604 is 0, "0 in every
save" proves the pump NEVER PLAYED A NON-ZERO TUNE; it cannot distinguish
"never ran" from "ran once and played tune 0". What it does prove is that the
1216 saves holding a non-zero tune (1,2,3,4,19) were NOT produced by the pump's
play leg, and that the pump never once advanced the tune in captured play.
Corollary predicate evidence: obj+0x227 ("tune open") reads -1 in 1184/1304
saves and 0 only in the 120 race11 saves; the pump can only start a tune when
0x227 == 0, and a tune that never stops never re-arms it (F7: no song-end
detector exists).
SECOND STATIC CONSEQUENCE of the zero init: the pump's "never played yet ->
play tune 0" branch at 0x54c3b/0x54c40 tests [DS 0x89602]>>16 == -1. The only
writer anywhere is 0x54c82 (`mov WORD [0x89604],si` — the HIGH half of that
dword); no code writes 0x89602's low half (zero absolute refs to 0x89602 in the
whole image) and BSS inits it to 0, not -1. So the sentinel branch is
UNREACHABLE in practice and the pump always takes the modulo branch 0x54c44.
VERDICT [measured]: the pump never advanced the tune in any captured state; the
tune changes the player hears come from another caller of FUN_0004f86c. The
static pump is a REAL but DORMANT code path in every captured configuration —
citing it as the cycling mechanism would be exactly the D46 failure mode (a
RESOLVER plus a static predicate chain standing in for a witnessed trigger).

## F5 — every writer of the current-tune field, and the pump's inert request leg
Writers of WORD[obj+0x6fc] (disp32 `fc 06 00 00` mod=10 scan, whole image):
0x4f9ab (inside FUN_0004f86c play, `mov WORD [esi+0x6fc],di`) and 0x4fa33
(inside FUN_0004fa10, `mov WORD [eax+0x6fc],0`). FUN_0004fa10 has ZERO callers
(rel32 scan and disp32 scan `10 fa 04 00` both empty) => DEAD. So every tune
change recorded in a save went through FUN_0004f86c.
Callers of FUN_0004f86c — Ghidra xrefs (6) and an independent rel32 scan (7)
agree on the set:
  0x2ee4b  subtitle-script DIGITALMUSIC verb (banked t388b: type 0x1e ->
           0x2ee3b, tune id from the record's +0x208; subtitle.txt has exactly 2
           DIGITALMUSIC lines, both `DIGITALMUSIC 16`) — MOVIE path.
  0x26f60  window msg handler; tune = BYTE[DS:0x12e17 + idx*494] + 8,
           idx = BYTE [DS:0x89325] (0x26ee7/0x26ef3/0x26f36..0x26f60)
  0x2b459  window msg handler 0x2b414, msg-id arms dx==1 / dx==2; same table law
           with idx = BYTE [DS:0x7458e], then tail-calls 0x336b4
  0x2bf60  window msg handler 0x2bee0 (`cmp dx,1 / jne` — plays on msg 1); same
           table law, idx = BYTE [DS:0x89325]
  0x5a85b  window handler gated on the window class word [esi+0xbf] == 4, tune
           from the window vtable result (edx = bx)
  0x4fa49  inside DEAD FUN_0004fa10
  0x54c7c  the F2 pump (the only caller that also writes 0x89604)
The three window handlers' `+ 8` law matches music.txt order (8 == race00), so
they are the RACE-THEME path — consistent with the measured id 19 == race11 in
120 saves, all of them at state id 13, the one state the pump's own gate (F2,
0x54bd0) excludes. The per-index tables at DS:0x12e17 (stride 494) read 27/28
in the captured saves, which would ask for race19/race20 — no save holds such a
tune id, so those handlers are NOT the writers of the observed changes either.
The pump's request leg is inert in every measured save: WORD[DS 0x6a52] == 0
and guard [DS 0x789ca] == 0 in 1304/1304, so 0x54c17 always jumps to 0x54c2b
with si = -1 -> auto-pick. Note on the request word itself: the byte pattern
`54 6a 00 00` occurs EXACTLY ONCE in the whole image (the pump's read at
0x54c1e), yet WORD[DS 0x6a54] equals the current tune id in 1240/1304 saves
(the 64 exceptions are the race11 saves, where it reads 4). So a writer exists
that is NOT an absolute-address store — computed/base-relative addressing, a
block copy, or a data-driven table holding runtime-linear addresses. NOT yet
found; named as the open seam in F6.
NEARBY CONTEXT (not a finding): [DS 0x6a50] is read at 0x1b748, 0x1d944, 0x52e03
as an index into a 20-byte-stride table at DS 0x7a360 with a null assert
(0x2a428), and written once at 0x596a5 (`mov [0x6a50],eax`, eax = [edx+0x21],
inside FUN_000575e4 next to the 'COSW' string at payload 0x85d7e) — a
load/config-time writer. [DS 0x89600] (the pump's last-tune dword) is READ at
0x1e6c4 and 0x52e91 with the same *20 table law, so that dword serves consumers
outside the pump.

## F6 — EVIDENCE-ROLE VERDICT: the row STAYS OPEN, no port
* The tune-advance ORDER law (F2 auto-pick: (tick + mouse-X)/5 mod 5, pool
  theme00..04, no-immediate-repeat) is fully cited, but its RESOLVER is provably
  DORMANT in all 1304 captured states (F4).
* The tune changes the player actually hears are real (F3) but their TRIGGER is
  UNATTRIBUTED: they cannot be the pump, and among the five live callers of
  FUN_0004f86c none is yet tied to a witnessed input edge or event.
* Therefore, per the EVIDENCE-ROLE LAW, the port MUST KEEP playing theme00.
  Adding a cycle now would invent a trigger — precisely the d665f08f failure.
  TRIGGER: UNKNOWN. OQ-P9MUSICCYCLE stays OPEN with this honest negative.

NEXT STEP (named, static-first, cheap): attribute the tune-change trigger.
(1) Read the stop path — who makes obj+0x227 become 0: callers of 0x4f9bc at
0x2f342 and 0x2f3ee (not yet read), and whether either is a song-END poll rather
than a screen change. If a song-end poll exists, the pump's 0x227==0 predicate
becomes reachable and the F2 order law becomes portable.
(2) Attribute 0x26f60 / 0x2b414 / 0x2bee0 / 0x5a85b to their windows: each is a
message handler reached through a window vtable (0x2b3c1/0x2b3f0/0x2bec2 store
class vtables 0x5af0/0x5ad8); cross-reference windows.txt records and read the
msg-id arms (dx==1 vs dx==2) against the banked message-id law.
(3) Extend scripts/tP9MUSICCYCLE_census.py to log the core state id per save
(dword at DS 0x7c582 == core base DS 0x7a35c + 0x4226, read DIRECTLY — the pump
loads the address 0x7a35c, it is not a pointer deref) next to each tune
transition, so a change can be tied to a screen. Measured already: the live-ring
saves all read state 0 while the tune moved 4->3->2, and the bank corpus shows
every theme tune at state 1 (galaxy map) as well as 0/10/15/16/17 — so a
screen-change trigger is NOT excluded and is the leading candidate.
Only after a TRIGGER is witnessed does the cycle become portable.

## F7 — NO SONG-END POLL EXISTS: the pump's re-arm condition is only reachable
## from movie/subtitle stop paths (closes F6 NEXT-STEP item 1, static)
All six callers of the stop-tune helper 0x4f9bc (F1) were read (t442_disasm):
  0x2ee61  subtitle-script verb (the t388b 0x2ee3b DIGITALMUSIC-family dispatch)
  0x2f342  subtitle-script handler (0x2f2ce block: resets [esi+0x247]/[esi+0x9f7],
           calls 0x64e76, then `mov eax,0x78638 / call 0x4f9bc` at 0x2f342, then
           0x336b4 and a 0x56ad4 state call on the failure branch) — a MOVIE
           teardown, not a song-end detector.
  0x2f3ee  the tail of a 64-iteration volume loop (`0x2f3a6..0x2f3e2`:
           `call 0x2ff94` per channel then `call 0x4feec` set-volume per
           channel, cx counting to 0x40) followed by `mov eax,0x78638 /
           mov ebx,0x300 / call 0x4f9bc` — a movie volume ramp then STOP.
  0x4f8ea  inside FUN_0004f86c itself (stop the old tune before starting a new)
  0x4fafd  inside FUN_0004fa54 (the streaming service), whose ONLY caller is
           0x54cec — the pump's own else-leg (see below)
  0x54ce3  the pump's own stop leg
CONCLUSION: there is NO song-completion detector anywhere in the image. The
pump's re-arm predicate obj+0x227 == 0 becomes true only when a subtitle/movie
path stops the tune, or when the pump's own all-equal leg stops it:
```
0x54cc5 edi=[0x7885b] ; cmp ebx(-1),edi ; cmp edi,[0x7885f] ; cmp [0x7885f],[0x78863]
0x54ce1 all three equal -> call 0x4f9bc (stop)
0x54cea otherwise       -> call 0x4fa54 (stream service)
0x54cf1 esi=[0xa2044]-[0xa2020] ; cmp esi,3 ; jb 0x54cc5   (repeat until 3 ticks)
```
Measured corollary consistent with this: obj+0x227 == 0 (not playing) in ONLY
the 120 race11 saves (state id 13 — the one state the pump's own 0x54bd0 gate
excludes), and -1 (playing) in the other 1184. So in captured play the tune is
started once and never re-armed by the pump.

## F8 — CORRECTION + CONFIRMATION: the pump's request leg is inert 1304/1304
F5 first read WORD [DS 0x6a52]; the pump actually reads `[DS 0x6a52]>>16`, i.e.
the WORD at **DS 0x6a56**. Re-measured with the correct width over all 1304
saves: [DS 0x6a56] == 0 and the guard [[0]*28 + DS 0x789ca] == 0 in EVERY save
(ramp [DS 0x6a58] == -1 in every save = ramp idle). So the explicit-request leg
0x54bf4 -> 0x54c17 always falls through to the auto-pick leg with si = -1, in
every captured state. The conclusion in F6 is unchanged by the correction.
Corpus table (cur tune, [0x6a50] dword, [0x6a52] w, [0x6a56] req, [0x6a54] tune,
[0x6a58] ramp, guard[req], saves):
    4  9 0 0 4 -1  0   466      0  9 0 0 0 -1  0   284
    3  9 0 0 3 -1  0   248     19  9 0 0 4 -1  0   120
    2  9 0 0 2 -1  0    74      1  9 0 0 1 -1  0    72
    0  9 0 0 0 -1 -1    40
Note [DS 0x6a50] == 9 in every save (the same value the load-time writer 0x596a5
stores), and [DS 0x6a54] mirrors the current tune in 1240/1304 — a writer with
no absolute-address store site in the image remains UNFOUND (F5 seam).

## F9 — CORRECTION OF F4/F5/F8: the pump is NOT dormant. A coordinate-notation
## bug made its last-tune word look like an always-zero BSS hole.
**F4, F5's "unfindable writer" seam, F8's "request leg inert because 0x89602
has no writer", and the part of F7 that rested on F4 are REFUTED.** The pump
FUN_00054650's music block IS the writer of the in-game tune.

THE BUG (mechanism, cited). `work/ascend_restored.bin` carries data-segment
immediates in TWO notations, and the runtime bytes are the only discriminator:
  * `scripts/r1_restore_sites.py` rewrites a loader-relocated data immediate to
    payload-file-offset notation `rv - P0`. For a data target at DS 0x6a54 that
    is `0x248a52 - 0x1bf450 = 0x89602` (payload 0x82bb0 <-> DS 0).
  * `scripts/tP9MUSICCYCLE_census.py`'s mapping was
    `linear = a if a >= 0x100000 else DS + a`, so it read the restored image's
    `0x89604` as guest linear `0x242000 + 0x89604 = 0x2cb604` — a BSS hole that
    is zero in every save. Correct decode: DS = 0x89604 - 0x82bb0 = **0x6a54**.
  * AMBIGUITY WARNING for future readers: DS offsets legitimately run past
    0x82bb0 (the pump's own tick counter is DS 0xa2044, runtime 0x2e4044), so a
    restored-image value >= 0x82bb0 cannot be classified from its value alone.
    RULE: take data immediates from the RUNTIME code bytes (a relocated site
    reads >= 0x242000 -> DS = v - 0x242000; an unrelocated site reads < 0x82bb0
    -> DS = v). `scripts/tP9MUSIC2_runtime_disasm.py` does this.
PROOF, runtime bytes of live-ring save 55.sav (P0 0x1bf450, H 0x88, anchored on
the window-class vtable at DS 0x5af0 entry0 == P0+0x2b3cc, entry1 selftest):
    0x54bf4 runtime `mov eax,[0x248a52]`  restored `mov eax,[0x6a52]` (unrelocated)
    0x54c33 runtime `mov eax,[0x248a52]`  restored `mov eax,[0x89602]` (REWRITTEN)
    0x54c5a runtime `mov ax, [0x248a54]`  restored `mov ax, [0x89604]` (REWRITTEN)
    0x54c81 runtime `mov [0x248a54],si`   restored `mov [0x89604],si` (REWRITTEN)
    0x54c44 runtime `mov eax,[0x2e4044]`  restored `mov eax,[0xa2044]` (unrelocated)
One and the same address DS 0x6a54 appears as 0x6a54 at 0x54c1e and as 0x89604
at 0x54c5a/0x54c81 in the restored image. F5's byte-pattern scan for
`54 6a 00 00` therefore found "exactly one" reference (the unrelocated one) and
concluded a hidden writer existed. There is no hidden writer.

WRITER CENSUS ON RUNTIME CODE BYTES (scripts/tP9MUSIC2_writer_census.py, decodes
both notations, whole obj0 code range 0x14bb0..0x82bb0):
    DS 0x6a54 pump last-tune : 3 refs, EXACTLY ONE STORE -> 0x54c81 (the pump,
                               immediately after its play call 0x54c7c)
    DS 0x6a52 pump request   : 2 refs, 0 stores (0x54bf4, 0x54c33)
    DS 0x6a58 volume ramp    : 5 refs (0x54c25/0x54c99/0x54cb1 stores)
    DS 0x7885b obj+0x223     : 0x54ba8 cmp, 0x54cc5 load
    DS 0x7885f obj+0x227     : 0x54bc3 cmp, 0x54ccf load
    DS 0x78863 obj+0x22b     : 0x54bb5 load, 0x54cd9 cmp,
                               ** 0x54e16 `not dword [0x2ba863]` ** (new writer)
    DS 0x78843 obj+0x20b     : 0x212cb cmp, 0x2ee72 cmp
(base-relative writers such as 0x4f9d2's `mov [eax+0x227],0` are invisible to an
absolute-address census by construction; F1 already enumerates them.)

MEASURED ATTRIBUTION (scripts/tP9MUSIC2_census_fixed.py +
scripts/tP9MUSIC2_rearm_census.py, 1304 saves, bias selftest PASS in all):
  * DS 0x6a54 == obj+0x6fc (current tune) in **1184/1304** saves. The 120
    mismatches are EXACTLY the 120 state-id-13 race11 saves (cur=19, last=4,
    obj+0x227=0) — the one state the pump's own gate 0x54bd0 excludes, which is
    the race-theme window-handler path. 1184/1184 agreement outside state 13.
  * Tune pool: theme00 162, theme01 52, theme02 34, theme03 117, theme04 237
    (= the pump's mod-5 pool) + race11 60 (the window-handler `table+8` path).
  * Pump gate fields: (obj+0x223, +0x227, +0x22b) == (-1,-1,0) in 1184 saves
    and (-1,0,0) in the 120 state-13 saves. So gate 0x54ba8 (0x223==-1) PASSES
    in 1304/1304, gate 0x54bb5 (0x22b==0) PASSES in 1304/1304, and gate
    0x54bc3 (0x227==0) is the only blocking predicate.
  * Request leg: DS 0x6a52>>16 == 0 and guard [DS 0x789ca] == 0 in the corpus
    (1144 saves all-zero guard words) -> the pump always takes the AUTO-PICK leg
    0x54c33..0x54c72. F8's conclusion survives; its reasoning is now correct.
  * Stream service guard obj+0x20b == -1 in **1304/1304** saves, so 0x4fa69's
    early exit does NOT fire, and the pump's 0x54cc5 all-equal test fails
    (0x22b == 0 != 0x227 == -1) so every pump pass takes 0x54cea ->
    **call 0x4fa54, the stream service**. F7's "no song-end poll exists" was
    wrong for the same reason as F4: it only examined the all-equal STOP leg.
    The service reads the stream (0x69065 position, 0x20b44 buffered read),
    and on a zero-length read (0x4faee `test eax,eax` -> 0x4faf0..0x4faf6) it
    calls 0x4f9bc at 0x4fafd == STOP, which stores obj+0x227 = 0 and thereby
    RE-ARMS the pump's play leg. Measured stream bookkeeping: obj+0x22f (len)
    == 51200 and obj+0x233 (pos) == 51200 in 1142/1304 saves (pos consumed),
    obj+0x234 format word 200 / 0x1000008 variants.

WHAT IS NOW ESTABLISHED vs STILL OPEN (EVIDENCE-ROLE LAW D46):
  TRIGGER   the pump itself: FUN_00054650 is reached unconditionally once per
            main-loop pass from 0x217b3 (banked docs/re/flowmap-eventpopup.md:36,
            docs/re/ships.md:1801). No player input is involved; the vendor's
            music cycle is a background pump, not a button.
  PREDICATE 0x54ba8 / 0x54bb5 measured PASSING 1304/1304; 0x54bd0 state gate
            measured (the only excluded state in the corpus, 13, is exactly the
            corpus's non-pump tune); 0x54bc3 (obj+0x227 == 0) is the re-arm gate.
  RESOLVER  0x54c7c play + 0x54c81 store DS 0x6a54 — proven to be the writer of
            the tune the saves record (1184/1184 outside state 13).
  ORDER LAW (static, cited): candidate = ([DS 0xa2044]tick + [DS 0x484ec]mouseX)/5
            mod 5 over theme00..theme04, with `(last+1) mod 5` when the
            candidate equals last; no immediate repeat (measured: 0 immediate
            repeats in 65 tune transitions).
  STILL OPEN (the only real seam): the RE-ARM EDGE — which code path stores
            obj+0x227 = 0 during normal in-game play. The stop helper 0x4f9bc
            has six callers (F7); the pump's own all-equal leg never fires
            (measured), the three subtitle/movie callers are movie paths, and
            0x4f8ea is inside the play function (stop-then-start, cannot be the
            first edge). Two candidates remain: the stream service's EOF stop at
            0x4fafd, and the newly-found `not dword [obj+0x22b]` at 0x54e16
            which can make the three fields all-equal and fire 0x54ce3.
            A BPLM write-watchpoint on guest-linear **0x248a54** (pump last-tune)
            and on obj+0x227 in one short live session names the writer and
            captures the chosen-tune sequence directly. Until that witness
            exists the row stays OPEN and the port keeps playMusic() =
            playTune(0).
  ORDER LAW NOT MEASURED: the mod-5 prediction evaluated at SAVE time matches
            only 33/83 tune transitions, which is expected (tick and mouse-X are
            sampled minutes-to-hours after the play, not at it) and is NOT
            evidence against the law — but it means the law is static-cited
            only. The same watchpoint session settles it.

## F10 — PROBE (2) CLOSED, with a second instance of the same notation bug:
## the race-theme handler IS attributed (120/120), and it is 0x26f60's, not
## 0x2b414's / 0x2bee0's.
F5 read the three window handlers' index byte as DS 0x89325 / DS 0x7458e off the
restored image. Runtime bytes (scripts/tP9MUSIC2_runtime_disasm.py method) show:
    0x2b42f runtime `mov dl,[0x2b658e]`  == DS 0x7458e   (unrelocated in image)
    0x2bf36 runtime `mov dl,[0x2b658e]`  == DS 0x7458e
    0x26f36 runtime `mov dl,[0x248775]`  == DS **0x6775** (image showed 0x89325)
    0x26f29 runtime `mov cl,[0x248775]`  == DS 0x6775
    all three read the table at runtime 0x254e17 == DS 0x12e17, stride 494
    (0x1ee), tune = BYTE[table + idx*494] + 8.
MEASURED over 1304 saves (runtime-decoded index bytes):
    idx[DS 0x6775] == 2 and BYTE[table+2*494]+8 == 19 in 120/120 state-13 saves,
    and cur == 19 == race11.raw in those same 120 saves -> **handler 0x26f60 is
    the writer of the race-theme tune, 120/120 agreement.**
    idx[DS 0x7458e] == 0 everywhere, table[0]+8 == 27, and cur == 27 in ZERO
    saves -> handlers 0x2b414 and 0x2bee0 (both keyed on 0x7458e) never fired in
    any captured save. Their F5 attribution was an artifact of the wrong index byte.
    Non-state-13 saves hold cur in {0,1,2,3,4} only (the pump's mod-5 pool),
    never 8..28. So the corpus splits cleanly: 1184 pump saves + 120 race-theme
    saves, and every tune change in the corpus is now attributed to a named
    caller of FUN_0004f86c.
Window attribution of 0x26f60 remains open in the windows.txt sense (which
screen), but the EVIDENCE-ROLE requirement is met by the measurement: the tune
value equals that handler's own table law in 120/120 saves where it is the only
caller whose law can produce it (the pump cannot produce >= 8: its candidate is
`(tick+mouseX)/5 mod 5`, and 0x5a85b needs window class word [esi+0xbf]==4).
Handler 0x5a85b (window class 4, tune from a vtable result): zero static u32
references to 0x5a6df..0x5a8c0 anywhere in the image AND zero runtime u32
pointers into that range in a live save -> no dispatch table reaches it in
captured play; treated as unreached, not as a candidate.

## F11 — the re-arm edge, narrowed to one unwitnessed link (still OPEN)
Full static chain, all runtime-decoded:
  pump 0x54cbb: the three fields are never all-equal in the corpus
  ((-1,-1,0) 1184 saves, (-1,0,0) 120) so the pump's own stop leg 0x54ce3 never
  fires; every pass takes 0x54cea -> call 0x4fa54 (stream service; sole caller,
  rel32-verified). 0x4fa54's guards [obj+0x22b]==-1 and [obj+0x20b]==0 both FAIL
  to exit (measured 0x20b == -1 in 1304/1304, 0x22b == 0 in 1304/1304), so the
  service runs its body: 0x69065 position, buffer length 0x22f == 51200, position
  0x233, read via 0x20b44, and **on a zero-length read (0x4faee `test eax,eax`
  -> 0x4faf0/0x4faf6) it calls 0x4f9bc at 0x4fafd == STOP**, which stores
  obj+0x227 = 0 (0x4f9d2) and thereby re-arms the pump's play gate 0x54bc3.
  The chain is therefore COMPLETE statically: pump pass -> service -> EOF ->
  stop -> 0x227=0 -> next pump pass plays the mod-5 candidate.
WHY IT IS STILL NOT WITNESSED: every one of the 20 live-ring saves (10 s cadence)
reads 0x227 == -1 and 0x233 == 0x22f == 51200, and the tune still changed
(3 -> 2 between 53.sav/54.sav, tick 13698404 -> 13699358). A 10 s sampler cannot
see a stop that lasts one pump pass (~33 ms at the measured 29.25 passes/s); the
position field reads 51200 both before and after the play. Naming the writer of
obj+0x227 = 0 during in-game play therefore needs a DEBUGGER WATCHPOINT, not
more save scans: BPLM write-watch on guest-linear 0x248a54 (pump last-tune, the
play witness) AND on obj+0x227 (0x2ba85f runtime / DS 0x7885f), one short
unsupervised session, per docs/re/dosbox-debugger.md (scripts/r290_poke_session.py
skeleton). Candidate writers of obj+0x227 = 0 enumerated over the whole runtime
code image (base-relative census, this iteration): 0x4ee65 (audio-object reset,
reachable only from 0x4ee05), 0x4f9d2 (inside the stop helper 0x4f9bc), and the
stop helper's six callers (0x2ee61, 0x2f342, 0x2f3ee movie/subtitle; 0x4f8ea
inside the play fn; 0x4fafd the stream EOF; 0x54ce3 the pump's never-firing leg).
No rel32 caller and no runtime u32 pointer exists for 0x4f9bc, 0x4ee14, 0x4f86c
or 0x4fa54 outside the ones already named, so the list is closed.

## F12 — HARNESS DEFECT AND ITS BLAST RADIUS (fix before trusting any future
## disp32 census that mixes notations)
scripts/tP9MUSICCYCLE_census.py mapped every restored-image immediate < 0x100000
as guest linear DS + a. For a value >= 0x82bb0 that came from r1_restore_sites.py's
payload-offset rewrite, that mapping is WRONG by 0x82bb0 - it lands in a BSS hole
and reads zero. Symptom shape to watch for: "field is 0 in N/N saves AND no
absolute writer exists" -- both halves of that pair are the same bug. The fix is
to decode data immediates from the save's runtime code bytes
(scripts/tP9MUSIC2_runtime_disasm.py), or to subtract 0x82bb0 from any restored
value >= 0x82bb0 that the runtime bytes show as >= 0x242000.
Scripts written this iteration (all runtime-byte based, notation-safe):
scripts/tP9MUSIC2_runtime_disasm.py (disassembles the pump from a save and
censuses absolute refs by decoded DS), scripts/tP9MUSIC2_writer_census.py
(writer census over the runtime code image for a DS target set),
scripts/tP9MUSIC2_census_fixed.py and scripts/tP9MUSIC2_rearm_census.py
(save-side census with the corrected DS 0x6a54).
Scripts NOT re-verified this iteration (they read the restored image for other
targets; their conclusions stand only if their target immediates were not
rewritten -- re-check any that reports an all-zero field with no writer):
scripts/r1_t108_disp32_audit.py, scripts/r1_t86_write_census.py,
scripts/r1_t107_writers_full.py, scripts/r1_t106_writers.py,
scripts/r1_0x54_writer_sweep.py.

## F13 — BLOCK-COPY HYPOTHESIS FOR THE 0x6a54 WRITER: CLOSED NEGATIVE
## (2026-12-21, same iteration, follow-up to the late background output of
## scripts/tP9MUSIC2_w6a54.py, which listed rep movsd/stosd sites and exposed
## that the writer census enumerated only absolute and SIB base-relative
## STORES, never a block copy reaching DS 0x6a54 through edi).
Method: decode the pristine payload code range 0x44d0..0x9b000 with
skip-on-failure (capstone 5 folds the rep prefix into the mnemonic, so
`mnemonic == "rep"` matches NOTHING — a first attempt reported "0 block-move
sites" and was a filter artifact, NOT a finding; the correct filter is
`re.search(r'\brep\b', mnemonic + ' ' + op_str)`). 184700 insns decoded,
164 rep block-move sites.
Result: exactly ONE rep block site loads edi from an immediate in the DS
neighbourhood — 0x5bdb8 `rep movsd es:[edi],[esi]` with 0x5bdae `mov edi,
0x6a78` and 0x5bdb3 `mov ecx, 0xd`, cld, forward: destination
[0x6a78, 0x6a78 + 13*4) = [0x6a78, 0x6aac), which does NOT overlap 0x6a54.
No other rep site has an immediate-resolvable edi in 0x6a00..0x6a80.
Corroboration on the PRISTINE image (the correct image for this question —
it carries no relocation rewriting, so DS notation is uniform): every
any-form reference resolving into DS 0x6a40..0x6a60 is one of 22 sites, and
the ONLY store to [0x6a54] among them is 0x54c81 `mov word ptr [0x6a54], si`
— the pump. Neighbours for orientation: reads at 0x1b748/0x1d944/0x1e6c2/
0x52e03/0x52e92 [0x6a50]; stores at 0x3580a [0x6a60], 0x596a5 [0x6a50];
0x55463 `mov edi,[0x6a5c]` is a register load FROM 0x6a5c, not a block-copy
destination.
RESIDUAL, stated not glossed: computed addressing (a base register whose
value is loaded elsewhere and lands in 0x6a54) is NOT excluded statically —
that needs value-set analysis or a debugger watchpoint, which is what the
queued tNOTATION-1-AUDIT / live-watch next action is for. "Sole writer" is
therefore asserted for absolute-notation stores and immediate-destination
block copies, which is the strongest form the static evidence supports.
