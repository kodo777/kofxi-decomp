#include "symbols.h"

extern char *FUN_001635f0(unsigned a, unsigned char b);
extern char *FUN_0018a010(int a);
extern unsigned *FUN_0018d960(int a, unsigned short b, unsigned char c);
extern unsigned char FUN_00164b90(int a, unsigned char b, unsigned short c);
extern unsigned char FUN_0018e180(int f, int id, int idx, int off, int t);
extern short FUN_0018e020(unsigned short a, unsigned short b, unsigned char c);
extern void side_addI44(int a, int b);
extern void FUN_001899c0(void *a, int b);
extern SceneFn g_3631a0[];
extern void (*g_3631c0[])(char *);

/* FUN_0016af30 0x16AF30, 752 bytes */
void FUN_0016af30(char *p)
{
    unsigned char a = 0, b = 0;
    char *o = FUN_001635f0(*(int *)(p + 0xdc), *(unsigned char *)(p + 0x5f1));
    unsigned id;
    char *s;
    char *t;
    unsigned char *q;
    unsigned *r;
    unsigned char st;
    unsigned char fl;
    unsigned char c;
    s = *(char **)(o + 0x10);
    t = FUN_0018a010(*(int *)(p + 0xdc));
    id = *(unsigned short *)(s + 0xf0);
    q = (unsigned char *)p + 0x314;
    r = FUN_0018d960(*(int *)(p + 0xdc), *(unsigned short *)(s + 0xea), *(unsigned char *)(s + 0xf7));
    if ((id & 0xffff) < *r) {
        struct { unsigned char a, b, c, d; } *e = (void *)(r + 1);
        a = e[id & 0xffff].a;
        b = e[id & 0xffff].b;
    }
    scene_change(g_3631a0[a], (int)o);
    q[0x8b] |= 0x3f;
    g_3631c0[b](o);
    *(unsigned short *)(s + 0xee) = *(unsigned short *)(s + 0xec);
    *(unsigned short *)(s + 0xec) = id;
    *(unsigned short *)(s + 0xf0) = 0xffff;
    *(unsigned short *)(s + 0xf2) = 0xffff;
    *(unsigned short *)(s + 0xf4) = 0xffff;
    *(int *)(s + 0x498) |= 0x20;
    st = FUN_0018e180(*(volatile int *)(s + 0xdc), *(unsigned short *)(s + 0xea), *(unsigned char *)(s + 0xf7), *(unsigned short *)(s + 0xec), 1);
    *(short *)(s + 0x4da) += FUN_0018e020(*(unsigned short *)(s + 0xea), st, 10);
    *(short *)(t + 0x4da) += FUN_0018e020(*(unsigned short *)(s + 0xea), st, 12);
    fl = FUN_0018e180(*(volatile int *)(s + 0xdc), *(unsigned short *)(s + 0xea), *(unsigned char *)(s + 0xf7), *(unsigned short *)(s + 0xec), 0);
    *(int *)(s + 0x49c) &= ~0xc00;
    if (fl & 1) *(int *)(s + 0x49c) |= 0x400;
    if (fl & 2) *(int *)(s + 0x49c) |= 0x800;
    *(char *)(s + 0x4ea) = (fl >> 5) & 7;
    if (fl & 8) *(int *)(s + 0x490) |= 1;
    else *(int *)(s + 0x490) &= ~1;
    c = FUN_00164b90(*(unsigned short *)(s + 0xea), *(unsigned char *)(s + 0xf7), *(unsigned short *)(s + 0xec));
    switch (c) {
    case 0: case 0x10:
        *(int *)(s + 0x490) &= ~2;
        break;
    case 0x20: case 0x30: case 0x40: case 0x50: case 0x60:
        *(int *)(s + 0x490) |= 2;
        break;
    }
    side_addI44((*(unsigned *)(s + 0xdc) & 0xc) >> 2, FUN_0018e020(*(unsigned short *)(s + 0xea), st, 14) * 100);
    *(unsigned char *)(s + 0x3ec) = c;
    FUN_001899c0(p, id);
}
