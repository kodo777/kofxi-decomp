#include "symbols.h"

/* actor_branchCondLinkAtStageEdge 0x1821E0, 224 bytes */
/* desc: Succeeds when the linked actor is at the stage margin in its movement direction or does not exist. */
int actor_branchCondLinkAtStageEdge(char *a)
{
    char *p;
    signed char dir;
    unsigned char fl;
    int v;

    *(unsigned int *)(a + 0x530) |= 0x20000;
    p = *(char **)(a + 0x51c);
    if (p == 0) {
        return 1;
    }
    v = *(int *)(p + 0x18);
    if (v < 0) {
        dir = -1;
    } else {
        dir = 1;
    }
    fl = *(unsigned char *)(p + 0x8c);
    if (fl & 2) {
        dir = -dir;
    }
    if ((fl & 0x80) && v != 0) {
        dir = -dir;
    }
    if (dir < 0) {
        if (*(short *)p >= g_stage.marginRight) {
            return 1;
        }
    } else {
        if (*(short *)p > g_stage.marginLeft) {
            goto no;
        }
        return 1;
    }
no:
    return 0;
}
