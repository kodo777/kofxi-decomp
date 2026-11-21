/* NON-MATCHING best attempt: best 95.9%: only s-register allocation differs (target o=s0,s=s1,y=s2,x=s3,r=s4; ours s=s0,o=s1,x=s2,y=s3); ff2 as unsigned short fixed li 0xffff (95.1->95.9); allocation unchanged by: s declared/assigned after x,y; s=o->p inside call arg; sx=a->a then x=sx copies; local copy oo=o; int x,y gives y=s0,x=s1,s=s2,o=s3 (exact reverse of target, extra sign-extends) - permuter candidate */
#include "symbols.h"

typedef struct S159930 { short f0; short f2; char pad[0x88]; unsigned char f8c; char pad1[0x4f]; unsigned dc; char pad2[0x12]; unsigned short ff2; char pad3[0x4ec]; short f5e0; char pad4[6]; void *f5e8; } S159930;
typedef struct O159930 { char pad[0x10]; S159930 *p; } O159930;
typedef struct A159930 { short a; char pad[6]; short b; } A159930;

extern char D_35E998[];
extern int FUN_001563d0(S159930 *, short *, short *);
extern O159930 *FUN_00164aa0(O159930 *, int, void *, int, int, int);
extern void FUN_0015ef60(int, void *);
extern void FUN_0015c600(void *);
extern void FUN_0015c820(O159930 *, short, short);

/* FUN_00159930 0x159930, 320 bytes */
O159930 *FUN_00159930(int a0, O159930 *o, A159930 *a)
{
    S159930 *s = o->p;
    O159930 *r;
    short y, x, sx, sy;
    sx = a->a;
    sy = a->b;
    x = sx;
    y = sy;
    if (!FUN_001563d0(s, &sx, &sy)) return 0;
    r = FUN_00164aa0(o,0, FUN_0015c600, 0, 0, 0);
    if (r) {
        S159930 *t = r->p;
        unsigned d;
        FUN_0015ef60((unsigned char)(((unsigned char)a0) - 7), (char *)t + 0x268);
        d = s->dc & 0x3f;
        t->dc = d;
        t->dc = d | 0x10000;
        t->f5e8 = D_35E998;
        t->f8c &= 0xfd;
        t->f8c |= s->f8c & 2;
        t->f0 = sx;
        t->f2 = sy;
        t->ff2 = 0xffff;
        t->f5e0 = 0;
    }
    FUN_0015c820(r, x, y);
    return r;
}
