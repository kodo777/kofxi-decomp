#include "symbols.h"

/* director_spriteOpLoop 0x328b50, 32 bytes */
/* desc: Sprite opcode that flags the task and returns the code that sends the script back to its start. */
int director_spriteOpLoop(void *a0, unsigned short *a1)
{
    a1[106] |= 0x10;
    return 0x800;
}
