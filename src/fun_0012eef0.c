#include "symbols.h"

void actor_resetColorEffectIndex(void *p);
void actor_setColorEffectByPriority(void *p, int b);

/* actor_selectColorEffect 0x12EEF0, 96 bytes */
/* desc: Clears the actor's chosen id at +0x292 and picks the highest-priority one of the three ids at +0x28c. */
void actor_selectColorEffect(char *p)
{
    int i;
    actor_resetColorEffectIndex(p);
    for (i = 0; i < 3; i++) {
        actor_setColorEffectByPriority(p, *(unsigned short *)(p + 0x28c + i * 2));
    }
}
