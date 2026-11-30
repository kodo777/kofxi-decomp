#include "symbols.h"

extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfVelYAtMost 0x144E90, 64 bytes */
/* desc: Script command that jumps when the 16.16 Y velocity is not above the argument. */
int bullet_cmdJumpIfVelYAtMost(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (!(*(int *)(b + 28) > (int)(a[1] << 16))) {
        actor_requestScriptJump(b, v);
    }
    return 2;
}
