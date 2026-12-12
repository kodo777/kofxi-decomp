#include "symbols.h"
#include "actor.h"

typedef struct { unsigned short v; } H;
extern int actor_getOpponentSide(int);
extern void actor_turnAroundIfNeeded(void *, int);
extern void actor_clearBranchCallbacks(Actor *);
extern void actor_resetBranchState(void *);
extern void actor_loadBranchEntry(Actor *, int);

/* actor_startBranchScript 0x182840, 400 bytes */
/* desc: State entry that points the actor at the branch script for its move id and loads the first entry. */
void actor_startBranchScript(int *arg)
{
    Actor *o = (Actor *)arg[4];
    unsigned char *p = (unsigned char *)o;
    unsigned short k = *(short *)(p + 0x50C) - 288;
    short *t;
    int i;
    if (k < 16) {
        t = (short *)g_9bb848;
        *(short **)(p + 0x510) = (short *)((char *)t + (short)((unsigned int)((H *)((k << 1) + g_9bb848))[1].v >> 1) * 2);
        if ((unsigned int)(*(short *)(p + 0x50C) - 293) < 2) {
            i = actor_getOpponentSide(o->id) & 0xff;
            g_sides[i].b07 = 0;
            actor_turnAroundIfNeeded(o, i);
        }
    } else {
        t = (short *)g_9bb850;
        *(short **)(p + 0x510) = (short *)((char *)t + (short)((unsigned int)((H *)(((unsigned short)(k - 16) << 1) + g_9bb850))[1].v >> 1) * 2);
    }
    actor_clearBranchCallbacks(o);
    *(void **)(p + 0x544) = (void *)actor_branchCondAlways_2;
    *(unsigned char *)(p + 0x540) = 1;
    o->state &= 0x1C;
    o->flags490 &= 0x3000;
    o->flags494 &= 0x101A0;
    o->flags270 &= 0x600;
    if (!(p[0x4F0] & 0x80))
        p[0x8C] &= 0xC3;
    o->flags494 |= 1;
    actor_resetBranchState(o);
    actor_loadBranchEntry(o, 1);
    *(unsigned int *)(p + 0x530) |= 0x80000000;
    p[0x514] = 0;
}
