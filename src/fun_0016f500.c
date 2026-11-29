#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"
#include "scene.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *);

/* FUN_0016f500 0x16F500, 304 bytes */
void FUN_0016f500(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    FUN_0016b500(obj);
    obj->state = obj->state & 0x80812001;
    obj->state |= 0x12000;
    obj->b8c |= 0x3C;
    *(short *)((char *)obj + 2) = 0x2A0;
    obj->flags270 &= 0x600;
    g_sides[actor_getSide(obj->id) & 0xff].b07 = 0;
    g_sides[(unsigned char)((obj->id & 0xC) >> 2)].h2e = 1200;
    g_sides[(obj->id & 0xC) >> 2].h30[(obj->id & 0x30) >> 4] = 1200;
    *(short *)((char *)obj + 0x4d4) = 0;
    FUN_0017ec50(obj);
    FUN_00141b90(obj);
}
