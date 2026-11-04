#include "symbols.h"

extern unsigned int FUN_0019f5d0(int a);   /* 0x19F5D0 */
extern void fptodp(float f);               /* 0x1224C0 */

/* FUN_001a04b0 0x1A04B0, 128 bytes */
void FUN_001a04b0(void)
{
    fptodp((float)FUN_0019f5d0(FUN_0019f5f0(g_9bda28, FUN_0019f600())) / 1000.0f);
}
