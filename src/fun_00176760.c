#include "symbols.h"

typedef struct Obj {
    char pad0[0x14];
    Task *link;
    signed char kind;
    unsigned char slot;
    char pad1a[0xB8 - 0x1A];
    int flags;
} Obj;

extern short *result_runScript(Obj *o);
extern void FUN_001789e0(Obj *o);
extern void result_drawObjGradientRect(Obj *o);
extern void result_drawObjCircle(Obj *o);

/* result_objTask 0x176760, 320 bytes */
/* desc: DEMO_N_TASK object task that runs its script, dispatches by object kind and destroys itself on the end commands. */
void result_objTask(Task *t)
{
    short *s;
    Obj *o;
    int f;

    o = t->work;
    s = result_runScript(o);

    if (!(o->flags & 0x40)) {
        switch (o->kind) {
        case 0:
            FUN_001789e0(o);
            break;
        case 1:
            result_drawObjGradientRect(o);
            break;
        case 2:
            result_drawObjCircle(o);
            break;
        }
    }
    f = o->flags;
    if (f & 0x80) {
        f |= 0x40;
        o->flags = f;
        o->flags = f & ~0x80;
    }
    if (*s == 13) {
        Obj *p = o->link->work;
        p->flags |= 1;
        ((int *)g_9ba240)[o->slot] = 0;
        task_destroy(t);
    } else if (*s == 12) {
        ((int *)g_9ba240)[o->slot] = 0;
        task_destroy(t);
    }
}
