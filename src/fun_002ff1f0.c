#include "symbols.h"
extern void FUN_002fd030(void);

/* save_startReadFlow 0x2FF1F0, 64 bytes */
/* desc: Sets up memory and fade, then enters the memory card load flow. */
void save_startReadFlow(void)
{
    sys_setMemoryLayout(2);
    g_9e9728 = 1;
    FUN_002fd030();
    FUN_002fdfa0(save_readAskStart);
}
