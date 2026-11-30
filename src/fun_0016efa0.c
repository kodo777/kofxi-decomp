#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(void *);
extern int actor_getSide(int);
extern void FUN_00189760(int, int, int, int, int);
extern void FUN_0017ec50(void *, int);

/* FUN_0016efa0 0x16EFA0, 288 bytes */
void FUN_0016efa0(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i, k;
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80804001;
    k = (obj->id & 0xC) >> 2;
    g_sides[k].h2e = 1200;
    obj->state |= 0x4000;
    FUN_00189760(0xF300, 0, 0xC00, 0xF600, (int)obj);
    obj->b8c |= 0x3C;
    obj->h3a4 |= 0x80;
    g_sides[k].h36 = 600;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
