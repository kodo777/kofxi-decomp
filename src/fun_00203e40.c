#include "symbols.h"
#include "menuctx.h"

extern void FUN_0015ed70(char *p);
extern void FUN_00203da0(void);
extern void FUN_00204120(void);

/* FUN_00203e40 0x203E40, 96 bytes */
void FUN_00203e40(short a)
{
    FUN_0015ed70((char *)g_menuCtx + 0xa8c);
    FUN_00203da0();
    *(short *)((char *)g_menuCtx + 0xa98) = a;
    *(int *)((char *)g_menuCtx + 0x30) = 0;
    FUN_00204120();
}
