#include "symbols.h"

extern void aft_start(int a);

/* actor_startAfterimage 0x189DC0, 80 bytes */
/* desc: Starts the actor's afterimage and sets flag 0x200 unless flag 0x20000000 forbids it. */
void actor_startAfterimage(void *p, int a, int b, int c, int d, int e)
{
    char *q = (char *)p;
    if (!(*(int *)(q + 0x498) & 0x20000000)) {
        aft_start(*(int *)(q + 0xdc));
        *(int *)(q + 0x498) |= 0x200;
    }
}
