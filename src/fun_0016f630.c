#include "symbols.h"
#include "actor.h"
#include "scene.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *);
extern void FUN_0031f460(int, int);
extern void FUN_0015d980(void *);
extern void FUN_00141b90(void *);

/* FUN_0016f630 0x16F630, 464 bytes */
void FUN_0016f630(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int o;
    FUN_0016b500(obj);
    obj->state = obj->state & 0x80844001;
    obj->state |= 0x44000;
    obj->b8c |= 0x3C;
    *(unsigned short *)((char *)obj + 0x3a4) |= 0x80;
    obj->flags270 &= 0x600;
    g_sides[actor_getSide(obj->id) & 0xff].b07 = 0;
    o = (unsigned char)((obj->id & 0xC) >> 2) * 0x248;
    *(short *)((char *)&g_sides[0].h2e + o) = 1200;
    FUN_0017ec50(obj);
    obj->b8c |= 0x3C;
    FUN_0031f460((obj->id & 0xC) >> 2, 0);
    *((char *)&g_sides[0].member[0].m18 + ((obj->id & 0xC) >> 2) * 0x248 + (((obj->id & 0x30) >> 4) << 5)) = 0;
    *((char *)&g_sides[0].member[0].m19 + ((obj->id & 0xC) >> 2) * 0x248 + (((obj->id & 0x30) >> 4) << 5)) = 0;
    *(short *)((char *)&g_sides[0].h30 + o + ((obj->id & 0x30) >> 4) * 2) = 0;
    *(short *)((char *)obj + 0x4d4) = 1200;
    FUN_0015d980(obj);
    FUN_00141b90(obj);
}
