#include "symbols.h"

extern char g_1de00e0[], g_1de1158[], g_1de21d0[], g_1de3248[];
extern void FUN_0020a1d0(void);
extern void FUN_00224050(void *a);
extern void FUN_00221740(int a);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00346540(void);
extern void FUN_00346590(void);
extern void FUN_003464b0(void);

/* FUN_00346490 0x346490, 176 bytes (two functions: 0x346490 and 0x3464b0) */
void FUN_00346490(void)
{
    FUN_00156350((int)FUN_0020a1d0, (SceneFn)FUN_003464b0);
}

void FUN_003464b0(void)
{
    int r;
    FUN_00224050(g_1de00e0);
    FUN_00224050(g_1de1158);
    FUN_00224050(g_1de21d0);
    FUN_00224050(g_1de3248);
    r = FUN_00221a58(g_3d40a8);
    if ((unsigned)(r - 7) < 2) {
        FUN_002099d0(FUN_00346590);
    } else {
        FUN_00221740(g_3d40a8);
        FUN_002099d0(FUN_00346540);
    }
}
