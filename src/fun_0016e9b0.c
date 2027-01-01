#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "challenge.h"
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* Actor +0x507 (u8, 0/1 picks the flags498 bit, reset to 0xFF): no member yet, read through Actor's own padding.
 * A cast to a foreign struct made CW keep &obj->shiftMemberIndex in a register (94.2%); the Actor member access matches. */

/* actor_enterState4000Slot93 0x16E9B0, 320 bytes */
/* desc: State entry handler (g_3631c0 slot 93) that sets state bit 0x4000 and selects flags498 bit 0x20000 or 0x40000 from b507. */
void actor_enterState4000Slot93(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    unsigned char k;
    actor_beginStateEntry(obj);
    t = obj->state & 0x80804001;
    obj->state = t;
    obj->state = t | 0x4000;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    obj->flags498 &= 0xfff9ffff;
    k = obj->shiftMemberIndex;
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
    obj->shiftMemberIndex = 0xff;
    actor_resetScriptState(obj);
}
