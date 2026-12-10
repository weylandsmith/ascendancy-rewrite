# tSYS2LANES-6 WIP — the eight structurally-flagged tail lanes (G3b/G3c)

Assignment: docs/STATE.md NEXT ACTION tSYS2LANES-6. Banked saves + static
disasm only. Harness: scripts/tSYS2LANES5_census2.py conventions (pointer law
guest linear = DS + image offset, DS = 0x242000 + H; lane pool DS+0x16147,
count WORD DS+0x177d3, stride 0x27; star count WORD DS+0x16145).

## F1 (G3c) — THE "5 UNRESOLVED ENDPOINTS" WERE A KEYING BUG IN THE HARNESS,
## AND THE TRUTH IS BIGGER: lane endpoints key at NAME+0x1c, and two of them
## point at EMPTY star slots BELOW the star array.

The tSYS2LANES5_census2.py key was broken: it built the key dict as
`p + H - 0x1c` (p = the *image* address find_star_names returns, whose NAME is
read at p+H) but looked it up with `a - H` (a = the guest-linear endpoint
pointer). The two sides differ by 2H, so with H=0x88 NOTHING matched — which is
why F4 reported "53/58 resolved" from one script and census2's dump printed RAW
for every lane. MEASURED KEY LAW (scripts/tSYS2LANES6_key.py, t338 56.sav,
delta histogram over all 116 endpoints):

    star NAME read address == lane_endpoint_pointer - 0x1c     111/116 hits
    (mode +0x1c; the only other deltas are -0xa4 x3 and -0x44 x2 — the five
     misses below, which are just TWO distinct pointers)

So the endpoint pointer is the star record's NAME address + 0x1c (record base =
name - 0x1c per r1_star_table, i.e. pointer = base + 0x38). With that key
111/116 = 95.7% of endpoints resolve to a NAMED star.

THE FIVE MISSES (t338 56.sav; scripts/tSYS2LANES6_g3c2.py dumps 0x40 bytes at
each, plus 96-byte record dumps at the grid slots):
  key 0x255ba9 = first_named_star(0x255c69 "Vega") - 192  -> grid slot -2
      referenced by lane 0 endpoint A, lane 25 endpoint B, lane 41 endpoint B
  key 0x255c09 = first_named_star - 96                    -> grid slot -1
      referenced by lane 1 endpoint A, lane 34 endpoint B
Both target records are STRIDE-96-ALIGNED and ENTIRELY ZERO across the whole
96-byte record: name empty, idx(name-0x18)=0, xyz(name-0x14)=(0,0,0),
sentinel(name-0x20)=0, all five planet pointers (name+0x2A) = 0. Slots -4..-3
are likewise zero; slots +50..+53 (above the named run) are likewise zero
(slot +50's sentinel is 0xffffffff, the only nonzero byte in that region).
CONSEQUENCE: G3c is NOT "a different record class" and NOT "unnamed extra
star-pool records" — they are EMPTY star-class records. The lane table holds
five endpoints into unpopulated star slots: 3 lanes into slot -2 (a would-be
3-lane hub) and 2 lanes into slot -1.

CRUCIAL FOR THE ASSIGNED TASK: the eight FLAGGED tail lanes (50..57) all
resolve to named stars (F5's claim re-confirmed with the corrected key), and
the five empty-slot endpoints are on UNFLAGGED lanes 0,1,25,34,41. So G3c does
not explain the tail-lane flag. Full corrected lane table for 56.sav is printed
by tSYS2LANES6_key.py (58 lanes, flag, +0x20, both endpoint names).

## F2 (G3b item 2c) — THE BULK LOAD IS FOUND: 0x234a4 IS THE MAP/LANE BUILD,
## AND ITS LANE-FILLER IS 0x23e00. The lane pool is NOT loaded from a file.
Static disasm (scripts/tSHIPYARD2_disasm.py RANGE="0x234a4 0x23700" 0x234a4;
game base ebp/edi/ecx = DS+0x12e10, so disp 0x3337 = lane pool DS+0x16147 and
disp 0x49c3 = lane count DS+0x177d3 — both found by a disp32 scan for the
ebp-relative forms, which the earlier absolute-only scan could not see):

    0x234a4  push ebx/ecx/edx; mov ecx,eax            ; ecx = game base
    0x234a9  mov  ebx,0x168c                          ; LENGTH = 0x168c = 5772
    0x234ae  add  eax,0x3337                          ; eax = LANE POOL DS+0x16147
    0x234b5  call 0x76e30  (edx=0)                    ; MEMSET(pool, 0, 0x168c)
    0x234ba  mov  ebx,0xffffffff
    0x234bf  mov  word [ecx+0x49c3],0                 ; LANE COUNT = 0  (0x177d3)
    0x234c8  call 0x23e00                             ; *** THE LANE FILLER ***
    0x234cd  mov  word [ecx+0x32dd1],2
    0x234d6  loop: edx=[ecx+0x32dcf]>>16; if <=1 ret;
                   zero per-star word [ecx+edx*96+0xdbb] for all stars
                   call 0x24018 ; call 0x2446c ; loop
CAPACITY CONSEQUENCE (measured arithmetic, not inference): memset length
0x168c = 5772 = 148 x 0x27 EXACTLY, so the lane pool has fixed capacity 148
RECORDS and the count at DS+0x177d3 is a RUNTIME-APPENDED count starting from
zero — the "count has no disp32 writer" mystery from tSYS2LANES5 F3 is
answered: 0x234bf zeroes it and the filler at 0x23e00 (and its callees)
increments it. There is no file that carries 58 lanes.
SECOND CONSEQUENCE: fn 0x2446c — the ONLY bit0-setter of lane+0x23 (0x247f7,
tSYS2LANES5 F1) — is called at 0x23513 INSIDE THIS MAP-BUILD LOOP (its single
caller 0x23513, previously described as "the ship-move/arrival pass"). So the
flag is set during map build, which is exactly what the census invariant
(flag == index >= star count, zero transitions over 170 turns, identical in two
games) requires. The setter and the invariant are now in one call graph.

## F3 (G3b item 2c) — THE LANE POOL IS GENERATED AT MAP BUILD, NOT LOADED.
## THE TAIL-LANE FLAG IS A CREATION-PROVENANCE BIT SET BY THE GROUP-CONNECTION
## PASS 0x2446c. Static disasm (tSHIPYARD2_disasm.py, recursive descent):

ALLOCATOR 0x24834 (called ONLY from 0x21ad8; scripts/tSYS2LANES6_scan.py found
the ebp-relative disp32 sites: pool disp 0x3337 at 0x234af/0x23613/0x248a3/
0x25253/0x25aa4/0x26188/0x261c7; lane-count disp 0x49c3 at 0x226bd/0x22d66/
0x22d8e/0x234c2/0x248b7/0x25a93/0x25b69/0x26179/0x26230 — the
"no writer of ds:0x177d3" mystery in tSYS2LANES5 F3 was an ABSOLUTE-SCAN
artifact: the writers use [ebp+0x49c3] with ebp = game base DS+0x12e10):
  0x24856 ebx = [game+0x49c1]>>16 = lane count (DS+0x177d3, the census count);
  0x2485f CAPACITY GUARD: if count == 0x94 (148) return 0 — and the build
        memset (below) clears 0x168c = 5772 = 148 x 0x27 bytes EXACTLY: the
        lane pool capacity 148 is MEASURED, two ways.
  0x2486b..0x24893 ADJACENCY GUARD: matrix byte [game+0x32ddb + ia*100 + ib]
        (lea chain = *100, 100x100 matrix at DS+0x45beb) must be 0 else ret 0
        — no duplicate lane, ever (matches the F2 census: 0 dupes in 34 banks).
  0x24895 edx = pool + count*0x27 (lea/add/sub/shl chain = 39*count);
        lane+0 = star-A ptr, lane+4 = star-B ptr, lane+0x20 = 0 (mask zeroed
        at allocation); 0x248b4 inc word [game+0x49c3] (append, count++);
        matrix[ia][ib] = matrix[ib][ia] = 1 (symmetric).
FIND-OR-CREATE 0x21ad8 (0x24834's only caller): checks per-star lane counts
([star+0x42]>>16 vs WORD table 0x88f76/0x63c6 indexed by [star+0]) then calls
the allocator, writes the lane pointer into BOTH stars' slot arrays
([star+0x2c] + count*4 — this IS r1_star_table's "stride-0x27 sub-pool
pointers at name+0x10": star record base = name-0x1c, so +0x2c = name+0x10 ✓).
MAP BUILD 0x234a4 (F2 above): memset pool 0, count=0, call 0x23e00 (the base
generator: zeroes the 100x100 matrix [game+0x32ddb..+0x2710 bytes], walks
stars x stars with the adjacency matrix, cap counter 0x1388=5000), then the
loop 0x234d6 (while [game+0x32dcf]>>16 > 1) calls 0x24018 (group builder:
group array game+0x30701 stride 0x19e, count word game+0x32dd1, centroid at
group+0x192 = mean of member xyz, members = u32 ptrs at group+0) and 0x2446c.
FLAG SETTER: 0x2446c iterates the group records, per member calls the
find-or-create 0x21ad8, and at 0x247f7 `or byte [esi+0x23],1` on the RETURNED
lane (found-or-created), plus `or byte [edi+0x18],1` + `or byte [[esp+0x4c]
+0x18],1` on BOTH endpoint stars. The base generator 0x23e00 allocates lanes
WITHOUT setting the flag. THEREFORE lane+0x23 bit0 = "this lane was created
by the group-connection pass 0x2446c", and the census invariant
flag == (index >= 50 = star count) is the CONSEQUENCE of: generator lanes are
appended first (0..n_stars-1... exactly 50 in both observed games), the group
pass appends afterwards (50..57 campaign, 50..55 tutorial), and the adjacency
guard means the pass NEVER hits an existing lane (0 dupes in 34 banks — every
pair it requested was new, so every flag lands on a tail index and on nothing
else). The pass adds REDUNDANT connections: every endpoint of a flagged lane
also appears in head lanes (56.sav: Arcturus, Corncob, Buntrusol, Hope,
Ephemera, Gravitus, Smorgasbord, Cambria, Barataria, Sirverei, Oslo, Zilker,
Phoebe, Crell, Vega all head-connected).

## F4 (G3b CLOSED) — WHAT THE EIGHT TAIL LANES ARE: THE INTER-CLUSTER
## CONNECTOR SET. The head graph (lanes 0..n_stars-1) is DISCONNECTED; each
## flagged lane joins two different head components, and adding the flagged
## lanes makes the map exactly 1 component (measured, scripts/tSYS2LANES6_conn.py):
  t338 56.sav: head = 50 lanes, 7 components over 47 stars; tail = 8 lanes,
    0/8 redundant (every tail edge joins two DIFFERENT head components);
    head+tail = exactly 1 component.
  tutorial 41.sav (bank-t273-tutorial645): head = 6 components over 48 stars;
    tail = 6 lanes, 0/6 redundant; head+tail = exactly 1 component.
This is the measured meaning of the flag: bit0 = "created by the group-
connection pass 0x2446c" (F3 static law) == "edge added to merge star groups
into one connected galaxy" (the pass's only job, and 0/14 redundancy across
two independent maps is the witness). The generator (0x23e00) builds per-
cluster lanes first (indices 0..n-1), the connector pass appends afterwards
(tail indices) — hence the tSYS2LANES-5 census invariant flag == (index >=
star count) with zero transitions. The 56.sav tail edges verbatim:
  50 Arcturus-Corncob, 51 Buntrusol-Hope, 52 Ephemera-Gravitus,
  53 Smorgasbord-Cambria, 54 Barataria-Sirverei, 55 Oslo-Zilker,
  56 Phoebe-Crell, 57 Buntrusol-Vega.
CALL CHAIN (all static, tSHIPYARD2_disasm.py recursive descent):
  0x22714 -> 0x234a4 map build (memset pool 0x168c=148*0x27, count=0,
    0x23e00 generator, then per-group loop: 0x24018 group builder + 0x2446c)
  0x2446c -> 0x21ad8 find-or-create lane -> 0x24834 allocator (append,
    adjacency-matrix guard at game+0x32ddb [ia*100+ib], capacity 148)
  0x2446c then `or byte [lane+0x23],1` at 0x247f7 on the returned lane +
    `or byte [starA+0x18],1` / `or byte [starB+0x18],1`.
  The 0x23e00 generator's own allocator calls leave bit0 CLEAR.
  0x226e4 (callers 0x2142e, 0x214b0, 0x24f8f, 0x52cb6, 0x52dfe) resets
  counts; the SAVE-LOAD path 0x26176 restores lane count + records from the
  save image (0x26176 `mov [edi+0x49c3],ax` then per-lane load at 0x261a0
  rebuilding star back-pointers) — the flag persists with the save, so a
  loaded game keeps its connectors flagged (matches the 33-bank census).

## F5 (G3c CLOSED) — THE "5 UNRESOLVED ENDPOINTS" ARE PHANTOM STAR SLOTS
-2 AND -1 BELOW THE STAR ARRAY; see F1. Measured across the whole bank (all
33 campaign banks + tutorial, scripts/tSYS2LANES6_g3b.py + this session's
phantom census): the phantom set is IDENTICAL in every bank — campaign lanes
{0A,25B,41B -> slot -2; 1A,34B -> slot -1}, tutorial {0A->-2, 1A->-1}. The
records are all-zero (name, index, xyz, lane-count). KEY LAW CORRECTION:
lane endpoint pointer == star NAME address + 0x1c == star record base + 0x38
(the tSYS2LANES5_census2.py key `p+H-0x1c` looked up with `a-H` mismatched by
2H — every lane printed RAW). With the corrected key, 111/116 endpoints in
56.sav resolve to named stars and the 5 phantoms are star-array slots -1/-2
(slot base = game+0xdb5+0x1c; slot k name addr = base + 96k). The lane
allocator 0x24834 indexes the star array as [game+0x32ddb+ia*100+ib] with ia
from `[starA+2]>>16` — the phantoms are lanes whose endpoint star-index was
-1/-2 when the record was written (allocator guard absent: it writes lane+0/+4
from the caller's star POINTERS, which came from array slots below index 0).
NOT the tail-lane question (tail endpoints all resolve); an artifact of the
generator's neighbour scan at 0x23ef4 stepping off the array edge.

## F6 (2b CLOSED, negative) — the lane+0x20 mask byte is NOT flag-related:
value families identical flagged vs unflagged across all 34 banks
(flagged {1,3,6,7,11,15} vs unflagged {1,3,6,7,11,15}; 56.sav flagged
{3,7,11,15}). 0x89324 (viewer-race mask) is 0 in all campaign banks. The
allocator zeroes +0x20 at creation (0x248ab `mov byte [edx+0x20],0`); the
visibility writer 0x273b6..0x273d5 sets it per viewer race — same mechanism
for head and tail lanes.

## F7 (item 3) — PORT DECISION. rewrite/src/game/mapgen.h struct Lane {a,b}
has no flag; the port generates its own lanes and draws them uniformly
(sysview.cpp lane draws carry no per-lane colour). The vendor law now known:
connector lanes are PERMANENTLY red-flagged (0x29c81 `mode 0 && bit0 -> RED
0x70+(c>>1)`, tSYS2LANES-5). Two port-fidelity options for the next task:
(a) model the flag: port mapgen already builds connectivity — mark the lanes
whose addition merged two components (Union-find at generation) and draw them
red; (b) leave the port uniform and record the law in mapgen.md only.
NOT DONE THIS ITERATION (no code change made): seam L1 stays open.

## CONCLUSION (tSYS2LANES-6): G3b CLOSED at measurement — the tail lanes are
the group-connector edges appended by map-build pass 0x2446c after the
generator, flag = creation-provenance bit (0x247f7), permanently red under
the colour law; G3c CLOSED — the 5 unresolved endpoints are phantom star
slots -1/-2, unrelated to the tail, and the census key law is
name_addr = ptr - 0x1c. Lane pool CAPACITY 148 measured two ways (memset
0x168c at 0x234a9; allocator guard cmp 0x94 at 0x2485f). Scripts:
tSYS2LANES6_key.py (key law), _g3c2.py (phantom records), _g3b.py (bank-wide
dup/mask/phantom census), _rawcmp.py (flag-distinguishing byte census),
_conn.py (component test), _scan.py (disp32 site scan incl. ebp-relative).
