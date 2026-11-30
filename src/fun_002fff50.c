#include "symbols.h"

/* save_startBootLoadFlow 0x2FFF50, 64 bytes */
/* desc: Chosen by sys_initGame on a normal boot: sets up memory and fade, then enters the boot-time card check and load. */
void save_startBootLoadFlow(void)
{
    sys_setMemoryLayout(2);
    g_9e9728 = 1;
    FUN_002fdfa0(save_bootDetectCard);
}
