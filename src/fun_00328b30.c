#include "symbols.h"

/* director_spriteOpHold 0x328b30, 32 bytes */
/* desc: Sprite opcode that flags the task and stays on this instruction. */
int director_spriteOpHold(void *a0, unsigned short *a1)
{
    a1[106] |= 0x10;
    return 0x1000;
}
