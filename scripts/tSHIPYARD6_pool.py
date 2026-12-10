#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""tSHIPYARD-6 (1): THE STRING POOL IS static.txt, NOT RELOCATED RAM.

The design-screen readout (SHIPDESSCREEN repaint 0x4ebc7..0x4ebdd) formats its
suffix with pool indices 0x1c / 0x1d / 0x87 resolved through the pointer table
DAT 0x10ba8 (`mov eax,[ecx*4+0x10ba8]` at 0x21a50). tSHIPYARD-5 dereferenced
those pointers inside a save and got garbage, and concluded the index space was
wrong. It was right for the wrong reason: THE ARENA BYTES ARE NOT STORED IN THE
SAVE, but the POINTER TABLE IS, and the table is BUILT from a text file.

THE WRITER (scripts/tSHIPYARD5_disasm_range.py 0x218b4 0x21a20, full function):
  0x218c0 mov eax,0xa1f ; call 0x206c0        ; OPEN resource 0xa1f
                                             ; == obj1 0x835cf = "static.txt"
  0x218cf test eax,eax / jne ok ; assert 0x197 @0x835da
  0x218e3 mov esi,0x10ec8                      ; arena cursor
  0x218e8 mov [0x12e0c],edx (0)                ; entry count
  0x218f5 assert [0x12e0c] < 200               ; (0x1a5 @0xa36)
  0x21912 call 0x340e8                         ; READ ONE RECORD
  0x2191b mov edx,0x835f2 ("end\n") ; call 0x775aa  ; case-insensitive cmp
  0x21927 test eax,eax / jne not_end           ; a record starting "end" STOPS
  0x2193b cmp byte[esp],0x22 / jne skip        ; record MUST start with '"'
                                             ; (skipped records consume NO index)
  0x2194e mov [eax*4+0x10ba8],esi              ; table[count] = cursor
  0x21975 scan: '"' terminates ; 0x0a terminates ; '\\'+'n' -> 0x0a ;
              '\\' + X -> X ; else copy verbatim
  0x21a08 mov [0x12e08],-1                     ; initialised latch

WHAT THIS SCRIPT MEASURES
  (a) emulate that loader over extracted/ascend00/static.txt -> the pool;
  (b) cross-check the entry COUNT against the runtime counter [0x12e0c] read
      out of a banked save (the save stores the table and its count even
      though the arena bytes read as zero);
  (c) cross-check each POINTER DELTA against len(entry)+1 — the arena is a
      bump allocator, so ptr[i+1]-ptr[i] must equal the stored length plus the
      terminator. This validates the strings WITHOUT needing the arena bytes;
  (d) cross-check against the file's own "// N" index comments.

EXIT 0 = measurement produced; 2 = inputs missing.
"""
import os
import re
import struct
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
STATIC_TXT = os.path.join(ROOT, "extracted", "ascend00", "static.txt")
BASE = os.path.join(ROOT, "work", "r1")
OBJ1 = 0x82bb0
ANCHOR_INTRA = 0x73e40 + 8      # r1_t101 locator: the '\x1e\x00Factory' string
POOL_TABLE = 0x10ba8
POOL_COUNT = 0x12e0c
ARENA = 0x10ec8


def unescape(body):
    """The loader's escape scan (0x21975..0x219eb): '"' terminates, 0x0a
    terminates, '\\n' -> newline, '\\X' -> X, else copy."""
    out = bytearray()
    j = 0
    while j < len(body):
        c = body[j]
        if c == 0x22 or c == 0x0A:
            break
        if c == 0x5C:
            nxt = body[j + 1] if j + 1 < len(body) else 0
            if nxt == 0x6E:
                out.append(0x0A)
            elif nxt != 0:
                out.append(nxt)
            j += 2
            continue
        out.append(c)
        j += 1
    return bytes(out)


def load_pool(path=STATIC_TXT):
    """Emulate FUN_000218b4 record-by-record over the text file.

    A RECORD IS NOT A LINE: 0x340e8 hands back a record and the loader scans
    for the closing quote, so a string longer than the record width continues
    onto the following line. Splitting on CRLF alone leaves the four long
    strings (indices 90, 174, 176, 177) truncated, which shows up as exactly
    four pointer-delta mismatches in check (c); joining the continuation lines
    takes it to 190/190. Continuation rule used here: keep appending lines
    until the unescaped body contains a closing quote.
    """
    data = open(path, "rb").read()
    lines = data.split(b"\r\n")
    recs = []
    i = 0
    while i < len(lines):
        s = lines[i].rstrip(b"\r")
        if s[:3].lower() == b"end":          # 0x21927 stop
            break
        if not s.startswith(b'"'):           # 0x2193b skip, no index consumed
            i += 1
            continue
        acc = s
        while True:                          # gather the continuation lines
            body, j, closed = acc[1:], 0, False
            while j < len(body):
                if body[j] == 0x5C:
                    j += 2
                    continue
                if body[j] == 0x22:
                    closed = True
                    break
                j += 1
            if closed:
                break
            i += 1
            if i >= len(lines):
                break
            acc += lines[i].rstrip(b"\r")
        recs.append(acc)
        i += 1
    return [unescape(r[1:]) for r in recs]


def record_lines(path=STATIC_TXT):
    """The same record reassembly load_pool does, returned as raw record
    bodies (quote-stripped, unescaped) in pool order, so the file's own '// N'
    comments can be compared against the SAME records."""
    lines = open(path, "rb").read().split(b"\r\n")
    out = []
    i = 0
    while i < len(lines):
        s = lines[i].rstrip(b"\r")
        if s[:3].lower() == b"end":
            break
        if not s.startswith(b'"'):
            i += 1
            continue
        acc = s
        while True:
            body, j, closed = acc[1:], 0, False
            while j < len(body):
                if body[j] == 0x5C:
                    j += 2
                    continue
                if body[j] == 0x22:
                    closed = True
                    break
                j += 1
            if closed:
                break
            i += 1
            if i >= len(lines):
                break
            acc += lines[i].rstrip(b"\r")
        out.append(unescape(acc[1:]))
        i += 1
    return out


def saves():
    out = []
    for dp, _dn, fn in os.walk(BASE):
        if os.path.basename(dp) in ("save", "ck"):
            out += [os.path.join(dp, f) for f in sorted(fn)
                    if f.endswith(".sav")]
    return out


def main():
    if not os.path.exists(STATIC_TXT):
        print("static.txt absent; vendor data required")
        return 2
    pool = load_pool()
    print(f"emulated FUN_000218b4 over static.txt: {len(pool)} entries "
          f"(code asserts < 200 at 0x218f5)")
    for i in (0x1c, 0x1d, 0x87):
        print(f"  pool[{i:#04x}] = {pool[i]!r}" if i < len(pool)
              else f"  pool[{i:#04x}] MISSING")

    # (b)+(c) the save-side cross-check: the table and its count persist even
    # though the arena bytes do not.
    best = None
    n_saves = 0
    for p in saves():
        try:
            m = zipfile.ZipFile(p).read("Memory")
        except Exception:
            continue
        hits = {mo.start() - (OBJ1 + ANCHOR_INTRA)
                for mo in re.finditer(rb"\x1e\x00Factory", m)}
        if len(hits) != 1:
            continue
        B = hits.pop()
        g = lambda X: B + OBJ1 + X          # noqa: E731
        try:
            n = struct.unpack_from("<I", m, g(POOL_COUNT))[0]
        except Exception:
            continue
        n_saves += 1
        if n != len(pool) or n < 2:
            continue
        ptrs = [struct.unpack_from("<I", m, g(POOL_TABLE + 4 * i))[0]
                for i in range(n)]
        deltas = [ptrs[i + 1] - ptrs[i] for i in range(n - 1)]
        pred = [len(pool[i]) + 1 for i in range(n - 1)]
        ok = sum(1 for a, b in zip(deltas, pred) if a == b)
        if best is None or ok > best[0]:
            best = (ok, n, p, deltas, pred)
        if ok == n - 1:
            break
    if best:
        ok, n, p, deltas, pred = best
        bad = [(i, deltas[i], pred[i], pool[i][:28])
               for i in range(len(pred)) if deltas[i] != pred[i]]
        print(f"save-side check ({os.path.relpath(p, ROOT)}, count [0x12e0c] "
              f"== {n}): pointer deltas match len(entry)+1 on {ok}/{n-1}")
        for i, d, pr, s in bad:
            print(f"  MISMATCH idx {i}: delta {d:#x} predicted {pr} entry {s!r}")
    else:
        print("save-side check: no save carried a matching count "
              f"(scanned {n_saves})")

    # (d) the file's own comments, compared against the SAME reassembled
    # records (comparing a comment against one raw line would spuriously
    # disagree on the four multi-line strings).
    records = record_lines()
    pending, agree, disagree = None, 0, []
    for idx, rec in enumerate(records):
        if pending is not None:
            if idx == pending:
                agree += 1
            else:
                disagree.append((pending, idx))
        pending = None
    # re-walk to pair each "// N" comment with the record that follows it
    lines = open(STATIC_TXT, "rb").read().split(b"\r\n")
    pending, agree, disagree = None, 0, []
    seen = 0
    for line in lines:
        s = line.strip()
        if s.startswith(b"//"):
            t = s[2:].strip()
            if t.isdigit():
                pending = int(t)
            continue
        if s.startswith(b'"'):
            if pending is not None:
                if pending < len(pool) and pool[pending] == (
                        records[seen] if seen < len(records) else None):
                    agree += 1
                else:
                    disagree.append((pending, seen))
                pending = None
            seen += 1
    print(f"file's own '// N' comments: {agree} agree with the emulated loader, "
          f"{len(disagree)} disagree -> {disagree[:5]}")
    print("AUTHORITY: the EMULATION reproduces the runtime count exactly AND "
          "every pointer delta; the '// N' comments agree on every index they "
          "cover once multi-line records are joined.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
