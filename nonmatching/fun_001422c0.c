/* NON-MATCHING best attempt: interrupted run, never verified */
#include "symbols.h"

typedef struct Obj {
    char pad0[4];
    float f4;
    unsigned char b8;
    char pad9[0xdc - 9];
    unsigned flags;
} Obj;

extern int FUN_001635f0(unsigned a, unsigned char b);
extern Obj *FUN_00164aa0(int, int, void *, int, int, void *);
extern float FUN_0012f9c0(unsigned a, unsigned char b);
extern void FUN_0016b440(Obj *);
extern void FUN_00141cf0();

/* FUN_001422c0 0x1422C0, 608 bytes */
int FUN_001422c0(short a0, int a1, unsigned short a2, int a3, int t0, char *t1)
{
    int v;
    Obj *o;
    int *r;
    unsigned fl = *(unsigned *)(t1 + 220);
    if (fl & 0x1e08000) {
        v = FUN_001635f0(fl, *(unsigned char *)(t1 + 1521));
        if (a1) {
            r = (int *)FUN_00164aa0(v, 0x1000000, FUN_00141cf0, a3, t0, t1);
        } else {
            r = (int *)FUN_00164aa0(v, 0x800000, FUN_00141cf0, a3, t0, t1);
        }
    } else {
        v = (int)((int *(*)())FUN_00189f20)();
        if (a1) {
            r = (int *)FUN_00164aa0(v, 0x2000, FUN_00141cf0, a3, t0, t1);
        } else {
            r = (int *)FUN_00164aa0(v, 0x1000, FUN_00141cf0, a3, t0, t1);
        }
    }
    if (!r) return 0;
    o = (Obj *)r[4];
    *(short *)((char *)o + 0xf0) = a0;
    *(int *)((char *)o + 0x3f0) = (short)a3;
    *(int *)((char *)o + 0x3f4) = (short)t0;
    switch (a2) {
    case 0:
        if (*(unsigned *)(t1 + 220) & 0x300) o->b8 = 1;
        else o->b8 = ((unsigned char *)t1)[8];
        o->f4 = FUN_0012f9c0(*(unsigned *)((char *)o + 220), o->b8);
        break;
    case 1:
        if (*(unsigned *)(t1 + 220) & 0x300) o->b8 = 130;
        else o->b8 = ((unsigned char *)t1)[8] | 0x80;
        o->f4 = FUN_0012f9c0(*(unsigned *)((char *)o + 220), o->b8);
        break;
    case 2: o->b8 = 3; o->f4 = FUN_0012f9c0(*(unsigned *)((char *)o + 220), o->b8); break;
    case 3: o->b8 = 4; o->f4 = FUN_0012f9c0(*(unsigned *)((char *)o + 220), o->b8); break;
    case 4: o->b8 = 5; o->f4 = FUN_0012f9c0(*(unsigned *)((char *)o + 220), o->b8); break;
    case 5: o->b8 = 6; o->f4 = FUN_0012f9c0(*(unsigned *)((char *)o + 220), o->b8); break;
    }
    FUN_0016b440(o);
    return 1;
}
