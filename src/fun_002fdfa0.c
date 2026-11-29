#include "symbols.h"
extern void FUN_002fda90(void);

extern void (*g_1dfbe80)(void);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_002fdfa0 0x2FDFA0, 80 bytes */
void FUN_002fdfa0(void (*fn)(void))
{
    gfx_setFadeColors(0, 0, 0);
    g_1dfbe80 = fn;
    g_1dfbe90 = 2;
    FUN_002099d0(FUN_002fda90);
}
