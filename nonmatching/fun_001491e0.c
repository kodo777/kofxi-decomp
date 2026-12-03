/* NON-MATCHING best attempt: best 99.7%: only the lhu order of a[0]/a[2] (target loads lo,hi,t; ours t,hi,lo so lo/t registers swap). Parked retry 2026-11-26 tried: opt_common_subs off (99.3%, also swaps call arg moves), switch(a[2]) inline (t load sinks into branch), unsigned short lo/hi, unsigned int t + switch((unsigned short)t), struct arg {lo,hi,t} with one-expr v (95%) and with separate locals (99.7%). Untried: opt_dead_assignments/opt_propagation off, schedule-related pragmas, permuter */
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
