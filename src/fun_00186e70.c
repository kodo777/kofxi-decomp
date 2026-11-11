#include "symbols.h"

extern void FUN_001879a0(char *o);
extern void actor_tickTimer(char *o);
extern void FUN_00187030(char *o);
extern void FUN_0018b4f0(char *o);
extern int FUN_0014a8f0(unsigned short *p);
extern void counters_clear(void);

/* FUN_00186e70 0x186E70, 400 bytes */
void FUN_00186e70(char *o)
{
    *(unsigned int *)(o + 1176) &= 0xbfffffff;
    if (*(unsigned int *)(o + 1176) & 0x20) {
        *(unsigned int *)(o + 1176) |= 0x40000000;
    }
    *(unsigned int *)(o + 1176) &= 0x7fffffff;
    *(unsigned int *)(o + 1176) &= ~0x20;
    *(unsigned int *)(o + 1176) &= ~0x40;
    *(unsigned int *)(o + 1176) &= ~0x80;
    *(unsigned int *)(o + 1180) &= 0xfbffffff;
    *(unsigned short *)(o + 660) = *(unsigned short *)(o + 658);
    *(unsigned int *)(o + 1172) &= 0xff7bffff;
    FUN_001879a0(o);
    actor_tickTimer(o);
    FUN_00187030(o);
    *(unsigned int *)(o + 1180) |= 0x100;
    if (!(g_1d4d918 & 0x10100)) {
        if (g_1d4d918 & 4) {
            *(unsigned int *)(o + 1180) &= ~0x100;
        }
    }
    *(unsigned int *)(o + 1180) &= 0xf7ffffff;
    if (*(unsigned int *)(o + 1176) & 0x8000000) {
        *(unsigned int *)(o + 1180) |= 0x8000000;
    }
    FUN_0018b4f0(o);
    FUN_0014a8f0((unsigned short *)(o + 1156));
    counters_clear();
    if (!(*(unsigned int *)(o + 624) & 0xdb600)) {
        *(short *)(o + 1282) -= 1;
    }
    if (*(short *)(o + 1282) <= 0) {
        *(short *)(o + 1282) = 0;
    }
}
