#include "symbols.h"
#include "actor.h"

extern void FUN_0016b500(void *p);
extern void FUN_0018cc50(int a, int b, int c, void *d);
extern unsigned int actor_getSide(int a);
extern void FUN_0017ec50(void *p);
extern void FUN_00141b90(void *p);

/* FUN_0016c590 0x16C590, 192 bytes */
void FUN_0016c590(int *arg0)
{
    Actor *s = (Actor *)arg0[4];
    unsigned int t;
    unsigned int side;
    FUN_0016b500(s);
    t = s->state & 0xA0800400;
    s->state = t;
    s->state = t | 0x20000400;
    FUN_0018cc50(s->hea, 1, 3, s);
    s->flags270 &= 0x600;
    side = actor_getSide(s->id) & 0xFF;
    g_9bdb57[side * 0x248] = 0;
    s->flags270 |= 0x4000;
    FUN_0017ec50(s);
    FUN_00141b90(s);
}
