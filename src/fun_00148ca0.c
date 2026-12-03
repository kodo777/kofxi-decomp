#include "symbols.h"

extern char *actor_getOwnerActor(char *p);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* fun_00148ca0 0x148CA0, 112 bytes */
/* desc: Script command that jumps when the owning object has flag 0x20 at +0x498 and its halfword at +0xEC equals the argument. */
int bullet_cmdJumpIfOwnerFlag498Bit20AndId(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short w = a[1];
    char *o = actor_getOwnerActor(b);
    if ((*(int *)(o + 1176) & 0x20) && *(unsigned short *)(o + 236) == w) {
        actor_requestScriptJump(b, v);
    }
    return 2;
}
