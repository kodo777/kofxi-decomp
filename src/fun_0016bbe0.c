#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_0016b500(void *);

/* FUN_0016bbe0 0x16BBE0, 144 bytes */
void FUN_0016bbe0(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    FUN_0016b500(o);
    o->state &= 0x80800010;
    o->state |= 0x10;
    o->flags270 &= 0x600;
    i = actor_getSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(o, i);
    FUN_00141b90(o);
}
