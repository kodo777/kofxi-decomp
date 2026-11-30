#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(void *);
extern int actor_getSide(int);
extern void FUN_00189760(int, int, int, int, int);
extern void FUN_0017ec50(void *);
extern void fx_createToolBackTask(void *);

/* FUN_0016f3d0 0x16F3D0, 304 bytes */
void FUN_0016f3d0(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned char j;
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80812001;
    obj->state |= 0x12000;
    j = (obj->id & 0xC) >> 2;
    FUN_00189760(0xC00, 0, 0xC00, 0xF0A8, (int)obj);
    g_sides[j].h36 = 600;
    obj->flags270 &= 0x600;
    g_sides[actor_getSide(obj->id) & 0xff].b07 = 0;
    g_sides[j].h2e = 1200;
    obj->flags270 |= 0x4000;
    obj->b8c |= 0x3C;
    FUN_0017ec50(obj);
    fx_createToolBackTask(obj);
    FUN_00141b90(obj);
}
