#include "symbols.h"

void FUN_00153640(void);
void FUN_001537d0(void);

/* FUN_00153830 0x153830, 64 bytes */
void FUN_00153830(void)
{
    if (g_stageId < 9) {
        FUN_00153640();
    } else {
        FUN_001537d0();
    }
}
