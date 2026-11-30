#include "symbols.h"
extern void actor_tickTimer500(char *o);
extern void actor_updateTurnFlag(char *o);
extern int actor_applyFlagRequests(unsigned short *p);

/* actor_runPreUpdate 0x186E70, 400 bytes */
/* desc: Per-frame setup run first by the member state handlers: clears one-frame flags, ticks timers and applies flag requests. */
void actor_runPreUpdate(char *o)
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
    actor_tickGaugeLockTimer(o);
    actor_tickTimer(o);
    actor_tickTimer500(o);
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
    actor_updateTurnFlag(o);
    actor_applyFlagRequests((unsigned short *)(o + 1156));
    counters_clear();
    if (!(*(unsigned int *)(o + 624) & 0xdb600)) {
        *(short *)(o + 1282) -= 1;
    }
    if (*(short *)(o + 1282) <= 0) {
        *(short *)(o + 1282) = 0;
    }
}
