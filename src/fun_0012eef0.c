#include "symbols.h"

void FUN_0012e920(void *p);
void FUN_0012ef50(void *p, int b);

/* actor_selectColorEffect 0x12EEF0, 96 bytes */
/* desc: Clears the actor's chosen id at +0x292 and picks the highest-priority one of the three ids at +0x28c. */
void actor_selectColorEffect(char *p)
{
    int i;
    FUN_0012e920(p);
    for (i = 0; i < 3; i++) {
        FUN_0012ef50(p, *(unsigned short *)(p + 0x28c + i * 2));
    }
}
