#include "symbols.h"

typedef struct P { short x; short y; } P;
typedef struct T {
    short x; short y; char pad[0x34]; int v38; int v3c; char pad2[0x38]; unsigned char f78;
} T;
typedef struct D {
    short x; short y; char pad[0x34]; int v38; int v3c; char pad2[0x38]; unsigned char f78;
    char pad3[0x1b3]; int ox; int oy;
} D;

extern T *task_getParentWork(int a);

/* obj_scriptOpFollowParent 0x32ACE0, 240 bytes */
/* desc: Script opcode that copies the parent's facing and places the object at its offset from the parent. */
int obj_scriptOpFollowParent(P *p, D *d, int c)
{
    short px = p->x;
    short py = p->y;
    T *t = task_getParentWork(c);
    d->f78 = t->f78;
    if (t->f78 & 2) {
        d->x = t->x - (d->ox + px);
        d->v38 = 0;
    } else {
        d->x = t->x + (d->ox + px);
        d->v38 = 0;
    }
    if (t->f78 & 1) {
        d->y = t->y - (d->oy + py);
        d->v3c = 0;
    } else {
        d->y = t->y + (d->oy + py);
        d->v3c = 0;
    }
    return 2;
}
