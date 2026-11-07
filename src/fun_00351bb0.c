#include "symbols.h"

extern char s_1ddfe60[];
extern char s_1ddfe58[];
extern unsigned char g_1de4340;
extern unsigned char g_1de4338;
extern char g_9e95a0[];
extern int g_9bdddc;
extern int g_9bdb94;
extern int g_1dfbec0;
extern void (*g_1dfbe80)(void);
extern int FUN_002eda40(char *a, char *b);
extern void FUN_00128ee0(int a);
extern void FUN_00346c60(int a);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_00351bb0 0x351BB0, 208 bytes */
void FUN_00351bb0(void)
{
    if (FUN_002eda40(s_1ddfe60, s_1ddfe58) == 7) {
        g_9e9478 = 0xFF000000;
        FUN_00128ee0(g_1dfbec0);
        g_1de4310 = 0;
        g_1de4340 = 0;
        FUN_001272d8(g_9e95a0, 0, 20);
        g_1de4338 = 0xFF;
        g_9bdb94 = 0;
        g_9bdddc = 0;
        FUN_002099d0(g_1dfbe80);
        return;
    }
    g_1dfbe90 = g_1dfbe90 + 1;
    if (g_1dfbe90 >= 1800) {
        FUN_00346c60(9);
    }
}
