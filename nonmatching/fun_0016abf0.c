/* NON-MATCHING best attempt: best 92.6%: s-register assignment differs (p/id/q/a2/o permutations tried by decl and assignment order), table entry base +4 folded into lbu offset instead of addiu before sll, 8 extra bytes; switch order also not yet checked */
#include "symbols.h"

typedef struct { unsigned char x, y, z, w; } TEnt;
typedef struct { unsigned int n; TEnt e[1]; } TE;
extern TE *FUN_0018d960(unsigned int, unsigned short, unsigned char);
extern char *FUN_0018a010(unsigned int);
extern int FUN_0018e180(unsigned int, unsigned short, unsigned char, unsigned short, int);
extern short FUN_0018e020(unsigned short, int, int);
extern unsigned int FUN_00164b90(unsigned short, unsigned char, unsigned short);
extern void FUN_001899c0(char *, unsigned short);
extern void side_addI44(int, int);
extern SceneFn g_3631a0[];
extern void (*g_3631c0[])(int);

/* FUN_0016abf0 0x16ABF0, 832 bytes */
void FUN_0016abf0(char *a)
{
    unsigned char b0 = 0;
    unsigned char b1 = 0;
    char *q;
    char *a2;
    unsigned int id;
    char *p;
    int *o;
    TE *t;
    int flag;
    int r;
    int v;

    o = FUN_00189f20(*(unsigned int *)(a + 0xdc));
    p = *(char **)((char *)o + 0x10);
    a2 = a + 0x314;
    q = FUN_0018a010(*(unsigned int *)(a + 0xdc));
    id = *(unsigned short *)(p + 0xf0);
    if ((int)id >= 0x120) {
        if (*(short *)(a + 0x50c) == 0xffff)
            *(short *)(a + 0x50c) = id;
    }
    t = FUN_0018d960(*(unsigned int *)(a + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(a + 0xf7));
    if (id < t->n) {
        unsigned char *base = (unsigned char *)t + 4;
        unsigned char *e = base + id * 4;
        b0 = e[0];
        b1 = e[1];
    }
    flag = *(int *)(p + 0x48c) & 0x1000000;
    scene_change(g_3631a0[b0], (int)o);
    *(unsigned char *)(a2 + 0x8b) |= 0x3f;
    g_3631c0[b1]((int)o);
    if (flag) {
        if (!(*(int *)(p + 0x48c) & 0x1000000))
            *(int *)(a + 0x498) &= ~0x200;
    }
    *(unsigned short *)(p + 0xee) = *(unsigned short *)(p + 0xec);
    *(unsigned short *)(p + 0xec) = id;
    *(unsigned short *)(p + 0xf0) = 0xffff;
    *(unsigned short *)(p + 0xf2) = 0xffff;
    *(unsigned short *)(p + 0xf4) = 0xffff;
    *(int *)(p + 0x498) |= 0x20;
    r = FUN_0018e180(*(unsigned int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7), *(unsigned short *)(p + 0xec), 1) & 0xff;
    *(short *)(p + 0x4da) += FUN_0018e020(*(unsigned short *)(p + 0xea), r, 10);
    *(short *)(q + 0x4da) += FUN_0018e020(*(unsigned short *)(p + 0xea), r, 12);
    v = FUN_0018e180(*(unsigned int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7), *(unsigned short *)(p + 0xec), 0) & 0xff;
    *(int *)(p + 0x49c) &= ~0xc00;
    if (v & 1)
        *(int *)(p + 0x49c) |= 0x400;
    if (v & 2)
        *(int *)(p + 0x49c) |= 0x800;
    *(char *)(p + 0x4ea) = (v >> 5) & 7;
    if (v & 8)
        *(int *)(p + 0x490) |= 1;
    else
        *(int *)(p + 0x490) &= ~1;
    flag = FUN_00164b90(*(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7), *(unsigned short *)(p + 0xec)) & 0xff;
    switch (flag) {
    case 0x60:
    case 0x50:
    case 0x40:
    case 0x30:
    case 0x20:
        *(int *)(p + 0x490) |= 2;
        break;
    case 0x10:
        *(int *)(p + 0x490) &= ~2;
        break;
    case 0:
        *(int *)(p + 0x490) &= ~2;
        break;
    }
    *(unsigned char *)(p + 0x3ec) = flag;
    side_addI44((*(unsigned int *)(p + 0xdc) & 0xc) >> 2, FUN_0018e020(*(unsigned short *)(p + 0xea), r, 14) * 100);
    FUN_001899c0(a, id);
}
