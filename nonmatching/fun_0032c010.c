/* NON-MATCHING best attempt: best 64.0%: n's unsigned cvt.s.w is emitted after the address calc in ours, target does it before (regs s2=a,s1=n,s0=b reversed). Tried unsigned int/short locals, temp g=(float)n*f, split load, base+index forms */
#include "symbols.h"

extern float FUN_0019f230(void);

/* FUN_0032c010 0x32C010, 256 bytes */
int FUN_0032c010(unsigned short *p, char *b)
{
    unsigned short a = p[0];
    unsigned short n = p[1];
    float f = FUN_0019f230();
    float g = (float)n * f;
    unsigned short *r = (unsigned short *)(b + a * 2);
    unsigned short old = r[0x121];
    float x = (float)old;
    r[0x121] = (unsigned short)(x - g);
    return 2;
}
