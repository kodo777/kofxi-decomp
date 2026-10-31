/* NON-MATCHING best attempt: best ~80%: shape right (hoisted lo/hi, ternary per element) but target uses plain beqz+nop/b branch with sll-indexed row base (a3+=16), ours gets beqzl and strength-reduced row pointer; tried flat/2D arrays, pointer vs index, ternary vs if/else, do-while, short vs ushort */
#include "symbols.h"

extern int g_411d18;
extern unsigned short g_411d20[];
extern unsigned short g_35c258[];

/* FUN_0012e930 0x12E930, 144 bytes */
int FUN_0012e930(void)
{
    unsigned int i;
    int j;
    int k = 0;
    g_411d18 = 0;
    for (i = 0; i < 6; i++) {
        unsigned short *p = g_411d20 + k;
        unsigned short lo = g_35c258[i] & 0x7fff;
        unsigned short hi = g_35c258[i] | 0x8000;
        j = 0;
        do {
            if (j == 0)
                *p = lo;
            else
                *p = hi;
            j++;
            p++;
        } while (j < 16);
        k += 16;
    }
    return 1;
}
