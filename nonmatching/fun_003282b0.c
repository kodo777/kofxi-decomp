/* NON-MATCHING best attempt: best 77.1%: parked retry 2026-11-26: opt_common_subs off pragma alone on the saved attempt = 62.8% (same 72-byte length, but q is copied to a5 and sum is masked into a2 directly); p->x/p->y copied into locals first = 77.1% (no change); static inline helper taking the ushort sum + p,q = 77.1% (inlined into identical code). Target evaluates sum into a0 and q18/p2 into v1/v0 and moves them, so the args look like temps made before the call. Not tried: pragma + inline helper, pragma + int prototype with an (unsigned short) cast, K&R call, q/p as the same struct type */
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
static inline void call3282(unsigned short sum, Pt3282 *p, Obj3282 *q)
{
    director_createSpriteTask(q->a, p->y, sum, q->d, q->e, q->b);
}

int FUN_003282b0(Pt3282 *p, Obj3282 *q)
{
    call3282(p->x + q->c, p, q);
    return 2;
}
