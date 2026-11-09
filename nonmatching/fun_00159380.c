/* NON-MATCHING best attempt: best 96.3%: only s0/s1 swap (target keeps arg1 in s0, outer p10 in s1; ours reversed); tried local decl order, reusing arg1 as inner var (worse 95.6%) */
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
    Obj *s4;
    int s3;
    int s2;
    Obj *s0;
    short sa, sb;
    Obj *s1;
    int v;

    s1 = arg1->p10;
    s3 = arg2->x0;
    sa = s3;
    s2 = arg2->x8;
    sb = s2;
    if (!FUN_001563d0(s1, &sa, &sb))
        return 0;
    s4 = FUN_00164aa0(arg1, 0, FUN_0015c600, 0, 0, 0);
    if (s4) {
        s0 = s4->p10;
        FUN_0015ef60((unsigned char)((arg0 & 0xff) - 6), (char *)s0 + 0x268);
        v = s1->fdc & 0x3f;
        s0->fdc = v;
        s0->fdc = v | 0x10000;
        s0->f5e8 = D_35E980;
        s0->f8c &= 0xfd;
        s0->f8c |= s1->f8c & 2;
        s0->x0 = sa;
        s0->x2 = sb;
        s0->fF2 = 0xffff;
        s0->f5e0 = 0;
    }
    FUN_0015c820(s4, s3, s2);
    return s4;
}
