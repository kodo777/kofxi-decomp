/* NON-MATCHING best attempt: best 99.7%: lo/t register swap (target lo=a2,hi=a1,t=a0; ours t=a2,lo=a0). Breaks rule step 2/3: t is assigned after lo/hi but is coloured into the highest reg, so creation order is not source order here (v's creation interacts). 2026-12-11 tried: v before t (t fixes to a0 but lo/hi swap, 95.0%), hi assigned before lo (no effect, copy-propagated into v), v=(hi<<16)|lo (95.2%, same lo/hi swap), hi=a->hi<<16 temp (95.0%), opt_dead_assignments off (94.7%, uses a3). Untried: opt_propagation off with t-after-v order, t-after-v plus extra lo/hi temp to reorder lo/hi creation, permuter on t-after-v variant */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define obj_clearFlagHandlers obj_clearFlagHandlers_shared_h
#include "symbols.h"
#undef obj_clearFlagHandlers

extern int side_getPointActor(int p);
extern int actor_getOwnerActor(int p);
extern void obj_clearFlagHandlers(int p, unsigned int v);

typedef struct {
    unsigned short lo;
    unsigned short hi;
    unsigned short t;
} Arg1491e0;

int FUN_001491e0(Arg1491e0 *a, char *b)
{
    unsigned int lo = a->lo;
    unsigned int hi = a->hi;
    unsigned short t = a->t;
    unsigned int v = lo | (hi << 16);
    int p;

    if (*(unsigned char *)(b + 1080) & 2) {
        switch (t) {
        case 0:
            p = (int)b;
            break;
        case 1:
            p = side_getPointActor(*(int *)(b + 220));
            break;
        }
        if (*(int *)(b + 220) & 0x1e03c00) {
            obj_clearFlagHandlers(actor_getOwnerActor(p), v);
        } else {
            obj_clearFlagHandlers(p, v);
        }
    }
    return 3;
}
