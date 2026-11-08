#include "symbols.h"
#include "actor.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);
extern void FUN_0018cc50(int, int, int, void *);

/* FUN_0016bf00 0x16BF00, 192 bytes */
void FUN_0016bf00(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    FUN_0016b500(obj);
    t = obj->state & 0xA0800080;
    obj->state = t;
    obj->state = t | 0x20000080;
    FUN_0018cc50(obj->hea, 1, 0, obj);
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    obj->flags270 |= 0x4000;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
