/* NON-MATCHING best attempt: best 94.2% (saved file is 91.7%): only reg alloc of p[0]/a1 compare (target lhu a0=p0, andi v1=a1, slt at,v1,a0 vs ours swapped) and the p[t+1] index order (addu v0,v0,v1); early-return form with >= gave 94.2, nested/!( ) forms worse; local short tbl[16] with --rodata 0x363050-0x363070 works */
#include "symbols.h"

extern unsigned short *FUN_0018d700(void);
extern unsigned short FUN_00168280(unsigned short a);
extern unsigned char D_9B48C0[]; /* 0x22E-byte records */

/* FUN_00167020 0x167020, 512 bytes */
int FUN_00167020(int a0, int a1, unsigned char a2)
{
    short tbl[16] = { 0, 1, 2, 0, 4, 0x10, 0x40, 0, 8, 0x20, 0x80, 0, 0, 0, 0, 0 };
    unsigned short mask;
    unsigned short *p;
    unsigned char *rec;
    unsigned short t;
    int idx;
    int i;
    int cost;
    int v;

    if (a2 == 0) {
        return 1;
    }
    if (a2 == 1) {
        mask = 0;
    } else if (a2 < 18) {
        mask = ((unsigned short *)tbl)[a2 - 2];
    } else if (a2 == 18) {
        mask = 0xff;
    } else {
        mask = ~((unsigned short *)tbl)[a2 - 19] & 0xff;
    }
    p = FUN_0018d700();
    if (p == 0) {
        return 0;
    }
    {
        if ((unsigned char)a1 < p[0]) {
            rec = D_9B48C0 + a0 * 0x22e;
            t = p[(unsigned char)a1 + 1];
            t = t >> 1;
            mask = mask & 0xffff;
            cost = p[t + 1] & 0x1f;
            for (i = 0; i < 64; i++) {
                if (i != 0) {
                    cost -= *(unsigned short *)(rec + idx * 4 + 0x1c);
                    if (cost < 0) {
                        return 0;
                    }
                }
                idx = (*(unsigned short *)(rec + 0x1a) - i + 64) % 64;
                v = (unsigned char)FUN_00168280(*(unsigned short *)(rec + idx * 4 + 0x1e));
                if (mask == 0 && (unsigned short)v == mask) {
                    return 1;
                }
                if ((unsigned short)v & mask) {
                    return 1;
                }
                if ((unsigned short)v != 0) {
                    return 0;
                }
            }
        }
    }
    return 0;
}
