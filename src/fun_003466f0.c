#include "symbols.h"

extern unsigned short FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int FUN_0020f2a8(void *p);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00347010(int);
extern void FUN_003467a0(void);
extern int g_1ddead0;
extern int g_3d40a0;
extern int g_1ddfe80;
extern int g_3d4200;
extern int g_1de00e0;

/* FUN_003466f0 0x3466F0, 176 bytes */
void FUN_003466f0(void)
{
    if (FUN_001a3420(3, 0, 0) & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        if (FUN_0020f2a8(&g_1ddfe80) > 0) {
            g_1ddeab8 = (int)&g_1ddfe80;
            g_1ddead0 = (int)&g_3d4200;
            g_3d40a0 = (int)&g_1de00e0;
            FUN_00156350((int)FUN_00347010, (SceneFn)FUN_003467a0);
        } else {
            FUN_002099d0(FUN_003467a0);
        }
    }
}
