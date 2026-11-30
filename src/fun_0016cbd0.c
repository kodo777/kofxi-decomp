#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern void actor_beginStateEntry(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_0018cc50(int, int, int, void *);

/* FUN_0016cbd0 0x16CBD0, 176 bytes */
void FUN_0016cbd0(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    actor_beginStateEntry(obj);
    obj->state &= 0x80800801;
    obj->state |= 0x800;
    obj->state |= 0x20000000;
    FUN_0018cc50(obj->hea, 1, 4, obj);
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
