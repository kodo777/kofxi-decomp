#include "symbols.h"

extern float rand_unitFloat(void);
extern void FUN_0019f1e0(void);

/* FUN_0019f230 0x19F230, 64 bytes */
void FUN_0019f230(void)
{
    if (g_9e9780 != 13) {
        rand_unitFloat();
    } else {
        FUN_0019f1e0();
    }
}
