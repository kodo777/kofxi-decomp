#include "symbols.h"

typedef struct S159ef0 { char pad[0xdc]; unsigned dc; char pad2[0xf2 - 0xe0]; unsigned short f2; char pad3[0x266 - 0xf4]; short f266; char pad4[0x5e0 - 0x268]; short f5e0; char pad5[6]; void *f5e8; } S159ef0;
typedef struct O159ef0 { char pad[0x10]; S159ef0 *p; } O159ef0;

extern O159ef0 *fx_createEffectTask(O159ef0 *, int, void *, int, int, int);
extern char g_35e9b8[];

/* fx_createScreenFlashTask 0x159EF0, 176 bytes */
/* desc: When the settings flag allows it, creates a simple script effect task and sets the screen fade to white. */
O159ef0 *fx_createScreenFlashTask(int a0, O159ef0 *o)
{
    S159ef0 *s;
    O159ef0 *r;
    if (g_settings.flags & 2) {
        s = o->p;
        r = fx_createEffectTask(o, 0, fx_scriptSimpleTask, 0, 0, 0);
        if (r) {
            S159ef0 *t = r->p;
            unsigned d = s->dc & 0x3f;
            t->dc = d;
            d |= 0x10000;
            t->dc = d;
            t->f5e8 = g_35e9b8;
            t->f2 = 0xffff;
            t->f5e0 = 0;
            fx_setScreenColor(1);
            t->f266 = 4;
        }
        return r;
    }
    return 0;
}
