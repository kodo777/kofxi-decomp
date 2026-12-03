#include "symbols.h"

extern int actor_getOwnerActor(char *p);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfOwnerFlag270Bit10 0x1453a0, 96 bytes */
/* desc: Script command that jumps when the owner has flag 0x10 at +0x270. */
int bullet_cmdJumpIfOwnerFlag270Bit10(unsigned short *a, char *b)
{
    unsigned short t = a[0];
    if (*(unsigned *)(actor_getOwnerActor(b) + 624) & 0x10) {
        actor_requestScriptJump(b, t);
    }
    return 1;
}
