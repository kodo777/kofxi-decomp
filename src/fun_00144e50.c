#include "symbols.h"

extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfVelXAtLeast 0x144E50, 64 bytes */
/* desc: Script command that jumps when the 16.16 X velocity is not below the argument. */
int bullet_cmdJumpIfVelXAtLeast(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (!(*(int *)(b + 24) < (int)(a[1] << 16))) {
        actor_requestScriptJump(b, v);
    }
    return 2;
}
