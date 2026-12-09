#include "symbols.h"

/* actor_setEntry100Type203Dur300 0x19D110, 32 bytes */
/* desc: Writes 0x203 and 0x12C into the first and third halfwords of the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type203Dur300(char *a, unsigned short i)
{
    char *p = (char *)(i * 8) + (int)a;
    *(short *)(p + 256) = 0x203;
    *(short *)(p + 260) = 0x12C;
}
