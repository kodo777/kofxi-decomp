/* NON-MATCHING best attempt: best 64.0%: u16 tbl[i+0x203] -= n*rand_unitFloat() (adda/msub); only register allocation differs (target i=s2,n=s1,b=s0; ours i=s1,n=s0,b=s2); tried local order, float temp for (float)n, inline index, int i, copy of b */
#include "symbols.h"
extern float rand_unitFloat(void);

/* FUN_00148890 0x148890, 256 bytes */
int FUN_00148890(unsigned short *a, unsigned short *b)
{
    unsigned short *q = b;
    unsigned int i;
    unsigned int n;
    float r, fn, f;
    unsigned short *p;
    i = a[0];
    n = a[1];
    r = rand_unitFloat();
    fn = (float)n;
    f = fn * r;
    p = q + (unsigned short)i;
    p[0x203] = (unsigned short)((float)p[0x203] - f);
    return 2;
}
