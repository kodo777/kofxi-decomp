#include "symbols.h"

extern unsigned char g_9e9730;
extern int FUN_00307040(int side);
extern void FUN_00312250(int a, int b);
extern void FUN_003059e0(void *a);
extern void FUN_00307170(void);

/* FUN_00307110 0x307110, 96 bytes */
void FUN_00307110(void)
{
    int a;
    if (g_gameMode == 0xE) {
        a = 0;
    } else {
        a = g_9e9730;
    }
    FUN_00312250(FUN_00307040(a), 0xFF);
    FUN_003059e0((void *)FUN_00307170);
    FUN_00307170();
}
