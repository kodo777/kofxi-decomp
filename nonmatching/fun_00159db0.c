/* NON-MATCHING best attempt: best 96.3%: same register swap as siblings; o/s (s0/s1) and a/b (s3/s2) allocation swapped; tried local decl order, t hoisted (worse 91.5%), copies x/y */
#include "symbols.h"

typedef struct S159db0 { short f0; short f2; char pad[0x8c - 4]; unsigned char f8c; char pad1[0xdc - 0x8d]; unsigned dc; char pad2[0xf2 - 0xe0]; unsigned short f2b; char pad3[0x5e0 - 0xf4]; short f5e0; char pad5[6]; void *f5e8; } S159db0;
typedef struct O159db0 { char pad[0x10]; S159db0 *p; } O159db0;

extern int FUN_001563d0(S159db0 *, short *, short *);
extern O159db0 *FUN_00164aa0(O159db0 *, int, void *, int, int, int);
extern void FUN_0015ef60(unsigned char, void *);
extern void FUN_0015c820(O159db0 *, short, short);
extern void FUN_0015c600(void);
extern char g_35e9b0[];

/* FUN_00159db0 0x159DB0, 320 bytes */
O159db0 *FUN_00159db0(int a0, O159db0 *o, short *c)
{
    O159db0 *r;
    S159db0 *s;
    S159db0 *t;
    unsigned d;
    short a, x, b, y;
    s = o->p;
    a = c[0];
    x = a;
    b = c[4];
    y = b;
    if (!FUN_001563d0(s, &x, &y)) {
        return 0;
    }
    r = FUN_00164aa0(o, 0, FUN_0015c600, 0, 0, 0);
    if (r) {
        t = r->p;
        FUN_0015ef60((unsigned char)((unsigned char)a0 - 3), (char *)t + 0x268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        t->f5e8 = g_35e9b0;
        t->f8c &= 0xfd;
        t->f8c |= s->f8c & 2;
        t->f0 = x;
        t->f2 = y;
        t->f2b = 0xffff;
        t->f5e0 = 0;
    }
    FUN_0015c820(r, a, b);
    return r;
}
