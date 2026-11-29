#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_0016b500(void *);

/* FUN_0016bdb0 0x16BDB0, 160 bytes */
void FUN_0016bdb0(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    unsigned t;
    FUN_0016b500(o);
    t = o->state & 0xc0800020;
    o->state = t;
    o->state = t | 0x40000020;
    o->flags270 &= 0x600;
    i = actor_getSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(o, i);
    FUN_00141b90(o);
    o->b264 = 0;
}
