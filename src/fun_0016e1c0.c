#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern void FUN_0016b500(void *);
extern void FUN_001897d0(void *);
extern unsigned int actor_getSide(int a);
extern void FUN_0017ec50(void *);

/* FUN_0016e1c0 0x16E1C0, 400 bytes */
void FUN_0016e1c0(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned int t;
    unsigned char i;
    unsigned int side;
    FUN_0016b500(obj);
    t = obj->state & 0x80802001;
    obj->state = t;
    obj->state = t | 0x2000;
    i = (obj->id & 0xc) >> 2;
    FUN_001897d0(obj);
    g_sides[i].h36 = 600;
    obj->flags270 &= 0x600;
    side = actor_getSide(obj->id) & 0xFF;
    g_sides[side].b07 = 0;
    obj->flags270 |= 0x4000;
    obj->b8c |= 0x3c;
    FUN_0017ec50(obj);
    if (g_sides[(obj->id & 0xc) >> 2].h30[(obj->id & 0x30) >> 4] != 0) {
        *(short *)((char *)obj + 0x4d4) = 0;
    } else {
        *(short *)((char *)obj + 0x4d4) /= 2;
    }
    FUN_00141b90(obj);
    g_sides[(obj->id & 0xc) >> 2].flags0c |= 0x20;
}
