#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);

/* actor_enterState08Slot46 0x16DD00, 288 bytes */
/* desc: State entry handler (g_3631c0 slot 46) that sets state bit 0x8, sets flags494 0x600 and flags270 0x4000 and clears the
 * member's m18/m19. */
void actor_enterState08Slot46(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    actor_beginStateEntry(obj);
    obj->state &= 0x80800008;
    obj->state |= 0x8;
    obj->flags494 |= 0x600;
    obj->flags270 &= 0x600;
    g_sides[actor_getOpponentSide(obj->id) & 0xff].b07 = 0;
    obj->flags270 |= 0x4000;
    g_sides[(obj->id & 0xc) >> 2].member[(obj->id & 0x30) >> 4].m18 = 0;
    g_sides[(obj->id & 0xc) >> 2].member[(obj->id & 0x30) >> 4].m19 = 0;
    actor_resetScriptState(obj);
}
