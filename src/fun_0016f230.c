#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"
#include "scene.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int, int);

/* FUN_0016f230 0x16F230, 240 bytes */
void FUN_0016f230(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    FUN_0016b500(obj);
    obj->state = obj->state & 0x80802001;
    g_sides[(obj->id & 0xC) >> 2].h2e = 1200;
    obj->state |= 0x2000;
    obj->b8c &= 0xC3;
    *(short *)((char *)obj + 2) = 0x2A0;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    *(short *)((char *)obj + 0x39a) = 4;
    *(short *)((char *)obj + 0x39c) = 4;
    FUN_0017ec50(obj, i * 0x248, i);
    FUN_00141b90(obj);
}
