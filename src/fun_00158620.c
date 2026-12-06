#include "symbols.h"

typedef struct S158620 { char pad[0xdc]; unsigned dc; char pad2[0x59c - 0xe0]; unsigned char fl; } S158620;

extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);

/* fx_cmdHoldFlags 0x158620, 144 bytes */
/* desc: sets bits 0x18 of the actor's flags and spawns the FUN_001585d0 release task */
Task *fx_cmdHoldFlags(int a0, Task *o)
{
    S158620 *s = ((struct S158620 *)o->work);
    Task *r;
    if (!(s->fl & 0x10)) {
        r = fx_createEffectTask(o, 0, fx_releaseFlagsTask, 0, 0, 0);
        if (r) {
            S158620 *t = ((S158620 *)r->work);
            unsigned v = s->dc & 0x3f;
            t->dc = v;
            t->dc = v | 0x10000;
            s->fl |= 0x18;
        } else {
            return r;
        }
        return r;
    }
    return 0;
}
