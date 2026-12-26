/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9bb860 g_9bb860_shared_h
#include "symbols.h"
#undef g_9bb860

/* a contact link: the actor touched, the actor, the linked hit actor, their ids, and the flags (24 bytes) */
typedef struct {
    Actor *touched;
    Actor *self;
    Actor *linked;
    unsigned int touchedId;
    unsigned int linkedId;
    unsigned short flags;
} Link17f860;

extern Link17f860 g_9bb860[32];
extern Actor *side_getMemberActor(unsigned int id);
extern int actor_isTaskRefStale(Actor *a);

/* FUN_0017f860 0x17F860, 512 bytes */
/* desc: Records (or updates) the contact link of actor p with its contact and linked hit actors in the table of 32 at g_9bb860:
 * flags are replaced when bit 13 is set, else ORed in. */
void FUN_0017f860(Actor *p, unsigned short fl)
{
    int i;
    int unused20;
    int unused16;
    char k;
    int unused8;
    Actor *a;
    Actor *b;

    unused16 = 0;
    k = -1;
    if (g_9bb858 < 32) {
        a = (Actor *)p->contactActor;
        if (a) {
            if (a->id & 0x100000) {
                a = side_getMemberActor(a->id);
                p->contactActor = (int)a;
            }
            if (actor_isTaskRefStale(a)) {
                p->contactActor = 0;
            }
        }
        if (p->linkedHitActor) {
            b = (Actor *)p->linkedHitActor;
        } else {
            b = 0;
        }
        for (i = 0; i < g_9bb858; i++) {
            if (g_9bb860[i].self == p && g_9bb860[i].touched == a && g_9bb860[i].linked == b) {
                k = i;
                break;
            }
        }
        if (k == -1) {
            g_9bb860[g_9bb858].touched = a;
            g_9bb860[g_9bb858].self = p;
            g_9bb860[g_9bb858].linked = b;
            if (a) {
                g_9bb860[g_9bb858].touchedId = a->id;
            }
            if (b) {
                g_9bb860[g_9bb858].linkedId = b->id;
            }
            g_9bb860[g_9bb858].flags = fl;
            g_9bb858++;
        } else if (fl & 0x2000) {
            g_9bb860[k].flags = fl;
        } else {
            g_9bb860[k].flags |= fl;
        }
    } else {
    }
}
