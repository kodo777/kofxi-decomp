/* NON-MATCHING best attempt: best 97.0%: switch body order 1,2,3,4 right; target has explicit case 0 as separate beqzl (delay slot lh) plus default b to tail; adding case 0/default merges or duplicates tail (89.8%/83.7%) */
#include "symbols.h"

extern int FUN_0018a010(int p);
extern int FUN_00183570(int *p, int a);

/* FUN_001410d0 0x1410D0, 352 bytes */
int FUN_001410d0(int a0, int a1, int *a2)
{
    int m = a1 % 5;
    int *o = (int *)FUN_0018a010(a2[55]);
    unsigned a;

    if (o == 0) {
        return 0;
    }
    a = ((unsigned)o[55] & 0xc) >> 2;
    switch (m) {
    case 1:
        if (a2[142] & 0x400) {
            return 1;
        }
        if (FUN_00183570(a2, a)) {
            a2[133] = 1;
            a2[142] |= 0x400;
            return 1;
        }
        break;
    case 2:
        if (FUN_00183570(a2, a)) {
            a2[130] = 0;
            a2[133] = 1;
            return 1;
        }
        break;
    case 3:
        if (a2[142] & 0x800) {
            return 1;
        }
        if (o[294] & 0x80) {
            a2[133] = 1;
            a2[142] |= 0x800;
            return 1;
        }
        break;
    case 4:
        if (o[294] & 0x80) {
            a2[130] = 0;
            a2[133] = 1;
            return 1;
        }
        break;
    }
    if (*(short *)((char *)a2 + 524) == 0) {
        a2[133] = 1;
        return 1;
    }
    return 0;
}
