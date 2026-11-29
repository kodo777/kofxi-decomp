#include "symbols.h"

/* director_spriteOpSetSize 0x3287E0, 112 bytes */
/* desc: Sprite opcode that sets the sprite's width and height. */
int director_spriteOpSetSize(unsigned short *a, float *b)
{
    b[8] = (float)(unsigned int)a[0];
    b[9] = (float)(unsigned int)a[1];
    return 2;
}
