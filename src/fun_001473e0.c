#include "symbols.h"

extern char *side_getSlot1ActorById(int v);

/* bullet_cmdSetSideObjBits20 0x1473E0, 64 bytes */
/* desc: Script command that sets bits in the halfword at +0x20 of the object returned by side_getSlot1ActorById. */
int bullet_cmdSetSideObjBits20(unsigned short *a, char *b)
{
    char *p = side_getSlot1ActorById(*(int *)(b + 220));
    *(unsigned short *)(p + 32) |= *a;
    return 1;
}
