/* NON-MATCHING best attempt: best 97.0%: logic matches (u16->float via (unsigned) cast); target copies a0->a2, a1->t1 (param copies, arg lhu order a0,a1,a2) while ours keeps a0/a1 and reorders lhu a2/a1. Tried local ptr copies, locals for x/y, static inline helper, ushort* indexing. */
#include "symbols.h"

extern void FUN_001422c0(unsigned short, unsigned short, unsigned short, short, short);

/* FUN_001439c0 0x1439C0, 224 bytes */
int FUN_001439c0(unsigned short *a0, char *a1)
{
    unsigned short *p = a0;
    char *q = a1;
    if (*(unsigned char *)(q + 0x438) & 2) {
        short x, y;
        x = (short)((float)(unsigned)p[3] * *(float *)(q + 0x90));
        y = (short)((float)(unsigned)p[4] * *(float *)(q + 0x94));
        FUN_001422c0(p[0], p[1], p[2], x, y);
    }
    return 5;
}
