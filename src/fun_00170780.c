#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);

/* FUN_00170780 0x170780, 272 bytes */
void FUN_00170780(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    unsigned int s;
    FUN_0016b500(obj);
    t = obj->state & 0x80802001;
    obj->state = t;
    obj->state = t | 0x40000;
    s = (unsigned char)((obj->id & 0xc) >> 2);
    g_sides[s].h36 = 600;
    g_sides[s].h30[(obj->id & 0x30) >> 4] = 0;
    *(short *)((char *)obj + 0x4d4) = 1200;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->b8c |= 0x3c;
    FUN_0017ec50(obj, i);
    FUN_00141b90(obj);
}
