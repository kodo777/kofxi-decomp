/* NON-MATCHING best attempt: best 97.2%: size matches; remaining diffs are a0 (lw 0xdc) load order before 2nd call and slt at vs v0 in the range compares. Tried nested if / && / >= / <= forms, early returns, arg locals. */
#include "symbols.h"

extern char *FUN_0018a010(int p);
extern char *FUN_0018dc80(int a0, unsigned short a1, unsigned char a2, unsigned char a3);
extern short g_92f11a;

/* FUN_0013de30 0x13DE30, 320 bytes */
int FUN_0013de30(char *a, char *b)
{
    char *o;
    char *t;
    int s;
    int x, y;

    o = FUN_0018a010(*(int *)(a + 220));
    if (o == 0) {
        return 0;
    }
    if (*(int *)(a + 1168) & 0x2000) {
        s = 9;
    } else {
        s = 8;
    }
    {
        unsigned short id = *(unsigned short *)(a + 234);
        unsigned char k = *(unsigned char *)(a + 247);
        t = FUN_0018dc80(*(int *)(a + 220), id, k, 0);
    }
    if (t == 0) {
        return 0;
    }
    t = t + *(unsigned short *)(o + 234) * 72 + s * 6;
    x = *(unsigned char *)(t + 4) * 2;
    y = *(unsigned char *)(t + 5) * 2;
    if (x == 0 && y == 0) {
        return 1;
    }
    if (s == 8) {
        if (g_92f11a - x >= *(short *)(b + 2) && *(short *)(b + 2) >= g_92f11a - y) {
            return 1;
        }
    } else {
        if (*(short *)(a + 2) + x >= *(short *)(b + 2) && *(short *)(b + 2) >= *(short *)(a + 2) - y) {
            return 1;
        }
    }
    return 0;
}
