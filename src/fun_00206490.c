#include "symbols.h"
#include "menuctx.h"

void FUN_002062f0(int a);

void FUN_00206490(void)
{
    if (g_1dde820 == 6) {
        int v = g_menuCtx->f5C;
        if (v < 0x30) {
            FUN_002062f0(v);
        }
        g_1dde820 = 0;
    }
}
