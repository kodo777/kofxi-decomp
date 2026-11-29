#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_0016b500(void *);

/* FUN_0016bb40 0x16BB40, 160 bytes */
void FUN_0016bb40(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    unsigned t;
    FUN_0016b500(o);
    t = o->state & 0x80800008;
    o->state = t;
    o->state = t | 0x8;
    o->timer = 0;
    o->t500 = 0;
    o->flags270 &= 0x600;
    i = actor_getSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(o, i);
    FUN_00141b90(o);
}
