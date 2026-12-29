// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
// GIF87a single-frame 8-bpp INDEX-PLANE decoder (t390).
//
// SCOPE IS DELIBERATELY THE FILE'S OWN SHAPE (docs/re/title-art.md §1/§3,
// measured law for extracted/ascend01/data/0opening.gif): GIF87a header,
// one image descriptor 640x480 at (0,0), global colour table 256 entries,
// LZW min code size 8, sub-blocks, trailer. Anything outside that shape is
// REFUSED with a reason — never clamped or silently substituted
// (docs/BLOCKED.md t68 residue law).
//
// INTERLACE TRAP (t390 measurement): the LOGICAL SCREEN packed byte of this
// file (0xd7) has the interlace bit SET while the IMAGE DESCRIPTOR packed
// byte (0x00) has it CLEAR. Interlace is defined by the image descriptor
// (GIF87a spec); this decoder reads it there and refuses an interlaced
// image rather than guessing row order (the file we must render is not
// interlaced; a future interlaced asset is a new measurement, not a flag).
//
// LZW follows the convention the PIL reference decoder uses on this file:
// code width INCREMENTS WHEN next >= (1<<width), i.e. NOT "early change".
// Measured law (scripts/t390_lzwmirror.py): early change desyncs at output
// index 11208 of this very file (the title-art.md §6.3 family of traps —
// the stdlib-python decoder desyncs at 6096 for the same class of reason).
// Pins in tests/test_gif_t390.cpp are PIL-plane values (reference
// rasterizer law, title-art.md §6.3).

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>

namespace ascend::formats {

struct GifFrame {
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<uint8_t> indices;   // width*height palette indices
    std::vector<uint8_t> gct;       // 3*ntab global colour-table bytes
};

// Decode the FIRST image of a GIF87a file held in memory. False + *err on
// any shape violation (signature, >1 image, interlace, local colour
// table, position, min-code-size != 8, stream overrun, plane size).
bool gifDecodeFrame(const uint8_t* data, size_t len, GifFrame* out,
                    std::string* err);

// File convenience wrapper (reads the whole file; these assets are ~45 KB).
bool gifDecodeFile(const std::string& path, GifFrame* out, std::string* err);

// ---------------------------------------------------------------------------
// tALTCHORDG-PORT — the GIF87a WRITER, byte layout lifted from the vendor's own
// screenshot facility (docs/re/_wip_tALTCHORDG.md F2/F8/F13). The vendor's
// Alt-G arm (TRIGGER Gate B 0x54939 -> dispatcher 0x54d18 -> 0x54f90 `cmp
// ax,0x22 / je 0x2142b9`) calls fn 0x35ea8, whose writer emits, in this order
// (every byte read off payload 0x35fb7..0x3605e):
//   "GIF87a"                        memcpy from DS+0x1b88 at 0x35fa1 (ecx=6)
//   u16 640, u16 480                0x35fba / 0x35fc3  (0x280, 0x1e0)
//   u8  0x87                        0x35fcc  GCT present, size field 7 = 256
//   u8  0xff                        0x35fd1  background colour index
//   u8  0x00                        0x35fd8  colour resolution / reserved
//   768-byte GCT                    loop 0..0x2ff at 0x35fe3..0x3600d
//   u8  0x2c, u16 0, u16 0, u16 640, u16 480, u8 7   0x3600f..0x36038
//   u8  LZW min code size 8         0x35db6 (inside fn 0x1f51e8)
//   LZW sub-blocks, 255-byte max    0x1f5014 (0x35c02 writes 0xff length)
//   u8  0x00 block terminator       0x35e6b
//   u8  0x3b trailer                0x3605e
// THE CODE-WIDTH LAW IS THE VENDOR'S, NOT THE TEXTBOOK'S (F13): fn 0x1f5114
// adds the table entry AFTER emitting the prefix code (emit 0x35d09, `inc`
// 0x35d15, `add eax,0x102` 0x35d24, `cmp eax,edx / jle ret` 0x35d30), so the
// width grows when NEXT-CODE > LIMIT (limit 0x200 -> 0x400 -> 0x800 -> 0x1000,
// width 9 -> 12, `add ebx,edx` / `inc ah` at 0x35d7a) and a CLEAR code 0x100
// is emitted at the CURRENT width once next-code would exceed 0x1000 (0x35d3b).
// A giflib-style "grow at next >= (1<<width)" encoder is ONE CODE EARLY and
// desyncs gifDecodeFrame (gif.cpp:172 pins `next >= (1<<width)` on the DECODER
// side, which is the same law one code later in the stream). The round-trip
// pins in tests/test_gif_t390.cpp are the proof.
//
// WHAT IS NOT THE VENDOR (named delta, F9/F11): the vendor's GCT is its VGA DAC
// scaled `imul 0xff / idiv 0x3f` (0x35fe3..0x3600d) over its Mode-X INDEX PLANE.
// The port composites truecolour ARGB8888 through SDL and HAS NO INDEX PLANE,
// so the frame->256-colour mapping has no vendor basis at all. gifCubePalette()
// below is the port's own deterministic choice, and pixel equality against a
// vendor scr*.gif is therefore UNREACHABLE and is not claimed anywhere.
// ---------------------------------------------------------------------------

// Writes a single-frame 8-bpp GIF87a image in the vendor's byte order (above)
// into *out. `gct` must be exactly 768 bytes (the vendor's packed byte 0x87
// says 256 entries; anything else is refused rather than padded). LZW min code
// size 8, so `indices` values are 0..255. False + *err on a shape violation.
bool gifEncodeFrame(const uint8_t* indices, const uint8_t* gct,
                    uint32_t width, uint32_t height, std::vector<uint8_t>* out,
                    std::string* err);

// THE PORT'S PALETTE (named delta, NOT vendor data): indices 0..215 are the
// 6x6x6 cube (level(v) = q*51, index = 36*qr + 6*qg + qb), indices 216..255 are
// a 40-step grey ramp (level = round(k*255/39), k = 0..39) so the flat UI fills
// and the white ink land on exact greys instead of cube diagonals. Deterministic
// and independent of the frame, so two screenshots of one frame are
// byte-identical. Index 255 is the top grey (white), which is also what the
// header's background index 0xff points at (the vendor's 0xff byte is copied
// verbatim at 0x35fd1; its PALETTE CONTENT is the port's own choice, F9).
void gifCubePalette(std::vector<uint8_t>* gct);

// Maps ARGB8888 pixels (SDL_PIXELFORMAT_ARGB8888, little-endian: B,G,R,A in
// memory) to gifCubePalette indices by NEAREST NEIGHBOUR in RGB. The cube's
// uniform grid makes that a division, not a search. Alpha is ignored (the
// frame is opaque; the vendor's plane has no alpha channel either).
void gifQuantiseArgb(const uint8_t* argb, size_t count,
                     const std::vector<uint8_t>& gct, uint8_t* indices);

// Writes the encoded frame to `path`. The vendor writes through DOS int 21
// (open/write/close — 0x236fb6 carries `mov ah,0x42/int 0x21`, 0x236e31 the
// close), so a failure leaves NO partial-name claim: this returns false and
// the caller must not burn its screenshot counter (the vendor reads the counter
// at 0x36048 and only increments it at 0x360cd, AFTER the write and close).
bool gifEncodeFile(const std::string& path, const uint8_t* indices,
                   const uint8_t* gct, uint32_t width, uint32_t height,
                   std::string* err);

}  // namespace ascend::formats
