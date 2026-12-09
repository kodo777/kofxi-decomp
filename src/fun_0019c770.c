#include "symbols.h"

/* actor_setEntry100Type203Dur300_2 0x19C770, 32 bytes */
/* desc: identical body to actor_setEntry100Type203Dur300: writes 0x203 and 0x12C into the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type203Dur300_2(char *a, unsigned short i)
{
    short *p = (short *)(a + 0x100) + i * 4;
    p[0] = 0x203;
    p[2] = 0x12c;
}
