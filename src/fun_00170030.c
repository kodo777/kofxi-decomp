#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "scene.h"
#include "actor.h"
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *);

/* actor_enterState20000Flag800000 0x170030, 288 bytes */
/* desc: State entry that sets state bit 0x20000 and flags498 bit 0x800000, refills the values and counts the use on the side. */
void actor_enterState20000Flag800000(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned char i;
    actor_clearStateEntryFlags(obj);
    obj->state |= 0x20000;
    obj->flipFlags &= 0xc3;
    obj->flags498 |= 0x800000;
    obj->flags270 &= 0x600;
    *((unsigned char *)&g_sides[0].b07 + (actor_getOpponentSide(obj->id) & 0xff) * 0x248) = 0;
    i = (obj->id & 0xc) >> 2;
    *(short *)((char *)&g_sides[0].h2e + i * 0x248) = 1200;
    *(short *)((char *)&g_sides[0].h30 + i * 0x248 + ((obj->id & 0x30) >> 4) * 2) = 1200;
    obj->s4d4 = 0;
    *(unsigned short *)((char *)&g_sides[0].pad18[0] + i * 0x248) += 1;
    actor_resetBranchContactState(obj);
    actor_resetScriptState(obj);
}
