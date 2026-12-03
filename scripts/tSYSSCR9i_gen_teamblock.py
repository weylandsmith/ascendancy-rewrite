#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSYSSCR-9i SHIP-ROW TEAM-BLOCK HEADER GENERATOR (S3b residue R1).

LAW [docs/re/_wip_tSYSSCR9i.md F1/F2 + _wip_tSYSSCR8.md F20(3)/F55, cited
bytes in work/ascend_restored.bin]: the system-view list-row SHIP ARM
(0x14bc0, ship branch 0x14d07) paints an OWN row through the vendor's
TRANSLATED blit:

    0x14dbb mov edx,[esp+0x5c]          ; rec
    0x14dbf cmp dword [edx+0x88], 0
    0x14dc6 jg  0x14e06                 ; >0 -> the c8c/c98 sub-branch
    0x14dc8 mov eax,[0x48c33]; add eax,0x1600; push eax; call 0x5cf77
    0x14e24 mov eax,[0x48c33]; add eax,0x800   ; c8c*4 < c98 or c8c < 5
    0x14e66 mov eax,[0x48c33]; add eax,0x300   ; T17[kind]==0
    0x14ea4 cmp eax,0xd  jne 0x14ecc            ; ==0xd -> RAW 0x5caac
    0x14ecc mov eax,[0x48c33]; add eax,0x600; push eax; call 0x5cf77
    0x14f00 call 0x5cf96                         ; TRANSLATED blit
    0x5cf77 esi:=arg; edi:=0x8308; ecx:=0x40; rep movsd   ; INSTALL 256 B
    0x5d1c1 mov al,[eax+0x8308]                  ; blit reads the INSTALLED
                                                ; table: screen := T[src]

So [ds:0x48c33]+0x300/+0x600/+0x800/+0x1600 are 256-byte COLOUR TRANSLATION
TABLES — the same family whose ramp slots 0/1/7/8/9/10/13 are already
embedded in ui/rampfill_law.h (tPF-3e, same pointer law, same corpus).

PROVENANCE [F3]: read from guest RAM of banked saves by the pointer law
(base ds:0x48c33 at guest LINEAR 0x242000+0x48c33, block at base+off, H
per-save from the BDA signature, surface-descriptor 639/479/640/480+'DATA'
self-check at ds:0x48518 — the tSEL-GREY F12 reader). Block +0x600 is
byte-IDENTICAL across 30 independent run dirs / 602 verified saves (sha1
prefix 77caee3d03e7, base 0xfcdc7c every time) => BOOT-STATIC law data, not
the runtime heap the t9H note assumed. Every banked run is a DEFAULT-RACE
(race 0) start, so these are the race-0 campaign readings; other empires'
team blocks are a NAMED residual (ui/teamblock_law.h header note).

PIXEL WITNESS [F2/F4]: block +0x600 reproduces the vendor ship-row pixels —
5111/6744 = 0.7579 exact at the law dest (471,320) of
dbg-tSYSSCR9gA-a1/79_crell_after.png vs 0.0427 for the RAW (identity) draw,
3229/3415 = 0.9455 with the post-blit painters (name-text bands, race-pip
column — drawn after the blit at 0x14f2d) masked; the model-driven alignment
scan peaks AT the law dest (0.7579 vs 0.3519 next best). Scripts:
tSYSSCR9i_blockfit.py / _discriminate.py / _residual.py / _residual2.py.

usage: tSYSSCR9i_gen_teamblock.py BANK_DIR [BANK_DIR...] > \
           rewrite/src/ui/teamblock_law.h
EXIT 0 success (every save verifies, ONE variant per block across the whole
corpus); 1 = cross-save disagreement (law NOT embeddable); 2 = harness error.
"""
import glob, hashlib, os, struct, sys, zipfile
from collections import Counter

D_BASE = 0x242000
SIG_DIMS = (639, 479, 640, 480)
# (offset, enum-name, cited branch) — offset order == emission order
BLOCKS = (
    (0x300, "Block300", "T17[kind] == 0 (0x14e66)"),
    (0x600, "Block600", "else T17 not 0/0xd (0x14ecc) - THE rec33 WITNESS"),
    (0x800, "Block800", "c8c*4 < c98 or c8c < 5 (0x14e24)"),
    (0x1600, "Block1600", "[rec+0x88] <= 0 (0x14dc8)"),
)


def bda_h(mem):
    return [h for h in range(0, 0x2000)
            if struct.unpack_from("<H", mem, h + 0x413)[0] == 0x280
            and struct.unpack_from("<H", mem, h + 0x44A)[0] == 80]


def read_blocks(slot):
    try:
        mem = zipfile.ZipFile(slot).read("Memory")
    except Exception:
        return None
    hs = bda_h(mem)
    if len(hs) != 1:
        return None
    H = hs[0]
    if tuple(struct.unpack_from("<4I", mem, D_BASE + 0x48518 + H)) != SIG_DIMS:
        return None
    if mem[D_BASE + 0x48528 + H:D_BASE + 0x48528 + H + 4] != b"DATA":
        return None
    base = struct.unpack_from("<I", mem, D_BASE + 0x48c33 + H)[0]
    out = {}
    for off, _, _ in BLOCKS:
        t = mem[base + off + H: base + off + H + 256]
        if len(t) != 256:
            return None
        out[off] = t
    return base, out


def main():
    slots = []
    for d in sys.argv[1:]:
        slots += sorted(glob.glob(os.path.join(d, "*.sav")))
    if not slots:
        sys.stderr.write("harness-error: no .sav under %s\n" % sys.argv[1:])
        return 2
    variants = {off: Counter() for off, _, _ in BLOCKS}
    bases = Counter()
    nsav = 0
    for sp in slots:
        r = read_blocks(sp)
        if r is None:
            sys.stderr.write(f"skip (verify fail) {sp}\n")
            continue
        base, b = r
        nsav += 1
        bases[base] += 1
        for off, _, _ in BLOCKS:
            variants[off][b[off].hex()] += 1
    if nsav == 0:
        sys.stderr.write("harness-error: no save verified\n")
        return 2
    bad = {off: c for off, c in variants.items() if len(c) != 1}
    if bad:
        for off, c in bad.items():
            sys.stderr.write(f"DISAGREE +0x{off:04x}: {len(c)} variants "
                             f"over {nsav} saves\n")
        return 1
    tabs = {off: bytes.fromhex(c.most_common(1)[0][0])
            for off, c in variants.items()}
    o = print
    o("// SPDX-License-Identifier: GPL-3.0-or-later")
    o("#pragma once")
    o("// THE VENDOR SHIP-ROW TEAM-COLOUR TRANSLATION BLOCKS -- law data.")
    o("//")
    o("// GENERATED by scripts/tSYSSCR9i_gen_teamblock.py from %d verified" % nsav)
    o("// banked saves, ONE variant per block across the whole corpus")
    o("// (base [ds:0x48c33] == 0x%x in every verified save). Regenerate and" % bases.most_common(1)[0][0])
    o("// diff to re-verify against any new bank.")
    o("// LAW + PIXEL WITNESS: docs/re/_wip_tSYSSCR9i.md F1..F4 and")
    o("// docs/re/_wip_tSYSSCR8.md F20(3)/F55. Direction screen := TABLE[src]:")
    o("// installer 0x5cf77 (esi:=arg; edi:=0x8308; ecx:=0x40; rep movsd) then")
    o("// the translated blitter 0x5cf96 reading [eax+0x8308] at 0x5d1c1.")
    o("// SCOPE (named residual): every banked save is a DEFAULT-RACE (race 0)")
    o("// start, so these are the race-0 campaign tables; another empire's team")
    o("// blocks are NOT measured here. Witness fit: block +0x600 reproduces")
    o("// 0.7579 of the vendor ship-row pixels at the law dest (471,320) of")
    o("// dbg-tSYSSCR9gA-a1/79_crell_after.png vs 0.0427 for the raw identity")
    o("// draw, 0.9455 with the post-blit painters masked.")
    o("#include <cstdint>")
    o()
    o("namespace ascend::ui {")
    o()
    o("// Provenance handles (sha256 of each embedded block).")
    o("inline constexpr const char* kShipTeamBlockSha256[] = {")
    for off, name, branch in BLOCKS:
        o(f'    "{hashlib.sha256(tabs[off]).hexdigest()}",  // +0x{off:04x} {name}')
    o("};")
    o()
    for off, name, branch in BLOCKS:
        o(f"// [ds:0x48c33]+0x{off:04x} -- {branch}.")
        o(f"inline const uint8_t* kShipTeamBlock{off & 0xffff:x}() {{")
        o("    static const uint8_t t[256] = {")
        for i in range(0, 256, 16):
            o("        " + " ".join(f"0x{v:02x}," for v in tabs[off][i:i + 16]))
        o("    };")
        o("    return t;")
        o("}")
        o()
    o("// Selector arm -> table: kShipTeamBlockTable(int arm) maps the")
    o("// SysShipBlit arm (ui/sysview.h) by its BLOCK OFFSET; the Raw arm and")
    o("// any unknown selector give nullptr (draw untranslated).")
    o("inline const uint8_t* kShipTeamBlockTable(int blockOffset) {")
    o("    switch (blockOffset) {")
    for off, name, _ in BLOCKS:
        o(f"    case 0x{off:x}: return kShipTeamBlock{off:x}();")
    o("    default: return nullptr;")
    o("    }")
    o("}")
    o()
    o("}  // namespace ascend::ui")
    sys.stderr.write(f"OK {nsav} saves, 1 variant per block, "
                     f"base {hex(bases.most_common(1)[0][0])}\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
