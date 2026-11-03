#include "symbols.h"

/* FUN_0032a0a0 0x32A0A0, 112 bytes */
typedef struct {
    unsigned short *w0;
    unsigned short *w4;
    unsigned short s8;
    unsigned short sa;
} Obj32a0a0;

extern void FUN_00329ff0(void *p);

int FUN_0032a0a0(Obj32a0a0 *p)
{
    unsigned short *base = (unsigned short *)(g_92ef88 + *(unsigned short *)(g_92ef88 + 0x1a));
    unsigned short *q;

    if (*base >= p->sa) {
        p->w0 = base;
        q = (unsigned short *)((char *)base + base[p->sa + 1]);
        p->w0 = q;
        p->w4 = q;
        p->s8 &= 0xf77f;
        FUN_00329ff0(p);
        return 1;
    }
    return -1;
}
