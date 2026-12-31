#include "symbols.h"

/* director_spriteOpSetColor 0x328c50, 32 bytes */
/* desc: Sprite opcode that sets the sprite's 32-bit vertex colour from two script halfwords. */
int director_spriteOpSetColor(unsigned short *a0, char *a1)
{
    *(unsigned int *)(a1 + 0x138) = (a0[0] << 16) | a0[1];
    return 2;
}
