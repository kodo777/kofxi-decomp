#include "symbols.h"

extern void FUN_0015eff0(void *p, int v);

/* fun_0015ef80 0x15EF80, 112 bytes */
int FUN_0015ef80(Actor *p, int a1)
{
    char *q = ((char *)p) + 0x268;
    if (p->flags270 & 8) {
        FUN_0015eff0(q, actor_getCharScriptBase(p->hea));
    }
    FUN_0015f340(((char *)p), a1);
    return 0;
}
