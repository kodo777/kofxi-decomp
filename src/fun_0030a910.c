#include "symbols.h"

typedef struct B { char p[0x24]; unsigned f24; char q[0x158-0x28]; int f158; } B;
typedef struct A { char p[0x10]; B *b; } A;
extern int g_1d33ba8;
extern A *g_1d33dc0[];
extern void FUN_0030a190(A *, B *);
extern void FUN_0030a3f0(A *, B *);
extern void FUN_00309ec0(A *, B *);
extern void FUN_0030a2b0(A *, B *);

void FUN_0030a910(void)
{
    A **p = g_1d33dc0;
    A *a;
    B *b;
    while (g_1d33ba8--) {
        while (!(a = *p)) p++;
        b = a->b;
        if (b->f24 & 0x8000000) {
            if (b->f158) FUN_0030a190(a, b);
            else FUN_0030a3f0(a, b);
        } else {
            if (b->f158) FUN_00309ec0(a, b);
            else FUN_0030a2b0(a, b);
        }
        p++;
    }
}
