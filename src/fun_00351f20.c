#include "symbols.h"

extern int FUN_00346040(void);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_0034ddd0(void);
extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4420;
extern int g_1ddff88;
extern int g_1de21d0;

/* fun_00351f20 0x351F20, 112 bytes */
void FUN_00351f20(void)
{
    if (FUN_00346040() == 1) {
        g_1ddeab8 = (int)&g_1ddff88;
        g_1ddead0 = (int)&g_3d4420;
        g_3d40a0 = (int)&g_1de21d0;
        FUN_002099d0(FUN_0034ddd0);
    }
}
