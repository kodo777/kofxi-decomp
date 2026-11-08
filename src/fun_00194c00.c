#include "symbols.h"

extern char *g_9bd148;
extern unsigned char D_365BC0[];
extern short FUN_00194cf0(int a, int b, int c);
extern short FUN_00194e10(int a, int b, int c);
extern void FUN_00196410(void *a, void *b);

/* FUN_00194c00 0x194C00, 240 bytes */
int FUN_00194c00(unsigned short a, unsigned short b)
{
    int t1;
    unsigned char *p;
    unsigned char *q;
    int t0;
    unsigned char t2;

    p = (unsigned char *) g_9bd148 + a * 10;
    t0 = p[4];
    q = (unsigned char *) g_9bd0c8 + b * 10;
    t1 = q[4];
    t2 = D_365BC0[t0];

    if (FUN_00194cf0(t2, t0, p[6]) == -1) {
        return -1;
    }
    if (FUN_00194e10(t2, t0, t1) == -1) {
        return -1;
    }
    FUN_00196410(p, q);
    return -1;
}
