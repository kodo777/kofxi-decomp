/* NON-MATCHING best attempt: best 99.7%: only the first compare of each branch uses slt v0 instead of slt at (4 insns); tried &&, nested if, early return, || forms, temp v */
#include "symbols.h"

extern char *FUN_0018a010(int p);
extern int FUN_0013dc70(char *o);
extern char *FUN_0018dc80(int a0, unsigned short a1, unsigned char a2, unsigned char a3);
extern short g_92f11a;

/* FUN_0013dd00 0x13DD00, 304 bytes */
int FUN_0013dd00(char *o)
{
    char *t;
    char *p;
    int s;
    int a2;
    int a1;
    int v;

    t = FUN_0018a010(*(int *)(o + 0xdc));
    if (t == 0) {
        return 0;
    }
    s = FUN_0013dc70(o);
    a1 = *(unsigned short *)(o + 0xea);
    a2 = *(unsigned char *)(o + 0xf7);
    p = FUN_0018dc80(*(int *)(o + 0xdc), a1, a2, 0);
    if (p == 0) {
        return 0;
    }
    p = p + *(unsigned short *)(t + 0xea) * 0x48 + s * 6;
    a2 = *(unsigned char *)(p + 4) * 2;
    a1 = *(unsigned char *)(p + 5) * 2;
    if (a2 == 0 && a1 == 0) {
        return 1;
    }
    if (s < 6) {
        if (g_92f11a - a2 >= *(short *)(t + 2) && *(short *)(t + 2) >= g_92f11a - a1) {
            return 1;
        }
    } else {
        if (*(short *)(o + 2) + a2 >= *(short *)(t + 2) && *(short *)(t + 2) >= *(short *)(o + 2) - a1) {
            return 1;
        }
    }
    return 0;
    return 0;
}
