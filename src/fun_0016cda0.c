#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterStateNoBitSlot32 0x16CDA0, 272 bytes */
/* desc: State entry handler (g_3631c0 slot 32) that sets no state bit, sets flags494 0x200 and clears the member's m18/m19. */
void actor_enterStateNoBitSlot32(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80800000;
    obj->flags494 |= 0x200;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    g_sides[(obj->id & 0xC) >> 2].member[(obj->id & 0x30) >> 4].m18 = 0;
    g_sides[(obj->id & 0xC) >> 2].member[(obj->id & 0x30) >> 4].m19 = 0;
    actor_resetScriptState(obj);
}
