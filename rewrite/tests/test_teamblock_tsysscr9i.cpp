// SPDX-License-Identifier: GPL-3.0-or-later
// tSYSSCR-9i SHIP-ROW TEAM-BLOCK TRANSLATION pins (S3b residue R1 CLOSED).
// LAW: docs/re/_wip_tSYSSCR9i.md F1..F5 + docs/re/_wip_tSYSSCR8.md F20(3)/F55.
// bytes (work/ascend_restored.bin, capstone this iteration):
//   0x14dbb mov edx,[esp+0x5c] / cmp dword [edx+0x88],0 / jg 0x14e06
//   0x14dc8 mov eax,[0x48c33]; add eax,0x1600; push; call 0x5cf77   (+0x1600)
//   0x14e24 mov eax,[0x48c33]; add eax,0x800                         (+0x800)
//   0x14e66 mov eax,[0x48c33]; add eax,0x300                         (+0x300)
//   0x14ea4 cmp eax,0xd / jne 0x14ecc ; ==0xd -> RAW 0x5caac
//   0x14ecc mov eax,[0x48c33]; add eax,0x600; push; call 0x5cf77     (+0x600)
//   0x14f00 call 0x5cf96 (the TRANSLATED blit)
//   0x5cf77 esi:=arg; edi:=0x8308; ecx:=0x40; rep movsd  (INSTALL 256 B)
//   0x5d1c1 mov al,[eax+0x8308]  (blit reads the INSTALLED table:
//                                 screen := TABLE[SOURCE], DIRECTION VERIFIED)
// TABLE PROVENANCE: the [ds:0x48c33] family is READABLE from banked saves by
// the pointer law (base at linear 0x242000+0x48c33, H from the BDA signature,
// surface-descriptor 639/479/640/480+'DATA' self-check) — the t9H "runtime
// heap, zero in every save" premise is REFUTED (docs/re/_wip_tSYSSCR9i.md F1).
// Block +0x600 is byte-identical across 30 run dirs / 602 verified saves
// (sha1-prefix 77caee3d03e7, base 0xfcdc7c every time) -> boot-static law data.
// PIXEL WITNESS (F2/F4): block +0x600 reproduces 5111/6744 = 0.7579 of the
// vendor ship-row pixels at the law dest (471,320) of
// dbg-tSYSSCR9gA-a1/79_crell_after.png vs 0.0427 for the raw identity draw and
// 0.043/0.061/0.000 for the +0x1600/+0x300/+0x800 arms; 0.9455 with the
// post-blit painters (name text, pip column) masked. Live port witness
// scripts/tSYSSCR9i_witness.sh: translated render 5967/5967 = 1.000, raw
// control 306/5967 = 0.051.
#include "ui/sysview.h"
#include "ui/teamblock_law.h"

#include <cstdio>
#include <cstdint>

#include "harness.h"

namespace {
namespace au = ascend::ui;

// The selector arm -> block-offset law (0x14dc8/0x14e24/0x14e66/0x14ecc).
TEST(teamblock_selector_offset_law_tsysscr9i) {
    using B = au::SysShipBlit;
    CHECK(au::sysShipBlitBlockOffset(B::Raw) == 0x0);      // 0x14f07 no install
    CHECK(au::sysShipBlitBlockOffset(B::Block1600) == 0x1600);
    CHECK(au::sysShipBlitBlockOffset(B::Block800) == 0x800);
    CHECK(au::sysShipBlitBlockOffset(B::Block300) == 0x300);
    CHECK(au::sysShipBlitBlockOffset(B::Block600) == 0x600);
    // The witness arm: rec33 (c88=1>0, c8c=c98=0x28 -> 0x14e06 fallthrough,
    // T17[race0]=19 -> neither 0 nor 0xd) selects +0x600.
    CHECK(au::sysShipBlitBlockOffset(au::sysShipBlit(
              true, au::kSysShipWitnessC88, au::kSysShipWitnessC8c,
              au::kSysShipWitnessC98, au::sysShipT17(0))) == 0x600);
}

// The four selector arms map to FOUR DISTINCT measured tables; Raw maps to no
// table (the 0x5caac untranslated path). Mutation guards: if the offset
// mapping were swapped or the table accessor collapsed, these break.
TEST(teamblock_tables_distinct_tsysscr9i) {
    const uint8_t* b300 = au::kShipTeamBlockTable(0x300);
    const uint8_t* b600 = au::kShipTeamBlockTable(0x600);
    const uint8_t* b800 = au::kShipTeamBlockTable(0x800);
    const uint8_t* b1600 = au::kShipTeamBlockTable(0x1600);
    CHECK(b300 && b600 && b800 && b1600);
    CHECK(au::kShipTeamBlockTable(0) == nullptr);       // Raw: no table
    CHECK(au::kShipTeamBlockTable(0x1234) == nullptr);  // unknown: no table
    if (!b300 || !b600 || !b800 || !b1600) return;
    // Distinctness (a collapsed accessor would alias).
    int diff36 = 0, diff68 = 0, diff6c = 0;
    for (int i = 0; i < 256; i++) {
        diff36 += (b300[i] != b600[i]);
        diff68 += (b600[i] != b800[i]);
        diff6c += (b600[i] != b1600[i]);
    }
    CHECK(diff36 > 20);   // block300 vs block600 differ substantially
    CHECK(diff68 > 20);   // block600 vs block800 differ substantially
    CHECK(diff6c > 20);   // block600 vs block1600 differ substantially
    // None of the four is the identity map (they are colour translations).
    int ident = 0;
    for (int i = 0; i < 256; i++) ident += (b600[i] == i);
    CHECK(ident < 64);
}

// THE WITNESS TABLE: block +0x600 specific bytes measured from 602 saves
// (sha1-prefix 77caee3d03e7). These are the exact bytes the vendor installs
// into ds:0x8308 before the rec33 ship-row blit; pinning a handful guards
// against a generator/regeneration drift.
TEST(teamblock_block600_measured_bytes_tsysscr9i) {
    const uint8_t* t = au::kShipTeamBlockTable(0x600);
    if (!t) { CHECK(false); return; }
    // head 24 bytes (measured, docs/re/_wip_tSYSSCR9i.md F1 dump)
    const int head[24] = {0, 1, 200, 2, 3, 201, 4, 5, 176, 6, 7, 173,
                          8, 9, 9, 10, 16, 16, 16, 17, 195, 20, 21, 21};
    for (int i = 0; i < 24; i++) CHECK(int(t[i]) == head[i]);
    // The hull-ramp pair the witness fit keys on (F2 modal fit src 74->34,
    // src 75->35): the block maps both hull ramp indices onto ramp 34/35.
    CHECK(int(t[74]) == 34);
    CHECK(int(t[75]) == 35);
    // Adjacent hull indices collapse into the same ramp band (measured):
    CHECK(int(t[33]) == 249);
    CHECK(int(t[34]) == 32);
    // distinct-output count (F1: 123 distinct values in block +0x600).
    bool seen[256] = {false};
    int distinct = 0;
    for (int i = 0; i < 256; i++)
        if (!seen[t[i]]) { seen[t[i]] = true; distinct++; }
    CHECK(distinct == 123);
}

// sha256 provenance handles are present and non-empty (the generator emits one
// per block; scripts/tSYSSCR9i_gen_teamblock.py re-derives them from any bank).
TEST(teamblock_provenance_handles_tsysscr9i) {
    CHECK(au::kShipTeamBlockSha256[0][0] != '\0');
    CHECK(au::kShipTeamBlockSha256[1][0] != '\0');
    CHECK(au::kShipTeamBlockSha256[2][0] != '\0');
    CHECK(au::kShipTeamBlockSha256[3][0] != '\0');
    // block +0x600 is array index 1 (generator order 300,600,800,1600) and its
    // sha256 is the value measured across 602 saves this iteration.
    std::string b600(au::kShipTeamBlockSha256[1]);
    CHECK(b600 == "ed0496acb501e223dff2292c1f54507f3cd3f823caf211272f757302dd539271");
}

// The selector ARGS the port feeds are the rec33 witness record fields
// ([+0x88]=1, [+0x8c]=[+0x98]=0x28) — pinned so a future per-ship state change
// is a deliberate edit, not a silent drift away from the measured +0x600 arm.
TEST(teamblock_witness_selector_args_tsysscr9i) {
    CHECK(au::kSysShipWitnessC88 == 1);
    CHECK(au::kSysShipWitnessC8c == 0x28);
    CHECK(au::kSysShipWitnessC98 == 0x28);
    // c88>0 -> NOT the +0x1600 branch; c8c*4>=c98 && c8c>=5 -> the sub-branch;
    // T17[race0]=19 -> +0x600.
    CHECK(au::sysShipBlit(true, au::kSysShipWitnessC88, au::kSysShipWitnessC8c,
                          au::kSysShipWitnessC98, 19) ==
          au::SysShipBlit::Block600);
    // Mutation guard: T17==0 would select +0x300, T17==0xd would select Raw.
    CHECK(au::sysShipBlit(true, au::kSysShipWitnessC88, au::kSysShipWitnessC8c,
                          au::kSysShipWitnessC98, 0) ==
          au::SysShipBlit::Block300);
    CHECK(au::sysShipBlit(true, au::kSysShipWitnessC88, au::kSysShipWitnessC8c,
                          au::kSysShipWitnessC98, 0xd) ==
          au::SysShipBlit::Raw);
}

}  // namespace
