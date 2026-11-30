#include "symbols.h"

extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfByte5F0AtMost 0x146450, 64 bytes */
/* desc: Script command that jumps when the byte at +0x5F0 is at most the given value. */
int bullet_cmdJumpIfByte5F0AtMost(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (*(unsigned char *)(b + 1520) <= a[1]) {
        actor_requestScriptJump(b, v);
    }
    return 2;
}
