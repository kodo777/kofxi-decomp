/* NON-MATCHING best attempt: best 83.2% (this run 73.4/77.3/70.7%, all with the optsweep pragma opt_repositioncode on): findings to combine: (1) first switch needs an explicit 'case 12: break;' (target jtbl has 13 entries, 0 and 12 -> loop end; ours had sltiu 12), (2) 'unsigned char flag' gives target daddiu s6,zero,1 instead of move from v0, (3) param renamed pl_ plus 'int pl = pl_;' removes the extra move a0->s3 and second andi 0xff (target keeps only s1), same length 1008 but objdiff dropped to 70.7% since the loop-2 prologue scheduling moved (g_gameMode load before g_9e9478; 0xe612/g_9e8b10/s3=0 order). Still left: frame 0xe0 vs 0xf0 (target sq-spills base 0xa0, mask 0xc0, pp4 0xd0), early return as 'bnez v0; b epilogue; move v0,zero' vs ours 'beqz at, far'. Next: start from (1)+(2)+(3) with and without the pragma. 3 attempts */
#include "symbols.h"
#include "scene.h"

extern unsigned char g_9cb250[];
extern unsigned char g_9cb290[];
#include "practice.h"
extern unsigned char g_9e9730;
extern unsigned short g_keyFuncButtons[];
extern unsigned short g_3663f0[];
extern unsigned char g_9be8c0[];
extern unsigned short pad_readButtons(int, int, int);

typedef struct { unsigned char b0; unsigned char b1; unsigned short h2; int *p4; int *p8; } KEnt;
#define g_9e8af0_t ((KEnt *)&g_9e8af0)
#define g_9e8b10_t (&g_9e8b10)

/* pad_mapKeyConfigButtons 0x1A28B0, 1008 bytes */
#pragma push
#pragma opt_repositioncode on
unsigned short pad_mapKeyConfigButtons(unsigned char pl_, unsigned short in)
{
    unsigned short out = 0;
    int pl = pl_;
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
                out |= g_keyFuncButtons[row[i]];
                break;
            case 12:
                break;
            }
        }
    }
    r = pad_readButtons(pl, 0, 0);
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
                    unsigned char flag = 0;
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
#pragma pop
