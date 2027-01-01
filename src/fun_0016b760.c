#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "challenge.h"
#include "actor.h"

extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_beginStateEntry(Actor *);
typedef struct { char a[0x248]; } Row;

/* actor_enterStateNeutral 0x16B760, 368 bytes */
/* desc: State entry handler that sets no new state bit and resets the timers and the side's per-member flags. */
void actor_enterStateNeutral(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    actor_beginStateEntry(o);
    o->state &= 0x80800000;
    o->timer = 0;
    o->t500 = 0;
    o->flags270 &= 0x600;
    i = actor_getOpponentSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(o, i);
    stage_setSideFlag((o->id & 0xC) >> 2, 0);
    ((Row *)((char *)g_sides + 0x164))[(o->id & 0xC) >> 2].a[((o->id & 0x30) >> 4) * 0x20] = 0;
    ((Row *)((char *)g_sides + 0x165))[(o->id & 0xC) >> 2].a[((o->id & 0x30) >> 4) * 0x20] = 0;
    actor_resetScriptState(o);
    if (g_gameMode == 7) {
        if (((o->id & 0xC) >> 2) == g_9e9720) {
            g_challenge.w0c = 0;
        } else if (((o->id & 0xC) >> 2) == (g_9e9720 ^ 1)) {
            (*(int *)&g_challenge.w10) = 0;
        }
    }
}
