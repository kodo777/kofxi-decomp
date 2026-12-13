#include "symbols.h"

extern void aft_start(int a0, int a1, int a2, int a3, int a4, int a5);

/* actor_startAfterimage 0x189DC0, 80 bytes */
/* desc: Starts the actor's afterimage and sets flag 0x200 unless flag 0x20000000 forbids it. */
void actor_startAfterimage(void *p, int a, int b, int c, int d, int e)
{
    char *q = (char *)p;
    if (!(*(int *)(q + 0x498) & 0x20000000)) {
        aft_start(*(int *)(q + 0xdc), a, b, c, d, e);
        *(int *)(q + 0x498) |= 0x200;
    }
}
