/* NON-MATCHING best attempt: best 68.4%: structure right (switch 1..11 -> g_3663d0[t], mask loop g_3663f0, second loop with hoisted globals) but target spills 128-bit pointers (sq/lq at sp+0xa0..0xd0, frame 0xf0 vs ours 0xb0) and register allocation differs (a-regs hoisted vs s-regs); jump table owned by C needs --rodata 0x3df400 (not tried); 2 attempts */
#include "symbols.h"
#include "scene.h"

extern unsigned char g_9cb250[];
extern unsigned char g_9cb290[];
#include "practice.h"
extern unsigned char g_9e9730;
extern unsigned short g_3663d0[];
extern unsigned short g_3663f0[];
extern unsigned char g_9be8c0[];
extern unsigned short FUN_001a3420(int, int, int);

typedef struct { unsigned char b0; unsigned char b1; unsigned short h2; int *p4; int *p8; } KEnt;
#define g_9e8af0_t ((KEnt *)&g_9e8af0)
#define g_9e8b10_t (&g_9e8b10)

/* FUN_001a28b0 0x1A28B0, 1008 bytes */
unsigned short FUN_001a28b0(unsigned char pl, unsigned short in)
{
    unsigned short out = 0;
    unsigned char *row;
    unsigned short i;
    unsigned short r;
    unsigned int hi;
    Side *sd;
    KEnt *e;
    KEnt *e2;

    if (pl >= 2) {
        return 0;
    }
    row = &g_9cb250[pl * 9];
    for (i = 0; i < 8; i++) {
        if (in & g_3663f0[i]) {
            switch (row[i]) {
            case 1: case 2: case 3: case 4: case 5: case 6:
            case 7: case 8: case 9: case 10: case 11:
                out |= g_3663d0[row[i]];
                break;
            }
        }
    }
    r = FUN_001a3420(pl, 0, 0);
    hi = g_9e9478 & 0xff000000;
    sd = &g_sides[pl];
    e = &g_9e8af0_t[pl];
    e2 = &g_9e8af0_t[g_9e9730];
    for (i = 0; i < 8; i++) {
        if ((r & g_3663f0[i]) && row[i] == 12 && !hi && !g_9bd590 &&
            g_gameMode != 14 && g_9bd9d0 != 0xff && (g_1d4d918 & 4) &&
            !(g_1d4d918 & 0x20100)) {
            unsigned char m = sd->member[sd->b03].m01;
            int flag = 0;
            if (sd->b0a == 1) {
                flag = 1;
            } else if (g_gameMode == 8 && g_practice.o0 == 1) {
                flag = 1;
            }
            if (g_gameMode == 8 && g_9e95c0 == 9) {
                if (pl == g_9e9730) {
                    e->b0 = 3;
                    e->h2 = 0;
                    e2->p8 = (int *)(g_9e8b10_t + pl * 0x4b4);
                }
            } else if (flag) {
                e->b0 = 3;
                e->h2 = 0;
                e->p4 = (int *)(g_9cb290 + pl * 0xe612 + m * 1202);
                in = 0;
            }
        }
    }
    if (in & 0x10) out |= 1;
    if (in & 0x40) out |= 2;
    if (in & 0x80) out |= 4;
    if (in & 0x20) out |= 8;
    *(int *)(g_9be8c0 + pl * 0xa0) = 1;
    return out;
}
