/* NON-MATCHING best attempt: best 58.3% (same length 636 B): struct-ptr base (Pkt*)g_1dde510 + opt_loop_invariants off pragma + x = a*16+0x7000; if (g_9cb280) x = ((x-0x8000)*0x1C0/480 + 0x8000) & ~0xF (saved attempt lacked the +0x8000). Left: target is if/else with sll/addiu 0x7000 then addiu -0x8000 unfolded inside the taken branch (try an inline helper scale(int x) taking a1*16+0x7000), target CSEs a8+8/a9+8/a10+8/a11 into t0/a0/v1/v0 across the branch (try explicit locals), base in t4 vs ours v0. char *b base form folds each store to lui %lo(g+off) (36%) */
#include "symbols.h"

typedef struct Pkt1dde510 {
    unsigned long long q[14]; /* 0x00 */
    int w[24];                /* 0x70 */
} Pkt1dde510;

extern char g_1dde510[];
extern __int128 g_1dde500;
extern __int128 g_1dde5e0;

#define W(off) p->w[((off) - 0x70) / 4]

#pragma push
#pragma opt_loop_invariants off
/* FUN_0032e360 0x32E360, 640 bytes */
void FUN_0032e360(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11)
{
    Pkt1dde510 *p = (Pkt1dde510 *)g_1dde510;
    int x;
    W(0x90) = a0 * 16 + 0x6C00;
    p->q[8] = 5;
    p->q[0] = 0x1000000000000005ULL;
    W(0x74) = a5;
    p->q[1] = 14;
    W(0x70) = a4;
    p->q[3] = 63;
    p->q[2] = 0;
    W(0x78) = 0;
    W(0x7C) = 0;
    p->q[5] = 6;
    p->q[4] = 0x2007D00665423480ULL;
    p->q[6] = 96;
    p->q[7] = 20;
    p->q[9] = 8;
    p->q[10] = 1;
    p->q[11] = 70;
    p->q[12] = 0x60AB400000008001ULL;
    p->q[13] = 0x513513ULL;
    W(0x84) = a9 + 8;
    W(0x88) = a10 + 8;
    W(0x80) = a8 + 8;
    W(0x8C) = a11;
    x = a1 * 16 + 0x7000;
    if (g_9cb280) {
        x = ((x - 0x8000) * 0x1C0 / 480 + 0x8000) & ~0xF;
    }
    W(0x94) = x;
    W(0xBC) = a11;
    W(0xA0) = a6;
    W(0xA4) = a7;
    W(0x98) = -22477;
    W(0xB0) = a8 + 8;
    W(0xB4) = a9 + 8;
    W(0xB8) = a10 + 8;
    W(0xC0) = a2 * 16 + 0x6C00;
    W(0x9C) = 0;
    W(0xA8) = 0;
    W(0xAC) = 0;
    x = a3 * 16 + 0x7000;
    if (g_9cb280) {
        x = ((x - 0x8000) * 0x1C0 / 480 + 0x8000) & ~0xF;
    }
    W(0xC4) = x;
    W(0xC8) = -22477;
    W(0xCC) = 0;
    g_1dde500 = 0;
    *(int *)&g_1dde500 = 0x1000000D;
    g_1dde5e0 = 0;
    *(int *)&g_1dde5e0 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1dde500);
    while (g_1000a000 & 0x100) {
    }
}
#pragma pop
