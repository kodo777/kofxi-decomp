#include "symbols.h"

extern char *side_getSlot1ActorById(int v);

/* bullet_cmdSetSideObjBits22 0x147420, 64 bytes */
/* desc: Script command that sets bits in the halfword at +0x22 of the object returned by side_getSlot1ActorById. */
int bullet_cmdSetSideObjBits22(unsigned short *a, char *b)
{
    char *p = side_getSlot1ActorById(*(int *)(b + 220));
    *(unsigned short *)(p + 34) |= *a;
    return 1;
}
