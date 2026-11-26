#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*f)(void));
extern void FUN_002fda10(void);
extern void FUN_003005f0(void);
extern void FUN_00300450(void);
extern char g_1cb0c20;

/* FUN_00300490 0x300490, 352 bytes */
void FUN_00300490(void)
{
    int a, b, c;
    int i;

    i = 0;
loop:
    FUN_0011ee38(0, 0, &a, 0, &b);
    FUN_0011ed18(0, 0, &c);
    if (a != 0) {
        g_1cb0c20 = 1;
    }
    if (a != 2) {
        FUN_002fe270(0, 0, (void (*)(void))(int)FUN_00300450);
        return;
    }
    switch (c) {
    case 0:
    case -1:
        if (a != 2) {
            FUN_002fe270(0, 0, (void (*)(void))(int)FUN_00300490);
            return;
        }
        if (b == 0) {
            if (++i < 5) {
                goto loop;
            }
            FUN_002099d0(FUN_002fda10);
            return;
        }
        FUN_002099d0(FUN_003005f0);
        return;
    case -2:
        if (a == 2) {
            FUN_002099d0(FUN_002fda10);
            return;
        }
        FUN_002fe270(0, 0, (void (*)(void))(int)FUN_00300490);
        return;
    default:
        FUN_002fe270(0, 0, (void (*)(void))(int)FUN_00300490);
        return;
    }
}
