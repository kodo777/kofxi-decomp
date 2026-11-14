/* NON-MATCHING best attempt: best 94.2%: logic correct (if b507==0/else if ==1, size 320 vs 316); CW hoists &obj->b507 (addiu v0,s0,0x507) because Actor struct has no field at 0x507 (struct ends 0x5e8 w/o it); tried ptr macro, ActorTail cast struct, temp k, switch (worse). Next: add b507 field to Actor in actor.h (needs analyst) and retry */
#include "symbols.h"
#include "challenge.h"
#include "actor.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);

typedef struct { char pad[0x507]; unsigned char b507; } ActorTail;
#define B507(o) (((ActorTail *)(o))->b507)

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
