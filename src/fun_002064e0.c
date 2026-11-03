#include "symbols.h"
#include "menuctx.h"

/* FUN_002064e0 0x2064E0, 80 bytes */
void FUN_002064e0(void)
{
    if (*(unsigned short *)((char *)&g_9bea22 + g_9e9480 * 12) & 0x200) {
        int *p = (int *)g_menuCtx;
        p[12] = (p[12] != 0) ^ 1;
    }
}
