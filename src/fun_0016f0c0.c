#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int, int);
extern void actor_beginStateEntry(Actor *);
extern void actor_loadState2000VelAccel(Actor *);
typedef struct { char a[0x248]; } Row;
typedef struct { char p[0x4d4]; short h; } T4d4;

/* actor_enterState2000Slot64 0x16F0C0, 368 bytes */
/* desc: State entry handler (g_3631c0 slot 64) that sets state bit 0x2000, sets 600-frame timers and halves or clears s4d4. */
void actor_enterState2000Slot64(int *arg)
{
    Actor *o = (Actor *)arg[4];
    unsigned char s;
    int i;
    actor_beginStateEntry(o);
    o->state &= 0x80802001;
    o->state |= 0x2000;
    s = (o->id & 0xC) >> 2;
    actor_loadState2000VelAccel(o);
    ((short *)&((Row *)((char *)g_sides + 0x36))[s])[0] = 600;
    o->flags270 &= 0x600;
    i = actor_getOpponentSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    o->flags270 |= 0x4000;
    o->flipFlags |= 0x3C;
    o->hitCheckTimer = 600;
    o->catchCheckTimer = 600;
    actor_resetBranchContactState(o, i * 0x248, i);
    if (((short *)&((Row *)((char *)g_sides + 0x30))[(o->id & 0xC) >> 2])[(o->id & 0x30) >> 4] != 0) {
        ((T4d4 *)o)->h = 0;
    } else {
        ((T4d4 *)o)->h /= 2;
    }
    actor_resetScriptState(o);
}
