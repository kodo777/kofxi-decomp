#include "symbols.h"

/* director_spriteOpSetAngle 0x328850, 16 bytes */
/* desc: Sprite opcode that sets the value passed to the animation drawer, apparently a rotation angle. */
int director_spriteOpSetAngle(unsigned short *a, unsigned char *b)
{
    *(unsigned short *)(b + 40) = *a;
    return 1;
}
