#include "symbols.h"

extern char *side_getSlot1ActorById(int v);

/* fun_00188220 0x188220, 112 bytes */
/* desc: Returns 0 when move 148 may be considered (move 78 or both side flag bits set), otherwise -1. */
int actor_checkMove148Allowed(char *a)
{
    char *p = side_getSlot1ActorById(*(int *)(a + 220));
    int r;
    if (*(unsigned short *)(a + 236) == 78) {
        r = 0;
    } else {
        unsigned char f = *(unsigned char *)(p + 22);
        if ((f & 1) && (f & 2)) {
            r = 0;
        } else {
            r = -1;
        }
    }
    return r;
}
