/* NON-MATCHING best attempt: best 83.2% (was 68.4%): --rodata 0x3df400 0x3df434 owns the jump table; big gain from hoisting every loop-invariant into explicit locals before loop 2 in target order (hi, busy=g_9bd590, mode, sc=g_9bd9d0, f4, fx, sd, po, g95, g97, pb03, pb0a, e, ph2, tgt, pp8, base, pp4, mask) plus switch(row[i]){case 12:} and in=0 in the else of (mode==8&&g95==9). Left: pl copied to s3 (target only s1=pl&0xff; try int param / local copy), frame 0xe0 vs 0xf0 (target spills base, mask and pp4 to sq slots 0xa0/0xc0/0xd0, ours only one), flag kept in s3 via move vs target li 1 (try flag as separate constants), 0xe612 const placement. 3 attempts */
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
    int busy;
    unsigned char mode;
    unsigned char sc;
    int f4;
    int fx;
    Side *sd;
    unsigned char po;
    unsigned char g95;
    unsigned char g97;
    unsigned char *pb03;
    unsigned char *pb0a;
    KEnt *e;
    unsigned short *ph2;
    char *tgt;
    int **pp8;
    unsigned char *base;
    int **pp4;
    unsigned short *mask;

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
    busy = g_9bd590;
    mode = g_gameMode;
    sc = g_9bd9d0;
    f4 = g_1d4d918 & 4;
    fx = g_1d4d918 & 0x20100;
    sd = &g_sides[pl];
    po = g_practice.o0;
    g95 = g_9e95c0;
    g97 = g_9e9730;
    pb03 = &sd->b03;
    pb0a = &sd->b0a;
    e = &g_9e8af0_t[pl];
    ph2 = &e->h2;
    tgt = g_9e8b10_t + pl * 0x4b4;
    pp8 = &g_9e8af0_t[g97].p8;
    base = g_9cb290 + pl * 0xe612;
    pp4 = &e->p4;
    mask = g_3663f0;
    for (i = 0; i < 8; i++) {
        if (r & mask[i]) {
            switch (row[i]) {
            case 12:
                if (!hi && !busy && mode != 14 && sc != 0xff && f4 && !fx) {
                    unsigned short m = sd->member[*pb03].m01;
                    int flag = 0;
                    if (*pb0a == 1) {
                        flag = 1;
                    } else if (mode == 8 && po == 1) {
                        flag = 1;
                    }
                    if (mode == 8 && g95 == 9) {
                        if (pl == g97) {
                            e->b0 = 3;
                            *ph2 = 0;
                            *pp8 = (int *)tgt;
                        }
                    } else {
                        if (flag) {
                            e->b0 = 3;
                            *ph2 = 0;
                            *pp4 = (int *)(base + m * 1202);
                        }
                        in = 0;
                    }
                }
                break;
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
