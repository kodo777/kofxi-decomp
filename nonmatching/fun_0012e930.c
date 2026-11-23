/* NON-MATCHING best attempt: best 80.0% (saved): index form g_411d20[i*16+j] reproduces target's outer sll a3,1 + a3+=16 row base but inner then uses j*2 index (no p+=2) and beqzl (56-61%); explicit row pointer &g_411d20[i*16] gets strength-reduced to +0x20 (80%); if/else temp v same as ternary. Untried: index form with separate k var, short v temp, inner while loop */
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
