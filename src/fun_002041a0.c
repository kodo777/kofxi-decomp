#include "symbols.h"
#include "menuctx.h"

extern void FUN_00205210(void);
extern void FUN_002041d0(int);

/* FUN_002041a0 0x2041A0, 48 bytes */
void FUN_002041a0(void)
{
    g_menuCtx->f4 = 0;
    FUN_00205210();
    FUN_002041d0(0);
}
