/* NON-MATCHING best attempt: best 93.9%: only li v0,2 placement and y in a3 vs a0 differ (switch, int locals x,y hoisted); tried if/else, case order, in-case loads, int k, short locals (adds dsll32/dsra32), int param &0xff with if-chain (swaps blocks), switch on uchar param w/o k (same 93.9) */
#include "symbols.h"

/* FUN_00321ac0 0x321AC0, 144 bytes */
int FUN_00321ac0(short *a, int *b, unsigned char kind)
{
    int x = a[1];
    int y = a[0];
    switch (kind) {
    case 1:
        b[2] = 0;
        b[4] = y << 8;
        b[6] = 0;
        b[12] = 0;
        b[9] = 0;
        ((char *)b)[32] = 16;
        ((short *)b)[32] = x >> 8;
        b[17] = 0;
        break;
    case 2:
        b[3] = 0;
        b[5] = y << 8;
        b[7] = 0;
        b[13] = 0;
        b[10] = 0;
        ((char *)b)[33] = 16;
        ((short *)b)[33] = x >> 8;
        b[18] = 0;
        break;
    }
    return 4;
}
