#include "symbols.h"
#include "menuctx.h"

/* FUN_00208190 0x208190, 64 bytes */
extern void FUN_002041d0(int);

void FUN_00208190(void)
{
    FUN_002041d0(1);
    if (g_menuCtx->f18 != 0) {
        g_menuCtx->f4F1 = 0;
    }
}
