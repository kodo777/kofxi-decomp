#include "symbols.h"

extern void FUN_0033dda0(unsigned char a);
extern unsigned char FUN_0033de90(void);
extern unsigned char FUN_0013b010(unsigned char a, int b);
extern int FUN_00321410(unsigned char *p, int a);
extern unsigned char g_9bdd98[];

/* FUN_0033e0b0 0x33E0B0, 192 bytes */
void FUN_0033e0b0(unsigned char arg)
{
    unsigned char *p;
    unsigned char idx;
    unsigned char r;
    unsigned char v;
    int i;
    int n;

    if (arg & 1) {
        p = g_9bdd98;
    } else {
        p = (unsigned char *)&g_sides[0];
    }
    v = (arg & 1) ? 3 : 0;
    FUN_0033dda0(arg);
    n = v;
    for (i = 0; i < 3; i++) {
        v = FUN_0033de90();
        r = FUN_0013b010(v, 256);
        p[0x150] = v;
        p[0x14d] = v;
        p[0x151] = r;
        p[0x14e] = r;
        p[0x152] = r;
        FUN_00321410(p + 0x14c, n);
        p += 0x20;
        n++;
    }
}
