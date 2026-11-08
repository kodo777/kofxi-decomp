#include "symbols.h"

extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_002fdff0(int a, void (*cb)(void));
extern void FUN_0011ee38(int a, int b, int *c, int *d, int e);
extern void FUN_002ffa40(void);
extern void FUN_002ffab0(void);
extern void FUN_002ffed0(void);
extern char g_9cb288;
extern char g_1cb0c28;
extern void FUN_002fda10(void);
extern void FUN_002099d0(void (*f)(void));

/* FUN_002ff940 0x2FF940, 256 bytes */
void FUN_002ff940(void)
{
    g_9cb288 = 0;
    FUN_002099d0(FUN_002fda10);
}

void FUN_002ff960(void)
{
    int a;
    int b;

    FUN_0011ee38(0, 0, &a, 0, 0);
    FUN_0011ed18(0, 0, &b);
    if (a != 2) {
        FUN_002fe0d0(33, FUN_002ffed0);
    } else if (b == -1) {
        g_1cb0c28 = 1;
        FUN_002fe270(12, (void (*)(void))(int)FUN_002ffab0, (void (*)(void))(int)FUN_002ff940);
    } else if (b == -2) {
        g_1cb0c28 = 1;
        FUN_002fe270(12, (void (*)(void))(int)FUN_002ffab0, (void (*)(void))(int)FUN_002ff940);
    } else {
        FUN_002fdff0(3, FUN_002ffa40);
    }
}
