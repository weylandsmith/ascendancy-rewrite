# Audio — vendor formats and the P5b scope [codec settled; rates partly open]

Implementation: `rewrite/src/formats/voc.{h,cpp}` (pure parsing, in
ascend_core, unit-tested) + `rewrite/src/ui/audio.{h,cpp}` (SDL2_mixer,
2.8.1 on this host). Manifests: extracted/ascend00/{soundfx,music}.txt.

## 1. soundfx.txt [verified line-by-line]

`extracted/ascend00/soundfx.txt` (CRLF): 3 header lines `2 10000`,
`3 45000`, `1 65000`; then the literal count `86`; then 86 sample names
(bare, no extension, mixed case, `shield` listed twice). All 86 names match
a file `<name>.voc` in extracted/ascend01/data/ case-insensitively.
The header-pair semantics are UNKNOWN (OQ-018) — nothing consumes them.

## 2. The vendor "VOC" container (15 files) [verified on all 15]

Magic `Creative Voice File\0` (bytes 0..19), then NON-STANDARD layout —
standard VOC block chains parse to zero blocks, so treat as vendor-specific:

```
off  size  meaning                    (bang01.voc, filesize 41420)
0    19    "Creative Voice File" (NO NUL; byte 19 is 0x1A, byte 20 0x1A)
20   u16   version, always 26         26
22   u16   always 0x0114              276
24   u8    block type, always 0x1F    0x1F
25   u16   always 0x0911              2321   (meaning unknown, OQ-018)
27   u24   PAYLOAD-REGION length      41389 == filesize - 31 (all 15)
30   u32   SAMPLE RATE Hz             22050 (14 files) / 11025 (bullet.voc)
34   u8    bits per sample            8 (all 15)
35   u8    channels                   1 (14 files) / 2 (bullet.voc)
36   6     always zero                (unknown field, OQ-018)
42   ...   PCM 8-bit unsigned (0x80 = silence; first sample after the
           zeros is 0x80 on 14/15, 0xA4 on bullet)
last      always byte 0x00            (all .voc files)
```

Playback interpretation used by the rewrite: PCM = bytes 42..EOF−1,
format u8 unsigned at the header rate, 1 channel (bullet.voc's 2 is played
as-is via the header value). The u24 at 27 counts filesize−31, i.e. 11
bytes MORE than PCM(42..EOF) — recorded as an invariant, NOT reinterpreted;
if the vendor meaning turns out to shift PCM to 31 or 36, audio is a few
bytes of silence different and the probe pins whichever it is.

## 3. Headerless samples (77 .voc + all .raw) [verified: no header at all]

First bytes are PCM silence (0x80 region; 63/77 .voc start within ±4 of
0x80). Codec is uncompressed 8-bit unsigned PCM [inferred from the 15
headered files + identical byte character]. SAMPLE RATE AND CHANNEL COUNT
ARE NOT IN THE FILES [verified by exhaustive header search] — OQ-006
stays open pending exe-side audio init (R1-blocked). P5b DEFAULT:
22050 Hz mono, matching the 14-of-15 majority rate of headered SFX. An
FFT anti-alias check was run and is NOT decisive (music spectra are
bottom-heavy at either rate) — recorded so nobody re-tries it expecting
an answer.

### 3.1 Rate law MEASURED — OQ-006 CLOSED 2026-10-07 [verified, restored image]
The exe plays ALL audio (headered, headerless, music) at **22050 Hz mono**.
Chain in ascend_payload.bin (byte-identical to work/ascend_restored.bin):

- **0x4f690** `PUSH 0x5622` (=22050) / `PUSH ESI` / **0x4f696**
  `CALL 0x68816` — first audio-open site (inside the audio-config block
  that reads the setup word at [EBP+0x223], -1 = audio-off bail @0x4f669).
- **0x4f90b** `PUSH 0x5622` / `PUSH EBP` / **0x4f911** `CALL 0x68816` —
  second open site (same block, post-`FUN_0004f9bc` branch).
- **0x68816** wrapper (logging-guarded: call-count global 0xa2190, debug
  format strings at pool 0x40fb/0x407c — same wrapper shape at 0x685e0,
  0x68f6c) forwards arg2 verbatim at **0x68882** `CALL 0x6e000` — its
  ONLY call edge in the whole image (E8-scan).
- **0x6e000** rate setter: `MOV [EAX+0x3c], EDX` (arg2).
- Constructor default at **0x6df3e** `MOV dword [EAX+0x3c], 0x2b11`
  (=11025) — overwritten by both open sites at every startup; there is no
  path where a file header rewrites +0x3c (no imm32 write sites at
  disp8/disp32 0x3c outside these, C7-scan over the full code range).

So the 11025 header of bullet.voc is honoured by the FILE loader (formats
side, §2), while the DEVICE rate for everything else is the open-chain
constant 22050. Rewrite: `Mix_OpenAudio(22050, …)` (ui/audio.cpp:55) and
`Sample::rate = 22050` (formats/voc.cpp:30) now cite this chain; pin test
`audio_open_rate_measured_oq006` checks the exact bytes at 0x4f690,
0x4f90b, 0x6df3e. Channel count: the object exposes no channels field in
this chain (+0x40/+0x44 are buffer-size/volume plumbing set from globals at
0xa2570); vendor DOS audio is mono-by-convention, and the rewrite's stereo
mixer is a documented presentation choice — mono samples upmix
identically. OQ-018's soundfx.txt header pairs remain open.

## 4. music.txt [verified]

29 entries `data\<name>.raw`: theme00-04, victory, intro00-01, race00-20.
All 29 files exist: theme*/victory in ascend02/data, intro* in
ascend01/data, race* in ascend02/data. Sizes 0.44-8.2 MB headerless PCM
(= 20-371 s @22050 mono, 10-186 s if stereo; loop behaviour unknown).

## 5. P5b runtime scope (documented defaults; no fakery)

- `ui/audio.cpp`: opens SDL2_mixer (22050, stereo, 512), builds in-memory
  RIFF WAV wrappers around vendor PCM (Mix_LoadWAV_RW cannot read raw),
  loads ALL 86 manifest SFX + theme00 music; prints
  `audio ok: <n> sfx chunks, music <bytes> B` and exits non-zero on any
  load failure. `--audio` opts in; UI plays click08 on NEXT TURN, laser01
  on map click, bang01 when a new event line contains "captured" (names
  verbatim from soundfx.txt §1). `--mute` zeroes mixer volume.
### 2.1 Headered-VOC byte map MEASURED 2026-10-07 (closes OQ-018 VOC residue)
All 15 headered files (magic "Creative Voice File\0x1A" @0..19): ver@20 ==
0x1A; type@24 == 0x1F; **u16@25 == 0x0911 on 15/15** — the long-standing
"0x0911 mystery" resolves as a CONSTANT across every shipped headered file
(no per-file payload; no code read-site located; loader-side validation
pins it, rewrite/src/formats/voc.cpp). u16@27 == filesize − 31 on 15/15
(PCM byte count); LE u32@30 = play rate, 22050 on 14 files, and
**bullet.voc is the only exception: 11025 Hz + byte@35 == 2 (stereo)** —
the vendor honours the header per file, which is why the OQ-006 device-rate
law and the OQ-012a rate-setter chain remain about the DEVICE, not per-
sample rates; byte@34 == 8 (bits); byte@35 == channels ({1,2}); bytes
36..41 all zero on 15/15 (the "six zero bytes @36" residue: reserved,
invariant — closed as a measured constant, nothing synthesises from them);
PCM 42..EOF−1 with trailing 0x00. Census: stereo files == {bullet.voc};
rates == {22050 x14, 11025 x1}. Test pins: audio_headered_voc (existing)
now runs under the stricter field checks.

- Gate 4d: SDL_AUDIODRIVER=dummy + `--ui --audio --campaign 1` must print
  the audio-ok line and `ui ok: turn 1`, exit 0.
- NOT in P5b: music track SELECTION logic (which race gets which theme —
  race00..20 mapping unknown, OQ-018), stereo music semantics, per-sample
  volume from the soundfx.txt header pairs, voice/panning, and any rate
  correction when OQ-006 closes. No synthesized sounds; if a sample is
  missing, nothing plays and the gate shows it.

### 3.2 OQ-018 PARTIAL (2026-10-07) — soundfx.txt header-pair law, loader side
Loader FUN_0004ff34 (unique referrer of `soundfx.txt` string, imm 0x2a08 @0x4ff42):
- parses EXACTLY 3 header lines with sscanf format pool 0x2a14 (`%d %d`),
  loop `CMP EDI,0x3` at 0x4ff66; per-group dword arrays via `ADD ECX,0x4`
  (0x4ff60), i = 0..2. Per line (ESI = running cumulative, decompile
  FUN_0004ff34 confirms):
  group START `[obj+0xc50+4i] = ESI` (0x4ff83);
  group END `[obj+0xc5c+4i] = ESI + n - 1` (0x4ff8f);
  group THRESHOLD `[obj+0xc44+4i] = col2` (0x4ff99) — per-group stride 4
  (NOT last-wins; corrected same-turn from the decompile);
  acc += n*col2 (IMUL 0x4ffa2) — Σ = 2*10000+3*45000+1*65000 = 215000 sizes
  the sample buffer allocation, and per-slot cursor bases are
  base + Σ-of-preceding-group sizes (0x4ff34 tail loop `iVar2 += [obj+0xc44]`
  per group crossing, written at `[obj+0xbb8+0x16i]`);
  monotonicity gate: error line 839 (str 0x2a1a) when col2 decreases across
  lines (file is ascending 10000/45000/65000);
  Σ(col1) must equal 6 else error (decompile `if (iVar5 != 6)`), verified on
  file 2+3+1=6;
  then count line `%d` -> `[obj+0x700]` u16 (<100 enforced, line 873) and
  entry names `%9s`-style at `[obj+0x702 + 10i]`; 6 voice slots stride 0x16
  init: +0x00 ptr, +0x10 u16 0, +0x12 u16 0x5622 (=22050 — OQ-006 cross-ref:
  the rate constant is stamped into every slot), +0x14 u16 0xffff.
- play path FUN_000500e0 (callers 0x17488, 0x1749b, 0x4fb59): scalar
  `FUN_000209d8()` (value = table[DAT_000102a4+i] - table[DAT_000102a0+i],
  override scan over DAT_00010a74/DAT_00010b82 while DAT_00010b96>0) compared
  against THREE dwords obj+0xc44/+0xc48/+0xc4c; group index = count of
  thresholds <= scalar; a free voice slot is then searched inside that
  group's [start,end] over the 6-slot table obj+0xbb8 stride 0x16 (slot
  fields: +0x04/+0x08 buffer cursors, +0x0c end, +0x12 priority-ref u16
  (the value scanned at 0x6df3e-area presets), +0x14 sound idx);
  eviction: oldest active slot in-group via
  FUN_000689ee()==4 (playing?).
- REMAINING (do not guess): writer of obj+0xc40 (no disp32=0xc40 write found
  in 0x200..0x82bb0; likely SIB/pointer form or constructor at 0x6ed50-area)
  and the provenance of the FUN_000209d8 scalar (perf/clock table
  DAT_000102a0/0x102a4) — together they decide whether the second header
  column is a per-sample byte cap (allocation evidence says yes) or also a
  playback threshold. VOC u16@25=0x0911 and race->theme mapping also open:
  music.txt lists 29 entries (theme00..04, victory, intro00/01, race00..19
  .raw; pool imm refs 0x2a66 `data\%s.voc`, theme00.raw ref @0x210f3).
- SCALAR PROVENANCE (2026-10-07 turn 2, xrefs via Ghidra get_xrefs_to):
  DAT_000102a0/0x102a4 are indexed by obj+0x108 — a TICK-TIMER SLOT field:
  sibling FUN_00020a50 computes tickget(FUN_000779e6->0x7b1ad) -
  [idx*4+0x102a0] (0x20a6e `SUB EBX,[ECX*4+0x102a0]`), FUN_00020a7c starts
  timers, FUN_00020ad0 is a wait-until-expired loop (PUSH 5 tick sleep
  @0x20af0). FUN_000209d8 = table 0x102a4[idx] - 0x102a0[idx] (slot span),
  with override scan 0x10a74/0x10b82 while [0x10b96]>0. Whether the span is
  ticks or loaded-sample bytes was OPEN at this point (see SCALAR IDENTITY).
- BYTE-CAP STATUS CORRECTED (turn 3): the turn-2 "refuted" note was WRONG —
  it grouped sound effects by MANIFEST INDEX, but FUN_000500e0 selects the
  group by the SCALAR THRESHOLD rule (first c44[i] >= scalar). Under that
  rule the measured census is CONSISTENT with col2 = per-group sample-size
  cap: 77/86 .voc resolve in extracted/ascend01/data; ZERO files >65000;
  the single file >45000 (laser01 = 45277) falls into band 2 (cap 65000),
  and the 73 files in (10000,45000] max at 44633/45277 under caps 45000/
  65000. Buffer regions n_i*col2_i (2*10000, 3*45000, 1*65000; Σ=215000)
  are exactly sized for the band's cap x voice count. col1 = voices per
  band [verified]; col2 = band size cap + group threshold [verified].
- SCALAR IDENTITY (open, the real residue): FUN_000209d8 = [0x102a4+4i] -
  [0x102a0+4i] with i = obj+0x108. NO disp32 WRITER exists for either table
  (Ghidra get_xrefs_to: 5 refs, all READS @0x20955/0x20a0a/0x20a6e/0x20a99/
  0x20b5b) — the tables are built through pointer indirection at init. Two
  live hypotheses: (a) loaded-sample span (end-start) -> col2 cap reading
  complete; (b) named-timer span (sibling FUN_0002086c registers timers by
  NAME from a 50-byte-stride table at 0xa0f8; FUN_0007b1ad tickget reads
  [DAT_0x9868+id*4], 0 if id>=[DAT_0x9814] @0x7b1b4, PIT-shadow for id<=5;
  helper 0x78db0 = INT 21h AH=44h IOCTL input-status TEST, NOT a tick pump —
  turn-2 note "PIT-port latch pump" over-stated, corrected). Decisive next
  probe: callers of FUN_0002086c and what sets the AUDIO object's +0x108.
- PAYLOAD vs RESTORED DISCREPANCY (turn 3, [verified]): the two files differ
  at 6244 bytes / 993 clusters; 850 clusters match imm+=0x82BB0 exactly (the
  documented fixup), 143 clusters are NOT imm-fixups (jump/data tables,
  e.g. 0x84e4, 0x156b4). Ghidra program = payload (pre-fixup disps); use the
  RESTORED file only for byte-pinning, and re-verify any disp-semantics
  claim against BOTH. Test audio_open_rate_measured_oq006 pins restored-
  image bytes — keep payload-semantics wording aligned (0x4f690 both).
- STATUS (turn 3 restatement): col1 = voices-per-band [verified]; col2 =
  ascending band size cap, n*col2 region sizing [verified]; band selection
  scalar = FUN_000209d8(obj-handle) span of tables 0x102a0/0x102a4 —
  LOADED-SAMPLE SPAN vs TIMER SPAN undetermined (see SCALAR IDENTITY);
  physical unit question defers to that identity. VOC u16@25=0x0911 and
  race->theme mapping open.
- SCALAR IDENTITY CLOSED — MEASURED (turn 4, R1 capture ck005 + ck014 +
  ck018 of r1ad-20261006-144225, base B=0x1bf4d8, index law member=B+
  0x82BB0+X): the pair of tables DAT_000102a0/0x102a4 IS THE RESOURCE-FILE
  SPAN TABLE, parallel to the name table at image 0xa0f8 (stride 50,
  entries "data\NAME" + start u32 + end u32, count [DAT_0x10a70]=471 at
  runtime). Proof: 327/328 disk-comparable entries have span (end-start)
  EXACTLY equal to the on-disk file size (the single mismatch is
  data\intro01.raw, whose negative span marks the ascend02 archive mount —
  entries 0..52 ascend00 text set, 53+ ascend02 data set with its own
  base). ALL 86 soundfx manifest names are present; laser01.voc span =
  45277 = disk size exactly. Tables byte-identical across turns 0/1/2 —
  file offsets, not timers (the timer-adjacent sibling FUN_00020a50 uses
  the same start array for a different purpose; earlier "tick delta"
  framing is dead).
- HEADER-PAIR LAW, FINAL (closes the OQ-018 audio sub-question): at play
  (FUN_000500e0) the sample's FILE SIZE (span, via FUN_000209d8 with the
  file-table index at obj+0x108) selects the voice band = number of leading
  col2 thresholds <= size (do-loop in FUN_000500e0: break when size <
  c44[i]; all-three-below -> FUN_0002a428 vendor error); size >=
  65000 (all three <= size) = vendor error. Measured census over the 86
  manifest entries: band0 (<10000, 2 voices) = 4 files, band1 (10000..45000,
  3 voices) = 81, band2 (45000..65000, 1 voice) = 1 (laser01),
  WOULD-ERROR = 0 — shipped data is exactly consistent with the cap law.
  Band = voices-per-size-class with in-band eviction (FUN_000689ee()==4
  scan); region sizes n_i*col2_i. col1 = voices/band, col2 = size-class
  threshold, BOTH [verified] static: file 2 10000 / 3 45000 / 1 65000.
  CORRECTION (turn 4): earlier "77/86 resolve" was a case artifact — with
  names lowercased ALL 86 manifest lines (85 unique, 'shield' twice)
  resolve to lowercase .voc files in ascend01/data; census over the 86
  lines: {band0:4, band1:81, band2:1, error:0}. Rewrite pins this as
  formats/voc.h voiceBand() + test audio_voice_band_law_oq018.

### 3.3 Race->theme tune selection (2026-10-07, static chain + capture census)
MEASURED facts:
* music.txt loader = FUN_00020fd4 (unique caller FUN_0007b7d7); loads all 29
  tracks (theme00..04, victory, intro00/01, race00..20) via name/span tables;
  span-table check vs ascend02 files: 27/27 span == on-disk size.
* Global tune state DAT_00010ba0 (image): get_xrefs_to -> 14 refs, exactly ONE
  writer: 0x21309 inside FUN_00020fd4. Sequence @0x212f6: CALL 0x77ece
  (key imm 0x943, second imm 0x945 — compressed string pool, name NOT
  statically recoverable, same limitation class as OQ-020 runtime strings);
  if returned nonzero -> MOV [DAT_00010ba0], -1. No other store exists in the
  whole image (SIB-aware 89/C7 scan of disp32 a6480000/aa480000 confirms the
  audio-object fields +0x48a6/+0x48aa are only written 0 / -1 state values,
  never track numbers).
* Capture census: DAT_00010ba0 == 0 in ALL banked saves (ck005 and ck010 x5
  runs, r1ad-20261006-131350..153435) at member B+0x82BB0+0x10ba0.
REFUTED: the "race->theme mapping TABLE" hypothesis — no table, no format
strings (%s.raw/race%02d absent image AND runtime RAM), no per-race writes.
OPEN CONTRADICTION [unverified]: music player FUN_00059c70 validates the
opened-file span CMP EAX,0x1d4d0 @0x59cc5 (error 0x1047 if above), yet
theme00.raw span == 8,191,719 bytes in ck005. So either +0x48a6 indexes a
segmented/chunked view (0x1d4c0-byte reads seen @0x59cef) or FUN_00059c70 is
not the main-menu theme path. Resolving needs the options-menu capture (set
the DAT-gating option, capture, diff) or the compressed-pool decoder.
REWRITE: audio.cpp playMusic uses data/theme00.raw == music.txt track 0 ==
the vendor path observed in every captured configuration; no default change
required for the captured domain. [verified] = image/capture facts above.

### 3.4 OQ-022 CLOSED as "engine unreachable in captured states" (2026-10-07)
Decision-rule result from the FUN_000598fc head disassembly:
* The function copies the caller name (pool imm, e.g. 0x2cce) into static
  buffer DS:0xa200c (WIDE copy loop — bytes kept at even offsets), appends a
  suffix from pool 0x3561 (probably an extension), mirrors [0x484d0]/
  [0x484d4] into DS:0xa2000/0xa2004, then GUARDS: if [obj+0x48a6] == -1 OR
  [obj+0x48aa] == -1 it returns at 0x59984 with EAX=0 — the 0x1d4d0-checked
  open FUN_00059c70 @0x59987 is NEVER reached [verified disasm].
* Image-wide writer census (SIB-aware, t6): +0x48a6 stores = {0 @0x5454b,
  -1 @0x5988f, 0 @0x598c9}; +0x48aa stores include -1 @0x54911, @0x59990,
  @0x59a96. NOTE: these are heap-relative object fields (the audio object is
  heap-allocated; reading DS base+0x48a6 returns unrelated text bytes), so
  their per-capture values were NOT measured — the selector DAT_00010ba0
  (static, DS) == 0 in all captures [verified].
* Capture corroboration: static name buffer DS:0xa200c is ALL ZEROS in all
  10 banked saves (ck005 x5 + ck010 x5, runs r1ad-20261006-131350..153435 —
  the complete banked set) — no name was ever composed there during the
  captured runs [verified via pointer law member B+0x82BB0+0xa200c].
Conclusion [verified facts + inferred]: the DIGITALMUSIC-style engine path
(0x598fc/0x59dfc -> 0x59c70) is INACTIVE in every captured game state — the
menu music heard by the vendor in these states is therefore NOT served by
this engine (no claim about what serves it; candidates: startup load of all
29 tracks + a separate raw-play path, unmapped). The span-vs-check
"contradiction" evaporates: no captured run feeds theme00 to the 0x1d4d0
check. Rewrite loads theme00.raw directly == observed vendor state; code
site rewrite/src/ui/audio.cpp playMusic (comment updated to cite §3.4).

## 6. t388b SOUND FIDELITY law (2026-11-14; payload disasm + subtitle.txt)

### 6.1 The subtitle-script engine (flic.cpp) [verified, payload bytes]
Loader 0x2d144 refs 'SUBTITLE.TXT' (pool imm 0x1400 = file 0x83fb0) then
parser 0x2e46c reads each line VERB-NUMBER-first (sscanf pool '%s %d'-family
at 0x77fe1) and dispatches at 0x2e4fe..0x2e525: case 2 -> 0x2e614, case 11
-> 0x2ea50, case 16 -> 0x2e947, unknown -> "Bad Subtitle Data" (pool 0x15ef,
error reporter 0x2a438). The verb WORDS DIGITALMUSIC/FADEMUSIC exist ONLY
as ascend00.cob data (game/ascend00.cob:0x2811f) — zero copies in the exe
image: the numbers are the real verb ids; the words label them in the file.
- case 16 (DIGITALMUSIC arg): stores type word 0x1e (=30) at rec+0x206
  (0x2e9e8; COMMAND==1 -> 0x1f=31 via setne/add 0x1e @0x2e9c7); TUNEID ->
  rec+0x208 dword (0x2e9a3); COMMAND -> rec+0x204 (0x2ea24). The literal
  `16` is NEVER stored — the handler ignores its own argument number.
- case 11 (FADEMUSIC arg): stores type word 0xb at rec+0x206 (0x2ea81);
  CHANNEL -> rec+0x208 (0x2eac2); VOLUME -> rec+0x204 (0x2eb36, word).
- tick/consumer loop 0x2ed37 (stride-0xc records): type word read at 0x2ee9e
  (`mov ax,[edx+0x206]`), dispatch 0x2eea5..0x2eebd MEASURED t440: ax==3 ->
  0x2edf5; ax==0x1e (DIGITALMUSIC) -> 0x2ee3b; ax==0x1f -> 0x2ee5c (stop);
  ax==0xb (FADEMUSIC) -> 0x2ee72 calls FUN_0004feec(obj, movsx VOLUME);
  else "Bad Track Event" reporter 0x2eec7.
- t440 CORRECTION (the §6.1 closure-bar premise was built on this): the older
  text here claimed "0x1e -> 0x2edf5: TUNEID==-1 -> FUN_00067b85(handle), else
  FUN_000678ec(handle,TUNEID)". FALSE — 0x2edf5 is the ax==3 branch. The real
  DIGITALMUSIC target 0x2ee3b is `b8 38 86 07 00` (mov eax, AUDIO_OBJ — a
  fixup slot) `8b 92 08 02 00 00` (mov edx,[edx+0x208] = TUNEID) `0f bf d2`
  `e8 1c 0a 02 00` (call 0x4f86c). FUN_00074a88 (the [handle+0x8868] setter,
  0x74a99) is a PIT/timer-slot path — 0x74307 scans the STATIC slot table
  0x87e8/0x8868 (16 dwords), 0x742d4 -> 0x742a4 out 0x43/0x40 = 8253 PIT — that
  the DIGITALMUSIC cue never calls. Its tuneid is a SAMPLE-RATE value
  (0x742f5/0x742f7 eax = tuneid*10000/8380), not a music.txt index.
- THE TUNE TABLE IS STATICALLY ADDRESSED (t440, closes §6.3's base question;
  see §6.3a for the witness). FUN_0004f86c @0x4f86c (esi = audio object,
  edi = TUNEID): 0x4f87a/0x4f883 no-device guard ([+0x22b]==-1 or [+0x20b]==0
  -> return 0); 0x4f896/0x4f89a range check tuneid<0 || tuneid>=WORD[+0x6fa]
  -> error 0x2963; 0x4f929 movsx edx,di / 0x4f92c lea eax,[edx*8] / 0x4f933
  sub eax,edx / 0x4f93a shl eax,2 => eax = tuneid*28 (NO -1, NO bias);
  0x4f93d lea edx,[esi+0x37a] / 0x4f945 add edx,eax => NAME = obj+0x37a +
  tuneid*28; 0x4f947 lea eax,[esi+0x240] / 0x4f94d call 0x207ac (name lookup in
  the LOADED container — not a DOS open); 0x4f9aa mov WORD [esi+0x6fc],di
  (current tune id, same index space).

### 6.2 VOLUME law [verified]
FUN_0004feec @0x4feec: stores the volume byte at [audioObj+0x6fe] ONLY when
-1 < v <= 0x7f; out-of-range values are SILENTLY DROPPED (no clamp, no
error), then the device is poked via CALL 0x6888c(device,[obj+0x358]).
Sibling 0x4ff1c stores a second 0..127 byte at +0x6ff (same guard). Vendor
music-volume scale = 0..127. Rewrite mirror: vendorVolumeOk() +
AudioEngine::setMusicVolume drop-not-clamp (ui/audio.{h,cpp}); pin
audio_vendor_volume_scale_law.

### 6.3 Intro cue table (subtitle.txt verbatim law) [verified file bytes]
  DIGITALMUSIC 16 / TUNEID 6 / COMMAND 1 / FRAMENUMBER 20
  DIGITALMUSIC 16 / TUNEID 7 / COMMAND 1 / FRAMENUMBER 988
  FADEMUSIC 11 / CHANNEL 0 / VOLUME 100|80|60|30 / FRAMENUMBER 966|971|976|981
  FADEMUSIC 11 / CHANNEL 0 / VOLUME 127 / FRAMENUMBER 988
(file order: the VOLUME-127 line precedes the TUNEID-7 block, so the dip
100->30 recovers to full volume ON the switch frame.) Pin
audio_subtitle_script_cues_oq018 pins these lines byte-exactly.
TUNEID->track mapping [MEASURED t440 — the older "inferred / NOT statically
decidable" status is SUPERSEDED by §6.1's index law + the save witness §6.3a]:
ZERO-BASED into the 29-entry music.txt-order table (theme00 = 0), so
6=data\intro00.raw and 7=data\intro01.raw. The size story survives intact and
is CONSISTENT with the measured base: intro00 2,000,000 B = 90.7 s @22050 mono
covers frames 20..988 (80.6 s) without looping; intro01 479,670 B = 21.75 s
covers the tail (988 -> 1144 frames = 11.1 s) plus title handoff. REFUTED by
the RAM read: (i) the older text's claim that the base is undecidable and its
warning that "0-based would loop intro01 ~4x, 7=race00" — that alternative was
muddled arithmetic (under the measured law 0-based IS the scheme and gives
6=intro00); (ii) any strict 1-based reading (theme00=1 -> 6=victory,
7=intro00). The port's OUTCOME (6->intro00, 7->intro01) was already right.
Rewrite: AudioEngine::trackNames() = {theme00, intro00, intro01} (cited
members only; race00..20 stay UNLOADED — the race->theme selector never
materialised in any capture, §3.3); playIntro(flic, maxFrames, audio) fires
the cue table at frame index == FRAMENUMBER-1 (the FRAMENUMBER base is
±1-uncited; one 71 ms frame of named slack); title.cpp restores tune 0
(theme00, the captured-selector law §3.3) after the movie. playTune switch
law: different tune replaces, same tune never restarts, -1 stops (vendor
TUNEID -1 path). Pins audio_tune_switch_law + audio_music_tune_table_law.

### 6.3a t440 SAVE WITNESS: the loaded tune table read from a banked save
Probe scripts/t440_music_table.py, bank work/r1/bank-t438-ring-2200 (41..60).
COORDINATE LAW: a guest LINEAR L lives at Memory-member offset L + H (H=0x88
here via the BDA signature); the audio object is .bss (data-seg base 0x242000 +
0x78638) so it exists ONLY in a save, never in the payload file.
1. The dispatch site is located run-independently: scan the member for the
   stable tail `8b 92 08 02 00 00` and read the `b8 imm32` fixup before it ->
   runtime audio-object linear 0x2ba638 (site linear 0x1ee28b == P0+0x2ee3b,
   matching the CLOSED pointer law).
2. WORD[0x2ba638+0x6fa] = 29 = the 0x4f89a bound = the entry count.
3. Applying the §6.1 law (obj+0x37a + tuneid*28) decodes 29/29 ASCII names in
   EXACTLY music.txt order: [0] data\theme00.raw, [1..4] theme01..04,
   [5] victory, [6] data\intro00.raw, [7] data\intro01.raw, [8..28]
   race00..race20.
4. CENSUS 20/20 saves 41..60: identical esi 0x2ba638, count 29, [6]=intro00,
   [7]=intro01 (VERDICT PASS, RC=0). WORD[+0x6fc] (the id stored by 0x4f9aa)
   reads 2..4 across slots — same 0-based space (theme00..04 menu band).
=> TUNEID IS ZERO-BASED. No debugger session, scratch tree, or INT 21h
breakpoint was needed. METHOD LAW: before arming a debugger on a live game,
check whether the target is (i) named by a fixup-addressed operand and (ii)
resident in a banked save.

Instrument: --audio-trace prints `sfx <name>` / `music <n> <name>` (fflush)
per played sound — wiring is machine-verified, hearing stays the USER's
grade (R13). Live witness 2026-11-14 (scripts/_wip_t388b_intro_witness.sh,
Xvfb :81 + xsend click 318,215): `music 0 theme00` at boot, `ui title click
INTRO -> intro`, `music 1 intro00` at frame 20.

### 6.4 Silent-degrade law + dead-code removal [verified behaviour]
main.cpp: --audio init failure now prints `audio: <err> (degraded: silent)`
and CONTINUES without the engine (was: exit 1). Witness: --data
/tmp/fakeroot2 (archives + ascend00/ascend02, ascend01/data emptied) ->
`audio: cannot open .../button.voc (degraded: silent)` then `ui ok: turn 1`,
exit 0. The dead P3-era Mix_OpenAudio(22050, S16SYS mono, 1024) block on the
non-campaign path (and its matching Mix_CloseAudio) is removed — it opened a
second device, played nothing, and its "rate provisional, OQ-006" comment
predated the closed law.

### 6.5 Button SFX id: NOT statically cited — named seam
FUN_000500e0's UI callers 0x17488/0x1749b read the sound index from
control-record fields +0x1bcc/+0x1bce (runtime window-item table area,
stride 0x1e); no static literal feeds them, and windows.txt SOUNDCHANNEL is
0 on 118 + -0 on 1 of 119 records — the shipped table carries NO per-button
sound id. Which of button/button01/button02/click08 the vendor plays per
button class is therefore uncited; the port keeps click08 on NEXTTURN /
laser01 on map click / bang01 on "captured" as DOCUMENTED port choices
(§5). STATE.md's phase-10 note '"2 10000 button" is the cited SFX id' is
FALSE — soundfx.txt has no such line (header pairs are 2 10000 / 3 45000 /
1 65000; name list starts `button` at index 0). Closing witness candidates:
a capture diff of the +0x1bcc field across control types, or user hearing.

### 6.6 t395 SOUND AUDIBILITY law (2026-11-15; D10 "not hearing any sound on Athens")

MEASURED this iteration (scripts/t395_soundchannel_census.py): windows.txt
carries 119 SOUNDCHANNEL records over 124 NAME records, histogram {0 x118,
-0 x1} (the lone -0 sits in ALIENDIP at file offset 0x51aa). Title-side
buttons INTRO/RESUME/EXITTODOS all 0. Re-pins §6.5: NO per-button sound id
exists in the shipped table; channel->sample stays the named seam (OQ-027b,
still OPEN — a census re-pins a negative, it closes nothing).

Three real defects found and fixed (all pinned, rewrite/tests/test_sound_t395.cpp):

1. AUDIO WAS OPT-IN ON THE UI PATH. main.cpp built the AudioEngine only when
   `--audio` was passed, so a plain `./ascendancy --ui` boot never opened a
   device AND never printed even the degrade line — on Athens indistinguishable
   from a dead sound card. LAW: on the --ui path audio is ON unless
   --no-audio; --headless/non-UI paths keep opt-in. Witness:
   scripts/t395_sound_witness.sh (no --audio flag) prints
   `audio: driver=dummy sfx=86 tunes=3 vol=127`.

2. play("click08") WAS A SILENT NO-OP SINCE t388. MEASURED: click08.voc
   EXISTS in ascend01/data but soundfx.txt (86 names) does NOT list it —
   the data dir holds samples the manifest does not name. init() now loads
   the referenced-but-unlisted click08 explicitly (chunks 85->86; gate 4d
   expects 86). The title-menu buttons play click08 symmetric with the
   campaign rail — DOCUMENTED PORT CHOICE per §6.5, never vendor law.

3. FAILURE LINES NAMED NOTHING. AudioEngine::triedPaths() records every
   path init() opened or probed; the degrade line appends
   `; last path tried: <p>`, and the missing-music error names BOTH archive
   layouts (ascend02/data/<t>.raw AND ascend01/data/<t>.raw) so "--data
   without extracted/" reads differently from a dead device. Silent-degrade
   unchanged: audio failure NEVER aborts boot.

Also: MENU-MUSIC ENTRY LAW made explicit — bootTune(Title)==0, every other
state kTuneNoChange(-2) (boot.h, pinned); the title loop requests it every
frame (idempotent via the playTune same-tune no-op). playTune hardened: any
t < -1 is a no-op (pre-fix, t=-2 indexed music_ out of bounds — UB).


### 6.7 t404 CLICK-SFX LAW (2026-11-15; D13 "clicking anywhere in the galaxy
map makes a laser-fire sound")

The t400-era map branch played laser01 on EVERY left click inside COSMOSWnd
(an early placeholder, ui.cpp:348 pre-fix). §6.5/§6.6 already established the
shipped windows.txt SOUNDCHANNEL column {0 x118, -0 x1} carries NO per-button
sound id, so laser01-on-click was never vendor-flavoured — and laser01 is a
combat sample (soundfx.txt name index 2; span 45277 = band2/1-voice per the
§2 header-pair census) while the port has no fire-order interaction at all.

LAW (rewrite/src/ui/audio.h/.cpp, pinned test_sfxpress_t404.cpp x5): every
sound the UI plays resolves through ONE pure lookup, so silence is pinnable
and no call site may hand-play a literal:
  sfxForPress: MapClick -> nullptr (SILENT — no cited sample, no combat UI);
    RailButton/NextTurn/TitleButton -> "click08" (documented port choice,
    §6.5; owner D11 heard and accepted the click sound). Rail presses gained
    click08 this iteration — symmetric with title/next-turn.
  sfxForEvent: event text containing "captured" -> "bang01" (§5 pairing),
    everything else silent.
  Out-of-range enum -> nullptr (same defensive shape as t395 playTune).
Witness scripts/t404_sfx_witness.sh (Xvfb + --audio-trace, SDL dummy driver):
map click logs zero sfx, rail press logs click08 before its switch line,
next-turn logs click08 after its marker, laser01 zero times — VERDICT PASS.
MUTATION 6/6 CAUGHT (scripts/t404_mutate.py, revert by FILE COPY from
/tmp/t404-snap — land was uncommitted, skill rule 1): M1 map=laser01,
M2 rail silent, M3 out-of-range->bang01, M4 "captured" typo, M5 inverted
event gate, M6 call-site placeholder re-added. Pin lesson banked in the test
file: CHECK(std_string(f())=="x") CRASHES the suite (std::string(nullptr) UB)
when a mutant makes a site silent — use the null-safe streq() helper so
silent mutants fail with named lines (M2/M4/M5 first ran rc-crash "?").
STATUS: laser01 now plays NOWHERE in the rewrite; it returns with a cited
fire-order interaction (combat UI), not before. OQ-027b (channel->sample
mapping) stays OPEN — this row removed a placeholder, it measured nothing
new about the vendor's per-button choice.


### 6.8 t429 — WHAT +0x1bcc ACTUALLY IS: batfx.txt GIZMO-FX TABLE, NOT A
CONTROL-RECORD SFX FIELD (premise correction; OQ-027b narrowed, stays OPEN)

The OQ-027b closure bar ("capture diff of control-record +0x1bcc across control
classes") rests on a FALSE PREMISE, measured this iteration over
work/ascend_payload.bin (imagebase 0, OQ-008 law) with the full call-site census
of the play path plus its loader. Working log docs/re/_wip_t429.md.

1. FUN_000500e0(param_1=audio object handle 0x78638, param_2=MANIFEST INDEX) —
   the index selects names at [obj+0x702 + 10i] (count [obj+0x700]) played as
   "data\%s.voc" (work/coswnd_decomp/500e0.c:26-48). Index <0 or >= count ->
   FUN_0002a428 vendor error; guards [obj+0x213]==-1 / [obj+0x20b]==0 return
   silently. THEREFORE the vendor's entire SFX id-space is the 86-name
   soundfx.txt manifest. button01/button02/click08 exist in ascend01/data but are
   OFF-manifest (t395 measured click08; the manifest list is banked in
   _wip_t429.md) — the vendor cannot play them through this path BY CONSTRUCTION.

2. The two cited sites read the HIWORD of a dword in a 4-byte-stride table:
   0x17439 `lea ebx,[ecx+eax]` with eax = 4*(key charcode), then
   `mov edx,[ebx+0x1bcc]; sar edx,0x10; mov eax,0x78638; call 0x500e0`
   (0x1747a..0x17488) and the +0x1bce twin (0x1748d..0x1749b). The index is the
   KEY CHARACTER, and the enclosing function (starts 0x17224 region, handler
   0x1af00 dispatches on `cmp dx,0x3a/0x4c/0x52/0x53/0x54...`) is a KEYBOARD
   handler in batmode.cpp — mouse clicks on rail/NEXTTURN buttons never reach it.

3. LOADER LAW (0x1acd0..0x1aef6, strings "batfx.txt" @0x82f6d + fmts "%d"
   @0x82f86 / "%s" @0x82f98 / "%d %d %d %d" @0x82f9b, all four referenced ONLY
   inside this function): open batfx.txt; sscanf "%d" -> count [obj+0x1a8e]
   (bounds >0x64 -> error ..\batmode.cpp); loop: sscanf "%s" -> 0x1fe20 -> u16
   [obj+0x19c6+2i] (the key char); loop: sscanf "%d %d %d %d" -> the LOW u16 of
   each of the four columns written to [obj+0x1a92], [obj+0x1a94], [obj+0x1bce],
   [obj+0x1bcc] per entry (ebx steps +4; 0x1aeb2/0x1aec7/0x1aed8 field order
   MEASURED). So +0x1bcc/+0x1bce = batfx.txt COLUMNS 3/4 = sfx1/sfx2 for the
   GIZMO fired by that key. batfx.txt is self-documenting ("shape1 shape2 sfx1
   sfx2", "sfx #s refer to list in soundfx.txt"); 79 four-int lines, entry i
   keyed by charcode i (i=32 ' ' Laneblocker sfx1=46 sg62bull; i=72 'H'
   SelfDestruct sfx1=82 SM72EXPL; i=74 'J' MassCondensor 84 ST74BULL / 34
   sg33bull). windows.txt SOUNDCHANNEL NEVER FEEDS THIS TABLE — the t395 census
   {0 x118, -0 x1} is about a different field entirely.

4. FULL PLAY-PATH CENSUS (32 call sites of wrapper 0x4fb30(obj,id) + the 2 cited
   direct calls to 0x500e0 = 34 sites; every site loads eax=0x78638;
   breakdown 13+1+1+8+6+1+2 = 32 (verified byte-exact per-site scan; the 2
   remaining 'computed' sites 0x17eca movsx edx,di / 0x180c3 are counted in
   the imm/computed bucket — see _wip_t429 T429-C):
   - 13 sites read the batfx table `mov edx,[reg+0x1bcc(+idx*4)]`
     (0x17b02, 0x17d37, 0x184e4, 0x189dd, 0x18e50, 0x18f91, 0x1913d, 0x1928b,
     0x195a3, 0x198d3, 0x19ca3, 0x19dab, 0x19f6a) — battle-mode gizmo fire
     keys; plus 2 batfx-adjacent variants: 0x1a1bd reads a FRAME COPY of the
     entry (`mov edx,[esp+0x1ba]` after a 0x1ce1c bounds check) and 0x1853d
     reads the +0x1bce twin via wrapper; plus the 2 direct-call table reads
     above = 17 table-driven sites total.
   - 8 sites pass IMMEDIATE 0 = manifest[0] "button" (re-count MEASURED,
     byte-exact `31 d2` before the call, eax=0x78638 at all 8):
     0x1b0b0/0x1b1c5 (both
     inside rectangle hit-tests `cmp ecx,[ebp+0xc]/[ebp+0x14]`, 0x1b097..0x1b0a3
     MEASURED), 0x27e46 (same rect pattern at 0x27e2d..0x27e39), 0x47e09 (after
     a 0x46d3c test on handle 0x74744), 0x529f9/0x52a5b (message-id ranges
     0x145..0x1d8 / 0x1a4..0x1d8), 0x549f9. THE VENDOR DOES PLAY A CLICK SOUND,
     and where it is cited it is manifest index 0 = "button.voc" (3,340 B,
     md5 cef40f13a210357d8d9379d52a5ab484).
   - 6 sites read a per-OBJECT sfx field: `mov edx,[obj+0x57]; sar edx,0x10;
     cmp edx,-1; je skip` (0x30e75, 0x3220f, 0x3336f, 0x3af9e, 0x4e453, 0x4e512)
     — record field +0x57 HIWORD, -1 = silent, i.e. per-unit/per-gizmo sound
     identity lives on the RECORD, not on a control table.
   - 0x1791c `mov edx,7` = manifest[7] "trust01"; 0x17ecf/0x180c8 computed.

VERDICT FOR OQ-027b: the row's question ("which sample per button press") is
now NARROWED, not closed. Cited: click branches play "button" (manifest 0), and
the strategic-UI rail cannot use the batfx table. UNMEASURED: which of the
id-0 sites (or a +0x57 record field) covers the strategic map's rail/NEXTTURN
presses — the enclosing modules of 0x27e4b/0x47e0e/0x549fe are unidentified
(no .cpp literal inside those bodies; functions_full.tsv rows there are 1734-byte
blobs, so tsv attribution is unusable). NO rewrite change this iteration:
sfxForPress stays click08 as a DOCUMENTED PORT CHOICE (§6.5/§6.7), because
promoting it to "button" for rail/next-turn without a cited strategic-UI site
would be exactly the plausible-default move strict-close forbids. The port's
click08 divergence is now quantified: the vendor's only reachable click sample
is "button", so a fidelity swap is a one-line change once the strategic site is
identified (probe named in docs/OPEN-QUESTIONS.md OQ-027).

## 6.9 t437 SOUNDCHANNEL -> record+0x59 LAW: the strategic press sound is
## manifest[0] "button" (CLOSES the (b) half's question; trail _wip_t437.md)

The t429 residue ("which id-0/+0x57 site covers the strategic rail/NEXTTURN
press, and does windows.txt SOUNDCHANNEL write +0x57") is ANSWERED by static
disasm + save-corpus census, zero capture:

1. STORE. Parser fn 0x575e4 scan sequence (fmt '%s %d' each), pinned by the
   rect stores X0/Y0/X1/Y1 -> +8/+0xc/+0x10/+0x14 in windows.txt file order:
   ... Y1 -> SHAPEFRAME (+0x1e word) -> SOUNDCHANNEL -> SENDMESSAGE (+0x45
   WORD) -> SENDPARAM1 (+0x47 DWORD) -> SENDPARAM2 (+0x4b DWORD) -> HELPINDEX
   (+0x4f) -> WINITEMS (+0x6d).
   [CORRECTED tMSGPARAM1 2026-12-13: this line previously read "SENDPARAM1
   (+0x4b) -> SENDPARAM2 (+0x4f)", skipping +0x47 and shifting both fields one
   slot high. The scan sites are 0x57e7e -> +0x45, 0x57e98 -> +0x47, 0x57eb2 ->
   +0x4b, 0x57ecc -> +0x4f, 0x57f06 -> +0x6d (scripts/tMSGPARAM1_scan.py,
   resyncing capstone scan), and the format strings confirm the mapping: the
   four numeric fields scan with '%s %d' (pool 0x30e9/0x30ef/0x30f5, 0x3101)
   while HELPINDEX alone scans with '%s %s' (0x30fb -> file 0x85cab) because it
   takes a NAME ("plbuild"), not a number. The reader side agrees: the router
   loads param1 from [w+0x47] at 0x30e32 and param2 from [w+0x4b] at 0x30e3f
   (docs/re/_wip_tMSGPARAM1.md W1/W2/W7). EVERYTHING ELSE IN THIS SECTION IS
   UNAFFECTED — the +0x59 SOUNDCHANNEL store and the 0x30e65 read below are
   re-confirmed verbatim this iteration.]
   The SOUNDCHANNEL scan's store is 0x57e7a `mov WORD [edx+0x59],ax` — the
   u16 at record+0x59, i.e. the HIWORD of dword[record+0x57]. Byte-scan:
   inside the parser there is exactly ONE write to any disp in 0x55..0x5c
   (0x57e7b; caveat banked: modrm rm=5 mod=01 is EBP+disp32 STACK, not a
   record +0x5d — naive disp8 scans over-count).
2. READ. Strategic press handler 0x30c9c..0x30edb (record base esi): rect
   hit-test over [esi+8/+0xc/+0x10/+0x14], then 0x30e65 `mov edx,[esi+0x57];
   sar edx,0x10; cmp edx,-1; je skip` -> 0x4fb30(eax=0x78638) -> FUN_000500e0
   manifest play; then dispatches [esi+0x45]/[esi+0x4b] into strategic control
   pool 0x7a35c (call 0x56ad4). Same record shape the parser writes (handle
   [esi+0x41] used at 0x30d79..0x30dad exactly as the parser uses [ebp+0x41]).
3. VALUE. File census: SOUNDCHANNEL is 0 on all 119 lines (the lone "-0" in
   ALIENDIP scans to 0). Live census scripts/t437_soundchannel_store_census.py
   over 20 saves: 2,480 named window records; +0x59 distribution {0: 2400,
   0xffff: 80}; the 80 are COSMOSWnd/BatModeWnd/INTROFLIC/WMGRDEBUG x 20 —
   the four runtime-created windows with NO windows.txt TYPE block. Every
   file-declared window (NEXTTURN, NEXTTURNCONT, TOG*, RESEARCH, FLEET,
   STATUS, GALAXY_MORE, PLANLIST, RESWIN, ALIENDIP, title buttons, ...) is 0
   in 20/20 saves, zero mismatch.
4. IDENTITY. soundfx.txt manifest[0] == "button" (line 5 after count 86).

LAW (measured): the vendor plays soundfx manifest[0] "button.voc" on a press
of ANY file-declared strategic window, and NOTHING (-1) on COSMOSWnd,
BatModeWnd, INTROFLIC, WMGRDEBUG. There is no per-button vendor id for the
strategic UI (per-key ids exist only in batfx.txt, t429). The t429 id-0
immediate sites and these +0x57 sites agree: both resolve to "button".

PORT UPGRADE (this commit): sfxForPress RailButton/NextTurn/TitleButton
"click08" -> "button" (click08 is off-manifest, t395 — the vendor cannot play
it; the trace line made silence audible-proof only in the wiring sense).
MapClick stays nullptr, now CITED (COSMOSWnd +0x59 == -1, 20/20 saves).
Pins: sfx_press_buttons_button_t437 (rewritten from the t404 click08 pin);
witnesses t404_sfx_witness.sh + t395_sound_witness.sh expectations updated
to "sfx button", both VERDICT PASS live (SDL_AUDIODRIVER=dummy --audio-trace).
The audio_click08_offmanifest_t395 pin stays (click08.voc existence +
off-manifest status are still true facts; the explicit chunk load is kept so
any future deliberate use still resolves).

## 7. tP9-MUSICCYCLE (2026-12-21) — the vendor's in-game tune DOES change; the
## main-loop tune-advance pump is real but DORMANT; TRIGGER: UNKNOWN, so the
## port keeps theme00 (full derivation docs/re/_wip_tP9MUSICCYCLE.md F1-F8)
## >>> SUPERSEDED IN PART by S8 BELOW (same day, tP9MUSICCYCLE-2): "DORMANT" and
## the S7.6 "OPEN SEAM" were a coordinate-notation bug in the measuring script,
## not a property of the game. Read S8 before relying on anything in S7.2-S7.6.

S7.1 STOP-TUNE helper (corrects the ledger row's "0x4f9bc mute word" label):
0x4f9bc is a FUNCTION, not data — `cmp [obj+0x227],-1 / jne ret / call 0x686cf
(handle)`, and it stores 0 into obj+0x227. FIELD LAW: obj+0x227 == -1 means a
tune is OPEN/playing (0x4f99b stores -1 on play, 0x4f9bc stores 0 on stop). That
is the pollable playing-flag. ROLE: RESOLVER (stop).

S7.2 THE PUMP (static, cited; block inside FUN_00054650, the per-main-loop-pass
core pump reached from 0x217b3 — flowmap-eventpopup.md:36): predicates
0x54ba8 obj+0x223==-1, 0x54bb5 obj+0x22b==0, 0x54bc3 obj+0x227==0 (no tune
open), 0x54bd0 state id [core+0x4226]>>16 not in {6,7,13}; then an
explicit-request leg (0x54bf4, request word DS 0x6a56, guard [req*28+0x789ca])
or the AUTO-PICK leg 0x54c33..0x54c72: candidate = ([0xa2044]tick +
[0x484ec]mouseX)/5 mod 5, and if candidate == WORD[0x89604] then
(last+1) mod 5; RESOLVER 0x54c7c `mov eax,0x78638; call 0x4f86c`;
0x54c81 stores WORD[0x89604] = played tune. ORDER LAW (static): pool = indices
0..4 == music.txt theme00..theme04, modulo tick+mouseX with a no-immediate-
repeat fallback — NOT a rotation and NOT a timer.

S7.3 MEASURED (scripts/tP9MUSICCYCLE_census.py, 1304 banked saves, bias
selftest PASS in every save): the tune id WORD[obj+0x6fc] decoded through each
save's OWN table (obj+0x37a+id*28, §6.3a law) holds SIX distinct tunes —
0 theme00 584 saves, 1 theme01 72, 2 theme02 149, 3 theme03 302, 4 theme04 802,
19 race11.raw 120. So "the original cycled songs" is MEASURED. Live ring
(work/r1/playcap/save, mtime order) moved 4 -> 3 -> 2 within ~30 s.

S7.4 BUT THE PUMP DID NOT DO IT [measured]: WORD[DS 0x89604], whose ONLY writer
in the whole image is the pump's 0x54c82 (disp32 scan `04 96 08 00`: two refs,
the read at 0x54c5c and that write), reads 0 in 1304/1304 saves while 1216 saves
hold a NON-ZERO tune. Because DS 0x89604 is BSS (zero-init — it lies past the
data object's file part: 0x82bb0+0x89604 > image size 0x8cc83), "0 everywhere"
proves the pump never played a non-zero tune and never advanced the tune; it
cannot distinguish "never ran" from "ran once and played tune 0". Second
consequence of the zero init: the pump's "never played -> play tune 0" branch
tests [DS 0x89602]>>16 == -1, but nothing writes that half and BSS zeroes it, so
that branch is UNREACHABLE and the pump always takes the modulo branch. Request
leg inert 1304/1304: WORD[DS 0x6a56] == 0 and guard[0] == 0 in every save
(the pump reads [0x6a52]>>16 = the word at 0x6a56, not 0x6a52 itself).

S7.5 NO SONG-END DETECTOR EXISTS anywhere in the image: all six callers of the
stop helper 0x4f9bc are subtitle/movie teardowns (0x2ee61, 0x2f342 in the
0x2f2ce subtitle handler, 0x2f3ee after a 64-channel volume ramp), the play
helper's own pre-stop 0x4f8ea, and the pump's own legs 0x4fafd/0x54ce3. So the
pump's re-arm predicate obj+0x227 == 0 is reached only from a movie stop;
measured corollary: obj+0x227 == 0 in ONLY the 120 race11 saves (state id 13 —
the one state the pump's own 0x54bd0 gate EXCLUDES), -1 in the other 1184.

S7.6 EVERY WRITER OF THE CURRENT-TUNE FIELD: WORD[obj+0x6fc] is written only at
0x4f9ab (inside FUN_0004f86c play) and 0x4fa33 (inside FUN_0004fa10, which has
ZERO callers = DEAD). Callers of FUN_0004f86c (Ghidra xrefs and an independent
rel32 scan agree): 0x2ee4b subtitle DIGITALMUSIC verb (subtitle.txt has exactly
2 such lines, both `DIGITALMUSIC 16`); 0x26f60 / 0x2b459 / 0x2bf60 window
message handlers playing BYTE[DS:0x12e17 + idx*494] + 8 (the +8 == music.txt
race00 offset law, idx from DS:0x89325 / DS:0x7458e); 0x5a85b window handler on
class word [esi+0xbf]==4; 0x4fa49 (dead fn); 0x54c7c the pump. The window
handlers' race-table law matches the measured race11 (19 = 8+11), but their
captured table bytes read 27/28, which would ask for race19/race20 — no save
holds such an id, so they are not the observed writers either.
OPEN SEAM (named, not guessed): WORD[DS 0x6a54] equals the current tune in
1240/1304 saves yet its byte pattern `54 6a 00 00` occurs EXACTLY ONCE in the
image (the pump's read at 0x54c1f) — so a writer exists that is NOT an
absolute-address store (computed/base-relative addressing, a block copy, or a
data table holding runtime-linear addresses). Not found this iteration.

S7.7 PORT DECISION: NO CHANGE. rewrite/src/ui/audio.{h,cpp} keeps
playMusic() = playTune(0) (theme00), which is exactly what the vendor's captured
states show for a fresh game (tune 0 in 584 saves). Per the EVIDENCE-ROLE LAW
(D46) a tune-advance RESOLVER with an unattributed TRIGGER does not license
porting a cycle; porting S7.2's modulo law now would invent a trigger.
OQ-P9MUSICCYCLE stays OPEN with the honest negative: the cycling is real and
measured, the pump is mapped and dormant, and the trigger that actually changed
the tune is unattributed.

## 8. tP9MUSICCYCLE-2 (2026-12-21) — THE PUMP IS THE WRITER. S7's "dormant"
## verdict and S7.6's "open seam" were a coordinate-notation bug in the census
## script. Derivation: docs/re/_wip_tP9MUSICCYCLE.md F9-F12.
S8.1 NOTATION LAW (BINDING, harness-wide). work/ascend_restored.bin carries
data-segment immediates in TWO notations and the value alone cannot tell them
apart: scripts/r1_restore_sites.py rewrites a loader-RELOCATED data immediate to
payload-file-offset notation (rv - P0), and leaves an unrelocated one as its
link-time DS offset. Payload 0x82bb0 <-> DS 0, so DS 0x6a54 appears as 0x89604
at one site and as 0x6a54 at another. Mapping a restored value >= 0x82bb0
through `linear = 0x242000 + a` lands 0x82bb0 too high, in a BSS hole that reads
zero in every save. DS offsets legitimately exceed 0x82bb0 (the pump's tick
counter is DS 0xa2044), so a value cannot be classified from its magnitude.
RULE: decode data immediates from the SAVE's runtime code bytes — a relocated
site reads >= 0x242000 (DS = v - 0x242000), an unrelocated one reads < 0x82bb0
(DS = v). Witness tool: scripts/tP9MUSIC2_runtime_disasm.py. Failure signature
to watch for: "field reads 0 in N/N saves AND no absolute writer exists" — both
halves of that pair are the same bug.
S8.2 THE PUMP IS NOT DORMANT (1304 saves, bias selftest PASS in all).
scripts/tP9MUSIC2_writer_census.py over the RUNTIME code image: DS 0x6a54 (the
pump's last-tune word, which S7 called 0x89604 and reported as "0 in 1304/1304")
has EXACTLY ONE store in the whole image — 0x54c81, immediately after the pump's
play call 0x54c7c — and zero base-relative stores anywhere in 0x6a40..0x6a80.
DS 0x6a54 == obj+0x6fc (current tune) in 1184/1304 saves; the 120 exceptions are
exactly the state-id-13 saves, the one state the pump's own gate 0x54bd0
excludes. There was never an unfindable writer (S7.6's "OPEN SEAM" is void).
S8.2b SOLE-WRITER SCOPE, stated precisely (the honest limit of the static
proof). "Sole writer" is proven for (a) every ABSOLUTE-notation store to
[0x6a54]: decoding the pristine payload 0x44d0..0x9b000 with skip-on-failure
(184700 insns) resolves 22 references into DS 0x6a40..0x6a60 and 0x54c81
`mov word ptr [0x6a54], si` is the ONLY store among them (pristine image is the
correct image for this question — no relocation rewriting, uniform DS
notation); and (b) immediate-destination REP block copies: 164 rep sites exist,
exactly one loads edi from an immediate inside DS 0x6a00..0x6a80 — 0x5bdb8
`rep movsd es:[edi],[esi]` with 0x5bdae `mov edi, 0x6a78` and 0x5bdb3
`mov ecx, 0xd`, cld/forward, covering [0x6a78, 0x6aac), which does NOT reach
0x6a54. NOT excluded: computed addressing whose base register is loaded
elsewhere (needs value-set analysis or a debugger watchpoint). TOOLING TRAP
that nearly produced a false negative here: capstone 5 folds the rep prefix
into the mnemonic (mnemonic 'rep', op_str 'movsd ...'), so filtering on
`mnemonic == 'movsd'` OR on `mnemonic == 'rep'` alone matches nothing — filter
on the assembled text. A first pass reporting "0 block-move sites" was that
artifact, not a finding.
S8.3 THE RACE-THEME HANDLER IS 0x26f60, MEASURED 120/120. Its index byte is DS
0x6775 (runtime 0x248775), NOT the DS 0x89325 S7 read off the restored image —
same bug as S8.1. With the corrected index: idx == 2 and BYTE[DS 0x12e17 +
2*494] + 8 == 19 == race11.raw in 120/120 state-13 saves, matching the observed
tune. Handlers 0x2b414 / 0x2bee0 key on DS 0x7458e, which is 0 in every save
(their law would ask for tune 27; zero saves hold 27) — they never fired in
captured play. Handler 0x5a85b (window class 4): zero static u32 references to
0x5a6df..0x5a8c0 in the image AND zero runtime u32 pointers into that range —
unreached in captured play, not a candidate.
S8.4 TRIGGER = THE PUMP ITSELF, not a player input. FUN_00054650 runs once per
main-loop pass (reached unconditionally from 0x217b3). Gates measured on 1304
saves: obj+0x223 == -1 passes 1304/1304; obj+0x22b == 0 passes 1304/1304;
obj+0x20b == -1 in 1304/1304 (so the stream service's early exit at 0x4fa69 does
NOT fire); the state gate excludes only state 13. Request leg inert (guard
[DS 0x789ca] == 0 in 1144/1304), so the pump always takes the AUTO-PICK leg:
candidate = ([DS 0xa2044]tick + [DS 0x484ec]mouseX)/5 mod 5 over theme00..theme04,
`(last+1) mod 5` when candidate == last; 0 immediate repeats in 65 tune
transitions. ORDER LAW STATUS: static-cited only — evaluated at save time it
matches 33/83 transitions, expected since tick/mouseX are sampled long after the
play, NOT evidence against the law.
S8.5 THE ONE REMAINING SEAM (why the row stays OPEN). The re-arm edge: who
stores obj+0x227 = 0 during in-game play. Static chain is complete — the pump's
all-equal stop leg 0x54ce3 never fires (fields are (-1,-1,0) in 1184 and
(-1,0,0) in 120), so every pass takes 0x54cea -> stream service 0x4fa54 (sole
caller), which on a zero-length read (0x4faee -> 0x4faf6) calls the stop helper
0x4f9bc at 0x4fafd, and 0x4f9d2 stores obj+0x227 = 0, re-arming gate 0x54bc3.
But the 10 s live ring catches obj+0x227 == -1 in all 20 saves (both before and
after a real 3->2 change, tick 13698404 -> 13699358) while obj+0x233 pos ==
obj+0x22f len == 51200: a stop lasting one pump pass (~33 ms at the measured
29.25 passes/s) is invisible to a 10 s sampler. Writer census over the runtime
image enumerates the candidates exhaustively (no rel32 caller and no runtime u32
pointer exists outside these): 0x4f9d2 (inside the stop helper), 0x4ee65 (audio
-object reset, reachable only from 0x4ee05), plus the stop helper's six callers
(0x2ee61/0x2f342/0x2f3ee movie+subtitle, 0x4f8ea inside the play fn, 0x4fafd the
stream EOF, 0x54ce3 the never-firing leg). Naming the in-game edge needs a BPLM
write-watchpoint on guest-linear 0x248a54 and obj+0x227 (DS 0x7885f), not more
save scans.
S8.6 PORT DECISION: STILL NO CHANGE. rewrite/src/ui/audio.{h,cpp} keeps
playMusic() = playTune(0). The TRIGGER is now attributed (the pump, not an
input) and the RESOLVER is proven to be the writer, but the re-arm edge is
unwitnessed and the ORDER LAW is static-cited only; shipping a mod-5 cycle now
would port a cadence nobody has watched happen. What changed this iteration is
the ATTRIBUTION and the harness bug, not the shipped behaviour.

## 9. tP9MUSICCYCLE-3 (2026-12-21) — RE-ARM TRIGGER + CADENCE WITNESSED LIVE.
## Witness run work/r1/tP9M3-20261221-172031 (dosbox-x-dbg BPLM/BP code-breakpoint
## session on the scratch copy, campaign t=1086, sound ON, idle game; instrument
## scripts/tP9M3_music_session.py; derivation docs/re/_wip_tP9MUSICCYCLE3.md
## F1-F8). S8.5's "one remaining seam" is CLOSED: both open items of
## OQ-P9MUSICCYCLE are now MEASURED, not inferred.

S9.1 RE-ARM TRIGGER = STREAM EOF, WITNESSED 4x (code BP at 0x4f9d2
`mov dword [eax+0x227],0`, the only in-play writer; obj = 0x2ba638 in eax at
every stop). At EVERY one of the 4 stops (ticks 36872/51295/66648/81072) the
return address at [esp+0x14] = linear 0x20ef52 = P0+0x4fb02, i.e. the call at
0x4fafd inside stream service 0x4fa54 — the EOF leg (read 0x20b44 returned 0
bytes -> close 0x20a7c -> stop helper 0x4f9bc). obj+0x227 == -1 immediately
BEFORE each store (guard 0x4f9c2 passes; the store IS the -1 -> 0 transition).
The other five legal callers of 0x4f9bc (movie teardowns 0x2ee61/0x2f342/
0x2f3ee, play-fn pre-stop 0x4f8ea, pump all-equal leg 0x54ce3) NEVER fired in
idle campaign play. D46 chain: TRIGGER = read()==0 edge 0x4faee -> 0x4fafd;
PREDICATE = pump gate 0x54bc3 (obj+0x227==0); RESOLVER = 0x4f9d2 (re-arm) then
the pump's auto-pick + play 0x54c7c + last-store 0x54c81. No player input is
involved anywhere in the chain.

S9.2 CADENCE LAW MEASURED 4/4 AT THE PLAY EDGE. Code BP at 0x54c7c (call
0x4f86c play) reads edx = chosen tune BEFORE the 0x54c81 store:
  tick=36874 mouseX=320 last=0 played=4  cand=(36874+320)%5=4 != last -> 4  MATCH
  tick=51298 mouseX=320 last=4 played=3  cand=3 != last -> 3  MATCH
  tick=66649 mouseX=320 last=3 played=4  cand=4 != last -> 4  MATCH
  tick=81073 mouseX=320 last=4 played=3  cand=3 != last -> 3  MATCH
Law (S8.4, now MEASURED): play (tick+mouseX)/5 mod 5 over theme00..theme04,
(last+1) mod 5 when cand == last. obj+0x227 == 0 at every play stop (the
re-arm predicate holds AT the play) and each play lands 1-2 ticks after its
re-arm stop — the EOF -> re-arm -> pick -> play chain witnessed end-to-end.
REPEAT BRANCH ((last+1) mod 5) NOT directly witnessed (4/4 stops took the
cand!=last branch; with mouseX parked at 320 = 0 mod 5 the collision case is
~1/5 per pick) — it remains static-cited only. Ring notes in the same scratch
session show tune 0 -> 4 -> 3 -> 4 with ZERO player input.

S9.3 CADENCE PERIOD = TUNE LENGTH, not a timer. Re-arm-to-re-arm intervals
14423/15353/14424 ticks against the session's measured ~97 ticks/s wall =
~148-158 s, matching theme01..04 sizes (2.8-3.5 MB) streamed at ~22050 B/s
(the 51200-byte window at obj+0x22f is a buffer window, not the file length;
EOF is the underlying file end — pos at the re-arms was 45799/1875/10392/1875,
all < len, consistent with windowed reads). The 14400-tick spacing also
matches the PRODUCTION ring's tune changes (~954 ring-tick-deltas), so the
scratch session reproduces production behaviour exactly.
S9.4 INCIDENTAL: a key-dispatch block at 0x54d1f (switch on word [DS 0x28a4c4]
over 0x20/0x26/0x31/0x32/...) contains 0x54e16 `not dword [0x2ba863]` — a
toggle of obj+0x22b (the driver-ready flag whose 0-state gates the pump). Key
identity NOT established; noted, not investigated (separate seam if anyone
wants the vendor music-toggle key).
S9.5 PORT DECISION: the D46 blocker is REMOVED — the TRIGGER->PREDICATE chain
terminates in the resolver and the cadence is measured. The port (replace
playMusic()=playTune(0) with EOF-triggered mod-5 cycling in
rewrite/src/ui/audio.{h,cpp}) is now UNBLOCKED and is the sole remaining
sub-row of OQ-P9MUSICCYCLE; it is a port task, not an evidence gap. NOT
shipped this iteration (no code change; no CHANGELOG line).

## 10. tP9-MUSICCYCLE-PORT (2026-12-21) — THE CYCLE SHIPS; THE LAW'S FORM IS
## SETTLED FROM THE INSTRUCTION STREAM (the two control docs disagreed).
S9.2 stated the cadence as "(tick+mouseX)/5 mod 5" and STATE.md's NEXT ACTION
repeated it; scripts/tP9MUSICPORT_decode.py re-decoded the pick leg from the
SAVE's runtime code bytes (save 47.sav, H=0x88, P0=0x1bf450, canonical BDA +
vtable-anchor derivation) and the instruction stream settles it: 0x54c44 loads
tick [DS 0xa2044], 0x54c49 loads mouseX [DS 0x484ec], 0x54c54 adds, 0x54c56
zeroes EDX, 0x54c58 `div ecx` (ecx=5) — THE CANDIDATE IS THE REMAINDER EDX
(0x54c60 mov esi,edx); the QUOTIENT in eax is DEAD (overwritten at 0x54c5a by
the last-tune load). THE LAW IS `cand = (tick + mouseX) MOD 5`; the "/5 mod 5"
phrasing is a mis-transcription of the div pair. The four banked witnesses
agree: mod-5 predicts 4/4, div-5-then-mod-5 predicts 3/4 (misses tick=51298,
mouseX=320, last=4 -> played 3). Repeat branch 0x54c67..0x54c72: (last+1) sdiv
5 remainder, unchanged.
S10.1 THE PICK CHAIN HAS THREE ARMS (decoded 0x54bf4..0x54c74; S9 only
describes the mod-5 arm because the witnesses all took it): request word
[DS 0x6a52]>>16 == -1 -> tune 0 (0x54c33..0x54c40); request set but its guard
byte [req*28 + obj+0x392] == 0 -> fall through to the MOD-5 LAW; guard != 0 ->
0x54c1e replays LAST. MEASURED over 120 saves (live ring + every save-bank):
request == last in 120/120 and the guard field is 0x0 for ALL 29 tune records
(table read at obj+0x37a stride 28, names decode in music.txt order) — in
campaign play the vendor is ALWAYS on the mod-5 arm. The port implements that
arm; the replay arm and the request==-1 arm stay named residues.
S10.2 THE VENDOR PLAYS A TUNE ONCE. The measured re-arm intervals equal the
played tunes' byte lengths at 22050 B/s: theme04 3232595 B = 146.6 s vs 14423
ticks measured; theme03 3445912 B = 156.3 s vs 15353 ticks -> 98.3 +-0.1
ticks/s on both independently (S9.3's "~97 ticks/s" refined). An EOF at exactly
the tune duration is only possible with NO loop. Verified locally: SDL2_mixer
2.8.1 dummy driver, Mix_PlayMusic(m,0) plays once and Mix_PlayingMusic() drops
to 0; loops=-1 keeps playing past the end (probe in _wip_tP9MUSICPORT.md F5).
The port's EOF edge is therefore `!Mix_PlayingMusic()` after a loops-0 play.
S10.3 THE PORT (rewrite/src/ui/audio.{h,cpp} + the campaign pump in ui.cpp):
trackNames() is now INDEX-ALIGNED to the vendor TUNEID space {theme00..04,
victory, intro00, intro01} (index i == vendor TUNEID i, t440 zero-based table;
the intro cue table now uses the vendor's own 6/7); musicCyclePick(tick,mouseX,
last) implements the mod-5 law + the static repeat branch; beginCampaignMusic()
is the campaign-entry edge (re-issues the current tune as a SINGLE play —
SDL2_mixer cannot de-loop a playing tune, one audible restart at the boundary,
NAMED RESIDUE — because the witness shows theme00 ran UNBROKEN across the
title->campaign transition and EOFed at its full 371.5 s at tick 36872; with
nothing playing it arms directly); pumpMusicCycle(tick,mouseX) mirrors the
vendor block ORDER (pick block 0x54ba8 before service block 0x54cbb: pick only
when armed, then the EOF service leg arms for the next pass = the measured
1-pass re-arm->re-play latency). Tick scale = SDL_GetTicks()*98/1000 (S10.2);
only the pick's PHASE depends on it. playMusic()=playTune(0) is GONE; the
title screen keeps the looping theme00 (S6.6 law unchanged). Pins
test_musiccycle_tp9musicport.cpp (law on the 4 banked witnesses + mouseX
sensitivity that KILLS the /5 mis-transcription + repeat branch + domain/
never-repeat sweep + the state machine + the campaign-entry law); 5 mutants
all killed (quotient-instead-of-remainder, repeat-returns-cand, modulus 4,
service-leg-never-arms, begin-arms-while-playing). OQ-P9MUSICCYCLE CLOSES:
trigger witnessed (S9.1), cadence measured (S9.2) and its FORM now settled
from the instruction stream, port shipped with pins.
