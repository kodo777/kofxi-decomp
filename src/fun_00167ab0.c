#include "symbols.h"

extern char *side_getPointActor(int p);

/* actor_checkCmdPositionConditions 0x167AB0, 256 bytes */
/* desc: Command check of airborne-like, screen-edge and point-actor state conditions from the entry's flags. */
int actor_checkCmdPositionConditions(char *a, char *b)
{
    char *p = side_getPointActor(*(int *)(a + 220));
    unsigned short f = *(unsigned short *)(b + 14);
    if ((f & 0x40) && !(*(int *)(a + 1168) & 2)) {
        return 0;
    }
    if ((f & 0x20) && cam_getEdgeSide((short *)a) == 0) {
        return 0;
    }
    f = *(unsigned short *)(b + 14);
    if ((f & 0x10) && !(*(int *)(p + 1172) & 0x10)) {
        return 0;
    }
    if ((f & 8) && !(*(int *)(p + 1172) & 8)) {
        return 0;
    }
    if ((f & 4) && !(*(int *)(p + 1172) & 0x200)) {
        return 0;
    }
    return 1;
}
