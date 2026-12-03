#include "symbols.h"

extern int actor_getOwnerActor(int obj);
extern int actor_requestScriptJump(int p, unsigned short v);

/* desc: Script command that jumps when the owner's byte at +0x281 has any of the given bits. */
int bullet_cmdJumpIfOwnerFlags281(unsigned short *p, int obj)
{
    unsigned short a = p[0];
    unsigned short b = p[1];
    unsigned char f = *(unsigned char *)(actor_getOwnerActor(obj) + 641);
    if (f & b) {
        actor_requestScriptJump(obj, a);
    }
    return 2;
}
