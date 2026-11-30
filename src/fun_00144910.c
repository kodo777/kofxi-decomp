#include "symbols.h"

extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfFrameCountAtLeast 0x144910, 64 bytes */
/* desc: Script command that jumps when the frame counter at +0x400 has reached the argument. */
int bullet_cmdJumpIfFrameCountAtLeast(unsigned short *a, char *b)
{
    unsigned short t = a[0];
    if (*(unsigned short *)(b + 0x400) >= a[1]) {
        actor_requestScriptJump(b, t);
    }
    return 2;
}
