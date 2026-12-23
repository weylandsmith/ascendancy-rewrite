#!/usr/bin/env python3
"""tQ11PLANETPOS W6 census: the vendor's system-view planet positions.

WHAT THIS MEASURES
  Q1  Is the per-system radius ladder drawn from a continuous band, or is it
      DISCRETE (a small set of repeated templates)?
  Q2  Is a system's ladder a truncation of one long ladder, or a per-COUNT
      template (i.e. does n=2 run {a,b} while n=3 runs {a,c,d}, c != b)?
  Q3  Is the azimuth a uniform draw over the circle, or a small pool?

RECORD LAYOUT (measured, not assumed): stride 123 bytes per planet record in
the decompressed save "Memory" blob,
  +0x00 float  field x
  +0x08 float  field z      (y is 0.0 on every record: planets lie ON the plane)
  +0x24 char[] planet name  "<StarBase> <roman>"
THE ARRAY BASE IS NOT A CONSTANT. The first iteration of this script hardcoded
0x26d0df (the base found in one capture's 46.sav) and got GARBAGE on the other
saves -- 211 saves parsed to 11043 "systems" with only TWO distinct azimuths
and nine distinct first-radii, which is the signature of reading floats at a
misaligned offset. Saves differ in where the array sits. locate() therefore
finds the array by STRUCTURE: an offset whose +0x24 name is "<Base> I" and
whose +123 record is the same base at "II", extended for as long as the run
holds, keeping the longest run. A parse is only trusted if it then passes
plausibility() (see there).

Roman parsing is SUBTRACTIVE (IV=4, IX=9) -- an additive parser turns IV into 6
and silently corrupts every derived gap statistic.

Usage:  tQ11PLANETPOS_poolcensus.py [--json out.json] [--saves 'glob,...']
"""
import zipfile, struct, re, math, glob, collections, json, sys, os

RECORD_STRIDE = 123
NAME_OFF = 0x24
ROMAN = re.compile(r"^([A-Z][A-Za-z]{2,}) ([IVX]+)$")
VAL = {"I": 1, "V": 5, "X": 10}


def roman_to_int(s):
    """Subtractive roman numerals: IV=4, IX=9."""
    v, prev = 0, 0
    for ch in reversed(s):
        d = VAL[ch]
        v += -d if d < prev else d
        prev = d
    return v


def name_at(rec):
    raw = rec[NAME_OFF:].split(b"\0")[0]
    if not (3 < len(raw) < 24):
        return None
    try:
        s = raw.decode("ascii")
    except UnicodeDecodeError:
        return None
    return s if ROMAN.match(s) else None


def parse_run(mem, off, max_records=4000):
    """Parse stride-123 records from off while names parse. Returns list of
    (base, numeral, x, z) or None."""
    out = []
    while off + RECORD_STRIDE <= len(mem) and len(out) < max_records:
        rec = mem[off:off + RECORD_STRIDE]
        nm = name_at(rec)
        if nm is None:
            break
        m = ROMAN.match(nm)
        # x is at +0x00, z at +0x08 (each followed by a zero high dword).
        # NOTE: struct.unpack_from("<ff", rec, 0) reads +0x00/+0x04 -- the
        # SECOND value would be the zero padding, silently collapsing every
        # azimuth to 0 or 180. Read the two floats at their own offsets.
        x = struct.unpack_from("<f", rec, 0x00)[0]
        z = struct.unpack_from("<f", rec, 0x08)[0]
        if not (math.isfinite(x) and math.isfinite(z)):
            return None
        out.append((m.group(1), roman_to_int(m.group(2)), x, z))
        off += RECORD_STRIDE
    return out


def locate(mem):
    """Find the planet-record array by structure. A byte scan of every offset
    is too slow over a multi-MB blob, so: regex-find every '<Base> I\\0' name
    (an array always begins at numeral I), take each hit's implied array base
    (name offset - NAME_OFF), and keep the residue class (mod stride) that
    gathers the most hits -- that class is where the array's records live.
    Then parse from the lowest offset in that class. Returns (records, base)
    or (None, None)."""
    hits = collections.defaultdict(list)
    for m in re.finditer(rb"[A-Z][A-Za-z]{2,} I\x00", mem):
        noff = m.start()
        if noff < NAME_OFF:
            continue
        base = noff - NAME_OFF
        hits[base % RECORD_STRIDE].append(base)
    best = None
    for _res, offs in hits.items():
        if len(offs) < 20:
            continue
        offs.sort()
        recs = parse_run(mem, offs[0])
        if recs and (best is None or len(recs) > len(best[0])):
            best = (recs, offs[0])
    return best if best else (None, None)


def plausibility(recs):
    """A parse is only trusted if the floats look like field coordinates.
    Returns (ok, why). Guards against the misaligned-offset failure mode that
    the hardcoded base produced (2 distinct azimuths, 9 first-radii)."""
    if len(recs) < 40:
        return False, "short run"
    rs = [math.hypot(x, z) for _b, _n, x, z in recs]
    lo, hi = min(rs), max(rs)
    if hi > 4000 or lo < 50:
        return False, f"radius range {lo:.0f}..{hi:.0f} implausible"
    az = {round(math.degrees(math.atan2(z, x)), 2) for _b, _n, x, z in recs}
    if len(az) < 8:
        return False, f"only {len(az)} distinct azimuths (misaligned offset)"
    return True, f"{len(recs)} records, {len(az)} azimuths"


def systems(records):
    """Group records into systems: maximal run of same base, numerals from I."""
    out, cur, expect = [], [], 1
    for base, num, x, z in records:
        if num == expect and (not cur or cur[-1][0] == base):
            cur.append((base, num, x, z))
            expect += 1
        else:
            if len(cur) >= 1:
                out.append(cur)
            cur = [(base, num, x, z)] if num == 1 else []
            expect = 2
    if cur:
        out.append(cur)
    return [s for s in out if s and s[0][1] == 1]


def main():
    here = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    argv = sys.argv[1:]
    pats = None
    for a in argv:
        if a.startswith("--saves"):
            pats = a.split("=", 1)[1].split(",")
    if pats is None:
        pats = ["work/r1/r1sav-*/save/*.sav",
                "work/r1/playcap/save-bank-*/*.sav",
                "work/r1/playcap/save/*.sav",
                "work/r1/tP9SHIPGONE-*/save/*.sav"]
    paths = sorted({p for g in pats for p in glob.glob(os.path.join(here, g))})

    allsys, good, bad = [], 0, []
    for p in paths:
        try:
            with zipfile.ZipFile(p) as z:
                mem = z.read("Memory")
        except Exception as e:
            bad.append((p, f"unreadable: {e}"))
            continue
        recs, off = locate(mem)
        if recs is None:
            bad.append((p, "no structurally-valid record array"))
            continue
        ok, why = plausibility(recs)
        if not ok:
            bad.append((p, why))
            continue
        good += 1
        for s in systems(recs):
            if 1 <= len(s) <= 5:
                allsys.append((p, s))

    firsts = collections.Counter()
    ladder = collections.defaultdict(collections.Counter)
    mono = inv = 0
    for _p, s in allsys:
        rs = [math.hypot(x, z) for _b, _n, x, z in s]
        fam = round(rs[0])
        firsts[fam] += 1
        ladder[(fam, len(s))][tuple(round(v, 1) for v in rs)] += 1
        if all(b > a for a, b in zip(rs, rs[1:])):
            mono += 1
        else:
            inv += 1

    az = collections.Counter()
    per_save = collections.Counter()
    for _p, s in allsys:
        for _b, _n, x, z in s:
            az[round(math.degrees(math.atan2(z, x)), 3)] += 1
    print(f"saves parsed OK {good}/{len(paths)}   systems(n<=5)={len(allsys)}"
          f"   planets={sum(len(s) for _, s in allsys)}")
    if bad:
        print(f"rejected saves: {len(bad)}; first few: "
              + "; ".join(f"{os.path.basename(os.path.dirname(p))}/{os.path.basename(p)}: {w}"
                          for p, w in bad[:4]))
    print(f"distinct FIRST radii: {len(firsts)} -> {firsts.most_common(10)}")
    print(f"monotone-in-radius systems: {mono}/{mono+inv}")
    print(f"distinct azimuths overall: {len(az)}  top: {az.most_common(6)}")
    print("\nMODAL LADDER per (family, planet count):")
    for fam in sorted(firsts, key=lambda f: -firsts[f]):
        if firsts[fam] < 20:
            continue
        for n in range(1, 6):
            cell = ladder.get((fam, n))
            if not cell:
                continue
            (best, cnt), = cell.most_common(1)
            share = 100.0 * cnt / sum(cell.values())
            print(f"  base {fam:>4} n={n}: {list(best)}  x{cnt} ({share:.0f}% of cell,"
                  f" {len(cell)} variants)")
    if "--cpp-table" in argv:
        # Regenerate the kPlanetFieldRadiiUnits / kPlanetFieldAzimuthDeg tables
        # in rewrite/src/game/mapgen.h from this corpus. Radii are modal per
        # (family, count) and SET-INDEPENDENT (max spread 0.058 units over 332
        # saves), so ONE ladder per (family, count) serves all three sets;
        # azimuths are per SET, so 3 x 15 = 45 fans. Sets are recovered by
        # taking the three modal azimuth sequences per (family, count); set A
        # is labelled as the one matching the equiangular sequence
        # az_i = -360/n*i within 2 deg (W7c: only A does; B/C fit no rotation
        # of A -- worst single-phase fit 177.3 deg). This is the COMMITTED
        # derivation path for that table; work/r1/tQ11_layout_table.json is
        # under gitignored work/ and is only the working intermediate.
        # VERIFIED 2026-12-23 against the committed header: 15 radius rows and
        # 45 azimuth rows emitted, every azimuth row matching a committed row
        # to <=1.1 deg, every radius row to <=0.072 units (0.0005 field cells --
        # the delta is THIS script's 0.1-unit modal keying above, not a
        # different measurement; the header carries the full float values).
        def wrap(a):
            return (a + 180.0) % 360.0 - 180.0
        azl = collections.defaultdict(collections.Counter)
        for _p, s in allsys:
            fam = round(math.hypot(s[0][2], s[0][3]))
            azl[(fam, len(s))][tuple(round(math.degrees(math.atan2(z, x)), 3)
                                     for _b, _n, x, z in s)] += 1
        print("\nCPP TABLE (radii per (family,count), then azimuth per "
              "(set,family,count)):")
        for fam in sorted(firsts, key=lambda f: -firsts[f]):
            if firsts[fam] < 20:
                continue
            for n in range(1, 6):
                cell = ladder.get((fam, n))
                if not cell:
                    continue
                (best, _c), = cell.most_common(1)
                print(f"  /* fam {fam} n={n} */ {{"
                      + ", ".join(f"{v:.3f}f" for v in best) + "},")
        for fam in sorted(firsts, key=lambda f: -firsts[f]):
            if firsts[fam] < 20:
                continue
            for n in range(1, 6):
                cell = azl.get((fam, n))
                if not cell:
                    continue
                top = [t for t, _c in cell.most_common(3)]
                for t in top:
                    eq = max(abs(wrap(a + 360.0 * i / n))
                             for i, a in enumerate(t))
                    name = "A" if eq <= 2.0 else "?"
                    print(f"  /* fam {fam} n={n} set {name}"
                          f" (equiangular dev {eq:.2f} deg) */ {{"
                          + ", ".join(f"{v:.3f}f" for v in t) + "},")
    if "--json" in argv:
        outp = argv[argv.index("--json") + 1] if len(argv) > argv.index("--json") + 1 else None
        payload = [{"save": p, "system": s[0][0],
                    "radii": [round(math.hypot(x, z), 3) for _b, _n, x, z in s],
                    "az": [round(math.degrees(math.atan2(z, x)), 3) for _b, _n, x, z in s]}
                   for p, s in allsys]
        if outp:
            with open(outp, "w") as fh:
                json.dump(payload, fh)
            print(f"\nwrote {len(payload)} systems -> {outp}")
        else:
            json.dump(payload, sys.stdout)


if __name__ == "__main__":
    main()
