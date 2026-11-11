#include "symbols.h"
#include "actor.h"
#include "scene.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int, int, int);
extern void FUN_00141b90(void *);
extern void FUN_00189760(int, int, int, int, int);
extern int FUN_0031f460(int idx, int val);

/* FUN_0016f800 0x16F800, 432 bytes */
void FUN_0016f800(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned char j;
    unsigned int t;
    FUN_0016b500(obj);
    t = obj->state & 0x80844001;
    obj->state = t;
    obj->state = t | 0x44000;
    FUN_00189760(0xF300, 0, 0xC00, 0xF600, (int)obj);
    obj->h3a4 |= 0x80;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    j = ((obj->id & 0xC) >> 2) & 0xff;
    g_sides[j].h2e = 1200;
    obj->flags270 |= 0x4000;
    FUN_0017ec50(obj, j, 1200, i);
    obj->b8c |= 0x3C;
    obj->b8c |= 0x80;
    FUN_0031f460((obj->id & 0xC) >> 2, 0);
    g_sides[(obj->id & 0xC) >> 2].member[(obj->id & 0x30) >> 4].m18 = 0;
    g_sides[(obj->id & 0xC) >> 2].member[(obj->id & 0x30) >> 4].m19 = 0;
    FUN_00141b90(obj);
}
