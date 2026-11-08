/* NON-MATCHING best attempt: best 97.9%: only the (f?3:0) uchar truncation differs (target computes in v0 then andi s1,v0,0xff; ours folds into s1, 4 bytes short). Tried t/n temps both orders, & 0xff, cast, decl order, static inline helper returning uchar, 3L:0L arms */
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
    int f = a & 1;
    unsigned char c, d;

    s0 = f ? (unsigned char *)&g_sides[1] : (unsigned char *)&g_sides[0];
    n = f ? 3L : 0L;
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
