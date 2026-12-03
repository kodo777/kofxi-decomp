#include "symbols.h"

/* actor_tickEntry100Count 0x19CDB0, 80 bytes */
/* desc: Increments the indexed entry's counter at actor+0x106 and bumps the actor halfword at 0x4A8 whenever the old count is a
 * multiple of 8. */
void actor_tickEntry100Count(char *p, unsigned int idx)
{
    char *q = (char *)((idx & 0xffff) * 8) + (int)p;
    short *e = (short *)(q + 262);
    if (*e % 8 == 0) {
        *(short *)(p + 1192) = *(short *)(p + 1192) + 1;
    }
    *e = *e + 1;
}
