#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern void FUN_0016b700(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);

/* FUN_0016fe30 0x16FE30, 112 bytes */
void FUN_0016fe30(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    FUN_0016b700(obj);
    obj->flags270 = 0;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
