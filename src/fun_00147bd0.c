#include "symbols.h"

extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdJumpIfSideFlag12Bit1 0x147BD0, 112 bytes */
/* desc: Script command that jumps when bit 1 of its side's flag halfword at +0x12 is set. */
int bullet_cmdJumpIfSideFlag12Bit1(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (g_sides[(*(unsigned int *)(b + 0xdc) & 0xc) >> 2].h12 & 1) {
        actor_requestScriptJump(b, v);
    }
    return 1;
}
