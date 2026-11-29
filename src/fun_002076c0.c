#include "symbols.h"
extern void FUN_00206df0(char *p);
#include "menuctx.h"

/* FUN_002076c0 0x2076C0, 48 bytes */
void FUN_002076c0(void)
{
    FUN_00204120();
    FUN_00206df0((char *)&g_menuCtx->in);
}
