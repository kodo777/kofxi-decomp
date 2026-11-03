#include "symbols.h"

extern void FUN_0033a790(void);
extern void gfx_setScreenSizeByMode(void);
extern void FUN_0033a950(void);
extern void FUN_0033ad30(void);
extern void FUN_0033ba40(void);
extern void FUN_0033a6f0(void);
extern void FUN_00305940(void);

/* FUN_0033a220 0x33A220, 112 bytes */
int FUN_0033a220(void)
{
    FUN_0033a790();
    gfx_setScreenSizeByMode();
    FUN_0033a950();
    FUN_0033ad30();
    FUN_0033ba40();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    if (FUN_0033a750() != 0) {
        FUN_0033a6f0();
    }
    FUN_00305940();
    return 1;
}
