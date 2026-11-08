/* NON-MATCHING best attempt: best 64.0%: u16 tbl[i+0x203] += n*rand_unitFloat(); same size, but target converts n to float before index math and allocates i=s2,n=s1,b=s0 (ours reversed); tried local order, p temp, operand order, index inline */
#include "symbols.h"

extern float rand_unitFloat(void);

/* FUN_00148790 0x148790, 256 bytes */
int FUN_00148790(unsigned short *a, unsigned short *b)
{
    unsigned short n = a[1];
    unsigned short i = a[0];
    float r = rand_unitFloat();
    float f = (float)n * r;
    unsigned short *p = b + i;
    p[0x203] = (unsigned short)((float)p[0x203] + f);
    return 2;
}
