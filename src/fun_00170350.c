#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "scene.h"
#include "actor.h"
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *);

/* actor_enterState20000Flag1000000 0x170350, 304 bytes */
/* desc: State entry that sets state bit 0x20000 and flags498 bit 0x1000000, refills the values and counts the use on the side. */
void actor_enterState20000Flag1000000(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned char i;
    actor_clearStateEntryFlags(obj);
    obj->state |= 0x20000;
    obj->flipFlags &= 0xc3;
    obj->flags498 |= 0x01000000;
    i = (obj->id & 0xc) >> 2;
    /* best attempt 99.7%: only the order of `li t0,600` vs `addiu v1,%lo(g_9bdb80)` differs */
    *(short *)((char *)&g_sides[0].h36 + i * 0x248) = 600;
    *(short *)((char *)&g_sides[0].h2e + i * 0x248) = 1200;
    *(short *)((char *)&g_sides[0].h30 + i * 0x248 + ((obj->id & 0x30) >> 4) * 2) = 1200;
    obj->s4d4 = 0;
    *(unsigned short *)((char *)&g_sides[0].pad18[0] + i * 0x248) += 1;
    obj->flags270 &= 0x600;
    *((unsigned char *)&g_sides[0].b07 + (actor_getOpponentSide(obj->id) & 0xff) * 0x248) = 0;
    actor_resetBranchContactState(obj);
    actor_resetScriptState(obj);
}
