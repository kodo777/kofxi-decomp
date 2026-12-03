#include "symbols.h"

extern int actor_isAnimNewFrame(void *p);

/* fx_opWaitOwnerAnimFlag 0x1566C0, 64 bytes */
/* desc: script op: yields until actor_isAnimNewFrame reports a flag on the owner's anim state (+0x268) */
int fx_opWaitOwnerAnimFlag(int a0, int *a1)
{
    if (actor_isAnimNewFrame((char *)*(int *)(*(int *)(a1[0x5dc / 4] + 0x1c) + 0x10) + 0x268) != 0) {
        return 1;
    }
    return 0x80;
}
