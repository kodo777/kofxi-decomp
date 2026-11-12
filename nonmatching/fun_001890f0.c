/* NON-MATCHING best attempt: best 98.7%: only tail differs (target beqzl v0; li s1,-1; move v0,s1 vs ours bnezl+extra daddu, +4 bytes). s1 must be long with (short) cast on call result; tried int/short/long s1, return type, ternary-ish/early-return forms */
#include "symbols.h"

extern int FUN_00171ab0(int a);
extern unsigned short FUN_00171b30(int a, int b);
extern signed char FUN_001892e0(char *p);
extern int FUN_00168470(char *p, int a);
extern volatile unsigned int g_1dfbee4;
extern int (*D_363EE0[])(char *);
extern int (*D_363F20[])(char *);
extern int (*D_363F60[])(char *);

/* FUN_001890f0 0x1890F0, 496 bytes */
long FUN_001890f0(char *p)
{
    unsigned short s3 = 0;
    unsigned short s2 = 0;
    long s1 = 0;
    int v;
    int (**tbl)(char *);
    int a;

    if (!(*(volatile unsigned int *)(p + 0x49c) & 0x8000100)) {
        int h = FUN_00171ab0(*(int *)(p + 0xdc));
        s2 = FUN_00171b30(h, 1);
        s3 = FUN_00171b30(h, 4);
    }
    if (*(unsigned int *)(p + 0x494) & 1) return -1;
    if (FUN_001892e0(p) == -1) return -1;
    a = s2;
    v = (unsigned char)s2;
    if (g_gameMode == 7) {
        if (g_1dfbedb != 0) v = 0;
        if (((*(unsigned int *)(p + 0xdc) & 0xc) >> 2) == g_9e9720
            && (g_1dfbee4 & 0x40000000)
            && ((unsigned short)v & 1)) {
            v = (unsigned short)(v & 0xfffe);
        }
    }
    if (*(unsigned int *)(p + 0x48c) & 0x380000) {
        if (!((unsigned short)s3 & 1)) s1 = 2;
        if ((*(unsigned char *)(p + 0x8c) ^ s1) & 2) tbl = D_363F60;
        else tbl = D_363F20;
    } else {
        tbl = D_363EE0;
    }
    s1 = (short)tbl[(unsigned short)v](p);
    if ((*(unsigned int *)(p + 0x48c) & 8) && !(a & 2)) s1 = 6;
    if (!FUN_00168470(p, (unsigned short)s1)) {
        s1 = -1;
    }
    return s1;
}
