#include "symbols.h"
#include "menuctx.h"

extern void FUN_00203960(unsigned char *, unsigned char *, unsigned char *, int, int);
extern void FUN_00204d20(int, int, int);

/* FUN_00204f50 0x204F50, 80 bytes */
void FUN_00204f50(void)
{
    unsigned char a, b, c;
    FUN_00203960(&a, &b, &c, g_menuCtx->f65, g_menuCtx->f64 + 1);
    FUN_00204d20(a, b, c);
}
