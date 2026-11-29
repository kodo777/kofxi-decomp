#include "symbols.h"
extern void FUN_00141b90(void *);
#include "actor.h"

extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int, int);
extern void FUN_0016b500(void *);
extern void FUN_001897d0(void *);
typedef struct { char a[0x248]; } Row;
typedef struct { char p[0x4d4]; short h; } T4d4;

/* FUN_0016f0c0 0x16F0C0, 368 bytes */
void FUN_0016f0c0(int *arg)
{
    Actor *o = (Actor *)arg[4];
    unsigned char s;
    int i;
    FUN_0016b500(o);
    o->state &= 0x80802001;
    o->state |= 0x2000;
    s = (o->id & 0xC) >> 2;
    FUN_001897d0(o);
    ((short *)&((Row *)((char *)g_sides + 0x36))[s])[0] = 600;
    o->flags270 &= 0x600;
    i = actor_getSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    o->flags270 |= 0x4000;
    o->b8c |= 0x3C;
    *(short *)((char *)o + 0x39a) = 600;
    *(short *)((char *)o + 0x39c) = 600;
    FUN_0017ec50(o, i * 0x248, i);
    if (((short *)&((Row *)((char *)g_sides + 0x30))[(o->id & 0xC) >> 2])[(o->id & 0x30) >> 4] != 0) {
        ((T4d4 *)o)->h = 0;
    } else {
        ((T4d4 *)o)->h /= 2;
    }
    FUN_00141b90(o);
}
