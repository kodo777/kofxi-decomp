#include "symbols.h"
extern void FUN_00141b90(void *);
#include "challenge.h"
#include "actor.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);

/* Actor +0x507 (u8, 0/1 picks the flags498 bit, reset to 0xFF): no member yet, read through Actor's own padding.
 * A cast to a foreign struct made CW keep &obj->b507 in a register (94.2%); the Actor member access matches. */
#define B507(o) (*(unsigned char *)&(o)->pad504[3])

/* FUN_0016e9b0 0x16E9B0, 320 bytes */
void FUN_0016e9b0(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    unsigned char k;
    FUN_0016b500(obj);
    t = obj->state & 0x80804001;
    obj->state = t;
    obj->state = t | 0x4000;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(obj, i);
    obj->flags498 &= 0xfff9ffff;
    k = B507(obj);
    if (k == 0) {
        obj->flags498 |= 0x20000;
        if (g_gameMode == 7) {
            g_challenge.w10 |= 0x10000000;
        }
    } else if (k == 1) {
        obj->flags498 |= 0x40000;
        if (g_gameMode == 7) {
            g_challenge.w10 |= 0x20000000;
        }
    }
    B507(obj) = 0xff;
    FUN_00141b90(obj);
}
