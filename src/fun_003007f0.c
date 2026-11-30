#include "symbols.h"

/* desc: Chosen by sys_initGame when the boot button combo was held: sets up memory and fade, then enters the progressive scan
 * prompt. */
void gfx_startProgressiveFlow(void)
{
    sys_setMemoryLayout(2);
    g_9e9728 = 1;
    FUN_002fdfa0(gfx_progressiveAskStart);
}
