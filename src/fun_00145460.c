#include "symbols.h"

extern int actor_getOwnerActor(int obj);

/* bullet_cmdSetOwnerVar 0x145460, 80 bytes */
/* desc: Script command that sets one of the owner's script variables. */
int bullet_cmdSetOwnerVar(unsigned short *p, int obj)
{
    unsigned short a = p[0];
    unsigned short b = p[1];
    *(unsigned short *)(actor_getOwnerActor(obj) + a * 2 + 1030) = b;
    return 2;
}
