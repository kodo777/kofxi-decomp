#include "symbols.h"
#include "menuctx.h"

extern void FUN_00203cb0(void);
extern void FUN_00203d20(void);

/* FUN_00203da0 0x203DA0, 160 bytes */
void FUN_00203da0(void)
{
    FUN_00203cb0();
    FUN_00203d20();
    *((unsigned char *)g_menuCtx + 0xad0) = 1;
    *((unsigned char *)g_menuCtx + 0xaf8) = 1;
    *((unsigned char *)g_menuCtx + 0xb20) = 1;
    *(int *)((char *)g_menuCtx + 0x900) = 0x100;
    *((unsigned char *)g_menuCtx + 0x8b0) = 2;
    *(int *)((char *)g_menuCtx + 0x8b4) = 0x40000000;
    *(int *)((char *)g_menuCtx + 0x8b8) = 0x40000000;
    *(int *)((char *)g_menuCtx + 0xa94) = 8;
}
