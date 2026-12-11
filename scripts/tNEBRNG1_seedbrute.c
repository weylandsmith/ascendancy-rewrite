/* tNEBRNG-1: brute-force the MSVC LCG seed reproducing one vendor nebula ring
 * table, from the generator transcribed at 0x22728 (docs/re/_wip_tNEBRNG1.md).
 *
 * Law:  n=9, az_i = 40*i + (r1_i % 30) - 15 deg
 *       x = 1000*cos(rad), z = -1000*sin(rad)   (0x5324c rotate-about-y)
 *       y = (r2_i % 600)                        (-300 then +300.0f cancel)
 *       LCG 0x7824f: s = s*0x41c64e6d + 0x3039 ; out = (s>>16)&0x7fff
 *
 * Usage: seedbrute j0 h0 j1 h1 ... j8 h8
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define A 0x41c64e6dU
#define C 0x3039U
static const float PI180 = 0.017453292f; /* ds:0x88b88, measured in image */

static inline uint32_t nxt(uint32_t s) { return s * A + C; }
static inline uint32_t out(uint32_t s) { return (s >> 16) & 0x7fffU; }

int main(int argc, char **argv) {
    if (argc < 19) { fprintf(stderr, "need 9 pairs j h\n"); return 2; }
    int j[9], h[9];
    for (int i = 0; i < 9; i++) { j[i] = atoi(argv[1 + 2*i]); h[i] = atoi(argv[2 + 2*i]); }

    int hits = 0;
    for (uint64_t s0 = 0; s0 < 0x100000000ULL; s0++) {
        uint32_t s = nxt((uint32_t)s0);
        if ((int)(out(s) % 30U) != j[0]) continue;
        s = nxt(s);
        if ((int)(out(s) % 600U) != h[0]) continue;
        int ok = 1;
        for (int i = 1; i < 9 && ok; i++) {
            s = nxt(s); if ((int)(out(s) % 30U)  != j[i]) { ok = 0; break; }
            s = nxt(s); if ((int)(out(s) % 600U) != h[i]) { ok = 0; break; }
        }
        if (!ok) continue;
        printf("HIT seed0=0x%08x (%llu)\n", (uint32_t)s0, (unsigned long long)s0);
        s = (uint32_t)s0;
        for (int i = 0; i < 9; i++) {
            s = nxt(s); uint32_t r1 = out(s);
            s = nxt(s); uint32_t r2 = out(s);
            int az = 40*i + (int)(r1 % 30U) - 15;
            float rad = (float)az * PI180;
            printf("  i=%d r1=%5u r2=%5u az=%4d x=%10.4f z=%10.4f y=%5.0f\n",
                   i, r1, r2, az,
                   (float)(1000.0*cos((double)rad)),
                   (float)(-1000.0*sin((double)rad)),
                   (double)(r2 % 600U));
        }
        if (++hits >= 4) break;
    }
    if (!hits) printf("NO SEED FOUND in 2^32\n");
    return hits ? 0 : 1;
}
