#include "symbols.h"
extern void FUN_002fd030(void);

/* save_startWriteFlow 0x2FEC10, 64 bytes */
/* desc: Sets up memory and fade, then enters the memory card save flow. */
void save_startWriteFlow(void)
{
    sys_setMemoryLayout(2);
    g_9e9728 = 1;
    FUN_002fd030();
    FUN_002fdfa0(save_writeAskStart);
}
