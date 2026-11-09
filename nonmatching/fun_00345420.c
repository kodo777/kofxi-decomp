/* NON-MATCHING best attempt: best 99.9%: only reg differs in s0==a1 branch (target addiu a1,v1,1 / sw a1; ours v1). tried int/long a1, (long) casts, a1=a1+1 forms, g=a1= chain */
#include "symbols.h"

extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_00343580(void *);
extern int FUN_00342b80(int, int, int);
extern void FUN_002099d0(void *, int);
extern void FUN_00345570(void);
extern void FUN_00344380(void);
extern void FUN_00345220(void);
extern volatile unsigned char g_1de42f8;
extern int g_1de42e0[];

/* FUN_00345420 0x345420, 336 bytes */
void FUN_00345420(void)
{
    int s0 = g_1de4378;
    int s1 = FUN_001a3420(3, 2, 0) & 0xffff;
    int a1;
    if (s1 & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        FUN_00343580(FUN_00345570);
        return;
    }
    if (s1 & 0x4000) {
        FUN_0014e3f0(0x13e, 0);
        FUN_00343580(FUN_00344380);
        return;
    }
    a1 = FUN_00342b80(g_1de42f8, (unsigned char)g_1de4378, s1) & 0xff;
    g_1de4378 = a1;
    while (g_1de42e0[a1] != 0) {
        if (s0 == a1) {
            a1 = (int)(long)a1;
            a1 = a1 + 1;
            g_1de4378 = a1;
        }
        a1 = FUN_00342b80(g_1de42f8, (unsigned char)g_1de4378, s1) & 0xff;
        g_1de4378 = a1;
    }
    if (a1 != s0) {
        FUN_002099d0(FUN_00345220, a1);
    }
}
