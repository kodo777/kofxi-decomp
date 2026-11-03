/* NON-MATCHING best attempt: best 96.4%: target has 2 extra andi 0xffff (path-end of float->u32 conversion and join); redundant casts fold away, tried temps/int/ushort/nested casts */
#include "symbols.h"

/* FUN_0032b3e0 0x32B3E0, 176 bytes */
typedef struct { unsigned short a; unsigned short b; } S0;
typedef struct { char pad[2]; short b; char pad2[124]; float f; } S1;

int FUN_0032b3e0(S0 *p, S1 *q)
{
    unsigned int u = p->b;
    unsigned short w = (unsigned short)(unsigned int)((float)u * q->f);
    if (p->a != 0) {
        unsigned short x = w;
        q->b = x + 672;
    } else {
        unsigned short y = w;
        q->b = g_9bdb2e + y;
    }
    return 2;
}
