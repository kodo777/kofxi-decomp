/* NON-MATCHING best attempt: best 96.3%: only s0/s1 swap (target keeps arg1 and inner p10 in s0, outer p10 in s1; ours reversed). r/x/y get s4/s3/s2 when declared in that order. Outer p10 stays in s0 whether declared first with an initializer (95.6%), before or after the inner pointer, or with the inner pointer and masked value in a nested block as in matched siblings 0x158800/0x159ef0 (96.3%). Earlier: reusing arg1 as inner var (95.6%). Untried: distinct struct types for arg1 and p10, extra uses or temps changing use counts; good permuter candidate */
#include "symbols.h"

typedef struct Obj {
    short x0;
    short x2;
    char pad4[0x8 - 4];
    short x8;
    char pad0a[0x10 - 0xa];
    struct Obj *p10;
    char pad14[0x8c - 0x14];
    unsigned char f8c;
    char pad8d[0xdc - 0x8d];
    int fdc;
    char padE0[0xf2 - 0xe0];
    unsigned short fF2;
    char padF4[0x5e0 - 0xf4];
    short f5e0;
    char pad5e2[0x5e8 - 0x5e2];
    void *f5e8;
} Obj;

extern int FUN_001563d0(Obj *o, short *a, short *b);
extern Obj *FUN_00164aa0(Obj *o, int a, void *fn, int b, int c, int d);
extern void FUN_0015ef60(int a, void *p);
extern void FUN_0015c820(Obj *o, int a, int b);
extern void FUN_0015c600(void);
extern char D_35E980[];

/* FUN_00159380 0x159380, 320 bytes */
Obj *FUN_00159380(int arg0, Obj *arg1, Obj *arg2)
{
    Obj *r;
    int x;
    int y;
    short sa, sb;
    Obj *s;

    s = arg1->p10;
    x = arg2->x0;
    sa = x;
    y = arg2->x8;
    sb = y;
    if (!FUN_001563d0(s, &sa, &sb))
        return 0;
    r = FUN_00164aa0(arg1, 0, FUN_0015c600, 0, 0, 0);
    if (r) {
        Obj *t = r->p10;
        int d;
        FUN_0015ef60((unsigned char)((arg0 & 0xff) - 6), (char *)t + 0x268);
        d = s->fdc & 0x3f;
        t->fdc = d;
        t->fdc = d | 0x10000;
        t->f5e8 = D_35E980;
        t->f8c &= 0xfd;
        t->f8c |= s->f8c & 2;
        t->x0 = sa;
        t->x2 = sb;
        t->fF2 = 0xffff;
        t->f5e0 = 0;
    }
    FUN_0015c820(r, x, y);
    return r;
}
