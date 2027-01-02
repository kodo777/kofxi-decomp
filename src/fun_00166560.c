#include "symbols.h"
extern int actor_getMoveCancelCondition();
extern int side_getH12();

/* actor_isCmdSlotWaiting 0x166560, 272 bytes */
/* desc: Returns nonzero while a stored command slot cannot start yet because of seals, hit state, cancel rules or side flags. */
int actor_isCmdSlotWaiting(char *arg0, int arg1)
{
    unsigned short *p = (unsigned short *)((char *)(arg1 * 28) + (int)arg0 + 0x3ba);
    int r = 0;
    int v;
    r |= actor_isMoveSealed((Actor *)(arg0), p[0], p[2], *(unsigned char *)((char *)p + 8));
    r |= actor_isInHitStop(arg0);
    if (actor_getMoveCancelCondition(arg0, p[0], 1) == 0) {
        r |= 1;
    }
    if (*(short *)(arg0 + 0x4fe) != 0) {
        r |= 1;
    }
    v = side_getH12(*(int *)(arg0 + 0xdc)) & 0xffff;
    if ((v & 0x20) && !(v & 4)) {
        r |= 1;
    }
    if ((v & 0x2000) && !(v & 0x400)) {
        r |= 1;
    }
    if ((v & 0x200) && (g_9bda70 & 3)) {
        r |= 1;
    }
    return r;
}
