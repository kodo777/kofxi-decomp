#include "symbols.h"

typedef struct S159030 { char pad[0x8c]; unsigned char f8c; char pad1[0xdc - 0x8d]; unsigned dc; char pad2[0xf2 - 0xe0]; unsigned short f2; char pad3[0x268 - 0xf4]; char f268[0x5e0 - 0x268]; short f5e0; char pad5[6]; void *f5e8; } S159030;
typedef struct O159030 { char pad[0x10]; S159030 *p; } O159030;

extern int FUN_001563d0(S159030 *, short *, short *);
extern O159030 *FUN_00164aa0(O159030 *, int, void *, int, int, int);
extern void FUN_0015c600(void);
extern void FUN_0015ef60(unsigned short, void *);
extern void FUN_0014e3f0(int, int);
extern void FUN_0015c820(O159030 *, short, short);
extern char g_35e970[];

/* FUN_00159030 0x159030, 352 bytes */
O159030 *FUN_00159030(int a0, O159030 *o, short *q)
{
    O159030 *r;
    S159030 *s = o->p;
    short x = q[0];
    short px = x;
    short y = q[4];
    short py = y;
    if (!FUN_001563d0(s, &px, &py)) return 0;
    r = FUN_00164aa0(o, 0, FUN_0015c600, 0, 0, 0);
    if (r) {
        unsigned char k = a0;
        S159030 *t = r->p;
        unsigned d;
        FUN_0015ef60(k - 2, t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        t->f5e8 = g_35e970;
        t->f8c &= 0xfd;
        t->f8c |= s->f8c & 2;
        if (!(*((unsigned char *)s + 0x59c) & 4)) FUN_0014e3f0((k + 11) | 0x100, 0);
        *(short *)t = px;
        *(short *)((char *)t + 2) = py;
        t->f2 = 0xffff;
        t->f5e0 = 0;
    }
    FUN_0015c820(r, x, y);
    return r;
}
