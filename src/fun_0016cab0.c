#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern void actor_beginStateEntry(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);

/* FUN_0016cab0 0x16CAB0, 144 bytes */
void FUN_0016cab0(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    actor_beginStateEntry(obj);
    t = obj->state & 0xC0C00000;
    obj->state = t;
    obj->state = t | 0x40400000;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
