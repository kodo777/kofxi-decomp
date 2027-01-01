#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_beginStateEntry(Actor *);
typedef struct { char a[0x248]; } Row;

/* actor_enterState2000Slot53 0x16E350, 368 bytes */
/* desc: State entry handler (g_3631c0 slots 53 and 57) that sets state bit 0x2000, sets the side's h2e timer and clears the
 * member's flags. */
void actor_enterState2000Slot53(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    actor_beginStateEntry(o);
    o->state &= 0x80802001;
    *(short *)&((Row *)((char *)g_sides + 0x2e))[(o->id & 0xC) >> 2] = 1200;
    o->state |= 0x2000;
    o->flipFlags &= 0xC3;
    *(short *)((char *)o + 2) = 0x2a0;
    o->flags270 &= 0x600;
    i = actor_getOpponentSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(o, i);
    stage_setSideFlag((o->id & 0xC) >> 2, 0);
    ((Row *)((char *)g_sides + 0x164))[(o->id & 0xC) >> 2].a[((o->id & 0x30) >> 4) * 0x20] = 0;
    ((Row *)((char *)g_sides + 0x165))[(o->id & 0xC) >> 2].a[((o->id & 0x30) >> 4) * 0x20] = 0;
    actor_resetScriptState(o);
}
