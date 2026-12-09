#include "symbols.h"

/* actor_setEntry100Type203Dur600 0x19C820, 32 bytes */
/* desc: Writes 0x203 and 0x258 into the first and third halfwords of the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type203Dur600(char *a, unsigned short i)
{
    short *p = (short *)(a + 0x100) + i * 4;
    p[0] = 0x203;
    p[2] = 0x258;
}
