#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_beginStateEntry(Actor *);
extern void array_setS16(short *, int, short);

/* b507 is read as a member but stored through a char pointer: a member store lets CW CSE &o->b507 into a1 (90.5%). */
typedef struct { char pad[0x507]; unsigned char b507; } X;

/* actor_enterState4000Slot62 0x16EEA0, 256 bytes */
/* desc: State entry handler (g_3631c0 slot 62) that sets state bit 0x4000 and selects flags498 bit 0x80000 or 0x100000 from b507. */
void actor_enterState4000Slot62(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    actor_beginStateEntry(o);
    o->state &= 0x80804001;
    o->state |= 0x4000;
    o->flags270 &= 0x600;
    i = actor_getOpponentSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(o, i);
    o->flags498 &= 0xffe7ffff;
    if (((X *)o)->b507 == 0) {
        o->flags498 |= 0x80000;
    } else if (((X *)o)->b507 == 1) {
        o->flags498 |= 0x100000;
    }
    *((unsigned char *)o + 0x507) = 0xff;
    array_setS16((short *)((char *)o + 0x28c), 1, 0);
    actor_resetScriptState(o);
}
