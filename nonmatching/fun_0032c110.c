/* NON-MATCHING best attempt: best 97.6%: target masks the converted value (andi a0) and re-masks idx s1 after it; ours masks idx first and drops value mask. Tried ushort/uint locals, temp v, array vs pointer index, cast on index, q ptr */
#include "symbols.h"

extern char *FUN_001559f0(int c);
extern float FUN_0019f230(void);

/* FUN_0032c110 0x32C110, 208 bytes */
int FUN_0032c110(unsigned short *p, int unused, int c)
{
    unsigned short a = p[0];
    unsigned short b = p[1];
    char *s = FUN_001559f0(c);
    float f = FUN_0019f230();
    unsigned short v = (unsigned int)((float)b * f);
    unsigned short *q = (unsigned short *)(s + 0x242);
    q[a] = v;
    return 2;
}
