#include "symbols.h"

extern int actor_getOwnerActor(char *p);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfOwnerFlag498Bit20 0x144950, 96 bytes */
/* desc: Script command that jumps when the owner has flag 0x20 at +0x498. */
int bullet_cmdJumpIfOwnerFlag498Bit20(unsigned short *a, char *b)
{
    unsigned short t = a[0];
    if (*(unsigned *)(actor_getOwnerActor(b) + 1176) & 0x20) {
        actor_requestScriptJump(b, t);
    }
    return 1;
}
