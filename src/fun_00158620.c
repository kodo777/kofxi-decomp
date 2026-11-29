#include "symbols.h"

typedef struct O158620 { char pad[0x10]; struct S158620 *p; } O158620;
typedef struct S158620 { char pad[0xdc]; unsigned dc; char pad2[0x59c - 0xe0]; unsigned char fl; } S158620;
typedef struct R158620 { char pad[0x10]; S158620 *p; } R158620;

extern R158620 *fx_createEffectTask(O158620 *, int, void *, int, int, int);

/* fx_cmdHoldFlags 0x158620, 144 bytes */
/* desc: sets bits 0x18 of the actor's flags and spawns the FUN_001585d0 release task */
R158620 *fx_cmdHoldFlags(int a0, O158620 *o)
{
    S158620 *s = o->p;
    R158620 *r;
    if (!(s->fl & 0x10)) {
        r = fx_createEffectTask(o, 0, fx_releaseFlagsTask, 0, 0, 0);
        if (r) {
            S158620 *t = r->p;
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
