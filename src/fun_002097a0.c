#include "symbols.h"
#include "menuctx.h"

extern void FUN_00209730();

#define F54(c) (*(int *)((char *)(c) + 0x54))
#define F58(c) (*(int *)((char *)(c) + 0x58))

/* FUN_002097a0 0x2097A0, 144 bytes */
void FUN_002097a0(void)
{
    int t;
    switch (F54(g_menuCtx)) {
    case 0:
        F58(g_menuCtx) = 0;
        F54(g_menuCtx) = 1;
        break;
    case 1:
        t = F58(g_menuCtx) + 1;
        F58(g_menuCtx) = t;
        if (F58(g_menuCtx) > 0x10) {
            FUN_00209730(t);
        }
        break;
    default:
        FUN_00209730(1);
        break;
    }
}
