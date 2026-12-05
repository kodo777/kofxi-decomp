#include "symbols.h"

extern void actor_applyAnimRequest(void *p, int v);

/* fun_0015ef80 0x15EF80, 112 bytes */
/* desc: Applies any requested script change and then ticks the actor's animation. */
int actor_stepAnim(Actor *p, int a1)
{
    char *q = ((char *)p) + 0x268;
    if (p->flags270 & 8) {
        actor_applyAnimRequest(q, actor_getCharScriptBase(p->charId));
    }
    actor_tickAnimScript(((char *)p), a1);
    return 0;
}
