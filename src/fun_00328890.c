#include "symbols.h"

/* director_spriteOpSetAlpha 0x328890, 16 bytes */
/* desc: Sprite opcode that sets the sprite's alpha byte. */
int director_spriteOpSetAlpha(unsigned short *a, char *b)
{
    b[28] = *a;
    return 1;
}
