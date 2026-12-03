#include "symbols.h"

/* actor_setEntry100Type243Visible 0x19C530, 64 bytes */
/* desc: Writes 0x243 and 0x12C into the indexed 8-byte entry at actor+0x100, sets byte 0xF7 and flag 0x40 at 0x498. */
void actor_setEntry100Type243Visible(char *a0, unsigned short a1)
{
    char *p = (char *)(a1 * 8) + (int)a0;
    *(short *)(p + 0x100) = 0x243;
    *(short *)(p + 0x104) = 0x12C;
    *(unsigned char *)(a0 + 0xF7) = 1;
    *(int *)(a0 + 0x498) |= 0x40;
}
