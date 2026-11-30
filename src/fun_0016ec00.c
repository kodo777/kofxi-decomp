#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(void *);
extern void FUN_001897d0(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);

/* FUN_0016ec00 0x16EC00, 304 bytes */
void FUN_0016ec00(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned char k;
    unsigned int t;
    actor_beginStateEntry(obj);
    t = obj->state & 0x80802001;
    obj->state = t;
    obj->state = t | 0x2000;
    k = (obj->id & 0xC) >> 2;
    FUN_001897d0(obj);
    g_sides[k].h36 = 600;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    obj->b8c |= 0x3C;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
    g_sides[(obj->id & 0xC) >> 2].flags0c |= 0x100;
}
