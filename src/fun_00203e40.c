#include "symbols.h"
#include "menuctx.h"

/* FUN_00203e40 0x203E40, 96 bytes */
void FUN_00203e40(short a)
{
    actor_initAnimWork((char *)g_menuCtx + 0xa8c);
    FUN_00203da0();
    *(short *)((char *)g_menuCtx + 0xa98) = a;
    *(int *)((char *)g_menuCtx + 0x30) = 0;
    FUN_00204120();
}
