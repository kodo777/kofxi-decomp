/* NON-MATCHING best attempt: best 97.6%: remaining diff is default-case placement/an extra 'b' pair after the -2 block (target has distinct default block at end, 4 bytes larger); break in -2 case made it worse (hoisted consts, 86%). Cases ordered -1,0,-2,default gives right compare order; locals declared a,b,c; (void(*)(void))(int) casts on fn-ptr args; 11ee38 as (int,int,int*,int,int*). */
#include "symbols.h"

extern void FUN_0011ee38(int, int, int *, int, int *);
extern void FUN_002099d0(void (*)(void));
extern void FUN_002fe0d0(int, void (*)(void));
extern void FUN_002fda10(void);
extern void FUN_002fda30(void);
extern void FUN_002fda50(void);
extern void FUN_00300f90(void);
extern volatile unsigned char g_1cb0c20;

/* FUN_00300f90 0x300F90, 384 bytes */
void FUN_00300f90(void)
{
    int a;
    int b;
    int c;
    int i = 0;

    FUN_001a4610(2);
    g_9e9728 = 1;
    for (;;) {
        FUN_0011ee38(0, 0, &a, 0, &b);
        FUN_0011ed18(0, 0, &c);
        if (a != 2) {
            g_1cb0c20 = 1;
            FUN_002fe0d0(0x10, (void (*)(void))(int)FUN_002fda50);
            return;
        }
        switch (c) {
        case -1:
            if (g_1cb0c20 != 0) {
                FUN_002fe1b0(0x25, (void (*)(void))(int)FUN_00300f90, (void (*)(void))(int)FUN_002fda30);
                return;
            }
            g_1cb0c20 = 1;
        case 0:
            if (b == 0) {
                if (++i < 5)
                    continue;
                FUN_002099d0(FUN_002fda10);
                return;
            }
            FUN_002099d0(FUN_002fda10);
            return;
        case -2:
            if (g_1cb0c20 != 0) {
                FUN_002fe1b0(0x25, (void (*)(void))(int)FUN_002fda10, (void (*)(void))(int)FUN_002fda30);
                return;
            }
            g_1cb0c20 = 1;
            continue;
        default:
            FUN_002099d0(FUN_002fda10);
            return;
        }
    }
}
