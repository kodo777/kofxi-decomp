#include "symbols.h"

extern void FUN_0033c510(void);
extern void FUN_00305940(void);
extern void FUN_003059e0(void *a);

/* fun_003058e0 0x3058E0, 96 bytes */
void FUN_003058e0(void)
{
    if (g_9e95c0 == 9) {
        g_1dde818 = 1;
        FUN_003059e0((void *)FUN_0033c510);
    } else {
        g_9e95c0 = 0;
        FUN_00305940();
    }
}
