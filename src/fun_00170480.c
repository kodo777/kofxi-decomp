#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"
#include "scene.h"

extern void FUN_0016b700(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);

/* FUN_00170480 0x170480, 272 bytes */
void FUN_00170480(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned char j;
    FUN_0016b700(obj);
    obj->state |= 0x20000;
    obj->b8c &= 0xC3;
    j = (obj->id & 0xC) >> 2;
    g_sides[j].h36 = 600;
    g_sides[j].h2e = 1200;
    g_sides[j].h30[(obj->id & 0x30) >> 4] = 1200;
    *(short *)((char *)obj + 0x4d4) = 0;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
