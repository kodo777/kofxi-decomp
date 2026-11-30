#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern void actor_beginStateEntry(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);

/* FUN_0016cc80 0x16CC80, 144 bytes */
void FUN_0016cc80(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    actor_beginStateEntry(obj);
    t = obj->state & 0x80800001;
    obj->state = t;
    obj->state = t | 1;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
