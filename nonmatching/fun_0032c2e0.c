/* NON-MATCHING best attempt: best 65.5%: u16 convert of b (bltzl block) must precede sll/addu of index but scheduler hoists a*2 above it; tried e[0x121], base+a*2 forms, temps t/d, single-expression */
#include "symbols.h"

extern char *FUN_001559f0(int c);
extern float FUN_0019f230(void);

/* FUN_0032c2e0 0x32C2E0, 256 bytes */
int FUN_0032c2e0(unsigned short *p, int unused, int c)
{
    unsigned short a = p[0];
    unsigned int b = p[1];
    char *base = FUN_001559f0(c);
    float f = FUN_0019f230();
    float fb = (float)b;
    float t = fb * f;
    unsigned short *e;
    float d;
    e = (unsigned short *)base + a;
    d = (float)e[0x121];
    e[0x121] = (unsigned short)(d - t);
    return 2;
}
