#include "symbols.h"

/* obj_animLoad 0x32A0A0, 112 bytes */
typedef struct {
    unsigned short *w0;
    unsigned short *w4;
    unsigned short s8;
    unsigned short sa;
} Obj32a0a0;

extern void obj_animResetFrame(void *p);

/* desc: Looks up the current animation number in the animation table and restarts playback on its data. */
int obj_animLoad(Obj32a0a0 *p)
{
    unsigned short *base = (unsigned short *)(g_92ef88 + *(unsigned short *)(g_92ef88 + 0x1a));
    unsigned short *q;

    if (*base >= p->sa) {
        p->w0 = base;
        q = (unsigned short *)((char *)base + base[p->sa + 1]);
        p->w0 = q;
        p->w4 = q;
        p->s8 &= 0xf77f;
        obj_animResetFrame(p);
        return 1;
    }
    return -1;
}
