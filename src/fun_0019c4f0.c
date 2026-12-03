#include "symbols.h"

/* actor_setEntry100Type643 0x19C4F0, 32 bytes */
/* desc: Writes 0x643 and 0x384 into the first and third halfwords of the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type643(short (*base)[4], unsigned short idx)
{
    base[idx][128] = 0x643;
    base[idx][130] = 0x384;
}
