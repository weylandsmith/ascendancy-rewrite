// SPDX-License-Identifier: GPL-3.0-or-later
#include "formats/gif.h"

#include <cstdio>
#include <cstring>

namespace ascend::formats {
namespace {

// LZW bit-stream reader (LSB-first, per GIF87a "packed codes").
struct BitReader {
    const uint8_t* p;
    size_t left;
    uint32_t acc = 0;
    int nbits = 0;
    bool ok = true;

    uint32_t read(int w) {
        while (nbits < w) {
            if (!left) { ok = false; return 0; }
            acc |= uint32_t(*p++) << nbits;
            left--;
            nbits += 8;
        }
        const uint32_t v = acc & ((1u << w) - 1);
        acc >>= w;
        nbits -= w;
        return v;
    }
};

constexpr int kMaxCode = 1 << 12;
constexpr int kFirstCodeCap = 256 + 2;  // min code size 8: clear + EOI
// Output-prefix table: suffix byte + parent link (no malloc per code).
constexpr int kTableCap = kMaxCode;

}  // namespace

bool gifDecodeFrame(const uint8_t* d, size_t len, GifFrame* out,
                    std::string* err) {
    auto fail = [&](const char* why) {
        if (err) *err = why;
        return false;
    };
    if (len < 13) return fail("gif: file shorter than header");
    if (std::memcmp(d, "GIF87a", 6) != 0) return fail("gif: not GIF87a");
    const uint32_t sw = uint32_t(d[6]) | (uint32_t(d[7]) << 8);
    const uint32_t sh = uint32_t(d[8]) | (uint32_t(d[9]) << 8);
    const uint8_t packed = d[10];
    if (!((packed >> 7) & 1)) return fail("gif: no global colour table");
    const size_t ntab = 3u << ((packed & 7) + 1);
    size_t i = 13;
    if (i + ntab > len) return fail("gif: truncated GCT");
    std::vector<uint8_t> gct(d + i, d + i + ntab);
    i += ntab;

    // Skip extensions until the FIRST image descriptor; a SECOND image is a
    // refusal (our law covers exactly one frame — title-art.md §3).
    for (;;) {
        if (i >= len) return fail("gif: no image descriptor");
        if (d[i] == 0x3b) return fail("gif: trailer before image");
        if (d[i] == 0x21) {  // extension: label + sub-blocks
            i += 2;
            while (i < len && d[i]) {
                if (i + 1 + d[i] > len) return fail("gif: truncated extension");
                i += 1 + d[i];
            }
            i++;  // block terminator
            continue;
        }
        if (d[i] == 0x2c) break;
        return fail("gif: unexpected block type");
    }
    if (i + 10 > len) return fail("gif: truncated image descriptor");
    const uint32_t ix = uint32_t(d[i + 1]) | (uint32_t(d[i + 2]) << 8);
    const uint32_t iy = uint32_t(d[i + 3]) | (uint32_t(d[i + 4]) << 8);
    const uint32_t iw = uint32_t(d[i + 5]) | (uint32_t(d[i + 6]) << 8);
    const uint32_t ih = uint32_t(d[i + 7]) | (uint32_t(d[i + 8]) << 8);
    const uint8_t ip = d[i + 9];
    if ((ip >> 7) & 1) return fail("gif: local colour table not supported");
    if ((ip >> 6) & 1) return fail("gif: interlaced image not supported");
    if (ix != 0 || iy != 0 || iw != sw || ih != sh)
        return fail("gif: image does not fill the logical screen");
    i += 10;
    if (i >= len) return fail("gif: missing LZW min code size");
    const uint8_t mcs = d[i++];
    if (mcs != 8) return fail("gif: LZW min code size != 8");

    // Gather the compressed stream (sub-block chains until 0x00).
    std::vector<uint8_t> comp;
    for (;;) {
        if (i >= len) return fail("gif: truncated LZW sub-blocks");
        const uint8_t sz = d[i++];
        if (sz == 0) break;
        if (i + sz > len) return fail("gif: truncated LZW sub-block");
        comp.insert(comp.end(), d + i, d + i + sz);
        i += sz;
    }
    // ONE frame law (title-art.md §3: the file's own shape): after the
    // stream terminator, a further image descriptor is a refusal, not a
    // silently-ignored animation.
    for (size_t j = i; j < len; j++) {
        if (d[j] == 0x2c) return fail("gif: more than one image");
        if (d[j] == 0x3b) break;
        if (d[j] == 0x21) {  // trailing extension: skip its sub-blocks
            j += 2;
            while (j < len && d[j]) j += d[j];
            continue;
        }
    }

    const size_t plane = size_t(iw) * ih;
    out->width = iw;
    out->height = ih;
    out->gct.swap(gct);
    out->indices.assign(plane, 0);

    // LZW (classical chain decoder, t390): entry(code) is the byte sequence
    // suffix[code] at the END, linked by parent[] toward the front; the new
    // entry after reading `code` is bytes(prev) + first(bytes(code)), stored
    // as suffix[next]=first, parent[next]=prev. KwKwK (code == next) emits
    // bytes(prev) + first(bytes(prev)). CODE-WIDTH LAW MEASURED AGAINST THE
    // PIL REFERENCE PLANE (scripts/t390_lzwmirror.py): grow when
    // next >= 2^width — the "early change" variant desyncs at output 11208
    // on this very file (title-art.md §6.3 family of traps).
    BitReader br{comp.data(), comp.size()};
    const uint32_t clearCode = 256, eoiCode = 257;
    const uint32_t kNoPrev = 0xFFFFFFFFu;
    int width = mcs + 1;
    uint32_t next = kFirstCodeCap;
    uint32_t prev = kNoPrev;
    uint8_t suffix[kTableCap];
    uint16_t parent[kTableCap];
    size_t o = 0;
    uint8_t rev[kTableCap + 2];  // chain bytes back-to-front (depth <= next)
    for (;;) {
        const uint32_t code = br.read(width);
        if (!br.ok) return fail("gif: LZW stream overrun");
        if (code == eoiCode) break;
        if (code == clearCode) {
            width = mcs + 1;
            next = kFirstCodeCap;
            prev = kNoPrev;
            continue;
        }
        if (code > next || (code == next && prev == kNoPrev))
            return fail("gif: LZW code beyond table");
        // Entry(code) = root byte + forward chain of suffixes. rev[] holds
        // the chain back-to-front; emit = first, then reversed(rev), then
        // the root AGAIN for the KwKwK code (entry == prev + prev[0]).
        const bool kwk = (code == next);
        uint32_t walk = kwk ? prev : code;
        size_t rn = 0;
        while (walk >= kFirstCodeCap) {
            if (rn >= sizeof rev) return fail("gif: LZW chain too deep");
            rev[rn++] = suffix[walk];
            walk = parent[walk];
        }
        const uint8_t first = uint8_t(walk);  // chain root = entry[0]
        if (o + rn + 1 + (kwk ? 1 : 0) > plane) return fail("gif: plane overflow");
        out->indices[o++] = first;
        while (rn) out->indices[o++] = rev[--rn];
        if (kwk) out->indices[o++] = first;
        if (prev != kNoPrev && next < uint32_t(kTableCap)) {
            suffix[next] = first;
            parent[next] = uint16_t(prev);
            // After KwKwK, code has NO table slot of its own (chain(code)
            // is stale); the entry just added at `next` IS the emitted
            // sequence, so it becomes prev for the next round.
            prev = kwk ? next : code;
            next++;
            if (width < 12 && next >= (uint32_t(1) << width)) width++;
        } else {
            prev = code;
        }
    }
    if (o != plane) {
        char buf[96];
        std::snprintf(buf, sizeof buf, "gif: decoded %zu bytes, plane is %zu",
                      o, plane);
        if (err) *err = buf;
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
// tALTCHORDG-PORT: the WRITER. Byte layout and code-width law lifted from the
// vendor's own Alt-G screenshot facility — see gif.h for the byte-by-byte
// citations (payload 0x35ea8 / 0x35d98 / 0x1f5014) and docs/re/_wip_tALTCHORDG.md
// F8/F13. NOTHING here is a general-purpose GIF library: it emits exactly the
// one shape the vendor emits (single frame, 8 bpp, global table, no extension
// blocks), because that is the only shape this project has evidence for.
// ---------------------------------------------------------------------------
namespace {

// The vendor's bit packer (fn 0x1f5014, payload 0x35bc4): LSB-first
// (`shl edx,cl / or dh,dl` at 0x35bda/0x35bdf), codes packed into a pending
// sub-block whose length byte is patched to 0xff when 256 bytes are pending
// (0x35c02 `cmp ebx,0x100` -> `mov byte ptr [ebx],0xff`), so sub-blocks are at
// most 255 data bytes — the GIF standard maximum.
struct LzwWriter {
    std::vector<uint8_t>* out;
    std::vector<uint8_t> block;  // pending sub-block data (length byte added on flush)
    uint32_t acc = 0;            // bits not yet byte-aligned
    int nbits = 0;

    void putCode(uint32_t code, int width) {
        acc |= (code & ((1u << width) - 1)) << nbits;
        nbits += width;
        // ONE BYTE AT A TIME with the 255 check inside the loop: a 12-bit code
        // can emit two bytes in one call, so checking the size only AFTER the
        // loop lets a 254-byte block reach 256 and then write length byte 0x00
        // for 256 pending bytes — the decoder reads that as the stream
        // terminator and fails "truncated LZW sub-block" (found by
        // gifport_roundtrips_a_synthetic_plane, which is exactly what a round
        // -trip pin is for). The vendor's packer has the same structure: it
        // patches the length byte the moment the pending block hits 0x100 bytes
        // (0x35c02 `cmp ebx,0x100` -> `mov byte ptr [ebx],0xff`).
        while (nbits >= 8) {
            block.push_back(uint8_t(acc & 0xff));
            acc >>= 8;
            nbits -= 8;
            if (block.size() == 255) flushBlock();
        }
    }
    void flushBlock() {
        if (block.empty()) return;
        out->push_back(uint8_t(block.size()));
        out->insert(out->end(), block.begin(), block.end());
        block.clear();
    }
    void finish() {
        if (nbits) {  // residual bits, zero-padded (vendor 0x35e29 flush path)
            block.push_back(uint8_t(acc & 0xff));
            acc = 0;
            nbits = 0;
        }
        flushBlock();
    }
};

// The table the vendor keeps at DS+0x2b21cc (stride 4: u16 prefix + u8 suffix,
// 0x35cd6/0x35cdc) with its hash chains at DS+0x2b21d0 (memset 0xff, length
// 0x2008 at 0x35d47/0x35d71). Open addressing here instead of a chain: same
// lookup semantics, no aliasing hazard, and the OUTPUT IS IDENTICAL because the
// table content is not part of the stream — only the code sequence is.
struct LzwTable {
    static constexpr uint32_t kSlots = 8192;  // >= 2 * 4096, power of two
    std::vector<uint32_t> slot;               // key = (prefix<<8)|suffix + 1, 0 = empty
    std::vector<uint32_t> code;
    LzwTable() : slot(kSlots, 0), code(kSlots, 0) {}
    void reset() { std::fill(slot.begin(), slot.end(), 0u); }
    uint32_t find(uint32_t prefix, uint8_t suffix) const {
        uint32_t i = mix(prefix, suffix) & (kSlots - 1);
        for (;;) {
            const uint32_t k = slot[i];
            if (k == 0) return kNotFound;
            if (k == key(prefix, suffix)) return code[i];
            i = (i + 1) & (kSlots - 1);
        }
    }
    void add(uint32_t prefix, uint8_t suffix, uint32_t at) {
        uint32_t i = mix(prefix, suffix) & (kSlots - 1);
        while (slot[i] != 0) i = (i + 1) & (kSlots - 1);
        slot[i] = key(prefix, suffix);
        code[i] = at;
    }
    static uint32_t key(uint32_t prefix, uint8_t suffix) {
        return ((prefix << 8) | suffix) + 1;  // never 0
    }
    static uint32_t mix(uint32_t prefix, uint8_t suffix) {
        uint32_t k = key(prefix, suffix);
        k ^= k >> 15;
        k *= 0x2545f491u;
        k ^= k >> 15;
        return k;
    }
    static constexpr uint32_t kNotFound = 0xFFFFFFFFu;
};

// The grey ramp entry nearest channel-mean `v` (indices 216..255, level
// round(k*255/39) — the inverse of gifCubePalette's ramp).
inline int greyIndex(int v) {
    int k = (v * 39 + 127) / 255;
    if (k < 0) k = 0;
    if (k > 39) k = 39;
    return 216 + k;
}

// Nearest table entry between the two candidates that can possibly win: the
// cube vertex found by rounding each channel (squared distance is separable, so
// per-channel rounding IS the nearest cube point) and the nearest grey. Ties go
// to the LOWER index, so the mapping is deterministic and independent of
// iteration order.
inline int bestIndex(int r, int g, int b, const std::vector<uint8_t>& gct,
                     int cube, int grey) {
    auto d2 = [&](int i) {
        const int dr = r - int(gct[i * 3 + 0]);
        const int dg = g - int(gct[i * 3 + 1]);
        const int db = b - int(gct[i * 3 + 2]);
        return dr * dr + dg * dg + db * db;
    };
    return d2(grey) < d2(cube) ? grey : cube;
}

}  // namespace

// Encodes `indices` as the vendor does. The code-width law is the VENDOR'S,
// read off fn 0x1f5114 (payload 0x35cc4) instruction by instruction:
//   store the new entry at slot `next` (0x35cd6/0x35cdc),
//   EMIT THE PREFIX CODE at the CURRENT width (0x35d09 call 0x1f5014),
//   THEN `inc` the counter (0x35d15), add 0x102 (0x35d24) and
//   `cmp eax,edx / jle ret` (0x35d30/0x35d32) against the LIMIT word
//   (DS+0x2b21d6, initialised 0x200 at 0x35d9e alongside width 9 at 0x35d9c).
// So: width grows when ABS-NEXT-CODE > 2^width, i.e. AFTER the code equal to
// 2^width has been emitted — and the grow/clear decision happens after the
// EMIT, not before. The grow path 0x1f51ca doubles the limit and increments the
// width (0x35d82 `add ebx,edx`, 0x35d84 `inc ah`); the clear path 0x35d3b emits
// code 0x100 AT THE CURRENT WIDTH, then resets width=9 (dl=9 -> 0x2b21d8),
// limit=0x200 (cx -> 0x2b21d6) and the counter to 0, memset-ing the hash chains
// to 0xff (0x35d51..0x35d71, `call 0x236280` with length 0x2008).
// This is the same law the DECODER above pins (`next >= (1<<width)`, gif.cpp
// in this file, measured against the vendor's own 0opening.gif plane at t390):
// the decoder adds its entry one code later in the stream, so "after the emit"
// and "when next reaches 2^width" land on the same code. A TEXTBOOK
// giflib-style encoder (which grows when the code about to be emitted reaches
// 2^width, "early change") is ONE CODE EARLY and desyncs this decoder —
// pinned by the round-trip test on the vendor's own plane
// (tests/test_gif_t390.cpp gif_port_roundtrips_the_vendor_plane).
bool gifEncodeFrame(const uint8_t* indices,
                                     const uint8_t* gct, uint32_t width,
                                     uint32_t height,
                                     std::vector<uint8_t>* out,
                                     std::string* err) {
    auto fail = [&](const char* why) {
        if (err) *err = why;
        return false;
    };
    if (!indices || !gct || !out) return fail("gif-enc: null argument");
    // The vendor hard-codes 0x280/0x1e0 (0x35fba/0x35fc3) because its surface
    // is always 640x480; the port takes the size of the frame it actually
    // captured and keeps the rest of the header byte-for-byte. u16 fields are
    // the GIF limit, so refuse rather than truncate.
    if (width == 0 || height == 0 || width > 65535 || height > 65535)
        return fail("gif-enc: width/height must be 1..65535");
    const size_t plane = size_t(width) * height;
    if (plane < 2) return fail("gif-enc: plane smaller than 2 pixels");

    out->clear();
    out->reserve(2048 + plane / 2);
    // HEADER — vendor order 0x35fa1..0x35fd8, byte values cited in gif.h.
    const char sig[6] = {'G', 'I', 'F', '8', '7', 'a'};  // DS+0x1b88 memcpy
    out->insert(out->end(), sig, sig + 6);
    out->push_back(uint8_t(width & 0xff));
    out->push_back(uint8_t(width >> 8));
    out->push_back(uint8_t(height & 0xff));
    out->push_back(uint8_t(height >> 8));
    out->push_back(0x87);  // GCT present, size field 7 -> 256 entries
    out->push_back(0xff);  // background colour index
    out->push_back(0x00);  // colour resolution / reserved
    out->insert(out->end(), gct, gct + 768);
    // IMAGE DESCRIPTOR — 0x3600f..0x36038: separator, left 0, top 0, size,
    // packed 7 (no local table, not interlaced, not sorted).
    out->push_back(0x2c);
    out->push_back(0x00); out->push_back(0x00);  // left
    out->push_back(0x00); out->push_back(0x00);  // top
    out->push_back(uint8_t(width & 0xff));
    out->push_back(uint8_t(width >> 8));
    out->push_back(uint8_t(height & 0xff));
    out->push_back(uint8_t(height >> 8));
    out->push_back(0x07);
    // LZW min code size 8 (0x35db6 `mov byte ptr [ebx], 8`).
    out->push_back(8);

    constexpr uint32_t kClear = 256, kEoi = 257;
    LzwWriter w{out, {}, 0, 0};
    LzwTable tab;
    int width_bits = 9;          // 0x35d9c `mov ah,9`
    int limit = 512;             // 0x35d9e `mov edx,0x200`
    uint32_t next_abs = 258;     // vendor keeps this RELATIVE (+0x102, 0x35d24)
    w.putCode(kClear, width_bits);  // 0x35ddc `mov eax,0x100 / call 0x1f5014`
    uint32_t cur = indices[0];
    for (size_t i = 1; i < plane; ++i) {
        const uint8_t c = indices[i];
        const uint32_t found = tab.find(cur, c);
        if (found != LzwTable::kNotFound) {
            cur = found;  // vendor 0x35e18 `test ax,ax / jne` -> keep growing
            continue;
        }
        w.putCode(cur, width_bits);           // EMIT FIRST (0x35d09)
        tab.add(cur, c, next_abs);            // then add (0x35cd6/0x35cdc)
        ++next_abs;
        if (int(next_abs) > limit) {          // 0x35d30 `cmp eax,edx / jle ret`
            if (int(next_abs) <= 4096) {      // 0x35d34 `cmp eax,0x1000`
                limit *= 2;                   // 0x35d82 add ebx,edx
                ++width_bits;                 // 0x35d84 inc ah
            } else {
                w.putCode(kClear, width_bits);  // 0x35d3b at the CURRENT width
                width_bits = 9;                 // dl=9  -> DS+0x2b21d8
                limit = 512;                    // cx=0x200 -> DS+0x2b21d6
                next_abs = 258;                 // si=0   -> DS+0x2b21d4
                tab.reset();                    // memset chains 0xff, 0x2008
            }
        }
        cur = c;  // 0x35e23 `xor ah,ah / mov al,cl`
    }
    w.putCode(cur, width_bits);   // flush path 0x35e29
    w.putCode(kEoi, width_bits);  // 0x35e2e `mov eax,0x101`
    w.finish();
    out->push_back(0x00);  // sub-block terminator (0x35e6b)
    out->push_back(0x3b);  // trailer, written by the CALLER at 0x3605e
    return true;
}

void gifCubePalette(std::vector<uint8_t>* gct) {
    gct->assign(768, 0);
    for (int i = 0; i < 216; ++i) {
        const int qr = i / 36, qg = (i / 6) % 6, qb = i % 6;
        (*gct)[i * 3 + 0] = uint8_t(qr * 51);
        (*gct)[i * 3 + 1] = uint8_t(qg * 51);
        (*gct)[i * 3 + 2] = uint8_t(qb * 51);
    }
    for (int k = 0; k < 40; ++k) {  // 216..255: grey ramp, black..white
        const int v = (k * 255 + 19) / 39;  // round(k*255/39)
        (*gct)[(216 + k) * 3 + 0] = uint8_t(v);
        (*gct)[(216 + k) * 3 + 1] = uint8_t(v);
        (*gct)[(216 + k) * 3 + 2] = uint8_t(v);
    }
}

void gifQuantiseArgb(const uint8_t* argb, size_t count,
                                      const std::vector<uint8_t>& gct,
                                      uint8_t* indices) {
    // Nearest neighbour over the 256-entry table, lowest index winning a tie.
    // The table is a uniform 6x6x6 cube plus a grey ramp, so the nearest entry
    // is either the cube vertex found by rounding each channel or the grey step
    // nearest the channel mean — checking those two candidates IS the global
    // nearest (every entry is one or the other), and it keeps a 640x480 grab to
    // two distance computations per pixel instead of a 256-entry scan.
    for (size_t p = 0; p < count; ++p) {
        const int b = argb[p * 4 + 0], g = argb[p * 4 + 1], r = argb[p * 4 + 2];
        const int qr = (r * 5 + 127) / 255, qg = (g * 5 + 127) / 255,
                  qb = (b * 5 + 127) / 255;
        const int cube = 36 * qr + 6 * qg + qb;
        const int best = bestIndex(r, g, b, gct, cube, greyIndex((r + g + b) / 3));
        indices[p] = uint8_t(best);
    }
}

bool gifEncodeFile(const std::string& path,
                                    const uint8_t* indices,
                                    const uint8_t* gct, uint32_t width,
                                    uint32_t height, std::string* err) {
    std::vector<uint8_t> bytes;
    if (!gifEncodeFrame(indices, gct, width, height, &bytes, err)) return false;
    std::FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) {
        if (err) *err = "gif-enc: cannot open " + path;
        return false;
    }
    const size_t n = std::fwrite(bytes.data(), 1, bytes.size(), f);
    const bool ok = n == bytes.size();
    if (std::fclose(f) != 0) {
        if (err) *err = "gif-enc: fclose failed on " + path;
        return false;
    }
    if (!ok && err) *err = "gif-enc: short write on " + path;
    return ok;
}

bool gifDecodeFile(const std::string& path, GifFrame* out, std::string* err) {
    std::FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) {
        if (err) *err = "gif: cannot open " + path;
        return false;
    }
    std::vector<uint8_t> buf;
    uint8_t tmp[65536];
    size_t n;
    while ((n = std::fread(tmp, 1, sizeof tmp, f)) > 0)
        buf.insert(buf.end(), tmp, tmp + n);
    std::fclose(f);
    return gifDecodeFrame(buf.data(), buf.size(), out, err);
}

}  // namespace ascend::formats
