/* NON-MATCHING best attempt: best 97.6%: ours lacks one andi 0xffff on converted result (a0) and masks idx s1 in the branches instead of after the join; tried ushort/uint locals, casts, helper fn, array vs ptr store */
#include "symbols.h"

extern float rand_unitFloat(void);
extern char *FUN_001559f0(int);

int FUN_00148990(unsigned short *a, int unused, int c) {
    unsigned short i = a[0];
    unsigned short n = a[1];
    char *p = FUN_001559f0(c);
    float f = rand_unitFloat();
    unsigned short *q = (unsigned short *)(p + 0x406);
    unsigned short v = (unsigned short)(unsigned int)((float)n * f);
    q[(unsigned short)i] = (unsigned short)v;
    return 2;
}
