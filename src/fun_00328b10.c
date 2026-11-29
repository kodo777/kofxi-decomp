#include "symbols.h"

/* director_spriteOpEnd 0x328b10, 32 bytes */
/* desc: Sprite opcode that flags the sprite task to end. */
int director_spriteOpEnd(void *a0, unsigned short *a1)
{
    a1[106] |= 0x10;
    return 0x200;
}
