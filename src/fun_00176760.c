#include "symbols.h"

typedef struct Task Task;
typedef struct Obj {
    char pad0[0x14];
    Task *link;
    signed char kind;
    unsigned char slot;
    char pad1a[0xB8 - 0x1A];
    int flags;
} Obj;

struct Task {
    char pad0[0x10];
    Obj *obj;
};

extern short *FUN_0017a650(Obj *o);
extern void FUN_001789e0(Obj *o);
extern void FUN_00178cf0(Obj *o);
extern void FUN_0017a260(Obj *o);

/* FUN_00176760 0x176760, 320 bytes */
void FUN_00176760(Task *t)
{
    short *s;
    Obj *o;
    int f;

    o = t->obj;
    s = FUN_0017a650(o);

    if (!(o->flags & 0x40)) {
        switch (o->kind) {
        case 0:
            FUN_001789e0(o);
            break;
        case 1:
            FUN_00178cf0(o);
            break;
        case 2:
            FUN_0017a260(o);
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
        Obj *p = o->link->obj;
        p->flags |= 1;
        ((int *)g_9ba240)[o->slot] = 0;
        FUN_00155ca0(t, p);
    } else if (*s == 12) {
        ((int *)g_9ba240)[o->slot] = 0;
        FUN_00155ca0(t);
    }
}
