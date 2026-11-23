/* NON-MATCHING best attempt: best 77.1%: target sum p0+q11 gets a0 (allocated first), q9/p1 in v1/v0 then moved; ours puts sum in v0 and copies p to a6. Parked retry: struct view Pt{u16 x,y}/Obj{pad18,u16,s16,u16,u16,u16} with int prototype 63.1% (q9 loaded straight to a2 then moved); int/ushort sum local first collapses (63.1%); ushort-param prototype back to 77.1%. Not tried: K&R/unprototyped call, sum used twice, q/p as same struct type */
#include "symbols.h"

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

extern void FUN_003239e0(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3, unsigned short a4, short a5);

/* FUN_003282b0 0x3282B0, 80 bytes */
int FUN_003282b0(Pt3282 *p, Obj3282 *q)
{
    FUN_003239e0(q->a, p->y, p->x + q->c, q->d, q->e, q->b);
    return 2;
}
