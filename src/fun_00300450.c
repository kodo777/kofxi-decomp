#include "symbols.h"

/* save_startArgBootLoadFlow 0x300450, 64 bytes */
/* desc: Chosen by sys_initGame when a boot argument was passed: sets up memory and fade, then enters that variant of the boot
 * load. */
void save_startArgBootLoadFlow(void)
{
    sys_setMemoryLayout(2);
    g_9e9728 = 1;
    FUN_002fdfa0(save_argBootDetectCard);
}
