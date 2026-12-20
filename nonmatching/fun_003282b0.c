/* NON-MATCHING best attempt: best 91.4% (was 77.1%): #pragma opt_dead_assignments off before FUN_003282b0 removes the saved p-pointer move (a6/t2) and shrinks ours to 68 vs target 72; target keeps q->a in v1/loads it early, puts sum in a0 and moves a0,v1 before the call. Tried with dead off/propagation off/both: assignment and declaration permutations, local/direct arg mixes, int/short/ushort types, same-struct p/q, K&R, funcs.h int prototype, call casts, all stay 91.4/91.2 or worse. */
/* NON-MATCHING best attempt: best 77.1%: parked tier 2026-12-14: not a scheduler (group E) difference: the load order is close, the rest is register coalescing. Target puts sum in a0 and q->a/p->y in v1/v0 then moves them to a0/a1; ours colours q->a straight into a0 and saves p in a6. So the scheduler rule (statement order/height) is not what is broken. Tried: opt_propagation off pragma on the inline-helper attempt = 77.1% (identical); funcs.h int prototype + (unsigned short) cast on the sum = 63.1% (72 bytes but q->a goes a2->a0, p->y via a6); sum/p->y/q->a as ushort locals in target load order = 77.1% (identical). Still not tried: K&R call, q/p as the same struct type, permuter on the 77.1% saved form */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define director_createSpriteTask FUN_003239e0_shared_h
#include "symbols.h"
#undef director_createSpriteTask

typedef struct {
    unsigned short x;
    unsigned short y;
} Pt3282;

typedef struct {
    char pad[18];
    unsigned short a;
    short b;
    unsigned short c;
    unsigned short d;
    unsigned short e;
} Obj3282;

extern void director_createSpriteTask(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3, unsigned short a4, short a5);

/* FUN_003282b0 0x3282B0, 80 bytes */
#pragma opt_dead_assignments off
int FUN_003282b0(Pt3282 *p, Obj3282 *q)
{
    unsigned short sum = p->x + q->c;
    unsigned short y = p->y;
    unsigned short a = q->a;
    director_createSpriteTask(a, y, sum, q->d, q->e, q->b);
    return 2;
}
