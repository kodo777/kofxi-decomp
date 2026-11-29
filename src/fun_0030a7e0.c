#include "symbols.h"
extern void FUN_001a77f0(void);
extern void FUN_001a79b0(void);

typedef struct B { char p[0x24]; unsigned f24; char q[0x158-0x28]; int f158; } B;
typedef struct A { char p[0x10]; B *b; } A;
extern int g_1d33bc0[];
extern int g_1d320c0;
extern void FUN_00309ec0(A *);
extern void FUN_0030a2b0(A *);

/* FUN_0030a7e0 0x30A7E0, 304 bytes */
void FUN_0030a7e0(void)
{
    A **p;
    int *q;
    int on;
    A *a;
    B *b;
    on = 0;
    p = (A **)g_1d34520;
    q = g_1d33bc0;
    while (g_1d33bb0--) {
        while (!(a = *p)) { p++; q++; }
        b = a->b;
        if (b->f24 & 0x1000000) {
            if (on) { FUN_001a77f0(); on = 0; }
        } else if (!on) {
            FUN_001a79b0();
            on = 1;
        }
        g_1d320c0 = *q;
        a = *p;
        if (a->b->f158) FUN_00309ec0(a);
        else FUN_0030a2b0(a);
        p++; q++;
    }
    if (on) FUN_001a77f0();
}
