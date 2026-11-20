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
extern char g_35e9b0[];

/* FUN_00159db0 0x159DB0, 320 bytes */
Obj *FUN_00159db0(int arg0, Obj *arg1, Obj *arg2)
{
    Obj *r;
    int x;
    int y;
    short sa, sb;
    Obj *s;
    Obj *o;

    o = arg1;
    s = o->p10;
    x = arg2->x0;
    sa = x;
    y = arg2->x8;
    sb = y;
    if (!FUN_001563d0(s, &sa, &sb))
        return 0;
    r = FUN_00164aa0(o, 0, FUN_0015c600, 0, 0, 0);
    if (r) {
        o = r->p10;
        FUN_0015ef60((unsigned char)((arg0 & 0xff) - 3), (char *)o + 0x268);
        {
            int d = s->fdc & 0x3f;
            o->fdc = d;
            o->fdc = d | 0x10000;
        }
        o->f5e8 = g_35e9b0;
        o->f8c &= 0xfd;
        o->f8c |= s->f8c & 2;
        o->x0 = sa;
        o->x2 = sb;
        o->fF2 = 0xffff;
        o->f5e0 = 0;
    }
    FUN_0015c820(r, x, y);
    return r;
}
