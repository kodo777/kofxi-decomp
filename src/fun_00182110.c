#include "symbols.h"

/* actor_branchCondHitStageEdge 0x182110, 208 bytes */
/* desc: Succeeds when the actor reaches the stage margin in its movement direction, clamping it and stopping horizontal speed. */
int actor_branchCondHitStageEdge(char *p)
{
    int a = *(int *)(p + 0x18);
    signed char d;
    unsigned char f;
    if (a <= 0) d = -1; else d = 1;
    f = *(unsigned char *)(p + 0x8c);
    if (f & 2) d = -d;
    if ((f & 0x80) && a != 0) d = -d;
    if (d < 0) {
        if (*(short *)p >= g_stage.marginRight) {
            *(short *)p = g_stage.marginRight;
            *(int *)(p + 0x18) = 0;
            return 1;
        }
    } else {
        if (*(short *)p <= g_stage.marginLeft) {
            *(short *)p = g_stage.marginLeft;
            *(int *)(p + 0x18) = 0;
            return 1;
        }
    }
    return 0;
}
