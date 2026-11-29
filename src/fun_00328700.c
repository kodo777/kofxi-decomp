#include "symbols.h"

/* director_spriteOpStopEffect 0x328700, 64 bytes */
/* desc: Sprite opcode that stops any child script and clears the sprite's draw mode bits. */
int director_spriteOpStopEffect(int a0, unsigned char *p)
{
    director_spriteStopChild(p);
    *(unsigned short *)(p + 0xd4) &= 0xf87f;
    return 0;
}
