#include "symbols.h"
#include "callq.h"

/* actor_applyAnimRequest 0x15EFF0, 128 bytes */
/* desc: Switches the animation script pointer to the requested index when it is within the table count. */
int actor_applyAnimRequest(int *p, unsigned short *q)
{
    unsigned short a = q[0];
    if (!(p[2] & 0x49200)) {
        unsigned short n = *(unsigned short *)((char *)p + 12);
        if (a >= n) {
            int v;
            g_callQueueB.n = 0;
            v = *(int *)((char *)(q + 2) + (n << 2));
            p[0] = v;
            p[1] = v;
            p[2] = p[2] & ~0x880;
            actor_clearAnimFrameData((char *)p);
            return 1;
        }
    }
    return -1;
}
