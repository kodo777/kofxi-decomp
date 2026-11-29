#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"
#include "scene.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_00189760(int, int, int, int, int);
extern void FUN_0017ec50(void *, int);

/* FUN_0016fc90 0x16FC90, 288 bytes */
void FUN_0016fc90(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i, k;
    FUN_0016b500(obj);
    obj->state = obj->state & 0x80844001;
    obj->state |= 0x44000;
    FUN_00189760(0xF300, 0, 0xC00, 0xF600, (int)obj);
    obj->b8c |= 0x3C;
    obj->h3a4 |= 0x80;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    FUN_0017ec50(obj, i);
    k = (obj->id & 0xC) >> 2;
    g_sides[k & 0xff].h30[(obj->id & 0x30) >> 4] = 0;
    *(short *)((char *)obj + 0x4d4) = 1200;
    FUN_00141b90(obj);
}
