/* NON-MATCHING best attempt: best 90.5%: compiler CSEs &o->b507 into a1 (addiu a1,s0,0x507; sb 0(a1)) and hoists array_setS16 args above the 0xff store; target keeps sb 0x507(s0) and li v0,1 in bnezl slot. Tried if/else, switch (worse), local c, X-struct field, volatile, typed s28c field */
#include "symbols.h"
#include "actor.h"

extern int actor_getSide(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);
extern void FUN_0016b500(void *);
extern void array_setS16(short *, int, short);

typedef struct { char pad[0x28c]; short s28c[1]; char pad2[0x507 - 0x28e]; unsigned char b507; } X;
#define s28c s28c

/* FUN_0016eea0 0x16EEA0, 256 bytes */
void FUN_0016eea0(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    FUN_0016b500(o);
    o->state &= 0x80804001;
    o->state |= 0x4000;
    o->flags270 &= 0x600;
    i = actor_getSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    FUN_0017ec50(o, i);
    o->flags498 &= 0xffe7ffff;
    {
        unsigned int c = ((X *)o)->b507;
        if (c == 0) {
            o->flags498 |= 0x80000;
        } else if (c == 1) {
            o->flags498 |= 0x100000;
        }
    }
    ((X *)o)->b507 = 0xff;
    array_setS16(((X *)o)->s28c, 1, 0);
    FUN_00141b90(o);
}
