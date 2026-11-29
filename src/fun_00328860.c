#include "symbols.h"

typedef struct S328860 { char pad0[0xd4]; unsigned short flags; } S328860;

/* director_spriteOpSetFlip 0x328860, 48 bytes */
/* desc: Sprite opcode that sets the two flip bits in the sprite flags. */
int director_spriteOpSetFlip(unsigned short *src, S328860 *p)
{
    p->flags &= 0xfffc;
    p->flags |= (*src & 3);
    return 1;
}
