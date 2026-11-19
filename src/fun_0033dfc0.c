#include "symbols.h"

extern void FUN_0033df10(unsigned char a, unsigned char b);
extern void FUN_0033dda0(void);
extern unsigned char FUN_0033de90(void);
extern unsigned char FUN_0013b010(unsigned char a, int b);
extern int FUN_00321410(unsigned char *p, int a);

/* FUN_0033dfc0 0x33DFC0, 240 bytes */
void FUN_0033dfc0(unsigned char a)
{
    unsigned char *s0;
    unsigned char n;
    int i;
    int m;
    unsigned char f = a & 1;
    unsigned char c, d;

    s0 = f ? (unsigned char *)&g_sides[1] : (unsigned char *)&g_sides[0];
    f = f ? 3 : 0;
    n = f;
    FUN_0033df10(a, 0);
    FUN_0033df10(a, 1);
    FUN_0033df10(a, 2);
    FUN_0033dda0();
    m = n;
    for (i = 0; i < 3; i++) {
        c = FUN_0033de90();
        d = FUN_0013b010(c, 256);
        s0[0x150] = c;
        s0[0x14D] = c;
        s0[0x151] = d;
        s0[0x14E] = d;
        s0[0x152] = d;
        FUN_00321410(s0 + 0x14C, m);
        s0 += 0x20;
        m++;
    }
}
