#include "symbols.h"
extern void actor_resetScriptState(void *p);
#include "actor.h"

extern void actor_beginStateEntry(Actor *p);
extern void actor_loadJumpVelocity(int a, int b, int c, Actor *d);
extern unsigned int actor_getOpponentSide(int a);
extern void actor_resetBranchContactState(void *p);

/* actor_enterState20000200 0x16C360, 192 bytes */
/* desc: State entry handler that sets state bits 0x20000200 and loads motion parameters (mode 1, scale 2). */
void actor_enterState20000200(int *arg0)
{
    Actor *s = (Actor *)arg0[4];
    unsigned int t;
    unsigned int side;
    actor_beginStateEntry(s);
    t = s->state & 0xA0800200;
    s->state = t;
    s->state = t | 0x20000200;
    actor_loadJumpVelocity(s->charId, 1, 2, s);
    s->flags270 &= 0x600;
    side = actor_getOpponentSide(s->id) & 0xFF;
    g_sides[side].b07 = 0;
    s->flags270 |= 0x4000;
    actor_resetBranchContactState(s);
    actor_resetScriptState(s);
}
