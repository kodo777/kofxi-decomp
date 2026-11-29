#include "symbols.h"

/* director_spriteOpSetPos 0x328740, 32 bytes */
/* desc: Sprite opcode that sets the sprite's x and y position. */
int director_spriteOpSetPos(unsigned short *a0, unsigned short *a1)
{
    a1[6] = a0[0];
    a1[7] = a0[1];
    return 2;
}
