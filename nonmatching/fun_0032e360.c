/* NON-MATCHING best attempt: best 55.0%: 12-arg GS packet builder (args 8-11 on stack); (Pkt*)0x1DDE510 gives 55% with per-store lui; extern char g_1dde510[] cast gives target's lui/addiu base form (51%) but reg alloc (target t4 base, v0/v1 temps) and store order differ. Tried: &struct (per-access lui), array, char array, abs ptr */
#include "symbols.h"

typedef struct Pkt1dde510 {
    unsigned long long q[14]; /* 0x00 */
    int w[24];                /* 0x70 */
} Pkt1dde510;

extern char g_1dde510[];
extern __int128 g_1dde500;
extern __int128 g_1dde5e0;

#define W(off) p->w[((off) - 0x70) / 4]

/* FUN_0032e360 0x32E360, 640 bytes */
void FUN_0032e360(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11)
{
    Pkt1dde510 *p = (Pkt1dde510 *)g_1dde510; /* 51.0%: base lui/addiu form matches target (t4 base) but reg alloc/sched differs; (Pkt1dde510 *)0x1DDE510 gave 55.0% */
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
    if (g_9cb280) {
        int t = a1 * 16 + 0x7000 - 0x8000;
        W(0x94) = (t * 0x1C0 / 480) & ~0xF;
    } else {
        W(0x94) = a1 * 16 + 0x7000;
    }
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
    if (g_9cb280) {
        int t = a3 * 16 + 0x7000 - 0x8000;
        W(0xC4) = (t * 0x1C0 / 480) & ~0xF;
    } else {
        W(0xC4) = a3 * 16 + 0x7000;
    }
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
