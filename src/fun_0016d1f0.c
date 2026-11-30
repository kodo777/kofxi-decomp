#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern void actor_beginStateEntry(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);

/* FUN_0016d1f0 0x16D1F0, 288 bytes */
void FUN_0016d1f0(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    actor_beginStateEntry(obj);
    obj->state &= 0x80800008;
    obj->state |= 0x8;
    obj->flags494 |= 0x200;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(obj, i);
    g_sides[(obj->id & 0xc) >> 2].member[(obj->id & 0x30) >> 4].m18 = 0;
    g_sides[(obj->id & 0xc) >> 2].member[(obj->id & 0x30) >> 4].m19 = 0;
    FUN_00141b90(obj);
}
