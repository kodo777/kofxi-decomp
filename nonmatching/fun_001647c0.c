/* NON-MATCHING best attempt: best 73.4%: only register allocation differs (target p=s5 parent=s1 a1=s0 fn1=s2 fn2=s4 side=s3; ours p=s2 parent=s4 a1=s3 side=s1); also g_sides+0xc0/+0x100 address folding differs (lui/addiu per base). Tried local declaration order permutations (3), flags local */
#include "symbols.h"

extern char s_3dd440[];
extern char s_3dd448[];
extern int g_361f20[];
extern int g_361f30[];
extern char *task_create(void *fn, char *name, int a, int b, char *parent);
extern short FUN_001644c0(unsigned a);
extern short FUN_00164550(unsigned a);
extern void FUN_001641b0(char *a, char *b, int c);
extern void FUN_00164740(char *a, char *b);

/* FUN_001647c0 0x1647C0, 528 bytes */
char *FUN_001647c0(char *parent, int a1, void *fn1, void *fn2, short x, short y, char *p)
{
    unsigned char side;
    char *t1;
    char *t2;
    char *d;
    short idx;

    if (p != 0) {
        unsigned fl = *(unsigned *)(p + 0xdc);
        side = (fl & 0xc) >> 2;
        if (FUN_001644c0(fl) == 0)
            return 0;
    } else {
        side = 0;
    }
    t1 = task_create(fn1, s_3dd440, g_361f20[side], 0x60c, parent);
    t2 = task_create(fn2, s_3dd448, g_361f30[side], 0, parent);
    if (t1 == 0 || t2 == 0) {
        if (t1 != 0)
            FUN_00155ca0(t1);
        if (t2 == 0)
            return 0;
        FUN_00155ca0(t2);
        return 0;
    }
    if (p == 0) {
        idx = -1;
    } else {
        idx = FUN_00164550(*(unsigned *)(p + 0xdc));
        *(char **)((char *)g_sides + side * 0x248 + 0xc0 + idx * 4) = t1;
        *(char **)((char *)g_sides + side * 0x248 + 0x100 + idx * 4) = t2;
    }
    d = *(char **)(t1 + 0x10);
    *(char **)(t2 + 0x10) = d;
    *(char **)(d + 0x5dc) = t2;
    *(char *)(d + 0x5e4) = idx;
    *(short *)(d + 0x5e0) = 0;
    FUN_001641b0(t2, p, a1);
    if (p != 0) {
        *(short *)(d + 0x5ec) = x;
        *(short *)(d + 0x5ee) = y;
        FUN_00164740(d, p);
        if (parent != 0) {
            unsigned short v = *(unsigned *)(p + 0xdc) & 0x3f;
            if (v != (*(unsigned *)(*(char **)(parent + 0x10) + 0xdc) & 0x3f)) {
                *(unsigned short *)(d + 0x5e2) = v;
                *(unsigned short *)(d + 0x5e2) |= 0x8000;
            }
        }
    }
    return t2;
}
