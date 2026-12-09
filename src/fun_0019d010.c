#include "symbols.h"

/* actor_setEntry100Type243Dur480 0x19D010, 32 bytes */
/* desc: Writes 0x243 and 0x1E0 into the first and third halfwords of the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type243Dur480(char *a, unsigned short b)
{
    char *p = (char *)((b << 3) + (int)a);
    *(short *)(p + 256) = 579;
    *(short *)(p + 260) = 480;
}
