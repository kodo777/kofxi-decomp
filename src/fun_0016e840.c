#include "symbols.h"
#include "actor.h"

extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);
extern void FUN_0016b500(void *);
extern int FUN_0031f460(int idx, int val);
typedef struct { char a[0x248]; } Row;

/* FUN_0016e840 0x16E840, 368 bytes */
void FUN_0016e840(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    FUN_0016b500(o);
    o->state &= 0x80802001;
    *(short *)&((Row *)((char *)g_sides + 0x2e))[(o->id & 0xC) >> 2] = 1200;
    o->state |= 0x2000;
    o->b8c &= 0xC3;
    *(short *)((char *)o + 2) = 0x2a0;
    o->flags270 &= 0x600;
    i = actor_getSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(o, i);
    FUN_0031f460((o->id & 0xC) >> 2, 0);
    ((Row *)((char *)g_sides + 0x164))[(o->id & 0xC) >> 2].a[((o->id & 0x30) >> 4) * 0x20] = 0;
    ((Row *)((char *)g_sides + 0x165))[(o->id & 0xC) >> 2].a[((o->id & 0x30) >> 4) * 0x20] = 0;
    FUN_00141b90(o);
}
